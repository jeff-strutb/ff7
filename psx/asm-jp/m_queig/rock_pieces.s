# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_queig 801B0074 PrepareQuake3Triangles
# WHAT IT DOES: Makes a piece of every triangle of the rock.
# HOW: The middle of the three corners is the piece's place. The nearer it lies to the ground the sooner it starts: the delay grows with the square
#      of its height, and so does its speed. A random number gives the turns about x and z, forwards or backwards, and a fourth part more speed.
# Entry: the setup, the points, the list of triangles. Exit: where the next list begins; the number of pieces grows.
.section .text.PrepareQuake3Triangles, "ax", @progbits
.globl PrepareQuake3Triangles
PrepareQuake3Triangles:
    addiu $sp, $sp, -0x58
    addu $t2, $a0, $zero
    sw $s7, 0x4C($sp)
    addu $s7, $a1, $zero
    sw $s5, 0x44($sp)
    addiu $s5, $a2, 0x4
    lui $v0, 0x2EB
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s6, 0x48($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    lw $v1, 0x14($t2)
    lw $s3, 0x24($t2)
    lhu $t3, 0x0($a2)
    ori $v0, $v0, 0xAE40
    sw $t3, 0x10($sp)
    lw $t3, 0x18($t2)
    nop
    sw $t3, 0x18($sp)
    lw $t3, 0x10($sp)
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B00E4
     nop
    break 7
.L801B00E4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B00FC
     lui $at, 0x8000
    bne $v0, $at, .L801B00FC
     nop
    break 6
.L801B00FC:
    mflo $fp
    beq $t3, $zero, .L801B0310
     addu $s4, $zero, $zero
    lui $s6, 0x5555
    ori $s6, $s6, 0x5556
    addiu $s2, $a2, 0x8
    sll $v0, $s3, 1
    addu $v0, $v0, $s3
    sll $s1, $v0, 3
.L801B0120:
    lhu $v0, 0x0($s5)
    nop
    addu $t1, $s7, $v0
    lh $v1, 0x0($t1)
    lh $s0, 0x2($t1)
    lhu $v0, -0x2($s2)
    lh $a0, 0x4($t1)
    addu $t1, $s7, $v0
    lh $a1, 0x0($t1)
    lh $a3, 0x2($t1)
    lhu $v0, 0x0($s2)
    lh $t0, 0x4($t1)
    addu $t1, $s7, $v0
    lh $v0, 0x0($t1)
    addu $v1, $v1, $a1
    addu $v1, $v1, $v0
    mult $v1, $s6
    lh $v0, 0x2($t1)
    mfhi $a2
    addu $s0, $s0, $a3
    addu $s0, $s0, $v0
    mult $s0, $s6
    lh $v0, 0x4($t1)
    mfhi $a3
    addu $a0, $a0, $t0
    addu $a0, $a0, $v0
    mult $a0, $s6
    mfhi $a1
    sra $v0, $s0, 31
    subu $s0, $a3, $v0
    mult $s0, $s0
    mflo $v0
    lui $at, %hi(D_801E5862)
    addiu $at, $at, %lo(D_801E5862)
    addu $at, $at, $s1
    sh $s0, 0x0($at)
    div $zero, $v0, $fp
    bne $fp, $zero, .L801B01C0
     nop
    break 7
.L801B01C0:
    addiu $at, $zero, -0x1
    bne $fp, $at, .L801B01D8
     lui $at, 0x8000
    bne $v0, $at, .L801B01D8
     nop
    break 6
.L801B01D8:
    mflo $s0
    sra $v1, $v1, 31
    subu $a2, $a2, $v1
    lui $at, %hi(quake3_pieces)
    addiu $at, $at, %lo(quake3_pieces)
    addu $at, $at, $s1
    sh $a2, 0x0($at)
    sra $a0, $a0, 31
    subu $a1, $a1, $a0
    lui $at, %hi(D_801E5864)
    addiu $at, $at, %lo(D_801E5864)
    addu $at, $at, $s1
    sh $a1, 0x0($at)
    lui $v0, %hi(quake3_pieces)
    addiu $v0, $v0, %lo(quake3_pieces)
    addu $v0, $s1, $v0
    lui $at, %hi(D_801E5866)
    addiu $at, $at, %lo(D_801E5866)
    addu $at, $at, $s1
    sh $s0, 0x0($at)
    sh $zero, 0xE($v0)
    sh $zero, 0xC($v0)
    sh $zero, 0xA($v0)
    lui $at, %hi(D_801E5868)
    addiu $at, $at, %lo(D_801E5868)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    jal func_80042BE0
     sw $t2, 0x28($sp)
    addu $a0, $v0, $zero
    andi $v0, $a0, 0x800
    lw $t2, 0x28($sp)
    beq $v0, $zero, .L801B0268
     andi $v0, $a0, 0x7
    j .L801B0270
     sll $v0, $v0, 4
.L801B0268:
    sll $v0, $v0, 4
    subu $v0, $zero, $v0
.L801B0270:
    lui $at, %hi(D_801E5870)
    addiu $at, $at, %lo(D_801E5870)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E5872)
    addiu $at, $at, %lo(D_801E5872)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    lui $v0, 0x20
    ori $v0, $v0, 0x4080
    and $v0, $a0, $v0
    beq $v0, $zero, .L801B02AC
     sll $v0, $a0, 1
    j .L801B02B4
     andi $v0, $v0, 0x70
