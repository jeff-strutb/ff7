# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tupon 801B1E1C ClearTyphonPieces
# WHAT IT DOES: Frees all places for pieces of ground and smoke.
# HOW: A place is free when it has no routine.
# Entry: nothing. Exit: nothing.
.section .text.ClearTyphonPieces, "ax", @progbits
.globl ClearTyphonPieces
ClearTyphonPieces:
    ori $v1, $zero, 0x12B
    lui $v0, %hi(D_801F03C0)
    addiu $v0, $v0, %lo(D_801F03C0)
.L801B1E28:
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B1E28
     addiu $v0, $v0, -0x4
    jr $ra
     nop
