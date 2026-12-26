# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_osen 801B0000 StartPollutionEffect
# WHAT IT DOES: Calls StartPollutionTask, which starts the attack on all its targets at once.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartPollutionEffect, "ax", @progbits
.globl StartPollutionEffect
StartPollutionEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartPollutionTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
