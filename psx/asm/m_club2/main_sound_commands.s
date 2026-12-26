# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_club2 801B0054 PlayClubBeam
# WHAT IT DOES: Calls StartClubBeam, which gets the attack with a card ready.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayClubBeam, "ax", @progbits
.globl PlayClubBeam
PlayClubBeam:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartClubBeam
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
