# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dethper 801B048C BreakDeSpellTriangles
# WHAT IT DOES: Makes a piece of every triangle of the large sign.
# HOW: The piece starts where it lies. Its step is 384 along the normal, the cross product of two edges brought to length one.
# Entry: the work, the points, the list of triangles. Exit: where the next list begins; the number of pieces grows.
.section .text.BreakDeSpellTriangles, "ax", @progbits
.globl BreakDeSpellTriangles
BreakDeSpellTriangles:
    addiu $sp, $sp, -0x40
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s7, 0x34($sp)
    addu $s7, $a1, $zero
    sw $s5, 0x2C($sp)
    addiu $s5, $a2, 0x4
    sw $s3, 0x24($sp)
    sw $ra, 0x3C($sp)
    sw $fp, 0x38($sp)
    sw $s6, 0x30($sp)
    sw $s4, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    lw $s4, 0x24($s0)
    lhu $fp, 0x0($a2)
    lw $v0, 0x2C($s0)
    beq $fp, $zero, .L801B0634
     addu $s3, $zero, $zero
    addiu $s6, $s0, 0xA0
    addiu $s2, $a2, 0x8
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $v0, $s4, 1
    addu $v0, $v0, $s4
    sll $v0, $v0, 3
    addu $s1, $v0, $v1
