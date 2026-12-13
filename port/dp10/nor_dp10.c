/* GPL-2.0-or-later: synchronous DP10 backend for the DMC100 NOR interface. */
#include "nor_dp10.h"
#include "nor.h"
#ifdef DP10_ENABLE_SAVE
#include "extents.h"
#include "dmcdat.h"
#include "q128_save.h"
#include "spi_read.h"
#endif
void dmc_fatal(const char *message);
void dp10_nor_report(uint32_t offset,uint32_t length,uint32_t reason) __attribute__((weak));
#define Q128_SIZE 0x1000000u
static dp10_nor_reader read_device;
static void *read_context;
static uint32_t image_base;
volatile struct nor_stats nor_stats;
bool dp10_nor_configure(dp10_nor_reader reader, void *context, uint32_t base)
{
    if (!reader || base > Q128_SIZE - NOR_SIZE) return false;
    read_device=reader; read_context=context; image_base=base;
    return true;
}
void nor_read(uint32_t offset, void *dst, uint32_t n)
{
    if (!read_device || offset > NOR_SIZE || n > NOR_SIZE-offset || (n && !dst)) {
        uint32_t reason=(!read_device?1u:0u)|(offset>NOR_SIZE?2u:0u)|
                        (offset<=NOR_SIZE && n>NOR_SIZE-offset?4u:0u)|((n && !dst)?8u:0u);
        if(dp10_nor_report)dp10_nor_report(offset,n,reason);
        dmc_fatal("invalid NOR read"); return;
    }
    if (n && !read_device(read_context,image_base+offset,dst,n)) {
        dmc_fatal("NOR read failed"); return;
    }
}
int nor_read_async(uint32_t offset, void *dst, uint32_t n, int prio)
{
    (void)prio; nor_read(offset,dst,n); return 1;
}
bool nor_done(int ticket) { return ticket > 0; }
void nor_wait(int ticket) { (void)ticket; }
void nor_wait_all(void) {}
int nor_col_start(uint32_t offset, void *dst, uint32_t n)
{
    if (!n || n>256) return -1;
    nor_read(offset,dst,n); return 0;
}
void nor_col_wait(void) {}
#ifdef DP10_ENABLE_SAVE
/* The verified E1 image allocates exactly one contiguous 64 KiB SAVE.DAT.
   Check both its FAT mapping and the hard physical boundary before every write. */
static bool save_range(uint32_t off,uint32_t n){
    const dmc_file_t *f=&dmc_files[DMC_F_SAVE];uint32_t run=0;
    if(image_base!=0x800000u || f->size!=DMC_SAVE_SIZE || f->cshift!=12 || f->next!=1)return false;
    uint32_t start=ext_phys(f,0,&run);
    if(start!=DP10_SAVE_PHYS_START-image_base || run!=DMC_SAVE_SIZE)return false;
    return n && off>=start && off<start+DMC_SAVE_SIZE && n<=start+DMC_SAVE_SIZE-off;
}
int nor_erase(uint32_t offset,unsigned cmd){
    if(cmd!=NOR_ERASE_4K || (offset&0xfffu) || !save_range(offset,4096))return -1;
    return dp10_q128_save_erase(dp10_spi_transaction,0,image_base+offset)?0:-1;
}
int nor_program(uint32_t offset,const void *src,uint32_t n){
    if(!src || !save_range(offset,n))return -1;
    return dp10_q128_save_program(dp10_spi_transaction,0,image_base+offset,src,n)?0:-1;
}
#else
int nor_erase(uint32_t offset,unsigned cmd) { (void)offset;(void)cmd;return -1; }
int nor_program(uint32_t offset,const void *src,uint32_t n) { (void)offset;(void)src;(void)n;return -1; }
#endif
