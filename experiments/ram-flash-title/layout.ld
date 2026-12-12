ENTRY(_start)
SECTIONS {
 . = 0x00010000;
 .text : { KEEP(*(.entry)) *(.text .text.*) *(.rodata .rodata.*) }
 /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }
}
ASSERT(_start == 0x10000, "entry must be first")
ASSERT(SIZEOF(.text) <= 0x2000, "RAM image exceeds allowed window")
