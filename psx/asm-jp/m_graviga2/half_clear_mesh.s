# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_graviga2 801B0020 DrawDemi3AllModel
# WHAT IT DOES: Draws a mesh with half clear shaded faces.
# HOW: Goes through the four lists of the mesh. A face is left out when a corner lies too far out or when it shows its back. Textured faces are
#      drawn at half light. A shaded face stands between two packets: one that makes it take its colour away from the picture, and one that
#      lets what follows add its own again. Its colours go to the far colour by the request's fade.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets.
# Exit: the place behind the last packet.
.section .text.DrawDemi3AllModel, "ax", @progbits
.globl DrawDemi3AllModel
DrawDemi3AllModel:
    addiu $sp, $sp, -0x60
    sw $s4, 0x48($sp)
    addu $s4, $a0, $zero
    sw $s5, 0x4C($sp)
    addu $s5, $a1, $zero
    sw $fp, 0x58($sp)
    sw $s7, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sw $a2, 0x30($sp)
    lw $v0, 0x0($s4)
    addu $a1, $zero, $zero
    lw $v1, 0x0($v0)
    addiu $t9, $v0, 0x4
    addu $t3, $t9, $v1
    lh $s2, 0x0($t3)
    addiu $t3, $t3, 0x2
    lhu $v0, 0x0($t3)
    addiu $t3, $t3, 0x2
    lhu $v1, 0xC($s4)
    lh $a0, 0x0($t3)
    andi $v0, $v0, 0x1F
    or $t8, $v1, $v0
    addu $s1, $t9, $a0
    lh $v0, 0x2($t3)
    lh $v1, 0x4($t3)
    addu $s0, $t9, $v0
    blez $s2, .L801B0214
     addu $a2, $t9, $v1
    ori $v0, $zero, 0xE
    lw $s7, 0x30($sp)
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $s3, 0xFF00
    addiu $t0, $t3, 0xE
    addiu $t1, $a3, 0x4
    subu $s6, $v0, $s7
.L801B00C0:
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
    lh $v0, 0x2($t0)
    lh $v1, 0x6($t0)
    addu $s1, $t9, $v0
    lh $v0, 0x4($t0)
    addu $a2, $t9, $v1
    addu $s0, $t9, $v0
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
    bne $v0, $zero, .L801B0204
     addiu $t3, $t3, 0x10
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x4($sp)
    nop
    blez $v0, .L801B0204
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
    srav $a0, $a0, $s6
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    and $v1, $v1, $s3
    and $v0, $v0, $t2
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t2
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
    lw $v0, -0x6($t0)
    lui $v1, 0x2480
    sw $v0, 0x8($t1)
    lhu $v0, -0x2($t0)
    ori $v1, $v1, 0x8080
    sh $v0, 0x10($t1)
    lhu $v0, 0x0($t0)
    addiu $a3, $a3, 0x20
    sh $t8, 0x12($t1)
    sw $v1, 0x0($t1)
    sh $v0, 0x18($t1)
    addiu $t1, $t1, 0x20
.L801B0204:
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $s2
    bne $v0, $zero, .L801B00C0
     addiu $t0, $t0, 0x10
.L801B0214:
    lh $s2, 0x0($t3)
    addiu $t3, $t3, 0x4
    addu $a1, $zero, $zero
    lh $v0, 0x0($t3)
    lh $v1, 0x4($t3)
    addu $s1, $t9, $v0
    lh $v0, 0x2($t3)
    addu $a2, $t9, $v1
    blez $s2, .L801B03E4
     addu $s0, $t9, $v0
    lui $s3, 0x900
    ori $v0, $zero, 0xE
    lw $s7, 0x30($sp)
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $fp, 0xFF00
    addiu $t0, $t3, 0x10
    addiu $t1, $a3, 0x4
    subu $s6, $v0, $s7
.L801B0260:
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
    lh $v0, 0x4($t0)
    lh $v1, 0x8($t0)
    addu $s1, $t9, $v0
    lh $v0, 0x6($t0)
    addu $a2, $t9, $v1
    addu $s0, $t9, $v0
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
    bne $v0, $zero, .L801B03D4
     addiu $t3, $t3, 0x14
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B03D4
     addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lh $v0, -0xA($t0)
    nop
    addu $v0, $t9, $v0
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
    srav $a0, $a0, $s6
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $t2
    or $v0, $v0, $s3
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t2
    and $v0, $v0, $fp
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, -0x8($t0)
    nop
    sw $v0, 0x8($t1)
    lhu $v0, -0x4($t0)
    addiu $a3, $a3, 0x28
    sh $v0, 0x10($t1)
    lhu $v0, -0x2($t0)
    lui $v1, 0x2C80
    sh $v0, 0x18($t1)
    lhu $v0, 0x0($t0)
    ori $v1, $v1, 0x8080
    sh $t8, 0x12($t1)
    sw $v1, 0x0($t1)
    sh $v0, 0x20($t1)
    addiu $t1, $t1, 0x28
