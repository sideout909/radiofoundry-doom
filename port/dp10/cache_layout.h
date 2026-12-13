#ifndef DP10_CACHE_LAYOUT_H
#define DP10_CACHE_LAYOUT_H
#include <stdbool.h>
#include <stdint.h>
/* Calculate cache and arena extents in an already validated RAM interval. */
typedef struct {uintptr_t cache_begin,cache_end,arena_begin,arena_end;} dp10_cache_layout;
bool dp10_cache_plan(uintptr_t frame_end,uintptr_t ram_end,uint32_t arena_bytes,uint32_t record_bytes,uint32_t flat_bytes,dp10_cache_layout *out);
#endif
