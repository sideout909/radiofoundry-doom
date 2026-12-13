#include "nor_dp10.h"
#include "q128_save.h"
#include "nor.h"
#include "dmcdat.h"
#include "extents.h"
#include <assert.h>
#include <stdint.h>
dmc_file_t dmc_files[DMC_NFILES];
static uint32_t file_start=0x3d9000u,file_run=65536u,last;static unsigned erases,programs;
uint32_t ext_phys(const dmc_file_t *f,uint32_t off,uint32_t *run){(void)f;*run=file_run-off;return file_start+off;}
void dmc_fatal(const char *message){(void)message;assert(0);}
bool dp10_spi_transaction(void *ctx,const uint8_t *tx,size_t tn,uint8_t *rx,size_t rn){(void)ctx;(void)tx;(void)tn;(void)rx;(void)rn;return false;}
bool dp10_q128_save_erase(dp10_q128_cmd cmd,void *ctx,uint32_t a){(void)cmd;(void)ctx;last=a;++erases;return true;}
bool dp10_q128_save_program(dp10_q128_cmd cmd,void *ctx,uint32_t a,const uint8_t *data,size_t n){(void)cmd;(void)ctx;(void)data;(void)n;last=a;++programs;return true;}
static bool read_dummy(void *c,uint32_t a,uint8_t *b,size_t n){(void)c;(void)a;(void)b;(void)n;return true;}
int main(void){
    dmc_file_t *f=&dmc_files[DMC_F_SAVE];f->size=DMC_SAVE_SIZE;f->cshift=12;f->next=1;
    assert(dp10_nor_configure(read_dummy,0,0x800000));
    assert(nor_erase(0x3d9000,NOR_ERASE_4K)==0 && last==DP10_SAVE_PHYS_START);
    uint8_t b[2]={1,2};assert(nor_program(0x3e8ffe,b,2)==0 && last==DP10_SAVE_PHYS_END-2);
    assert(nor_erase(0x3d8000,NOR_ERASE_4K)<0);assert(nor_erase(0x3e9000,NOR_ERASE_4K)<0);
    assert(nor_erase(0x3d9000,0xd8)<0);assert(nor_erase(0x3d9001,NOR_ERASE_4K)<0);
    assert(nor_program(0x3e8fff,b,2)<0);assert(nor_program(0x3d8fff,b,2)<0);
    file_start-=4096;assert(nor_erase(0x3d9000,NOR_ERASE_4K)<0);file_start+=4096;
    file_run-=4096;assert(nor_erase(0x3d9000,NOR_ERASE_4K)<0);file_run+=4096;
    f->next=2;assert(nor_program(0x3d9000,b,2)<0);f->next=1;
    assert(dp10_nor_configure(read_dummy,0,0x700000));assert(nor_program(0x3d9000,b,2)<0);
    assert(erases==1 && programs==1);return 0;
}
