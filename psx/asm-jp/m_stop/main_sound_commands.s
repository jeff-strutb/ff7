# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_stop 801B0054 StartStopEffect
# WHAT IT DOES: Calls StartStopTasks, which starts the magic Stop.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartStopEffect, "ax", @progbits
.globl StartStopEffect
StartStopEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartStopTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
