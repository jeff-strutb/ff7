# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_netsu 801B0000 PlayHeatWave
# WHAT IT DOES: Calls StartHeatWaveEffect, which starts Heat Wave.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayHeatWave, "ax", @progbits
.globl PlayHeatWave
PlayHeatWave:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartHeatWaveEffect
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
