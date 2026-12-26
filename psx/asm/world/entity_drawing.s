# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800B5C7C DrawWorldEntityShadow
# WHAT IT DOES: Draws the shadow of an entity on the ground.
# HOW: The higher the entity is above the place of its shadow, the darker the polygon's colour and the smaller
#      its size. Models 4, 19, 41 and 42 have half as much again, model 3 twice the width and six times the
#      length, model 11 six and twelve times. It is turned the way the entity looks.
# Entry: the entity. Exit: nothing.
.section .text.DrawWorldEntityShadow, "ax", @progbits
.globl DrawWorldEntityShadow
DrawWorldEntityShadow:
    addiu $sp, $sp, -0x30
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s0, 0x18($sp)
    lh $v0, 0x48($s1)
    lw $v1, 0x10($s1)
    nop
    subu $v1, $v1, $v0
    sra $v1, $v1, 8
    ori $v0, $zero, 0x20
    subu $s0, $v0, $v1
    bgez $s0, .L800B5CC0
     nop
    addu $s0, $zero, $zero
.L800B5CC0:
    jal GetWorldBufferIndex
     nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addiu $v1, $v1, 0x90
    addu $s3, $s1, $v1
    addu $v0, $s0, $zero
    sb $v0, 0x6($s3)
    sb $v0, 0x5($s3)
    sb $v0, 0x4($s3)
    lh $v1, 0x48($s1)
    lw $v0, 0x10($s1)
    lbu $a0, 0x50($s1)
    subu $v0, $v0, $v1
    sra $v0, $v0, 6
    ori $v1, $zero, 0x64
    subu $s0, $v1, $v0
    addiu $a0, $a0, -0x3
    sltiu $v0, $a0, 0x28
    beq $v0, $zero, .L800B5D6C
     sll $v0, $a0, 2
    lui $at, %hi(D_800A0828)
    addiu $at, $at, %lo(D_800A0828)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B5D34:
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    j .L800B5D6C
     srl $s0, $v0, 1
.L800B5D44:
    sll $v0, $s0, 1
    addu $s2, $v0, $zero
    addu $v0, $v0, $s0
    j .L800B5D70
     sll $s0, $v0, 1
.L800B5D58:
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $s2, $v0, 1
    j .L800B5D70
     sll $s0, $v0, 2
.L800B5D6C:
    addu $s2, $s0, $zero
.L800B5D70:
    jal GetWorldViewRoll
     nop
    sll $v0, $v0, 2
    sll $a0, $s2, 16
    sll $a1, $s0, 16
    sra $a0, $a0, 16
    lhu $v1, 0x3E($s1)
    lhu $a3, 0x3C($s1)
    lh $a2, 0x48($s1)
    sra $a1, $a1, 16
    sw $s3, 0x10($sp)
    sw $zero, 0x14($sp)
    addiu $v1, $v1, 0x800
    addu $a3, $a3, $v1
    addu $a3, $a3, $v0
    sll $a3, $a3, 16
    jal DrawWorldGroundQuad
     sra $a3, $a3, 16
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @table world 800A0828 D_800A0828
.section .rodata.D_800A0828, "a", @progbits
.globl D_800A0828
D_800A0828:
    .word .L800B5D44
    .word .L800B5D34
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D58
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D34
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D6C
    .word .L800B5D34
    .word .L800B5D34

# @routine world 800B5DD8 RestoreWorldModel
# WHAT IT DOES: Has all parts of a model drawn again.
# HOW: Sets the first byte of each part to 1.
# Entry: the model. Exit: nothing.
.section .text.RestoreWorldModel, "ax", @progbits
.globl RestoreWorldModel
RestoreWorldModel:
    lhu $v1, 0x18($a0)
    lw $v0, 0x1C($a0)
    nop
    addu $v1, $v1, $v0
    beq $v1, $zero, .L800B5E1C
     addiu $sp, $sp, -0x8
    lbu $v0, 0x3($a0)
    nop
    blez $v0, .L800B5E1C
     addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
.L800B5E04:
    sb $a2, 0x0($v1)
    lbu $v0, 0x3($a0)
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $v0
    bne $v0, $zero, .L800B5E04
     addiu $v1, $v1, 0x20
