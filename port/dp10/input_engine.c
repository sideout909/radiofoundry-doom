/* GPL-2.0-or-later: deliver DP10 key transitions to the Doom responder chain. */
#include "input_engine.h"
#include "input_dp10.h"
#include "d_event.h"
#include "d_main.h"
#include "doomstat.h"
static dp10_keys keys;
static void post(void *ctx,int code,bool pressed) {
    (void)ctx;
    event_t e={.type=pressed?ev_keydown:ev_keyup,.data1=code,.data2=0,.data3=0};
    D_PostEvent(&e);
    /* DMC_FW has only one usable queue slot: consume every event promptly. */
    D_ProcessEvents();
}
void dp10_engine_input_init(void){dp10_keys_init(&keys);}
void dp10_engine_input_sample(uint32_t raw){
    dp10_keys_update(&keys,raw,menuactive || gamestate!=GS_LEVEL,post,0);
}
