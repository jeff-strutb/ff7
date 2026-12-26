# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hakugek1 801B0000 StartTwinMortarEffect
# WHAT IT DOES: Calls StartTwinMortar, which starts the twin mortar.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartTwinMortarEffect, "ax", @progbits
.globl StartTwinMortarEffect
StartTwinMortarEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartTwinMortar
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
