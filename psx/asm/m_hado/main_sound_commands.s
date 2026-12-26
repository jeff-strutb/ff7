# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hado 801B0000 StartWaveShotEffect
# WHAT IT DOES: Calls StartWaveShot, which starts the wave shot.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartWaveShotEffect, "ax", @progbits
.globl StartWaveShotEffect
StartWaveShotEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartWaveShot
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
