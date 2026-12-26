# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sdust 801B007C DrawStardustRaySparkTask
# WHAT IT DOES: Draws one spark of a hit.
# HOW: Shows one picture of its sprite in each frame, a little nearer to the camera than its place. It ends after four.
# Entry: nothing; the running task holds the place and, in stepZ, the size. Exit: the packet pointer moves on.
.section .text.DrawStardustRaySparkTask, "ax", @progbits
.globl DrawStardustRaySparkTask
DrawStardustRaySparkTask:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    lui $s0, %hi(D_801B95B8)
    addiu $s0, $s0, %lo(D_801B95B8)
    sh $v0, 0x0($s0)
    lhu $a2, 0x10($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 20
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(stardust_ray_packet_pointer)
    lw $a3, %lo(stardust_ray_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(stardust_ray_packet_pointer)
    sw $v0, %lo(stardust_ray_packet_pointer)($at)
    slti $v1, $v1, 0x3
    bne $v1, $zero, .L801B010C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B010C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0130
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0130:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_sdust 801B0148 StardustRayHitTask
# WHAT IT DOES: Lets sparks fly from a target that is hit.
# HOW: Four in each of five frames, at random places in a cube round the target and of random sizes.
# Entry: nothing; the running task holds the target's middle and, in stepZ, half the side of the cube. Exit: nothing.
.section .text.StardustRayHitTask, "ax", @progbits
.globl StardustRayHitTask
StardustRayHitTask:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B02F0
     sw $s0, 0x10($sp)
    ori $s5, $zero, 0xC80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $s3, 0x10($s2)
    addu $s4, $zero, $zero
    sll $s0, $s3, 1
.L801B019C:
    lui $a0, %hi(DrawStardustRaySparkTask)
    addiu $a0, $a0, %lo(DrawStardustRaySparkTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $v0, $v1
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B01D0
     nop
    break 7
.L801B01D0:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B01E8
     lui $at, 0x8000
    bne $v0, $at, .L801B01E8
     nop
    break 6
.L801B01E8:
    mfhi $v1
    lhu $v0, 0x4($s2)
    nop
    addu $v0, $v0, $v1
    subu $v0, $v0, $s3
    jal func_80042DA8
     sh $v0, 0x4($s1)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B0214
     nop
    break 7
.L801B0214:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B022C
     lui $at, 0x8000
    bne $v0, $at, .L801B022C
     nop
    break 6
.L801B022C:
    mfhi $v1
    lhu $v0, 0x6($s2)
    nop
    addu $v0, $v0, $v1
    subu $v0, $v0, $s3
    jal func_80042DA8
     sh $v0, 0x6($s1)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B0258
     nop
    break 7
.L801B0258:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B0270
     lui $at, 0x8000
    bne $v0, $at, .L801B0270
     nop
    break 6
.L801B0270:
    mfhi $v1
    lhu $v0, 0x8($s2)
    nop
    addu $v0, $v0, $v1
    subu $v0, $v0, $s3
    jal func_80042DA8
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B029C
     addiu $s4, $s4, 0x1
    addiu $v0, $v1, 0xFFF
.L801B029C:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x800
    mult $s5, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x10($s1)
    slti $v0, $s4, 0x4
    bne $v0, $zero, .L801B019C
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B02E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B02E0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B02F0:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_sdust 801B0318 DrawStardustRayShootingStarTask
# WHAT IT DOES: Draws the star that shoots across the sky.
# HOW: The model stands right in front of the camera and is drawn behind all else. It flies the way it is turned to, a sixteenth faster in each
#      frame, for 21 frames.
# Entry: nothing; the running task holds the place, the angle in stepX, the size in stepZ and the speed in valueB. Exit: the packet pointer
#        moves on.
.section .text.DrawStardustRayShootingStarTask, "ax", @progbits
.globl DrawStardustRayShootingStarTask
DrawStardustRayShootingStarTask:
    addiu $sp, $sp, -0x68
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x58($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    addu $a0, $s0, $zero
    lui $a1, %hi(stardust_ray_shooting_star_way)
    addiu $a1, $a1, %lo(stardust_ray_shooting_star_way)
    lh $v0, 0x4($s1)
    addiu $a2, $sp, 0x48
    sw $v0, 0x2C($sp)
    lh $v1, 0x6($s1)
    ori $v0, $zero, 0x200
    sw $v0, 0x34($sp)
    jal ApplyMatrixLV
     sw $v1, 0x30($sp)
    addu $a0, $s0, $zero
    lh $v0, 0x10($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(stardust_ray_packet_pointer)
    lw $a3, %lo(stardust_ray_packet_pointer)($a3)
    lui $v0, %hi(stardust_ray_shooting_star_model)
    addiu $v0, $v0, %lo(stardust_ray_shooting_star_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4068
    lh $v1, 0x2($s1)
    lui $at, %hi(stardust_ray_packet_pointer)
    sw $v0, %lo(stardust_ray_packet_pointer)($at)
    slti $v1, $v1, 0x14
    bne $v1, $zero, .L801B0430
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0430:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B04AC
     nop
    lh $v1, 0x12($s1)
    lw $v0, 0x48($sp)
    nop
    mult $v1, $v0
    lhu $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s1)
    lh $v1, 0x12($s1)
    lw $v0, 0x4C($sp)
    nop
    mult $v1, $v0
    lhu $a0, 0x2($s1)
    lhu $v1, 0x12($s1)
    addiu $a0, $a0, 0x1
    sh $a0, 0x2($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sh $v1, 0x12($s1)
    lhu $v1, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x6($s1)
.L801B04AC:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_sdust 801B04C4 DrawStardustRaySkyStar
# WHAT IT DOES: Draws one star of the sky.
# HOW: A square of 32 dots, drawn with one of two pictures that stand side by side in the texture, behind all else.
# Entry: the place on the screen, which picture, the colour. Exit: the packet pointer moves on.
.section .text.DrawStardustRaySkyStar, "ax", @progbits
.globl DrawStardustRaySkyStar
DrawStardustRaySkyStar:
    lui $a3, %hi(stardust_ray_packet_pointer)
    lw $a3, %lo(stardust_ray_packet_pointer)($a3)
    lhu $v0, 0x0($a0)
    nop
    sh $v0, 0x18($a3)
    sh $v0, 0x8($a3)
    lhu $a0, 0x2($a0)
    lhu $v0, 0x8($a3)
    sh $a0, 0xA($a3)
    lhu $v1, 0xA($a3)
    addiu $v0, $v0, 0x20
    sh $a0, 0x12($a3)
    sh $v0, 0x20($a3)
    sh $v0, 0x10($a3)
    addiu $v1, $v1, 0x20
    sh $v1, 0x22($a3)
    beq $a1, $zero, .L801B0530
     sh $v1, 0x1A($a3)
    lui $v1, 0x2D
    ori $v1, $v1, 0x1F
    lui $v0, 0x78C8
    sw $v0, 0xC($a3)
    ori $v0, $zero, 0x1F00
    sw $v0, 0x1C($a3)
    ori $v0, $zero, 0x1F
    j .L801B0554
     sw $v1, 0x14($a3)
.L801B0530:
    lui $v1, 0x78C8
    ori $v1, $v1, 0x20
    lui $v0, 0x2D
    ori $v0, $v0, 0x3F
    sw $v0, 0x14($a3)
    ori $v0, $zero, 0x1F20
    sw $v0, 0x1C($a3)
    ori $v0, $zero, 0x3F
    sw $v1, 0xC($a3)
.L801B0554:
    sw $v0, 0x24($a3)
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lui $v0, 0x2C00
    or $v0, $a2, $v0
    sw $v0, 0x4($a3)
    ori $v0, $zero, 0x9
    lui $a2, 0xFF00
    sb $v0, 0x3($a3)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($a3)
    lw $v0, 0x406C($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    and $a1, $a3, $a1
    sw $v1, 0x0($a3)
    lw $v0, 0x406C($a0)
    addiu $a3, $a3, 0x28
    lui $at, %hi(stardust_ray_packet_pointer)
    sw $a3, %lo(stardust_ray_packet_pointer)($at)
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    jr $ra
     sw $v0, 0x406C($a0)

# @routine m_sdust 801B05BC StardustRaySkyTask
# WHAT IT DOES: Shows the stars of the sky.
# HOW: They grow bright for 8 frames and go out again from frame 57 on. In frame 0 it puts 24 of them at random places on the screen.
# Entry: nothing. Exit: the packet pointer moves on.
.section .text.StardustRaySkyTask, "ax", @progbits
.globl StardustRaySkyTask
StardustRaySkyTask:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v1, 0x2($s4)
    nop
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801B0620
     sll $a2, $v1, 4
    slti $v0, $v1, 0x39
    bne $v0, $zero, .L801B0620
     ori $a2, $zero, 0x80
    addiu $v0, $v1, -0x39
    sll $v0, $v0, 4
    ori $v1, $zero, 0x80
    subu $a2, $v1, $v0
.L801B0620:
    sll $v0, $a2, 16
    sll $v1, $a2, 8
    or $v0, $v0, $v1
    or $s1, $v0, $a2
    addu $s3, $zero, $zero
    lui $s2, %hi(D_801E3D68)
    addiu $s2, $s2, %lo(D_801E3D68)
    addu $s0, $zero, $zero
.L801B0640:
    lui $at, %hi(stardust_ray_sky_stars)
    addiu $at, $at, %lo(stardust_ray_sky_stars)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B0678
     addiu $s3, $s3, 0x1
    addu $a0, $s2, $zero
    lui $at, %hi(D_801E3D66)
    addiu $at, $at, %lo(D_801E3D66)
    addu $at, $at, $s0
    lh $a1, 0x0($at)
    jal DrawStardustRaySkyStar
     addu $a2, $s1, $zero
.L801B0678:
    addiu $s2, $s2, 0x18
    slti $v0, $s3, 0x1E
    bne $v0, $zero, .L801B0640
     addiu $s0, $s0, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B07F4
     nop
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x41
    bne $v0, $zero, .L801B06B4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B06B4:
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B07E4
     addu $s1, $zero, $zero
    addu $s3, $zero, $zero
    lui $s2, 0x1B4E
    ori $s2, $s2, 0x81B5
.L801B06D0:
    addu $v1, $zero, $zero
.L801B06D4:
    lui $at, %hi(stardust_ray_sky_stars)
    addiu $at, $at, %lo(stardust_ray_sky_stars)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B0704
     slti $v0, $s1, 0x1E
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x1E
    bne $v0, $zero, .L801B06D4
     addiu $v1, $v1, 0x18
    slti $v0, $s1, 0x1E
.L801B0704:
    beq $v0, $zero, .L801B07E4
     sll $s0, $s1, 1
    addu $s0, $s0, $s1
    sll $s0, $s0, 3
    lui $v1, %hi(stardust_ray_random_index)
    lw $v1, %lo(stardust_ray_random_index)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(stardust_ray_sky_stars)
    addiu $at, $at, %lo(stardust_ray_sky_stars)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    andi $v1, $v1, 0xFF
    lui $at, %hi(stardust_ray_random_index)
    sw $v1, %lo(stardust_ray_random_index)($at)
    lui $at, %hi(D_801E3D66)
    addiu $at, $at, %lo(D_801E3D66)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    jal func_80042DA8
     addiu $s3, $s3, 0x1
    mult $v0, $s2
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801E3D68)
    addiu $at, $at, %lo(D_801E3D68)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    mult $v0, $s2
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801E3D6A)
    addiu $at, $at, %lo(D_801E3D6A)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    slti $v0, $s3, 0x18
    bne $v0, $zero, .L801B06D0
     addu $s1, $zero, $zero
.L801B07E4:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B07F4:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_sdust 801B0818 DrawStardustRayRingTask
# WHAT IT DOES: Draws a ring of light that spreads on the ground.
# HOW: It starts with the size 0 and grows by the same amount in each frame. From frame 4 on it fades to black; it ends after 13 frames.
# Entry: nothing; the running task holds the place, the size in stepZ and what it grows by in valueB. Exit: the packet pointer moves on.
.section .text.DrawStardustRayRingTask, "ax", @progbits
.globl DrawStardustRayRingTask
DrawStardustRayRingTask:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x10($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(stardust_ray_ring_model)
    addiu $v0, $v0, %lo(stardust_ray_ring_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L801B091C
     addu $a0, $zero, $zero
    addiu $v0, $v1, -0x4
    sll $v0, $v0, 9
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B091C:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(stardust_ray_packet_pointer)
    lw $a3, %lo(stardust_ray_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(stardust_ray_packet_pointer)
    sw $v0, %lo(stardust_ray_packet_pointer)($at)
    slti $v1, $v1, 0xC
    bne $v1, $zero, .L801B0964
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0964:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0994
     nop
    lhu $v0, 0x10($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0x12($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x10($s1)
    sh $v1, 0x2($s1)
.L801B0994:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
