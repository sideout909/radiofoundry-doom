/* GPL-2.0-or-later: synchronous DP10 backend for the DMC100 NOR interface. */
#include "nor_dp10.h"
#include "nor.h"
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
/* Saving is intentionally unavailable in this first game experiment. */
int nor_erase(uint32_t offset,unsigned cmd) { (void)offset;(void)cmd;return -1; }
int nor_program(uint32_t offset,const void *src,uint32_t n) { (void)offset;(void)src;(void)n;return -1; }
