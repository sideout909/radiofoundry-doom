#ifndef DP10_MENU_IDLE_H
#define DP10_MENU_IDLE_H
#include <stdbool.h>
#include <stdint.h>
typedef struct {uint32_t last,activity;bool active;} dp10_menu_idle;
bool dp10_menu_idle_expired(dp10_menu_idle *state,bool active,uint32_t now,uint32_t activity);
#endif