.L801B03D4:
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $s2
    bne $v0, $zero, .L801B0260
     addiu $t0, $t0, 0x14
.L801B03E4:
    lh $s2, 0x0($t3)
    addiu $t3, $t3, 0x4
    addu $a1, $zero, $zero
    lh $v0, 0x0($t3)
    lh $v1, 0x4($t3)
    addu $s1, $t9, $v0
    lh $v0, 0x2($t3)
    addu $a2, $t9, $v1
    blez $s2, .L801B067C
     addu $s0, $t9, $v0
    lui $s3, 0x200
    ori $v0, $zero, 0xE
    lw $s7, 0x30($sp)
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $t8, 0xFF00
    lui $s6, 0x600
    addiu $t1, $t3, 0x10
    subu $fp, $v0, $s7
.L801B0430:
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
    lh $v0, 0x4($t1)
    lh $v1, 0x8($t1)
    addu $s1, $t9, $v0
    lh $v0, 0x6($t1)
    addu $a2, $t9, $v1
    addu $s0, $t9, $v0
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
    bne $v0, $zero, .L801B0668
     addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B0668
     nop
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $sp, 0x8
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    addu $t0, $a3, $zero
    lui $v0, 0xE100
    lw $a0, 0x8($sp)
    ori $v0, $v0, 0x240
    sw $s3, 0x0($t0)
    lw $v1, 0x0($t0)
    addiu $a3, $t0, 0xC
    sw $v0, 0x4($t0)
    sw $zero, 0x8($t0)
    srav $a0, $a0, $fp
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    and $v1, $v1, $t8
    and $v0, $v0, $t2
    or $v1, $v1, $v0
    sw $v1, 0x0($t0)
    lw $v0, 0x0($a0)
    and $v1, $t0, $t2
    and $v0, $v0, $t8
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $a0, 0x0($t0)
    lw $v0, 0x0($t0)
    and $v1, $a3, $t2
    sw $s6, 0xC($t0)
    and $a0, $a0, $t8
    or $a0, $a0, $v1
    and $v0, $v0, $t2
    or $v0, $v0, $s6
    sw $v0, 0xC($t0)
    addiu $v0, $t0, 0x14
    sw $a0, 0x0($t0)
    addu $t4, $v0, $zero
    addiu $v0, $t0, 0x1C
    addu $t5, $v0, $zero
    addiu $v0, $t0, 0x24
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lh $v0, 0xA($s4)
    nop
    blez $v0, .L801B05F8
     addiu $v0, $t3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $t3, 0xC
    addu $t5, $v0, $zero
    addu $t6, $t1, $zero
    lwc2 $20, 0x0($t4)
    lwc2 $21, 0x0($t5)
    lwc2 $22, 0x0($t6)
    lwc2 $6, 0x0($t6)
    lhu $s7, 0xA($s4)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $v0, $t0, 0x10
    addu $t4, $v0, $zero
    addiu $v0, $t0, 0x18
    addu $t5, $v0, $zero
    addiu $v0, $t0, 0x20
    addu $t6, $v0, $zero
    swc2 $20, 0x0($t4)
    swc2 $21, 0x0($t5)
    swc2 $22, 0x0($t6)
    ori $v0, $zero, 0x32
    j .L801B0620
     sb $v0, 0x13($t0)
.L801B05F8:
    lw $v0, -0x8($t1)
    nop
    or $v0, $v0, $s3
    sw $v0, 0x10($t0)
    lw $v0, -0x4($t1)
    nop
    sw $v0, 0x18($t0)
    lw $v0, 0x0($t1)
    nop
    sw $v0, 0x20($t0)
.L801B0620:
    lui $v0, 0xE100
    sw $s3, 0x1C($a3)
    lw $a0, 0x1C($a3)
    ori $v0, $v0, 0x220
    sw $v0, 0x20($a3)
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a3)
    addiu $t0, $a3, 0x1C
    sw $zero, 0x24($a3)
    and $a0, $a0, $t8
    and $v0, $v0, $t2
    or $a0, $a0, $v0
    and $v1, $v1, $t8
    and $v0, $t0, $t2
    or $v1, $v1, $v0
    sw $a0, 0x1C($a3)
    sw $v1, 0x0($a3)
    addiu $a3, $a3, 0x28
