# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_club1 801B0054 PlayClubQuake
# WHAT IT DOES: Calls StartClubQuake, which gets the attack with a card ready.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayClubQuake, "ax", @progbits
.globl PlayClubQuake
PlayClubQuake:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartClubQuake
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
