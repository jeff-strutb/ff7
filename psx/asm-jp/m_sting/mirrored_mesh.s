# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sting 801B0B40 DrawMirroredMesh
# WHAT IT DOES: Draws an effect's mesh with its textures upside down.
# HOW: Goes through the four lists. A face is left out when a corner lies too far out or when it shows its back, unless both
#      sides are wanted. The depth of its middle gives its place in the order. A fade mixes the colours with the far
#      colour; textured faces are faded only when they use their own shade. The rows of a texture are counted from the
#      other end.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the
#        packets. Exit: the place behind the last packet.
.section .text.DrawMirroredMesh, "ax", @progbits
.globl DrawMirroredMesh
DrawMirroredMesh:
    addiu $sp, $sp, -0x68
    addu $t3, $a0, $zero
    sw $s5, 0x54($sp)
    addu $s5, $a1, $zero
    sw $fp, 0x60($sp)
    sw $s7, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sw $a2, 0x10($sp)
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
    or $v1, $v1, $v0
    addu $s1, $t8, $a0
    sh $v1, 0x38($sp)
    lh $v0, 0x2($t2)
    lh $v1, 0x4($t2)
    addu $s0, $t8, $v0
    blez $s2, .L801B0E44
     addu $a2, $t8, $v1
    ori $v0, $zero, 0xE
    lw $s7, 0x10($sp)
    lui $s3, 0xFF
    ori $s3, $s3, 0xFFFF
    lui $s6, 0xFF00
    ori $s4, $zero, 0xFE
    addiu $t1, $t2, 0x6
    addiu $t0, $a3, 0x7
    subu $fp, $v0, $s7
.L801B0BE8:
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
    lh $v0, 0xA($t1)
    lh $v1, 0xE($t1)
    addu $s1, $t8, $v0
    lh $v0, 0xC($t1)
    addu $a2, $t8, $v1
    addu $s0, $t8, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0E30
     nop
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B0C70
     ori $v0, $zero, 0x1
    j .L801B0C88
     sw $v0, 0x4($sp)
.L801B0C70:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B0C88:
    lw $v0, 0x4($sp)
    nop
    blez $v0, .L801B0E30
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
    srav $a0, $a0, $fp
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    and $v1, $v1, $s6
    and $v0, $v0, $s3
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $s3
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
    lhu $v1, 0x8($t1)
    lbu $v0, 0x6($t0)
    lhu $s7, 0x38($sp)
    subu $v0, $s4, $v0
    sb $v0, 0x6($t0)
    lbu $v0, 0xE($t0)
    sh $v1, 0x15($t0)
    lbu $v1, 0x16($t0)
    sh $s7, 0xF($t0)
    subu $v0, $s4, $v0
    subu $v1, $s4, $v1
    sb $v0, 0xE($t0)
    sb $v1, 0x16($t0)
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B0DE8
     lui $v1, 0x2400
    lbu $a1, 0x0($t1)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    lh $v0, 0xA($t3)
    or $a1, $a1, $a0
    beq $v0, $zero, .L801B0DE0
     sw $a1, 0xC($sp)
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
    j .L801B0E08
     sb $v0, 0x0($t0)
.L801B0DE0:
    j .L801B0E08
     sw $a1, -0x3($t0)
.L801B0DE8:
    lw $a1, 0xC($sp)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sw $a0, -0x3($t0)
.L801B0E08:
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B0E2C
     addiu $a3, $a3, 0x20
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B0E2C:
    addiu $t0, $t0, 0x20
.L801B0E30:
    addiu $t1, $t1, 0x10
    addiu $t9, $t9, 0x1
    slt $v0, $t9, $s2
    bne $v0, $zero, .L801B0BE8
     addiu $t2, $t2, 0x10
.L801B0E44:
    lh $s2, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $t9, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $s1, $t8, $v0
    lh $v0, 0x2($t2)
    addu $a2, $t8, $v1
    blez $s2, .L801B1120
     addu $s0, $t8, $v0
    lui $s6, 0x900
    ori $v0, $zero, 0xE
    lw $s7, 0x10($sp)
    lui $s3, 0xFF
    ori $s3, $s3, 0xFFFF
    ori $s4, $zero, 0xFE
    addiu $t1, $t2, 0x12
    addiu $t0, $a3, 0x7
    subu $fp, $v0, $s7
.L801B0E90:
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
    bne $v0, $zero, .L801B110C
     nop
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B0F18
     ori $v0, $zero, 0x1
    j .L801B0F30
     sw $v0, 0x4($sp)
