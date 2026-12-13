/* GPL-2.0-or-later: inactivity timeout for the title-screen menu. */
#include "menu_idle_dp10.h"
bool dp10_menu_idle_expired(dp10_menu_idle *s,bool active,uint32_t now,uint32_t activity){
    if(!active){s->active=false;return false;}
    if(!s->active || s->activity!=activity){s->active=true;s->last=now;s->activity=activity;return false;}
    return (uint32_t)(now-s->last)>=10000u;
}
