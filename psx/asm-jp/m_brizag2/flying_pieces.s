# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag2 801B1B68 DrawIce3AllTexturedTrianglePieces
# WHAT IT DOES: Moves and draws the pieces made of triangles with a texture.
# HOW: The corners are taken from the piece's middle, so that it turns about itself. It is drawn half clear, from both sides, at a brightness of its
#      own. A piece that comes too near to the camera is marked as gone and left out from then on.
# Entry: the work area with the next piece, the points, the list of faces, a fade that is not used. Exit: where the list ends; the piece pointer and
#        the packet pointer in the work area move on.
.section .text.DrawIce3AllTexturedTrianglePieces, "ax", @progbits
.globl DrawIce3AllTexturedTrianglePieces
DrawIce3AllTexturedTrianglePieces:
    addiu $sp, $sp, -0x78
    sw $s1, 0x54($sp)
    addu $s1, $a0, $zero
    sw $fp, 0x70($sp)
    addiu $fp, $a2, 0x4
    sw $s7, 0x6C($sp)
    addu $s7, $zero, $zero
    ori $v1, $zero, 0xE
    sw $ra, 0x74($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s0, 0x50($sp)
    sw $a1, 0x10($sp)
    lw $s6, 0x2C($s1)
    lw $s4, 0xC($s1)
    lw $v0, 0x8($s1)
    lhu $t0, 0x0($a2)
    subu $v1, $v1, $v0
    sw $t0, 0x18($sp)
    beq $t0, $zero, .L801B1FCC
     sw $v1, 0x20($sp)
    addiu $t1, $s1, 0xBC
    addiu $a3, $s1, 0xC4
    addiu $t0, $s1, 0xCC
    sw $t1, 0x28($sp)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    addiu $s2, $s6, 0xE
    addiu $s5, $a2, 0x12
    addiu $s3, $s4, 0x18
    sw $a3, 0x30($sp)
    sw $t0, 0x38($sp)
    sw $t1, 0x40($sp)
.L801B1BF8:
    lh $v0, 0x0($s2)
    nop
    bne $v0, $zero, .L801B1FA8
     nop
    lwl $v0, 0x3($s6)
    lwr $v0, 0x0($s6)
    lwl $v1, 0x7($s6)
    lwr $v1, 0x4($s6)
    swl $v0, 0xDF($s1)
    swr $v0, 0xDC($s1)
    swl $v1, 0xE3($s1)
    swr $v1, 0xE0($s1)
    lhu $v0, 0x0($fp)
    lw $a3, 0x10($sp)
    nop
    addu $v0, $a3, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xBF($s1)
    swr $v1, 0xBC($s1)
    swl $a0, 0xC3($s1)
    swr $a0, 0xC0($s1)
    lhu $v0, 0xBC($s1)
    lhu $v1, 0xDC($s1)
    lhu $a0, 0xDE($s1)
    lhu $a1, 0xE0($s1)
    subu $v0, $v0, $v1
    sh $v0, 0xBC($s1)
    lhu $v0, 0xBE($s1)
    lhu $v1, 0xC0($s1)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xBE($s1)
    sh $v1, 0xC0($s1)
    lhu $v0, -0xC($s5)
    nop
    addu $v0, $a3, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xC7($s1)
    swr $v1, 0xC4($s1)
    swl $a0, 0xCB($s1)
    swr $a0, 0xC8($s1)
    lhu $v0, 0xC4($s1)
    lhu $v1, 0xDC($s1)
    lhu $a0, 0xDE($s1)
    lhu $a1, 0xE0($s1)
    subu $v0, $v0, $v1
    sh $v0, 0xC4($s1)
    lhu $v0, 0xC6($s1)
    lhu $v1, 0xC8($s1)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xC6($s1)
    sh $v1, 0xC8($s1)
    lhu $v0, -0xA($s5)
    nop
    addu $v0, $a3, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xCF($s1)
    swr $v1, 0xCC($s1)
    swl $a0, 0xD3($s1)
    swr $a0, 0xD0($s1)
    lhu $v0, 0xCC($s1)
    lhu $a0, 0xDC($s1)
    lhu $v1, 0xCE($s1)
    lhu $a1, 0xDE($s1)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xCC($s1)
    sh $v1, 0xCE($s1)
    lhu $v0, 0xD0($s1)
    lhu $v1, 0xE0($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xD0($s1)
    lh $v0, 0xDC($s1)
    lh $v1, 0xA($s2)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x68($s1)
    lh $v0, 0xDE($s1)
    lh $v1, 0xC($s2)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x6C($s1)
    lh $v0, 0xE0($s1)
    lh $v1, 0xE($s2)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    addu $v0, $v0, $v1
    bne $a0, $zero, .L801B1DFC
     sw $v0, 0x70($s1)
    lhu $v0, -0x6($s2)
    lhu $v1, 0x2($s2)
    lhu $a0, 0x6($s2)
    lhu $a1, 0x12($s2)
    addu $v0, $v0, $v1
    sh $v0, -0x6($s2)
    lhu $v0, -0x2($s2)
    lhu $v1, 0xA($s2)
    addu $v0, $v0, $a0
    sh $v0, -0x2($s2)
    lhu $v0, 0xC($s2)
    lhu $a0, 0x14($s2)
    addu $v1, $v1, $a1
    sh $v1, 0xA($s2)
    lhu $v1, 0xE($s2)
    lhu $a1, 0x16($s2)
    addu $v0, $v0, $a0
    sh $v0, 0xC($s2)
    lhu $v0, 0x14($s2)
    lhu $a0, 0x18($s2)
    addu $v1, $v1, $a1
    sh $v1, 0xE($s2)
    lhu $v1, 0x18($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x14($s2)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sh $v1, 0x18($s2)
.L801B1DFC:
    addiu $a0, $s6, 0x8
    addiu $s0, $s1, 0x54
    jal RotMatrix
     addu $a1, $s0, $zero
    addiu $a0, $s1, 0x34
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    lw $t4, 0x0($s0)
    lw $t5, 0x4($s0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s0)
    lw $t5, 0xC($s0)
    lw $t6, 0x10($s0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s0)
    lw $t5, 0x18($s0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lw $t0, 0x28($sp)
    lw $t1, 0x30($sp)
    lw $a3, 0x38($sp)
    lwc2 $0, 0x0($t0)
    lwc2 $1, 0x4($t0)
    lwc2 $2, 0x0($t1)
    lwc2 $3, 0x4($t1)
    lwc2 $4, 0x0($a3)
    lwc2 $5, 0x4($a3)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lui $v1, 0x2668
    ori $v1, $v1, 0x6868
    ori $v0, $zero, 0x7
    sb $v0, -0x15($s3)
    sw $v1, -0x14($s3)
    lhu $v0, -0x2($s5)
    lw $v1, 0x14($s1)
    nop
    or $v0, $v0, $v1
    sw $v0, -0x4($s3)
    lw $v0, -0x6($s5)
    nop
    sw $v0, -0xC($s3)
    addiu $v0, $s1, 0x24
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x24($s1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B1EEC
     ori $v0, $zero, 0x1
    j .L801B1FA8
     sh $v0, 0x0($s2)
.L801B1EEC:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, 0x0($s5)
    nop
    sh $v0, 0x4($s3)
    addiu $v0, $s1, 0x18
    swc2 $24, 0x0($v0)
    lw $v0, 0x18($s1)
    nop
    beq $v0, $zero, .L801B1FA8
     addiu $v1, $s4, 0x8
    addiu $v0, $s4, 0x10
    swc2 $12, 0x0($v1)
    swc2 $13, 0x0($v0)
    swc2 $14, 0x0($s3)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $s1, 0x20
    swc2 $7, 0x0($v0)
    lui $a1, 0xFF00
    addiu $s3, $s3, 0x20
    lw $v0, 0x20($s1)
    lw $t0, 0x20($sp)
    lw $v1, 0x4($s1)
    lw $t1, 0x40($sp)
    srav $v0, $v0, $t0
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    and $a0, $s4, $t1
    lw $v1, 0x0($s4)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a1
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($s4)
    lw $v1, 0x20($s1)
    lw $v0, 0x4($s1)
    srav $v1, $v1, $t0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $s4, $s4, 0x20
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B1FA8:
    addiu $s7, $s7, 0x1
    addiu $s5, $s5, 0x10
    addiu $fp, $fp, 0x10
    addiu $s2, $s2, 0x28
    lw $a3, 0x18($sp)
    nop
    slt $v0, $s7, $a3
    bne $v0, $zero, .L801B1BF8
     addiu $s6, $s6, 0x28
.L801B1FCC:
    addu $v0, $fp, $zero
    sw $s6, 0x2C($s1)
    sw $s4, 0xC($s1)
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

# @routine m_brizag2 801B200C DrawIce3AllTexturedQuadPieces
# WHAT IT DOES: Moves and draws the pieces made of quads with a texture.
# HOW: As for the triangles; the fourth corner is projected only when the piece is drawn.
# Entry: the work area with the next piece, the points, the list of faces, a fade that is not used. Exit: where the list ends; the piece pointer and
#        the packet pointer in the work area move on.
.section .text.DrawIce3AllTexturedQuadPieces, "ax", @progbits
.globl DrawIce3AllTexturedQuadPieces
DrawIce3AllTexturedQuadPieces:
    addiu $sp, $sp, -0x78
    sw $s1, 0x54($sp)
    addu $s1, $a0, $zero
    sw $s7, 0x6C($sp)
    addu $s7, $a1, $zero
    addiu $t0, $a2, 0x4
    sw $fp, 0x70($sp)
    addu $fp, $zero, $zero
    ori $v1, $zero, 0xE
    sw $ra, 0x74($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s0, 0x50($sp)
    sw $t0, 0x20($sp)
    lw $s6, 0x2C($s1)
    lw $s5, 0xC($s1)
    lw $v0, 0x8($s1)
    lw $t1, 0x0($a2)
    subu $v1, $v1, $v0
    sw $t1, 0x10($sp)
    blez $t1, .L801B2508
     sw $v1, 0x18($sp)
    addiu $a3, $s1, 0xBC
    addiu $t0, $s1, 0xC4
    addiu $t1, $s1, 0xCC
    sw $a3, 0x28($sp)
    addiu $a3, $s1, 0xD4
    addiu $s2, $s6, 0xE
    addiu $s4, $a2, 0x14
    addiu $s3, $s5, 0x20
    sw $t0, 0x30($sp)
    sw $t1, 0x38($sp)
    sw $a3, 0x40($sp)
.L801B209C:
    lh $v0, 0x0($s2)
    nop
    bne $v0, $zero, .L801B24E0
     nop
    lwl $v0, 0x3($s6)
    lwr $v0, 0x0($s6)
    lwl $v1, 0x7($s6)
    lwr $v1, 0x4($s6)
    swl $v0, 0xDF($s1)
    swr $v0, 0xDC($s1)
    swl $v1, 0xE3($s1)
    swr $v1, 0xE0($s1)
    lw $t0, 0x20($sp)
    nop
    lhu $v0, 0x0($t0)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xBF($s1)
    swr $v1, 0xBC($s1)
    swl $a0, 0xC3($s1)
    swr $a0, 0xC0($s1)
    lhu $v0, 0xBC($s1)
    lhu $v1, 0xDC($s1)
    lhu $a0, 0xDE($s1)
    lhu $a1, 0xE0($s1)
    subu $v0, $v0, $v1
    sh $v0, 0xBC($s1)
    lhu $v0, 0xBE($s1)
    lhu $v1, 0xC0($s1)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xBE($s1)
    sh $v1, 0xC0($s1)
    lhu $v0, -0xE($s4)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xC7($s1)
    swr $v1, 0xC4($s1)
    swl $a0, 0xCB($s1)
    swr $a0, 0xC8($s1)
    lhu $v0, 0xC4($s1)
    lhu $v1, 0xDC($s1)
    lhu $a0, 0xDE($s1)
    lhu $a1, 0xE0($s1)
    subu $v0, $v0, $v1
    sh $v0, 0xC4($s1)
    lhu $v0, 0xC6($s1)
    lhu $v1, 0xC8($s1)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xC6($s1)
    sh $v1, 0xC8($s1)
    lhu $v0, -0xC($s4)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xCF($s1)
    swr $v1, 0xCC($s1)
    swl $a0, 0xD3($s1)
    swr $a0, 0xD0($s1)
    lhu $v0, 0xCC($s1)
    lhu $a0, 0xDC($s1)
    lhu $v1, 0xCE($s1)
    lhu $a1, 0xDE($s1)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xCC($s1)
    sh $v1, 0xCE($s1)
    lhu $v0, 0xD0($s1)
    lhu $v1, 0xE0($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xD0($s1)
    lhu $v0, -0xA($s4)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xD7($s1)
    swr $v1, 0xD4($s1)
    swl $a0, 0xDB($s1)
    swr $a0, 0xD8($s1)
    lhu $v0, 0xD4($s1)
    lhu $v1, 0xDC($s1)
    lhu $a0, 0xDE($s1)
    lhu $a1, 0xE0($s1)
    subu $v0, $v0, $v1
    sh $v0, 0xD4($s1)
    lhu $v0, 0xD6($s1)
    lhu $v1, 0xD8($s1)
    subu $v0, $v0, $a0
    sh $v0, 0xD6($s1)
    lh $v0, 0xDC($s1)
    subu $v1, $v1, $a1
    sh $v1, 0xD8($s1)
    lh $v1, 0xA($s2)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x68($s1)
    lh $v0, 0xDE($s1)
    lh $v1, 0xC($s2)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x6C($s1)
    lh $v0, 0xE0($s1)
    lh $v1, 0xE($s2)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    addu $v0, $v0, $v1
    bne $a0, $zero, .L801B2300
     sw $v0, 0x70($s1)
    lhu $v0, -0x6($s2)
    lhu $v1, 0x2($s2)
    lhu $a0, 0x6($s2)
    lhu $a1, 0x12($s2)
    addu $v0, $v0, $v1
    sh $v0, -0x6($s2)
    lhu $v0, -0x2($s2)
    lhu $v1, 0xA($s2)
    addu $v0, $v0, $a0
    sh $v0, -0x2($s2)
    lhu $v0, 0xC($s2)
    lhu $a0, 0x14($s2)
    addu $v1, $v1, $a1
    sh $v1, 0xA($s2)
    lhu $v1, 0xE($s2)
    lhu $a1, 0x16($s2)
    addu $v0, $v0, $a0
    sh $v0, 0xC($s2)
    lhu $v0, 0x14($s2)
    lhu $a0, 0x18($s2)
    addu $v1, $v1, $a1
    sh $v1, 0xE($s2)
    lhu $v1, 0x18($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x14($s2)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sh $v1, 0x18($s2)
.L801B2300:
    addiu $a0, $s6, 0x8
    addiu $s0, $s1, 0x54
    jal RotMatrix
     addu $a1, $s0, $zero
    addiu $a0, $s1, 0x34
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    lw $t4, 0x0($s0)
    lw $t5, 0x4($s0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s0)
    lw $t5, 0xC($s0)
    lw $t6, 0x10($s0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s0)
    lw $t5, 0x18($s0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lw $t1, 0x28($sp)
    lw $a3, 0x30($sp)
    lw $t0, 0x38($sp)
    lwc2 $0, 0x0($t1)
    lwc2 $1, 0x4($t1)
    lwc2 $2, 0x0($a3)
    lwc2 $3, 0x4($a3)
    lwc2 $4, 0x0($t0)
    lwc2 $5, 0x4($t0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lui $v1, 0x2E68
    ori $v1, $v1, 0x6868
    ori $v0, $zero, 0x9
    sb $v0, -0x1D($s3)
    sw $v1, -0x1C($s3)
    lhu $v0, -0x4($s4)
    lw $v1, 0x14($s1)
    nop
    or $v0, $v0, $v1
    sw $v0, -0xC($s3)
    lw $v0, -0x8($s4)
    nop
    sw $v0, -0x14($s3)
    addiu $v0, $s1, 0x24
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x24($s1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B23F0
     ori $v0, $zero, 0x1
    j .L801B24E0
     sh $v0, 0x0($s2)
.L801B23F0:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, -0x2($s4)
    nop
    sh $v0, -0x4($s3)
    lhu $v0, 0x0($s4)
    nop
    sh $v0, 0x4($s3)
    addiu $v0, $s1, 0x18
    swc2 $24, 0x0($v0)
    lw $v0, 0x18($s1)
    nop
    beq $v0, $zero, .L801B24E0
     addiu $a0, $s5, 0x8
    addiu $v1, $s5, 0x10
    addiu $v0, $s5, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    lw $t1, 0x40($sp)
    nop
    lwc2 $0, 0x0($t1)
    lwc2 $1, 0x4($t1)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    swc2 $14, 0x0($s3)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $s1, 0x20
    swc2 $7, 0x0($v0)
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a1, 0xFF00
    addiu $s3, $s3, 0x28
    lw $v0, 0x20($s1)
    lw $a3, 0x18($sp)
    lw $v1, 0x4($s1)
    srav $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s5)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    and $a0, $s5, $a0
    sw $v1, 0x0($s5)
    lw $v1, 0x20($s1)
    lw $v0, 0x4($s1)
    srav $v1, $v1, $a3
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $s5, $s5, 0x28
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B24E0:
    addiu $fp, $fp, 0x1
    addiu $s4, $s4, 0x14
    addiu $s2, $s2, 0x28
    addiu $s6, $s6, 0x28
    lw $t0, 0x20($sp)
    lw $t1, 0x10($sp)
    addiu $t0, $t0, 0x14
    slt $v0, $fp, $t1
    bne $v0, $zero, .L801B209C
     sw $t0, 0x20($sp)
.L801B2508:
    lw $v0, 0x20($sp)
    sw $s6, 0x2C($s1)
    sw $s5, 0xC($s1)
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

# @routine m_brizag2 801B2548 DrawIce3AllShadedTrianglePieces
# WHAT IT DOES: Moves and draws the pieces made of triangles with a colour at each corner.
# HOW: As for those with a texture, with the colours of the model.
# Entry: the work area with the next piece, the points, the list of faces, a fade that is not used. Exit: where the list ends; the piece pointer and
#        the packet pointer in the work area move on.
.section .text.DrawIce3AllShadedTrianglePieces, "ax", @progbits
.globl DrawIce3AllShadedTrianglePieces
DrawIce3AllShadedTrianglePieces:
    addiu $sp, $sp, -0x78
    sw $s1, 0x54($sp)
    addu $s1, $a0, $zero
    sw $fp, 0x70($sp)
    addiu $fp, $a2, 0x4
    sw $s7, 0x6C($sp)
    addu $s7, $zero, $zero
    ori $v1, $zero, 0xE
    sw $ra, 0x74($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s0, 0x50($sp)
    sw $a1, 0x10($sp)
    lw $s6, 0x2C($s1)
    lw $s4, 0xC($s1)
    lw $v0, 0x8($s1)
    lw $a3, 0x0($a2)
    subu $v1, $v1, $v0
    sw $a3, 0x18($sp)
    blez $a3, .L801B299C
     sw $v1, 0x20($sp)
    addiu $t0, $s1, 0xBC
    addiu $t1, $s1, 0xC4
    addiu $a3, $s1, 0xCC
    sw $t0, 0x28($sp)
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    addiu $s2, $s6, 0xE
    addiu $s5, $a2, 0x14
    addiu $s3, $s4, 0x18
    sw $t1, 0x30($sp)
    sw $a3, 0x38($sp)
    sw $t0, 0x40($sp)
.L801B25D8:
    lh $v0, 0x0($s2)
    nop
    bne $v0, $zero, .L801B2978
     nop
    lwl $v0, 0x3($s6)
    lwr $v0, 0x0($s6)
    lwl $v1, 0x7($s6)
    lwr $v1, 0x4($s6)
    swl $v0, 0xDF($s1)
    swr $v0, 0xDC($s1)
    swl $v1, 0xE3($s1)
    swr $v1, 0xE0($s1)
    lhu $v0, 0x0($fp)
    lw $t1, 0x10($sp)
    nop
    addu $v0, $t1, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xBF($s1)
    swr $v1, 0xBC($s1)
    swl $a0, 0xC3($s1)
    swr $a0, 0xC0($s1)
    lhu $v0, 0xBC($s1)
    lhu $v1, 0xDC($s1)
    lhu $a0, 0xDE($s1)
    lhu $a1, 0xE0($s1)
    subu $v0, $v0, $v1
    sh $v0, 0xBC($s1)
    lhu $v0, 0xBE($s1)
    lhu $v1, 0xC0($s1)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xBE($s1)
    sh $v1, 0xC0($s1)
    lhu $v0, -0xE($s5)
    nop
    addu $v0, $t1, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xC7($s1)
    swr $v1, 0xC4($s1)
    swl $a0, 0xCB($s1)
    swr $a0, 0xC8($s1)
    lhu $v0, 0xC4($s1)
    lhu $v1, 0xDC($s1)
    lhu $a0, 0xDE($s1)
    lhu $a1, 0xE0($s1)
    subu $v0, $v0, $v1
    sh $v0, 0xC4($s1)
    lhu $v0, 0xC6($s1)
    lhu $v1, 0xC8($s1)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xC6($s1)
    sh $v1, 0xC8($s1)
    lhu $v0, -0xC($s5)
    nop
    addu $v0, $t1, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xCF($s1)
    swr $v1, 0xCC($s1)
    swl $a0, 0xD3($s1)
    swr $a0, 0xD0($s1)
    lhu $v0, 0xCC($s1)
    lhu $a0, 0xDC($s1)
    lhu $v1, 0xCE($s1)
    lhu $a1, 0xDE($s1)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xCC($s1)
    sh $v1, 0xCE($s1)
    lhu $v0, 0xD0($s1)
    lhu $v1, 0xE0($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xD0($s1)
    lh $v0, 0xDC($s1)
    lh $v1, 0xA($s2)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x68($s1)
    lh $v0, 0xDE($s1)
    lh $v1, 0xC($s2)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x6C($s1)
    lh $v0, 0xE0($s1)
    lh $v1, 0xE($s2)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    addu $v0, $v0, $v1
    bne $a0, $zero, .L801B27DC
     sw $v0, 0x70($s1)
    lhu $v0, -0x6($s2)
    lhu $v1, 0x2($s2)
    lhu $a0, 0x6($s2)
    lhu $a1, 0x12($s2)
    addu $v0, $v0, $v1
    sh $v0, -0x6($s2)
    lhu $v0, -0x2($s2)
    lhu $v1, 0xA($s2)
    addu $v0, $v0, $a0
    sh $v0, -0x2($s2)
    lhu $v0, 0xC($s2)
    lhu $a0, 0x14($s2)
    addu $v1, $v1, $a1
    sh $v1, 0xA($s2)
    lhu $v1, 0xE($s2)
    lhu $a1, 0x16($s2)
    addu $v0, $v0, $a0
    sh $v0, 0xC($s2)
    lhu $v0, 0x14($s2)
    lhu $a0, 0x18($s2)
    addu $v1, $v1, $a1
    sh $v1, 0xE($s2)
    lhu $v1, 0x18($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x14($s2)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sh $v1, 0x18($s2)
.L801B27DC:
    addiu $a0, $s6, 0x8
    addiu $s0, $s1, 0x54
    jal RotMatrix
     addu $a1, $s0, $zero
    addiu $a0, $s1, 0x34
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    lw $t4, 0x0($s0)
    lw $t5, 0x4($s0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s0)
    lw $t5, 0xC($s0)
    lw $t6, 0x10($s0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s0)
    lw $t5, 0x18($s0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lw $a3, 0x28($sp)
    lw $t0, 0x30($sp)
    lw $t1, 0x38($sp)
    lwc2 $0, 0x0($a3)
    lwc2 $1, 0x4($a3)
    lwc2 $2, 0x0($t0)
    lwc2 $3, 0x4($t0)
    lwc2 $4, 0x0($t1)
    lwc2 $5, 0x4($t1)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lw $v0, -0x8($s5)
    nop
    sw $v0, -0x14($s3)
    lw $v0, -0x4($s5)
    nop
    sw $v0, -0xC($s3)
    lw $v1, 0x0($s5)
    ori $v0, $zero, 0x6
    sb $v0, -0x15($s3)
    ori $v0, $zero, 0x32
    sb $v0, -0x11($s3)
    addiu $v0, $s1, 0x24
    sw $v1, -0x4($s3)
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x24($s1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B28C8
     ori $v0, $zero, 0x1
    j .L801B2978
     sh $v0, 0x0($s2)
.L801B28C8:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $s1, 0x18
    swc2 $24, 0x0($v0)
    lw $v0, 0x18($s1)
    nop
    beq $v0, $zero, .L801B2978
     addiu $v1, $s4, 0x8
    addiu $v0, $s4, 0x10
    swc2 $12, 0x0($v1)
    swc2 $13, 0x0($v0)
    swc2 $14, 0x0($s3)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $s1, 0x20
    swc2 $7, 0x0($v0)
    lui $a1, 0xFF00
    addiu $s3, $s3, 0x1C
    lw $v0, 0x20($s1)
    lw $a3, 0x20($sp)
    lw $v1, 0x4($s1)
    lw $t0, 0x40($sp)
    srav $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    and $a0, $s4, $t0
    lw $v1, 0x0($s4)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a1
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($s4)
    lw $v1, 0x20($s1)
    lw $v0, 0x4($s1)
    srav $v1, $v1, $a3
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $s4, $s4, 0x1C
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B2978:
    addiu $s7, $s7, 0x1
    addiu $s5, $s5, 0x14
    addiu $fp, $fp, 0x14
    addiu $s2, $s2, 0x28
    lw $t1, 0x18($sp)
    nop
    slt $v0, $s7, $t1
    bne $v0, $zero, .L801B25D8
     addiu $s6, $s6, 0x28
.L801B299C:
    addu $v0, $fp, $zero
    sw $s6, 0x2C($s1)
    sw $s4, 0xC($s1)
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

# @routine m_brizag2 801B29DC DrawIce3AllShadedQuadPieces
# WHAT IT DOES: Moves and draws the pieces made of quads with a colour at each corner.
# HOW: As for the triangles; the fourth corner is projected only when the piece is drawn.
# Entry: the work area with the next piece, the points, the list of faces, a fade that is not used. Exit: where the list ends; the piece pointer and
#        the packet pointer in the work area move on.
.section .text.DrawIce3AllShadedQuadPieces, "ax", @progbits
.globl DrawIce3AllShadedQuadPieces
DrawIce3AllShadedQuadPieces:
    addiu $sp, $sp, -0x78
    sw $s1, 0x54($sp)
    addu $s1, $a0, $zero
    sw $s7, 0x6C($sp)
    addu $s7, $a1, $zero
    addiu $a3, $a2, 0x4
    sw $fp, 0x70($sp)
    addu $fp, $zero, $zero
    ori $v1, $zero, 0xE
    sw $ra, 0x74($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s0, 0x50($sp)
    sw $a3, 0x20($sp)
    lw $s6, 0x2C($s1)
    lw $s5, 0xC($s1)
    lw $v0, 0x8($s1)
    lw $t0, 0x0($a2)
    subu $v1, $v1, $v0
    sw $t0, 0x10($sp)
    blez $t0, .L801B2EC8
     sw $v1, 0x18($sp)
    addiu $t1, $s1, 0xBC
    addiu $a3, $s1, 0xC4
    addiu $t0, $s1, 0xCC
    sw $t1, 0x28($sp)
    addiu $t1, $s1, 0xD4
    addiu $s2, $s6, 0xE
    addiu $s4, $a2, 0x18
    addiu $s3, $s5, 0x20
    sw $a3, 0x30($sp)
    sw $t0, 0x38($sp)
    sw $t1, 0x40($sp)
.L801B2A6C:
    lh $v0, 0x0($s2)
    nop
    bne $v0, $zero, .L801B2EA0
     nop
    lwl $v0, 0x3($s6)
    lwr $v0, 0x0($s6)
    lwl $v1, 0x7($s6)
    lwr $v1, 0x4($s6)
    swl $v0, 0xDF($s1)
    swr $v0, 0xDC($s1)
    swl $v1, 0xE3($s1)
    swr $v1, 0xE0($s1)
    lw $a3, 0x20($sp)
    nop
    lhu $v0, 0x0($a3)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xBF($s1)
    swr $v1, 0xBC($s1)
    swl $a0, 0xC3($s1)
    swr $a0, 0xC0($s1)
    lhu $v0, 0xBC($s1)
    lhu $v1, 0xDC($s1)
    lhu $a0, 0xDE($s1)
    lhu $a1, 0xE0($s1)
    subu $v0, $v0, $v1
    sh $v0, 0xBC($s1)
    lhu $v0, 0xBE($s1)
    lhu $v1, 0xC0($s1)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xBE($s1)
    sh $v1, 0xC0($s1)
    lhu $v0, -0x12($s4)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xC7($s1)
    swr $v1, 0xC4($s1)
    swl $a0, 0xCB($s1)
    swr $a0, 0xC8($s1)
    lhu $v0, 0xC4($s1)
    lhu $v1, 0xDC($s1)
    lhu $a0, 0xDE($s1)
    lhu $a1, 0xE0($s1)
    subu $v0, $v0, $v1
    sh $v0, 0xC4($s1)
    lhu $v0, 0xC6($s1)
    lhu $v1, 0xC8($s1)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xC6($s1)
    sh $v1, 0xC8($s1)
    lhu $v0, -0x10($s4)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xCF($s1)
    swr $v1, 0xCC($s1)
    swl $a0, 0xD3($s1)
    swr $a0, 0xD0($s1)
    lhu $v0, 0xCC($s1)
    lhu $a0, 0xDC($s1)
    lhu $v1, 0xCE($s1)
    lhu $a1, 0xDE($s1)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xCC($s1)
    sh $v1, 0xCE($s1)
    lhu $v0, 0xD0($s1)
    lhu $v1, 0xE0($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xD0($s1)
    lhu $v0, -0xE($s4)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xD7($s1)
    swr $v1, 0xD4($s1)
    swl $a0, 0xDB($s1)
    swr $a0, 0xD8($s1)
    lhu $v0, 0xD4($s1)
    lhu $v1, 0xDC($s1)
    lhu $a0, 0xDE($s1)
    lhu $a1, 0xE0($s1)
    subu $v0, $v0, $v1
    sh $v0, 0xD4($s1)
    lhu $v0, 0xD6($s1)
    lhu $v1, 0xD8($s1)
    subu $v0, $v0, $a0
    sh $v0, 0xD6($s1)
    lh $v0, 0xDC($s1)
    subu $v1, $v1, $a1
    sh $v1, 0xD8($s1)
    lh $v1, 0xA($s2)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x68($s1)
    lh $v0, 0xDE($s1)
    lh $v1, 0xC($s2)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x6C($s1)
    lh $v0, 0xE0($s1)
    lh $v1, 0xE($s2)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    addu $v0, $v0, $v1
    bne $a0, $zero, .L801B2CD0
     sw $v0, 0x70($s1)
    lhu $v0, -0x6($s2)
    lhu $v1, 0x2($s2)
    lhu $a0, 0x6($s2)
    lhu $a1, 0x12($s2)
    addu $v0, $v0, $v1
    sh $v0, -0x6($s2)
    lhu $v0, -0x2($s2)
    lhu $v1, 0xA($s2)
    addu $v0, $v0, $a0
    sh $v0, -0x2($s2)
    lhu $v0, 0xC($s2)
    lhu $a0, 0x14($s2)
    addu $v1, $v1, $a1
    sh $v1, 0xA($s2)
    lhu $v1, 0xE($s2)
    lhu $a1, 0x16($s2)
    addu $v0, $v0, $a0
    sh $v0, 0xC($s2)
    lhu $v0, 0x14($s2)
    lhu $a0, 0x18($s2)
    addu $v1, $v1, $a1
    sh $v1, 0xE($s2)
    lhu $v1, 0x18($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x14($s2)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sh $v1, 0x18($s2)
.L801B2CD0:
    addiu $a0, $s6, 0x8
    addiu $s0, $s1, 0x54
    jal RotMatrix
     addu $a1, $s0, $zero
    addiu $a0, $s1, 0x34
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    lw $t4, 0x0($s0)
    lw $t5, 0x4($s0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s0)
    lw $t5, 0xC($s0)
    lw $t6, 0x10($s0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s0)
    lw $t5, 0x18($s0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lw $t0, 0x28($sp)
    lw $t1, 0x30($sp)
    lw $a3, 0x38($sp)
    lwc2 $0, 0x0($t0)
    lwc2 $1, 0x4($t0)
    lwc2 $2, 0x0($t1)
    lwc2 $3, 0x4($t1)
    lwc2 $4, 0x0($a3)
    lwc2 $5, 0x4($a3)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lw $v0, -0xC($s4)
    nop
    sw $v0, -0x1C($s3)
    lw $v0, -0x8($s4)
    nop
    sw $v0, -0x14($s3)
    lw $v0, -0x4($s4)
    nop
    sw $v0, -0xC($s3)
    lw $v1, 0x0($s4)
    ori $v0, $zero, 0x8
    sb $v0, -0x1D($s3)
    ori $v0, $zero, 0x3A
    sb $v0, -0x19($s3)
    addiu $v0, $s1, 0x24
    sw $v1, -0x4($s3)
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x24($s1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B2DC8
     ori $v0, $zero, 0x1
    j .L801B2EA0
     sh $v0, 0x0($s2)
.L801B2DC8:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $s1, 0x18
    swc2 $24, 0x0($v0)
    lw $v0, 0x18($s1)
    nop
    beq $v0, $zero, .L801B2EA0
     addiu $a0, $s5, 0x8
    addiu $v1, $s5, 0x10
    addiu $v0, $s5, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    lw $t0, 0x40($sp)
    nop
    lwc2 $0, 0x0($t0)
    lwc2 $1, 0x4($t0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    swc2 $14, 0x0($s3)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $s1, 0x20
    swc2 $7, 0x0($v0)
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a1, 0xFF00
    addiu $s3, $s3, 0x24
    lw $v0, 0x20($s1)
    lw $t1, 0x18($sp)
    lw $v1, 0x4($s1)
    srav $v0, $v0, $t1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s5)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    and $a0, $s5, $a0
    sw $v1, 0x0($s5)
    lw $v1, 0x20($s1)
    lw $v0, 0x4($s1)
    srav $v1, $v1, $t1
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $s5, $s5, 0x24
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B2EA0:
    addiu $fp, $fp, 0x1
    addiu $s4, $s4, 0x18
    addiu $s2, $s2, 0x28
    addiu $s6, $s6, 0x28
    lw $a3, 0x20($sp)
    lw $t0, 0x10($sp)
    addiu $a3, $a3, 0x18
    slt $v0, $fp, $t0
    bne $v0, $zero, .L801B2A6C
     sw $a3, 0x20($sp)
.L801B2EC8:
    lw $v0, 0x20($sp)
    sw $s6, 0x2C($s1)
    sw $s5, 0xC($s1)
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

# @routine m_brizag2 801B2F08 DrawIce3AllPieces
# WHAT IT DOES: Moves and draws a model of ice in its pieces.
# HOW: As for the whole model: the texture page comes from the first list, and the stack stands in the fast RAM while the four lists are drawn.
# Entry: the work area with the model, the pieces, the camera, the order, the shift and the packet pointer; a fade that is not used. Exit: the place
#        behind the last packet.
.section .text.DrawIce3AllPieces, "ax", @progbits
.globl DrawIce3AllPieces
DrawIce3AllPieces:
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
    and $v0, $v0, $v1
    sw $v0, 0x14($s1)
    addu $t0, $t1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    addu $a1, $s0, $zero
    jal DrawIce3AllTexturedTrianglePieces
     addu $a3, $s2, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawIce3AllTexturedQuadPieces
     addu $a3, $s2, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawIce3AllShadedTrianglePieces
     addu $a3, $s2, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawIce3AllShadedQuadPieces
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
