# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800A8E20 AddRiderBody
# WHAT IT DOES: Puts the rider's body in its present pose on the list of what is drawn.
# HOW: Each joint gets the matrix of its three turns, between its turn at rest and the way to its model. Joints are
#      turned by the joint they belong to, and then get their places: the distance along the joint, added to the place
#      of the joint before. The body hangs 881 below its middle, in sixteenths of a pixel. Some signs of a turn change on
#      the way into the view, because the models are kept with two axes the other way.
# Entry: the rider's matrix, the camera's matrix. Exit: slope_things is 15 longer.
.section .text.AddRiderBody, "ax", @progbits
.globl AddRiderBody
AddRiderBody:
    addiu $sp, $sp, -0x50
    addu $t3, $a0, $zero
    sw $s5, 0x44($sp)
    addu $s5, $a1, $zero
    lui $a3, %hi(D_1F8002E8)
    lui $t2, %hi(D_1F800014)
    lui $t1, %hi(rider_pose)
    addiu $t1, $t1, %lo(rider_pose)
    lui $t0, %hi(rider_joints)
    addiu $t0, $t0, %lo(rider_joints)
    sw $s0, 0x30($sp)
    ori $s0, $zero, 0x12
    sw $s4, 0x40($sp)
    lui $s4, %hi(sin_cos_rows)
    addiu $s4, $s4, %lo(sin_cos_rows)
    sw $s3, 0x3C($sp)
    ori $s3, $zero, 0x1000
    sw $s2, 0x38($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x322
    lui $t9, 0x1F80
    ori $t9, $t9, 0x30E
    sw $s1, 0x34($sp)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x324
    lui $t8, 0x1F80
    ori $t8, $t8, 0x310
    sw $s6, 0x48($sp)
.L800A8E90:
    lhu $v0, 0x4($t1)
    nop
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $a1, $v0, $s4
    lhu $v1, 0x0($a1)
    lhu $a0, 0x2($a1)
    sh $zero, %lo(D_1F800310)($a3)
    sh $zero, %lo(D_1F800316)($a3)
    sh $zero, %lo(D_1F800318)($a3)
    sh $zero, %lo(D_1F80031A)($a3)
    sh $s3, %lo(D_1F80031C)($a3)
    subu $v0, $zero, $v1
    sh $a0, %lo(D_1F80030C)($a3)
    sh $v0, %lo(D_1F80030E)($a3)
    sh $v1, %lo(D_1F800312)($a3)
    sh $a0, %lo(D_1F800314)($a3)
    lhu $v0, 0x0($t1)
    addiu $a1, $a3, %lo(D_1F80030C)
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $a2, $v0, $s4
    lhu $v1, 0x0($a2)
    lhu $a0, 0x2($a2)
    addiu $a2, $a3, %lo(D_1F800320)
    sh $s3, %lo(D_1F800320)($a3)
    sh $zero, %lo(D_1F800322)($a3)
    sh $zero, %lo(D_1F800324)($a3)
    sh $zero, %lo(D_1F800326)($a3)
    sh $zero, %lo(D_1F80032C)($a3)
    subu $v0, $zero, $v1
    sh $a0, %lo(D_1F800328)($a3)
    sh $v0, %lo(D_1F80032A)($a3)
    sh $v1, %lo(D_1F80032E)($a3)
    sh $a0, %lo(D_1F800330)($a3)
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
    addu $t4, $t9, $zero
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
    addu $t4, $t8, $zero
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
    addu $v0, $v0, $s4
    lhu $v1, 0x0($v0)
    lhu $v0, 0x2($v0)
    sh $zero, %lo(D_1F800322)($a3)
    sh $zero, %lo(D_1F800326)($a3)
    sh $s3, %lo(D_1F800328)($a3)
    sh $zero, %lo(D_1F80032A)($a3)
    sh $zero, %lo(D_1F80032E)($a3)
    sh $v1, %lo(D_1F800324)($a3)
    subu $v1, $zero, $v1
    sh $v0, %lo(D_1F800320)($a3)
    sh $v1, %lo(D_1F80032C)($a3)
    sh $v0, %lo(D_1F800330)($a3)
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
    addu $t4, $t9, $zero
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
    addu $t4, $t8, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $t0, 0x14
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
    addu $t4, $t8, $zero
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
    addiu $v0, $t0, 0x28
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
    addu $t4, $t2, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $t0, 0x2A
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
    addiu $v0, $t0, 0x2C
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
    addiu $s0, $s0, -0x1
    addiu $v0, $zero, -0x1
    bne $s0, $v0, .L800A8E90
     addiu $t0, $t0, 0x40
    lui $a1, %hi(rider_joints)
    addiu $a1, $a1, %lo(rider_joints)
    addu $a2, $a3, $zero
    addiu $t9, $a3, %lo(D_1F80017C)
    addiu $v0, $a3, %lo(D_1F8002AC)
    sh $zero, %lo(D_1F800346)($a3)
    sh $zero, %lo(D_1F800344)($a3)
    sw $zero, %lo(D_1F8002C8)($a3)
    sw $zero, %lo(D_1F8002C4)($a3)
    sw $zero, %lo(D_1F8002C0)($a3)
    addu $t4, $v0, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    ori $t8, $zero, 0x12
    addu $s0, $v0, $zero
    addiu $t2, $a3, %lo(D_1F800180)
    addiu $t1, $a3, %lo(D_1F800004)
    addiu $t0, $a3, %lo(D_1F800002)
    addiu $a0, $a1, 0x3A
.L800A93CC:
    lh $v1, -0x14($a0)
    nop
    bltz $v1, .L800A94E0
     sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $a3, $v0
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
    addu $t4, $t0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $t0, $zero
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
.L800A94E0:
    lh $v0, 0x2($a0)
    nop
    bne $v0, $zero, .L800A9690
     addiu $t1, $t1, 0x14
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
    addu $t4, $s0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $a1, 0x2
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
    addiu $v0, $a3, %lo(D_1F8002AE)
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $a1, 0x4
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
    addiu $v0, $a3, %lo(D_1F8002B0)
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $s0, $zero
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
    sh $v0, %lo(D_1F800348)($a3)
    addiu $v0, $a3, %lo(D_1F800344)
    addu $t4, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $a3, %lo(D_1F800334)
    addu $t4, $v0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lw $v0, %lo(D_1F800334)($a3)
    nop
    sra $v0, $v0, 3
    sh $v0, 0x0($t9)
    lw $v0, %lo(D_1F800338)($a3)
    nop
    sra $v0, $v0, 3
    sh $v0, -0x2($t2)
    lw $v0, %lo(D_1F80033C)($a3)
    nop
    sra $v0, $v0, 3
    sh $v0, 0x0($t2)
.L800A9690:
    addiu $a0, $a0, 0x40
    addiu $a1, $a1, 0x40
    addiu $t0, $t0, 0x14
    addiu $a2, $a2, 0x14
    addiu $t2, $t2, 0x8
    addiu $t8, $t8, -0x1
    addiu $v0, $zero, -0x1
    bne $t8, $v0, .L800A93CC
     addiu $t9, $t9, 0x8
    lui $t1, %hi(rider_joints)
    addiu $t1, $t1, %lo(rider_joints)
    addiu $a2, $a3, %lo(D_1F80017C)
    ori $t0, $zero, 0x12
    addiu $t2, $zero, -0x1
    addiu $a1, $a3, %lo(D_1F800180)
.L800A96CC:
    lh $a0, 0x12($t1)
    nop
    bltz $a0, .L800A9724
     addiu $t1, $t1, 0x40
    sll $a0, $a0, 3
    addiu $a0, $a0, 0x17C
    addu $a0, $a3, $a0
    lhu $v0, 0x0($a2)
    lhu $v1, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a2)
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
.L800A9724:
    addiu $a1, $a1, 0x8
    addiu $t0, $t0, -0x1
    bne $t0, $t2, .L800A96CC
     addiu $a2, $a2, 0x8
    addu $t4, $t3, $zero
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
    lui $s6, %hi(pose_offset)
    addiu $s6, $s6, %lo(pose_offset)
    addu $t4, $s6, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    addiu $a0, $a3, %lo(D_1F800334)
    addu $t4, $a0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lw $v0, %lo(D_1F800338)($a3)
    nop
    addiu $v0, $v0, -0x371
    sw $v0, %lo(D_1F800338)($a3)
    lhu $v0, 0x0($t3)
    nop
    sh $v0, %lo(D_1F80030C)($a3)
    lhu $v0, 0x6($t3)
    nop
    sh $v0, %lo(D_1F800312)($a3)
    lhu $v0, 0xC($t3)
    nop
    sh $v0, %lo(D_1F800318)($a3)
    lhu $v0, 0x2($t3)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F80030E)($a3)
    lhu $v0, 0x8($t3)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F800314)($a3)
    lhu $v0, 0xE($t3)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F80031A)($a3)
    lhu $v0, 0x4($t3)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F800310)($a3)
    lhu $v0, 0xA($t3)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F800316)($a3)
    lhu $v0, 0x10($t3)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F80031C)($a3)
    addiu $v0, $a3, %lo(D_1F80030C)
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
    lw $v0, %lo(D_1F800334)($a3)
    lw $v1, 0x14($t3)
    sra $v0, $v0, 4
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F8002C0)($a3)
    lw $v0, %lo(D_1F800338)($a3)
    lw $v1, 0x18($t3)
    sra $v0, $v0, 4
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F8002C4)($a3)
    lw $v0, %lo(D_1F80033C)($a3)
    lw $v1, 0x1C($t3)
    sra $v0, $v0, 4
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F8002C8)($a3)
    addiu $v0, $a3, %lo(D_1F8002AC)
    addu $t4, $v0, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $a1, $a3, %lo(D_1F800214)
    lui $t0, %hi(rider_body_parts)
    addiu $t0, $t0, %lo(rider_body_parts)
    ori $a2, $zero, 0xE
    addiu $t1, $zero, -0x1
    addiu $v1, $a3, %lo(D_1F800218)
