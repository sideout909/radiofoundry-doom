#include "q128_save.h"
#include <assert.h>
#include <string.h>
#define N (DP10_SAVE_PHYS_END-DP10_SAVE_PHYS_START)
typedef struct {uint8_t mem[N];unsigned calls,programs,erases;bool wel,ignore,stuck;} fake;
static bool tx(void *ctx,const uint8_t *cmd,size_t n,uint8_t *rx,size_t rn){
    fake *f=ctx;++f->calls;assert(n>=1);
    if(cmd[0]==5){assert(n==1 && rn==1);rx[0]=f->stuck?1:(f->wel?2:0);return true;}
    if(cmd[0]==6){assert(n==1 && !rn);f->wel=true;return true;}
    assert(n>=4);uint32_t a=(uint32_t)cmd[1]<<16|(uint32_t)cmd[2]<<8|cmd[3];
    assert(a>=DP10_SAVE_PHYS_START && a<DP10_SAVE_PHYS_END);size_t off=a-DP10_SAVE_PHYS_START;
    if(cmd[0]==3){assert(n==4 && off+rn<=N);memcpy(rx,f->mem+off,rn);return true;}
    assert(f->wel && !rn);f->wel=false;
    if(cmd[0]==0x20){assert(n==4 && !(a%4096) && off+4096<=N);++f->erases;if(!f->ignore)memset(f->mem+off,0xff,4096);return true;}
    if(cmd[0]==2){assert(n>4 && n<=260 && off+n-4<=N && (a/256)==((a+n-5)/256));++f->programs;if(!f->ignore)for(size_t i=4;i<n;++i)f->mem[off+i-4]&=cmd[i];return true;}
    assert(0);return false;
}
int main(void){
    static fake f;memset(&f,0,sizeof(f));
    assert(!dp10_q128_save_erase(tx,&f,DP10_SAVE_PHYS_START-4096));assert(!f.calls);
    assert(!dp10_q128_save_erase(tx,&f,DP10_SAVE_PHYS_START+1));assert(!f.calls);
    assert(dp10_q128_save_erase(tx,&f,DP10_SAVE_PHYS_START));assert(f.erases==1);
    uint8_t data[300];for(unsigned i=0;i<sizeof(data);++i)data[i]=(uint8_t)i;
    assert(dp10_q128_save_program(tx,&f,DP10_SAVE_PHYS_START+200,data,sizeof(data)));
    assert(f.programs==2 && !memcmp(f.mem+200,data,sizeof(data)));
    uint8_t ones[2]={255,255};unsigned programs=f.programs;
    assert(!dp10_q128_save_program(tx,&f,DP10_SAVE_PHYS_START+200,ones,2));assert(f.programs==programs);
    unsigned calls=f.calls;assert(!dp10_q128_save_program(tx,&f,DP10_SAVE_PHYS_END-1,data,2));assert(f.calls==calls);
    f.ignore=true;assert(!dp10_q128_save_erase(tx,&f,DP10_SAVE_PHYS_START));
    f.ignore=false;f.stuck=true;assert(!dp10_q128_save_erase(tx,&f,DP10_SAVE_PHYS_START));
    return 0;
}
