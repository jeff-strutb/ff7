# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_todo 801B0054 StartToadEffect
# WHAT IT DOES: Calls StartToadTasks, which begins Toad.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartToadEffect, "ax", @progbits
.globl StartToadEffect
StartToadEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartToadTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
