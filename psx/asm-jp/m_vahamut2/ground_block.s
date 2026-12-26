# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut2 801B0E54 DrawNeoBahamutBlockPieces
# WHAT IT DOES: Draws a mesh whose faces each have a matrix of their own.
# HOW: Goes through the list of triangles and the list of quads. The corners of a face are measured from its middle first, so that it turns
#      round its middle, and then moved by the next matrix. A face is left out when a corner lies too far out; both sides are drawn. The depth
#      of its middle gives its place in the order.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets, a matrix for each
#        face. Exit: the place behind the last packet.
.section .text.DrawNeoBahamutBlockPieces, "ax", @progbits
.globl DrawNeoBahamutBlockPieces
DrawNeoBahamutBlockPieces:
    addiu $sp, $sp, -0x50
    sw $s1, 0x2C($sp)
    addu $s1, $a0, $zero
    sw $s4, 0x38($sp)
    addu $s4, $a1, $zero
    sw $s0, 0x28($sp)
    addu $s0, $a3, $zero
    addu $a0, $zero, $zero
    sw $s2, 0x30($sp)
    lw $s2, 0x60($sp)
    addu $a1, $zero, $zero
    sw $a2, 0x10($sp)
    addu $a2, $zero, $zero
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s7, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    jal SetFarColor
     sw $s3, 0x34($sp)
    lw $v0, 0x0($s1)
    addu $t9, $zero, $zero
    lw $v1, 0x0($v0)
    addiu $t8, $v0, 0x4
    addu $a3, $t8, $v1
    lh $s5, 0x0($a3)
    addiu $a3, $a3, 0x2
    lhu $v0, 0x0($a3)
    addiu $a3, $a3, 0x2
    lhu $v1, 0xC($s1)
    lh $a0, 0x0($a3)
    andi $v0, $v0, 0x19F
    or $fp, $v1, $v0
    addu $t0, $t8, $a0
    lh $v0, 0x2($a3)
    lh $v1, 0x4($a3)
    addu $t1, $t8, $v0
    blez $s5, .L801B124C
     addu $t2, $t8, $v1
    lui $s3, 0x5555
    ori $s3, $s3, 0x5556
    ori $v0, $zero, 0xE
    lw $s7, 0x10($sp)
    lui $s1, 0xFF
    ori $s1, $s1, 0xFFFF
    addiu $a2, $a3, 0xE
    addiu $t3, $s0, 0x1C
    subu $s6, $v0, $s7
