# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_queig 801B0DBC GetQuake3Sine
# WHAT IT DOES: The sine of an angle.
# HOW: The table holds the first quarter. The other three are read backwards, below 0, or both.
# Entry: the angle. Exit: the sine.
.section .text.GetQuake3Sine, "ax", @progbits
.globl GetQuake3Sine
GetQuake3Sine:
    andi $a0, $a0, 0xFFF
    slti $v0, $a0, 0x800
    beq $v0, $zero, .L801B0E10
     slti $v0, $a0, 0x400
    beq $v0, $zero, .L801B0DEC
     sll $v0, $a0, 1
    lui $at, %hi(quake3_quarter_sine)
    addiu $at, $at, %lo(quake3_quarter_sine)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0E58
     nop
.L801B0DEC:
    ori $v0, $zero, 0x800
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(quake3_quarter_sine)
    addiu $at, $at, %lo(quake3_quarter_sine)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0E58
     nop
.L801B0E10:
    slti $v0, $a0, 0xC00
    beq $v0, $zero, .L801B0E34
     sll $v0, $a0, 1
    lui $at, %hi(quake3_sine_less_half)
    addiu $at, $at, %lo(quake3_sine_less_half)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0E58
     subu $v0, $zero, $v0
.L801B0E34:
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(quake3_quarter_sine)
    addiu $at, $at, %lo(quake3_quarter_sine)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    subu $v0, $zero, $v0
.L801B0E58:
    jr $ra
     nop

# @routine m_queig 801B0E60 GetQuake3Cosine
# WHAT IT DOES: The cosine of an angle.
# HOW: The same table a quarter of a turn on.
# Entry: the angle. Exit: the cosine.
.section .text.GetQuake3Cosine, "ax", @progbits
.globl GetQuake3Cosine
GetQuake3Cosine:
    andi $a0, $a0, 0xFFF
    slti $v0, $a0, 0x800
    beq $v0, $zero, .L801B0EB4
     slti $v0, $a0, 0x400
    beq $v0, $zero, .L801B0E9C
     sll $v0, $a0, 1
    ori $v0, $zero, 0x400
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(quake3_quarter_sine)
    addiu $at, $at, %lo(quake3_quarter_sine)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0EF4
     nop
.L801B0E9C:
    lui $at, %hi(quake3_sine_less_quarter)
    addiu $at, $at, %lo(quake3_sine_less_quarter)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0EF4
     subu $v0, $zero, $v0
.L801B0EB4:
    slti $v0, $a0, 0xC00
    beq $v0, $zero, .L801B0EE0
     ori $v0, $zero, 0xC00
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(quake3_quarter_sine)
    addiu $at, $at, %lo(quake3_quarter_sine)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L801B0EF4
     subu $v0, $zero, $v0
.L801B0EE0:
    sll $v0, $a0, 1
    lui $at, %hi(quake3_sine_less_three_quarters)
    addiu $at, $at, %lo(quake3_sine_less_three_quarters)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
.L801B0EF4:
    jr $ra
     nop

# @routine m_queig 801B0EFC BuildQuake3PieceMatrix
# WHAT IT DOES: Makes the matrix of a turn round all three axes together with a size.
# HOW: Every term is written out. The nine numbers are worked out first and stored at the end. The turn about y goes the other way round.
# Entry: the turn, the matrix, the size along each axis. Exit: the matrix's turn; its place is left alone.
.section .text.BuildQuake3PieceMatrix, "ax", @progbits
.globl BuildQuake3PieceMatrix
BuildQuake3PieceMatrix:
    addiu $sp, $sp, -0x30
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    lh $a0, 0x0($s0)
    jal GetQuake3Cosine
     addu $s6, $a2, $zero
    lh $a0, 0x2($s0)
    jal GetQuake3Cosine
     addu $s4, $v0, $zero
    lh $a0, 0x4($s0)
    jal GetQuake3Cosine
     addu $s5, $v0, $zero
    lh $a0, 0x0($s0)
    jal GetQuake3Sine
     addu $s3, $v0, $zero
    lh $a0, 0x2($s0)
    jal GetQuake3Sine
     addu $s2, $v0, $zero
    lh $a0, 0x4($s0)
    jal GetQuake3Sine
     addu $s0, $v0, $zero
    mult $s3, $s5
    mflo $v1
    lw $a2, 0x0($s6)
    sra $v1, $v1, 12
    mult $v1, $a2
    mflo $t3
    mult $v0, $s4
    mflo $a0
    subu $a3, $zero, $s0
    mult $s3, $a3
    mflo $a1
    sra $a1, $a1, 12
    mult $a1, $s2
    sra $a0, $a0, 12
    mflo $v1
    sra $v1, $v1, 12
    subu $a0, $a0, $v1
    mult $a0, $a2
    mflo $t2
    mult $v0, $s2
    mflo $a0
    mult $a1, $s4
    sra $a0, $a0, 12
    mflo $v1
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    mult $a0, $a2
    mflo $t1
    subu $v1, $zero, $v0
    mult $v1, $s5
    mflo $v1
    lw $a1, 0x4($s6)
    sra $v1, $v1, 12
    mult $v1, $a1
    mflo $t0
    mult $s3, $s4
    mflo $v1
    mult $v0, $a3
    mflo $a0
    sra $a0, $a0, 12
    mult $a0, $s2
    sra $v1, $v1, 12
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    mult $v1, $a1
    mflo $a3
    mult $s3, $s2
    mflo $v1
    mult $a0, $s4
    sra $v1, $v1, 12
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    mult $v1, $a1
    mflo $a2
    lw $v1, 0x8($s6)
    nop
    mult $s0, $v1
    mflo $a1
    subu $v0, $zero, $s5
    mult $v0, $s2
    mflo $v0
    sra $v0, $v0, 12
    mult $v0, $v1
    mflo $a0
    mult $s5, $s4
    sra $t3, $t3, 12
    sra $t2, $t2, 12
    sra $t1, $t1, 12
    sra $t0, $t0, 12
    mflo $v0
    sra $a3, $a3, 12
    sra $v0, $v0, 12
    mult $v0, $v1
    sh $t3, 0x0($s1)
    sh $t2, 0x6($s1)
    sh $t1, 0xC($s1)
    sh $t0, 0x2($s1)
    sh $a3, 0x8($s1)
    sra $a2, $a2, 12
    sh $a2, 0xE($s1)
    sra $a1, $a1, 12
    sh $a1, 0x4($s1)
    sra $a0, $a0, 12
    sh $a0, 0xA($s1)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x10($s1)
    lw $ra, 0x2C($sp)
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
