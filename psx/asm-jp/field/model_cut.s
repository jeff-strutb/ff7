# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800B5EA0 ModelCutAtPlane
# WHAT IT DOES: Effect 12: draws a model cut off at a plane.
# HOW: Set up, it finds a point where the plane meets one of the axes, and the matrix that turns the way the plane
#      faces to straight up: a turn about the axis that stands on both, by the angle between them. Then every call
#      gives each part two matrices, one from its bone onto the plane, one from there back into the view, and draws
#      it with them. The parts are put off, so that the model is not drawn a second time.
# Entry: the model, the effect's bytes: 0 and the model's number, then the way the plane faces and its distance as
#        four shorts; or 1 and the number. The first matrix of the model holds the view. Exit: 1 when it is set up, 0
#        while it runs.
.section .text.ModelCutAtPlane, "ax", @progbits
.globl ModelCutAtPlane
ModelCutAtPlane:
    addiu $sp, $sp, -0x98
    sw $ra, 0x94($sp)
    sw $fp, 0x90($sp)
    sw $s7, 0x8C($sp)
    sw $s6, 0x88($sp)
    sw $s5, 0x84($sp)
    sw $s4, 0x80($sp)
    sw $s3, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    sw $s0, 0x70($sp)
    sw $a0, 0x10($sp)
    lbu $v0, 0x1($a1)
    lbu $a0, 0x0($a1)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(D_800D5ADC)
    addiu $v0, $v0, %lo(D_800D5ADC)
    beq $a0, $zero, .L800B5F08
     addu $s0, $v1, $v0
    ori $v0, $zero, 0x1
    beq $a0, $v0, .L800B653C
     lui $t7, 0x1F80
    j .L800B6CD8
     nop
