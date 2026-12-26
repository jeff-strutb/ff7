# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800A057C DrawChaseRoad
# WHAT IT DOES: draws the road with its two walls and the things beside it, from the piece the chase is on to the
#               79th after it.
# HOW: each piece is the strip between its own far edge and the last piece's. An edge has four points: the
#      road's left and right side and 30 further out, where the walls stand. They are projected, and the colour gets
#      darker with the distance. A piece is drawn if one of its outer corners is in the picture, if its left corner is
#      nearer than 1000 or if the piece before it was drawn.
#      The nearer a piece, the more it is split, since the processor bends pictures on large polygons:
#      beyond a depth of 1000 the road is one quad and each wall one, from 300 on the road is two, and nearer it is
#      eight and each wall two, upper and lower half. The new corners lie in the middle of others.
#      The road goes 85 or 170 places further back in the drawing order than its depth says, the walls as far as
#      left_wall_order and right_wall_order say.
#      Pieces with the tunnel's mark are left out: the tunnel is a model.
#      A slip: the right wall's depth compares the left wall's points and then takes the right wall's.
# Entry: frame = the frame that is being made. Exit: polygons and objects are in its drawing order; the camera
#        places and corners of the pieces are renewed.
.section .text.DrawChaseRoad, "ax", @progbits
.globl DrawChaseRoad
DrawChaseRoad:
    addiu $sp, $sp, -0x110
    lui $v0, 0x6666
    sw $a0, 0x90($sp)
    lui $a0, %hi(road_pieces_passed)
    lw $a0, %lo(road_pieces_passed)($a0)
    ori $v0, $v0, 0x6667
    sw $s7, 0x104($sp)
    lw $s7, 0x90($sp)
    mult $a0, $v0
    sw $ra, 0x10C($sp)
    sw $fp, 0x108($sp)
    sw $s6, 0x100($sp)
    sw $s5, 0xFC($sp)
    sw $s4, 0xF8($sp)
    sw $s3, 0xF4($sp)
    sw $s2, 0xF0($sp)
    sw $s1, 0xEC($sp)
    sw $s0, 0xE8($sp)
    sra $v0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $a0, $a0, $v0
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(road_pieces)
    addiu $v1, $v1, %lo(road_pieces)
    addu $a1, $v0, $v1
    lw $v0, 0x0($a1)
    lui $v1, %hi(chase_camera_pos)
    lw $v1, %lo(chase_camera_pos)($v1)
    lw $s3, 0x509C($s7)
    subu $v0, $v0, $v1
    sw $v0, 0x2C($a1)
    lw $v0, 0x4($a1)
    lui $v1, %hi(D_800B41CC)
    lw $v1, %lo(D_800B41CC)($v1)
    lui $s0, %hi(chase_camera)
    lw $s0, %lo(chase_camera)($s0)
    subu $v0, $v0, $v1
    sw $v0, 0x30($a1)
    lw $v0, 0x8($a1)
    lui $v1, %hi(D_800B41D0)
    lw $v1, %lo(D_800B41D0)($v1)
    sw $zero, 0xB8($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x34($a1)
    addu $t4, $s0, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    addiu $v0, $a1, 0x18
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lui $s7, %hi(chase_work_matrix)
    lw $s7, %lo(chase_work_matrix)($s7)
    nop
    addu $t4, $s7, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $a1, 0x1A
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lui $v0, %hi(chase_work_matrix)
    lw $v0, %lo(chase_work_matrix)($v0)
    nop
    addiu $v0, $v0, 0x2
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $a1, 0x1C
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lui $v0, %hi(chase_work_matrix)
    lw $v0, %lo(chase_work_matrix)($v0)
    nop
    addiu $v0, $v0, 0x4
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lui $s0, %hi(chase_camera)
    lw $s0, %lo(chase_camera)($s0)
    nop
    addu $t4, $s0, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $v0, $a1, 0x2C
    addu $t4, $v0, $zero
    lhu $t6, 0x4($t4)
    lhu $t5, 0x0($t4)
    sll $t6, $t6, 16
    or $t5, $t5, $t6
    mtc2 $t5, $0
    lwc2 $1, 0x8($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    lui $v0, %hi(chase_work_matrix)
    lw $v0, %lo(chase_work_matrix)($v0)
    nop
    addiu $v0, $v0, 0x14
    addu $t4, $v0, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    lui $s7, %hi(chase_work_matrix)
    lw $s7, %lo(chase_work_matrix)($s7)
    nop
    addu $t4, $s7, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    lui $s0, %hi(chase_work_matrix)
    lw $s0, %lo(chase_work_matrix)($s0)
    nop
    addu $t4, $s0, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $t0, $a1, 0x5C
    lhu $v0, 0x44($a1)
    lui $v1, %hi(chase_camera)
    lw $v1, %lo(chase_camera)($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $zero, $v0
    sh $v0, 0xA8($v1)
    lhu $v0, 0x44($a1)
    addu $a3, $zero, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    sh $v0, 0xB0($v1)
    lhu $v0, 0x44($a1)
    ori $a2, $zero, 0x10
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $zero, $v0
    addiu $v0, $v0, -0x1E
    sh $v0, 0xB8($v1)
    lhu $v0, 0x44($a1)
    addiu $a0, $v1, 0xA8
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    addiu $v0, $v0, 0x1E
    sh $v0, 0xC0($v1)
.L800A08BC:
    lui $v0, %hi(chase_work_ram)
    lw $v0, %lo(chase_work_ram)($v0)
    nop
    addiu $t8, $v0, 0x18C
    addu $t4, $a0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    sll $v0, $a3, 2
    addu $v0, $t8, $v0
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    addu $v0, $t8, $a2
    addu $t4, $v0, $zero
    mfc2 $t5, $19
    nop
    sra $t5, $t5, 2
    sw $t5, 0x0($t4)
    addu $t4, $t0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x2($t4)
    sh $t7, 0x4($t4)
    addiu $a2, $a2, 0x4
    addiu $a3, $a3, 0x1
    addiu $a0, $a0, 0x8
    slti $v0, $a3, 0x4
    bne $v0, $zero, .L800A08BC
     addiu $t0, $t0, 0x8
    ori $s7, $zero, 0x1
    sw $s7, 0xA0($sp)
    lui $s4, 0xFF
    ori $s4, $s4, 0xFFFF
    lui $t9, 0xFF00
    addiu $s1, $s3, 0x20
.L800A0958:
    lui $v0, 0x6666
    lui $a0, %hi(road_pieces_passed)
    lw $a0, %lo(road_pieces_passed)($a0)
    lw $s0, 0xA0($sp)
    ori $v0, $v0, 0x6667
    addu $a0, $s0, $a0
    mult $a0, $v0
    sra $v1, $a0, 31
    mfhi $v0
    sra $v0, $v0, 5
    subu $s6, $v0, $v1
    sll $v0, $s6, 2
    addu $v0, $v0, $s6
    sll $v0, $v0, 4
    subu $s6, $a0, $v0
    sll $v0, $s6, 2
    addu $v0, $v0, $s6
    sll $v0, $v0, 4
    addu $v0, $v0, $s6
    sll $v0, $v0, 2
    lui $v1, %hi(road_pieces)
    addiu $v1, $v1, %lo(road_pieces)
    lui $at, %hi(D_800BE5B0)
    addiu $at, $at, %lo(D_800BE5B0)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    nop
    bne $a0, $zero, .L800A2A88
     addu $a1, $v0, $v1
    lw $v0, 0x0($a1)
    lui $v1, %hi(chase_camera_pos)
    lw $v1, %lo(chase_camera_pos)($v1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x2C($a1)
    lw $v0, 0x4($a1)
    lui $v1, %hi(D_800B41CC)
    lw $v1, %lo(D_800B41CC)($v1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x30($a1)
    lw $v0, 0x8($a1)
    lui $v1, %hi(D_800B41D0)
    lw $v1, %lo(D_800B41D0)($v1)
    lui $s7, %hi(chase_camera)
    lw $s7, %lo(chase_camera)($s7)
    subu $v0, $v0, $v1
    sw $v0, 0x34($a1)
    addu $t4, $s7, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    addiu $v0, $a1, 0x18
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lui $s0, %hi(chase_work_matrix)
    lw $s0, %lo(chase_work_matrix)($s0)
    nop
    addu $t4, $s0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $a1, 0x1A
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lui $v0, %hi(chase_work_matrix)
    lw $v0, %lo(chase_work_matrix)($v0)
    nop
    addiu $v0, $v0, 0x2
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $a1, 0x1C
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lui $v0, %hi(chase_work_matrix)
    lw $v0, %lo(chase_work_matrix)($v0)
    nop
    addiu $v0, $v0, 0x4
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lui $s7, %hi(chase_camera)
    lw $s7, %lo(chase_camera)($s7)
    nop
    addu $t4, $s7, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $v0, $a1, 0x2C
    addu $t4, $v0, $zero
    lhu $t6, 0x4($t4)
    lhu $t5, 0x0($t4)
    sll $t6, $t6, 16
    or $t5, $t5, $t6
    mtc2 $t5, $0
    lwc2 $1, 0x8($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    lui $v0, %hi(chase_work_matrix)
    lw $v0, %lo(chase_work_matrix)($v0)
    nop
    addiu $v0, $v0, 0x14
    addu $t4, $v0, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    lui $s0, %hi(chase_work_matrix)
    lw $s0, %lo(chase_work_matrix)($s0)
    nop
    addu $t4, $s0, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    lui $s7, %hi(chase_work_matrix)
    lw $s7, %lo(chase_work_matrix)($s7)
    nop
    addu $t4, $s7, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $t0, $a1, 0x5C
    lhu $v0, 0x44($a1)
    lui $v1, %hi(chase_camera)
    lw $v1, %lo(chase_camera)($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $zero, $v0
    sh $v0, 0xA8($v1)
    lhu $v0, 0x44($a1)
    addu $a3, $zero, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    sh $v0, 0xB0($v1)
    lhu $v0, 0x44($a1)
    ori $a2, $zero, 0x10
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $zero, $v0
    addiu $v0, $v0, -0x1E
    sh $v0, 0xB8($v1)
    lhu $v0, 0x44($a1)
    addiu $a0, $v1, 0xA8
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    addiu $v0, $v0, 0x1E
    sh $v0, 0xC0($v1)
.L800A0C84:
    lui $v1, %hi(chase_work_ram)
    lw $v1, %lo(chase_work_ram)($v1)
    nop
    addiu $s5, $v1, 0x1CC
    addu $t4, $a0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    sll $v0, $a3, 2
    addu $v0, $s5, $v0
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    addu $v0, $s5, $a2
    addu $t4, $v0, $zero
    mfc2 $t5, $19
    nop
    sra $t5, $t5, 2
    sw $t5, 0x0($t4)
    addu $t4, $t0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x2($t4)
    sh $t7, 0x4($t4)
    addiu $a2, $a2, 0x4
    addiu $a3, $a3, 0x1
    addiu $a0, $a0, 0x8
    slti $v0, $a3, 0x4
    bne $v0, $zero, .L800A0C84
     addiu $t0, $t0, 0x8
    addu $s2, $zero, $zero
    lw $v1, 0x1DC($v1)
    ori $v0, $zero, 0x80
    sra $v1, $v1, 5
    subu $fp, $v0, $v1
    sll $v0, $s6, 2
    addu $v0, $v0, $s6
    sll $v0, $v0, 4
    addu $v0, $v0, $s6
    sll $v0, $v0, 2
    lui $v1, %hi(road_pieces)
    addiu $v1, $v1, %lo(road_pieces)
    addu $v0, $v0, $v1
    sll $v1, $fp, 8
    addu $v1, $fp, $v1
    sw $v0, 0xD8($sp)
    sll $v0, $fp, 16
    addu $v1, $v1, $v0
    lw $s0, 0xD8($sp)
    lui $v0, 0x2C00
    lbu $a0, 0x140($s0)
    nop
    blez $a0, .L800A0DBC
     addu $fp, $v1, $v0
    lw $v1, 0xD8($sp)
.L800A0D6C:
    nop
    lw $a1, 0xF0($v1)
    addiu $v1, $v1, 0x4
    ori $a2, $zero, 0xC8
    lw $a0, 0x90($sp)
    addu $a3, $zero, $zero
    sw $v1, 0xE0($sp)
    sw $t8, 0xC8($sp)
    jal DrawChaseObject
     sw $t9, 0xCC($sp)
    addiu $s2, $s2, 0x1
    lw $s7, 0xD8($sp)
    lw $v1, 0xE0($sp)
    lw $t8, 0xC8($sp)
    lbu $v0, 0x140($s7)
    lw $t9, 0xCC($sp)
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800A0D6C
     nop
    lw $s0, 0xD8($sp)
.L800A0DBC:
    sw $t8, 0xC8($sp)
    sw $t9, 0xCC($sp)
    jal IsShortPointInChaseView
     addiu $a0, $s0, 0x6C
    addiu $a0, $s0, 0x74
    jal IsShortPointInChaseView
     sw $v0, 0xA8($sp)
    lh $v1, 0x5C($s0)
    nop
    mult $v1, $v1
    mflo $a1
    lh $v1, 0x5E($s0)
    nop
    mult $v1, $v1
    mflo $a0
    lh $v1, 0x60($s0)
    nop
    mult $v1, $v1
    sw $v0, 0xB0($sp)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    slti $v0, $v0, 0x3E8
    lw $t8, 0xC8($sp)
    lw $t9, 0xCC($sp)
    beq $v0, $zero, .L800A0E30
     ori $s7, $zero, 0x1
    sw $s7, 0xB0($sp)
.L800A0E30:
    lw $s0, 0xA0($sp)
    lw $s7, 0xB8($sp)
    addiu $v1, $s0, -0x1
    xor $v1, $v1, $s7
    lw $s0, 0xA8($sp)
    lw $s7, 0xB0($sp)
    sltiu $v1, $v1, 0x1
    or $v0, $s0, $s7
    or $v0, $v0, $v1
    beq $v0, $zero, .L800A2A00
     sll $v0, $s6, 2
    addu $v0, $v0, $s6
    sll $v0, $v0, 4
    addu $v0, $v0, $s6
    sll $v0, $v0, 2
    lui $v1, %hi(road_pictures)
    addiu $v1, $v1, %lo(road_pictures)
    sw $v0, 0xD0($sp)
    lui $at, %hi(D_800BE59E)
    addiu $at, $at, %lo(D_800BE59E)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    lw $s0, 0xD0($sp)
    lw $a3, 0x10($s5)
    lw $t0, 0x14($s5)
    sll $v0, $v0, 4
    addu $a1, $v0, $v1
    lui $at, %hi(D_800BE5A4)
    addiu $at, $at, %lo(D_800BE5A4)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    lui $v0, %hi(wall_pictures)
    addiu $v0, $v0, %lo(wall_pictures)
    sll $a0, $a0, 4
    addu $t2, $a0, $v0
    lui $v0, %hi(wall_upper_pictures)
    addiu $v0, $v0, %lo(wall_upper_pictures)
    addu $s2, $a0, $v0
    lui $v0, %hi(wall_lower_pictures)
    addiu $v0, $v0, %lo(wall_lower_pictures)
    addu $a0, $a0, $v0
    addu $v0, $a3, $t0
    sra $v1, $v0, 1
    slti $v0, $v1, 0x3E9
    bne $v0, $zero, .L800A11F0
     sw $a0, 0x98($sp)
    lw $a2, 0x10($t8)
    lw $v1, 0x14($t8)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A0F08
     slt $v0, $a2, $a3
    addu $a2, $v1, $zero
    slt $v0, $a2, $a3
.L800A0F08:
    beq $v0, $zero, .L800A0F18
     slt $v0, $a2, $t0
    addu $a2, $a3, $zero
    slt $v0, $a2, $t0
.L800A0F18:
    beq $v0, $zero, .L800A0F28
     sll $v0, $a2, 2
    addu $a2, $t0, $zero
    sll $v0, $a2, 2
.L800A0F28:
    lw $s7, 0x90($sp)
    addiu $v0, $v0, 0x98
    addu $a0, $s7, $v0
    slti $v0, $a2, 0xFAB
    beq $v0, $zero, .L800A0FE4
     nop
    sw $fp, -0x1C($s1)
    lw $v0, 0x0($a1)
    nop
    sw $v0, -0x14($s1)
    lw $v0, 0x4($a1)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($a1)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x4($s1)
    lui $v1, %hi(chase_work_ram)
    lw $v1, %lo(chase_work_ram)($v1)
    nop
    lw $v0, 0x18C($v1)
    nop
    sw $v0, -0x18($s1)
    lw $v0, 0x190($v1)
    nop
    sw $v0, -0x10($s1)
    lw $v0, 0x1CC($v1)
    nop
    sw $v0, -0x8($s1)
    lw $v0, 0x1D0($v1)
    nop
    sw $v0, 0x0($s1)
    addiu $s1, $s1, 0x28
    lw $v1, 0x0($s3)
    lw $v0, 0x154($a0)
    and $v1, $v1, $t9
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sw $v1, 0x0($s3)
    and $v1, $s3, $s4
    lw $v0, 0x154($a0)
    addiu $s3, $s3, 0x28
    and $v0, $v0, $t9
    or $v0, $v0, $v1
    sw $v0, 0x154($a0)
.L800A0FE4:
    lw $a2, 0x18($t8)
    lw $v1, 0x10($t8)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A1000
     nop
    addu $a2, $v1, $zero
.L800A1000:
    lw $v1, 0x18($s5)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A1018
     nop
    addu $a2, $v1, $zero
.L800A1018:
    lw $v1, 0x10($s5)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A1030
     ori $s0, $zero, 0x1000
    addu $a2, $v1, $zero
.L800A1030:
    lui $a0, %hi(left_wall_order)
    lw $a0, %lo(left_wall_order)($a0)
    nop
    subu $v0, $s0, $a0
    slt $v0, $a2, $v0
    beq $v0, $zero, .L800A1100
     sll $a0, $a0, 2
    sw $fp, -0x1C($s1)
    lw $v0, 0x0($t2)
    nop
    sw $v0, -0x14($s1)
    lw $v0, 0x4($t2)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($t2)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($t2)
    nop
    sw $v0, 0x4($s1)
    lui $v1, %hi(chase_work_ram)
    lw $v1, %lo(chase_work_ram)($v1)
    nop
    lw $v0, 0x194($v1)
    nop
    sw $v0, -0x18($s1)
    lw $v0, 0x1D4($v1)
    nop
    sw $v0, -0x10($s1)
    lw $v0, 0x18C($v1)
    nop
    sw $v0, -0x8($s1)
    lw $v0, 0x1CC($v1)
    nop
    sw $v0, 0x0($s1)
    addiu $s1, $s1, 0x28
    sll $v0, $a2, 2
    lw $s7, 0x90($sp)
    lw $v1, 0x0($s3)
    addu $v0, $v0, $s7
    addu $a0, $a0, $v0
    lw $v0, 0x98($a0)
    and $v1, $v1, $t9
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sw $v1, 0x0($s3)
    and $v1, $s3, $s4
    lw $v0, 0x98($a0)
    addiu $s3, $s3, 0x28
    and $v0, $v0, $t9
    or $v0, $v0, $v1
    sw $v0, 0x98($a0)
.L800A1100:
    lw $a2, 0x1C($t8)
    lw $v1, 0x14($t8)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A111C
     nop
    addu $a2, $v1, $zero
.L800A111C:
    lw $v1, 0x1C($s5)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A1134
     nop
    addu $a2, $v1, $zero
.L800A1134:
    lw $v1, 0x14($s5)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A114C
     ori $s0, $zero, 0x1000
    addu $a2, $v1, $zero
.L800A114C:
    lui $a0, %hi(right_wall_order)
    lw $a0, %lo(right_wall_order)($a0)
    nop
    subu $v0, $s0, $a0
    slt $v0, $a2, $v0
    beq $v0, $zero, .L800A2A00
     sll $a0, $a0, 2
    sw $fp, -0x1C($s1)
    lw $v0, 0x0($t2)
    nop
    sw $v0, -0x14($s1)
    lw $v0, 0x4($t2)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($t2)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($t2)
    nop
    sw $v0, 0x4($s1)
    lui $v1, %hi(chase_work_ram)
    lw $v1, %lo(chase_work_ram)($v1)
    nop
    lw $v0, 0x198($v1)
    nop
    sw $v0, -0x18($s1)
    lw $v0, 0x1D8($v1)
    nop
    sw $v0, -0x10($s1)
    lw $v0, 0x190($v1)
    nop
    sw $v0, -0x8($s1)
    lw $v0, 0x1D0($v1)
    nop
    sw $v0, 0x0($s1)
    addiu $s1, $s1, 0x28
    sll $v0, $a2, 2
    lw $s7, 0x90($sp)
    lw $v1, 0x0($s3)
    j .L800A29D0
     addu $v0, $v0, $s7
.L800A11F0:
    slti $v0, $v1, 0x12C
    beq $v0, $zero, .L800A247C
     nop
    lui $s0, %hi(unit_matrix)
    addiu $s0, $s0, %lo(unit_matrix)
    addu $t4, $s0, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    addu $t4, $s0, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $t3, $s6, -0x1
    bgez $t3, .L800A125C
     nop
    addiu $t3, $s6, 0x4F
.L800A125C:
    lw $a2, 0x10($t8)
    lw $v1, 0x14($t8)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A1278
     nop
    addu $a2, $v1, $zero
.L800A1278:
    lw $v1, 0x10($s5)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A1290
     nop
    addu $a2, $v1, $zero
.L800A1290:
    lw $v1, 0x14($s5)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A12AC
     addiu $a2, $a2, 0x55
    addu $a2, $v1, $zero
    addiu $a2, $a2, 0x55
.L800A12AC:
    lw $s7, 0x90($sp)
    sll $v0, $a2, 2
    addu $v0, $v0, $s7
    addiu $t1, $v0, 0x1EC
    addiu $v0, $a2, -0x55
    slti $v0, $v0, 0x29
    bne $v0, $zero, .L800A1E80
     sll $v0, $t3, 2
    addu $v0, $v0, $t3
    sll $v0, $v0, 4
    addu $v0, $v0, $t3
    sll $v0, $v0, 2
    lui $a0, %hi(D_800BE5B4)
    addiu $a0, $a0, %lo(D_800BE5B4)
    addu $a3, $v0, $a0
    lh $v1, 0x8($a3)
    lh $v0, 0x0($a3)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(split_points)
    lw $v0, %lo(split_points)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x0($v0)
    lh $v1, 0xA($a3)
    lh $v0, 0x2($a3)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(split_points)
    lw $v0, %lo(split_points)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x2($v0)
    lh $v0, 0xC($a3)
    lw $s0, 0xD0($sp)
    lh $v1, 0x4($a3)
    addu $a1, $s0, $a0
    addu $v0, $v0, $v1
    lui $v1, %hi(split_points)
    lw $v1, %lo(split_points)($v1)
    sra $v0, $v0, 1
    sh $v0, 0x4($v1)
    lh $v1, 0x0($a3)
    lh $v0, 0x0($a1)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116330)
    lw $v0, %lo(D_80116330)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x0($v0)
    lh $v1, 0x2($a3)
    lh $v0, 0x2($a1)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116330)
    lw $v0, %lo(D_80116330)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x2($v0)
    lh $v1, 0x4($a3)
    lh $v0, 0x4($a1)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116330)
    lw $v0, %lo(D_80116330)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x4($v0)
    lh $v1, 0x8($a3)
    lh $v0, 0x8($a1)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116334)
    lw $v0, %lo(D_80116334)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x0($v0)
    lh $v1, 0xA($a3)
    lh $v0, 0xA($a1)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116334)
    lw $v0, %lo(D_80116334)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x2($v0)
    lh $v1, 0xC($a3)
    lh $v0, 0xC($a1)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116334)
    lw $v0, %lo(D_80116334)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x4($v0)
    lui $v0, %hi(D_80116330)
    lw $v0, %lo(D_80116330)($v0)
    lui $a0, %hi(D_80116334)
    lw $a0, %lo(D_80116334)($a0)
    lh $v1, 0x0($v0)
    lh $v0, 0x0($a0)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116338)
    lw $v0, %lo(D_80116338)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x0($v0)
    lui $v0, %hi(D_80116330)
    lw $v0, %lo(D_80116330)($v0)
    lui $a0, %hi(D_80116334)
    lw $a0, %lo(D_80116334)($a0)
    lh $v1, 0x2($v0)
    lh $v0, 0x2($a0)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116338)
    lw $v0, %lo(D_80116338)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x2($v0)
    lui $v0, %hi(D_80116330)
    lw $v0, %lo(D_80116330)($v0)
    lui $a0, %hi(D_80116334)
    lw $a0, %lo(D_80116334)($a0)
    lh $v1, 0x4($v0)
    lh $v0, 0x4($a0)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116338)
    lw $v0, %lo(D_80116338)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x4($v0)
    lui $v0, %hi(split_points)
    lw $v0, %lo(split_points)($v0)
    nop
    lh $v1, 0x0($v0)
    lh $v0, 0x0($a3)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_8011633C)
    lw $v0, %lo(D_8011633C)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x0($v0)
    lui $v0, %hi(split_points)
    lw $v0, %lo(split_points)($v0)
    nop
    lh $v1, 0x2($v0)
    lh $v0, 0x2($a3)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_8011633C)
    lw $v0, %lo(D_8011633C)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x2($v0)
    lui $v0, %hi(split_points)
    lw $v0, %lo(split_points)($v0)
    nop
    lh $v1, 0x4($v0)
    lh $v0, 0x4($a3)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_8011633C)
    lw $v0, %lo(D_8011633C)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x4($v0)
    lui $v0, %hi(split_points)
    lw $v0, %lo(split_points)($v0)
    nop
    lh $v1, 0x0($v0)
    lh $v0, 0x8($a3)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116340)
    lw $v0, %lo(D_80116340)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x0($v0)
    lui $v0, %hi(split_points)
    lw $v0, %lo(split_points)($v0)
    nop
    lh $v1, 0x2($v0)
    lh $v0, 0xA($a3)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116340)
    lw $v0, %lo(D_80116340)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x2($v0)
    lui $v0, %hi(split_points)
    lw $v0, %lo(split_points)($v0)
    nop
    lh $v1, 0x4($v0)
    lh $v0, 0xC($a3)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116340)
    lw $v0, %lo(D_80116340)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x4($v0)
    lui $v0, %hi(D_80116330)
    lw $v0, %lo(D_80116330)($v0)
    lui $a0, %hi(D_80116338)
    lw $a0, %lo(D_80116338)($a0)
    lh $v1, 0x0($v0)
    lh $v0, 0x0($a0)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116344)
    lw $v0, %lo(D_80116344)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x0($v0)
    lui $v0, %hi(D_80116330)
    lw $v0, %lo(D_80116330)($v0)
    lui $a0, %hi(D_80116338)
    lw $a0, %lo(D_80116338)($a0)
    lh $v1, 0x2($v0)
    lh $v0, 0x2($a0)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116344)
    lw $v0, %lo(D_80116344)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x2($v0)
    lui $v0, %hi(D_80116330)
    lw $v0, %lo(D_80116330)($v0)
    lui $a0, %hi(D_80116338)
    lw $a0, %lo(D_80116338)($a0)
    lh $v1, 0x4($v0)
    lh $v0, 0x4($a0)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116344)
    lw $v0, %lo(D_80116344)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x4($v0)
    lui $v0, %hi(D_80116334)
    lw $v0, %lo(D_80116334)($v0)
    lui $a0, %hi(D_80116338)
    lw $a0, %lo(D_80116338)($a0)
    lh $v1, 0x0($v0)
    lh $v0, 0x0($a0)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116348)
    lw $v0, %lo(D_80116348)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x0($v0)
    lui $v0, %hi(D_80116334)
    lw $v0, %lo(D_80116334)($v0)
    lui $a0, %hi(D_80116338)
    lw $a0, %lo(D_80116338)($a0)
    lh $v1, 0x2($v0)
    lh $v0, 0x2($a0)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116348)
    lw $v0, %lo(D_80116348)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x2($v0)
    lui $v0, %hi(D_80116334)
    lw $v0, %lo(D_80116334)($v0)
    lui $a0, %hi(D_80116338)
    lw $a0, %lo(D_80116338)($a0)
    lh $v1, 0x4($v0)
    lh $v0, 0x4($a0)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116348)
    lw $v0, %lo(D_80116348)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x4($v0)
    lh $v1, 0x8($a1)
    lh $v0, 0x0($a1)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_8011634C)
    lw $v0, %lo(D_8011634C)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x0($v0)
    lh $v1, 0xA($a1)
    lh $v0, 0x2($a1)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_8011634C)
    lw $v0, %lo(D_8011634C)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x2($v0)
    lh $v1, 0xC($a1)
    lh $v0, 0x4($a1)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_8011634C)
    lw $v0, %lo(D_8011634C)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x4($v0)
    lui $v0, %hi(D_8011634C)
    lw $v0, %lo(D_8011634C)($v0)
    lh $v1, 0x8($a1)
    lh $v0, 0x0($v0)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116350)
    lw $v0, %lo(D_80116350)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x0($v0)
    lui $v0, %hi(D_8011634C)
    lw $v0, %lo(D_8011634C)($v0)
    lh $v1, 0xA($a1)
    lh $v0, 0x2($v0)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116350)
    lw $v0, %lo(D_80116350)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x2($v0)
    lui $v0, %hi(D_8011634C)
    lw $v0, %lo(D_8011634C)($v0)
    lh $v1, 0xC($a1)
    lh $v0, 0x4($v0)
    addu $a3, $zero, $zero
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116350)
    lw $v0, %lo(D_80116350)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x4($v0)
    lui $v1, %hi(D_8011634C)
    lw $v1, %lo(D_8011634C)($v1)
    lh $v0, 0x0($a1)
    lh $v1, 0x0($v1)
    lui $a0, %hi(chase_work_ram)
    lw $a0, %lo(chase_work_ram)($a0)
    addu $v0, $v0, $v1
    lui $v1, %hi(D_80116354)
    lw $v1, %lo(D_80116354)($v1)
    sra $v0, $v0, 1
    sh $v0, 0x0($v1)
    lui $v1, %hi(D_8011634C)
    lw $v1, %lo(D_8011634C)($v1)
    lh $v0, 0x2($a1)
    lh $v1, 0x2($v1)
    addiu $t0, $a0, 0x108
    addu $v0, $v0, $v1
    lui $v1, %hi(D_80116354)
    lw $v1, %lo(D_80116354)($v1)
    sra $v0, $v0, 1
    sh $v0, 0x2($v1)
    lui $v1, %hi(D_8011634C)
    lw $v1, %lo(D_8011634C)($v1)
    lh $v0, 0x4($a1)
    lh $v1, 0x4($v1)
    addiu $a0, $a0, 0x160
    addu $v0, $v0, $v1
    lui $v1, %hi(D_80116354)
    lw $v1, %lo(D_80116354)($v1)
    sra $v0, $v0, 1
    sh $v0, 0x4($v1)
