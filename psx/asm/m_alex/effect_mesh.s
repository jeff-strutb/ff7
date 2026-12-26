# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_alex 801B1124 DrawEffectMesh
# WHAT IT DOES: Draws an effect's mesh.
# HOW: Goes through the four lists. A face is left out when a corner lies too far out or when it shows its back, unless both
#      sides are wanted. The depth of its middle gives its place in the order. A fade mixes the colours with the far
#      colour; textured faces are faded only when they use their own shade.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the
#        packets. Exit: the place behind the last packet.
.section .text.DrawEffectMesh, "ax", @progbits
.globl DrawEffectMesh
DrawEffectMesh:
    addiu $sp, $sp, -0x60
    addu $t3, $a0, $zero
    sw $s4, 0x48($sp)
    addu $s4, $a1, $zero
    sw $fp, 0x58($sp)
    addu $fp, $a2, $zero
    sw $s7, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    lw $v0, 0x0($t3)
    addu $t9, $zero, $zero
    lw $v1, 0x0($v0)
    addiu $t8, $v0, 0x4
    addu $t2, $t8, $v1
    lh $s2, 0x0($t2)
    addiu $t2, $t2, 0x2
    lhu $v0, 0x0($t2)
    addiu $t2, $t2, 0x2
    lhu $v1, 0xC($t3)
    lh $a0, 0x0($t2)
    andi $v0, $v0, 0x19F
    or $s6, $v1, $v0
    addu $s1, $t8, $a0
    lh $v0, 0x2($t2)
    lh $v1, 0x4($t2)
    addu $s0, $t8, $v0
    blez $s2, .L801B1400
     addu $a2, $t8, $v1
    ori $v0, $zero, 0xE
    subu $v0, $v0, $fp
    sw $v0, 0x30($sp)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $s5, 0xFF00
    lui $s3, 0x2400
    addiu $t0, $t2, 0x6
    addiu $a1, $a3, 0x7
.L801B11C8:
    addu $t4, $s1, $zero
    addu $t5, $s0, $zero
    addu $t6, $a2, $zero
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
    addu $s1, $t8, $v0
    lh $v0, 0xC($t0)
    addu $a2, $t8, $v1
    addu $s0, $t8, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B13EC
     nop
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B1250
     ori $v0, $zero, 0x1
    j .L801B1268
     sw $v0, 0x4($sp)
.L801B1250:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B1268:
    lw $v0, 0x4($sp)
    nop
    blez $v0, .L801B13EC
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
    lw $s7, 0x30($sp)
    lw $v1, 0x0($a3)
    srav $a0, $a0, $s7
    sll $a0, $a0, 2
    addu $a0, $a0, $s4
    lw $v0, 0x0($a0)
    and $v1, $v1, $s5
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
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
    sw $v0, 0x5($a1)
    lhu $v0, 0x6($t0)
    nop
    sh $v0, 0xD($a1)
    lhu $v0, 0x8($t0)
    sh $s6, 0xF($a1)
    sh $v0, 0x15($a1)
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B13A4
     nop
    lbu $a0, 0x0($t0)
    nop
    sll $v1, $a0, 16
    sll $v0, $a0, 8
    or $v0, $v0, $s3
    or $v1, $v1, $v0
    lh $v0, 0xA($t3)
    or $a0, $a0, $v1
    beq $v0, $zero, .L801B139C
     sw $a0, 0xC($sp)
    addiu $v0, $sp, 0xC
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    lhu $s7, 0xA($t3)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x24
    j .L801B13C4
     sb $v0, 0x0($a1)
.L801B139C:
    j .L801B13C4
     sw $a0, -0x3($a1)
.L801B13A4:
    lw $a0, 0xC($sp)
    nop
    sll $v1, $a0, 16
    sll $v0, $a0, 8
    or $v0, $v0, $s3
    or $v1, $v1, $v0
    or $v1, $v1, $a0
    sw $v1, -0x3($a1)
.L801B13C4:
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B13E8
     addiu $a3, $a3, 0x20
    lbu $v0, 0x0($a1)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($a1)
.L801B13E8:
    addiu $a1, $a1, 0x20
.L801B13EC:
    addiu $t0, $t0, 0x10
    addiu $t9, $t9, 0x1
    slt $v0, $t9, $s2
    bne $v0, $zero, .L801B11C8
     addiu $t2, $t2, 0x10
