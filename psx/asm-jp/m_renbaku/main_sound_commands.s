# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_renbaku 801B0054 StartChainExplosionEffect
# WHAT IT DOES: Calls StartChainExplosionTasks, which starts Chain Explosion.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartChainExplosionEffect, "ax", @progbits
.globl StartChainExplosionEffect
StartChainExplosionEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartChainExplosionTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
