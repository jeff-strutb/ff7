# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800B29E0 ModelPartScale
# WHAT IT DOES: Makes one part of a model larger or smaller for good.
# HOW: Turns each point by a matrix that has only the scale in it. Bit 0 of the part's first word says that it is
#      done, so points that several models share are scaled once.
# Entry: the part, the scale, 4096 is one, not 0 to scale it even when it is done. Exit: nothing.
.section .text.ModelPartScale, "ax", @progbits
.globl ModelPartScale
ModelPartScale:
    addiu $sp, $sp, -0x8
    lui $a3, 0x1F80
    lw $v0, 0x18($a0)
    ori $a3, $a3, 0x20
    lw $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B2A0C
     lui $v1, %hi(D_1F80001C)
    beq $a2, $zero, .L800B2B2C
     nop
.L800B2A0C:
    sh $a1, %lo(D_1F800000)($v1)
    lui $at, %hi(D_1F800008)
    sh $a1, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F800010)
    sh $a1, %lo(D_1F800010)($at)
    lui $at, %hi(D_1F80001C)
    sw $zero, %lo(D_1F80001C)($at)
    lui $at, %hi(D_1F800018)
    sw $zero, %lo(D_1F800018)($at)
    lui $at, %hi(D_1F800014)
    sw $zero, %lo(D_1F800014)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F800006)
    sh $zero, %lo(D_1F800006)($at)
    lui $at, %hi(D_1F800004)
    sh $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800002)
    sh $zero, %lo(D_1F800002)($at)
    lw $t4, %lo(D_1F800000)($v1)
    lw $t5, %lo(D_1F800004)($v1)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, %lo(D_1F800008)($v1)
    lw $t5, %lo(D_1F80000C)($v1)
    lw $t6, %lo(D_1F800010)($v1)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, %lo(D_1F800014)($v1)
    lw $t5, %lo(D_1F800018)($v1)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, %lo(D_1F80001C)($v1)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addu $a1, $zero, $zero
    lw $v0, 0x18($a0)
    lbu $a2, 0x2($a0)
    nop
    beq $a2, $zero, .L800B2B14
     addiu $v0, $v0, 0x4
    addu $v1, $v0, $zero
.L800B2AC4:
    lwc2 $0, 0x0($v1)
    lwc2 $1, 0x4($v1)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    swc2 $25, 0x0($a3)
    swc2 $26, 0x4($a3)
    swc2 $27, 0x8($a3)
    lhu $v0, 0x0($a3)
    nop
    sh $v0, 0x0($v1)
    lhu $v0, 0x4($a3)
    nop
    sh $v0, 0x2($v1)
    lhu $v0, 0x8($a3)
    addiu $a1, $a1, 0x1
    sh $v0, 0x4($v1)
    sltu $v0, $a1, $a2
    bne $v0, $zero, .L800B2AC4
     addiu $v1, $v1, 0x8
.L800B2B14:
    lw $v1, 0x18($a0)
    nop
    lw $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x1
    sw $v0, 0x0($v1)
.L800B2B2C:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine highway 800B2B38 ModelAnimationScale
# WHAT IT DOES: Makes the moves of an animation larger or smaller for good.
# HOW: Scales every track of moves, then the moves that stay the same in all frames. The geometry processor takes
#      three values at a time, and the one or two that are left over one by one. The first word of the data says
#      that it is done.
# Entry: the animation, the scale, 4096 is one, not 0 to scale it even when it is done. Exit: nothing.
.section .text.ModelAnimationScale, "ax", @progbits
.globl ModelAnimationScale
ModelAnimationScale:
    addiu $sp, $sp, -0x18
    lui $a3, 0x1F80
    ori $a3, $a3, 0x8
    lw $v0, 0xC($a0)
    lui $v1, %hi(D_1F80001C)
    lw $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L800B2B64
     lui $t1, %hi(D_1F800004)
    beq $a2, $zero, .L800B2E4C
     nop
.L800B2B64:
    sh $a1, %lo(D_1F800000)($t1)
    sh $a1, 0x0($a3)
    lui $at, %hi(D_1F800010)
    sh $a1, %lo(D_1F800010)($at)
    lui $at, %hi(D_1F80001C)
    sw $zero, %lo(D_1F80001C)($at)
    lui $at, %hi(D_1F800018)
    sw $zero, %lo(D_1F800018)($at)
    lui $at, %hi(D_1F800014)
    sw $zero, %lo(D_1F800014)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F800006)
    sh $zero, %lo(D_1F800006)($at)
    lui $at, %hi(D_1F800004)
    sh $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800002)
    sh $zero, %lo(D_1F800002)($at)
    lw $t4, %lo(D_1F800000)($v1)
    lw $t5, %lo(D_1F800004)($v1)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, %lo(D_1F800008)($v1)
    lw $t5, %lo(D_1F80000C)($v1)
    lw $t6, %lo(D_1F800010)($v1)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, %lo(D_1F800014)($v1)
    lw $t5, %lo(D_1F800018)($v1)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, %lo(D_1F80001C)($v1)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lbu $t5, 0x3($a0)
    lhu $t2, 0x0($a0)
    beq $t5, $zero, .L800B2D24
     addu $a2, $zero, $zero
    lui $v0, 0xAAAA
    ori $v0, $v0, 0xAAAB
    multu $t2, $v0
    addu $t4, $zero, $zero
    mfhi $v0
    srl $t0, $v0, 1
