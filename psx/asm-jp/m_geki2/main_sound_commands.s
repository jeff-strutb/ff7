# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_geki2 801B0000 StartGreatGroundShockEffect
# WHAT IT DOES: Calls StartGreatGroundShock, which starts the attack Great Ground Shock.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartGreatGroundShockEffect, "ax", @progbits
.globl StartGreatGroundShockEffect
StartGreatGroundShockEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartGreatGroundShock
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