.L800A1818:
    addu $t4, $t0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addu $t4, $a0, $zero
    swc2 $14, 0x0($t4)
    addiu $a3, $a3, 0x1
    addiu $a0, $a0, 0x4
    slti $v0, $a3, 0xB
    bne $v0, $zero, .L800A1818
     addiu $t0, $t0, 0x8
    lw $s7, 0xD8($sp)
    nop
    lh $v1, 0x46($s7)
    lui $s0, %hi(road_part_pictures)
    addiu $s0, $s0, %lo(road_part_pictures)
    sll $v0, $v1, 7
    addu $a1, $v0, $s0
    lw $v0, 0x0($a1)
    nop
    sw $v0, -0x14($s1)
    lw $v0, 0x4($a1)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($a1)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x4($s1)
    lui $a0, %hi(chase_work_ram)
    lw $a0, %lo(chase_work_ram)($a0)
    nop
    lw $v0, 0x18C($a0)
    nop
    sw $v0, -0x18($s1)
    lui $v0, %hi(D_8011637C)
    lw $v0, %lo(D_8011637C)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x10($s1)
    lui $v0, %hi(D_80116370)
    lw $v0, %lo(D_80116370)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x8($s1)
    lui $v0, %hi(D_80116384)
    lw $v0, %lo(D_80116384)($v0)
    sll $a2, $v1, 3
    lw $v0, 0x0($v0)
    addiu $a2, $a2, 0x1
    sw $fp, -0x1C($s1)
    sw $v0, 0x0($s1)
    lw $v1, 0x0($s3)
    lw $v0, 0x0($t1)
    and $v1, $v1, $t9
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sll $v0, $a2, 4
    addu $a1, $v0, $s0
    sw $v1, 0x0($s3)
    lw $v1, 0x0($t1)
    and $v0, $s3, $s4
    and $v1, $v1, $t9
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v0, 0x0($a1)
    addiu $s1, $s1, 0x28
    sw $v0, -0x14($s1)
    lw $v0, 0x4($a1)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($a1)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x4($s1)
    lui $v0, %hi(D_8011637C)
    lw $v0, %lo(D_8011637C)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x18($s1)
    lui $v0, %hi(split_points_xy)
    lw $v0, %lo(split_points_xy)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x10($s1)
    lui $v0, %hi(D_80116384)
    lw $v0, %lo(D_80116384)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x8($s1)
    lui $v0, %hi(D_80116378)
    lw $v0, %lo(D_80116378)($v0)
    addiu $a2, $a2, 0x1
    lw $v0, 0x0($v0)
    addiu $s3, $s3, 0x28
    sw $fp, -0x1C($s1)
    sw $v0, 0x0($s1)
    lw $v1, 0x0($s3)
    lw $v0, 0x0($t1)
    and $v1, $v1, $t9
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sll $v0, $a2, 4
    addu $a1, $v0, $s0
    sw $v1, 0x0($s3)
    lw $v1, 0x0($t1)
    and $v0, $s3, $s4
    and $v1, $v1, $t9
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v0, 0x0($a1)
    addiu $s1, $s1, 0x28
    sw $v0, -0x14($s1)
    lw $v0, 0x4($a1)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($a1)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x4($s1)
    lui $v0, %hi(split_points_xy)
    lw $v0, %lo(split_points_xy)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x18($s1)
    lui $v0, %hi(D_80116380)
    lw $v0, %lo(D_80116380)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x10($s1)
    lui $v0, %hi(D_80116378)
    lw $v0, %lo(D_80116378)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x8($s1)
    lui $v0, %hi(D_80116388)
    lw $v0, %lo(D_80116388)($v0)
    addiu $a2, $a2, 0x1
    lw $v0, 0x0($v0)
    addiu $s3, $s3, 0x28
    sw $fp, -0x1C($s1)
    sw $v0, 0x0($s1)
    lw $v1, 0x0($s3)
    lw $v0, 0x0($t1)
    and $v1, $v1, $t9
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sll $v0, $a2, 4
    addu $a1, $v0, $s0
    sw $v1, 0x0($s3)
    lw $v1, 0x0($t1)
    and $v0, $s3, $s4
    and $v1, $v1, $t9
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v0, 0x0($a1)
    addiu $s1, $s1, 0x28
    sw $v0, -0x14($s1)
    lw $v0, 0x4($a1)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($a1)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($a1)
    sw $fp, -0x1C($s1)
    sw $v0, 0x4($s1)
    lui $v0, %hi(D_80116380)
    lw $v0, %lo(D_80116380)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x18($s1)
    lw $v0, 0x190($a0)
    nop
    sw $v0, -0x10($s1)
    lui $v0, %hi(D_80116388)
    lw $v0, %lo(D_80116388)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x8($s1)
    lui $v0, %hi(D_80116374)
    lw $v0, %lo(D_80116374)($v0)
    addiu $a2, $a2, 0x1
    lw $v0, 0x0($v0)
    addiu $s3, $s3, 0x28
    sw $v0, 0x0($s1)
    lw $v1, 0x0($s3)
    lw $v0, 0x0($t1)
    and $v1, $v1, $t9
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sll $v0, $a2, 4
    addu $a1, $v0, $s0
    sw $v1, 0x0($s3)
    lw $v1, 0x0($t1)
    and $v0, $s3, $s4
    and $v1, $v1, $t9
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v0, 0x0($a1)
    addiu $s1, $s1, 0x28
    sw $v0, -0x14($s1)
    lw $v0, 0x4($a1)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($a1)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x4($s1)
    lui $v0, %hi(D_80116370)
    lw $v0, %lo(D_80116370)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x18($s1)
    lui $v0, %hi(D_80116384)
    lw $v0, %lo(D_80116384)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x10($s1)
    lw $v0, 0x1CC($a0)
    nop
    sw $v0, -0x8($s1)
    lui $v0, %hi(D_80116394)
    lw $v0, %lo(D_80116394)($v0)
    addiu $a2, $a2, 0x1
    lw $v0, 0x0($v0)
    addiu $s3, $s3, 0x28
    sw $fp, -0x1C($s1)
    sw $v0, 0x0($s1)
    lw $v1, 0x0($s3)
    lw $v0, 0x0($t1)
    and $v1, $v1, $t9
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sll $v0, $a2, 4
    addu $a1, $v0, $s0
    sw $v1, 0x0($s3)
    lw $v1, 0x0($t1)
    and $v0, $s3, $s4
    and $v1, $v1, $t9
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v0, 0x0($a1)
    addiu $s1, $s1, 0x28
    sw $v0, -0x14($s1)
    lw $v0, 0x4($a1)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($a1)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x4($s1)
    lui $v0, %hi(D_80116384)
    lw $v0, %lo(D_80116384)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x18($s1)
    lui $v0, %hi(D_80116378)
    lw $v0, %lo(D_80116378)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x10($s1)
    lui $v0, %hi(D_80116394)
    lw $v0, %lo(D_80116394)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x8($s1)
    lui $v0, %hi(D_8011638C)
    lw $v0, %lo(D_8011638C)($v0)
    addiu $a2, $a2, 0x1
    lw $v0, 0x0($v0)
    addiu $s3, $s3, 0x28
    sw $fp, -0x1C($s1)
    sw $v0, 0x0($s1)
    lw $v1, 0x0($s3)
    lw $v0, 0x0($t1)
    and $v1, $v1, $t9
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sll $v0, $a2, 4
    addu $a1, $v0, $s0
    sw $v1, 0x0($s3)
    lw $v1, 0x0($t1)
    and $v0, $s3, $s4
    and $v1, $v1, $t9
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v0, 0x0($a1)
    addiu $s1, $s1, 0x28
    sw $v0, -0x14($s1)
    lw $v0, 0x4($a1)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($a1)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x4($s1)
    lui $v0, %hi(D_80116378)
    lw $v0, %lo(D_80116378)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x18($s1)
    lui $v0, %hi(D_80116388)
    lw $v0, %lo(D_80116388)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x10($s1)
    lui $v0, %hi(D_8011638C)
    lw $v0, %lo(D_8011638C)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x8($s1)
    lui $v0, %hi(D_80116390)
    lw $v0, %lo(D_80116390)($v0)
    addiu $a2, $a2, 0x1
    lw $v0, 0x0($v0)
    addiu $s3, $s3, 0x28
    sw $v0, 0x0($s1)
    sw $fp, -0x1C($s1)
    lw $v1, 0x0($s3)
    lw $v0, 0x0($t1)
    and $v1, $v1, $t9
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sll $v0, $a2, 4
    addu $a1, $v0, $s0
    sw $v1, 0x0($s3)
    lw $v1, 0x0($t1)
    and $v0, $s3, $s4
    and $v1, $v1, $t9
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v0, 0x0($a1)
    addiu $s1, $s1, 0x28
    sw $v0, -0x14($s1)
    lw $v0, 0x4($a1)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($a1)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x4($s1)
    lui $v0, %hi(D_80116388)
    lw $v0, %lo(D_80116388)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x18($s1)
    lui $v0, %hi(D_80116374)
    lw $v0, %lo(D_80116374)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x10($s1)
    lui $v0, %hi(D_80116390)
    lw $v0, %lo(D_80116390)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x8($s1)
    lw $v0, 0x1D0($a0)
    addiu $s3, $s3, 0x28
    sw $fp, -0x1C($s1)
    sw $v0, 0x0($s1)
    addiu $s1, $s1, 0x28
    lw $v1, 0x0($s3)
    lw $v0, 0x0($t1)
    and $v1, $v1, $t9
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sw $v1, 0x0($s3)
    and $v1, $s3, $s4
    lw $v0, 0x0($t1)
    addiu $s3, $s3, 0x28
    and $v0, $v0, $t9
    or $v0, $v0, $v1
    sw $v0, 0x0($t1)
