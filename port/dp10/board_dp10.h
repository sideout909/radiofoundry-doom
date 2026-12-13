#ifndef DP10_BOARD_H
#define DP10_BOARD_H
#include <stdbool.h>
/* Requires fast-clock initialization and timer 2 initialization first. */
bool dp10_board_init(void);
void dp10_board_splash(void);
#endif
