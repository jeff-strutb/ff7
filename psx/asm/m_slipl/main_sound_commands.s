# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_slipl 801B0054 StartSleepelEffect
# WHAT IT DOES: Calls StartSleepelTasks, which starts Sleepel on all its targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartSleepelEffect, "ax", @progbits
.globl StartSleepelEffect
StartSleepelEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartSleepelTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