.L801B0F18:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B0F30:
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B110C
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
    srav $a0, $a0, $fp
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    lui $s7, 0xFF00
    and $v0, $v0, $s3
    or $v0, $v0, $s6
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $s3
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
    lbu $v1, 0xE($t0)
    sh $v0, 0x15($t0)
    lhu $a0, -0x2($t1)
    lbu $v0, 0x6($t0)
    lhu $s7, 0x38($sp)
    subu $v0, $s4, $v0
    sb $v0, 0x6($t0)
    lbu $v0, 0x16($t0)
    subu $v1, $s4, $v1
    sb $v1, 0xE($t0)
    sh $a0, 0x1D($t0)
    lbu $v1, 0x1E($t0)
    sh $s7, 0xF($t0)
    subu $v0, $s4, $v0
    subu $v1, $s4, $v1
    sb $v0, 0x16($t0)
    sb $v1, 0x1E($t0)
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B10C0
     lui $v1, 0x2C00
    lbu $a1, 0x0($t1)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    lh $v0, 0xA($t3)
    or $a0, $a0, $a1
    beq $v0, $zero, .L801B10E0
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
    j .L801B10E4
     sb $v0, 0x0($t0)
.L801B10C0:
    lbu $a1, 0xA($t3)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sw $a1, 0xC($sp)
.L801B10E0:
    sw $a0, -0x3($t0)
.L801B10E4:
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B1108
     addiu $a3, $a3, 0x28
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B1108:
    addiu $t0, $t0, 0x28
.L801B110C:
    addiu $t1, $t1, 0x14
    addiu $t9, $t9, 0x1
    slt $v0, $t9, $s2
    bne $v0, $zero, .L801B0E90
     addiu $t2, $t2, 0x14
.L801B1120:
    lh $s2, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $t9, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $s1, $t8, $v0
    lh $v0, 0x2($t2)
    addu $a2, $t8, $v1
    blez $s2, .L801B1370
     addu $s0, $t8, $v0
    ori $v0, $zero, 0xE
    lw $s7, 0x10($sp)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $s3, 0xFF00
    addiu $a1, $t2, 0x10
    addiu $t0, $a3, 0x7
    subu $s4, $v0, $s7
.L801B1168:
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
    bne $v0, $zero, .L801B135C
     nop
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B11F0
     ori $v0, $zero, 0x1
    j .L801B1208
     sw $v0, 0x4($sp)
.L801B11F0:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B1208:
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B135C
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
    beq $v0, $zero, .L801B1310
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
    j .L801B1334
     nop
.L801B1310:
    lw $v0, -0x8($a1)
    nop
    sw $v0, -0x3($t0)
    lw $v0, -0x4($a1)
    nop
    sw $v0, 0x5($t0)
    lw $v0, 0x0($a1)
    nop
    sw $v0, 0xD($t0)
.L801B1334:
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B1358
     addiu $a3, $a3, 0x1C
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B1358:
    addiu $t0, $t0, 0x1C
.L801B135C:
    addiu $a1, $a1, 0x14
    addiu $t9, $t9, 0x1
    slt $v0, $t9, $s2
    bne $v0, $zero, .L801B1168
     addiu $t2, $t2, 0x14
.L801B1370:
    lh $s2, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $t9, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $s1, $t8, $v0
    lh $v0, 0x2($t2)
    addu $a2, $t8, $v1
    blez $s2, .L801B1628
     addu $s0, $t8, $v0
    lui $s3, 0x800
    ori $v0, $zero, 0xE
    lw $s7, 0x10($sp)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $s6, 0xFF00
    addiu $a1, $t2, 0x14
    addiu $t0, $a3, 0x7
    subu $s4, $v0, $s7
.L801B13BC:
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
    bne $v0, $zero, .L801B1614
     nop
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B1444
     ori $v0, $zero, 0x1
    j .L801B145C
     sw $v0, 0x4($sp)
.L801B1444:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B145C:
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B1614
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
    srav $a0, $a0, $s4
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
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
    beq $v0, $zero, .L801B15BC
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
    j .L801B15EC
     nop
.L801B15BC:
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
.L801B15EC:
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B1610
     addiu $a3, $a3, 0x24
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B1610:
    addiu $t0, $t0, 0x24
.L801B1614:
    addiu $a1, $a1, 0x18
    addiu $t9, $t9, 0x1
    slt $v0, $t9, $s2
    bne $v0, $zero, .L801B13BC
     addiu $t2, $t2, 0x18
.L801B1628:
    addu $v0, $a3, $zero
    lw $fp, 0x60($sp)
    lw $s7, 0x5C($sp)
    lw $s6, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop
