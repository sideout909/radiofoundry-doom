#include "display_pump.h"
#include "lcd.h"
#include <assert.h>
#include <stdint.h>
static unsigned failures, rows;
void dmc_fatal(const char *msg){(void)msg;failures++;}
static bool draw(void *ctx,unsigned y,const uint16_t *p,unsigned n) {
    (void)ctx;assert(n==160);assert(y==rows++);
    if(y==0){assert(p[0]==7);assert(p[1]==9);assert(p[2]==0);}
    return true;
}
int main(void) {
    dp10_pump_configure(draw,0);pump_lut[0]=0;pump_lut[1]=7;pump_lut[2]=9;
    uint8_t cols[4*4]={1,1,1,1,0,0,0,0,2,2,2,2,0,0,0,0};
    pump_begin(0,3,0,3,0);pump_submit(cols,4);pump_end();assert(rows==128 && failures==0);
    pump_begin(0,3,0,3,0);pump_submit(cols,5);assert(failures==1);
    return 0;
}
