# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_triangle 801B0000 StartTriangleAttackEffect
# WHAT IT DOES: Calls StartTriangleAttackOnTargets, which starts Triangle Attack at all targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartTriangleAttackEffect, "ax", @progbits
.globl StartTriangleAttackEffect
StartTriangleAttackEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartTriangleAttackOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