.L801B04FC:
    lhu $a2, -0x2($s2)
    lhu $a0, 0x0($s2)
    addu $a2, $s7, $a2
    addu $a0, $s7, $a0
    lh $v0, 0x0($a2)
    lh $v1, 0x0($a0)
    lhu $a3, 0x0($s5)
    subu $v0, $v0, $v1
    sw $v0, 0x80($s0)
    lh $v0, 0x2($a2)
    lh $v1, 0x2($a0)
    addiu $a1, $s0, 0x90
    subu $v0, $v0, $v1
    sw $v0, 0x84($s0)
    lh $v0, 0x4($a2)
    lh $v1, 0x4($a0)
    addu $a3, $s7, $a3
    subu $v0, $v0, $v1
    sw $v0, 0x88($s0)
    lh $v0, 0x0($a3)
    lh $v1, 0x0($a2)
    addiu $s4, $s4, 0x1
    subu $v0, $v0, $v1
    sw $v0, 0x90($s0)
    lh $v0, 0x2($a3)
    lh $v1, 0x2($a2)
    addiu $a0, $s0, 0x80
    subu $v0, $v0, $v1
    sw $v0, 0x94($s0)
    lh $v0, 0x4($a3)
    lh $v1, 0x4($a2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x98($s0)
    lui $v0, %hi(despell_pieces)
    addiu $v0, $v0, %lo(despell_pieces)
    addu $v0, $s1, $v0
    sh $zero, 0xC($v0)
    sh $zero, 0xA($v0)
    lui $at, %hi(D_801CF0F8)
    addiu $at, $at, %lo(D_801CF0F8)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    jal OuterProduct12
     addu $a2, $s6, $zero
    addu $a0, $s6, $zero
    jal func_80039EC4
     addu $a1, $s6, $zero
    lw $v1, 0xA0($s0)
    addiu $s2, $s2, 0x10
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v0, $v0, 5
    lui $at, %hi(D_801CF100)
    addiu $at, $at, %lo(D_801CF100)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lw $v1, 0xA4($s0)
    addiu $s5, $s5, 0x10
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v0, $v0, 5
    lui $at, %hi(D_801CF102)
    addiu $at, $at, %lo(D_801CF102)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lw $v1, 0xA8($s0)
    addiu $s3, $s3, 0x1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v0, $v0, 5
    lui $at, %hi(D_801CF104)
    addiu $at, $at, %lo(D_801CF104)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    slt $v0, $s3, $fp
    bne $v0, $zero, .L801B04FC
     addiu $s1, $s1, 0x18
.L801B0634:
    sw $s4, 0x24($s0)
    addu $v0, $s5, $zero
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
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

# @routine m_dethper 801B0670 BreakDeSpellQuads
# WHAT IT DOES: Makes a piece of every face with four corners of the large sign.
# HOW: As the triangles; the first three corners give the normal.
# Entry: the work, the points, the list of faces. Exit: where the list ends; the number of pieces grows.
.section .text.BreakDeSpellQuads, "ax", @progbits
.globl BreakDeSpellQuads
BreakDeSpellQuads:
    addiu $sp, $sp, -0x40
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s7, 0x34($sp)
    addu $s7, $a1, $zero
    sw $s5, 0x2C($sp)
    addiu $s5, $a2, 0x4
    sw $s3, 0x24($sp)
    sw $ra, 0x3C($sp)
    sw $fp, 0x38($sp)
    sw $s6, 0x30($sp)
    sw $s4, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    lw $s4, 0x24($s0)
    lhu $fp, 0x0($a2)
    lw $v0, 0x2C($s0)
    beq $fp, $zero, .L801B0818
     addu $s3, $zero, $zero
    addiu $s6, $s0, 0xA0
    addiu $s2, $a2, 0x8
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    sll $v0, $s4, 1
    addu $v0, $v0, $s4
    sll $v0, $v0, 3
    addu $s1, $v0, $v1
.L801B06E0:
    lhu $a2, -0x2($s2)
    lhu $a0, 0x0($s2)
    addu $a2, $s7, $a2
    addu $a0, $s7, $a0
    lh $v0, 0x0($a2)
    lh $v1, 0x0($a0)
    lhu $a3, 0x0($s5)
    subu $v0, $v0, $v1
    sw $v0, 0x80($s0)
    lh $v0, 0x2($a2)
    lh $v1, 0x2($a0)
    addiu $a1, $s0, 0x90
    subu $v0, $v0, $v1
    sw $v0, 0x84($s0)
    lh $v0, 0x4($a2)
    lh $v1, 0x4($a0)
    addu $a3, $s7, $a3
    subu $v0, $v0, $v1
    sw $v0, 0x88($s0)
    lh $v0, 0x0($a3)
    lh $v1, 0x0($a2)
    addiu $s4, $s4, 0x1
    subu $v0, $v0, $v1
    sw $v0, 0x90($s0)
    lh $v0, 0x2($a3)
    lh $v1, 0x2($a2)
    addiu $a0, $s0, 0x80
    subu $v0, $v0, $v1
    sw $v0, 0x94($s0)
    lh $v0, 0x4($a3)
    lh $v1, 0x4($a2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x98($s0)
    lui $v0, %hi(despell_pieces)
    addiu $v0, $v0, %lo(despell_pieces)
    addu $v0, $s1, $v0
    sh $zero, 0xC($v0)
    sh $zero, 0xA($v0)
    lui $at, %hi(D_801CF0F8)
    addiu $at, $at, %lo(D_801CF0F8)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    jal OuterProduct12
     addu $a2, $s6, $zero
    addu $a0, $s6, $zero
    jal func_80039EC4
     addu $a1, $s6, $zero
    lw $v1, 0xA0($s0)
    addiu $s2, $s2, 0x14
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v0, $v0, 5
    lui $at, %hi(D_801CF100)
    addiu $at, $at, %lo(D_801CF100)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lw $v1, 0xA4($s0)
    addiu $s5, $s5, 0x14
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v0, $v0, 5
    lui $at, %hi(D_801CF102)
    addiu $at, $at, %lo(D_801CF102)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lw $v1, 0xA8($s0)
    addiu $s3, $s3, 0x1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v0, $v0, 5
    lui $at, %hi(D_801CF104)
    addiu $at, $at, %lo(D_801CF104)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    slt $v0, $s3, $fp
    bne $v0, $zero, .L801B06E0
     addiu $s1, $s1, 0x18
.L801B0818:
    sw $s4, 0x24($s0)
    addu $v0, $s5, $zero
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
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

# @routine m_dethper 801B0854 BreakDeSpellModel
# WHAT IT DOES: Makes the pieces the large sign will break into.
# HOW: The lists of faces stand behind the model's points. The stack lies in the fast RAM while the two lists are read.
# Entry: the work, with the model and the set of pieces. Exit: nothing.
.section .text.BreakDeSpellModel, "ax", @progbits
.globl BreakDeSpellModel
BreakDeSpellModel:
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
    sw $zero, 0x24($s1)
    addu $a2, $s0, $a2
    addu $t0, $v1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal BreakDeSpellTriangles
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal BreakDeSpellQuads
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

# @routine m_dethper 801B08D0 DrawDeSpellTrianglePieces
# WHAT IT DOES: Moves and draws the pieces that were triangles.
# HOW: Each piece is moved by its way, which grows by the step while the battle is not paused. All are half clear; from the fourth frame on they get
#      darker until nothing is left.
# Entry: the work, the points, the list of triangles, frames since the sign broke. Exit: where the next list begins; packets are added.
.section .text.DrawDeSpellTrianglePieces, "ax", @progbits
.globl DrawDeSpellTrianglePieces
DrawDeSpellTrianglePieces:
    addiu $sp, $sp, -0x30
    addu $t0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    ori $v1, $zero, 0xE
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $t9, 0x24($t0)
    lw $v0, 0x8($t0)
    lhu $s3, 0x0($a2)
    lw $a1, 0x2C($t0)
    subu $s2, $v1, $v0
    slti $v0, $a3, 0x4
    bne $v0, $zero, .L801B0974
     lui $t8, 0x2680
    addiu $a0, $a3, -0x4
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $t8, $v0, 1
    lui $v1, 0x80
    ori $v1, $v1, 0x8080
    slt $v0, $v1, $t8
    beq $v0, $zero, .L801B0964
     addiu $t7, $a2, 0x4
    lui $t8, 0x80
    ori $t8, $t8, 0x8080
.L801B0964:
    subu $v1, $v1, $t8
    lui $v0, 0x2600
    j .L801B097C
     or $t8, $v1, $v0
.L801B0974:
    ori $t8, $t8, 0x8080
    addiu $t7, $a2, 0x4
.L801B097C:
    lw $t4, 0xC($t0)
    beq $s3, $zero, .L801B0C9C
     addu $t6, $zero, $zero
    addiu $s7, $t0, 0xB8
    addiu $s6, $t0, 0xC0
    addiu $s5, $t0, 0xC8
    lui $s0, 0xFF
    ori $s0, $s0, 0xFFFF
    lui $s4, 0xFF00
    addiu $t5, $a2, 0x12
    sll $v1, $a1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 6
    sll $v0, $t9, 1
    addu $v0, $v0, $t9
    sll $v0, $v0, 3
    addu $a3, $v0, $v1
    addiu $t1, $t4, 0x18
.L801B09C4:
    lhu $v0, 0x0($t7)
    nop
    addu $v0, $s1, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xBB($t0)
    swr $v1, 0xB8($t0)
    swl $a0, 0xBF($t0)
    swr $a0, 0xBC($t0)
    lhu $v0, -0xC($t5)
    nop
    addu $v0, $s1, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xC3($t0)
    swr $v1, 0xC0($t0)
    swl $a0, 0xC7($t0)
    swr $a0, 0xC4($t0)
    lhu $v0, -0xA($t5)
    nop
    addu $v0, $s1, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xCB($t0)
    swr $v1, 0xC8($t0)
    swl $a0, 0xCF($t0)
    swr $a0, 0xCC($t0)
    lui $at, %hi(D_801CF0F8)
    addiu $at, $at, %lo(D_801CF0F8)
    addu $at, $at, $a3
    lh $a2, 0x0($at)
    lui $at, %hi(D_801CF0FA)
    addiu $at, $at, %lo(D_801CF0FA)
    addu $at, $at, $a3
    lh $t2, 0x0($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $at, %hi(D_801CF0FC)
    addiu $at, $at, %lo(D_801CF0FC)
    addu $at, $at, $a3
    lh $t3, 0x0($at)
    bne $v0, $zero, .L801B0B14
     addu $v1, $a2, $zero
    lui $at, %hi(D_801CF100)
    addiu $at, $at, %lo(D_801CF100)
    addu $at, $at, $a3
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801CF102)
    addiu $at, $at, %lo(D_801CF102)
    addu $at, $at, $a3
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801CF104)
    addiu $at, $at, %lo(D_801CF104)
    addu $at, $at, $a3
    lhu $a1, 0x0($at)
    addu $v0, $v1, $v0
    lui $at, %hi(D_801CF0F8)
    addiu $at, $at, %lo(D_801CF0F8)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    lui $at, %hi(D_801CF0FA)
    addiu $at, $at, %lo(D_801CF0FA)
    addu $at, $at, $a3
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801CF0FC)
    addiu $at, $at, %lo(D_801CF0FC)
    addu $at, $at, $a3
    lhu $v1, 0x0($at)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_801CF0FA)
    addiu $at, $at, %lo(D_801CF0FA)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    lui $at, %hi(D_801CF0FC)
    addiu $at, $at, %lo(D_801CF0FC)
    addu $at, $at, $a3
    sh $v1, 0x0($at)
