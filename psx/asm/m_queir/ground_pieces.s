# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_queir 801B0094 PrepareQuake2Triangles
# WHAT IT DOES: Makes a piece of every triangle of the ground.
# HOW: The middle of the three corners is the piece's place. The nearer it lies to the middle of the ground the sooner it starts and the faster it
#      goes. A random number gives the turns about x and z, forwards or backwards, and one third more speed or none.
# Entry: the setup, the points, the list of triangles. Exit: where the next list begins; the number of pieces grows.
.section .text.PrepareQuake2Triangles, "ax", @progbits
.globl PrepareQuake2Triangles
PrepareQuake2Triangles:
    addiu $sp, $sp, -0x50
    sw $s7, 0x44($sp)
    addu $s7, $a1, $zero
    sw $s5, 0x3C($sp)
    addiu $s5, $a2, 0x4
    sw $fp, 0x48($sp)
    lui $fp, 0x2
    ori $fp, $fp, 0x4B90
    sw $ra, 0x4C($sp)
    sw $s6, 0x40($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sw $a0, 0x10($sp)
    lhu $t2, 0x0($a2)
    nop
    sw $t2, 0x18($sp)
    lw $s3, 0x24($a0)
    beq $t2, $zero, .L801B02FC
     addu $s4, $zero, $zero
    lui $s6, 0x5555
    ori $s6, $s6, 0x5556
    addiu $s2, $a2, 0x8
    sll $v0, $s3, 1
    addu $v0, $v0, $s3
    sll $s1, $v0, 3
.L801B0104:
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
    sra $v1, $v1, 31
    subu $a2, $a2, $v1
    mult $a2, $a2
    mflo $v1
    sra $a0, $a0, 31
    subu $a1, $a1, $a0
    mult $a1, $a1
    sra $v0, $s0, 31
    subu $s0, $a3, $v0
    mflo $v0
    lui $at, %hi(D_801DC4AE)
    addiu $at, $at, %lo(D_801DC4AE)
    addu $at, $at, $s1
    sh $s0, 0x0($at)
    addu $v1, $v1, $v0
    div $zero, $v1, $fp
    bne $fp, $zero, .L801B01C0
     nop
    break 7
.L801B01C0:
    addiu $at, $zero, -0x1
    bne $fp, $at, .L801B01D8
     lui $at, 0x8000
    bne $v1, $at, .L801B01D8
     nop
    break 6
.L801B01D8:
    mflo $s0
    lui $at, %hi(quake2_pieces)
    addiu $at, $at, %lo(quake2_pieces)
    addu $at, $at, $s1
    sh $a2, 0x0($at)
    lui $at, %hi(D_801DC4B0)
    addiu $at, $at, %lo(D_801DC4B0)
    addu $at, $at, $s1
    sh $a1, 0x0($at)
    lui $v0, %hi(quake2_pieces)
    addiu $v0, $v0, %lo(quake2_pieces)
    addu $v0, $s1, $v0
    lui $at, %hi(D_801DC4B2)
    addiu $at, $at, %lo(D_801DC4B2)
    addu $at, $at, $s1
    sh $s0, 0x0($at)
    sh $zero, 0xE($v0)
    sh $zero, 0xC($v0)
    sh $zero, 0xA($v0)
    lui $at, %hi(D_801DC4B4)
    addiu $at, $at, %lo(D_801DC4B4)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    jal func_80042DA8
     nop
    addu $a0, $v0, $zero
    andi $v0, $a0, 0x800
    beq $v0, $zero, .L801B0254
     andi $v0, $a0, 0x7
    j .L801B025C
     sll $v0, $v0, 4
.L801B0254:
    sll $v0, $v0, 4
    subu $v0, $zero, $v0
.L801B025C:
    lui $at, %hi(D_801DC4BC)
    addiu $at, $at, %lo(D_801DC4BC)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801DC4BE)
    addiu $at, $at, %lo(D_801DC4BE)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    lui $v0, 0x20
    ori $v0, $v0, 0x4080
    and $v0, $a0, $v0
    beq $v0, $zero, .L801B0298
     sll $v0, $a0, 1
    j .L801B02A0
     andi $v0, $v0, 0x70
.L801B0298:
    andi $v0, $v0, 0x70
    subu $v0, $zero, $v0
