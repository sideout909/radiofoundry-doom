#ifndef DP10_TITLE_STREAM_H
#define DP10_TITLE_STREAM_H
#include "../flash-cache/flash_cache.h"
/* Output exactly 80 indexed pixels for each of 64 rows. */
typedef bool (*title_row_fn)(void *ctx, unsigned y, const uint8_t *row);
bool title_stream_draw(flash_cache_t *cache, uint32_t patch, uint32_t length, uint8_t workspace[5120], title_row_fn row, void *ctx);
#endif
