#include <assert.h>
#include <stdint.h>
uint32_t dp10_battery_scale(uint32_t raw);
int main(void){
    assert(dp10_battery_scale(0)==0);
    assert(dp10_battery_scale(1024)==0);
    assert(dp10_battery_scale(800)==7783);
    assert(dp10_battery_scale(1023)==9949);
    return 0;
}
