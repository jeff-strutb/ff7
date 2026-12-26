# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_s_guard 801B0028 DrawPlanetProtectorTrails
# WHAT IT DOES: Draws the trails of all stars.
# HOW: Each picture is a sprite turned about the line of sight. Its life sets its size and its light, and goes down by 2 each time. The task ends
#      when nothing was drawn and no more than two tasks run.
# Entry: nothing. Exit: the table of pictures is brought up to date and the packet pointer moves on.
.section .text.DrawPlanetProtectorTrails, "ax", @progbits
.globl DrawPlanetProtectorTrails
DrawPlanetProtectorTrails:
    addiu $sp, $sp, -0x48
    sw $s3, 0x2C($sp)
    lui $s3, %hi(D_1F800014)
    lui $t0, 0x1F80
    ori $t0, $t0, 0x20
    sw $s7, 0x3C($sp)
    lui $s7, 0x1F80
    ori $s7, $s7, 0x24
    sw $s2, 0x28($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x2C
    sw $s0, 0x20($sp)
    lui $s0, %hi(planet_protector_trails)
    addiu $s0, $s0, %lo(planet_protector_trails)
    sw $s6, 0x38($sp)
    addu $s6, $zero, $zero
    sw $s4, 0x30($sp)
    addu $s4, $zero, $zero
    sw $fp, 0x40($sp)
    lui $fp, %hi(battle_camera_matrix)
    addiu $fp, $fp, %lo(battle_camera_matrix)
    sw $s5, 0x34($sp)
    lui $s5, %hi(D_801B3214)
    addiu $s5, $s5, %lo(D_801B3214)
    sw $s1, 0x24($sp)
    addiu $s1, $s0, 0xC
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x44($sp)
    sw $t0, 0x18($sp)
    lui $at, %hi(D_1F800026)
    sh $zero, %lo(D_1F800026)($at)
    sh $zero, 0x0($s7)
    sll $v1, $v1, 5
    addu $v1, $v1, $v0
    sw $v1, 0x10($sp)
.L801B00C0:
    lh $v0, 0x0($s0)
    nop
    blez $v0, .L801B0190
     addiu $s4, $s4, 0x1
    jal SetRotMatrix
     addu $a0, $fp, $zero
    jal SetTransMatrix
     addu $a0, $fp, $zero
    addiu $a0, $s0, 0x4
    lw $a2, 0x18($sp)
    jal RotTrans
     addiu $a1, $s3, %lo(D_1F800014)
    addu $a0, $s7, $zero
    lhu $v0, 0x2($s1)
    addu $a1, $s3, $zero
    jal RotMatrixYXZ
     sh $v0, 0x4($s7)
    lh $v0, 0x0($s1)
    lh $v1, 0x0($s0)
    sll $v0, $v0, 9
    mult $v0, $v1
    addu $a0, $s3, $zero
    addu $a1, $s2, $zero
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x8($s2)
    sw $v0, 0x4($s2)
    jal ScaleMatrix
     sw $v0, 0x0($s2)
    jal SetRotMatrix
     addu $a0, $s3, $zero
    jal SetTransMatrix
     addu $a0, $s3, $zero
    addiu $a0, $s5, -0x4
    ori $a2, $zero, 0xC
    lh $v0, 0x0($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(planet_protector_packet_pointer)
    lw $a3, %lo(planet_protector_packet_pointer)($a3)
    sll $v0, $v0, 4
    addiu $a1, $a1, 0x70
    sb $v0, 0x2($s5)
    sb $v0, 0x1($s5)
    jal DrawEffectSpriteFrame
     sb $v0, 0x0($s5)
    lhu $v1, 0x0($s0)
    addiu $s6, $s6, 0x1
    lui $at, %hi(planet_protector_packet_pointer)
    sw $v0, %lo(planet_protector_packet_pointer)($at)
    addiu $v1, $v1, -0x2
    sh $v1, 0x0($s0)
.L801B0190:
    addiu $s1, $s1, 0x10
    slti $v0, $s4, 0x96
    bne $v0, $zero, .L801B00C0
     addiu $s0, $s0, 0x10
    bne $s6, $zero, .L801B01CC
     nop
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L801B01CC
     addiu $v0, $zero, -0x1
    lw $t0, 0x10($sp)
    nop
    sh $v0, 0x0($t0)
.L801B01CC:
    lw $ra, 0x44($sp)
    lw $fp, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_s_guard 801B0200 ClearPlanetProtectorTrails
# WHAT IT DOES: Frees all pictures of the trails.
# HOW: Sets each life to 0.
# Entry: nothing. Exit: the table is empty.
.section .text.ClearPlanetProtectorTrails, "ax", @progbits
.globl ClearPlanetProtectorTrails
ClearPlanetProtectorTrails:
    ori $v0, $zero, 0x950
.L801B0204:
    lui $at, %hi(planet_protector_trails)
    addiu $at, $at, %lo(planet_protector_trails)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $v0, -0x10
    bgez $v0, .L801B0204
     nop
    jr $ra
     nop

# @routine m_s_guard 801B0228 TakePlanetProtectorTrailStar
# WHAT IT DOES: Finds a free picture for a trail.
# HOW: Goes through the table from the front. If none is free, the routine ends without setting its result.
# Entry: nothing. Exit: the picture; it is not marked as used here.
.section .text.TakePlanetProtectorTrailStar, "ax", @progbits
.globl TakePlanetProtectorTrailStar
TakePlanetProtectorTrailStar:
    lui $a0, %hi(planet_protector_trails)
    addiu $a0, $a0, %lo(planet_protector_trails)
    addu $v1, $zero, $zero
.L801B0234:
    lui $at, %hi(planet_protector_trails)
    addiu $at, $at, %lo(planet_protector_trails)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    blez $v0, .L801B0260
     addu $v0, $a0, $zero
    addiu $v1, $v1, 0x10
    slti $v0, $v1, 0x960
    bne $v0, $zero, .L801B0234
     addiu $a0, $a0, 0x10
.L801B0260:
    jr $ra
     nop

# @routine m_s_guard 801B0268 MovePlanetProtectorStar
# WHAT IT DOES: Moves one star on its way down round the target and leaves its trail.
# HOW: Two steps in each frame, and each leaves one picture. The circle gets narrower, and the narrower it is, the larger the step of the angle. The
#      star falls slower and slower. It ends after 20 frames.
# Entry: nothing; the running task is the star. Exit: two pictures are new in the table.
.section .text.MovePlanetProtectorStar, "ax", @progbits
.globl MovePlanetProtectorStar
MovePlanetProtectorStar:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0424
     addu $s1, $v0, $v1
    addu $s3, $zero, $zero
.L801B02A8:
    lh $v0, 0x0($s1)
    lh $s2, 0x16($s1)
    bne $v0, $zero, .L801B02BC
     nop
    subu $s2, $zero, $s2
.L801B02BC:
    jal TakePlanetProtectorTrailStar
     nop
    addu $a0, $s2, $zero
    addu $s0, $v0, $zero
    addiu $v0, $s3, 0x7
    jal rsin
     sh $v0, 0x0($s0)
    lh $v1, 0x14($s1)
    nop
    mult $v1, $v0
    lhu $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    addu $a0, $s2, $zero
    jal rcos
     sh $v0, 0x6($s0)
    lh $v1, 0x14($s1)
    nop
    mult $v1, $v0
    lhu $v1, 0x8($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x8($s0)
    lhu $v0, 0x1A($s1)
    nop
    sh $v0, 0xC($s0)
    lhu $v0, 0x1C($s1)
    nop
    sh $v0, 0xE($s0)
    lh $v1, 0x14($s1)
    nop
    slti $v0, $v1, 0x1F5
    bne $v0, $zero, .L801B036C
     lui $a0, 0x2
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sh $v0, 0x14($s1)
.L801B036C:
    lh $v0, 0x14($s1)
    ori $a0, $a0, 0x1555
    div $zero, $a0, $v0
    bne $v0, $zero, .L801B0384
     nop
    break 7
.L801B0384:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B039C
     lui $at, 0x8000
    bne $a0, $at, .L801B039C
     nop
    break 6
.L801B039C:
    mflo $a0
    lhu $v1, 0x18($s1)
    lhu $v0, 0x6($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s1)
    lhu $v0, 0x16($s1)
    lh $v1, 0x18($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x16($s1)
    slti $v0, $v1, 0x1F
    bne $v0, $zero, .L801B03E0
     addiu $s3, $s3, 0x1
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sra $v0, $v0, 3
    sh $v0, 0x18($s1)
.L801B03E0:
    lhu $v0, 0x1C($s1)
    nop
    addiu $v0, $v0, 0x100
    sh $v0, 0x1C($s1)
    slti $v0, $s3, 0x2
    bne $v0, $zero, .L801B02A8
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B0424
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0424:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_s_guard 801B0444 DrawPlanetProtectorSpark
# WHAT IT DOES: Draws one spark that flies away from the target and moves it on.
# HOW: A half clear sprite that faces the camera and turns all the time, also while the battle is paused. It keeps its light for its own number
#      of frames, gets darker for 5 and ends. Each frame takes an eighth of its speed away.
# Entry: nothing; the running task is the spark. Exit: the packet pointer moves on.
.section .text.DrawPlanetProtectorSpark, "ax", @progbits
.globl DrawPlanetProtectorSpark
DrawPlanetProtectorSpark:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x8
    sw $s2, 0x18($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    lh $a0, 0x0($s0)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L801B04B4
     lui $s3, 0x1F80
    lui $v0, 0x2E80
    ori $v0, $v0, 0x8080
    lui $at, %hi(D_801B3220)
    sw $v0, %lo(D_801B3220)($at)
    j .L801B0514
     addiu $a0, $s0, 0x4
.L801B04B4:
    subu $v1, $v1, $a0
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0508
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801B3222)
    sb $v0, %lo(D_801B3222)($at)
    lui $at, %hi(D_801B3221)
    sb $v0, %lo(D_801B3221)($at)
    lui $at, %hi(D_801B3220)
    sb $v0, %lo(D_801B3220)($at)
    j .L801B0514
     addiu $a0, $s0, 0x4
.L801B0508:
    addiu $v0, $zero, -0x1
    j .L801B062C
     sh $v0, 0x0($s0)
.L801B0514:
    addu $a1, $zero, $zero
    jal PlaceBillboard
     addu $a2, $s1, $zero
    addu $a0, $s3, $zero
    sh $zero, 0x2($a0)
    sh $zero, 0x0($a0)
    lhu $v0, 0x1C($s0)
    addu $a1, $s1, $zero
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    addu $a0, $s1, $zero
    lh $v0, 0x1A($s0)
    addu $a1, $s2, $zero
    sw $v0, 0x8($a1)
    sw $v0, 0x4($a1)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(planet_protector_spark_request)
    addiu $a0, $a0, %lo(planet_protector_spark_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(planet_protector_packet_pointer)
    lw $a3, %lo(planet_protector_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(planet_protector_packet_pointer)
    sw $v0, %lo(planet_protector_packet_pointer)($at)
    bne $v1, $zero, .L801B061C
     nop
    lhu $v0, 0x2($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    lhu $v0, 0x4($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x10($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    lh $a0, 0xC($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    lh $v1, 0xE($s0)
    sra $v0, $v0, 3
    sh $v0, 0xC($s0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    lh $v1, 0x10($s0)
    sra $v0, $v0, 3
    sh $v0, 0xE($s0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sra $v0, $v0, 3
    sh $v0, 0x10($s0)
.L801B061C:
    lhu $v0, 0x1C($s0)
    nop
    addiu $v0, $v0, 0x100
    sh $v0, 0x1C($s0)
.L801B062C:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_s_guard 801B064C RunPlanetProtector
# WHAT IT DOES: Runs Planet Protector at one target.
# HOW: Frame 0 lets the stage go to a yellow light. Frames 25, 30, 35, 40 and 45 start a star each, high above the target and a fifth of a turn
#      further each time. Frame 70 starts 20 sparks that fly up from the target, shows the effect on it, gives the stage its own
#      light back and ends the task.
# Entry: nothing; the running task holds the target's middle and, in state, the target's number. Exit: nothing.
.section .text.RunPlanetProtector, "ax", @progbits
.globl RunPlanetProtector
RunPlanetProtector:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B09CC
     addu $s1, $v0, $s0
    lui $s4, 0x1F80
    ori $s4, $s4, 0x8
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B06D0
     lui $s2, %hi(D_1F800002)
    ori $a0, $zero, 0x800
    ori $v0, $zero, 0x80
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    ori $v0, $zero, 0x60
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
.L801B06D0:
    lhu $a0, 0x2($s1)
    nop
    addiu $v0, $a0, -0x19
    sltiu $v0, $v0, 0x19
    beq $v0, $zero, .L801B0814
     lui $s3, 0x6666
    ori $s3, $s3, 0x6667
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a0, $a0, -0x19
    mult $a0, $s3
    sra $v0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    bne $a0, $v0, .L801B0814
     nop
    lui $a0, %hi(MovePlanetProtectorStar)
    addiu $a0, $a0, %lo(MovePlanetProtectorStar)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s0, $v0, $s0
    jal func_80042BE0
     sh $v1, 0x4($s0)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1194
    subu $v0, $zero, $v0
    sh $v0, 0x6($s0)
    lhu $v1, 0x8($s1)
    ori $v0, $zero, 0x1388
    sh $v0, 0x14($s0)
    sh $v1, 0x8($s0)
    lh $v1, 0x2($s1)
    nop
    addiu $v1, $v1, -0x19
    mult $v1, $s3
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sll $v0, $v0, 12
    mult $v0, $s3
    ori $v1, $zero, 0x226
    sra $v0, $v0, 31
    sh $v1, 0x18($s0)
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x16($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B07EC
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B07EC:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x800
    jal func_80042BE0
     sh $v0, 0x1A($s0)
    andi $v0, $v0, 0x1
    jal func_80042BE0
     sh $v0, 0x0($s0)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x1C($s0)
.L801B0814:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x46
    bne $v1, $v0, .L801B09BC
     nop
    addu $s3, $zero, $zero
.L801B0828:
    lui $a0, %hi(DrawPlanetProtectorSpark)
    addiu $a0, $a0, %lo(DrawPlanetProtectorSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x5
    jal func_80042BE0
     sh $v0, 0x0($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0894
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0894:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x800
    jal func_80042BE0
     sh $v0, 0x1A($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B08B8
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0x7FF
.L801B08B8:
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x400
    jal func_80042BE0
     sh $v0, %lo(D_1F800000)($s2)
    addu $a0, $s2, $zero
    addu $a1, $s4, $zero
    andi $v0, $v0, 0xFFF
    sh $v0, %lo(D_1F800002)($s2)
    jal RotMatrixYXZ
     sh $zero, %lo(D_1F800004)($s2)
    jal func_80042BE0
     sh $zero, %lo(D_1F800000)($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addu $a0, $s4, $zero
    addu $a1, $s2, $zero
    sra $v1, $v0, 31
    sh $zero, %lo(D_1F800004)($s2)
    mfhi $a2
    sra $a2, $a2, 6
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x12C
    subu $v0, $zero, $v0
    addiu $a2, $s0, 0xC
    jal ApplyMatrixSV
     sh $v0, %lo(D_1F800002)($s2)
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042BE0
     nop
    andi $v0, $v0, 0xFFF
    sh $v0, 0x1C($s0)
    slti $v0, $s3, 0x14
    bne $v0, $zero, .L801B0828
     ori $v0, $zero, 0x46
    lh $s0, 0x2($s1)
    nop
    bne $s0, $v0, .L801B09BC
     nop
    lh $a0, 0x0($s1)
    jal ShowTargetHit
     nop
    lh $v0, 0x2($s1)
    nop
    bne $v0, $s0, .L801B09BC
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B09BC:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B09CC:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_s_guard 801B09F0 PlayPlanetProtectorSound
# WHAT IT DOES: Plays the sound of Planet Protector.
# HOW: Waits until frame 32, plays it from the targets' side and ends.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.PlayPlanetProtectorSound, "ax", @progbits
.globl PlayPlanetProtectorSound
PlayPlanetProtectorSound:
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
    bne $a0, $zero, .L801B0A68
     addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x20
    bne $v1, $v0, .L801B0A58
     nop
    lui $a0, %hi(planet_protector_targets)
    lw $a0, %lo(planet_protector_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x7D
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0A58:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0A68:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_s_guard 801B0B5C StartPlanetProtector
# WHAT IT DOES: Starts Aerith's limit break Planet Protector.
# HOW: Sends the pictures to the texture memory, empties the table of trails, starts the tasks for the packet buffers, the trails and the
#      sound, and lets the effect begin at all targets at once.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartPlanetProtector, "ax", @progbits
.globl StartPlanetProtector
StartPlanetProtector:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(planet_protector_textures)
    addiu $a0, $a0, %lo(planet_protector_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(PlanetProtectorPacketBufferTask)
    addiu $a0, $a0, %lo(PlanetProtectorPacketBufferTask)
    jal StartEffectTask
     nop
    jal ClearPlanetProtectorTrails
     nop
    lui $a0, %hi(DrawPlanetProtectorTrails)
    addiu $a0, $a0, %lo(DrawPlanetProtectorTrails)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartPlanetProtectorOnTarget)
    addiu $a3, $a3, %lo(StartPlanetProtectorOnTarget)
    lui $at, %hi(planet_protector_targets)
    sw $s0, %lo(planet_protector_targets)($at)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lui $a0, %hi(PlayPlanetProtectorSound)
    addiu $a0, $a0, %lo(PlayPlanetProtectorSound)
    jal StartEffectTask
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
