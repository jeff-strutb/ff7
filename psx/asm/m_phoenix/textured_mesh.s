# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_phoenix 801B122C DrawPhoenixTexturedMesh
# WHAT IT DOES: Draws the textured faces of a mesh; here it is the ground of the stage, for the picture that is made of it.
# HOW: Goes through the two lists. A face is left out when a corner lies too far out or when it shows its back, unless both
#      sides are wanted. The depth of its middle gives its place in the order. A face with its own shade can be faded to the far
#      colour. Without it a quad takes the low byte of the fade as its light, a triangle the colour that was worked out last.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the
#        packets. Exit: the place behind the last packet.
.section .text.DrawPhoenixTexturedMesh, "ax", @progbits
.globl DrawPhoenixTexturedMesh
DrawPhoenixTexturedMesh:
    addiu $sp, $sp, -0x50
    addu $t3, $a0, $zero
    sw $s6, 0x40($sp)
    addu $s6, $a1, $zero
    sw $fp, 0x48($sp)
    addu $fp, $a2, $zero
    sw $s7, 0x44($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    lw $v0, 0x0($t3)
    addu $t8, $zero, $zero
    lw $v1, 0x0($v0)
    addiu $t2, $v0, 0x4
    addu $t1, $t2, $v1
    lh $s2, 0x0($t1)
    addiu $t1, $t1, 0x2
    lhu $v0, 0x0($t1)
    addiu $t1, $t1, 0x2
    lhu $v1, 0xC($t3)
    lh $a0, 0x0($t1)
    andi $v0, $v0, 0x19F
    or $v1, $v1, $v0
    addu $s0, $t2, $a0
    sh $v1, 0x20($sp)
    lh $v0, 0x2($t1)
    lh $v1, 0x4($t1)
    addu $a2, $t2, $v0
    blez $s2, .L801B14E4
     addu $t9, $t2, $v1
    ori $v0, $zero, 0xE
    subu $s7, $v0, $fp
    lui $s1, 0xFF
    ori $s1, $s1, 0xFFFF
    lui $s4, 0xFF00
    lui $s3, 0x2400
    addiu $t0, $t1, 0x6
    addiu $a1, $a3, 0x4
.L801B12D0:
    addu $t4, $s0, $zero
    addu $t5, $a2, $zero
    addu $t6, $t9, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0xA($t0)
    lh $v1, 0xE($t0)
    addu $s0, $t2, $v0
    lh $v0, 0xC($t0)
    addu $t9, $t2, $v1
    addu $a2, $t2, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B14D0
     nop
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B1358
     ori $v0, $zero, 0x1
    j .L801B1370
     sw $v0, 0x4($sp)
.L801B1358:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B1370:
    lw $v0, 0x4($sp)
    nop
    blez $v0, .L801B14D0
     nop
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v0, 0x700
    sw $v0, 0x0($a3)
    addiu $v0, $sp, 0x8
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lw $a0, 0x8($sp)
    lw $v1, 0x0($a3)
    srav $a0, $a0, $s7
    sll $a0, $a0, 2
    addu $a0, $a0, $s6
    lw $v0, 0x0($a0)
    and $v1, $v1, $s4
    and $v0, $v0, $s1
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $s1
    and $v0, $v0, $s4
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lw $v0, 0x2($t0)
    nop
    sw $v0, 0x8($a1)
    lhu $v0, 0x6($t0)
    nop
    sh $v0, 0x10($a1)
    lhu $s5, 0x20($sp)
    lhu $v0, 0x8($t0)
    sh $s5, 0x12($a1)
    sh $v0, 0x18($a1)
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B14A8
     nop
    lbu $a0, 0x0($t0)
    nop
    sll $v1, $a0, 16
    sll $v0, $a0, 8
    or $v0, $v0, $s3
    or $v1, $v1, $v0
    lh $v0, 0xA($t3)
    or $a0, $a0, $v1
    beq $v0, $zero, .L801B14A0
     sw $a0, 0xC($sp)
    addiu $v0, $sp, 0xC
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    lhu $s5, 0xA($t3)
    nop
    addu $t4, $s5, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addu $t4, $a1, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x24
    j .L801B14C8
     sb $v0, 0x3($a1)
.L801B14A0:
    j .L801B14C8
     sw $a0, 0x0($a1)
.L801B14A8:
    lw $a0, 0xC($sp)
    nop
    sll $v1, $a0, 16
    sll $v0, $a0, 8
    or $v0, $v0, $s3
    or $v1, $v1, $v0
    or $v1, $v1, $a0
    sw $v1, 0x0($a1)
.L801B14C8:
    addiu $a1, $a1, 0x20
    addiu $a3, $a3, 0x20
.L801B14D0:
    addiu $t0, $t0, 0x10
    addiu $t8, $t8, 0x1
    slt $v0, $t8, $s2
    bne $v0, $zero, .L801B12D0
     addiu $t1, $t1, 0x10
.L801B14E4:
    lh $s2, 0x0($t1)
    addiu $t1, $t1, 0x4
    addu $t8, $zero, $zero
    lh $v0, 0x0($t1)
    lh $v1, 0x4($t1)
    addu $s0, $t2, $v0
    lh $v0, 0x2($t1)
    addu $t9, $t2, $v1
    blez $s2, .L801B1768
     addu $a2, $t2, $v0
    lui $s3, 0x900
    ori $v0, $zero, 0xE
    subu $s4, $v0, $fp
    lui $s1, 0xFF
    ori $s1, $s1, 0xFFFF
    lui $s7, 0xFF00
    addiu $t1, $t1, 0x12
    addiu $t0, $a3, 0x4
.L801B152C:
    addu $t4, $s0, $zero
    addu $t5, $a2, $zero
    addu $t6, $t9, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0x2($t1)
    lh $v1, 0x6($t1)
    addu $s0, $t2, $v0
    lh $v0, 0x4($t1)
    addu $t9, $t2, $v1
    addu $a2, $t2, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B1758
     nop
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B15B4
     ori $v0, $zero, 0x1
    j .L801B15CC
     sw $v0, 0x4($sp)
.L801B15B4:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B15CC:
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B1758
     addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lh $v0, -0xC($t1)
    nop
    addu $v0, $t2, $v0
    addu $t4, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $a3, 0x20
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $sp, 0x8
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lw $a0, 0x8($sp)
    sw $s3, 0x0($a3)
    srav $a0, $a0, $s4
    sll $a0, $a0, 2
    addu $a0, $a0, $s6
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $s1
    or $v0, $v0, $s3
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $s1
    and $v0, $v0, $s7
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, -0xA($t1)
    nop
    sw $v0, 0x8($t0)
    lhu $v0, -0x6($t1)
    nop
    sh $v0, 0x10($t0)
    lhu $v0, -0x4($t1)
    nop
    sh $v0, 0x18($t0)
    lhu $s5, 0x20($sp)
    lhu $v0, -0x2($t1)
    sh $s5, 0x12($t0)
    sh $v0, 0x20($t0)
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B172C
     lui $v1, 0x2C00
    lbu $a1, 0x0($t1)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    lh $v0, 0xA($t3)
    or $a0, $a0, $a1
    beq $v0, $zero, .L801B174C
     sw $a0, 0xC($sp)
    addiu $v0, $sp, 0xC
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    lhu $s5, 0xA($t3)
    nop
    addu $t4, $s5, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addu $t4, $t0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x2C
    j .L801B1750
     sb $v0, 0x3($t0)
.L801B172C:
    lbu $a1, 0xA($t3)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sw $a1, 0xC($sp)
.L801B174C:
    sw $a0, 0x0($t0)
.L801B1750:
    addiu $t0, $t0, 0x28
    addiu $a3, $a3, 0x28
.L801B1758:
    addiu $t8, $t8, 0x1
    slt $v0, $t8, $s2
    bne $v0, $zero, .L801B152C
     addiu $t1, $t1, 0x14
.L801B1768:
    addu $v0, $a3, $zero
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop
