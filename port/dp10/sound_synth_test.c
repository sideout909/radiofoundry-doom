#include "sound_synth.h"
#include <assert.h>
int main(void){uint8_t notes[]={0,40};int16_t out[116];dp10_synth s;
 dp10_synth_start(&s,notes,2);assert(!dp10_synth_fill(&s,out,116));
 for(unsigned i=0;i<57;++i)assert(out[i]==0);
 int nonzero=0;for(unsigned i=58;i<114;++i)nonzero|=out[i]!=0;assert(nonzero);
 assert(out[115]==0);return 0;}
