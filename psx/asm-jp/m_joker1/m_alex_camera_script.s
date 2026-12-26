# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_joker1 801B0054 StartJoker1Effect
# WHAT IT DOES: Calls StartJoker1Tasks, which gets the attack with a card ready.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.StartJoker1Effect, "ax", @progbits
.globl StartJoker1Effect
StartJoker1Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartJoker1Tasks
     nop
    lui $v0, %hi(joker1_data)
    addiu $v0, $v0, %lo(joker1_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
