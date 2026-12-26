# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800E5F14 GetArenaReelRow
# WHAT IT DOES: Gives the row of an arena reel from a remainder that may be below 0: its size without the sign.
# HOW: Turns a number below 0 round.
# Entry: the number. Exit: its size.
.section .text.GetArenaReelRow, "ax", @progbits
.globl GetArenaReelRow
GetArenaReelRow:
    addu $v0, $a0, $zero
    bgez $v0, .L800E5F24
     nop
    subu $v0, $zero, $v0
.L800E5F24:
    jr $ra
     nop
