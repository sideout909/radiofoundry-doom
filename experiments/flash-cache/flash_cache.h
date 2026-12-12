#ifndef DP10_FLASH_CACHE_H
#define DP10_FLASH_CACHE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define FLASH_CACHE_LINE 64u
#define FLASH_CACHE_SLOTS 4u
/* Reader must fill exactly count bytes and return false on failure. */
typedef bool (*flash_read_fn)(void *context, uint32_t offset, uint8_t *out, size_t count);
typedef struct {
    flash_read_fn read;
    void *context;
    uint32_t size;
    uint32_t tags[FLASH_CACHE_SLOTS];
    uint8_t valid[FLASH_CACHE_SLOTS];
    uint8_t data[FLASH_CACHE_SLOTS][FLASH_CACHE_LINE];
} flash_cache_t;
void flash_cache_init(flash_cache_t *cache, flash_read_fn read, void *context, uint32_t size);
bool flash_cache_read(flash_cache_t *cache, uint32_t offset, void *out, size_t count);
#endif
