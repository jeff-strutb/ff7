# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_bioga2 801B0000 PlayBio3All
# WHAT IT DOES: Calls StartBio3AllEffect, which starts Bio3 on all targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayBio3All, "ax", @progbits
.globl PlayBio3All
PlayBio3All:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBio3AllEffect
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
