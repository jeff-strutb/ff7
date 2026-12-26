# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_triangle 801B008C DrawTriangleAttackHit
# WHAT IT DOES: Draws one burst at the target.
# HOW: A sprite that faces the camera and ends after its last picture. The common kind is darker than the other four.
# Entry: nothing; the running task holds the place, and the kind in valueC. Exit: the packet pointer moves on.
.section .text.DrawTriangleAttackHit, "ax", @progbits
.globl DrawTriangleAttackHit
DrawTriangleAttackHit:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lhu $v0, 0x2($s0)
    lui $t0, %hi(D_801D30C8)
    addiu $t0, $t0, %lo(D_801D30C8)
    sh $v0, 0x0($t0)
    lh $v1, 0x14($s0)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B00E8
     ori $a1, $zero, 0x60
    ori $a1, $zero, 0x40
.L801B00E8:
    addiu $a0, $t0, -0x8
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D30C6)
    sb $a1, %lo(D_801D30C6)($at)
    lui $at, %hi(D_801D30C5)
    sb $a1, %lo(D_801D30C5)($at)
    lui $at, %hi(D_801D30C4)
    sb $a1, %lo(D_801D30C4)($at)
    lh $v0, 0x14($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(triangle_attack_packet_pointer)
    lw $a3, %lo(triangle_attack_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(triangle_attack_burst_animations)
    addiu $at, $at, %lo(triangle_attack_burst_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($t0)
    lui $at, %hi(triangle_attack_packet_pointer)
    sw $v0, %lo(triangle_attack_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(triangle_attack_burst_animations)
    addiu $s1, $s1, %lo(triangle_attack_burst_animations)
    bne $v0, $zero, .L801B0190
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x14($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0190
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0190:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_triangle 801B01A8 DrawTriangleAttackLight
# WHAT IT DOES: Draws the light that spreads from the target when the attack hits.
# HOW: A flat model that always faces the camera. It grows evenly and gets darker for 16 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawTriangleAttackLight, "ax", @progbits
.globl DrawTriangleAttackLight
DrawTriangleAttackLight:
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
.L801B01D8:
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
    bne $v1, $zero, .L801B01D8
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
    lui $a0, %hi(triangle_attack_light_turn)
    addiu $a0, $a0, %lo(triangle_attack_light_turn)
    addiu $s0, $sp, 0x30
    lh $v0, 0x2($s1)
    addu $a1, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x800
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
    lui $v1, %hi(D_801D30EA)
    addiu $v1, $v1, %lo(D_801D30EA)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(triangle_attack_packet_pointer)
    lw $a3, %lo(triangle_attack_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 8
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(triangle_attack_packet_pointer)
    sw $v0, %lo(triangle_attack_packet_pointer)($at)
    bne $v1, $zero, .L801B0308
     ori $v1, $zero, 0x10
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0308
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0308:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_triangle 801B0320 RunTriangleAttackPyramid
# WHAT IT DOES: Draws the pyramid and moves it to the target.
# HOW: It is drawn as a body, one of six models by turns, a second model, and its sides, one model that is turned three times by a third of
#      a circle and once left as it is. It flickers and gets brighter for 15 frames, goes to a place over the target in five, turns five more,
#      then spins faster, shrinks, sinks and gets darker until it ends after 40 frames.
# Entry: nothing; the running task holds place and step, the angle in stepC and the size in valueD. Exit: the packet pointer moves on.
.section .text.RunTriangleAttackPyramid, "ax", @progbits
.globl RunTriangleAttackPyramid
RunTriangleAttackPyramid:
    addiu $sp, $sp, -0xD0
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0xCC($sp)
    sw $s6, 0xC8($sp)
    sw $s5, 0xC4($sp)
    sw $s4, 0xC0($sp)
    sw $s3, 0xBC($sp)
    sw $s2, 0xB8($sp)
    sw $s1, 0xB4($sp)
    sw $s0, 0xB0($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xF
    beq $v0, $zero, .L801B0384
     addiu $s1, $sp, 0xA0
    lhu $v0, 0x2($s2)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B0648
     nop
.L801B0384:
    lhu $v0, 0x16($s2)
    addu $a0, $s1, $zero
    sh $v0, 0xA0($sp)
    lhu $v0, 0x16($s2)
    addiu $a1, $sp, 0x10
    sh $zero, 0xA4($sp)
    addiu $v0, $v0, 0x800
    jal RotMatrixYXZ
     sh $v0, 0xA2($sp)
    addiu $a0, $sp, 0x10
    lh $v0, 0x18($s2)
    addiu $a1, $sp, 0x90
    sw $v0, 0x98($sp)
    sw $v0, 0x94($sp)
    jal ScaleMatrix
     sw $v0, 0x90($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, 0x2AAA
    lui $v0, %hi(triangle_attack_pyramid_brightness)
    lhu $v0, %lo(triangle_attack_pyramid_brightness)($v0)
    lui $t1, %hi(D_801D3106)
    addiu $t1, $t1, %lo(D_801D3106)
    sh $v0, 0x0($t1)
    lhu $a1, 0x2($s2)
    ori $v1, $v1, 0xAAAB
    sll $a1, $a1, 16
    sra $t0, $a1, 16
    mult $t0, $v1
    addu $s4, $zero, $zero
    addu $s5, $s0, $zero
    addiu $s3, $sp, 0x50
    addiu $a0, $t1, -0xA
    ori $a2, $zero, 0xC
    lui $a3, %hi(triangle_attack_packet_pointer)
    lw $a3, %lo(triangle_attack_packet_pointer)($a3)
    lui $v0, %hi(D_801D313E)
    addiu $v0, $v0, %lo(D_801D313E)
    addu $s6, $v0, $zero
    sra $a1, $a1, 31
    mfhi $v1
    subu $v1, $v1, $a1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $t0, $t0, $v0
    sll $t0, $t0, 16
    sra $t0, $t0, 14
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $at, %hi(triangle_attack_pyramid_body_models)
    addiu $at, $at, %lo(triangle_attack_pyramid_body_models)
    addu $at, $at, $t0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($t1)
    lui $v1, %hi(D_801D3116)
    addiu $v1, $v1, %lo(D_801D3116)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(triangle_attack_pyramid_brightness)
    lhu $v0, %lo(triangle_attack_pyramid_brightness)($v0)
    ori $s0, $zero, 0x1000
    lui $at, %hi(triangle_attack_packet_pointer)
    sw $a3, %lo(triangle_attack_packet_pointer)($at)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 5
    subu $v0, $s0, $v0
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    addiu $a0, $s6, -0xA
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(triangle_attack_pyramid_brightness)
    lhu $v0, %lo(triangle_attack_pyramid_brightness)($v0)
    ori $a2, $zero, 0xC
    lui $at, %hi(triangle_attack_packet_pointer)
    sw $a3, %lo(triangle_attack_packet_pointer)($at)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 5
    subu $s0, $s0, $v0
    jal DrawEffectModel
     sh $s0, 0x0($s6)
    lhu $v1, 0x16($s2)
    addu $a0, $s1, $zero
    sh $v1, 0xA0($sp)
    lhu $v1, 0x16($s2)
    addiu $a1, $sp, 0x10
    lui $at, %hi(triangle_attack_packet_pointer)
    sw $v0, %lo(triangle_attack_packet_pointer)($at)
    sh $zero, 0xA4($sp)
    addiu $v1, $v1, 0x800
    jal RotMatrixYXZ
     sh $v1, 0xA2($sp)
    addiu $a0, $sp, 0xA8
.L801B055C:
    addu $a1, $s5, $zero
    ori $v0, $zero, 0x4D8
    sll $v1, $s4, 16
    sra $v1, $v1, 16
    sh $v0, 0xA8($sp)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 6
    addu $v0, $v0, $v1
    sh $v0, 0xAA($sp)
    jal RotMatrixYXZ
     sh $zero, 0xAC($sp)
    addiu $a0, $sp, 0x10
    addu $a1, $s5, $zero
    jal MulMatrix0
     addu $a2, $s3, $zero
    addu $a0, $s3, $zero
    jal ScaleMatrix
     addiu $a1, $sp, 0x90
    lh $v0, 0x4($s2)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x64($sp)
    lh $v0, 0x6($s2)
    addu $a1, $s3, $zero
    sw $v0, 0x68($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s3, $zero
    jal CompMatrix
     sw $v0, 0x6C($sp)
    jal SetRotMatrix
     addu $a0, $s3, $zero
    jal SetTransMatrix
     addu $a0, $s3, $zero
    addiu $a0, $s6, -0xA
    ori $a2, $zero, 0xC
    ori $v0, $zero, 0x1000
    lui $a3, %hi(triangle_attack_packet_pointer)
    lw $a3, %lo(triangle_attack_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(triangle_attack_pyramid_brightness)
    lhu $v1, %lo(triangle_attack_pyramid_brightness)($v1)
    addiu $a1, $a1, 0x70
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($s6)
    addiu $v1, $s4, 0x1
    addu $s4, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    lui $at, %hi(triangle_attack_packet_pointer)
    sw $v0, %lo(triangle_attack_packet_pointer)($at)
    bne $v1, $zero, .L801B055C
     addiu $a0, $sp, 0xA8
.L801B0648:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0774
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xF
    beq $v0, $zero, .L801B0688
     nop
    lui $v0, %hi(triangle_attack_pyramid_brightness)
    lhu $v0, %lo(triangle_attack_pyramid_brightness)($v0)
    nop
    addiu $v0, $v0, 0x8
    lui $at, %hi(triangle_attack_pyramid_brightness)
    sh $v0, %lo(triangle_attack_pyramid_brightness)($at)
.L801B0688:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0xF
    sltiu $v0, $v0, 0x5
    beq $v0, $zero, .L801B06DC
     nop
    lhu $v0, 0x4($s2)
    lhu $a0, 0xC($s2)
    lhu $v1, 0x6($s2)
    lhu $a1, 0xE($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s2)
    lhu $v0, 0x8($s2)
    lhu $a0, 0x10($s2)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s2)
    lhu $v1, 0x16($s2)
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0x80
    sh $v0, 0x8($s2)
    sh $v1, 0x16($s2)
.L801B06DC:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x14
    sltiu $v0, $v0, 0x5
    beq $v0, $zero, .L801B0704
     nop
    lhu $v0, 0x16($s2)
    nop
    addiu $v0, $v0, 0x80
    sh $v0, 0x16($s2)
.L801B0704:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x19
    bne $v0, $zero, .L801B0750
     nop
    lhu $v0, 0x16($s2)
    lhu $v1, 0x18($s2)
    addiu $v0, $v0, 0x100
    sh $v0, 0x16($s2)
    lhu $v0, 0x6($s2)
    addiu $v1, $v1, -0x7D0
    sh $v1, 0x18($s2)
    lui $v1, %hi(triangle_attack_pyramid_brightness)
    lhu $v1, %lo(triangle_attack_pyramid_brightness)($v1)
    addiu $v0, $v0, 0x50
    addiu $v1, $v1, -0x4
    sh $v0, 0x6($s2)
    lui $at, %hi(triangle_attack_pyramid_brightness)
    sh $v1, %lo(triangle_attack_pyramid_brightness)($at)
.L801B0750:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0774
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0774:
    lw $ra, 0xCC($sp)
    lw $s6, 0xC8($sp)
    lw $s5, 0xC4($sp)
    lw $s4, 0xC0($sp)
    lw $s3, 0xBC($sp)
    lw $s2, 0xB8($sp)
    lw $s1, 0xB4($sp)
    lw $s0, 0xB0($sp)
    addiu $sp, $sp, 0xD0
    jr $ra
     nop

# @routine m_triangle 801B07A0 DrawTriangleAttackBolt
# WHAT IT DOES: Draws one bolt round the glow.
# HOW: Runs as a draw task. A sprite that faces the camera with a turn of its own; one of two animations, which it ends with.
# Entry: nothing; the running draw task holds the place, the turn in step and the kind in valueC. Exit: the battle's packet pointer moves on.
.section .text.DrawTriangleAttackBolt, "ax", @progbits
.globl DrawTriangleAttackBolt
DrawTriangleAttackBolt:
    addiu $sp, $sp, -0x78
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B07D0:
    sll $v0, $a0, 16
    addiu $v1, $a0, 0x1
    addu $a0, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0x2C($v0)
    sh $zero, 0x26($v0)
    bne $v1, $zero, .L801B07D0
     sh $zero, 0x20($v0)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x44
    jal RotTrans
     addiu $a2, $sp, 0x58
    addiu $a0, $s1, 0xC
    addiu $a1, $sp, 0x10
    ori $v0, $zero, 0x3000
    sh $v0, 0x40($sp)
    sh $v0, 0x38($sp)
    jal RotMatrixYXZ
     sh $v0, 0x30($sp)
    addiu $s0, $sp, 0x30
    addu $a0, $s0, $zero
    jal MulMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v1, %hi(D_801D314C)
    addiu $v1, $v1, %lo(D_801D314C)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x14($s1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(triangle_attack_bolt_animations)
    addiu $at, $at, %lo(triangle_attack_bolt_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s0, %hi(triangle_attack_bolt_animations)
    addiu $s0, $s0, %lo(triangle_attack_bolt_animations)
    bne $v0, $zero, .L801B0904
     nop
    lhu $v0, 0x2($s1)
    lh $v1, 0x14($s1)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    sh $v0, 0x2($s1)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0904
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0904:
    lw $ra, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_triangle 801B091C DrawTriangleAttackGround
# WHAT IT DOES: Draws the light on the ground under the target.
# HOW: The same model is drawn twice, small and large, turning opposite ways, with two of four models by turns. It gets brighter for eight
#      frames, darker from frame 13 on, and ends after 20.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawTriangleAttackGround, "ax", @progbits
.globl DrawTriangleAttackGround
DrawTriangleAttackGround:
    addiu $sp, $sp, -0x60
    sw $s3, 0x4C($sp)
    addiu $s3, $sp, 0x30
    addu $a0, $s3, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $v0, 0x2($s0)
    addiu $a1, $sp, 0x10
    sh $zero, 0x34($sp)
    sh $zero, 0x30($sp)
    sll $v0, $v0, 6
    jal RotMatrix
     sh $v0, 0x32($sp)
    addiu $a0, $sp, 0x10
    lui $s1, %hi(triangle_attack_ground_scale)
    addiu $s1, $s1, %lo(triangle_attack_ground_scale)
    addu $a1, $s1, $zero
    ori $v0, $zero, 0x1800
    sw $v0, 0x8($s1)
    jal ScaleMatrix
     sw $v0, 0x0($s1)
    lui $s5, %hi(battle_camera_matrix)
    addiu $s5, $s5, %lo(battle_camera_matrix)
    addu $a0, $s5, $zero
    lh $v0, 0x4($s0)
    addiu $a1, $sp, 0x10
    sw $zero, 0x28($sp)
    sw $v0, 0x24($sp)
    lh $v0, 0x8($s0)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $v1, %hi(triangle_attack_ground_brightness)
    lh $v1, %lo(triangle_attack_ground_brightness)($v1)
    lui $s2, %hi(D_801D3176)
    addiu $s2, $s2, %lo(D_801D3176)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    sh $v0, 0x0($s2)
    lh $v1, 0x2($s0)
    addiu $s4, $s2, -0xA
    bgez $v1, .L801B0A08
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L801B0A08:
    addu $a0, $s4, $zero
    ori $a2, $zero, 0xC
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    lui $a3, %hi(triangle_attack_packet_pointer)
    lw $a3, %lo(triangle_attack_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $at, %hi(triangle_attack_ground_models)
    addiu $at, $at, %lo(triangle_attack_ground_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($s2)
    addu $a0, $s3, $zero
    lhu $v1, 0x2($s0)
    addiu $a1, $sp, 0x10
    lui $at, %hi(triangle_attack_packet_pointer)
    sw $v0, %lo(triangle_attack_packet_pointer)($at)
    sh $zero, 0x34($sp)
    sh $zero, 0x30($sp)
    subu $v1, $zero, $v1
    sll $v1, $v1, 6
    jal RotMatrix
     sh $v1, 0x32($sp)
    addiu $a0, $sp, 0x10
    addu $a1, $s1, $zero
    ori $v0, $zero, 0x2800
    sw $v0, 0x8($a1)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    addu $a0, $s5, $zero
    lh $v0, 0x4($s0)
    addiu $a1, $sp, 0x10
    sw $zero, 0x28($sp)
    sw $v0, 0x24($sp)
    lh $v0, 0x8($s0)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x2($s0)
    lui $s1, %hi(triangle_attack_ground_models)
    addiu $s1, $s1, %lo(triangle_attack_ground_models)
    addiu $v1, $v0, 0x2
    bgez $v1, .L801B0AE4
     addu $a1, $v1, $zero
    addiu $a1, $v0, 0x5
.L801B0AE4:
    addu $a0, $s4, $zero
    ori $a2, $zero, 0xC
    sra $v0, $a1, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lui $a3, %hi(triangle_attack_packet_pointer)
    lw $a3, %lo(triangle_attack_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $v0, 0x0($v0)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($s2)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(triangle_attack_packet_pointer)
    sw $v0, %lo(triangle_attack_packet_pointer)($at)
    bne $v1, $zero, .L801B0BB4
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B0B64
     nop
    lui $v0, %hi(triangle_attack_ground_brightness)
    lhu $v0, %lo(triangle_attack_ground_brightness)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(triangle_attack_ground_brightness)
    sh $v0, %lo(triangle_attack_ground_brightness)($at)
.L801B0B64:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0xD
    bne $v0, $zero, .L801B0B90
     ori $v1, $zero, 0x14
    lui $v0, %hi(triangle_attack_ground_brightness)
    lhu $v0, %lo(triangle_attack_ground_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(triangle_attack_ground_brightness)
    sh $v0, %lo(triangle_attack_ground_brightness)($at)
.L801B0B90:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0BB4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0BB4:
    lw $ra, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_triangle 801B0BDC DrawTriangleAttackGlow
# WHAT IT DOES: Draws the glow round the target and sends out the bolts.
# HOW: A sprite with two pictures by turns, whose size follows half a wave over 20 frames. In each of the first twelve frames a bolt
#      starts, turned by a row of twelve steps of about a twelfth of a circle and a random part, and of a random kind.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawTriangleAttackGlow, "ax", @progbits
.globl DrawTriangleAttackGlow
DrawTriangleAttackGlow:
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
    lh $v0, 0x2($s1)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 1
    addiu $a0, $s1, 0x4
    sll $v0, $v0, 18
    sra $a1, $v0, 16
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801D3194)
    addiu $t0, $t0, %lo(D_801D3194)
    addiu $a0, $t0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s1)
    lui $a3, %hi(triangle_attack_packet_pointer)
    lw $a3, %lo(triangle_attack_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(triangle_attack_packet_pointer)
    sw $v0, %lo(triangle_attack_packet_pointer)($at)
    bne $v1, $zero, .L801B0DAC
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xC
    beq $v0, $zero, .L801B0D88
     nop
    lui $a0, %hi(DrawTriangleAttackBolt)
    addiu $a0, $a0, %lo(DrawTriangleAttackBolt)
    jal StartDrawTask
     nop
    sll $s0, $v0, 5
    lui $v0, %hi(drawTasks)
    addiu $v0, $v0, %lo(drawTasks)
    lhu $v1, 0x4($s1)
    addu $s0, $s0, $v0
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    sh $zero, 0xE($s0)
    sh $zero, 0xC($s0)
    jal func_80042BE0
     sh $v0, 0x8($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    lh $v1, 0x2($s1)
    nop
    sll $v1, $v1, 1
    lui $at, %hi(triangle_attack_bolt_directions)
    addiu $at, $at, %lo(triangle_attack_bolt_directions)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    nop
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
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
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x64
    jal func_80042BE0
     sh $a1, 0x10($s0)
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x14($s0)
.L801B0D88:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0DAC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0DAC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_triangle 801B0DC4 RunTriangleAttack
# WHAT IT DOES: Runs Triangle Attack at one target.
# HOW: Frame 0 starts the pyramid, away from the targets, and turns the stage dark red. Frame 38 starts the light on the ground and
#      the glow, frame 60 the light of the hit. In frames 59 to 62 three bursts a frame come up round the target. Frame 63 tells the battle of
#      the hit and plays its sound. The task ends after 80 frames and lets the stage get light again.
# Entry: nothing; the running task holds the target's place in step, and the target. Exit: nothing.
.section .text.RunTriangleAttack, "ax", @progbits
.globl RunTriangleAttack
RunTriangleAttack:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x58
    sw $s0, 0x40($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1260
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0EEC
     nop
    lui $a0, %hi(RunTriangleAttackPyramid)
    addiu $a0, $a0, %lo(RunTriangleAttackPyramid)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lui $a2, 0x6666
    addiu $v0, $zero, -0x258
    sh $v0, 0x6($s1)
    addiu $v0, $zero, -0x6A4
    sh $zero, 0x4($s1)
    sh $v0, 0x8($s1)
    lh $a0, 0xC($s2)
    lh $v0, 0x4($s1)
    ori $a2, $a2, 0x6667
    subu $a0, $a0, $v0
    mult $a0, $a2
    lh $a1, 0x6($s1)
    mfhi $v0
    addiu $v1, $zero, -0x7D0
    subu $v1, $v1, $a1
    mult $v1, $a2
    sra $a0, $a0, 31
    sra $v0, $v0, 1
    subu $v0, $v0, $a0
    sra $v1, $v1, 31
    sh $v0, 0xC($s1)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a2
    ori $a1, $zero, 0x14
    sh $zero, 0x16($s1)
    ori $v0, $zero, 0x6000
    sra $v1, $v1, 31
    sh $v0, 0x18($s1)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0x10($s1)
    ori $v0, $zero, 0x20
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    jal FadeStageBrightness
     ori $a0, $zero, 0x1000
.L801B0EEC:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x26
    bne $v1, $v0, .L801B0F6C
     ori $v0, $zero, 0x3C
    lui $a0, %hi(DrawTriangleAttackGround)
    addiu $a0, $a0, %lo(DrawTriangleAttackGround)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0xC($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0xE($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x10($s2)
    lui $a0, %hi(DrawTriangleAttackGlow)
    addiu $a0, $a0, %lo(DrawTriangleAttackGlow)
    jal StartEffectTask
     sh $v0, 0x8($s1)
    sll $v0, $v0, 5
    lhu $v1, 0xC($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0xE($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x10($s2)
    nop
    sh $v0, 0x8($s1)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x3C
.L801B0F6C:
    bne $v1, $v0, .L801B0FAC
     nop
    lui $a0, %hi(DrawTriangleAttackLight)
    addiu $a0, $a0, %lo(DrawTriangleAttackLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0xC($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0xE($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x10($s2)
    nop
    sh $v0, 0x8($s1)
.L801B0FAC:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x3F
    bne $v1, $v0, .L801B0FD8
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
    ori $a0, $zero, 0x95
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B0FD8:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x3B
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B1230
     nop
    lui $a0, %hi(DrawTriangleAttackHit)
    addiu $a0, $a0, %lo(DrawTriangleAttackHit)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0xC($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0xE($s2)
    lui $s0, 0x1B4E
    sh $v0, 0x6($s1)
    lhu $v0, 0x10($s2)
    ori $s0, $s0, 0x81B5
    jal func_80042BE0
     sh $v0, 0x8($s1)
    mult $v0, $s0
    lhu $a1, 0x4($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x6($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s1)
    mult $v0, $s0
    lhu $a1, 0x8($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B10FC
     addu $s3, $zero, $zero
    addiu $v0, $v1, 0x3
.L801B10FC:
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sh $v0, 0x14($s1)
    lui $s0, 0x51EB
    ori $s0, $s0, 0x851F
.L801B1114:
    lui $a0, %hi(DrawTriangleAttackHit)
    addiu $a0, $a0, %lo(DrawTriangleAttackHit)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0xC($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0xE($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x10($s2)
    jal func_80042BE0
     sh $v0, 0x8($s1)
    mult $v0, $s0
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x320
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x320
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s1)
    mult $v0, $s0
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    ori $v1, $zero, 0x4
    sh $v1, 0x14($s1)
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lhu $a2, 0x8($s1)
    slti $a1, $a1, 0x2
    addiu $a2, $a2, -0x320
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    bne $a1, $zero, .L801B1114
     sh $a2, 0x8($s1)
.L801B1230:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x50
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1260
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1260:
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_triangle 801B1340 StartTriangleAttackOnTargets
# WHAT IT DOES: Starts Triangle Attack at all targets.
# HOW: Starts the task that changes the packet buffer, loads the textures, starts the attack at one target after the other and plays the
#      sound.
# Entry: targets, attacker. Exit: nothing.
.section .text.StartTriangleAttackOnTargets, "ax", @progbits
.globl StartTriangleAttackOnTargets
StartTriangleAttackOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(TriangleAttackPacketBufferTask)
    addiu $a0, $a0, %lo(TriangleAttackPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(triangle_attack_textures)
    addiu $a0, $a0, %lo(triangle_attack_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartTriangleAttackAtTarget)
    addiu $a3, $a3, %lo(StartTriangleAttackAtTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0xFF
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
