/* GPL-2.0-or-later: output adapter for the DP10 display pump. */
#include "display_st7735.h"
bool dp10_st7735_row(void *context,unsigned y,const uint16_t *pixels,unsigned count)
{
    const st7735_t *p=context;
    if(!p || !p->bus || !pixels || count!=160 || p->width!=160 || p->height!=128 || y>=128)return false;
    const st7735_bus_t *b=p->bus;
    if(!b->begin || !b->end || !b->cmd || !b->data || !b->pixels)return false;
    unsigned x0=p->col_offset,x1=x0+159,yy=p->row_offset+y;
    if(x1>65535u || yy>65535u)return false;
    uint8_t xs[]={(uint8_t)(x0>>8),(uint8_t)x0,(uint8_t)(x1>>8),(uint8_t)x1};
    uint8_t ys[]={(uint8_t)(yy>>8),(uint8_t)yy,(uint8_t)(yy>>8),(uint8_t)yy};
    b->begin();b->cmd(0x2a);b->data(xs,4);b->cmd(0x2b);b->data(ys,4);b->cmd(0x2c);
    b->pixels(pixels,count,false);b->end();return true;
}
