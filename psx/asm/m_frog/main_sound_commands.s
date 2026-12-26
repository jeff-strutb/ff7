# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_frog 801B0008 PlayFrogRay
# WHAT IT DOES: Calls StartFrogRay, which starts the whole effect.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayFrogRay, "ax", @progbits
.globl PlayFrogRay
PlayFrogRay:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartFrogRay
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
