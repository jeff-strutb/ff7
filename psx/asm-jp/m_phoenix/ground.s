# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_phoenix 801B3384 TakePhoenixGroundPicture
# WHAT IT DOES: Draws the stage's ground, seen from straight above, into a piece of the texture memory.
# HOW: There is a matrix for each of the two sides the summon can face. The commands go in front of an order list, so they run in the
#      opposite order: the area and its corner are set, a rectangle clears it, the ground is drawn with the middle of the area as its
#      centre, and the normal drawing settings come back.
# Entry: the point that is looked from, the area. Exit: the packet pointer moves on.
.section .text.TakePhoenixGroundPicture, "ax", @progbits
.globl TakePhoenixGroundPicture
TakePhoenixGroundPicture:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(D_801EC54A)
    lh $v0, %lo(D_801EC54A)($v0)
    addu $a2, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    bne $v0, $zero, .L801B3400
     sw $s0, 0x18($sp)
    lui $a0, %hi(D_801EC7D8)
    addiu $a0, $a0, %lo(D_801EC7D8)
    lh $v0, 0x0($a2)
    lui $v1, %hi(D_801EC53C)
    lw $v1, %lo(D_801EC53C)($v1)
    subu $v0, $zero, $v0
    subu $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lh $v0, 0x4($a2)
    lui $v1, %hi(D_801EC544)
    lw $v1, %lo(D_801EC544)($v1)
    subu $v0, $zero, $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EC7DC)
    sw $v0, %lo(D_801EC7DC)($at)
    lh $v0, 0x2($a2)
    nop
    lui $at, %hi(D_801EC7E0)
    sw $v0, %lo(D_801EC7E0)($at)
    j .L801B3448
     addiu $s2, $a0, -0x14
.L801B3400:
    lh $v0, 0x0($a2)
    lui $v1, %hi(D_801EC53C)
    lw $v1, %lo(D_801EC53C)($v1)
    lui $a0, %hi(D_801EC7F8)
    addiu $a0, $a0, %lo(D_801EC7F8)
    subu $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lh $v0, 0x4($a2)
    lui $v1, %hi(D_801EC544)
    lw $v1, %lo(D_801EC544)($v1)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EC7FC)
    sw $v0, %lo(D_801EC7FC)($at)
    lh $v0, 0x2($a2)
    addiu $s2, $a0, -0x14
    lui $at, %hi(D_801EC800)
    sw $v0, %lo(D_801EC800)($at)
