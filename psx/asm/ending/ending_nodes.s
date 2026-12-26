# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine ending 800A2934 NodeHang
# WHAT IT DOES: Hangs a node on another one and sets it to its own size, unturned, at the origin.
# HOW: The parent only knows the node that came last. For the top node the parent is 0 and the store goes to address 4.
# Entry: the parent, the node. Exit: nothing.
.section .text.NodeHang, "ax", @progbits
.globl NodeHang
NodeHang:
    ori $v0, $zero, 0x1000
    sw $a1, 0x4($a0)
    sw $a0, 0x0($a1)
    sw $v0, 0x34($a1)
    sw $v0, 0x30($a1)
    sw $v0, 0x2C($a1)
    sw $v0, 0x28($a1)
    sh $zero, 0x46($a1)
    sh $zero, 0x44($a1)
    sh $zero, 0x42($a1)
    sh $zero, 0x40($a1)
    sh $zero, 0x3E($a1)
    sh $zero, 0x3C($a1)
    sh $zero, 0x3A($a1)
    jr $ra
     sh $zero, 0x38($a1)

# @routine ending 800A2974 ViewFromAngles
# WHAT IT DOES: Makes the matrix of a view from a place and three angles.
# HOW: The place, turned and with its sign changed, is the matrix's way. Nothing is known to reach it.
# Entry: the matrix, the place, the angles. Exit: the matrix; the processor holds its rotation.
.section .text.ViewFromAngles, "ax", @progbits
.globl ViewFromAngles
ViewFromAngles:
    addiu $sp, $sp, -0x30
    sw $s0, 0x20($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x24($sp)
    addu $s1, $a1, $zero
    addu $a0, $a2, $zero
    sw $ra, 0x28($sp)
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
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine ending 800A2A2C ViewFromPlaces
# WHAT IT DOES: Makes the matrix of a view from one place to another.
# HOW: The way there is the third row, its outer product with the given upright the first, and that of those two the
#      second. When the way is as deep as the upright it is changed by a hair.
# Entry: the matrix, the viewer's place, the place looked at, the upright. Exit: the matrix; the processor holds its
#      rotation.
.section .text.ViewFromPlaces, "ax", @progbits
.globl ViewFromPlaces
ViewFromPlaces:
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
    bne $v1, $v0, .L800A2AAC
     addiu $v0, $v1, 0x1
    sw $v0, 0x48($sp)
.L800A2AAC:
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
    lhu $v0, 0x20($sp)
    nop
    sh $v0, 0x0($s2)
    lhu $v0, 0x24($sp)
    nop
    sh $v0, 0x2($s2)
    lhu $v0, 0x28($sp)
    nop
    sh $v0, 0x4($s2)
    lhu $v0, 0x30($sp)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x34($sp)
    nop
    sh $v0, 0x8($s2)
    lhu $v0, 0x38($sp)
    nop
    sh $v0, 0xA($s2)
    lhu $v0, 0x40($sp)
    nop
    sh $v0, 0xC($s2)
    lhu $v0, 0x44($sp)
    nop
    sh $v0, 0xE($s2)
    lhu $v0, 0x48($sp)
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

# @routine ending 800A2C68 MatrixFromPlaces
# WHAT IT DOES: Makes a matrix that looks from one place to another, and keeps the turned place in it.
# HOW: As the routine before, but the place keeps its sign. Nothing is known to reach it.
# Entry: the matrix, the first place, the place looked at, the upright. Exit: the matrix; the processor holds its
#      rotation.
.section .text.MatrixFromPlaces, "ax", @progbits
.globl MatrixFromPlaces
MatrixFromPlaces:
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
    bne $v1, $v0, .L800A2CE8
     addiu $v0, $v1, 0x1
    sw $v0, 0x48($sp)
.L800A2CE8:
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
    lhu $v0, 0x20($sp)
    nop
    sh $v0, 0x0($s2)
    lhu $v0, 0x24($sp)
    nop
    sh $v0, 0x2($s2)
    lhu $v0, 0x28($sp)
    nop
    sh $v0, 0x4($s2)
    lhu $v0, 0x30($sp)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x34($sp)
    nop
    sh $v0, 0x8($s2)
    lhu $v0, 0x38($sp)
    nop
    sh $v0, 0xA($s2)
    lhu $v0, 0x40($sp)
    nop
    sh $v0, 0xC($s2)
    lhu $v0, 0x44($sp)
    nop
    sh $v0, 0xE($s2)
    lhu $v0, 0x48($sp)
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

# @routine ending 800A2E80 NodeMatrix
# WHAT IT DOES: Works out a node's matrix from its angles, place and size, under its parent's.
# HOW: At the end the place is turned once more with the parent's matrix, which is the way of the result. Nothing is
#      known to reach it: the stars use the next routine.
# Entry: the node; its parent's matrix is ready. Exit: the first word the library leaves for the flags.
.section .text.NodeMatrix, "ax", @progbits
.globl NodeMatrix
NodeMatrix:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    addiu $a0, $s0, 0x38
    sw $s1, 0x1C($sp)
    addiu $s1, $s0, 0x8
    sw $ra, 0x20($sp)
    jal RotMatrix
     addu $a1, $s1, $zero
    addu $a0, $s1, $zero
    lh $v0, 0x40($s0)
    lh $v1, 0x42($s0)
    lh $a2, 0x44($s0)
    addiu $a1, $s0, 0x28
    sw $v0, 0x1C($s0)
    sw $v1, 0x20($s0)
    jal ScaleMatrix
     sw $a2, 0x24($s0)
    lw $a0, 0x0($s0)
    addu $a1, $s1, $zero
    jal MulMatrix2
     addiu $a0, $a0, 0x8
    lw $a0, 0x0($s0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x8
    lw $a0, 0x0($s0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x8
    addiu $a0, $s0, 0x40
    addiu $a1, $s0, 0x1C
    jal RotTrans
     addiu $a2, $sp, 0x10
    lw $v0, 0x10($sp)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine ending 800A2F1C NodeMatrixUprightFirst
# WHAT IT DOES: Works out a node's matrix like the routine before, with the turns in another order.
# HOW: First the upright axis, then the one across, then the one ahead.
# Entry: the node; its parent's matrix is ready. Exit: the first word the library leaves for the flags.
.section .text.NodeMatrixUprightFirst, "ax", @progbits
.globl NodeMatrixUprightFirst
NodeMatrixUprightFirst:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    addiu $a0, $s0, 0x38
    sw $s1, 0x1C($sp)
    addiu $s1, $s0, 0x8
    sw $ra, 0x20($sp)
    jal RotMatrixYXZ
     addu $a1, $s1, $zero
    addu $a0, $s1, $zero
    lh $v0, 0x40($s0)
    lh $v1, 0x42($s0)
    lh $a2, 0x44($s0)
    addiu $a1, $s0, 0x28
    sw $v0, 0x1C($s0)
    sw $v1, 0x20($s0)
    jal ScaleMatrix
     sw $a2, 0x24($s0)
    lw $a0, 0x0($s0)
    addu $a1, $s1, $zero
    jal MulMatrix2
     addiu $a0, $a0, 0x8
    lw $a0, 0x0($s0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x8
    lw $a0, 0x0($s0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x8
    addiu $a0, $s0, 0x40
    addiu $a1, $s0, 0x1C
    jal RotTrans
     addiu $a2, $sp, 0x10
    lw $v0, 0x10($sp)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine ending 800A2FB8 NodeStepToward
# WHAT IT DOES: Works out a node's next step toward a place.
# HOW: When it is less than two points away in every direction, the step is the rest of the way. Else it is the direction
#      times the speed. Nothing is known to reach it: the figures use NodeStepOnScreen.
# Entry: the node, the place, the place for the step, the speed, 4096 for one point. Exit: the step with 12 bits of
#      fraction; 1 when it is the last one.
.section .text.NodeStepToward, "ax", @progbits
.globl NodeStepToward
NodeStepToward:
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    lh $v1, 0x40($a0)
    lw $v0, 0x0($a1)
    addu $s0, $a2, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $v1, 0x42($a0)
    lw $v0, 0x4($a1)
    addu $s1, $a3, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x14($sp)
    lh $v1, 0x44($a0)
    addiu $a0, $sp, 0x10
    lw $v0, 0x8($a1)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x18($sp)
    lw $v1, 0x10($sp)
    nop
    addiu $v0, $v1, 0x2
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L800A3080
     ori $v0, $zero, 0x1000
    lw $v0, 0x14($sp)
    nop
    addiu $v0, $v0, 0x2
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L800A3080
     ori $v0, $zero, 0x1000
    lw $v0, 0x18($sp)
    nop
    addiu $v0, $v0, 0x2
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L800A307C
     sll $v0, $v1, 12
    sw $v0, 0x0($s0)
    lw $v0, 0x14($sp)
    nop
    sll $v0, $v0, 12
    sw $v0, 0x4($s0)
    lw $v1, 0x18($sp)
    ori $v0, $zero, 0x1
    sll $v1, $v1, 12
    j .L800A30F4
     sw $v1, 0x8($s0)
.L800A307C:
    ori $v0, $zero, 0x1000
.L800A3080:
    beq $s1, $v0, .L800A30F4
     addu $v0, $zero, $zero
    lw $v0, 0x0($s0)
    nop
    mult $s1, $v0
    mflo $v1
    bgez $v1, .L800A30A4
     nop
    addiu $v1, $v1, 0xFFF
.L800A30A4:
    lw $v0, 0x4($s0)
    nop
    mult $s1, $v0
    sra $v0, $v1, 12
    mflo $v1
    bgez $v1, .L800A30C4
     sw $v0, 0x0($s0)
    addiu $v1, $v1, 0xFFF
.L800A30C4:
    lw $v0, 0x8($s0)
    nop
    mult $s1, $v0
    sra $v0, $v1, 12
    sw $v0, 0x4($s0)
    mflo $v0
    bgez $v0, .L800A30E8
     nop
    addiu $v0, $v0, 0xFFF
.L800A30E8:
    sra $v0, $v0, 12
    sw $v0, 0x8($s0)
    addu $v0, $zero, $zero
.L800A30F4:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
