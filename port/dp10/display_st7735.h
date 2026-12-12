#ifndef DP10_DISPLAY_ST7735_H
#define DP10_DISPLAY_ST7735_H
#include "st7735.h"
#include <stdbool.h>
#include <stdint.h>
bool dp10_st7735_row(void *context,unsigned y,const uint16_t *pixels,unsigned count);
#endif
