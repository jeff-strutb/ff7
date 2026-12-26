# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_re_do 801B0000 StartBlueEnergyBallEffect
# WHAT IT DOES: Calls StartBlueEnergyBallTask, which starts the ball of blue energy.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartBlueEnergyBallEffect, "ax", @progbits
.globl StartBlueEnergyBallEffect
StartBlueEnergyBallEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBlueEnergyBallTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
