# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine chngmenu 801D01BC ChangeMenuClose
# WHAT IT DOES: Nothing. The menu has a routine for its end, and there is nothing to do.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.ChangeMenuClose, "ax", @progbits
.globl ChangeMenuClose
ChangeMenuClose:
    jr $ra
     nop
