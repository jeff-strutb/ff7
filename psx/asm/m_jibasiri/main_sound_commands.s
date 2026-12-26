# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_jibasiri 801B0000 StartJibasiriEffect
# WHAT IT DOES: Calls StartJibasiriTargets, which starts the attack on the targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartJibasiriEffect, "ax", @progbits
.globl StartJibasiriEffect
StartJibasiriEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartJibasiriTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
