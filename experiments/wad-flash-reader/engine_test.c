/* Host integration check: upstream W_AddFile and lump access over cached backend. */
#include "wad_flash.h"
#include "w_wad.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
extern int W_NumLumps(void);
struct input { FILE *file; };
static bool read_input(void *ctx,uint32_t offset,uint8_t *out,size_t count) {
    FILE *f=((struct input *)ctx)->file;
    return fseek(f,offset,SEEK_SET)==0 && fread(out,1,count,f)==count;
}
void I_Error(const char *message, ...) { va_list ap; va_start(ap,message); vfprintf(stderr,message,ap); va_end(ap); abort(); }
void *I_Realloc(void *p,size_t n) { void *q=realloc(p,n); if(!q)abort(); return q; }
void *Z_Malloc(int n,int tag,void *owner) { (void)tag; (void)owner; void *p=malloc(n); if(!p)abort(); return p; }
void V_BeginRead(size_t n) { (void)n; }
void Z_Free(void *p) { free(p); }
void M_ExtractFileBase(const char *path,char *out) { (void)path; (void)out; abort(); }
int main(int argc,char **argv) {
    assert(argc==2); struct input input={fopen(argv[1],"rb")}; assert(input.file);
    assert(!fseek(input.file,0,SEEK_END)); long size=ftell(input.file); assert(size>0);
    dp10_wad_configure(read_input,&input,(uint32_t)size);
    assert(W_AddFile("flash.wad"));
    int title=W_GetNumForName("TITLEPIC"), level=W_GetNumForName("E1M1");
    int n=W_LumpLength(title); assert(n>0); unsigned char *data=malloc(n); assert(data);
    W_ReadLump(title,data); assert(W_CheckNumForName("E1M2")<0);
    printf("Engine WAD directory: %d lumps; TITLEPIC %d bytes; E1M1 index %d\n",W_NumLumps(),n,level);
    free(data); fclose(input.file); return 0;
}