.L800B5F08:
    lui $s2, 0x1F80
    ori $s2, $s2, 0x208
    lui $s3, 0x1F80
    ori $s3, $s3, 0x210
    lui $s1, 0x1F80
    ori $s1, $s1, 0x218
    lui $a0, 0x1F80
    ori $a0, $a0, 0x200
    lbu $v0, 0x3($a1)
    lbu $v1, 0x2($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x0($s0)
    lbu $v0, 0x5($a1)
    lbu $v1, 0x4($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x2($s0)
    lbu $v0, 0x7($a1)
    lbu $v1, 0x6($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x4($s0)
    lbu $v1, 0x9($a1)
    lbu $v0, 0x8($a1)
    lhu $a1, 0x0($s0)
    sll $v1, $v1, 8
    or $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lui $at, %hi(D_1F800200)
    sh $a1, %lo(D_1F800200)($at)
    lhu $v0, 0x2($s0)
    lui $a1, 0x1F80
    lui $at, %hi(D_1F800202)
    sh $v0, %lo(D_1F800202)($at)
    lhu $v0, 0x4($s0)
    lui $at, %hi(D_1F800206)
    sh $zero, %lo(D_1F800206)($at)
    lui $at, %hi(D_1F800204)
    sh $v0, %lo(D_1F800204)($at)
    jal func_80039EF0
     ori $a1, $a1, 0x208
    lhu $v0, 0x0($s2)
    lui $s5, 0x1F80
    sh $v0, 0x8($s0)
    lui $v0, %hi(D_1F80020A)
    lhu $v0, %lo(D_1F80020A)($v0)
    ori $s5, $s5, 0x220
    sh $v0, 0xA($s0)
    lui $v0, %hi(D_1F80020C)
    lhu $v0, %lo(D_1F80020C)($v0)
    lui $s4, 0x1F80
    sh $v0, 0xC($s0)
    lui $v1, %hi(D_1F80020C)
    lh $v1, %lo(D_1F80020C)($v1)
    nop
    beq $v1, $zero, .L800B6048
     ori $s4, $s4, 0x228
    lui $at, %hi(D_1F800212)
    sh $zero, %lo(D_1F800212)($at)
    sh $zero, 0x0($s3)
    lh $v0, 0x6($s0)
    nop
    sll $v0, $v0, 12
    div $zero, $v0, $v1
    bne $v1, $zero, .L800B6018
     nop
    break 7
.L800B6018:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800B6030
     lui $at, 0x8000
    bne $v0, $at, .L800B6030
     nop
    break 6
.L800B6030:
    mflo $v0
    nop
    lui $at, %hi(D_1F800214)
    sh $v0, %lo(D_1F800214)($at)
    j .L800B6114
     nop
.L800B6048:
    lui $v1, %hi(D_1F80020A)
    lh $v1, %lo(D_1F80020A)($v1)
    nop
    beq $v1, $zero, .L800B60B4
     nop
    lui $at, %hi(D_1F800214)
    sh $zero, %lo(D_1F800214)($at)
    sh $zero, 0x0($s3)
    lh $v0, 0x6($s0)
    nop
    sll $v0, $v0, 12
    div $zero, $v0, $v1
    bne $v1, $zero, .L800B6084
     nop
    break 7
.L800B6084:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800B609C
     lui $at, 0x8000
    bne $v0, $at, .L800B609C
     nop
    break 6
.L800B609C:
    mflo $v0
    nop
    lui $at, %hi(D_1F800212)
    sh $v0, %lo(D_1F800212)($at)
    j .L800B6114
     nop
.L800B60B4:
    lh $v1, 0x0($s2)
    nop
    beq $v1, $zero, .L800B6CD8
     ori $v0, $zero, 0x1
    lui $at, %hi(D_1F800214)
    sh $zero, %lo(D_1F800214)($at)
    lui $at, %hi(D_1F800212)
    sh $zero, %lo(D_1F800212)($at)
    lh $v0, 0x6($s0)
    nop
    sll $v0, $v0, 12
    div $zero, $v0, $v1
    bne $v1, $zero, .L800B60F0
     nop
    break 7
.L800B60F0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800B6108
     lui $at, 0x8000
    bne $v0, $at, .L800B6108
     nop
    break 6
.L800B6108:
    mflo $v0
    nop
    sh $v0, 0x0($s3)
.L800B6114:
    lhu $v0, 0x0($s3)
    nop
    sh $v0, 0xE($s0)
    lhu $v0, 0x2($s3)
    nop
    sh $v0, 0x10($s0)
    lhu $v0, 0x4($s3)
    nop
    sh $v0, 0x12($s0)
    sh $zero, 0x0($s1)
    lh $v1, 0x0($s2)
    lh $v0, 0x0($s1)
    nop
    mult $v1, $v0
    lhu $v0, 0x2($s2)
    sh $zero, 0x2($s1)
    sll $v0, $v0, 16
    sra $a2, $v0, 16
    lhu $v0, 0x2($s1)
    mflo $a0
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    mult $a2, $a1
    ori $s3, $zero, 0x1000
    sh $s3, 0x4($s1)
    lhu $v0, 0x4($s2)
    nop
    sll $v0, $v0, 16
    mflo $v1
    addu $a0, $a0, $v1
    sra $v1, $v0, 16
    sll $v0, $v1, 12
    addu $a0, $a0, $v0
    bgez $a0, .L800B61A4
     mult $a1, $v1
    addiu $a0, $a0, 0xFFF
.L800B61A4:
    sll $v1, $a2, 12
    mflo $v0
    subu $a1, $v1, $v0
    bgez $a1, .L800B61BC
     srl $s6, $a0, 12
    addiu $a1, $a1, 0xFFF
.L800B61BC:
    lhu $v0, 0x4($s2)
    lh $v1, 0x0($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    lhu $v0, 0x4($s1)
    lh $v1, 0x0($s2)
    mflo $a0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    sra $v0, $a1, 12
    sh $v0, 0x0($s5)
    mflo $v0
    subu $a1, $a0, $v0
    bgez $a1, .L800B6204
     nop
    addiu $a1, $a1, 0xFFF
.L800B6204:
    lhu $v0, 0x2($s1)
    lh $v1, 0x0($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    lhu $v0, 0x2($s2)
    lh $v1, 0x0($s1)
    mflo $a0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    sra $v0, $a1, 12
    sh $v0, 0x2($s5)
    mflo $v0
    subu $a0, $a0, $v0
    bgez $a0, .L800B624C
     nop
    addiu $a0, $a0, 0xFFF
.L800B624C:
    lh $v0, 0x0($s5)
    nop
    mult $v0, $v0
    lhu $v0, 0x2($s5)
    mflo $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sra $a0, $a0, 12
    mflo $a1
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $a0, 0x4($s5)
    addu $v1, $v1, $a1
    mflo $a0
    jal SquareRoot0
     addu $a0, $v1, $a0
    addu $a0, $s5, $zero
    addu $a1, $s4, $zero
    jal func_80039EF0
     addu $s1, $v0, $zero
    lh $v0, 0x0($s4)
    nop
    bne $v0, $zero, .L800B62FC
     nop
    lhu $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L800B62FC
     nop
    lhu $v0, 0x4($s4)
    nop
    bne $v0, $zero, .L800B62FC
     nop
    sh $s3, 0x14($s0)
    sh $zero, 0x16($s0)
    sh $zero, 0x18($s0)
    sh $zero, 0x1A($s0)
    sh $s3, 0x1C($s0)
    sh $zero, 0x1E($s0)
    sh $zero, 0x20($s0)
    sh $zero, 0x22($s0)
    j .L800B64F0
     sh $s3, 0x24($s0)
.L800B62FC:
    lh $a1, 0x0($s4)
    nop
    mult $a1, $a1
    lhu $a0, 0x2($s4)
    mflo $t2
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    mult $a0, $a0
    lhu $v1, 0x4($s4)
    mflo $t3
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mult $v1, $v1
    mflo $t6
    mult $a1, $a0
    mflo $a2
    mult $a1, $v1
    mflo $a3
    mult $a0, $v1
    mflo $t0
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    mult $a1, $v0
    mflo $t5
    mult $a0, $v0
    mflo $t4
    mult $v1, $v0
    lui $v0, 0x100
    subu $v1, $v0, $t2
    sll $v0, $s6, 16
    sra $a1, $v0, 16
    ori $v0, $zero, 0x1000
    mflo $t1
    bgez $v1, .L800B638C
     subu $a0, $v0, $a1
    addiu $v1, $v1, 0xFFF
.L800B638C:
    sra $v0, $v1, 12
    mult $a1, $v0
    mflo $v0
    addu $v0, $t2, $v0
    bgez $v0, .L800B63A8
     nop
    addiu $v0, $v0, 0xFFF
.L800B63A8:
    sra $v0, $v0, 12
    sh $v0, 0x14($s0)
    bgez $a2, .L800B63BC
     addu $v0, $a2, $zero
    addiu $v0, $a2, 0xFFF
.L800B63BC:
    sra $v0, $v0, 12
    mult $v0, $a0
    mflo $v1
    subu $v0, $v1, $t1
    bgez $v0, .L800B63D8
     nop
    addiu $v0, $v0, 0xFFF
.L800B63D8:
    sra $v0, $v0, 12
    sh $v0, 0x16($s0)
    bgez $a3, .L800B63EC
     addu $v0, $a3, $zero
    addiu $v0, $a3, 0xFFF
.L800B63EC:
    sra $v0, $v0, 12
    mult $v0, $a0
    mflo $t2
    addu $v0, $t2, $t4
    bgez $v0, .L800B6408
     nop
    addiu $v0, $v0, 0xFFF
.L800B6408:
    sra $v0, $v0, 12
    sh $v0, 0x18($s0)
    addu $v0, $v1, $t1
    bgez $v0, .L800B6420
     lui $a2, 0x100
    addiu $v0, $v0, 0xFFF
.L800B6420:
    sra $v0, $v0, 12
    sh $v0, 0x1A($s0)
    subu $v0, $a2, $t3
    bgez $v0, .L800B6438
     nop
    addiu $v0, $v0, 0xFFF
.L800B6438:
    sra $v0, $v0, 12
    mult $a1, $v0
    mflo $v0
    addu $v0, $t3, $v0
    bgez $v0, .L800B6454
     nop
    addiu $v0, $v0, 0xFFF
.L800B6454:
    sra $v0, $v0, 12
    sh $v0, 0x1C($s0)
    bgez $t0, .L800B6468
     addu $v0, $t0, $zero
    addiu $v0, $t0, 0xFFF
.L800B6468:
    sra $v0, $v0, 12
    mult $v0, $a0
    mflo $v1
    subu $v0, $v1, $t5
    bgez $v0, .L800B6484
     nop
    addiu $v0, $v0, 0xFFF
.L800B6484:
    sra $v0, $v0, 12
    sh $v0, 0x1E($s0)
    subu $v0, $t2, $t4
    bgez $v0, .L800B649C
     nop
    addiu $v0, $v0, 0xFFF
.L800B649C:
    sra $v0, $v0, 12
    sh $v0, 0x20($s0)
    addu $v0, $v1, $t5
    bgez $v0, .L800B64B4
     nop
    addiu $v0, $v0, 0xFFF
.L800B64B4:
    sra $v0, $v0, 12
    sh $v0, 0x22($s0)
    subu $v0, $a2, $t6
    bgez $v0, .L800B64CC
     nop
    addiu $v0, $v0, 0xFFF
.L800B64CC:
    sra $v0, $v0, 12
    mult $a1, $v0
    mflo $v0
    addu $v0, $t6, $v0
    bgez $v0, .L800B64E8
     nop
    addiu $v0, $v0, 0xFFF
.L800B64E8:
    sra $v0, $v0, 12
    sh $v0, 0x24($s0)
.L800B64F0:
    lw $t7, 0x10($sp)
    addu $a1, $zero, $zero
    lhu $v0, 0x18($t7)
    lw $v1, 0x1C($t7)
    lbu $a0, 0x3($t7)
    nop
    beq $a0, $zero, .L800B6CD4
     addu $v0, $v0, $v1
    addu $v1, $v0, $zero
.L800B6514:
    sb $zero, 0x0($v1)
    lw $t7, 0x10($sp)
    nop
    lbu $v0, 0x3($t7)
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $v0
    bne $v0, $zero, .L800B6514
     addiu $v1, $v1, 0x20
    j .L800B6CD8
     ori $v0, $zero, 0x1
.L800B653C:
    ori $t7, $t7, 0x200
    lui $s1, 0x1F80
    ori $s1, $s1, 0x208
    lui $s2, 0x1F80
    ori $s2, $s2, 0x228
    lui $s6, 0x1F80
    ori $s6, $s6, 0x248
    lui $fp, 0x1F80
    sw $t7, 0x28($sp)
    lw $t7, 0x10($sp)
    ori $fp, $fp, 0x268
    lhu $a0, 0x18($t7)
    lw $v1, 0x1C($t7)
    lw $s4, 0x20($t7)
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_1F800218)
    sh $v0, %lo(D_1F800218)($at)
    lui $at, %hi(D_1F800210)
    sh $v0, %lo(D_1F800210)($at)
    sh $v0, 0x0($s1)
    lui $at, %hi(D_1F800224)
    sw $zero, %lo(D_1F800224)($at)
    lui $at, %hi(D_1F800220)
    sw $zero, %lo(D_1F800220)($at)
    lui $at, %hi(D_1F80021C)
    sw $zero, %lo(D_1F80021C)($at)
    lui $at, %hi(D_1F800216)
    sh $zero, %lo(D_1F800216)($at)
    lui $at, %hi(D_1F800214)
    sh $zero, %lo(D_1F800214)($at)
    lui $at, %hi(D_1F800212)
    sh $zero, %lo(D_1F800212)($at)
    lui $at, %hi(D_1F80020E)
    sh $zero, %lo(D_1F80020E)($at)
    lui $at, %hi(D_1F80020C)
    sh $zero, %lo(D_1F80020C)($at)
    lui $at, %hi(D_1F80020A)
    sh $zero, %lo(D_1F80020A)($at)
    lui $at, %hi(D_1F800244)
    sw $zero, %lo(D_1F800244)($at)
    lui $at, %hi(D_1F800240)
    sw $zero, %lo(D_1F800240)($at)
    lui $at, %hi(D_1F80023C)
    sw $zero, %lo(D_1F80023C)($at)
    lui $at, %hi(D_1F800264)
    sw $zero, %lo(D_1F800264)($at)
    lui $at, %hi(D_1F800260)
    sw $zero, %lo(D_1F800260)($at)
    lui $at, %hi(D_1F80025C)
    sw $zero, %lo(D_1F80025C)($at)
    lhu $v0, 0x8($s0)
    lw $t7, 0x28($sp)
    lui $s5, 0x1F80
    sh $v0, 0x0($t7)
    lhu $v0, 0xA($s0)
    lw $t7, 0x10($sp)
    ori $s5, $s5, 0x288
    lui $at, %hi(D_1F800202)
    sh $v0, %lo(D_1F800202)($at)
    lhu $v0, 0xC($s0)
    addu $s7, $zero, $zero
    lui $at, %hi(D_1F800206)
    sh $zero, %lo(D_1F800206)($at)
    lui $at, %hi(D_1F800204)
    sh $v0, %lo(D_1F800204)($at)
    lbu $v0, 0x3($t7)
    nop
    beq $v0, $zero, .L800B6CCC
     addu $a0, $a0, $v1
    lui $t7, 0x1F80
    ori $t7, $t7, 0x26A
    sw $t7, 0x30($sp)
    lui $t7, 0x1F80
    ori $t7, $t7, 0x26C
    sw $t7, 0x38($sp)
    lui $t7, 0x1F80
    ori $t7, $t7, 0x27C
    sw $t7, 0x40($sp)
    lui $t7, 0x1F80
    ori $t7, $t7, 0x28A
    sw $t7, 0x48($sp)
    lui $t7, 0x1F80
    ori $t7, $t7, 0x28C
    sw $t7, 0x50($sp)
    lui $t7, 0x1F80
    ori $t7, $t7, 0x29C
    addu $s3, $a0, $zero
    sw $t7, 0x58($sp)
.L800B669C:
    lh $v0, 0xE($s0)
    nop
    subu $v0, $zero, $v0
    sw $v0, 0x14($s1)
    lh $v0, 0x10($s0)
    nop
    subu $v0, $zero, $v0
    sw $v0, 0x18($s1)
    lh $v0, 0x12($s0)
    nop
    subu $v0, $zero, $v0
    sw $v0, 0x1C($s1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0x0($s2)
    lhu $v0, 0x16($s0)
    nop
    sh $v0, 0x2($s2)
    lhu $v0, 0x18($s0)
    nop
    sh $v0, 0x4($s2)
    lhu $v0, 0x1A($s0)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x1C($s0)
    nop
    sh $v0, 0x8($s2)
    lhu $v0, 0x1E($s0)
    nop
    sh $v0, 0xA($s2)
    lhu $v0, 0x20($s0)
    nop
    sh $v0, 0xC($s2)
    lhu $v0, 0x22($s0)
    nop
    sh $v0, 0xE($s2)
    lhu $v0, 0x24($s0)
    nop
    sh $v0, 0x10($s2)
    lw $t4, 0x0($s1)
    lw $t5, 0x4($s1)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s1)
    lw $t5, 0xC($s1)
    lw $t6, 0x10($s1)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lbu $v0, 0x1($s3)
    nop
    sll $v0, $v0, 5
    addu $v0, $s4, $v0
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
    sh $t4, 0x0($fp)
    sh $t5, 0x6($fp)
    sh $t6, 0xC($fp)
    lbu $v0, 0x1($s3)
    nop
    sll $v0, $v0, 5
    addu $v0, $s4, $v0
    addiu $v0, $v0, 0x2
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lw $t7, 0x30($sp)
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($t7)
    sh $t5, 0x6($t7)
    sh $t6, 0xC($t7)
    lbu $v0, 0x1($s3)
    nop
    sll $v0, $v0, 5
    addu $v0, $s4, $v0
    addiu $v0, $v0, 0x4
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lw $t7, 0x38($sp)
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($t7)
    sh $t5, 0x6($t7)
    sh $t6, 0xC($t7)
    lw $t4, 0x14($s1)
    lw $t5, 0x18($s1)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s1)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lbu $v0, 0x1($s3)
    nop
    sll $v0, $v0, 5
    addu $v0, $s4, $v0
    addiu $v0, $v0, 0x14
    lhu $t5, 0x4($v0)
    lhu $t4, 0x0($v0)
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    mtc2 $t4, $0
    lwc2 $1, 0x8($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    lw $t7, 0x40($sp)
    nop
    swc2 $9, 0x0($t7)
    swc2 $10, 0x4($t7)
    swc2 $11, 0x8($t7)
    lw $t4, 0x0($s2)
    lw $t5, 0x4($s2)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s2)
    lw $t5, 0xC($s2)
    lw $t6, 0x10($s2)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lhu $t4, 0x0($fp)
    lhu $t5, 0x6($fp)
    lhu $t6, 0xC($fp)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($fp)
    sh $t5, 0x6($fp)
    sh $t6, 0xC($fp)
    lw $t7, 0x30($sp)
    nop
    lhu $t4, 0x0($t7)
    lhu $t5, 0x6($t7)
    lhu $t6, 0xC($t7)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($t7)
    sh $t5, 0x6($t7)
    sh $t6, 0xC($t7)
    lw $t7, 0x38($sp)
    nop
    lhu $t4, 0x0($t7)
    lhu $t5, 0x6($t7)
    lhu $t6, 0xC($t7)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($t7)
    sh $t5, 0x6($t7)
    sh $t6, 0xC($t7)
    lw $t4, 0x14($s2)
    lw $t5, 0x18($s2)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s2)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lw $t7, 0x40($sp)
    nop
    lhu $t5, 0x4($t7)
    lhu $t4, 0x0($t7)
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    mtc2 $t4, $0
    lwc2 $1, 0x8($t7)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    swc2 $9, 0x0($t7)
    swc2 $10, 0x4($t7)
    swc2 $11, 0x8($t7)
    lh $v0, 0xE($s0)
    nop
    sw $v0, 0x14($s1)
    lh $v0, 0x10($s0)
    addu $a0, $s2, $zero
    sw $v0, 0x18($s1)
    lh $v0, 0x12($s0)
    addu $a1, $s6, $zero
    jal TransposeMatrix
     sw $v0, 0x1C($s1)
    lw $t4, 0x0($s4)
    lw $t5, 0x4($s4)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s4)
    lw $t5, 0xC($s4)
    lw $t6, 0x10($s4)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lhu $t4, 0x0($s1)
    lhu $t5, 0x6($s1)
    lhu $t6, 0xC($s1)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($s5)
    sh $t5, 0x6($s5)
    sh $t6, 0xC($s5)
    addiu $v0, $s1, 0x2
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lw $t7, 0x48($sp)
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($t7)
    sh $t5, 0x6($t7)
    sh $t6, 0xC($t7)
    addiu $v0, $s1, 0x4
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lw $t7, 0x50($sp)
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($t7)
    sh $t5, 0x6($t7)
    sh $t6, 0xC($t7)
    lw $t4, 0x14($s4)
    lw $t5, 0x18($s4)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s4)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $v0, $s1, 0x14
    lhu $t5, 0x4($v0)
    lhu $t4, 0x0($v0)
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    mtc2 $t4, $0
    lwc2 $1, 0x8($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    lw $t7, 0x58($sp)
    nop
    swc2 $9, 0x0($t7)
    swc2 $10, 0x4($t7)
    swc2 $11, 0x8($t7)
    lw $t4, 0x0($s5)
    lw $t5, 0x4($s5)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s5)
    lw $t5, 0xC($s5)
    lw $t6, 0x10($s5)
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
    sh $t4, 0x0($s5)
    sh $t5, 0x6($s5)
    sh $t6, 0xC($s5)
    addiu $v0, $s6, 0x2
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lw $t7, 0x48($sp)
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($t7)
    sh $t5, 0x6($t7)
    sh $t6, 0xC($t7)
    addiu $v0, $s6, 0x4
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lw $t7, 0x50($sp)
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($t7)
    sh $t5, 0x6($t7)
    sh $t6, 0xC($t7)
    lw $t4, 0x14($s5)
    lw $t5, 0x18($s5)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s5)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $v0, $s6, 0x14
    lhu $t5, 0x4($v0)
    lhu $t4, 0x0($v0)
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    mtc2 $t4, $0
    lwc2 $1, 0x8($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    lw $t7, 0x58($sp)
    nop
    swc2 $9, 0x0($t7)
    swc2 $10, 0x4($t7)
    swc2 $11, 0x8($t7)
    addu $a0, $s3, $zero
    addu $a2, $fp, $zero
    lw $a1, 0x28($sp)
    jal ModelPartDrawCut
     addu $a3, $s5, $zero
    lw $t7, 0x10($sp)
    nop
    lbu $v0, 0x3($t7)
    addiu $s7, $s7, 0x1
    sltu $v0, $s7, $v0
    bne $v0, $zero, .L800B669C
     addiu $s3, $s3, 0x20
.L800B6CCC:
    j .L800B6CD8
     addu $v0, $zero, $zero
.L800B6CD4:
    ori $v0, $zero, 0x1
.L800B6CD8:
    lw $ra, 0x94($sp)
    lw $fp, 0x90($sp)
    lw $s7, 0x8C($sp)
    lw $s6, 0x88($sp)
    lw $s5, 0x84($sp)
    lw $s4, 0x80($sp)
    lw $s3, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine field 800B6D0C ModelPartDrawCut
# WHAT IT DOES: Draws one part of a model that is cut off at a plane.
# HOW: Turns every point so that the plane is the ground, and presses the points that lie beyond it onto it; where
#      the plane faces straight down, beyond is above. Then projects them and draws all polygons but those that show
#      their back and those whose points were all pressed. Quads without a texture are left out by their first three
#      points alone; the fourth is not looked at.
# Entry: the part, the way the plane faces, the matrix onto the plane and the one from there into the view; the
#        buffer in model_buffer, the ordering table in model_ot. Exit: nothing.
.section .text.ModelPartDrawCut, "ax", @progbits
.globl ModelPartDrawCut
ModelPartDrawCut:
    addiu $sp, $sp, -0x60
    sw $s0, 0x50($sp)
    lui $s0, %hi(model_ot)
    lw $s0, %lo(model_ot)($s0)
    sw $s3, 0x5C($sp)
    addu $s3, $a0, $zero
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    lw $t4, 0x0($a2)
    lw $t5, 0x4($a2)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($a2)
    lw $t5, 0xC($a2)
    lw $t6, 0x10($a2)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($a2)
    lw $t5, 0x18($a2)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($a2)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lw $v0, 0x18($s3)
    lbu $t9, 0x2($s3)
    addiu $t8, $v0, 0x4
    lh $v0, 0x0($a1)
    lui $t7, %hi(cut_points)
    lw $t7, %lo(cut_points)($t7)
    bne $v0, $zero, .L800B6DAC
     addu $a0, $zero, $zero
    lh $v0, 0x2($a1)
    nop
    bne $v0, $zero, .L800B6DAC
     addiu $v1, $zero, -0x1000
    lh $v0, 0x4($a1)
    nop
    xor $v0, $v0, $v1
    sltiu $a0, $v0, 0x1
.L800B6DAC:
    beq $t9, $zero, .L800B6E30
     addu $t1, $zero, $zero
    addu $v1, $t7, $zero
.L800B6DB8:
    lwc2 $0, 0x0($t8)
    lwc2 $1, 0x4($t8)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $t8, $t8, 0x8
    addiu $v0, $v1, 0x8
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($v0)
    sh $t5, 0x2($v0)
    sh $t6, 0x4($v0)
    beq $a0, $zero, .L800B6E0C
     nop
    lh $v0, 0xC($v1)
    nop
    blez $v0, .L800B6E20
     nop
    j .L800B6E20
     sh $zero, 0xC($v1)
.L800B6E0C:
    lh $v0, 0xC($v1)
    nop
    bgez $v0, .L800B6E20
     nop
    sh $zero, 0xC($v1)
.L800B6E20:
    addiu $t1, $t1, 0x1
    sltu $v0, $t1, $t9
    bne $v0, $zero, .L800B6DB8
     addiu $v1, $v1, 0x10
.L800B6E30:
    lw $t4, 0x0($a3)
    lw $t5, 0x4($a3)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($a3)
    lw $t5, 0xC($a3)
    lw $t6, 0x10($a3)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($a3)
    lw $t5, 0x18($a3)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($a3)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    beq $t9, $zero, .L800B6EB0
     addu $t1, $zero, $zero
    addu $v1, $t7, $zero
.L800B6E7C:
    addiu $v0, $v1, 0x8
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    swc2 $14, 0x0($v1)
    addiu $v0, $v1, 0x4
    swc2 $19, 0x0($v0)
    addiu $t1, $t1, 0x1
    sltu $v0, $t1, $t9
    bne $v0, $zero, .L800B6E7C
     addiu $v1, $v1, 0x10
.L800B6EB0:
    lui $v0, %hi(model_buffer)
    lbu $v0, %lo(model_buffer)($v0)
    lw $t0, 0x1C($s3)
    beq $v0, $zero, .L800B6ED0
     addu $t1, $zero, $zero
    lhu $v0, 0x16($s3)
    nop
    addu $t0, $t0, $v0
.L800B6ED0:
    lw $s2, 0x4($s3)
    nop
    andi $t9, $s2, 0xFF
    beq $t9, $zero, .L800B7068
     andi $v0, $s2, 0xFF00
    lui $s1, 0xFF00
    lui $t6, 0xFF
    ori $t6, $t6, 0xFFFF
    addiu $t4, $t0, 0x2C
.L800B6EF4:
    lw $v1, 0x0($t8)
    addu $t5, $t0, $zero
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 4
    addu $t3, $t7, $v0
    andi $v0, $v1, 0xFF00
    srl $v0, $v0, 4
    addu $t2, $t7, $v0
    srl $v0, $v1, 12
    andi $v0, $v0, 0xFF0
    addu $a3, $t7, $v0
    srl $v1, $v1, 24
    sll $v1, $v1, 4
    addu $a2, $t7, $v1
    lw $v0, 0x0($t3)
    lw $v1, 0x0($t2)
    lw $a0, 0x0($a3)
    lw $a1, 0x0($a2)
    mtc2 $v0, $12
    mtc2 $a0, $14
    mtc2 $v1, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    sw $v0, -0x24($t4)
    sw $v1, -0x18($t4)
    sw $a0, -0xC($t4)
    sw $a1, 0x0($t4)
    mfc2 $v0, $24
    nop
    blez $v0, .L800B6FB4
     nop
    lh $v0, 0xC($t3)
    nop
    bne $v0, $zero, .L800B6FC8
     nop
    lh $v0, 0xC($t2)
    nop
    bne $v0, $zero, .L800B6FC8
     nop
    lh $v0, 0xC($a3)
    nop
    bne $v0, $zero, .L800B6FC8
     nop
    lh $v0, 0xC($a2)
    nop
    bne $v0, $zero, .L800B6FC8
     nop
.L800B6FB4:
    lw $v0, 0x0($t0)
    nop
    and $v0, $v0, $s1
    j .L800B704C
     sw $v0, 0x0($t0)
.L800B6FC8:
    lw $v0, 0x4($t3)
    lw $v1, 0x4($t2)
    nop
    addu $v0, $v0, $v1
    lw $v1, 0x4($a3)
    lw $a0, 0x4($a2)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    srl $v0, $v0, 4
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $v1, 0x0($t5)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s1
    and $v0, $v0, $t6
    or $v1, $v1, $v0
    sw $v1, 0x0($t5)
    lw $v1, 0x4($t3)
    lw $v0, 0x4($t2)
    nop
    addu $v1, $v1, $v0
    lw $v0, 0x4($a3)
    lw $a0, 0x4($a2)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    srl $v1, $v1, 4
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    lw $v0, 0x0($v1)
    and $a0, $t5, $t6
    and $v0, $v0, $s1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L800B704C:
    addiu $t1, $t1, 0x1
    addiu $t4, $t4, 0x34
    addiu $t0, $t0, 0x34
    sltu $v0, $t1, $t9
    bne $v0, $zero, .L800B6EF4
     addiu $t8, $t8, 0x18
    andi $v0, $s2, 0xFF00
.L800B7068:
    srl $t9, $v0, 8
    beq $t9, $zero, .L800B71AC
     addu $t1, $zero, $zero
    lui $t5, 0xFF00
    lui $t4, 0xFF
    ori $t4, $t4, 0xFFFF
    addiu $t2, $t0, 0x20
.L800B7084:
    lw $v1, 0x0($t8)
    addu $t3, $t0, $zero
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 4
    addu $a3, $t7, $v0
    andi $v0, $v1, 0xFF00
    srl $v0, $v0, 4
    addu $a2, $t7, $v0
    srl $v1, $v1, 12
    andi $v1, $v1, 0xFF0
    addu $a1, $t7, $v1
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a2)
    lw $a0, 0x0($a1)
    mtc2 $v0, $12
    mtc2 $a0, $14
    mtc2 $v1, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    sw $v0, -0x18($t2)
    sw $v1, -0xC($t2)
    sw $a0, 0x0($t2)
    mfc2 $v0, $24
    nop
    blez $v0, .L800B7120
     nop
    lh $v0, 0xC($a3)
    nop
    bne $v0, $zero, .L800B7134
     nop
    lh $v0, 0xC($a2)
    nop
    bne $v0, $zero, .L800B7134
     nop
    lh $v0, 0xC($a1)
    nop
    bne $v0, $zero, .L800B7134
     nop
.L800B7120:
    lw $v0, 0x0($t0)
    nop
    and $v0, $v0, $t5
    j .L800B7194
     sw $v0, 0x0($t0)
.L800B7134:
    lw $a3, 0x4($a3)
    lw $a2, 0x4($a2)
    lw $a1, 0x4($a1)
    mtc2 $a3, $17
    mtc2 $a2, $18
    mtc2 $a1, $19
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    mfc2 $a0, $7
    nop
    sll $a0, $a0, 2
    addu $a0, $a0, $s0
    lw $v1, 0x0($t3)
    lw $v0, 0x0($a0)
    and $v1, $v1, $t5
    and $v0, $v0, $t4
    or $v1, $v1, $v0
    sw $v1, 0x0($t3)
    lw $v0, 0x0($a0)
    and $v1, $t3, $t4
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
.L800B7194:
    addiu $t1, $t1, 0x1
    addiu $t2, $t2, 0x28
    addiu $t0, $t0, 0x28
    sltu $v0, $t1, $t9
    bne $v0, $zero, .L800B7084
     addiu $t8, $t8, 0x14
.L800B71AC:
    srl $v0, $s2, 16
    andi $t9, $v0, 0xFF
    beq $t9, $zero, .L800B733C
     addu $t1, $zero, $zero
    lui $s1, 0xFF00
    lui $t6, 0xFF
    ori $t6, $t6, 0xFFFF
    addiu $t4, $t0, 0x20
