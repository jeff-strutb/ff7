# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dia 801B0000 PlayDiamondFlash
# WHAT IT DOES: Calls StartDiamondFlash, which starts Diamond Flash.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayDiamondFlash, "ax", @progbits
.globl PlayDiamondFlash
PlayDiamondFlash:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartDiamondFlash
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
