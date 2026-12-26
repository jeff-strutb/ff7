# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_shaku 801B0000 StartWaveArtilleryEffect
# WHAT IT DOES: Calls AimWaveArtillery, which starts Wave Artillery.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartWaveArtilleryEffect, "ax", @progbits
.globl StartWaveArtilleryEffect
StartWaveArtilleryEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal AimWaveArtillery
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
