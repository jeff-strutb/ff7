# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D7D3C DrawScatteredModel
# WHAT IT DOES: Draws the textured faces of a model that flies apart.
# HOW: The caller has set the camera. Each face takes the next step and all its corners are moved by it. The rest is as
#      for a whole model: faces that look away, that lie outside the picture or that a corner makes impossible are left
#      out. A triangle seen from its edge is left out too, a quad is not. The faces' own shade can fade to the far
#      colour. A quad that fades takes its upper colour bits from the place in the texture, where they are always 0.
#      Shaded faces are not drawn. The original is written in assembly.
# Entry: the request, the drawing list, how fine its depths are, the free memory for packets.
# Exit: the memory behind the packets it made.
.section .text.DrawScatteredModel, "ax", @progbits
.globl DrawScatteredModel
DrawScatteredModel:
    sw $s0, -0x4($sp)
    sw $s1, -0x8($sp)
    sw $s2, -0xC($sp)
    sw $s3, -0x10($sp)
    sw $s4, -0x14($sp)
    sw $s5, -0x18($sp)
    sw $s6, -0x1C($sp)
    sw $s7, -0x20($sp)
    sw $ra, -0x24($sp)
    lw $s0, 0x4($a0)
    lhu $s1, 0x8($a0)
    lhu $s2, 0xA($a0)
    lhu $s3, 0xC($a0)
    lhu $s4, 0xE($a0)
    lw $s7, 0x10($a0)
    lw $a0, 0x0($a0)
    andi $v0, $s0, 0x80
    bne $v0, $zero, .L800D7D9C
     nop
    addu $v0, $s2, $zero
    sll $v0, $v0, 8
    or $s2, $s2, $v0
    sll $v0, $v0, 8
    or $s2, $s2, $v0
.L800D7D9C:
    sll $s4, $s4, 16
    addiu $v0, $zero, 0xE
    sub $a2, $v0, $a2
    lw $v0, 0x0($a0)
    addiu $s5, $a0, 0x4
    addu $a0, $s5, $v0
    andi $v0, $s0, 0x8
    sll $v0, $v0, 22
    or $s2, $s2, $v0
    addu $s6, $zero, $zero
    lui $at, 0x800D
    ori $at, $at, 0x8034
    andi $v0, $s0, 0x40
    bne $v0, $zero, .L800D7DE8
     nop
    lh $v0, 0x2($a0)
    nop
    andi $v0, $v0, 0x19F
    add $s3, $v0, $s3
.L800D7DE8:
    lh $t8, 0x0($a0)
    addiu $a0, $a0, 0x4
    beq $t8, $zero, .L800D803C
     addiu $t8, $t8, -0x1
    lh $t4, 0x0($a0)
    lh $t5, 0x2($a0)
    lh $t6, 0x4($a0)
    addu $t4, $s5, $t4
    addu $t5, $s5, $t5
    addu $t6, $s5, $t6
.L800D7E10:
    lw $t0, 0x0($s7)
    lw $t1, 0x4($s7)
    addiu $s7, $s7, 0x8
    lw $v0, 0x0($t4)
    lw $v1, 0x4($t4)
    add $v0, $v0, $t0
    add $v1, $v1, $t1
    mtc2 $v0, $0
    mtc2 $v1, $1
    lw $v0, 0x0($t5)
    lw $v1, 0x4($t5)
    add $v0, $v0, $t0
    add $v1, $v1, $t1
    mtc2 $v0, $2
    mtc2 $v1, $3
    lw $v0, 0x0($t6)
    lw $v1, 0x4($t6)
    add $v0, $v0, $t0
    add $v1, $v1, $t1
    mtc2 $v0, $4
    mtc2 $v1, $5
    addiu $a0, $a0, 0x10
    .word 0x4A280030         # cop2 0x0280030
    lh $t4, 0x0($a0)
    lh $t5, 0x2($a0)
    lh $t6, 0x4($a0)
    addu $t4, $s5, $t4
    addu $t5, $s5, $t5
    addu $t6, $s5, $t6
    .word 0x4842F800         # cfc2 $v0, $31
    .word 0x4B400006         # cop2 0x1400006
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L800D8034
     nop
    andi $v0, $s0, 0x20
    bne $v0, $zero, .L800D7EC0
     nop
    mfc2 $v0, $24
    nop
    beq $v0, $zero, .L800D8034
     xor $v0, $v0, $s6
    bltz $v0, .L800D8034
     nop
