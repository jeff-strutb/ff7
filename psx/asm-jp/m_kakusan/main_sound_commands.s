# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kakusan 801B0000 StartKakusanEffect
# WHAT IT DOES: Calls StartKakusanTask, which starts the attack.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartKakusanEffect, "ax", @progbits
.globl StartKakusanEffect
StartKakusanEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartKakusanTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