.L801B02AC:
    andi $v0, $v0, 0x70
    subu $v0, $zero, $v0
.L801B02B4:
    lui $at, %hi(D_801E5874)
    addiu $at, $at, %lo(D_801E5874)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    andi $v0, $a0, 0x1
    lw $t3, 0x18($sp)
    addiu $v0, $v0, 0x3
    addu $v1, $s0, $t3
    mult $v1, $v0
    addiu $s3, $s3, 0x1
    addiu $s2, $s2, 0x10
    addiu $s5, $s5, 0x10
    addiu $s4, $s4, 0x1
    mflo $v0
    lui $at, %hi(D_801E5876)
    addiu $at, $at, %lo(D_801E5876)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lw $t3, 0x10($sp)
    nop
    slt $v0, $s4, $t3
    bne $v0, $zero, .L801B0120
     addiu $s1, $s1, 0x18
.L801B0310:
    sw $s3, 0x24($t2)
    addu $v0, $s5, $zero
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

# @routine m_queig 801B034C PrepareQuake3Quads
# WHAT IT DOES: Makes a piece of every face with four corners of the rock.
# HOW: As the triangles, with the middle of four corners and a delay that grows more quickly with the height.
# Entry: the setup, the points, the list of faces. Exit: where the list ends; the number of pieces grows.
.section .text.PrepareQuake3Quads, "ax", @progbits
.globl PrepareQuake3Quads
PrepareQuake3Quads:
    addiu $sp, $sp, -0x50
    sw $fp, 0x48($sp)
    addu $fp, $a0, $zero
    sw $s3, 0x34($sp)
    addu $s3, $a1, $zero
    sw $s6, 0x40($sp)
    addiu $s6, $a2, 0x4
    lui $v0, 0xA1
    sw $ra, 0x4C($sp)
    sw $s7, 0x44($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    lw $v1, 0x14($fp)
    lw $s4, 0x24($fp)
    lhu $t4, 0x0($a2)
    ori $v0, $v0, 0x2BC4
    sw $t4, 0x10($sp)
    lw $t4, 0x18($fp)
    nop
    sw $t4, 0x18($sp)
    lw $t4, 0x10($sp)
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B03BC
     nop
    break 7
.L801B03BC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B03D4
     lui $at, 0x8000
    bne $v0, $at, .L801B03D4
     nop
    break 6
.L801B03D4:
    mflo $s7
    beq $t4, $zero, .L801B05FC
     addu $s5, $zero, $zero
    addiu $s2, $a2, 0xA
    sll $v0, $s4, 1
    addu $v0, $v0, $s4
    sll $s1, $v0, 3
.L801B03F0:
    lhu $v0, 0x0($s6)
    nop
    addu $t1, $s3, $v0
    lh $t3, 0x0($t1)
    lh $s0, 0x2($t1)
    lhu $v0, -0x4($s2)
    lh $t2, 0x4($t1)
    addu $t1, $s3, $v0
    lh $a3, 0x0($t1)
    lh $t0, 0x2($t1)
    lhu $v0, -0x2($s2)
    lh $a2, 0x4($t1)
    addu $t1, $s3, $v0
    addu $t3, $t3, $a3
    addu $s0, $s0, $t0
    addu $t2, $t2, $a2
    lh $v1, 0x0($t1)
    lh $a0, 0x2($t1)
    lhu $v0, 0x0($s2)
    lh $a1, 0x4($t1)
    addu $t1, $s3, $v0
    addu $t3, $t3, $v1
    addu $s0, $s0, $a0
    addu $t2, $t2, $a1
    lh $v0, 0x0($t1)
    lh $v1, 0x4($t1)
    addu $t3, $t3, $v0
    lh $v0, 0x2($t1)
    addu $t2, $t2, $v1
    addu $s0, $s0, $v0
    bgez $t3, .L801B0474
     addu $v0, $t3, $zero
    addiu $v0, $t3, 0x3
.L801B0474:
    sra $t3, $v0, 2
    bgez $s0, .L801B0484
     addu $v0, $s0, $zero
    addiu $v0, $s0, 0x3
.L801B0484:
    sra $s0, $v0, 2
    bgez $t2, .L801B0494
     addu $v1, $t2, $zero
    addiu $v1, $t2, 0x3
.L801B0494:
    mult $s0, $s0
    mflo $v0
    lui $at, %hi(D_801E5862)
    addiu $at, $at, %lo(D_801E5862)
    addu $at, $at, $s1
    sh $s0, 0x0($at)
    div $zero, $v0, $s7
    bne $s7, $zero, .L801B04BC
     nop
    break 7
.L801B04BC:
    addiu $at, $zero, -0x1
    bne $s7, $at, .L801B04D4
     lui $at, 0x8000
    bne $v0, $at, .L801B04D4
     nop
    break 6
.L801B04D4:
    mflo $s0
    sra $t2, $v1, 2
    lui $at, %hi(quake3_pieces)
    addiu $at, $at, %lo(quake3_pieces)
    addu $at, $at, $s1
    sh $t3, 0x0($at)
    lui $at, %hi(D_801E5864)
    addiu $at, $at, %lo(D_801E5864)
    addu $at, $at, $s1
    sh $t2, 0x0($at)
    lui $v0, %hi(quake3_pieces)
    addiu $v0, $v0, %lo(quake3_pieces)
    addu $v0, $s1, $v0
    lui $at, %hi(D_801E5866)
    addiu $at, $at, %lo(D_801E5866)
    addu $at, $at, $s1
    sh $s0, 0x0($at)
    sh $zero, 0xE($v0)
    sh $zero, 0xC($v0)
    sh $zero, 0xA($v0)
    lui $at, %hi(D_801E5868)
    addiu $at, $at, %lo(D_801E5868)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    jal func_80042BE0
     nop
    addu $a0, $v0, $zero
    andi $v0, $a0, 0x800
    beq $v0, $zero, .L801B0554
     andi $v0, $a0, 0x7
    j .L801B055C
     sll $v0, $v0, 4
.L801B0554:
    sll $v0, $v0, 4
    subu $v0, $zero, $v0
.L801B055C:
    lui $at, %hi(D_801E5870)
    addiu $at, $at, %lo(D_801E5870)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E5872)
    addiu $at, $at, %lo(D_801E5872)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    lui $v0, 0x20
    ori $v0, $v0, 0x4080
    and $v0, $a0, $v0
    beq $v0, $zero, .L801B0598
     sll $v0, $a0, 1
    j .L801B05A0
     andi $v0, $v0, 0x70
