/* GPL-2.0-or-later: serial diagnostic stop for early DP10 builds. */
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#define REG(a) (*(volatile uint32_t *)(uintptr_t)(a))
static void out(const char *s){while(*s){unsigned n=1000000;while(!(REG(0x1403007cu)&2u)&&--n){}if(!n)return;REG(0x14030000u)=(uint8_t)*s++;}}
void I_Error(char *message,...){
    char text[128];va_list ap;va_start(ap,message);vsnprintf(text,sizeof text,message,ap);va_end(ap);
    out("\r\nDOOM ERROR: ");out(text);out("\r\n");for(;;){}
}
void dmc_fatal(const char *message){out("\r\nDOOM FATAL: ");out(message);out("\r\n");for(;;){}}
void I_Quit(void){out("\r\nDOOM EXIT: POWER CYCLE\r\n");for(;;){}}

static void hex(uint32_t v){
    const char *digits="0123456789ABCDEF";char str[9];
    for(unsigned i=0;i<8;++i)str[i]=digits[(v>>(28-4*i))&15u];
    str[8]=0;out(str);
}
void dp10_nor_report(uint32_t offset,uint32_t length,uint32_t reason){
    out("\r\nNOR READ offset=");hex(offset);out(" length=");hex(length);
    out(" reason=");hex(reason);out("\r\n");
}
