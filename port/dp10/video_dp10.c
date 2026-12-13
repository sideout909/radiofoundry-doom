/* GPL-2.0-or-later: basic engine video hooks for the synchronous DP10 pump. */
#include "i_video.h"
#include "fetch.h"
#include "lcd.h"
#include "r_strip.h"
#include "doomstat.h"
#include "m_menu.h"
#include "display_pump.h"
#include "i_timer.h"
#include <stdint.h>
uint32_t dp10_battery_mv(void);
byte *I_VideoBuffer;
void I_InitGraphics(void){}
void I_StartFrame(void){
    static int old_mode=-1;
    int mode=gamestate!=GS_LEVEL;
    if(mode!=old_mode){
        R_PaletteChanged(); /* end any pending window and invalidate frontend hashes */
        dp10_pump_center_pages(mode!=0);
        old_mode=mode;
    }
}
void I_UpdateNoBlit(void){}
void I_SetPalette(int palette){R_PaletteChanged();pal_read(palette,pump_lut);}
/* Frontend and HUD can leave a pump window open after their last strip. */
void I_FinishUpdate(void){
    static uint32_t started,frames;static int initialized;
    R_PumpIdle();
    if(!menuactive)dp10_pump_menu_reset();
    uint32_t now=(uint32_t)I_GetTimeMS();
    if(!initialized){started=now;initialized=1;}
    ++frames;
    uint32_t elapsed=now-started;
    if(elapsed>=1000u){
        unsigned fps=(unsigned)((uint64_t)frames*1000u/elapsed);
        dp10_pump_set_fps(gamestate==GS_LEVEL,fps);
        dp10_pump_set_battery(gamestate==GS_LEVEL,gamestate==GS_LEVEL?dp10_battery_mv():0);
        frames=0;started=now;
    }
    if(gamestate!=GS_LEVEL){dp10_pump_set_fps(false,0);dp10_pump_set_battery(false,0);}
}
