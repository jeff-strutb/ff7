# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_titan 801B0068 DrawTitanMesh
# WHAT IT DOES: Draws a mesh with its own colours and without a fade.
# HOW: Goes through the four lists. A face is left out when a corner lies too far out or when it shows its back. The depth of its middle gives its
#      place in the order. A textured face has its own shade when the request asks for it, else the picture's plain colours.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets.
# Exit: the place behind the last packet.
.section .text.DrawTitanMesh, "ax", @progbits
.globl DrawTitanMesh
DrawTitanMesh:
    addiu $sp, $sp, -0x60
    sw $s4, 0x48($sp)
    addu $s4, $a0, $zero
    sw $s3, 0x44($sp)
    addu $s3, $a1, $zero
    sw $fp, 0x58($sp)
    addu $fp, $a2, $zero
    sw $s7, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    lw $v0, 0x0($s4)
    addu $t8, $zero, $zero
    lw $v1, 0x0($v0)
    addiu $t3, $v0, 0x4
    addu $t2, $t3, $v1
    lh $s1, 0x0($t2)
    addiu $t2, $t2, 0x2
    lhu $v0, 0x0($t2)
    addiu $t2, $t2, 0x2
    lhu $v1, 0xC($s4)
    lh $a0, 0x0($t2)
    andi $v0, $v0, 0x19F
    or $v1, $v1, $v0
    addu $s0, $t3, $a0
    sh $v1, 0x30($sp)
    lh $v0, 0x2($t2)
    lh $v1, 0x4($t2)
    addu $a2, $t3, $v0
    blez $s1, .L801B02A0
     addu $t9, $t3, $v1
    ori $v0, $zero, 0xE
    subu $s7, $v0, $fp
    lui $s2, 0xFF
    ori $s2, $s2, 0xFFFF
    lui $s5, 0xFF00
    addiu $t0, $t2, 0x6
    addiu $t1, $a3, 0x4
.L801B0108:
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
    addu $s0, $t3, $v0
    lh $v0, 0xC($t0)
    addu $t9, $t3, $v1
    addu $a2, $t3, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B028C
     addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x4($sp)
    nop
    blez $v0, .L801B028C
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
    addu $a0, $a0, $s3
    lw $v0, 0x0($a0)
    and $v1, $v1, $s5
    and $v0, $v0, $s2
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $s2
    and $v0, $v0, $s5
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
    sw $v0, 0x8($t1)
    lhu $v0, 0x6($t0)
    nop
    sh $v0, 0x10($t1)
    lhu $s6, 0x30($sp)
    lhu $v0, 0x8($t0)
    sh $s6, 0x12($t1)
    sh $v0, 0x18($t1)
    lw $v0, 0x4($s4)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B0278
     lui $v1, 0x2400
    lbu $a1, 0x0($t0)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    j .L801B0284
     sw $a0, 0x0($t1)
.L801B0278:
    lui $v0, 0x2480
    ori $v0, $v0, 0x8080
    sw $v0, 0x0($t1)
.L801B0284:
    addiu $t1, $t1, 0x20
    addiu $a3, $a3, 0x20
.L801B028C:
    addiu $t0, $t0, 0x10
    addiu $t8, $t8, 0x1
    slt $v0, $t8, $s1
    bne $v0, $zero, .L801B0108
     addiu $t2, $t2, 0x10
.L801B02A0:
    lh $s1, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $t8, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $s0, $t3, $v0
    lh $v0, 0x2($t2)
    addu $t9, $t3, $v1
    blez $s1, .L801B04AC
     addu $a2, $t3, $v0
    lui $s5, 0x900
    ori $v0, $zero, 0xE
    subu $s7, $v0, $fp
    lui $s2, 0xFF
    ori $s2, $s2, 0xFFFF
    addiu $t0, $t2, 0x12
    addiu $t1, $a3, 0x4
.L801B02E4:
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
    lh $v0, 0x2($t0)
    lh $v1, 0x6($t0)
    addu $s0, $t3, $v0
    lh $v0, 0x4($t0)
    addu $t9, $t3, $v1
    addu $a2, $t3, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0498
     addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B0498
     addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lh $v0, -0xC($t0)
    nop
    addu $v0, $t3, $v0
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
    sw $s5, 0x0($a3)
    srav $a0, $a0, $s7
    sll $a0, $a0, 2
    addu $a0, $a0, $s3
    lw $v0, 0x0($a0)
    lui $s6, 0xFF00
    and $v0, $v0, $s2
    or $v0, $v0, $s5
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $s2
    and $v0, $v0, $s6
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, -0xA($t0)
    nop
    sw $v0, 0x8($t1)
    lhu $v0, -0x6($t0)
    nop
    sh $v0, 0x10($t1)
    lhu $v0, -0x4($t0)
    nop
    sh $v0, 0x18($t1)
    lhu $s6, 0x30($sp)
    lhu $v0, -0x2($t0)
    sh $s6, 0x12($t1)
    sh $v0, 0x20($t1)
    lw $v0, 0x4($s4)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B0484
     lui $v1, 0x2C00
    lbu $a1, 0x0($t0)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    j .L801B0490
     sw $a0, 0x0($t1)
