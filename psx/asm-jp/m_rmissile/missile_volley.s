# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_rmissile 801B0640 DrawMissileVolleyFragment
# WHAT IT DOES: Draws one glowing fragment thrown up by the missiles and moves it on.
# HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made twice as large. It falls,
#      bounces off the ground and gets darker in its last 8 frames. It ends after 30 frames.
# Entry: nothing; the running task holds the place, the step, the turn in stepC and the picture in valueD. Exit: the packet pointer moves on.
.section .text.DrawMissileVolleyFragment, "ax", @progbits
.globl DrawMissileVolleyFragment
DrawMissileVolleyFragment:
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
.L801B0674:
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
    bne $v1, $zero, .L801B0674
     sh $zero, 0x20($v0)
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x16
    bne $v0, $zero, .L801B06C4
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0x1E
    subu $s2, $v0, $v1
.L801B06C4:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    lhu $v0, 0x16($s1)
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
    lhu $v0, 0x18($s1)
    ori $v1, $zero, 0x8
    lui $at, %hi(D_801D47E4)
    sh $v0, %lo(D_801D47E4)($at)
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B075C
     ori $v0, $zero, 0x2E
    ori $v0, $zero, 0x2C
.L801B075C:
    lui $at, %hi(D_801D47E3)
    sb $v0, %lo(D_801D47E3)($at)
    sll $v0, $s2, 4
    lui $v1, %hi(D_801D47E0)
    addiu $v1, $v1, %lo(D_801D47E0)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D47E2)
    sb $v0, %lo(D_801D47E2)($at)
    lui $at, %hi(D_801D47E1)
    sb $v0, %lo(D_801D47E1)($at)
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
    bne $v1, $zero, .L801B0840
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
    blez $a0, .L801B0804
     sh $v0, 0x8($s1)
    lh $v0, 0xE($s1)
    sh $zero, 0x6($s1)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
