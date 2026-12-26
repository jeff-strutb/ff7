# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sennkoku 801B00B8 RunDeathSentence
# WHAT IT DOES: Runs the creature at the target.
# HOW: Message 1 to the battle in frame 1 puts it at its place with the target's turn, message 2 in frame 32 lets it go on. A sound comes in frame
#      17, the hit in frame 36, the end in frame 50.
# Entry: nothing; the running task holds the place and, in stepX, the turn. Exit: nothing.
.section .text.RunDeathSentence, "ax", @progbits
.globl RunDeathSentence
RunDeathSentence:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B0120
     ori $v0, $zero, 0x11
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lhu $v1, 0xC($s0)
    j .L801B0158
     sh $v1, 0x10($v0)
.L801B0120:
    bne $v1, $v0, .L801B0148
     ori $v0, $zero, 0x20
    jal GetSoundPan
     addiu $a0, $s0, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A4
    j .L801B0158
     nop
.L801B0148:
    bne $v1, $v0, .L801B0158
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
.L801B0158:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x32
    bne $v0, $zero, .L801B0170
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0170:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B01B4
     ori $v0, $zero, 0x24
    lh $v1, 0x2($s0)
    nop
    bne $v1, $v0, .L801B01A4
     nop
    lui $a0, %hi(roulette_target)
    lw $a0, %lo(roulette_target)($a0)
    jal ShowTargetHit
     nop
.L801B01A4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B01B4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
