# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut0 801B24A4 ClearBahamutZeroSparks
# WHAT IT DOES: Empties the list of sparks.
# HOW: A place is free when it has no routine.
# Entry: nothing. Exit: nothing.
.section .text.ClearBahamutZeroSparks, "ax", @progbits
.globl ClearBahamutZeroSparks
ClearBahamutZeroSparks:
    ori $v1, $zero, 0x1F3
    lui $v0, %hi(D_801FD924)
    addiu $v0, $v0, %lo(D_801FD924)
.L801B24B0:
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B24B0
     addiu $v0, $v0, -0x4
    jr $ra
     nop