.L801B0B14:
    lhu $v0, 0xB8($t0)
    lhu $v1, 0xBC($t0)
    addu $v0, $v0, $a2
    sh $v0, 0xB8($t0)
    lhu $v0, 0xBA($t0)
    addu $v1, $v1, $t3
    sh $v1, 0xBC($t0)
    lhu $v1, 0xC2($t0)
    addu $v0, $v0, $t2
    sh $v0, 0xBA($t0)
    lhu $v0, 0xC0($t0)
    addu $v1, $v1, $t2
    sh $v1, 0xC2($t0)
    lhu $v1, 0xC8($t0)
    addu $v0, $v0, $a2
    sh $v0, 0xC0($t0)
    lhu $v0, 0xC4($t0)
    addu $v1, $v1, $a2
    sh $v1, 0xC8($t0)
    lhu $v1, 0xCC($t0)
    addu $v0, $v0, $t3
    sh $v0, 0xC4($t0)
    lhu $v0, 0xCA($t0)
    addu $v1, $v1, $t3
    sh $v1, 0xCC($t0)
    addu $v0, $v0, $t2
    sh $v0, 0xCA($t0)
    lwc2 $0, 0x0($s7)
    lwc2 $1, 0x4($s7)
    lwc2 $2, 0x0($s6)
    lwc2 $3, 0x4($s6)
    lwc2 $4, 0x0($s5)
    lwc2 $5, 0x4($s5)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    ori $v0, $zero, 0x7
    sb $v0, -0x15($t1)
    ori $v0, $zero, 0x24
    sb $v0, -0x11($t1)
    sw $t8, -0x14($t1)
    lhu $v0, -0x2($t5)
    lw $v1, 0x10($t0)
    nop
    or $v0, $v0, $v1
    sw $v0, -0x4($t1)
    lw $v0, -0x6($t5)
    nop
    sw $v0, -0xC($t1)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, 0x0($t5)
    nop
    sh $v0, 0x4($t1)
    addiu $v0, $t0, 0x14
    swc2 $24, 0x0($v0)
    addiu $v1, $t4, 0x8
    addiu $v0, $t4, 0x10
    swc2 $12, 0x0($v1)
    swc2 $13, 0x0($v0)
    swc2 $14, 0x0($t1)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $t0, 0x1C
    swc2 $7, 0x0($v0)
    addiu $t1, $t1, 0x20
    addiu $t6, $t6, 0x1
    addiu $a3, $a3, 0x18
    addiu $t9, $t9, 0x1
    addiu $t5, $t5, 0x10
    addiu $t7, $t7, 0x10
    and $a0, $t4, $s0
    lw $v0, 0x1C($t0)
    lw $v1, 0x4($t0)
    srav $v0, $v0, $s2
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t4)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s4
    and $v0, $v0, $s0
    or $v1, $v1, $v0
    sw $v1, 0x0($t4)
    lw $v1, 0x1C($t0)
    lw $v0, 0x4($t0)
    srav $v1, $v1, $s2
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    nop
    and $v0, $v0, $s4
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
    slt $v0, $t6, $s3
    bne $v0, $zero, .L801B09C4
     addiu $t4, $t4, 0x20
