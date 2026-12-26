# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_rmissile 801B0000 StartMissileVolleyEffect
# WHAT IT DOES: Calls StartMissileVolleyOnTargets, which starts the volley of missiles.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartMissileVolleyEffect, "ax", @progbits
.globl StartMissileVolleyEffect
StartMissileVolleyEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartMissileVolleyOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
