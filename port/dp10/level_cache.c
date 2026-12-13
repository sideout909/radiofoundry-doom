/* GPL-2.0-or-later: place DMC map caches between frame workspace and level arena. */
#include "cache_layout.h"
#include "cache.h"
#include "fetch.h"
#include "rec.h"
#include "r_strip.h"
#include "i_system.h"
#include <stdint.h>
extern uint8_t __ram_end[];
void dmc_place_caches(void) {
    uint8_t *frame_end=R_FrameSetup();
    uint32_t slots=M.plan.k;
    dp10_cache_layout plan;
    if(slots>UINT32_MAX/DMC_FLAT_SIZE ||
       !dp10_cache_plan((uintptr_t)frame_end,(uintptr_t)__ram_end,M.plan.arena_bytes,
                        RC_BYTES,slots*DMC_FLAT_SIZE,&plan)) {
        I_Error("DP10 cache and level arena overlap");return;
    }
    rc_place((void *)plan.cache_begin);
    flat_place(slots?(void *)(plan.cache_begin+RC_BYTES):0);
}
