#include "ovl.h"
#include <assert.h>
static unsigned called;
static void testfn(void){++called;}
const ovl_fn ovl_tab_MENU[]={testfn};
const uint16_t ovl_cnt_MENU=1;
void dmc_fatal(const char *msg){(void)msg;assert(0);}
int main(void){assert(ovl_load(OVL_MENU)==OVL_OK);assert(ovl_loads==1);assert(ovl_load(OVL_MENU)==OVL_OK && ovl_loads==1);ovl_entry(OVL_MENU,0)();assert(called==1);assert(ovl_load(OVL_WI)==OVL_ENOENT);ovl_invalidate();assert(!ovl_resident());return 0;}
