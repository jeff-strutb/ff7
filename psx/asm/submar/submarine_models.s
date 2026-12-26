# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800ABA8C SubModelMatrix
# WHAT IT DOES: Works out the matrix of a model from its angles, seen from the camera.
# HOW: The turn about z goes through the turn about x, through the turn about y and through the camera's matrix. The
#      drawing of the parts does the same in place, so nothing is known to call this.
# Entry: the angles, 4096 to a full turn; where the matrix goes. Exit: the matrix, without its shift.
.section .text.SubModelMatrix, "ax", @progbits
.globl SubModelMatrix
SubModelMatrix:
    addiu $sp, $sp, -0x8
    lh $v0, 0x0($a0)
    lui $a3, %hi(sin_cos_rows)
    addiu $a3, $a3, %lo(sin_cos_rows)
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    lui $at, %hi(sin_cos_rows)
    addiu $at, $at, %lo(sin_cos_rows)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $t0, $zero, 0x1000
    srl $a2, $v0, 16
    andi $v1, $v0, 0xFFFF
    .word 0x48C80000         # ctc2 $t0, $0
    .word 0x48C00800         # ctc2 $zero, $1
    subu $v0, $zero, $v1
    sll $v0, $v0, 16
    or $v0, $v0, $a2
    .word 0x48C21000         # ctc2 $v0, $2
    sll $v0, $v1, 16
    .word 0x48C21800         # ctc2 $v0, $3
    .word 0x48C62000         # ctc2 $a2, $4
    lh $v0, 0x4($a0)
    nop
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lw $v0, 0x0($v0)
    nop
    andi $v1, $v0, 0xFFFF
    srl $a2, $v0, 16
    sll $v0, $v1, 16
    or $v0, $a2, $v0
    mtc2 $v0, $0
    mtc2 $zero, $1
    subu $v1, $zero, $v1
    sll $a2, $a2, 16
    andi $v1, $v1, 0xFFFF
    or $v0, $a2, $v1
    mtc2 $v0, $2
    mtc2 $zero, $3
    mtc2 $zero, $4
    mtc2 $t0, $5
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A48E012         # cop2 0x048E012
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $0
    mtc2 $t6, $1
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A496012         # cop2 0x0496012
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $2
    mtc2 $t6, $3
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $4
    mtc2 $t6, $5
    lh $v0, 0x2($a0)
    nop
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lw $v0, 0x0($v0)
    nop
    andi $v1, $v0, 0xFFFF
    srl $v0, $v0, 16
    .word 0x48C20000         # ctc2 $v0, $0
    .word 0x48C30800         # ctc2 $v1, $1
    .word 0x48C81000         # ctc2 $t0, $2
    subu $v1, $zero, $v1
    andi $v1, $v1, 0xFFFF
    .word 0x48C31800         # ctc2 $v1, $3
    .word 0x48C22000         # ctc2 $v0, $4
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A48E012         # cop2 0x048E012
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $0
    mtc2 $t6, $1
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A496012         # cop2 0x0496012
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $2
    mtc2 $t6, $3
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $4
    mtc2 $t6, $5
    lui $t0, %hi(sub_camera_matrix)
    addiu $t0, $t0, %lo(sub_camera_matrix)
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
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A48E012         # cop2 0x048E012
    sh $t4, 0x0($a1)
    sh $t5, 0x6($a1)
    sh $t6, 0xC($a1)
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A496012         # cop2 0x0496012
    sh $t4, 0x2($a1)
    sh $t5, 0x8($a1)
    sh $t6, 0xE($a1)
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x4($a1)
    sh $t5, 0xA($a1)
    sh $t6, 0x10($a1)
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine submar 800ABD4C SubModelDraw
# WHAT IT DOES: Draws a part of a submarine at the place and angles in sub_model_place and sub_model_turn.
# HOW: The part's matrix is worked out in fast RAM. Its faces are shaded triangles with fixed colours. The points of
#      the next face are loaded while the one in hand is tested; those out of range, turned away or too deep are
#      left out. The last face of the list is only loaded, not drawn.
# Entry: where the packets go; the part. Exit: the packet after the last one.
.section .text.SubModelDraw, "ax", @progbits
.globl SubModelDraw
SubModelDraw:
    addiu $sp, $sp, -0x8
    addu $t7, $a0, $zero
    lui $t8, %hi(D_1F800030)
    lui $v0, %hi(sub_model_turn)
    lh $v0, %lo(sub_model_turn)($v0)
    lui $a2, %hi(sin_cos_rows)
    addiu $a2, $a2, %lo(sin_cos_rows)
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    lui $at, %hi(sin_cos_rows)
    addiu $at, $at, %lo(sin_cos_rows)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $t9, $zero, 0x1000
    srl $a0, $v0, 16
    andi $v1, $v0, 0xFFFF
    .word 0x48D90000         # ctc2 $t9, $0
    .word 0x48C00800         # ctc2 $zero, $1
    subu $v0, $zero, $v1
    sll $v0, $v0, 16
    or $v0, $v0, $a0
    .word 0x48C21000         # ctc2 $v0, $2
    sll $v0, $v1, 16
    .word 0x48C21800         # ctc2 $v0, $3
    .word 0x48C42000         # ctc2 $a0, $4
    lui $v0, %hi(D_800AEA9C)
    lh $v0, %lo(D_800AEA9C)($v0)
    nop
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lw $v0, 0x0($v0)
    nop
    andi $v1, $v0, 0xFFFF
    srl $a0, $v0, 16
    sll $v0, $v1, 16
    or $v0, $a0, $v0
    mtc2 $v0, $0
    mtc2 $zero, $1
    subu $v1, $zero, $v1
    sll $a0, $a0, 16
    andi $v1, $v1, 0xFFFF
    or $v0, $a0, $v1
    mtc2 $v0, $2
    mtc2 $zero, $3
    mtc2 $zero, $4
    mtc2 $t9, $5
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A48E012         # cop2 0x048E012
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $0
    mtc2 $t6, $1
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A496012         # cop2 0x0496012
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $2
    mtc2 $t6, $3
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $4
    mtc2 $t6, $5
    lui $v0, %hi(D_800AEA9A)
    lh $v0, %lo(D_800AEA9A)($v0)
    nop
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lw $v1, 0x0($v0)
    nop
    andi $v0, $v1, 0xFFFF
    srl $v1, $v1, 16
    .word 0x48C30000         # ctc2 $v1, $0
    .word 0x48C20800         # ctc2 $v0, $1
    .word 0x48D91000         # ctc2 $t9, $2
    subu $v0, $zero, $v0
    andi $v0, $v0, 0xFFFF
    .word 0x48C21800         # ctc2 $v0, $3
    .word 0x48C32000         # ctc2 $v1, $4
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A48E012         # cop2 0x048E012
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $0
    mtc2 $t6, $1
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A496012         # cop2 0x0496012
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $2
    mtc2 $t6, $3
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $4
    mtc2 $t6, $5
    lui $t9, %hi(sub_camera_matrix)
    addiu $t9, $t9, %lo(sub_camera_matrix)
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
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A48E012         # cop2 0x048E012
    sh $t4, %lo(D_1F800000)($t8)
    lui $at, %hi(D_1F800006)
    sh $t5, %lo(D_1F800006)($at)
    lui $at, %hi(D_1F80000C)
    sh $t6, %lo(D_1F80000C)($at)
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A496012         # cop2 0x0496012
    lui $at, %hi(D_1F800002)
    sh $t4, %lo(D_1F800002)($at)
    lui $at, %hi(D_1F800008)
    sh $t5, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000E)
    sh $t6, %lo(D_1F80000E)($at)
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    lui $at, %hi(D_1F800004)
    sh $t4, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000A)
    sh $t5, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F800010)
    sh $t6, %lo(D_1F800010)($at)
    lw $t4, 0x14($t9)
    lw $t5, 0x18($t9)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($t9)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lui $t9, %hi(sub_model_place)
    addiu $t9, $t9, %lo(sub_model_place)
    lwc2 $0, 0x0($t9)
    lwc2 $1, 0x4($t9)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    lw $t4, %lo(D_1F800000)($t8)
    lw $t5, %lo(D_1F800004)($t8)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, %lo(D_1F800008)($t8)
    lw $t5, %lo(D_1F80000C)($t8)
    lw $t6, %lo(D_1F800010)($t8)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    mfc2 $t4, $25
    mfc2 $t5, $26
    mfc2 $t6, $27
    .word 0x48CC2800         # ctc2 $t4, $5
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lui $v1, %hi(sub_draw_buffer)
    lh $v1, %lo(sub_draw_buffer)($v1)
    lui $a0, %hi(sub_order_tables)
    addiu $a0, $a0, %lo(sub_order_tables)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 11
    addu $v0, $v0, $a0
    lui $at, %hi(D_1F800020)
    sw $v0, %lo(D_1F800020)($at)
    lw $a2, 0x0($a1)
    nop
    lui $at, %hi(D_1F800024)
    sw $a2, %lo(D_1F800024)($at)
    lw $a0, 0x4($a1)
    nop
    lui $at, %hi(D_1F800028)
    sw $a0, %lo(D_1F800028)($at)
    lw $v0, 0x8($a1)
    nop
    lui $at, %hi(D_1F80002C)
    sw $v0, %lo(D_1F80002C)($at)
    lw $v1, 0xC($a1)
    lui $v0, 0x3000
    lui $at, %hi(D_1F800034)
    sw $v0, %lo(D_1F800034)($at)
    lui $at, %hi(D_1F800030)
    sw $v1, %lo(D_1F800030)($at)
    lw $v1, 0x0($a0)
    nop
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 3
    addu $v0, $v0, $a2
    lh $a1, 0x2($v0)
    lh $a3, 0x4($v0)
    lhu $a0, 0x0($v0)
    sll $v0, $a1, 16
    or $a0, $a0, $v0
    mtc2 $a0, $0
    mtc2 $a3, $1
    srl $v0, $v1, 5
    andi $v0, $v0, 0x7F8
    addu $v0, $v0, $a2
    lh $a1, 0x2($v0)
    lh $a3, 0x4($v0)
    lhu $a0, 0x0($v0)
    sll $v0, $a1, 16
    or $a0, $a0, $v0
    mtc2 $a0, $2
    mtc2 $a3, $3
    srl $v1, $v1, 13
    andi $v1, $v1, 0x7F8
    addu $v1, $v1, $a2
    lh $a1, 0x2($v1)
    lh $a3, 0x4($v1)
    lhu $v1, 0x0($v1)
    sll $v0, $a1, 16
    or $a0, $v1, $v0
    mtc2 $a0, $4
    mtc2 $a3, $5
    nop
    ori $t3, $zero, 0x1
    addu $t4, $zero, $zero
    addiu $t2, $t7, 0x14
