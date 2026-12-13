/* GPL-2.0-or-later: flash entry copies the separately linked game into SRAM. */
.section .entry,"ax"
.align 2
.global _start
.type _start,@function
_start:
    psrclr ie
    lrw r0, 0x80000100
    mtcr r0, psr
    lrw r0, 0x4a000
    mov sp, r0
    jbsr hybrid_copy_and_start
1:  br 1b
