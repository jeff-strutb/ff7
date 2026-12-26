# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sailess 801B0054 StartSilenceEffect
# WHAT IT DOES: Calls StartSilenceTasks, which starts Silence.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartSilenceEffect, "ax", @progbits
.globl StartSilenceEffect
StartSilenceEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartSilenceTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
