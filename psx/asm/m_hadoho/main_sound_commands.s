# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hadoho 801B0000 StartWaveCannonEffect
# WHAT IT DOES: Calls StartWaveCannon, which starts the wave cannon.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartWaveCannonEffect, "ax", @progbits
.globl StartWaveCannonEffect
StartWaveCannonEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartWaveCannon
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
