# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wlaser 801B0000 StartTwinLaserEffect
# WHAT IT DOES: Calls StartTwinLaserOnTargets, which starts the task for the packet buffer, loads the textures and fires at each target
#      with the sound.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartTwinLaserEffect, "ax", @progbits
.globl StartTwinLaserEffect
StartTwinLaserEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartTwinLaserOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