.L800A1E80:
    lw $a2, 0x18($t8)
    lw $v1, 0x10($t8)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A1E9C
     nop
    addu $a2, $v1, $zero
.L800A1E9C:
    lw $v1, 0x18($s5)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A1EB4
     nop
    addu $a2, $v1, $zero
.L800A1EB4:
    lw $v1, 0x10($s5)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A1ED0
     slti $v0, $a2, 0x47
    addu $a2, $v1, $zero
    slti $v0, $a2, 0x47
.L800A1ED0:
    bne $v0, $zero, .L800A2190
     sll $v0, $t3, 2
    addu $v0, $v0, $t3
    sll $v0, $v0, 4
    addu $v0, $v0, $t3
    sll $v0, $v0, 2
    lui $a1, %hi(D_800BE5B4)
    addiu $a1, $a1, %lo(D_800BE5B4)
    addu $a3, $v0, $a1
    lh $v1, 0x0($a3)
    lh $v0, 0x10($a3)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(split_points)
    lw $v0, %lo(split_points)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x0($v0)
    lh $v1, 0x2($a3)
    lh $v0, 0x12($a3)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(split_points)
    lw $v0, %lo(split_points)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x2($v0)
    sll $v0, $s6, 2
    addu $v0, $v0, $s6
    sll $v0, $v0, 4
    addu $v0, $v0, $s6
    sll $v0, $v0, 2
    addu $a1, $v0, $a1
    lh $v1, 0x4($a3)
    lh $a0, 0x14($a3)
    addu $a3, $zero, $zero
    lui $v0, %hi(split_points)
    lw $v0, %lo(split_points)($v0)
    addu $v1, $v1, $a0
    sra $v1, $v1, 1
    sh $v1, 0x4($v0)
    lh $v0, 0x0($a1)
    lh $v1, 0x10($a1)
    lui $a0, %hi(chase_work_ram)
    lw $a0, %lo(chase_work_ram)($a0)
    addu $v0, $v0, $v1
    lui $v1, %hi(D_80116330)
    lw $v1, %lo(D_80116330)($v1)
    sra $v0, $v0, 1
    sh $v0, 0x0($v1)
    lh $v0, 0x2($a1)
    lh $v1, 0x12($a1)
    addiu $t0, $a0, 0x108
    addu $v0, $v0, $v1
    lui $v1, %hi(D_80116330)
    lw $v1, %lo(D_80116330)($v1)
    sra $v0, $v0, 1
    sh $v0, 0x2($v1)
    lh $v0, 0x4($a1)
    lh $v1, 0x14($a1)
    addiu $a0, $a0, 0x160
    addu $v0, $v0, $v1
    lui $v1, %hi(D_80116330)
    lw $v1, %lo(D_80116330)($v1)
    sra $v0, $v0, 1
    sh $v0, 0x4($v1)
