# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_spade1 801B0F9C AwaitSpadeStrikeEnd
# WHAT IT DOES: Shows the hit when the card of spades has reached the target.
# HOW: Waits until frame 90, then starts the mark of the blow and its sound. There are two marks; the attacker's turn, kept behind the place where
#      he draws the card, tells which one. The target is hit one frame later, and the task ends after frame 96.
# Entry: nothing; the running task has the target's place. Exit: nothing.
.section .text.AwaitSpadeStrikeEnd, "ax", @progbits
.globl AwaitSpadeStrikeEnd
AwaitSpadeStrikeEnd:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B107C
     addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x5A
    bne $v1, $v0, .L801B103C
     ori $v0, $zero, 0x5B
    lui $v0, %hi(D_801CAD96)
    lhu $v0, %lo(D_801CAD96)($v0)
    nop
    addiu $v0, $v0, -0x400
    sltiu $v0, $v0, 0x800
    beq $v0, $zero, .L801B1008
     ori $a1, $zero, 0x115
    lui $a0, %hi(spade_strike_target)
    lw $a0, %lo(spade_strike_target)($a0)
    j .L801B1014
     nop
.L801B1008:
    lui $a0, %hi(spade_strike_target)
    lw $a0, %lo(spade_strike_target)($a0)
    ori $a1, $zero, 0x15
.L801B1014:
    jal StartHitMark
     nop
    jal GetSoundPan
     addiu $a0, $s0, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xE3
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x5B
.L801B103C:
    bne $v1, $v0, .L801B1054
     nop
    lui $a0, %hi(spade_strike_target)
    lw $a0, %lo(spade_strike_target)($a0)
    jal ShowTargetHit
     nop
.L801B1054:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x60
    bne $v0, $zero, .L801B106C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B106C:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B107C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
