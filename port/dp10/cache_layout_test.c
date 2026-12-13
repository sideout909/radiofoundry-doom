#include "cache_layout.h"
#include <assert.h>
#include <stdint.h>
int main(void){dp10_cache_layout p;
 assert(dp10_cache_plan(100,1000,300,200,100,&p));
 assert(p.cache_begin==100&&p.cache_end==400&&p.arena_begin==700&&p.arena_end==1000);
 assert(dp10_cache_plan(100,1000,300,300,300,&p)&&p.cache_end==p.arena_begin);
 assert(!dp10_cache_plan(100,1000,300,301,300,&p));assert(!dp10_cache_plan(100,1000,901,0,0,&p));
 assert(!dp10_cache_plan(1001,1000,0,0,0,&p));assert(!dp10_cache_plan(UINTPTR_MAX-10,UINTPTR_MAX,0,11,0,&p));
 assert(!dp10_cache_plan(0,10,0,0,0,0));return 0;}
