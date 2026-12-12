#include "input_engine.h"
#include "d_event.h"
#include "doomstat.h"
#include "doomkeys.h"
#include <assert.h>
boolean menuactive; gamestate_t gamestate;
static event_t last;static int pending,delivered;
void D_PostEvent(event_t *e){assert(!pending);last=*e;pending=1;}
void D_ProcessEvents(void){assert(pending);pending=0;++delivered;}
static void sample(uint32_t raw){for(unsigned i=0;i<3;++i)dp10_engine_input_sample(raw);}
int main(void){dp10_engine_input_init();gamestate=GS_LEVEL;menuactive=0;
 sample((1u<<18)|(1u<<24));assert(delivered==2&&!pending&&last.data1==KEY_FIRE&&last.type==ev_keydown);
 sample(0);assert(delivered==4&&last.type==ev_keyup);
 menuactive=1;sample(1u<<13);assert(last.data1==KEY_ENTER&&last.type==ev_keydown);
 menuactive=0;sample(0);assert(last.data1==KEY_ENTER&&last.type==ev_keyup);return 0;}
