# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800AA3F8 DrawSaucerRiderBody
# WHAT IT DOES: Puts the rider's body in its present pose on the list of what is drawn.
# HOW: Joints and parts come from the tables of the rider saucer_rider_number. Each joint gets the matrix of its three turns, between its turn at
#      rest and the way to its model. Joints are turned by the joint they belong to, and then get their places: the distance along the joint, added
#      to the place of the joint before. The body hangs 881 below its middle, in sixteenths of a pixel. Some signs of a turn change on the way into
#      the view, because the models are kept with two axes the other way.
# Entry: the rider's matrix, the camera's matrix. Exit: saucer_slope_things is longer by the number of his parts.
.section .text.DrawSaucerRiderBody, "ax", @progbits
.globl DrawSaucerRiderBody
DrawSaucerRiderBody:
    addiu $sp, $sp, -0x50
    addu $t8, $a0, $zero
    sw $s5, 0x44($sp)
    addu $s5, $a1, $zero
    lui $t2, %hi(D_1F800014)
    lui $t1, %hi(saucer_pose)
    addiu $t1, $t1, %lo(saucer_pose)
    lui $v1, %hi(saucer_rider_number)
    lh $v1, %lo(saucer_rider_number)($v1)
    sw $s6, 0x48($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v1, 1
    lui $at, %hi(saucer_rider_joint_counts)
    addu $at, $at, $v0
    lhu $v0, %lo(saucer_rider_joint_counts)($at)
    sll $v1, $v1, 2
    lui $at, %hi(D_1F8003A0)
    sh $v0, %lo(D_1F8003A0)($at)
    sll $v0, $v0, 16
    lui $at, %hi(saucer_rider_joints)
    addu $at, $at, $v1
    lw $a0, %lo(saucer_rider_joints)($at)
    sra $t3, $v0, 16
    lui $at, %hi(D_1F800394)
    sw $a0, %lo(D_1F800394)($at)
    lui $at, %hi(saucer_rider_parts)
    addu $at, $at, $v1
    lw $v0, %lo(saucer_rider_parts)($at)
    addiu $t3, $t3, -0x1
    lui $at, %hi(D_1F800398)
    sw $v0, %lo(D_1F800398)($at)
    addiu $v0, $zero, -0x1
    beq $t3, $v0, .L800AA9B8
     lui $t0, %hi(D_1F800330)
    lui $s3, %hi(sin_cos_rows)
    addiu $s3, $s3, %lo(sin_cos_rows)
    ori $s4, $zero, 0x1000
    lui $s2, 0x1F80
    ori $s2, $s2, 0x36A
    lui $s0, 0x1F80
    ori $s0, $s0, 0x356
    lui $s1, 0x1F80
    ori $s1, $s1, 0x36C
    lui $t9, 0x1F80
    ori $t9, $t9, 0x358
    addiu $a3, $a0, 0x8
.L800AA4C0:
    lhu $v0, 0x4($t1)
    nop
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $a1, $v0, $s3
    lhu $v1, 0x0($a1)
    lhu $a0, 0x2($a1)
    sh $zero, %lo(D_1F800358)($t0)
    sh $zero, %lo(D_1F80035E)($t0)
    sh $zero, %lo(D_1F800360)($t0)
    sh $zero, %lo(D_1F800362)($t0)
    sh $s4, %lo(D_1F800364)($t0)
    subu $v0, $zero, $v1
    sh $a0, %lo(D_1F800354)($t0)
    sh $v0, %lo(D_1F800356)($t0)
    sh $v1, %lo(D_1F80035A)($t0)
    sh $a0, %lo(D_1F80035C)($t0)
    lhu $v0, 0x0($t1)
    addiu $a1, $t0, %lo(D_1F800354)
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $a2, $v0, $s3
    lhu $v1, 0x0($a2)
    lhu $a0, 0x2($a2)
    addiu $a2, $t0, %lo(D_1F800368)
    sh $s4, %lo(D_1F800368)($t0)
    sh $zero, %lo(D_1F80036A)($t0)
    sh $zero, %lo(D_1F80036C)($t0)
    sh $zero, %lo(D_1F80036E)($t0)
    sh $zero, %lo(D_1F800374)($t0)
    subu $v0, $zero, $v1
    sh $a0, %lo(D_1F800370)($t0)
    sh $v0, %lo(D_1F800372)($t0)
    sh $v1, %lo(D_1F800376)($t0)
    sh $a0, %lo(D_1F800378)($t0)
    addu $t4, $a1, $zero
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
    addu $t4, $a2, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $a1, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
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
    addu $t4, $s0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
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
    addu $t4, $t9, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lhu $v0, 0x2($t1)
    nop
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $s3
    lhu $v1, 0x0($v0)
    lhu $v0, 0x2($v0)
    sh $zero, %lo(D_1F80036A)($t0)
    sh $zero, %lo(D_1F80036E)($t0)
    sh $s4, %lo(D_1F800370)($t0)
    sh $zero, %lo(D_1F800372)($t0)
    sh $zero, %lo(D_1F800376)($t0)
    sh $v1, %lo(D_1F80036C)($t0)
    subu $v1, $zero, $v1
    sh $v0, %lo(D_1F800368)($t0)
    sh $v1, %lo(D_1F800374)($t0)
    sh $v0, %lo(D_1F800378)($t0)
    addu $t4, $a1, $zero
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
    addu $t4, $a2, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $a1, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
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
    addu $t4, $s0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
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
    addu $t4, $t9, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lw $s6, -0x4($a3)
    nop
    addu $t4, $s6, $zero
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
    addu $t4, $a1, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $a1, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $s0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $s0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $t9, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $t9, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $a1, $zero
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
    lw $s6, 0x0($a3)
    nop
    addu $t4, $s6, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $t2, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lw $v0, 0x0($a3)
    nop
    addiu $v0, $v0, 0x2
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
    addiu $v0, $t2, %lo(D_1F800002)
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lw $v0, 0x0($a3)
    nop
    addiu $v0, $v0, 0x4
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
    addiu $v0, $t2, %lo(D_1F800004)
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $t2, $t2, %lo(D_1F800014)
    addiu $t1, $t1, 0x6
    addiu $t3, $t3, -0x1
    addiu $v0, $zero, -0x1
    bne $t3, $v0, .L800AA4C0
     addiu $a3, $a3, 0x14
.L800AA9B8:
    addu $a2, $t0, $zero
    addiu $s0, $t0, %lo(D_1F8001A4)
    lw $a1, %lo(D_1F800394)($t0)
    addiu $v1, $t0, %lo(D_1F8002F4)
    sh $zero, %lo(D_1F80038E)($t0)
    sh $zero, %lo(D_1F80038C)($t0)
    sw $zero, %lo(D_1F800310)($t0)
    sw $zero, %lo(D_1F80030C)($t0)
    sw $zero, %lo(D_1F800308)($t0)
    addu $t4, $v1, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    lhu $v0, %lo(D_1F8003A0)($t0)
    nop
    sll $v0, $v0, 16
    sra $a3, $v0, 16
    addiu $a3, $a3, -0x1
    addiu $v0, $zero, -0x1
    beq $a3, $v0, .L800AAD28
     addiu $t1, $t0, %lo(D_1F800002)
    addu $t9, $v1, $zero
    addiu $t3, $t0, %lo(D_1F8001A8)
    addiu $t2, $t0, %lo(D_1F800004)
    addiu $a0, $a1, 0x10
.L800AAA28:
    lh $v1, -0x2($a0)
    nop
    bltz $v1, .L800AAB3C
     sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $t0, $v0
    addu $t4, $v0, $zero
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
    addu $t4, $a2, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $a2, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $t1, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $t1, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $t2, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $t2, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
.L800AAB3C:
    lh $v0, 0x2($a0)
    nop
    bne $v0, $zero, .L800AAD04
     addiu $t2, $t2, 0x14
    addu $t4, $a2, $zero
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
    lw $s6, 0x0($a1)
    nop
    addu $t4, $s6, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $t9, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lw $v0, 0x0($a1)
    nop
    addiu $v0, $v0, 0x2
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
    addiu $v0, $t0, %lo(D_1F8002F6)
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lw $v0, 0x0($a1)
    nop
    addiu $v0, $v0, 0x4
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
    addiu $v0, $t0, %lo(D_1F8002F8)
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $t9, $zero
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
    lhu $v0, 0x0($a0)
    nop
    sh $v0, %lo(D_1F800390)($t0)
    addiu $v0, $t0, %lo(D_1F80038C)
    addu $t4, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $t0, %lo(D_1F80037C)
    addu $t4, $v0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lw $v0, %lo(D_1F80037C)($t0)
    nop
    sra $v0, $v0, 3
    sh $v0, 0x0($s0)
    lw $v0, %lo(D_1F800380)($t0)
    nop
    sra $v0, $v0, 3
    sh $v0, -0x2($t3)
    lw $v0, %lo(D_1F800384)($t0)
    nop
    sra $v0, $v0, 3
    sh $v0, 0x0($t3)
.L800AAD04:
    addiu $a0, $a0, 0x14
    addiu $a1, $a1, 0x14
    addiu $t1, $t1, 0x14
    addiu $a2, $a2, 0x14
    addiu $t3, $t3, 0x8
    addiu $a3, $a3, -0x1
    addiu $v0, $zero, -0x1
    bne $a3, $v0, .L800AAA28
     addiu $s0, $s0, 0x8
.L800AAD28:
    lhu $v0, %lo(D_1F8003A0)($t0)
    lw $t1, %lo(D_1F800394)($t0)
    sll $v0, $v0, 16
    sra $a2, $v0, 16
    addiu $a2, $a2, -0x1
    addiu $v0, $zero, -0x1
    beq $a2, $v0, .L800AADB8
     addiu $a3, $t0, %lo(D_1F8001A4)
    addiu $t2, $zero, -0x1
    addiu $a1, $t0, %lo(D_1F8001A8)
.L800AAD50:
    lh $a0, 0xC($t1)
    nop
    bltz $a0, .L800AADA8
     addiu $t1, $t1, 0x14
    sll $a0, $a0, 3
    addiu $a0, $a0, 0x1A4
    addu $a0, $t0, $a0
    lhu $v0, 0x0($a3)
    lhu $v1, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a3)
    lhu $v0, -0x2($a1)
    lhu $v1, 0x2($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, -0x2($a1)
    lhu $v0, 0x0($a1)
    lhu $v1, 0x4($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a1)
.L800AADA8:
    addiu $a1, $a1, 0x8
    addiu $a2, $a2, -0x1
    bne $a2, $t2, .L800AAD50
     addiu $a3, $a3, 0x8
.L800AADB8:
    addu $t4, $t8, $zero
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
    lui $s6, %hi(saucer_pose_offset)
    addiu $s6, $s6, %lo(saucer_pose_offset)
    addu $t4, $s6, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    addiu $a2, $t0, %lo(D_1F80037C)
    addu $t4, $a2, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lw $v0, %lo(D_1F800380)($t0)
    nop
    addiu $v0, $v0, -0x371
    sw $v0, %lo(D_1F800380)($t0)
    lhu $v0, 0x0($t8)
    nop
    sh $v0, %lo(D_1F800354)($t0)
    lhu $v0, 0x6($t8)
    nop
    sh $v0, %lo(D_1F80035A)($t0)
    lhu $v0, 0xC($t8)
    nop
    sh $v0, %lo(D_1F800360)($t0)
    lhu $v0, 0x2($t8)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F800356)($t0)
    lhu $v0, 0x8($t8)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F80035C)($t0)
    lhu $v0, 0xE($t8)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F800362)($t0)
    lhu $v0, 0x4($t8)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F800358)($t0)
    lhu $v0, 0xA($t8)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F80035E)($t0)
    lhu $v0, 0x10($t8)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F800364)($t0)
    addiu $v0, $t0, %lo(D_1F800354)
    addu $t4, $v0, $zero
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
    lw $v0, %lo(D_1F80037C)($t0)
    lw $v1, 0x14($t8)
    sra $v0, $v0, 4
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F800308)($t0)
    lw $v0, %lo(D_1F800380)($t0)
    lw $v1, 0x18($t8)
    sra $v0, $v0, 4
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F80030C)($t0)
    lw $v0, %lo(D_1F800384)($t0)
    lw $v1, 0x1C($t8)
    sra $v0, $v0, 4
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F800310)($t0)
    addiu $v0, $t0, %lo(D_1F8002F4)
    addu $t4, $v0, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    lw $a0, %lo(D_1F800398)($t0)
    nop
    lh $v0, 0x0($a0)
    nop
    bltz $v0, .L800AAFF4
     addiu $a1, $t0, %lo(D_1F80024C)
    addiu $v1, $t0, %lo(D_1F800250)
