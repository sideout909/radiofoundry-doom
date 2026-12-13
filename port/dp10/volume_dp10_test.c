#include "volume_dp10.h"
#include <assert.h>
int main(void){assert(dp10_volume_scale(1024,0)==0);assert(dp10_volume_scale(1024,511)==1024);
 assert(dp10_volume_scale(-1024,511)==-1024);assert(dp10_volume_scale(1024,1023)==1024);
 assert(dp10_volume_scale(1024,255)==510);assert(dp10_volume_scale(-1024,255)==-510);return 0;}
