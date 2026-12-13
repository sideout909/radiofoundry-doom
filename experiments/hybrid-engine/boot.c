/* GPL-2.0-or-later: run the RAM-linked game after power-on from program flash. */
#include <stdint.h>
extern const uint8_t _binary_payload_bin_start[],_binary_payload_bin_end[];
__attribute__((noreturn)) void hybrid_copy_and_start(void){
    const uint8_t *src=_binary_payload_bin_start;
    volatile uint8_t *dst=(volatile uint8_t *)(uintptr_t)0x10000u;
    while(src<_binary_payload_bin_end)*dst++=*src++;
    ((void (*)(void))(uintptr_t)0x10000u)();
    for(;;){}
}
