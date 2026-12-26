# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut0 801B68E4 RollBahamutZeroView
# WHAT IT DOES: Turns the view of space once round in 180 frames.
# HOW: Four quarters of 45 frames, each with its own softness. Tilts round the other two axes are worked out as well, but set back to 0
#      before the matrix is made.
# Entry: the frame. Exit: the view bahamut_zero_view is turned.
.section .text.RollBahamutZeroView, "ax", @progbits
.globl RollBahamutZeroView
RollBahamutZeroView:
    addiu $sp, $sp, -0x18
    slti $v0, $a0, 0x2D
    beq $v0, $zero, .L801B693C
     sw $ra, 0x10($sp)
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    sll $v0, $a0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x1FF
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 5
    sra $v0, $v0, 31
    jal EaseBahamutZeroProgress
     subu $a0, $a0, $v0
    lui $v1, %hi(view_turn_work)
    lw $v1, %lo(view_turn_work)($v1)
    srl $v0, $v0, 2
    sh $zero, 0x0($v1)
    sh $v0, 0x2($v1)
    j .L801B6A8C
     sh $zero, 0x4($v1)
.L801B693C:
    addiu $a0, $a0, -0x2D
    slti $v0, $a0, 0x2D
    beq $v0, $zero, .L801B699C
     lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    sll $v0, $a0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x2FF
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 5
    sra $v0, $v0, 31
    jal EaseBahamutZeroProgress
     subu $a0, $a0, $v0
    addu $a1, $v0, $zero
    sll $v0, $a1, 10
    sra $v0, $v0, 12
    lui $v1, %hi(view_turn_work)
    lw $v1, %lo(view_turn_work)($v1)
    addiu $v0, $v0, 0x400
    sh $v0, 0x2($v1)
    srl $v0, $a1, 3
    j .L801B6A88
     sh $zero, 0x0($v1)
.L801B699C:
    addiu $a0, $a0, -0x2D
    slti $v0, $a0, 0x2D
    beq $v0, $zero, .L801B6A14
     ori $v1, $v1, 0x60B7
    sll $v0, $a0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x3FF
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 5
    sra $v0, $v0, 31
    jal EaseBahamutZeroProgress
     subu $a0, $a0, $v0
    addu $a1, $v0, $zero
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    srl $v0, $v1, 3
    sll $v1, $v1, 8
    subu $v1, $zero, $v1
    sra $v1, $v1, 12
    lui $a0, %hi(view_turn_work)
    lw $a0, %lo(view_turn_work)($a0)
    addiu $v1, $v1, 0x200
    sh $v0, 0x0($a0)
    sll $v0, $a1, 10
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x800
    sh $v0, 0x2($a0)
    j .L801B6A8C
     sh $v1, 0x4($a0)
.L801B6A14:
    addiu $a0, $a0, -0x2D
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    sll $v0, $a0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x2FF
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 5
    sra $v0, $v0, 31
    jal EaseBahamutZeroProgress
     subu $a0, $a0, $v0
    addu $a1, $v0, $zero
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 9
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    lui $v1, %hi(view_turn_work)
    lw $v1, %lo(view_turn_work)($v1)
    addiu $v0, $v0, 0x600
    sh $v0, 0x0($v1)
    sll $v0, $a1, 10
    sra $v0, $v0, 12
    addiu $v0, $v0, 0xC00
    sh $v0, 0x2($v1)
    sll $v0, $a1, 8
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x100
.L801B6A88:
    sh $v0, 0x4($v1)
.L801B6A8C:
    lui $a0, %hi(view_turn_work)
    lw $a0, %lo(view_turn_work)($a0)
    nop
    addiu $a1, $a0, 0x8
    sh $zero, 0x4($a0)
    jal RotMatrixYXZ
     sh $zero, 0x0($a0)
    lui $a1, %hi(bahamut_zero_view)
    addiu $a1, $a1, %lo(bahamut_zero_view)
    lui $v0, %hi(view_turn_work)
    lw $v0, %lo(view_turn_work)($v0)
    addu $a2, $a1, $zero
    addiu $a0, $v0, 0x8
    sw $zero, 0x24($v0)
    sw $zero, 0x20($v0)
    jal CompMatrix
     sw $zero, 0x1C($v0)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
