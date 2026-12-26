# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_shield 801B0010 StartDoubleArmShotEffect
# WHAT IT DOES: Starts the attack with both arms.
# HOW: Sets how many frames a shot flies, and that there are two.
# Entry: a bit for each target, the attacker. Exit: nothing.
.section .text.StartDoubleArmShotEffect, "ax", @progbits
.globl StartDoubleArmShotEffect
StartDoubleArmShotEffect:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x6
    lui $at, %hi(arm_shot_flight_frames)
    sh $v0, %lo(arm_shot_flight_frames)($at)
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(arm_shot_double)
    sh $v0, %lo(arm_shot_double)($at)
    jal StartArmShotOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_shield 801B0048 StartSingleArmShotEffect
# WHAT IT DOES: Starts the attack with one arm.
# HOW: Sets how many frames a shot flies. That there is one is what the program is loaded with.
# Entry: a bit for each target, the attacker. Exit: nothing.
.section .text.StartSingleArmShotEffect, "ax", @progbits
.globl StartSingleArmShotEffect
StartSingleArmShotEffect:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x6
    sw $ra, 0x10($sp)
    lui $at, %hi(arm_shot_flight_frames)
    sh $v0, %lo(arm_shot_flight_frames)($at)
    jal StartArmShotOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_shield 801B01D8 DrawArmShotImage
# WHAT IT DOES: Draws a shot at a place of its flight, for 4 frames, so that a trail stays behind it.
# HOW: The model is turned to the way the shot flies. In the first frame it is solid. After that it is half clear and goes to black.
# Entry: nothing; the running task has the place, the way in step and in stepC which shot it is. Exit: the program's packet pointer moves on.
.section .text.DrawArmShotImage, "ax", @progbits
.globl DrawArmShotImage
DrawArmShotImage:
    addiu $sp, $sp, -0x98
    sw $ra, 0x90($sp)
    sw $s1, 0x8C($sp)
    sw $s0, 0x88($sp)
    lui $a1, %hi(D_801B0000)
    addiu $a1, $a1, %lo(D_801B0000)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x78($sp)
    sw $v1, 0x7C($sp)
    sw $a0, 0x80($sp)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x84($sp)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    jal BuildDirectionMatrix
     addiu $a0, $s1, 0xC
    lui $a0, %hi(arm_shot_angles)
    addiu $a0, $a0, %lo(arm_shot_angles)
    addiu $s0, $sp, 0x30
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    jal MulMatrix0
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    jal ScaleMatrix
     addiu $a1, $sp, 0x78
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x50
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801B0F3C)
    addiu $t0, $t0, %lo(D_801B0F3C)
    ori $v0, $zero, 0x80
    sw $v0, 0x0($t0)
    lh $v0, 0x2($s1)
    nop
    beq $v0, $zero, .L801B02DC
     ori $v1, $zero, 0x80
    ori $v1, $zero, 0x88
.L801B02DC:
    addiu $a0, $t0, -0x4
    ori $a2, $zero, 0xC
    sw $v1, 0x0($t0)
    lh $v1, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 8
    lui $at, %hi(D_801B0F42)
    sh $v0, %lo(D_801B0F42)($at)
    lh $v0, 0x16($s1)
    lui $a3, %hi(arm_shot_packet_pointer)
    lw $a3, %lo(arm_shot_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(arm_shot_models)
    addiu $at, $at, %lo(arm_shot_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0x4($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(arm_shot_packet_pointer)
    sw $v0, %lo(arm_shot_packet_pointer)($at)
    bne $v1, $zero, .L801B0370
     ori $v1, $zero, 0x4
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0370
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0370:
    lw $ra, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_shield 801B0388 MoveArmShot
# WHAT IT DOES: Moves a flying shot on and leaves an image of it at every place.
# HOW: The image is a task of its own that gets the place, the way and which shot it is.
# Entry: nothing; the running task has the place, the step and which shot it is. Exit: nothing; the task ends when the shot has arrived.
.section .text.MoveArmShot, "ax", @progbits
.globl MoveArmShot
MoveArmShot:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0478
     addu $s0, $v0, $s1
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $a0, %hi(DrawArmShotImage)
    addiu $a0, $a0, %lo(DrawArmShotImage)
    sh $v0, 0x6($s0)
    jal StartEffectTask
     sh $v1, 0x8($s0)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s0)
    addu $v0, $v0, $s1
    sh $v1, 0x4($v0)
    lhu $v1, 0x6($s0)
    nop
    sh $v1, 0x6($v0)
    lhu $v1, 0x8($s0)
    nop
    sh $v1, 0x8($v0)
    lhu $v1, 0xC($s0)
    nop
    sh $v1, 0xC($v0)
    lhu $v1, 0xE($s0)
    nop
    sh $v1, 0xE($v0)
    lhu $v1, 0x10($s0)
    nop
    sh $v1, 0x10($v0)
    lhu $v1, 0x16($s0)
    nop
    sh $v1, 0x16($v0)
    lhu $v0, 0x2($s0)
    lui $v1, %hi(arm_shot_flight_frames)
    lh $v1, %lo(arm_shot_flight_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0478
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0478:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_shield 801B07EC StartArmShotOnTarget
# WHAT IT DOES: Starts the attack on one target.
# HOW: The task that runs it gets the middle of the target, the target and the attacker.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartArmShotOnTarget, "ax", @progbits
.globl StartArmShotOnTarget
StartArmShotOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(RunArmShot)
    addiu $a0, $a0, %lo(RunArmShot)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    sh $s2, 0x1E($s0)
    sh $s1, 0x1C($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
