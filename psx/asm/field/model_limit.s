# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800B2DD4 ModelLimitTint
# WHAT IT DOES: Effect 4: adds a colour to the part of a model that lies beyond a limit.
# HOW: Hands limit and bits on in fast RAM, puts the matrix of each part's bone into the geometry processor and
#      paints the part.
# Entry: the model, five shorts: the colour, the limit, and the bits: 1 each corner for itself, 2 polygons outside
#        the picture too, 4 the limit is a height and not a depth. Exit: 1.
.section .text.ModelLimitTint, "ax", @progbits
.globl ModelLimitTint
ModelLimitTint:
    addiu $sp, $sp, -0x58
    sw $s3, 0x3C($sp)
    addu $s3, $a0, $zero
    sw $s1, 0x34($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s2, 0x38($sp)
    sw $s0, 0x30($sp)
    lbu $v0, 0x1($a1)
    lbu $a0, 0x0($a1)
    lbu $v1, 0x3($a1)
    lhu $a2, 0x18($s3)
    lbu $s2, 0x3($s3)
    sll $v0, $v0, 8
    or $fp, $a0, $v0
    sll $v1, $v1, 8
    lbu $a0, 0x2($a1)
    lbu $v0, 0x5($a1)
    or $s7, $a0, $v1
    sll $v0, $v0, 8
    lbu $a0, 0x4($a1)
    lbu $v1, 0x7($a1)
    or $s6, $a0, $v0
    sll $v1, $v1, 8
    lbu $v0, 0x6($a1)
    lw $a0, 0x1C($s3)
    or $s5, $v0, $v1
    addu $a0, $a2, $a0
    lbu $v0, 0x9($a1)
    lbu $v1, 0x8($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sll $v1, $v1, 16
    beq $s2, $zero, .L800B2F08
     sra $s4, $v1, 16
    addu $s0, $a0, $zero
.L800B2E78:
    lui $at, %hi(D_1F800204)
    sh $s5, %lo(D_1F800204)($at)
    lui $at, %hi(D_1F800200)
    sw $s4, %lo(D_1F800200)($at)
    lbu $v0, 0x1($s0)
    lw $v1, 0x20($s3)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    lw $t4, 0x0($v0)
    lw $t5, 0x4($v0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($v0)
    lw $t5, 0xC($v0)
    lw $t6, 0x10($v0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($v0)
    lw $t5, 0x18($v0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($v0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    sll $a1, $fp, 16
    sll $a2, $s7, 16
    sll $a3, $s6, 16
    addu $a0, $s0, $zero
    sra $a1, $a1, 16
    sra $a2, $a2, 16
    jal ModelPartLimitTint
     sra $a3, $a3, 16
    addiu $s1, $s1, 0x1
    sltu $v0, $s1, $s2
    bne $v0, $zero, .L800B2E78
     addiu $s0, $s0, 0x20
.L800B2F08:
    ori $v0, $zero, 0x1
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

# @behaves field 800B2F40 ModelPartLimitTint
# WHAT IT DOES: Adds a colour to the polygons of one part of a model that lie beyond the limit.
# HOW: Turns every point into the view and keeps its height or its depth in fast RAM. A corner, or a polygon by
#      the mean of its corners, that is below the limit gets its colour from the model's file plus the added one;
#      the others get their colour from the file alone. The packet's code is put back each time. For the last two
#      kinds of polygon in the picture the original loads the next corner's colour while the geometry processor
#      works, except in the mean of the four corners. Here they are the plain loops, which give the same colours.
#      Those three loops look like the compiler's output edited by hand: the work stands exactly where the compiler
#      leaves empty places, twice even between a division's mfhi and its subu, and all else is what the plain loops
#      give. That is likely, not proven.
# Entry: the part, the colour; the bits and the limit are at 1F800200, the matrix in the geometry processor. Exit:
#        nothing.
.section .text.ModelPartLimitTint, "ax", @progbits
.globl ModelPartLimitTint
ModelPartLimitTint:
    addiu $sp, $sp, -0xB0
    sw $s6, 0xA8($sp)
    addu $s6, $a0, $zero
    lui $t5, 0x1F80
    sw $s7, 0xAC($sp)
    sw $s5, 0xA4($sp)
    sw $s4, 0xA0($sp)
    sw $s3, 0x9C($sp)
    sw $s2, 0x98($sp)
    sw $s1, 0x94($sp)
    sw $s0, 0x90($sp)
    lbu $t7, 0x2($s6)
    lw $v0, 0x18($s6)
    lui $s5, %hi(D_1F800200)
    lw $s5, %lo(D_1F800200)($s5)
    lui $s4, %hi(D_1F800204)
    lhu $s4, %lo(D_1F800204)($s4)
    addiu $v1, $v0, 0x4
    andi $v0, $s5, 0x4
    beq $v0, $zero, .L800B2FE0
     ori $t5, $t5, 0x10
    beq $t7, $zero, .L800B3024
     addu $t3, $zero, $zero
    lui $a0, 0x1F80
    ori $a0, $a0, 0x10
    lw $t4, 0x0($v1)
    lw $t6, 0x4($v1)
.L800B2FAC:
    mtc2 $t4, $0
    mtc2 $t6, $1
    addiu $a0, $a0, 0x4
    addiu $t3, $t3, 0x1
    .word 0x4A480012         # cop2 0x0480012
    lw $t4, 0x8($v1)
    lw $t6, 0xC($v1)
    swc2 $26, -0x4($a0)
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B2FAC
     addiu $v1, $v1, 0x8
    j .L800B3024
     nop
.L800B2FE0:
    beq $t7, $zero, .L800B3024
     addu $t3, $zero, $zero
    lui $a0, 0x1F80
    ori $a0, $a0, 0x10
    lw $t4, 0x0($v1)
    lw $t6, 0x4($v1)
.L800B2FF8:
    mtc2 $t4, $0
    mtc2 $t6, $1
    addiu $a0, $a0, 0x4
    addiu $t3, $t3, 0x1
    .word 0x4A480012         # cop2 0x0480012
    lw $t4, 0x8($v1)
    lw $t6, 0xC($v1)
    swc2 $27, -0x4($a0)
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B2FF8
     addiu $v1, $v1, 0x8
.L800B3024:
    lw $t0, 0x1C($s6)
    lhu $v0, 0xE($s6)
    lw $v1, 0x18($s6)
    lui $a0, %hi(model_buffer)
    lbu $a0, %lo(model_buffer)($a0)
    nop
    beq $a0, $zero, .L800B3050
     addu $t2, $v0, $v1
    lhu $v0, 0x16($s6)
    nop
    addu $t0, $t0, $v0
.L800B3050:
    ori $s7, $zero, 0x10
    mtc2 $s7, $8
    sll $v0, $a1, 16
    sra $s0, $v0, 12
    sll $v0, $a2, 16
    sra $t9, $v0, 12
    sll $v0, $a3, 16
    sra $t8, $v0, 12
    andi $v0, $s5, 0x2
    beq $v0, $zero, .L800B3BFC
     nop
    lw $s3, 0x4($s6)
    nop
    andi $t7, $s3, 0xFF
    beq $t7, $zero, .L800B3260
     addu $t3, $zero, $zero
    sll $v0, $s4, 16
    sra $s2, $v0, 16
    addiu $s1, $t0, 0x7
.L800B309C:
    andi $v0, $s5, 0x1
    lw $a2, 0x0($t2)
    lbu $t6, 0x0($s1)
    beq $v0, $zero, .L800B3150
     addu $a0, $zero, $zero
    addu $t1, $t0, $zero
    ori $a3, $zero, 0x4
    addu $a1, $t2, $zero
.L800B30BC:
    sll $v0, $a0, 3
    srlv $v0, $a2, $v0
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 2
    addu $v0, $v0, $t5
    lw $v0, 0x0($v0)
    lw $v1, 0x4($a1)
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800B312C
     nop
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addu $v0, $t0, $a3
    swc2 $22, 0x0($v0)
    j .L800B3134
     addiu $t1, $t1, 0xC
.L800B312C:
    sw $v1, 0x4($t1)
    addiu $t1, $t1, 0xC
.L800B3134:
    addiu $a3, $a3, 0xC
    addiu $a0, $a0, 0x1
    sltiu $v0, $a0, 0x4
    bne $v0, $zero, .L800B30BC
     addiu $a1, $a1, 0x4
    j .L800B3248
     sb $t6, 0x0($s1)
.L800B3150:
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 2
    addu $v1, $v1, $t5
    srl $v0, $a2, 6
    andi $v0, $v0, 0x3FC
    addu $v0, $v0, $t5
    lw $a0, 0x0($v1)
    srl $v1, $a2, 14
    andi $v1, $v1, 0x3FC
    addu $v1, $v1, $t5
    lw $v0, 0x0($v0)
    lw $v1, 0x0($v1)
    addu $a0, $a0, $v0
    srl $v0, $a2, 24
    sll $v0, $v0, 2
    addu $v0, $v0, $t5
    lw $v0, 0x0($v0)
    addu $a0, $a0, $v1
    addu $v0, $a0, $v0
    bgez $v0, .L800B31A8
     nop
    addiu $v0, $v0, 0x3
.L800B31A8:
    sra $v0, $v0, 2
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800B3220
     addu $a0, $zero, $zero
    ori $a2, $zero, 0x4
    addu $a1, $t2, $zero
.L800B31C0:
    lw $v1, 0x4($a1)
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addu $v0, $t0, $a2
    swc2 $22, 0x0($v0)
    addiu $a2, $a2, 0xC
    addiu $a0, $a0, 0x1
    sltiu $v0, $a0, 0x4
    bne $v0, $zero, .L800B31C0
     addiu $a1, $a1, 0x4
    j .L800B3248
     sb $t6, 0x0($s1)
.L800B3220:
    addu $a1, $t2, $zero
    addu $v1, $t0, $zero
.L800B3228:
    lw $v0, 0x4($a1)
    addiu $a1, $a1, 0x4
    addiu $a0, $a0, 0x1
    sw $v0, 0x4($v1)
    sltiu $v0, $a0, 0x4
    bne $v0, $zero, .L800B3228
     addiu $v1, $v1, 0xC
    sb $t6, 0x0($s1)
.L800B3248:
    addiu $t3, $t3, 0x1
    addiu $s1, $s1, 0x34
    addiu $t0, $t0, 0x34
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B309C
     addiu $t2, $t2, 0x18
.L800B3260:
    andi $v0, $s3, 0xFF00
    srl $t7, $v0, 8
    beq $t7, $zero, .L800B3434
     addu $t3, $zero, $zero
    sll $v0, $s4, 16
    sra $s2, $v0, 16
    addiu $s1, $t0, 0x7
.L800B327C:
    andi $v0, $s5, 0x1
    lw $a2, 0x0($t2)
    lbu $t6, 0x0($s1)
    beq $v0, $zero, .L800B3330
     addu $a0, $zero, $zero
    addu $t1, $t0, $zero
    ori $a3, $zero, 0x4
    addu $a1, $t2, $zero
.L800B329C:
    sll $v0, $a0, 3
    srlv $v0, $a2, $v0
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 2
    addu $v0, $v0, $t5
    lw $v0, 0x0($v0)
    lw $v1, 0x4($a1)
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800B330C
     nop
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addu $v0, $t0, $a3
    swc2 $22, 0x0($v0)
    j .L800B3314
     addiu $t1, $t1, 0xC
.L800B330C:
    sw $v1, 0x4($t1)
    addiu $t1, $t1, 0xC
.L800B3314:
    addiu $a3, $a3, 0xC
    addiu $a0, $a0, 0x1
    sltiu $v0, $a0, 0x3
    bne $v0, $zero, .L800B329C
     addiu $a1, $a1, 0x4
    j .L800B341C
     sb $t6, 0x0($s1)
.L800B3330:
    lui $a1, 0x5555
    ori $a1, $a1, 0x5556
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 2
    addu $v1, $v1, $t5
    srl $a0, $a2, 6
    andi $a0, $a0, 0x3FC
    addu $a0, $a0, $t5
    srl $v0, $a2, 14
    andi $v0, $v0, 0x3FC
    addu $v0, $v0, $t5
    lw $v1, 0x0($v1)
    lw $a0, 0x0($a0)
    lw $v0, 0x0($v0)
    addu $v1, $v1, $a0
    addu $v1, $v1, $v0
    mult $v1, $a1
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800B33F4
     addu $a0, $zero, $zero
    ori $a2, $zero, 0x4
    addu $a1, $t2, $zero
.L800B3394:
    lw $v1, 0x4($a1)
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addu $v0, $t0, $a2
    swc2 $22, 0x0($v0)
    addiu $a2, $a2, 0xC
    addiu $a0, $a0, 0x1
    sltiu $v0, $a0, 0x3
    bne $v0, $zero, .L800B3394
     addiu $a1, $a1, 0x4
    j .L800B341C
     sb $t6, 0x0($s1)
.L800B33F4:
    addu $a1, $t2, $zero
    addu $v1, $t0, $zero
.L800B33FC:
    lw $v0, 0x4($a1)
    addiu $a1, $a1, 0x4
    addiu $a0, $a0, 0x1
    sw $v0, 0x4($v1)
    sltiu $v0, $a0, 0x3
    bne $v0, $zero, .L800B33FC
     addiu $v1, $v1, 0xC
    sb $t6, 0x0($s1)
.L800B341C:
    addiu $t3, $t3, 0x1
    addiu $s1, $s1, 0x28
    addiu $t0, $t0, 0x28
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B327C
     addiu $t2, $t2, 0x14
.L800B3434:
    srl $v0, $s3, 16
    andi $t7, $v0, 0xFF
    beq $t7, $zero, .L800B353C
     addu $t3, $zero, $zero
    sll $v0, $s4, 16
    sra $t1, $v0, 16
    addiu $a3, $t2, 0x4
    addiu $a1, $t0, 0x7
.L800B3454:
    lw $a2, 0x0($t2)
    lbu $t6, 0x0($a1)
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 2
    addu $v1, $v1, $t5
    srl $v0, $a2, 6
    andi $v0, $v0, 0x3FC
    addu $v0, $v0, $t5
    lw $a0, 0x0($v1)
    srl $v1, $a2, 14
    andi $v1, $v1, 0x3FC
    addu $v1, $v1, $t5
    lw $v0, 0x0($v0)
    lw $v1, 0x0($v1)
    addu $a0, $a0, $v0
    srl $v0, $a2, 24
    sll $v0, $v0, 2
    addu $v0, $v0, $t5
    lw $v0, 0x0($v0)
    addu $a0, $a0, $v1
    addu $v0, $a0, $v0
    bgez $v0, .L800B34B4
     nop
    addiu $v0, $v0, 0x3
.L800B34B4:
    sra $v0, $v0, 2
    slt $v0, $v0, $t1
    beq $v0, $zero, .L800B3510
     nop
    lw $v1, 0x0($a3)
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $22, 0x0($v0)
    j .L800B3520
     sb $t6, 0x0($a1)
.L800B3510:
    lw $v0, 0x0($a3)
    nop
    sw $v0, -0x3($a1)
    sb $t6, 0x0($a1)
.L800B3520:
    addiu $t3, $t3, 0x1
    addiu $a1, $a1, 0x28
    addiu $t0, $t0, 0x28
    addiu $a3, $a3, 0xC
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B3454
     addiu $t2, $t2, 0xC
.L800B353C:
    srl $t7, $s3, 24
    beq $t7, $zero, .L800B3638
     addu $t3, $zero, $zero
    lui $s1, 0x5555
    ori $s1, $s1, 0x5556
    sll $v0, $s4, 16
    sra $t1, $v0, 16
    addiu $a3, $t2, 0x4
    addiu $a1, $t0, 0x7
.L800B3560:
    lw $a2, 0x0($t2)
    nop
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 2
    addu $v1, $v1, $t5
    srl $a0, $a2, 6
    andi $a0, $a0, 0x3FC
    addu $a0, $a0, $t5
    srl $v0, $a2, 14
    andi $v0, $v0, 0x3FC
    addu $v0, $v0, $t5
    lw $v1, 0x0($v1)
    lw $a0, 0x0($a0)
    lw $v0, 0x0($v0)
    addu $v1, $v1, $a0
    addu $v1, $v1, $v0
    mult $v1, $s1
    lbu $t6, 0x0($a1)
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    slt $v0, $v0, $t1
    beq $v0, $zero, .L800B360C
     nop
    lw $v1, 0x0($a3)
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $22, 0x0($v0)
    j .L800B361C
     sb $t6, 0x0($a1)
.L800B360C:
    lw $v0, 0x0($a3)
    nop
    sw $v0, -0x3($a1)
    sb $t6, 0x0($a1)
.L800B361C:
    addiu $t3, $t3, 0x1
    addiu $a1, $a1, 0x20
    addiu $t0, $t0, 0x20
    addiu $a3, $a3, 0xC
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B3560
     addiu $t2, $t2, 0xC
.L800B3638:
    lw $s3, 0x8($s6)
    nop
    andi $t7, $s3, 0xFF
    beq $t7, $zero, .L800B373C
     addu $t3, $zero, $zero
    lui $s1, 0x5555
    ori $s1, $s1, 0x5556
    sll $v0, $s4, 16
    sra $t1, $v0, 16
    addiu $a3, $t2, 0x4
    addiu $a1, $t0, 0x7
.L800B3664:
    lw $a2, 0x0($t2)
    nop
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 2
    addu $v1, $v1, $t5
    srl $a0, $a2, 6
    andi $a0, $a0, 0x3FC
    addu $a0, $a0, $t5
    srl $v0, $a2, 14
    andi $v0, $v0, 0x3FC
    addu $v0, $v0, $t5
    lw $v1, 0x0($v1)
    lw $a0, 0x0($a0)
    lw $v0, 0x0($v0)
    addu $v1, $v1, $a0
    addu $v1, $v1, $v0
    mult $v1, $s1
    lbu $t6, 0x0($a1)
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    slt $v0, $v0, $t1
    beq $v0, $zero, .L800B3710
     nop
    lw $v1, 0x0($a3)
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $22, 0x0($v0)
    j .L800B3720
     sb $t6, 0x0($a1)
.L800B3710:
    lw $v0, 0x0($a3)
    nop
    sw $v0, -0x3($a1)
    sb $t6, 0x0($a1)
.L800B3720:
    addiu $t3, $t3, 0x1
    addiu $a1, $a1, 0x14
    addiu $t0, $t0, 0x14
    addiu $a3, $a3, 0x8
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B3664
     addiu $t2, $t2, 0x8
.L800B373C:
    andi $v0, $s3, 0xFF00
    srl $t7, $v0, 8
    beq $t7, $zero, .L800B3844
     addu $t3, $zero, $zero
    sll $v0, $s4, 16
    sra $t1, $v0, 16
    addiu $a3, $t2, 0x4
    addiu $a1, $t0, 0x7
.L800B375C:
    lw $a2, 0x0($t2)
    lbu $t6, 0x0($a1)
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 2
    addu $v1, $v1, $t5
    srl $v0, $a2, 6
    andi $v0, $v0, 0x3FC
    addu $v0, $v0, $t5
    lw $a0, 0x0($v1)
    srl $v1, $a2, 14
    andi $v1, $v1, 0x3FC
    addu $v1, $v1, $t5
    lw $v0, 0x0($v0)
    lw $v1, 0x0($v1)
    addu $a0, $a0, $v0
    srl $v0, $a2, 24
    sll $v0, $v0, 2
    addu $v0, $v0, $t5
    lw $v0, 0x0($v0)
    addu $a0, $a0, $v1
    addu $v0, $a0, $v0
    bgez $v0, .L800B37BC
     nop
    addiu $v0, $v0, 0x3
.L800B37BC:
    sra $v0, $v0, 2
    slt $v0, $v0, $t1
    beq $v0, $zero, .L800B3818
     nop
    lw $v1, 0x0($a3)
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $22, 0x0($v0)
    j .L800B3828
     sb $t6, 0x0($a1)
.L800B3818:
    lw $v0, 0x0($a3)
    nop
    sw $v0, -0x3($a1)
    sb $t6, 0x0($a1)
.L800B3828:
    addiu $t3, $t3, 0x1
    addiu $a1, $a1, 0x18
    addiu $t0, $t0, 0x18
    addiu $a3, $a3, 0x8
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B375C
     addiu $t2, $t2, 0x8
.L800B3844:
    srl $v0, $s3, 16
    andi $t7, $v0, 0xFF
    beq $t7, $zero, .L800B3A18
     addu $t3, $zero, $zero
    sll $v0, $s4, 16
    sra $s2, $v0, 16
    addiu $s1, $t0, 0x7
.L800B3860:
    andi $v0, $s5, 0x1
    lw $a2, 0x0($t2)
    lbu $t6, 0x0($s1)
    beq $v0, $zero, .L800B3914
     addu $a0, $zero, $zero
    addu $t1, $t0, $zero
    ori $a3, $zero, 0x4
    addu $a1, $t2, $zero
.L800B3880:
    sll $v0, $a0, 3
    srlv $v0, $a2, $v0
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 2
    addu $v0, $v0, $t5
    lw $v0, 0x0($v0)
    lw $v1, 0x4($a1)
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800B38F0
     nop
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addu $v0, $t0, $a3
    swc2 $22, 0x0($v0)
    j .L800B38F8
     addiu $t1, $t1, 0x8
.L800B38F0:
    sw $v1, 0x4($t1)
    addiu $t1, $t1, 0x8
.L800B38F8:
    addiu $a3, $a3, 0x8
    addiu $a0, $a0, 0x1
    sltiu $v0, $a0, 0x3
    bne $v0, $zero, .L800B3880
     addiu $a1, $a1, 0x4
    j .L800B3A00
     sb $t6, 0x0($s1)
.L800B3914:
    lui $a1, 0x5555
    ori $a1, $a1, 0x5556
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 2
    addu $v1, $v1, $t5
    srl $a0, $a2, 6
    andi $a0, $a0, 0x3FC
    addu $a0, $a0, $t5
    srl $v0, $a2, 14
    andi $v0, $v0, 0x3FC
    addu $v0, $v0, $t5
    lw $v1, 0x0($v1)
    lw $a0, 0x0($a0)
    lw $v0, 0x0($v0)
    addu $v1, $v1, $a0
    addu $v1, $v1, $v0
    mult $v1, $a1
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800B39D8
     addu $a0, $zero, $zero
    ori $a2, $zero, 0x4
    addu $a1, $t2, $zero
.L800B3978:
    lw $v1, 0x4($a1)
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addu $v0, $t0, $a2
    swc2 $22, 0x0($v0)
    addiu $a2, $a2, 0x8
    addiu $a0, $a0, 0x1
    sltiu $v0, $a0, 0x3
    bne $v0, $zero, .L800B3978
     addiu $a1, $a1, 0x4
    j .L800B3A00
     sb $t6, 0x0($s1)
.L800B39D8:
    addu $a1, $t2, $zero
    addu $v1, $t0, $zero
.L800B39E0:
    lw $v0, 0x4($a1)
    addiu $a1, $a1, 0x4
    addiu $a0, $a0, 0x1
    sw $v0, 0x4($v1)
    sltiu $v0, $a0, 0x3
    bne $v0, $zero, .L800B39E0
     addiu $v1, $v1, 0x8
    sb $t6, 0x0($s1)
.L800B3A00:
    addiu $t3, $t3, 0x1
    addiu $s1, $s1, 0x1C
    addiu $t0, $t0, 0x1C
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B3860
     addiu $t2, $t2, 0x10
.L800B3A18:
    srl $t7, $s3, 24
    beq $t7, $zero, .L800B47E0
     addu $t3, $zero, $zero
    sll $v0, $s4, 16
    sra $s2, $v0, 16
    addiu $s1, $t0, 0x7
.L800B3A30:
    andi $v0, $s5, 0x1
    lw $a2, 0x0($t2)
    lbu $t6, 0x0($s1)
    beq $v0, $zero, .L800B3AE4
     addu $a0, $zero, $zero
    addu $t1, $t0, $zero
    ori $a3, $zero, 0x4
    addu $a1, $t2, $zero
.L800B3A50:
    sll $v0, $a0, 3
    srlv $v0, $a2, $v0
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 2
    addu $v0, $v0, $t5
    lw $v0, 0x0($v0)
    lw $v1, 0x4($a1)
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800B3AC0
     nop
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addu $v0, $t0, $a3
    swc2 $22, 0x0($v0)
    j .L800B3AC8
     addiu $t1, $t1, 0x8
.L800B3AC0:
    sw $v1, 0x4($t1)
    addiu $t1, $t1, 0x8
.L800B3AC8:
    addiu $a3, $a3, 0x8
    addiu $a0, $a0, 0x1
    sltiu $v0, $a0, 0x4
    bne $v0, $zero, .L800B3A50
     addiu $a1, $a1, 0x4
    j .L800B3BDC
     sb $t6, 0x0($s1)
.L800B3AE4:
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 2
    addu $v1, $v1, $t5
    srl $v0, $a2, 6
    andi $v0, $v0, 0x3FC
    addu $v0, $v0, $t5
    lw $a0, 0x0($v1)
    srl $v1, $a2, 14
    andi $v1, $v1, 0x3FC
    addu $v1, $v1, $t5
    lw $v0, 0x0($v0)
    lw $v1, 0x0($v1)
    addu $a0, $a0, $v0
    srl $v0, $a2, 24
    sll $v0, $v0, 2
    addu $v0, $v0, $t5
    lw $v0, 0x0($v0)
    addu $a0, $a0, $v1
    addu $v0, $a0, $v0
    bgez $v0, .L800B3B3C
     nop
    addiu $v0, $v0, 0x3
.L800B3B3C:
    sra $v0, $v0, 2
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800B3BB4
     addu $a0, $zero, $zero
    ori $a2, $zero, 0x4
    addu $a1, $t2, $zero
.L800B3B54:
    lw $v1, 0x4($a1)
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addu $v0, $t0, $a2
    swc2 $22, 0x0($v0)
    addiu $a2, $a2, 0x8
    addiu $a0, $a0, 0x1
    sltiu $v0, $a0, 0x4
    bne $v0, $zero, .L800B3B54
     addiu $a1, $a1, 0x4
    j .L800B3BDC
     sb $t6, 0x0($s1)
.L800B3BB4:
    addu $a1, $t2, $zero
    addu $v1, $t0, $zero
.L800B3BBC:
    lw $v0, 0x4($a1)
    addiu $a1, $a1, 0x4
    addiu $a0, $a0, 0x1
    sw $v0, 0x4($v1)
    sltiu $v0, $a0, 0x4
    bne $v0, $zero, .L800B3BBC
     addiu $v1, $v1, 0x8
    sb $t6, 0x0($s1)
.L800B3BDC:
    addiu $t3, $t3, 0x1
    addiu $s1, $s1, 0x24
    addiu $t0, $t0, 0x24
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B3A30
     addiu $t2, $t2, 0x14
    j .L800B47E0
     nop
.L800B3BFC:
    lw $s3, 0x4($s6)
    nop
    andi $t7, $s3, 0xFF
    beq $t7, $zero, .L800B3DF0
     addu $t3, $zero, $zero
    sll $v0, $s4, 16
    sra $s2, $v0, 16
    addiu $s1, $t0, 0x7
.L800B3C1C:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B3DD8
     andi $v0, $s5, 0x1
    lw $a2, 0x0($t2)
    lbu $t6, 0x0($s1)
    beq $v0, $zero, .L800B3CE0
     addu $a0, $zero, $zero
    addu $t1, $t0, $zero
    ori $a3, $zero, 0x4
    addu $a1, $t2, $zero
.L800B3C4C:
    sll $v0, $a0, 3
    srlv $v0, $a2, $v0
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 2
    addu $v0, $v0, $t5
    lw $v0, 0x0($v0)
    lw $v1, 0x4($a1)
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800B3CBC
     nop
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addu $v0, $t0, $a3
    swc2 $22, 0x0($v0)
    j .L800B3CC4
     addiu $t1, $t1, 0xC
.L800B3CBC:
    sw $v1, 0x4($t1)
    addiu $t1, $t1, 0xC
.L800B3CC4:
    addiu $a3, $a3, 0xC
    addiu $a0, $a0, 0x1
    sltiu $v0, $a0, 0x4
    bne $v0, $zero, .L800B3C4C
     addiu $a1, $a1, 0x4
    j .L800B3DD8
     sb $t6, 0x0($s1)
.L800B3CE0:
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 2
    addu $v1, $v1, $t5
    srl $v0, $a2, 6
    andi $v0, $v0, 0x3FC
    addu $v0, $v0, $t5
    lw $a0, 0x0($v1)
    srl $v1, $a2, 14
    andi $v1, $v1, 0x3FC
    addu $v1, $v1, $t5
    lw $v0, 0x0($v0)
    lw $v1, 0x0($v1)
    addu $a0, $a0, $v0
    srl $v0, $a2, 24
    sll $v0, $v0, 2
    addu $v0, $v0, $t5
    lw $v0, 0x0($v0)
    addu $a0, $a0, $v1
    addu $v0, $a0, $v0
    bgez $v0, .L800B3D38
     nop
    addiu $v0, $v0, 0x3
.L800B3D38:
    sra $v0, $v0, 2
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800B3DB0
     addu $a0, $zero, $zero
    ori $a2, $zero, 0x4
    addu $a1, $t2, $zero
.L800B3D50:
    lw $v1, 0x4($a1)
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addu $v0, $t0, $a2
    swc2 $22, 0x0($v0)
    addiu $a2, $a2, 0xC
    addiu $a0, $a0, 0x1
    sltiu $v0, $a0, 0x4
    bne $v0, $zero, .L800B3D50
     addiu $a1, $a1, 0x4
    j .L800B3DD8
     sb $t6, 0x0($s1)
.L800B3DB0:
    addu $a1, $t2, $zero
    addu $v1, $t0, $zero
.L800B3DB8:
    lw $v0, 0x4($a1)
    addiu $a1, $a1, 0x4
    addiu $a0, $a0, 0x1
    sw $v0, 0x4($v1)
    sltiu $v0, $a0, 0x4
    bne $v0, $zero, .L800B3DB8
     addiu $v1, $v1, 0xC
    sb $t6, 0x0($s1)
.L800B3DD8:
    addiu $t3, $t3, 0x1
    addiu $s1, $s1, 0x34
    addiu $t0, $t0, 0x34
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B3C1C
     addiu $t2, $t2, 0x18
.L800B3DF0:
    andi $v0, $s3, 0xFF00
    srl $t7, $v0, 8
    beq $t7, $zero, .L800B3FD8
     addu $t3, $zero, $zero
    sll $v0, $s4, 16
    sra $s2, $v0, 16
    addiu $s1, $t0, 0x7
.L800B3E0C:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B3FC0
     andi $v0, $s5, 0x1
    lw $a2, 0x0($t2)
    lbu $t6, 0x0($s1)
    beq $v0, $zero, .L800B3ED0
     addu $a0, $zero, $zero
    addu $t1, $t0, $zero
    ori $a3, $zero, 0x4
    addu $a1, $t2, $zero
.L800B3E3C:
    sll $v0, $a0, 3
    srlv $v0, $a2, $v0
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 2
    addu $v0, $v0, $t5
    lw $v0, 0x0($v0)
    lw $v1, 0x4($a1)
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800B3EAC
     nop
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addu $v0, $t0, $a3
    swc2 $22, 0x0($v0)
    j .L800B3EB4
     addiu $t1, $t1, 0xC
.L800B3EAC:
    sw $v1, 0x4($t1)
    addiu $t1, $t1, 0xC
.L800B3EB4:
    addiu $a3, $a3, 0xC
    addiu $a0, $a0, 0x1
    sltiu $v0, $a0, 0x3
    bne $v0, $zero, .L800B3E3C
     addiu $a1, $a1, 0x4
    j .L800B3FC0
     sb $t6, 0x0($s1)
.L800B3ED0:
    lui $a1, 0x5555
    ori $a1, $a1, 0x5556
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 2
    addu $v1, $v1, $t5
    srl $a0, $a2, 6
    andi $a0, $a0, 0x3FC
    addu $a0, $a0, $t5
    srl $v0, $a2, 14
    andi $v0, $v0, 0x3FC
    addu $v0, $v0, $t5
    lw $v1, 0x0($v1)
    lw $a0, 0x0($a0)
    lw $v0, 0x0($v0)
    addu $v1, $v1, $a0
    addu $v1, $v1, $v0
    mult $v1, $a1
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800B3F98
     addu $a0, $zero, $zero
    ori $a2, $zero, 0x4
    addu $a1, $t2, $zero
.L800B3F34:
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    lw $v1, 0x4($a1)
    nop
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addu $v0, $t0, $a2
    swc2 $22, 0x0($v0)
    addiu $a2, $a2, 0xC
    addiu $a0, $a0, 0x1
    sltiu $v0, $a0, 0x3
    bne $v0, $zero, .L800B3F34
     addiu $a1, $a1, 0x4
    j .L800B3FC0
     sb $t6, 0x0($s1)
.L800B3F98:
    addu $a1, $t2, $zero
    addu $v1, $t0, $zero
.L800B3FA0:
    lw $v0, 0x4($a1)
    addiu $a1, $a1, 0x4
    addiu $a0, $a0, 0x1
    sw $v0, 0x4($v1)
    sltiu $v0, $a0, 0x3
    bne $v0, $zero, .L800B3FA0
     addiu $v1, $v1, 0xC
    sb $t6, 0x0($s1)
.L800B3FC0:
    addiu $t3, $t3, 0x1
    addiu $s1, $s1, 0x28
    addiu $t0, $t0, 0x28
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B3E0C
     addiu $t2, $t2, 0x14
.L800B3FD8:
    srl $v0, $s3, 16
    andi $t7, $v0, 0xFF
    beq $t7, $zero, .L800B40F4
     addu $t3, $zero, $zero
    sll $v0, $s4, 16
    sra $t1, $v0, 16
    addiu $a3, $t2, 0x4
    addiu $a1, $t0, 0x7
.L800B3FF8:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B40D8
     nop
    lw $a2, 0x0($t2)
    lbu $t6, 0x0($a1)
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 2
    addu $v1, $v1, $t5
    srl $v0, $a2, 6
    andi $v0, $v0, 0x3FC
    addu $v0, $v0, $t5
    lw $a0, 0x0($v1)
    srl $v1, $a2, 14
    andi $v1, $v1, 0x3FC
    addu $v1, $v1, $t5
    lw $v0, 0x0($v0)
    lw $v1, 0x0($v1)
    addu $a0, $a0, $v0
    srl $v0, $a2, 24
    sll $v0, $v0, 2
    addu $v0, $v0, $t5
    lw $v0, 0x0($v0)
    addu $a0, $a0, $v1
    addu $v0, $a0, $v0
    bgez $v0, .L800B406C
     nop
    addiu $v0, $v0, 0x3
.L800B406C:
    sra $v0, $v0, 2
    slt $v0, $v0, $t1
    beq $v0, $zero, .L800B40C8
     nop
    lw $v1, 0x0($a3)
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $22, 0x0($v0)
    j .L800B40D8
     sb $t6, 0x0($a1)
.L800B40C8:
    lw $v0, 0x0($a3)
    nop
    sw $v0, -0x3($a1)
    sb $t6, 0x0($a1)
.L800B40D8:
    addiu $t3, $t3, 0x1
    addiu $a1, $a1, 0x28
    addiu $t0, $t0, 0x28
    addiu $a3, $a3, 0xC
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B3FF8
     addiu $t2, $t2, 0xC
.L800B40F4:
    srl $t7, $s3, 24
    beq $t7, $zero, .L800B41FC
     addu $t3, $zero, $zero
    sll $v0, $s4, 16
    sra $s1, $v0, 16
    addiu $t1, $t2, 0x4
    addiu $a3, $t0, 0x7
.L800B4110:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B41E0
     lui $a1, 0x5555
    lw $a2, 0x0($t2)
    ori $a1, $a1, 0x5556
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 2
    addu $v1, $v1, $t5
    srl $a0, $a2, 6
    andi $a0, $a0, 0x3FC
    addu $a0, $a0, $t5
    srl $v0, $a2, 14
    andi $v0, $v0, 0x3FC
    addu $v0, $v0, $t5
    lw $v1, 0x0($v1)
    lw $a0, 0x0($a0)
    lw $v0, 0x0($v0)
    addu $v1, $v1, $a0
    addu $v1, $v1, $v0
    mult $v1, $a1
    lbu $t6, 0x0($a3)
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    slt $v0, $v0, $s1
    beq $v0, $zero, .L800B41D0
     nop
    lw $v1, 0x0($t1)
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $22, 0x0($v0)
    j .L800B41E0
     sb $t6, 0x0($a3)
.L800B41D0:
    lw $v0, 0x0($t1)
    nop
    sw $v0, -0x3($a3)
    sb $t6, 0x0($a3)
.L800B41E0:
    addiu $t3, $t3, 0x1
    addiu $a3, $a3, 0x20
    addiu $t0, $t0, 0x20
    addiu $t1, $t1, 0xC
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B4110
     addiu $t2, $t2, 0xC
.L800B41FC:
    lw $s3, 0x8($s6)
    nop
    andi $t7, $s3, 0xFF
    beq $t7, $zero, .L800B430C
     addu $t3, $zero, $zero
    sll $v0, $s4, 16
    sra $s1, $v0, 16
    addiu $t1, $t2, 0x4
    addiu $a3, $t0, 0x7
.L800B4220:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B42F0
     lui $a1, 0x5555
    lw $a2, 0x0($t2)
    ori $a1, $a1, 0x5556
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 2
    addu $v1, $v1, $t5
    srl $a0, $a2, 6
    andi $a0, $a0, 0x3FC
    addu $a0, $a0, $t5
    srl $v0, $a2, 14
    andi $v0, $v0, 0x3FC
    addu $v0, $v0, $t5
    lw $v1, 0x0($v1)
    lw $a0, 0x0($a0)
    lw $v0, 0x0($v0)
    addu $v1, $v1, $a0
    addu $v1, $v1, $v0
    mult $v1, $a1
    lbu $t6, 0x0($a3)
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    slt $v0, $v0, $s1
    beq $v0, $zero, .L800B42E0
     nop
    lw $v1, 0x0($t1)
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $22, 0x0($v0)
    j .L800B42F0
     sb $t6, 0x0($a3)
.L800B42E0:
    lw $v0, 0x0($t1)
    nop
    sw $v0, -0x3($a3)
    sb $t6, 0x0($a3)
.L800B42F0:
    addiu $t3, $t3, 0x1
    addiu $a3, $a3, 0x14
    addiu $t0, $t0, 0x14
    addiu $t1, $t1, 0x8
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B4220
     addiu $t2, $t2, 0x8
.L800B430C:
    andi $v0, $s3, 0xFF00
    srl $t7, $v0, 8
    beq $t7, $zero, .L800B4428
     addu $t3, $zero, $zero
    sll $v0, $s4, 16
    sra $t1, $v0, 16
    addiu $a3, $t2, 0x4
    addiu $a1, $t0, 0x7
.L800B432C:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B440C
     nop
    lw $a2, 0x0($t2)
    lbu $t6, 0x0($a1)
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 2
    addu $v1, $v1, $t5
    srl $v0, $a2, 6
    andi $v0, $v0, 0x3FC
    addu $v0, $v0, $t5
    lw $a0, 0x0($v1)
    srl $v1, $a2, 14
    andi $v1, $v1, 0x3FC
    addu $v1, $v1, $t5
    lw $v0, 0x0($v0)
    lw $v1, 0x0($v1)
    addu $a0, $a0, $v0
    srl $v0, $a2, 24
    sll $v0, $v0, 2
    addu $v0, $v0, $t5
    lw $v0, 0x0($v0)
    addu $a0, $a0, $v1
    addu $v0, $a0, $v0
    bgez $v0, .L800B43A0
     nop
    addiu $v0, $v0, 0x3
.L800B43A0:
    sra $v0, $v0, 2
    slt $v0, $v0, $t1
    beq $v0, $zero, .L800B43FC
     nop
    lw $v1, 0x0($a3)
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $22, 0x0($v0)
    j .L800B440C
     sb $t6, 0x0($a1)
.L800B43FC:
    lw $v0, 0x0($a3)
    nop
    sw $v0, -0x3($a1)
    sb $t6, 0x0($a1)
.L800B440C:
    addiu $t3, $t3, 0x1
    addiu $a1, $a1, 0x18
    addiu $t0, $t0, 0x18
    addiu $a3, $a3, 0x8
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B432C
     addiu $t2, $t2, 0x8
.L800B4428:
    srl $v0, $s3, 16
    andi $t7, $v0, 0xFF
    beq $t7, $zero, .L800B45F8
     addu $t3, $zero, $zero
    sll $v0, $s4, 16
    sra $s2, $v0, 16
    addiu $s1, $t0, 0x7
.L800B4444:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B45E0
     andi $v0, $s5, 0x1
    lw $a2, 0x0($t2)
    lbu $t6, 0x0($s1)
    beq $v0, $zero, .L800B4500
     addu $a0, $zero, $zero
    addu $t1, $t0, $zero
    addu $a1, $t2, $zero
    lw $v1, 0x4($a1)
.L800B4474:
    andi $v0, $a2, 0xFF
    sll $v0, $v0, 2
    addu $v0, $v0, $t5
    lw $v0, 0x0($v0)
    nop
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800B44DC
     addiu $a1, $a1, 0x4
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    addiu $a0, $a0, 0x1
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    lw $v1, 0x4($a1)
    swc2 $22, 0x4($t1)
    j .L800B44EC
     addiu $t1, $t1, 0x8
.L800B44DC:
    sw $v1, 0x4($t1)
    addiu $t1, $t1, 0x8
    addiu $a0, $a0, 0x1
    lw $v1, 0x4($a1)
.L800B44EC:
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800B4474
     srl $a2, $a2, 8
    j .L800B45E0
     sb $t6, 0x0($s1)
.L800B4500:
    lui $a1, 0x5555
    ori $a1, $a1, 0x5556
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 2
    addu $v1, $v1, $t5
    srl $a0, $a2, 6
    andi $a0, $a0, 0x3FC
    addu $a0, $a0, $t5
    srl $v0, $a2, 14
    andi $v0, $v0, 0x3FC
    addu $v0, $v0, $t5
    lw $v1, 0x0($v1)
    lw $a0, 0x0($a0)
    lw $v0, 0x0($v0)
    addu $v1, $v1, $a0
    addu $v1, $v1, $v0
    mult $v1, $a1
    sra $v1, $v1, 31
    mfhi $v0
    addiu $a2, $t0, 0x4
    addu $a0, $t2, $zero
    subu $v0, $v0, $v1
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800B45BC
     addu $a1, $zero, $zero
    lw $v1, 0x4($a0)
.L800B4568:
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, 0x4
    .word 0x4BA0003E         # cop2 0x1A0003E
    lw $v1, 0x4($a0)
    swc2 $22, 0x0($a2)
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800B4568
     addiu $a2, $a2, 0x8
    j .L800B45E0
     sb $t6, 0x0($s1)
.L800B45BC:
    addu $v1, $t0, $zero
.L800B45C0:
    lw $v0, 0x4($a0)
    addiu $a0, $a0, 0x4
    addiu $a1, $a1, 0x1
    sw $v0, 0x4($v1)
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800B45C0
     addiu $v1, $v1, 0x8
    sb $t6, 0x0($s1)
.L800B45E0:
    addiu $t3, $t3, 0x1
    addiu $s1, $s1, 0x1C
    addiu $t0, $t0, 0x1C
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B4444
     addiu $t2, $t2, 0x10
.L800B45F8:
    srl $t7, $s3, 24
    beq $t7, $zero, .L800B47E0
     addu $t3, $zero, $zero
    sll $v0, $s4, 16
    sra $s2, $v0, 16
    addiu $s1, $t0, 0x7
.L800B4610:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B47C8
     andi $v0, $s5, 0x1
    lw $a2, 0x0($t2)
    lbu $t6, 0x0($s1)
    beq $v0, $zero, .L800B46D0
     addu $a0, $zero, $zero
    addu $t1, $t0, $zero
    addu $a1, $t2, $zero
    lw $v1, 0x4($a1)
.L800B4640:
    andi $v0, $a2, 0xFF
    sll $v0, $v0, 2
    addu $v0, $v0, $t5
    lw $v0, 0x0($v0)
    nop
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800B46A8
     nop
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x4
    .word 0x4BA0003E         # cop2 0x1A0003E
    lw $v1, 0x4($a1)
    swc2 $22, 0x4($t1)
    j .L800B46BC
     addiu $t1, $t1, 0x8
.L800B46A8:
    sw $v1, 0x4($t1)
    addiu $t1, $t1, 0x8
    addiu $a1, $a1, 0x4
    addiu $a0, $a0, 0x1
    lw $v1, 0x4($a1)
.L800B46BC:
    slti $v0, $a0, 0x4
    bne $v0, $zero, .L800B4640
     srl $a2, $a2, 8
    j .L800B47C8
     sb $t6, 0x0($s1)
.L800B46D0:
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 2
    addu $v1, $v1, $t5
    srl $v0, $a2, 6
    andi $v0, $v0, 0x3FC
    addu $v0, $v0, $t5
    lw $a0, 0x0($v1)
    srl $v1, $a2, 14
    andi $v1, $v1, 0x3FC
    addu $v1, $v1, $t5
    lw $v0, 0x0($v0)
    lw $v1, 0x0($v1)
    addu $a0, $a0, $v0
    srl $v0, $a2, 24
    sll $v0, $v0, 2
    addu $v0, $v0, $t5
    lw $v0, 0x0($v0)
    addu $a0, $a0, $v1
    addu $v0, $a0, $v0
    bgez $v0, .L800B4728
     nop
    addiu $v0, $v0, 0x3
.L800B4728:
    sra $v0, $v0, 2
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800B47A0
     addu $a1, $zero, $zero
    ori $a2, $zero, 0x4
    addu $a0, $t2, $zero
.L800B4740:
    lw $v1, 0x4($a0)
    mtc2 $s0, $25
    mtc2 $t9, $26
    mtc2 $t8, $27
    andi $t4, $v1, 0xFF
    mtc2 $t4, $9
    srl $t4, $v1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $v1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addu $v0, $t0, $a2
    swc2 $22, 0x0($v0)
    addiu $a2, $a2, 0x8
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L800B4740
     addiu $a0, $a0, 0x4
    j .L800B47C8
     sb $t6, 0x0($s1)
.L800B47A0:
    addu $a0, $t2, $zero
    addu $v1, $t0, $zero
.L800B47A8:
    lw $v0, 0x4($a0)
    addiu $a0, $a0, 0x4
    addiu $a1, $a1, 0x1
    sw $v0, 0x4($v1)
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L800B47A8
     addiu $v1, $v1, 0x8
    sb $t6, 0x0($s1)
.L800B47C8:
    addiu $t3, $t3, 0x1
    addiu $s1, $s1, 0x24
    addiu $t0, $t0, 0x24
    sltu $v0, $t3, $t7
    bne $v0, $zero, .L800B4610
     addiu $t2, $t2, 0x14
.L800B47E0:
    lw $s7, 0xAC($sp)
    lw $s6, 0xA8($sp)
    lw $s5, 0xA4($sp)
    lw $s4, 0xA0($sp)
    lw $s3, 0x9C($sp)
    lw $s2, 0x98($sp)
    lw $s1, 0x94($sp)
    lw $s0, 0x90($sp)
    addiu $sp, $sp, 0xB0
    jr $ra
     nop