.L800B5E1C:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine world 800B5E28 PrepareWorldModel
# WHAT IT DOES: Sets place, angles, light and animation of a model, and draws it.
# HOW: An entity on ground 1, 3 to 7, 17, 18, 25 or 26 is cut off at the ground, drawing kind 12, but not under
#      water and not models 3 and 25; model 29 always is. For such kinds the pose is worked out without the place,
#      which then goes into the first matrix, and two calls of ModelCutAtPlane cut the model at the height of the
#      ground. Models 17, 18, 26, 27, 28 and 30 get a light that fades with their distance.
# Entry: the model, its entity or NULL, the animation, its frame, the place. Exit: nothing.
.section .text.PrepareWorldModel, "ax", @progbits
.globl PrepareWorldModel
PrepareWorldModel:
    addiu $sp, $sp, -0x78
    sw $s0, 0x58($sp)
    lw $s0, 0x88($sp)
    sw $s2, 0x60($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x5C($sp)
    addu $s1, $a1, $zero
    sw $s4, 0x68($sp)
    ori $s4, $zero, 0xFF
    sw $s5, 0x6C($sp)
    addu $s5, $a2, $zero
    sw $s6, 0x70($sp)
    addu $s6, $a3, $zero
    sw $s3, 0x64($sp)
    lui $s3, %hi(D_1F800009)
    beq $s1, $zero, .L800B5E70
     sw $ra, 0x74($sp)
    lbu $s4, 0x50($s1)
.L800B5E70:
    jal GetPlayerEntityModel
     nop
    addu $a0, $s2, $zero
    addu $a1, $s0, $zero
    addiu $a2, $sp, 0x10
    xor $v0, $s4, $v0
    jal PlaceWorldModelInView
     sltiu $a3, $v0, 0x1
    beq $s1, $zero, .L800B5EA4
     addu $v1, $zero, $zero
    lhu $v0, 0x4A($s1)
    nop
    andi $v1, $v0, 0x1F
.L800B5EA4:
    addiu $v0, $zero, -0x1
    sb $v0, 0x1($s2)
    lui $v0, 0x604
    ori $v0, $v0, 0xFA
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B5EF0
     andi $v1, $s4, 0xFF
    jal GetWorldMapKind
     nop
    ori $v1, $zero, 0x2
    beq $v0, $v1, .L800B5EEC
     andi $v1, $s4, 0xFF
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800B5EF0
     ori $v0, $zero, 0x19
    bne $v1, $v0, .L800B5EFC
     ori $v0, $zero, 0xC
.L800B5EEC:
    andi $v1, $s4, 0xFF
.L800B5EF0:
    ori $v0, $zero, 0x1D
    bne $v1, $v0, .L800B5F00
     ori $v0, $zero, 0xC
.L800B5EFC:
    sb $v0, 0x1($s2)
.L800B5F00:
    beq $s1, $zero, .L800B5F44
     ori $v0, $zero, 0xC
    lb $v1, 0x5E($s1)
    nop
    bne $v1, $v0, .L800B5F30
     nop
    lb $v0, 0x1($s2)
    nop
    bgtz $v0, .L800B5F30
     nop
    jal RestoreWorldModel
     addu $a0, $s2, $zero
.L800B5F30:
    beq $s1, $zero, .L800B5F44
     nop
    lbu $v0, 0x1($s2)
    nop
    sb $v0, 0x5E($s1)
.L800B5F44:
    lb $a0, 0x1($s2)
    nop
    blez $a0, .L800B6038
     addu $v1, $a0, $zero
    ori $v0, $zero, 0x4
    beq $a0, $v0, .L800B5F7C
     addiu $a1, $sp, 0x30
    addiu $v0, $v1, -0x8
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800B5F7C
     addiu $v0, $v1, -0xB
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800B603C
     ori $v0, $zero, 0x3
.L800B5F7C:
    addu $a0, $s2, $zero
    sll $a2, $s5, 16
    sra $a2, $a2, 16
    sll $a3, $s6, 16
    ori $v0, $zero, 0x1000
    sh $v0, 0x40($sp)
    sh $v0, 0x38($sp)
    sh $v0, 0x30($sp)
    ori $v0, $zero, 0x3
    sw $zero, 0x4C($sp)
    sw $zero, 0x48($sp)
    sw $zero, 0x44($sp)
    sh $zero, 0x3E($sp)
    sh $zero, 0x3C($sp)
    sh $zero, 0x3A($sp)
    sh $zero, 0x36($sp)
    sh $zero, 0x34($sp)
    sh $zero, 0x32($sp)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal ModelPose
     sra $a3, $a3, 16
    lw $v1, 0x20($s2)
    lw $v0, 0x10($sp)
    nop
    sw $v0, 0x0($v1)
    lw $v0, 0x14($sp)
    nop
    sw $v0, 0x4($v1)
    lw $v0, 0x18($sp)
    nop
    sw $v0, 0x8($v1)
    lw $v0, 0x1C($sp)
    nop
    sw $v0, 0xC($v1)
    lw $v0, 0x20($sp)
    nop
    sw $v0, 0x10($v1)
    lw $v0, 0x24($sp)
    nop
    sw $v0, 0x14($v1)
    lw $v0, 0x28($sp)
    nop
    sw $v0, 0x18($v1)
    lw $v0, 0x2C($sp)
    j .L800B6060
     sw $v0, 0x1C($v1)
.L800B6038:
    ori $v0, $zero, 0x3
.L800B603C:
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    addu $a0, $s2, $zero
    addiu $a1, $sp, 0x10
    sll $a2, $s5, 16
    sra $a2, $a2, 16
    sll $a3, $s6, 16
    jal ModelPose
     sra $a3, $a3, 16
.L800B6060:
    beq $s1, $zero, .L800B6120
     ori $v0, $zero, 0xC
    lb $v1, 0x1($s2)
    nop
    bne $v1, $v0, .L800B6124
     addiu $v0, $s4, -0x11
    addu $a0, $s2, $zero
    addu $a1, $s3, $zero
    ori $s0, $zero, 0x1
    sb $zero, %lo(D_1F800000)($s3)
    sb $zero, %lo(D_1F800001)($s3)
    sb $zero, %lo(D_1F800002)($s3)
    sb $zero, %lo(D_1F800003)($s3)
    sb $s0, %lo(D_1F800004)($s3)
    sb $zero, %lo(D_1F800005)($s3)
    sb $zero, %lo(D_1F800006)($s3)
    sb $zero, %lo(D_1F800007)($s3)
    lh $a2, 0x42($s1)
    lw $v0, 0x10($s1)
    lh $v1, 0x44($s1)
    subu $v0, $v0, $a2
    addu $v0, $v0, $v1
    sra $v0, $v0, 2
    subu $v0, $zero, $v0
    sb $v0, %lo(D_1F800008)($s3)
    lh $a2, 0x42($s1)
    lw $v0, 0x10($s1)
    lh $v1, 0x44($s1)
    subu $v0, $v0, $a2
    addu $v0, $v0, $v1
    sra $v0, $v0, 2
    subu $v0, $zero, $v0
    sra $v0, $v0, 8
    jal ModelCutAtPlane
     sb $v0, %lo(D_1F800009)($s3)
    addu $a0, $s2, $zero
    addu $a1, $s3, $zero
    sb $s0, %lo(D_1F800000)($s3)
    sb $zero, %lo(D_1F800001)($s3)
    sb $zero, %lo(D_1F800002)($s3)
    sb $zero, %lo(D_1F800003)($s3)
    sb $zero, %lo(D_1F800004)($s3)
    sb $zero, %lo(D_1F800005)($s3)
    sb $zero, %lo(D_1F800006)($s3)
    sb $zero, %lo(D_1F800007)($s3)
    sb $zero, %lo(D_1F800008)($s3)
    jal ModelCutAtPlane
     sb $zero, %lo(D_1F800009)($s3)
.L800B6120:
    addiu $v0, $s4, -0x11
.L800B6124:
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800B6150
     addiu $v0, $s4, -0x1A
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800B6150
     andi $v1, $s4, 0xFF
    ori $v0, $zero, 0x1C
    beq $v1, $v0, .L800B6150
     ori $v0, $zero, 0x1E
    bne $v1, $v0, .L800B6218
     nop
.L800B6150:
    lw $v0, 0x2C($sp)
    ori $v1, $zero, 0xFF
    addiu $v0, $v0, -0xFA0
    sra $v0, $v0, 3
    subu $v1, $v1, $v0
    bgez $v1, .L800B6174
     slti $v0, $v1, 0x100
    j .L800B6180
     addu $v1, $zero, $zero
.L800B6174:
    bne $v0, $zero, .L800B6180
     nop
    ori $v1, $zero, 0xFF
.L800B6180:
    addu $a0, $s2, $zero
    addu $a1, $s3, $zero
    ori $v0, $zero, 0x20
    sb $v0, 0x0($a1)
    sb $v0, 0x1($a1)
    ori $v0, $zero, 0x30
    sb $v0, 0x2($a1)
    ori $v0, $zero, 0xF0
    sb $v1, 0x3($a1)
    sb $v1, 0x4($a1)
    sb $v1, 0x5($a1)
    sb $zero, 0x6($a1)
    sb $zero, 0x7($a1)
    sb $zero, 0x8($a1)
    sb $zero, 0x9($a1)
    sb $zero, 0xA($a1)
    sb $zero, 0xB($a1)
    sb $zero, 0xC($a1)
    sb $zero, 0xD($a1)
    sb $zero, 0xE($a1)
    sb $v0, 0xF($a1)
    sb $zero, 0x10($a1)
    sb $zero, 0x11($a1)
    sb $zero, 0x12($a1)
    sb $zero, 0x13($a1)
    sb $zero, 0x14($a1)
    sb $zero, 0x15($a1)
    sb $zero, 0x16($a1)
    sb $zero, 0x17($a1)
    sb $zero, 0x18($a1)
    sb $zero, 0x19($a1)
    sb $zero, 0x1A($a1)
    sb $zero, 0x1B($a1)
    sb $zero, 0x1C($a1)
    jal ModelLight
     sb $zero, 0x1D($a1)
    jal SetUsualWorldLight
     nop
.L800B6218:
    jal ModelDraw
     addu $a0, $s2, $zero
    lw $ra, 0x74($sp)
    lw $s6, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine world 800B624C SetWorldModelColour
# WHAT IT DOES: Sets the colour a model is drawn with.
# HOW: Hands a colour of the table to ModelTint twice, once for each picture buffer. The table's numbers are
#      written byte by byte.
# Entry: the model's number, the number of the colour. Exit: nothing.
.section .text.SetWorldModelColour, "ax", @progbits
.globl SetWorldModelColour
SetWorldModelColour:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    jal GetWorldModel
     sw $s1, 0x14($sp)
    addu $s3, $v0, $zero
    beq $s3, $zero, .L800B6324
     lui $s1, %hi(D_1F800005)
    ori $v0, $zero, 0x2
    sb $v0, 0x1($s3)
    addu $s2, $zero, $zero
    sll $v0, $s0, 16
    sra $v0, $v0, 13
    lui $v1, %hi(model_tints)
    addiu $v1, $v1, %lo(model_tints)
    addu $s0, $v0, $v1
    lui $s4, %hi(world_model_ordering)
    addiu $s4, $s4, %lo(world_model_ordering)
.L800B62AC:
    lbu $v0, 0x0($s0)
    nop
    sb $v0, %lo(D_1F800000)($s1)
    lhu $v0, 0x0($s0)
    nop
    srl $v0, $v0, 8
    sb $v0, %lo(D_1F800001)($s1)
    lbu $v0, 0x2($s0)
    nop
    sb $v0, %lo(D_1F800002)($s1)
    lhu $v0, 0x2($s0)
    addu $a0, $s3, $zero
    srl $v0, $v0, 8
    sb $v0, %lo(D_1F800003)($s1)
    lbu $v0, 0x4($s0)
    addu $a1, $s1, $zero
    sb $v0, %lo(D_1F800004)($s1)
    lhu $v1, 0x4($s0)
    ori $v0, $zero, 0x1
    sb $v0, %lo(D_1F800006)($s1)
    srl $v1, $v1, 8
    jal ModelTint
     sb $v1, %lo(D_1F800005)($s1)
    lbu $v0, 0x0($s4)
    addiu $s2, $s2, 0x1
    sltiu $v0, $v0, 0x1
    sb $v0, 0x0($s4)
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L800B62AC
     nop
.L800B6324:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
