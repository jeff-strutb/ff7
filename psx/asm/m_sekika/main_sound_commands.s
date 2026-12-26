# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sekika 801B0008 StartPetrifyRayEffect
# WHAT IT DOES: Calls StartPetrifyRayOnTargets, which starts the whole effect.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartPetrifyRayEffect, "ax", @progbits
.globl StartPetrifyRayEffect
StartPetrifyRayEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartPetrifyRayOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