.L801B0804:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x16($s1)
    addiu $v0, $v0, 0x14
    sh $v0, 0xE($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x200
    sh $v1, 0x16($s1)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0840
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0840:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_rmissile 801B085C DrawMissileVolleyRing
# WHAT IT DOES: Draws the ring that spreads from the place that was hit.
# HOW: The ring grows from nothing and fades out in 15 frames. The far colour is the one that was set last.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawMissileVolleyRing, "ax", @progbits
.globl DrawMissileVolleyRing
DrawMissileVolleyRing:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(missile_volley_ring_turn)
    addiu $a0, $a0, %lo(missile_volley_ring_turn)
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
    lui $v1, %hi(D_801D47FA)
    addiu $v1, $v1, %lo(D_801D47FA)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(missile_volley_packets)
    lw $a3, %lo(missile_volley_packets)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 8
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(missile_volley_packets)
    sw $v0, %lo(missile_volley_packets)($at)
    bne $v1, $zero, .L801B097C
     ori $v1, $zero, 0xF
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B097C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B097C:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_rmissile 801B0994 DrawMissileVolleyExplosion
# WHAT IT DOES: Draws the dome of light that opens where the missiles hit.
# HOW: Two domes turn against each other and grow; the outer one is drawn a second time with its own shade. For 22 frames 6 clouds of dust start
#      on a growing circle. The point the camera looks at shakes up and down. The light goes down from frame 15 on; the dome ends at 30.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; drawing tasks more; the camera's target is changed.
.section .text.DrawMissileVolleyExplosion, "ax", @progbits
.globl DrawMissileVolleyExplosion
DrawMissileVolleyExplosion:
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
    lui $s0, %hi(D_801D4808)
    addiu $s0, $s0, %lo(D_801D4808)
    addiu $s2, $s0, -0x4
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    ori $s4, $zero, 0x28
    lui $a3, %hi(missile_volley_packets)
    lw $a3, %lo(missile_volley_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(missile_volley_dome_light)
    lhu $v0, %lo(missile_volley_dome_light)($v0)
    lui $s3, %hi(missile_volley_dome_model)
    addiu $s3, $s3, %lo(missile_volley_dome_model)
    sw $s4, 0x0($s0)
    sw $s3, -0x4($s0)
    sll $v0, $v0, 3
    lui $at, %hi(D_801D480E)
    sh $v0, %lo(D_801D480E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(missile_volley_dome_light)
    lh $v1, %lo(missile_volley_dome_light)($v1)
    ori $v0, $zero, 0xA8
    sw $v0, 0x0($s0)
    lui $v0, %hi(missile_volley_dome_shade_model)
    addiu $v0, $v0, %lo(missile_volley_dome_shade_model)
    sw $v0, -0x4($s0)
    ori $v0, $zero, 0x1000
    lui $at, %hi(missile_volley_packets)
    sw $a3, %lo(missile_volley_packets)($at)
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D480E)
    sh $v0, %lo(D_801D480E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s7, $zero
    lh $v1, 0x2($fp)
    addiu $a1, $sp, 0x10
    lui $at, %hi(missile_volley_packets)
    sw $v0, %lo(missile_volley_packets)($at)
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
    lui $a3, %hi(missile_volley_packets)
    lw $a3, %lo(missile_volley_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(missile_volley_dome_light)
    lhu $v0, %lo(missile_volley_dome_light)($v0)
    ori $a2, $zero, 0xC
    sw $s4, 0x0($s0)
    sw $s3, -0x4($s0)
    sll $v0, $v0, 3
    lui $at, %hi(D_801D480E)
    sh $v0, %lo(D_801D480E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(missile_volley_packets)
    sw $v0, %lo(missile_volley_packets)($at)
    bne $v1, $zero, .L801B0D6C
     nop
    lh $v1, 0x2($fp)
    nop
    slti $v0, $v1, 0x16
    beq $v0, $zero, .L801B0CDC
     sll $v0, $v1, 2
    addu $s3, $zero, $zero
    addu $v0, $v0, $v1
    sll $v0, $v0, 20
    sra $s2, $v0, 16
.L801B0C30:
    jal func_80042BE0
     nop
    bgez $v0, .L801B0C44
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0C44:
    lui $a0, %hi(DrawMissileVolleySmoke)
    addiu $a0, $a0, %lo(DrawMissileVolleySmoke)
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
    sh $v0, 0x18($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    bne $v1, $zero, .L801B0C30
     sh $a0, 0x8($s1)
.L801B0CDC:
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
    bne $v0, $zero, .L801B0D48
     ori $v1, $zero, 0x1E
    lui $v0, %hi(missile_volley_dome_light)
    lhu $v0, %lo(missile_volley_dome_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(missile_volley_dome_light)
    sh $v0, %lo(missile_volley_dome_light)($at)
.L801B0D48:
    lhu $v0, 0x2($fp)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($fp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0D6C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($fp)
.L801B0D6C:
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

# @routine m_rmissile 801B0DA0 DrawVolleyMissile
# WHAT IT DOES: Draws one missile with its fire and sparks and moves it on.
# HOW: The missile is a model turned the way it flies. The fire is a sprite 100 behind it. From frame 6 on 12 pictures lie in a row behind that; the
#      row is twice as long in every second frame. 10 dots of light show at random around the fire. In its first 6 frames the missile rises and
#      goes on by a quarter of its step, then by the whole step. It ends after 20 frames.
# Entry: nothing; the running task holds the place, the step, the angle in valueC and how fast it falls in stepD. Exit: the packet pointer moves on.
.section .text.DrawVolleyMissile, "ax", @progbits
.globl DrawVolleyMissile
DrawVolleyMissile:
    addiu $sp, $sp, -0x90
    sw $s1, 0x7C($sp)
    addiu $s1, $sp, 0x50
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    addiu $v0, $zero, -0x400
    sh $v0, 0x50($sp)
    sh $v0, 0x52($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s0, 0x78($sp)
    sh $zero, 0x54($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s2, $v1, $v0
    lh $a0, 0x14($s2)
    jal RotMatrixY
     addiu $a1, $sp, 0x10
    lui $a1, %hi(volley_missile_scale)
    addiu $a1, $a1, %lo(volley_missile_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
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
    lui $a0, %hi(volley_missile_request)
    addiu $a0, $a0, %lo(volley_missile_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(missile_volley_packets)
    lw $a3, %lo(missile_volley_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    lhu $v1, 0x14($s2)
    addiu $a1, $sp, 0x10
    lui $at, %hi(missile_volley_packets)
    sw $v0, %lo(missile_volley_packets)($at)
    addiu $v0, $zero, -0x64
    sh $zero, 0x54($sp)
    sh $zero, 0x50($sp)
    sh $zero, 0x5A($sp)
    sh $zero, 0x58($sp)
    sh $v0, 0x5C($sp)
    jal RotMatrixYXZ
     sh $v1, 0x52($sp)
    lh $v0, 0x4($s2)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s2)
    nop
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s2)
    addiu $a0, $sp, 0x10
    jal SetRotMatrix
     sw $v0, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x58
    addu $a0, $s0, $zero
    addu $a1, $s0, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x70
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x2000
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lh $v0, 0x2($s2)
    lui $v1, %hi(missile_volley_fire_frames)
    lw $v1, %lo(missile_volley_fire_frames)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0F18
     nop
    break 7
.L801B0F18:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0F30
     lui $at, 0x8000
    bne $v0, $at, .L801B0F30
     nop
    break 6
.L801B0F30:
    mfhi $v1
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(missile_volley_packets)
    lw $a3, %lo(missile_volley_packets)($a3)
    lui $v0, %hi(D_801D483C)
    addiu $v0, $v0, %lo(D_801D483C)
    addiu $a0, $v0, -0x8
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($v0)
    lh $v1, 0x2($s2)
    lui $at, %hi(missile_volley_packets)
    sw $v0, %lo(missile_volley_packets)($at)
    slti $v1, $v1, 0x6
    bne $v1, $zero, .L801B10C4
     nop
    lhu $v0, 0x58($sp)
    lhu $v1, 0x5A($sp)
    lhu $a0, 0x5C($sp)
    sh $v0, 0x60($sp)
    sh $v1, 0x62($sp)
    sh $a0, 0x64($sp)
    lh $a0, 0x14($s2)
    jal rsin
     addu $s1, $zero, $zero
    lhu $v1, 0x2($s2)
    subu $v0, $zero, $v0
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    srl $v1, $v1, 31
    addu $v1, $a0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $a0, $a0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    addiu $v1, $v1, 0x50
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x68($sp)
    lh $a0, 0x14($s2)
    jal rcos
     nop
    lhu $v1, 0x2($s2)
    subu $v0, $zero, $v0
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    srl $v1, $v1, 31
    addu $v1, $a0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $a0, $a0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    addiu $v1, $v1, 0x50
    mult $v0, $v1
    lui $s0, %hi(D_801D4848)
    addiu $s0, $s0, %lo(D_801D4848)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x6C($sp)
.L801B1048:
    addiu $a0, $sp, 0x60
    ori $a1, $zero, 0x2000
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    sll $v0, $s1, 16
    lui $a3, %hi(missile_volley_packets)
    lw $a3, %lo(missile_volley_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sra $v0, $v0, 17
    sh $v0, 0x0($s0)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    addiu $v1, $s1, 0x1
    addu $s1, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0xC
    lui $at, %hi(missile_volley_packets)
    sw $v0, %lo(missile_volley_packets)($at)
    lhu $v0, 0x60($sp)
    lhu $a1, 0x68($sp)
    lhu $a0, 0x64($sp)
    lhu $a2, 0x6C($sp)
    addu $v0, $v0, $a1
    addu $a0, $a0, $a2
    sh $v0, 0x60($sp)
    bne $v1, $zero, .L801B1048
     sh $a0, 0x64($sp)
.L801B10C4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B132C
     nop
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $s1, $zero, $zero
    lui $s3, 0x51EB
    ori $s3, $s3, 0x851F
.L801B10FC:
    jal func_80042BE0
     nop
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0x58($sp)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042BE0
     sh $a0, 0x60($sp)
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0x5A($sp)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042BE0
     sh $a0, 0x62($sp)
    mult $v0, $s3
    lui $s0, %hi(missile_volley_packets)
    lw $s0, %lo(missile_volley_packets)($s0)
    sra $v1, $v0, 31
    addu $a0, $s0, $zero
    mfhi $a1
    sra $a1, $a1, 7
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 4
    lhu $a1, 0x5C($sp)
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0xC8
    jal SetTile1
     sh $a1, 0x64($sp)
    addiu $a0, $sp, 0x60
    addiu $a1, $s0, 0x8
    addiu $a2, $sp, 0x74
    addiu $a3, $sp, 0x70
    ori $v0, $zero, 0x6A
    jal RotTransPers
     sb $v0, 0x7($s0)
    addu $a0, $v0, $zero
    blez $a0, .L801B1240
     addiu $v0, $s1, 0x1
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x80
    sb $v0, 0x4($s0)
    ori $v0, $zero, 0x40
    sb $v0, 0x5($s0)
    ori $v0, $zero, 0x20
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    sb $v0, 0x6($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0xC
    lui $at, %hi(missile_volley_packets)
    sw $v0, %lo(missile_volley_packets)($at)
    addiu $v0, $s1, 0x1
.L801B1240:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B10FC
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x6
    beq $v0, $zero, .L801B12D4
     nop
    lhu $a0, 0xC($s2)
    lhu $v0, 0x4($s2)
    lhu $v1, 0xE($s2)
    sll $a0, $a0, 16
    sra $a0, $a0, 18
    addu $v0, $v0, $a0
    sll $v1, $v1, 16
    sra $v1, $v1, 18
    sh $v0, 0x4($s2)
    lhu $v0, 0x1A($s2)
    lhu $a0, 0x10($s2)
    addu $v1, $v1, $v0
    sll $a0, $a0, 16
    lhu $v0, 0x6($s2)
    sra $a0, $a0, 18
    addu $v0, $v0, $v1
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s2)
    lh $v1, 0x2($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s2)
    lhu $v0, 0x1A($s2)
    slti $v1, $v1, 0x6
    addiu $v0, $v0, -0x5
    bne $v1, $zero, .L801B1308
     sh $v0, 0x1A($s2)
.L801B12D4:
    lhu $v0, 0x4($s2)
    lhu $a0, 0xC($s2)
    lhu $v1, 0x6($s2)
    lhu $a1, 0x10($s2)
    addu $v0, $v0, $a0
    lhu $a0, 0xE($s2)
    addiu $v1, $v1, -0xA
    sh $v0, 0x4($s2)
    lhu $v0, 0x8($s2)
    addu $v1, $v1, $a0
    addu $v0, $v0, $a1
    sh $v1, 0x6($s2)
    sh $v0, 0x8($s2)
.L801B1308:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B132C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B132C:
    lw $ra, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_rmissile 801B134C RunMissileVolley
# WHAT IT DOES: Runs the volley on one target frame by frame.
# HOW: Frames 0 and 5 start a missile, the second one 150 higher, each with a sound at the attacker. Frame 20 opens the dome with a ring and throws
#      up 20 fragments with a sound at the target. Frame 50 tells the battle of the hit. The task ends at 60.
# Entry: nothing; the running task has the place the missiles leave from, and the target's middle where others have their step.
# Exit: nothing.
.section .text.RunMissileVolley, "ax", @progbits
.globl RunMissileVolley
RunMissileVolley:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x58
    sw $s0, 0x48($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1638
     addu $s2, $v0, $s0
    lhu $v0, 0x2($s2)
    nop
    sll $a1, $v0, 16
    sra $a0, $a1, 16
    slti $v0, $a0, 0x6
    beq $v0, $zero, .L801B14DC
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $a0, $v0
    sra $v0, $a1, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $v0, $a0, $v0
    sll $v0, $v0, 16
    bne $v0, $zero, .L801B14DC
     nop
    lui $a0, %hi(DrawVolleyMissile)
    addiu $a0, $a0, %lo(DrawVolleyMissile)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lh $v1, 0x2($s2)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    lhu $v1, 0x6($s2)
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sh $v1, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $a0, 0x8888
    sh $v0, 0x14($s1)
    lh $v1, 0xC($s2)
    lh $v0, 0x4($s2)
    ori $a0, $a0, 0x8889
    subu $v1, $v1, $v0
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    lh $v1, 0xE($s2)
    lh $v0, 0x6($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    ori $a2, $zero, 0x40
    ori $v0, $zero, 0x32
    sh $v0, 0x1A($s1)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0x10($s1)
    lh $a1, 0x1E($s2)
    jal PlayBattleSoundAtActor
     ori $a0, $zero, 0x82
.L801B14DC:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x32
    bne $v1, $v0, .L801B1500
     ori $v0, $zero, 0x14
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x14
.L801B1500:
    bne $v1, $v0, .L801B1614
     nop
    lui $a0, %hi(DrawMissileVolleyExplosion)
    addiu $a0, $a0, %lo(DrawMissileVolleyExplosion)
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
    lui $a0, %hi(DrawMissileVolleyRing)
    addiu $a0, $a0, %lo(DrawMissileVolleyRing)
    sh $zero, 0x18($s1)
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
.L801B1570:
    lui $a0, %hi(DrawMissileVolleyFragment)
    addiu $a0, $a0, %lo(DrawMissileVolleyFragment)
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
    bne $a1, $zero, .L801B1570
     sh $v0, 0x18($s1)
    ori $a0, $zero, 0x176
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B1614:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x3C
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1638
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1638:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_rmissile 801B1654 StartMissileVolleyOnTarget
# WHAT IT DOES: Starts the volley at one target.
# HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number, and the
#      attacker's.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartMissileVolleyOnTarget, "ax", @progbits
.globl StartMissileVolleyOnTarget
StartMissileVolleyOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(RunMissileVolley)
    addiu $a0, $a0, %lo(RunMissileVolley)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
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
    lui $at, %hi(D_80151D14)
    addiu $at, $at, %lo(D_80151D14)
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
    sh $s1, 0x1C($s0)
    sh $s2, 0x1E($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
