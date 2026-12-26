# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_debaria 801B0054 BreakDeBarrierTriangles
# WHAT IT DOES: Readies a loose piece for every triangle of the barrier's model.
# HOW: A piece remembers the middle of its triangle. The farther that is from the model's middle along z, the sooner the piece breaks off and
#      the faster it falls. It gets a random tumble round x and z.
# Entry: the working memory with the set and its next piece, the model's points, the list of triangles with their number in front.
# Exit: the address after the list; the next piece moves on.
.section .text.BreakDeBarrierTriangles, "ax", @progbits
.globl BreakDeBarrierTriangles
BreakDeBarrierTriangles:
    addiu $sp, $sp, -0x48
    sw $fp, 0x40($sp)
    addu $fp, $a0, $zero
    sw $s6, 0x38($sp)
    addu $s6, $a1, $zero
    sw $s2, 0x28($sp)
    addiu $s2, $a2, 0x4
    sw $s3, 0x2C($sp)
    addu $s3, $zero, $zero
    sw $ra, 0x44($sp)
    sw $s7, 0x3C($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    lw $s4, 0x24($fp)
    lw $s7, 0x0($a2)
    lw $v0, 0x2C($fp)
    blez $s7, .L801B02D8
     ori $t2, $zero, 0x61A8
    lui $s5, 0x5555
    ori $s5, $s5, 0x5556
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 9
    sll $v0, $s4, 1
    addu $v0, $v0, $s4
    sll $v0, $v0, 3
    addu $s1, $v0, $v1
.L801B00C8:
    lhu $v0, 0x0($s2)
    nop
    addu $t1, $s6, $v0
    lh $a0, 0x0($t1)
    lh $a1, 0x2($t1)
    lhu $v0, 0x2($s2)
    lh $s0, 0x4($t1)
    addu $t1, $s6, $v0
    lh $v1, 0x0($t1)
    lh $a2, 0x2($t1)
    lhu $v0, 0x4($s2)
    lh $t0, 0x4($t1)
    addu $t1, $s6, $v0
    lh $v0, 0x0($t1)
    addu $a0, $a0, $v1
    addu $a0, $a0, $v0
    mult $a0, $s5
    lh $v0, 0x2($t1)
    mfhi $a3
    addu $a1, $a1, $a2
    addu $a1, $a1, $v0
    mult $a1, $s5
    lh $v0, 0x4($t1)
    mfhi $a2
    addu $s0, $s0, $t0
    addu $s0, $s0, $v0
    mult $s0, $s5
    mfhi $v1
    sra $v0, $s0, 31
    subu $s0, $v1, $v0
    mult $s0, $s0
    mflo $v0
    lui $at, %hi(D_801CAB28)
    addiu $at, $at, %lo(D_801CAB28)
    addu $at, $at, $s1
    sh $s0, 0x0($at)
    div $zero, $v0, $t2
    bne $t2, $zero, .L801B0168
     nop
    break 7
.L801B0168:
    addiu $at, $zero, -0x1
    bne $t2, $at, .L801B0180
     lui $at, 0x8000
    bne $v0, $at, .L801B0180
     nop
    break 6
.L801B0180:
    mflo $s0
    sra $a0, $a0, 31
    subu $a3, $a3, $a0
    sra $a1, $a1, 31
    lui $at, %hi(debarrier_pieces)
    addiu $at, $at, %lo(debarrier_pieces)
    addu $at, $at, $s1
    sh $a3, 0x0($at)
    subu $a2, $a2, $a1
    lui $at, %hi(D_801CAB26)
    addiu $at, $at, %lo(D_801CAB26)
    addu $at, $at, $s1
    sh $a2, 0x0($at)
    ori $v0, $zero, 0xA
    subu $v0, $v0, $s0
    lui $at, %hi(D_801CAB2A)
    addiu $at, $at, %lo(D_801CAB2A)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $v0, %hi(debarrier_pieces)
    addiu $v0, $v0, %lo(debarrier_pieces)
    addu $v0, $s1, $v0
    sh $zero, 0xE($v0)
    sh $zero, 0xC($v0)
    sh $zero, 0xA($v0)
    lui $at, %hi(D_801CAB2C)
    addiu $at, $at, %lo(D_801CAB2C)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    jal func_80042BE0
     sw $t2, 0x18($sp)
    addu $a0, $v0, $zero
    andi $v0, $a0, 0x800
    lw $t2, 0x18($sp)
    beq $v0, $zero, .L801B0220
     andi $v1, $a0, 0x7
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801B0230
     sll $v0, $v0, 2
.L801B0220:
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $zero, $v0
.L801B0230:
    lui $at, %hi(D_801CAB34)
    addiu $at, $at, %lo(D_801CAB34)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801CAB36)
    addiu $at, $at, %lo(D_801CAB36)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    lui $v0, 0x20
    ori $v0, $v0, 0x4080
    and $v0, $a0, $v0
    beq $v0, $zero, .L801B0278
     sra $v1, $a0, 3
    andi $v1, $v1, 0x7
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801B028C
     sll $v0, $v0, 2
