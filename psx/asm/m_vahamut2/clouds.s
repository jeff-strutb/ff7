# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut2 801B3E50 RunNeoBahamutFirstClouds
# WHAT IT DOES: Draws the clouds that hang still in the sky before they part.
# HOW: They stand for 15 frames and fade out in 30.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunNeoBahamutFirstClouds, "ax", @progbits
.globl RunNeoBahamutFirstClouds
RunNeoBahamutFirstClouds:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B3E98
     addiu $v1, $v1, -0xF
    lui $at, %hi(D_801EF1CE)
    sh $zero, %lo(D_801EF1CE)($at)
    j .L801B3EE0
     nop
.L801B3E98:
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B3ED4
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EF1CE)
    sh $v0, %lo(D_801EF1CE)($at)
    j .L801B3EE0
     nop
.L801B3ED4:
    addiu $v0, $zero, -0x1
    j .L801B3F7C
     sh $v0, 0x0($s0)
.L801B3EE0:
    lui $a0, %hi(neo_bahamut_view)
    addiu $a0, $a0, %lo(neo_bahamut_view)
    lui $a2, %hi(first_clouds_work)
    lw $a2, %lo(first_clouds_work)($a2)
    lui $a1, %hi(first_clouds_matrix)
    addiu $a1, $a1, %lo(first_clouds_matrix)
    jal CompMatrix
     addiu $a2, $a2, 0x10
    lui $a0, %hi(first_clouds_work)
    lw $a0, %lo(first_clouds_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(first_clouds_work)
    lw $a0, %lo(first_clouds_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(first_clouds_request)
    addiu $a0, $a0, %lo(first_clouds_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4064
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B3F7C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B3F7C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut2 801B3F90 RunNeoBahamutPartingClouds
# WHAT IT DOES: Draws the clouds that part.
# HOW: Two pairs of models, each pair on both sides of the middle. They come out of the dark in 30 frames, go away from each other for 85 and turn
#      in opposite ways, the inner pair faster. They are sorted in an order list of their own, which is then put into the battle's as a whole, with a
#      coloured area behind it. From frame 15 on the area is as wide as the screen.
# Entry: nothing; the running task holds the place and the size of the outer pair (valueD). Exit: the packet pointer moves on.
.section .text.RunNeoBahamutPartingClouds, "ax", @progbits
.globl RunNeoBahamutPartingClouds
RunNeoBahamutPartingClouds:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v1, 0x2($s4)
    nop
    bgez $v1, .L801B3FE8
     slti $v0, $v1, 0x1E
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_801EF202)
    sh $v0, %lo(D_801EF202)($at)
    j .L801B4050
     nop
.L801B3FE8:
    beq $v0, $zero, .L801B4028
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v1, $v0, $v1
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EF202)
    sh $v0, %lo(D_801EF202)($at)
    j .L801B4050
     nop
.L801B4028:
    addiu $v1, $v1, -0x1E
    slti $v0, $v1, 0x37
    beq $v0, $zero, .L801B4048
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801EF202)
    sh $zero, %lo(D_801EF202)($at)
    j .L801B4050
     nop
.L801B4048:
    j .L801B454C
     sh $v0, 0x0($s4)
.L801B4050:
    lh $v1, 0x2($s4)
    nop
    bgez $v1, .L801B4074
     slti $v0, $v1, 0x1E
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_801EF212)
    sh $v0, %lo(D_801EF212)($at)
    j .L801B40BC
     nop
.L801B4074:
    beq $v0, $zero, .L801B40B4
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v1, $v0, $v1
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EF212)
    sh $v0, %lo(D_801EF212)($at)
    j .L801B40BC
     nop
.L801B40B4:
    lui $at, %hi(D_801EF212)
    sh $zero, %lo(D_801EF212)($at)
.L801B40BC:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B40F0
     ori $a1, $zero, 0x1C0
    ori $v0, $zero, 0x140
    lui $at, %hi(D_801EF234)
    sh $zero, %lo(D_801EF234)($at)
    lui $at, %hi(D_801EF224)
    sh $zero, %lo(D_801EF224)($at)
    lui $at, %hi(D_801EF238)
    sh $v0, %lo(D_801EF238)($at)
    lui $at, %hi(D_801EF228)
    sh $v0, %lo(D_801EF228)($at)
