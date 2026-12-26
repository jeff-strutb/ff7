# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_berserk 801B0018 PlayBerserk
# WHAT IT DOES: Calls StartBerserkEffect, which starts Berserk.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayBerserk, "ax", @progbits
.globl PlayBerserk
PlayBerserk:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBerserkEffect
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