.L801B02A0:
    lui $at, %hi(D_801DC4C0)
    addiu $at, $at, %lo(D_801DC4C0)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    ori $v1, $zero, 0x1C
    subu $v1, $v1, $s0
    andi $v0, $a0, 0x1
    addiu $v0, $v0, 0x3
    mult $v1, $v0
    addiu $s3, $s3, 0x1
    addiu $s2, $s2, 0x10
    addiu $s5, $s5, 0x10
    addiu $s4, $s4, 0x1
    mflo $v0
    lui $at, %hi(D_801DC4C2)
    addiu $at, $at, %lo(D_801DC4C2)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lw $t2, 0x18($sp)
    nop
    slt $v0, $s4, $t2
    bne $v0, $zero, .L801B0104
     addiu $s1, $s1, 0x18
.L801B02FC:
    lw $t2, 0x10($sp)
    addu $v0, $s5, $zero
    sw $s3, 0x24($t2)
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

# @routine m_queir 801B033C PrepareQuake2Quads
# WHAT IT DOES: Makes a piece of every face with four corners of the ground.
# HOW: As the triangles, with the middle of four corners.
# Entry: the setup, the points, the list of faces. Exit: where the list ends; the number of pieces grows.
.section .text.PrepareQuake2Quads, "ax", @progbits
.globl PrepareQuake2Quads
PrepareQuake2Quads:
    addiu $sp, $sp, -0x48
    sw $s3, 0x2C($sp)
    addu $s3, $a1, $zero
    sw $s6, 0x38($sp)
    addiu $s6, $a2, 0x4
    sw $s7, 0x3C($sp)
    lui $s7, 0x2
    ori $s7, $s7, 0x4B90
    sw $s5, 0x34($sp)
    sw $ra, 0x44($sp)
    sw $fp, 0x40($sp)
    sw $s4, 0x30($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sw $a0, 0x10($sp)
    lhu $fp, 0x0($a2)
    lw $s4, 0x24($a0)
    beq $fp, $zero, .L801B05AC
     addu $s5, $zero, $zero
    addiu $s2, $a2, 0xA
    sll $v0, $s4, 1
    addu $v0, $v0, $s4
    sll $s1, $v0, 3
.L801B039C:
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
    bgez $t3, .L801B0420
     addu $v0, $t3, $zero
    addiu $v0, $t3, 0x3
.L801B0420:
    sra $t3, $v0, 2
    bgez $s0, .L801B0430
     addu $v0, $s0, $zero
    addiu $v0, $s0, 0x3
.L801B0430:
    sra $s0, $v0, 2
    bgez $t2, .L801B0440
     addu $v1, $t2, $zero
    addiu $v1, $t2, 0x3
.L801B0440:
    mult $t3, $t3
    mflo $v0
    sra $t2, $v1, 2
    mult $t2, $t2
    mflo $v1
    lui $at, %hi(D_801DC4AE)
    addiu $at, $at, %lo(D_801DC4AE)
    addu $at, $at, $s1
    sh $s0, 0x0($at)
    addu $v0, $v0, $v1
    div $zero, $v0, $s7
    bne $s7, $zero, .L801B0478
     nop
    break 7
.L801B0478:
    addiu $at, $zero, -0x1
    bne $s7, $at, .L801B0490
     lui $at, 0x8000
    bne $v0, $at, .L801B0490
     nop
    break 6
.L801B0490:
    mflo $s0
    lui $at, %hi(quake2_pieces)
    addiu $at, $at, %lo(quake2_pieces)
    addu $at, $at, $s1
    sh $t3, 0x0($at)
    lui $at, %hi(D_801DC4B0)
    addiu $at, $at, %lo(D_801DC4B0)
    addu $at, $at, $s1
    sh $t2, 0x0($at)
    lui $v0, %hi(quake2_pieces)
    addiu $v0, $v0, %lo(quake2_pieces)
    addu $v0, $s1, $v0
    lui $at, %hi(D_801DC4B2)
    addiu $at, $at, %lo(D_801DC4B2)
    addu $at, $at, $s1
    sh $s0, 0x0($at)
    sh $zero, 0xE($v0)
    sh $zero, 0xC($v0)
    sh $zero, 0xA($v0)
    lui $at, %hi(D_801DC4B4)
    addiu $at, $at, %lo(D_801DC4B4)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    jal func_80042DA8
     nop
    addu $a0, $v0, $zero
    andi $v0, $a0, 0x800
    beq $v0, $zero, .L801B050C
     andi $v0, $a0, 0x7
    j .L801B0514
     sll $v0, $v0, 4
.L801B050C:
    sll $v0, $v0, 4
    subu $v0, $zero, $v0
.L801B0514:
    lui $at, %hi(D_801DC4BC)
    addiu $at, $at, %lo(D_801DC4BC)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801DC4BE)
    addiu $at, $at, %lo(D_801DC4BE)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    lui $v0, 0x20
    ori $v0, $v0, 0x4080
    and $v0, $a0, $v0
    beq $v0, $zero, .L801B0550
     sll $v0, $a0, 1
    j .L801B0558
     andi $v0, $v0, 0x70
