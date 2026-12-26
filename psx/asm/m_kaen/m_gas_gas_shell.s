# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kaen 801B04D8 DrawKaenFlame
# WHAT IT DOES: Draws one burst of fire.
# HOW: One of three animated sprites that faces the camera, one picture for each frame. The burst at the attacker is smaller than the others.
# Entry: nothing; the running drawing task holds the place and, in stepC, which sprite. Exit: the packet pointer moves on.
.section .text.DrawKaenFlame, "ax", @progbits
.globl DrawKaenFlame
DrawKaenFlame:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x3000
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x16($s0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B0518
     addiu $a0, $s0, 0x4
    ori $a1, $zero, 0x2000
.L801B0518:
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(kaen_flame_request)
    addiu $a0, $a0, %lo(kaen_flame_request)
    lh $v0, 0x16($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(kaen_flame_animations)
    addiu $at, $at, %lo(kaen_flame_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $a2, $zero, 0xC
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($s0)
    nop
    lui $at, %hi(D_801D3ED0)
    sh $v0, %lo(D_801D3ED0)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(kaen_flame_animations)
    addiu $s1, $s1, %lo(kaen_flame_animations)
    bne $v0, $zero, .L801B05C4
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x16($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B05C4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B05C4:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_kaen 801B05DC DrawKaenStone
# WHAT IT DOES: Draws one glowing piece of the burst ball of fire and moves it on.
# HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made larger. The first four pictures are
#      smaller. It falls, bounces off the ground and gets darker in its last 8 frames. It ends after 20 frames.
# Entry: nothing; the running task holds the place, the way, the turn in valueC and the picture in stepC. Exit: the packet pointer moves on.
.section .text.DrawKaenStone, "ax", @progbits
.globl DrawKaenStone
DrawKaenStone:
    addiu $sp, $sp, -0x78
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B0610:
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
    bne $v1, $zero, .L801B0610
     sh $zero, 0x20($v0)
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B0660
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0x14
    subu $s2, $v0, $v1
.L801B0660:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    lhu $v0, 0x14($s1)
    addu $a0, $s0, $zero
    jal SetRotMatrix
     sh $v0, 0x54($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x44
    jal RotTrans
     addiu $a2, $sp, 0x58
    ori $v1, $zero, 0x2000
    lh $v0, 0x16($s1)
    nop
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L801B06B4
     addiu $s0, $sp, 0x30
    ori $v1, $zero, 0x1400
.L801B06B4:
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    sh $v1, 0x40($sp)
    sh $v1, 0x38($sp)
    jal RotMatrixYXZ
     sh $v1, 0x30($sp)
    addu $a0, $s0, $zero
    jal MulMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lhu $v0, 0x16($s1)
    ori $v1, $zero, 0x8
    lui $at, %hi(D_801D3EE8)
    sh $v0, %lo(D_801D3EE8)($at)
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B070C
     ori $v0, $zero, 0x2E
    ori $v0, $zero, 0x2C
.L801B070C:
    lui $at, %hi(D_801D3EE7)
    sb $v0, %lo(D_801D3EE7)($at)
    sll $v0, $s2, 4
    lui $v1, %hi(D_801D3EE4)
    addiu $v1, $v1, %lo(D_801D3EE4)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D3EE6)
    sb $v0, %lo(D_801D3EE6)($at)
    lui $at, %hi(D_801D3EE5)
    sb $v0, %lo(D_801D3EE5)($at)
    sb $v0, 0x0($v1)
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
    bne $v1, $zero, .L801B07F0
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x10($s1)
    lh $a0, 0x6($s1)
    addu $v0, $v0, $v1
    blez $a0, .L801B07B4
     sh $v0, 0x8($s1)
    lh $v0, 0xE($s1)
    sh $zero, 0x6($s1)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
.L801B07B4:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, 0x14
    sh $v0, 0xE($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x200
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B07F0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B07F0:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_kaen 801B080C DrawKaenBall
# WHAT IT DOES: Draws the ball of fire on its flight and moves it on.
# HOW: The model points the way the ball flies; eight models follow each other. A sprite lies over it. After 8 frames the ball ends and starts a
#      burst near its place.
# Entry: nothing; the running task holds the place and the step. Exit: both packet pointers move on.
.section .text.DrawKaenBall, "ax", @progbits
.globl DrawKaenBall
DrawKaenBall:
    addiu $sp, $sp, -0x98
    sw $ra, 0x94($sp)
    sw $s2, 0x90($sp)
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
    addu $s2, $v0, $v1
    jal BuildDirectionMatrix
     addiu $a0, $s2, 0xC
    lui $a0, %hi(kaen_ball_turn)
    addiu $a0, $a0, %lo(kaen_ball_turn)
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
    lh $v0, 0x4($s2)
    addu $a1, $s0, $zero
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x50
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v1, 0x2($s2)
    lui $a0, %hi(kaen_ball_model_request)
    addiu $a0, $a0, %lo(kaen_ball_model_request)
    bgez $v1, .L801B08F8
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x7
.L801B08F8:
    ori $a2, $zero, 0xC
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    lui $a3, %hi(kaen_packet_pointer)
    lw $a3, %lo(kaen_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $at, %hi(kaen_ball_models)
    addiu $at, $at, %lo(kaen_ball_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, 0x0($a0)
    addiu $a0, $s2, 0x4
    ori $a1, $zero, 0x1000
    lui $at, %hi(kaen_packet_pointer)
    sw $v0, %lo(kaen_packet_pointer)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(kaen_ball_glow_request)
    addiu $a0, $a0, %lo(kaen_ball_glow_request)
    ori $a2, $zero, 0xC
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
    bne $v1, $zero, .L801B0AD0
     nop
    lhu $v0, 0x4($s2)
    lhu $a0, 0xC($s2)
    lhu $v1, 0x6($s2)
    lhu $a1, 0xE($s2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s2)
    lhu $v1, 0x8($s2)
    lhu $a0, 0x10($s2)
    sh $v0, 0x4($s2)
    lhu $v0, 0x2($s2)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s2)
    ori $v1, $zero, 0x8
    bne $v0, $v1, .L801B0AD0
     nop
    lui $a0, %hi(DrawKaenFlame)
    addiu $a0, $a0, %lo(DrawKaenFlame)
    jal StartDrawTask
     lui $s1, 0x51EB
    sll $s0, $v0, 5
    lui $v0, %hi(drawTasks)
    addiu $v0, $v0, %lo(drawTasks)
    jal func_80042DA8
     addu $s0, $s0, $v0
    ori $s1, $s1, 0x851F
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x4($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042DA8
     sh $a0, 0x4($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x6($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042DA8
     sh $a0, 0x6($s0)
    mult $v0, $s1
    lhu $a1, 0x8($s2)
    sra $v1, $v0, 31
    sh $zero, 0x16($s0)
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
    addiu $a1, $a1, -0x190
    addiu $v0, $zero, -0x1
    sh $a1, 0x8($s0)
    sh $v0, 0x0($s2)
.L801B0AD0:
    lw $ra, 0x94($sp)
    lw $s2, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop
