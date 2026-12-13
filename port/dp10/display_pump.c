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
static dp10_display_row output_row;
static void *output_context;
static unsigned x_current,x_end,y_first,y_last,repeats;
static bool opened,center_pages,full_redraw;
static int source_y(unsigned y) {return (int)(y*IN_H/OUT_H)-(center_pages?20:0);}
void dp10_pump_configure(dp10_display_row row,void *context) {
    output_row=row; output_context=context; opened=false;center_pages=false;full_redraw=false;
    for(unsigned i=0;i<OUT_W*OUT_H;++i)framebuffer[i]=0;
}
void dp10_pump_center_pages(bool enabled) {
    if(opened){dmc_fatal("display mode change while open");return;}
    if(center_pages==enabled)return;
    center_pages=enabled;full_redraw=true;
    for(unsigned i=0;i<OUT_W*OUT_H;++i)framebuffer[i]=0;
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
        if(!output_row(output_context,y,row,OUT_W)){dmc_fatal("display output failed");return;}
    }
    full_redraw=false;
}
