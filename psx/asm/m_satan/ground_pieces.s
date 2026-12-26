# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_satan 801B0BF8 PrepareSatanSlamTrianglePieces
# WHAT IT DOES: Makes a piece ready for each triangle of the ground.
# HOW: The piece turns round the middle of its three corners. The deeper that lies the longer it waits, and the faster it goes then.
#      The turns and part of the speed are by chance.
# Entry: the work record, the points, the list with its count in front. Exit: the place behind the list; the work record's piece number
#        moves on.
.section .text.PrepareSatanSlamTrianglePieces, "ax", @progbits
.globl PrepareSatanSlamTrianglePieces
PrepareSatanSlamTrianglePieces:
    addiu $sp, $sp, -0x48
    sw $s6, 0x38($sp)
    addu $s6, $a1, $zero
    sw $s2, 0x28($sp)
    addiu $s2, $a2, 0x4
    sw $s7, 0x3C($sp)
    lui $s7, 0x4
    ori $s7, $s7, 0xD85C
    sw $s4, 0x30($sp)
    sw $ra, 0x44($sp)
    sw $fp, 0x40($sp)
    sw $s5, 0x34($sp)
    sw $s3, 0x2C($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sw $a0, 0x10($sp)
    lhu $fp, 0x0($a2)
    lw $s3, 0x2C($a0)
    beq $fp, $zero, .L801B0E68
     addu $s4, $zero, $zero
    lui $s5, 0x5555
    ori $s5, $s5, 0x5556
    sll $v0, $s3, 1
    addu $v0, $v0, $s3
    sll $s1, $v0, 3
.L801B0C5C:
    lhu $v0, 0x0($s2)
    nop
    addu $t1, $s6, $v0
    lh $v1, 0x0($t1)
    lh $s0, 0x2($t1)
    lhu $v0, 0x2($s2)
    lh $a0, 0x4($t1)
    addu $t1, $s6, $v0
    lh $a1, 0x0($t1)
    lh $a3, 0x2($t1)
    lhu $v0, 0x4($s2)
    lh $t0, 0x4($t1)
    addu $t1, $s6, $v0
    lh $v0, 0x0($t1)
    addu $v1, $v1, $a1
    addu $v1, $v1, $v0
    mult $v1, $s5
    lh $v0, 0x2($t1)
    mfhi $a2
    addu $s0, $s0, $a3
    addu $s0, $s0, $v0
    mult $s0, $s5
    lh $v0, 0x4($t1)
    mfhi $a1
    addu $a0, $a0, $t0
    addu $a0, $a0, $v0
    mult $a0, $s5
    sra $v0, $s0, 31
    subu $s0, $a1, $v0
    mfhi $a1
    lui $at, %hi(D_801E1A6E)
    addiu $at, $at, %lo(D_801E1A6E)
    addu $at, $at, $s1
    sh $s0, 0x0($at)
    addiu $s0, $s0, 0x8CE
    mult $s0, $s0
    mflo $v0
    div $zero, $v0, $s7
    bne $s7, $zero, .L801B0D00
     nop
    break 7
.L801B0D00:
    addiu $at, $zero, -0x1
    bne $s7, $at, .L801B0D18
     lui $at, 0x8000
    bne $v0, $at, .L801B0D18
     nop
    break 6
.L801B0D18:
    mflo $s0
    sra $v1, $v1, 31
    subu $a2, $a2, $v1
    lui $at, %hi(satan_pieces)
    addiu $at, $at, %lo(satan_pieces)
    addu $at, $at, $s1
    sh $a2, 0x0($at)
    sra $a0, $a0, 31
    subu $a1, $a1, $a0
    lui $at, %hi(D_801E1A70)
    addiu $at, $at, %lo(D_801E1A70)
    addu $at, $at, $s1
    sh $a1, 0x0($at)
    lui $v0, %hi(satan_pieces)
    addiu $v0, $v0, %lo(satan_pieces)
    addu $v0, $s1, $v0
    lui $at, %hi(D_801E1A72)
    addiu $at, $at, %lo(D_801E1A72)
    addu $at, $at, $s1
    sh $s0, 0x0($at)
    sh $zero, 0xE($v0)
    sh $zero, 0xC($v0)
    sh $zero, 0xA($v0)
    lui $at, %hi(D_801E1A74)
    addiu $at, $at, %lo(D_801E1A74)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    jal func_80042DA8
     sra $s0, $s0, 1
    addu $a0, $v0, $zero
    andi $v0, $a0, 0x800
    beq $v0, $zero, .L801B0DAC
     andi $v1, $a0, 0x7
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801B0DBC
     sll $v0, $v0, 2
.L801B0DAC:
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $zero, $v0
.L801B0DBC:
    lui $at, %hi(D_801E1A7C)
    addiu $at, $at, %lo(D_801E1A7C)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E1A7E)
    addiu $at, $at, %lo(D_801E1A7E)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    lui $v0, 0x20
    ori $v0, $v0, 0x4080
    and $v0, $a0, $v0
    beq $v0, $zero, .L801B0E04
     sra $v1, $a0, 3
    andi $v1, $v1, 0x7
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801B0E18
     sll $v0, $v0, 2
