# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_energy 801B0000 StartEnergyShotEffect
# WHAT IT DOES: Calls StartEnergyShot, which starts the energy shot.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartEnergyShotEffect, "ax", @progbits
.globl StartEnergyShotEffect
StartEnergyShotEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartEnergyShot
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
