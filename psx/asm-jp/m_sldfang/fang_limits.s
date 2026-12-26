# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sldfang 801B27B8 DirectSledFangTask
# WHAT IT DOES: Runs Sled Fang: starts the trails and the shards, each in its frame.
# HOW: In frame 12 three trails and the sound of the run. In frame 27 the shards, above the target's place at the height of the attacker's middle,
#      with the sound of the blow; then the task ends.
# Entry: nothing; the running task has the target's middle and the next free trail. Exit: new tasks.
.section .text.DirectSledFangTask, "ax", @progbits
.globl DirectSledFangTask
DirectSledFangTask:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v0, $zero, .L801B29CC
     sw $s0, 0x18($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L801B2918
     ori $v0, $zero, 0x1B
    lh $s1, 0x14($s4)
    addu $s6, $zero, $zero
    addu $s5, $zero, $zero
    sll $v0, $s1, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    subu $v0, $v0, $s1
    sll $s3, $v0, 2
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $s2, $v0, 6
.L801B283C:
    lui $a0, %hi(DrawFangTrailTask)
    addiu $a0, $a0, %lo(DrawFangTrailTask)
    jal StartEffectTask
     addiu $s6, $s6, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v1, $v0, $v1
    lui $s0, %hi(fang_trail_points)
    addiu $s0, $s0, %lo(fang_trail_points)
    addu $s0, $s2, $s0
    addu $a2, $s0, $zero
    sh $s1, 0x14($v1)
    addiu $s1, $s1, 0x1
    sh $s5, 0xC($v1)
    lui $a0, %hi(fang_attacker)
    lw $a0, %lo(fang_attacker)($a0)
    ori $v0, $zero, 0x78
    sh $v0, 0x10($v1)
    addiu $v0, $zero, -0x258
    sh $v0, 0x12($v1)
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
     addiu $s5, $s5, 0x550
    lui $a0, %hi(fang_trails)
    addiu $a0, $a0, %lo(fang_trails)
    addu $a0, $s3, $a0
    addiu $v0, $zero, -0x17C
    lui $at, %hi(D_801D6536)
    addiu $at, $at, %lo(D_801D6536)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal AddFangTrailPoint
     addu $a1, $s0, $zero
    addiu $s3, $s3, 0x6C
    slti $v0, $s6, 0x3
    bne $v0, $zero, .L801B283C
     addiu $s2, $s2, 0xC0
    sh $s1, 0x14($s4)
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x186
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x1B
.L801B2918:
    bne $v1, $v0, .L801B29BC
     nop
    lui $a0, %hi(fang_attacker)
    lw $a0, %lo(fang_attacker)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lui $a0, %hi(StartSledFangShardsTask)
    addiu $a0, $a0, %lo(StartSledFangShardsTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s4)
    addu $v1, $v0, $v1
    sh $a0, 0x4($v1)
    lhu $v0, 0x12($sp)
    nop
    sh $v0, 0x6($v1)
    lhu $v0, 0x8($s4)
    addiu $a0, $v1, 0x4
    sh $v0, 0x8($v1)
    addiu $v0, $zero, -0x1
    jal GetSoundPan
     sh $v0, 0x0($s4)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A3
.L801B29BC:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B29CC:
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_sldfang 801B29F8 DirectBloodFangTask
# WHAT IT DOES: Runs Blood Fang: starts the trails, the smoke and the shards, each in its frame.
# HOW: As Sled Fang. In frame 21 three wider trails join the first three. The burst gets a radius from the attacker's body, 1900 at most, which it
#      does not use.
# Entry: nothing; the running task has the target's middle and the next free trail. Exit: new tasks.
.section .text.DirectBloodFangTask, "ax", @progbits
.globl DirectBloodFangTask
DirectBloodFangTask:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v0, $zero, .L801B2D54
     sw $s0, 0x18($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s6, $v0, $v1
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L801B2B58
     ori $v0, $zero, 0x15
    lh $s1, 0x14($s6)
    addu $s2, $zero, $zero
    addu $s5, $zero, $zero
    sll $v0, $s1, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    subu $v0, $v0, $s1
    sll $s4, $v0, 2
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $s3, $v0, 6
.L801B2A7C:
    lui $a0, %hi(DrawFangTrailTask)
    addiu $a0, $a0, %lo(DrawFangTrailTask)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a1, $v0, $v1
    lui $s0, %hi(fang_trail_points)
    addiu $s0, $s0, %lo(fang_trail_points)
    addu $s0, $s3, $s0
    addu $a2, $s0, $zero
    sh $s1, 0x14($a1)
    addiu $s1, $s1, 0x1
    sh $s5, 0xC($a1)
    lui $a0, %hi(fang_attacker)
    lw $a0, %lo(fang_attacker)($a0)
    ori $v0, $zero, 0x78
    sh $v0, 0x10($a1)
    addiu $v0, $zero, -0x258
    sh $v0, 0x12($a1)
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
     addiu $s5, $s5, 0x550
    lui $a0, %hi(fang_trails)
    addiu $a0, $a0, %lo(fang_trails)
    addu $a0, $s4, $a0
    addiu $v0, $zero, -0x17C
    lui $at, %hi(D_801D6536)
    addiu $at, $at, %lo(D_801D6536)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    jal AddFangTrailPoint
     addu $a1, $s0, $zero
    addiu $s4, $s4, 0x6C
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801B2A7C
     addiu $s3, $s3, 0xC0
    sh $s1, 0x14($s6)
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x186
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x15
.L801B2B58:
    bne $v1, $v0, .L801B2C50
     nop
    lh $s1, 0x14($s6)
    addu $s2, $zero, $zero
    ori $s5, $zero, 0x3E8
    sll $v0, $s1, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    subu $v0, $v0, $s1
    sll $s4, $v0, 2
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $s3, $v0, 6
.L801B2B8C:
    lui $a0, %hi(DrawBloodFangTrailTask)
    addiu $a0, $a0, %lo(DrawBloodFangTrailTask)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a1, $v0, $v1
    lui $s0, %hi(fang_trail_points)
    addiu $s0, $s0, %lo(fang_trail_points)
    addu $s0, $s3, $s0
    addu $a2, $s0, $zero
    sh $s1, 0x14($a1)
    addiu $s1, $s1, 0x1
    sh $s5, 0xC($a1)
    lui $a0, %hi(fang_attacker)
    lw $a0, %lo(fang_attacker)($a0)
    ori $v0, $zero, 0x12C
    sh $v0, 0x10($a1)
    addiu $v0, $zero, -0x320
    sh $v0, 0x12($a1)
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
     addiu $s5, $s5, 0x550
    lui $a0, %hi(fang_trails)
    addiu $a0, $a0, %lo(fang_trails)
    addu $a0, $s4, $a0
    addiu $v0, $zero, -0x17C
    lui $at, %hi(D_801D6536)
    addiu $at, $at, %lo(D_801D6536)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    jal AddFangTrailPoint
     addu $a1, $s0, $zero
    addiu $s4, $s4, 0x6C
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801B2B8C
     addiu $s3, $s3, 0xC0
    sh $s1, 0x14($s6)
.L801B2C50:
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x1B
    bne $v1, $v0, .L801B2D44
     nop
    lui $a0, %hi(fang_attacker)
    lw $a0, %lo(fang_attacker)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lui $a0, %hi(StartBloodFangBurstTask)
    addiu $a0, $a0, %lo(StartBloodFangBurstTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s6)
    addu $a1, $v0, $v1
    sh $a0, 0x4($a1)
    lui $a0, %hi(fang_attacker)
    lw $a0, %lo(fang_attacker)($a0)
    lhu $v0, 0x12($sp)
    sll $v1, $a0, 1
    sh $v0, 0x6($a1)
    lhu $v0, 0x8($s6)
    addu $v1, $v1, $a0
    sh $v0, 0x8($a1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    addiu $s2, $v0, 0x100
    slti $v0, $s2, 0x76D
    bne $v0, $zero, .L801B2D24
     addiu $a0, $a1, 0x4
    ori $s2, $zero, 0x76C
.L801B2D24:
    addiu $v0, $zero, -0x1
    sh $s2, 0xC($a1)
    jal GetSoundPan
     sh $v0, 0x0($s6)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A3
.L801B2D44:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
.L801B2D54:
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_sldfang 801B2D80 SetUpSledFangTask
# WHAT IT DOES: Gets Sled Fang ready and starts it.
# HOW: Runs as a task for one frame. Notes the target's middle, sets blue colours and the turning speeds of both kinds of trails, and empties the
#      trails.
# Entry: nothing; the target is in a global. Exit: this task ends, the timetable of Sled Fang runs.
.section .text.SetUpSledFangTask, "ax", @progbits
.globl SetUpSledFangTask
SetUpSledFangTask:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(DirectSledFangTask)
    addiu $a0, $a0, %lo(DirectSledFangTask)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    lui $a0, %hi(fang_target)
    lw $a0, %lo(fang_target)($a0)
    addu $s0, $s0, $s1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    ori $v0, $zero, 0x20
    sh $zero, 0x14($s0)
    lui $at, %hi(fang_trail_look)
    sb $v0, %lo(fang_trail_look)($at)
    lui $at, %hi(D_801D69B5)
    sb $v0, %lo(D_801D69B5)($at)
    ori $v0, $zero, 0x88
    ori $v1, $zero, 0x8
    lui $at, %hi(D_801D69B6)
    sb $v0, %lo(D_801D69B6)($at)
    addiu $v0, $zero, -0x30
    lui $at, %hi(D_801D69BC)
    sw $v0, %lo(D_801D69BC)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(D_801D69C0)
    sw $v0, %lo(D_801D69C0)($at)
    ori $v0, $zero, 0x28
    lui $at, %hi(blood_fang_trail_look)
    sb $v0, %lo(blood_fang_trail_look)($at)
    lui $at, %hi(D_801D69C5)
    sb $v0, %lo(D_801D69C5)($at)
    ori $v0, $zero, 0xA0
    lui $at, %hi(D_801D69C6)
    sb $v0, %lo(D_801D69C6)($at)
    addiu $v0, $zero, -0x90
    lui $at, %hi(D_801D69CC)
    sw $v0, %lo(D_801D69CC)($at)
    ori $v0, $zero, 0x52
    lui $at, %hi(D_801D69B8)
    sb $zero, %lo(D_801D69B8)($at)
    lui $at, %hi(D_801D69B9)
    sb $zero, %lo(D_801D69B9)($at)
    lui $at, %hi(D_801D69BA)
    sb $v1, %lo(D_801D69BA)($at)
    lui $at, %hi(D_801D69C8)
    sb $zero, %lo(D_801D69C8)($at)
    lui $at, %hi(D_801D69C9)
    sb $zero, %lo(D_801D69C9)($at)
    lui $at, %hi(D_801D69CA)
    sb $v1, %lo(D_801D69CA)($at)
    lui $at, %hi(D_801D69D0)
    sw $v0, %lo(D_801D69D0)($at)
    jal ClearFangTrails
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_sldfang 801B2ED4 SetUpBloodFangTask
# WHAT IT DOES: Gets Blood Fang ready and starts it.
# HOW: As for Sled Fang, with red colours.
# Entry: nothing; the target is in a global. Exit: this task ends, the timetable of Blood Fang runs.
.section .text.SetUpBloodFangTask, "ax", @progbits
.globl SetUpBloodFangTask
SetUpBloodFangTask:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(DirectBloodFangTask)
    addiu $a0, $a0, %lo(DirectBloodFangTask)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    lui $a0, %hi(fang_target)
    lw $a0, %lo(fang_target)($a0)
    addu $s0, $s0, $s1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    ori $v0, $zero, 0x88
    sh $zero, 0x14($s0)
    lui $at, %hi(fang_trail_look)
    sb $v0, %lo(fang_trail_look)($at)
    ori $v0, $zero, 0x20
    ori $v1, $zero, 0x8
    lui $at, %hi(D_801D69B5)
    sb $v0, %lo(D_801D69B5)($at)
    lui $at, %hi(D_801D69B6)
    sb $v0, %lo(D_801D69B6)($at)
    addiu $v0, $zero, -0x30
    lui $at, %hi(D_801D69BC)
    sw $v0, %lo(D_801D69BC)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(D_801D69C0)
    sw $v0, %lo(D_801D69C0)($at)
    ori $v0, $zero, 0xA0
    lui $at, %hi(blood_fang_trail_look)
    sb $v0, %lo(blood_fang_trail_look)($at)
    ori $v0, $zero, 0x28
    lui $at, %hi(D_801D69C5)
    sb $v0, %lo(D_801D69C5)($at)
    lui $at, %hi(D_801D69C6)
    sb $v0, %lo(D_801D69C6)($at)
    addiu $v0, $zero, -0x90
    lui $at, %hi(D_801D69CC)
    sw $v0, %lo(D_801D69CC)($at)
    ori $v0, $zero, 0x52
    lui $at, %hi(D_801D69B8)
    sb $v1, %lo(D_801D69B8)($at)
    lui $at, %hi(D_801D69B9)
    sb $zero, %lo(D_801D69B9)($at)
    lui $at, %hi(D_801D69BA)
    sb $zero, %lo(D_801D69BA)($at)
    lui $at, %hi(D_801D69C8)
    sb $v1, %lo(D_801D69C8)($at)
    lui $at, %hi(D_801D69C9)
    sb $zero, %lo(D_801D69C9)($at)
    lui $at, %hi(D_801D69CA)
    sb $zero, %lo(D_801D69CA)($at)
    lui $at, %hi(D_801D69D0)
    sw $v0, %lo(D_801D69D0)($at)
    jal ClearFangTrails
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_sldfang 801B3028 StartFangLimit
# WHAT IT DOES: Starts Sled Fang or Blood Fang.
# HOW: Starts the task of the packet buffers, loads the textures and takes the first of the targets. The rest begins with the next frame.
# Entry: the targets as bits, the attacker, whether it is Blood Fang. Exit: the globals of the attack are set.
.section .text.StartFangLimit, "ax", @progbits
.globl StartFangLimit
StartFangLimit:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    lui $a0, %hi(FangPacketBufferTask)
    addiu $a0, $a0, %lo(FangPacketBufferTask)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     addu $s2, $a2, $zero
    lui $a0, %hi(fang_textures)
    addiu $a0, $a0, %lo(fang_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(fang_packet_task)
    sw $v0, %lo(fang_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    lui $at, %hi(fang_targets)
    sw $s0, %lo(fang_targets)($at)
.L801B3098:
    srav $v0, $s0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B30BC
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B30BC
     nop
    lui $at, %hi(fang_target)
    sw $v1, %lo(fang_target)($at)
.L801B30BC:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B3098
     nop
    lui $at, %hi(fang_attacker)
    sw $s1, %lo(fang_attacker)($at)
    lui $a0, %hi(SetUpSledFangTask)
    addiu $a0, $a0, %lo(SetUpSledFangTask)
    beq $s2, $zero, .L801B30EC
     nop
    lui $a0, %hi(SetUpBloodFangTask)
    addiu $a0, $a0, %lo(SetUpBloodFangTask)
.L801B30EC:
    jal StartEffectTask
     nop
    lui $at, %hi(fang_next_shard)
    sw $zero, %lo(fang_next_shard)($at)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
