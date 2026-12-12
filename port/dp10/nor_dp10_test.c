#include "nor_dp10.h"
#include "nor.h"
#include <assert.h>
#include <string.h>
static unsigned calls, failures;
void dmc_fatal(const char *message) { (void)message; ++failures; }
static bool reader(void *ctx,uint32_t off,uint8_t *dst,size_t n) {
    (void)ctx; ++calls; for(size_t i=0;i<n;++i)dst[i]=(uint8_t)(off+i); return true;
}
int main(void) {
    uint8_t b[260];
    assert(!dp10_nor_configure(0,0,0));
    assert(!dp10_nor_configure(reader,0,0x1000000u-NOR_SIZE+1));
    assert(dp10_nor_configure(reader,0,0x800000));
    nor_read(62,b,130); for(unsigned i=0;i<130;++i)assert(b[i]==(uint8_t)(62+i));
    int t=nor_read_async(4,b,20,0); assert(t>0 && nor_done(t)); nor_wait(t);
    assert(nor_col_start(0,b,0)==-1); assert(nor_col_start(0,b,257)==-1);
    assert(nor_col_start(255,b,256)==0); nor_col_wait();
    unsigned before=calls; nor_read(NOR_SIZE-1,b,2); assert(failures==1 && calls==before);
    assert(nor_erase(0,NOR_ERASE_4K)==-1 && nor_program(0,b,1)==-1);
    return 0;
}