.L800B71CC:
    lw $v1, 0x0($t8)
    addu $t5, $t0, $zero
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 4
    addu $t3, $t7, $v0
    andi $v0, $v1, 0xFF00
    srl $v0, $v0, 4
    addu $t2, $t7, $v0
    srl $v0, $v1, 12
    andi $v0, $v0, 0xFF0
    addu $a3, $t7, $v0
    srl $v1, $v1, 24
    sll $v1, $v1, 4
    addu $a2, $t7, $v1
    lw $v0, 0x0($t3)
    lw $v1, 0x0($t2)
    lw $a0, 0x0($a3)
    lw $a1, 0x0($a2)
    mtc2 $v0, $12
    mtc2 $a0, $14
    mtc2 $v1, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    sw $v0, -0x18($t4)
    sw $v1, -0x10($t4)
    sw $a0, -0x8($t4)
    sw $a1, 0x0($t4)
    mfc2 $v0, $24
    nop
    blez $v0, .L800B728C
     nop
    lh $v0, 0xC($t3)
    nop
    bne $v0, $zero, .L800B72A0
     nop
    lh $v0, 0xC($t2)
    nop
    bne $v0, $zero, .L800B72A0
     nop
    lh $v0, 0xC($a3)
    nop
    bne $v0, $zero, .L800B72A0
     nop
    lh $v0, 0xC($a2)
    nop
    bne $v0, $zero, .L800B72A0
     nop
