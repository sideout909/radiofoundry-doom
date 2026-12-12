/* Read-only SPI NOR command comparison; never sends program, erase or WREN. */
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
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
static void bench(unsigned chunk) {
 uint8_t buf[64]; uint32_t hash=2166136261u;
 uint32_t start=R(0x14000018u);
 for(unsigned offset=0;offset<4096;offset+=chunk) {
  if(!command(3,0x720000u+offset,buf,chunk)){out("READ TIMEOUT\r\n");return;}
  for(unsigned j=0;j<chunk;j++) hash=(hash^buf[j])*16777619u;
 }
 uint32_t elapsed=start-R(0x14000018u);
 out("CHUNK=");hex32(chunk);out(" TICKS=");hex32(elapsed);out(" HASH=");hex32(hash);out("\r\n");
}
void diag_main(void){
 out("\r\nDP10 FLASH SPEED BEGIN\r\n");
 R(0x1100002c)=0xffffffffu;
 R(0x1400001c)=4;R(0x14000014)=0xffffffffu;R(0x1400001c)=5;
 R(A)|=1u<<18;R(A+4)|=1u<<18;R(0x11000038)&=~(0x3fu<<3);
 R(SSI+8)=0;R(SSI)=7;R(SSI+4)=0;R(SSI+0x14)=8;R(SSI+0x18)=0;R(SSI+0x1c)=0;R(SSI+0x2c)=0;R(SSI+0x4c)=0;R(SSI+0x10)=0;R(SSI+8)=1;
 bench(16);bench(64);
 out("DP10 FLASH SPEED END\r\n");for(;;){}
}
