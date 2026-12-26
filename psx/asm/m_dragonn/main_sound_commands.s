# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dragonn 801B0054 StartDragonForceEffect
# WHAT IT DOES: Calls BeginDragonForce, which starts Dragon Force.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartDragonForceEffect, "ax", @progbits
.globl StartDragonForceEffect
StartDragonForceEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginDragonForce
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
