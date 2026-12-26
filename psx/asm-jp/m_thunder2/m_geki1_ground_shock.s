# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_thunder2 801B00B0 DrawGroundLightningHit
# WHAT IT DOES: Draws one explosion.
# HOW: One of four animated sprites that faces the camera, one picture for each frame.
# Entry: nothing; the running drawing task holds the place and, in stepC, which sprite. Exit: the packet pointer moves on.
.section .text.DrawGroundLightningHit, "ax", @progbits
.globl DrawGroundLightningHit
DrawGroundLightningHit:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $a0, %hi(ground_lightning_explosion_request)
    addiu $a0, $a0, %lo(ground_lightning_explosion_request)
    lh $v0, 0x16($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(ground_lightning_explosion_animations)
    addiu $at, $at, %lo(ground_lightning_explosion_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $a2, $zero, 0xC
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($s0)
    nop
    lui $at, %hi(D_801D217C)
    sh $v0, %lo(D_801D217C)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(ground_lightning_explosion_animations)
    addiu $s1, $s1, %lo(ground_lightning_explosion_animations)
    bne $v0, $zero, .L801B018C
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
    bne $v0, $v1, .L801B018C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B018C:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_thunder2 801B02B8 DrawGroundLightningFragment
# WHAT IT DOES: Draws one glowing piece that is thrown up and moves it on.
# HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made larger. The first four pictures are
#      smaller. It falls, bounces off the ground and gets darker in its last 8 frames. It ends after 15 frames.
# Entry: nothing; the running task holds the place, the way, the turn in valueC and the picture in stepC. Exit: the packet pointer moves on.
.section .text.DrawGroundLightningFragment, "ax", @progbits
.globl DrawGroundLightningFragment
DrawGroundLightningFragment:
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
.L801B02EC:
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
    bne $v1, $zero, .L801B02EC
     sh $zero, 0x20($v0)
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B033C
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0xF
    subu $s2, $v0, $v1
.L801B033C:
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
    beq $v0, $zero, .L801B0390
     addiu $s0, $sp, 0x30
    ori $v1, $zero, 0x1400
.L801B0390:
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
    lui $at, %hi(D_801D21A4)
    sh $v0, %lo(D_801D21A4)($at)
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B03E8
     ori $v0, $zero, 0x2E
    ori $v0, $zero, 0x2C
.L801B03E8:
    lui $at, %hi(D_801D21A3)
    sb $v0, %lo(D_801D21A3)($at)
    sll $v0, $s2, 4
    lui $v1, %hi(D_801D21A0)
    addiu $v1, $v1, %lo(D_801D21A0)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D21A2)
    sb $v0, %lo(D_801D21A2)($at)
    lui $at, %hi(D_801D21A1)
    sb $v0, %lo(D_801D21A1)($at)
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
    bne $v1, $zero, .L801B04CC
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
    blez $a0, .L801B0490
     sh $v0, 0x8($s1)
    lh $v0, 0xE($s1)
    sh $zero, 0x6($s1)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
.L801B0490:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, 0x14
    sh $v0, 0xE($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x200
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0xF
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B04CC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B04CC:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop
