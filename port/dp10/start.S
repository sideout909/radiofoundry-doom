/* GPL-2.0-or-later: tentative DP10 XIP entry. Not hardware validated. */
.section .entry,"ax"
.align 2
.global _start
.type _start,@function
_start:
    psrclr ie
    lrw r0, 0x80000100
    mtcr r0, psr
    lrw r0, __stack_top
    mov sp, r0
    jbsr dp10_start
1:  br 1b