.L801B0550:
    andi $v0, $v0, 0x70
    subu $v0, $zero, $v0
.L801B0558:
    lui $at, %hi(D_801DC4C0)
    addiu $at, $at, %lo(D_801DC4C0)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    ori $v1, $zero, 0x1C
    subu $v1, $v1, $s0
    andi $v0, $a0, 0x1
    addiu $v0, $v0, 0x3
    mult $v1, $v0
    addiu $s4, $s4, 0x1
    addiu $s2, $s2, 0x14
    addiu $s6, $s6, 0x14
    addiu $s5, $s5, 0x1
    mflo $v0
    lui $at, %hi(D_801DC4C2)
    addiu $at, $at, %lo(D_801DC4C2)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    slt $v0, $s5, $fp
    bne $v0, $zero, .L801B039C
     addiu $s1, $s1, 0x18
.L801B05AC:
    lw $t4, 0x10($sp)
    addu $v0, $s6, $zero
    sw $s4, 0x24($t4)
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

# @routine m_queir 801B0668 DrawQuake2Triangles
# WHAT IT DOES: Moves and draws the pieces that were triangles.
# HOW: The corners are taken from the piece's middle, so that it turns about itself. Once its delay is over a piece turns and rises at a steady
#      speed, and grows older. From its seventh frame on it is half clear and gets darker until it is gone; then it is left out. The place of the
#      whole ground is turned by the camera and added last.
# Entry: the drawing work, the points, the list of triangles, the frame the delays are measured with. Exit: where the next list begins; packets
#      are added.
.section .text.DrawQuake2Triangles, "ax", @progbits
.globl DrawQuake2Triangles
DrawQuake2Triangles:
    addiu $sp, $sp, -0x78
    sw $s0, 0x50($sp)
    addu $s0, $a0, $zero
    addu $t7, $a1, $zero
    addu $t3, $zero, $zero
    lui $t9, 0x2480
    ori $t9, $t9, 0x8080
    addiu $t0, $a2, 0x4
    sw $s7, 0x6C($sp)
    addu $s7, $zero, $zero
    ori $v1, $zero, 0xE
    sw $ra, 0x74($sp)
    sw $fp, 0x70($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $a3, 0x10($sp)
    lw $fp, 0x24($s0)
    lw $s3, 0xC($s0)
    lw $v0, 0x8($s0)
    lhu $t8, 0x0($a2)
    subu $v1, $v1, $v0
    sw $t8, 0x18($sp)
    beq $t8, $zero, .L801B0D4C
     sw $v1, 0x48($sp)
    addiu $s6, $s0, 0x48
    addiu $t2, $s0, 0x28
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    addiu $s4, $a2, 0x12
    sll $v0, $fp, 1
    addu $v0, $v0, $fp
    sll $v0, $v0, 3
    lui $v1, %hi(D_801DC4BA)
    addiu $v1, $v1, %lo(D_801DC4BA)
    addu $s5, $v0, $v1
    addu $s1, $v0, $zero
    addiu $s2, $s3, 0x18
.L801B070C:
    lh $a0, 0x0($s5)
    nop
    slti $v0, $a0, 0x7
    bne $v0, $zero, .L801B0758
     addiu $a0, $a0, -0x7
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $t3, $v0, 1
    lui $v0, 0x80
    ori $v0, $v0, 0x8080
    slt $v0, $v0, $t3
    bne $v0, $zero, .L801B0D24
     nop
.L801B0758:
    lui $v0, %hi(quake2_pieces)
    addiu $v0, $v0, %lo(quake2_pieces)
    addu $a3, $s1, $v0
    lwl $v0, 0x3($a3)
    lwr $v0, 0x0($a3)
    lwl $v1, 0x7($a3)
    lwr $v1, 0x4($a3)
    swl $v0, 0xB3($s0)
    swr $v0, 0xB0($s0)
    swl $v1, 0xB7($s0)
    swr $v1, 0xB4($s0)
    lhu $v0, 0x0($t0)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x93($s0)
    swr $v1, 0x90($s0)
    swl $a0, 0x97($s0)
    swr $a0, 0x94($s0)
    lhu $v0, 0x90($s0)
    lhu $v1, 0xB0($s0)
    lhu $a0, 0xB2($s0)
    lhu $a1, 0xB4($s0)
    subu $v0, $v0, $v1
    sh $v0, 0x90($s0)
    lhu $v0, 0x92($s0)
    lhu $v1, 0x94($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0x92($s0)
    sh $v1, 0x94($s0)
    lhu $v0, -0xC($s4)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x9B($s0)
    swr $v1, 0x98($s0)
    swl $a0, 0x9F($s0)
    swr $a0, 0x9C($s0)
    lhu $v0, 0x98($s0)
    lhu $v1, 0xB0($s0)
    lhu $a0, 0xB2($s0)
    lhu $a1, 0xB4($s0)
    subu $v0, $v0, $v1
    sh $v0, 0x98($s0)
    lhu $v0, 0x9A($s0)
    lhu $v1, 0x9C($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0x9A($s0)
    sh $v1, 0x9C($s0)
    lhu $v0, -0xA($s4)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xA3($s0)
    swr $v1, 0xA0($s0)
    swl $a0, 0xA7($s0)
    swr $a0, 0xA4($s0)
    lhu $v0, 0xA0($s0)
    lhu $a0, 0xB0($s0)
    lhu $v1, 0xA2($s0)
    lhu $a1, 0xB2($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xA0($s0)
    sh $v1, 0xA2($s0)
    lhu $v0, 0xA4($s0)
    lhu $v1, 0xB4($s0)
    lh $a0, 0xB0($s0)
    lh $a1, 0xB4($s0)
    subu $v0, $v0, $v1
    sh $v0, 0xA4($s0)
    sw $a0, 0x5C($s0)
    sw $a1, 0x64($s0)
    lui $at, %hi(D_801DC4B2)
    addiu $at, $at, %lo(D_801DC4B2)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lw $t8, 0x10($sp)
    nop
    slt $v0, $v0, $t8
    beq $v0, $zero, .L801B09A4
     nop
    lh $v0, 0xB2($s0)
    lui $at, %hi(D_801DC4BE)
    addiu $at, $at, %lo(D_801DC4BE)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    addu $v0, $v0, $v1
    bne $a0, $zero, .L801B09B0
     sw $v0, 0x60($s0)
    lui $at, %hi(D_801DC4B4)
    addiu $at, $at, %lo(D_801DC4B4)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801DC4BC)
    addiu $at, $at, %lo(D_801DC4BC)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801DC4C0)
    addiu $at, $at, %lo(D_801DC4C0)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801DC4C2)
    addiu $at, $at, %lo(D_801DC4C2)
    addu $at, $at, $s1
    lhu $a1, 0x0($at)
    addu $v0, $v0, $v1
    lui $at, %hi(D_801DC4B4)
    addiu $at, $at, %lo(D_801DC4B4)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801DC4B8)
    addiu $at, $at, %lo(D_801DC4B8)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801DC4BE)
    addiu $at, $at, %lo(D_801DC4BE)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    addu $v0, $v0, $a0
    subu $v1, $v1, $a1
    lui $at, %hi(D_801DC4B8)
    addiu $at, $at, %lo(D_801DC4B8)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801DC4BE)
    addiu $at, $at, %lo(D_801DC4BE)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    lhu $v0, 0x0($s5)
    nop
    addiu $v0, $v0, 0x1
    j .L801B09B0
     sh $v0, 0xE($a3)
