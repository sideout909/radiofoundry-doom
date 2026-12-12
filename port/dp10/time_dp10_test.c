#include "time_dp10.h"
#include <assert.h>
int main(void){dp10_time t;dp10_time_init(&t,100000);
 assert(dp10_time_sample(&t,58000)==0);assert(dp10_time_sample(&t,16000)==1);
 assert(dp10_time_sample(&t,16000u-42000u)==1);assert(dp10_time_sample(&t,16000u-168000u)==3);
 dp10_time_init(&t,0);assert(dp10_time_sample(&t,0u-84000000u)==1000);return 0;}
