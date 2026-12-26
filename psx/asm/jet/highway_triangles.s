# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A84A4 ProjectCoasterTriangle
# WHAT IT DOES: puts the three corners of a triangle on the screen.
# HOW: all three together.
# Entry: the points, and where their places on the screen go. Exit: three pairs of x and y.
.section .text.ProjectCoasterTriangle, "ax", @progbits
.globl ProjectCoasterTriangle
ProjectCoasterTriangle:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x8($a0)
    lwc2 $3, 0xC($a0)
    lwc2 $4, 0x10($a0)
    lwc2 $5, 0x14($a0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    swc2 $12, 0x0($a1)
    swc2 $13, 0x4($a1)
    swc2 $14, 0x8($a1)
    jr $ra
     nop
