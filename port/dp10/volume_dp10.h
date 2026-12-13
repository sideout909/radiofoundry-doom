#ifndef DP10_VOLUME_H
#define DP10_VOLUME_H
#include <stdint.h>
/* ADC1's observed knob range is approximately 0..511. */
int16_t dp10_volume_scale(int16_t sample,uint32_t raw);
#endif