.L801B0598:
    andi $v0, $v0, 0x70
    subu $v0, $zero, $v0
.L801B05A0:
    lui $at, %hi(D_801E5874)
    addiu $at, $at, %lo(D_801E5874)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    andi $v0, $a0, 0x1
    lw $t4, 0x18($sp)
    addiu $v0, $v0, 0x3
    addu $v1, $s0, $t4
    mult $v1, $v0
    addiu $s4, $s4, 0x1
    addiu $s2, $s2, 0x14
    addiu $s6, $s6, 0x14
    addiu $s5, $s5, 0x1
    mflo $v0
    lui $at, %hi(D_801E5876)
    addiu $at, $at, %lo(D_801E5876)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lw $t4, 0x10($sp)
    nop
    slt $v0, $s5, $t4
    bne $v0, $zero, .L801B03F0
     addiu $s1, $s1, 0x18
.L801B05FC:
    sw $s4, 0x24($fp)
    addu $v0, $s6, $zero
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

# @routine m_queig 801B0638 PrepareQuake3Pieces
# WHAT IT DOES: Makes the pieces the rock will break into.
# HOW: The lists of faces stand behind the model's points. The places come from the points of the shape that is given, not from the model's own.
#      The stack lies in the fast RAM while the two lists are read.
# Entry: the setup. Exit: nothing.
.section .text.PrepareQuake3Pieces, "ax", @progbits
.globl PrepareQuake3Pieces
PrepareQuake3Pieces:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lw $v0, 0x0($s0)
    lw $s1, 0x4($s0)
    lw $a2, 0x0($v0)
    lui $v1, 0x1F80
    ori $v1, $v1, 0x3FC
    sw $zero, 0x24($s0)
    addiu $a2, $a2, 0x4
    addu $a2, $a2, $v0
    addu $t0, $v1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal PrepareQuake3Triangles
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal PrepareQuake3Quads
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