.L801B09A4:
    lh $v0, 0xB2($s0)
    nop
    sw $v0, 0x60($s0)
.L801B09B0:
    lui $a0, %hi(D_801DC4B4)
    addiu $a0, $a0, %lo(D_801DC4B4)
    addu $a0, $s1, $a0
    addu $a1, $s6, $zero
    sw $t0, 0x28($sp)
    sw $t1, 0x2C($sp)
    sw $t2, 0x30($sp)
    sw $t3, 0x34($sp)
    sw $t7, 0x38($sp)
    jal BuildQuake2PieceTurn
     sw $t9, 0x40($sp)
    lw $t2, 0x30($sp)
    nop
    lw $t4, 0x0($t2)
    lw $t5, 0x4($t2)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($t2)
    lw $t5, 0xC($t2)
    lw $t6, 0x10($t2)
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
    addiu $v0, $s0, 0x4A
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
    addiu $v0, $s0, 0x4C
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
    lw $t4, 0x14($t2)
    lw $t5, 0x18($t2)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($t2)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $v0, $s0, 0x5C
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
    lw $t4, 0x0($t2)
    lw $t5, 0x4($t2)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($t2)
    lw $t5, 0xC($t2)
    lw $t6, 0x10($t2)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    addiu $v0, $s0, 0x88
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    addiu $v0, $s0, 0x78
    swc2 $25, 0x0($v0)
    swc2 $26, 0x4($v0)
    swc2 $27, 0x8($v0)
    lw $v0, 0x5C($s0)
    lw $v1, 0x78($s0)
    lw $a0, 0x7C($s0)
    lw $a1, 0x80($s0)
    addu $v0, $v0, $v1
    sw $v0, 0x5C($s0)
    lw $v0, 0x60($s0)
    lw $v1, 0x64($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sw $v0, 0x60($s0)
    sw $v1, 0x64($s0)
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
    addiu $a0, $s0, 0x90
    addiu $v1, $s0, 0x98
    addiu $v0, $s0, 0xA0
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
    lw $t0, 0x28($sp)
    lw $t1, 0x2C($sp)
    lw $t3, 0x34($sp)
    lw $t7, 0x38($sp)
    lw $t9, 0x40($sp)
    slti $v0, $v0, 0x7
    beq $v0, $zero, .L801B0C40
     subu $v0, $t9, $t3
    j .L801B0C4C
     sw $t9, -0x14($s2)
.L801B0C40:
    lui $v1, 0x2600
    or $v0, $v0, $v1
    sw $v0, -0x14($s2)
.L801B0C4C:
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
    blez $v0, .L801B0D24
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
    lw $t8, 0x48($sp)
    lw $v1, 0x4($s0)
    srav $v0, $v0, $t8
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
    srav $v1, $v1, $t8
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $s3, $s3, 0x20
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B0D24:
    addiu $s7, $s7, 0x1
    addiu $s5, $s5, 0x18
    addiu $s1, $s1, 0x18
    addiu $fp, $fp, 0x1
    addiu $s4, $s4, 0x10
    lw $t8, 0x18($sp)
    nop
    slt $v0, $s7, $t8
    bne $v0, $zero, .L801B070C
     addiu $t0, $t0, 0x10
.L801B0D4C:
    addu $v0, $t0, $zero
    sw $fp, 0x24($s0)
    sw $s3, 0xC($s0)
    lw $ra, 0x74($sp)
    lw $fp, 0x70($sp)
    lw $s7, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_queir 801B0ECC BuildQuake2PieceTurn
# WHAT IT DOES: Makes the matrix of a piece from its three angles.
# HOW: The products of the sines and cosines written out, without the library.
# Entry: the angles, the matrix. Exit: the matrix; its place is not touched.
.section .text.BuildQuake2PieceTurn, "ax", @progbits
.globl BuildQuake2PieceTurn
BuildQuake2PieceTurn:
    addiu $sp, $sp, -0x30
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lh $a0, 0x0($s0)
    jal GetQuake2Cosine
     addu $s5, $a1, $zero
    lh $a0, 0x2($s0)
    jal GetQuake2Cosine
     addu $s3, $v0, $zero
    lh $a0, 0x4($s0)
    jal GetQuake2Cosine
     addu $s4, $v0, $zero
    lh $a0, 0x0($s0)
    jal GetQuake2Sine
     addu $s2, $v0, $zero
    lh $a0, 0x2($s0)
    jal GetQuake2Sine
     addu $s1, $v0, $zero
    lh $a0, 0x4($s0)
    jal GetQuake2Sine
     addu $s0, $v0, $zero
    mult $s2, $s4
    mflo $t5
    mult $v0, $s3
    mflo $a3
    subu $a0, $zero, $s0
    mult $s2, $a0
    mflo $v1
    sra $v1, $v1, 12
    mult $v1, $s1
    mflo $t2
    mult $v0, $s1
    mflo $a1
    mult $v1, $s3
    mflo $t3
    subu $v1, $zero, $v0
    mult $v1, $s4
    mflo $t4
    mult $s2, $s3
    mflo $a2
    mult $v0, $a0
    mflo $v0
    sra $v0, $v0, 12
    mult $v0, $s1
    mflo $t0
    mult $s2, $s1
    mflo $a0
    mult $v0, $s3
    mflo $t1
    subu $v0, $zero, $s4
    mult $v0, $s1
    sra $t5, $t5, 12
    sra $a3, $a3, 12
    sra $t2, $t2, 12
    subu $a3, $a3, $t2
    sra $a1, $a1, 12
    sra $t3, $t3, 12
    addu $a1, $a1, $t3
    sra $t4, $t4, 12
    sra $a2, $a2, 12
    sra $t0, $t0, 12
    addu $a2, $a2, $t0
    mflo $v1
    sra $a0, $a0, 12
    addu $v0, $s5, $zero
    mult $s4, $s3
    sra $t1, $t1, 12
    subu $a0, $a0, $t1
    sh $s0, 0x4($v0)
    sh $t5, 0x0($v0)
    sh $a3, 0x6($v0)
    sh $a1, 0xC($v0)
    sh $t4, 0x2($v0)
    sh $a2, 0x8($v0)
    sh $a0, 0xE($v0)
    sra $v1, $v1, 12
    sh $v1, 0xA($v0)
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0x10($v0)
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

# @routine m_queir 801B104C DrawQuake2Quads
# WHAT IT DOES: Moves and draws the pieces that were faces with four corners.
# HOW: As the triangles. The fourth corner is worked out on its own, and only for a face that is turned to the camera.
# Entry: the drawing work, the points, the list of faces, the frame the delays are measured with. Exit: where the list ends; packets are added.
.section .text.DrawQuake2Quads, "ax", @progbits
.globl DrawQuake2Quads
DrawQuake2Quads:
    addiu $sp, $sp, -0x68
    sw $s0, 0x40($sp)
    addu $s0, $a0, $zero
    sw $s7, 0x5C($sp)
    addu $s7, $a1, $zero
    addu $t3, $zero, $zero
    lui $t8, 0x2C80
    ori $t8, $t8, 0x8080
    addiu $t1, $a2, 0x4
    sw $fp, 0x60($sp)
    addu $fp, $zero, $zero
    ori $v1, $zero, 0xE
    sw $ra, 0x64($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $a3, 0x10($sp)
    lw $t0, 0x24($s0)
    lw $s4, 0xC($s0)
    lw $v0, 0x8($s0)
    lhu $t9, 0x0($a2)
    subu $t7, $v1, $v0
    beq $t9, $zero, .L801B17B4
     sw $t9, 0x18($sp)
    addiu $s6, $s0, 0x48
    addiu $t2, $s0, 0x28
    addiu $s3, $a2, 0x14
    sll $v0, $t0, 1
    addu $v0, $v0, $t0
    sll $v0, $v0, 3
    lui $v1, %hi(D_801DC4BA)
    addiu $v1, $v1, %lo(D_801DC4BA)
    addu $s5, $v0, $v1
    addu $s1, $v0, $zero
    addiu $s2, $s4, 0x20
.L801B10E4:
    lh $a0, 0x0($s5)
    nop
    slti $v0, $a0, 0x7
    bne $v0, $zero, .L801B1130
     addiu $a0, $a0, -0x7
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $t3, $v0, 1
    lui $v0, 0x80
    ori $v0, $v0, 0x8080
    slt $v0, $v0, $t3
    bne $v0, $zero, .L801B178C
     nop
.L801B1130:
    lui $v0, %hi(quake2_pieces)
    addiu $v0, $v0, %lo(quake2_pieces)
    addu $a3, $s1, $v0
    lwl $v0, 0x3($a3)
    lwr $v0, 0x0($a3)
    lwl $v1, 0x7($a3)
    lwr $v1, 0x4($a3)
    swl $v0, 0xB3($s0)
    swr $v0, 0xB0($s0)
    swl $v1, 0xB7($s0)
    swr $v1, 0xB4($s0)
    lhu $v0, 0x0($t1)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x93($s0)
    swr $v1, 0x90($s0)
    swl $a0, 0x97($s0)
    swr $a0, 0x94($s0)
    lhu $v0, 0x90($s0)
    lhu $v1, 0xB0($s0)
    lhu $a0, 0xB2($s0)
    lhu $a1, 0xB4($s0)
    subu $v0, $v0, $v1
    sh $v0, 0x90($s0)
    lhu $v0, 0x92($s0)
    lhu $v1, 0x94($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0x92($s0)
    sh $v1, 0x94($s0)
    lhu $v0, -0xE($s3)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x9B($s0)
    swr $v1, 0x98($s0)
    swl $a0, 0x9F($s0)
    swr $a0, 0x9C($s0)
    lhu $v0, 0x98($s0)
    lhu $v1, 0xB0($s0)
    lhu $a0, 0xB2($s0)
    lhu $a1, 0xB4($s0)
    subu $v0, $v0, $v1
    sh $v0, 0x98($s0)
    lhu $v0, 0x9A($s0)
    lhu $v1, 0x9C($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0x9A($s0)
    sh $v1, 0x9C($s0)
    lhu $v0, -0xC($s3)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xA3($s0)
    swr $v1, 0xA0($s0)
    swl $a0, 0xA7($s0)
    swr $a0, 0xA4($s0)
    lhu $v0, 0xA0($s0)
    lhu $a0, 0xB0($s0)
    lhu $v1, 0xA2($s0)
    lhu $a1, 0xB2($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xA0($s0)
    sh $v1, 0xA2($s0)
    lhu $v0, 0xA4($s0)
    lhu $v1, 0xB4($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xA4($s0)
    lhu $v0, -0xA($s3)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xAB($s0)
    swr $v1, 0xA8($s0)
    swl $a0, 0xAF($s0)
    swr $a0, 0xAC($s0)
    lhu $v0, 0xA8($s0)
    lhu $a0, 0xB0($s0)
    lhu $v1, 0xAA($s0)
    lhu $a1, 0xB2($s0)
    subu $v0, $v0, $a0
    sh $v0, 0xA8($s0)
    lhu $v0, 0xAC($s0)
    subu $v1, $v1, $a1
    sh $v1, 0xAA($s0)
    lhu $v1, 0xB4($s0)
    lh $a0, 0xB0($s0)
    lh $a1, 0xB4($s0)
    subu $v0, $v0, $v1
    sh $v0, 0xAC($s0)
    sw $a0, 0x5C($s0)
    sw $a1, 0x64($s0)
    lui $at, %hi(D_801DC4B2)
    addiu $at, $at, %lo(D_801DC4B2)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lw $t9, 0x10($sp)
    nop
    slt $v0, $v0, $t9
    beq $v0, $zero, .L801B13DC
     nop
    lh $v0, 0xB2($s0)
    lui $at, %hi(D_801DC4BE)
    addiu $at, $at, %lo(D_801DC4BE)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    addu $v0, $v0, $v1
    bne $a0, $zero, .L801B13E8
     sw $v0, 0x60($s0)
    lui $at, %hi(D_801DC4B4)
    addiu $at, $at, %lo(D_801DC4B4)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801DC4BC)
    addiu $at, $at, %lo(D_801DC4BC)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801DC4C0)
    addiu $at, $at, %lo(D_801DC4C0)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801DC4C2)
    addiu $at, $at, %lo(D_801DC4C2)
    addu $at, $at, $s1
    lhu $a1, 0x0($at)
    addu $v0, $v0, $v1
    lui $at, %hi(D_801DC4B4)
    addiu $at, $at, %lo(D_801DC4B4)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801DC4B8)
    addiu $at, $at, %lo(D_801DC4B8)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801DC4BE)
    addiu $at, $at, %lo(D_801DC4BE)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    addu $v0, $v0, $a0
    subu $v1, $v1, $a1
    lui $at, %hi(D_801DC4B8)
    addiu $at, $at, %lo(D_801DC4B8)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801DC4BE)
    addiu $at, $at, %lo(D_801DC4BE)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    lhu $v0, 0x0($s5)
    nop
    addiu $v0, $v0, 0x1
    j .L801B13E8
     sh $v0, 0xE($a3)
.L801B13DC:
    lh $v0, 0xB2($s0)
    nop
    sw $v0, 0x60($s0)
.L801B13E8:
    lui $a0, %hi(D_801DC4B4)
    addiu $a0, $a0, %lo(D_801DC4B4)
    addu $a0, $s1, $a0
    addu $a1, $s6, $zero
    sw $t0, 0x28($sp)
    sw $t1, 0x2C($sp)
    sw $t2, 0x30($sp)
    sw $t3, 0x34($sp)
    sw $t7, 0x38($sp)
    jal BuildQuake2PieceTurn
     sw $t8, 0x3C($sp)
    lw $t2, 0x30($sp)
    nop
    lw $t4, 0x0($t2)
    lw $t5, 0x4($t2)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($t2)
    lw $t5, 0xC($t2)
    lw $t6, 0x10($t2)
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
    addiu $v0, $s0, 0x4A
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
    addiu $v0, $s0, 0x4C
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
    lw $t4, 0x14($t2)
    lw $t5, 0x18($t2)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($t2)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $v0, $s0, 0x5C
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
    lw $t4, 0x0($t2)
    lw $t5, 0x4($t2)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($t2)
    lw $t5, 0xC($t2)
    lw $t6, 0x10($t2)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    addiu $v0, $s0, 0x88
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    addiu $v0, $s0, 0x78
    swc2 $25, 0x0($v0)
    swc2 $26, 0x4($v0)
    swc2 $27, 0x8($v0)
    lw $v0, 0x5C($s0)
    lw $v1, 0x78($s0)
    lw $a0, 0x7C($s0)
    lw $a1, 0x80($s0)
    addu $v0, $v0, $v1
    sw $v0, 0x5C($s0)
    lw $v0, 0x60($s0)
    lw $v1, 0x64($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sw $v0, 0x60($s0)
    sw $v1, 0x64($s0)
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
    addiu $a0, $s0, 0x90
    addiu $v1, $s0, 0x98
    addiu $v0, $s0, 0xA0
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
    lw $t0, 0x28($sp)
    lw $t1, 0x2C($sp)
    lw $t3, 0x34($sp)
    lw $t7, 0x38($sp)
    lw $t8, 0x3C($sp)
    slti $v0, $v0, 0x7
    beq $v0, $zero, .L801B1678
     subu $v0, $t8, $t3
    j .L801B1684
     sw $t8, -0x1C($s2)
.L801B1678:
    lui $v1, 0x2E00
    or $v0, $v0, $v1
    sw $v0, -0x1C($s2)
.L801B1684:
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
    blez $v0, .L801B178C
     addiu $a0, $s4, 0x8
    addiu $v1, $s4, 0x10
    addiu $v0, $s4, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    addiu $v0, $s0, 0xA8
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
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a1, 0xFF00
    addiu $s2, $s2, 0x28
    lw $v0, 0x1C($s0)
    lw $v1, 0x4($s0)
    srav $v0, $v0, $t7
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s4)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    and $a0, $s4, $a0
    sw $v1, 0x0($s4)
    lw $v1, 0x1C($s0)
    lw $v0, 0x4($s0)
    srav $v1, $v1, $t7
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $s4, $s4, 0x28
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B178C:
    addiu $fp, $fp, 0x1
    addiu $s5, $s5, 0x18
    addiu $s1, $s1, 0x18
    addiu $t0, $t0, 0x1
    addiu $s3, $s3, 0x14
    lw $t9, 0x18($sp)
    nop
    slt $v0, $fp, $t9
    bne $v0, $zero, .L801B10E4
     addiu $t1, $t1, 0x14
.L801B17B4:
    addu $v0, $t1, $zero
    sw $t0, 0x24($s0)
    sw $s4, 0xC($s0)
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
