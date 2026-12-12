// SPDX-License-Identifier: MIT
// RAM-only display probe using RadioFoundry's shared ST7735 driver.
#include <stdint.h>
#include "st7735.h"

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

/* LCD and keypad share GPIO C7-C14. Scan only between display transfers. */
static uint32_t scan(void)
{
    const uint32_t rows = 0x7f80u, gpiob = 0x14100000u;
    uint32_t mux = REG(DIPLEX2), dir = REG(GPIOC + 4), dr = REG(GPIOC);
    uint32_t inten = REG(GPIOC + 0x30), result = 0;
    REG(GPIOC) |= rows;
    REG(GPIOC + 0x30) &= ~rows;
    REG(GPIOC + 4) |= rows;
    REG(DIPLEX2) |= 0x7fe00u;
    for (unsigned r = 4; r <= 6; ++r) {
        REG(GPIOC) = (REG(GPIOC) | rows) & ~(1u << (r + 7));
        for (volatile unsigned n = 0; n < 500; ++n) {}
        uint32_t cols = (REG(gpiob + 0x50) >> 17) & 7u;
        for (unsigned c = 0; c < 3; ++c)
            if (!(cols & (1u << c))) result |= 1u << (r * 3 + c);
    }
    REG(GPIOC) |= rows;
    REG(DIPLEX2) = mux; REG(GPIOC + 4) = dir;
    REG(GPIOC) = dr; REG(GPIOC + 0x30) = inten;
    if (!(REG(gpiob + 0x50) & (1u << 11))) result |= 1u << 24;
    return result;
}

static void pattern(void)
{
    uint16_t row[96];
    unsigned pos = 0, depth = 0;
    for (;;) {
        uint32_t keys = scan();
        if (keys & (1u << 14)) pos -= 2;
        if (keys & (1u << 17)) pos += 2;
        if (keys & (1u << 18)) depth += 2;
        if (keys & (1u << 19)) depth -= 2;
        uint8_t x[] = {0, 32, 0, 127}, y[] = {0, 28, 0, 99};
        begin(); command(0x2a); data(x, 4); command(0x2b); data(y, 4); command(0x2c);
        for (unsigned py = 0; py < 72; ++py) {
            for (unsigned px = 0; px < 96; ++px) {
                unsigned distance = px > 48 ? px - 48 : 48 - px;
                unsigned wall = 9 + ((distance + depth) % 25);
                if ((keys & (1u << 24)) && px >= 44 && px < 52 && py >= 32 && py < 40)
                    row[px] = 0xffe0;
                else if (py < wall) row[px] = 0x39e7;
                else if (py >= 72 - wall) row[px] = 0x4208;
                else row[px] = (((px + pos) / 12 + py / 9) & 1) ? 0x8a22 : 0xa303;
            }
            pixels(row, 96, false);
        }
        end();
    }
}

void diag_main(void)
{
    print("\r\nDP10 RAM DISPLAY BEGIN\r\n");
    // Match the DP10 board's candidate PA-off hook: set the output latches
    // low before enabling output drivers. The physical roles remain inferred.
    REG(CLOCK_GATES) = UINT32_MAX;
    const uint32_t pa = (1u << 3) | (1u << 23);
    REG(0x14100000u) &= ~pa;
    REG(0x14100004u) |= pa;
    if ((REG(0x14100000u) & pa) || ((REG(0x14100004u) & pa) != pa) ||
        (REG(0x11000560u) & 1u)) {
        print("REFUSED: PA/PTT guard\r\n");
        for (;;) {}
    }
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
        print("DP10 CONTROLS READY\r\n");
        pattern();
    }
    print("DP10 RAM DISPLAY END\r\n");
    for (;;) {}
}