.L801B1400:
    lh $s2, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $t9, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $s1, $t8, $v0
    lh $v0, 0x2($t2)
    addu $a2, $t8, $v1
    blez $s2, .L801B16B0
     addu $s0, $t8, $v0
    lui $s5, 0x900
    ori $v0, $zero, 0xE
    subu $v0, $v0, $fp
    sw $v0, 0x30($sp)
    lui $s3, 0xFF
    ori $s3, $s3, 0xFFFF
    addiu $t1, $t2, 0x12
    addiu $t0, $a3, 0x7
.L801B1448:
    addu $t4, $s1, $zero
    addu $t5, $s0, $zero
    addu $t6, $a2, $zero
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
    addu $s1, $t8, $v0
    lh $v0, 0x4($t1)
    addu $a2, $t8, $v1
    addu $s0, $t8, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B169C
     nop
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B14D0
     ori $v0, $zero, 0x1
    j .L801B14E8
     sw $v0, 0x4($sp)
.L801B14D0:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B14E8:
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B169C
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
    addu $v0, $t8, $v0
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
    lw $s7, 0x30($sp)
    nop
    srav $a0, $a0, $s7
    sll $a0, $a0, 2
    addu $a0, $a0, $s4
    lw $v0, 0x0($a0)
    and $v1, $a3, $s3
    and $v0, $v0, $s3
    or $v0, $v0, $s5
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    lui $s7, 0xFF00
    and $v0, $v0, $s7
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, -0xA($t1)
    nop
    sw $v0, 0x5($t0)
    lhu $v0, -0x6($t1)
    nop
    sh $v0, 0xD($t0)
    lhu $v0, -0x4($t1)
    nop
    sh $v0, 0x15($t0)
    lhu $v0, -0x2($t1)
    sh $s6, 0xF($t0)
    sh $v0, 0x1D($t0)
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B1650
     lui $v1, 0x2C00
    lbu $a1, 0x0($t1)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    lh $v0, 0xA($t3)
    or $a0, $a0, $a1
    beq $v0, $zero, .L801B1670
     sw $a0, 0xC($sp)
    addiu $v0, $sp, 0xC
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    lhu $s7, 0xA($t3)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x2C
    j .L801B1674
     sb $v0, 0x0($t0)
.L801B1650:
    lbu $a1, 0xA($t3)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sw $a1, 0xC($sp)
.L801B1670:
    sw $a0, -0x3($t0)
.L801B1674:
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B1698
     addiu $a3, $a3, 0x28
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B1698:
    addiu $t0, $t0, 0x28
.L801B169C:
    addiu $t1, $t1, 0x14
    addiu $t9, $t9, 0x1
    slt $v0, $t9, $s2
    bne $v0, $zero, .L801B1448
     addiu $t2, $t2, 0x14
.L801B16B0:
    lh $s2, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $t9, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $s1, $t8, $v0
    lh $v0, 0x2($t2)
    addu $a2, $t8, $v1
    blez $s2, .L801B18FC
     addu $s0, $t8, $v0
    ori $v0, $zero, 0xE
    subu $s5, $v0, $fp
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $s3, 0xFF00
    addiu $a1, $t2, 0x10
    addiu $t0, $a3, 0x7
.L801B16F4:
    addu $t4, $s1, $zero
    addu $t5, $s0, $zero
    addu $t6, $a2, $zero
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
    addu $s1, $t8, $v0
    lh $v0, 0x6($a1)
    addu $a2, $t8, $v1
    addu $s0, $t8, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B18E8
     nop
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B177C
     ori $v0, $zero, 0x1
    j .L801B1794
     sw $v0, 0x4($sp)
.L801B177C:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B1794:
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B18E8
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
    srav $a0, $a0, $s5
    sll $a0, $a0, 2
    addu $a0, $a0, $s4
    lw $v0, 0x0($a0)
    and $v1, $v1, $s3
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $s3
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
    lh $v0, 0xA($t3)
    nop
    beq $v0, $zero, .L801B189C
     addiu $v0, $t2, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $t2, 0xC
    addu $t5, $v0, $zero
    addu $t6, $a1, $zero
    lwc2 $20, 0x0($t4)
    lwc2 $21, 0x0($t5)
    lwc2 $22, 0x0($t6)
    lwc2 $6, 0x0($t6)
    lhu $s7, 0xA($t3)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x14
    addu $t6, $v0, $zero
    swc2 $20, 0x0($t4)
    swc2 $21, 0x0($t5)
    swc2 $22, 0x0($t6)
    j .L801B18C0
     nop
.L801B189C:
    lw $v0, -0x8($a1)
    nop
    sw $v0, -0x3($t0)
    lw $v0, -0x4($a1)
    nop
    sw $v0, 0x5($t0)
    lw $v0, 0x0($a1)
    nop
    sw $v0, 0xD($t0)
.L801B18C0:
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B18E4
     addiu $a3, $a3, 0x1C
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B18E4:
    addiu $t0, $t0, 0x1C
.L801B18E8:
    addiu $a1, $a1, 0x14
    addiu $t9, $t9, 0x1
    slt $v0, $t9, $s2
    bne $v0, $zero, .L801B16F4
     addiu $t2, $t2, 0x14
.L801B18FC:
    lh $s2, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $t9, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $s1, $t8, $v0
    lh $v0, 0x2($t2)
    addu $a2, $t8, $v1
    blez $s2, .L801B1BB0
     addu $s0, $t8, $v0
    lui $s3, 0x800
    ori $v0, $zero, 0xE
    subu $s5, $v0, $fp
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $s6, 0xFF00
    addiu $a1, $t2, 0x14
    addiu $t0, $a3, 0x7
.L801B1944:
    addu $t4, $s1, $zero
    addu $t5, $s0, $zero
    addu $t6, $a2, $zero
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
    addu $s1, $t8, $v0
    lh $v0, 0x6($a1)
    addu $a2, $t8, $v1
    addu $s0, $t8, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B1B9C
     nop
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B19CC
     ori $v0, $zero, 0x1
    j .L801B19E4
     sw $v0, 0x4($sp)
.L801B19CC:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B19E4:
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B1B9C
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
    addu $v0, $t8, $v0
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
    srav $a0, $a0, $s5
    sll $a0, $a0, 2
    addu $a0, $a0, $s4
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $t1
    or $v0, $v0, $s3
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $s6
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lh $v0, 0xA($t3)
    nop
    beq $v0, $zero, .L801B1B44
     addiu $v0, $t2, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $t2, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $t2, 0x10
    addu $t6, $v0, $zero
    lwc2 $20, 0x0($t4)
    lwc2 $21, 0x0($t5)
    lwc2 $22, 0x0($t6)
    lwc2 $6, 0x0($t6)
    lhu $s7, 0xA($t3)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x14
    addu $t6, $v0, $zero
    swc2 $20, 0x0($t4)
    swc2 $21, 0x0($t5)
    swc2 $22, 0x0($t6)
    addu $t4, $a1, $zero
    lwc2 $6, 0x0($t4)
    lhu $s7, 0xA($t3)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x1C
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    j .L801B1B74
     nop
.L801B1B44:
    lw $v0, -0xC($a1)
    nop
    sw $v0, -0x3($t0)
    lw $v0, -0x8($a1)
    nop
    sw $v0, 0x5($t0)
    lw $v0, -0x4($a1)
    nop
    sw $v0, 0xD($t0)
    lw $v0, 0x0($a1)
    nop
    sw $v0, 0x15($t0)
.L801B1B74:
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B1B98
     addiu $a3, $a3, 0x24
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B1B98:
    addiu $t0, $t0, 0x24
.L801B1B9C:
    addiu $a1, $a1, 0x18
    addiu $t9, $t9, 0x1
    slt $v0, $t9, $s2
    bne $v0, $zero, .L801B1944
     addiu $t2, $t2, 0x18
.L801B1BB0:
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