.L800B728C:
    lw $v0, 0x0($t0)
    nop
    and $v0, $v0, $s1
    j .L800B7324
     sw $v0, 0x0($t0)
.L800B72A0:
    lw $v0, 0x4($t3)
    lw $v1, 0x4($t2)
    nop
    addu $v0, $v0, $v1
    lw $v1, 0x4($a3)
    lw $a0, 0x4($a2)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    srl $v0, $v0, 4
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $v1, 0x0($t5)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s1
    and $v0, $v0, $t6
    or $v1, $v1, $v0
    sw $v1, 0x0($t5)
    lw $v1, 0x4($t3)
    lw $v0, 0x4($t2)
    nop
    addu $v1, $v1, $v0
    lw $v0, 0x4($a3)
    lw $a0, 0x4($a2)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    srl $v1, $v1, 4
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    lw $v0, 0x0($v1)
    and $a0, $t5, $t6
    and $v0, $v0, $s1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L800B7324:
    addiu $t1, $t1, 0x1
    addiu $t4, $t4, 0x28
    addiu $t0, $t0, 0x28
    sltu $v0, $t1, $t9
    bne $v0, $zero, .L800B71CC
     addiu $t8, $t8, 0xC
.L800B733C:
    srl $t9, $s2, 24
    beq $t9, $zero, .L800B7480
     addu $t1, $zero, $zero
    lui $t5, 0xFF00
    lui $t4, 0xFF
    ori $t4, $t4, 0xFFFF
    addiu $t2, $t0, 0x18
