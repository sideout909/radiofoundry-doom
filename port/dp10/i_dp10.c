/* GPL-2.0-or-later: timer and input hooks for the DP10 Doom experiment. */
#include "input_dp10.h"
#include "input_engine.h"
#include "time_dp10.h"
#include "i_timer.h"
#include <stdint.h>
#define REG(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define TIMER2 0x14000014u
static dp10_time clock_state;
static int ready;
void I_InitTimer(void) {
    /* Fast clock must already be initialized: timer expected at 84 MHz. */
    REG(TIMER2+8u)=4;REG(TIMER2)=0xffffffffu;REG(TIMER2+8u)=5;
    dp10_time_init(&clock_state,REG(TIMER2+4u));dp10_engine_input_init();ready=1;
}
int I_GetTimeMS(void) { return ready?(int)dp10_time_sample(&clock_state,REG(TIMER2+4u)):0; }
int I_GetTime(void) {
    uint32_t ms=(uint32_t)I_GetTimeMS();
    return (int)(ms/1000u*TICRATE+(ms%1000u)*TICRATE/1000u);
}
void I_Sleep(int ms) {
    if(!ready)return;
    uint32_t begin=(uint32_t)I_GetTimeMS();uint32_t duration=ms>0?(uint32_t)ms:1u;
    while((uint32_t)((uint32_t)I_GetTimeMS()-begin)<duration){}
}
void I_WaitVBL(int count) { if(count>0)I_Sleep((int)((uint32_t)count*1000u/70u)); }
void I_StartTic(void) { if(ready)dp10_engine_input_sample(dp10_key_scan()); }
