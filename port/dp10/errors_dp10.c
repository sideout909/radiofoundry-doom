/* GPL-2.0-or-later: serial diagnostic stop for early DP10 builds. */
#include <stdint.h>
#define REG(a) (*(volatile uint32_t *)(uintptr_t)(a))
static void out(const char *s){while(*s){unsigned n=1000000;while(!(REG(0x1403007cu)&2u)&&--n){}if(!n)return;REG(0x14030000u)=(uint8_t)*s++;}}
void I_Error(char *message,...){out("\r\nDOOM ERROR: ");out(message);out("\r\n");for(;;){}}
void dmc_fatal(const char *message){out("\r\nDOOM FATAL: ");out(message);out("\r\n");for(;;){}}
void I_Quit(void){out("\r\nDOOM EXIT: POWER CYCLE\r\n");for(;;){}}