.L800D7EC0:
    mfc2 $t0, $12
    mfc2 $t1, $13
    mfc2 $t2, $14
    jal ScatteredTriangleIsOffScreen
     nop
    sw $t0, 0x8($a3)
    sw $t1, 0x10($a3)
    sw $t2, 0x18($a3)
    .word 0x4B58002D         # cop2 0x158002D
    mfc2 $t0, $7
    nop
    srav $t0, $t0, $a2
    sll $t0, $t0, 2
    addu $t0, $t0, $a1
    lw $t1, 0x0($t0)
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    lui $v1, 0x700
    and $t1, $t1, $v0
    or $t1, $t1, $v1
    sw $t1, 0x0($a3)
    and $v0, $a3, $v0
    sw $v0, 0x0($t0)
    lw $t0, -0x8($a0)
    lh $t1, -0x4($a0)
    lh $t2, -0x2($a0)
    add $t0, $t0, $s4
    add $t0, $t0, $s1
    add $t1, $t1, $s1
    add $t2, $t2, $s1
    andi $v0, $s0, 0x200
    beq $v0, $zero, .L800D7F50
     nop
    xori $t0, $t0, 0xFF00
    xori $t1, $t1, 0xFF00
    xori $t2, $t2, 0xFF00
.L800D7F50:
    sw $t0, 0xC($a3)
    sh $t1, 0x14($a3)
    sh $t2, 0x1C($a3)
    lh $t0, -0xA($a0)
    andi $v0, $s0, 0x40
    beq $v0, $zero, .L800D7F84
     nop
    srl $v0, $t0, 8
    andi $v0, $v0, 0x19F
    add $v0, $v0, $s3
    sh $v0, 0x16($a3)
    j .L800D7F9C
     addu $t1, $zero, $zero
.L800D7F84:
    sh $s3, 0x16($a3)
    andi $v0, $s0, 0x100
    beq $v0, $zero, .L800D7F9C
     addu $t1, $zero, $zero
    andi $t1, $t0, 0xFF00
    sll $t1, $t1, 16
.L800D7F9C:
    andi $v0, $s0, 0x80
    beq $v0, $zero, .L800D8020
     nop
    lui $v0, 0xFF00
    and $v0, $s2, $v0
    lui $v1, 0x2400
    or $v0, $v0, $v1
    andi $v1, $t0, 0xFF
    or $v0, $v0, $v1
    sll $v1, $v1, 8
    or $v0, $v0, $v1
    sll $v1, $v1, 8
    or $v0, $v0, $v1
    andi $v1, $s0, 0x10
    bne $v1, $zero, .L800D8028
     andi $v1, $s2, 0xFFFF
    beq $v1, $zero, .L800D8028
     nop
    mtc2 $v1, $8
    mtc2 $v0, $6
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    nop
    nop
    mfc2 $v0, $22
    srl $v1, $s2, 16
    sll $v1, $v1, 16
    or $v0, $v0, $v1
    or $v0, $v0, $t1
    sw $v0, 0x4($a3)
    j .L800D8030
     nop
.L800D8020:
    lui $v0, 0x2400
    or $v0, $v0, $s2
.L800D8028:
    or $v0, $v0, $t1
    sw $v0, 0x4($a3)
.L800D8030:
    addiu $a3, $a3, 0x20
.L800D8034:
    bne $t8, $zero, .L800D7E10
     addi $t8, $t8, -0x1
.L800D803C:
    lui $at, 0x800D
    ori $at, $at, 0x82D0
    lw $t8, 0x0($a0)
    addiu $a0, $a0, 0x4
    beq $t8, $zero, .L800D82D8
     addiu $t8, $t8, -0x1
    lh $t4, 0x0($a0)
    lh $t5, 0x2($a0)
    lh $t6, 0x4($a0)
    addu $t4, $s5, $t4
    addu $t5, $s5, $t5
    addu $t6, $s5, $t6
.L800D806C:
    lw $t0, 0x0($s7)
    lw $t1, 0x4($s7)
    addi $s7, $s7, 0x8
    lw $v0, 0x0($t4)
    lw $v1, 0x4($t4)
    add $v0, $v0, $t0
    add $v1, $v1, $t1
    mtc2 $v0, $0
    mtc2 $v1, $1
    lw $v0, 0x0($t5)
    lw $v1, 0x4($t5)
    add $v0, $v0, $t0
    add $v1, $v1, $t1
    mtc2 $v0, $2
    mtc2 $v1, $3
    lw $v0, 0x0($t6)
    lw $v1, 0x4($t6)
    add $v0, $v0, $t0
    add $v1, $v1, $t1
    mtc2 $v0, $4
    mtc2 $v1, $5
    addiu $a0, $a0, 0x14
    .word 0x4A280030         # cop2 0x0280030
    lh $t4, 0x0($a0)
    lh $t5, 0x2($a0)
    lh $t6, 0x4($a0)
    addu $t4, $s5, $t4
    addu $t5, $s5, $t5
    addu $t6, $s5, $t6
    .word 0x4842F800         # cfc2 $v0, $31
    .word 0x4B400006         # cop2 0x1400006
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L800D82D0
     nop
    andi $v0, $s0, 0x20
    bne $v0, $zero, .L800D811C
     nop
    mfc2 $v0, $24
    nop
    beq $v0, $zero, .L800D811C
     xor $v0, $v0, $s6
    bltz $v0, .L800D82D0
     nop
