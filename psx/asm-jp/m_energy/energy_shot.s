# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_energy 801B0584 DrawEnergyShotFragment
# WHAT IT DOES: Draws one glowing fragment thrown up by the energy shot and moves it on.
# HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made twice as large. It falls,
#      bounces off the ground and gets darker in its last 8 frames. It ends after 30 frames.
# Entry: nothing; the running task holds the place, the step, the turn in valueC and the picture in stepC. Exit: the packet pointer moves on.
.section .text.DrawEnergyShotFragment, "ax", @progbits
.globl DrawEnergyShotFragment
DrawEnergyShotFragment:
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
.L801B05B8:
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
    bne $v1, $zero, .L801B05B8
     sh $zero, 0x20($v0)
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x16
    bne $v0, $zero, .L801B0608
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0x1E
    subu $s2, $v0, $v1
.L801B0608:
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
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    ori $v0, $zero, 0x2000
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
    lhu $v0, 0x16($s1)
    ori $v1, $zero, 0x8
    lui $at, %hi(D_801D716C)
    sh $v0, %lo(D_801D716C)($at)
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B06A0
     ori $v0, $zero, 0x2E
    ori $v0, $zero, 0x2C
.L801B06A0:
    lui $at, %hi(D_801D716B)
    sb $v0, %lo(D_801D716B)($at)
    sll $v0, $s2, 4
    lui $v1, %hi(D_801D7168)
    addiu $v1, $v1, %lo(D_801D7168)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D716A)
    sb $v0, %lo(D_801D716A)($at)
    lui $at, %hi(D_801D7169)
    sb $v0, %lo(D_801D7169)($at)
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
    bne $v1, $zero, .L801B0784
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
    blez $a0, .L801B0748
     sh $v0, 0x8($s1)
    lh $v0, 0xE($s1)
    sh $zero, 0x6($s1)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