# @routine m_queig 801B06B8 DrawQuake3Triangles
# WHAT IT DOES: Moves and draws the pieces that were triangles.
# HOW: The corners are taken from the piece's middle, so that it turns about itself. Once its delay is over a piece turns and falls, faster and
#      faster with its speed, and grows older. From fadeAge on it is half clear and gets darker until it is gone; then it is left out.
# Entry: the drawing work, the points, the list of triangles, frames since the rock broke. Exit: where the next list begins; packets are added.
.section .text.DrawQuake3Triangles, "ax", @progbits
.globl DrawQuake3Triangles
DrawQuake3Triangles:
    addiu $sp, $sp, -0x88
    sw $s0, 0x60($sp)
    addu $s0, $a0, $zero
    addu $t8, $a1, $zero
    addu $t7, $zero, $zero
    lui $t9, 0x2480
    ori $t9, $t9, 0x8080
    addiu $t0, $a2, 0x4
    ori $v0, $zero, 0xE
    sw $ra, 0x84($sp)
    sw $fp, 0x80($sp)
    sw $s7, 0x7C($sp)
    sw $s6, 0x78($sp)
    sw $s5, 0x74($sp)
    sw $s4, 0x70($sp)
    sw $s3, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $a3, 0x10($sp)
    sw $t9, 0x28($sp)
    lw $fp, 0x24($s0)
    lw $v1, 0x8($s0)
    lw $s3, 0xC($s0)
    subu $v0, $v0, $v1
    sw $v0, 0x20($sp)
    lhu $t9, 0x0($a2)
    nop
    sw $t9, 0x18($sp)
    lw $t3, 0x8C($s0)
    lw $t2, 0x28($s0)
    beq $t9, $zero, .L801B0D7C
     addu $s7, $zero, $zero
    addiu $s6, $s0, 0x4C
    addiu $t9, $s0, 0x2C
    sw $t9, 0x58($sp)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    addiu $s4, $a2, 0x12
    sll $v0, $fp, 1
    addu $v0, $v0, $fp
    sll $v0, $v0, 3
    lui $v1, %hi(D_801E586E)
    addiu $v1, $v1, %lo(D_801E586E)
    addu $s5, $v0, $v1
    addu $s1, $v0, $zero
    addiu $s2, $s3, 0x18
.L801B0770:
    lh $a0, 0x0($s5)
    nop
    slt $v0, $a0, $t2
    bne $v0, $zero, .L801B07BC
     subu $a0, $a0, $t2
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $t7, $v0, 1
    lui $v0, 0x80
    ori $v0, $v0, 0x8080
    slt $v0, $v0, $t7
    bne $v0, $zero, .L801B0D54
     nop
