# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kinzan 801B0000 StartKinzanEffect
# WHAT IT DOES: Calls StartKinzanTargets, which starts the attack.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartKinzanEffect, "ax", @progbits
.globl StartKinzanEffect
StartKinzanEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartKinzanTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