.L800B7358:
    lw $v1, 0x0($t8)
    addu $t3, $t0, $zero
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 4
    addu $a3, $t7, $v0
    andi $v0, $v1, 0xFF00
    srl $v0, $v0, 4
    addu $a2, $t7, $v0
    srl $v1, $v1, 12
    andi $v1, $v1, 0xFF0
    addu $a1, $t7, $v1
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a2)
    lw $a0, 0x0($a1)
    mtc2 $v0, $12
    mtc2 $a0, $14
    mtc2 $v1, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    sw $v0, -0x10($t2)
    sw $v1, -0x8($t2)
    sw $a0, 0x0($t2)
    mfc2 $v0, $24
    nop
    blez $v0, .L800B73F4
     nop
    lh $v0, 0xC($a3)
    nop
    bne $v0, $zero, .L800B7408
     nop
    lh $v0, 0xC($a2)
    nop
    bne $v0, $zero, .L800B7408
     nop
    lh $v0, 0xC($a1)
    nop
    bne $v0, $zero, .L800B7408
     nop
.L800B73F4:
    lw $v0, 0x0($t0)
    nop
    and $v0, $v0, $t5
    j .L800B7468
     sw $v0, 0x0($t0)
.L800B7408:
    lw $a3, 0x4($a3)
    lw $a2, 0x4($a2)
    lw $a1, 0x4($a1)
    mtc2 $a3, $17
    mtc2 $a2, $18
    mtc2 $a1, $19
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    mfc2 $a0, $7
    nop
    sll $a0, $a0, 2
    addu $a0, $a0, $s0
    lw $v1, 0x0($t3)
    lw $v0, 0x0($a0)
    and $v1, $v1, $t5
    and $v0, $v0, $t4
    or $v1, $v1, $v0
    sw $v1, 0x0($t3)
    lw $v0, 0x0($a0)
    and $v1, $t3, $t4
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
.L800B7468:
    addiu $t1, $t1, 0x1
    addiu $t2, $t2, 0x20
    addiu $t0, $t0, 0x20
    sltu $v0, $t1, $t9
    bne $v0, $zero, .L800B7358
     addiu $t8, $t8, 0xC
