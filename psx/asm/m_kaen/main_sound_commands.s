# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kaen 801B0010 StartKaenEffect
# WHAT IT DOES: Calls StartKaenTargets, which starts the attack.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartKaenEffect, "ax", @progbits
.globl StartKaenEffect
StartKaenEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartKaenTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
