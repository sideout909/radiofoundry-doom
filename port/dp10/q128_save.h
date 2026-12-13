#ifndef DP10_Q128_SAVE_H
#define DP10_Q128_SAVE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define DP10_SAVE_PHYS_START 0xbd9000u
#define DP10_SAVE_PHYS_END 0xbe9000u
/* A single chip-select transaction. Command bytes go first, then response bytes. */
typedef bool (*dp10_q128_cmd)(void *ctx,const uint8_t *tx,size_t txlen,uint8_t *rx,size_t rxlen);
bool dp10_q128_save_erase(dp10_q128_cmd cmd,void *ctx,uint32_t address);
bool dp10_q128_save_program(dp10_q128_cmd cmd,void *ctx,uint32_t address,const uint8_t *data,size_t length);
#endif
