# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_konoha 801B0000 StartKonohaEffect
# WHAT IT DOES: Calls StartKonohaTask, which starts the attack with the leaves.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartKonohaEffect, "ax", @progbits
.globl StartKonohaEffect
StartKonohaEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartKonohaTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
