# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_spade2 801B0054 StartSpadeHealEffect
# WHAT IT DOES: Calls StartSpadeHealCard, which gets the card that heals ready.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartSpadeHealEffect, "ax", @progbits
.globl StartSpadeHealEffect
StartSpadeHealEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartSpadeHealCard
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
