/* GPL-2.0-or-later: ADC2 with the DP10 RadioFoundry board's measured scale. */
#include <stdint.h>
#define R(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define ADC 0x140d0000u
uint32_t dp10_battery_scale(uint32_t raw){
    if(!raw || raw>1023u)return 0;
    return (raw*9713u+500u)/1000u+13u;
}
uint32_t dp10_battery_mv(void){
    const uint32_t bit=4u;
    R(ADC)=0;R(ADC+0x24)=bit;R(ADC+8)=0x10000u|bit;
    R(ADC+0x28)=0xa20u;R(ADC+0x0c)=bit;R(ADC+0x14)=1;
    unsigned n=200000;while(!(R(ADC+0x0c)&bit)&&--n){}
    uint32_t raw=n?(R(ADC+0x34)&0x3ffu):0;
    R(ADC+0x0c)=bit;
    return dp10_battery_scale(raw);
}
