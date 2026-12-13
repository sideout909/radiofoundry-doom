/* GPL-2.0-or-later: retain title artwork under the compact engine's menu. */
#include "doomdef.h"
#include "doomstat.h"
#include "m_menu.h"
#include "lcd.h"
#include "r_strip.h"
#include "display_pump.h"
void dp10_original_band_compose(int x0,int x1,int lcdy,int y0,int h,void (*draw)(void));
void R_BandCompose(int x0,int x1,int lcdy,int y0,int h,void (*draw)(void)){
    if(gamestate!=GS_DEMOSCREEN || !menuactive || !draw){
        dp10_original_band_compose(x0,x1,lcdy,y0,h,draw);
        return;
    }
    R_PumpWindow(x0,x1,lcdy,lcdy+h-1,0);
    for(int a=x0;a<=x1;){
        int bytes;uint8_t *buf=R_BandBuffer(&bytes);
        int b=a+bytes/h-1;if(b>x1)b=x1;
        dp10_pump_menu_background(buf,a,b,y0,h);
        r_bandwin.buf=buf;r_bandwin.x0=a;r_bandwin.x1=b;r_bandwin.y0=y0;r_bandwin.h=h;
        r_bandwin.cx0=a;r_bandwin.cx1=b;r_bandwin.cy0=y0;r_bandwin.cy1=y0+h-1;
        r_bandmode=BAND_COMPOSE;draw();r_bandmode=BAND_OFF;
        pump_submit(buf,b-a+1);a=b+1;
    }
}