.L800A98CC:
    lh $v0, 0x6($t0)
    nop
    bltz $v0, .L800A9930
     sll $v0, $v0, 3
    addiu $v0, $v0, 0x17C
    addu $v0, $a3, $v0
    addu $t4, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $a0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lhu $v0, %lo(D_1F800334)($a3)
    nop
    sh $v0, 0x0($a1)
    lhu $v0, %lo(D_1F800338)($a3)
    nop
    sh $v0, -0x2($v1)
    lhu $v0, %lo(D_1F80033C)($a3)
    j .L800A9954
     sh $v0, 0x0($v1)
.L800A9930:
    lhu $v0, %lo(D_1F8002C0)($a3)
    nop
    sh $v0, 0x0($a1)
    lhu $v0, %lo(D_1F8002C4)($a3)
    nop
    sh $v0, -0x2($v1)
    lhu $v0, %lo(D_1F8002C8)($a3)
    nop
    sh $v0, 0x0($v1)
.L800A9954:
    addiu $t0, $t0, 0x8
    addiu $v1, $v1, 0x8
    addiu $a2, $a2, -0x1
    bne $a2, $t1, .L800A98CC
     addiu $a1, $a1, 0x8
    addiu $s1, $a3, %lo(D_1F800214)
    lui $t1, %hi(rider_body_parts)
    addiu $t1, $t1, %lo(rider_body_parts)
    lw $v0, 0x0($s5)
    lw $v1, 0x4($s5)
    lw $a0, 0x8($s5)
    lw $a1, 0xC($s5)
    sw $v0, %lo(D_1F8002AC)($a3)
    sw $v1, %lo(D_1F8002B0)($a3)
    sw $a0, %lo(D_1F8002B4)($a3)
    sw $a1, %lo(D_1F8002B8)($a3)
    lw $v0, 0x10($s5)
    lw $v1, 0x14($s5)
    lw $a0, 0x18($s5)
    lw $a1, 0x1C($s5)
    sw $v0, %lo(D_1F8002BC)($a3)
    sw $v1, %lo(D_1F8002C0)($a3)
    sw $a0, %lo(D_1F8002C4)($a3)
    sw $a1, %lo(D_1F8002C8)($a3)
    addiu $v1, $a3, %lo(D_1F8002AC)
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
    addiu $v0, $a3, %lo(D_1F8002EC)
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $t3, 0x2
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
    addiu $v0, $a3, %lo(D_1F8002EE)
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $t3, 0x4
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
    addiu $v0, $a3, %lo(D_1F8002F0)
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    ori $t2, $zero, 0xE
    addu $s0, $v1, $zero
    addiu $t9, $a3, %lo(D_1F8002CC)
    addiu $t8, $a3, %lo(D_1F8002CE)
    addiu $t3, $a3, %lo(D_1F8002D0)
    addiu $t0, $t1, 0x2
