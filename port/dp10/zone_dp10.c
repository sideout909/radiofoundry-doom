/* GPL-2.0-or-later: fixed Doom startup pool, based on DMC100-Doom's i_dmc.c. */
#include "z_zone.h"
#include "i_system.h"
#include <stdint.h>
#define POOL_BYTES 48u
static uint32_t pool[POOL_BYTES/4];
static uint32_t used;
void Z_Init(void){used=0;}
void Z_FreeTags(int lowtag,int hightag){(void)lowtag;(void)hightag;}
void Z_CheckHeap(void){}
void *Z_Malloc(int size,int tag,void *user){
    if(size<0 || (uint32_t)size>POOL_BYTES || tag!=PU_STATIC || user) {
        I_Error("DP10 unsupported zone allocation");return 0;
    }
    uint32_t n=((uint32_t)size+3u)&~3u;
    if(n>POOL_BYTES-used){I_Error("DP10 startup pool exhausted");return 0;}
    void *p=(uint8_t *)pool+used;used+=n;return p;
}
