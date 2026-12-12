#include "title_stream.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../ram-title/title_data.h"
struct input { FILE *f; unsigned reads; };
static bool rd(void *v,uint32_t o,uint8_t *b,size_t n) {struct input *i=v; ++i->reads; return fseek(i->f,o,SEEK_SET)==0 && fread(b,1,n,i->f)==n;}
static bool row(void *ctx,unsigned y,const uint8_t *p) {(void)ctx;return memcmp(p,title_pixels+y*80,80)==0;}
int main(int argc,char **argv) {
 assert(argc==4); struct input i={fopen(argv[1],"rb"),0};assert(i.f);
 assert(!fseek(i.f,0,SEEK_END));long n=ftell(i.f);assert(n>0);
 flash_cache_t c;flash_cache_init(&c,rd,&i,(uint32_t)n);
 uint32_t offset=(uint32_t)strtoul(argv[2],0,0),len=(uint32_t)strtoul(argv[3],0,0);
 uint8_t workspace[5120];
 assert(title_stream_draw(&c,offset,len,workspace,row,0));
 assert(!title_stream_draw(&c,offset,10,workspace,row,0));
 printf("64 rows match reference; cache fills: %u\n",i.reads);fclose(i.f);return 0;
}
