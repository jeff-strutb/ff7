# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag2 801B0F78 SetUpIce3AllTexturedTrianglePieces
# WHAT IT DOES: Makes a piece of every triangle with a texture.
# HOW: The middle of the corners is the place of the piece; the rest is in the macro above.
# Entry: the setup with the next free piece, the points, the list of faces. Exit: where the list ends; the piece pointer in the setup moves on.
.section .text.SetUpIce3AllTexturedTrianglePieces, "ax", @progbits
.globl SetUpIce3AllTexturedTrianglePieces
SetUpIce3AllTexturedTrianglePieces:
    addiu $sp, $sp, -0x50
    sw $s4, 0x38($sp)
    addu $s4, $a0, $zero
    sw $s5, 0x3C($sp)
    addiu $s5, $a2, 0x4
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s7, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sw $a1, 0x10($sp)
    lhu $a2, 0x0($a2)
    nop
    sw $a2, 0x18($sp)
    lw $s6, 0x2C($s4)
    beq $a2, $zero, .L801B1200
     addu $s7, $zero, $zero
    lui $fp, 0x5555
    ori $fp, $fp, 0x5556
    addiu $s1, $s6, 0x26
.L801B0FD4:
    lhu $v0, 0x0($s5)
    lw $a3, 0x10($sp)
    nop
    addu $a2, $a3, $v0
    lh $s0, 0x0($a2)
    lh $s3, 0x2($a2)
    lhu $v0, 0x2($s5)
    lh $s2, 0x4($a2)
    addu $a2, $a3, $v0
    lh $v1, 0x0($a2)
    lh $a0, 0x2($a2)
    lhu $v0, 0x4($s5)
    lh $a1, 0x4($a2)
    addu $a2, $a3, $v0
    lh $v0, 0x0($a2)
    addu $s0, $s0, $v1
    addu $s0, $s0, $v0
    mult $s0, $fp
    lh $v0, 0x2($a2)
    mfhi $v1
    addu $s3, $s3, $a0
    addu $s3, $s3, $v0
    mult $s3, $fp
    lh $v0, 0x4($a2)
    addu $s2, $s2, $a1
    addu $s2, $s2, $v0
    mfhi $a0
    sra $v0, $s0, 31
    subu $v1, $v1, $v0
    mult $s2, $fp
    addu $s0, $v1, $zero
    sra $v0, $s3, 31
    sra $v1, $s2, 31
    sh $s0, 0x0($s6)
    sh $zero, -0x18($s1)
    sh $zero, -0x1A($s1)
    sh $zero, -0x1C($s1)
    sh $zero, -0x1E($s1)
    subu $a0, $a0, $v0
    addu $s3, $a0, $zero
    sh $s3, -0x24($s1)
    mfhi $v0
    subu $v0, $v0, $v1
    addu $s2, $v0, $zero
    jal func_80042BE0
     sh $s2, -0x22($s1)
    addu $v1, $v0, $zero
    andi $v0, $v1, 0x7
    sll $v0, $v0, 4
    sh $v0, -0x16($s1)
    sll $v0, $v1, 1
    andi $v0, $v0, 0x70
    sh $v0, -0x12($s1)
    andi $v0, $v1, 0x800
    beq $v0, $zero, .L801B10C8
     lui $v0, 0x20
    lh $v0, -0x16($s1)
    nop
    subu $v0, $zero, $v0
    sh $v0, -0x16($s1)
    lui $v0, 0x20
.L801B10C8:
    ori $v0, $v0, 0x4080
    and $v0, $v1, $v0
    beq $v0, $zero, .L801B10E8
     addiu $a0, $s4, 0x84
    lh $v0, -0x12($s1)
    nop
    subu $v0, $zero, $v0
    sh $v0, -0x12($s1)
