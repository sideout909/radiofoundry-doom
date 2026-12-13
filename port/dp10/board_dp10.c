/* GPL-2.0-or-later: DP10 board initialization derived from the tested RAM probes. */
#include <stdint.h>
#include "st7735.h"
#include "display_pump.h"
#include "display_st7735.h"
#include "spi_read.h"
#include "nor_dp10.h"
#include "board_dp10.h"
#define REG(addr) (*(volatile uint32_t *)(uintptr_t)(addr))
#define LCDC 0x12000000u
#define TIMER2 0x14000014u
#define GPIOA 0x14020000u
#define GPIOC 0x14110000u
#define DIPLEX0 0x11000034u
#define DIPLEX2 0x1100003cu
#define LCD_RESET (1u << 2)
#define LCD_RD (1u << 6)
#define BACKLIGHT (1u << 15)
#define PWM1 0x140c0020u
#define WIDTH 160u
#define HEIGHT 128u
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

static bool delay_ok;
static void delay_ms(uint32_t ms)
{
    // ROM UART divisor 13 at 115200 implies a 24 MHz peripheral clock.
    const uint32_t start = REG(TIMER2 + 4u);
    uint32_t limit = 8000000u;
    while (start - REG(TIMER2 + 4u) < ms * 84000u && --limit) {}
    if (!limit)
        delay_ok=false;
}

static const st7735_bus_t bus = {
    .begin = begin, .end = end, .cmd = command, .data = data,
    .pixels = pixels, .reset = reset, .delay_ms = delay_ms,
};

static const st7735_t panel = {
    .bus = &bus, .type = 0, .width = WIDTH, .height = HEIGHT,
};

#include "splash_dp10.inc"
void dp10_board_splash(void)
{
    uint16_t row[WIDTH];unsigned pos=0,left=0,color=0;
    for(unsigned y=0;y<HEIGHT;++y){
        for(unsigned x=0;x<WIDTH;++x){
            if(y>=20 && y<100){
                if(!left && pos<sizeof(splash_rle)){
                    uint8_t run=splash_rle[pos++];left=(run>>3)+1u;color=run&7u;
                }
                row[x]=left?splash_palette[color]:0;
                if(left)--left;
            }else row[x]=0;
        }
        if(!dp10_st7735_row((void *)&panel,y,row,WIDTH))return;
    }
    for(unsigned i=0;i<10;++i)delay_ms(100);
}

bool dp10_board_init(void)
{
    REG(GPIOC)|=LCD_RESET|LCD_RD;REG(GPIOC+4)|=LCD_RESET|LCD_RD;
    REG(LCDC+0x10u)=0x303u;REG(LCDC+0x28u)|=1u;
    unsigned limit=1000000;
    while(!(REG(LCDC+0x28u)&2u) && --limit){}
    if(!limit)return false;
    delay_ok=true;st7735_init(&panel);if(!delay_ok)return false;
    REG(GPIOA)|=BACKLIGHT;REG(GPIOA+4u)|=BACKLIGHT;REG(DIPLEX0)|=1u<<17;
    /* DP10 RadioFoundry keypad light: PTA16 / PWM1 at 50% duty. */
    REG(DIPLEX0)&=~(1u<<18);
    REG(PWM1)=0x320u;REG(PWM1+4u)=5u;REG(PWM1+8u)=24000u;
    REG(PWM1+12u)=12000u;REG(PWM1)=0x324u;REG(PWM1)=0x325u;
    dp10_pump_configure(dp10_st7735_row,(void *)&panel);
    if(!dp10_spi_init() || !dp10_nor_configure(dp10_spi_read,0,0x800000u))return false;
    return true;
}
