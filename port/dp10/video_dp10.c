/* GPL-2.0-or-later: basic engine video hooks for the synchronous DP10 pump. */
#include "i_video.h"
#include "fetch.h"
#include "lcd.h"
#include "r_strip.h"
byte *I_VideoBuffer;
void I_InitGraphics(void){}
void I_StartFrame(void){}
void I_UpdateNoBlit(void){}
void I_SetPalette(int palette){R_PaletteChanged();pal_read(palette,pump_lut);}
/* Frontend and HUD can leave a pump window open after their last strip. */
void I_FinishUpdate(void){R_PumpIdle();}
