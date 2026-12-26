# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_antlion 801B1FA0 BuildWhirlsandPit
# WHAT IT DOES: Builds the mesh of the pit: 16 rings of 16 pieces.
# HOW: Each piece keeps pointers to its four corners and the drawing commands for its ground and its sand. The places in the
#      sand's texture are the corners themselves, 128 in the middle. The corners stand on 17 flat circles, 256 units apart.
# Entry: nothing. Exit: the mesh is filled and the radius is 0.
.section .text.BuildWhirlsandPit, "ax", @progbits
.globl BuildWhirlsandPit
BuildWhirlsandPit:
    addiu $sp, $sp, -0x58
    sw $s7, 0x4C($sp)
    addu $s7, $zero, $zero
    ori $t3, $zero, 0x880
    sw $s6, 0x48($sp)
    addu $s6, $zero, $zero
    sw $t3, 0x20($sp)
    ori $t3, $zero, 0x80
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sw $t3, 0x28($sp)
.L801B1FE4:
    addiu $s5, $s6, 0x4
    slti $v0, $s5, 0x40
    bne $v0, $zero, .L801B1FF8
     addu $s1, $zero, $zero
    ori $s5, $zero, 0x3F
.L801B1FF8:
    sll $t3, $s7, 7
    sw $t3, 0x10($sp)
    lw $t3, 0x28($sp)
    addu $fp, $zero, $zero
    sw $t3, 0x18($sp)
.L801B200C:
    addiu $a0, $s1, 0x1
    addu $a3, $a0, $zero
    lui $t0, %hi(whirlsand_pit)
    lw $t0, %lo(whirlsand_pit)($t0)
    lw $t3, 0x20($sp)
    sll $t1, $s1, 3
    addu $v0, $t3, $t0
    lw $t3, 0x10($sp)
    addu $a2, $v0, $fp
    addu $v1, $t3, $t0
    addu $v0, $v1, $t1
    bgez $a0, .L801B2044
     sw $v0, 0x0($a2)
    addiu $a3, $s1, 0x10
.L801B2044:
    sll $s3, $s1, 8
    sll $s4, $a0, 8
    addu $s2, $zero, $zero
    ori $t2, $zero, 0x12E
    sra $v0, $a3, 4
    sll $v0, $v0, 4
    subu $v0, $a0, $v0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    sw $v1, 0x4($a2)
    lw $t3, 0x18($sp)
    addu $a1, $a2, $zero
    addu $a0, $t3, $t0
    addu $v1, $a0, $t1
    addu $a0, $a0, $v0
    sw $v1, 0x8($a2)
    sw $a0, 0xC($a2)
    lui $t3, 0xC00
.L801B208C:
    sw $t3, 0x10($a1)
    sh $t2, 0x2A($a1)
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801B208C
     addiu $a1, $a1, 0x34
    addu $s2, $zero, $zero
    addu $s0, $a2, $zero
.L801B20AC:
    addu $a0, $s3, $zero
    lui $t3, 0xC00
    jal rsin
     sw $t3, 0x78($s0)
    mult $s6, $v0
    addu $a0, $s3, $zero
    mflo $v0
    sra $v0, $v0, 11
    addiu $v0, $v0, -0x80
    jal rcos
     sb $v0, 0x84($s0)
    mult $s6, $v0
    addu $a0, $s4, $zero
    mflo $v0
    sra $v0, $v0, 11
    addiu $v0, $v0, -0x80
    jal rsin
     sb $v0, 0x85($s0)
    mult $s6, $v0
    addu $a0, $s4, $zero
    mflo $v0
    sra $v0, $v0, 11
    addiu $v0, $v0, -0x80
    jal rcos
     sb $v0, 0x90($s0)
    mult $s6, $v0
    addu $a0, $s3, $zero
    mflo $v0
    sra $v0, $v0, 11
    addiu $v0, $v0, -0x80
    jal rsin
     sb $v0, 0x91($s0)
    mult $s5, $v0
    addu $a0, $s3, $zero
    mflo $v0
    sra $v0, $v0, 11
    addiu $v0, $v0, -0x80
    jal rcos
     sb $v0, 0x9C($s0)
    mult $s5, $v0
    addu $a0, $s4, $zero
    mflo $v0
    sra $v0, $v0, 11
    addiu $v0, $v0, -0x80
    jal rsin
     sb $v0, 0x9D($s0)
    mult $s5, $v0
    addu $a0, $s4, $zero
    mflo $v0
    sra $v0, $v0, 11
    addiu $v0, $v0, -0x80
    jal rcos
     sb $v0, 0xA8($s0)
    mult $s5, $v0
    addiu $s2, $s2, 0x1
    ori $v0, $zero, 0xAC
    sh $v0, 0x92($s0)
    ori $v0, $zero, 0x3FF0
    sh $v0, 0x86($s0)
    mflo $v0
    sra $v0, $v0, 11
    addiu $v0, $v0, -0x80
    sb $v0, 0xA9($s0)
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L801B20AC
     addiu $s0, $s0, 0x34
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B200C
     addiu $fp, $fp, 0x148
    addiu $s6, $s6, 0x4
    lw $t3, 0x20($sp)
    addiu $s7, $s7, 0x1
    addiu $t3, $t3, 0x1480
    sw $t3, 0x20($sp)
    lw $t3, 0x28($sp)
    slti $v0, $s7, 0x10
    addiu $t3, $t3, 0x80
    bne $v0, $zero, .L801B1FE4
     sw $t3, 0x28($sp)
    addu $s7, $zero, $zero
.L801B21F0:
    slti $v0, $s7, 0x10
    beq $v0, $zero, .L801B2200
     ori $s2, $zero, 0xFC0
    sll $s2, $s7, 8
.L801B2200:
    addu $s1, $zero, $zero
    sll $s0, $s7, 7
.L801B2208:
    sll $s3, $s1, 8
    jal rsin
     addu $a0, $s3, $zero
    mult $s2, $v0
    lui $v1, %hi(whirlsand_pit)
    lw $v1, %lo(whirlsand_pit)($v1)
    addu $a0, $s3, $zero
    addu $v1, $v1, $s0
    sh $zero, 0x2($v1)
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0x0($v1)
    subu $v1, $zero, $s2
    mult $v1, $v0
    lui $a0, %hi(whirlsand_pit)
    lw $a0, %lo(whirlsand_pit)($a0)
    addiu $s1, $s1, 0x1
    addu $v1, $a0, $s0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x4($v1)
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B2208
     addiu $s0, $s0, 0x8
    lui $v0, 0x3C80
    ori $v0, $v0, 0x8080
    sll $v1, $s7, 2
    addu $v1, $v1, $a0
    lui $at, 0x1
    addu $at, $v1, $at
    sw $v0, 0x5080($at)
    addiu $s7, $s7, 0x1
    slti $v0, $s7, 0x11
    bne $v0, $zero, .L801B21F0
     nop
    lui $at, %hi(whirlsand_radius)
    sw $zero, %lo(whirlsand_radius)($at)
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_antlion 801B22D4 SetWhirlsandPit
# WHAT IT DOES: Gives the rings of the pit their heights and their light.
# HOW: The height is largest in the middle and goes to 0 at the edge along a soft curve. The light goes the same
#      way from one value to the other, by as much as the pit is deep.
# Entry: the depth of the middle, up to 1000; the light of the middle and of the edge. Exit: nothing.
.section .text.SetWhirlsandPit, "ax", @progbits
.globl SetWhirlsandPit
SetWhirlsandPit:
    addiu $sp, $sp, -0x30
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $v0, 0x1062
    ori $v0, $v0, 0x4DD3
    sll $v1, $s2, 12
    mult $v1, $v0
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a2, $zero
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s5, 0x24($sp)
    ori $s5, $zero, 0x1000
    sra $v1, $v1, 31
    sw $ra, 0x28($sp)
    sw $s3, 0x1C($sp)
    mfhi $v0
    sra $v0, $v0, 6
    subu $s3, $v0, $v1
    lui $v1, 0x8888
.L801B232C:
    ori $v1, $v1, 0x8889
    sll $v0, $s0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x3FF
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 3
    sra $v0, $v0, 31
    jal EaseWhirlsandShare
     subu $a0, $a0, $v0
    addu $a1, $v0, $zero
    subu $v0, $s5, $a1
    mult $s2, $v0
    addu $a0, $zero, $zero
    lui $a3, %hi(whirlsand_pit)
    lw $a3, %lo(whirlsand_pit)($a3)
    sll $v1, $s0, 7
    mflo $v0
    sra $a2, $v0, 12