.L800AAF54:
    lh $v0, 0x6($a0)
    nop
    bltz $v0, .L800AAFB8
     sll $v0, $v0, 3
    addiu $v0, $v0, 0x1A4
    addu $v0, $t0, $v0
    addu $t4, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $a2, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lhu $v0, %lo(D_1F80037C)($t0)
    nop
    sh $v0, 0x0($a1)
    lhu $v0, %lo(D_1F800380)($t0)
    nop
    sh $v0, -0x2($v1)
    lhu $v0, %lo(D_1F800384)($t0)
    j .L800AAFDC
     sh $v0, 0x0($v1)
.L800AAFB8:
    lhu $v0, %lo(D_1F800308)($t0)
    nop
    sh $v0, 0x0($a1)
    lhu $v0, %lo(D_1F80030C)($t0)
    nop
    sh $v0, -0x2($v1)
    lhu $v0, %lo(D_1F800310)($t0)
    nop
    sh $v0, 0x0($v1)
.L800AAFDC:
    addiu $a0, $a0, 0x8
    addiu $v1, $v1, 0x8
    lh $v0, 0x0($a0)
    nop
    bgez $v0, .L800AAF54
     addiu $a1, $a1, 0x8
.L800AAFF4:
    addiu $t9, $t0, %lo(D_1F80024C)
    lw $v0, 0x0($s5)
    lw $v1, 0x4($s5)
    lw $a0, 0x8($s5)
    lw $a1, 0xC($s5)
    sw $v0, %lo(D_1F8002F4)($t0)
    sw $v1, %lo(D_1F8002F8)($t0)
    sw $a0, %lo(D_1F8002FC)($t0)
    sw $a1, %lo(D_1F800300)($t0)
    lw $v0, 0x10($s5)
    lw $v1, 0x14($s5)
    lw $a0, 0x18($s5)
    lw $a1, 0x1C($s5)
    sw $v0, %lo(D_1F800304)($t0)
    sw $v1, %lo(D_1F800308)($t0)
    sw $a0, %lo(D_1F80030C)($t0)
    sw $a1, %lo(D_1F800310)($t0)
    addiu $v1, $t0, %lo(D_1F8002F4)
    addu $t4, $v1, $zero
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
    addu $t4, $t8, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addiu $v0, $t0, %lo(D_1F800334)
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $t8, 0x2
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
    addiu $v0, $t0, %lo(D_1F800336)
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $t8, 0x4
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
    addiu $v0, $t0, %lo(D_1F800338)
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lw $a3, %lo(D_1F800398)($t0)
    nop
    lh $v0, 0x0($a3)
    nop
    bltz $v0, .L800AB424
     addu $t8, $v1, $zero
    addiu $s0, $t0, %lo(D_1F800314)
    addiu $t3, $t0, %lo(D_1F800316)
    addiu $t2, $t0, %lo(D_1F800318)
    addiu $t1, $a3, 0x2
