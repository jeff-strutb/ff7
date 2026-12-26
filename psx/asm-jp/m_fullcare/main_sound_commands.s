# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_fullcare 801B0000 StartFullCureEffect
# WHAT IT DOES: Calls StartFullCureOnTargets, which starts the whole effect.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartFullCureEffect, "ax", @progbits
.globl StartFullCureEffect
StartFullCureEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartFullCureOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
