#ifndef DP10_DISPLAY_PUMP_H
#define DP10_DISPLAY_PUMP_H
#include <stdbool.h>
#include <stdint.h>
/* Called on pump_end with one RGB565 row at a time. */
typedef bool (*dp10_display_row)(void *ctx,unsigned y,const uint16_t *pixels,unsigned count);
void dp10_pump_configure(dp10_display_row row,void *context);
#endif