.L801B2378:
    addu $v0, $a3, $v1
    sh $a2, 0x2($v0)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x10
    bne $v0, $zero, .L801B2378
     addiu $v1, $v1, 0x8
    mult $s3, $a1
    mflo $v0
    subu $v1, $s4, $s1
    sra $v0, $v0, 12
    mult $v1, $v0
    sll $a1, $s0, 2
    addiu $s0, $s0, 0x1
    lui $v0, %hi(whirlsand_pit)
    lw $v0, %lo(whirlsand_pit)($v0)
    lui $a0, 0x3C00
    addu $a1, $a1, $v0
    mflo $v1
    sra $v1, $v1, 12
    addu $v1, $s1, $v1
    sll $v0, $v1, 8
    or $v0, $v0, $a0
    or $v0, $v1, $v0
    sll $v1, $v1, 16
    or $v0, $v0, $v1
    lui $at, 0x1
    addu $at, $a1, $at
    sw $v0, 0x5080($at)
    slti $v0, $s0, 0x10
    bne $v0, $zero, .L801B232C
     lui $v1, 0x8888
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_antlion 801B241C DrawWhirlsandGround
# WHAT IT DOES: Draws the pit with the picture of the stage's ground.
# HOW: The mesh is stretched by the radius. Each piece takes its place in the picture from its own corners, times the
#      radius, and the light of its two rings.
# Entry: the matrix of the pit. Exit: the other set of drawing commands is next.
.section .text.DrawWhirlsandGround, "ax", @progbits
.globl DrawWhirlsandGround
DrawWhirlsandGround:
    lui $v1, %hi(whirlsand_ground_work)
    lw $v1, %lo(whirlsand_ground_work)($v1)
    lui $v0, %hi(whirlsand_radius)
    lw $v0, %lo(whirlsand_radius)($v0)
    addiu $sp, $sp, -0x50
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
    sw $v0, 0x4C($v1)
    sw $v0, 0x48($v1)
    sw $v0, 0x44($v1)
    lw $v0, 0x0($a0)
    lw $a1, 0x4($a0)
    lw $a2, 0x8($a0)
    lw $a3, 0xC($a0)
    sw $v0, 0x24($v1)
    sw $a1, 0x28($v1)
    sw $a2, 0x2C($v1)
    sw $a3, 0x30($v1)
    lw $v0, 0x10($a0)
    lw $a1, 0x14($a0)
    lw $a2, 0x18($a0)
    lw $a3, 0x1C($a0)
    sw $v0, 0x34($v1)
    sw $a1, 0x38($v1)
    sw $a2, 0x3C($v1)
    sw $a3, 0x40($v1)
    lui $a1, %hi(whirlsand_ground_work)
    lw $a1, %lo(whirlsand_ground_work)($a1)
    nop
    addiu $a0, $a1, 0x24
    jal ScaleMatrix
     addiu $a1, $a1, 0x44
    lui $a0, %hi(whirlsand_ground_work)
    lw $a0, %lo(whirlsand_ground_work)($a0)
    ori $s7, $zero, 0x880
    jal SetRotMatrix
     addiu $a0, $a0, 0x24
    lui $a0, %hi(whirlsand_ground_work)
    lw $a0, %lo(whirlsand_ground_work)($a0)
    addu $s2, $zero, $zero
    jal SetTransMatrix
     addiu $a0, $a0, 0x24
.L801B24E4:
    addiu $s4, $s2, 0x4
    slti $v0, $s4, 0x40
    bne $v0, $zero, .L801B24F8
     addu $s5, $zero, $zero
    ori $s4, $zero, 0x3F
.L801B24F8:
    addu $fp, $s2, $zero
    ori $s3, $zero, 0x100
    addu $s6, $zero, $zero
