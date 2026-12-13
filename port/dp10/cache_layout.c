/* GPL-2.0-or-later: bounds check for compact engine cache placement. */
#include "cache_layout.h"
bool dp10_cache_plan(uintptr_t frame_end,uintptr_t ram_end,uint32_t arena_bytes,uint32_t record_bytes,uint32_t flat_bytes,dp10_cache_layout *out) {
    if(!out || frame_end>ram_end || (uintptr_t)arena_bytes>ram_end-frame_end)return false;
    uintptr_t arena=ram_end-arena_bytes;
    if((uintptr_t)record_bytes>arena-frame_end)return false;
    uintptr_t after_records=frame_end+record_bytes;
    if((uintptr_t)flat_bytes>arena-after_records)return false;
    out->cache_begin=frame_end;out->cache_end=after_records+flat_bytes;
    out->arena_begin=arena;out->arena_end=ram_end;return true;
}
