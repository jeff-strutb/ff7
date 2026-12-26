# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dia2 801B0054 PlayDiamondSilence
# WHAT IT DOES: Calls StartDiamondSilence, which gets the attack with a card ready.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayDiamondSilence, "ax", @progbits
.globl PlayDiamondSilence
PlayDiamondSilence:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartDiamondSilence
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
