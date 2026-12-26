# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D8468 CopyPsxMatrix
# WHAT IT DOES: Copies a matrix. Nothing is known to call it.
# HOW: The nine parts of the turn column by column, then the place.
# Entry: where to, where from. Exit: the copy.
.section .text.CopyPsxMatrix, "ax", @progbits
.globl CopyPsxMatrix
CopyPsxMatrix:
    lhu $v0, 0x0($a1)
    nop
    sh $v0, 0x0($a0)
    lhu $v0, 0x6($a1)
    nop
    sh $v0, 0x6($a0)
    lhu $v0, 0xC($a1)
    nop
    sh $v0, 0xC($a0)
    lhu $v0, 0x2($a1)
    nop
    sh $v0, 0x2($a0)
    lhu $v0, 0x8($a1)
    nop
    sh $v0, 0x8($a0)
    lhu $v0, 0xE($a1)
    nop
    sh $v0, 0xE($a0)
    lhu $v0, 0x4($a1)
    nop
    sh $v0, 0x4($a0)
    lhu $v0, 0xA($a1)
    nop
    sh $v0, 0xA($a0)
    lhu $v0, 0x10($a1)
    nop
    sh $v0, 0x10($a0)
    lw $v0, 0x14($a1)
    nop
    sw $v0, 0x14($a0)
    lw $v0, 0x18($a1)
    nop
    sw $v0, 0x18($a0)
    lw $v0, 0x1C($a1)
    jr $ra
     sw $v0, 0x1C($a0)

