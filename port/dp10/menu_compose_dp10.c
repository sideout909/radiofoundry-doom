/* GPL-2.0-or-later: show title menus on a clear, readable black screen. */
#include "doomdef.h"
#include "doomstat.h"
#include "m_menu.h"
#include "lcd.h"
#include "r_strip.h"
#include "display_pump.h"
void dp10_original_band_compose(int x0,int x1,int lcdy,int y0,int h,void (*draw)(void));
void R_BandCompose(int x0,int x1,int lcdy,int y0,int h,void (*draw)(void)){
    if(gamestate==GS_DEMOSCREEN && menuactive && draw){
        R_PumpIdle();
        dp10_pump_menu_blank();
    }
    dp10_original_band_compose(x0,x1,lcdy,y0,h,draw);
}
