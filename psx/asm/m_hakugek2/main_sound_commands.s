# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hakugek2 801B0000 StartSingleMortarEffect
# WHAT IT DOES: Calls StartSingleMortar, which starts the single mortar.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartSingleMortarEffect, "ax", @progbits
.globl StartSingleMortarEffect
StartSingleMortarEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartSingleMortar
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
