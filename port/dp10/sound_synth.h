#ifndef DP10_SOUND_SYNTH_H
#define DP10_SOUND_SYNTH_H
#include <stdbool.h>
#include <stdint.h>
typedef struct {const uint8_t *tones;unsigned count,index,time;uint32_t phase,step;uint8_t current;} dp10_synth;
void dp10_synth_start(dp10_synth *s,const uint8_t *tones,unsigned count);
bool dp10_synth_fill(dp10_synth *s,int16_t *out,unsigned count);
#endif
