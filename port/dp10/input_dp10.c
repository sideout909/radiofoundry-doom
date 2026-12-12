/* GPL-2.0-or-later: DP10 matrix and button-to-Doom key translation. */
#include "input_dp10.h"
#include "doomkeys.h"
#include <stddef.h>
#define REG(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define GPIOC 0x14110000u
#define GPIOB 0x14100000u
#define MUX2 0x1100003cu
uint32_t dp10_key_scan(void) {
    const uint32_t rows=0x7f80u;
    uint32_t mux=REG(MUX2),dir=REG(GPIOC+4),dr=REG(GPIOC),inten=REG(GPIOC+0x30),result=0;
    REG(GPIOC)|=rows; REG(GPIOC+0x30)&=~rows; REG(GPIOC+4)|=rows; REG(MUX2)|=0x7fe00u;
    for(unsigned r=4;r<=6;++r) {
        REG(GPIOC)=(REG(GPIOC)|rows)&~(1u<<(r+7));
        for(volatile unsigned n=0;n<500;++n){}
        uint32_t cols=(REG(GPIOB+0x50)>>17)&7u;
        for(unsigned c=0;c<3;++c)if(!(cols&(1u<<c)))result|=1u<<(r*3+c);
    }
    REG(GPIOC)|=rows;REG(MUX2)=mux;REG(GPIOC+4)=dir;REG(GPIOC)=dr;REG(GPIOC+0x30)=inten;
    if(!(REG(GPIOB+0x50)&(1u<<11)))result|=1u<<24;
    return result;
}
static const uint8_t bit[7]={18,19,14,17,24,13,16};
static int key(unsigned i,bool menu) {
    static const uint8_t map[7]={KEY_UPARROW,KEY_DOWNARROW,KEY_LEFTARROW,KEY_RIGHTARROW,KEY_FIRE,KEY_USE,KEY_ESCAPE};
    return i==5 && menu ? KEY_ENTER : map[i];
}
void dp10_keys_init(dp10_keys *k) {
    k->stable=k->candidate=0;k->same=0;
    for(unsigned i=0;i<7;++i)k->held[i]=0;
}
void dp10_keys_update(dp10_keys *k,uint32_t raw,bool menu,dp10_key_event emit,void *ctx) {
    const uint32_t mask=(1u<<18)|(1u<<19)|(1u<<14)|(1u<<17)|(1u<<24)|(1u<<13)|(1u<<16);
    if(!k || !emit)return;
    raw &= mask;
    if(raw!=k->candidate){k->candidate=raw;k->same=1;return;}
    if(k->same<3)++k->same;
    if(k->same<3 || k->stable==raw)return;
    uint32_t changed=k->stable^raw; k->stable=raw;
    for(unsigned i=0;i<7;++i)if(changed&(1u<<bit[i])) {
        if(raw&(1u<<bit[i])) { k->held[i]=(uint8_t)key(i,menu);emit(ctx,k->held[i],true); }
        else { if(k->held[i])emit(ctx,k->held[i],false);k->held[i]=0; }
    }
}
