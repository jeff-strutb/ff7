# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_shower 801B0000 StartPoisonShowerEffect
# WHAT IT DOES: Calls StartPoisonShowerOnTargets, which starts the poison shower.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartPoisonShowerEffect, "ax", @progbits
.globl StartPoisonShowerEffect
StartPoisonShowerEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartPoisonShowerOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