.L801B0748:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, 0x14
    sh $v0, 0xE($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x200
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0784
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0784:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_energy 801B07A0 DrawEnergyShotRing
# WHAT IT DOES: Draws the ring that spreads from the place that was hit.
# HOW: The ring grows from nothing and fades out in 15 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawEnergyShotRing, "ax", @progbits
.globl DrawEnergyShotRing
DrawEnergyShotRing:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(energy_shot_ring_turn)
    addiu $a0, $a0, %lo(energy_shot_ring_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     addu $s1, $v0, $v1
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s1)
    addiu $a1, $sp, 0x50
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    jal ScaleMatrix
     sw $v0, 0x50($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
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
    lui $v1, %hi(D_801D7182)
    addiu $v1, $v1, %lo(D_801D7182)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(energy_shot_packets)
    lw $a3, %lo(energy_shot_packets)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 8
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(energy_shot_packets)
    sw $v0, %lo(energy_shot_packets)($at)
    bne $v1, $zero, .L801B08D0
     ori $v1, $zero, 0xF
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B08D0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B08D0:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_energy 801B08E8 DrawEnergyShotDome
# WHAT IT DOES: Draws the dome of light that opens where the energy shot hits.
# HOW: Two domes turn against each other and grow; the outer one is drawn a second time with its own shade. For 22 frames 6 clouds of dust start
#      on a growing circle. The point the camera looks at shakes up and down. The light goes down from frame 15 on; the dome ends at 30.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; drawing tasks more; the camera's target is changed.
.section .text.DrawEnergyShotDome, "ax", @progbits
.globl DrawEnergyShotDome
DrawEnergyShotDome:
    addiu $sp, $sp, -0xA8
    sw $s7, 0x9C($sp)
    addiu $s7, $sp, 0x50
    addu $a0, $s7, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0xA4($sp)
    sw $fp, 0xA0($sp)
    sw $s6, 0x98($sp)
    sw $s5, 0x94($sp)
    sw $s4, 0x90($sp)
    sw $s3, 0x8C($sp)
    sw $s2, 0x88($sp)
    sw $s1, 0x84($sp)
    sw $s0, 0x80($sp)
    sll $v0, $v0, 5
    addu $fp, $v0, $v1
    lh $v0, 0x2($fp)
    addiu $a1, $sp, 0x10
    sh $zero, 0x54($sp)
    sh $zero, 0x50($sp)
    sll $v0, $v0, 6
    jal RotMatrix
     sh $v0, 0x52($sp)
    addiu $a0, $sp, 0x10
    addiu $s6, $sp, 0x70
    lh $v0, 0x2($fp)
    addu $a1, $s6, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v0, $v0, 0x1000
    sw $v0, 0x78($sp)
    sw $v0, 0x74($sp)
    jal ScaleMatrix
     sw $v0, 0x70($sp)
    lui $s5, %hi(battle_camera_matrix)
    addiu $s5, $s5, %lo(battle_camera_matrix)
    addu $a0, $s5, $zero
    lh $v0, 0x4($fp)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($fp)
    addiu $s1, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($fp)
    addu $a2, $s1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $s0, %hi(D_801D7190)
    addiu $s0, $s0, %lo(D_801D7190)
    addiu $s2, $s0, -0x4
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    ori $s4, $zero, 0x28
    lui $a3, %hi(energy_shot_packets)
    lw $a3, %lo(energy_shot_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(energy_shot_dome_light)
    lhu $v0, %lo(energy_shot_dome_light)($v0)
    lui $s3, %hi(energy_shot_dome_model)
    addiu $s3, $s3, %lo(energy_shot_dome_model)
    sw $s4, 0x0($s0)
    sw $s3, -0x4($s0)
    sll $v0, $v0, 3
    lui $at, %hi(D_801D7196)
    sh $v0, %lo(D_801D7196)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(energy_shot_dome_light)
    lh $v1, %lo(energy_shot_dome_light)($v1)
    ori $v0, $zero, 0xA8
    sw $v0, 0x0($s0)
    lui $v0, %hi(energy_shot_dome_shade_model)
    addiu $v0, $v0, %lo(energy_shot_dome_shade_model)
    sw $v0, -0x4($s0)
    ori $v0, $zero, 0x1000
    lui $at, %hi(energy_shot_packets)
    sw $a3, %lo(energy_shot_packets)($at)
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D7196)
    sh $v0, %lo(D_801D7196)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s7, $zero
    lh $v1, 0x2($fp)
    addiu $a1, $sp, 0x10
    lui $at, %hi(energy_shot_packets)
    sw $v0, %lo(energy_shot_packets)($at)
    sh $zero, 0x54($sp)
    sh $zero, 0x50($sp)
    subu $v1, $zero, $v1
    sll $v1, $v1, 6
    jal RotMatrix
     sh $v1, 0x52($sp)
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($fp)
    addu $a1, $s6, $zero
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x800
    sw $v0, 0x78($sp)
    sw $v0, 0x74($sp)
    jal ScaleMatrix
     sw $v0, 0x70($sp)
    lh $v0, 0x4($fp)
    addu $a0, $s5, $zero
    sw $v0, 0x24($sp)
    lh $v0, 0x6($fp)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($fp)
    addu $a2, $s1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $s2, $zero
    lui $a3, %hi(energy_shot_packets)
    lw $a3, %lo(energy_shot_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(energy_shot_dome_light)
    lhu $v0, %lo(energy_shot_dome_light)($v0)
    ori $a2, $zero, 0xC
    sw $s4, 0x0($s0)
    sw $s3, -0x4($s0)
    sll $v0, $v0, 3
    lui $at, %hi(D_801D7196)
    sh $v0, %lo(D_801D7196)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(energy_shot_packets)
    sw $v0, %lo(energy_shot_packets)($at)
    bne $v1, $zero, .L801B0CD0
     nop
    lh $v1, 0x2($fp)
    nop
    slti $v0, $v1, 0x16
    beq $v0, $zero, .L801B0C40
     sll $v0, $v1, 2
    addu $s3, $zero, $zero
    addu $v0, $v0, $v1
    sll $v0, $v0, 20
    sra $s2, $v0, 16
.L801B0B94:
    jal func_80042BE0
     nop
    bgez $v0, .L801B0BA8
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0BA8:
    lui $a0, %hi(DrawEnergyShotCloud)
    addiu $a0, $a0, %lo(DrawEnergyShotCloud)
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    jal StartDrawTask
     subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    sll $s1, $v0, 5
    lui $v0, %hi(drawTasks)
    addiu $v0, $v0, %lo(drawTasks)
    jal rcos
     addu $s1, $s1, $v0
    mult $v0, $s2
    addu $a0, $s0, $zero
    lhu $v1, 0x4($fp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x4($s1)
    mult $v0, $s2
    addiu $v1, $s3, 0x1
    addu $s3, $v1, $zero
    lhu $a0, 0x8($fp)
    addiu $v0, $zero, -0x96
    sh $v0, 0x6($s1)
    ori $v0, $zero, 0x2
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x6
    sh $v0, 0x16($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    bne $v1, $zero, .L801B0B94
     sh $a0, 0x8($s1)
.L801B0C40:
    lui $a1, %hi(D_801035E6)
    addiu $a1, $a1, %lo(D_801035E6)
    lhu $a0, 0x0($a1)
    lhu $v0, 0x2($fp)
    addiu $a0, $a0, -0x8
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    sh $a0, 0x0($a1)
    lh $v0, 0x2($fp)
    nop
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B0CAC
     ori $v1, $zero, 0x1E
    lui $v0, %hi(energy_shot_dome_light)
    lhu $v0, %lo(energy_shot_dome_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(energy_shot_dome_light)
    sh $v0, %lo(energy_shot_dome_light)($at)
.L801B0CAC:
    lhu $v0, 0x2($fp)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($fp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0CD0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($fp)
.L801B0CD0:
    lw $ra, 0xA4($sp)
    lw $fp, 0xA0($sp)
    lw $s7, 0x9C($sp)
    lw $s6, 0x98($sp)
    lw $s5, 0x94($sp)
    lw $s4, 0x90($sp)
    lw $s3, 0x8C($sp)
    lw $s2, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0xA8
    jr $ra
     nop

# @routine m_energy 801B0D04 DrawEnergyShotExplosion
# WHAT IT DOES: Draws one explosion near the target.
# HOW: An animated sprite that faces the camera, one picture for each frame. It ends with its last picture.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawEnergyShotExplosion, "ax", @progbits
.globl DrawEnergyShotExplosion
DrawEnergyShotExplosion:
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
    lui $v1, %hi(D_801D71A4)
    addiu $v1, $v1, %lo(D_801D71A4)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(energy_shot_packets)
    lw $a3, %lo(energy_shot_packets)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(energy_shot_packets)
    sw $v0, %lo(energy_shot_packets)($at)
    bne $v1, $zero, .L801B0DAC
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(energy_shot_explosion_picture_count)
    lw $v1, %lo(energy_shot_explosion_picture_count)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0DAC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0DAC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_energy 801B0DC0 DrawEnergyShotMuzzleLight
# WHAT IT DOES: Draws the light at the place the shot leaves from.
# HOW: It gets smaller from the start and darker from frame 6 on, and changes between two pictures. It ends after 10 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawEnergyShotMuzzleLight, "ax", @progbits
.globl DrawEnergyShotMuzzleLight
DrawEnergyShotMuzzleLight:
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
    lh $v0, 0x2($s0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B0E08
     ori $s1, $zero, 0x4
    ori $v0, $zero, 0xA
    subu $s1, $v0, $v1
.L801B0E08:
    addiu $a0, $s0, 0x4
    addu $a2, $zero, $zero
    lh $v1, 0x2($s0)
    ori $a1, $zero, 0x3000
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $a1, $a1, $v1
    sll $a1, $a1, 16
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    sll $v1, $s1, 5
    lui $t0, %hi(D_801D71B0)
    addiu $t0, $t0, %lo(D_801D71B0)
    addiu $a0, $t0, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(energy_shot_packets)
    lw $a3, %lo(energy_shot_packets)($a3)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D71AE)
    sb $v1, %lo(D_801D71AE)($at)
    lui $at, %hi(D_801D71AD)
    sb $v1, %lo(D_801D71AD)($at)
    lui $at, %hi(D_801D71AC)
    sb $v1, %lo(D_801D71AC)($at)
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
    lui $at, %hi(energy_shot_packets)
    sw $v0, %lo(energy_shot_packets)($at)
    bne $v1, $zero, .L801B0EE0
     ori $v1, $zero, 0xA
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0EE0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0EE0:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_energy 801B0EF8 DrawEnergyShotBeam
# WHAT IT DOES: Draws the beam between the attacker and the ball of energy.
# HOW: Two models one after the other, turned the way the shot flies. They get longer up to the target and thinner, and fade out from frame 7 on.
#      The beam ends after 10 frames.
# Entry: nothing; the running task holds the place and the full length in valueD. Exit: the packet pointer moves on.
.section .text.DrawEnergyShotBeam, "ax", @progbits
.globl DrawEnergyShotBeam
DrawEnergyShotBeam:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(energy_shot_beam_turn)
    addiu $a0, $a0, %lo(energy_shot_beam_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s2, $v0, $v1
    lui $a0, %hi(energy_shot_matrix)
    addiu $a0, $a0, %lo(energy_shot_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x2000
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    sw $v0, 0x58($sp)
    sw $v0, 0x50($sp)
    lh $v1, 0x18($s2)
    lh $v0, 0x2($s2)
    nop
    mult $v1, $v0
    mflo $v1
    lui $v0, 0x2AAA
    ori $v0, $v0, 0xAAAB
    mult $v1, $v0
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x50
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    jal ScaleMatrix
     sw $v0, 0x54($sp)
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
    lui $s0, %hi(D_801D71C2)
    addiu $s0, $s0, %lo(D_801D71C2)
    addiu $s1, $s0, -0xA
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $v0, %hi(energy_shot_beam_model_1)
    addiu $v0, $v0, %lo(energy_shot_beam_model_1)
    sw $v0, -0xA($s0)
    ori $v0, $zero, 0x1000
    lui $a3, %hi(energy_shot_packets)
    lw $a3, %lo(energy_shot_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(energy_shot_beam_light)
    lh $v1, %lo(energy_shot_beam_light)($v1)
    addiu $a1, $a1, 0x70
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($s0)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(energy_shot_beam_model_2)
    addiu $v0, $v0, %lo(energy_shot_beam_model_2)
    lui $at, %hi(energy_shot_packets)
    sw $a3, %lo(energy_shot_packets)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(energy_shot_packets)
    sw $v0, %lo(energy_shot_packets)($at)
    bne $v1, $zero, .L801B10D4
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B10B0
     ori $v1, $zero, 0xA
    lui $v0, %hi(energy_shot_beam_light)
    lhu $v0, %lo(energy_shot_beam_light)($v0)
    nop
    addiu $v0, $v0, -0x2
    lui $at, %hi(energy_shot_beam_light)
    sh $v0, %lo(energy_shot_beam_light)($at)
.L801B10B0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B10D4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B10D4:
    lw $ra, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_energy 801B10F0 DrawEnergyShotBall
# WHAT IT DOES: Draws the ball of energy on its flight.
# HOW: Its place is on the line to the target, one sixth further each frame. Three models lie in each other and a sprite over them. They lose
#      their light from frame 3 on; the ball ends after 10 frames.
# Entry: nothing; the running task holds the place it left from and the distance in valueD. Exit: the packet pointer moves on.
.section .text.DrawEnergyShotBall, "ax", @progbits
.globl DrawEnergyShotBall
DrawEnergyShotBall:
    addiu $sp, $sp, -0x70
    sw $s2, 0x60($sp)
    lui $s2, %hi(energy_shot_ball_place)
    addiu $s2, $s2, %lo(energy_shot_ball_place)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sh $zero, 0x0($s2)
    lui $at, %hi(D_801D720A)
    sh $zero, %lo(D_801D720A)($at)
    sll $v1, $v1, 5
    addu $s3, $v1, $v0
    lh $v1, 0x18($s3)
    lh $v0, 0x2($s3)
    nop
    mult $v1, $v0
    mflo $v1
    lui $v0, 0x2AAA
    ori $v0, $v0, 0xAAAB
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D720C)
    sh $v0, %lo(D_801D720C)($at)
    lh $v0, 0x4($s3)
    lui $s0, %hi(D_801D7228)
    addiu $s0, $s0, %lo(D_801D7228)
    sw $v0, 0x0($s0)
    lh $v0, 0x6($s3)
    addiu $s0, $s0, -0x14
    lui $at, %hi(D_801D722C)
    sw $v0, %lo(D_801D722C)($at)
    lh $v0, 0x8($s3)
    nop
    lui $at, %hi(D_801D7230)
    sw $v0, %lo(D_801D7230)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s2, $zero
    addu $a1, $s2, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x50
    lui $a0, %hi(energy_shot_ball_turn)
    addiu $a0, $a0, %lo(energy_shot_ball_turn)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $a1, %hi(energy_shot_ball_scale)
    addiu $a1, $a1, %lo(energy_shot_ball_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $a1, $sp, 0x10
    addiu $s0, $sp, 0x30
    lh $v0, 0x0($s2)
    lui $v1, %hi(D_801D720A)
    lh $v1, %lo(D_801D720A)($v1)
    lui $a3, %hi(D_801D720C)
    lh $a3, %lo(D_801D720C)($a3)
    addu $a2, $s0, $zero
    sw $v0, 0x24($sp)
    sw $v1, 0x28($sp)
    jal CompMatrix
     sw $a3, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(D_801D71EE)
    addiu $s0, $s0, %lo(D_801D71EE)
    addiu $s1, $s0, -0xA
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(energy_shot_packets)
    lw $a3, %lo(energy_shot_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(energy_shot_ball_model_1)
    addiu $v0, $v0, %lo(energy_shot_ball_model_1)
    sw $v0, -0xA($s0)
    lui $v0, %hi(energy_shot_ball_light)
    lhu $v0, %lo(energy_shot_ball_light)($v0)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 4
    jal DrawEffectModel
     sh $v0, 0x0($s0)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(energy_shot_ball_model_2)
    addiu $v0, $v0, %lo(energy_shot_ball_model_2)
    lui $at, %hi(energy_shot_packets)
    sw $a3, %lo(energy_shot_packets)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(energy_shot_ball_model_3)
    addiu $v0, $v0, %lo(energy_shot_ball_model_3)
    lui $at, %hi(energy_shot_packets)
    sw $a3, %lo(energy_shot_packets)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s2, $zero
    ori $a1, $zero, 0x3000
    lui $at, %hi(energy_shot_packets)
    sw $v0, %lo(energy_shot_packets)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a1, %hi(D_801D71F8)
    addiu $a1, $a1, %lo(D_801D71F8)
    addiu $a0, $a1, -0x4
    ori $a2, $zero, 0xC
    lui $v1, %hi(energy_shot_ball_light)
    lh $v1, %lo(energy_shot_ball_light)($v1)
    lui $a3, %hi(energy_shot_packets)
    lw $a3, %lo(energy_shot_packets)($a3)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_801D71FA)
    sb $v0, %lo(D_801D71FA)($at)
    lui $at, %hi(D_801D71F9)
    sb $v0, %lo(D_801D71F9)($at)
    sb $v0, 0x0($a1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s3)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D71FC)
    sh $v1, %lo(D_801D71FC)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(energy_shot_packets)
    sw $v0, %lo(energy_shot_packets)($at)
    bne $v1, $zero, .L801B13D4
     nop
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B13B0
     ori $v1, $zero, 0xA
    lui $v0, %hi(energy_shot_ball_light)
    lhu $v0, %lo(energy_shot_ball_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(energy_shot_ball_light)
    sh $v0, %lo(energy_shot_ball_light)($at)
.L801B13B0:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B13D4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B13D4:
    lw $ra, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_energy 801B13F4 RunEnergyShot
# WHAT IT DOES: Runs the energy shot on one target frame by frame.
# HOW: Frame 0 starts the light at the attacker, the beam and the ball. Explosions show at random places around the target in
#      frames 7 to 13, two a frame. Frame 10 opens the dome with a ring and throws up 20 fragments with a sound. Frame 35 tells
#      the battle of the hit. The task ends at 45 and the stage gets light again.
# Entry: nothing; the running task has the place the shot leaves from, and the target's middle where others have their step.
# Exit: nothing.
.section .text.RunEnergyShot, "ax", @progbits
.globl RunEnergyShot
RunEnergyShot:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x40
    sw $s3, 0x34($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1830
     addu $s2, $v0, $s3
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B15AC
     nop
    lui $a0, %hi(DrawEnergyShotMuzzleLight)
    addiu $a0, $a0, %lo(DrawEnergyShotMuzzleLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B15AC
     nop
    lui $a0, %hi(DrawEnergyShotBeam)
    addiu $a0, $a0, %lo(DrawEnergyShotBeam)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lhu $v1, 0xC($s2)
    lhu $v0, 0x4($s1)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x10($sp)
    lhu $v1, 0xE($s2)
    lhu $v0, 0x6($s1)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x12($sp)
    lhu $v1, 0x10($s2)
    lhu $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x14($sp)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $a0, 0x576
    ori $a0, $a0, 0x19F1
    addu $s0, $v0, $zero
    sll $v0, $s0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 9
    mult $v1, $a0
    lui $a0, %hi(DrawEnergyShotBall)
    addiu $a0, $a0, %lo(DrawEnergyShotBall)
    sra $v1, $v1, 31
    sh $zero, 0x1A($s1)
    mfhi $v0
    sra $v0, $v0, 6
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x18($s1)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    sh $s0, 0x18($s1)
    sh $zero, 0x1A($s1)
    sh $v0, 0x8($s1)
.L801B15AC:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x7
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B16C8
     nop
    addu $s0, $zero, $zero
    lui $s3, 0x1B4E
    ori $s3, $s3, 0x81B5
.L801B15D0:
    lui $a0, %hi(DrawEnergyShotExplosion)
    addiu $a0, $a0, %lo(DrawEnergyShotExplosion)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xC($s2)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042BE0
     sh $v1, 0x4($s1)
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xE($s2)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042BE0
     sh $v1, 0x6($s1)
    mult $v0, $s3
    addiu $a1, $s0, 0x1
    addu $s0, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0x10($s2)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    bne $a1, $zero, .L801B15D0
     sh $v1, 0x8($s1)
.L801B16C8:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B17EC
     ori $v0, $zero, 0x23
    lui $a0, %hi(DrawEnergyShotDome)
    addiu $a0, $a0, %lo(DrawEnergyShotDome)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    lhu $v1, 0xC($s2)
    addu $s1, $v0, $s0
    sh $zero, 0x6($s1)
    sh $v1, 0x4($s1)
    lhu $v0, 0x10($s2)
    lui $a0, %hi(DrawEnergyShotRing)
    addiu $a0, $a0, %lo(DrawEnergyShotRing)
    sh $zero, 0x16($s1)
    jal StartEffectTask
     sh $v0, 0x8($s1)
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lhu $v1, 0xC($s2)
    addiu $v0, $zero, -0x12C
    sh $v0, 0x6($s1)
    sh $v1, 0x4($s1)
    lhu $v0, 0x10($s2)
    addu $s0, $zero, $zero
    sh $v0, 0x8($s1)
.L801B1740:
    lui $a0, %hi(DrawEnergyShotFragment)
    addiu $a0, $a0, %lo(DrawEnergyShotFragment)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addiu $a0, $zero, -0xFA
    lhu $v0, 0xC($s2)
    ori $a1, $zero, 0x64
    sh $v0, 0x4($s1)
    lhu $v0, 0x10($s2)
    addiu $a2, $s1, 0xC
    sh $zero, 0x6($s1)
    jal RandomPointOnSphere
     sh $v0, 0x8($s1)
    jal func_80042BE0
     nop
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    addiu $a1, $s0, 0x1
    addu $s0, $a1, $zero
    sra $a0, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x14
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    bne $a1, $zero, .L801B1740
     sh $v0, 0x16($s1)
    ori $a0, $zero, 0x164
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x23
.L801B17EC:
    bne $v1, $v0, .L801B1800
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
.L801B1800:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x2D
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1830
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
.L801B1830:
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_energy 801B1850 StartEnergyShotOnTarget
# WHAT IT DOES: Starts the energy shot on one target.
# HOW: Keeps the place the shot leaves from and the target's middle, and makes the matrix that points from one to the other. The stage goes dark
#      and the attacker gives a sound.
# Entry: target, attacker. Exit: one task more.
.section .text.StartEnergyShotOnTarget, "ax", @progbits
.globl StartEnergyShotOnTarget
StartEnergyShotOnTarget:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(RunEnergyShot)
    addiu $a0, $a0, %lo(RunEnergyShot)
    sw $ra, 0x24($sp)
    jal StartEffectTask
     sw $s0, 0x18($sp)
    addu $a0, $s2, $zero
    sll $a1, $s2, 1
    addu $a1, $a1, $s2
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s2
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151D11)
    addiu $at, $at, %lo(D_80151D11)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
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
    lhu $v0, 0xC($s0)
    lhu $v1, 0x4($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0xE($s0)
    lhu $v1, 0x6($s0)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lhu $v0, 0x10($s0)
    lhu $v1, 0x8($s0)
    lui $a1, %hi(energy_shot_matrix)
    addiu $a1, $a1, %lo(energy_shot_matrix)
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x14($sp)
    ori $a0, $zero, 0xC00
    sh $s1, 0x1C($s0)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    ori $a0, $zero, 0xFA
    addu $a1, $s2, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_energy 801B1990 StartEnergyShot
# WHAT IT DOES: Starts the energy shot.
# HOW: Starts the task that changes the packet buffers, loads the textures and lets the shots at the targets follow each other, 4 frames apart.
# Entry: targets, attacker. Exit: the tasks run.
.section .text.StartEnergyShot, "ax", @progbits
.globl StartEnergyShot
StartEnergyShot:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(EnergyShotPacketBufferTask)
    addiu $a0, $a0, %lo(EnergyShotPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(energy_shot_textures)
    addiu $a0, $a0, %lo(energy_shot_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartEnergyShotOnTarget)
    addiu $a3, $a3, %lo(StartEnergyShotOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
