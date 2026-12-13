.section .entry,"ax"
.align 2
.global _start
.type _start,@function
_start:
    psrclr ie
    lrw r0, 0x80000100
    mtcr r0, psr
    lrw r0, 0x0002f000
    mov sp, r0
    jbsr diag_main
1:  br 1b
