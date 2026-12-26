# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_joker1 801B1198 StartJoker1Creature
# WHAT IT DOES: Starts the creature at the target.
# HOW: As an effect task, PlaceJoker1Creature.
# Entry: nothing. Exit: nothing.
.section .text.StartJoker1Creature, "ax", @progbits
.globl StartJoker1Creature
StartJoker1Creature:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, %hi(PlaceJoker1Creature)
    addiu $a0, $a0, %lo(PlaceJoker1Creature)
    jal StartEffectTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