.L800D811C:
    lh $t7, -0xE($a0)
    nop
    addu $t7, $s5, $t7
    lw $v0, 0x0($t7)
    lw $v1, 0x4($t7)
    add $v0, $v0, $t0
    add $v1, $v1, $t1
    mtc2 $v0, $0
    mtc2 $v1, $1
    mfc2 $t0, $12
    mfc2 $t1, $13
    mfc2 $t2, $14
    .word 0x4A180001         # cop2 0x0180001
    mfc2 $t3, $14
    jal ScatteredQuadIsOffScreen
     nop
    sw $t0, 0x8($a3)
    sw $t1, 0x10($a3)
    sw $t2, 0x18($a3)
    sw $t3, 0x20($a3)
    .word 0x4B68002E         # cop2 0x168002E
    mfc2 $t0, $7
    nop
    srav $t0, $t0, $a2
    sll $t0, $t0, 2
    addu $t0, $t0, $a1
    lw $t1, 0x0($t0)
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    lui $v1, 0x900
    and $t1, $t1, $v0
    or $t1, $t1, $v1
    sw $t1, 0x0($a3)
    and $v0, $a3, $v0
    sw $v0, 0x0($t0)
    lw $t0, -0xC($a0)
    lh $t1, -0x8($a0)
    lh $t2, -0x6($a0)
    lh $t3, -0x4($a0)
    add $t0, $t0, $s4
    add $t0, $t0, $s1
    add $t1, $t1, $s1
    add $t2, $t2, $s1
    add $t3, $t3, $s1
    andi $v0, $s0, 0x200
    beq $v0, $zero, .L800D81E8
     nop
    xori $t0, $t0, 0xFF00
    xori $t1, $t1, 0xFF00
    xori $t2, $t2, 0xFF00
    xori $t3, $t3, 0xFF00
.L800D81E8:
    sw $t0, 0xC($a3)
    sh $t1, 0x14($a3)
    sh $t2, 0x1C($a3)
    sh $t3, 0x24($a3)
    lh $t0, -0x2($a0)
    andi $v0, $s0, 0x40
    beq $v0, $zero, .L800D8220
     nop
    srl $v0, $t0, 8
    andi $v0, $v0, 0x19F
    add $v0, $v0, $s3
    sh $v0, 0x16($a3)
    j .L800D8238
     addu $t1, $zero, $zero
.L800D8220:
    sh $s3, 0x16($a3)
    andi $v0, $s0, 0x100
    beq $v0, $zero, .L800D8238
     addu $t1, $zero, $zero
    andi $t1, $t0, 0xFF00
    sll $t1, $t1, 16
.L800D8238:
    andi $v0, $s0, 0x80
    beq $v0, $zero, .L800D82BC
     nop
    lui $v0, 0xFF00
    and $v0, $s2, $v0
    lui $v1, 0x2C00
    or $v0, $v0, $v1
    andi $v1, $t0, 0xFF
    or $v0, $v0, $v1
    sll $v1, $v1, 8
    or $v0, $v0, $v1
    sll $v1, $v1, 8
    or $v0, $v0, $v1
    andi $v1, $s0, 0x10
    bne $v1, $zero, .L800D82C4
     andi $v1, $s2, 0xFFFF
    beq $v1, $zero, .L800D82C4
     nop
    mtc2 $v1, $8
    mtc2 $v0, $6
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    nop
    nop
    mfc2 $v0, $22
    srl $v1, $s1, 16
    sll $v1, $v1, 16
    or $v0, $v0, $v1
    or $v0, $v0, $t1
    sw $v0, 0x4($a3)
    j .L800D82CC
     nop
.L800D82BC:
    lui $v0, 0x2C00
    or $v0, $v0, $s2
.L800D82C4:
    or $v0, $v0, $t1
    sw $v0, 0x4($a3)
.L800D82CC:
    addiu $a3, $a3, 0x28
.L800D82D0:
    bne $t8, $zero, .L800D806C
     addi $t8, $t8, -0x1
.L800D82D8:
    lw $ra, -0x24($sp)
    lw $s7, -0x20($sp)
    lw $s6, -0x1C($sp)
    lw $s5, -0x18($sp)
    lw $s4, -0x14($sp)
    lw $s3, -0x10($sp)
    lw $s2, -0xC($sp)
    lw $s1, -0x8($sp)
    lw $s0, -0x4($sp)
    jr $ra
     addu $v0, $a3, $zero