.L801B0E04:
    andi $v1, $v1, 0x7
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $zero, $v0
.L801B0E18:
    lui $at, %hi(D_801E1A80)
    addiu $at, $at, %lo(D_801E1A80)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    addiu $v1, $s0, 0x1C
    andi $v0, $a0, 0x7
    addiu $v0, $v0, 0x2
    mult $v1, $v0
    addiu $s3, $s3, 0x1
    addiu $s2, $s2, 0x10
    addiu $s4, $s4, 0x1
    mflo $v0
    subu $v0, $zero, $v0
    lui $at, %hi(D_801E1A82)
    addiu $at, $at, %lo(D_801E1A82)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    slt $v0, $s4, $fp
    bne $v0, $zero, .L801B0C5C
     addiu $s1, $s1, 0x18
.L801B0E68:
    lw $t2, 0x10($sp)
    addu $v0, $s2, $zero
    sw $s3, 0x2C($t2)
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

# @routine m_satan 801B0EA8 PrepareSatanSlamQuadPieces
# WHAT IT DOES: Makes a piece ready for each quad of the ground.
# HOW: The same as for the triangles, with the middle of four corners.
# Entry: the work record, the points, the list with its count in front. Exit: the place behind the list; the work record's piece number
#        moves on.
.section .text.PrepareSatanSlamQuadPieces, "ax", @progbits
.globl PrepareSatanSlamQuadPieces
PrepareSatanSlamQuadPieces:
    addiu $sp, $sp, -0x48
    sw $s3, 0x2C($sp)
    addu $s3, $a1, $zero
    sw $s6, 0x38($sp)
    addiu $s6, $a2, 0x4
    sw $s7, 0x3C($sp)
    lui $s7, 0x4
    ori $s7, $s7, 0xD85C
    sw $s5, 0x34($sp)
    sw $ra, 0x44($sp)
    sw $fp, 0x40($sp)
    sw $s4, 0x30($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sw $a0, 0x10($sp)
    lw $fp, 0x0($a2)
    lw $s4, 0x2C($a0)
    blez $fp, .L801B1138
     addu $s5, $zero, $zero
    addiu $s2, $a2, 0xA
    sll $v0, $s4, 1
    addu $v0, $v0, $s4
    sll $s1, $v0, 3
.L801B0F08:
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
    bgez $t3, .L801B0F8C
     addu $v0, $t3, $zero
    addiu $v0, $t3, 0x3
.L801B0F8C:
    sra $t3, $v0, 2
    bgez $s0, .L801B0F9C
     addu $v0, $s0, $zero
    addiu $v0, $s0, 0x3
.L801B0F9C:
    sra $s0, $v0, 2
    bgez $t2, .L801B0FAC
     addu $v1, $t2, $zero
    addiu $v1, $t2, 0x3
.L801B0FAC:
    lui $at, %hi(D_801E1A6E)
    addiu $at, $at, %lo(D_801E1A6E)
    addu $at, $at, $s1
    sh $s0, 0x0($at)
    addiu $s0, $s0, 0x8CE
    mult $s0, $s0
    mflo $v0
    div $zero, $v0, $s7
    bne $s7, $zero, .L801B0FD8
     nop
    break 7
.L801B0FD8:
    addiu $at, $zero, -0x1
    bne $s7, $at, .L801B0FF0
     lui $at, 0x8000
    bne $v0, $at, .L801B0FF0
     nop
    break 6
.L801B0FF0:
    mflo $s0
    sra $t2, $v1, 2
    lui $at, %hi(satan_pieces)
    addiu $at, $at, %lo(satan_pieces)
    addu $at, $at, $s1
    sh $t3, 0x0($at)
    lui $at, %hi(D_801E1A70)
    addiu $at, $at, %lo(D_801E1A70)
    addu $at, $at, $s1
    sh $t2, 0x0($at)
    lui $v0, %hi(satan_pieces)
    addiu $v0, $v0, %lo(satan_pieces)
    addu $v0, $s1, $v0
    lui $at, %hi(D_801E1A72)
    addiu $at, $at, %lo(D_801E1A72)
    addu $at, $at, $s1
    sh $s0, 0x0($at)
    sh $zero, 0xE($v0)
    sh $zero, 0xC($v0)
    sh $zero, 0xA($v0)
    lui $at, %hi(D_801E1A74)
    addiu $at, $at, %lo(D_801E1A74)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    jal func_80042DA8
     sra $s0, $s0, 1
    addu $a0, $v0, $zero
    andi $v0, $a0, 0x800
    beq $v0, $zero, .L801B1078
     andi $v1, $a0, 0x7
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801B1088
     sll $v0, $v0, 2
.L801B1078:
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $zero, $v0
.L801B1088:
    lui $at, %hi(D_801E1A7C)
    addiu $at, $at, %lo(D_801E1A7C)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E1A7E)
    addiu $at, $at, %lo(D_801E1A7E)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    lui $v0, 0x20
    ori $v0, $v0, 0x4080
    and $v0, $a0, $v0
    beq $v0, $zero, .L801B10D0
     sra $v1, $a0, 3
    andi $v1, $v1, 0x7
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801B10E4
     sll $v0, $v0, 2