.L800B7480:
    lw $s2, 0x8($s3)
    nop
    andi $t9, $s2, 0xFF
    beq $t9, $zero, .L800B75CC
     addu $t1, $zero, $zero
    lui $t5, 0xFF00
    lui $t4, 0xFF
    ori $t4, $t4, 0xFFFF
    addiu $t2, $t0, 0x10
.L800B74A4:
    lw $v1, 0x0($t8)
    addu $t3, $t0, $zero
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 4
    addu $a3, $t7, $v0
    andi $v0, $v1, 0xFF00
    srl $v0, $v0, 4
    addu $a2, $t7, $v0
    srl $v1, $v1, 12
    andi $v1, $v1, 0xFF0
    addu $a1, $t7, $v1
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a2)
    lw $a0, 0x0($a1)
    mtc2 $v0, $12
    mtc2 $a0, $14
    mtc2 $v1, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    sw $v0, -0x8($t2)
    sw $v1, -0x4($t2)
    sw $a0, 0x0($t2)
    mfc2 $v0, $24
    nop
    blez $v0, .L800B7540
     nop
    lh $v0, 0xC($a3)
    nop
    bne $v0, $zero, .L800B7554
     nop
    lh $v0, 0xC($a2)
    nop
    bne $v0, $zero, .L800B7554
     nop
    lh $v0, 0xC($a1)
    nop
    bne $v0, $zero, .L800B7554
     nop
.L800B7540:
    lw $v0, 0x0($t0)
    nop
    and $v0, $v0, $t5
    j .L800B75B4
     sw $v0, 0x0($t0)
.L800B7554:
    lw $a3, 0x4($a3)
    lw $a2, 0x4($a2)
    lw $a1, 0x4($a1)
    mtc2 $a3, $17
    mtc2 $a2, $18
    mtc2 $a1, $19
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    mfc2 $a0, $7
    nop
    sll $a0, $a0, 2
    addu $a0, $a0, $s0
    lw $v1, 0x0($t3)
    lw $v0, 0x0($a0)
    and $v1, $v1, $t5
    and $v0, $v0, $t4
    or $v1, $v1, $v0
    sw $v1, 0x0($t3)
    lw $v0, 0x0($a0)
    and $v1, $t3, $t4
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
.L800B75B4:
    addiu $t1, $t1, 0x1
    addiu $t2, $t2, 0x14
    addiu $t0, $t0, 0x14
    sltu $v0, $t1, $t9
    bne $v0, $zero, .L800B74A4
     addiu $t8, $t8, 0x8
.L800B75CC:
    andi $v0, $s2, 0xFF00
    srl $t9, $v0, 8
    beq $t9, $zero, .L800B774C
     addu $t1, $zero, $zero
    lui $s1, 0xFF00
    lui $t6, 0xFF
    ori $t6, $t6, 0xFFFF
    addiu $t4, $t0, 0x14
.L800B75EC:
    lw $v1, 0x0($t8)
    addu $t5, $t0, $zero
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 4
    addu $t2, $t7, $v0
    andi $v0, $v1, 0xFF00
    srl $v0, $v0, 4
    addu $a3, $t7, $v0
    srl $v0, $v1, 12
    andi $v0, $v0, 0xFF0
    addu $a2, $t7, $v0
    srl $v1, $v1, 24
    sll $v1, $v1, 4
    addu $t3, $t7, $v1
    lw $v0, 0x0($t2)
    lw $v1, 0x0($a3)
    lw $a0, 0x0($a2)
    lw $a1, 0x0($t3)
    mtc2 $v0, $12
    mtc2 $a0, $14
    mtc2 $v1, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    sw $v0, -0xC($t4)
    sw $v1, -0x8($t4)
    sw $a0, -0x4($t4)
    sw $a1, 0x0($t4)
    mfc2 $v0, $24
    nop
    blez $v0, .L800B769C
     nop
    lh $v0, 0xC($t2)
    nop
    bne $v0, $zero, .L800B76B0
     nop
    lh $v0, 0xC($a3)
    nop
    bne $v0, $zero, .L800B76B0
     nop
    lh $v0, 0xC($a2)
    nop
    bne $v0, $zero, .L800B76B0
     nop
.L800B769C:
    lw $v0, 0x0($t0)
    nop
    and $v0, $v0, $s1
    j .L800B7734
     sw $v0, 0x0($t0)
