# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_bioga1 801B0000 PlayBio3
# WHAT IT DOES: Calls StartBio3Effect, which starts Bio3 on its targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayBio3, "ax", @progbits
.globl PlayBio3
PlayBio3:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBio3Effect
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