.L800AC1A8:
    .word 0x4A280030         # cop2 0x0280030
    lw $v1, %lo(D_1F800028)($t8)
    sll $v0, $t3, 2
    addu $v0, $v0, $v1
    lw $a0, 0x0($v0)
    lw $v0, %lo(D_1F800024)($t8)
    andi $a2, $a0, 0xFF
    sll $a2, $a2, 3
    addu $a2, $a2, $v0
    srl $a1, $a0, 5
    andi $a1, $a1, 0x7F8
    addu $a1, $a1, $v0
    srl $a0, $a0, 13
    andi $a0, $a0, 0x7F8
    addu $a0, $a0, $v0
    lhu $t1, 0x0($a2)
    lhu $t0, 0x0($a1)
    lh $v0, 0x2($a2)
    lhu $a3, 0x0($a0)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    or $t1, $t1, $v0
    sll $v1, $v1, 16
    or $t0, $t0, $v1
    lh $v0, 0x2($a0)
    lh $v1, 0x4($a1)
    lh $a0, 0x4($a0)
    sll $v0, $v0, 16
    or $a3, $a3, $v0
    lh $v0, 0x4($a2)
    .word 0x4845F800         # cfc2 $a1, $31
    .word 0x4B400006         # cop2 0x1400006
    mtc2 $t1, $0
    mtc2 $v0, $1
    mtc2 $t0, $2
    mtc2 $v1, $3
    mtc2 $a3, $4
    mtc2 $a0, $5
    bltz $a1, .L800AC2D8
     nop
    mfc2 $v0, $24
    nop
    blez $v0, .L800AC2D8
     nop
    .word 0x4B58002D         # cop2 0x158002D
    lw $v0, %lo(D_1F80002C)($t8)
    lw $a0, %lo(D_1F800034)($t8)
    addu $v0, $v0, $t4
    lw $v1, 0x0($v0)
    lw $a1, 0x4($v0)
    or $a0, $a0, $v1
    sw $a0, -0x10($t2)
    lw $a0, 0x8($v0)
    sw $a1, -0x8($t2)
    sw $a0, 0x0($t2)
    mfc2 $v1, $7
    swc2 $12, 0x8($t7)
    slti $v0, $v1, 0x600
    beq $v0, $zero, .L800AC2D8
     nop
    swc2 $13, 0x10($t7)
    swc2 $14, 0x18($t7)
    sll $v0, $v1, 2
    lw $a0, %lo(D_1F800020)($t8)
    addiu $t2, $t2, 0x1C
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    lui $v1, 0x600
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $v1
    sw $v0, 0x0($t7)
    sll $v0, $t7, 8
    addiu $t7, $t7, 0x1C
    srl $v0, $v0, 8
    sw $v0, 0x0($a0)
.L800AC2D8:
    lw $v0, %lo(D_1F800030)($t8)
    addiu $t3, $t3, 0x1
    slt $v0, $t3, $v0
    bne $v0, $zero, .L800AC1A8
     addiu $t4, $t4, 0xC
    addu $v0, $t7, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop
