# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_spade1 801B0054 StartSpadeStrikeEffect
# WHAT IT DOES: Calls StartSpadeStrike, which gets the attack with a card ready.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartSpadeStrikeEffect, "ax", @progbits
.globl StartSpadeStrikeEffect
StartSpadeStrikeEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartSpadeStrike
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
