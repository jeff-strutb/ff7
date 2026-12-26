# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_nadare 801B0000 StartNadareEffect
# WHAT IT DOES: Calls StartNadareTask, which starts the avalanche.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartNadareEffect, "ax", @progbits
.globl StartNadareEffect
StartNadareEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartNadareTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
