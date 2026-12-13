/* GPL-2.0-or-later; tone periods from DMC100-Doom platform/buzzer.c. */
#include "sound_synth.h"
#include <stddef.h>
#define P(d) (d)
#define P8(a, b, c, d, e, f, g, h) P(a), P(b), P(c), P(d), P(e), P(f), P(g), P(h)
static const uint16_t pit_divisor[128] = {
    0,
    P(6818), P(6628), P(6449), P(6279), P(6087), P(5906), P(5736),
    P8(5575, 5423, 5279, 5120, 4971, 4830, 4697, 4554),
    P8(4435, 4307, 4186, 4058, 3950, 3836, 3728, 3615),
    P8(3519, 3418, 3323, 3224, 3131, 3043, 2960, 2875),
    P8(2794, 2711, 2633, 2560, 2485, 2415, 2348, 2281),
    P8(2213, 2153, 2089, 2032, 1975, 1918, 1864, 1810),
    P8(1757, 1709, 1659, 1612, 1565, 1521, 1478, 1435),
    P8(1395, 1355, 1316, 1280, 1242, 1207, 1173, 1140),
    P8(1107, 1075, 1045, 1015, 986, 959, 931, 905),
    P8(879, 854, 829, 806, 783, 760, 739, 718),
    P8(697, 677, 658, 640, 621, 604, 586, 570),
    P8(553, 538, 522, 507, 493, 479, 465, 452),
    P8(439, 427, 415, 403, 391, 380, 369, 359),
    P8(348, 339, 329, 319, 310, 302, 293, 285),
    P8(276, 269, 261, 253, 246, 239, 232, 226),
    P8(219, 213, 207, 201, 195, 190, 184, 179),
};

void dp10_synth_start(dp10_synth *s,const uint8_t *tones,unsigned count) {
    s->tones=tones;s->count=count;s->index=0;s->time=0;s->phase=0;s->current=255;s->step=0;
}
bool dp10_synth_fill(dp10_synth *s,int16_t *out,unsigned count) {
    for(unsigned i=0;i<count;++i) {
        if(s->index>=s->count){out[i]=0;continue;}
        uint8_t note=s->tones[s->index];
        if(note!=s->current){
            s->current=note;
            uint32_t divisor=note<128 ? pit_divisor[note] : 0;
            s->step=divisor?(uint32_t)(((uint64_t)1193181u<<16)/(divisor*8000u)):0;
        }
        s->phase=(s->phase+s->step)&0xffffu;
        out[i]=s->step ? ((s->phase&0x8000u)?1024:-1024) : 0;
        s->time+=140u;
        if(s->time>=8000u){s->time-=8000u;++s->index;}
    }
    return s->index<s->count;
}