.L801B40F0:
    lui $v1, 0x6060
    lh $v0, 0x2($s4)
    ori $v1, $v1, 0x6061
    sll $v0, $v0, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    jal EaseNeoBahamutValue
     subu $a0, $a0, $v0
    ori $a1, $zero, 0x440
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 8
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x2580
    lui $v1, %hi(cloud_tile_side)
    lw $v1, %lo(cloud_tile_side)($v1)
    lui $s2, %hi(cloud_order_lists)
    addiu $s2, $s2, %lo(cloud_order_lists)
    sh $v0, 0x4($s4)
    sll $a0, $v1, 4
    addu $a0, $a0, $v1
    sll $a0, $a0, 8
    jal ClearOTagR
     addu $a0, $a0, $s2
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(parting_clouds_work)
    lw $a0, %lo(parting_clouds_work)($a0)
    nop
    sh $zero, 0x2($a0)
    sh $zero, 0x0($a0)
    lh $v1, 0x2($s4)
    addiu $a1, $a0, 0x18
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lui $v0, %hi(parting_clouds_work)
    lw $v0, %lo(parting_clouds_work)($v0)
    lh $v1, 0x4($s4)
    nop
    sw $v1, 0x2C($v0)
    lh $v1, 0x6($s4)
    nop
    sw $v1, 0x30($v0)
    lh $v1, 0x8($s4)
    addiu $a0, $v0, 0x18
    sw $v1, 0x34($v0)
    lh $v1, 0x18($s4)
    addiu $a1, $v0, 0x8
    sw $v1, 0x10($v0)
    sw $v1, 0xC($v0)
    jal ScaleMatrix
     sw $v1, 0x8($v0)
    lui $s1, %hi(neo_bahamut_view)
    addiu $s1, $s1, %lo(neo_bahamut_view)
    lui $a1, %hi(parting_clouds_work)
    lw $a1, %lo(parting_clouds_work)($a1)
    addu $a0, $s1, $zero
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(parting_clouds_work)
    lw $a0, %lo(parting_clouds_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(parting_clouds_work)
    lw $a0, %lo(parting_clouds_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $s3, %hi(left_clouds_request)
    addiu $s3, $s3, %lo(left_clouds_request)
    addu $a0, $s3, $zero
    ori $a2, $zero, 0xA
    addiu $s0, $s2, 0x100
    lui $v0, %hi(cloud_tile_side)
    lw $v0, %lo(cloud_tile_side)($v0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $a1, $v0, 4
    addu $a1, $a1, $v0
    sll $a1, $a1, 8
    jal DrawEffectModel
     addu $a1, $a1, $s0
    lui $a0, %hi(parting_clouds_work)
    lw $a0, %lo(parting_clouds_work)($a0)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lhu $v0, 0x4($a0)
    addiu $a1, $a0, 0x18
    subu $v0, $zero, $v0
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lh $v0, 0x4($s4)
    lui $v1, %hi(parting_clouds_work)
    lw $v1, %lo(parting_clouds_work)($v1)
    subu $v0, $zero, $v0
    sw $v0, 0x2C($v1)
    lh $v0, 0x6($s4)
    nop
    sw $v0, 0x30($v1)
    lh $v0, 0x8($s4)
    addiu $a0, $v1, 0x18
    sw $v0, 0x34($v1)
    lh $v0, 0x18($s4)
    addiu $a1, $v1, 0x8
    sw $v0, 0x10($v1)
    sw $v0, 0xC($v1)
    jal ScaleMatrix
     sw $v0, 0x8($v1)
    lui $a1, %hi(parting_clouds_work)
    lw $a1, %lo(parting_clouds_work)($a1)
    addu $a0, $s1, $zero
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(parting_clouds_work)
    lw $a0, %lo(parting_clouds_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(parting_clouds_work)
    lw $a0, %lo(parting_clouds_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    addu $a0, $s3, $zero
    ori $a2, $zero, 0xA
    lui $v0, %hi(cloud_tile_side)
    lw $v0, %lo(cloud_tile_side)($v0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $a1, $v0, 4
    addu $a1, $a1, $v0
    sll $a1, $a1, 8
    jal DrawEffectModel
     addu $a1, $a1, $s0
    lui $a0, %hi(parting_clouds_work)
    lw $a0, %lo(parting_clouds_work)($a0)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lh $v0, 0x2($s4)
    addiu $a1, $a0, 0x18
    sll $v0, $v0, 6
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lui $v0, %hi(parting_clouds_work)
    lw $v0, %lo(parting_clouds_work)($v0)
    lh $v1, 0x4($s4)
    ori $s0, $zero, 0x2000
    sw $v1, 0x2C($v0)
    lh $v1, 0x6($s4)
    addiu $a0, $v0, 0x18
    sw $v1, 0x30($v0)
    lh $v1, 0x8($s4)
    addiu $a1, $v0, 0x8
    sw $s0, 0x10($v0)
    sw $s0, 0xC($v0)
    sw $s0, 0x8($v0)
    jal ScaleMatrix
     sw $v1, 0x34($v0)
    lui $a1, %hi(parting_clouds_work)
    lw $a1, %lo(parting_clouds_work)($a1)
    addu $a0, $s1, $zero
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(parting_clouds_work)
    lw $a0, %lo(parting_clouds_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(parting_clouds_work)
    lw $a0, %lo(parting_clouds_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $s3, %hi(right_clouds_request)
    addiu $s3, $s3, %lo(right_clouds_request)
    addu $a0, $s3, $zero
    ori $a2, $zero, 0xA
    lui $v0, %hi(cloud_tile_side)
    lw $v0, %lo(cloud_tile_side)($v0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $a1, $v0, 4
    addu $a1, $a1, $v0
    sll $a1, $a1, 8
    jal DrawEffectModel
     addu $a1, $a1, $s2
    lui $a0, %hi(parting_clouds_work)
    lw $a0, %lo(parting_clouds_work)($a0)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lhu $v0, 0x4($a0)
    addiu $a1, $a0, 0x18
    subu $v0, $zero, $v0
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lh $v0, 0x4($s4)
    lui $v1, %hi(parting_clouds_work)
    lw $v1, %lo(parting_clouds_work)($v1)
    subu $v0, $zero, $v0
    sw $v0, 0x2C($v1)
    lh $v0, 0x6($s4)
    addiu $a0, $v1, 0x18
    sw $v0, 0x30($v1)
    lh $v0, 0x8($s4)
    addiu $a1, $v1, 0x8
    sw $s0, 0x10($v1)
    sw $s0, 0xC($v1)
    sw $s0, 0x8($v1)
    jal ScaleMatrix
     sw $v0, 0x34($v1)
    lui $a1, %hi(parting_clouds_work)
    lw $a1, %lo(parting_clouds_work)($a1)
    addu $a0, $s1, $zero
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(parting_clouds_work)
    lw $a0, %lo(parting_clouds_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(parting_clouds_work)
    lw $a0, %lo(parting_clouds_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    addu $a0, $s3, $zero
    ori $a2, $zero, 0xA
    lui $v0, %hi(cloud_tile_side)
    lw $v0, %lo(cloud_tile_side)($v0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $a1, $v0, 4
    addu $a1, $a1, $v0
    sll $a1, $a1, 8
    jal DrawEffectModel
     addu $a1, $a1, $s2
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addiu $a1, $s2, 0x10FC
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(cloud_tile_side)
    lw $v0, %lo(cloud_tile_side)($v0)
    addiu $a0, $a0, 0x4068
    sll $a2, $v0, 4
    addu $a2, $a2, $v0
    sll $a2, $a2, 8
    addu $a1, $a2, $a1
    jal AddPrims
     addu $a2, $a2, $s2
    lui $v0, %hi(cloud_tiles)
    addiu $v0, $v0, %lo(cloud_tiles)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $a1, %hi(cloud_tile_side)
    lw $a1, %lo(cloud_tile_side)($a1)
    addiu $a0, $a0, 0x406C
    sll $a1, $a1, 4
    jal AddPrim
     addu $a1, $a1, $v0
    lui $v0, %hi(cloud_tile_side)
    lw $v0, %lo(cloud_tile_side)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    xori $v0, $v0, 0x1
    lui $at, %hi(cloud_tile_side)
    sw $v0, %lo(cloud_tile_side)($at)
    bne $v1, $zero, .L801B454C
     nop
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B454C:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_vahamut2 801B4570 RunNeoBahamutSkyMask
# WHAT IT DOES: Draws the dark cover in front of the camera that leaves only the opening between the clouds free.
# HOW: A model right in front of the camera, before everything else, with another way to blend. It stands for ten frames, then grows for 90 and
#      goes down, so that the opening gets wider.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunNeoBahamutSkyMask, "ax", @progbits
.globl RunNeoBahamutSkyMask
RunNeoBahamutSkyMask:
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
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B45D0
     ori $v0, $zero, 0xF00
    lui $at, %hi(D_801EF25E)
    sh $v0, %lo(D_801EF25E)($at)
    lui $at, %hi(sky_mask_matrix)
    sh $v0, %lo(sky_mask_matrix)($at)
    addiu $v0, $zero, -0x7D0
    lui $at, %hi(D_801EF25A)
    sh $v0, %lo(D_801EF25A)($at)
    j .L801B4660
     nop
.L801B45D0:
    addiu $a0, $a0, -0xA
    slti $v0, $a0, 0x5A
    beq $v0, $zero, .L801B4654
     lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    sll $v0, $a0, 12
    mult $v0, $v1
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 6
    sra $v0, $v0, 31
    subu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 7
    sra $v0, $v0, 12
    addiu $v0, $v0, 0xF00
    lui $at, %hi(D_801EF25E)
    sh $v0, %lo(D_801EF25E)($at)
    lui $at, %hi(sky_mask_matrix)
    sh $v0, %lo(sky_mask_matrix)($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x7D0
    subu $v0, $zero, $v0
    lui $at, %hi(D_801EF25A)
    sh $v0, %lo(D_801EF25A)($at)
    j .L801B4660
     nop
.L801B4654:
    addiu $v0, $zero, -0x1
    j .L801B46F0
     sh $v0, 0x0($s1)
.L801B4660:
    lui $s0, %hi(sky_mask_matrix)
    addiu $s0, $s0, %lo(sky_mask_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x20
    jal ChangeTexturePage
     addiu $a0, $a0, 0x4084
    lui $a0, %hi(sky_mask_request)
    addiu $a0, $a0, %lo(sky_mask_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x40
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal ChangeTexturePage
     addiu $a0, $a0, 0x4084
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B46F0
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B46F0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_vahamut2 801B4708 RunNeoBahamutLightLine
# WHAT IT DOES: Draws one line of light between the clouds.
# HOW: It comes out of the dark in ten frames, stands for five and fades out in ten. It is gone at the latest 70 frames after the first line.
# Entry: nothing; the running task holds the place, the turn (step), the length (valueD) and the frame it began in (state).
# Exit: the packet pointer moves on.
.section .text.RunNeoBahamutLightLine, "ax", @progbits
.globl RunNeoBahamutLightLine
RunNeoBahamutLightLine:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B4774
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EF27A)
    sh $v0, %lo(D_801EF27A)($at)
    j .L801B47C4
     nop
.L801B4774:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B4794
     addiu $v1, $v1, -0x5
    lui $at, %hi(D_801EF27A)
    sh $zero, %lo(D_801EF27A)($at)
    j .L801B47C4
     nop
.L801B4794:
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B48CC
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    lui $at, %hi(D_801EF27A)
    sh $v1, %lo(D_801EF27A)($at)
.L801B47C4:
    lui $a1, %hi(neo_bahamut_light_line_work)
    lw $a1, %lo(neo_bahamut_light_line_work)($a1)
    addiu $a0, $s0, 0xC
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $a1, %hi(neo_bahamut_light_line_work)
    lw $a1, %lo(neo_bahamut_light_line_work)($a1)
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x24($a1)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x28($a1)
    lh $v0, 0x8($s0)
    addiu $a0, $a1, 0x10
    sw $v0, 0x2C($a1)
    lh $v1, 0x18($s0)
    ori $v0, $zero, 0x2000
    sw $v0, 0x8($a1)
    sw $v0, 0x4($a1)
    jal ScaleMatrix
     sw $v1, 0x0($a1)
    lui $a1, %hi(neo_bahamut_light_line_work)
    lw $a1, %lo(neo_bahamut_light_line_work)($a1)
    lui $a0, %hi(neo_bahamut_view)
    addiu $a0, $a0, %lo(neo_bahamut_view)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(neo_bahamut_light_line_work)
    lw $a0, %lo(neo_bahamut_light_line_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(neo_bahamut_light_line_work)
    lw $a0, %lo(neo_bahamut_light_line_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(light_line_request)
    addiu $a0, $a0, %lo(light_line_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B48D4
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x0($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    slti $v0, $v0, 0x46
    bne $v0, $zero, .L801B48D4
     nop
.L801B48CC:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B48D4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut2 801B48E8 StartNeoBahamutLightLines
# WHAT IT DOES: Lets lines of light come through between the clouds for 30 frames.
# HOW: Three in eight frames, on either side of the middle, and turned away from it.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartNeoBahamutLightLines, "ax", @progbits
.globl StartNeoBahamutLightLines
StartNeoBahamutLightLines:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B4AC8
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 5
    andi $v1, $v1, 0xFF
    addiu $s1, $v1, 0x60
    slti $v0, $s1, 0x100
    bne $v0, $zero, .L801B4AA0
     nop
.L801B4948:
    lui $a0, %hi(RunNeoBahamutLightLine)
    addiu $a0, $a0, %lo(RunNeoBahamutLightLine)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x2($s2)
    addu $s0, $v0, $v1
    jal func_80042DA8
     sh $a0, 0x0($s0)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    addiu $v1, $zero, -0x4E20
    sh $v1, 0x6($s0)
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
    addiu $v0, $v0, 0x1388
    jal func_80042DA8
     sh $v0, 0x4($s0)
    lui $v1, 0x68DB
    ori $v1, $v1, 0x8BAD
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 13
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x2710
    jal func_80042DA8
     sh $v0, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B4A18
     sra $v0, $v0, 6
    addiu $v0, $v1, 0x3F
    sra $v0, $v0, 6
.L801B4A18:
    sll $v0, $v0, 6
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x40
    jal func_80042DA8
     sh $v0, 0xC($s0)
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L801B4A50
     addiu $s1, $s1, -0x100
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    subu $v0, $zero, $v0
    subu $v1, $zero, $v1
    sh $v0, 0x4($s0)
    sh $v1, 0xC($s0)
.L801B4A50:
    ori $v0, $zero, 0x400
    sh $v0, 0xE($s0)
    jal func_80042DA8
     sh $zero, 0x10($s0)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 12
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x5000
    sh $v0, 0x18($s0)
    slti $v0, $s1, 0x100
    beq $v0, $zero, .L801B4948
     nop
.L801B4AA0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B4AC8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B4AC8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_vahamut2 801B4AE4 RunNeoBahamutCloudSea
# WHAT IT DOES: Draws the sea of clouds, and the sun over it, for 260 frames.
# HOW: The clouds glide by slowly under the summon; in the last 42 frames they go three quarters of the way to the dark. The second model
#      stands still behind them and is blended in another way.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunNeoBahamutCloudSea, "ax", @progbits
.globl RunNeoBahamutCloudSea
RunNeoBahamutCloudSea:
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
    bne $v0, $zero, .L801B4B88
     ori $v0, $zero, 0x400
    lui $s0, %hi(cloud_sea_matrix)
    addiu $s0, $s0, %lo(cloud_sea_matrix)
    addu $a1, $s0, $zero
    lui $a0, %hi(cloud_sea_work)
    lw $a0, %lo(cloud_sea_work)($a0)
    nop
    sh $zero, 0x0($a0)
    sh $v0, 0x2($a0)
    jal RotMatrixYXZ
     sh $zero, 0x4($a0)
    addu $a0, $s0, $zero
    lui $v1, %hi(cloud_sea_work)
    lw $v1, %lo(cloud_sea_work)($v1)
    ori $v0, $zero, 0x3E8
    lui $at, %hi(D_801F177C)
    sw $v0, %lo(D_801F177C)($at)
    ori $v0, $zero, 0x1388
    lui $at, %hi(D_801F1780)
    sw $v0, %lo(D_801F1780)($at)
    ori $v0, $zero, 0x3800
    lui $at, %hi(D_801F1784)
    sw $zero, %lo(D_801F1784)($at)
    addiu $a1, $v1, 0x8
    sw $v0, 0x10($v1)
    sw $v0, 0xC($v1)
    jal ScaleMatrix
     sw $v0, 0x8($v1)
.L801B4B88:
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xDA
    beq $v0, $zero, .L801B4BAC
     addiu $v1, $v1, -0xDA
    lui $at, %hi(D_801EF28E)
    sh $zero, %lo(D_801EF28E)($at)
    j .L801B4C30
     nop
.L801B4BAC:
    slti $v0, $v1, 0x2A
    beq $v0, $zero, .L801B4BD8
     lui $v0, 0x30C3
    ori $v0, $v0, 0xC31
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    j .L801B4C0C
     subu $v1, $v0, $v1
.L801B4BD8:
    addiu $v1, $v1, -0x2A
    bgez $v1, .L801B4C28
     addiu $v0, $zero, -0x1
    lui $v0, 0x30C3
    ori $v0, $v0, 0xC31
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
.L801B4C0C:
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v0, $v0, 2
    lui $at, %hi(D_801EF28E)
    sh $v0, %lo(D_801EF28E)($at)
    j .L801B4C30
     nop
.L801B4C28:
    j .L801B4DBC
     sh $v0, 0x0($s1)
.L801B4C30:
    lui $s0, %hi(neo_bahamut_view)
    addiu $s0, $s0, %lo(neo_bahamut_view)
    addu $a0, $s0, $zero
    lui $a2, %hi(cloud_sea_work)
    lw $a2, %lo(cloud_sea_work)($a2)
    lui $a1, %hi(cloud_sea_matrix)
    addiu $a1, $a1, %lo(cloud_sea_matrix)
    jal CompMatrix
     addiu $a2, $a2, 0x18
    lui $a0, %hi(cloud_sea_work)
    lw $a0, %lo(cloud_sea_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(cloud_sea_work)
    lw $a0, %lo(cloud_sea_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(cloud_sea_request)
    addiu $a0, $a0, %lo(cloud_sea_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4068
    addu $a0, $s0, $zero
    lui $a2, %hi(cloud_sea_work)
    lw $a2, %lo(cloud_sea_work)($a2)
    lui $a1, %hi(cloud_sea_sun_matrix)
    addiu $a1, $a1, %lo(cloud_sea_sun_matrix)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal CompMatrix
     addiu $a2, $a2, 0x18
    lui $a0, %hi(cloud_sea_work)
    lw $a0, %lo(cloud_sea_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(cloud_sea_work)
    lw $a0, %lo(cloud_sea_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x20
    jal ChangeTexturePage
     addiu $a0, $a0, 0x4064
    lui $a0, %hi(cloud_sea_sun_request)
    addiu $a0, $a0, %lo(cloud_sea_sun_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4064
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x40
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal ChangeTexturePage
     addiu $a0, $a0, 0x4064
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4DBC
     lui $a0, 0x7E07
    lhu $v0, 0x2($s1)
    ori $a0, $a0, 0xE07F
    addiu $v0, $v0, 0x1
    sll $v1, $v0, 16
    sra $v1, $v1, 4
    mult $v1, $a0
    sh $v0, 0x2($s1)
    ori $v0, $zero, 0x1388
    sra $v1, $v1, 31
    lui $at, %hi(D_801F1780)
    sw $v0, %lo(D_801F1780)($at)
    lui $at, %hi(D_801F1784)
    sw $zero, %lo(D_801F1784)($at)
    mfhi $v0
    sra $v0, $v0, 7
    subu $v1, $v0, $v1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x3E8
    lui $at, %hi(D_801F177C)
    sw $v0, %lo(D_801F177C)($at)
.L801B4DBC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
