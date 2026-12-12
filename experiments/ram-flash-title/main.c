// SPDX-License-Identifier: MIT
// RAM-only display probe using RadioFoundry's shared ST7735 driver.
#include <stdint.h>
#include "st7735.h"
#include "../flash-cache/flash_cache.h"
#include "../title-stream/title_stream.h"
#include <stddef.h>
void *memcpy(void *d,const void *s,size_t n){uint8_t *x=d;const uint8_t *y=s;while(n--)*x++=*y++;return d;}
void *memset(void *d,int c,size_t n){uint8_t *x=d;while(n--)*x++=(uint8_t)c;return d;}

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
    while (start - REG(TIMER2 + 4u) < ms * 24000u && --limit) {}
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

static bool waitreg(uint32_t mask,uint32_t want){unsigned n=1000000;while((REG(0x140a0000u+0x28)&mask)!=want && --n){}return n!=0;}
static bool xfer(uint8_t in,uint8_t *outbyte){if(!waitreg(2,2))return false;REG(0x140a0000u+0x60)=in;if(!waitreg(4,4)||!waitreg(1,0))return false;*outbyte=(uint8_t)REG(0x140a0000u+0x60);return true;}
static bool command_spi(uint8_t op,uint32_t address,uint8_t *buf,unsigned count){
 uint8_t discard; bool ok=true;REG(0x140a0000u+0x10)=1;REG(GPIOA)&=~(1u<<18);
 ok=xfer(op,&discard);
 if(op==3||op==0x0b){ok=ok&&xfer(address>>16,&discard)&&xfer(address>>8,&discard)&&xfer(address,&discard);if(op==0x0b)ok=ok&&xfer(0xff,&discard);}
 for(unsigned i=0;i<count&&ok;i++)ok=xfer(0xff,&buf[i]);
 REG(GPIOA)|=1u<<18;REG(0x140a0000u+0x10)=0;return ok;
}
static bool flash_read(void *ctx,uint32_t offset,uint8_t *buf,size_t n) {
 (void)ctx; return command_spi(3,0x720000u+offset,buf,n);
}
struct render { uint16_t palette[256]; };
static bool render_row(void *v,unsigned y,const uint8_t *src) {
 struct render *r=v; uint16_t row[160];
 for(unsigned x=0;x<160;++x)row[x]=r->palette[src[x/2]];
 uint8_t xs[]={0,0,0,159},ys[]={0,(uint8_t)(2*y),0,(uint8_t)(2*y+1)};
 begin();command(0x2a);data(xs,4);command(0x2b);data(ys,4);command(0x2c);
 pixels(row,160,false);pixels(row,160,false);end();return true;
}
static bool pattern(void) {
 flash_cache_t c; uint8_t work[5120],raw[768],header[28]; struct render r;
 flash_cache_init(&c,flash_read,0,69632);
 if(!flash_cache_read(&c,0,header,sizeof header))return false;
 const uint8_t expected[]={68,80,49,48,84,73,84,76,1,0,0,0,28,0,0,0,0,3,0,0,28,3,0,0,72,10,1,0};
 for(unsigned i=0;i<sizeof expected;++i)if(header[i]!=expected[i])return false;
 if(!flash_cache_read(&c,28,raw,sizeof raw))return false;
 for(unsigned i=0;i<256;++i)r.palette[i]=((raw[i*3]>>3)<<11)|((raw[i*3+1]>>2)<<5)|(raw[i*3+2]>>3);
 return title_stream_draw(&c,796,68168,work,render_row,&r);
}

void diag_main(void)
{
    print("\r\nDP10 RAM DISPLAY BEGIN\r\n");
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
        print("Starting title image\r\n");
        REG(GPIOA)|=1u<<18; REG(GPIOA+4)|=1u<<18; REG(0x11000038u)&=~(0x3fu<<3);
        REG(0x140a0008u)=0; REG(0x140a0000u)=7; REG(0x140a0004u)=0; REG(0x140a0014u)=8;
        REG(0x140a0018u)=0; REG(0x140a001cu)=0; REG(0x140a002cu)=0; REG(0x140a004cu)=0; REG(0x140a0010u)=0; REG(0x140a0008u)=1;
        if(pattern()) print("Pattern sent: full screen streamed title image\r\n");
        else print("TITLE STREAM FAILED\r\n");
    }
    print("DP10 RAM DISPLAY END\r\n");
    for (;;) {}
}