.L801B0484:
    lui $v0, 0x2C80
    ori $v0, $v0, 0x8080
    sw $v0, 0x0($t1)
.L801B0490:
    addiu $t1, $t1, 0x28
    addiu $a3, $a3, 0x28
.L801B0498:
    addiu $t0, $t0, 0x14
    addiu $t8, $t8, 0x1
    slt $v0, $t8, $s1
    bne $v0, $zero, .L801B02E4
     addiu $t2, $t2, 0x14
.L801B04AC:
    lh $s1, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $t8, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $s0, $t3, $v0
    lh $v0, 0x2($t2)
    addu $t9, $t3, $v1
    blez $s1, .L801B063C
     addu $a2, $t3, $v0
    ori $v0, $zero, 0xE
    subu $s4, $v0, $fp
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $s2, 0xFF00
    addiu $a1, $t2, 0x10
    addiu $t0, $a3, 0x14
.L801B04F0:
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
    lh $v0, 0x4($a1)
    lh $v1, 0x8($a1)
    addu $s0, $t3, $v0
    lh $v0, 0x6($a1)
    addu $t9, $t3, $v1
    addu $a2, $t3, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B062C
     addiu $t2, $t2, 0x14
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B062C
     nop
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v0, 0x600
    sw $v0, 0x0($a3)
    addiu $v0, $sp, 0x8
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lw $a0, 0x8($sp)
    lw $v1, 0x0($a3)
    srav $a0, $a0, $s4
    sll $a0, $a0, 2
    addu $a0, $a0, $s3
    lw $v0, 0x0($a0)
    and $v1, $v1, $s2
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $s2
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
    lw $v0, -0x8($a1)
    nop
    sw $v0, -0x10($t0)
    lw $v0, -0x4($a1)
    nop
    sw $v0, -0x8($t0)
    lw $v0, 0x0($a1)
    addiu $a3, $a3, 0x1C
    sw $v0, 0x0($t0)
    addiu $t0, $t0, 0x1C
.L801B062C:
    addiu $t8, $t8, 0x1
    slt $v0, $t8, $s1
    bne $v0, $zero, .L801B04F0
     addiu $a1, $a1, 0x14
.L801B063C:
    lh $s1, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $t8, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $s0, $t3, $v0
    lh $v0, 0x2($t2)
    addu $t9, $t3, $v1
    blez $s1, .L801B07FC
     addu $a2, $t3, $v0
    lui $s2, 0x800
    ori $v0, $zero, 0xE
    subu $s4, $v0, $fp
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $s5, 0xFF00
    addiu $a1, $t2, 0x14
    addiu $t0, $a3, 0x1C
.L801B0684:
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
    lh $v0, 0x4($a1)
    lh $v1, 0x8($a1)
    addu $s0, $t3, $v0
    lh $v0, 0x6($a1)
    addu $t9, $t3, $v1
    addu $a2, $t3, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B07F0
     addiu $t8, $t8, 0x1
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B07F0
     addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lh $v0, -0xE($a1)
    nop
    addu $v0, $t3, $v0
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
    sw $s2, 0x0($a3)
    srav $a0, $a0, $s4
    sll $a0, $a0, 2
    addu $a0, $a0, $s3
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $t1
    or $v0, $v0, $s2
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $s5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, -0xC($a1)
    nop
    sw $v0, -0x18($t0)
    lw $v0, -0x8($a1)
    nop
    sw $v0, -0x10($t0)
    lw $v0, -0x4($a1)
    nop
    sw $v0, -0x8($t0)
    lw $v0, 0x0($a1)
    addiu $a3, $a3, 0x24
    sw $v0, 0x0($t0)
    addiu $t0, $t0, 0x24
.L801B07F0:
    slt $v0, $t8, $s1
    bne $v0, $zero, .L801B0684
     addiu $a1, $a1, 0x18
.L801B07FC:
    addu $v0, $a3, $zero
    lw $fp, 0x58($sp)
    lw $s7, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
