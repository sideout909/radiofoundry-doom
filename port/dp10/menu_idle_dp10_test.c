#include "menu_idle_dp10.h"
#include <assert.h>
int main(void){
    dp10_menu_idle s={0};
    assert(!dp10_menu_idle_expired(&s,true,100,1));
    assert(!dp10_menu_idle_expired(&s,true,10099,1));
    assert(!dp10_menu_idle_expired(&s,true,10100,2));
    assert(!dp10_menu_idle_expired(&s,true,20099,2));
    assert(dp10_menu_idle_expired(&s,true,20100,2));
    assert(!dp10_menu_idle_expired(&s,false,20101,2));
    assert(!dp10_menu_idle_expired(&s,true,0xfffffff0u,2));
    assert(dp10_menu_idle_expired(&s,true,0x00002700u,2));
    return 0;
}
