/* GPL-2.0-or-later: polled 320x240 engine pump scaled to the DP10 panel. */
#include "display_pump.h"
#include "lcd.h"
#include <stddef.h>
void dmc_fatal(const char *message);
#define OUT_W 160u
#define OUT_H 128u
#define IN_W 320u
#define IN_H 240u
uint16_t pump_lut[256];
volatile struct pump_stats pump_stats;
static uint8_t framebuffer[OUT_W*OUT_H];
static uint8_t menu_background[OUT_W*OUT_H];
static dp10_display_row output_row;
static void *output_context;
static unsigned x_current,x_end,y_first,y_last,repeats;
static bool opened,center_pages,full_redraw,fps_enabled,battery_enabled,menu_snapshot;
static unsigned fps_value,battery_tenths;
static int source_y(unsigned y) {return (int)(y*IN_H/OUT_H)-(center_pages?20:0);}
void dp10_pump_configure(dp10_display_row row,void *context) {
    output_row=row; output_context=context; opened=false;center_pages=false;full_redraw=false;fps_enabled=false;battery_enabled=false;menu_snapshot=false;fps_value=0;battery_tenths=0;
    for(unsigned i=0;i<OUT_W*OUT_H;++i)framebuffer[i]=0;
}
void dp10_pump_menu_reset(void){menu_snapshot=false;}
void dp10_pump_menu_background(uint8_t *out,int x0,int x1,int y0,int h){
    if(!menu_snapshot){
        for(unsigned i=0;i<OUT_W*OUT_H;++i)menu_background[i]=framebuffer[i];
        menu_snapshot=true;
    }
    for(int x=x0;x<=x1;++x){
        for(int y=y0;y<y0+h;++y){
            int translated=y+(center_pages?20:0);
            unsigned dy=translated>=0?(unsigned)(translated*OUT_H+IN_H-1)/IN_H:OUT_H;
            *out++=(x>=0 && x<(int)IN_W && dy<OUT_H)?menu_background[dy*OUT_W+(unsigned)x/2]:0;
        }
    }
}
void dp10_pump_center_pages(bool enabled) {
    if(opened){dmc_fatal("display mode change while open");return;}
    if(center_pages==enabled)return;
    center_pages=enabled;full_redraw=true;
    for(unsigned i=0;i<OUT_W*OUT_H;++i)framebuffer[i]=0;
}
void dp10_pump_set_fps(bool enabled,unsigned fps) {
    fps_enabled=enabled;fps_value=fps>99?99:fps;
}
void dp10_pump_set_battery(bool enabled,unsigned mv) {
    battery_enabled=enabled && mv && mv<9950u;
    battery_tenths=(mv+50u)/100u;
}
static const uint8_t digit[10][7]={
      {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},
      {14,17,1,2,4,8,31},{30,1,1,14,1,1,30},
      {2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
      {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},
      {14,17,17,14,17,17,14},{14,17,17,15,1,1,14}
};
static void fps_row(uint16_t *row,unsigned y) {
    if(!fps_enabled || y>=9)return;
    for(unsigned x=145;x<160;++x)row[x]=0;
    if(y==0 || y==8)return;
    unsigned digits[2]={fps_value/10,fps_value%10};
    for(unsigned c=0;c<2;++c)for(unsigned x=0;x<5;++x)
        if(digit[digits[c]][y-1]&(16u>>x))row[146+c*6+x]=0xffff;
}
static void battery_row(uint16_t *row,unsigned y) {
    static const uint8_t v[7]={17,17,17,17,17,10,4};
    if(!battery_enabled || y>=9)return;
    for(unsigned x=0;x<23;++x)row[x]=0;
    if(y==0 || y==8)return;
    for(unsigned x=0;x<5;++x){
        if(digit[battery_tenths/10u][y-1]&(16u>>x))row[1+x]=0xffff;
        if(digit[battery_tenths%10u][y-1]&(16u>>x))row[10+x]=0xffff;
        if(v[y-1]&(16u>>x))row[16+x]=0xffff;
    }
    if(y==7)row[8]=0xffff;
}
void pump_begin(int x0,int x1,int y0,int y1,int flags) {
    if(opened || !output_row || x0<0 || x1<x0 || x1>=(int)IN_W || y0<0 || y1<y0 || y1>=(int)IN_H || (flags & ~PUMP_DOUBLE)) {
        dmc_fatal("invalid display window");return;
    }
    x_current=(unsigned)x0; x_end=(unsigned)x1; y_first=(unsigned)y0; y_last=(unsigned)y1;
    repeats=(flags&PUMP_DOUBLE)?2u:1u;opened=true;
}
void pump_submit(const uint8_t *cols,int ncols) {
    if(!opened || ncols<0 || (ncols && !cols) || (unsigned)ncols > (x_end+1u-x_current)/repeats) {
        dmc_fatal("invalid display submission");return;
    }
    unsigned h=y_last-y_first+1u;
    for(int c=0;c<ncols;++c) {
        for(unsigned r=0;r<repeats;++r) {
            unsigned sx=x_current++;
            if((sx&1u)==0) {
                unsigned dx=sx/2;
                for(unsigned y=0;y<OUT_H;++y) {
                    int sy=source_y(y);
                    if(sy>=(int)y_first && sy<=(int)y_last)framebuffer[y*OUT_W+dx]=cols[(unsigned)sy-y_first];
                }
            }
        }
        cols+=h;
    }
}
void pump_sync(int max) {(void)max;}
int pump_pending(void) {return 0;}
void pump_end(void) {
    if(!opened)return;
    uint16_t row[OUT_W]; opened=false;
    for(unsigned y=0;y<OUT_H;++y) {
        int sy=source_y(y);
        if(!full_redraw && (sy<(int)y_first || sy>(int)y_last))continue;
        for(unsigned x=0;x<OUT_W;++x)row[x]=pump_lut[framebuffer[y*OUT_W+x]];
        fps_row(row,y);
        battery_row(row,y);
        if(!output_row(output_context,y,row,OUT_W)){dmc_fatal("display output failed");return;}
    }
    full_redraw=false;
}