.L801B07BC:
    lui $v0, %hi(quake3_pieces)
    addiu $v0, $v0, %lo(quake3_pieces)
    addu $a3, $s1, $v0
    lwl $v0, 0x3($a3)
    lwr $v0, 0x0($a3)
    lwl $v1, 0x7($a3)
    lwr $v1, 0x4($a3)
    swl $v0, 0xD7($s0)
    swr $v0, 0xD4($s0)
    swl $v1, 0xDB($s0)
    swr $v1, 0xD8($s0)
    lhu $v0, 0x0($t0)
    nop
    addu $v0, $t8, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xB7($s0)
    swr $v1, 0xB4($s0)
    swl $a0, 0xBB($s0)
    swr $a0, 0xB8($s0)
    lhu $v0, 0xB4($s0)
    lhu $v1, 0xD4($s0)
    lhu $a0, 0xD6($s0)
    lhu $a1, 0xD8($s0)
    subu $v0, $v0, $v1
    sh $v0, 0xB4($s0)
    lhu $v0, 0xB6($s0)
    lhu $v1, 0xB8($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xB6($s0)
    sh $v1, 0xB8($s0)
    lhu $v0, -0xC($s4)
    nop
    addu $v0, $t8, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xBF($s0)
    swr $v1, 0xBC($s0)
    swl $a0, 0xC3($s0)
    swr $a0, 0xC0($s0)
    lhu $v0, 0xBC($s0)
    lhu $v1, 0xD4($s0)
    lhu $a0, 0xD6($s0)
    lhu $a1, 0xD8($s0)
    subu $v0, $v0, $v1
    sh $v0, 0xBC($s0)
    lhu $v0, 0xBE($s0)
    lhu $v1, 0xC0($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xBE($s0)
    sh $v1, 0xC0($s0)
    lhu $v0, -0xA($s4)
    nop
    addu $v0, $t8, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xC7($s0)
    swr $v1, 0xC4($s0)
    swl $a0, 0xCB($s0)
    swr $a0, 0xC8($s0)
    lhu $v0, 0xC4($s0)
    lhu $a0, 0xD4($s0)
    lhu $v1, 0xC6($s0)
    lhu $a1, 0xD6($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xC4($s0)
    sh $v1, 0xC6($s0)
    lh $v0, 0xD4($s0)
    nop
    mult $v0, $t3
    mflo $a0
    lh $v0, 0xD6($s0)
    nop
    mult $v0, $t3
    mflo $a1
    lh $v0, 0xD8($s0)
    lhu $v1, 0xD8($s0)
    mult $v0, $t3
    lhu $v0, 0xC8($s0)
    sra $a0, $a0, 12
    subu $v0, $v0, $v1
    sh $v0, 0xC8($s0)
    lh $v0, 0xAC($s0)
    lh $v1, 0xB0($s0)
    addu $a0, $a0, $v0
    lh $v0, 0xAE($s0)
    sra $a1, $a1, 12
    sw $a0, 0x60($s0)
    addu $a1, $a1, $v0
    sw $a1, 0x64($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sw $v0, 0x68($s0)
    lui $at, %hi(D_801E5866)
    addiu $at, $at, %lo(D_801E5866)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lw $t9, 0x10($sp)
    nop
    slt $v0, $v0, $t9
    beq $v0, $zero, .L801B0A50
     addiu $a2, $s0, 0x8C
    lui $at, %hi(D_801E5872)
    addiu $at, $at, %lo(D_801E5872)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lw $v1, 0x64($s0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    addu $v0, $v0, $v1
    bne $a0, $zero, .L801B0A50
     sw $v0, 0x64($s0)
    lui $at, %hi(D_801E5868)
    addiu $at, $at, %lo(D_801E5868)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E5870)
    addiu $at, $at, %lo(D_801E5870)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801E5874)
    addiu $at, $at, %lo(D_801E5874)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801E5876)
    addiu $at, $at, %lo(D_801E5876)
    addu $at, $at, $s1
    lhu $a1, 0x0($at)
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E5868)
    addiu $at, $at, %lo(D_801E5868)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E586C)
    addiu $at, $at, %lo(D_801E586C)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E5872)
    addiu $at, $at, %lo(D_801E5872)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_801E586C)
    addiu $at, $at, %lo(D_801E586C)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E5872)
    addiu $at, $at, %lo(D_801E5872)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    lhu $v0, 0x0($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0xE($a3)
.L801B0A50:
    lui $a0, %hi(D_801E5868)
    addiu $a0, $a0, %lo(D_801E5868)
    addu $a0, $s1, $a0
    addu $a1, $s6, $zero
    sw $t0, 0x38($sp)
    sw $t1, 0x3C($sp)
    sw $t2, 0x40($sp)
    sw $t3, 0x44($sp)
    sw $t7, 0x48($sp)
    jal BuildQuake3PieceMatrix
     sw $t8, 0x4C($sp)
    lw $t9, 0x58($sp)
    nop
    lw $t4, 0x0($t9)
    lw $t5, 0x4($t9)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($t9)
    lw $t5, 0xC($t9)
    lw $t6, 0x10($t9)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lhu $t4, 0x0($s6)
    lhu $t5, 0x6($s6)
    lhu $t6, 0xC($s6)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($s6)
    sh $t5, 0x6($s6)
    sh $t6, 0xC($s6)
    addiu $v0, $s0, 0x4E
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($v0)
    sh $t5, 0x6($v0)
    sh $t6, 0xC($v0)
    addiu $v0, $s0, 0x50
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($v0)
    sh $t5, 0x6($v0)
    sh $t6, 0xC($v0)
    lw $t4, 0x14($t9)
    lw $t5, 0x18($t9)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($t9)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $v0, $s0, 0x60
    lhu $t5, 0x4($v0)
    lhu $t4, 0x0($v0)
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    mtc2 $t4, $0
    lwc2 $1, 0x8($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    swc2 $9, 0x0($v0)
    swc2 $10, 0x4($v0)
    swc2 $11, 0x8($v0)
    lw $t4, 0x0($s6)
    lw $t5, 0x4($s6)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s6)
    lw $t5, 0xC($s6)
    lw $t6, 0x10($s6)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s6)
    lw $t5, 0x18($s6)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s6)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $a0, $s0, 0xB4
    addiu $v1, $s0, 0xBC
    addiu $v0, $s0, 0xC4
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    ori $v0, $zero, 0x7
    sb $v0, -0x15($s2)
    ori $v0, $zero, 0x24
    sb $v0, -0x11($s2)
    lh $v0, 0x0($s5)
    lw $t2, 0x40($sp)
    lw $t0, 0x38($sp)
    lw $t1, 0x3C($sp)
    lw $t3, 0x44($sp)
    lw $t7, 0x48($sp)
    lw $t8, 0x4C($sp)
    slt $v0, $v0, $t2
    beq $v0, $zero, .L801B0C68
     lui $v1, 0x2600
    lw $t9, 0x28($sp)
    j .L801B0C7C
     sw $t9, -0x14($s2)
.L801B0C68:
    lw $t9, 0x28($sp)
    nop
    subu $v0, $t9, $t7
    or $v0, $v0, $v1
    sw $v0, -0x14($s2)
.L801B0C7C:
    lhu $v0, -0x2($s4)
    lw $v1, 0x10($s0)
    nop
    or $v0, $v0, $v1
    sw $v0, -0x4($s2)
    lw $v0, -0x6($s4)
    nop
    sw $v0, -0xC($s2)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, 0x0($s4)
    nop
    sh $v0, 0x4($s2)
    addiu $v0, $s0, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($s0)
    nop
    blez $v0, .L801B0D54
     addiu $v1, $s3, 0x8
    addiu $v0, $s3, 0x10
    swc2 $12, 0x0($v1)
    swc2 $13, 0x0($v0)
    swc2 $14, 0x0($s2)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $s0, 0x1C
    swc2 $7, 0x0($v0)
    lui $a1, 0xFF00
    addiu $s2, $s2, 0x20
    and $a0, $s3, $t1
    lw $v0, 0x1C($s0)
    lw $t9, 0x20($sp)
    lw $v1, 0x4($s0)
    srav $v0, $v0, $t9
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s3)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a1
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($s3)
    lw $v1, 0x1C($s0)
    lw $v0, 0x4($s0)
    srav $v1, $v1, $t9
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $s3, $s3, 0x20
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B0D54:
    addiu $s7, $s7, 0x1
    addiu $s5, $s5, 0x18
    addiu $s1, $s1, 0x18
    addiu $fp, $fp, 0x1
    addiu $s4, $s4, 0x10
    lw $t9, 0x18($sp)
    nop
    slt $v0, $s7, $t9
    bne $v0, $zero, .L801B0770
     addiu $t0, $t0, 0x10
.L801B0D7C:
    addu $v0, $t0, $zero
    sw $fp, 0x24($s0)
    sw $s3, 0xC($s0)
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

# @routine m_queig 801B1100 DrawQuake3Quads
# WHAT IT DOES: Moves and draws the pieces that were faces with four corners.
# HOW: As the triangles. The fourth corner is worked out on its own, and only for a face that is turned to the camera.
# Entry: the drawing work, the points, the list of faces, frames since the rock broke. Exit: where the list ends; packets are added.
.section .text.DrawQuake3Quads, "ax", @progbits
.globl DrawQuake3Quads
DrawQuake3Quads:
    addiu $sp, $sp, -0x88
    sw $s0, 0x60($sp)
    addu $s0, $a0, $zero
    sw $s7, 0x7C($sp)
    addu $s7, $a1, $zero
    addu $t9, $zero, $zero
    lui $t0, 0x2C80
    ori $t0, $t0, 0x8080
    addiu $t2, $a2, 0x4
    ori $v0, $zero, 0xE
    sw $ra, 0x84($sp)
    sw $fp, 0x80($sp)
    sw $s6, 0x78($sp)
    sw $s5, 0x74($sp)
    sw $s4, 0x70($sp)
    sw $s3, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $a3, 0x10($sp)
    sw $t0, 0x28($sp)
    lw $t1, 0x24($s0)
    lw $v1, 0x8($s0)
    lw $s4, 0xC($s0)
    subu $v0, $v0, $v1
    sw $v0, 0x20($sp)
    lhu $t0, 0x0($a2)
    nop
    sw $t0, 0x18($sp)
    lw $t8, 0x8C($s0)
    lw $t7, 0x28($s0)
    beq $t0, $zero, .L801B1858
     addu $fp, $zero, $zero
    addiu $s6, $s0, 0x4C
    addiu $t0, $s0, 0x2C
    sw $t0, 0x30($sp)
    lui $t3, 0xFF
    ori $t3, $t3, 0xFFFF
    addiu $s3, $a2, 0x14
    sll $v0, $t1, 1
    addu $v0, $v0, $t1
    sll $v0, $v0, 3
    lui $v1, %hi(D_801E586E)
    addiu $v1, $v1, %lo(D_801E586E)
    addu $s5, $v0, $v1
    addu $s1, $v0, $zero
    addiu $s2, $s4, 0x20
.L801B11B8:
    lh $a0, 0x0($s5)
    nop
    slt $v0, $a0, $t7
    bne $v0, $zero, .L801B1204
     subu $a0, $a0, $t7
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $t9, $v0, 1
    lui $v0, 0x80
    ori $v0, $v0, 0x8080
    slt $v0, $v0, $t9
    bne $v0, $zero, .L801B1830
     nop
.L801B1204:
    lui $v0, %hi(quake3_pieces)
    addiu $v0, $v0, %lo(quake3_pieces)
    addu $v0, $s1, $v0
    addu $t0, $v0, $zero
    sw $v0, 0x58($sp)
    lwl $v0, 0x3($t0)
    lwr $v0, 0x0($t0)
    lwl $v1, 0x7($t0)
    lwr $v1, 0x4($t0)
    swl $v0, 0xD7($s0)
    swr $v0, 0xD4($s0)
    swl $v1, 0xDB($s0)
    swr $v1, 0xD8($s0)
    lhu $v0, 0x0($t2)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xB7($s0)
    swr $v1, 0xB4($s0)
    swl $a0, 0xBB($s0)
    swr $a0, 0xB8($s0)
    lhu $v0, 0xB4($s0)
    lhu $v1, 0xD4($s0)
    lhu $a0, 0xD6($s0)
    lhu $a1, 0xD8($s0)
    subu $v0, $v0, $v1
    sh $v0, 0xB4($s0)
    lhu $v0, 0xB6($s0)
    lhu $v1, 0xB8($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xB6($s0)
    sh $v1, 0xB8($s0)
    lhu $v0, -0xE($s3)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xBF($s0)
    swr $v1, 0xBC($s0)
    swl $a0, 0xC3($s0)
    swr $a0, 0xC0($s0)
    lhu $v0, 0xBC($s0)
    lhu $v1, 0xD4($s0)
    lhu $a0, 0xD6($s0)
    lhu $a1, 0xD8($s0)
    subu $v0, $v0, $v1
    sh $v0, 0xBC($s0)
    lhu $v0, 0xBE($s0)
    lhu $v1, 0xC0($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xBE($s0)
    sh $v1, 0xC0($s0)
    lhu $v0, -0xC($s3)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xC7($s0)
    swr $v1, 0xC4($s0)
    swl $a0, 0xCB($s0)
    swr $a0, 0xC8($s0)
    lhu $v0, 0xC4($s0)
    lhu $a0, 0xD4($s0)
    lhu $v1, 0xC6($s0)
    lhu $a1, 0xD6($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xC4($s0)
    sh $v1, 0xC6($s0)
    lhu $v0, 0xC8($s0)
    lhu $v1, 0xD8($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xC8($s0)
    lhu $v0, -0xA($s3)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xCF($s0)
    swr $v1, 0xCC($s0)
    swl $a0, 0xD3($s0)
    swr $a0, 0xD0($s0)
    lh $v0, 0xD4($s0)
    nop
    mult $v0, $t8
    mflo $a2
    lh $v0, 0xD6($s0)
    nop
    mult $v0, $t8
    lhu $v1, 0xD4($s0)
    lh $a0, 0xD8($s0)
    lhu $a1, 0xD8($s0)
    lhu $v0, 0xCC($s0)
    sra $a2, $a2, 12
    subu $v0, $v0, $v1
    sh $v0, 0xCC($s0)
    mflo $a3
    lhu $v0, 0xCE($s0)
    lhu $v1, 0xD0($s0)
    mult $a0, $t8
    lhu $a0, 0xD6($s0)
    subu $v1, $v1, $a1
    sh $v1, 0xD0($s0)
    subu $v0, $v0, $a0
    sh $v0, 0xCE($s0)
    lh $v0, 0xAC($s0)
    lh $v1, 0xB0($s0)
    addu $a2, $a2, $v0
    lh $v0, 0xAE($s0)
    sra $a3, $a3, 12
    sw $a2, 0x60($s0)
    addu $a3, $a3, $v0
    sw $a3, 0x64($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sw $v0, 0x68($s0)
    lui $at, %hi(D_801E5866)
    addiu $at, $at, %lo(D_801E5866)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lw $t0, 0x10($sp)
    nop
    slt $v0, $v0, $t0
    beq $v0, $zero, .L801B1500
     addiu $a2, $s0, 0x8C
    lui $at, %hi(D_801E5872)
    addiu $at, $at, %lo(D_801E5872)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lw $v1, 0x64($s0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    addu $v0, $v0, $v1
    bne $a0, $zero, .L801B1500
     sw $v0, 0x64($s0)
    lui $at, %hi(D_801E5868)
    addiu $at, $at, %lo(D_801E5868)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E5870)
    addiu $at, $at, %lo(D_801E5870)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801E5874)
    addiu $at, $at, %lo(D_801E5874)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801E5876)
    addiu $at, $at, %lo(D_801E5876)
    addu $at, $at, $s1
    lhu $a1, 0x0($at)
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E5868)
    addiu $at, $at, %lo(D_801E5868)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E586C)
    addiu $at, $at, %lo(D_801E586C)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E5872)
    addiu $at, $at, %lo(D_801E5872)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_801E586C)
    addiu $at, $at, %lo(D_801E586C)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E5872)
    addiu $at, $at, %lo(D_801E5872)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    lhu $v0, 0x0($s5)
    lw $t0, 0x58($sp)
    addiu $v0, $v0, 0x1
    sh $v0, 0xE($t0)