.L801B0F14:
    lh $v0, 0x0($t0)
    lh $v1, 0x0($t1)
    lh $a0, 0x0($t2)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    mult $v0, $s3
    lui $a1, %hi(block_piece_work)
    lw $a1, %lo(block_piece_work)($a1)
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sh $v1, 0x20($a1)
    lh $v1, 0x2($t0)
    lh $v0, 0x2($t1)
    lh $a0, 0x2($t2)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s3
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x22($a1)
    lh $v1, 0x4($t0)
    lh $v0, 0x4($t1)
    lh $a0, 0x4($t2)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s3
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x24($a1)
    lhu $v0, 0x0($t0)
    lhu $v1, 0x20($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    lhu $v0, 0x2($t0)
    lhu $v1, 0x22($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($a1)
    lhu $v0, 0x4($t0)
    lhu $v1, 0x24($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x4($a1)
    lhu $v0, 0x0($t1)
    lhu $v1, 0x20($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x8($a1)
    lhu $v0, 0x2($t1)
    lhu $v1, 0x22($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xA($a1)
    lhu $v0, 0x4($t1)
    lhu $v1, 0x24($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xC($a1)
    lhu $v0, 0x0($t2)
    lhu $v1, 0x20($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($a1)
    lhu $v0, 0x2($t2)
    lhu $v1, 0x22($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x12($a1)
    lhu $v0, 0x4($t2)
    lhu $v1, 0x24($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x14($a1)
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
    addiu $s2, $s2, 0x20
    lui $s7, %hi(block_piece_work)
    lw $s7, %lo(block_piece_work)($s7)
    nop
    addu $t4, $s7, $zero
    lui $v0, %hi(block_piece_work)
    lw $v0, %lo(block_piece_work)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t5, $v0, $zero
    lui $v0, %hi(block_piece_work)
    lw $v0, %lo(block_piece_work)($v0)
    nop
    addiu $v0, $v0, 0x10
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
    lh $v0, 0x2($a2)
    lh $v1, 0x4($a2)
    addu $t0, $t8, $v0
    addu $t1, $t8, $v1
    lh $v1, 0x6($a2)
    lui $v0, %hi(block_piece_work)
    lw $v0, %lo(block_piece_work)($v0)
    addu $t2, $t8, $v1
    addiu $v0, $v0, 0x30
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lui $v0, %hi(block_piece_work)
    lw $v0, %lo(block_piece_work)($v0)
    nop
    lw $v0, 0x30($v0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B123C
     addiu $a3, $a3, 0x10
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v1, %hi(block_piece_work)
    lw $v1, %lo(block_piece_work)($v1)
    lui $v0, 0x700
    sw $v0, 0x0($s0)
    addiu $v1, $v1, 0x28
    addu $t4, $v1, $zero
    swc2 $7, 0x0($t4)
    lui $a0, %hi(block_piece_work)
    lw $a0, %lo(block_piece_work)($a0)
    lui $s7, 0xFF00
    lw $v0, 0x28($a0)
    lw $v1, 0x0($s0)
    srav $v0, $v0, $s6
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lw $v0, 0x0($v0)
    and $v1, $v1, $s7
    and $v0, $v0, $s1
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    lw $v0, 0x28($a0)
    nop
    srav $v0, $v0, $s6
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lw $v1, 0x0($v0)
    and $a0, $s0, $s1
    and $v1, $v1, $s7
    or $v1, $v1, $a0
    sw $v1, 0x0($v0)
    addiu $v0, $s0, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s0, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $s0, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    sh $fp, -0x6($t3)
    lbu $v1, -0x8($a2)
    nop
    sll $v0, $v1, 8
    or $v0, $v1, $v0
    sll $v1, $v1, 16
    or $v1, $v0, $v1
    lui $v0, 0x2400
    or $v0, $v1, $v0
    sw $v0, -0x18($t3)
    lw $v0, -0x6($a2)
    nop
    sw $v0, -0x10($t3)
    lhu $v0, -0x2($a2)
    nop
    sh $v0, -0x8($t3)
    lhu $v0, 0x0($a2)
    addiu $s0, $s0, 0x20
    sh $v0, 0x0($t3)
    addiu $t3, $t3, 0x20
.L801B123C:
    addiu $t9, $t9, 0x1
    slt $v0, $t9, $s5
    bne $v0, $zero, .L801B0F14
     addiu $a2, $a2, 0x10
.L801B124C:
    lh $s5, 0x0($a3)
    addiu $a3, $a3, 0x4
    addu $t9, $zero, $zero
    lh $v0, 0x0($a3)
    lh $v1, 0x2($a3)
    addu $t0, $t8, $v0
    addu $t1, $t8, $v1
    lh $v0, 0x4($a3)
    lh $v1, 0x6($a3)
    addu $t2, $t8, $v0
    blez $s5, .L801B1670
     addu $s1, $t8, $v1
    ori $v0, $zero, 0xE
    lw $s7, 0x10($sp)
    lui $s3, 0xFF
    ori $s3, $s3, 0xFFFF
    lui $s6, 0xFF00
    addiu $a3, $a3, 0x10
    addiu $t3, $s0, 0x20
    subu $a2, $v0, $s7
.L801B129C:
    lh $v1, 0x0($t0)
    lh $v0, 0x0($t1)
    lh $a0, 0x0($s1)
    addu $v1, $v1, $v0
    lh $v0, 0x0($t2)
    lui $a1, %hi(block_piece_work)
    lw $a1, %lo(block_piece_work)($a1)
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L801B12CC
     nop
    addiu $v0, $v0, 0x3
.L801B12CC:
    sra $v0, $v0, 2
    sh $v0, 0x20($a1)
    lh $v1, 0x2($t0)
    lh $v0, 0x2($t1)
    nop
    addu $v1, $v1, $v0
    lh $v0, 0x2($t2)
    lh $a0, 0x2($s1)
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L801B1300
     nop
    addiu $v0, $v0, 0x3
.L801B1300:
    sra $v0, $v0, 2
    sh $v0, 0x22($a1)
    lh $v1, 0x4($t0)
    lh $v0, 0x4($t1)
    nop
    addu $v1, $v1, $v0
    lh $v0, 0x4($t2)
    lh $a0, 0x4($s1)
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L801B1334
     nop
    addiu $v0, $v0, 0x3
.L801B1334:
    sra $v0, $v0, 2
    sh $v0, 0x24($a1)
    lhu $v0, 0x0($t0)
    lhu $v1, 0x20($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    lhu $v0, 0x2($t0)
    lhu $v1, 0x22($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($a1)
    lhu $v0, 0x4($t0)
    lhu $v1, 0x24($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x4($a1)
    lhu $v0, 0x0($t1)
    lhu $v1, 0x20($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x8($a1)
    lhu $v0, 0x2($t1)
    lhu $v1, 0x22($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xA($a1)
    lhu $v0, 0x4($t1)
    lhu $v1, 0x24($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xC($a1)
    lhu $v0, 0x0($t2)
    lhu $v1, 0x20($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($a1)
    lhu $v0, 0x2($t2)
    lhu $v1, 0x22($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x12($a1)
    lhu $v0, 0x4($t2)
    lhu $v1, 0x24($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x14($a1)
    lhu $v0, 0x0($s1)
    lhu $v1, 0x20($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x18($a1)
    lhu $v0, 0x2($s1)
    lhu $v1, 0x22($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x1A($a1)
    lhu $v0, 0x4($s1)
    lhu $v1, 0x24($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x1C($a1)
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
    addiu $s2, $s2, 0x20
    lui $s7, %hi(block_piece_work)
    lw $s7, %lo(block_piece_work)($s7)
    nop
    addu $t4, $s7, $zero
    lui $v0, %hi(block_piece_work)
    lw $v0, %lo(block_piece_work)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t5, $v0, $zero
    lui $v0, %hi(block_piece_work)
    lw $v0, %lo(block_piece_work)($v0)
    nop
    addiu $v0, $v0, 0x10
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
    lh $v0, 0x4($a3)
    lh $v1, 0x8($a3)
    addu $t0, $t8, $v0
    addu $t2, $t8, $v1
    lh $v0, 0x6($a3)
    lh $v1, 0xA($a3)
    addu $t1, $t8, $v0
    lui $v0, %hi(block_piece_work)
    lw $v0, %lo(block_piece_work)($v0)
    addu $s1, $t8, $v1
    addiu $v0, $v0, 0x30
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lui $v0, %hi(block_piece_work)
    lw $v0, %lo(block_piece_work)($v0)
    nop
    lw $v0, 0x30($v0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B1664
     addiu $t9, $t9, 0x1
    addiu $v0, $s0, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s0, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $s0, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lui $v0, %hi(block_piece_work)
    lw $v0, %lo(block_piece_work)($v0)
    nop
    addiu $v0, $v0, 0x18
    addu $t4, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    lui $v0, 0x900
    sw $v0, 0x0($s0)
    sh $fp, -0xA($t3)
    lbu $v1, 0x2($a3)
    nop
    sll $v0, $v1, 8
    or $v0, $v1, $v0
    sll $v1, $v1, 16
    or $v1, $v0, $v1
    lui $v0, 0x2C00
    or $v0, $v1, $v0
    sw $v0, -0x1C($t3)
    lw $v0, -0x8($a3)
    nop
    sw $v0, -0x14($t3)
    lhu $v0, -0x4($a3)
    nop
    sh $v0, -0xC($t3)
    lhu $v0, -0x2($a3)
    nop
    sh $v0, -0x4($t3)
    lhu $v0, 0x0($a3)
    nop
    sh $v0, 0x4($t3)
    addu $t4, $t3, $zero
    swc2 $14, 0x0($t4)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    lui $v0, %hi(block_piece_work)
    lw $v0, %lo(block_piece_work)($v0)
    nop
    addiu $v0, $v0, 0x28
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lui $a0, %hi(block_piece_work)
    lw $a0, %lo(block_piece_work)($a0)
    addiu $t3, $t3, 0x28
    lw $v0, 0x28($a0)
    lw $v1, 0x0($s0)
    srav $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lw $v0, 0x0($v0)
    and $v1, $v1, $s6
    and $v0, $v0, $s3
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    lw $v1, 0x28($a0)
    and $a0, $s0, $s3
    srav $v1, $v1, $a2
    sll $v1, $v1, 2
    addu $v1, $v1, $s4
    lw $v0, 0x0($v1)
    addiu $s0, $s0, 0x28
    and $v0, $v0, $s6
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B1664:
    slt $v0, $t9, $s5
    bne $v0, $zero, .L801B129C
     addiu $a3, $a3, 0x14
.L801B1670:
    addu $v0, $s0, $zero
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

# @routine m_vahamut2 801B2AAC CutNeoBahamutBlock
# WHAT IT DOES: Makes every face of the piece of ground ready to fly away.
# HOW: A face starts at its middle. It goes away from the axis and up or down as its place says, with a random speed. The smaller its place along
#      z is, the sooner it breaks away: the first at once, the last after 45 frames.
# Entry: nothing. Exit: the pieces.
.section .text.CutNeoBahamutBlock, "ax", @progbits
.globl CutNeoBahamutBlock
CutNeoBahamutBlock:
    lui $v0, %hi(ground_block_points_size)
    lw $v0, %lo(ground_block_points_size)($v0)
    addiu $sp, $sp, -0x48
    sw $s4, 0x30($sp)
    lui $s4, %hi(block_pieces)
    addiu $s4, $s4, %lo(block_pieces)
    sw $s3, 0x2C($sp)
    addu $s3, $zero, $zero
    sw $s5, 0x34($sp)
    lui $s5, %hi(ground_block_points)
    addiu $s5, $s5, %lo(ground_block_points)
    sw $ra, 0x44($sp)
    sw $fp, 0x40($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    addu $s1, $v0, $s5
    lh $s7, 0x0($s1)
    nop
    blez $s7, .L801B2C7C
     addiu $s1, $s1, 0x4
    lui $s6, 0x5555
    ori $s6, $s6, 0x5556
    lui $fp, 0x51EB
    ori $fp, $fp, 0x851F
    addiu $s2, $s1, 0x4
    addiu $s0, $s4, 0x18
.L801B2B20:
    lh $v0, 0x0($s1)
    lh $v1, 0x0($s2)
    addu $a3, $s5, $v0
    addu $a2, $s5, $v1
    lh $v0, -0x2($s2)
    lh $v1, 0x0($a3)
    addu $a1, $s5, $v0
    lh $v0, 0x0($a1)
    lh $a0, 0x0($a2)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s6
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, -0x14($s0)
    lh $v1, 0x2($a3)
    lh $v0, 0x2($a1)
    lh $a0, 0x2($a2)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s6
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, -0x12($s0)
    lh $v1, 0x4($a3)
    lh $v0, 0x4($a1)
    lh $a0, 0x4($a2)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s6
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, -0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B2BC4
     addiu $s2, $s2, 0x10
    addiu $v0, $v1, 0xFF
.L801B2BC4:
    sra $v0, $v0, 8
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    lh $v1, -0x14($s0)
    addiu $a0, $v0, 0x200
    mult $v1, $a0
    lh $v0, -0x12($s0)
    mflo $v1
    addiu $v0, $v0, -0x3E8
    mult $v0, $a0
    sra $v1, $v1, 12
    sh $v1, -0xC($s0)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, -0xA($s0)
    mult $v0, $fp
    addiu $s1, $s1, 0x10
    lh $a1, -0x10($s0)
    mfhi $a0
    addiu $s3, $s3, 0x1
    addiu $a1, $a1, 0x1194
    mult $a1, $fp
    sra $v1, $v0, 31
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    sra $a1, $a1, 31
    sh $v0, -0x8($s0)
    mfhi $v0
    sra $v0, $v0, 6
    subu $v0, $v0, $a1
    sh $v0, 0x0($s4)
    sh $zero, -0x16($s0)
    sh $zero, -0x4($s0)
    sh $zero, -0x2($s0)
    sh $zero, 0x0($s0)
    addiu $s0, $s0, 0x1C
    slt $v0, $s3, $s7
    bne $v0, $zero, .L801B2B20
     addiu $s4, $s4, 0x1C
.L801B2C7C:
    lh $s7, 0x0($s1)
    addiu $s1, $s1, 0x4
    blez $s7, .L801B2E20
     addu $s3, $zero, $zero
    lui $s6, 0x51EB
    ori $s6, $s6, 0x851F
    addiu $s2, $s1, 0x6
    addiu $s0, $s4, 0x18
.L801B2C9C:
    lh $v0, 0x0($s1)
    lh $v1, -0x2($s2)
    lh $a0, 0x0($s2)
    addu $a3, $s5, $v0
    lh $v0, -0x4($s2)
    addu $a2, $s5, $v1
    addu $a1, $s5, $v0
    lh $v0, 0x0($a3)
    lh $v1, 0x0($a1)
    addu $t0, $s5, $a0
    addu $v0, $v0, $v1
    lh $v1, 0x0($a2)
    lh $a0, 0x0($t0)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    bgez $v0, .L801B2CE4
     nop
    addiu $v0, $v0, 0x3
.L801B2CE4:
    sra $v0, $v0, 2
    sh $v0, -0x14($s0)
    lh $v1, 0x2($a3)
    lh $v0, 0x2($a1)
    nop
    addu $v1, $v1, $v0
    lh $v0, 0x2($a2)
    lh $a0, 0x2($t0)
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L801B2D18
     nop
    addiu $v0, $v0, 0x3
.L801B2D18:
    sra $v0, $v0, 2
    sh $v0, -0x12($s0)
    lh $v1, 0x4($a3)
    lh $v0, 0x4($a1)
    nop
    addu $v1, $v1, $v0
    lh $v0, 0x4($a2)
    lh $a0, 0x4($t0)
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L801B2D4C
     nop
    addiu $v0, $v0, 0x3
.L801B2D4C:
    sra $v0, $v0, 2
    jal func_80042BE0
     sh $v0, -0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B2D68
     addiu $s2, $s2, 0x14
    addiu $v0, $v1, 0xFF
.L801B2D68:
    sra $v0, $v0, 8
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    lh $v1, -0x14($s0)
    addiu $a0, $v0, 0x200
    mult $v1, $a0
    lh $v0, -0x12($s0)
    mflo $v1
    addiu $v0, $v0, -0x3E8
    mult $v0, $a0
    sra $v1, $v1, 12
    sh $v1, -0xC($s0)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, -0xA($s0)
    mult $v0, $s6
    addiu $s1, $s1, 0x14
    lh $a1, -0x10($s0)
    mfhi $a0
    addiu $s3, $s3, 0x1
    addiu $a1, $a1, 0x1194
    mult $a1, $s6
    sra $v1, $v0, 31
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    sra $a1, $a1, 31
    sh $v0, -0x8($s0)
    mfhi $v0
    sra $v0, $v0, 6
    subu $v0, $v0, $a1
    sh $v0, 0x0($s4)
    sh $zero, -0x16($s0)
    sh $zero, -0x4($s0)
    sh $zero, -0x2($s0)
    sh $zero, 0x0($s0)
    addiu $s0, $s0, 0x1C
    slt $v0, $s3, $s7
    bne $v0, $zero, .L801B2C9C
     addiu $s4, $s4, 0x1C
.L801B2E20:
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

# @routine m_vahamut2 801B2E54 MoveNeoBahamutBlockPieces
# WHAT IT DOES: Moves the faces of the piece of ground one frame further and works out their matrices.
# HOW: A face waits for its frame, then flies: its speed gets a 32nd less in each frame, and 50 are added along z. One that has gone 25000 along z
#      gets a matrix of zeros and is not seen any more. While the battle halts, only the matrices are worked out.
# Entry: the space of the piece of ground. Exit: the pieces and their matrices.
.section .text.MoveNeoBahamutBlockPieces, "ax", @progbits
.globl MoveNeoBahamutBlockPieces
MoveNeoBahamutBlockPieces:
    addiu $sp, $sp, -0x38
    sw $s5, 0x2C($sp)
    addu $s5, $a0, $zero
    sw $s2, 0x20($sp)
    lui $s2, %hi(block_pieces)
    addiu $s2, $s2, %lo(block_pieces)
    sw $s3, 0x24($sp)
    lui $s3, %hi(block_piece_matrices)
    addiu $s3, $s3, %lo(block_piece_matrices)
    sw $s4, 0x28($sp)
    addu $s4, $zero, $zero
    sw $s1, 0x1C($sp)
    addiu $s1, $s3, 0x2
    sw $s0, 0x18($sp)
    addiu $s0, $s2, 0x8
    sw $ra, 0x30($sp)
.L801B2E94:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2FA8
     addiu $a0, $s2, 0x14
    lh $v0, 0x0($s2)
    nop
    blez $v0, .L801B2EC4
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
    j .L801B2FA8
     sh $v0, 0x0($s2)
.L801B2EC4:
    lh $v0, 0x0($s0)
    nop
    slti $v0, $v0, 0x61A8
    bne $v0, $zero, .L801B2F10
     nop
    addiu $s0, $s0, 0x1C
    addiu $s2, $s2, 0x1C
    sh $zero, 0xE($s1)
    sh $zero, 0xC($s1)
    sh $zero, 0xA($s1)
    sh $zero, 0x8($s1)
    sh $zero, 0x6($s1)
    sh $zero, 0x4($s1)
    sh $zero, 0x2($s1)
    sh $zero, 0x0($s1)
    addiu $s1, $s1, 0x20
    sh $zero, 0x0($s3)
    j .L801B2FF0
     addiu $s3, $s3, 0x20
.L801B2F10:
    lhu $v0, -0x4($s0)
    lhu $a0, 0x4($s0)
    lhu $v1, -0x2($s0)
    lhu $a1, 0x6($s0)
    addu $v0, $v0, $a0
    sh $v0, -0x4($s0)
    lhu $v0, 0x0($s0)
    addu $v1, $v1, $a1
    sh $v1, -0x2($s0)
    lhu $v1, 0x8($s0)
    lh $a0, 0x4($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    sll $v0, $a0, 5
    subu $v0, $v0, $a0
    lh $v1, 0x6($s0)
    sra $v0, $v0, 5
    sh $v0, 0x4($s0)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    lh $v1, 0x8($s0)
    sra $v0, $v0, 5
    sh $v0, 0x6($s0)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sra $v0, $v0, 5
    lhu $v1, 0xC($s0)
    addiu $v0, $v0, 0x32
    sh $v0, 0x8($s0)
    lhu $v0, 0xE($s0)
    addiu $v1, $v1, 0x12
    sh $v1, 0xC($s0)
    lhu $v1, 0x10($s0)
    addiu $v0, $v0, 0x234
    sh $v0, 0xE($s0)
    addiu $v1, $v1, 0x456
    sh $v1, 0x10($s0)
    addiu $a0, $s2, 0x14
.L801B2FA8:
    addiu $s2, $s2, 0x1C
    lui $a1, %hi(mesh_matrix_work)
    lw $a1, %lo(mesh_matrix_work)($a1)
    jal RotMatrixYXZ
     addiu $s1, $s1, 0x20
    addu $a0, $s5, $zero
    lui $a1, %hi(mesh_matrix_work)
    lw $a1, %lo(mesh_matrix_work)($a1)
    lh $v0, -0x4($s0)
    addu $a2, $s3, $zero
    sw $v0, 0x14($a1)
    lh $v0, -0x2($s0)
    addiu $s3, $s3, 0x20
    sw $v0, 0x18($a1)
    lh $v0, 0x0($s0)
    addiu $s0, $s0, 0x1C
    jal CompMatrix
     sw $v0, 0x1C($a1)
.L801B2FF0:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x1B2
    bne $v0, $zero, .L801B2E94
     nop
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_vahamut2 801B3028 RunNeoBahamutGroundBlock
# WHAT IT DOES: Draws the piece of ground from the frame it is torn out until its last faces are gone.
# HOW: For 45 frames it rises and takes on the stage's own light, for 100 it climbs faster. For 320 frames it hangs in the sky and trembles in the
#      last 45 of them. Then it tips over, trembling and sinking, while its faces break away one after the other; 30 frames later it is drawn far
#      away and at a sixteenth of its size.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunNeoBahamutGroundBlock, "ax", @progbits
.globl RunNeoBahamutGroundBlock
RunNeoBahamutGroundBlock:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $s0, 0x2($s1)
    nop
    slti $v0, $s0, 0x1D1
    beq $v0, $zero, .L801B31F8
     slti $v0, $s0, 0x2D
    beq $v0, $zero, .L801B30D4
     lui $v0, 0xB60B
    ori $v0, $v0, 0x60B7
    sll $v1, $s0, 12
    mult $v1, $v0
    lui $a0, %hi(stage_fade_level)
    lh $a0, %lo(stage_fade_level)($a0)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $v1, $v0, $v1
    subu $v0, $zero, $a0
    mult $v0, $v1
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    lui $at, %hi(D_801EF16A)
    sh $a0, %lo(D_801EF16A)($at)
    bne $v1, $zero, .L801B3164
     nop
    lui $v1, %hi(D_801EF188)
    addiu $v1, $v1, %lo(D_801EF188)
    lw $v0, 0x0($v1)
    j .L801B3160
     addiu $v0, $v0, -0x6F
.L801B30D4:
    addiu $s0, $s0, -0x2D
    slti $v0, $s0, 0x64
    beq $v0, $zero, .L801B3124
     nop
    bne $s0, $zero, .L801B30FC
     nop
    lui $at, %hi(D_801EF188)
    sw $zero, %lo(D_801EF188)($at)
    lui $at, %hi(D_801EF16A)
    sh $zero, %lo(D_801EF16A)($at)
.L801B30FC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3164
     nop
    lui $v1, %hi(D_801EF188)
    addiu $v1, $v1, %lo(D_801EF188)
    lw $v0, 0x0($v1)
    j .L801B3160
     addiu $v0, $v0, -0xC8
.L801B3124:
    addiu $s0, $s0, -0x64
    slti $v0, $s0, 0x140
    beq $v0, $zero, .L801B3164
     nop
    bne $s0, $zero, .L801B3144
     slti $v0, $s0, 0x113
    lui $at, %hi(D_801EF188)
    sw $zero, %lo(D_801EF188)($at)
.L801B3144:
    bne $v0, $zero, .L801B3164
     andi $v0, $s0, 0x1
    lui $v1, %hi(D_801EF184)
    addiu $v1, $v1, %lo(D_801EF184)
    bne $v0, $zero, .L801B3160
     ori $v0, $zero, 0x1E
    addiu $v0, $zero, -0x1E
.L801B3160:
    sw $v0, 0x0($v1)
.L801B3164:
    lui $a0, %hi(neo_bahamut_view)
    addiu $a0, $a0, %lo(neo_bahamut_view)
    lui $a2, %hi(ground_block_work)
    lw $a2, %lo(ground_block_work)($a2)
    lui $a1, %hi(ground_block_matrix)
    addiu $a1, $a1, %lo(ground_block_matrix)
    jal CompMatrix
     addiu $a2, $a2, 0x8
    lui $a0, %hi(ground_block_work)
    lw $a0, %lo(ground_block_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x8
    lui $a0, %hi(ground_block_work)
    lw $a0, %lo(ground_block_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x8
    lui $a0, %hi(stage_colour_red)
    lbu $a0, %lo(stage_colour_red)($a0)
    lui $a1, %hi(stage_colour_green)
    lbu $a1, %lo(stage_colour_green)($a1)
    lui $a2, %hi(stage_colour_blue)
    lbu $a2, %lo(stage_colour_blue)($a2)
    jal SetFarColor
     nop
    lui $a0, %hi(ground_block_request)
    addiu $a0, $a0, %lo(ground_block_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    j .L801B3384
     nop
.L801B31F8:
    addiu $s0, $s0, -0x1D1
    slti $v0, $s0, 0x4B
    beq $v0, $zero, .L801B3378
     nop
    bne $s0, $zero, .L801B321C
     slti $v0, $s0, 0x1E
    jal CutNeoBahamutBlock
     nop
    slti $v0, $s0, 0x1E
.L801B321C:
    beq $v0, $zero, .L801B32C0
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $s0, 12
    mult $v1, $v0
    lui $a0, %hi(ground_block_work)
    lw $a0, %lo(ground_block_work)($a0)
    nop
    addiu $a1, $a0, 0x8
    sh $zero, 0x2($a0)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v1, $v0, $v1
    sll $v0, $v1, 6
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    sh $v0, 0x0($a0)
    srl $v0, $v1, 5
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    andi $v0, $s0, 0x1
    lui $v1, %hi(ground_block_work)
    lw $v1, %lo(ground_block_work)($v1)
    bne $v0, $zero, .L801B328C
     ori $v0, $zero, 0x32
    addiu $v0, $zero, -0x32
.L801B328C:
    sw $v0, 0x1C($v1)
    lui $a0, %hi(neo_bahamut_view)
    addiu $a0, $a0, %lo(neo_bahamut_view)
    sll $v0, $s0, 4
    subu $v0, $v0, $s0
    lui $v1, %hi(ground_block_work)
    lw $v1, %lo(ground_block_work)($v1)
    sll $v0, $v0, 1
    addiu $a1, $v1, 0x8
    addu $a2, $a1, $zero
    sw $v0, 0x24($v1)
    j .L801B3320
     sw $v0, 0x20($v1)
.L801B32C0:
    ori $v0, $zero, 0x1E
    bne $s0, $v0, .L801B3304
     ori $v0, $zero, 0x100
    lui $at, %hi(D_801EF180)
    sh $v0, %lo(D_801EF180)($at)
    lui $at, %hi(D_801EF178)
    sh $v0, %lo(D_801EF178)($at)
    lui $at, %hi(ground_block_matrix)
    sh $v0, %lo(ground_block_matrix)($at)
    addiu $v0, $zero, -0x1388
    lui $at, %hi(D_801EF184)
    sw $v0, %lo(D_801EF184)($at)
    addiu $v0, $zero, -0x4E20
    lui $at, %hi(D_801EF188)
    sw $v0, %lo(D_801EF188)($at)
    lui $at, %hi(D_801EF18C)
    sw $zero, %lo(D_801EF18C)($at)
.L801B3304:
    lui $a0, %hi(neo_bahamut_view)
    addiu $a0, $a0, %lo(neo_bahamut_view)
    lui $a2, %hi(ground_block_work)
    lw $a2, %lo(ground_block_work)($a2)
    lui $a1, %hi(ground_block_matrix)
    addiu $a1, $a1, %lo(ground_block_matrix)
    addiu $a2, $a2, 0x8
.L801B3320:
    jal CompMatrix
     nop
    lui $a0, %hi(ground_block_work)
    lw $a0, %lo(ground_block_work)($a0)
    jal MoveNeoBahamutBlockPieces
     addiu $a0, $a0, 0x8
    lui $a0, %hi(ground_block_request)
    addiu $a0, $a0, %lo(ground_block_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $v0, %hi(block_piece_matrices)
    addiu $v0, $v0, %lo(block_piece_matrices)
    sw $v0, 0x10($sp)
    jal DrawNeoBahamutBlockPieces
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    j .L801B3384
     nop
.L801B3378:
    addiu $v0, $zero, -0x1
    j .L801B33A8
     sh $v0, 0x0($s1)
.L801B3384:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B33A8
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B33A8:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
