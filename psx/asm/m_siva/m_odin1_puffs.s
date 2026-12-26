# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_siva 801B25C4 ClearShivaGlitters
# WHAT IT DOES: Empties the list of glitter.
# HOW: A place is free when it has no routine.
# Entry: nothing. Exit: nothing.
.section .text.ClearShivaGlitters, "ax", @progbits
.globl ClearShivaGlitters
ClearShivaGlitters:
    ori $v1, $zero, 0x1F3
    lui $v0, %hi(D_801F45B4)
    addiu $v0, $v0, %lo(D_801F45B4)
.L801B25D0:
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B25D0
     addiu $v0, $v0, -0x4
    jr $ra
     nop