.L801B1500:
    lui $a0, %hi(D_801E5868)
    addiu $a0, $a0, %lo(D_801E5868)
    addu $a0, $s1, $a0
    addu $a1, $s6, $zero
    sw $t1, 0x40($sp)
    sw $t2, 0x44($sp)
    sw $t3, 0x48($sp)
    sw $t7, 0x4C($sp)
    sw $t8, 0x50($sp)
    jal BuildQuake3PieceMatrix
     sw $t9, 0x54($sp)
    lw $t0, 0x30($sp)
    nop
    lw $t4, 0x0($t0)
    lw $t5, 0x4($t0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($t0)
    lw $t5, 0xC($t0)
    lw $t6, 0x10($t0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lhu $t4, 0x0($s6)
    lhu $t5, 0x6($s6)
    lhu $t6, 0xC($s6)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($s6)
    sh $t5, 0x6($s6)
    sh $t6, 0xC($s6)
    addiu $v0, $s0, 0x4E
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($v0)
    sh $t5, 0x6($v0)
    sh $t6, 0xC($v0)
    addiu $v0, $s0, 0x50
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($v0)
    sh $t5, 0x6($v0)
    sh $t6, 0xC($v0)
    lw $t4, 0x14($t0)
    lw $t5, 0x18($t0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($t0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $v0, $s0, 0x60
    lhu $t5, 0x4($v0)
    lhu $t4, 0x0($v0)
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    mtc2 $t4, $0
    lwc2 $1, 0x8($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    swc2 $9, 0x0($v0)
    swc2 $10, 0x4($v0)
    swc2 $11, 0x8($v0)
    lw $t4, 0x0($s6)
    lw $t5, 0x4($s6)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s6)
    lw $t5, 0xC($s6)
    lw $t6, 0x10($s6)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s6)
    lw $t5, 0x18($s6)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s6)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $a0, $s0, 0xB4
    addiu $v1, $s0, 0xBC
    addiu $v0, $s0, 0xC4
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    ori $v0, $zero, 0x9
    sb $v0, -0x1D($s2)
    ori $v0, $zero, 0x2C
    sb $v0, -0x19($s2)
    lh $v0, 0x0($s5)
    lw $t7, 0x4C($sp)
    lw $t1, 0x40($sp)
    lw $t2, 0x44($sp)
    lw $t3, 0x48($sp)
    lw $t8, 0x50($sp)
    lw $t9, 0x54($sp)
    slt $v0, $v0, $t7
    beq $v0, $zero, .L801B1718
     lui $v1, 0x2E00
    lw $t0, 0x28($sp)
    j .L801B172C
     sw $t0, -0x1C($s2)
.L801B1718:
    lw $t0, 0x28($sp)
    nop
    subu $v0, $t0, $t9
    or $v0, $v0, $v1
    sw $v0, -0x1C($s2)
.L801B172C:
    lhu $v0, -0x4($s3)
    lw $v1, 0x10($s0)
    nop
    or $v0, $v0, $v1
    sw $v0, -0xC($s2)
    lw $v0, -0x8($s3)
    nop
    sw $v0, -0x14($s2)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, -0x2($s3)
    nop
    sh $v0, -0x4($s2)
    lhu $v0, 0x0($s3)
    nop
    sh $v0, 0x4($s2)
    addiu $v0, $s0, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($s0)
    nop
    blez $v0, .L801B1830
     addiu $a0, $s4, 0x8
    addiu $v1, $s4, 0x10
    addiu $v0, $s4, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    addiu $v0, $s0, 0xCC
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    swc2 $14, 0x0($s2)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $s0, 0x1C
    swc2 $7, 0x0($v0)
    lui $a1, 0xFF00
    addiu $s2, $s2, 0x28
    and $a0, $s4, $t3
    lw $v0, 0x1C($s0)
    lw $t0, 0x20($sp)
    lw $v1, 0x4($s0)
    srav $v0, $v0, $t0
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s4)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a1
    and $v0, $v0, $t3
    or $v1, $v1, $v0
    sw $v1, 0x0($s4)
    lw $v1, 0x1C($s0)
    lw $v0, 0x4($s0)
    srav $v1, $v1, $t0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $s4, $s4, 0x28
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B1830:
    addiu $fp, $fp, 0x1
    addiu $s5, $s5, 0x18
    addiu $s1, $s1, 0x18
    addiu $t1, $t1, 0x1
    addiu $s3, $s3, 0x14
    lw $t0, 0x18($sp)
    nop
    slt $v0, $fp, $t0
    bne $v0, $zero, .L801B11B8
     addiu $t2, $t2, 0x14
.L801B1858:
    addu $v0, $t2, $zero
    sw $t1, 0x24($s0)
    sw $s4, 0xC($s0)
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
