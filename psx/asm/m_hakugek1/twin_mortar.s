# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hakugek1 801B04C8 DrawTwinMortarMuzzle
# WHAT IT DOES: Draws the fire at a muzzle.
# HOW: The sprite is turned along the line of fire, tilted by an eighth of a turn and played frame by frame. Ends after its last frame.
# Entry: nothing; in the running task step is the turn. Exit: the packet pointer moves on.
.section .text.DrawTwinMortarMuzzle, "ax", @progbits
.globl DrawTwinMortarMuzzle
DrawTwinMortarMuzzle:
    addiu $sp, $sp, -0x68
    addu $a1, $zero, $zero
    addiu $a2, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B04F8:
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
    bne $a0, $zero, .L801B04F8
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
     addiu $a2, $sp, 0x50
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x3000
    sh $v0, 0x20($sp)
    sh $v0, 0x18($sp)
    jal MulMatrix
     sh $v0, 0x10($sp)
    addiu $a0, $s1, 0xC
    addiu $s0, $sp, 0x30
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addiu $a0, $sp, 0x10
    jal MulMatrix
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $v1, %hi(D_801D2A38)
    addiu $v1, $v1, %lo(D_801D2A38)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(twin_mortar_packet_pointer)
    lw $a3, %lo(twin_mortar_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(twin_mortar_packet_pointer)
    sw $v0, %lo(twin_mortar_packet_pointer)($at)
    bne $v1, $zero, .L801B0614
     nop
    lhu $v0, 0x2($s1)
    lui $v1, %hi(twin_mortar_muzzle_frames)
    lw $v1, %lo(twin_mortar_muzzle_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0614
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0614:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_hakugek1 801B062C DrawTwinMortarFragment
# WHAT IT DOES: Moves and draws one fragment of a shell.
# HOW: It faces the camera, spins by 512 a frame and falls, faster by 20 a frame. stepC picks one of nine pictures, three of each of three
#      sprites; the first two sprites are the same one. Fades from frame 13 on and ends at 20.
# Entry: nothing; the running task holds place and step. Exit: the battle's packet pointer moves on.
.section .text.DrawTwinMortarFragment, "ax", @progbits
.globl DrawTwinMortarFragment
DrawTwinMortarFragment:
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
.L801B0660:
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
    bne $v1, $zero, .L801B0660
     sh $zero, 0x20($v0)
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B06B0
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0x14
    subu $s2, $v0, $v1
.L801B06B0:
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
    lui $a1, 0x5555
    lhu $v0, 0x16($s1)
    ori $a1, $a1, 0x5556
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    mult $a0, $a1
    lui $t1, %hi(D_801D2A44)
    addiu $t1, $t1, %lo(D_801D2A44)
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sh $a0, 0x0($t1)
    lhu $v1, 0x16($s1)
    nop
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a1
    sll $t0, $s2, 4
    ori $a2, $zero, 0xC
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a0, $t1, -0x8
    sra $v1, $v1, 31
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    mfhi $v0
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    lui $at, %hi(twin_mortar_fragment_animations)
    addiu $at, $at, %lo(twin_mortar_fragment_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D2A42)
    sb $t0, %lo(D_801D2A42)($at)
    lui $at, %hi(D_801D2A41)
    sb $t0, %lo(D_801D2A41)($at)
    lui $at, %hi(D_801D2A40)
    sb $t0, %lo(D_801D2A40)($at)
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($t1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B085C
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
    lhu $v1, 0xE($s1)
    lhu $a0, 0x10($s1)
    addiu $v1, $v1, 0x14
    sh $v1, 0xE($s1)
    lhu $v1, 0x14($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x200
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0x14
    bne $v0, $v1, .L801B085C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B085C:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_hakugek1 801B0878 DrawTwinMortarRing
# WHAT IT DOES: Draws one ring of the burst.
# HOW: Gets wider by 512 a frame, turns, rises, the highest one the fastest, and fades. Ends at 20.
# Entry: nothing; in the running task valueD is the width, valueC the angle. Exit: the packet pointer moves on.
.section .text.DrawTwinMortarRing, "ax", @progbits
.globl DrawTwinMortarRing
DrawTwinMortarRing:
    addiu $sp, $sp, -0x78
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x68($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x70($sp)
    sw $s1, 0x6C($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x14($s1)
    addu $a1, $s0, $zero
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x1000
    sw $v0, 0x5C($sp)
    lh $v0, 0x18($s1)
    addiu $a1, $sp, 0x58
    sw $v0, 0x60($sp)
    jal ScaleMatrix
     sw $v0, 0x58($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x38
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x34($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801D2A5E)
    addiu $t0, $t0, %lo(D_801D2A5E)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x2($s1)
    lui $a3, %hi(twin_mortar_packet_pointer)
    lw $a3, %lo(twin_mortar_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(twin_mortar_packet_pointer)
    sw $v0, %lo(twin_mortar_packet_pointer)($at)
    bne $v1, $zero, .L801B09D8
     nop
    lhu $v0, 0x18($s1)
    lhu $v1, 0x14($s1)
    lhu $a0, 0xE($s1)
    addiu $v1, $v1, 0x80
    sh $v1, 0x14($s1)
    lhu $v1, 0x6($s1)
    addiu $v0, $v0, 0x200
    sh $v0, 0x18($s1)
    lhu $v0, 0x2($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x6($s1)
    ori $v1, $zero, 0x14
    bne $v0, $v1, .L801B09D8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B09D8:
    lw $ra, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_hakugek1 801B09F0 DrawTwinMortarBlast
# WHAT IT DOES: Draws the blast of a shell on the ground.
# HOW: Four models that grow and turn: a cloud, a ring that grows faster, a cover over the cloud and the flash of the impact. Cloud and ring get
#      darker by 6 a frame, the other two go to the far colour. Ends at 20.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawTwinMortarBlast, "ax", @progbits
.globl DrawTwinMortarBlast
DrawTwinMortarBlast:
    addiu $sp, $sp, -0x90
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s2, 0x70($sp)
    addiu $s2, $sp, 0x18
    sw $ra, 0x8C($sp)
    sw $fp, 0x88($sp)
    sw $s7, 0x84($sp)
    sw $s6, 0x80($sp)
    sw $s5, 0x7C($sp)
    sw $s4, 0x78($sp)
    sw $s3, 0x74($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $fp, $v1, $v0
    lh $v0, 0x2($fp)
    addu $a1, $s2, $zero
    sll $v0, $v0, 6
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    addu $a0, $s2, $zero
    addiu $s6, $sp, 0x58
    lh $v1, 0x2($fp)
    addu $a1, $s6, $zero
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x600
    sw $v0, 0x60($sp)
    sw $v0, 0x5C($sp)
    jal ScaleMatrix
     sw $v0, 0x58($sp)
    lui $s5, %hi(battle_camera_matrix)
    addiu $s5, $s5, %lo(battle_camera_matrix)
    addu $a0, $s5, $zero
    addu $a1, $s2, $zero
    lh $v0, 0x4($fp)
    addiu $s0, $sp, 0x38
    sw $zero, 0x30($sp)
    sw $v0, 0x2C($sp)
    lh $v0, 0x8($fp)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x34($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $s1, %hi(D_801D2A68)
    addiu $s1, $s1, %lo(D_801D2A68)
    addiu $s4, $s1, -0x4
    addu $a0, $s4, $zero
    ori $a2, $zero, 0xC
    ori $s7, $zero, 0x28
    lui $v0, %hi(twin_mortar_cloud_model)
    addiu $v0, $v0, %lo(twin_mortar_cloud_model)
    lui $a3, %hi(twin_mortar_packet_pointer)
    lw $a3, %lo(twin_mortar_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $s3, $zero, 0x80
    sw $s7, 0x0($s1)
    sw $v0, -0x4($s1)
    lh $v1, 0x2($fp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $v0, $s3, $v0
    lui $at, %hi(D_801D2A6E)
    sh $v0, %lo(D_801D2A6E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $sp, 0x10
    lui $at, %hi(twin_mortar_packet_pointer)
    sw $v0, %lo(twin_mortar_packet_pointer)($at)
    jal RotMatrixYXZ
     addu $a1, $s2, $zero
    addu $a0, $s2, $zero
    lh $v1, 0x2($fp)
    addu $a1, $s6, $zero
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addiu $v0, $v0, 0x800
    sw $v0, 0x60($sp)
    sw $v0, 0x5C($sp)
    jal ScaleMatrix
     sw $v0, 0x58($sp)
    addu $a0, $s5, $zero
    lh $v0, 0x4($fp)
    addu $a1, $s2, $zero
    sw $zero, 0x30($sp)
    sw $v0, 0x2C($sp)
    lh $v0, 0x8($fp)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x34($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s4, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(twin_mortar_packet_pointer)
    lw $a3, %lo(twin_mortar_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(twin_mortar_ring_model)
    addiu $v0, $v0, %lo(twin_mortar_ring_model)
    sw $s7, 0x0($s1)
    sw $v0, -0x4($s1)
    lh $v1, 0x2($fp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $s3, $s3, $v0
    lui $at, %hi(D_801D2A6E)
    sh $s3, %lo(D_801D2A6E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $sp, 0x10
    lui $at, %hi(twin_mortar_packet_pointer)
    sw $v0, %lo(twin_mortar_packet_pointer)($at)
    jal RotMatrixYXZ
     addu $a1, $s2, $zero
    addu $a0, $s2, $zero
    lh $v1, 0x2($fp)
    addu $a1, $s6, $zero
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x600
    sw $v0, 0x60($sp)
    sw $v0, 0x5C($sp)
    jal ScaleMatrix
     sw $v0, 0x58($sp)
    addu $a0, $s5, $zero
    lh $v0, 0x4($fp)
    addu $a1, $s2, $zero
    sw $zero, 0x30($sp)
    sw $v0, 0x2C($sp)
    lh $v0, 0x8($fp)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x34($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s4, $zero
    ori $a2, $zero, 0xC
    ori $s0, $zero, 0xA8
    lui $a3, %hi(twin_mortar_packet_pointer)
    lw $a3, %lo(twin_mortar_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(twin_mortar_cover_model)
    addiu $v0, $v0, %lo(twin_mortar_cover_model)
    sw $s0, 0x0($s1)
    sw $v0, -0x4($s1)
    lh $v1, 0x2($fp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addiu $v0, $v0, 0xC00
    lui $at, %hi(D_801D2A6E)
    sh $v0, %lo(D_801D2A6E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s4, $zero
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(twin_mortar_flash_model)
    addiu $v0, $v0, %lo(twin_mortar_flash_model)
    sw $s0, 0x0($s1)
    sw $v0, -0x4($s1)
    lh $v1, 0x2($fp)
    ori $a2, $zero, 0xC
    lui $at, %hi(twin_mortar_packet_pointer)
    sw $a3, %lo(twin_mortar_packet_pointer)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_801D2A6E)
    sh $v0, %lo(D_801D2A6E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(twin_mortar_packet_pointer)
    sw $v0, %lo(twin_mortar_packet_pointer)($at)
    bne $v1, $zero, .L801B0D50
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($fp)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($fp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0D50
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($fp)
.L801B0D50:
    lw $ra, 0x8C($sp)
    lw $fp, 0x88($sp)
    lw $s7, 0x84($sp)
    lw $s6, 0x80($sp)
    lw $s5, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_hakugek1 801B0D84 RunTwinMortar
# WHAT IT DOES: Runs the twin mortar on one target frame by frame.
# HOW: Frame 0 shows the fire at both muzzles, which are two body parts of the attacker. The shell itself is not seen. Frame 20 brings two
#      bursts, 800 to both sides of the target, each with 24 fragments, a blast and five rings over each other, the lowest the widest. Frame
#      35 tells the battle of the hit; the task ends at 45.
# Entry: nothing; the running task has the attacker's middle as place, the target's as step, and both actors. Exit: nothing.
.section .text.RunTwinMortar, "ax", @progbits
.globl RunTwinMortar
RunTwinMortar:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x60
    sw $s4, 0x50($sp)
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1188
     addu $s3, $v0, $s4
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B0EB4
     nop
    lh $v1, 0xC($s3)
    lh $a0, 0x4($s3)
    lh $v0, 0x10($s3)
    lh $a1, 0x8($s3)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $s1, %hi(DrawTwinMortarMuzzle)
    addiu $s1, $s1, %lo(DrawTwinMortarMuzzle)
    addu $a0, $s1, $zero
    jal StartEffectTask
     addu $s0, $v0, $zero
    sll $v0, $v0, 5
    lh $a0, 0x1E($s3)
    addu $s2, $v0, $s4
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_8015191A)
    addiu $at, $at, %lo(D_8015191A)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s2, 0x4
    addu $a0, $s1, $zero
    addiu $s0, $s0, 0x400
    addiu $s1, $zero, -0x200
    sh $zero, 0xC($s2)
    sh $s0, 0xE($s2)
    jal StartEffectTask
     sh $s1, 0x10($s2)
    sll $v0, $v0, 5
    lh $a0, 0x1E($s3)
    addu $s2, $v0, $s4
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_8015191B)
    addiu $at, $at, %lo(D_8015191B)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s2, 0x4
    sh $zero, 0xC($s2)
    sh $s0, 0xE($s2)
    sh $s1, 0x10($s2)
.L801B0EB4:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B1150
     ori $v0, $zero, 0x23
    addu $s5, $zero, $zero
    lui $s4, 0x51EB
    ori $s4, $s4, 0x851F
    lui $s6, %hi(twin_mortar_ring_widths)
    addiu $s6, $s6, %lo(twin_mortar_ring_widths)
.L801B0ED8:
    sll $s0, $s5, 16
    sra $s0, $s0, 5
    addiu $s0, $s0, 0x200
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 5
    lhu $v0, 0xC($s3)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0xE($s3)
    addu $s0, $zero, $zero
    jal rsin
     sh $v0, 0x12($sp)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 5
    lhu $v0, 0x10($s3)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x14($sp)
.L801B0F48:
    lui $a0, %hi(DrawTwinMortarFragment)
    addiu $a0, $a0, %lo(DrawTwinMortarFragment)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s2, $v0, $s1
    mult $v0, $s4
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0x10($sp)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042DA8
     sh $a0, 0x4($s2)
    mult $v0, $s4
    addiu $a0, $zero, -0x12C
    ori $a1, $zero, 0x32
    addiu $a2, $s2, 0xC
    lhu $t0, 0x14($sp)
    sra $v1, $v0, 31
    sh $zero, 0x6($s2)
    mfhi $a3
    sra $a3, $a3, 7
    subu $a3, $a3, $v1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $t0, $t0, $v0
    addiu $t0, $t0, -0xC8
    jal RandomPointOnSphere
     sh $t0, 0x8($s2)
    jal func_80042DA8
     nop
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    addiu $a1, $s0, 0x1
    addu $s0, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x18
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B0F48
     sh $v0, 0x16($s2)
    lui $a0, %hi(DrawTwinMortarBlast)
    addiu $a0, $a0, %lo(DrawTwinMortarBlast)
    jal StartEffectTask
     addu $s0, $zero, $zero
    sll $v0, $v0, 5
    lhu $v1, 0x10($sp)
    addu $s2, $v0, $s1
    sh $zero, 0x6($s2)
    sh $v1, 0x4($s2)
    lhu $v0, 0x14($sp)
    nop
    sh $v0, 0x8($s2)
.L801B1078:
    lui $a0, %hi(DrawTwinMortarRing)
    addiu $a0, $a0, %lo(DrawTwinMortarRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    lhu $a0, 0x10($sp)
    sll $v1, $s0, 16
    sh $a0, 0x4($s2)
    lhu $v0, 0x12($sp)
    sra $v1, $v1, 16
    sh $v0, 0x6($s2)
    addiu $v0, $v1, -0x4
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    sll $v1, $v1, 1
    lhu $a1, 0x14($sp)
    addu $v1, $v1, $s6
    sh $v0, 0x6($s2)
    sh $a1, 0x8($s2)
    lhu $v0, 0x0($v1)
    sll $a0, $a0, 1
    sh $a0, 0xE($s2)
    jal func_80042DA8
     sh $v0, 0x18($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B10FC
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B10FC:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x14($s2)
    addiu $v0, $s0, 0x1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B1078
     addiu $v0, $s5, 0x1
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0ED8
     ori $a0, $zero, 0xFA
    lh $a1, 0x1C($s3)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x23
.L801B1150:
    bne $v1, $v0, .L801B1164
     nop
    lh $a0, 0x1C($s3)
    jal ShowTargetHit
     nop
.L801B1164:
    lhu $v0, 0x2($s3)
    ori $v1, $zero, 0x2D
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1188
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1188:
    lw $ra, 0x5C($sp)
    lw $s6, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_hakugek1 801B11B4 StartTwinMortarOnTarget
# WHAT IT DOES: Starts the task of the twin mortar for one target and plays the sound of the shot.
# HOW: The task keeps the middle of the attacker, where other tasks hold their step the middle of the target, and both actors.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartTwinMortarOnTarget, "ax", @progbits
.globl StartTwinMortarOnTarget
StartTwinMortarOnTarget:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(RunTwinMortar)
    addiu $a0, $a0, %lo(RunTwinMortar)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    sll $a1, $s1, 1
    addu $a1, $a1, $s1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s1
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s2, $zero
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    ori $a0, $zero, 0x14
    addu $a1, $s1, $zero
    addu $a2, $zero, $zero
    sh $s2, 0x1C($s0)
    jal PlayBattleSoundAtActor
     sh $a1, 0x1E($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
