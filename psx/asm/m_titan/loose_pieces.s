# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_titan 801B0830 DrawTitanGroundPieces
# WHAT IT DOES: Draws the textured triangles of the broken ground as loose pieces.
# HOW: Takes each triangle apart into its middle and its corners seen from there. The piece's own turn and way are put on it, and the matrix of the
#      view over both. A piece that would sink below the ground is held there and loses its speed. It is drawn half clear and faded once its fade
#      reaches 0x800, and not at all from 0x1000 on.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets, the matrix of the view,
#        the pieces, one for each triangle. Exit: the place behind the last packet.
.section .text.DrawTitanGroundPieces, "ax", @progbits
.globl DrawTitanGroundPieces
DrawTitanGroundPieces:
    addiu $sp, $sp, -0x80
    sw $s0, 0x58($sp)
    lui $s0, 0x1F80
    ori $s0, $s0, 0x200
    sw $s1, 0x5C($sp)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x228
    sw $s2, 0x60($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x248
    sw $s3, 0x64($sp)
    sw $ra, 0x7C($sp)
    sw $fp, 0x78($sp)
    sw $s7, 0x74($sp)
    sw $s6, 0x70($sp)
    sw $s5, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $a1, 0x20($sp)
    sw $a2, 0x28($sp)
    lw $v0, 0x0($a0)
    lw $s7, 0x94($sp)
    lw $v1, 0x0($v0)
    addiu $fp, $v0, 0x4
    addu $a1, $fp, $v1
    lh $t1, 0x0($a1)
    addiu $a1, $a1, 0x2
    sw $t1, 0x38($sp)
    lhu $v1, 0x0($a1)
    addiu $a1, $a1, 0x2
    lh $v0, 0x0($a1)
    lhu $a0, 0xC($a0)
    addu $v0, $fp, $v0
    sw $v0, 0x0($s2)
    lh $v0, 0x2($a1)
    andi $v1, $v1, 0x19F
    sw $zero, 0x30($sp)
    addu $v0, $fp, $v0
    lui $at, %hi(D_1F80024C)
    sw $v0, %lo(D_1F80024C)($at)
    lh $v0, 0x4($a1)
    or $a0, $a0, $v1
    sh $a0, 0x40($sp)
    addu $v0, $fp, $v0
    lui $at, %hi(D_1F800250)
    sw $v0, %lo(D_1F800250)($at)
    blez $t1, .L801B0E2C
     addu $s3, $a3, $zero
    lui $t0, 0x5555
    ori $t0, $t0, 0x5556
    sw $t0, 0x48($sp)
    addiu $s4, $a1, 0x6
    addiu $s6, $s7, 0xE
    addiu $s5, $s3, 0x7
.L801B0904:
    lw $v0, 0x0($s2)
    lw $a0, 0x8($s2)
    lh $v1, 0x0($v0)
    lw $v0, 0x4($s2)
    lw $t1, 0x48($sp)
    lh $v0, 0x0($v0)
    lh $a0, 0x0($a0)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $t1
    sra $v1, $v1, 31
    lw $a0, 0x0($s2)
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x20($s0)
    lh $v1, 0x2($a0)
    lw $v0, 0x4($s2)
    lw $a0, 0x8($s2)
    lh $v0, 0x2($v0)
    lh $a0, 0x2($a0)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $t1
    sra $v1, $v1, 31
    lw $a0, 0x0($s2)
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x22($s0)
    lh $v1, 0x4($a0)
    lw $v0, 0x4($s2)
    lw $a0, 0x8($s2)
    lh $v0, 0x4($v0)
    lh $a0, 0x4($a0)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $t1
    addu $a2, $zero, $zero
    addu $a1, $s2, $zero
    addu $a0, $s0, $zero
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x24($s0)
.L801B09B0:
    lw $v0, 0x0($a1)
    lhu $v1, 0x20($s0)
    lhu $v0, 0x0($v0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lw $v0, 0x0($a1)
    lhu $v1, 0x22($s0)
    lhu $v0, 0x2($v0)
    addiu $a2, $a2, 0x1
    subu $v0, $v0, $v1
    sh $v0, 0x2($a0)
    lw $v0, 0x0($a1)
    lhu $v1, 0x24($s0)
    lhu $v0, 0x4($v0)
    addiu $a1, $a1, 0x4
    subu $v0, $v0, $v1
    sh $v0, 0x4($a0)
    slti $v0, $a2, 0x3
    bne $v0, $zero, .L801B09B0
     addiu $a0, $a0, 0x8
    addiu $a0, $s7, 0x14
    jal RotMatrixYXZ
     addu $a1, $s1, $zero
    lhu $v0, 0x20($s0)
    lh $a0, -0xA($s6)
    lhu $v1, 0x22($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $a0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sw $v0, 0x14($s1)
    lh $a0, -0x8($s6)
    lhu $v0, 0x24($s0)
    addu $v1, $v1, $a0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v1, 0x18($s1)
    lh $v1, -0x6($s6)
    lw $a0, 0x18($s1)
    addu $v0, $v0, $v1
    blez $a0, .L801B0A6C
     sw $v0, 0x1C($s1)
    sh $zero, -0x2($s6)
    sh $zero, 0x0($s6)
    sw $zero, 0x18($s1)
.L801B0A6C:
    lui $a1, %hi(titan_piece_scale)
    addiu $a1, $a1, %lo(titan_piece_scale)
    jal ScaleMatrix
     addu $a0, $s1, $zero
    lw $t0, 0x90($sp)
    nop
    addu $t4, $t0, $zero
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
    addu $t4, $s1, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $s1, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s1, 0x2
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
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s1, 0x4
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
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $t0, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $v0, $s1, 0x14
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
    addu $t4, $v0, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    addu $t4, $s1, $zero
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
    addu $t4, $s1, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addu $t4, $s0, $zero
    addiu $v0, $s0, 0x8
    addu $t5, $v0, $zero
    addiu $v0, $s0, 0x10
    addu $t6, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0xA($s4)
    nop
    addu $v0, $fp, $v0
    sw $v0, 0x0($s2)
    lh $v0, 0xC($s4)
    nop
    addu $v0, $fp, $v0
    sw $v0, 0x4($s2)
    lh $v0, 0xE($s4)
    nop
    addu $v0, $fp, $v0
    sw $v0, 0x8($s2)
    addiu $v0, $sp, 0x10
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x10($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0E08
     nop
    lh $v0, 0x0($s7)
    nop
    slti $v0, $v0, 0x1000
    beq $v0, $zero, .L801B0E08
     nop
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v0, 0x700
    sw $v0, 0x0($s3)
    addiu $v0, $sp, 0x14
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    ori $v0, $zero, 0xE
    lui $a2, 0xFF00
    lw $a0, 0x14($sp)
    lw $t1, 0x28($sp)
    lw $t0, 0x20($sp)
    lw $v1, 0x0($s3)
    subu $v0, $v0, $t1
    srav $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $t0
    lw $v0, 0x0($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($s3)
    lw $v0, 0x0($a0)
    and $a1, $s3, $a1
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0x0($a0)
    addiu $v0, $s3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $s3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lw $v0, 0x2($s4)
    nop
    sw $v0, 0x5($s5)
    lhu $v0, 0x6($s4)
    nop
    sh $v0, 0xD($s5)
    lhu $t1, 0x40($sp)
    lhu $v0, 0x8($s4)
    sh $t1, 0xF($s5)
    sh $v0, 0x15($s5)
    lh $a0, 0x0($s4)
    nop
    sll $v1, $a0, 16
    sll $v0, $a0, 8
    or $v1, $v1, $v0
    lh $v0, 0x0($s7)
    or $a0, $a0, $v1
    slti $v0, $v0, 0x800
    beq $v0, $zero, .L801B0DC4
     sw $a0, 0x18($sp)
    lui $v0, 0x2400
    or $v0, $a0, $v0
    j .L801B0E00
     sw $v0, -0x3($s5)
.L801B0DC4:
    addiu $v0, $sp, 0x18
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    lhu $t0, 0x0($s7)
    nop
    addu $t4, $t0, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $s3, 0x4
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x26
    sb $v0, 0x0($s5)
.L801B0E00:
    addiu $s5, $s5, 0x20
    addiu $s3, $s3, 0x20
.L801B0E08:
    addiu $s6, $s6, 0x24
    addiu $s7, $s7, 0x24
    addiu $s4, $s4, 0x10
    lw $t1, 0x30($sp)
    lw $t0, 0x38($sp)
    addiu $t1, $t1, 0x1
    slt $v0, $t1, $t0
    bne $v0, $zero, .L801B0904
     sw $t1, 0x30($sp)
.L801B0E2C:
    addu $v0, $s3, $zero
    lw $ra, 0x7C($sp)
    lw $fp, 0x78($sp)
    lw $s7, 0x74($sp)
    lw $s6, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_titan 801B0E64 DrawTitanSlabPieces
# WHAT IT DOES: Draws the textured triangles and quads of the slab as loose pieces, once it bursts.
# HOW: As the routine before, without the ground as a floor and without a scale. The quads' middle is taken from four corners, and they are drawn
#      even when their fade is over.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets, the matrix of the view,
#        the pieces, first one for each triangle and then one for each quad. Exit: the place behind the last packet.
.section .text.DrawTitanSlabPieces, "ax", @progbits
.globl DrawTitanSlabPieces
DrawTitanSlabPieces:
    addiu $sp, $sp, -0x88
    sw $s1, 0x64($sp)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x200
    sw $s2, 0x68($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x228
    sw $s0, 0x60($sp)
    lui $s0, 0x1F80
    ori $s0, $s0, 0x248
    sw $s3, 0x6C($sp)
    addu $s3, $a3, $zero
    sw $ra, 0x84($sp)
    sw $fp, 0x80($sp)
    sw $s7, 0x7C($sp)
    sw $s6, 0x78($sp)
    sw $s5, 0x74($sp)
    sw $s4, 0x70($sp)
    sw $a1, 0x20($sp)
    sw $a2, 0x28($sp)
    lw $v0, 0x0($a0)
    lw $s6, 0x9C($sp)
    lw $t1, 0x98($sp)
    lw $v1, 0x0($v0)
    addiu $fp, $v0, 0x4
    addu $s5, $fp, $v1
    lh $t2, 0x0($s5)
    addiu $s5, $s5, 0x2
    sw $t2, 0x30($sp)
    lhu $v1, 0x0($s5)
    addiu $s5, $s5, 0x2
    lh $v0, 0x0($s5)
    lhu $a0, 0xC($a0)
    addu $v0, $fp, $v0
    sw $v0, 0x0($s0)
    lh $v0, 0x2($s5)
    andi $v1, $v1, 0x19F
    addu $v0, $fp, $v0
    lui $at, %hi(D_1F80024C)
    sw $v0, %lo(D_1F80024C)($at)
    lh $v0, 0x4($s5)
    or $a0, $a0, $v1
    sh $a0, 0x38($sp)
    addu $v0, $fp, $v0
    lui $at, %hi(D_1F800250)
    sw $v0, %lo(D_1F800250)($at)
    blez $t2, .L801B1444
     addu $a3, $zero, $zero
    lui $t0, 0x5555
    ori $t0, $t0, 0x5556
    addiu $s4, $s5, 0x6
    addiu $s7, $s3, 0x7
.L801B0F34:
    lw $v0, 0x0($s0)
    nop
    lh $v1, 0x0($v0)
    lw $v0, 0x4($s0)
    lw $a0, 0x8($s0)
    lh $v0, 0x0($v0)
    lh $a0, 0x0($a0)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $t0
    sra $v1, $v1, 31
    lw $a0, 0x0($s0)
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x20($s1)
    lh $v1, 0x2($a0)
    lw $v0, 0x4($s0)
    lw $a0, 0x8($s0)
    lh $v0, 0x2($v0)
    lh $a0, 0x2($a0)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $t0
    sra $v1, $v1, 31
    lw $a0, 0x0($s0)
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x22($s1)
    lh $v1, 0x4($a0)
    lw $v0, 0x4($s0)
    lw $a0, 0x8($s0)
    lh $v0, 0x4($v0)
    lh $a0, 0x4($a0)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $t0
    addu $a2, $zero, $zero
    addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x24($s1)
.L801B0FE0:
    lw $v0, 0x0($a1)
    lhu $v1, 0x20($s1)
    lhu $v0, 0x0($v0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lw $v0, 0x0($a1)
    lhu $v1, 0x22($s1)
    lhu $v0, 0x2($v0)
    addiu $a2, $a2, 0x1
    subu $v0, $v0, $v1
    sh $v0, 0x2($a0)
    lw $v0, 0x0($a1)
    lhu $v1, 0x24($s1)
    lhu $v0, 0x4($v0)
    addiu $a1, $a1, 0x4
    subu $v0, $v0, $v1
    sh $v0, 0x4($a0)
    slti $v0, $a2, 0x3
    bne $v0, $zero, .L801B0FE0
     addiu $a0, $a0, 0x8
    addiu $a0, $s6, 0x14
    addu $a1, $s2, $zero
    sw $a3, 0x50($sp)
    sw $t0, 0x54($sp)
    jal RotMatrixYXZ
     sw $t1, 0x58($sp)
    lhu $v0, 0x20($s1)
    lh $a0, 0x4($s6)
    lhu $v1, 0x22($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $a0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sw $v0, 0x14($s2)
    lh $a0, 0x6($s6)
    lhu $v0, 0x24($s1)
    addu $v1, $v1, $a0
    sll $v0, $v0, 16
    sw $v1, 0x18($s2)
    lh $v1, 0x8($s6)
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    sw $v0, 0x1C($s2)
    lw $t1, 0x58($sp)
    nop
    addu $t4, $t1, $zero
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
    addu $t4, $s2, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $s2, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s2, 0x2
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
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s2, 0x4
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
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $t1, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $v0, $s2, 0x14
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
    addu $t4, $v0, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    addu $t4, $s2, $zero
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
    addu $t4, $s2, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addu $t4, $s1, $zero
    addiu $v0, $s1, 0x8
    addu $t5, $v0, $zero
    addiu $v0, $s1, 0x10
    addu $t6, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0xA($s4)
    nop
    addu $v0, $fp, $v0
    sw $v0, 0x0($s0)
    lh $v0, 0xC($s4)
    nop
    addu $v0, $fp, $v0
    sw $v0, 0x4($s0)
    lh $v0, 0xE($s4)
    nop
    addu $v0, $fp, $v0
    sw $v0, 0x8($s0)
    addiu $v0, $sp, 0x10
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lui $v1, 0x6
    lw $v0, 0x10($sp)
    lw $a3, 0x50($sp)
    lw $t0, 0x54($sp)
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B1428
     nop
    lh $v0, 0x0($s6)
    nop
    slti $v0, $v0, 0x1000
    beq $v0, $zero, .L801B1428
     nop
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v0, 0x700
    sw $v0, 0x0($s3)
    addiu $v0, $sp, 0x14
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    ori $v0, $zero, 0xE
    lui $a2, 0xFF00
    lw $a0, 0x14($sp)
    lw $t2, 0x28($sp)
    lw $v1, 0x0($s3)
    subu $v0, $v0, $t2
    srav $a0, $a0, $v0
    lw $t2, 0x20($sp)
    sll $a0, $a0, 2
    addu $a0, $a0, $t2
    lw $v0, 0x0($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($s3)
    lw $v0, 0x0($a0)
    and $a1, $s3, $a1
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0x0($a0)
    addiu $v0, $s3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $s3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lw $v0, 0x2($s4)
    nop
    sw $v0, 0x5($s7)
    lhu $v0, 0x6($s4)
    nop
    sh $v0, 0xD($s7)
    lhu $t2, 0x38($sp)
    lhu $v0, 0x8($s4)
    sh $t2, 0xF($s7)
    sh $v0, 0x15($s7)
    lh $a0, 0x0($s4)
    nop
    sll $v1, $a0, 16
    sll $v0, $a0, 8
    or $v1, $v1, $v0
    lh $v0, 0x0($s6)
    or $a0, $a0, $v1
    slti $v0, $v0, 0x800
    beq $v0, $zero, .L801B13E4
     sw $a0, 0x18($sp)
    lui $v0, 0x2400
    or $v0, $a0, $v0
    j .L801B1420
     sw $v0, -0x3($s7)
.L801B13E4:
    addiu $v0, $sp, 0x18
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    lhu $t2, 0x0($s6)
    nop
    addu $t4, $t2, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $s3, 0x4
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x26
    sb $v0, 0x0($s7)
.L801B1420:
    addiu $s7, $s7, 0x20
    addiu $s3, $s3, 0x20
.L801B1428:
    addiu $s6, $s6, 0x24
    addiu $s4, $s4, 0x10
    lw $t2, 0x30($sp)
    addiu $a3, $a3, 0x1
    slt $v0, $a3, $t2
    bne $v0, $zero, .L801B0F34
     addiu $s5, $s5, 0x10
.L801B1444:
    lh $t2, 0x0($s5)
    addiu $s5, $s5, 0x4
    sw $t2, 0x30($sp)
    lh $v0, 0x0($s5)
    nop
    addu $v0, $fp, $v0
    sw $v0, 0x0($s0)
    lh $v0, 0x2($s5)
    nop
    addu $v0, $fp, $v0
    sw $v0, 0x4($s0)
    lh $v0, 0x4($s5)
    addu $s4, $s3, $zero
    addu $v0, $fp, $v0
    sw $v0, 0x8($s0)
    lh $v0, 0x6($s5)
    addu $a3, $zero, $zero
    addu $v0, $fp, $v0
    blez $t2, .L801B19EC
     sw $v0, 0xC($s0)
    addiu $s3, $s5, 0x12
    addiu $s5, $s4, 0x7
.L801B149C:
    lw $v0, 0x0($s0)
    lw $a0, 0x4($s0)
    lh $v1, 0x0($v0)
    lh $v0, 0x0($a0)
    nop
    addu $v1, $v1, $v0
    lw $v0, 0x8($s0)
    lw $a0, 0xC($s0)
    lh $v0, 0x0($v0)
    lh $a0, 0x0($a0)
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L801B14D8
     nop
    addiu $v0, $v0, 0x3
.L801B14D8:
    sra $v0, $v0, 2
    sh $v0, 0x20($s1)
    lw $v0, 0x0($s0)
    lw $a0, 0x4($s0)
    lh $v1, 0x2($v0)
    lh $v0, 0x2($a0)
    nop
    addu $v1, $v1, $v0
    lw $v0, 0x8($s0)
    lw $a0, 0xC($s0)
    lh $v0, 0x2($v0)
    lh $a0, 0x2($a0)
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L801B151C
     nop
    addiu $v0, $v0, 0x3
.L801B151C:
    sra $v0, $v0, 2
    sh $v0, 0x22($s1)
    lw $v0, 0x0($s0)
    lw $a0, 0x4($s0)
    lh $v1, 0x4($v0)
    lh $v0, 0x4($a0)
    nop
    addu $v1, $v1, $v0
    lw $v0, 0x8($s0)
    lw $a0, 0xC($s0)
    lh $v0, 0x4($v0)
    lh $a0, 0x4($a0)
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L801B1560
     addu $a2, $zero, $zero
    addiu $v0, $v0, 0x3
.L801B1560:
    sra $v0, $v0, 2
    sh $v0, 0x24($s1)
    addu $a1, $s0, $zero
    addu $a0, $s1, $zero
.L801B1570:
    lw $v0, 0x0($a1)
    lhu $v1, 0x20($s1)
    lhu $v0, 0x0($v0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lw $v0, 0x0($a1)
    lhu $v1, 0x22($s1)
    lhu $v0, 0x2($v0)
    addiu $a2, $a2, 0x1
    subu $v0, $v0, $v1
    sh $v0, 0x2($a0)
    lw $v0, 0x0($a1)
    lhu $v1, 0x24($s1)
    lhu $v0, 0x4($v0)
    addiu $a1, $a1, 0x4
    subu $v0, $v0, $v1
    sh $v0, 0x4($a0)
    slti $v0, $a2, 0x4
    bne $v0, $zero, .L801B1570
     addiu $a0, $a0, 0x8
    addiu $a0, $s6, 0x14
    addu $a1, $s2, $zero
    sw $a3, 0x50($sp)
    jal RotMatrixYXZ
     sw $t1, 0x58($sp)
    lhu $v0, 0x20($s1)
    lh $a0, 0x4($s6)
    lhu $v1, 0x22($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $a0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sw $v0, 0x14($s2)
    lh $a0, 0x6($s6)
    lhu $v0, 0x24($s1)
    addu $v1, $v1, $a0
    sll $v0, $v0, 16
    sw $v1, 0x18($s2)
    lh $v1, 0x8($s6)
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    sw $v0, 0x1C($s2)
    lw $t1, 0x58($sp)
    nop
    addu $t4, $t1, $zero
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
    addu $t4, $s2, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $s2, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s2, 0x2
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
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s2, 0x4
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
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $t1, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $v0, $s2, 0x14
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
    addu $t4, $v0, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    addu $t4, $s2, $zero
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
    addu $t4, $s2, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addu $t4, $s1, $zero
    addiu $v0, $s1, 0x8
    addu $t5, $v0, $zero
    addiu $v0, $s1, 0x10
    addu $t6, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0x2($s3)
    nop
    addu $v0, $fp, $v0
    sw $v0, 0x0($s0)
    lh $v0, 0x4($s3)
    nop
    addu $v0, $fp, $v0
    sw $v0, 0x4($s0)
    lh $v0, 0x6($s3)
    nop
    addu $v0, $fp, $v0
    sw $v0, 0x8($s0)
    lh $v0, 0x8($s3)
    nop
    addu $v0, $fp, $v0
    sw $v0, 0xC($s0)
    addiu $v0, $sp, 0x10
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lui $v1, 0x6
    lw $v0, 0x10($sp)
    lw $a3, 0x50($sp)
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B19D4
     addiu $v0, $s4, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s4, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $s4, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    addiu $v0, $s1, 0x18
    addu $t4, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $s4, 0x20
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $sp, 0x14
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lui $a1, 0xFF
    lui $v1, 0x900
    ori $v0, $zero, 0xE
    sw $v1, 0x0($s4)
    lw $t2, 0x28($sp)
    lw $a0, 0x14($sp)
    subu $v0, $v0, $t2
    srav $a0, $a0, $v0
    lw $t2, 0x20($sp)
    sll $a0, $a0, 2
    addu $a0, $a0, $t2
    lw $v0, 0x0($a0)
    ori $a1, $a1, 0xFFFF
    and $v0, $v0, $a1
    or $v0, $v0, $v1
    sw $v0, 0x0($s4)
    lui $v0, 0xFF00
    lw $v1, 0x0($a0)
    and $a1, $s4, $a1
    and $v1, $v1, $v0
    or $v1, $v1, $a1
    sw $v1, 0x0($a0)
    lw $v0, -0xA($s3)
    nop
    sw $v0, 0x5($s5)
    lhu $v0, -0x6($s3)
    nop
    sh $v0, 0xD($s5)
    lhu $v0, -0x4($s3)
    nop
    sh $v0, 0x15($s5)
    lhu $t2, 0x38($sp)
    lhu $v0, -0x2($s3)
    sh $t2, 0xF($s5)
    sh $v0, 0x1D($s5)
    lbu $a0, 0x0($s3)
    nop
    sll $v1, $a0, 16
    sll $v0, $a0, 8
    or $v1, $v1, $v0
    lh $v0, 0x0($s6)
    or $v1, $v1, $a0
    slti $v0, $v0, 0x800
    beq $v0, $zero, .L801B1990
     sw $v1, 0x18($sp)
    lui $v0, 0x2C00
    or $v0, $v1, $v0
    j .L801B19CC
     sw $v0, -0x3($s5)
.L801B1990:
    addiu $v0, $sp, 0x18
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    lhu $t2, 0x0($s6)
    nop
    addu $t4, $t2, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $s4, 0x4
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x2E
    sb $v0, 0x0($s5)
.L801B19CC:
    addiu $s5, $s5, 0x28
    addiu $s4, $s4, 0x28
.L801B19D4:
    addiu $s3, $s3, 0x14
    lw $t2, 0x30($sp)
    addiu $a3, $a3, 0x1
    slt $v0, $a3, $t2
    bne $v0, $zero, .L801B149C
     addiu $s6, $s6, 0x24
.L801B19EC:
    addu $v0, $s4, $zero
    lw $ra, 0x84($sp)
    lw $fp, 0x80($sp)
    lw $s7, 0x7C($sp)
    lw $s6, 0x78($sp)
    lw $s5, 0x74($sp)
    lw $s4, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_titan 801B4CC4 PrepareTitanGroundPieces
# WHAT IT DOES: Gets the pieces of the ground ready.
# HOW: Each piece begins in its place, solid and not turned. It will fly off along the normal of its triangle, as the triangle stands when the
#      ground bulges. The normal is halved until the library can take it. The three turns get random speeds.
# Entry: nothing. Exit: the pieces of the ground.
.section .text.PrepareTitanGroundPieces, "ax", @progbits
.globl PrepareTitanGroundPieces
PrepareTitanGroundPieces:
    addiu $sp, $sp, -0x40
    lui $v1, %hi(titan_ground_mesh)
    addiu $v1, $v1, %lo(titan_ground_mesh)
    sw $s0, 0x18($sp)
    sw $ra, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    lw $v0, 0x0($v1)
    lui $s7, %hi(titan_bulge_corners)
    addiu $s7, $s7, %lo(titan_bulge_corners)
    bgez $v0, .L801B4D0C
     lui $s0, %hi(D_1F800028)
    addiu $v0, $v0, 0x3
.L801B4D0C:
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    addiu $v1, $v1, 0x4
    addu $s2, $v0, $v1
    lui $s4, %hi(titan_ground_pieces)
    addiu $s4, $s4, %lo(titan_ground_pieces)
    lh $s5, 0x0($s2)
    addiu $s2, $s2, 0x4
    blez $s5, .L801B4F38
     addu $s3, $zero, $zero
    ori $s6, $zero, 0x8000
    addiu $s1, $s4, 0x20
.L801B4D3C:
    sh $zero, -0x18($s1)
    sh $zero, -0x1A($s1)
    sh $zero, -0x1C($s1)
    lh $a0, 0x0($s2)
    lh $a1, 0x2($s2)
    addu $a0, $s7, $a0
    addu $a1, $s7, $a1
    lh $v0, 0x0($a1)
    lh $v1, 0x0($a0)
    lh $a2, 0x4($s2)
    subu $v0, $v0, $v1
    sw $v0, %lo(D_1F800000)($s0)
    lh $v0, 0x2($a1)
    lh $v1, 0x2($a0)
    nop
    subu $v0, $v0, $v1
    sw $v0, %lo(D_1F800004)($s0)
    lh $v0, 0x4($a1)
    lh $v1, 0x4($a0)
    addu $a2, $s7, $a2
    subu $v0, $v0, $v1
    sw $v0, %lo(D_1F800008)($s0)
    lh $v0, 0x0($a2)
    lh $v1, 0x0($a1)
    nop
    subu $v0, $v0, $v1
    sw $v0, %lo(D_1F800010)($s0)
    lh $v0, 0x2($a2)
    lh $v1, 0x2($a1)
    addu $a0, $s0, $zero
    subu $v0, $v0, $v1
    sw $v0, %lo(D_1F800014)($s0)
    lh $v1, 0x4($a1)
    addiu $a1, $s0, %lo(D_1F800010)
    lh $v0, 0x4($a2)
    addiu $a2, $s0, %lo(D_1F800020)
    subu $v0, $v0, $v1
    jal OuterProduct0
     sw $v0, %lo(D_1F800018)($s0)
    lw $v0, %lo(D_1F800020)($s0)
    nop
    addiu $v0, $v0, 0x4000
    sltu $v0, $s6, $v0
    bne $v0, $zero, .L801B4E24
     ori $a0, $zero, 0x8000
    lw $v0, %lo(D_1F800024)($s0)
    nop
    addiu $v0, $v0, 0x4000
    sltu $v0, $s6, $v0
    bne $v0, $zero, .L801B4E24
     nop
    lw $v0, %lo(D_1F800028)($s0)
    nop
    addiu $v0, $v0, 0x4000
    sltu $v0, $s6, $v0
    beq $v0, $zero, .L801B4E80
     addiu $a0, $s0, %lo(D_1F800020)
.L801B4E20:
    ori $a0, $zero, 0x8000
.L801B4E24:
    lw $v1, %lo(D_1F800024)($s0)
    lw $v0, %lo(D_1F800020)($s0)
    sra $v1, $v1, 1
    sw $v1, %lo(D_1F800024)($s0)
    lw $v1, %lo(D_1F800028)($s0)
    sra $v0, $v0, 1
    sw $v0, %lo(D_1F800020)($s0)
    lw $v0, %lo(D_1F800020)($s0)
    sra $v1, $v1, 1
    addiu $v0, $v0, 0x4000
    sltu $v0, $a0, $v0
    bne $v0, $zero, .L801B4E20
     sw $v1, %lo(D_1F800028)($s0)
    lw $v0, %lo(D_1F800024)($s0)
    nop
    addiu $v0, $v0, 0x4000
    sltu $v0, $a0, $v0
    bne $v0, $zero, .L801B4E20
     addiu $v0, $v1, 0x4000
    sltu $v0, $a0, $v0
    bne $v0, $zero, .L801B4E24
     ori $a0, $zero, 0x8000
    addiu $a0, $s0, %lo(D_1F800020)
.L801B4E80:
    jal func_8003A08C
     addu $a1, $a0, $zero
    lw $v1, %lo(D_1F800020)($s0)
    nop
    subu $v1, $zero, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    srl $v0, $v0, 9
    sh $v0, -0x14($s1)
    lw $v1, %lo(D_1F800024)($s0)
    addiu $s2, $s2, 0x10
    subu $v1, $zero, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    srl $v0, $v0, 9
    sh $v0, -0x12($s1)
    lw $v1, %lo(D_1F800028)($s0)
    addiu $s3, $s3, 0x1
    subu $v1, $zero, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    srl $v0, $v0, 9
    sh $v0, -0x10($s1)
    sh $zero, 0x0($s4)
    sh $zero, -0x8($s1)
    sh $zero, -0xA($s1)
    jal func_80042DA8
     sh $zero, -0xC($s1)
    andi $v0, $v0, 0xFF
    jal func_80042DA8
     sh $v0, -0x4($s1)
    andi $v0, $v0, 0xFF
    jal func_80042DA8
     sh $v0, -0x2($s1)
    andi $v0, $v0, 0xFF
    sh $v0, 0x0($s1)
    addiu $s1, $s1, 0x24
    slt $v0, $s3, $s5
    bne $v0, $zero, .L801B4D3C
     addiu $s4, $s4, 0x24
.L801B4F38:
    lw $ra, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_titan 801B4F68 PrepareTitanSlabPieces
# WHAT IT DOES: Gets the pieces of the slab ready.
# HOW: Goes through its triangles and then its quads. Each piece begins in its place, solid and not turned. It will fly outwards, by a 32nd or a
#      16th of its first corner's distance in each frame, and sink by 10 to 199. The three turns get random speeds.
# Entry: nothing. Exit: the pieces of the slab.
.section .text.PrepareTitanSlabPieces, "ax", @progbits
.globl PrepareTitanSlabPieces
PrepareTitanSlabPieces:
    lui $v0, %hi(titan_slab_mesh)
    lw $v0, %lo(titan_slab_mesh)($v0)
    addiu $sp, $sp, -0x40
    sw $s4, 0x30($sp)
    lui $s4, %hi(titan_slab_pieces)
    addiu $s4, $s4, %lo(titan_slab_pieces)
    sw $s3, 0x2C($sp)
    addu $s3, $zero, $zero
    sw $s6, 0x38($sp)
    lui $s6, %hi(titan_slab_corners)
    addiu $s6, $s6, %lo(titan_slab_corners)
    sw $ra, 0x3C($sp)
    sw $s5, 0x34($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    addu $s2, $v0, $s6
    lh $s5, 0x0($s2)
    nop
    blez $s5, .L801B5088
     addiu $s2, $s2, 0x4
    addiu $s0, $s4, 0x20
.L801B4FC0:
    lh $v0, 0x0($s2)
    sh $zero, -0x18($s0)
    sh $zero, -0x1A($s0)
    sh $zero, -0x1C($s0)
    addu $s1, $s6, $v0
    lhu $v0, 0x0($s1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 21
    jal func_80042DA8
     sh $v0, -0x14($s0)
    lui $v1, 0xAC76
    ori $v1, $v1, 0x9185
    mult $v0, $v1
    addiu $s2, $s2, 0x10
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xA
    sh $v0, -0x12($s0)
    lhu $v0, 0x4($s1)
    addiu $s3, $s3, 0x1
    sh $zero, -0x8($s0)
    sh $zero, -0xA($s0)
    sh $zero, -0xC($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 21
    jal func_80042DA8
     sh $v0, -0x10($s0)
    andi $v0, $v0, 0xFF
    jal func_80042DA8
     sh $v0, -0x4($s0)
    andi $v0, $v0, 0xFF
    jal func_80042DA8
     sh $v0, -0x2($s0)
    andi $v0, $v0, 0xFF
    sh $v0, 0x0($s0)
    addiu $s0, $s0, 0x24
    sh $zero, 0x0($s4)
    slt $v0, $s3, $s5
    bne $v0, $zero, .L801B4FC0
     addiu $s4, $s4, 0x24
.L801B5088:
    lh $s5, 0x0($s2)
    addiu $s2, $s2, 0x4
    blez $s5, .L801B5164
     addu $s3, $zero, $zero
    addiu $s0, $s4, 0x20
.L801B509C:
    lh $v0, 0x0($s2)
    sh $zero, -0x18($s0)
    sh $zero, -0x1A($s0)
    sh $zero, -0x1C($s0)
    addu $s1, $s6, $v0
    lhu $v0, 0x0($s1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    jal func_80042DA8
     sh $v0, -0x14($s0)
    lui $v1, 0xAC76
    ori $v1, $v1, 0x9185
    mult $v0, $v1
    addiu $s2, $s2, 0x14
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xA
    sh $v0, -0x12($s0)
    lhu $v0, 0x4($s1)
    addiu $s3, $s3, 0x1
    sh $zero, -0x8($s0)
    sh $zero, -0xA($s0)
    sh $zero, -0xC($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    jal func_80042DA8
     sh $v0, -0x10($s0)
    andi $v0, $v0, 0xFF
    jal func_80042DA8
     sh $v0, -0x4($s0)
    andi $v0, $v0, 0xFF
    jal func_80042DA8
     sh $v0, -0x2($s0)
    andi $v0, $v0, 0xFF
    sh $v0, 0x0($s0)
    addiu $s0, $s0, 0x24
    sh $zero, 0x0($s4)
    slt $v0, $s3, $s5
    bne $v0, $zero, .L801B509C
     addiu $s4, $s4, 0x24
.L801B5164:
    lw $ra, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
