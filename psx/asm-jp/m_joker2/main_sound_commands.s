# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_joker2 801B0054 StartJoker2Effect
# WHAT IT DOES: Calls StartJoker2Tasks, which gets the attack with a card ready.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartJoker2Effect, "ax", @progbits
.globl StartJoker2Effect
StartJoker2Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartJoker2Tasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
