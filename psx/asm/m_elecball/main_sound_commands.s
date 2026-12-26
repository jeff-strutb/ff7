# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_elecball 801B0000 StartElectricShockEffect
# WHAT IT DOES: Calls StartElectricShock, which starts the attack Electric Shock.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartElectricShockEffect, "ax", @progbits
.globl StartElectricShockEffect
StartElectricShockEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartElectricShock
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
