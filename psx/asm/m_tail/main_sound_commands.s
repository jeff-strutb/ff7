# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tail 801B0000 StartTailLaserEffect
# WHAT IT DOES: Calls AimTailLaser, which starts the attack Tail Laser.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartTailLaserEffect, "ax", @progbits
.globl StartTailLaserEffect
StartTailLaserEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal AimTailLaser
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
