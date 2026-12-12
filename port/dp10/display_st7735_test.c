#include "display_st7735.h"
#include <assert.h>
static unsigned cmds,bytes,pixels_count,begun,ended;
static void begin(void){++begun;} static void end(void){++ended;}
static void cmd(uint8_t c){(void)c;++cmds;} static void data(const uint8_t *p,uint32_t n){(void)p;bytes+=n;}
static void pix(const uint16_t *p,uint32_t n,bool swap){(void)p;assert(!swap);pixels_count+=n;}
int main(void){
 st7735_bus_t bus={.begin=begin,.end=end,.cmd=cmd,.data=data,.pixels=pix};
 st7735_t panel={.bus=&bus,.width=160,.height=128};uint16_t row[160]={0};
 assert(dp10_st7735_row(&panel,127,row,160));assert(begun==1&&ended==1&&cmds==3&&bytes==8&&pixels_count==160);
 assert(!dp10_st7735_row(&panel,128,row,160));assert(!dp10_st7735_row(&panel,0,row,159));return 0;
}
