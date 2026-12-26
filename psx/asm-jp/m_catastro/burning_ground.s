# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_catastro 801B2020 DrawCatastropheGroundPicture
# WHAT IT DOES: Draws the stage's ground, seen from above, into the texture memory.
# HOW: The order is filled from its end: last comes the setting that puts the drawing back, first the offset and the area of the picture,
#      then black, then the stage's model with its fade. The middle of the screen is moved while the model is worked out.
# Entry: the place that is looked down at, its y is the height; the area in the texture memory. Exit: the packets are in the
#        order, behind all else.
.section .text.DrawCatastropheGroundPicture, "ax", @progbits
.globl DrawCatastropheGroundPicture
DrawCatastropheGroundPicture:
    addiu $sp, $sp, -0x28
    addu $a2, $a0, $zero
    sw $s1, 0x1C($sp)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s0, 0x18($sp)
    lh $v0, 0x4($a2)
    lui $s2, %hi(D_801C8608)
    addiu $s2, $s2, %lo(D_801C8608)
    subu $v0, $zero, $v0
    bgez $v0, .L801B2054
     addu $s1, $a1, $zero
    addiu $v0, $v0, 0x3
.L801B2054:
    sra $v0, $v0, 2
    sw $v0, 0x0($s2)
    lh $v0, 0x0($a2)
    nop
    subu $v0, $zero, $v0
    bgez $v0, .L801B2074
     nop
    addiu $v0, $v0, 0x3
