# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_yu_waku 801B0000 StartFascinationEffect
# WHAT IT DOES: Calls StartFascinationOnTargets, which starts a heart for each target, with the sound, and makes the stage violet.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartFascinationEffect, "ax", @progbits
.globl StartFascinationEffect
StartFascinationEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartFascinationOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
