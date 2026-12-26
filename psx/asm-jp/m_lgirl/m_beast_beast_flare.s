# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lgirl 801B0054 PlayLuckyGirl
# WHAT IT DOES: Calls StartLuckyGirl, which starts the limit break Lucky Girl.
# HOW: Hands the targets and the attacker on and gives back 0.
# Entry and exit: those of what it calls.
.section .text.PlayLuckyGirl, "ax", @progbits
.globl PlayLuckyGirl
PlayLuckyGirl:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartLuckyGirl
     nop
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