.L800B2C24:
    lhu $v0, 0x6($a0)
    lw $v1, 0xC($a0)
    addu $a1, $zero, $zero
    addu $v0, $v0, $v1
    sll $v1, $t4, 1
    beq $t0, $zero, .L800B2CB8
     addu $t3, $v0, $v1
    addu $v1, $t3, $zero
.L800B2C44:
    lhu $v0, 0x0($v1)
    nop
    sh $v0, %lo(D_1F800000)($t1)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, %lo(D_1F800002)($t1)
    lhu $v0, 0x4($v1)
    nop
    sh $v0, %lo(D_1F800004)($t1)
    lwc2 $0, %lo(D_1F800000)($t1)
    lwc2 $1, %lo(D_1F800004)($t1)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    swc2 $25, 0x0($a3)
    swc2 $26, 0x4($a3)
    swc2 $27, 0x8($a3)
    lhu $v0, 0x0($a3)
    nop
    sh $v0, 0x0($v1)
    lhu $v0, 0x4($a3)
    nop
    sh $v0, 0x2($v1)
    lhu $v0, 0x8($a3)
    addiu $a1, $a1, 0x1
    sh $v0, 0x4($v1)
    sltu $v0, $a1, $t0
    bne $v0, $zero, .L800B2C44
     addiu $v1, $v1, 0x6
.L800B2CB8:
    sll $v0, $t0, 1
    addu $a1, $v0, $t0
    sltu $v0, $a1, $t2
    beq $v0, $zero, .L800B2D14
     sll $v0, $a1, 1
    addu $v1, $v0, $t3
.L800B2CD0:
    lhu $v0, 0x0($v1)
    nop
    sh $v0, %lo(D_1F800000)($t1)
    lwc2 $0, %lo(D_1F800000)($t1)
    lwc2 $1, %lo(D_1F800004)($t1)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    swc2 $25, 0x0($a3)
    swc2 $26, 0x4($a3)
    swc2 $27, 0x8($a3)
    lhu $v0, 0x0($a3)
    addiu $a1, $a1, 0x1
    sh $v0, 0x0($v1)
    sltu $v0, $a1, $t2
    bne $v0, $zero, .L800B2CD0
     addiu $v1, $v1, 0x2
.L800B2D14:
    addiu $a2, $a2, 0x1
    sltu $v0, $a2, $t5
    bne $v0, $zero, .L800B2C24
     addu $t4, $t4, $t2
.L800B2D24:
    lbu $t5, 0x4($a0)
    lui $v0, 0xAAAA
    ori $v0, $v0, 0xAAAB
    multu $t5, $v0
    mfhi $v0
    srl $t0, $v0, 1
    beq $t0, $zero, .L800B2DD0
     addu $a2, $zero, $zero
    addu $a1, $zero, $zero
.L800B2D48:
    lhu $v1, 0x8($a0)
    lw $v0, 0xC($a0)
    nop
    addu $v1, $v1, $v0
    addu $v1, $v1, $a1
    lhu $v0, 0x0($v1)
    nop
    sh $v0, %lo(D_1F800000)($t1)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, %lo(D_1F800002)($t1)
    lhu $v0, 0x4($v1)
    nop
    sh $v0, %lo(D_1F800004)($t1)
    lwc2 $0, %lo(D_1F800000)($t1)
    lwc2 $1, %lo(D_1F800004)($t1)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    swc2 $25, 0x0($a3)
    swc2 $26, 0x4($a3)
    swc2 $27, 0x8($a3)
    lhu $v0, 0x0($a3)
    nop
    sh $v0, 0x0($v1)
    lhu $v0, 0x4($a3)
    nop
    sh $v0, 0x2($v1)
    lhu $v0, 0x8($a3)
    addiu $a2, $a2, 0x1
    sh $v0, 0x4($v1)
    sltu $v0, $a2, $t0
    bne $v0, $zero, .L800B2D48
     addiu $a1, $a1, 0x6
.L800B2DD0:
    sll $v0, $t0, 1
    addu $a2, $v0, $t0
    sltu $v0, $a2, $t5
    beq $v0, $zero, .L800B2E40
     nop
.L800B2DE4:
    lhu $v1, 0x8($a0)
    lw $v0, 0xC($a0)
    nop
    addu $v1, $v1, $v0
    sll $v0, $a2, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    sh $v0, %lo(D_1F800000)($t1)
    lwc2 $0, %lo(D_1F800000)($t1)
    lwc2 $1, %lo(D_1F800004)($t1)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    swc2 $25, 0x0($a3)
    swc2 $26, 0x4($a3)
    swc2 $27, 0x8($a3)
    lhu $v0, 0x0($a3)
    addiu $a2, $a2, 0x1
    sh $v0, 0x0($v1)
    sltu $v0, $a2, $t5
    bne $v0, $zero, .L800B2DE4
     nop
.L800B2E40:
    lw $v1, 0xC($a0)
    ori $v0, $zero, 0x1
    sw $v0, 0x0($v1)
.L800B2E4C:
    addiu $sp, $sp, 0x18
    jr $ra
     nop