# @routine battle 800D84F8 BuildTurnedCameraMatrix
# WHAT IT DOES: Builds the view from a place with a given turn. Nothing is known to call it.
# HOW: The turn becomes the matrix. The place, turned by it and taken with the other sign, is the matrix's place.
# Entry: the matrix to fill, the place, the turn. Exit: the matrix; the geometry processor keeps its turn.
.section .text.BuildTurnedCameraMatrix, "ax", @progbits
.globl BuildTurnedCameraMatrix
BuildTurnedCameraMatrix:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    addu $a0, $a2, $zero
    sw $ra, 0x18($sp)
    jal RotMatrix
     addu $a1, $s0, $zero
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
    addu $t4, $s1, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    addiu $v0, $s0, 0x14
    addu $t4, $v0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lw $v0, 0x14($s0)
    lw $v1, 0x1C($s0)
    subu $v0, $zero, $v0
    sw $v0, 0x14($s0)
    lw $v0, 0x18($s0)
    subu $v1, $zero, $v1
    sw $v1, 0x1C($s0)
    subu $v0, $zero, $v0
    sw $v0, 0x18($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D85B0 BuildCameraMatrix
# WHAT IT DOES: Builds the view from one place towards another.
# HOW: The way to the target gives the third row. Its outer product with the direction up gives the first row, and the
#      product of those two the second. When the depths of the way and of the direction up are equal, the way's is
#      made one larger. The eye, turned by the matrix and taken with the other sign, is the matrix's place.
# Entry: the matrix to fill, the eye, the target, the direction up. Exit: the matrix; the geometry processor keeps
#        its turn.
.section .text.BuildCameraMatrix, "ax", @progbits
.globl BuildCameraMatrix
BuildCameraMatrix:
    addiu $sp, $sp, -0x68
    sw $s2, 0x58($sp)
    addu $s2, $a0, $zero
    sw $s4, 0x60($sp)
    addu $s4, $a1, $zero
    sw $s0, 0x50($sp)
    addu $s0, $a3, $zero
    sw $ra, 0x64($sp)
    sw $s3, 0x5C($sp)
    sw $s1, 0x54($sp)
    lh $v0, 0x0($a2)
    lh $v1, 0x0($s4)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $v0, 0x2($a2)
    lh $v1, 0x2($s4)
    addiu $s3, $sp, 0x40
    subu $v0, $v0, $v1
    sw $v0, 0x14($sp)
    lh $v0, 0x4($a2)
    lh $v1, 0x4($s4)
    addu $a1, $s3, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x18($sp)
    lw $v1, 0x48($sp)
    lw $v0, 0x8($s0)
    nop
    bne $v1, $v0, .L800D8630
     addiu $v0, $v1, 0x1
    sw $v0, 0x48($sp)
.L800D8630:
    addu $t4, $s3, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    lw $t7, 0x8($t4)
    .word 0x48CE1000         # ctc2 $t6, $2
    .word 0x48CF2000         # ctc2 $t7, $4
    addu $t4, $s0, $zero
    lwc2 $11, 0x8($t4)
    lwc2 $9, 0x0($t4)
    lwc2 $10, 0x4($t4)
    nop
    nop
    .word 0x4B78000C         # cop2 0x178000C
    addiu $s0, $sp, 0x10
    addu $t4, $s0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    addu $a0, $s0, $zero
    addiu $s1, $sp, 0x20
    jal func_8003A08C
     addu $a1, $s1, $zero
    addu $t4, $s3, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    lw $t7, 0x8($t4)
    .word 0x48CE1000         # ctc2 $t6, $2
    .word 0x48CF2000         # ctc2 $t7, $4
    addu $t4, $s1, $zero
    lwc2 $11, 0x8($t4)
    lwc2 $9, 0x0($t4)
    lwc2 $10, 0x4($t4)
    nop
    nop
    .word 0x4B78000C         # cop2 0x178000C
    addu $t4, $s0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    addu $a0, $s0, $zero
    jal func_8003A08C
     addiu $a1, $sp, 0x30
    lw $v0, 0x20($sp)
    nop
    sh $v0, 0x0($s2)
    lw $v0, 0x24($sp)
    nop
    sh $v0, 0x2($s2)
    lw $v0, 0x28($sp)
    nop
    sh $v0, 0x4($s2)
    lw $v0, 0x30($sp)
    nop
    sh $v0, 0x6($s2)
    lw $v0, 0x34($sp)
    nop
    sh $v0, 0x8($s2)
    lw $v0, 0x38($sp)
    nop
    sh $v0, 0xA($s2)
    lw $v0, 0x40($sp)
    nop
    sh $v0, 0xC($s2)
    lw $v0, 0x44($sp)
    nop
    sh $v0, 0xE($s2)
    lw $v0, 0x48($sp)
    nop
    sh $v0, 0x10($s2)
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
    addu $t4, $s4, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    addiu $v0, $s2, 0x14
    addu $t4, $v0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lw $v0, 0x14($s2)
    lw $v1, 0x1C($s2)
    subu $v0, $zero, $v0
    sw $v0, 0x14($s2)
    lw $v0, 0x18($s2)
    subu $v1, $zero, $v1
    sw $v1, 0x1C($s2)
    subu $v0, $zero, $v0
    sw $v0, 0x18($s2)
    lw $ra, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine battle 800D87EC BuildLookAtMatrix
# WHAT IT DOES: Builds the matrix that turns a thing from one place towards another. Nothing is known to call it.
# HOW: As the routine before it, but the place keeps its sign.
# Entry: the matrix to fill, the first place, the second, the direction up. Exit: the matrix; the geometry processor
#        keeps its turn.
.section .text.BuildLookAtMatrix, "ax", @progbits
.globl BuildLookAtMatrix
BuildLookAtMatrix:
    addiu $sp, $sp, -0x68
    sw $s2, 0x58($sp)
    addu $s2, $a0, $zero
    sw $s4, 0x60($sp)
    addu $s4, $a1, $zero
    sw $s0, 0x50($sp)
    addu $s0, $a3, $zero
    sw $ra, 0x64($sp)
    sw $s3, 0x5C($sp)
    sw $s1, 0x54($sp)
    lh $v0, 0x0($a2)
    lh $v1, 0x0($s4)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $v0, 0x2($a2)
    lh $v1, 0x2($s4)
    addiu $s3, $sp, 0x40
    subu $v0, $v0, $v1
    sw $v0, 0x14($sp)
    lh $v0, 0x4($a2)
    lh $v1, 0x4($s4)
    addu $a1, $s3, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x18($sp)
    lw $v1, 0x48($sp)
    lw $v0, 0x8($s0)
    nop
    bne $v1, $v0, .L800D886C
     addiu $v0, $v1, 0x1
    sw $v0, 0x48($sp)
.L800D886C:
    addu $t4, $s3, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    lw $t7, 0x8($t4)
    .word 0x48CE1000         # ctc2 $t6, $2
    .word 0x48CF2000         # ctc2 $t7, $4
    addu $t4, $s0, $zero
    lwc2 $11, 0x8($t4)
    lwc2 $9, 0x0($t4)
    lwc2 $10, 0x4($t4)
    nop
    nop
    .word 0x4B78000C         # cop2 0x178000C
    addiu $s0, $sp, 0x10
    addu $t4, $s0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    addu $a0, $s0, $zero
    addiu $s1, $sp, 0x20
    jal func_8003A08C
     addu $a1, $s1, $zero
    addu $t4, $s3, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    lw $t7, 0x8($t4)
    .word 0x48CE1000         # ctc2 $t6, $2
    .word 0x48CF2000         # ctc2 $t7, $4
    addu $t4, $s1, $zero
    lwc2 $11, 0x8($t4)
    lwc2 $9, 0x0($t4)
    lwc2 $10, 0x4($t4)
    nop
    nop
    .word 0x4B78000C         # cop2 0x178000C
    addu $t4, $s0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    addu $a0, $s0, $zero
    jal func_8003A08C
     addiu $a1, $sp, 0x30
    lw $v0, 0x20($sp)
    nop
    sh $v0, 0x0($s2)
    lw $v0, 0x24($sp)
    nop
    sh $v0, 0x2($s2)
    lw $v0, 0x28($sp)
    nop
    sh $v0, 0x4($s2)
    lw $v0, 0x30($sp)
    nop
    sh $v0, 0x6($s2)
    lw $v0, 0x34($sp)
    nop
    sh $v0, 0x8($s2)
    lw $v0, 0x38($sp)
    nop
    sh $v0, 0xA($s2)
    lw $v0, 0x40($sp)
    nop
    sh $v0, 0xC($s2)
    lw $v0, 0x44($sp)
    nop
    sh $v0, 0xE($s2)
    lw $v0, 0x48($sp)
    nop
    sh $v0, 0x10($s2)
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
    addu $t4, $s4, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    addiu $v0, $s2, 0x14
    addu $t4, $v0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lw $ra, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine battle 800D8A04 ViewMatrixNothing
# WHAT IT DOES: Nothing. Nothing is known to call it.
# HOW: Empty.
# Entry: nothing. Exit: nothing.
.section .text.ViewMatrixNothing, "ax", @progbits
.globl ViewMatrixNothing
ViewMatrixNothing:
    jr $ra
     nop

# @routine battle 800D8A0C GetAbsoluteValue
# WHAT IT DOES: Gives the size of a number without its sign. Nothing is known to call it.
# HOW: Turns a number below 0 round.
# Entry: the number. Exit: its size.
.section .text.GetAbsoluteValue, "ax", @progbits
.globl GetAbsoluteValue
GetAbsoluteValue:
    addu $v0, $a0, $zero
    bgez $v0, .L800D8A1C
     nop
    subu $v0, $zero, $v0
.L800D8A1C:
    jr $ra
     nop

# @routine battle 800D8A24 ViewMatrixNothingToo
# WHAT IT DOES: Nothing. Nothing is known to call it.
# HOW: Empty.
# Entry: nothing. Exit: nothing.
.section .text.ViewMatrixNothingToo, "ax", @progbits
.globl ViewMatrixNothingToo
ViewMatrixNothingToo:
    jr $ra
     nop
