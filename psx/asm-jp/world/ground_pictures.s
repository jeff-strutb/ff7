# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800B58C8 GroundPictureMakeShadow
# WHAT IT DOES: Makes the shadow of a model, for both picture buffers.
# HOW: A polygon that is taken from the picture, with the colours at 64,499 and a part of the texture at 576,256.
# Entry: the two polygons, the part of the texture. Exit: nothing.
.section .text.GroundPictureMakeShadow, "ax", @progbits
.globl GroundPictureMakeShadow
GroundPictureMakeShadow:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    beq $a0, $zero, .L800B59A4
     sw $s0, 0x10($sp)
    beq $s1, $zero, .L800B59A4
     addu $s2, $zero, $zero
    ori $s3, $zero, 0x20
    addiu $s0, $a0, 0x1D
.L800B58F8:
    ori $v0, $zero, 0x9
    sb $v0, -0x1A($s0)
    ori $v0, $zero, 0x2E
    sb $v0, -0x16($s0)
    ori $v0, $zero, 0x7CC4
    sb $s3, -0x17($s0)
    sb $s3, -0x18($s0)
    sb $s3, -0x19($s0)
    jal GetGraphType
     sh $v0, -0xF($s0)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800B5944
     ori $v0, $zero, 0x129
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800B5944
     ori $v0, $zero, 0x59
    ori $v0, $zero, 0x129
.L800B5944:
    sh $v0, -0x7($s0)
    lbu $v0, 0x0($s1)
    nop
    sb $v0, -0x1($s0)
    sb $v0, -0x11($s0)
    lbu $v0, 0x2($s1)
    nop
    sb $v0, -0x8($s0)
    sb $v0, -0x10($s0)
    lbu $v0, 0x0($s1)
    lbu $v1, 0x4($s1)
    nop
    addu $v0, $v0, $v1
    sb $v0, 0x7($s0)
    sb $v0, -0x9($s0)
    lbu $v0, 0x2($s1)
    lbu $v1, 0x6($s1)
    addiu $s2, $s2, 0x1
    addu $v0, $v0, $v1
    sb $v0, 0x8($s0)
    sb $v0, 0x0($s0)
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L800B58F8
     addiu $s0, $s0, 0x28
.L800B59A4:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine world 800B59C4 DrawWorldGroundQuad
# WHAT IT DOES: Draws a picture flat on the ground.
# HOW: Turns the four corners by the angle and by the view and brings them to the screen. The place, from the middle
#      of the view, stands in the free halves of the polygon. It is laid at the depth of its nearest corner.
# Entry: half the width, half the length, the height, the angle, the polygon, what is added to its lines on the
#        screen. Exit: nothing.
.section .text.DrawWorldGroundQuad, "ax", @progbits
.globl DrawWorldGroundQuad
DrawWorldGroundQuad:
    addiu $sp, $sp, -0xB0
    sw $s5, 0xA4($sp)
    lw $s5, 0xC0($sp)
    sw $s0, 0x90($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x94($sp)
    addu $s1, $a1, $zero
    sw $s6, 0xA8($sp)
    lw $s6, 0xC4($sp)
    lui $v0, %hi(worldViewHeight)
    lhu $v0, %lo(worldViewHeight)($v0)
    addiu $a0, $sp, 0x38
    sw $s2, 0x98($sp)
    addu $s2, $a2, $zero
    sw $ra, 0xAC($sp)
    sw $s4, 0xA0($sp)
    sw $s3, 0x9C($sp)
    lhu $v1, 0x1E($s5)
    subu $v0, $zero, $v0
    sh $v0, 0x3A($sp)
    sh $v1, 0x38($sp)
    lhu $v0, 0x26($s5)
    addu $s4, $a3, $zero
    jal SetWorldPointMatrix
     sh $v0, 0x3C($sp)
    subu $v0, $zero, $s0
    subu $v1, $zero, $s1
    addiu $a0, $sp, 0x30
    addiu $s3, $sp, 0x40
    addu $a1, $s3, $zero
    sh $s0, 0x28($sp)
    sh $s0, 0x18($sp)
    sh $s1, 0x2C($sp)
    sh $s1, 0x24($sp)
    sh $v0, 0x20($sp)
    sh $v0, 0x10($sp)
    sh $v1, 0x1C($sp)
    sh $v1, 0x14($sp)
    sh $s2, 0x2A($sp)
    sh $s2, 0x22($sp)
    sh $s2, 0x1A($sp)
    sh $s2, 0x12($sp)
    sh $zero, 0x34($sp)
    sh $zero, 0x30($sp)
    jal RotMatrix
     sh $s4, 0x32($sp)
    addu $a0, $s3, $zero
    addiu $s0, $sp, 0x60
    jal MulRotMatrix0
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    addiu $v0, $sp, 0x10
    addu $t4, $v0, $zero
    addiu $v0, $sp, 0x18
    addu $t5, $v0, $zero
    addiu $v0, $sp, 0x20
    addu $t6, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $v0, $s5, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s5, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $s5, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    addiu $v0, $sp, 0x80
    addu $t4, $v0, $zero
    addiu $a1, $sp, 0x84
    addu $t5, $a1, $zero
    addiu $v0, $sp, 0x88
    addu $t6, $v0, $zero
    swc2 $17, 0x0($t4)
    swc2 $18, 0x0($t5)
    swc2 $19, 0x0($t6)
    lw $v1, 0x80($sp)
    lw $a0, 0x84($sp)
    nop
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800B5B34
     nop
    addu $v1, $a0, $zero
.L800B5B34:
    lw $a0, 0x88($sp)
    nop
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800B5B4C
     addiu $v0, $sp, 0x28
    addu $v1, $a0, $zero
.L800B5B4C:
    sw $v1, 0x80($sp)
    addu $t4, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $s5, 0x20
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    lhu $v0, 0xA($s5)
    lhu $v1, 0x12($s5)
    addu $v0, $s6, $v0
    sh $v0, 0xA($s5)
    lhu $v0, 0x1A($s5)
    addu $v1, $s6, $v1
    sh $v1, 0x12($s5)
    lhu $v1, 0x22($s5)
    addu $v0, $s6, $v0
    addu $v1, $s6, $v1
    sh $v0, 0x1A($s5)
    sh $v1, 0x22($s5)
    addu $t4, $a1, $zero
    swc2 $19, 0x0($t4)
    lw $a0, 0x80($sp)
    lw $v1, 0x84($sp)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800B5BCC
     sra $a0, $a0, 4
    addu $a0, $v1, $zero
    sra $a0, $a0, 4
.L800B5BCC:
    sltiu $v0, $a0, 0x1000
    beq $v0, $zero, .L800B5C20
     sw $a0, 0x80($sp)
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    sll $a0, $a0, 2
    lui $a2, 0xFF00
    lui $v0, %hi(world_ordering_table)
    lw $v0, %lo(world_ordering_table)($v0)
    lw $v1, 0x0($s5)
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($s5)
    lw $v0, 0x0($a0)
    and $a1, $s5, $a1
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0x0($a0)
.L800B5C20:
    lw $ra, 0xAC($sp)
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
