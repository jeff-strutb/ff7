# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_spade2 801B1380 StartSpadeHeal
# WHAT IT DOES: Starts the sparkles of healing on the target of the card, and their sound.
# HOW: The sparkles are those of Cure2. The sound comes from the side where the targets stand.
# Entry: the target's number and the attacker's, which is not used. Exit: nothing.
.section .text.StartSpadeHeal, "ax", @progbits
.globl StartSpadeHeal
StartSpadeHeal:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartCure2Sparkles
     nop
    lui $a0, %hi(spade_heal_targets)
    lw $a0, %lo(spade_heal_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x8
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