.L801B0C9C:
    addu $v0, $t7, $zero
    sw $t9, 0x24($t0)
    sw $t4, 0xC($t0)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_dethper 801B0CD4 DrawDeSpellQuadPieces
# WHAT IT DOES: Moves and draws the pieces that were faces with four corners.
# HOW: As the triangles. The fourth corner is worked out on its own.
# Entry: the work, the points, the list of faces, frames since the sign broke. Exit: where the list ends; packets are added.
.section .text.DrawDeSpellQuadPieces, "ax", @progbits
.globl DrawDeSpellQuadPieces
DrawDeSpellQuadPieces:
    addiu $sp, $sp, -0x38
    addu $t0, $a0, $zero
    addu $t8, $a1, $zero
    ori $v1, $zero, 0xE
    sw $fp, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x24($t0)
    lw $v0, 0x8($t0)
    lhu $s3, 0x0($a2)
    lw $a1, 0x2C($t0)
    subu $s2, $v1, $v0
    slti $v0, $a3, 0x4
    bne $v0, $zero, .L801B0D7C
     lui $t9, 0x2E80
    addiu $a0, $a3, -0x4
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $t9, $v0, 1
    lui $v1, 0x80
    ori $v1, $v1, 0x8080
    slt $v0, $v1, $t9
    beq $v0, $zero, .L801B0D6C
     addiu $t7, $a2, 0x4
    lui $t9, 0x80
    ori $t9, $t9, 0x8080
.L801B0D6C:
    subu $v1, $v1, $t9
    lui $v0, 0x2E00
    j .L801B0D84
     or $t9, $v1, $v0
.L801B0D7C:
    ori $t9, $t9, 0x8080
    addiu $t7, $a2, 0x4
.L801B0D84:
    lw $t5, 0xC($t0)
    beq $s3, $zero, .L801B1120
     addu $t6, $zero, $zero
    addiu $fp, $t0, 0xB8
    addiu $s7, $t0, 0xC0
    addiu $s6, $t0, 0xC8
    addiu $s5, $t0, 0xD0
    lui $s1, 0xFF
    ori $s1, $s1, 0xFFFF
    lui $s4, 0xFF00
    addiu $t4, $a2, 0x14
    sll $v1, $a1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 6
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    addu $a3, $v0, $v1
    addiu $t1, $t5, 0x20
.L801B0DD0:
    lhu $v0, 0x0($t7)
    nop
    addu $v0, $t8, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xBB($t0)
    swr $v1, 0xB8($t0)
    swl $a0, 0xBF($t0)
    swr $a0, 0xBC($t0)
    lhu $v0, -0xE($t4)
    nop
    addu $v0, $t8, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xC3($t0)
    swr $v1, 0xC0($t0)
    swl $a0, 0xC7($t0)
    swr $a0, 0xC4($t0)
    lhu $v0, -0xC($t4)
    nop
    addu $v0, $t8, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xCB($t0)
    swr $v1, 0xC8($t0)
    swl $a0, 0xCF($t0)
    swr $a0, 0xCC($t0)
    lhu $v0, -0xA($t4)
    nop
    addu $v0, $t8, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xD3($t0)
    swr $v1, 0xD0($t0)
    swl $a0, 0xD7($t0)
    swr $a0, 0xD4($t0)
    lui $at, %hi(D_801CF0F8)
    addiu $at, $at, %lo(D_801CF0F8)
    addu $at, $at, $a3
    lh $a2, 0x0($at)
    lui $at, %hi(D_801CF0FA)
    addiu $at, $at, %lo(D_801CF0FA)
    addu $at, $at, $a3
    lh $t2, 0x0($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $at, %hi(D_801CF0FC)
    addiu $at, $at, %lo(D_801CF0FC)
    addu $at, $at, $a3
    lh $t3, 0x0($at)
    bne $v0, $zero, .L801B0F4C
     addu $v1, $a2, $zero
    lui $at, %hi(D_801CF100)
    addiu $at, $at, %lo(D_801CF100)
    addu $at, $at, $a3
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801CF102)
    addiu $at, $at, %lo(D_801CF102)
    addu $at, $at, $a3
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801CF104)
    addiu $at, $at, %lo(D_801CF104)
    addu $at, $at, $a3
    lhu $a1, 0x0($at)
    addu $v0, $v1, $v0
    lui $at, %hi(D_801CF0F8)
    addiu $at, $at, %lo(D_801CF0F8)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    lui $at, %hi(D_801CF0FA)
    addiu $at, $at, %lo(D_801CF0FA)
    addu $at, $at, $a3
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801CF0FC)
    addiu $at, $at, %lo(D_801CF0FC)
    addu $at, $at, $a3
    lhu $v1, 0x0($at)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_801CF0FA)
    addiu $at, $at, %lo(D_801CF0FA)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    lui $at, %hi(D_801CF0FC)
    addiu $at, $at, %lo(D_801CF0FC)
    addu $at, $at, $a3
    sh $v1, 0x0($at)