.L801B0278:
    andi $v1, $v1, 0x7
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $zero, $v0
.L801B028C:
    lui $at, %hi(D_801CAB38)
    addiu $at, $at, %lo(D_801CAB38)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    addiu $v1, $s0, 0x8
    andi $v0, $a0, 0x3
    addiu $v0, $v0, 0x8
    mult $v1, $v0
    addiu $s4, $s4, 0x1
    addiu $s2, $s2, 0x14
    addiu $s3, $s3, 0x1
    mflo $v0
    lui $at, %hi(D_801CAB3A)
    addiu $at, $at, %lo(D_801CAB3A)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    slt $v0, $s3, $s7
    bne $v0, $zero, .L801B00C8
     addiu $s1, $s1, 0x18
.L801B02D8:
    sw $s4, 0x24($fp)
    addu $v0, $s2, $zero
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

# @routine m_debaria 801B036C DrawDeBarrierTriangles
# WHAT IT DOES: Draws and moves the triangles that have broken off.
# HOW: Each one tumbles round its own middle and moves along z. A table tells how far its colours have gone to the far colour. It is gone after
#      18 frames. While the battle stands still nothing moves.
# Entry: the working memory, the model's points, the list of triangles with their number in front, the barrier's frame.
# Exit: the address after the list; the packets are added and the packet pointer and the next piece move on.
.section .text.DrawDeBarrierTriangles, "ax", @progbits
.globl DrawDeBarrierTriangles
DrawDeBarrierTriangles:
    addiu $sp, $sp, -0x68
    sw $s0, 0x40($sp)
    addu $s0, $a0, $zero
    addu $t1, $a1, $zero
    addu $t7, $a3, $zero
    sw $s4, 0x50($sp)
    addiu $s4, $a2, 0x4
    sw $s7, 0x5C($sp)
    ori $v0, $zero, 0xE
    sw $ra, 0x64($sp)
    sw $fp, 0x60($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    lw $fp, 0x24($s0)
    lw $s2, 0xC($s0)
    lw $v1, 0x8($s0)
    lw $t8, 0x0($a2)
    subu $t3, $v0, $v1
    sw $t8, 0x10($sp)
    lw $v1, 0x2C($s0)
    blez $t8, .L801B09D8
     addu $s7, $zero, $zero
    addiu $s6, $s0, 0x50
    addiu $t2, $s0, 0x30
    addiu $s5, $a2, 0x14
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 9
    sw $v0, 0x18($sp)
    sll $v0, $fp, 1
    addu $v0, $v0, $fp
    sll $v0, $v0, 3
    addu $t0, $v0, $zero
    lw $t8, 0x18($sp)
    addiu $s3, $s2, 0x7
    addu $s1, $v0, $t8
.L801B0408:
    lui $at, %hi(D_801CAB32)
    addiu $at, $at, %lo(D_801CAB32)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x12
    beq $v0, $zero, .L801B09B0
     nop
    lui $at, %hi(D_801CAB2A)
    addiu $at, $at, %lo(D_801CAB2A)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    slt $v0, $v0, $t7
    beq $v0, $zero, .L801B09B0
     nop
    lui $v0, %hi(debarrier_pieces)
    addiu $v0, $v0, %lo(debarrier_pieces)
    addu $a3, $s1, $v0
    lwl $v0, 0x3($a3)
    lwr $v0, 0x0($a3)
    lwl $v1, 0x7($a3)
    lwr $v1, 0x4($a3)
    swl $v0, 0xBB($s0)
    swr $v0, 0xB8($s0)
    swl $v1, 0xBF($s0)
    swr $v1, 0xBC($s0)
    lhu $v0, 0x0($s4)
    nop
    addu $v0, $t1, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x9B($s0)
    swr $v1, 0x98($s0)
    swl $a0, 0x9F($s0)
    swr $a0, 0x9C($s0)
    lhu $v0, 0x98($s0)
    lhu $v1, 0xB8($s0)
    lhu $a0, 0xBA($s0)
    lhu $a1, 0xBC($s0)
    subu $v0, $v0, $v1
    sh $v0, 0x98($s0)
    lhu $v0, 0x9A($s0)
    lhu $v1, 0x9C($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0x9A($s0)
    sh $v1, 0x9C($s0)
    lhu $v0, -0xE($s5)
    nop
    addu $v0, $t1, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xA3($s0)
    swr $v1, 0xA0($s0)
    swl $a0, 0xA7($s0)
    swr $a0, 0xA4($s0)
    lhu $v0, 0xA0($s0)
    lhu $v1, 0xB8($s0)
    lhu $a0, 0xBA($s0)
    lhu $a1, 0xBC($s0)
    subu $v0, $v0, $v1
    sh $v0, 0xA0($s0)
    lhu $v0, 0xA2($s0)
    lhu $v1, 0xA4($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xA2($s0)
    sh $v1, 0xA4($s0)
    lhu $v0, -0xC($s5)
    nop
    addu $v0, $t1, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xAB($s0)
    swr $v1, 0xA8($s0)
    swl $a0, 0xAF($s0)
    swr $a0, 0xAC($s0)
    lhu $v0, 0xA8($s0)
    lhu $a0, 0xB8($s0)
    lhu $v1, 0xAA($s0)
    lhu $a1, 0xBA($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xA8($s0)
    sh $v1, 0xAA($s0)
    lhu $v0, 0xAC($s0)
    lhu $v1, 0xBC($s0)
    lh $a0, 0xB8($s0)
    lh $a1, 0xBA($s0)
    lh $a2, 0xBC($s0)
    subu $v0, $v0, $v1
    sh $v0, 0xAC($s0)
    sw $a0, 0x64($s0)
    sw $a1, 0x68($s0)
    sw $a2, 0x6C($s0)
    lui $at, %hi(D_801CAB2A)
    addiu $at, $at, %lo(D_801CAB2A)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    slt $v0, $v0, $t7
    beq $v0, $zero, .L801B0698
     nop
    lui $at, %hi(D_801CAB36)
    addiu $at, $at, %lo(D_801CAB36)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addu $v0, $v0, $a2
    bne $v1, $zero, .L801B0698
     sw $v0, 0x6C($s0)
    lui $at, %hi(D_801CAB2C)
    addiu $at, $at, %lo(D_801CAB2C)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801CAB32)
    addiu $at, $at, %lo(D_801CAB32)
    addu $at, $at, $s1
    lhu $a2, 0x0($at)
    lui $at, %hi(D_801CAB34)
    addiu $at, $at, %lo(D_801CAB34)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801CAB38)
    addiu $at, $at, %lo(D_801CAB38)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801CAB3A)
    addiu $at, $at, %lo(D_801CAB3A)
    addu $at, $at, $s1
    lhu $a1, 0x0($at)
    addiu $a2, $a2, 0x1
    addu $v0, $v0, $v1
    lui $at, %hi(D_801CAB2C)
    addiu $at, $at, %lo(D_801CAB2C)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801CAB30)
    addiu $at, $at, %lo(D_801CAB30)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801CAB36)
    addiu $at, $at, %lo(D_801CAB36)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_801CAB30)
    addiu $at, $at, %lo(D_801CAB30)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801CAB36)
    addiu $at, $at, %lo(D_801CAB36)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    sh $a2, 0xE($a3)