.L801B0668:
    addiu $t1, $t1, 0x14
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $s2
    bne $v0, $zero, .L801B0430
     addiu $t3, $t3, 0x14
.L801B067C:
    lh $s2, 0x0($t3)
    addiu $t3, $t3, 0x4
    addu $a1, $zero, $zero
    lh $v0, 0x0($t3)
    lh $v1, 0x4($t3)
    addu $s1, $t9, $v0
    lh $v0, 0x2($t3)
    addu $a2, $t9, $v1
    blez $s2, .L801B099C
     addu $s0, $t9, $v0
    lui $s6, 0x200
    ori $v0, $zero, 0xE
    lui $t8, 0xFF
    ori $t8, $t8, 0xFFFF
    lui $s3, 0xFF00
    addiu $t2, $t3, 0x14
    lw $s7, 0x30($sp)
    addiu $t1, $a3, 0x24
    subu $v0, $v0, $s7
    sw $v0, 0x30($sp)
.L801B06CC:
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
    lh $v0, 0x4($t2)
    lh $v1, 0x8($t2)
    addu $s1, $t9, $v0
    lh $v0, 0x6($t2)
    addu $a2, $t9, $v1
    addu $s0, $t9, $v0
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
    bne $v0, $zero, .L801B0988
     addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B0988
     addu $t0, $a3, $zero
    lui $v0, 0xE100
    ori $v0, $v0, 0x240
    sw $s6, 0x0($a3)
    sw $v0, -0x20($t1)
    sw $zero, -0x1C($t1)
    addiu $t1, $t1, 0xC
    addiu $a3, $a3, 0xC
    addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lh $v0, -0xE($t2)
    nop
    addu $v0, $t9, $v0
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
    lui $v0, 0x800
    sw $v0, 0x0($a3)
    lw $s7, 0x30($sp)
    lw $v1, 0x0($t0)
    srav $a0, $a0, $s7
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    and $v1, $v1, $s3
    and $v0, $v0, $t8
    or $v1, $v1, $v0
    sw $v1, 0x0($t0)
    lw $v0, 0x0($a0)
    and $v1, $t0, $t8
    and $v0, $v0, $s3
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v1, 0x0($a3)
    lw $v0, 0x0($t0)
    and $v1, $v1, $s3
    and $v0, $v0, $t8
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($t0)
    and $v1, $a3, $t8
    and $v0, $v0, $s3
    or $v0, $v0, $v1
    sw $v0, 0x0($t0)
    lh $v0, 0xA($s4)
    nop
    blez $v0, .L801B0908
     addiu $v0, $t3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $t3, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $t3, 0x10
    addu $t6, $v0, $zero
    lwc2 $20, 0x0($t4)
    lwc2 $21, 0x0($t5)
    lwc2 $22, 0x0($t6)
    lwc2 $6, 0x0($t6)
    lhu $s7, 0xA($s4)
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
    addu $t4, $t2, $zero
    lwc2 $6, 0x0($t4)
    lhu $s7, 0xA($s4)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x1C
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x3A
    j .L801B093C
     sb $v0, -0x1D($t1)
.L801B0908:
    lw $v0, -0xC($t2)
    nop
    or $v0, $v0, $s6
    sw $v0, -0x20($t1)
    lw $v0, -0x8($t2)
    nop
    sw $v0, -0x18($t1)
    lw $v0, -0x4($t2)
    nop
    sw $v0, -0x10($t1)
    lw $v0, 0x0($t2)
    nop
    sw $v0, -0x8($t1)
.L801B093C:
    addiu $t0, $a3, 0x24
    lui $v0, 0xE100
    sw $s6, 0x0($t1)
    lw $v1, 0x0($t1)
    ori $v0, $v0, 0x220
    sw $v0, 0x4($t1)
    sw $zero, 0x8($t1)
    lw $v0, 0x0($a3)
    and $v1, $v1, $s3
    and $v0, $v0, $t8
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    addiu $t1, $t1, 0x30
    lw $v1, 0x0($a3)
    and $v0, $t0, $t8
    and $v1, $v1, $s3
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    addiu $a3, $a3, 0x30
.L801B0988:
    addiu $t2, $t2, 0x18
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $s2
    bne $v0, $zero, .L801B06CC
     addiu $t3, $t3, 0x18
.L801B099C:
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
