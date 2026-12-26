# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brand 801B0048 DrawFuryBrandMark
# WHAT IT DOES: Draws one burning mark before the target.
# HOW: A sprite three times as large as life with a turn of its own. Bright for five frames, darker and darker for five more, then gone.
# Entry: nothing; the running task holds place, turn, distance and which picture. Exit: the packet pointer moves on.
.section .text.DrawFuryBrandMark, "ax", @progbits
.globl DrawFuryBrandMark
DrawFuryBrandMark:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B009C
     lui $s1, 0x1F80
    lui $v0, 0x2E80
    ori $v0, $v0, 0x8080
    lui $at, %hi(D_801B6D98)
    sw $v0, %lo(D_801B6D98)($at)
    j .L801B0108
     addiu $a0, $s0, 0xC
.L801B009C:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B00FC
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    ori $v0, $zero, 0x2E
    sra $v1, $v1, 31
    lui $at, %hi(D_801B6D9B)
    sb $v0, %lo(D_801B6D9B)($at)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801B6D9A)
    sb $v0, %lo(D_801B6D9A)($at)
    lui $at, %hi(D_801B6D99)
    sb $v0, %lo(D_801B6D99)($at)
    lui $at, %hi(D_801B6D98)
    sb $v0, %lo(D_801B6D98)($at)
    j .L801B0108
     addiu $a0, $s0, 0xC
.L801B00FC:
    addiu $v0, $zero, -0x1
    j .L801B0198
     sh $v0, 0x0($s0)