.L801B10D0:
    andi $v1, $v1, 0x7
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $zero, $v0
.L801B10E4:
    lui $at, %hi(D_801E1A80)
    addiu $at, $at, %lo(D_801E1A80)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    addiu $v1, $s0, 0x1C
    andi $v0, $a0, 0x7
    addiu $v0, $v0, 0x2
    mult $v1, $v0
    addiu $s4, $s4, 0x1
    addiu $s2, $s2, 0x14
    addiu $s6, $s6, 0x14
    addiu $s5, $s5, 0x1
    mflo $v0
    subu $v0, $zero, $v0
    lui $at, %hi(D_801E1A82)
    addiu $at, $at, %lo(D_801E1A82)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    slt $v0, $s5, $fp
    bne $v0, $zero, .L801B0F08
     addiu $s1, $s1, 0x18
.L801B1138:
    lw $t4, 0x10($sp)
    addu $v0, $s6, $zero
    sw $s4, 0x2C($t4)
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

# @routine m_satan 801B1178 PrepareSatanSlamPieces
# WHAT IT DOES: Makes all pieces of the ground ready.
# HOW: The faces come from the mesh, the places of their corners from the points given beside it. The stack goes to the fast RAM
#      meanwhile.
# Entry: the work record with the mesh and, in place of the order table, the points. Exit: nothing.
.section .text.PrepareSatanSlamPieces, "ax", @progbits
.globl PrepareSatanSlamPieces
PrepareSatanSlamPieces:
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
    sw $zero, 0x2C($s0)
    addiu $a2, $a2, 0x4
    addu $a2, $a2, $v0
    addu $t0, $v1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal PrepareSatanSlamTrianglePieces
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal PrepareSatanSlamQuadPieces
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