# @routine m_alex 801B1F7C DrawAlexanderGround
# WHAT IT DOES: Draws the broken ground, darker the deeper it lies.
# HOW: The same as DrawEffectMesh, but a textured face is faded by the smallest y of its first three corners, divided by four,
#      and not by the request. Shaded faces still use the request's fade.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the
#        packets. Exit: the place behind the last packet.
.section .text.DrawAlexanderGround, "ax", @progbits
.globl DrawAlexanderGround
DrawAlexanderGround:
    addiu $sp, $sp, -0xA0
    addu $t9, $a0, $zero
    sw $s5, 0x8C($sp)
    addu $s5, $a1, $zero
    sw $fp, 0x98($sp)
    addu $fp, $a2, $zero
    sw $s7, 0x94($sp)
    sw $s6, 0x90($sp)
    sw $s4, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    lw $v0, 0x0($t9)
    addu $a2, $zero, $zero
    lw $v1, 0x0($v0)
    addiu $t8, $v0, 0x4
    addu $t2, $t8, $v1
    lh $s3, 0x0($t2)
    addiu $t2, $t2, 0x2
    lhu $v0, 0x0($t2)
    addiu $t2, $t2, 0x2
    lhu $v1, 0xC($t9)
    lh $a0, 0x0($t2)
    andi $v0, $v0, 0x19F
    or $v1, $v1, $v0
    addu $s2, $t8, $a0
    sh $v1, 0x70($sp)
    lh $v0, 0x2($t2)
    lh $v1, 0x4($t2)
    addu $s1, $t8, $v0
    blez $s3, .L801B22AC
     addu $s0, $t8, $v1
    ori $v0, $zero, 0xE
    subu $v0, $v0, $fp
    sw $v0, 0x28($sp)
    lui $s4, 0xFF
    ori $s4, $s4, 0xFFFF
    lui $s6, 0xFF00
    addiu $t1, $t2, 0x6
    addiu $t0, $a3, 0x7
.L801B2020:
    addu $t4, $s2, $zero
    addu $t5, $s1, $zero
    addu $t6, $s0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $a0, 0x2($s2)
    lh $v0, 0x2($s1)
    nop
    slt $v0, $a0, $v0
    beq $v0, $zero, .L801B2084
     addu $v1, $a0, $zero
    lh $v0, 0x2($s0)
    nop
    slt $v0, $a0, $v0
    beq $v0, $zero, .L801B2084
     nop
    j .L801B20A4
     addu $t3, $v1, $zero
.L801B2084:
    lh $v1, 0x2($s0)
    lh $v0, 0x2($s1)
    nop
    addu $a0, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B20A4
     addu $t3, $v1, $zero
    addu $t3, $a0, $zero
.L801B20A4:
    lh $v0, 0xA($t1)
    lh $v1, 0xE($t1)
    addu $s2, $t8, $v0
    lh $v0, 0xC($t1)
    addu $s0, $t8, $v1
    addu $s1, $t8, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B2298
     nop
    lw $v0, 0x4($t9)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B20FC
     ori $v0, $zero, 0x1
    j .L801B2114
     sw $v0, 0x4($sp)
.L801B20FC:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B2114:
    lw $v0, 0x4($sp)
    nop
    blez $v0, .L801B2298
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
    lw $s7, 0x28($sp)
    lw $v1, 0x0($a3)
    srav $a0, $a0, $s7
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    and $v1, $v1, $s6
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $s4
    and $v0, $v0, $s6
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
    lw $v0, 0x2($t1)
    nop
    sw $v0, 0x5($t0)
    lhu $v0, 0x6($t1)
    nop
    sh $v0, 0xD($t0)
    lhu $s7, 0x70($sp)
    lhu $v0, 0x8($t1)
    sh $s7, 0xF($t0)
    sh $v0, 0x15($t0)
    lw $v0, 0x4($t9)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B2250
     lui $v1, 0x2400
    lbu $a1, 0x0($t1)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a1, $a1, $a0
    sll $v1, $t3, 16
    beq $v1, $zero, .L801B2248
     sw $a1, 0xC($sp)
    addiu $v0, $sp, 0xC
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    sra $v0, $v1, 18
    addu $t4, $v0, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x24
    j .L801B2270
     sb $v0, 0x0($t0)
.L801B2248:
    j .L801B2270
     sw $a1, -0x3($t0)
.L801B2250:
    lw $a1, 0xC($sp)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sw $a0, -0x3($t0)
.L801B2270:
    lw $v0, 0x4($t9)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B2294
     addiu $a3, $a3, 0x20
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B2294:
    addiu $t0, $t0, 0x20
.L801B2298:
    addiu $t1, $t1, 0x10
    addiu $a2, $a2, 0x1
    slt $v0, $a2, $s3
    bne $v0, $zero, .L801B2020
     addiu $t2, $t2, 0x10
.L801B22AC:
    lh $s3, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $a2, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $s2, $t8, $v0
    lh $v0, 0x2($t2)
    addu $s0, $t8, $v1
    blez $s3, .L801B25B0
     addu $s1, $t8, $v0
    lui $s6, 0x900
    ori $v0, $zero, 0xE
    subu $v0, $v0, $fp
    sw $v0, 0x48($sp)
    lui $s4, 0xFF
    ori $s4, $s4, 0xFFFF
    addiu $t1, $t2, 0x12
    addiu $t0, $a3, 0x7
.L801B22F4:
    addu $t4, $s2, $zero
    addu $t5, $s1, $zero
    addu $t6, $s0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $a0, 0x2($s2)
    lh $v0, 0x2($s1)
    nop
    slt $v0, $a0, $v0
    beq $v0, $zero, .L801B2358
     addu $v1, $a0, $zero
    lh $v0, 0x2($s0)
    nop
    slt $v0, $a0, $v0
    beq $v0, $zero, .L801B2358
     nop
    j .L801B2378
     addu $t3, $v1, $zero
.L801B2358:
    lh $v1, 0x2($s0)
    lh $v0, 0x2($s1)
    nop
    addu $a0, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B2378
     addu $t3, $v1, $zero
    addu $t3, $a0, $zero
.L801B2378:
    lh $v0, 0x2($t1)
    lh $v1, 0x6($t1)
    addu $s2, $t8, $v0
    lh $v0, 0x4($t1)
    addu $s0, $t8, $v1
    addu $s1, $t8, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B259C
     nop
    lw $v0, 0x4($t9)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B23D0
     ori $v0, $zero, 0x1
    j .L801B23E8
     sw $v0, 0x4($sp)
.L801B23D0:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B23E8:
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B259C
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
    addu $v0, $t8, $v0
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
    sw $s6, 0x0($a3)
    lw $s7, 0x48($sp)
    nop
    srav $a0, $a0, $s7
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    and $v1, $a3, $s4
    and $v0, $v0, $s4
    or $v0, $v0, $s6
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    lui $s7, 0xFF00
    and $v0, $v0, $s7
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, -0xA($t1)
    nop
    sw $v0, 0x5($t0)
    lhu $v0, -0x6($t1)
    nop
    sh $v0, 0xD($t0)
    lhu $v0, -0x4($t1)
    nop
    sh $v0, 0x15($t0)
    lhu $s7, 0x70($sp)
    lhu $v0, -0x2($t1)
    sh $s7, 0xF($t0)
    sh $v0, 0x1D($t0)
    lw $v0, 0x4($t9)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B2550
     lui $v1, 0x2C00
    lbu $a1, 0x0($t1)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sll $v1, $t3, 16
    beq $v1, $zero, .L801B2570
     sw $a0, 0xC($sp)
    addiu $v0, $sp, 0xC
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    sra $v0, $v1, 18
    addu $t4, $v0, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x2C
    j .L801B2574
     sb $v0, 0x0($t0)
.L801B2550:
    lbu $a1, 0xA($t9)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sw $a1, 0xC($sp)
.L801B2570:
    sw $a0, -0x3($t0)
.L801B2574:
    lw $v0, 0x4($t9)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B2598
     addiu $a3, $a3, 0x28
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B2598:
    addiu $t0, $t0, 0x28
.L801B259C:
    addiu $t1, $t1, 0x14
    addiu $a2, $a2, 0x1
    slt $v0, $a2, $s3
    bne $v0, $zero, .L801B22F4
     addiu $t2, $t2, 0x14
.L801B25B0:
    lh $s3, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $a2, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $s2, $t8, $v0
    lh $v0, 0x2($t2)
    addu $s0, $t8, $v1
    blez $s3, .L801B27FC
     addu $s1, $t8, $v0
    ori $v0, $zero, 0xE
    subu $s4, $v0, $fp
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t3, 0xFF00
    addiu $a1, $t2, 0x10
    addiu $t0, $a3, 0x7
.L801B25F4:
    addu $t4, $s2, $zero
    addu $t5, $s1, $zero
    addu $t6, $s0, $zero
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
    addu $s2, $t8, $v0
    lh $v0, 0x6($a1)
    addu $s0, $t8, $v1
    addu $s1, $t8, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B27E8
     nop
    lw $v0, 0x4($t9)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B267C
     ori $v0, $zero, 0x1
    j .L801B2694
     sw $v0, 0x4($sp)