.L801B0F4C:
    lhu $v0, 0xB8($t0)
    lhu $v1, 0xBA($t0)
    addu $v0, $v0, $a2
    sh $v0, 0xB8($t0)
    lhu $v0, 0xBC($t0)
    addu $v1, $v1, $t2
    sh $v1, 0xBA($t0)
    lhu $v1, 0xC0($t0)
    addu $v0, $v0, $t3
    sh $v0, 0xBC($t0)
    lhu $v0, 0xC2($t0)
    addu $v1, $v1, $a2
    sh $v1, 0xC0($t0)
    lhu $v1, 0xC4($t0)
    addu $v0, $v0, $t2
    sh $v0, 0xC2($t0)
    lhu $v0, 0xC8($t0)
    addu $v1, $v1, $t3
    sh $v1, 0xC4($t0)
    lhu $v1, 0xCA($t0)
    addu $v0, $v0, $a2
    sh $v0, 0xC8($t0)
    lhu $v0, 0xCC($t0)
    addu $v1, $v1, $t2
    sh $v1, 0xCA($t0)
    lhu $v1, 0xD0($t0)
    addu $v0, $v0, $t3
    sh $v0, 0xCC($t0)
    lhu $v0, 0xD2($t0)
    addu $v1, $v1, $a2
    sh $v1, 0xD0($t0)
    lhu $v1, 0xD4($t0)
    addu $v0, $v0, $t2
    addu $v1, $v1, $t3
    sh $v0, 0xD2($t0)
    sh $v1, 0xD4($t0)
    lwc2 $0, 0x0($fp)
    lwc2 $1, 0x4($fp)
    lwc2 $2, 0x0($s7)
    lwc2 $3, 0x4($s7)
    lwc2 $4, 0x0($s6)
    lwc2 $5, 0x4($s6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    ori $v0, $zero, 0x9
    sb $v0, -0x1D($t1)
    ori $v0, $zero, 0x2C
    sb $v0, -0x19($t1)
    sw $t9, -0x1C($t1)
    lhu $v0, -0x4($t4)
    lw $v1, 0x10($t0)
    nop
    or $v0, $v0, $v1
    sw $v0, -0xC($t1)
    lw $v0, -0x8($t4)
    nop
    sw $v0, -0x14($t1)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, -0x2($t4)
    nop
    sh $v0, -0x4($t1)
    lhu $v0, 0x0($t4)
    nop
    sh $v0, 0x4($t1)
    addiu $v0, $t0, 0x14
    swc2 $24, 0x0($v0)
    addiu $a0, $t5, 0x8
    addiu $v1, $t5, 0x10
    addiu $v0, $t5, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    lwc2 $0, 0x0($s5)
    lwc2 $1, 0x4($s5)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    swc2 $14, 0x0($t1)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $t0, 0x1C
    swc2 $7, 0x0($v0)
    addiu $t1, $t1, 0x28
    addiu $t6, $t6, 0x1
    addiu $a3, $a3, 0x18
    addiu $s0, $s0, 0x1
    addiu $t4, $t4, 0x14
    addiu $t7, $t7, 0x14
    and $a0, $t5, $s1
    lw $v0, 0x1C($t0)
    lw $v1, 0x4($t0)
    srav $v0, $v0, $s2
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t5)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s4
    and $v0, $v0, $s1
    or $v1, $v1, $v0
    sw $v1, 0x0($t5)
    lw $v1, 0x1C($t0)
    lw $v0, 0x4($t0)
    srav $v1, $v1, $s2
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    nop
    and $v0, $v0, $s4
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
    slt $v0, $t6, $s3
    bne $v0, $zero, .L801B0DD0
     addiu $t5, $t5, 0x28
.L801B1120:
    addu $v0, $t7, $zero
    sw $s0, 0x24($t0)
    sw $t5, 0xC($t0)
    lw $fp, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_dethper 801B115C DrawDeSpellPieces
# WHAT IT DOES: Moves and draws all pieces of the large sign.
# HOW: The texture page is the upper half of the word in front of the triangles. The stack lies in the fast RAM while the pieces are drawn.
# Entry: the work, frames since the sign broke. Exit: where the next packet goes.
.section .text.DrawDeSpellPieces, "ax", @progbits
.globl DrawDeSpellPieces
DrawDeSpellPieces:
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
    sw $zero, 0x24($s1)
    and $v0, $v0, $v1
    sw $v0, 0x10($s1)
    addu $t0, $t1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    addu $a1, $s0, $zero
    jal DrawDeSpellTrianglePieces
     addu $a3, $s2, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawDeSpellQuadPieces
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
