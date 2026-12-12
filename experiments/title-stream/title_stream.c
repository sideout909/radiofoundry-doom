#include "title_stream.h"
static bool get(flash_cache_t *c,uint32_t start,uint32_t len,uint32_t off,void *out,size_t n) {
    if(off>len || n>len-off || start>c->size || len>c->size-start) return false;
    return flash_cache_read(c,start+off,out,n);
}
static uint32_t le32(const uint8_t *p) { return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24); }
bool title_stream_draw(flash_cache_t *c,uint32_t start,uint32_t len,uint8_t workspace[5120],title_row_fn emit,void *ctx) {
    uint8_t head[8], entry[4], post[3];
    if(!workspace || !emit || !get(c,start,len,0,head,8) || head[0]!=64 || head[1]!=1 || head[2]!=200 || head[3]!=0) return false;
    for(unsigned i=0;i<5120;++i) workspace[i]=0;
    for(unsigned x=0;x<80;++x) {
        if(!get(c,start,len,8+x*4*4,entry,4))return false;
        uint32_t pos=le32(entry);
        for(;;) {
            if(!get(c,start,len,pos,post,1))return false;
            if(post[0]==255)break;
            if(!get(c,start,len,pos,post,3))return false;
            unsigned top=post[0], count=post[1];
            if (pos > UINT32_MAX-(count+4u) || pos+count+4u>len) return false;
            for(unsigned y=0;y<64;++y) {
                unsigned sy=y*200/64;
                if(sy>=top && sy<top+count && !get(c,start,len,pos+3+sy-top,&workspace[y*80+x],1))return false;
            }
            pos+=count+4u;
        }
    }
    for(unsigned y=0;y<64;++y) if(!emit(ctx,y,workspace+y*80))return false;
    return true;
}
