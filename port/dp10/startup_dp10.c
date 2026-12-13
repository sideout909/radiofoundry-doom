/* GPL-2.0-or-later: candidate startup; do not install without layout review. */
#include <stdint.h>
#include "platform.h"
#include "board_dp10.h"
#define UART_FMT_RD(base, off) REG32((base) + (off))
#define UART_FMT_WR(base, off, value) (REG32((base) + (off)) = (value))
#include "uart_format.h"
#include "i_timer.h"
#include "d_main.h"
#include "cache.h"
#include "fetch.h"
extern uint8_t __data_start[],__data_end[],__data_load[];
extern uint8_t __ramfunc_start[],__ramfunc_end[],__ramfunc_load[];
extern uint8_t __bss_start[],__bss_end[],__frame_end[];
void hrc_clock_init(void);
static void copy(uint8_t *d,const uint8_t *s,uint8_t *end){while(d<end)*d++=*s++;}
static void put(const char *s){while(*s){unsigned n=1000000;while(!(REG32(UART0_BASE+0x7cu)&2u)&&--n){}if(!n)return;REG32(UART0_BASE)=(uint8_t)*s++;}}
__attribute__((noreturn)) void dp10_start(void){
    for(uint8_t *p=__bss_start;p<__bss_end;++p)*p=0;
    copy(__data_start,__data_load,__data_end);
    copy(__ramfunc_start,__ramfunc_load,__ramfunc_end);
    REG32(GPIOB_BASE)&=~((1u<<3)|(1u<<23));REG32(GPIOB_BASE+4)|=(1u<<3)|(1u<<23);
    REG32(0x11000560u)=0;DAC_DATA_B=0;
    hrc_clock_init();
    REG32(GPIOB_BASE)&=~((1u<<3)|(1u<<23));REG32(GPIOB_BASE+4)|=(1u<<3)|(1u<<23);
    REG32(0x11000560u)=0;DAC_DATA_B=0;
    hrc_uart_format(UART0_BASE,hrc_uart_div(HRC_APB_HZ,115200u));
    put("\r\nDP10 DOOM CANDIDATE START\r\n");
    I_InitTimer();
    if(!dp10_board_init()){put("BOARD INIT FAILED\r\n");for(;;){}}
#ifdef DP10_XIP
    dp10_board_splash();
#endif
    /* Upstream sets the record cache before any title/menu asset lookup.
       The frame reservation is 4-byte aligned and cache/arena bounds are
       checked by the experimental linker script. */
    rc_place(__frame_end);
    flat_place(0);
    flat_set_slots(0);
    put("BOARD READY; STARTING ENGINE\r\n");
    D_DoomMain();
    put("ENGINE RETURNED\r\n");for(;;){}
}
