// SPDX-License-Identifier: MIT
// RAM-only display probe using RadioFoundry's shared ST7735 driver.
#include <stdint.h>
#include "st7735.h"
#include "../../port/dp10/display_pump.h"
#include "../../port/dp10/display_st7735.h"
#include "lcd.h"
#include "platform.h"
#define UART_FMT_RD(base, off) REG32((base) + (off))
#define UART_FMT_WR(base, off, value) (REG32((base) + (off)) = (value))
#include "uart_format.h"
extern uint8_t __bss_start, __bss_end;
void hrc_clock_init(void);

#define REG(addr) (*(volatile uint32_t *)(uintptr_t)(addr))
#define LCDC 0x12000000u
#define TIMER2 0x14000014u
#define WATCHDOG 0x14010000u
#define GPIOA 0x14020000u
#define GPIOC 0x14110000u
#define UART0 0x14030000u
#define CLOCK_GATES 0x1100002cu
#define DIPLEX0 0x11000034u
#define DIPLEX2 0x1100003cu
#define LCD_RESET (1u << 2)
#define LCD_RD (1u << 6)
#define BACKLIGHT (1u << 15)
#define WIDTH 160u
#define HEIGHT 128u

static void print(const char *s)
{
    while (*s) {
        unsigned limit = 1000000;
        while (!(REG(UART0 + 0x7cu) & 2u) && --limit) {}
        if (!limit)
            return;
        REG(UART0) = (uint8_t)*s++;
    }
}

static void gap(void)
{
    for (volatile unsigned i = 0; i < 4; ++i) {}
}

static void begin(void)
{
    REG(DIPLEX2) &= 0xfff80107u;
}

static void end(void)
{
    gap();
}

static void command(uint8_t value)
{
    REG(LCDC) = value;
    gap();
}

static void data(const uint8_t *bytes, uint32_t count)
{
    while (count--) {
        REG(LCDC + 4u) = *bytes++;
        gap();
    }
}

static void pixels(const uint16_t *values, uint32_t count, bool swap_rb)
{
    while (count--) {
        uint16_t value = *values++;
        if (swap_rb)
            value = (uint16_t)((value & 0x07e0u) | ((value & 31u) << 11) | (value >> 11));
        uint8_t bytes[2] = {(uint8_t)(value >> 8), (uint8_t)value};
        data(bytes, 2);
    }
}

static void reset(bool high)
{
    if (high)
        REG(GPIOC) |= LCD_RESET;
    else
        REG(GPIOC) &= ~LCD_RESET;
}

static void delay_ms(uint32_t ms)
{
    // ROM UART divisor 13 at 115200 implies a 24 MHz peripheral clock.
    const uint32_t start = REG(TIMER2 + 4u);
    uint32_t limit = 8000000u;
    while (start - REG(TIMER2 + 4u) < ms * 84000u && --limit) {}
    if (!limit)
        print("Delay timer timeout\r\n");
}

static const st7735_bus_t bus = {
    .begin = begin, .end = end, .cmd = command, .data = data,
    .pixels = pixels, .reset = reset, .delay_ms = delay_ms,
};

static const st7735_t panel = {
    .bus = &bus, .type = 0, .width = WIDTH, .height = HEIGHT,
};

static void print_u32(uint32_t value)
{
    char digits[11]; unsigned n = 0;
    do { digits[n++] = '0' + value % 10; value /= 10; } while (value);
    while (n) { char c[2] = {digits[--n], 0}; print(c); }
}

static unsigned failure;
void dmc_fatal(const char *message){(void)message;failure=1;}
static void pattern(void)
{
    uint8_t column[200];
    dp10_pump_configure(dp10_st7735_row,(void *)&panel);
    pump_lut[0]=0x39e7; pump_lut[1]=0x4208; pump_lut[2]=0x8a22; pump_lut[3]=0xa303;
    uint32_t start=REG(TIMER2+4u);
    for(unsigned frame=0;frame<10 && !failure;++frame) {
        pump_begin(0,319,0,199,0);
        for(unsigned x=0;x<320;++x) {
            unsigned distance=x>160?x-160:160-x;
            unsigned wall=25+(distance+frame*4)%60;
            for(unsigned y=0;y<200;++y)
                column[y]=y<wall?0:y>=200-wall?1:(((x+frame*4)/24+y/24)&1)+2;
            pump_submit(column,1);
        }
        pump_end();
    }
    uint32_t elapsed=start-REG(TIMER2+4u);
    if(failure) print("ENGINE PUMP FAILED\r\n");
    else { print("10 engine pump frames, timer ticks: "); print_u32(elapsed); print("\r\nPattern sent: engine strip adapter\r\n"); }
}

void diag_main(void)
{
    for (uint8_t *p=&__bss_start;p<&__bss_end;++p) *p=0;
    REG(0x14100000u)&=~((1u<<3)|(1u<<23));
    REG(0x14100004u)|=(1u<<3)|(1u<<23);
    REG(0x11000560u)=0; DAC_DATA_B=0;
    print("\r\nDP10 FAST CLOCK START\r\n");
    unsigned drain=2000000u;
    while (!(REG(UART0+0x14u)&0x40u) && --drain) {}
    hrc_clock_init();
    REG(0x14100000u)&=~((1u<<3)|(1u<<23));
    REG(0x14100004u)|=(1u<<3)|(1u<<23);
    REG(0x11000560u)=0; DAC_DATA_B=0;
    hrc_uart_format(UART0_BASE, hrc_uart_div(HRC_APB_HZ,115200u));
    print("\r\nDP10 RAM DISPLAY BEGIN; fast clock target 84MHz timer\r\n");
    // ROM leaves peripheral gates off. Keep its clock source and flash settings.
    REG(CLOCK_GATES) = UINT32_MAX;
    if (REG(WATCHDOG + 0x10u) & 1u) {
        REG(WATCHDOG) = 0x5ada7200u;
        REG(WATCHDOG + 0x10u) = 0;
        REG(WATCHDOG) = 0;
        print((REG(WATCHDOG + 0x10u) & 1u) ? "Watchdog still active\r\n"
                                               : "ROM watchdog disabled for this test\r\n");
    }
    REG(TIMER2 + 8u) = 4u;
    REG(TIMER2) = UINT32_MAX;
    REG(TIMER2 + 8u) = 5u;
    REG(GPIOC) |= LCD_RESET | LCD_RD;
    REG(GPIOC + 4u) |= LCD_RESET | LCD_RD;
    REG(LCDC + 0x10u) = 0x303u;
    REG(LCDC + 0x28u) |= 1u;
    unsigned limit = 1000000;
    while (!(REG(LCDC + 0x28u) & 2u) && --limit) {}
    if (!limit) {
        print("LCDC ready timeout\r\n");
    } else {
        print("LCDC ready; initializing shared ST7735 profile\r\n");
        st7735_init(&panel);
        print("Panel init sent\r\n");
        REG(GPIOA) |= BACKLIGHT;
        REG(GPIOA + 4u) |= BACKLIGHT;
        REG(DIPLEX0) |= 1u << 17;
        print("Starting animated render benchmark\r\n");
        pattern();
        print("Pattern sent: full-screen scaled 80x64 view\r\n");
    }
    print("DP10 RAM DISPLAY END\r\n");
    for (;;) {}
}
