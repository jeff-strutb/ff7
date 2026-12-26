# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tsurara 801B00B0 PlaceIcicleSprite
# WHAT IT DOES: Prepares the drawing of a flat sprite that has a turn of its own.
# HOW: Only the place goes through the camera's matrix. The turn alone is the matrix to draw with: the size is put into it first and then
#      overwritten, so it has no effect.
# Entry: place, turn, size. Exit: the matrix, which the geometry processor holds too.
.section .text.PlaceIcicleSprite, "ax", @progbits
.globl PlaceIcicleSprite
PlaceIcicleSprite:
    addiu $sp, $sp, -0x30
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s3, 0x24($sp)
    addu $s3, $a1, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a2, $zero
    addu $a1, $zero, $zero
    lui $a2, %hi(icicle_sprite_matrix)
    addiu $a2, $a2, %lo(icicle_sprite_matrix)
    addiu $t0, $a2, 0x6
    addiu $a3, $a2, 0xC
    sw $ra, 0x28($sp)
    sw $s0, 0x18($sp)
.L801B00E8:
    sll $v1, $a1, 16
    addiu $a0, $a1, 0x1
    addu $a1, $a0, $zero
    sra $v1, $v1, 15
    addu $v0, $v1, $a3
    sh $zero, 0x0($v0)
    addu $v0, $v1, $t0
    addu $v1, $v1, $a2
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x3
    sh $zero, 0x0($v0)
    bne $a0, $zero, .L801B00E8
     sh $zero, 0x0($v1)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    lui $s1, %hi(D_801D1B20)
    addiu $s1, $s1, %lo(D_801D1B20)
    addu $a1, $s1, $zero
    jal RotTrans
     addiu $a2, $sp, 0x10
    addu $a0, $s3, $zero
    addiu $s0, $s1, -0x14
    addu $a1, $s0, $zero
    lui $at, %hi(D_801D1B1C)
    sh $s2, %lo(D_801D1B1C)($at)
    lui $at, %hi(D_801D1B14)
    sh $s2, %lo(D_801D1B14)($at)
    jal RotMatrixYXZ
     sh $s2, -0x14($s1)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $v0, $s0, $zero
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_tsurara 801B01A8 DrawIcicleSplinter
# WHAT IT DOES: Draws one splinter of ice and moves it on.
# HOW: Runs as a draw task. A sprite that spins and falls faster and faster. It gets darker from frame 12 on and ends after 20.
# Entry: nothing; the running draw task holds place, step and the picture in valueC. Exit: the battle's packet pointer moves on.
.section .text.DrawIcicleSplinter, "ax", @progbits
.globl DrawIcicleSplinter
DrawIcicleSplinter:
    addiu $sp, $sp, -0x20
    addiu $a1, $sp, 0x10
    ori $a2, $zero, 0x1800
    lui $v1, %hi(currentDrawTask)
    lh $v1, %lo(currentDrawTask)($v1)
    lui $v0, %hi(drawTasks)
    addiu $v0, $v0, %lo(drawTasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s0, $v1, $v0
    lhu $v0, 0x2($s0)
    addiu $a0, $s0, 0x4
    sll $v0, $v0, 8
    jal PlaceIcicleSprite
     sh $v0, 0x14($sp)
    lui $v1, %hi(icicle_splinter_request)
    addiu $v1, $v1, %lo(icicle_splinter_request)
    lh $v0, 0x14($s0)
    addiu $t0, $v1, 0x4
    sll $v0, $v0, 2
    lui $at, %hi(icicle_splinter_animations)
    addiu $at, $at, %lo(icicle_splinter_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a3, $v1, 0x5
    sw $v0, 0x0($v1)
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B0244
     addiu $a1, $v1, 0x6
    lbu $v1, 0x2($s0)
    ori $v0, $zero, 0x14
    subu $v0, $v0, $v1
    j .L801B0248
     sll $v0, $v0, 4
.L801B0244:
    ori $v0, $zero, 0x80
.L801B0248:
    lui $a0, %hi(icicle_splinter_request)
    addiu $a0, $a0, %lo(icicle_splinter_request)
    ori $a2, $zero, 0xC
    sb $v0, 0x0($a1)
    sb $v0, 0x0($a3)
    sb $v0, 0x0($t0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B02F0
     nop
    lhu $v0, 0xE($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x8($s0)
    lhu $a1, 0x10($s0)
    addiu $v0, $v0, 0x28
    sh $v0, 0xE($s0)
    lhu $v0, 0x4($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    lhu $v1, 0x6($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    lhu $a0, 0xE($s0)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x6($s0)
    ori $v1, $zero, 0x14
    bne $v0, $v1, .L801B02F0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B02F0:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tsurara 801B0304 DrawIcicleCloud
# WHAT IT DOES: Draws one cloud of frost and moves it on.
# HOW: A sprite that faces the camera. It ends after its last picture.
# Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
.section .text.DrawIcicleCloud, "ax", @progbits
.globl DrawIcicleCloud
DrawIcicleCloud:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2000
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
    lui $v1, %hi(D_801D1AA4)
    addiu $v1, $v1, %lo(D_801D1AA4)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(icicle_packet_pointer)
    lw $a3, %lo(icicle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(icicle_packet_pointer)
    sw $v0, %lo(icicle_packet_pointer)($at)
    bne $v1, $zero, .L801B03DC
     nop
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x10($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sh $v1, 0x8($s0)
    lui $v1, %hi(D_801D18C4)
    lw $v1, %lo(D_801D18C4)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B03DC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B03DC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tsurara 801B03F0 RunFallingIcicle
# WHAT IT DOES: Draws one icicle and lets it fall.
# HOW: It falls faster and faster until it is 100 below the ground, then tips over. It gets darker from frame 17 on and ends after 25.
# Entry: nothing; the running task holds the place, the fall in step.vy, the model in valueC and the angles in stepC and valueD.
#        Exit: the packet pointer moves on.
.section .text.RunFallingIcicle, "ax", @progbits
.globl RunFallingIcicle
RunFallingIcicle:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $v0, 0x18($s0)
    addiu $a0, $sp, 0x50
    sh $v0, 0x50($sp)
    lhu $v0, 0x16($s0)
    addiu $a1, $sp, 0x10
    sh $zero, 0x54($sp)
    jal RotMatrixYXZ
     sh $v0, 0x52($sp)
    lui $a1, %hi(icicle_scale)
    addiu $a1, $a1, %lo(icicle_scale)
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
    lh $v0, 0x14($s0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(icicle_models)
    addiu $at, $at, %lo(icicle_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $v1, %hi(icicle_request)
    addiu $v1, $v1, %lo(icicle_request)
    sw $v0, 0x0($v1)
    lh $v0, 0x2($s0)
    nop
    addu $a0, $v0, $zero
    slti $v0, $v0, 0x11
    bne $v0, $zero, .L801B04D0
     addiu $v1, $v1, 0xA
    ori $v0, $zero, 0x19
    subu $v0, $v0, $a0
    j .L801B04D4
     sll $v0, $v0, 4
.L801B04D0:
    ori $v0, $zero, 0x80
.L801B04D4:
    lui $a0, %hi(icicle_request)
    addiu $a0, $a0, %lo(icicle_request)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(icicle_packet_pointer)
    lw $a3, %lo(icicle_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(icicle_packet_pointer)
    sw $v0, %lo(icicle_packet_pointer)($at)
    bne $v1, $zero, .L801B0578
     nop
    lh $v0, 0x6($s0)
    nop
    slti $v0, $v0, 0x64
    beq $v0, $zero, .L801B0544
     nop
    lhu $v0, 0xE($s0)
    lhu $v1, 0x6($s0)
    addiu $v0, $v0, 0x32
    addu $v1, $v1, $v0
    sh $v0, 0xE($s0)
    j .L801B0554
     sh $v1, 0x6($s0)
.L801B0544:
    lhu $v0, 0x18($s0)
    nop
    addiu $v0, $v0, 0x40
    sh $v0, 0x18($s0)
.L801B0554:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x19
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0578
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0578:
    lw $ra, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_tsurara 801B058C DrawIcicleGroundRing
# WHAT IT DOES: Draws the ring that spreads over the ground where the icicles come down.
# HOW: A model that grows evenly and goes to black in 15 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawIcicleGroundRing, "ax", @progbits
.globl DrawIcicleGroundRing
DrawIcicleGroundRing:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    lui $a1, %hi(icicle_ring_matrix)
    addiu $a1, $a1, %lo(icicle_ring_matrix)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_801D1AEC)
    sh $v0, %lo(D_801D1AEC)($at)
    lui $at, %hi(D_801D1AE4)
    sh $v0, %lo(D_801D1AE4)($at)
    sh $v0, 0x0($a1)
    lh $v0, 0x4($s0)
    nop
    lui $at, %hi(D_801D1AF0)
    sw $v0, %lo(D_801D1AF0)($at)
    lh $v0, 0x6($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_801D1AF4)
    sw $v0, %lo(D_801D1AF4)($at)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_801D1AF8)
    sw $v0, %lo(D_801D1AF8)($at)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801D1B06)
    addiu $t0, $t0, %lo(D_801D1B06)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x2($s0)
    lui $a3, %hi(icicle_packet_pointer)
    lw $a3, %lo(icicle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(icicle_packet_pointer)
    sw $v0, %lo(icicle_packet_pointer)($at)
    bne $v1, $zero, .L801B06BC
     ori $v1, $zero, 0xF
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B06BC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B06BC:
    lw $ra, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_tsurara 801B06D0 RunIcicleDrop
# WHAT IT DOES: Runs Icicle at one target.
# HOW: Frame 0 starts five icicles in a circle of 500 round the target, 3000 to 5000 above the ground. Frame 10 starts the ring. In frames 10
#      to 13 two clouds and two splinters a frame fly off in random directions. In frame 30 the battle is told of the hit. The task ends
#      after 45 frames.
# Entry: nothing; the running task holds the target's place in step and its number in stepD. Exit: nothing.
.section .text.RunIcicleDrop, "ax", @progbits
.globl RunIcicleDrop
RunIcicleDrop:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0B54
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0898
     nop
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B0738
     addu $s4, $zero, $zero
    addiu $v0, $v1, 0xFFF
.L801B0738:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $s3, $v1, $v0
.L801B0744:
    lui $a0, %hi(RunFallingIcicle)
    addiu $a0, $a0, %lo(RunFallingIcicle)
    jal StartEffectTask
     sll $s0, $s3, 16
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lhu $v0, 0xC($s2)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal rsin
     sh $v0, 0x4($s1)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lhu $v0, 0x10($s2)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s1)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    ori $v1, $zero, 0x64
    sh $v1, 0xE($s1)
    sra $v1, $v0, 31
    sh $s3, 0x16($s1)
    sh $zero, 0x18($s1)
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v1, $zero, -0xBB8
    subu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x6($s1)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x14($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addiu $a1, $s4, 0x1
    addu $s4, $a1, $zero
    addiu $a2, $s3, 0x2D0
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x5
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B0744
     addu $s3, $a2, $v0
.L801B0898:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B08DC
     nop
    lui $a0, %hi(DrawIcicleGroundRing)
    addiu $a0, $a0, %lo(DrawIcicleGroundRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0xC($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0x10($s2)
    sh $zero, 0x6($s1)
    sh $v0, 0x8($s1)
.L801B08DC:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0xA
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B0B14
     nop
    addu $s4, $zero, $zero
.L801B08F8:
    jal func_80042DA8
     nop
    bgez $v0, .L801B090C
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B090C:
    lui $a0, %hi(DrawIcicleCloud)
    addiu $a0, $a0, %lo(DrawIcicleCloud)
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    jal StartEffectTask
     subu $s0, $v0, $s0
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rsin
     sh $v1, 0xC($s1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal func_80042DA8
     sh $v1, 0x10($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    subu $v0, $zero, $v0
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    lh $v0, 0xC($s1)
    lhu $v1, 0xC($s2)
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    addiu $v0, $s4, 0x1
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x4($s1)
    lh $v1, 0x10($s1)
    lhu $a0, 0x10($s2)
    slti $v0, $v0, 0x2
    sh $zero, 0x6($s1)
    sll $v1, $v1, 2
    addu $a0, $a0, $v1
    bne $v0, $zero, .L801B08F8
     sh $a0, 0x8($s1)
    addu $s4, $zero, $zero
.L801B0A04:
    jal func_80042DA8
     nop
    bgez $v0, .L801B0A18
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0A18:
    lui $a0, %hi(DrawIcicleSplinter)
    addiu $a0, $a0, %lo(DrawIcicleSplinter)
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    jal StartDrawTask
     subu $s0, $v0, $s0
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $s1, $v0, $v1
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rsin
     sh $v1, 0xC($s1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal func_80042DA8
     sh $v1, 0x10($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v1, $zero, -0x12C
    subu $v1, $v1, $v0
    lh $v0, 0xC($s1)
    sh $v1, 0xE($s1)
    lhu $v1, 0xC($s2)
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    sh $v1, 0x4($s1)
    lhu $a0, 0x10($s2)
    addiu $v0, $s4, 0x1
    sh $s4, 0x14($s1)
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lh $v1, 0x10($s1)
    slti $v0, $v0, 0x2
    sh $zero, 0x6($s1)
    sll $v1, $v1, 2
    addu $a0, $a0, $v1
    bne $v0, $zero, .L801B0A04
     sh $a0, 0x8($s1)
.L801B0B14:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B0B30
     nop
    lh $a0, 0x1A($s2)
    jal ShowTargetHit
     nop
.L801B0B30:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x2D
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0B54
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0B54:
    lw $ra, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_tsurara 801B0C38 StartIcicleOnTargets
# WHAT IT DOES: Starts Icicle at all targets.
# HOW: Starts the task that changes the packet buffer, loads the textures, starts the icicles at one target after the other, plays the sound
#      and turns the stage dark blue in ten frames.
# Entry: targets, attacker. Exit: nothing.
.section .text.StartIcicleOnTargets, "ax", @progbits
.globl StartIcicleOnTargets
StartIcicleOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(EndIcicleEffect)
    addiu $a0, $a0, %lo(EndIcicleEffect)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(icicle_textures)
    addiu $a0, $a0, %lo(icicle_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartIcicleAtTarget)
    addiu $a3, $a3, %lo(StartIcicleAtTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x16E
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    ori $a0, $zero, 0x1000
    ori $v0, $zero, 0x40
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
