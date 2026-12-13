/* GPL-2.0-or-later: ADC1-controlled PCM gain. */
#include "volume_dp10.h"
int16_t dp10_volume_scale(int16_t sample,uint32_t raw){
 if(raw>511u)raw=511u;
 return (int16_t)((int32_t)sample*(int32_t)raw/511);
}