.L800A9ADC:
    addu $t4, $s0, $zero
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
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addu $t4, $s1, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $a3, %lo(D_1F8002E0)
    addu $t4, $v0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lh $v0, 0x2($t0)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $a3, $v1
    lhu $v0, 0x0($v1)
    nop
    sh $v0, %lo(D_1F8002CC)($a3)
    lhu $v0, 0x2($v1)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F8002CE)($a3)
    lhu $v0, 0x4($v1)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F8002D0)($a3)
    lhu $v0, 0x6($v1)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F8002D2)($a3)
    lhu $v0, 0x8($v1)
    nop
    sh $v0, %lo(D_1F8002D4)($a3)
    lhu $v0, 0xA($v1)
    nop
    sh $v0, %lo(D_1F8002D6)($a3)
    lhu $v0, 0xC($v1)
    nop
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F8002D8)($a3)
    lhu $v0, 0xE($v1)
    nop
    sh $v0, %lo(D_1F8002DA)($a3)
    lhu $v0, 0x10($v1)
    nop
    sh $v0, %lo(D_1F8002DC)($a3)
    addiu $v0, $a3, %lo(D_1F8002EC)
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
    addu $t4, $t8, $zero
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
    addiu $s1, $s1, 0x8
    lui $v1, %hi(slope_thing_count)
    lhu $v1, %lo(slope_thing_count)($v1)
    addiu $t2, $t2, -0x1
    addiu $v0, $v1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(slope_thing_count)
    sh $v0, %lo(slope_thing_count)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(slope_things)
    addiu $v1, $v1, %lo(slope_things)
    addu $v0, $v0, $v1
    lw $v1, %lo(D_1F8002CC)($a3)
    lw $a0, %lo(D_1F8002D0)($a3)
    lw $a1, %lo(D_1F8002D4)($a3)
    lw $a2, %lo(D_1F8002D8)($a3)
    sw $v1, 0x0($v0)
    sw $a0, 0x4($v0)
    sw $a1, 0x8($v0)
    sw $a2, 0xC($v0)
    lw $v1, %lo(D_1F8002DC)($a3)
    lw $a0, %lo(D_1F8002E0)($a3)
    lw $a1, %lo(D_1F8002E4)($a3)
    lw $a2, %lo(D_1F8002E8)($a3)
    sw $v1, 0x10($v0)
    sw $a0, 0x14($v0)
    sw $a1, 0x18($v0)
    sw $a2, 0x1C($v0)
    sh $zero, 0x20($v0)
    lhu $v1, 0x0($t1)
    addiu $t1, $t1, 0x8
    sh $v1, 0x22($v0)
    lh $v1, 0x0($t0)
    sw $zero, 0x28($v0)
    sw $v1, 0x24($v0)
    addiu $v0, $zero, -0x1
    bne $t2, $v0, .L800A9ADC
     addiu $t0, $t0, 0x8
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
