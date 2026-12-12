#include "wad_flash.h"
static flash_cache_t cache;
static bool configured, opened;
static wad_file_t wad;
void dp10_wad_configure(flash_read_fn reader, void *context, uint32_t size)
{
    flash_cache_init(&cache, reader, context, size);
    configured = reader != 0;
    opened = false;
}
static wad_file_t *open_wad(const char *path)
{
    if (!configured || opened) return 0;
    wad.file_class = &dp10_wad_file_class;
    wad.mapped = 0;
    wad.length = cache.size;
    wad.path = path;
    opened = true;
    return &wad;
}
static void close_wad(wad_file_t *file)
{
    if (file == &wad) opened = false;
}
static size_t read_wad(wad_file_t *file, unsigned int offset, void *out, size_t n)
{
    if (!opened || file != &wad || offset > cache.size) return 0;
    if (n > cache.size - offset) n = cache.size - offset;
    return flash_cache_read(&cache, offset, out, n) ? n : 0;
}
wad_file_class_t dp10_wad_file_class = { open_wad, close_wad, read_wad };
