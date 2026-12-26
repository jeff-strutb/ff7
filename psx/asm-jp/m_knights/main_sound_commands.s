# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801B0050 StartKnightsOfTheRoundSummon
# WHAT IT DOES: Calls StartKnightsScene, which starts the summon Knights of the Round.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartKnightsOfTheRoundSummon, "ax", @progbits
.globl StartKnightsOfTheRoundSummon
StartKnightsOfTheRoundSummon:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartKnightsScene
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
