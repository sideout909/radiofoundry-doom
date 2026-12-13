/* GPL-2.0-or-later: bounded, verified writes to the preallocated DP10 save file. */
#include "q128_save.h"
#define SECTOR 4096u
#define PAGE 256u
#define POLLS 500000u
static bool command(dp10_q128_cmd cmd,void *ctx,uint8_t op,uint32_t addr,const uint8_t *data,size_t n){
    uint8_t bytes[4+PAGE];bytes[0]=op;bytes[1]=(uint8_t)(addr>>16);bytes[2]=(uint8_t)(addr>>8);bytes[3]=(uint8_t)addr;
    for(size_t i=0;i<n;++i)bytes[4+i]=data[i];
    return cmd(ctx,bytes,4+n,0,0);
}
static bool status(dp10_q128_cmd cmd,void *ctx,uint8_t *value){uint8_t op=5;return cmd(ctx,&op,1,value,1);}
static bool wait_ready(dp10_q128_cmd cmd,void *ctx){
    for(unsigned i=0;i<POLLS;++i){uint8_t s;if(!status(cmd,ctx,&s))return false;if(!(s&1u))return true;}
    return false;
}
static bool write_enable(dp10_q128_cmd cmd,void *ctx){
    uint8_t op=6,s;
    return wait_ready(cmd,ctx) && cmd(ctx,&op,1,0,0) && status(cmd,ctx,&s) && (s&3u)==2u;
}
static bool read_bytes(dp10_q128_cmd cmd,void *ctx,uint32_t addr,uint8_t *out,size_t n){
    uint8_t tx[4]={3,(uint8_t)(addr>>16),(uint8_t)(addr>>8),(uint8_t)addr};
    return cmd(ctx,tx,sizeof(tx),out,n);
}
static bool range(uint32_t a,size_t n){return a>=DP10_SAVE_PHYS_START && a<DP10_SAVE_PHYS_END && n && n<=DP10_SAVE_PHYS_END-a;}
bool dp10_q128_save_erase(dp10_q128_cmd cmd,void *ctx,uint32_t a){
    if(!cmd || (a%SECTOR) || !range(a,SECTOR) || !write_enable(cmd,ctx) ||
       !command(cmd,ctx,0x20,a,0,0) || !wait_ready(cmd,ctx))return false;
    uint8_t buf[64];
    for(unsigned off=0;off<SECTOR;off+=sizeof(buf)){
        if(!read_bytes(cmd,ctx,a+off,buf,sizeof(buf)))return false;
        for(unsigned i=0;i<sizeof(buf);++i)if(buf[i]!=0xff)return false;
    }
    return true;
}
bool dp10_q128_save_program(dp10_q128_cmd cmd,void *ctx,uint32_t a,const uint8_t *data,size_t n){
    if(!cmd || !data || !range(a,n))return false;
    while(n){
        size_t k=PAGE-(a%PAGE);if(k>n)k=n;
        uint8_t before[PAGE];
        if(!read_bytes(cmd,ctx,a,before,k))return false;
        for(size_t i=0;i<k;++i)if((before[i]&data[i])!=data[i])return false;
        if(!write_enable(cmd,ctx) || !command(cmd,ctx,0x02,a,data,k) || !wait_ready(cmd,ctx) ||
           !read_bytes(cmd,ctx,a,before,k))return false;
        for(size_t i=0;i<k;++i)if(before[i]!=data[i])return false;
        a+=(uint32_t)k;data+=k;n-=k;
    }
    return true;
}
