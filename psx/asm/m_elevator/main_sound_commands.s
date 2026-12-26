# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_elevator 801B0000 StartWallShotsEffect
# WHAT IT DOES: Calls StartWallShots, which starts the shots on the wall of the lift.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartWallShotsEffect, "ax", @progbits
.globl StartWallShotsEffect
StartWallShotsEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartWallShots
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
