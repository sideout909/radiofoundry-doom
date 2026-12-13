/* GPL-2.0-or-later: resident frontend dispatch; no code loading or flash writes. */
#include "ovl.h"
#include <stddef.h>
void dmc_fatal(const char *message);
#define DECL(name, win) extern const ovl_fn ovl_tab_##name[] __attribute__((weak)); \
                         extern const uint16_t ovl_cnt_##name __attribute__((weak));
OVL_LIST(DECL)
#undef DECL
const uint16_t ovl_win[OVL_IDS] = {
#define WINDOW(name, win) [OVL_##name] = win,
 OVL_LIST(WINDOW)
#undef WINDOW
};
uint16_t ovl_loads;
static int current;
static ovl_fail_fn *failure_hook;
static const ovl_fn *table(int id,unsigned *count) {
    *count=0;
    switch(id) {
#define TABLE(name, win) case OVL_##name: if(ovl_tab_##name && &ovl_cnt_##name) { *count=ovl_cnt_##name; return ovl_tab_##name; } return NULL;
    OVL_LIST(TABLE)
#undef TABLE
    default:return NULL;
    }
}
int ovl_load(int id) {
    unsigned count;const ovl_fn *entries=table(id,&count);
    if(!entries || !count)return OVL_ENOENT;
    if(current!=id){current=id;++ovl_loads;}
    return OVL_OK;
}
ovl_fn ovl_entry(int id,int idx) {
    unsigned count;const ovl_fn *entries=table(id,&count);
    int error=ovl_load(id);
    if(!error && (idx<0 || (unsigned)idx>=count || !entries[idx]))error=OVL_EENTRY;
    if(error){ if(failure_hook)failure_hook(id,error);dmc_fatal("missing resident frontend entry");for(;;){} }
    return entries[idx];
}
int ovl_resident(void){return current;}
void ovl_invalidate(void){current=0;}
void ovl_set_fail_hook(ovl_fail_fn *fn){failure_hook=fn;}
