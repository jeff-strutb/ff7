# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_odin2 801B114C DrawOdinSwordAfterimageModel
# WHAT IT DOES: Draws one part of an actor's body from its mesh, with the palette and the place in the texture that are asked for.
# HOW: Goes through the four lists. A face is left out when a corner lies too far out or when it shows its back, unless both sides are wanted.
#      The depth of its middle gives its place in the order. The palette's row and the scroll are added to the texture places of the face. A fade
#      mixes the colours with the far colour; textured faces are faded only when they use their own shade.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets.
# Exit: the place behind the last packet.
.section .text.DrawOdinSwordAfterimageModel, "ax", @progbits
.globl DrawOdinSwordAfterimageModel
DrawOdinSwordAfterimageModel:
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
    lh $s3, 0x0($t2)
    addiu $t2, $t2, 0x2
    lhu $v0, 0x0($t2)
    addiu $t2, $t2, 0x2
    lhu $v1, 0xC($t3)
    lh $a0, 0x0($t2)
    andi $v0, $v0, 0x19F
    addu $v1, $v1, $v0
    addu $s2, $t8, $a0
    sh $v1, 0x38($sp)
    lh $v0, 0x2($t2)
    lh $v1, 0x4($t2)
    addu $s0, $t8, $v0
    addu $a2, $t8, $v1
    lh $v0, 0xE($t3)
    lh $v1, 0x8($t3)
    sll $v0, $v0, 16
    blez $s3, .L801B1448
     or $s1, $v0, $v1
    ori $v0, $zero, 0xE
    lw $s7, 0x10($sp)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $s6, 0xFF00
    lui $s4, 0x2400
    addiu $t0, $t2, 0x6
    addiu $a1, $a3, 0x7
    subu $fp, $v0, $s7
.L801B1204:
    addu $t4, $s2, $zero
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
    addu $s2, $t8, $v0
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
    bne $v0, $zero, .L801B1434
     nop
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B128C
     ori $v0, $zero, 0x1
    j .L801B12A4
     sw $v0, 0x4($sp)
.L801B128C:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B12A4:
    lw $v0, 0x4($sp)
    nop
    blez $v0, .L801B1434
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
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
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
    lw $v0, 0x2($t0)
    nop
    addu $v0, $s1, $v0
    sw $v0, 0x5($a1)
    lhu $v0, 0x6($t0)
    nop
    addu $v0, $v0, $s1
    sh $v0, 0xD($a1)
    lhu $v0, 0x8($t0)
    lhu $s7, 0x38($sp)
    addu $v0, $v0, $s1
    sh $s7, 0xF($a1)
    sh $v0, 0x15($a1)
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B13EC
     nop
    lbu $a0, 0x0($t0)
    nop
    sll $v1, $a0, 16
    sll $v0, $a0, 8
    or $v0, $v0, $s4
    or $v1, $v1, $v0
    lh $v0, 0xA($t3)
    or $a0, $a0, $v1
    beq $v0, $zero, .L801B13E4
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
    j .L801B140C
     sb $v0, 0x0($a1)
.L801B13E4:
    j .L801B140C
     sw $a0, -0x3($a1)
.L801B13EC:
    lw $a0, 0xC($sp)
    nop
    sll $v1, $a0, 16
    sll $v0, $a0, 8
    or $v0, $v0, $s4
    or $v1, $v1, $v0
    or $v1, $v1, $a0
    sw $v1, -0x3($a1)
.L801B140C:
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B1430
     addiu $a3, $a3, 0x20
    lbu $v0, 0x0($a1)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($a1)
.L801B1430:
    addiu $a1, $a1, 0x20
.L801B1434:
    addiu $t0, $t0, 0x10
    addiu $t9, $t9, 0x1
    slt $v0, $t9, $s3
    bne $v0, $zero, .L801B1204
     addiu $t2, $t2, 0x10
.L801B1448:
    lh $s3, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $t9, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $s2, $t8, $v0
    lh $v0, 0x2($t2)
    addu $a2, $t8, $v1
    blez $s3, .L801B1704
     addu $s0, $t8, $v0
    lui $s6, 0x900
    ori $v0, $zero, 0xE
    lw $s7, 0x10($sp)
    lui $s4, 0xFF
    ori $s4, $s4, 0xFFFF
    addiu $t1, $t2, 0x12
    addiu $t0, $a3, 0x7
    subu $fp, $v0, $s7
.L801B1490:
    addu $t4, $s2, $zero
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
    addu $s2, $t8, $v0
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
    bne $v0, $zero, .L801B16F0
     nop
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B1518
     ori $v0, $zero, 0x1
    j .L801B1530
     sw $v0, 0x4($sp)
.L801B1518:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B1530:
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B16F0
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
    and $v0, $v0, $s4
    or $v0, $v0, $s6
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $s4
    and $v0, $v0, $s7
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, -0xA($t1)
    nop
    addu $v0, $s1, $v0
    sw $v0, 0x5($t0)
    lhu $v0, -0x6($t1)
    nop
    addu $v0, $v0, $s1
    sh $v0, 0xD($t0)
    lhu $v0, -0x4($t1)
    nop
    addu $v0, $v0, $s1
    sh $v0, 0x15($t0)
    lhu $v0, -0x2($t1)
    lhu $s7, 0x38($sp)
    addu $v0, $v0, $s1
    sh $s7, 0xF($t0)
    sh $v0, 0x1D($t0)
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B16A4
     lui $v1, 0x2C00
    lbu $a1, 0x0($t1)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    lh $v0, 0xA($t3)
    or $a0, $a0, $a1
    beq $v0, $zero, .L801B16C4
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
    j .L801B16C8
     sb $v0, 0x0($t0)
.L801B16A4:
    lbu $a1, 0xA($t3)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sw $a1, 0xC($sp)
.L801B16C4:
    sw $a0, -0x3($t0)
.L801B16C8:
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B16EC
     addiu $a3, $a3, 0x28
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B16EC:
    addiu $t0, $t0, 0x28
.L801B16F0:
    addiu $t1, $t1, 0x14
    addiu $t9, $t9, 0x1
    slt $v0, $t9, $s3
    bne $v0, $zero, .L801B1490
     addiu $t2, $t2, 0x14
.L801B1704:
    lh $s3, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $t9, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $s2, $t8, $v0
    lh $v0, 0x2($t2)
    addu $a2, $t8, $v1
    blez $s3, .L801B1954
     addu $s0, $t8, $v0
    ori $v0, $zero, 0xE
    lw $s7, 0x10($sp)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $s1, 0xFF00
    addiu $a1, $t2, 0x10
    addiu $t0, $a3, 0x7
    subu $s4, $v0, $s7
.L801B174C:
    addu $t4, $s2, $zero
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
    addu $s2, $t8, $v0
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
    bne $v0, $zero, .L801B1940
     nop
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B17D4
     ori $v0, $zero, 0x1
    j .L801B17EC
     sw $v0, 0x4($sp)
.L801B17D4:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B17EC:
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B1940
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
    and $v1, $v1, $s1
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $s1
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
    beq $v0, $zero, .L801B18F4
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
    j .L801B1918
     nop
.L801B18F4:
    lw $v0, -0x8($a1)
    nop
    sw $v0, -0x3($t0)
    lw $v0, -0x4($a1)
    nop
    sw $v0, 0x5($t0)
    lw $v0, 0x0($a1)
    nop
    sw $v0, 0xD($t0)
.L801B1918:
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B193C
     addiu $a3, $a3, 0x1C
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B193C:
    addiu $t0, $t0, 0x1C
.L801B1940:
    addiu $a1, $a1, 0x14
    addiu $t9, $t9, 0x1
    slt $v0, $t9, $s3
    bne $v0, $zero, .L801B174C
     addiu $t2, $t2, 0x14
.L801B1954:
    lh $s3, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $t9, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $s2, $t8, $v0
    lh $v0, 0x2($t2)
    addu $a2, $t8, $v1
    blez $s3, .L801B1C0C
     addu $s0, $t8, $v0
    lui $s1, 0x800
    ori $v0, $zero, 0xE
    lw $s7, 0x10($sp)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $s6, 0xFF00
    addiu $a1, $t2, 0x14
    addiu $t0, $a3, 0x7
    subu $s4, $v0, $s7
.L801B19A0:
    addu $t4, $s2, $zero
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
    addu $s2, $t8, $v0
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
    bne $v0, $zero, .L801B1BF8
     nop
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B1A28
     ori $v0, $zero, 0x1
    j .L801B1A40
     sw $v0, 0x4($sp)
.L801B1A28:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B1A40:
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B1BF8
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
    sw $s1, 0x0($a3)
    srav $a0, $a0, $s4
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $t1
    or $v0, $v0, $s1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $s6
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lh $v0, 0xA($t3)
    nop
    beq $v0, $zero, .L801B1BA0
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
    j .L801B1BD0
     nop
.L801B1BA0:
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
.L801B1BD0:
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B1BF4
     addiu $a3, $a3, 0x24
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B1BF4:
    addiu $t0, $t0, 0x24
.L801B1BF8:
    addiu $a1, $a1, 0x18
    addiu $t9, $t9, 0x1
    slt $v0, $t9, $s3
    bne $v0, $zero, .L801B19A0
     addiu $t2, $t2, 0x18
.L801B1C0C:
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

# @routine m_odin2 801B1C40 DrawOdinSwordGlow
# WHAT IT DOES: Draws the glow round the summon's sword.
# HOW: As the routine before, but only the two lists of shaded faces are drawn; the lists of textured ones have to be empty. Every face is drawn
#      as if it lay 96 nearer, but not nearer than 64.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets.
# Exit: the place behind the last packet.
.section .text.DrawOdinSwordGlow, "ax", @progbits
.globl DrawOdinSwordGlow
DrawOdinSwordGlow:
    addiu $sp, $sp, -0x40
    addu $t8, $a0, $zero
    sw $s4, 0x30($sp)
    addu $s4, $a1, $zero
    sw $s6, 0x38($sp)
    addu $s6, $a2, $zero
    sw $s7, 0x3C($sp)
    sw $s5, 0x34($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    lw $v0, 0x0($t8)
    addu $t9, $zero, $zero
    lw $v1, 0x0($v0)
    addiu $t3, $v0, 0x4
    addu $t1, $t3, $v1
    addiu $t1, $t1, 0x8
    lh $s2, 0x0($t1)
    addiu $t1, $t1, 0x4
    lh $v0, 0x0($t1)
    lh $v1, 0x4($t1)
    addu $s0, $t3, $v0
    lh $v0, 0x2($t1)
    addu $a1, $t3, $v1
    blez $s2, .L801B1EF4
     addu $a2, $t3, $v0
    ori $v0, $zero, 0xE
    subu $s5, $v0, $s6
    lui $s1, 0xFF
    ori $s1, $s1, 0xFFFF
    lui $s3, 0xFF00
    addiu $t0, $t1, 0x10
    addiu $t2, $a3, 0x7
.L801B1CC8:
    addu $t4, $s0, $zero
    addu $t5, $a2, $zero
    addu $t6, $a1, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0x4($t0)
    lh $v1, 0x8($t0)
    addu $s0, $t3, $v0
    lh $v0, 0x6($t0)
    addu $a1, $t3, $v1
    addu $a2, $t3, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B1EE0
     nop
    lw $v0, 0x4($t8)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B1D50
     ori $v0, $zero, 0x1
    j .L801B1D68
     sw $v0, 0x4($sp)
.L801B1D50:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B1D68:
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B1EE0
     nop
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v0, 0x600
    sw $v0, 0x0($a3)
    addiu $v0, $sp, 0x8
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lw $v0, 0x8($sp)
    nop
    addiu $v0, $v0, -0x60
    sw $v0, 0x8($sp)
    slti $v0, $v0, 0x40
    beq $v0, $zero, .L801B1DB8
     ori $v0, $zero, 0x40
    sw $v0, 0x8($sp)
.L801B1DB8:
    lw $a0, 0x8($sp)
    lw $v1, 0x0($a3)
    srav $a0, $a0, $s5
    sll $a0, $a0, 2
    addu $a0, $a0, $s4
    lw $v0, 0x0($a0)
    and $v1, $v1, $s3
    and $v0, $v0, $s1
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $s1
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
    lh $v0, 0xA($t8)
    nop
    beq $v0, $zero, .L801B1E94
     addiu $v0, $t1, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $t1, 0xC
    addu $t5, $v0, $zero
    addu $t6, $t0, $zero
    lwc2 $20, 0x0($t4)
    lwc2 $21, 0x0($t5)
    lwc2 $22, 0x0($t6)
    lwc2 $6, 0x0($t6)
    lhu $s7, 0xA($t8)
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
    ori $v0, $zero, 0x30
    j .L801B1EB8
     sb $v0, 0x0($t2)
.L801B1E94:
    lw $v0, -0x8($t0)
    nop
    sw $v0, -0x3($t2)
    lw $v0, -0x4($t0)
    nop
    sw $v0, 0x5($t2)
    lw $v0, 0x0($t0)
    nop
    sw $v0, 0xD($t2)
.L801B1EB8:
    lw $v0, 0x4($t8)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B1EDC
     addiu $a3, $a3, 0x1C
    lbu $v0, 0x0($t2)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t2)
