/* Read-only SPI NOR command comparison; never sends program, erase or WREN. */
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../flash-cache/flash_cache.h"
void *memset(void *d,int c,size_t n){uint8_t *x=d;while(n--)*x++=(uint8_t)c;return d;}
void *memcpy(void *d,const void *s,size_t n){uint8_t *x=d;const uint8_t *y=s;while(n--)*x++=*y++;return d;}
#define R(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define A 0x14020000u
#define SSI 0x140a0000u
static void out(const char *s){while(*s){unsigned n=1000000;while(!(R(0x1403007c)&2)&&--n){}if(!n)return;R(0x14030000)=(uint8_t)*s++;}}
static void hex8(uint8_t v){const char *h="0123456789ABCDEF";char s[3]={h[v>>4],h[v&15],0};out(s);}
static void hex32(uint32_t v){for(int i=24;i>=0;i-=8)hex8((uint8_t)(v>>i));}
static bool waitreg(uint32_t mask,uint32_t want){unsigned n=1000000;while((R(SSI+0x28)&mask)!=want && --n){}return n!=0;}
static bool xfer(uint8_t in,uint8_t *outbyte){if(!waitreg(2,2))return false;R(SSI+0x60)=in;if(!waitreg(4,4)||!waitreg(1,0))return false;*outbyte=(uint8_t)R(SSI+0x60);return true;}
static bool command(uint8_t op,uint32_t address,uint8_t *buf,unsigned count){
 uint8_t discard; bool ok=true;R(SSI+0x10)=1;R(A)&=~(1u<<18);
 ok=xfer(op,&discard);
 if(op==3||op==0x0b){ok=ok&&xfer(address>>16,&discard)&&xfer(address>>8,&discard)&&xfer(address,&discard);if(op==0x0b)ok=ok&&xfer(0xff,&discard);}
 for(unsigned i=0;i<count&&ok;i++)ok=xfer(0xff,&buf[i]);
 R(A)|=1u<<18;R(SSI+0x10)=0;return ok;
}
static unsigned reads;
static bool read_flash(void *ctx,uint32_t offset,uint8_t *buf,size_t count) {
 (void)ctx; ++reads; return command(3,0x720000u+offset,buf,count);
}
static bool test(void) {
 flash_cache_t cache; uint8_t actual[100],expected[100];
 reads=0; flash_cache_init(&cache,read_flash,0,4096);
 const unsigned offsets[]={0,60,255,2000,3980,60};
 for(unsigned i=0;i<sizeof(offsets)/sizeof(offsets[0]);++i){
  if(!command(3,0x720000u+offsets[i],expected,100))return false;
  if(!flash_cache_read(&cache,offsets[i],actual,100))return false;
  for(unsigned j=0;j<100;++j)if(actual[j]!=expected[j])return false;
 }
 if(!flash_cache_read(&cache,60,actual,10))return false;
 unsigned before=reads;
 if(!flash_cache_read(&cache,60,actual,10)||reads!=before)return false;
 if(flash_cache_read(&cache,4090,actual,10))return false;
 out("CACHE TEST PASS; FLASH LINE READS=");hex32(reads);out("\r\n");return true;
}
void diag_main(void){
 out("\r\nDP10 CACHE TEST BEGIN\r\n");
 R(0x1100002c)=0xffffffffu;
 R(0x1400001c)=4;R(0x14000014)=0xffffffffu;R(0x1400001c)=5;
 R(A)|=1u<<18;R(A+4)|=1u<<18;R(0x11000038)&=~(0x3fu<<3);
 R(SSI+8)=0;R(SSI)=7;R(SSI+4)=0;R(SSI+0x14)=8;R(SSI+0x18)=0;R(SSI+0x1c)=0;R(SSI+0x2c)=0;R(SSI+0x4c)=0;R(SSI+0x10)=0;R(SSI+8)=1;
 if(!test())out("CACHE TEST FAIL\r\n");
 out("DP10 CACHE TEST END\r\n");for(;;){}
}
