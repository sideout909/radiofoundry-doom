#ifndef DP10_WAD_FLASH_H
#define DP10_WAD_FLASH_H
#include "../flash-cache/flash_cache.h"
#include "w_file.h"
/* One read-only IWAD instance; configure before opening. */
void dp10_wad_configure(flash_read_fn reader, void *context, uint32_t size);
extern wad_file_class_t dp10_wad_file_class;
#endif
