# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_jammer2 801B01AC DrawJammer2Burst
# WHAT IT DOES: Draws the light that opens at a target.
# HOW: A model that always faces the picture: its place is taken through the camera's matrix first, its turn is not. It gets larger with each frame
#      while it fades to black. The task ends after 15 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawJammer2Burst, "ax", @progbits
.globl DrawJammer2Burst
DrawJammer2Burst:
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
.L801B01DC:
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
    bne $v1, $zero, .L801B01DC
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
    lui $a0, %hi(jammer2_burst_turn)
    addiu $a0, $a0, %lo(jammer2_burst_turn)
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
    lui $v1, %hi(D_801D50BA)
    addiu $v1, $v1, %lo(D_801D50BA)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(jammer2_next_packet)
    lw $a3, %lo(jammer2_next_packet)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 8
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(jammer2_next_packet)
    sw $v0, %lo(jammer2_next_packet)($at)
    bne $v1, $zero, .L801B030C
     ori $v1, $zero, 0xF
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B030C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B030C:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_jammer2 801B04FC DrawJammer2Picture
# WHAT IT DOES: Draws one piece that flies to the targets and moves it on.
# HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight. It gets darker in its last 8 frames and
#      ends after 20.
# Entry: nothing; the running task holds the place, the step and which of seven animations it is. Exit: the packet pointer moves on.
.section .text.DrawJammer2Picture, "ax", @progbits
.globl DrawJammer2Picture
DrawJammer2Picture:
    addiu $sp, $sp, -0x78
    addu $a1, $zero, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x2($s1)
    addiu $a2, $sp, 0x10
    sll $v0, $v0, 8
    sh $v0, 0x54($sp)
.L801B0540:
    sll $v0, $a1, 16
    addiu $a0, $a1, 0x1
    addu $a1, $a0, $zero
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addu $v1, $a2, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x3
    sh $zero, 0x4($v1)
    sh $zero, 0x2($v1)
    bne $a0, $zero, .L801B0540
     sh $zero, 0x0($v1)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x24
    jal RotTrans
     addiu $a2, $sp, 0x58
    addiu $a0, $sp, 0x50
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x1400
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
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B0600
     ori $v0, $zero, 0x14
    j .L801B0604
     subu $v0, $v0, $v1
.L801B0600:
    ori $v0, $zero, 0x8
.L801B0604:
    sll $v1, $v0, 4
    lui $a0, %hi(jammer2_picture_request)
    addiu $a0, $a0, %lo(jammer2_picture_request)
    ori $a2, $zero, 0xC
    lh $v0, 0x14($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(jammer2_next_packet)
    lw $a3, %lo(jammer2_next_packet)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(jammer2_picture_animations)
    addiu $at, $at, %lo(jammer2_picture_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D50F2)
    sb $v1, %lo(D_801D50F2)($at)
    lui $at, %hi(D_801D50F1)
    sb $v1, %lo(D_801D50F1)($at)
    lui $at, %hi(D_801D50F0)
    sb $v1, %lo(D_801D50F0)($at)
    jal DrawEffectSpriteFrame
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(jammer2_next_packet)
    sw $v0, %lo(jammer2_next_packet)($at)
    bne $v1, $zero, .L801B06CC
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
    ori $v1, $zero, 0x14
    bne $v0, $v1, .L801B06CC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B06CC:
    lw $ra, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop
