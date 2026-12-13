#ifndef DP10_DISPLAY_PUMP_H
#define DP10_DISPLAY_PUMP_H
#include <stdbool.h>
#include <stdint.h>
/* Called on pump_end with one RGB565 row at a time. */
typedef bool (*dp10_display_row)(void *ctx,unsigned y,const uint16_t *pixels,unsigned count);
void dp10_pump_configure(dp10_display_row row,void *context);
/* Center 320x200 frontend pages within the 320x240 logical display. */
void dp10_pump_center_pages(bool enabled);
/* Draw a tiny FPS readout over gameplay rows; values above 99 are capped. */
void dp10_pump_set_fps(bool enabled,unsigned fps);
/* Battery voltage in millivolts; zero means the reading is unavailable. */
void dp10_pump_set_battery(bool enabled,unsigned mv);
/* Preserve the title page under the compact engine's transparent menu. */
void dp10_pump_menu_reset(void);
void dp10_pump_menu_background(uint8_t *out,int x0,int x1,int y0,int h);
#endif
