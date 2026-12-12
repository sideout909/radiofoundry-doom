ENTRY(_start)
SECTIONS {
 . = 0x00010000;
 .text : { KEEP(*(.entry)) *(.text .text.*) *(.ramfunc .ramfunc.*) *(.rodata .rodata.*) }
 .data : { *(.data .data.*) }
 .bss (NOLOAD) : { __bss_start = .; *(.bss .bss.* COMMON) __bss_end = .; }
 __ram_end = .;
 /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }
}
ASSERT(_start == 0x10000, "entry must be first")
ASSERT(__ram_end <= 0x1a000, "probe exceeds ROM load window")