.L801B3448:
    lui $s0, %hi(phoenix_ground_picture_restore)
    addiu $s0, $s0, %lo(phoenix_ground_picture_restore)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    addu $a0, $s0, $zero
    xori $v0, $v0, 0x1
    sll $a1, $v0, 6
    addu $a1, $a1, $v0
    sll $a1, $a1, 4
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(battle_frames)
    addiu $v0, $v0, %lo(battle_frames)
    jal SetDrawEnv
     addu $a1, $a1, $v0
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4084
    addiu $a0, $sp, 0x10
    jal ReadGeomOffset
     addiu $a1, $sp, 0x14
    lhu $v0, 0x4($s1)
    nop
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    srl $v0, $v0, 31
    addu $a0, $a0, $v0
    lhu $v0, 0x6($s1)
    sra $a0, $a0, 1
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    srl $v0, $v0, 31
    addu $a1, $a1, $v0
    jal SetGeomOffset
     sra $a1, $a1, 1
    jal SetRotMatrix
     addu $a0, $s2, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    lui $a0, %hi(phoenix_ground_picture_request)
    addiu $a0, $a0, %lo(phoenix_ground_picture_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(stage_ground_model)
    lw $v0, %lo(stage_ground_model)($v0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x4084
    jal DrawPhoenixTexturedMesh
     sw $v0, 0x0($a0)
    lw $a0, 0x10($sp)
    lw $a1, 0x14($sp)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal SetGeomOffset
     nop
    lui $v0, %hi(D_801EC810)
    addiu $v0, $v0, %lo(D_801EC810)
    lhu $v1, 0x4($s1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addiu $a1, $v0, -0xC
    sh $v1, 0x0($v0)
    lhu $v0, 0x6($s1)
    nop
    lui $at, %hi(D_801EC812)
    sh $v0, %lo(D_801EC812)($at)
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $s0, %hi(phoenix_ground_picture_clip)
    addiu $s0, $s0, %lo(phoenix_ground_picture_clip)
    addu $a0, $s0, $zero
    jal SetDrawArea
     addu $a1, $s1, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $s0, %hi(phoenix_ground_picture_offset)
    addiu $s0, $s0, %lo(phoenix_ground_picture_offset)
    lhu $v0, 0x0($s1)
    lui $a1, %hi(phoenix_ground_picture_corner)
    addiu $a1, $a1, %lo(phoenix_ground_picture_corner)
    sh $v0, 0x0($a1)
    lhu $v0, 0x2($s1)
    nop
    lui $at, %hi(D_801EC94E)
    sh $v0, %lo(D_801EC94E)($at)
    jal SetDrawOffset
     addu $a0, $s0, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_phoenix 801B35F8 BuildPhoenixGround
# WHAT IT DOES: Builds the round mesh of the ground.
# HOW: 32 rings of 16 faces. A face knows its four points and has a drawing command for each picture of the battle. The picture of the
#      ground lies on it with three of its points to a ring, the last ring one less. Each command is linked to the one of the face before it,
#      so that all of them go into the order list at once. The points lie 72 apart from ring to ring, the outermost a little nearer.
# Entry: nothing. Exit: nothing.
.section .text.BuildPhoenixGround, "ax", @progbits
.globl BuildPhoenixGround
BuildPhoenixGround:
    addiu $sp, $sp, -0x68
    sw $s7, 0x5C($sp)
    addu $s7, $zero, $zero
    sw $ra, 0x64($sp)
    sw $fp, 0x60($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sw $zero, 0x30($sp)
    sw $zero, 0x38($sp)
.L801B3630:
    lw $s4, 0x38($sp)
    nop
    addiu $s6, $s4, 0x3
    slti $v0, $s6, 0x60
    bne $v0, $zero, .L801B364C
     addu $s1, $zero, $zero
    ori $s6, $zero, 0x5F
.L801B364C:
    sll $a2, $s7, 7
    sw $a2, 0x18($sp)
    sw $zero, 0x28($sp)
.L801B3658:
    lw $a2, 0x28($sp)
    lui $v0, %hi(phoenix_ground_faces)
    addiu $v0, $v0, %lo(phoenix_ground_faces)
    addu $v0, $a2, $v0
    lw $a2, 0x30($sp)
    sll $a0, $s1, 3
    addu $s3, $a2, $v0
    lui $a2, %hi(phoenix_ground_points)
    addiu $a2, $a2, %lo(phoenix_ground_points)
    addu $v0, $a0, $a2
    lw $a2, 0x18($sp)
    addiu $v1, $s1, 0x1
    addu $v0, $a2, $v0
    sw $v0, 0x0($s3)
    bgez $v1, .L801B369C
     addu $v0, $v1, $zero
    addiu $v0, $s1, 0x10
.L801B369C:
    sll $s5, $v1, 8
    ori $a2, $zero, 0x10
    sra $v0, $v0, 4
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    sll $v0, $v0, 3
    sw $a2, 0x20($sp)
    lui $a2, %hi(phoenix_ground_points)
    addiu $a2, $a2, %lo(phoenix_ground_points)
    addu $v1, $v0, $a2
    lw $a2, 0x18($sp)
    sll $s2, $s1, 8
    sw $zero, 0x10($sp)
    addu $v1, $a2, $v1
    lui $a2, %hi(D_801ECA0C)
    addiu $a2, $a2, %lo(D_801ECA0C)
    sw $v1, 0x4($s3)
    addu $v1, $a0, $a2
    lw $a2, 0x18($sp)
    addiu $fp, $zero, -0x50
    addu $v1, $a2, $v1
    lui $a2, %hi(D_801ECA0C)
    addiu $a2, $a2, %lo(D_801ECA0C)
    addu $v0, $v0, $a2
    sw $v1, 0x8($s3)
    lw $a2, 0x18($sp)
    addu $s0, $s3, $zero
    addu $v0, $a2, $v0
    sw $v0, 0xC($s3)
.L801B3710:
    lui $v1, 0x2C80
    ori $v1, $v1, 0x8080
    addu $a0, $s2, $zero
    lui $v0, 0x900
    sw $v0, 0x10($s0)
    jal rsin
     sw $v1, 0x14($s0)
    mult $s4, $v0
    addu $a0, $s2, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x60
    jal rcos
     sb $v0, 0x1C($s0)
    mult $s4, $v0
    addu $a0, $s5, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x60
    jal rsin
     sb $v0, 0x1D($s0)
    mult $s4, $v0
    addu $a0, $s5, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x60
    jal rcos
     sb $v0, 0x24($s0)
    mult $s4, $v0
    addu $a0, $s2, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x60
    jal rsin
     sb $v0, 0x25($s0)
    mult $s6, $v0
    addu $a0, $s2, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x60
    jal rcos
     sb $v0, 0x2C($s0)
    mult $s6, $v0
    addu $a0, $s5, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x60
    jal rsin
     sb $v0, 0x2D($s0)
    mult $s6, $v0
    addu $a0, $s5, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x60
    jal rcos
     sb $v0, 0x34($s0)
    mult $s6, $v0
    ori $v0, $zero, 0x14C
    sh $v0, 0x26($s0)
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x60
    bne $s7, $zero, .L801B3818
     sb $v0, 0x35($s0)
    beq $s1, $zero, .L801B3828
     nop
.L801B3818:
    lw $a2, 0x20($sp)
    addu $a0, $s3, $fp
    jal CatPrim
     addu $a1, $s3, $a2
.L801B3828:
    lw $a2, 0x20($sp)
    addiu $fp, $fp, 0x28
    addiu $a2, $a2, 0x28
    sw $a2, 0x20($sp)
    lw $a2, 0x10($sp)
    addiu $s0, $s0, 0x28
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x2
    bne $v0, $zero, .L801B3710
     sw $a2, 0x10($sp)
    addiu $s1, $s1, 0x1
    lw $a2, 0x28($sp)
    slti $v0, $s1, 0x10
    addiu $a2, $a2, 0x60
    bne $v0, $zero, .L801B3658
     sw $a2, 0x28($sp)
    lw $a2, 0x30($sp)
    addiu $s7, $s7, 0x1
    addiu $a2, $a2, 0x600
    sw $a2, 0x30($sp)
    lw $a2, 0x38($sp)
    slti $v0, $s7, 0x20
    addiu $a2, $a2, 0x3
    bne $v0, $zero, .L801B3630
     sw $a2, 0x38($sp)
    addu $s7, $zero, $zero
    addu $s5, $zero, $zero
.L801B3894:
    slti $v0, $s7, 0x20
    beq $v0, $zero, .L801B38A4
     ori $s4, $zero, 0x8E8
    sll $s4, $s5, 3
.L801B38A4:
    addu $s1, $zero, $zero
    subu $s3, $zero, $s4
    sll $s0, $s7, 7
.L801B38B0:
    sll $s2, $s1, 8
    jal rsin
     addu $a0, $s2, $zero
    mult $s4, $v0
    lui $at, %hi(D_801EC98E)
    addiu $at, $at, %lo(D_801EC98E)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(phoenix_ground_points)
    addiu $at, $at, %lo(phoenix_ground_points)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal rcos
     addu $a0, $s2, $zero
    mult $s3, $v0
    addiu $s1, $s1, 0x1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801EC990)
    addiu $at, $at, %lo(D_801EC990)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B38B0
     addiu $s0, $s0, 0x8
    addiu $s7, $s7, 0x1
    slti $v0, $s7, 0x21
    bne $v0, $zero, .L801B3894
     addiu $s5, $s5, 0x9
    lw $ra, 0x64($sp)
    lw $fp, 0x60($sp)
    lw $s7, 0x5C($sp)
    lw $s6, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_phoenix 801B3960 SetPhoenixRipples
# WHAT IT DOES: Lifts rings of the ground so that waves go outwards.
# HOW: Every eighth ring behind the first wave is lifted, as far back as the waves reach. All others lie flat.
# Entry: the ring the first wave is at, how many rings the waves reach back, the height. Exit: nothing.
.section .text.SetPhoenixRipples, "ax", @progbits
.globl SetPhoenixRipples
SetPhoenixRipples:
    addu $a3, $zero, $zero
.L801B3964:
    slt $v0, $a0, $a3
    bne $v0, $zero, .L801B3990
     addu $t0, $zero, $zero
    subu $v1, $a0, $a3
    slt $v0, $v1, $a1
    beq $v0, $zero, .L801B3990
     nop
    andi $v0, $v1, 0x7
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    and $t0, $a2, $v0
.L801B3990:
    ori $v1, $zero, 0xF
    sll $v0, $a3, 7
    addiu $v0, $v0, 0x78
.L801B399C:
    lui $at, %hi(D_801EC98E)
    addiu $at, $at, %lo(D_801EC98E)
    addu $at, $at, $v0
    sh $t0, 0x0($at)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B399C
     addiu $v0, $v0, -0x8
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x21
    bne $v0, $zero, .L801B3964
     nop
    jr $ra
     nop

# @routine m_phoenix 801B39D0 RunPhoenixGround
# WHAT IT DOES: Draws the ground with the picture on it: flat for 20 frames, then with waves for 24.
# HOW: The waves run two rings in each frame and get lower. After them comes one frame without the ground, and then the program's own textures go
#      back to the place of the picture. All faces go into the order list in one piece, so only their points are worked out.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunPhoenixGround, "ax", @progbits
.globl RunPhoenixGround
RunPhoenixGround:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    addu $s6, $v0, $v1
    lh $a1, 0x2($s6)
    nop
    slti $v0, $a1, 0x14
    bne $v0, $zero, .L801B3AB0
     addu $v1, $a1, $zero
    addiu $a1, $a1, -0x14
    slti $v0, $a1, 0x18
    beq $v0, $zero, .L801B3A7C
     lui $a0, 0x2AAA
    ori $a0, $a0, 0xAAAB
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 1
    subu $v1, $zero, $v1
    mult $v1, $a0
    sll $a0, $a1, 1
    ori $a1, $zero, 0x14
    sra $v1, $v1, 31
    mfhi $a2
    sra $a2, $a2, 2
    subu $a2, $a2, $v1
    addiu $a2, $a2, 0x96
    jal SetPhoenixRipples
     subu $a2, $zero, $a2
    j .L801B3AB0
     nop
.L801B3A7C:
    ori $v0, $zero, 0x18
    bne $a1, $v0, .L801B3A90
     addu $a1, $zero, $zero
    j .L801B3BD8
     addiu $v0, $v1, 0x1
.L801B3A90:
    lui $a0, %hi(phoenix_textures)
    addiu $a0, $a0, %lo(phoenix_textures)
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addiu $v0, $zero, -0x1
    j .L801B3BDC
     sh $v0, 0x0($s6)
.L801B3AB0:
    lui $s0, %hi(phoenix_view_matrix)
    addiu $s0, $s0, %lo(phoenix_view_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $s3, $zero, $zero
    addu $s2, $zero, $zero
.L801B3AD0:
    addu $s1, $zero, $zero
    addu $s4, $s2, $zero
    addu $s0, $zero, $zero
.L801B3ADC:
    lui $s5, %hi(phoenix_ground_faces)
    addiu $s5, $s5, %lo(phoenix_ground_faces)
    addu $a3, $s0, $s5
    addiu $s0, $s0, 0x60
    addiu $v0, $sp, 0x28
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x2C
    lui $v1, %hi(phoenix_ground_side)
    lw $v1, %lo(phoenix_ground_side)($v1)
    addu $a3, $s4, $a3
    sw $v0, 0x24($sp)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x10
    addu $v0, $a3, $v0
    addiu $v1, $v0, 0x8
    sw $v1, 0x10($sp)
    addiu $v1, $v0, 0x10
    sw $v1, 0x14($sp)
    addiu $v1, $v0, 0x18
    addiu $v0, $v0, 0x20
    sw $v1, 0x18($sp)
    sw $v0, 0x1C($sp)
    lw $a0, 0x0($a3)
    lw $a1, 0x4($a3)
    lw $a2, 0x8($a3)
    lw $a3, 0xC($a3)
    jal RotAverage4
     addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B3ADC
     nop
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x20
    bne $v0, $zero, .L801B3AD0
     addiu $s2, $s2, 0x600
    addiu $a1, $s5, 0x10
    lui $a2, %hi(D_801F99BC)
    addiu $a2, $a2, %lo(D_801F99BC)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v1, %hi(phoenix_ground_side)
    lw $v1, %lo(phoenix_ground_side)($v1)
    addiu $a0, $a0, 0x4078
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $a1, $v0, $a1
    jal AddPrims
     addu $a2, $v0, $a2
    lui $v0, %hi(phoenix_ground_side)
    lw $v0, %lo(phoenix_ground_side)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    xori $v0, $v0, 0x1
    lui $at, %hi(phoenix_ground_side)
    sw $v0, %lo(phoenix_ground_side)($at)
    bne $v1, $zero, .L801B3BDC
     nop
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
.L801B3BD8:
    sh $v0, 0x2($s6)
.L801B3BDC:
    lw $ra, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
