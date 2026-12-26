# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag2 801B0054 StartIce3AllEffect
# WHAT IT DOES: Calls StartIce3AllTasks, which starts the spell.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartIce3AllEffect, "ax", @progbits
.globl StartIce3AllEffect
StartIce3AllEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartIce3AllTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
