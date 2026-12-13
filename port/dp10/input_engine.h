#ifndef DP10_INPUT_ENGINE_H
#define DP10_INPUT_ENGINE_H
#include <stdint.h>
/* Initialize once, then call with debounced-scan samples at a regular rate. */
void dp10_engine_input_init(void);
void dp10_engine_input_sample(uint32_t raw);
uint32_t dp10_engine_input_activity(void);
#endif