.L801B1EDC:
    addiu $t2, $t2, 0x1C
.L801B1EE0:
    addiu $t0, $t0, 0x14
    addiu $t9, $t9, 0x1
    slt $v0, $t9, $s2
    bne $v0, $zero, .L801B1CC8
     addiu $t1, $t1, 0x14
.L801B1EF4:
    lh $s2, 0x0($t1)
    addiu $t1, $t1, 0x4
    addu $t9, $zero, $zero
    lh $v0, 0x0($t1)
    lh $v1, 0x4($t1)
    addu $s0, $t3, $v0
    lh $v0, 0x2($t1)
    addu $a1, $t3, $v1
    blez $s2, .L801B21D0
     addu $a2, $t3, $v0
    lui $s3, 0x800
    ori $v0, $zero, 0xE
    subu $s5, $v0, $s6
    lui $s1, 0xFF
    ori $s1, $s1, 0xFFFF
    lui $s6, 0xFF00
    addiu $t0, $t1, 0x14
    addiu $t2, $a3, 0x7
.L801B1F3C:
    addu $t4, $s0, $zero
    addu $t5, $a2, $zero
    addu $t6, $a1, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0x4($t0)
    lh $v1, 0x8($t0)
    addu $s0, $t3, $v0
    lh $v0, 0x6($t0)
    addu $a1, $t3, $v1
    addu $a2, $t3, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B21BC
     nop
    lw $v0, 0x4($t8)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B1FC4
     ori $v0, $zero, 0x1
    j .L801B1FDC
     sw $v0, 0x4($sp)
.L801B1FC4:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B1FDC:
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B21BC
     addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lh $v0, -0xE($t0)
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
    lw $v0, 0x8($sp)
    nop
    addiu $v0, $v0, -0x60
    sw $v0, 0x8($sp)
    slti $v0, $v0, 0x40
    beq $v0, $zero, .L801B2078
     and $v1, $a3, $s1
    ori $v0, $zero, 0x40
    sw $v0, 0x8($sp)
.L801B2078:
    lw $a0, 0x8($sp)
    sw $s3, 0x0($a3)
    srav $a0, $a0, $s5
    sll $a0, $a0, 2
    addu $a0, $a0, $s4
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $s1
    or $v0, $v0, $s3
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $s6
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lh $v0, 0xA($t8)
    nop
    beq $v0, $zero, .L801B2164
     addiu $v0, $t1, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $t1, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $t1, 0x10
    addu $t6, $v0, $zero
    lwc2 $20, 0x0($t4)
    lwc2 $21, 0x0($t5)
    lwc2 $22, 0x0($t6)
    lwc2 $6, 0x0($t6)
    lhu $s7, 0xA($t8)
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
    addu $t4, $t0, $zero
    lwc2 $6, 0x0($t4)
    lhu $s7, 0xA($t8)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x1C
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x38
    j .L801B2194
     sb $v0, 0x0($t2)
.L801B2164:
    lw $v0, -0xC($t0)
    nop
    sw $v0, -0x3($t2)
    lw $v0, -0x8($t0)
    nop
    sw $v0, 0x5($t2)
    lw $v0, -0x4($t0)
    nop
    sw $v0, 0xD($t2)
    lw $v0, 0x0($t0)
    nop
    sw $v0, 0x15($t2)
.L801B2194:
    lw $v0, 0x4($t8)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B21B8
     addiu $a3, $a3, 0x24
    lbu $v0, 0x0($t2)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t2)
.L801B21B8:
    addiu $t2, $t2, 0x24
.L801B21BC:
    addiu $t0, $t0, 0x18
    addiu $t9, $t9, 0x1
    slt $v0, $t9, $s2
    bne $v0, $zero, .L801B1F3C
     addiu $t1, $t1, 0x18
.L801B21D0:
    addu $v0, $a3, $zero
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
