# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_onpa 801B0000 StartSoundWaveEffect
# WHAT IT DOES: Calls StartSoundWaveOnTargets, which starts the attack Sound Wave on all its targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartSoundWaveEffect, "ax", @progbits
.globl StartSoundWaveEffect
StartSoundWaveEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartSoundWaveOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