.L801B2504:
    lui $v0, %hi(whirlsand_pit)
    lw $v0, %lo(whirlsand_pit)($v0)
    lui $v1, %hi(whirlsand_ground_side)
    lw $v1, %lo(whirlsand_ground_side)($v1)
    addu $v0, $s7, $v0
    addu $s1, $v0, $s6
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v0, $v0, 0x10
    addu $v0, $s1, $v0
    addiu $v1, $v0, 0x8
    sw $v1, 0x10($sp)
    addiu $v1, $v0, 0x14
    sw $v1, 0x14($sp)
    addiu $v1, $v0, 0x20
    sw $v1, 0x18($sp)
    lui $v1, %hi(whirlsand_ground_work)
    lw $v1, %lo(whirlsand_ground_work)($v1)
    addiu $v0, $v0, 0x2C
    sw $v0, 0x1C($sp)
    addiu $v0, $v1, 0x1C
    addiu $v1, $v1, 0x20
    sw $v0, 0x20($sp)
    sw $v1, 0x24($sp)
    lw $a0, 0x0($s1)
    lw $a1, 0x4($s1)
    lw $a2, 0x8($s1)
    lw $a3, 0xC($s1)
    jal RotAverage4
     nop
    lui $v1, %hi(whirlsand_ground_work)
    lw $v1, %lo(whirlsand_ground_work)($v1)
    nop
    sw $v0, 0x18($v1)
    lw $v0, 0x20($v1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B28A0
     addiu $s6, $s6, 0x148
    sll $s0, $s5, 8
    jal rsin
     addu $a0, $s0, $zero
    mult $s2, $v0
    mflo $v0
    lui $v1, %hi(whirlsand_radius)
    lw $v1, %lo(whirlsand_radius)($v1)
    sra $v0, $v0, 12
    mult $v0, $v1
    lui $v0, %hi(whirlsand_ground_side)
    lw $v0, %lo(whirlsand_ground_side)($v0)
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $s1, $v1
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x40
    jal rcos
     sb $v0, 0x1C($v1)
    mult $s2, $v0
    mflo $v0
    lui $v1, %hi(whirlsand_radius)
    lw $v1, %lo(whirlsand_radius)($v1)
    sra $v0, $v0, 11
    mult $v0, $v1
    lui $v0, %hi(whirlsand_ground_side)
    lw $v0, %lo(whirlsand_ground_side)($v0)
    addu $a0, $s3, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $s1, $v1
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x80
    jal rsin
     sb $v0, 0x1D($v1)
    mult $s2, $v0
    mflo $v0
    lui $v1, %hi(whirlsand_radius)
    lw $v1, %lo(whirlsand_radius)($v1)
    sra $v0, $v0, 12
    mult $v0, $v1
    lui $v0, %hi(whirlsand_ground_side)
    lw $v0, %lo(whirlsand_ground_side)($v0)
    addu $a0, $s3, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $s1, $v1
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x40
    jal rcos
     sb $v0, 0x28($v1)
    mult $s2, $v0
    mflo $v0
    lui $v1, %hi(whirlsand_radius)
    lw $v1, %lo(whirlsand_radius)($v1)
    sra $v0, $v0, 11
    mult $v0, $v1
    lui $v0, %hi(whirlsand_ground_side)
    lw $v0, %lo(whirlsand_ground_side)($v0)
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $s1, $v1
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x80
    jal rsin
     sb $v0, 0x29($v1)
    mult $s4, $v0
    mflo $v0
    lui $v1, %hi(whirlsand_radius)
    lw $v1, %lo(whirlsand_radius)($v1)
    sra $v0, $v0, 12
    mult $v0, $v1
    lui $v0, %hi(whirlsand_ground_side)
    lw $v0, %lo(whirlsand_ground_side)($v0)
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $s1, $v1
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x40
    jal rcos
     sb $v0, 0x34($v1)
    mult $s4, $v0
    mflo $v0
    lui $v1, %hi(whirlsand_radius)
    lw $v1, %lo(whirlsand_radius)($v1)
    sra $v0, $v0, 11
    mult $v0, $v1
    lui $v0, %hi(whirlsand_ground_side)
    lw $v0, %lo(whirlsand_ground_side)($v0)
    addu $a0, $s3, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $s1, $v1
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x80
    jal rsin
     sb $v0, 0x35($v1)
    mult $s4, $v0
    mflo $v0
    lui $v1, %hi(whirlsand_radius)
    lw $v1, %lo(whirlsand_radius)($v1)
    sra $v0, $v0, 12
    mult $v0, $v1
    lui $v0, %hi(whirlsand_ground_side)
    lw $v0, %lo(whirlsand_ground_side)($v0)
    addu $a0, $s3, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $s1, $v1
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x40
    jal rcos
     sb $v0, 0x40($v1)
    mult $s4, $v0
    mflo $v0
    lui $v1, %hi(whirlsand_radius)
    lw $v1, %lo(whirlsand_radius)($v1)
    sra $v0, $v0, 11
    mult $v0, $v1
    lui $v0, %hi(whirlsand_ground_side)
    lw $v0, %lo(whirlsand_ground_side)($v0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $s1, $v1
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x80
    sb $v0, 0x41($v1)
    lui $v0, %hi(whirlsand_ground_side)
    lw $v0, %lo(whirlsand_ground_side)($v0)
    lui $a0, %hi(whirlsand_pit)
    lw $a0, %lo(whirlsand_pit)($a0)
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a0, $fp, $a0
    lui $at, 0x1
    addu $at, $a0, $at
    lw $v0, 0x5080($at)
    addu $v1, $a1, $s1
    sw $v0, 0x20($v1)
    sw $v0, 0x14($v1)
    lui $at, 0x1
    addu $at, $a0, $at
    lw $v0, 0x5084($at)
    addiu $a1, $a1, 0x10
    sw $v0, 0x38($v1)
    sw $v0, 0x2C($v1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s1, $a1
    jal AddPrim
     addiu $a0, $a0, 0x4078
.L801B28A0:
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x10
    bne $v0, $zero, .L801B2504
     addiu $s3, $s3, 0x100
    addiu $s2, $s2, 0x4
    slti $v0, $s2, 0x40
    bne $v0, $zero, .L801B24E4
     addiu $s7, $s7, 0x1480
    lui $v0, %hi(whirlsand_ground_side)
    lw $v0, %lo(whirlsand_ground_side)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(whirlsand_ground_side)
    sw $v0, %lo(whirlsand_ground_side)($at)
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

# @routine m_antlion 801B290C RunWhirlsandPit
# WHAT IT DOES: Runs the pit's mesh: opens the pit, keeps it open and closes it again.
# HOW: The first frame makes the ground's picture and the mesh. The radius grows evenly; the depth follows it along a soft curve
#      while the pit opens. The deeper it is, the darker is its middle.
# Entry: nothing; the running task counts the frames. Exit: the radius and the rings are set.
.section .text.RunWhirlsandPit, "ax", @progbits
.globl RunWhirlsandPit
RunWhirlsandPit:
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
    bne $v1, $zero, .L801B2958
     addu $a0, $v1, $zero
    jal TakeWhirlsandGround
     nop
    jal BuildWhirlsandPit
     nop
    j .L801B2A58
     nop
.L801B2958:
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801B298C
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $a0, 12
    mult $v1, $v0
    ori $a1, $zero, 0x3FF
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    j .L801B29E8
     subu $v0, $v0, $v1
.L801B298C:
    addiu $a0, $a0, -0x1E
    slti $v0, $a0, 0x3C
    beq $v0, $zero, .L801B29AC
     ori $v0, $zero, 0x1000
    lui $at, %hi(whirlsand_radius)
    sw $v0, %lo(whirlsand_radius)($at)
    j .L801B2A44
     nop
.L801B29AC:
    addiu $a0, $v1, -0x5A
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801B2A38
     lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    ori $v0, $zero, 0x1E
    subu $v0, $v0, $a0
    sll $v0, $v0, 12
    mult $v0, $v1
    addu $a1, $zero, $zero
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    sra $v0, $v0, 31
    subu $v0, $v1, $v0
.L801B29E8:
    lui $at, %hi(whirlsand_radius)
    sw $v0, %lo(whirlsand_radius)($at)
    jal EaseWhirlsandShare
     addu $a0, $v0, $zero
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    sra $a0, $a0, 12
    sll $a1, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 4
    subu $a1, $zero, $a1
    sra $a1, $a1, 12
    addiu $a1, $a1, 0x80
    jal SetWhirlsandPit
     ori $a2, $zero, 0x80
    j .L801B2A44
     nop
.L801B2A38:
    addiu $v0, $zero, -0x1
    j .L801B2A68
     sh $v0, 0x0($s0)
.L801B2A44:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2A68
     nop
.L801B2A58:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B2A68:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_antlion 801B2A7C RunWhirlsandGround
# WHAT IT DOES: Draws the pit's ground for 120 frames.
# HOW: Hands over the pit's matrix.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunWhirlsandGround, "ax", @progbits
.globl RunWhirlsandGround
RunWhirlsandGround:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x78
    beq $v0, $zero, .L801B2ACC
     addiu $v0, $zero, -0x1
    lui $a0, %hi(whirlsand_view)
    addiu $a0, $a0, %lo(whirlsand_view)
    jal DrawWhirlsandGround
     nop
    j .L801B2AD4
     nop
.L801B2ACC:
    j .L801B2AF8
     sh $v0, 0x0($s0)
.L801B2AD4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2AF8
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B2AF8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_antlion 801B2B0C DrawWhirlsandSand
# WHAT IT DOES: Draws one layer of sand over the pit.
# HOW: The same mesh as the ground's, stretched by the radius, with the sand's texture and the rings' light mixed with black.
# Entry: the matrix, how far the light goes to black (0x1000 is all). Exit: the next of four sets of drawing commands is next.
.section .text.DrawWhirlsandSand, "ax", @progbits
.globl DrawWhirlsandSand
DrawWhirlsandSand:
    lui $v1, %hi(whirlsand_sand_work)
    lw $v1, %lo(whirlsand_sand_work)($v1)
    lui $v0, %hi(whirlsand_radius)
    lw $v0, %lo(whirlsand_radius)($v0)
    addiu $sp, $sp, -0x50
    sw $s6, 0x40($sp)
    addu $s6, $a1, $zero
    sw $s3, 0x34($sp)
    addu $s3, $zero, $zero
    sw $ra, 0x48($sp)
    sw $s7, 0x44($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sw $v0, 0x4C($v1)
    sw $v0, 0x48($v1)
    sw $v0, 0x44($v1)
    lw $v0, 0x0($a0)
    lw $a1, 0x4($a0)
    lw $a2, 0x8($a0)
    lw $a3, 0xC($a0)
    sw $v0, 0x24($v1)
    sw $a1, 0x28($v1)
    sw $a2, 0x2C($v1)
    sw $a3, 0x30($v1)
    lw $v0, 0x10($a0)
    lw $a1, 0x14($a0)
    lw $a2, 0x18($a0)
    lw $a3, 0x1C($a0)
    sw $v0, 0x34($v1)
    sw $a1, 0x38($v1)
    sw $a2, 0x3C($v1)
    sw $a3, 0x40($v1)
    lui $a1, %hi(whirlsand_sand_work)
    lw $a1, %lo(whirlsand_sand_work)($a1)
    ori $s5, $zero, 0x880
    addiu $a0, $a1, 0x24
    jal ScaleMatrix
     addiu $a1, $a1, 0x44
    lui $a0, %hi(whirlsand_sand_work)
    lw $a0, %lo(whirlsand_sand_work)($a0)
    lui $s4, 0x1
    jal SetRotMatrix
     addiu $a0, $a0, 0x24
    lui $a0, %hi(whirlsand_sand_work)
    lw $a0, %lo(whirlsand_sand_work)($a0)
    ori $s4, $s4, 0x5080
    jal SetTransMatrix
     addiu $a0, $a0, 0x24
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x40
    jal ChangeTexturePage
     addiu $a0, $a0, 0x4078
.L801B2BEC:
    addu $s2, $zero, $zero
    sll $s7, $s3, 2
    addu $s1, $zero, $zero
.L801B2BF8:
    lui $v0, %hi(whirlsand_pit)
    lw $v0, %lo(whirlsand_pit)($v0)
    lui $v1, %hi(whirlsand_sand_side)
    lw $v1, %lo(whirlsand_sand_side)($v1)
    addu $v0, $s5, $v0
    addu $s0, $v0, $s1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v0, $v0, 0x78
    addu $v0, $s0, $v0
    addiu $v1, $v0, 0x8
    sw $v1, 0x10($sp)
    addiu $v1, $v0, 0x14
    sw $v1, 0x14($sp)
    addiu $v1, $v0, 0x20
    sw $v1, 0x18($sp)
    lui $v1, %hi(whirlsand_sand_work)
    lw $v1, %lo(whirlsand_sand_work)($v1)
    addiu $v0, $v0, 0x2C
    sw $v0, 0x1C($sp)
    addiu $v0, $v1, 0x1C
    addiu $v1, $v1, 0x20
    sw $v0, 0x20($sp)
    sw $v1, 0x24($sp)
    lw $a0, 0x0($s0)
    lw $a1, 0x4($s0)
    lw $a2, 0x8($s0)
    lw $a3, 0xC($s0)
    jal RotAverage4
     nop
    lui $v1, %hi(whirlsand_sand_work)
    lw $v1, %lo(whirlsand_sand_work)($v1)
    nop
    sw $v0, 0x18($v1)
    lw $v0, 0x20($v1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B2D88
     addiu $s1, $s1, 0x148
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a1, $s6, $zero
    lui $a0, %hi(whirlsand_pit)
    lw $a0, %lo(whirlsand_pit)($a0)
    lui $a2, %hi(whirlsand_sand_work)
    lw $a2, %lo(whirlsand_sand_work)($a2)
    addu $a0, $s4, $a0
    jal DpqColor
     addiu $a2, $a2, 0x54
    lui $a3, 0x1
    ori $a3, $a3, 0x5084
    addu $a1, $s6, $zero
    lui $v1, %hi(whirlsand_sand_work)
    lw $v1, %lo(whirlsand_sand_work)($v1)
    ori $v0, $zero, 0x3E
    sb $v0, 0x57($v1)
    lui $a0, %hi(whirlsand_sand_work)
    lw $a0, %lo(whirlsand_sand_work)($a0)
    lui $v1, %hi(whirlsand_sand_side)
    lw $v1, %lo(whirlsand_sand_side)($v1)
    addiu $a2, $a0, 0x54
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lw $v1, 0x54($a0)
    addu $v0, $v0, $s0
    sw $v1, 0x88($v0)
    sw $v1, 0x7C($v0)
    lui $a0, %hi(whirlsand_pit)
    lw $a0, %lo(whirlsand_pit)($a0)
    addu $a3, $s7, $a3
    jal DpqColor
     addu $a0, $a3, $a0
    lui $v0, %hi(whirlsand_sand_side)
    lw $v0, %lo(whirlsand_sand_side)($v0)
    nop
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v0
    lui $v0, %hi(whirlsand_sand_work)
    lw $v0, %lo(whirlsand_sand_work)($v0)
    sll $a1, $a1, 2
    lw $v1, 0x54($v0)
    addu $v0, $a1, $s0
    addiu $a1, $a1, 0x78
    sw $v1, 0xA0($v0)
    sw $v1, 0x94($v0)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $a1
    jal AddPrim
     addiu $a0, $a0, 0x4078
.L801B2D88:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x10
    bne $v0, $zero, .L801B2BF8
     nop
    addiu $s5, $s5, 0x1480
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x10
    bne $v0, $zero, .L801B2BEC
     addiu $s4, $s4, 0x4
    lui $v0, %hi(whirlsand_sand_side)
    lw $v0, %lo(whirlsand_sand_side)($v0)
    nop
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x3
    lui $at, %hi(whirlsand_sand_side)
    sw $v0, %lo(whirlsand_sand_side)($at)
    lw $ra, 0x48($sp)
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

# @routine m_antlion 801B2DF8 RunWhirlsandSand
# WHAT IT DOES: Draws the two layers of turning sand.
# HOW: Both turn, one twice as fast as the other. They get lighter as the pit opens and darker as it closes, down to black.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunWhirlsandSand, "ax", @progbits
.globl RunWhirlsandSand
RunWhirlsandSand:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B2E68
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    ori $v1, $zero, 0x1000
    j .L801B2EB8
     subu $s0, $v1, $v0
.L801B2E68:
    addiu $v1, $v1, -0x1E
    slti $v0, $v1, 0x3C
    bne $v0, $zero, .L801B2EB8
     addu $s0, $zero, $zero
    addiu $v1, $v1, -0x3C
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B2EAC
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    j .L801B2EB8
     subu $s0, $v0, $v1
.L801B2EAC:
    addiu $v0, $zero, -0x1
    j .L801B2F90
     sh $v0, 0x0($s3)
.L801B2EB8:
    lui $a0, %hi(whirlsand_sand_turn_a)
    addiu $a0, $a0, %lo(whirlsand_sand_turn_a)
    addiu $s1, $sp, 0x18
    jal RotMatrix
     addu $a1, $s1, $zero
    lui $s2, %hi(whirlsand_view)
    addiu $s2, $s2, %lo(whirlsand_view)
    addu $a0, $s2, $zero
    addu $a1, $s1, $zero
    addu $a2, $s1, $zero
    sw $zero, 0x34($sp)
    sw $zero, 0x30($sp)
    jal CompMatrix
     sw $zero, 0x2C($sp)
    addu $a0, $s1, $zero
    addiu $s0, $s0, -0x1000
    sll $s0, $s0, 11
    sra $s0, $s0, 12
    addiu $s0, $s0, 0x1000
    jal DrawWhirlsandSand
     addu $a1, $s0, $zero
    lui $a0, %hi(whirlsand_sand_turn_b)
    addiu $a0, $a0, %lo(whirlsand_sand_turn_b)
    lui $v0, %hi(D_801E402A)
    lhu $v0, %lo(D_801E402A)($v0)
    nop
    addiu $v0, $v0, 0x100
    lui $at, %hi(D_801E402A)
    sh $v0, %lo(D_801E402A)($at)
    jal RotMatrix
     addu $a1, $s1, $zero
    addu $a0, $s2, $zero
    addu $a1, $s1, $zero
    addu $a2, $s1, $zero
    sw $zero, 0x34($sp)
    sw $zero, 0x30($sp)
    jal CompMatrix
     sw $zero, 0x2C($sp)
    addu $a0, $s1, $zero
    jal DrawWhirlsandSand
     addu $a1, $s0, $zero
    lui $v0, %hi(D_801E4032)
    lhu $v0, %lo(D_801E4032)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $v0, $v0, 0x80
    lui $at, %hi(D_801E4032)
    sh $v0, %lo(D_801E4032)($at)
    bne $v1, $zero, .L801B2F90
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B2F90:
    lw $ra, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_antlion 801B2FB0 GetWhirlsandDepth
# WHAT IT DOES: Tells how high the sand stands at a place.
# HOW: The distance from the pit's middle, divided by the radius, gives the ring and the part of the way to the next one. The height is mixed from
#      the two rings.
# Entry: the place; only x and z are used. Exit: the height, 0 outside the pit or when there is none.
.section .text.GetWhirlsandDepth, "ax", @progbits
.globl GetWhirlsandDepth
GetWhirlsandDepth:
    lui $v0, %hi(whirlsand_radius)
    lw $v0, %lo(whirlsand_radius)($v0)
    addiu $sp, $sp, -0x18
    beq $v0, $zero, .L801B30B0
     sw $ra, 0x10($sp)
    lh $v0, 0x0($a0)
    nop
    mult $v0, $v0
    lui $v1, %hi(D_801E3F28)
    lw $v1, %lo(D_801E3F28)($v1)
    lh $v0, 0x4($a0)
    mflo $a1
    subu $v0, $v0, $v1
    nop
    mult $v0, $v0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    bgez $v0, .L801B3004
     nop
    addiu $v0, $v0, 0x3F
.L801B3004:
    sra $v0, $v0, 6
    lui $v1, %hi(whirlsand_radius)
    lw $v1, %lo(whirlsand_radius)($v1)
    sll $v0, $v0, 12
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B3024
     nop
    break 7
.L801B3024:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B303C
     lui $at, 0x8000
    bne $v0, $at, .L801B303C
     nop
    break 6
.L801B303C:
    mflo $a0
    nop
    bgez $a0, .L801B3050
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B3050:
    sra $a1, $v0, 2
    slti $v0, $a1, 0x10
    beq $v0, $zero, .L801B30B0
     sll $v0, $a1, 2
    subu $v0, $a0, $v0
    sll $a2, $v0, 12
    sll $v1, $a1, 7
    addiu $v0, $a1, 0x1
    lui $a0, %hi(whirlsand_pit)
    lw $a0, %lo(whirlsand_pit)($a0)
    sll $v0, $v0, 7
    addu $v1, $a0, $v1
    addu $a0, $a0, $v0
    lh $a1, 0x2($v1)
    lh $v0, 0x2($a0)
    bgez $a2, .L801B3098
     subu $v0, $v0, $a1
    addiu $a2, $a2, 0x3
.L801B3098:
    sra $v1, $a2, 2
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    j .L801B30B4
     addu $v0, $a1, $v0
.L801B30B0:
    addu $v0, $zero, $zero
.L801B30B4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
