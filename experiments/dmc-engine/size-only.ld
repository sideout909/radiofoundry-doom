/* SIZE-ONLY: placeholders and overlapping frame symbols; never flash. */
ENTRY(dmc_size_entry)
MEMORY { FLASH (rx) : ORIGIN = 0x0300c000, LENGTH = 0xf4000 RAM (rwx) : ORIGIN = 0x10000, LENGTH = 0x27000 }
SECTIONS {
.text : { KEEP(*(.text.dmc_size_entry)) *(.text*) *(.rodata*) } > FLASH
.data : { *(.data*) } > RAM AT > FLASH
.bss (NOLOAD) : { *(.bss*) *(COMMON) } > RAM
/DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }
}
__frame_start = ORIGIN(RAM) + 0x1c60;
__frame_max = 15208;
PROVIDE(dmc_tic = __frame_start + 6912);
PROVIDE(__ram_end = ORIGIN(RAM) + LENGTH(RAM));
