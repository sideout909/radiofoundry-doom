#include "input_dp10.h"
#include "doomkeys.h"
#include <assert.h>
static int keys[16],down[16],count;
static void event(void *ctx,int key,bool pressed){(void)ctx;keys[count]=key;down[count++]=pressed;}
static void sample(dp10_keys *k,uint32_t raw,bool menu){for(int i=0;i<3;++i)dp10_keys_update(k,raw,menu,event,0);}
int main(void){
 dp10_keys k;dp10_keys_init(&k);dp10_keys_update(&k,1u<<18,false,event,0);dp10_keys_update(&k,0,false,event,0);assert(count==0);
 sample(&k,(1u<<18)|(1u<<24),false);assert(count==2&&keys[0]==KEY_UPARROW&&keys[1]==KEY_FIRE&&down[0]&&down[1]);
 sample(&k,0,false);assert(count==4&&!down[2]&&!down[3]);
 sample(&k,1u<<13,true);assert(keys[4]==KEY_ENTER&&down[4]);sample(&k,0,false);assert(keys[5]==KEY_ENTER&&!down[5]);
 sample(&k,1u<<13,false);assert(keys[6]==KEY_USE&&down[6]);sample(&k,0,true);assert(keys[7]==KEY_USE&&!down[7]);return 0;
}
