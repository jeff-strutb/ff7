# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dia1 801B0054 PlayDiamondCoin
# WHAT IT DOES: Calls StartDiamondCoin, which gets the attack with a card ready.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayDiamondCoin, "ax", @progbits
.globl PlayDiamondCoin
PlayDiamondCoin:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartDiamondCoin
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
