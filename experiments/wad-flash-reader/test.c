#include "wad_flash.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct input { FILE *file; unsigned calls; };
static bool read_input(void *v,uint32_t at,uint8_t *out,size_t n) {
    struct input *s=v; ++s->calls;
    return fseek(s->file,at,SEEK_SET)==0 && fread(out,1,n,s->file)==n;
}
int main(int argc,char **argv) {
    assert(argc==2); struct input s={fopen(argv[1],"rb"),0}; assert(s.file);
    assert(!fseek(s.file,0,SEEK_END)); long len=ftell(s.file); assert(len>12);
    dp10_wad_configure(read_input,&s,(uint32_t)len);
    wad_file_t *w=dp10_wad_file_class.OpenFile("flash.wad"); assert(w && !w->mapped && w->length==(unsigned)len);
    assert(!dp10_wad_file_class.OpenFile("again"));
    unsigned char x[257], y[257];
    for(unsigned offset=0;offset<(unsigned)len;offset+=9973) {
        size_t n=sizeof x; if(n>(unsigned)len-offset)n=(unsigned)len-offset;
        assert(dp10_wad_file_class.Read(w,offset,x,sizeof x)==n);
        assert(fseek(s.file,offset,SEEK_SET)==0 && fread(y,1,n,s.file)==n);
        assert(!memcmp(x,y,n));
    }
    assert(dp10_wad_file_class.Read(w,(unsigned)len+1,x,1)==0);
    dp10_wad_file_class.CloseFile(w); assert(!dp10_wad_file_class.Read(w,0,x,1));
    printf("WAD bytes verified: %ld; underlying cache fills: %u\n",len,s.calls);
    fclose(s.file); return 0;
}