.L801B267C:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B2694:
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B27E8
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
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    and $v1, $v1, $t3
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t3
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
    lh $v0, 0xA($t9)
    nop
    beq $v0, $zero, .L801B279C
     addiu $v0, $t2, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $t2, 0xC
    addu $t5, $v0, $zero
    addu $t6, $a1, $zero
    lwc2 $20, 0x0($t4)
    lwc2 $21, 0x0($t5)
    lwc2 $22, 0x0($t6)
    lwc2 $6, 0x0($t6)
    lhu $s7, 0xA($t9)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x14
    addu $t6, $v0, $zero
    swc2 $20, 0x0($t4)
    swc2 $21, 0x0($t5)
    swc2 $22, 0x0($t6)
    j .L801B27C0
     nop
.L801B279C:
    lw $v0, -0x8($a1)
    nop
    sw $v0, -0x3($t0)
    lw $v0, -0x4($a1)
    nop
    sw $v0, 0x5($t0)
    lw $v0, 0x0($a1)
    nop
    sw $v0, 0xD($t0)
.L801B27C0:
    lw $v0, 0x4($t9)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B27E4
     addiu $a3, $a3, 0x1C
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B27E4:
    addiu $t0, $t0, 0x1C
.L801B27E8:
    addiu $a1, $a1, 0x14
    addiu $a2, $a2, 0x1
    slt $v0, $a2, $s3
    bne $v0, $zero, .L801B25F4
     addiu $t2, $t2, 0x14
.L801B27FC:
    lh $s3, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $a2, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $s2, $t8, $v0
    lh $v0, 0x2($t2)
    addu $s0, $t8, $v1
    blez $s3, .L801B2AB0
     addu $s1, $t8, $v0
    lui $t3, 0x800
    ori $v0, $zero, 0xE
    subu $s4, $v0, $fp
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $s6, 0xFF00
    addiu $a1, $t2, 0x14
    addiu $t0, $a3, 0x7
.L801B2844:
    addu $t4, $s2, $zero
    addu $t5, $s1, $zero
    addu $t6, $s0, $zero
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
    addu $s2, $t8, $v0
    lh $v0, 0x6($a1)
    addu $s0, $t8, $v1
    addu $s1, $t8, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B2A9C
     nop
    lw $v0, 0x4($t9)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B28CC
     ori $v0, $zero, 0x1
    j .L801B28E4
     sw $v0, 0x4($sp)
.L801B28CC:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B28E4:
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B2A9C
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
    addu $v0, $t8, $v0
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
    sw $t3, 0x0($a3)
    srav $a0, $a0, $s4
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $t1
    or $v0, $v0, $t3
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $s6
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lh $v0, 0xA($t9)
    nop
    beq $v0, $zero, .L801B2A44
     addiu $v0, $t2, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $t2, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $t2, 0x10
    addu $t6, $v0, $zero
    lwc2 $20, 0x0($t4)
    lwc2 $21, 0x0($t5)
    lwc2 $22, 0x0($t6)
    lwc2 $6, 0x0($t6)
    lhu $s7, 0xA($t9)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x14
    addu $t6, $v0, $zero
    swc2 $20, 0x0($t4)
    swc2 $21, 0x0($t5)
    swc2 $22, 0x0($t6)
    addu $t4, $a1, $zero
    lwc2 $6, 0x0($t4)
    lhu $s7, 0xA($t9)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x1C
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    j .L801B2A74
     nop
.L801B2A44:
    lw $v0, -0xC($a1)
    nop
    sw $v0, -0x3($t0)
    lw $v0, -0x8($a1)
    nop
    sw $v0, 0x5($t0)
    lw $v0, -0x4($a1)
    nop
    sw $v0, 0xD($t0)
    lw $v0, 0x0($a1)
    nop
    sw $v0, 0x15($t0)
.L801B2A74:
    lw $v0, 0x4($t9)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B2A98
     addiu $a3, $a3, 0x24
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B2A98:
    addiu $t0, $t0, 0x24
.L801B2A9C:
    addiu $a1, $a1, 0x18
    addiu $a2, $a2, 0x1
    slt $v0, $a2, $s3
    bne $v0, $zero, .L801B2844
     addiu $t2, $t2, 0x18
.L801B2AB0:
    addu $v0, $a3, $zero
    lw $fp, 0x98($sp)
    lw $s7, 0x94($sp)
    lw $s6, 0x90($sp)
    lw $s5, 0x8C($sp)
    lw $s4, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop
