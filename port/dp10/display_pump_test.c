#include "display_pump.h"
#include "lcd.h"
#include <assert.h>
#include <stdint.h>
static unsigned failures, rows, expected_y, mode;
void dmc_fatal(const char *msg){(void)msg;failures++;}
static bool draw(void *ctx,unsigned y,const uint16_t *p,unsigned n) {
    (void)ctx;assert(n==160);assert(y==expected_y+rows++);
    if(mode==0 && y==0){assert(p[0]==7);assert(p[1]==9);assert(p[2]==0);}
    if(mode==1 && y==0){assert(p[0]==9);assert(p[1]==7);assert(p[2]==0);}
    if(mode==3 && (y==0 || y==127)) assert(p[0]==0);
    if(mode==3 && y==11) assert(p[0]==7 && p[1]==9);
    if(mode==4 && y==1) assert(p[145]==0 && p[148]==0xffff && p[152]==0xffff && p[156]==0xffff);
    if(mode==5 && y==1) assert(p[0]==0 && p[1]==0xffff && p[10]==0 && p[11]==0xffff && p[16]==0xffff);
    return true;
}
int main(void) {
    dp10_pump_configure(draw,0);pump_lut[0]=0;pump_lut[1]=7;pump_lut[2]=9;
    uint8_t cols[4*4]={1,1,1,1,0,0,0,0,2,2,2,2,0,0,0,0};
    pump_begin(0,3,0,3,0);pump_submit(cols,4);pump_end();assert(rows==3 && failures==0);
    rows=0;mode=1;uint8_t two[8]={2,2,2,2,1,1,1,1};
    pump_begin(0,3,0,3,PUMP_DOUBLE);pump_submit(two,2);pump_end();assert(rows==3&&failures==0);
    rows=0;mode=2;expected_y=64;
    pump_begin(0,3,120,123,0);pump_submit(cols,4);pump_end();assert(rows==3&&failures==0);
    rows=0;mode=3;expected_y=0;dp10_pump_center_pages(true);
    pump_begin(0,3,0,3,0);pump_submit(cols,4);pump_end();assert(rows==128&&failures==0);
    rows=0;mode=2;expected_y=0;dp10_pump_center_pages(false);
    pump_begin(0,3,0,3,0);pump_submit(cols,4);pump_end();assert(rows==128&&failures==0);
    rows=0;mode=4;expected_y=0;dp10_pump_set_fps(true,17);
    pump_begin(0,3,0,3,0);pump_submit(cols,4);pump_end();assert(rows==3&&failures==0);
    rows=0;mode=5;dp10_pump_set_battery(true,7783);
    pump_begin(0,3,0,3,0);pump_submit(cols,4);pump_end();assert(rows==3&&failures==0);
    /* The first menu composition snapshots the page, not its own later redraw. */
    dp10_pump_set_battery(false,0);dp10_pump_set_fps(false,0);
    rows=0;mode=2;dp10_pump_center_pages(true);
    pump_begin(0,3,0,3,0);pump_submit(cols,4);pump_end();assert(rows==128);
    uint8_t background[1];dp10_pump_menu_background(background,0,0,0,1);assert(background[0]==1);
    rows=0;expected_y=11;uint8_t changed[16]={2,2,2,2,0,0,0,0,2,2,2,2,0,0,0,0};
    pump_begin(0,3,0,3,0);pump_submit(changed,4);pump_end();
    dp10_pump_menu_background(background,0,0,0,1);assert(background[0]==1);
    dp10_pump_menu_reset();dp10_pump_menu_background(background,0,0,0,1);assert(background[0]==2);
    pump_begin(0,3,0,3,0);pump_submit(cols,5);assert(failures==1);
    return 0;
}