.L800AB170:
    addu $t4, $t8, $zero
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
    addu $t4, $t8, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addu $t4, $t9, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $t0, %lo(D_1F800328)
    addu $t4, $v0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lh $v0, 0x2($t1)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $t0, $v1
    lhu $v0, 0x0($v1)
    nop
    sh $v0, %lo(D_1F800314)($t0)
    lhu $v0, 0x2($v1)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F800316)($t0)
    lhu $v0, 0x4($v1)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F800318)($t0)
    lhu $v0, 0x6($v1)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F80031A)($t0)
    lhu $v0, 0x8($v1)
    nop
    sh $v0, %lo(D_1F80031C)($t0)
    lhu $v0, 0xA($v1)
    nop
    sh $v0, %lo(D_1F80031E)($t0)
    lhu $v0, 0xC($v1)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F800320)($t0)
    lhu $v0, 0xE($v1)
    nop
    sh $v0, %lo(D_1F800322)($t0)
    lhu $v0, 0x10($v1)
    nop
    sh $v0, %lo(D_1F800324)($t0)
    addiu $v0, $t0, %lo(D_1F800334)
    addu $t4, $v0, $zero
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
    addu $t4, $s0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $s0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $t3, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $t3, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $t2, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $t2, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lui $v1, %hi(saucer_slope_thing_count)
    lhu $v1, %lo(saucer_slope_thing_count)($v1)
    nop
    addiu $v0, $v1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(saucer_slope_thing_count)
    sh $v0, %lo(saucer_slope_thing_count)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(saucer_slope_things)
    addiu $v1, $v1, %lo(saucer_slope_things)
    addu $v0, $v0, $v1
    lw $v1, %lo(D_1F800314)($t0)
    lw $a0, %lo(D_1F800318)($t0)
    lw $a1, %lo(D_1F80031C)($t0)
    lw $a2, %lo(D_1F800320)($t0)
    sw $v1, 0x0($v0)
    sw $a0, 0x4($v0)
    sw $a1, 0x8($v0)
    sw $a2, 0xC($v0)
    lw $v1, %lo(D_1F800324)($t0)
    lw $a0, %lo(D_1F800328)($t0)
    lw $a1, %lo(D_1F80032C)($t0)
    lw $a2, %lo(D_1F800330)($t0)
    sw $v1, 0x10($v0)
    sw $a0, 0x14($v0)
    sw $a1, 0x18($v0)
    sw $a2, 0x1C($v0)
    sh $zero, 0x20($v0)
    lhu $v1, 0x0($a3)
    addiu $t9, $t9, 0x8
    sh $v1, 0x22($v0)
    lh $v1, 0x0($t1)
    addiu $a3, $a3, 0x8
    sw $zero, 0x28($v0)
    sw $v1, 0x24($v0)
    lh $v0, 0x0($a3)
    nop
    bgez $v0, .L800AB170
     addiu $t1, $t1, 0x8
.L800AB424:
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop
