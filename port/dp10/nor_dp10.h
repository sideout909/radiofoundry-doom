#ifndef DP10_NOR_H
#define DP10_NOR_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Reader addresses are physical Q128 offsets. Configure before use. */
typedef bool (*dp10_nor_reader)(void *context, uint32_t address, uint8_t *dst, size_t count);
bool dp10_nor_configure(dp10_nor_reader reader, void *context, uint32_t base);
#endif
