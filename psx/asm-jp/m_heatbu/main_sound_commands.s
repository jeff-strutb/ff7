# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_heatbu 801B0054 StartHeatbuEffect
# WHAT IT DOES: Calls StartHeatbuTasks, which loads the texture and starts the attack with its sound.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartHeatbuEffect, "ax", @progbits
.globl StartHeatbuEffect
StartHeatbuEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartHeatbuTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