.L800B76B0:
    lw $v0, 0x4($t2)
    lw $v1, 0x4($a3)
    nop
    addu $v0, $v0, $v1
    lw $v1, 0x4($a2)
    lw $a0, 0x4($t3)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    srl $v0, $v0, 4
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $v1, 0x0($t5)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s1
    and $v0, $v0, $t6
    or $v1, $v1, $v0
    sw $v1, 0x0($t5)
    lw $v1, 0x4($t2)
    lw $v0, 0x4($a3)
    nop
    addu $v1, $v1, $v0
    lw $v0, 0x4($a2)
    lw $a0, 0x4($t3)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    srl $v1, $v1, 4
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    lw $v0, 0x0($v1)
    and $a0, $t5, $t6
    and $v0, $v0, $s1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L800B7734:
    addiu $t1, $t1, 0x1
    addiu $t4, $t4, 0x18
    addiu $t0, $t0, 0x18
    sltu $v0, $t1, $t9
    bne $v0, $zero, .L800B75EC
     addiu $t8, $t8, 0x8
.L800B774C:
    srl $v0, $s2, 16
    andi $t9, $v0, 0xFF
    beq $t9, $zero, .L800B7894
     addu $t1, $zero, $zero
    lui $t5, 0xFF00
    lui $t4, 0xFF
    ori $t4, $t4, 0xFFFF
    addiu $t2, $t0, 0x18
.L800B776C:
    lw $v1, 0x0($t8)
    addu $t3, $t0, $zero
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 4
    addu $a3, $t7, $v0
    andi $v0, $v1, 0xFF00
    srl $v0, $v0, 4
    addu $a2, $t7, $v0
    srl $v1, $v1, 12
    andi $v1, $v1, 0xFF0
    addu $a1, $t7, $v1
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a2)
    lw $a0, 0x0($a1)
    mtc2 $v0, $12
    mtc2 $a0, $14
    mtc2 $v1, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    sw $v0, -0x10($t2)
    sw $v1, -0x8($t2)
    sw $a0, 0x0($t2)
    mfc2 $v0, $24
    nop
    blez $v0, .L800B7808
     nop
    lh $v0, 0xC($a3)
    nop
    bne $v0, $zero, .L800B781C
     nop
    lh $v0, 0xC($a2)
    nop
    bne $v0, $zero, .L800B781C
     nop
    lh $v0, 0xC($a1)
    nop
    bne $v0, $zero, .L800B781C
     nop
.L800B7808:
    lw $v0, 0x0($t0)
    nop
    and $v0, $v0, $t5
    j .L800B787C
     sw $v0, 0x0($t0)
.L800B781C:
    lw $a3, 0x4($a3)
    lw $a2, 0x4($a2)
    lw $a1, 0x4($a1)
    mtc2 $a3, $17
    mtc2 $a2, $18
    mtc2 $a1, $19
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    mfc2 $a0, $7
    nop
    sll $a0, $a0, 2
    addu $a0, $a0, $s0
    lw $v1, 0x0($t3)
    lw $v0, 0x0($a0)
    and $v1, $v1, $t5
    and $v0, $v0, $t4
    or $v1, $v1, $v0
    sw $v1, 0x0($t3)
    lw $v0, 0x0($a0)
    and $v1, $t3, $t4
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
.L800B787C:
    addiu $t1, $t1, 0x1
    addiu $t2, $t2, 0x1C
    addiu $t0, $t0, 0x1C
    sltu $v0, $t1, $t9
    bne $v0, $zero, .L800B776C
     addiu $t8, $t8, 0x10
.L800B7894:
    srl $t9, $s2, 24
    beq $t9, $zero, .L800B7A10
     addu $t1, $zero, $zero
    lui $s1, 0xFF00
    lui $t6, 0xFF
    ori $t6, $t6, 0xFFFF
    addiu $t4, $t0, 0x20
.L800B78B0:
    lw $v1, 0x0($t8)
    addu $t5, $t0, $zero
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 4
    addu $t2, $t7, $v0
    andi $v0, $v1, 0xFF00
    srl $v0, $v0, 4
    addu $a3, $t7, $v0
    srl $v0, $v1, 12
    andi $v0, $v0, 0xFF0
    addu $a2, $t7, $v0
    srl $v1, $v1, 24
    sll $v1, $v1, 4
    addu $t3, $t7, $v1
    lw $v0, 0x0($t2)
    lw $v1, 0x0($a3)
    lw $a0, 0x0($a2)
    lw $a1, 0x0($t3)
    mtc2 $v0, $12
    mtc2 $a0, $14
    mtc2 $v1, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    sw $v0, -0x18($t4)
    sw $v1, -0x10($t4)
    sw $a0, -0x8($t4)
    sw $a1, 0x0($t4)
    mfc2 $v0, $24
    nop
    blez $v0, .L800B7960
     nop
    lh $v0, 0xC($t2)
    nop
    bne $v0, $zero, .L800B7974
     nop
    lh $v0, 0xC($a3)
    nop
    bne $v0, $zero, .L800B7974
     nop
    lh $v0, 0xC($a2)
    nop
    bne $v0, $zero, .L800B7974
     nop
.L800B7960:
    lw $v0, 0x0($t0)
    nop
    and $v0, $v0, $s1
    j .L800B79F8
     sw $v0, 0x0($t0)
.L800B7974:
    lw $v0, 0x4($t2)
    lw $v1, 0x4($a3)
    nop
    addu $v0, $v0, $v1
    lw $v1, 0x4($a2)
    lw $a0, 0x4($t3)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    srl $v0, $v0, 4
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $v1, 0x0($t5)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s1
    and $v0, $v0, $t6
    or $v1, $v1, $v0
    sw $v1, 0x0($t5)
    lw $v1, 0x4($t2)
    lw $v0, 0x4($a3)
    nop
    addu $v1, $v1, $v0
    lw $v0, 0x4($a2)
    lw $a0, 0x4($t3)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    srl $v1, $v1, 4
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    lw $v0, 0x0($v1)
    and $a0, $t5, $t6
    and $v0, $v0, $s1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L800B79F8:
    addiu $t1, $t1, 0x1
    addiu $t4, $t4, 0x24
    addiu $t0, $t0, 0x24
    sltu $v0, $t1, $t9
    bne $v0, $zero, .L800B78B0
     addiu $t8, $t8, 0x14
.L800B7A10:
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
