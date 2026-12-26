# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A8E7C TurnRiderCourse
# WHAT IT DOES: Turns the rider's movement by his lean and slows him down for it.
# HOW: The faster he is, the less he turns. In the air the turn gets weaker from the ninth frame on and ends with the
#      24th.
# Entry: the rider, the lean, the fast RAM. Exit: his movement is changed.
.section .text.TurnRiderCourse, "ax", @progbits
.globl TurnRiderCourse
TurnRiderCourse:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lh $a0, 0x12($s3)
    nop
    slti $v0, $a0, 0x19
    beq $v0, $zero, .L800A8FB0
     addu $s0, $a2, $zero
    lh $v0, 0x14($s3)
    nop
    mult $v0, $v0
    mflo $v0
    sra $s2, $v0, 15
    ori $v0, $zero, 0x180
    subu $v0, $v0, $s2
    mult $s1, $v0
    mflo $v1
    lui $v0, 0x2AAA
    ori $v0, $v0, 0xAAAB
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 6
    subu $s1, $v0, $v1
    slti $v0, $a0, 0x9
    bne $v0, $zero, .L800A8F10
     addiu $a1, $s3, 0x34
    ori $v0, $zero, 0x18
    subu $v0, $v0, $a0
    mult $s1, $v0
    mflo $v0
    sra $s1, $v0, 4
.L800A8F10:
    andi $v0, $s1, 0x3FFC
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a0, 0x2($v0)
    ori $v0, $zero, 0x1000
    addiu $a2, $s0, 0x20
    sh $zero, 0x42($s0)
    sh $zero, 0x46($s0)
    sh $v0, 0x48($s0)
    sh $zero, 0x4A($s0)
    sh $zero, 0x4E($s0)
    sh $v1, 0x44($s0)
    subu $v1, $zero, $v1
    sh $a0, 0x40($s0)
    sh $a0, 0x50($s0)
    addiu $a0, $s0, 0x40
    jal ApplyMatrixLV
     sh $v1, 0x4C($s0)
    bgez $s1, .L800A8F6C
     addu $v0, $s1, $zero
    subu $v0, $zero, $v0
.L800A8F6C:
    mult $s2, $v0
    ori $v1, $zero, 0x4000
    mflo $v0
    sra $v0, $v0, 4
    subu $v1, $v1, $v0
    lw $v0, 0x20($s0)
    sra $s2, $v1, 2
    mult $s2, $v0
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x34($s3)
    lw $v0, 0x28($s0)
    nop
    mult $s2, $v0
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x3C($s3)
.L800A8FB0:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo2 800A95D0 SaucerRiderSpinLeft
# WHAT IT DOES: The step of spinning to the left, after too sharp a turn.
# HOW: In its first frame it sets a spin of -128 a frame for 64 frames, sets his lean straight and lets the slope
#      drive him in full. In each frame his way is bent by his lean, the other way round, and he is spun on.
# Entry: see above. Exit: one more mistake is counted.
.section .text.SaucerRiderSpinLeft, "ax", @progbits
.globl SaucerRiderSpinLeft
SaucerRiderSpinLeft:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    beq $a1, $zero, .L800A9624
     sw $s2, 0x18($sp)
    lui $v1, %hi(saucer_mistake_count)
    lhu $v1, %lo(saucer_mistake_count)($v1)
    addiu $v0, $zero, -0x80
    sh $v0, 0x4($s1)
    ori $v0, $zero, 0x40
    sh $zero, 0x6($s1)
    sh $v0, 0x8($s1)
    sh $zero, 0x66($s1)
    sh $zero, 0x72($s1)
    addiu $v1, $v1, 0x1
    lui $at, %hi(saucer_mistake_count)
    sh $v1, %lo(saucer_mistake_count)($at)
.L800A9624:
    lh $v0, 0x10($s1)
    lh $a0, 0x12($s1)
    subu $s2, $zero, $v0
    slti $v0, $a0, 0x19
    beq $v0, $zero, .L800A973C
     nop
    lh $v0, 0x14($s1)
    nop
    mult $v0, $v0
    mflo $v0
    sra $s3, $v0, 15
    ori $v0, $zero, 0x180
    subu $v0, $v0, $s3
    mult $s2, $v0
    mflo $v1
    lui $v0, 0x2AAA
    ori $v0, $v0, 0xAAAB
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 6
    subu $s2, $v0, $v1
    slti $v0, $a0, 0x9
    bne $v0, $zero, .L800A969C
     addiu $a1, $s1, 0x34
    ori $v0, $zero, 0x18
    subu $v0, $v0, $a0
    mult $s2, $v0
    mflo $v0
    sra $s2, $v0, 4
