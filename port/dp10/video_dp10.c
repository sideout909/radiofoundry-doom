/* GPL-2.0-or-later: basic engine video hooks for the synchronous DP10 pump. */
#include "i_video.h"
#include "fetch.h"
#include "lcd.h"
#include "r_strip.h"
#include "doomstat.h"
#include "display_pump.h"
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
void I_FinishUpdate(void){R_PumpIdle();}
