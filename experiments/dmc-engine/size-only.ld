/* SIZE-ONLY: no startup, real allocator or frontend. Never flash this ELF. */
ENTRY(dmc_size_entry)
MEMORY {
 FLASH (rx) : ORIGIN = 0x0300c000, LENGTH = 0xf4000
 RAM (rwx) : ORIGIN = 0x10000, LENGTH = 0x27000
}
SECTIONS {
 .text : { KEEP(*(.text.dmc_size_entry)) *(.text*) *(.rodata*) } > FLASH
 .data : { *(.data*) } > RAM AT > FLASH
 .bss (NOLOAD) : { *(.bss*) *(COMMON) } > RAM
 . = ALIGN(16);
 .frame (NOLOAD) : { . = ALIGN(16); __frame_start = .; . += 15208; __frame_end = .; } > RAM
 __frame_max = 15208;
 /* DMC uses the frame region as tic scratch between rendering passes. */
 PROVIDE(dmc_tic = __frame_start + 6912);
 /* Reserve the top 16 KiB of the tentative SRAM window for stack. */
 __stack_top = ORIGIN(RAM) + LENGTH(RAM);
 __stack_bottom = __stack_top - 0x4000;
 __ram_end = __stack_bottom;
 ASSERT(__frame_end + 6448 + 14800 <= __stack_bottom, "insufficient tentative cache/arena space")
 /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }
}
