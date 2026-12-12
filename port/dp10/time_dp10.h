#ifndef DP10_TIME_H
#define DP10_TIME_H
#include <stdint.h>
typedef struct {uint32_t previous, remainder, millis;} dp10_time;
void dp10_time_init(dp10_time *clock,uint32_t counter);
uint32_t dp10_time_sample(dp10_time *clock,uint32_t counter);
#endif
