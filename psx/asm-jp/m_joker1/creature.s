# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_joker1 801B0FA4 RunJoker1Creature
# WHAT IT DOES: Runs the creature at the target.
# HOW: Message 1 to the battle in frame 1 puts it at its place with the target's turn, message 2 in frame 32 lets it go on. A sound comes in frame
#      17, the hit in frame 36, the end in frame 50.
# Entry: nothing; the running task holds the place and, in stepX, the turn. Exit: nothing.
.section .text.RunJoker1Creature, "ax", @progbits
.globl RunJoker1Creature
RunJoker1Creature:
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
    bne $v1, $v0, .L801B100C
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
    j .L801B1044
     sh $v1, 0x10($v0)
.L801B100C:
    bne $v1, $v0, .L801B1034
     ori $v0, $zero, 0x20
    jal GetSoundPan
     addiu $a0, $s0, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A4
    j .L801B1044
     nop
.L801B1034:
    bne $v1, $v0, .L801B1044
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
.L801B1044:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x32
    bne $v0, $zero, .L801B105C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B105C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B10A0
     ori $v0, $zero, 0x24
    lh $v1, 0x2($s0)
    nop
    bne $v1, $v0, .L801B1090
     nop
    lui $a0, %hi(joker1_target)
    lw $a0, %lo(joker1_target)($a0)
    jal ShowTargetHit
     nop
.L801B1090:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B10A0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_joker1 801B10B4 PlaceJoker1Creature
# WHAT IT DOES: Puts the creature at the target and starts it.
# HOW: Ends the task it runs in. The place is that of one of the target's parts, the eleventh in the list of its record.
# Entry: nothing; the target's number is set. Exit: nothing.
.section .text.PlaceJoker1Creature, "ax", @progbits
.globl PlaceJoker1Creature
PlaceJoker1Creature:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(RunJoker1Creature)
    addiu $a0, $a0, %lo(RunJoker1Creature)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    sll $s1, $v0, 5
    lui $a0, %hi(joker1_target)
    lw $a0, %lo(joker1_target)($a0)
    addu $s1, $s1, $s0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D15)
    addiu $at, $at, %lo(D_80151D15)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lui $a0, %hi(joker1_target)
    lw $a0, %lo(joker1_target)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xC($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