.L801B0698:
    lui $a0, %hi(debarrier_pieces)
    addiu $a0, $a0, %lo(debarrier_pieces)
    addu $a0, $t0, $a0
    addu $a1, $s6, $zero
    lw $t8, 0x18($sp)
    addiu $a2, $s0, 0x70
    sw $t0, 0x28($sp)
    sw $t1, 0x2C($sp)
    sw $t2, 0x30($sp)
    sw $t3, 0x34($sp)
    sw $t7, 0x38($sp)
    addu $a0, $t8, $a0
    jal BuildDeBarrierPieceTurn
     addiu $a0, $a0, 0x8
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
    addiu $v0, $s0, 0x52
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
    addiu $v0, $s0, 0x54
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
    addiu $v0, $s0, 0x64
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
    addiu $a0, $s0, 0x98
    addiu $v1, $s0, 0xA0
    addiu $v0, $s0, 0xA8
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    ori $v0, $zero, 0x6
    sb $v0, -0x4($s3)
    ori $v0, $zero, 0x30
    sb $v0, 0x0($s3)
    lui $at, %hi(D_801CAB32)
    addiu $at, $at, %lo(D_801CAB32)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(debarrier_piece_fades)
    addiu $at, $at, %lo(debarrier_piece_fades)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $s0, 0x14
    swc2 $24, 0x0($v0)
    addiu $a0, $s2, 0x8
    addiu $v1, $s2, 0x10
    addiu $v0, $s2, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $s0, 0x1C
    swc2 $7, 0x0($v0)
    addiu $v1, $s4, 0x8
    addiu $v0, $s4, 0xC
    lwc2 $20, 0x0($v1)
    lwc2 $21, 0x0($v0)
    lwc2 $22, 0x0($s5)
    lwc2 $6, 0x0($s5)
    mtc2 $a1, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $a0, $s2, 0x4
    addiu $v1, $s2, 0xC
    addiu $v0, $s2, 0x14
    swc2 $20, 0x0($a0)
    swc2 $21, 0x0($v1)
    swc2 $22, 0x0($v0)
    lui $a0, 0xFF
    ori $v0, $zero, 0x32
    ori $a0, $a0, 0xFFFF
    lui $a1, 0xFF00
    sb $v0, 0x0($s3)
    addiu $s3, $s3, 0x1C
    lw $v0, 0x1C($s0)
    lw $t3, 0x34($sp)
    lw $v1, 0x4($s0)
    srav $v0, $v0, $t3
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s2)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    and $a0, $s2, $a0
    sw $v1, 0x0($s2)
    lw $v1, 0x1C($s0)
    lw $v0, 0x4($s0)
    srav $v1, $v1, $t3
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $s2, $s2, 0x1C
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
    lw $t7, 0x38($sp)
    lw $t1, 0x2C($sp)
    lw $t0, 0x28($sp)