.L800A969C:
    addiu $a0, $s0, 0x40
    andi $v0, $s2, 0x3FFC
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a2, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $zero, 0x42($s0)
    sh $zero, 0x46($s0)
    sh $v0, 0x48($s0)
    sh $zero, 0x4A($s0)
    sh $zero, 0x4E($s0)
    sh $v1, 0x44($s0)
    subu $v1, $zero, $v1
    sh $a2, 0x40($s0)
    sh $a2, 0x50($s0)
    addiu $a2, $s0, 0x20
    jal ApplyMatrixLV
     sh $v1, 0x4C($s0)
    bgez $s2, .L800A96F8
     addu $v0, $s2, $zero
    subu $v0, $zero, $v0
.L800A96F8:
    mult $s3, $v0
    ori $v1, $zero, 0x4000
    mflo $v0
    sra $v0, $v0, 4
    subu $v1, $v1, $v0
    lw $v0, 0x20($s0)
    sra $s3, $v1, 2
    mult $s3, $v0
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x34($s1)
    lw $v0, 0x28($s0)
    nop
    mult $s3, $v0
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x3C($s1)
.L800A973C:
    addu $a0, $s1, $zero
    jal TurnSpinningRider
     addu $a1, $s0, $zero
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo2 800A9768 SaucerRiderSpinRight
# WHAT IT DOES: The step of spinning to the right, after too sharp a turn.
# HOW: His way bends to the left here too: the original has the same sign in both steps.
# Entry: see above. Exit: one more mistake is counted.
.section .text.SaucerRiderSpinRight, "ax", @progbits
.globl SaucerRiderSpinRight
SaucerRiderSpinRight:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    beq $a1, $zero, .L800A97BC
     sw $s2, 0x18($sp)
    lui $v1, %hi(saucer_mistake_count)
    lhu $v1, %lo(saucer_mistake_count)($v1)
    ori $v0, $zero, 0x80
    sh $v0, 0x4($s1)
    ori $v0, $zero, 0x40
    sh $zero, 0x6($s1)
    sh $v0, 0x8($s1)
    sh $zero, 0x66($s1)
    sh $zero, 0x72($s1)
    addiu $v1, $v1, 0x1
    lui $at, %hi(saucer_mistake_count)
    sh $v1, %lo(saucer_mistake_count)($at)
.L800A97BC:
    lh $v0, 0x10($s1)
    lh $a0, 0x12($s1)
    subu $s2, $zero, $v0
    slti $v0, $a0, 0x19
    beq $v0, $zero, .L800A98D4
     nop
    lh $v0, 0x14($s1)
    nop
    mult $v0, $v0
    mflo $v0
    sra $s3, $v0, 15
    ori $v0, $zero, 0x180
    subu $v0, $v0, $s3
    mult $s2, $v0
    mflo $v1
    lui $v0, 0x2AAA
    ori $v0, $v0, 0xAAAB
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 6
    subu $s2, $v0, $v1
    slti $v0, $a0, 0x9
    bne $v0, $zero, .L800A9834
     addiu $a1, $s1, 0x34
    ori $v0, $zero, 0x18
    subu $v0, $v0, $a0
    mult $s2, $v0
    mflo $v0
    sra $s2, $v0, 4
.L800A9834:
    addiu $a0, $s0, 0x40
    andi $v0, $s2, 0x3FFC
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a2, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $zero, 0x42($s0)
    sh $zero, 0x46($s0)
    sh $v0, 0x48($s0)
    sh $zero, 0x4A($s0)
    sh $zero, 0x4E($s0)
    sh $v1, 0x44($s0)
    subu $v1, $zero, $v1
    sh $a2, 0x40($s0)
    sh $a2, 0x50($s0)
    addiu $a2, $s0, 0x20
    jal ApplyMatrixLV
     sh $v1, 0x4C($s0)
    bgez $s2, .L800A9890
     addu $v0, $s2, $zero
    subu $v0, $zero, $v0
.L800A9890:
    mult $s3, $v0
    ori $v1, $zero, 0x4000
    mflo $v0
    sra $v0, $v0, 4
    subu $v1, $v1, $v0
    lw $v0, 0x20($s0)
    sra $s3, $v1, 2
    mult $s3, $v0
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x34($s1)
    lw $v0, 0x28($s0)
    nop
    mult $s3, $v0
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x3C($s1)
.L800A98D4:
    addu $a0, $s1, $zero
    jal TurnSpinningRider
     addu $a1, $s0, $zero
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
