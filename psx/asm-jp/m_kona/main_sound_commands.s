# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kona 801B0000 StartKonaEffect
# WHAT IT DOES: Calls StartKonaTargets, which starts the attack with the powder.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartKonaEffect, "ax", @progbits
.globl StartKonaEffect
StartKonaEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartKonaTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