.L800A1FD0:
    addu $t4, $t0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addu $t4, $a0, $zero
    swc2 $14, 0x0($t4)
    addiu $a3, $a3, 0x1
    addiu $a0, $a0, 0x4
    slti $v0, $a3, 0x2
    bne $v0, $zero, .L800A1FD0
     addiu $t0, $t0, 0x8
    sw $fp, -0x1C($s1)
    lw $v0, 0x0($s2)
    nop
    sw $v0, -0x14($s1)
    lw $v0, 0x4($s2)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($s2)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($s2)
    nop
    sw $v0, 0x4($s1)
    lui $a1, %hi(chase_work_ram)
    lw $a1, %lo(chase_work_ram)($a1)
    nop
    lw $v0, 0x194($a1)
    nop
    sw $v0, -0x18($s1)
    lw $v0, 0x1D4($a1)
    nop
    sw $v0, -0x10($s1)
    lui $v0, %hi(split_points_xy)
    lw $v0, %lo(split_points_xy)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x8($s1)
    lui $v0, %hi(D_80116370)
    lw $v0, %lo(D_80116370)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, 0x0($s1)
    sll $v0, $a2, 2
    addiu $s1, $s1, 0x28
    lui $a0, %hi(left_wall_order)
    lw $a0, %lo(left_wall_order)($a0)
    lw $s7, 0x90($sp)
    lw $v1, 0x0($s3)
    sll $a0, $a0, 2
    addu $v0, $v0, $s7
    addu $a0, $a0, $v0
    lw $v0, 0x98($a0)
    and $v1, $v1, $t9
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sw $v1, 0x0($s3)
    lw $v1, 0x98($a0)
    and $v0, $s3, $s4
    and $v1, $v1, $t9
    or $v1, $v1, $v0
    sw $v1, 0x98($a0)
    sw $fp, -0x1C($s1)
    lw $s0, 0x98($sp)
    nop
    lw $v0, 0x0($s0)
    nop
    sw $v0, -0x14($s1)
    lw $v0, 0x4($s0)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($s0)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($s0)
    nop
    sw $v0, 0x4($s1)
    lui $v0, %hi(split_points_xy)
    lw $v0, %lo(split_points_xy)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x18($s1)
    lui $v0, %hi(D_80116370)
    lw $v0, %lo(D_80116370)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x10($s1)
    lw $v0, 0x18C($a1)
    nop
    sw $v0, -0x8($s1)
    lw $v0, 0x1CC($a1)
    addiu $s3, $s3, 0x28
    sw $v0, 0x0($s1)
    addiu $s1, $s1, 0x28
    lw $v1, 0x0($s3)
    lw $v0, 0x98($a0)
    and $v1, $v1, $t9
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sw $v1, 0x0($s3)
    and $v1, $s3, $s4
    lw $v0, 0x98($a0)
    addiu $s3, $s3, 0x28
    and $v0, $v0, $t9
    or $v0, $v0, $v1
    sw $v0, 0x98($a0)
.L800A2190:
    lw $a2, 0x1C($t8)
    lw $v0, 0x10($t8)
    nop
    slt $v0, $a2, $v0
    beq $v0, $zero, .L800A21AC
     nop
    lw $a2, 0x14($t8)
.L800A21AC:
    lw $v0, 0x18($s5)
    nop
    slt $v0, $a2, $v0
    beq $v0, $zero, .L800A21C4
     nop
    lw $a2, 0x1C($s5)
.L800A21C4:
    lw $v0, 0x10($s5)
    nop
    slt $v0, $a2, $v0
    beq $v0, $zero, .L800A21E4
     slti $v0, $a2, 0x47
    lw $a2, 0x14($s5)
    nop
    slti $v0, $a2, 0x47
.L800A21E4:
    bne $v0, $zero, .L800A2A00
     sll $v0, $t3, 2
    addu $v0, $v0, $t3
    sll $v0, $v0, 4
    addu $v0, $v0, $t3
    sll $v0, $v0, 2
    lui $a1, %hi(D_800BE5B4)
    addiu $a1, $a1, %lo(D_800BE5B4)
    addu $v0, $v0, $a1
    lh $a0, 0x8($v0)
    lh $v1, 0x18($v0)
    nop
    addu $a0, $a0, $v1
    lui $v1, %hi(split_points)
    lw $v1, %lo(split_points)($v1)
    sra $a0, $a0, 1
    sh $a0, 0x0($v1)
    lh $a0, 0xA($v0)
    lh $v1, 0x1A($v0)
    nop
    addu $a0, $a0, $v1
    lui $v1, %hi(split_points)
    lw $v1, %lo(split_points)($v1)
    sra $a0, $a0, 1
    sh $a0, 0x2($v1)
    lh $v1, 0xC($v0)
    lh $v0, 0x1C($v0)
    addu $a3, $zero, $zero
    addu $v1, $v1, $v0
    lui $v0, %hi(split_points)
    lw $v0, %lo(split_points)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x4($v0)
    sll $v0, $s6, 2
    addu $v0, $v0, $s6
    sll $v0, $v0, 4
    addu $v0, $v0, $s6
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lh $v1, 0x8($v0)
    lh $a0, 0x18($v0)
    lui $a1, %hi(chase_work_ram)
    lw $a1, %lo(chase_work_ram)($a1)
    addu $v1, $v1, $a0
    lui $a0, %hi(D_80116330)
    lw $a0, %lo(D_80116330)($a0)
    sra $v1, $v1, 1
    sh $v1, 0x0($a0)
    lh $v1, 0xA($v0)
    lh $a0, 0x1A($v0)
    addiu $t0, $a1, 0x108
    addu $v1, $v1, $a0
    lui $a0, %hi(D_80116330)
    lw $a0, %lo(D_80116330)($a0)
    sra $v1, $v1, 1
    sh $v1, 0x2($a0)
    lh $v1, 0xC($v0)
    lh $v0, 0x1C($v0)
    addiu $a0, $a1, 0x160
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80116330)
    lw $v0, %lo(D_80116330)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x4($v0)
.L800A22E4:
    addu $t4, $t0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addu $t4, $a0, $zero
    swc2 $14, 0x0($t4)
    addiu $a3, $a3, 0x1
    addiu $a0, $a0, 0x4
    slti $v0, $a3, 0x2
    bne $v0, $zero, .L800A22E4
     addiu $t0, $t0, 0x8
    sw $fp, -0x1C($s1)
    lw $v0, 0x0($s2)
    nop
    sw $v0, -0x14($s1)
    lw $v0, 0x4($s2)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($s2)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($s2)
    nop
    sw $v0, 0x4($s1)
    lui $a1, %hi(chase_work_ram)
    lw $a1, %lo(chase_work_ram)($a1)
    nop
    lw $v0, 0x198($a1)
    nop
    sw $v0, -0x18($s1)
    lw $v0, 0x1D8($a1)
    nop
    sw $v0, -0x10($s1)
    lui $v0, %hi(split_points_xy)
    lw $v0, %lo(split_points_xy)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x8($s1)
    lui $v0, %hi(D_80116370)
    lw $v0, %lo(D_80116370)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, 0x0($s1)
    sll $v0, $a2, 2
    addiu $s1, $s1, 0x28
    lui $a0, %hi(right_wall_order)
    lw $a0, %lo(right_wall_order)($a0)
    lw $s7, 0x90($sp)
    lw $v1, 0x0($s3)
    sll $a0, $a0, 2
    addu $v0, $v0, $s7
    addu $a0, $a0, $v0
    lw $v0, 0x98($a0)
    and $v1, $v1, $t9
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sw $v1, 0x0($s3)
    lw $v1, 0x98($a0)
    and $v0, $s3, $s4
    and $v1, $v1, $t9
    or $v1, $v1, $v0
    sw $v1, 0x98($a0)
    sw $fp, -0x1C($s1)
    lw $s0, 0x98($sp)
    nop
    lw $v0, 0x0($s0)
    nop
    sw $v0, -0x14($s1)
    lw $v0, 0x4($s0)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($s0)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($s0)
    nop
    sw $v0, 0x4($s1)
    lui $v0, %hi(split_points_xy)
    lw $v0, %lo(split_points_xy)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x18($s1)
    lui $v0, %hi(D_80116370)
    lw $v0, %lo(D_80116370)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x10($s1)
    lw $v0, 0x190($a1)
    nop
    sw $v0, -0x8($s1)
    lw $v0, 0x1D0($a1)
    addiu $s3, $s3, 0x28
    sw $v0, 0x0($s1)
    lw $v1, 0x0($s3)
    j .L800A29D4
     addiu $s1, $s1, 0x28
