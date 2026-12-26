# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_heart2 801B0054 StartHeartVortexEffect
# WHAT IT DOES: Calls StartHeartVortex, which gets the attack with a card ready.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartHeartVortexEffect, "ax", @progbits
.globl StartHeartVortexEffect
StartHeartVortexEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartHeartVortex
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
