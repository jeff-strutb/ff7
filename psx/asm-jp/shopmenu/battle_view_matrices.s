# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine shopmenu 801D01C0 GetAbsoluteValue
# WHAT IT DOES: Gives the size of a number without its sign. The list of what a materia changes uses it.
# HOW: Turns a number below 0 round.
# Entry: the number. Exit: its size.
.section .text.GetAbsoluteValue, "ax", @progbits
.globl GetAbsoluteValue
GetAbsoluteValue:
    addu $v0, $a0, $zero
    bgez $v0, .L801D01D0
     nop
    subu $v0, $zero, $v0
.L801D01D0:
    jr $ra
     nop
