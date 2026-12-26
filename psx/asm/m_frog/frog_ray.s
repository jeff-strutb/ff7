# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_frog 801B11CC DrawFrogRaySpark
# WHAT IT DOES: Draws a spark that runs along a beam.
# HOW: Shows two animations one after the other and ends after the second.
# Entry: nothing; the running task holds the place, and in stepD which animation it is. Exit: the packet pointer moves on.
.section .text.DrawFrogRaySpark, "ax", @progbits
.globl DrawFrogRaySpark
DrawFrogRaySpark:
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lui $v0, %hi(D_801B0000)
    lw $v0, %lo(D_801B0000)($v0)
    lui $v1, %hi(D_801B0004)
    lw $v1, %lo(D_801B0004)($v1)
    sw $v0, 0x10($sp)
    sw $v1, 0x14($sp)
    ori $a1, $zero, 0x2400
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $a0, %hi(frog_spark_request)
    addiu $a0, $a0, %lo(frog_spark_request)
    addiu $s1, $sp, 0x10
    lh $v0, 0x1A($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(frog_packets)
    lw $a3, %lo(frog_packets)($a3)
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lw $v0, 0x0($v0)
    ori $a2, $zero, 0xC
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($s0)
    nop
    lui $at, %hi(D_801CAA68)
    sh $v0, %lo(D_801CAA68)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(frog_packets)
    sw $v0, %lo(frog_packets)($at)
    bne $v1, $zero, .L801B12D0
     nop
    lhu $v1, 0x2($s0)
    lh $a0, 0x1A($s0)
    addiu $v1, $v1, 0x1
    sll $v0, $a0, 2
    addu $v0, $v0, $s1
    sh $v1, 0x2($s0)
    lw $v0, 0x0($v0)
    sll $v1, $v1, 16
    lw $v0, 0x4($v0)
    sra $v1, $v1, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B12D0
     nop
    bne $a0, $zero, .L801B12CC
     addiu $v0, $zero, -0x1
    ori $v0, $zero, 0x1
    sh $v0, 0x1A($s0)
    j .L801B12D0
     sh $zero, 0x2($s0)
.L801B12CC:
    sh $v0, 0x0($s0)
.L801B12D0:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_frog 801B12E8 DrawFrogRayCover
# WHAT IT DOES: Draws one puff of the light that covers the target.
# HOW: A sprite at three times its size. It ends after its last picture.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawFrogRayCover, "ax", @progbits
.globl DrawFrogRayCover
DrawFrogRayCover:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x3000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801CAA74)
    addiu $v1, $v1, %lo(D_801CAA74)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(frog_packets)
    lw $a3, %lo(frog_packets)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(frog_packets)
    sw $v0, %lo(frog_packets)($at)
    bne $v1, $zero, .L801B138C
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(frog_cover_frames)
    lw $v1, %lo(frog_cover_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B138C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B138C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_frog 801B13A0 DrawFrogRayFlash
# WHAT IT DOES: Draws the flash that bursts out of the target.
# HOW: Only the place goes through the camera's matrix, so the model faces the camera. It grows and fades for 15 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawFrogRayFlash, "ax", @progbits
.globl DrawFrogRayFlash
DrawFrogRayFlash:
    addiu $sp, $sp, -0x68
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B13D0:
    sll $v0, $a0, 16
    addiu $v1, $a0, 0x1
    addu $a0, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0xC($v0)
    sh $zero, 0x6($v0)
    bne $v1, $zero, .L801B13D0
     sh $zero, 0x0($v0)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x24
    jal RotTrans
     addiu $a2, $sp, 0x50
    lui $a0, %hi(frog_flash_turn)
    addiu $a0, $a0, %lo(frog_flash_turn)
    addiu $s0, $sp, 0x30
    lh $v1, 0x2($s1)
    addu $a1, $s0, $zero
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x400
    sh $v0, 0x20($sp)
    sh $v0, 0x18($sp)
    jal RotMatrixYXZ
     sh $v0, 0x10($sp)
    addiu $a0, $sp, 0x10
    jal MulMatrix
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801CAA82)
    addiu $v1, $v1, %lo(D_801CAA82)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(frog_packets)
    lw $a3, %lo(frog_packets)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 8
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(frog_packets)
    sw $v0, %lo(frog_packets)($at)
    bne $v1, $zero, .L801B1500
     ori $v1, $zero, 0xF
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1500
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1500:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_frog 801B1518 DrawFrogRay
# WHAT IT DOES: Draws one of the four beams.
# HOW: The beam sways round the line to the target, two beams to one side and two to the other. Beams 0 and 2 have another model, change their
#      brightness three times as fast and leave a spark at their far end in every frame. The level rises for 8 frames and falls from frame 25 on.
# Entry: nothing; the running task holds the place, the beam's scale in valueC, its length in valueD and its number in stepD. Exit: the packet
#        pointer moves on. It is declared to return a number, but returns none.
.section .text.DrawFrogRay, "ax", @progbits
.globl DrawFrogRay
DrawFrogRay:
    addiu $sp, $sp, -0x90
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x88($sp)
    sw $s1, 0x84($sp)
    sw $s0, 0x80($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $a0, 0x2($s1)
    lhu $s0, 0x1A($s1)
    sll $a0, $a0, 8
    sll $s0, $s0, 16
    sra $s0, $s0, 17
    sll $s0, $s0, 1
    jal rsin
     addiu $s0, $s0, -0x1
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v0, $v0, 31
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    mfhi $v1
    sra $v1, $v1, 4
    subu $v1, $v1, $v0
    mult $v1, $s0
    mflo $v0
    sh $v0, 0x50($sp)
    sh $v0, 0x58($sp)
    lh $a0, 0x2($s1)
    jal rsin
     sll $a0, $a0, 7
    sra $v0, $v0, 5
    mult $v0, $s0
    addiu $a0, $sp, 0x50
    lhu $v0, 0x50($sp)
    addiu $a1, $sp, 0x10
    sh $zero, 0x54($sp)
    sh $zero, 0x5C($sp)
    addiu $v0, $v0, -0x400
    sh $v0, 0x50($sp)
    mflo $v0
    sh $v0, 0x52($sp)
    jal RotMatrixYXZ
     sh $v0, 0x5A($sp)
    lui $a0, %hi(frog_ray_direction)
    addiu $a0, $a0, %lo(frog_ray_direction)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x68
    lh $v1, 0x14($s1)
    ori $v0, $zero, 0x3000
    sw $v0, 0x70($sp)
    sw $v0, 0x68($sp)
    jal ScaleMatrix
     sw $v1, 0x6C($sp)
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
    lui $v1, %hi(frog_ray_model_first)
    addiu $v1, $v1, %lo(frog_ray_model_first)
    lhu $v0, 0x1A($s1)
    lui $a0, %hi(frog_ray_request)
    addiu $a0, $a0, %lo(frog_ray_request)
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B167C
     addiu $a1, $a0, 0xA
    lui $v1, %hi(frog_ray_model_second)
    addiu $v1, $v1, %lo(frog_ray_model_second)
.L801B167C:
    sw $v1, 0x0($a0)
    lhu $v0, 0x1A($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B16B8
     ori $v1, $zero, 0x1000
    lui $v0, %hi(frog_ray_level)
    lh $v0, %lo(frog_ray_level)($v0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 5
    ori $v0, $zero, 0x1000
    j .L801B16CC
     subu $v0, $v0, $v1
.L801B16B8:
    lui $v0, %hi(frog_ray_level)
    lh $v0, %lo(frog_ray_level)($v0)
    nop
    sll $v0, $v0, 5
    subu $v0, $v1, $v0
.L801B16CC:
    lui $a0, %hi(frog_ray_request)
    addiu $a0, $a0, %lo(frog_ray_request)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($a1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(frog_packets)
    lw $a3, %lo(frog_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(frog_packets)
    sw $v0, %lo(frog_packets)($at)
    bne $v1, $zero, .L801B1860
     nop
    lhu $v0, 0x1A($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B17E0
     nop
    lui $a0, %hi(DrawFrogRaySpark)
    addiu $a0, $a0, %lo(DrawFrogRaySpark)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lhu $v1, 0x4($s1)
    addu $s0, $s0, $v0
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    addiu $a0, $sp, 0x58
    sh $v0, 0x8($s0)
    sh $zero, 0x60($sp)
    sh $zero, 0x62($sp)
    lhu $v0, 0x18($s1)
    addiu $a1, $sp, 0x10
    jal RotMatrixYXZ
     sh $v0, 0x64($sp)
    lui $a0, %hi(frog_ray_direction)
    addiu $a0, $a0, %lo(frog_ray_direction)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s0)
    addiu $a0, $sp, 0x10
    jal SetRotMatrix
     sw $v0, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x60
    addiu $a1, $s0, 0x4
    jal RotTransSV
     addiu $a2, $sp, 0x78
    sh $zero, 0xC($s0)
    lhu $v0, 0xE($s1)
    sh $zero, 0x10($s0)
    sh $zero, 0x1A($s0)
    sh $v0, 0xE($s0)
.L801B17E0:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B180C
     nop
    lui $v0, %hi(frog_ray_level)
    lhu $v0, %lo(frog_ray_level)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(frog_ray_level)
    sh $v0, %lo(frog_ray_level)($at)
.L801B180C:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x19
    bne $v0, $zero, .L801B1838
     ori $v1, $zero, 0x20
    lui $v0, %hi(frog_ray_level)
    lhu $v0, %lo(frog_ray_level)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(frog_ray_level)
    sh $v0, %lo(frog_ray_level)($at)
.L801B1838:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1860
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1860:
    lw $ra, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_frog 801B1878 RunFrogRay
# WHAT IT DOES: Runs the ray at one target frame by frame.
# HOW: Frame 0 starts the four beams, 35 the flash, 45 plays a sound. From 45 to 64 five puffs in each frame cover the target from its middle up
#      to its height. Frame 50 tells the battle how the target was hit. Frame 80 brings the stage's light back and ends it.
# Entry: nothing; the running task holds the place of the ray, the target's place in step, the target's size in valueC and the target.
#        Exit: nothing.
.section .text.RunFrogRay, "ax", @progbits
.globl RunFrogRay
RunFrogRay:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B1CB4
     addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B1A14
     nop
    lhu $v1, 0xC($s1)
    lhu $v0, 0x4($s1)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    lui $at, %hi(frog_ray_way)
    sh $v1, %lo(frog_ray_way)($at)
    lhu $v1, 0xE($s1)
    lhu $v0, 0x6($s1)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    lui $at, %hi(D_801CAAC2)
    sh $v1, %lo(D_801CAAC2)($at)
    lhu $v1, 0x10($s1)
    lhu $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    addu $s2, $zero, $zero
    lui $at, %hi(D_801CAAC4)
    sh $v1, %lo(D_801CAAC4)($at)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $s3, $v1, 8
    sra $s4, $s3, 31
.L801B1978:
    lui $a0, %hi(DrawFrogRay)
    addiu $a0, $a0, %lo(DrawFrogRay)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s1)
    addu $s0, $v0, $v1
    sh $a0, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x8($s0)
    lh $v1, 0xC($s1)
    lh $a0, 0x4($s1)
    lh $v0, 0x10($s1)
    lh $a1, 0x8($s1)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $v1, 0x5D9F
    ori $v1, $v1, 0x7391
    mult $s3, $v1
    addiu $v1, $s2, 0x1
    sh $s2, 0x1A($s0)
    addu $s2, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x4
    sh $v0, 0xE($s0)
    sh $s5, 0x18($s0)
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $s4
    bne $v1, $zero, .L801B1978
     sh $v0, 0x14($s0)
.L801B1A14:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x23
    bne $v1, $v0, .L801B1A84
     ori $v0, $zero, 0x2D
    lui $a0, %hi(DrawFrogRayFlash)
    addiu $a0, $a0, %lo(DrawFrogRayFlash)
    jal StartEffectTask
     nop
    lui $s0, %hi(D_8016297C)
    addiu $s0, $s0, %lo(D_8016297C)
    sll $v0, $v0, 5
    lh $a0, 0x1C($s1)
    addu $a2, $v0, $s0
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
     nop
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x2D
.L801B1A84:
    bne $v1, $v0, .L801B1A98
     ori $a0, $zero, 0x134
    lh $a1, 0x1C($s1)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B1A98:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x2D
    sltiu $v0, $v0, 0x14
    beq $v0, $zero, .L801B1C0C
     nop
    addu $s2, $zero, $zero
    addiu $s4, $sp, 0x20
.L801B1AB8:
    lui $a0, %hi(DrawFrogRayCover)
    addiu $a0, $a0, %lo(DrawFrogRayCover)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lh $a0, 0x1C($s1)
    addiu $s3, $s0, 0x4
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
     addu $a2, $s3, $zero
    jal func_80042DA8
     nop
    lh $v1, 0x14($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1B34
     nop
    break 7
.L801B1B34:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1B4C
     lui $at, 0x8000
    bne $v0, $at, .L801B1B4C
     nop
    break 6
.L801B1B4C:
    mfhi $v1
    sh $zero, 0x14($sp)
    sh $zero, 0x10($sp)
    jal func_80042DA8
     sh $v1, 0x12($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1B74
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1B74:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x18($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1B94
     addiu $a0, $sp, 0x18
    addiu $v0, $v1, 0xFFF
.L801B1B94:
    addu $a1, $s4, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x1C($sp)
    jal RotMatrixYXZ
     sh $zero, 0x1A($sp)
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s0)
    addu $a0, $s4, $zero
    jal SetRotMatrix
     sw $v0, 0x3C($sp)
    jal SetTransMatrix
     addu $a0, $s4, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $s3, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x40
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B1AB8
     nop
.L801B1C0C:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x32
    bne $v1, $v0, .L801B1C84
     nop
    lui $v0, %hi(barrier_targets)
    lh $v0, %lo(barrier_targets)($v0)
    lh $v1, 0x1C($s1)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B1C6C
     ori $a0, $zero, 0x6
    lui $v0, %hi(hitTargetMask)
    lh $v0, %lo(hitTargetMask)($v0)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1C6C
     ori $a0, $zero, 0x4
    jal NewEffectMessage
     ori $a0, $zero, 0x4
    addu $v1, $v0, $zero
    j .L801B1C78
     sh $zero, 0x10($v1)
.L801B1C6C:
    jal NewEffectMessage
     nop
    addu $v1, $v0, $zero
.L801B1C78:
    lhu $v0, 0x1C($s1)
    nop
    sh $v0, 0x0($v1)
.L801B1C84:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x50
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1CB4
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1CB4:
    lw $ra, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_frog 801B1CDC StartFrogRayOnTarget
# WHAT IT DOES: Starts the ray at one target.
# HOW: Notes the places of the attacker's part the ray comes from and of the target's middle, makes the matrix that points from one to the
#      other, and plays the ray's sound.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartFrogRayOnTarget, "ax", @progbits
.globl StartFrogRayOnTarget
StartFrogRayOnTarget:
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x24($sp)
    addu $s3, $a1, $zero
    lui $a0, %hi(RunFrogRay)
    addiu $a0, $a0, %lo(RunFrogRay)
    sw $ra, 0x28($sp)
    sw $s1, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x18($sp)
    addu $a0, $s3, $zero
    sll $a1, $s3, 1
    addu $a1, $a1, $s3
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s3
    sll $v1, $v1, 2
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    lui $at, %hi(D_80151918)
    addiu $at, $at, %lo(D_80151918)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    addu $a0, $s2, $zero
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0xC
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lhu $v1, 0xC($s1)
    lhu $a0, 0x4($s1)
    sh $s2, 0x1C($s1)
    addiu $v0, $v0, 0xC8
    subu $v1, $v1, $a0
    sh $v0, 0x14($s1)
    sh $v1, 0x10($sp)
    lhu $v0, 0xE($s1)
    lhu $v1, 0x6($s1)
    lui $a1, %hi(frog_ray_direction)
    addiu $a1, $a1, %lo(frog_ray_direction)
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lhu $v0, 0x10($s1)
    lhu $v1, 0x8($s1)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x14($sp)
    ori $a0, $zero, 0x62
    addu $a1, $s3, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_frog 801B1E14 StartFrogRay
# WHAT IT DOES: Starts the whole effect.
# HOW: The buffer for drawing commands, the textures, the ray at each target 4 frames after the last, and a dim warm light on the stage.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartFrogRay, "ax", @progbits
.globl StartFrogRay
StartFrogRay:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    lui $a0, %hi(FrogRayPacketBufferTask)
    addiu $a0, $a0, %lo(FrogRayPacketBufferTask)
    sw $ra, 0x20($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(frog_ray_textures)
    addiu $a0, $a0, %lo(frog_ray_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartFrogRayOnTarget)
    addiu $a3, $a3, %lo(StartFrogRayOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x1000
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    ori $v0, $zero, 0x18
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    ori $v0, $zero, 0x10
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
