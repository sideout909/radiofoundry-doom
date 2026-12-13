/* DP10 stock application entry; payload is linked separately for SRAM. */
ENTRY(_start)
MEMORY { FLASH (rx) : ORIGIN = 0x0300c000, LENGTH = 0x000dc000 }
SECTIONS {
 .text : { KEEP(*(.entry)) *(.text*) *(.rodata*) } > FLASH
 .payload : { *(.payload) } > FLASH
 ASSERT(_start == ORIGIN(FLASH), "incorrect entry address")
 ASSERT(SIZEOF(.payload) <= 0x20000, "payload exceeds RAM load window")
 ASSERT(ADDR(.payload) + SIZEOF(.payload) <= ORIGIN(FLASH) + LENGTH(FLASH), "codec slot overlap")
 /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }
}