.L801B10E8:
    addu $a1, $a0, $zero
    sh $zero, -0xA($s1)
    sh $zero, -0xC($s1)
    sh $zero, -0xE($s1)
    lh $v0, 0xB4($s4)
    lh $v1, 0xB8($s4)
    subu $v0, $s0, $v0
    sw $v0, 0x84($s4)
    lh $v0, 0xB6($s4)
    subu $v1, $s2, $v1
    sw $v1, 0x8C($s4)
    subu $v0, $s3, $v0
    jal func_80039EC4
     sw $v0, 0x88($s4)
    jal func_80042BE0
     sra $s0, $v0, 12
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addiu $a1, $s0, 0x84
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    lw $v1, 0x84($s4)
    addu $s0, $a1, $v0
    mult $s0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, -0x6($s1)
    lw $v0, 0x88($s4)
    nop
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, -0x4($s1)
    lw $v0, 0x8C($s4)
    nop
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, -0x2($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addiu $s7, $s7, 0x1
    addiu $s5, $s5, 0x10
    addiu $s6, $s6, 0x28
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x48
    sh $v0, 0x0($s1)
    lw $a3, 0x18($sp)
    nop
    slt $v0, $s7, $a3
    bne $v0, $zero, .L801B0FD4
     addiu $s1, $s1, 0x28
.L801B1200:
    sw $s6, 0x2C($s4)
    addu $v0, $s5, $zero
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

# @routine m_brizag2 801B123C SetUpIce3AllTexturedQuadPieces
# WHAT IT DOES: Makes a piece of every quad with a texture.
# HOW: As for the triangles, with the middle of four corners.
# Entry: the setup with the next free piece, the points, the list of faces. Exit: where the list ends; the piece pointer in the setup moves on.
.section .text.SetUpIce3AllTexturedQuadPieces, "ax", @progbits
.globl SetUpIce3AllTexturedQuadPieces
SetUpIce3AllTexturedQuadPieces:
    addiu $sp, $sp, -0x50
    sw $s4, 0x38($sp)
    addu $s4, $a0, $zero
    sw $s7, 0x44($sp)
    addu $s7, $a1, $zero
    addiu $t2, $a2, 0x4
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sw $t2, 0x18($sp)
    lhu $t2, 0x0($a2)
    nop
    sw $t2, 0x10($sp)
    lw $s6, 0x2C($s4)
    beq $t2, $zero, .L801B14E8
     addu $fp, $zero, $zero
    addiu $s1, $s6, 0x26
    addiu $s5, $a2, 0xA
.L801B1298:
    lw $t2, 0x18($sp)
    nop
    lhu $v0, 0x0($t2)
    nop
    addu $t1, $s7, $v0
    lh $s0, 0x0($t1)
    lh $s2, 0x2($t1)
    lhu $v0, -0x4($s5)
    lh $s3, 0x4($t1)
    addu $t1, $s7, $v0
    lh $a3, 0x0($t1)
    lh $t0, 0x2($t1)
    lhu $v0, -0x2($s5)
    lh $a2, 0x4($t1)
    addu $t1, $s7, $v0
    addu $s0, $s0, $a3
    addu $s2, $s2, $t0
    addu $s3, $s3, $a2
    lh $v1, 0x0($t1)
    lh $a0, 0x2($t1)
    lhu $v0, 0x0($s5)
    lh $a1, 0x4($t1)
    addu $t1, $s7, $v0
    addu $s0, $s0, $v1
    addu $s2, $s2, $a0
    addu $s3, $s3, $a1
    lh $v0, 0x0($t1)
    lh $v1, 0x4($t1)
    addu $s0, $s0, $v0
    lh $v0, 0x2($t1)
    addu $s3, $s3, $v1
    addu $s2, $s2, $v0
    bgez $s0, .L801B1324
     addu $v0, $s0, $zero
    addiu $v0, $s0, 0x3
.L801B1324:
    sra $s0, $v0, 2
    bgez $s2, .L801B1334
     addu $v0, $s2, $zero
    addiu $v0, $s2, 0x3
.L801B1334:
    sra $s2, $v0, 2
    bgez $s3, .L801B1344
     addu $v0, $s3, $zero
    addiu $v0, $s3, 0x3
.L801B1344:
    sra $s3, $v0, 2
    sh $s0, 0x0($s6)
    sh $s2, -0x24($s1)
    sh $s3, -0x22($s1)
    sh $zero, -0x18($s1)
    sh $zero, -0x1A($s1)
    sh $zero, -0x1C($s1)
    jal func_80042BE0
     sh $zero, -0x1E($s1)
    addu $v1, $v0, $zero
    andi $v0, $v1, 0x7
    sll $v0, $v0, 4
    sh $v0, -0x16($s1)
    sll $v0, $v1, 1
    andi $v0, $v0, 0x70
    sh $v0, -0x12($s1)
    andi $v0, $v1, 0x800
    beq $v0, $zero, .L801B13A4
     lui $v0, 0x20
    lh $v0, -0x16($s1)
    nop
    subu $v0, $zero, $v0
    sh $v0, -0x16($s1)
    lui $v0, 0x20
.L801B13A4:
    ori $v0, $v0, 0x4080
    and $v0, $v1, $v0
    beq $v0, $zero, .L801B13C4
     addiu $a0, $s4, 0x84
    lh $v0, -0x12($s1)
    nop
    subu $v0, $zero, $v0
    sh $v0, -0x12($s1)
.L801B13C4:
    addu $a1, $a0, $zero
    sh $zero, -0xA($s1)
    sh $zero, -0xC($s1)
    sh $zero, -0xE($s1)
    lh $v0, 0xB4($s4)
    lh $v1, 0xB8($s4)
    subu $v0, $s0, $v0
    sw $v0, 0x84($s4)
    lh $v0, 0xB6($s4)
    subu $v1, $s3, $v1
    sw $v1, 0x8C($s4)
    subu $v0, $s2, $v0
    jal func_80039EC4
     sw $v0, 0x88($s4)
    jal func_80042BE0
     sra $s0, $v0, 12
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addiu $a1, $s0, 0x84
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    lw $v1, 0x84($s4)
    addu $s0, $a1, $v0
    mult $s0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, -0x6($s1)
    lw $v0, 0x88($s4)
    nop
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, -0x4($s1)
    lw $v0, 0x8C($s4)
    nop
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, -0x2($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addiu $fp, $fp, 0x1
    addiu $s5, $s5, 0x14
    addiu $s6, $s6, 0x28
    lw $t2, 0x18($sp)
    sra $v1, $v0, 31
    addiu $t2, $t2, 0x14
    sw $t2, 0x18($sp)
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x48
    sh $v0, 0x0($s1)
    lw $t2, 0x10($sp)
    nop
    slt $v0, $fp, $t2
    bne $v0, $zero, .L801B1298
     addiu $s1, $s1, 0x28
.L801B14E8:
    sw $s6, 0x2C($s4)
    lw $v0, 0x18($sp)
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

# @routine m_brizag2 801B1524 SetUpIce3AllShadedTrianglePieces
# WHAT IT DOES: Makes a piece of every triangle with a colour at each corner.
# HOW: As for those with a texture; only the length of a face differs.
# Entry: the setup with the next free piece, the points, the list of faces. Exit: where the list ends; the piece pointer in the setup moves on.
.section .text.SetUpIce3AllShadedTrianglePieces, "ax", @progbits
.globl SetUpIce3AllShadedTrianglePieces
SetUpIce3AllShadedTrianglePieces:
    addiu $sp, $sp, -0x50
    sw $s4, 0x38($sp)
    addu $s4, $a0, $zero
    sw $s5, 0x3C($sp)
    addiu $s5, $a2, 0x4
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s7, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sw $a1, 0x10($sp)
    lhu $a2, 0x0($a2)
    nop
    sw $a2, 0x18($sp)
    lw $s6, 0x2C($s4)
    beq $a2, $zero, .L801B17AC
     addu $s7, $zero, $zero
    lui $fp, 0x5555
    ori $fp, $fp, 0x5556
    addiu $s1, $s6, 0x26
.L801B1580:
    lhu $v0, 0x0($s5)
    lw $a3, 0x10($sp)
    nop
    addu $a2, $a3, $v0
    lh $s0, 0x0($a2)
    lh $s3, 0x2($a2)
    lhu $v0, 0x2($s5)
    lh $s2, 0x4($a2)
    addu $a2, $a3, $v0
    lh $v1, 0x0($a2)
    lh $a0, 0x2($a2)
    lhu $v0, 0x4($s5)
    lh $a1, 0x4($a2)
    addu $a2, $a3, $v0
    lh $v0, 0x0($a2)
    addu $s0, $s0, $v1
    addu $s0, $s0, $v0
    mult $s0, $fp
    lh $v0, 0x2($a2)
    mfhi $v1
    addu $s3, $s3, $a0
    addu $s3, $s3, $v0
    mult $s3, $fp
    lh $v0, 0x4($a2)
    addu $s2, $s2, $a1
    addu $s2, $s2, $v0
    mfhi $a0
    sra $v0, $s0, 31
    subu $v1, $v1, $v0
    mult $s2, $fp
    addu $s0, $v1, $zero
    sra $v0, $s3, 31
    sra $v1, $s2, 31
    sh $s0, 0x0($s6)
    sh $zero, -0x18($s1)
    sh $zero, -0x1A($s1)
    sh $zero, -0x1C($s1)
    sh $zero, -0x1E($s1)
    subu $a0, $a0, $v0
    addu $s3, $a0, $zero
    sh $s3, -0x24($s1)
    mfhi $v0
    subu $v0, $v0, $v1
    addu $s2, $v0, $zero
    jal func_80042BE0
     sh $s2, -0x22($s1)
    addu $v1, $v0, $zero
    andi $v0, $v1, 0x7
    sll $v0, $v0, 4
    sh $v0, -0x16($s1)
    sll $v0, $v1, 1
    andi $v0, $v0, 0x70
    sh $v0, -0x12($s1)
    andi $v0, $v1, 0x800
    beq $v0, $zero, .L801B1674
     lui $v0, 0x20
    lh $v0, -0x16($s1)
    nop
    subu $v0, $zero, $v0
    sh $v0, -0x16($s1)
    lui $v0, 0x20
.L801B1674:
    ori $v0, $v0, 0x4080
    and $v0, $v1, $v0
    beq $v0, $zero, .L801B1694
     addiu $a0, $s4, 0x84
    lh $v0, -0x12($s1)
    nop
    subu $v0, $zero, $v0
    sh $v0, -0x12($s1)
.L801B1694:
    addu $a1, $a0, $zero
    sh $zero, -0xA($s1)
    sh $zero, -0xC($s1)
    sh $zero, -0xE($s1)
    lh $v0, 0xB4($s4)
    lh $v1, 0xB8($s4)
    subu $v0, $s0, $v0
    sw $v0, 0x84($s4)
    lh $v0, 0xB6($s4)
    subu $v1, $s2, $v1
    sw $v1, 0x8C($s4)
    subu $v0, $s3, $v0
    jal func_80039EC4
     sw $v0, 0x88($s4)
    jal func_80042BE0
     sra $s0, $v0, 12
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addiu $a1, $s0, 0x84
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    lw $v1, 0x84($s4)
    addu $s0, $a1, $v0
    mult $s0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, -0x6($s1)
    lw $v0, 0x88($s4)
    nop
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, -0x4($s1)
    lw $v0, 0x8C($s4)
    nop
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, -0x2($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addiu $s7, $s7, 0x1
    addiu $s5, $s5, 0x14
    addiu $s6, $s6, 0x28
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x48
    sh $v0, 0x0($s1)
    lw $a3, 0x18($sp)
    nop
    slt $v0, $s7, $a3
    bne $v0, $zero, .L801B1580
     addiu $s1, $s1, 0x28
.L801B17AC:
    sw $s6, 0x2C($s4)
    addu $v0, $s5, $zero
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

# @routine m_brizag2 801B17E8 SetUpIce3AllShadedQuadPieces
# WHAT IT DOES: Makes a piece of every quad with a colour at each corner.
# HOW: As for those with a texture; only the length of a face differs.
# Entry: the setup with the next free piece, the points, the list of faces. Exit: where the list ends; the piece pointer in the setup moves on.
.section .text.SetUpIce3AllShadedQuadPieces, "ax", @progbits
.globl SetUpIce3AllShadedQuadPieces
SetUpIce3AllShadedQuadPieces:
    addiu $sp, $sp, -0x50
    sw $s4, 0x38($sp)
    addu $s4, $a0, $zero
    sw $s7, 0x44($sp)
    addu $s7, $a1, $zero
    addiu $t2, $a2, 0x4
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sw $t2, 0x18($sp)
    lhu $t2, 0x0($a2)
    nop
    sw $t2, 0x10($sp)
    lw $s6, 0x2C($s4)
    beq $t2, $zero, .L801B1A94
     addu $fp, $zero, $zero
    addiu $s1, $s6, 0x26
    addiu $s5, $a2, 0xA
.L801B1844:
    lw $t2, 0x18($sp)
    nop
    lhu $v0, 0x0($t2)
    nop
    addu $t1, $s7, $v0
    lh $s0, 0x0($t1)
    lh $s2, 0x2($t1)
    lhu $v0, -0x4($s5)
    lh $s3, 0x4($t1)
    addu $t1, $s7, $v0
    lh $a3, 0x0($t1)
    lh $t0, 0x2($t1)
    lhu $v0, -0x2($s5)
    lh $a2, 0x4($t1)
    addu $t1, $s7, $v0
    addu $s0, $s0, $a3
    addu $s2, $s2, $t0
    addu $s3, $s3, $a2
    lh $v1, 0x0($t1)
    lh $a0, 0x2($t1)
    lhu $v0, 0x0($s5)
    lh $a1, 0x4($t1)
    addu $t1, $s7, $v0
    addu $s0, $s0, $v1
    addu $s2, $s2, $a0
    addu $s3, $s3, $a1
    lh $v0, 0x0($t1)
    lh $v1, 0x4($t1)
    addu $s0, $s0, $v0
    lh $v0, 0x2($t1)
    addu $s3, $s3, $v1
    addu $s2, $s2, $v0
    bgez $s0, .L801B18D0
     addu $v0, $s0, $zero
    addiu $v0, $s0, 0x3
.L801B18D0:
    sra $s0, $v0, 2
    bgez $s2, .L801B18E0
     addu $v0, $s2, $zero
    addiu $v0, $s2, 0x3
.L801B18E0:
    sra $s2, $v0, 2
    bgez $s3, .L801B18F0
     addu $v0, $s3, $zero
    addiu $v0, $s3, 0x3
.L801B18F0:
    sra $s3, $v0, 2
    sh $s0, 0x0($s6)
    sh $s2, -0x24($s1)
    sh $s3, -0x22($s1)
    sh $zero, -0x18($s1)
    sh $zero, -0x1A($s1)
    sh $zero, -0x1C($s1)
    jal func_80042BE0
     sh $zero, -0x1E($s1)
    addu $v1, $v0, $zero
    andi $v0, $v1, 0x7
    sll $v0, $v0, 4
    sh $v0, -0x16($s1)
    sll $v0, $v1, 1
    andi $v0, $v0, 0x70
    sh $v0, -0x12($s1)
    andi $v0, $v1, 0x800
    beq $v0, $zero, .L801B1950
     lui $v0, 0x20
    lh $v0, -0x16($s1)
    nop
    subu $v0, $zero, $v0
    sh $v0, -0x16($s1)
    lui $v0, 0x20
.L801B1950:
    ori $v0, $v0, 0x4080
    and $v0, $v1, $v0
    beq $v0, $zero, .L801B1970
     addiu $a0, $s4, 0x84
    lh $v0, -0x12($s1)
    nop
    subu $v0, $zero, $v0
    sh $v0, -0x12($s1)
.L801B1970:
    addu $a1, $a0, $zero
    sh $zero, -0xA($s1)
    sh $zero, -0xC($s1)
    sh $zero, -0xE($s1)
    lh $v0, 0xB4($s4)
    lh $v1, 0xB8($s4)
    subu $v0, $s0, $v0
    sw $v0, 0x84($s4)
    lh $v0, 0xB6($s4)
    subu $v1, $s3, $v1
    sw $v1, 0x8C($s4)
    subu $v0, $s2, $v0
    jal func_80039EC4
     sw $v0, 0x88($s4)
    jal func_80042BE0
     sra $s0, $v0, 12
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addiu $a1, $s0, 0x84
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    lw $v1, 0x84($s4)
    addu $s0, $a1, $v0
    mult $s0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, -0x6($s1)
    lw $v0, 0x88($s4)
    nop
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, -0x4($s1)
    lw $v0, 0x8C($s4)
    nop
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, -0x2($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addiu $fp, $fp, 0x1
    addiu $s5, $s5, 0x18
    addiu $s6, $s6, 0x28
    lw $t2, 0x18($sp)
    sra $v1, $v0, 31
    addiu $t2, $t2, 0x18
    sw $t2, 0x18($sp)
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x48
    sh $v0, 0x0($s1)
    lw $t2, 0x10($sp)
    nop
    slt $v0, $fp, $t2
    bne $v0, $zero, .L801B1844
     addiu $s1, $s1, 0x28
.L801B1A94:
    sw $s6, 0x2C($s4)
    lw $v0, 0x18($sp)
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

# @routine m_brizag2 801B1AD0 SetUpIce3AllPieces
# WHAT IT DOES: Makes the pieces a model of ice will come apart into.
# HOW: The four lists of faces stand behind the model's points, one after the other. The stack lies in the fast RAM while they are read.
# Entry: the setup with the model, the table of the pieces and the source. Exit: nothing.
.section .text.SetUpIce3AllPieces, "ax", @progbits
.globl SetUpIce3AllPieces
SetUpIce3AllPieces:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x0($s1)
    lui $v1, 0x1F80
    ori $v1, $v1, 0x3FC
    lw $a2, 0x0($s0)
    addiu $s0, $s0, 0x4
    addu $a2, $s0, $a2
    addu $t0, $v1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal SetUpIce3AllTexturedTrianglePieces
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal SetUpIce3AllTexturedQuadPieces
     addu $a2, $v0, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal SetUpIce3AllShadedTrianglePieces
     addu $a2, $v0, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal SetUpIce3AllShadedQuadPieces
     addu $a2, $v0, $zero
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
