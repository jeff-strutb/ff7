# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_laser2 801B0010 StartBlueLaserEffect
# WHAT IT DOES: Calls StartBlueLaserOnTargets, which starts the effect: its packets, its textures, its sound, and one task for each target,
#      four frames apart.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartBlueLaserEffect, "ax", @progbits
.globl StartBlueLaserEffect
StartBlueLaserEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBlueLaserOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
