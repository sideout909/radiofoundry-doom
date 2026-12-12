/* GPL-2.0-or-later: 84 MHz decrementing timer to monotonic milliseconds. */
#include "time_dp10.h"
#define TICKS_PER_MS 84000u
void dp10_time_init(dp10_time *c,uint32_t counter){c->previous=counter;c->remainder=0;c->millis=0;}
uint32_t dp10_time_sample(dp10_time *c,uint32_t counter){
 uint32_t delta=c->previous-counter;c->previous=counter;
 uint64_t ticks=(uint64_t)delta+c->remainder;
 c->millis+=(uint32_t)(ticks/TICKS_PER_MS);c->remainder=(uint32_t)(ticks%TICKS_PER_MS);
 return c->millis;
}
