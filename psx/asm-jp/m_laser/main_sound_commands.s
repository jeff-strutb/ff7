# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_laser 801B0000 StartShortLaserEffect
# WHAT IT DOES: Calls StartShortLaser, which starts the effect: its textures, its packets, and one task for each target.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartShortLaserEffect, "ax", @progbits
.globl StartShortLaserEffect
StartShortLaserEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartShortLaser
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