# @routine m_satan 801B11F8 DrawSatanSlamTrianglePieces
# WHAT IT DOES: Draws the pieces the ground's triangles have become, and moves them.
# HOW: A piece is solid for four frames, then half clear and nearer to the far colour in each frame, and gone after twelve. One with a
#      corner too far out is given up for good. Both sides are drawn.
# Entry: the work record, the points, the list with its count in front, the frame since the ground broke. Exit: the place behind the
#        list; the work record's packet pointer and piece number move on.
.section .text.DrawSatanSlamTrianglePieces, "ax", @progbits
.globl DrawSatanSlamTrianglePieces
DrawSatanSlamTrianglePieces:
    addiu $sp, $sp, -0x70
    sw $s0, 0x48($sp)
    addu $s0, $a0, $zero
    addiu $t0, $a2, 0x4
    sw $s7, 0x64($sp)
    addu $s7, $zero, $zero
    ori $v1, $zero, 0xE
    sw $ra, 0x6C($sp)
    sw $fp, 0x68($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $a1, 0x10($sp)
    sw $a3, 0x18($sp)
    sw $t0, 0x30($sp)
    lw $fp, 0x2C($s0)
    lw $s2, 0xC($s0)
    lw $v0, 0x8($s0)
    lhu $t0, 0x0($a2)
    subu $v1, $v1, $v0
    sw $t0, 0x20($sp)
    beq $t0, $zero, .L801B1750
     sw $v1, 0x28($sp)
    addiu $s6, $s0, 0x50
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    sw $t0, 0x38($sp)
    addiu $s3, $a2, 0xA
    sll $v0, $fp, 1
    addu $v0, $v0, $fp
    sll $v0, $v0, 3
    lui $v1, %hi(D_801E1A7A)
    addiu $v1, $v1, %lo(D_801E1A7A)
    addu $s5, $v0, $v1
    addu $s1, $v0, $zero
    addiu $s4, $s2, 0x7
.L801B1294:
    lh $v0, 0x0($s5)
    nop
    slti $v0, $v0, 0xC
    beq $v0, $zero, .L801B1720
     nop
    lui $v0, %hi(satan_pieces)
    addiu $v0, $v0, %lo(satan_pieces)
    addu $a3, $s1, $v0
    lwl $v0, 0x3($a3)
    lwr $v0, 0x0($a3)
    lwl $v1, 0x7($a3)
    lwr $v1, 0x4($a3)
    swl $v0, 0x93($s0)
    swr $v0, 0x90($s0)
    swl $v1, 0x97($s0)
    swr $v1, 0x94($s0)
    lw $t0, 0x30($sp)
    nop
    lhu $v0, 0x0($t0)
    lw $t0, 0x10($sp)
    nop
    addu $v0, $t0, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x73($s0)
    swr $v1, 0x70($s0)
    swl $a0, 0x77($s0)
    swr $a0, 0x74($s0)
    lhu $v0, 0x70($s0)
    lhu $v1, 0x90($s0)
    lhu $a0, 0x92($s0)
    lhu $a1, 0x94($s0)
    subu $v0, $v0, $v1
    sh $v0, 0x70($s0)
    lhu $v0, 0x72($s0)
    lhu $v1, 0x74($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0x72($s0)
    sh $v1, 0x74($s0)
    lhu $v0, -0x4($s3)
    nop
    addu $v0, $t0, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x7B($s0)
    swr $v1, 0x78($s0)
    swl $a0, 0x7F($s0)
    swr $a0, 0x7C($s0)
    lhu $v0, 0x78($s0)
    lhu $v1, 0x90($s0)
    lhu $a0, 0x92($s0)
    lhu $a1, 0x94($s0)
    subu $v0, $v0, $v1
    sh $v0, 0x78($s0)
    lhu $v0, 0x7A($s0)
    lhu $v1, 0x7C($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0x7A($s0)
    sh $v1, 0x7C($s0)
    lhu $v0, -0x2($s3)
    nop
    addu $v0, $t0, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x83($s0)
    swr $v1, 0x80($s0)
    swl $a0, 0x87($s0)
    swr $a0, 0x84($s0)
    lhu $v0, 0x80($s0)
    lhu $a0, 0x90($s0)
    lhu $v1, 0x82($s0)
    lhu $a1, 0x92($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0x80($s0)
    sh $v1, 0x82($s0)
    lhu $v0, 0x84($s0)
    lhu $v1, 0x94($s0)
    lh $a0, 0x90($s0)
    subu $v0, $v0, $v1
    sh $v0, 0x84($s0)
    lh $v0, 0x92($s0)
    sw $a0, 0x64($s0)
    lui $at, %hi(D_801E1A7E)
    addiu $at, $at, %lo(D_801E1A7E)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    lh $v1, 0x94($s0)
    addu $v0, $v0, $a0
    sw $v1, 0x6C($s0)
    sw $v0, 0x68($s0)
    lui $at, %hi(D_801E1A72)
    addiu $at, $at, %lo(D_801E1A72)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lw $t0, 0x18($sp)
    nop
    slt $v0, $v0, $t0
    beq $v0, $zero, .L801B1504
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1504
     nop
    lui $at, %hi(D_801E1A74)
    addiu $at, $at, %lo(D_801E1A74)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E1A7C)
    addiu $at, $at, %lo(D_801E1A7C)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801E1A80)
    addiu $at, $at, %lo(D_801E1A80)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801E1A82)
    addiu $at, $at, %lo(D_801E1A82)
    addu $at, $at, $s1
    lhu $a1, 0x0($at)
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E1A74)
    addiu $at, $at, %lo(D_801E1A74)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E1A78)
    addiu $at, $at, %lo(D_801E1A78)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E1A7E)
    addiu $at, $at, %lo(D_801E1A7E)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_801E1A78)
    addiu $at, $at, %lo(D_801E1A78)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E1A7E)
    addiu $at, $at, %lo(D_801E1A7E)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    lhu $v0, 0x0($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0xE($a3)
.L801B1504:
    lui $a0, %hi(D_801E1A74)
    addiu $a0, $a0, %lo(D_801E1A74)
    addu $a0, $s1, $a0
    jal RotMatrix
     addu $a1, $s6, $zero
    addiu $a0, $s0, 0x30
    addu $a1, $s6, $zero
    jal CompMatrix
     addu $a2, $s6, $zero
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
    addiu $a0, $s0, 0x70
    addiu $v1, $s0, 0x78
    addiu $v0, $s0, 0x80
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
    sb $v0, -0x4($s4)
    lhu $v0, 0x6($s3)
    lw $v1, 0x14($s0)
    nop
    or $v0, $v0, $v1
    sw $v0, 0xD($s4)
    lw $v0, 0x2($s3)
    nop
    sw $v0, 0x5($s4)
    lh $v1, 0x0($s5)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B15DC
     addu $a1, $zero, $zero
    j .L801B15E8
     ori $a2, $zero, 0x24
.L801B15DC:
    addiu $v0, $v1, -0x4
    sll $a1, $v0, 9
    ori $a2, $zero, 0x26
.L801B15E8:
    addiu $v0, $s0, 0x24
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x24($s0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B1614
     ori $v0, $zero, 0xC
    j .L801B1720
     sh $v0, 0x0($s5)
.L801B1614:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, 0x8($s3)
    nop
    sh $v0, 0x15($s4)
    addiu $v0, $s0, 0x18
    swc2 $24, 0x0($v0)
    lw $v0, 0x18($s0)
    nop
    beq $v0, $zero, .L801B1720
     addiu $a0, $s2, 0x8
    addiu $v1, $s2, 0x10
    addiu $v0, $s2, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $s0, 0x20
    swc2 $7, 0x0($v0)
    lbu $a0, 0x0($s3)
    nop
    sll $v0, $a0, 16
    sll $v1, $a0, 8
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    sw $v0, 0x28($s0)
    addiu $v0, $s0, 0x28
    lwc2 $6, 0x0($v0)
    mtc2 $a1, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $s2, 0x4
    swc2 $22, 0x0($v0)
    sb $a2, 0x0($s4)
    lw $v0, 0x20($s0)
    lw $t0, 0x28($sp)
    lw $v1, 0x4($s0)
    srav $v0, $v0, $t0
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lui $t0, 0xFF00
    lw $v1, 0x0($s2)
    lw $v0, 0x0($v0)
    and $v1, $v1, $t0
    lw $t0, 0x38($sp)
    addiu $s4, $s4, 0x20
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    lw $v1, 0x20($s0)
    lw $t0, 0x28($sp)
    lw $v0, 0x4($s0)
    srav $v1, $v1, $t0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $t0, 0x38($sp)
    lw $v0, 0x0($v1)
    and $a0, $s2, $t0
    addiu $s2, $s2, 0x20
    lui $t0, 0xFF00
    and $v0, $v0, $t0
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B1720:
    addiu $s7, $s7, 0x1
    addiu $s5, $s5, 0x18
    addiu $s1, $s1, 0x18
    lw $t0, 0x30($sp)
    addiu $fp, $fp, 0x1
    addiu $t0, $t0, 0x10
    sw $t0, 0x30($sp)
    lw $t0, 0x20($sp)
    nop
    slt $v0, $s7, $t0
    bne $v0, $zero, .L801B1294
     addiu $s3, $s3, 0x10
.L801B1750:
    lw $v0, 0x30($sp)
    sw $fp, 0x2C($s0)
    sw $s2, 0xC($s0)
    lw $ra, 0x6C($sp)
    lw $fp, 0x68($sp)
    lw $s7, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_satan 801B1790 DrawSatanSlamQuadPieces
# WHAT IT DOES: Draws the pieces the ground's quads have become, and moves them.
# HOW: The same as for the triangles. The fourth corner goes through the view on its own.
# Entry: the work record, the points, the list with its count in front, the frame since the ground broke. Exit: the place behind the
#        list; the work record's packet pointer and piece number move on.
.section .text.DrawSatanSlamQuadPieces, "ax", @progbits
.globl DrawSatanSlamQuadPieces
DrawSatanSlamQuadPieces:
    addiu $sp, $sp, -0x70
    sw $s0, 0x48($sp)
    addu $s0, $a0, $zero
    sw $s7, 0x64($sp)
    addu $s7, $a1, $zero
    addiu $t0, $a2, 0x4
    sw $fp, 0x68($sp)
    addu $fp, $zero, $zero
    sw $ra, 0x6C($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $a3, 0x10($sp)
    sw $t0, 0x30($sp)
    lw $t0, 0x2C($s0)
    ori $v1, $zero, 0xE
    sw $t0, 0x20($sp)
    lw $s2, 0xC($s0)
    lw $v0, 0x8($s0)
    lw $t0, 0x0($a2)
    subu $v1, $v1, $v0
    sw $t0, 0x18($sp)
    blez $t0, .L801B1D7C
     sw $v1, 0x28($sp)
    addiu $s6, $s0, 0x50
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    addiu $s3, $a2, 0x16
    lui $v1, %hi(D_801E1A7A)
    addiu $v1, $v1, %lo(D_801E1A7A)
    sw $t0, 0x38($sp)
    lw $t0, 0x20($sp)
    addiu $s4, $s2, 0x7
    sll $v0, $t0, 1
    addu $v0, $v0, $t0
    sll $v0, $v0, 3
    addu $s5, $v0, $v1
    addu $s1, $v0, $zero
.L801B1834:
    lh $v0, 0x0($s5)
    nop
    slti $v0, $v0, 0xC
    beq $v0, $zero, .L801B1D44
     nop
    lui $v0, %hi(satan_pieces)
    addiu $v0, $v0, %lo(satan_pieces)
    addu $a3, $s1, $v0
    lwl $v0, 0x3($a3)
    lwr $v0, 0x0($a3)
    lwl $v1, 0x7($a3)
    lwr $v1, 0x4($a3)
    swl $v0, 0x93($s0)
    swr $v0, 0x90($s0)
    swl $v1, 0x97($s0)
    swr $v1, 0x94($s0)
    lw $t0, 0x30($sp)
    nop
    lhu $v0, 0x0($t0)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x73($s0)
    swr $v1, 0x70($s0)
    swl $a0, 0x77($s0)
    swr $a0, 0x74($s0)
    lhu $v0, 0x70($s0)
    lhu $v1, 0x90($s0)
    lhu $a0, 0x92($s0)
    lhu $a1, 0x94($s0)
    subu $v0, $v0, $v1
    sh $v0, 0x70($s0)
    lhu $v0, 0x72($s0)
    lhu $v1, 0x74($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0x72($s0)
    sh $v1, 0x74($s0)
    lhu $v0, -0x10($s3)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x7B($s0)
    swr $v1, 0x78($s0)
    swl $a0, 0x7F($s0)
    swr $a0, 0x7C($s0)
    lhu $v0, 0x78($s0)
    lhu $v1, 0x90($s0)
    lhu $a0, 0x92($s0)
    lhu $a1, 0x94($s0)
    subu $v0, $v0, $v1
    sh $v0, 0x78($s0)
    lhu $v0, 0x7A($s0)
    lhu $v1, 0x7C($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0x7A($s0)
    sh $v1, 0x7C($s0)
    lhu $v0, -0xE($s3)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x83($s0)
    swr $v1, 0x80($s0)
    swl $a0, 0x87($s0)
    swr $a0, 0x84($s0)
    lhu $v0, 0x80($s0)
    lhu $a0, 0x90($s0)
    lhu $v1, 0x82($s0)
    lhu $a1, 0x92($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0x80($s0)
    sh $v1, 0x82($s0)
    lhu $v0, 0x84($s0)
    lhu $v1, 0x94($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x84($s0)
    lhu $v0, -0xC($s3)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x8B($s0)
    swr $v1, 0x88($s0)
    swl $a0, 0x8F($s0)
    swr $a0, 0x8C($s0)
    lhu $v0, 0x88($s0)
    lhu $a0, 0x90($s0)
    lhu $v1, 0x8A($s0)
    lhu $a1, 0x92($s0)
    subu $v0, $v0, $a0
    sh $v0, 0x88($s0)
    lhu $v0, 0x8C($s0)
    subu $v1, $v1, $a1
    sh $v1, 0x8A($s0)
    lhu $v1, 0x94($s0)
    lh $a0, 0x90($s0)
    subu $v0, $v0, $v1
    sh $v0, 0x8C($s0)
    lh $v0, 0x92($s0)
    sw $a0, 0x64($s0)
    lui $at, %hi(D_801E1A7E)
    addiu $at, $at, %lo(D_801E1A7E)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    lh $v1, 0x94($s0)
    addu $v0, $v0, $a0
    sw $v1, 0x6C($s0)
    sw $v0, 0x68($s0)
    lui $at, %hi(D_801E1A72)
    addiu $at, $at, %lo(D_801E1A72)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lw $t0, 0x10($sp)
    nop
    slt $v0, $v0, $t0
    beq $v0, $zero, .L801B1B00
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1B00
     nop
    lui $at, %hi(D_801E1A74)
    addiu $at, $at, %lo(D_801E1A74)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E1A7C)
    addiu $at, $at, %lo(D_801E1A7C)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801E1A80)
    addiu $at, $at, %lo(D_801E1A80)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801E1A82)
    addiu $at, $at, %lo(D_801E1A82)
    addu $at, $at, $s1
    lhu $a1, 0x0($at)
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E1A74)
    addiu $at, $at, %lo(D_801E1A74)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E1A78)
    addiu $at, $at, %lo(D_801E1A78)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E1A7E)
    addiu $at, $at, %lo(D_801E1A7E)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_801E1A78)
    addiu $at, $at, %lo(D_801E1A78)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E1A7E)
    addiu $at, $at, %lo(D_801E1A7E)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    lhu $v0, 0x0($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0xE($a3)
.L801B1B00:
    lui $a0, %hi(D_801E1A74)
    addiu $a0, $a0, %lo(D_801E1A74)
    addu $a0, $s1, $a0
    jal RotMatrix
     addu $a1, $s6, $zero
    addiu $a0, $s0, 0x30
    addu $a1, $s6, $zero
    jal CompMatrix
     addu $a2, $s6, $zero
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
    addiu $a0, $s0, 0x70
    addiu $v1, $s0, 0x78
    addiu $v0, $s0, 0x80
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
    sb $v0, -0x4($s4)
    lhu $v0, -0x6($s3)
    lw $v1, 0x14($s0)
    nop
    or $v0, $v0, $v1
    sw $v0, 0xD($s4)
    lw $v0, -0xA($s3)
    nop
    sw $v0, 0x5($s4)
    lh $v1, 0x0($s5)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B1BD8
     addu $a1, $zero, $zero
    j .L801B1BE4
     ori $a2, $zero, 0x2C
.L801B1BD8:
    addiu $v0, $v1, -0x4
    sll $a1, $v0, 9
    ori $a2, $zero, 0x2E
.L801B1BE4:
    addiu $v0, $s0, 0x24
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x24($s0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B1C10
     ori $v0, $zero, 0xC
    j .L801B1D44
     sh $v0, 0x0($s5)
.L801B1C10:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, -0x4($s3)
    nop
    sh $v0, 0x15($s4)
    lhu $v0, -0x2($s3)
    nop
    sh $v0, 0x1D($s4)
    addiu $v0, $s0, 0x18
    swc2 $24, 0x0($v0)
    lw $v0, 0x18($s0)
    nop
    beq $v0, $zero, .L801B1D44
     addiu $a0, $s2, 0x8
    addiu $v1, $s2, 0x10
    addiu $v0, $s2, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    addiu $v0, $s0, 0x88
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $s2, 0x20
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $s0, 0x20
    swc2 $7, 0x0($v0)
    lbu $a0, 0x0($s3)
    nop
    sll $v0, $a0, 16
    sll $v1, $a0, 8
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    sw $v0, 0x28($s0)
    addiu $v0, $s0, 0x28
    lwc2 $6, 0x0($v0)
    mtc2 $a1, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $s2, 0x4
    swc2 $22, 0x0($v0)
    lui $a1, 0xFF00
    sb $a2, 0x0($s4)
    addiu $s4, $s4, 0x28
    lw $v0, 0x20($s0)
    lw $t0, 0x28($sp)
    lw $v1, 0x4($s0)
    srav $v0, $v0, $t0
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s2)
    lw $v0, 0x0($v0)
    lw $t0, 0x38($sp)
    and $v1, $v1, $a1
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    lw $v1, 0x20($s0)
    lw $t0, 0x28($sp)
    lw $v0, 0x4($s0)
    srav $v1, $v1, $t0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $t0, 0x38($sp)
    lw $v0, 0x0($v1)
    and $a0, $s2, $t0
    addiu $s2, $s2, 0x28
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B1D44:
    addiu $fp, $fp, 0x1
    lw $t0, 0x20($sp)
    addiu $s5, $s5, 0x18
    addiu $t0, $t0, 0x1
    sw $t0, 0x20($sp)
    lw $t0, 0x30($sp)
    addiu $s1, $s1, 0x18
    addiu $t0, $t0, 0x14
    sw $t0, 0x30($sp)
    lw $t0, 0x18($sp)
    nop
    slt $v0, $fp, $t0
    bne $v0, $zero, .L801B1834
     addiu $s3, $s3, 0x14
.L801B1D7C:
    lw $t0, 0x20($sp)
    lw $v0, 0x30($sp)
    sw $t0, 0x2C($s0)
    sw $s2, 0xC($s0)
    lw $ra, 0x6C($sp)
    lw $fp, 0x68($sp)
    lw $s7, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_satan 801B1DC0 DrawSatanSlamPieces
# WHAT IT DOES: Draws the broken ground and moves its pieces.
# HOW: Finds the points and the lists of the mesh and draws the pieces of both lists with the stack in the fast RAM.
# Entry: the work record with model, order table, shift, view and packet pointer; the frame since the ground broke. Exit: the place
#        behind the last packet.
.section .text.DrawSatanSlamPieces, "ax", @progbits
.globl DrawSatanSlamPieces
DrawSatanSlamPieces:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $ra, 0x1C($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x0($s1)
    lui $v1, 0xFFFF
    lw $a2, 0x0($s0)
    addiu $s0, $s0, 0x4
    addu $a2, $s0, $a2
    lw $v0, 0x0($a2)
    lui $t1, 0x1F80
    ori $t1, $t1, 0x3FC
    sw $zero, 0x2C($s1)
    and $v0, $v0, $v1
    sw $v0, 0x14($s1)
    addu $t0, $t1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    addu $a1, $s0, $zero
    jal DrawSatanSlamTrianglePieces
     addu $a3, $s2, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawSatanSlamQuadPieces
     addu $a3, $s2, $zero
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    lw $v0, 0xC($s1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
