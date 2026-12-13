/* GPL-2.0-or-later. Read-only DP10 Q128 SPI, based on the RAM probe. */
#include "spi_read.h"
#define R(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define GPIOA 0x14020000u
#define SSI 0x140a0000u
#define Q128_SIZE 0x1000000u
static bool ready(uint32_t mask,uint32_t want) {
    unsigned limit=1000000;
    while ((R(SSI+0x28)&mask)!=want && --limit) {}
    return limit!=0;
}
static bool transfer(uint8_t byte,uint8_t *out) {
    if(!ready(2,2))return false;
    R(SSI+0x60)=byte;
    if(!ready(4,4)||!ready(1,0))return false;
    *out=(uint8_t)R(SSI+0x60); return true;
}
static bool command(uint8_t opcode,uint32_t address,uint8_t *out,size_t n) {
    uint8_t discard; bool ok;
    R(SSI+0x10)=1; R(GPIOA)&=~(1u<<18);
    ok=transfer(opcode,&discard);
    if(opcode==3) ok=ok&&transfer((uint8_t)(address>>16),&discard)&&transfer((uint8_t)(address>>8),&discard)&&transfer((uint8_t)address,&discard);
    while(n-- && ok)ok=transfer(0xff,out++);
    R(GPIOA)|=1u<<18; R(SSI+0x10)=0;
    return ok;
}
bool dp10_spi_init(void) {
    uint8_t id[3];
    R(0x1100002cu)=0xffffffffu;
    R(GPIOA)|=1u<<18; R(GPIOA+4)|=1u<<18; R(0x11000038u)&=~(0x3fu<<3);
    R(SSI+8)=0;R(SSI)=7;R(SSI+4)=0;R(SSI+0x14)=8;R(SSI+0x18)=0;R(SSI+0x1c)=0;R(SSI+0x2c)=0;R(SSI+0x4c)=0;R(SSI+0x10)=0;R(SSI+8)=1;
    return command(0x9f,0,id,3) && id[0]==0xc8 && id[1]==0x40 && id[2]==0x18;
}
bool dp10_spi_read(void *unused,uint32_t address,uint8_t *out,size_t n) {
    (void)unused;
    if(address>Q128_SIZE || n>Q128_SIZE-address || (n && !out))return false;
    return !n || command(3,address,out,n);
}

bool dp10_spi_transaction(void *unused,const uint8_t *tx,size_t txlen,uint8_t *rx,size_t rxlen) {
    (void)unused;
    if(!tx || !txlen || (rxlen && !rx))return false;
    uint8_t discard;bool ok=true;
    R(SSI+0x10)=1;R(GPIOA)&=~(1u<<18);
    while(txlen-- && ok)ok=transfer(*tx++,&discard);
    while(rxlen-- && ok)ok=transfer(0xff,rx++);
    R(GPIOA)|=1u<<18;R(SSI+0x10)=0;return ok;
}
