/* EXPERIMENTAL layout for link diagnostics only. Not approved for flashing. */
ENTRY(_start)
MEMORY { FLASH (rx) : ORIGIN = 0x0300c000, LENGTH = 0xf4000 RAM (rwx) : ORIGIN = 0x10000, LENGTH = 0x27000 }
SECTIONS {
 .text : { KEEP(*(.entry)) *(.text*) *(.rodata*) } > FLASH
 .ramfunc : { __ramfunc_start = .; *(.ramfunc .ramfunc.*) __ramfunc_end = .; } > RAM AT > FLASH
 __ramfunc_load = LOADADDR(.ramfunc);
 .data : { __data_start = .; *(.data*) __data_end = .; } > RAM AT > FLASH
 __data_load = LOADADDR(.data);
 .bss (NOLOAD) : { __bss_start = .; *(.bss*) *(COMMON) __bss_end = .; } > RAM
 . = ALIGN(16);
 .frame (NOLOAD) : { . = ALIGN(16); __frame_start = .; . += 15208; __frame_end = .; } > RAM
 __frame_max = 15208;
 PROVIDE(dmc_tic = __frame_start + 6912);
 __stack_top = ORIGIN(RAM) + LENGTH(RAM);
 __stack_bottom = __stack_top - 0x4000;
 __ram_end = __stack_bottom;
 ASSERT(__frame_end + 6448 + 14800 <= __stack_bottom, "insufficient tentative cache/arena space")
 /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }
}
