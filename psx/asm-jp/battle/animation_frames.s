# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D3548 ReadRootStep
# WHAT IT DOES: Reads a step of the model's place.
# HOW: One bit says how long the step is: 7 bits, or 16. The bits need not begin at a byte.
# Entry: the bits, the place in them. Exit: the step; the place moves on.
.section .text.ReadRootStep, "ax", @progbits
.globl ReadRootStep
ReadRootStep:
    lw $a2, 0x0($a1)
    nop
    bgez $a2, .L800D355C
     addu $v0, $a2, $zero
    addiu $v0, $a2, 0x7
.L800D355C:
    sra $v0, $v0, 3
    addu $a0, $a0, $v0
    andi $t0, $a2, 0x7
    lbu $v0, 0x0($a0)
    lbu $v1, 0x1($a0)
    sll $v0, $v0, 8
    or $a3, $v0, $v1
    ori $v1, $zero, 0xF
    subu $v1, $v1, $t0
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $v1
    and $v0, $a3, $v0
    beq $v0, $zero, .L800D35B8
     addiu $v0, $a2, 0x11
    lbu $v1, 0x2($a0)
    sw $v0, 0x0($a1)
    sll $v0, $a3, 8
    or $a3, $v0, $v1
    addiu $v0, $t0, 0x1
    sllv $v0, $a3, $v0
    sll $v0, $v0, 8
    j .L800D35D0
     sra $v0, $v0, 16
.L800D35B8:
    addiu $v0, $a2, 0x8
    sw $v0, 0x0($a1)
    addiu $v0, $t0, 0x1
    sllv $v0, $a3, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 25
.L800D35D0:
    jr $ra
     nop

# @routine battle 800D35D8 ReadSignedBits
# WHAT IT DOES: Reads a number with a sign from some bits.
# HOW: Bit by bit, the highest first; two shifts at the end spread the sign.
# Entry: the bits, the place in them, how many to read. Exit: the number; the place moves on.
.section .text.ReadSignedBits, "ax", @progbits
.globl ReadSignedBits
ReadSignedBits:
    addiu $sp, $sp, -0x8
    addu $t1, $zero, $zero
    blez $a2, .L800D363C
     addu $t0, $zero, $zero
    ori $t2, $zero, 0x7
.L800D35EC:
    lw $a3, 0x0($a1)
    sll $t0, $t0, 1
    bgez $a3, .L800D3600
     addu $v0, $a3, $zero
    addiu $v0, $a3, 0x7
.L800D3600:
    sra $v0, $v0, 3
    addu $v0, $a0, $v0
    lbu $v1, 0x0($v0)
    andi $v0, $a3, 0x7
    subu $v0, $t2, $v0
    srav $v1, $v1, $v0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L800D3628
     addiu $v0, $a3, 0x1
    addiu $t0, $t0, 0x1
.L800D3628:
    sw $v0, 0x0($a1)
    addiu $t1, $t1, 0x1
    slt $v0, $t1, $a2
    bne $v0, $zero, .L800D35EC
     nop
.L800D363C:
    ori $v0, $zero, 0x20
    subu $v0, $v0, $a2
    sllv $t0, $t0, $v0
    srav $v0, $t0, $v0
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine battle 800D3658 ReadAngleStep
# WHAT IT DOES: Reads a step of an angle.
# HOW: One bit says if there is a step. Three bits give its length: 0 is a step of -1; 1 to 6 are the number of bits
#      that follow, without the highest one of the value, which is known; 7 is a value in full.
# Entry: the bits, the place in them, how many low bits are left out. Exit: the step; the place moves on.
.section .text.ReadAngleStep, "ax", @progbits
.globl ReadAngleStep
ReadAngleStep:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a2, $zero
    ori $a2, $zero, 0x1
    sw $ra, 0x20($sp)
    jal ReadSignedBits
     sw $s0, 0x10($sp)
    bne $v0, $zero, .L800D3694
     addu $a0, $s1, $zero
    j .L800D374C
     addu $v0, $zero, $zero
.L800D3694:
    addu $a1, $s2, $zero
    jal ReadSignedBits
     ori $a2, $zero, 0x3
    andi $s0, $v0, 0x7
    slti $v0, $s0, 0x7
    beq $v0, $zero, .L800D36C8
     nop
    bne $s0, $zero, .L800D36EC
     addu $a0, $s1, $zero
    beq $s0, $zero, .L800D36DC
     nop
    j .L800D374C
     nop
.L800D36C8:
    ori $v0, $zero, 0x7
    beq $s0, $v0, .L800D3730
     addu $a0, $s1, $zero
    j .L800D374C
     nop
.L800D36DC:
    lui $v0, 0xFFFF
    sllv $v0, $v0, $s3
    j .L800D374C
     sra $v0, $v0, 16
.L800D36EC:
    addu $a1, $s2, $zero
    jal ReadSignedBits
     addu $a2, $s0, $zero
    addu $a0, $v0, $zero
    bltz $a0, .L800D3714
     addiu $v1, $s0, -0x1
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $v1
    j .L800D3720
     addu $a0, $a0, $v0
.L800D3714:
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $v1
    subu $a0, $a0, $v0
.L800D3720:
    sllv $v0, $a0, $s3
    sll $v0, $v0, 16
    j .L800D374C
     sra $v0, $v0, 16
.L800D3730:
    addu $a1, $s2, $zero
    ori $a2, $zero, 0xC
    jal ReadSignedBits
     subu $a2, $a2, $s3
    sllv $v0, $v0, $s3
    sll $v0, $v0, 16
    sra $v0, $v0, 16
.L800D374C:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800D376C ReadAnimationFrame
# WHAT IT DOES: Puts the next picture of a movement into the parts of a model.
# HOW: The first picture has the place in 16 bits each and the angles without their low bits; each later one adds
#      steps to what the parts hold.
# Entry: the parts, the place in the bits or 0 for the first picture, the number of parts, the movement.
# Exit: the place of the next picture, 0 when that was the last one.
.section .text.ReadAnimationFrame, "ax", @progbits
.globl ReadAnimationFrame
ReadAnimationFrame:
    addiu $sp, $sp, -0x48
    sw $s0, 0x20($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x28($sp)
    addu $s2, $a3, $zero
    sw $ra, 0x40($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s1, 0x24($sp)
    sw $a1, 0x4C($sp)
    lhu $s7, 0x2($s2)
    lbu $s5, 0x4($s2)
    addiu $s2, $s2, 0x5
    bne $a1, $zero, .L800D3874
     addu $s4, $a2, $zero
    addu $a0, $s2, $zero
    addiu $s3, $sp, 0x4C
    addu $a1, $s3, $zero
    jal ReadSignedBits
     ori $a2, $zero, 0x10
    addu $a0, $s2, $zero
    addu $a1, $s3, $zero
    ori $a2, $zero, 0x10
    jal ReadSignedBits
     sh $v0, 0x28($s0)
    addu $a0, $s2, $zero
    addu $a1, $s3, $zero
    ori $a2, $zero, 0x10
    jal ReadSignedBits
     sh $v0, 0x2A($s0)
    sh $v0, 0x2C($s0)
    sll $v0, $s4, 16
    sra $v1, $v0, 16
    blez $v1, .L800D3938
     addu $s1, $zero, $zero
    addu $s4, $s3, $zero
    ori $v0, $zero, 0xC
    subu $s3, $v0, $s5
    addu $s6, $v1, $zero
.L800D3814:
    addu $a0, $s2, $zero
    addu $a1, $s4, $zero
    jal ReadSignedBits
     addu $a2, $s3, $zero
    addu $a0, $s2, $zero
    addu $a1, $s4, $zero
    addu $a2, $s3, $zero
    sllv $v0, $v0, $s5
    jal ReadSignedBits
     sh $v0, 0x20($s0)
    addu $a0, $s2, $zero
    addu $a1, $s4, $zero
    addu $a2, $s3, $zero
    sllv $v0, $v0, $s5
    jal ReadSignedBits
     sh $v0, 0x22($s0)
    sllv $v0, $v0, $s5
    sh $v0, 0x24($s0)
    addiu $s1, $s1, 0x1
    slt $v0, $s1, $s6
    bne $v0, $zero, .L800D3814
     addiu $s0, $s0, 0x34
    j .L800D3938
     nop
.L800D3874:
    addu $a0, $s2, $zero
    addiu $s3, $sp, 0x4C
    jal ReadRootStep
     addu $a1, $s3, $zero
    addu $a0, $s2, $zero
    lhu $v1, 0x28($s0)
    addu $a1, $s3, $zero
    addu $v1, $v1, $v0
    jal ReadRootStep
     sh $v1, 0x28($s0)
    addu $a0, $s2, $zero
    lhu $v1, 0x2A($s0)
    addu $a1, $s3, $zero
    addu $v1, $v1, $v0
    jal ReadRootStep
     sh $v1, 0x2A($s0)
    lhu $v1, 0x2C($s0)
    addu $s1, $zero, $zero
    addu $v1, $v1, $v0
    sll $v0, $s4, 16
    sra $v0, $v0, 16
    blez $v0, .L800D3938
     sh $v1, 0x2C($s0)
    addu $s4, $v0, $zero
.L800D38D4:
    addu $a0, $s2, $zero
    addu $a1, $s3, $zero
    jal ReadAngleStep
     addu $a2, $s5, $zero
    addu $a0, $s2, $zero
    addu $a1, $s3, $zero
    lhu $v1, 0x20($s0)
    addu $a2, $s5, $zero
    addu $v1, $v1, $v0
    jal ReadAngleStep
     sh $v1, 0x20($s0)
    addu $a0, $s2, $zero
    addu $a1, $s3, $zero
    lhu $v1, 0x22($s0)
    addu $a2, $s5, $zero
    addu $v1, $v1, $v0
    jal ReadAngleStep
     sh $v1, 0x22($s0)
    lhu $v1, 0x24($s0)
    addiu $s1, $s1, 0x1
    addu $v1, $v1, $v0
    sh $v1, 0x24($s0)
    slt $v0, $s1, $s4
    bne $v0, $zero, .L800D38D4
     addiu $s0, $s0, 0x34
.L800D3938:
    lw $v1, 0x4C($sp)
    nop
    addiu $v0, $v1, 0x7
    bgez $v0, .L800D3954
     srl $v0, $v0, 3
    addiu $v0, $v1, 0xE
    srl $v0, $v0, 3
.L800D3954:
    andi $v0, $v0, 0xFFFF
    sltu $v0, $v0, $s7
    subu $v0, $zero, $v0
    and $v0, $v1, $v0
    lw $ra, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
