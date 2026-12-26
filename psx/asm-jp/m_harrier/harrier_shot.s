# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_harrier 801B008C DrawHarrierShotFlame
# WHAT IT DOES: Draws the flame at the muzzle of the gun.
# HOW: The sprite is laid along the line of fire and plays over and over. Ends at 20.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawHarrierShotFlame, "ax", @progbits
.globl DrawHarrierShotFlame
DrawHarrierShotFlame:
    addiu $sp, $sp, -0x38
    lui $a0, %hi(harrier_flame_turn)
    addiu $a0, $a0, %lo(harrier_flame_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s0, $v0, $v1
    lui $a0, %hi(harrier_aim_matrix)
    addiu $a0, $a0, %lo(harrier_aim_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $a1, %hi(harrier_flame_scale)
    addiu $a1, $a1, %lo(harrier_flame_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x4($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s0)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s0)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x2($s0)
    lui $v1, %hi(D_801C9338)
    lw $v1, %lo(D_801C9338)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0140
     nop
    break 7
.L801B0140:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0158
     lui $at, 0x8000
    bne $v0, $at, .L801B0158
     nop
    break 6
.L801B0158:
    mfhi $v1
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(harrier_packet_pointer)
    lw $a3, %lo(harrier_packet_pointer)($a3)
    lui $v0, %hi(D_801C93A4)
    addiu $v0, $v0, %lo(D_801C93A4)
    addiu $a0, $v0, -0x8
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(harrier_packet_pointer)
    sw $v0, %lo(harrier_packet_pointer)($at)
    bne $v1, $zero, .L801B01C4
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B01C4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01C4:
    lw $ra, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_harrier 801B01D8 DrawHarrierShotHit
# WHAT IT DOES: Draws a hit or an explosion of the harrier shots at the target.
# HOW: Picture 0 is an explosion that flies, 1 a spark, 2 a smaller one. Ends after the last frame of the sprite.
# Entry: nothing; in the running task stepD is the picture. Exit: the packet pointer moves on.
.section .text.DrawHarrierShotHit, "ax", @progbits
.globl DrawHarrierShotHit
DrawHarrierShotHit:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x1A($s0)
    addu $a2, $zero, $zero
    sll $v0, $v0, 1
    lui $at, %hi(harrier_hit_sizes)
    addiu $at, $at, %lo(harrier_hit_sizes)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $a0, %hi(harrier_hit_request)
    addiu $a0, $a0, %lo(harrier_hit_request)
    lh $v0, 0x1A($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(harrier_packet_pointer)
    lw $a3, %lo(harrier_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(harrier_hit_animations)
    addiu $at, $at, %lo(harrier_hit_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $a2, $zero, 0xC
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($s0)
    nop
    lui $at, %hi(D_801C93C8)
    sh $v0, %lo(D_801C93C8)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(harrier_packet_pointer)
    sw $v0, %lo(harrier_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(harrier_hit_animations)
    addiu $s1, $s1, %lo(harrier_hit_animations)
    bne $v0, $zero, .L801B030C
     nop
    lh $v0, 0x1A($s0)
    nop
    bne $v0, $zero, .L801B02D4
     nop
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
    sh $v0, 0x6($s0)
    sh $v1, 0x8($s0)
.L801B02D4:
    lhu $v0, 0x2($s0)
    lh $v1, 0x1A($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B030C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B030C:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_harrier 801B0324 DrawHarrierShotBullet
# WHAT IT DOES: Moves and draws one bullet on its way to the target.
# HOW: Two models, laid along the line of fire. Ends after 8 frames.
# Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
.section .text.DrawHarrierShotBullet, "ax", @progbits
.globl DrawHarrierShotBullet
DrawHarrierShotBullet:
    addiu $sp, $sp, -0x60
    lui $a0, %hi(harrier_bullet_turn)
    addiu $a0, $a0, %lo(harrier_bullet_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     addu $s1, $v0, $v1
    lui $a0, %hi(harrier_aim_matrix)
    addiu $a0, $a0, %lo(harrier_aim_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $a1, %hi(harrier_bullet_scale)
    addiu $a1, $a1, %lo(harrier_bullet_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $s0, %hi(harrier_bullet_request)
    addiu $s0, $s0, %lo(harrier_bullet_request)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(harrier_packet_pointer)
    lw $a3, %lo(harrier_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(harrier_bullet_model_1)
    addiu $v0, $v0, %lo(harrier_bullet_model_1)
    sw $v0, 0x0($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(harrier_bullet_model_2)
    addiu $v0, $v0, %lo(harrier_bullet_model_2)
    lui $at, %hi(harrier_packet_pointer)
    sw $a3, %lo(harrier_packet_pointer)($at)
    sw $v0, 0x0($a0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(harrier_packet_pointer)
    sw $v0, %lo(harrier_packet_pointer)($at)
    bne $v1, $zero, .L801B049C
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x8($s1)
    lhu $a0, 0x10($s1)
    sh $v0, 0x4($s1)
    lhu $v0, 0x2($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s1)
    ori $v1, $zero, 0x8
    bne $v0, $v1, .L801B049C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B049C:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_harrier 801B04B4 RunHarrierShot
# WHAT IT DOES: Runs the harrier shots on one target frame by frame.
# HOW: Frame 0 moves the muzzle 200 along the line of fire and starts its flame. In each of the first 15 frames three bullets start on a small
#      circle that turns, 8 frames away from the target. Hits show in frames 5 to 14, two a frame; the body part of the first one is read from the
#      one target of the action, not from this one. Frame 15 tells the battle of the hit. Explosions fly apart in frames 16 to 18. The task ends
#      at 40.
# Entry: nothing; the running task has the place of the gun, and the target's middle as step. Exit: nothing.
.section .text.RunHarrierShot, "ax", @progbits
.globl RunHarrierShot
RunHarrierShot:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x70
    sw $s1, 0x5C($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0BFC
     addu $s4, $v0, $s1
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B05A8
     slti $v0, $v0, 0xF
    ori $v0, $zero, 0xC8
    sh $zero, 0x28($sp)
    sh $zero, 0x2A($sp)
    sh $v0, 0x2C($sp)
    lh $v0, 0x4($s4)
    lui $s0, %hi(D_801E1424)
    addiu $s0, $s0, %lo(D_801E1424)
    sw $v0, 0x0($s0)
    lh $v0, 0x6($s4)
    addiu $s0, $s0, -0x14
    lui $at, %hi(D_801E1428)
    sw $v0, %lo(D_801E1428)($at)
    lh $v0, 0x8($s4)
    nop
    lui $at, %hi(D_801E142C)
    sw $v0, %lo(D_801E142C)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x28
    addiu $a1, $s4, 0x4
    jal RotTransSV
     addiu $a2, $sp, 0x50
    lui $a0, %hi(DrawHarrierShotFlame)
    addiu $a0, $a0, %lo(DrawHarrierShotFlame)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s4)
    addu $s3, $v0, $s1
    sh $v1, 0x4($s3)
    lhu $v0, 0x6($s4)
    nop
    sh $v0, 0x6($s3)
    lhu $v0, 0x8($s4)
    nop
    sh $v0, 0x8($s3)
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0xF
.L801B05A8:
    beq $v0, $zero, .L801B0758
     nop
    lh $v0, 0x4($s4)
    lui $s0, %hi(D_801E1424)
    addiu $s0, $s0, %lo(D_801E1424)
    sw $v0, 0x0($s0)
    lh $v0, 0x6($s4)
    addiu $s0, $s0, -0x14
    lui $at, %hi(D_801E1428)
    sw $v0, %lo(D_801E1428)($at)
    lh $v0, 0x8($s4)
    nop
    lui $at, %hi(D_801E142C)
    sw $v0, %lo(D_801E142C)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v1, 0xC($s4)
    lh $v0, 0x4($s4)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B060C
     nop
    addiu $v0, $v0, 0x7
.L801B060C:
    sra $v0, $v0, 3
    sh $v0, 0x20($sp)
    lh $v1, 0xE($s4)
    lh $v0, 0x6($s4)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0630
     nop
    addiu $v0, $v0, 0x7
.L801B0630:
    sra $v0, $v0, 3
    sh $v0, 0x22($sp)
    lh $v1, 0x10($s4)
    lh $v0, 0x8($s4)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0654
     addu $s1, $zero, $zero
    addiu $v0, $v0, 0x7
.L801B0654:
    sra $v0, $v0, 3
    sh $v0, 0x24($sp)
.L801B065C:
    lui $a0, %hi(DrawHarrierShotBullet)
    addiu $a0, $a0, %lo(DrawHarrierShotBullet)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s3, $v0, $v1
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    sll $s0, $v0, 2
    addu $s0, $s0, $v0
    sll $s0, $s0, 2
    addu $s0, $s0, $v0
    sll $v0, $s0, 6
    lh $a0, 0x2($s4)
    addu $s0, $s0, $v0
    sll $a0, $a0, 9
    jal rcos
     addu $a0, $a0, $s0
    sra $v0, $v0, 5
    sh $v0, 0x18($sp)
    lh $a0, 0x2($s4)
    nop
    sll $a0, $a0, 9
    jal rsin
     addu $a0, $a0, $s0
    sra $v0, $v0, 5
    jal func_80042BE0
     sh $v0, 0x1A($sp)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addiu $a0, $sp, 0x18
    addiu $a1, $s3, 0x4
    addiu $a2, $sp, 0x50
    sra $v1, $v0, 31
    mfhi $a3
    sra $a3, $a3, 5
    subu $a3, $a3, $v1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x32
    jal RotTransSV
     sh $v0, 0x1C($sp)
    lhu $v0, 0x20($sp)
    nop
    sh $v0, 0xC($s3)
    lhu $v0, 0x22($sp)
    nop
    sh $v0, 0xE($s3)
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lhu $v1, 0x24($sp)
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B065C
     sh $v1, 0x10($s3)
.L801B0758:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x5
    sltiu $v0, $v0, 0xA
    beq $v0, $zero, .L801B09B8
     nop
    lui $s1, %hi(DrawHarrierShotHit)
    addiu $s1, $s1, %lo(DrawHarrierShotHit)
    jal StartEffectTask
     addu $a0, $s1, $zero
    sll $v0, $v0, 5
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    addu $s3, $v0, $s2
    addiu $a2, $s3, 0x4
    lui $s0, 0x51EB
    lui $a1, %hi(singleTargetActor)
    lbu $a1, %lo(singleTargetActor)($a1)
    lh $a0, 0x1C($s4)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     ori $s0, $s0, 0x851F
    jal func_80042BE0
     nop
    mult $v0, $s0
    lhu $a1, 0x4($s3)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s3)
    mult $v0, $s0
    lhu $a1, 0x6($s3)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s3)
    mult $v0, $s0
    addu $a0, $s1, $zero
    lhu $a2, 0x8($s3)
    ori $v1, $zero, 0x1
    sh $v1, 0x1A($s3)
    sra $v1, $v0, 31
    addiu $a2, $a2, -0x190
    mfhi $a1
    sra $a1, $a1, 8
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    jal StartEffectTask
     sh $a2, 0x8($s3)
    sll $v0, $v0, 5
    lh $a0, 0x1C($s4)
    addu $s3, $v0, $s2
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
     addiu $a2, $s3, 0x4
    jal func_80042BE0
     nop
    mult $v0, $s0
    lhu $a1, 0x4($s3)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s3)
    mult $v0, $s0
    lhu $a1, 0x6($s3)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s3)
    mult $v0, $s0
    lhu $a1, 0x8($s3)
    ori $v1, $zero, 0x2
    sh $v1, 0x1A($s3)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x8($s3)
.L801B09B8:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x10
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L801B0BBC
     nop
    addu $s1, $zero, $zero
    lui $s0, 0x51EB
    ori $s0, $s0, 0x851F
.L801B09DC:
    lui $a0, %hi(DrawHarrierShotHit)
    addiu $a0, $a0, %lo(DrawHarrierShotHit)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x1C($s4)
    addu $s3, $v0, $v1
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
     addiu $a2, $s3, 0x4
    jal func_80042BE0
     nop
    mult $v0, $s0
    lhu $a1, 0x4($s3)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s3)
    mult $v0, $s0
    lhu $a1, 0x6($s3)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s3)
    mult $v0, $s0
    lhu $a1, 0x8($s3)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x8($s3)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0B10
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0B10:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sll $a0, $v0, 16
    lui $at, %hi(harrier_explosion_angle)
    sh $v0, %lo(harrier_explosion_angle)($at)
    jal rcos
     sra $a0, $a0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    lui $a0, %hi(harrier_explosion_angle)
    lh $a0, %lo(harrier_explosion_angle)($a0)
    srl $v1, $v1, 11
    jal rsin
     sh $v1, 0xC($s3)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 11
    jal func_80042BE0
     sh $v1, 0x10($s3)
    subu $v0, $zero, $v0
    mult $v0, $s0
    addiu $a1, $s1, 0x1
    addu $s1, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    sh $zero, 0x1A($s3)
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B09DC
     sh $v0, 0xE($s3)
.L801B0BBC:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B0BD8
     nop
    lh $a0, 0x1C($s4)
    jal ShowTargetHit
     nop
.L801B0BD8:
    lhu $v0, 0x2($s4)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0BFC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0BFC:
    lw $ra, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_harrier 801B0C20 StartHarrierShotOnTarget
# WHAT IT DOES: Starts the task of the harrier shots for one target and aims the gun.
# HOW: The task keeps the place of the gun and, where other tasks hold their step, the middle of the target. The turn from one to the other goes to
#      a matrix all targets share.
# Entry: the target, the attacker. Exit: the matrix.
.section .text.StartHarrierShotOnTarget, "ax", @progbits
.globl StartHarrierShotOnTarget
StartHarrierShotOnTarget:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x18($sp)
    lui $a0, %hi(RunHarrierShot)
    addiu $a0, $a0, %lo(RunHarrierShot)
    sw $ra, 0x20($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $v0, $v0, 5
    lui $at, %hi(D_80151D11)
    addiu $at, $at, %lo(D_80151D11)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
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
    lh $v1, 0xC($s0)
    lh $v0, 0x4($s0)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0CE0
     sh $s1, 0x1C($s0)
    addiu $v0, $v0, 0x7
.L801B0CE0:
    sra $v0, $v0, 3
    sh $v0, 0x10($sp)
    lh $v1, 0xE($s0)
    lh $v0, 0x6($s0)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0D04
     nop
    addiu $v0, $v0, 0x7
.L801B0D04:
    sra $v0, $v0, 3
    sh $v0, 0x12($sp)
    lh $v1, 0x10($s0)
    lh $v0, 0x8($s0)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0D28
     nop
    addiu $v0, $v0, 0x7
.L801B0D28:
    sra $v0, $v0, 3
    sh $v0, 0x14($sp)
    lui $a1, %hi(harrier_aim_matrix)
    addiu $a1, $a1, %lo(harrier_aim_matrix)
    jal BuildDirectionMatrix
     addiu $a0, $sp, 0x10
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_harrier 801B0D58 StartHarrierShot
# WHAT IT DOES: Loads the textures of the harrier shots, starts them for every target and plays the sound.
# HOW: The first task changes the packet buffer each frame. The targets follow each other with a pause of 4.
# Entry: the mask of the targets, the attacker. Exit: nothing.
.section .text.StartHarrierShot, "ax", @progbits
.globl StartHarrierShot
StartHarrierShot:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(HarrierShotPacketBufferTask)
    addiu $a0, $a0, %lo(HarrierShotPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(harrier_textures)
    addiu $a0, $a0, %lo(harrier_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartHarrierShotOnTarget)
    addiu $a3, $a3, %lo(StartHarrierShotOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x65
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
