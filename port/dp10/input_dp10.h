#ifndef DP10_INPUT_H
#define DP10_INPUT_H
#include <stdbool.h>
#include <stdint.h>
typedef void (*dp10_key_event)(void *ctx,int key,bool pressed);
typedef struct { uint32_t stable, candidate; unsigned same; uint8_t held[7]; } dp10_keys;
/* Call scanner only when LCD bus is idle, never concurrently with display output. */
uint32_t dp10_key_scan(void);
void dp10_keys_init(dp10_keys *keys);
/* Three identical samples debounce the matrix. menu changes Select from use to Enter. */
void dp10_keys_update(dp10_keys *keys,uint32_t raw,bool menu,dp10_key_event emit,void *ctx);
#endif
