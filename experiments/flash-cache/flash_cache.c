#include "flash_cache.h"
#include <string.h>
void flash_cache_init(flash_cache_t *cache, flash_read_fn read, void *context, uint32_t size)
{
    cache->read = read; cache->context = context; cache->size = size;
    memset(cache->valid, 0, sizeof(cache->valid));
}
bool flash_cache_read(flash_cache_t *cache, uint32_t offset, void *out, size_t count)
{
    uint8_t *dst = out;
    if (!cache->read || offset > cache->size || count > cache->size - offset || (count && !dst)) return false;
    while (count) {
        uint32_t base = offset & ~(FLASH_CACHE_LINE - 1u);
        unsigned slot = (base / FLASH_CACHE_LINE) % FLASH_CACHE_SLOTS;
        size_t within = offset - base;
        size_t amount = FLASH_CACHE_LINE - within;
        if (amount > count) amount = count;
        if (!cache->valid[slot] || cache->tags[slot] != base) {
            size_t n = cache->size - base;
            if (n > FLASH_CACHE_LINE) n = FLASH_CACHE_LINE;
            cache->valid[slot] = 0;
            if (!cache->read(cache->context, base, cache->data[slot], n)) return false;
            cache->tags[slot] = base;
            cache->valid[slot] = 1;
        }
        memcpy(dst, cache->data[slot] + within, amount);
        offset += amount; dst += amount; count -= amount;
    }
    return true;
}