.L801B0108:
    jal RotMatrixYXZ
     addu $a1, $s1, $zero
    lui $a1, %hi(fury_brand_mark_size)
    addiu $a1, $a1, %lo(fury_brand_mark_size)
    jal ScaleMatrix
     addu $a0, $s1, $zero
    addiu $a0, $s0, 0x4
    lh $a1, 0x14($s0)
    jal PlaceBillboard
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $v1, %hi(D_801B6D9C)
    addiu $v1, $v1, %lo(D_801B6D9C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x0($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(fury_brand_next_packet)
    lw $a3, %lo(fury_brand_next_packet)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(fury_brand_next_packet)
    sw $v0, %lo(fury_brand_next_packet)($at)
    bne $v1, $zero, .L801B0198
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0198:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_brand 801B01B0 DrawFuryBrandSpark
# WHAT IT DOES: Draws one spark and moves it upwards.
# HOW: One of two sprites, half as large again as life. Ends after its last picture; both are taken to have as many as the first.
# Entry: nothing; the running task holds place, speed, distance and which sprite. Exit: the packet pointer moves on.
.section .text.DrawFuryBrandSpark, "ax", @progbits
.globl DrawFuryBrandSpark
DrawFuryBrandSpark:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(fury_brand_spark_animation_second)
    addiu $a0, $a0, %lo(fury_brand_spark_animation_second)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x0($s0)
    lui $s1, %hi(fury_brand_spark_request)
    addiu $s1, $s1, %lo(fury_brand_spark_request)
    bne $v0, $zero, .L801B01FC
     nop
    lui $a0, %hi(fury_brand_spark_animation_first)
    addiu $a0, $a0, %lo(fury_brand_spark_animation_first)
.L801B01FC:
    sw $a0, 0x0($s1)
    lhu $v0, 0x2($s0)
    addiu $a0, $s0, 0x4
    lui $at, %hi(D_801B6DB8)
    sh $v0, %lo(D_801B6DB8)($at)
    lh $a2, 0x14($s0)
    jal PlaceScaledBillboard
     ori $a1, $zero, 0x1800
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(fury_brand_next_packet)
    lw $a3, %lo(fury_brand_next_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(fury_brand_next_packet)
    sw $v0, %lo(fury_brand_next_packet)($at)
    bne $v1, $zero, .L801B0290
     nop
    lhu $v1, 0x6($s0)
    lhu $a0, 0xE($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sh $v1, 0x6($s0)
    lui $v1, %hi(D_801B4FBC)
    lbu $v1, %lo(D_801B4FBC)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0290
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0290:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_brand 801B02A8 DrawFuryBrandRing
# WHAT IT DOES: Draws one ring round the target.
# HOW: A model that fades to black over eight frames.
# Entry: nothing; the running task holds place and size. Exit: the packet pointer moves on.
.section .text.DrawFuryBrandRing, "ax", @progbits
.globl DrawFuryBrandRing
DrawFuryBrandRing:
    addiu $sp, $sp, -0x40
    sw $ra, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    lui $a2, %hi(D_801B0000)
    addiu $a2, $a2, %lo(D_801B0000)
    lw $v1, 0x0($a2)
    lw $a0, 0x4($a2)
    lw $a1, 0x8($a2)
    sw $v1, 0x10($sp)
    sw $a0, 0x14($sp)
    sw $a1, 0x18($sp)
    lw $v1, 0xC($a2)
    lw $a0, 0x10($a2)
    lw $a1, 0x14($a2)
    sw $v1, 0x1C($sp)
    sw $a0, 0x20($sp)
    sw $a1, 0x24($sp)
    lw $v1, 0x18($a2)
    lw $a0, 0x1C($a2)
    sw $v1, 0x28($sp)
    sw $a0, 0x2C($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    lui $s0, %hi(D_801B6DC6)
    addiu $s0, $s0, %lo(D_801B6DC6)
    sll $v0, $v0, 9
    sh $v0, 0x0($s0)
    lhu $v0, 0x16($s1)
    nop
    sh $v0, 0x20($sp)
    sh $v0, 0x18($sp)
    sh $v0, 0x10($sp)
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    lui $a2, 0x1F80
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     lui $a0, 0x1F80
    jal SetTransMatrix
     lui $a0, 0x1F80
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addiu $a0, $s0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(fury_brand_next_packet)
    lw $a3, %lo(fury_brand_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(fury_brand_next_packet)
    sw $v0, %lo(fury_brand_next_packet)($at)
    bne $v1, $zero, .L801B03EC
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B03EC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B03EC:
    lw $ra, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_brand 801B0404 StartFuryBrandRings
# WHAT IT DOES: Starts the rings that rise round the target.
# HOW: Two a frame for 15 frames. Together they lie on a dome: each one's height goes with the cosine of its angle, its size with the sine.
# Entry: nothing; the running task holds the target's place. Exit: nothing.
.section .text.StartFuryBrandRings, "ax", @progbits
.globl StartFuryBrandRings
StartFuryBrandRings:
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
    bne $a0, $zero, .L801B0520
     addu $s3, $v0, $v1
    addu $s2, $zero, $zero
.L801B0444:
    lui $a0, %hi(DrawFuryBrandRing)
    addiu $a0, $a0, %lo(DrawFuryBrandRing)
    jal StartEffectTask
     nop
    lui $a0, 0x8888
    lh $v1, 0x2($s3)
    ori $a0, $a0, 0x8889
    sll $v1, $v1, 1
    addu $v1, $v1, $s2
    sll $v1, $v1, 11
    mult $v1, $a0
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    lhu $a0, 0x4($s3)
    addiu $s2, $s2, 0x1
    sh $a0, 0x4($s1)
    mfhi $s0
    addu $s0, $s0, $v1
    sra $s0, $s0, 4
    sra $v1, $v1, 31
    subu $s0, $s0, $v1
    jal rcos
     addu $a0, $s0, $zero
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    sra $v0, $v0, 12
    subu $v0, $zero, $v0
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s3)
    addu $a0, $s0, $zero
    jal rsin
     sh $v0, 0x8($s1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    srl $v1, $v1, 4
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801B0444
     sh $v1, 0x16($s1)
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B0520
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0520:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_brand 801B0540 DrawFuryBrandWave
# WHAT IT DOES: Draws the wave that spreads from the target.
# HOW: A model that grows to its whole size in 15 frames and fades from the fifth on.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawFuryBrandWave, "ax", @progbits
.globl DrawFuryBrandWave
DrawFuryBrandWave:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B058C
     lui $s1, 0x1F80
    lui $at, %hi(D_801B6DD6)
    sh $zero, %lo(D_801B6DD6)($at)
    j .L801B05D4
     lui $v0, 0x8888
.L801B058C:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B05C8
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801B6DD6)
    sh $v0, %lo(D_801B6DD6)($at)
    j .L801B05D4
     lui $v0, 0x8888
.L801B05C8:
    addiu $v0, $zero, -0x1
    j .L801B06AC
     sh $v0, 0x0($s0)
.L801B05D4:
    lh $v1, 0x2($s0)
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $a1, %hi(fury_brand_wave_matrix)
    addiu $a1, $a1, %lo(fury_brand_wave_matrix)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(D_801B6DEC)
    sh $v0, %lo(D_801B6DEC)($at)
    lui $at, %hi(D_801B6DE4)
    sh $v0, %lo(D_801B6DE4)($at)
    sh $v0, 0x0($a1)
    lh $v0, 0x4($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_801B6DF0)
    sw $v0, %lo(D_801B6DF0)($at)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_801B6DF8)
    sw $v0, %lo(D_801B6DF8)($at)
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(fury_brand_wave_request)
    addiu $a0, $a0, %lo(fury_brand_wave_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(fury_brand_next_packet)
    lw $a3, %lo(fury_brand_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(fury_brand_next_packet)
    sw $v0, %lo(fury_brand_next_packet)($at)
    bne $v1, $zero, .L801B06AC
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B06AC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_brand 801B06C4 RunFuryBrand
# WHAT IT DOES: Runs the limit break at one target.
# HOW: Three marks, the first two crossed and the third upright, each with one white frame of the screen. In frames 65 to 69 three sparks a frame at
#      random places round the target. At 75 the rings and the wave, at 85 the hit and the end.
# Entry: nothing; the running task holds the target in state, its place and its distance. Exit: nothing.
.section .text.RunFuryBrand, "ax", @progbits
.globl RunFuryBrand
RunFuryBrand:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0A6C
     addu $s2, $v0, $s0
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x37
    bne $v1, $v0, .L801B0768
     ori $v0, $zero, 0x38
    lui $a0, %hi(DrawFuryBrandMark)
    addiu $a0, $a0, %lo(DrawFuryBrandMark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    sh $zero, 0x0($s1)
    lhu $v0, 0x4($s2)
    sh $zero, 0x6($s1)
    sh $v0, 0x4($s1)
    lhu $v1, 0x8($s2)
    addiu $v0, $zero, -0x100
    sh $zero, 0xC($s1)
    sh $zero, 0xE($s1)
    sh $v0, 0x10($s1)
    sh $v1, 0x8($s1)
    lhu $v0, 0x14($s2)
    ori $a0, $zero, 0x1
    jal FadeScreenToWhite
     sh $v0, 0x14($s1)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x38
.L801B0768:
    bne $v1, $v0, .L801B0778
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x1
.L801B0778:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x39
    bne $v1, $v0, .L801B07E0
     ori $v0, $zero, 0x3A
    lui $a0, %hi(DrawFuryBrandMark)
    addiu $a0, $a0, %lo(DrawFuryBrandMark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    sh $zero, 0x0($s1)
    lhu $v0, 0x4($s2)
    sh $zero, 0x6($s1)
    sh $v0, 0x4($s1)
    lhu $v1, 0x8($s2)
    ori $v0, $zero, 0x100
    sh $zero, 0xC($s1)
    sh $zero, 0xE($s1)
    sh $v0, 0x10($s1)
    sh $v1, 0x8($s1)
    lhu $v0, 0x14($s2)
    ori $a0, $zero, 0x1
    jal FadeScreenToWhite
     sh $v0, 0x14($s1)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x3A
.L801B07E0:
    bne $v1, $v0, .L801B07F0
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x1
.L801B07F0:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x3B
    bne $v1, $v0, .L801B0858
     ori $v0, $zero, 0x3C
    lui $a0, %hi(DrawFuryBrandMark)
    addiu $a0, $a0, %lo(DrawFuryBrandMark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s1)
    lhu $v0, 0x4($s2)
    sh $zero, 0x6($s1)
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s2)
    sh $zero, 0xC($s1)
    sh $zero, 0xE($s1)
    sh $zero, 0x10($s1)
    sh $v0, 0x8($s1)
    lhu $v0, 0x14($s2)
    ori $a0, $zero, 0x1
    jal FadeScreenToWhite
     sh $v0, 0x14($s1)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x3C
.L801B0858:
    bne $v1, $v0, .L801B0868
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x1
.L801B0868:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x41
    sltiu $v0, $v0, 0x5
    beq $v0, $zero, .L801B09A0
     nop
    addu $s3, $zero, $zero
.L801B0884:
    lui $a0, %hi(DrawFuryBrandSpark)
    addiu $a0, $a0, %lo(DrawFuryBrandSpark)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    andi $v0, $v0, 0x1
    jal func_80042BE0
     sh $v0, 0x0($s1)
    andi $s0, $v0, 0xFFF
    jal rsin
     addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    lhu $v0, 0x4($s2)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x4($s1)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    addu $a0, $s0, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 6
    subu $a1, $a1, $v1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x6($s1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    lhu $v0, 0x8($s2)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x8($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    sh $zero, 0x14($s1)
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x32
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801B0884
     nop
.L801B09A0:
    lh $s0, 0x2($s2)
    ori $v0, $zero, 0x4B
    bne $s0, $v0, .L801B0A34
     ori $v0, $zero, 0x55
    lui $a0, %hi(StartFuryBrandRings)
    addiu $a0, $a0, %lo(StartFuryBrandRings)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    addu $s1, $v0, $s3
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    lh $v0, 0x2($s2)
    nop
    bne $v0, $s0, .L801B0A2C
     nop
    lui $a0, %hi(DrawFuryBrandWave)
    addiu $a0, $a0, %lo(DrawFuryBrandWave)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0x4($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
.L801B0A2C:
    lh $s0, 0x2($s2)
    ori $v0, $zero, 0x55
.L801B0A34:
    bne $s0, $v0, .L801B0A5C
     nop
    lh $a0, 0x0($s2)
    jal ShowTargetHit
     nop
    lh $v0, 0x2($s2)
    nop
    bne $v0, $s0, .L801B0A5C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0A5C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0A6C:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_brand 801B0A8C StartFuryBrandOnTarget
# WHAT IT DOES: Starts the limit break at one target.
# HOW: The task gets the target in state, the middle of its body, and how far before it the marks stand.
# Entry: the target's number. Exit: nothing.
.section .text.StartFuryBrandOnTarget, "ax", @progbits
.globl StartFuryBrandOnTarget
StartFuryBrandOnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunFuryBrand)
    addiu $a0, $a0, %lo(RunFuryBrand)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     sw $s1, 0x14($sp)
    addu $a0, $s0, $zero
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    sh $a0, 0x0($s1)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x14($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_brand 801B0B2C PlayFuryBrandSounds
# WHAT IT DOES: Plays the sounds of the limit break.
# HOW: A task for all targets together: one sound with the first mark, one with the rings, both from the targets' side of the picture.
# Entry: nothing; the running task holds the middle of the targets. Exit: nothing.
.section .text.PlayFuryBrandSounds, "ax", @progbits
.globl PlayFuryBrandSounds
PlayFuryBrandSounds:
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
    bne $a0, $zero, .L801B0BC4
     addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x37
    bne $v1, $v0, .L801B0B8C
     ori $v0, $zero, 0x4B
    jal GetSoundPan
     addiu $a0, $s0, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x13A
    j .L801B0BB4
     nop
.L801B0B8C:
    bne $v1, $v0, .L801B0BB4
     nop
    jal GetSoundPan
     addiu $a0, $s0, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x174
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0BB4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0BC4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_brand 801B0C38 StartFuryBrand
# WHAT IT DOES: Starts the limit break.
# HOW: Loads the textures, starts the task that gives out the packet buffers, has the battle start it at every target, and starts the task of the
#      sounds at the middle of the targets.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartFuryBrand, "ax", @progbits
.globl StartFuryBrand
StartFuryBrand:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $a0, %hi(fury_brand_textures)
    addiu $a0, $a0, %lo(fury_brand_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(FuryBrandPacketBufferTask)
    addiu $a0, $a0, %lo(FuryBrandPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $a3, %hi(StartFuryBrandOnTarget)
    addiu $a3, $a3, %lo(StartFuryBrandOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lui $a0, %hi(PlayFuryBrandSounds)
    addiu $a0, $a0, %lo(PlayFuryBrandSounds)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    sll $v0, $v0, 5
    lui $a1, %hi(D_80162D78)
    addiu $a1, $a1, %lo(D_80162D78)
    jal GetTargetsCentre
     addu $a1, $v0, $a1
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