.L801B09B0:
    addiu $s7, $s7, 0x1
    addiu $s1, $s1, 0x18
    addiu $t0, $t0, 0x18
    addiu $fp, $fp, 0x1
    addiu $s5, $s5, 0x14
    lw $t8, 0x10($sp)
    nop
    slt $v0, $s7, $t8
    bne $v0, $zero, .L801B0408
     addiu $s4, $s4, 0x14
.L801B09D8:
    addu $v0, $s4, $zero
    sw $fp, 0x24($s0)
    sw $s2, 0xC($s0)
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

# @routine m_debaria 801B0B58 BuildDeBarrierPieceTurn
# WHAT IT DOES: Makes the matrix of a piece's turn round all three axes.
# HOW: The sines and cosines are multiplied out by hand. The scale is handed over but not used.
# Entry: the turn, the matrix to fill, a scale. Exit: the matrix's nine numbers.
.section .text.BuildDeBarrierPieceTurn, "ax", @progbits
.globl BuildDeBarrierPieceTurn
BuildDeBarrierPieceTurn:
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
    jal DeBarrierCosine
     addu $s1, $a1, $zero
    lh $a0, 0x2($s0)
    jal DeBarrierCosine
     addu $s4, $v0, $zero
    lh $a0, 0x4($s0)
    jal DeBarrierCosine
     addu $s5, $v0, $zero
    lh $a0, 0x0($s0)
    jal DeBarrierSine
     addu $s3, $v0, $zero
    lh $a0, 0x2($s0)
    jal DeBarrierSine
     addu $s2, $v0, $zero
    lh $a0, 0x4($s0)
    jal DeBarrierSine
     addu $s0, $v0, $zero
    subu $a0, $zero, $s0
    mult $s3, $a0
    mflo $v1
    mult $v0, $a0
    mflo $a0
    mult $s3, $s5
    mflo $t3
    mult $v0, $s4
    mflo $a1
    sra $v1, $v1, 12
    mult $v1, $s2
    mflo $t0
    mult $v0, $s2
    mflo $a2
    mult $v1, $s4
    mflo $t2
    subu $v0, $zero, $v0
    mult $v0, $s5
    mflo $t4
    mult $s3, $s4
    mflo $a3
    sra $a0, $a0, 12
    mult $a0, $s2
    mflo $t1
    mult $s3, $s2
    mflo $v1
    mult $a0, $s4
    mflo $a0
    subu $v0, $zero, $s5
    mult $v0, $s2
    sh $s0, 0x4($s1)
    sra $t3, $t3, 12
    sh $t3, 0x0($s1)
    sra $a1, $a1, 12
    sra $t0, $t0, 12
    subu $a1, $a1, $t0
    sh $a1, 0x6($s1)
    sra $a2, $a2, 12
    sra $t2, $t2, 12
    addu $a2, $a2, $t2
    mflo $v0
    sh $a2, 0xC($s1)
    sra $t4, $t4, 12
    mult $s5, $s4
    sh $t4, 0x2($s1)
    sra $a3, $a3, 12
    sra $t1, $t1, 12
    addu $a3, $a3, $t1
    sh $a3, 0x8($s1)
    sra $v1, $v1, 12
    sra $a0, $a0, 12
    subu $v1, $v1, $a0
    sh $v1, 0xE($s1)
    sra $v0, $v0, 12
    sh $v0, 0xA($s1)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x10($s1)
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
