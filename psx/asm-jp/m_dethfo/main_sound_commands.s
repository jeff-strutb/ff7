# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dethfo 801B0054 StartDeathForceEffect
# WHAT IT DOES: Calls BeginDeathForce, which starts the enemy skill Death Force.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartDeathForceEffect, "ax", @progbits
.globl StartDeathForceEffect
StartDeathForceEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginDeathForce
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