.L801B2074:
    lui $s0, %hi(ground_draw_environment)
    addiu $s0, $s0, %lo(ground_draw_environment)
    addu $a0, $s0, $zero
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    sra $v0, $v0, 2
    lui $at, %hi(D_801C860C)
    sw $v0, %lo(D_801C860C)($at)
    lui $v0, %hi(battle_frames)
    addiu $v0, $v0, %lo(battle_frames)
    xori $v1, $v1, 0x1
    sll $a1, $v1, 6
    addu $a1, $a1, $v1
    sll $a1, $a1, 4
    subu $a1, $a1, $v1
    sll $a1, $a1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    lh $v1, 0x2($a2)
    nop
    lui $at, %hi(D_801C8610)
    sw $v1, %lo(D_801C8610)($at)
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
    addiu $s0, $s2, -0x14
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(stage_colour_red)
    lbu $a0, %lo(stage_colour_red)($a0)
    lui $a1, %hi(stage_colour_green)
    lbu $a1, %lo(stage_colour_green)($a1)
    lui $a2, %hi(stage_colour_blue)
    lbu $a2, %lo(stage_colour_blue)($a2)
    lui $v0, %hi(stage_ground_model)
    lw $v0, %lo(stage_ground_model)($v0)
    lui $v1, %hi(stage_fade_level)
    lhu $v1, %lo(stage_fade_level)($v1)
    lui $s0, %hi(stage_ground_request)
    addiu $s0, $s0, %lo(stage_ground_request)
    sw $v0, 0x0($s0)
    lui $at, %hi(D_801C85EE)
    sh $v1, %lo(D_801C85EE)($at)
    jal SetFarColor
     nop
    addu $a0, $s0, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectMesh
     addiu $a1, $a1, 0x4084
    lw $a0, 0x10($sp)
    lw $a1, 0x14($sp)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal SetGeomOffset
     nop
    lui $v0, %hi(D_801C8620)
    addiu $v0, $v0, %lo(D_801C8620)
    lhu $v1, 0x4($s1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addiu $a1, $v0, -0xC
    sh $v1, 0x0($v0)
    lhu $v0, 0x6($s1)
    nop
    lui $at, %hi(D_801C8622)
    sh $v0, %lo(D_801C8622)($at)
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $s0, %hi(ground_draw_area)
    addiu $s0, $s0, %lo(ground_draw_area)
    addu $a0, $s0, $zero
    jal SetDrawArea
     addu $a1, $s1, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $s0, %hi(ground_draw_offset_packet)
    addiu $s0, $s0, %lo(ground_draw_offset_packet)
    lhu $v0, 0x0($s1)
    lui $a1, %hi(ground_draw_offset)
    addiu $a1, $a1, %lo(ground_draw_offset)
    sh $v0, 0x0($a1)
    lhu $v0, 0x2($s1)
    nop
    lui $at, %hi(D_801C87E6)
    sh $v0, %lo(D_801C87E6)($at)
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

# @routine m_catastro 801B2278 PrepareCatastropheGround
# WHAT IT DOES: Makes the ground ready: its picture, its tiles and its points.
# HOW: The picture is taken from so high that a tile is eight dots wide in it. Each tile gets its four points and, for both of the battle's
#      pictures, a drawing command with its eight by eight dots; the last tiles stop one dot earlier. All points lie flat at first.
# Entry: the place of the ground, whose y is set to the height; the area in the texture memory. Exit: nothing.
.section .text.PrepareCatastropheGround, "ax", @progbits
.globl PrepareCatastropheGround
PrepareCatastropheGround:
    addiu $sp, $sp, -0x48
    sw $s0, 0x20($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x24($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x44($sp)
    sw $fp, 0x40($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    jal ReadGeomScreen
     sw $s2, 0x28($sp)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal DrawCatastropheGroundPicture
     sh $v1, 0x2($s0)
    addu $t3, $zero, $zero
    lui $t1, 0x3C80
    ori $t1, $t1, 0x8080
    ori $s3, $zero, 0x8
    lui $s2, %hi(burning_ground_points)
    addiu $s2, $s2, %lo(burning_ground_points)
    addiu $s7, $s2, 0x90
    addiu $s6, $s2, 0x8
    addu $s5, $zero, $zero
    addu $s4, $zero, $zero
.L801B22F4:
    addu $a1, $zero, $zero
    sw $s4, 0x10($sp)
    addu $t9, $s5, $zero
    sll $fp, $t3, 3
    ori $t8, $zero, 0x8
    addu $t5, $zero, $zero
    addu $s1, $s7, $zero
    addu $s0, $s6, $zero
    lui $t7, %hi(burning_ground_points)
    addiu $t7, $t7, %lo(burning_ground_points)
    addu $t6, $zero, $zero
.L801B2320:
    addu $a3, $zero, $zero
    addu $t4, $t5, $zero
    slti $v0, $a1, 0xF
    xori $v0, $v0, 0x1
    subu $t2, $t8, $v0
    addu $t0, $fp, $zero
    ori $a2, $zero, 0x10
    lui $v0, %hi(burning_ground_tiles)
    addiu $v0, $v0, %lo(burning_ground_tiles)
    lw $s2, 0x10($sp)
    addu $v0, $t6, $v0
    sw $s3, 0x18($sp)
    addu $a0, $s2, $v0
    addu $v0, $t9, $t7
    lui $s2, %hi(burning_ground_points)
    addiu $s2, $s2, %lo(burning_ground_points)
    sw $v0, 0x0($a0)
    addiu $v0, $s2, 0x88
    addu $v0, $t5, $v0
    addu $v0, $t9, $v0
    sw $s0, 0x4($a0)
    sw $v0, 0x8($a0)
    sw $s1, 0xC($a0)
.L801B237C:
    slti $v0, $t3, 0x1F
    xori $v0, $v0, 0x1
    addu $v1, $a0, $a2
    addiu $a2, $a2, 0x34
    lw $s2, 0x18($sp)
    addiu $a3, $a3, 0x1
    sw $t1, 0x4($v1)
    sw $t1, 0x10($v1)
    sw $t1, 0x1C($v1)
    sw $t1, 0x28($v1)
    sb $t4, 0x24($v1)
    sb $t4, 0xC($v1)
    sb $t2, 0x30($v1)
    sb $t2, 0x18($v1)
    sb $t0, 0x19($v1)
    sb $t0, 0xD($v1)
    subu $v0, $s2, $v0
    lui $s2, 0xC00
    sb $v0, 0x31($v1)
    sb $v0, 0x25($v1)
    ori $v0, $zero, 0x14E
    sh $v0, 0x1A($v1)
    slti $v0, $a3, 0x2
    bne $v0, $zero, .L801B237C
     sw $s2, 0x0($v1)
    addiu $t8, $t8, 0x8
    addiu $t5, $t5, 0x8
    addiu $s1, $s1, 0x8
    addiu $s0, $s0, 0x8
    addiu $t7, $t7, 0x8
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x10
    bne $v0, $zero, .L801B2320
     addiu $t6, $t6, 0x78
    addiu $s3, $s3, 0x8
    addiu $s7, $s7, 0x88
    addiu $s6, $s6, 0x88
    addiu $s5, $s5, 0x88
    addiu $t3, $t3, 0x1
    slti $v0, $t3, 0x20
    bne $v0, $zero, .L801B22F4
     addiu $s4, $s4, 0x780
    addu $t3, $zero, $zero
    addiu $a2, $zero, -0x3000
    addu $a3, $zero, $zero
.L801B2430:
    addu $a1, $zero, $zero
    addiu $a0, $zero, -0x1800
    addu $v1, $a3, $zero
.L801B243C:
    lui $at, %hi(D_801D890C)
    addiu $at, $at, %lo(D_801D890C)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    addiu $a0, $a0, 0x300
    lui $at, %hi(burning_ground_points)
    addiu $at, $at, %lo(burning_ground_points)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
    lui $at, %hi(D_801D890A)
    addiu $at, $at, %lo(D_801D890A)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x11
    bne $v0, $zero, .L801B243C
     addiu $v1, $v1, 0x8
    addiu $a2, $a2, 0x300
    addiu $t3, $t3, 0x1
    slti $v0, $t3, 0x21
    bne $v0, $zero, .L801B2430
     addiu $a3, $a3, 0x88
    lw $ra, 0x44($sp)
    lw $fp, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_catastro 801B24C8 DrawCatastropheGround
# WHAT IT DOES: Draws the ground.
# HOW: Turns the four points of each tile to the screen, right into the tile's own packet for this picture. A tile with a point too far
#      out is left out.
# Entry: the place of the ground. Exit: the packets are in the order; the other picture's packets are next.
.section .text.DrawCatastropheGround, "ax", @progbits
.globl DrawCatastropheGround
DrawCatastropheGround:
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lh $v0, 0x0($a0)
    lui $a2, %hi(burning_ground_work)
    lw $a2, %lo(burning_ground_work)($a2)
    lui $a1, %hi(D_801C8638)
    addiu $a1, $a1, %lo(D_801C8638)
    sw $v0, 0x0($a1)
    lh $v0, 0x2($a0)
    nop
    lui $at, %hi(D_801C863C)
    sw $v0, %lo(D_801C863C)($at)
    lh $v0, 0x4($a0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_801C8640)
    sw $v0, %lo(D_801C8640)($at)
    jal CompMatrix
     addiu $a1, $a1, -0x14
    lui $a0, %hi(burning_ground_work)
    lw $a0, %lo(burning_ground_work)($a0)
    jal SetRotMatrix
     lui $s0, 0xFF00
    lui $a0, %hi(burning_ground_work)
    lw $a0, %lo(burning_ground_work)($a0)
    jal SetTransMatrix
     nop
    addu $t9, $zero, $zero
    lui $s2, %hi(burning_ground_tiles)
    addiu $s2, $s2, %lo(burning_ground_tiles)
    addiu $s1, $s2, 0x10
    lui $t8, 0xFF
    ori $t8, $t8, 0xFFFF
    addu $t3, $zero, $zero
.L801B2560:
    addu $t2, $zero, $zero
    addu $t0, $t3, $zero
    addu $t1, $s2, $zero
.L801B256C:
    lui $at, %hi(burning_ground_tiles)
    addiu $at, $at, %lo(burning_ground_tiles)
    addu $at, $at, $t0
    lw $s3, 0x0($at)
    nop
    addu $t4, $s3, $zero
    lui $at, %hi(D_801D9A94)
    addiu $at, $at, %lo(D_801D9A94)
    addu $at, $at, $t0
    lw $s3, 0x0($at)
    nop
    addu $t5, $s3, $zero
    lui $at, %hi(D_801D9A98)
    addiu $at, $at, %lo(D_801D9A98)
    addu $at, $at, $t0
    lw $s3, 0x0($at)
    nop
    addu $t6, $s3, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lui $v0, %hi(burning_ground_work)
    lw $v0, %lo(burning_ground_work)($v0)
    nop
    addiu $v0, $v0, 0x2C
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lui $v0, %hi(burning_ground_work)
    lw $v0, %lo(burning_ground_work)($v0)
    nop
    lw $v0, 0x2C($v0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B2764
     addiu $t2, $t2, 0x1
    lui $v1, %hi(burning_ground_side)
    lw $v1, %lo(burning_ground_side)($v1)
    addu $a3, $t3, $t1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    addiu $v0, $v0, 0x18
    addu $t4, $v0, $zero
    lui $v1, %hi(burning_ground_side)
    lw $v1, %lo(burning_ground_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    addiu $v0, $v0, 0x24
    addu $t5, $v0, $zero
    lui $v1, %hi(burning_ground_side)
    lw $v1, %lo(burning_ground_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    addiu $v0, $v0, 0x30
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lui $at, %hi(D_801D9A9C)
    addiu $at, $at, %lo(D_801D9A9C)
    addu $at, $at, $t0
    lw $s3, 0x0($at)
    nop
    addu $t4, $s3, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    lui $v1, %hi(burning_ground_side)
    lw $v1, %lo(burning_ground_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    addiu $v0, $v0, 0x3C
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    lui $v0, %hi(burning_ground_side)
    lw $v0, %lo(burning_ground_side)($v0)
    lui $a2, %hi(battle_frame)
    lw $a2, %lo(battle_frame)($a2)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a1, $t0, $a0
    addu $a1, $a1, $s1
    addiu $a0, $a0, 0x10
    addu $a3, $a3, $a0
    lw $v0, 0x0($a1)
    lw $v1, 0x4078($a2)
    and $v0, $v0, $s0
    and $v1, $v1, $t8
    or $v0, $v0, $v1
    sw $v0, 0x0($a1)
    lw $v0, 0x4078($a2)
    and $a3, $a3, $t8
    and $v0, $v0, $s0
    or $v0, $v0, $a3
    sw $v0, 0x4078($a2)
.L801B2764:
    addiu $t0, $t0, 0x78
    slti $v0, $t2, 0x10
    bne $v0, $zero, .L801B256C
     addiu $t1, $t1, 0x78
    addiu $t9, $t9, 0x1
    slti $v0, $t9, 0x20
    bne $v0, $zero, .L801B2560
     addiu $t3, $t3, 0x780
    lui $v0, %hi(burning_ground_side)
    lw $v0, %lo(burning_ground_side)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(burning_ground_side)
    sw $v0, %lo(burning_ground_side)($at)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_catastro 801B27BC BurnCatastropheGround
# WHAT IT DOES: Burns the ground round the end of the beam.
# HOW: The points within the radius are moved along y, the more the nearer they are, and get darker. A point only changes when this moves
#      it farther than it is. Its shade goes to the corners of the four tiles that meet there, for both pictures. When the
#      last tile of a row lies too far out, the number of rows is cut and not the number of tiles.
# Entry: the end of the beam. Exit: the ground's points and colours are changed.
.section .text.BurnCatastropheGround, "ax", @progbits
.globl BurnCatastropheGround
BurnCatastropheGround:
    addiu $sp, $sp, -0x50
    lui $a1, 0x2AAA
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s7, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    lh $t4, 0x0($a0)
    ori $a1, $a1, 0xAAAB
    addiu $v0, $t4, -0x7D0
    mult $v0, $a1
    lh $a0, 0x4($a0)
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $v0
    lui $v0, %hi(D_801D8898)
    lw $v0, %lo(D_801D8898)($v0)
    addiu $a2, $v1, 0x10
    bgtz $a2, .L801B2828
     subu $t2, $a0, $v0
    ori $a2, $zero, 0x1
.L801B2828:
    addiu $v0, $t4, 0x7D0
    mult $v0, $a1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $v0
    addiu $t1, $v1, 0x10
    slti $v0, $t1, 0x21
    bne $v0, $zero, .L801B2854
     addiu $v1, $t2, -0x7D0
    ori $t1, $zero, 0x20
.L801B2854:
    mult $v1, $a1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 7
    subu $v0, $v0, $v1
    addiu $t3, $v0, 0x8
    bgtz $t3, .L801B2878
     addiu $v0, $t2, 0x7D0
    ori $t3, $zero, 0x1
.L801B2878:
    mult $v0, $a1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $v0
    addiu $t0, $v1, 0x8
    slti $v0, $t0, 0x11
    bne $v0, $zero, .L801B28A0
     addu $s5, $a2, $zero
    ori $t1, $zero, 0x10
.L801B28A0:
    slt $v0, $s5, $t1
    beq $v0, $zero, .L801B2A90
     sll $v0, $s5, 4
    lui $s4, %hi(D_801D9AA4)
    addiu $s4, $s4, %lo(D_801D9AA4)
    subu $v1, $v0, $s5
    sll $a3, $v1, 7
    addu $v0, $v0, $s5
    sll $fp, $v0, 3
    sll $v0, $s5, 1
    addu $v0, $v0, $s5
    sll $v0, $v0, 8
    addiu $s7, $v0, -0x3000
.L801B28D4:
    addu $s1, $t3, $zero
    slt $v0, $s1, $t0
    beq $v0, $zero, .L801B2A78
     subu $s6, $s7, $t4
    sll $v0, $s1, 4
    subu $v0, $v0, $s1
    sll $v0, $v0, 3
    addu $s0, $v0, $a3
    sll $v0, $s1, 3
    addu $s2, $v0, $fp
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 8
    addiu $s3, $v0, -0x1800
.L801B290C:
    mult $s6, $s6
    mflo $v1
    subu $v0, $s3, $t2
    mult $v0, $v0
    sw $a3, 0x10($sp)
    sw $t0, 0x14($sp)
    sw $t1, 0x18($sp)
    sw $t2, 0x1C($sp)
    sw $t3, 0x20($sp)
    sw $t4, 0x24($sp)
    mflo $a0
    jal SquareRoot0
     addu $a0, $v1, $a0
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    sll $v0, $v0, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 7
    subu $a0, $v1, $v0
    mult $a0, $a0
    lw $a3, 0x10($sp)
    lw $t0, 0x14($sp)
    lw $t1, 0x18($sp)
    lw $t2, 0x1C($sp)
    lw $t3, 0x20($sp)
    lw $t4, 0x24($sp)
    mflo $v1
    bgez $v1, .L801B298C
     ori $v0, $zero, 0x1000
    addiu $v1, $v1, 0xFFF
.L801B298C:
    sra $v1, $v1, 12
    subu $a0, $v0, $v1
    sll $v0, $a0, 5
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lui $at, %hi(D_801D890A)
    addiu $at, $at, %lo(D_801D890A)
    addu $at, $at, $s2
    lh $v1, 0x0($at)
    sra $a2, $v0, 10
    slt $v1, $v1, $a2
    beq $v1, $zero, .L801B2A64
     addiu $s3, $s3, 0x300
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v1, $zero, $v1
    sra $v1, $v1, 12
    addiu $v1, $v1, 0x80
    sll $a1, $v1, 16
    sll $v0, $v1, 8
    lui $a0, 0x3C00
    or $v0, $v0, $a0
    or $a1, $a1, $v0
    or $v1, $v1, $a1
    lui $t5, %hi(D_801D9304)
    addiu $t5, $t5, %lo(D_801D9304)
    addu $v0, $s0, $t5
    lui $at, %hi(D_801D890A)
    addiu $at, $at, %lo(D_801D890A)
    addu $at, $at, $s2
    sh $a2, 0x0($at)
    sw $v1, 0x0($v0)
    addiu $v0, $s4, -0x7D4
    addu $v0, $s0, $v0
    sw $v1, 0x0($v0)
    addiu $v0, $s4, -0x734
    addu $v0, $s0, $v0
    sw $v1, 0x0($v0)
    addiu $v0, $s4, -0x768
    addu $v0, $s0, $v0
    sw $v1, 0x0($v0)
    addiu $v0, $s4, -0x38
    addu $v0, $s0, $v0
    sw $v1, 0x0($v0)
    addiu $v0, $s4, -0x6C
    addu $v0, $s0, $v0
    sw $v1, 0x0($v0)
    addiu $v0, $s4, 0x34
    addu $v0, $s0, $v0
    sw $v1, 0x0($v0)
    addu $v0, $s0, $s4
    sw $v1, 0x0($v0)
.L801B2A64:
    addiu $s0, $s0, 0x78
    addiu $s1, $s1, 0x1
    slt $v0, $s1, $t0
    bne $v0, $zero, .L801B290C
     addiu $s2, $s2, 0x8
.L801B2A78:
    addiu $a3, $a3, 0x780
    addiu $fp, $fp, 0x88
    addiu $s5, $s5, 0x1
    slt $v0, $s5, $t1
    bne $v0, $zero, .L801B28D4
     addiu $s7, $s7, 0x300
.L801B2A90:
    lw $ra, 0x4C($sp)
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_catastro 801B2AC4 RunCatastropheGround
# WHAT IT DOES: Shows the ground for as long as Catastrophe needs it.
# HOW: The first frame makes the ground ready at the depth of the targets' middle. Every frame draws it, 138 in all. Eight bytes of its
#      stack are never used.
# Entry: nothing; the running task holds the frame. Exit: nothing.
.section .text.RunCatastropheGround, "ax", @progbits
.globl RunCatastropheGround
RunCatastropheGround:
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s0, 0x20($sp)
    lui $a2, %hi(D_801B0050)
    addiu $a2, $a2, %lo(D_801B0050)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    swl $v1, 0x13($sp)
    swr $v1, 0x10($sp)
    swl $a0, 0x17($sp)
    swr $a0, 0x14($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B2B44
     addiu $a1, $sp, 0x10
    lui $v0, %hi(D_801C8650)
    addiu $v0, $v0, %lo(D_801C8650)
    lui $v1, %hi(D_801D8898)
    lhu $v1, %lo(D_801D8898)($v1)
    addiu $a0, $v0, -0x4
    jal PrepareCatastropheGround
     sh $v1, 0x0($v0)
    lui $at, %hi(D_801C864E)
    sh $zero, %lo(D_801C864E)($at)
.L801B2B44:
    lui $a0, %hi(burning_ground_place)
    addiu $a0, $a0, %lo(burning_ground_place)
    jal DrawCatastropheGround
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2B90
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8A
    bne $v0, $zero, .L801B2B90
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B2B90:
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
