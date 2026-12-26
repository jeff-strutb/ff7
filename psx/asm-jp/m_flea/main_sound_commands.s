# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_flea 801B0054 StartFlareEffect
# WHAT IT DOES: Calls StartFlareOnTarget, which starts the spell Flare on the first of the targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartFlareEffect, "ax", @progbits
.globl StartFlareEffect
StartFlareEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartFlareOnTarget
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