.L800A247C:
    lui $s7, %hi(unit_matrix)
    addiu $s7, $s7, %lo(unit_matrix)
    addu $t4, $s7, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    addu $t4, $s7, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $t3, $s6, -0x1
    bgez $t3, .L800A24DC
     nop
    addiu $t3, $s6, 0x4F
.L800A24DC:
    lw $a2, 0x10($t8)
    lw $v1, 0x14($t8)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A24F8
     nop
    addu $a2, $v1, $zero
.L800A24F8:
    lw $v1, 0x10($s5)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A2510
     nop
    addu $a2, $v1, $zero
.L800A2510:
    lw $v1, 0x14($s5)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A2528
     sll $v0, $t3, 2
    addu $a2, $v1, $zero
.L800A2528:
    addu $v0, $v0, $t3
    sll $v0, $v0, 4
    addu $v0, $v0, $t3
    sll $v0, $v0, 2
    lui $a1, %hi(D_800BE5B4)
    addiu $a1, $a1, %lo(D_800BE5B4)
    addu $a3, $v0, $a1
    lh $v1, 0x8($a3)
    lh $v0, 0x0($a3)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(split_points)
    lw $v0, %lo(split_points)($v0)
    sra $v1, $v1, 1
    sh $v1, 0x0($v0)
    sll $v0, $a2, 2
    lw $s0, 0x90($sp)
    lh $v1, 0xA($a3)
    lh $a0, 0x2($a3)
    addu $v0, $v0, $s0
    addiu $t1, $v0, 0x340
    addu $v1, $v1, $a0
    lui $v0, %hi(split_points)
    lw $v0, %lo(split_points)($v0)
    lui $a0, %hi(chase_work_ram)
    lw $a0, %lo(chase_work_ram)($a0)
    sra $v1, $v1, 1
    sh $v1, 0x2($v0)
    lh $v0, 0xC($a3)
    lw $s7, 0xD0($sp)
    lh $v1, 0x4($a3)
    addu $a1, $s7, $a1
    addu $v0, $v0, $v1
    lui $v1, %hi(split_points)
    lw $v1, %lo(split_points)($v1)
    sra $v0, $v0, 1
    sh $v0, 0x4($v1)
    lh $v0, 0x0($a1)
    lh $v1, 0x8($a1)
    addu $a3, $zero, $zero
    addu $v0, $v0, $v1
    lui $v1, %hi(D_80116330)
    lw $v1, %lo(D_80116330)($v1)
    sra $v0, $v0, 1
    sh $v0, 0x0($v1)
    lh $v0, 0x2($a1)
    lh $v1, 0xA($a1)
    addiu $t0, $a0, 0x108
    addu $v0, $v0, $v1
    lui $v1, %hi(D_80116330)
    lw $v1, %lo(D_80116330)($v1)
    sra $v0, $v0, 1
    sh $v0, 0x2($v1)
    lh $v0, 0x4($a1)
    lh $v1, 0xC($a1)
    addiu $a0, $a0, 0x160
    addu $v0, $v0, $v1
    lui $v1, %hi(D_80116330)
    lw $v1, %lo(D_80116330)($v1)
    sra $v0, $v0, 1
    sh $v0, 0x4($v1)
.L800A261C:
    addu $t4, $t0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addu $t4, $a0, $zero
    swc2 $14, 0x0($t4)
    addiu $a3, $a3, 0x1
    addiu $a0, $a0, 0x4
    slti $v0, $a3, 0x2
    bne $v0, $zero, .L800A261C
     addiu $t0, $t0, 0x8
    lw $s0, 0xD8($sp)
    nop
    lh $v1, 0x46($s0)
    lui $a0, %hi(road_half_pictures)
    addiu $a0, $a0, %lo(road_half_pictures)
    sll $v0, $v1, 5
    addu $a1, $v0, $a0
    lw $v0, 0x0($a1)
    nop
    sw $v0, -0x14($s1)
    lw $v0, 0x4($a1)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($a1)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x4($s1)
    lui $a3, %hi(chase_work_ram)
    lw $a3, %lo(chase_work_ram)($a3)
    nop
    lw $v0, 0x18C($a3)
    nop
    sw $v0, -0x18($s1)
    lui $v0, %hi(split_points_xy)
    lw $v0, %lo(split_points_xy)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x10($s1)
    lw $v0, 0x1CC($a3)
    nop
    sw $v0, -0x8($s1)
    lui $v0, %hi(D_80116370)
    lw $v0, %lo(D_80116370)($v0)
    nop
    lw $v0, 0x0($v0)
    sll $a2, $v1, 5
    sw $fp, -0x1C($s1)
    sw $v0, 0x0($s1)
    lw $v1, 0x0($s3)
    lw $v0, 0x0($t1)
    and $v1, $v1, $t9
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    ori $v0, $a2, 0x10
    addu $a1, $v0, $a0
    sw $v1, 0x0($s3)
    lw $v1, 0x0($t1)
    and $v0, $s3, $s4
    and $v1, $v1, $t9
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v0, 0x0($a1)
    addiu $s1, $s1, 0x28
    sw $v0, -0x14($s1)
    lw $v0, 0x4($a1)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($a1)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x4($s1)
    lui $v0, %hi(split_points_xy)
    lw $v0, %lo(split_points_xy)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x18($s1)
    lw $v0, 0x190($a3)
    nop
    sw $v0, -0x10($s1)
    lui $v0, %hi(D_80116370)
    lw $v0, %lo(D_80116370)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x8($s1)
    lw $v0, 0x1D0($a3)
    addiu $s3, $s3, 0x28
    sw $fp, -0x1C($s1)
    sw $v0, 0x0($s1)
    addiu $s1, $s1, 0x28
    lw $v1, 0x0($s3)
    lw $v0, 0x0($t1)
    and $v1, $v1, $t9
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sw $v1, 0x0($s3)
    lw $v1, 0x0($t1)
    and $v0, $s3, $s4
    and $v1, $v1, $t9
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $a2, 0x18($t8)
    lw $v1, 0x10($t8)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A27F0
     addiu $s3, $s3, 0x28
    addu $a2, $v1, $zero
.L800A27F0:
    lw $v1, 0x18($s5)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A2808
     nop
    addu $a2, $v1, $zero
.L800A2808:
    lw $v1, 0x10($s5)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A2820
     ori $s7, $zero, 0x1000
    addu $a2, $v1, $zero
.L800A2820:
    lui $a0, %hi(left_wall_order)
    lw $a0, %lo(left_wall_order)($a0)
    nop
    subu $v0, $s7, $a0
    slt $v0, $a2, $v0
    beq $v0, $zero, .L800A28E4
     sll $a0, $a0, 2
    sw $fp, -0x1C($s1)
    lw $v0, 0x0($t2)
    nop
    sw $v0, -0x14($s1)
    lw $v0, 0x4($t2)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($t2)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($t2)
    nop
    sw $v0, 0x4($s1)
    lw $v0, 0x194($a3)
    nop
    sw $v0, -0x18($s1)
    lw $v0, 0x1D4($a3)
    nop
    sw $v0, -0x10($s1)
    lw $v0, 0x18C($a3)
    nop
    sw $v0, -0x8($s1)
    lw $v0, 0x1CC($a3)
    nop
    sw $v0, 0x0($s1)
    addiu $s1, $s1, 0x28
    sll $v0, $a2, 2
    lw $s0, 0x90($sp)
    lw $v1, 0x0($s3)
    addu $v0, $v0, $s0
    addu $a0, $a0, $v0
    lw $v0, 0x98($a0)
    and $v1, $v1, $t9
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sw $v1, 0x0($s3)
    and $v1, $s3, $s4
    lw $v0, 0x98($a0)
    addiu $s3, $s3, 0x28
    and $v0, $v0, $t9
    or $v0, $v0, $v1
    sw $v0, 0x98($a0)
.L800A28E4:
    lw $a2, 0x1C($t8)
    lw $v1, 0x14($t8)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A2900
     nop
    addu $a2, $v1, $zero
.L800A2900:
    lw $v1, 0x1C($s5)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A2918
     nop
    addu $a2, $v1, $zero
.L800A2918:
    lw $v1, 0x14($s5)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A2930
     ori $s7, $zero, 0x1000
    addu $a2, $v1, $zero
.L800A2930:
    lui $a0, %hi(right_wall_order)
    lw $a0, %lo(right_wall_order)($a0)
    nop
    subu $v0, $s7, $a0
    slt $v0, $a2, $v0
    beq $v0, $zero, .L800A2A00
     sll $a0, $a0, 2
    sw $fp, -0x1C($s1)
    lw $v0, 0x0($t2)
    nop
    sw $v0, -0x14($s1)
    lw $v0, 0x4($t2)
    nop
    sw $v0, -0xC($s1)
    lw $v0, 0x8($t2)
    nop
    sw $v0, -0x4($s1)
    lw $v0, 0xC($t2)
    nop
    sw $v0, 0x4($s1)
    lui $v1, %hi(chase_work_ram)
    lw $v1, %lo(chase_work_ram)($v1)
    nop
    lw $v0, 0x198($v1)
    nop
    sw $v0, -0x18($s1)
    lw $v0, 0x1D8($v1)
    nop
    sw $v0, -0x10($s1)
    lw $v0, 0x190($v1)
    nop
    sw $v0, -0x8($s1)
    lw $v0, 0x1D0($v1)
    nop
    sw $v0, 0x0($s1)
    addiu $s1, $s1, 0x28
    sll $v0, $a2, 2
    lw $s0, 0x90($sp)
    lw $v1, 0x0($s3)
    addu $v0, $v0, $s0
.L800A29D0:
    addu $a0, $a0, $v0
.L800A29D4:
    lw $v0, 0x98($a0)
    and $v1, $v1, $t9
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sw $v1, 0x0($s3)
    and $v1, $s3, $s4
    lw $v0, 0x98($a0)
    addiu $s3, $s3, 0x28
    and $v0, $v0, $t9
    or $v0, $v0, $v1
    sw $v0, 0x98($a0)
.L800A2A00:
    lw $s7, 0xA8($sp)
    lw $s0, 0xB0($sp)
    nop
    or $v0, $s7, $s0
    beq $v0, $zero, .L800A2A24
     nop
    lw $s7, 0xA0($sp)
    nop
    sw $s7, 0xB8($sp)
.L800A2A24:
    lw $v0, 0x0($s5)
    nop
    sw $v0, 0x0($t8)
    lw $v0, 0x4($s5)
    nop
    sw $v0, 0x4($t8)
    lw $v0, 0x8($s5)
    nop
    sw $v0, 0x8($t8)
    lw $v0, 0xC($s5)
    nop
    sw $v0, 0xC($t8)
    lw $v0, 0x10($s5)
    nop
    sw $v0, 0x10($t8)
    lw $v0, 0x14($s5)
    nop
    sw $v0, 0x14($t8)
    lw $v0, 0x18($s5)
    nop
    sw $v0, 0x18($t8)
    lw $v0, 0x1C($s5)
    nop
    sw $v0, 0x1C($t8)
    lw $s0, 0xA0($sp)
.L800A2A88:
    nop
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x50
    bne $v0, $zero, .L800A0958
     sw $s0, 0xA0($sp)
    lw $s7, 0x90($sp)
    nop
    sw $s3, 0x509C($s7)
    lw $ra, 0x10C($sp)
    lw $fp, 0x108($sp)
    lw $s7, 0x104($sp)
    lw $s6, 0x100($sp)
    lw $s5, 0xFC($sp)
    lw $s4, 0xF8($sp)
    lw $s3, 0xF4($sp)
    lw $s2, 0xF0($sp)
    lw $s1, 0xEC($sp)
    lw $s0, 0xE8($sp)
    addiu $sp, $sp, 0x110
    jr $ra
     nop
