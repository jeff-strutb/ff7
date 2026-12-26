# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_odin1 801B01C0 DrawOdinLanceDarkeningMesh
# WHAT IT DOES: Draws the mesh over the summon's place; its shaded faces take light away from the picture.
# HOW: Goes through the four lists. A face is left out when a corner lies too far out or when it shows its back, unless both
#      sides are wanted. The depth of its middle gives its place in the order. A fade mixes the colours with the far
#      colour; textured faces are faded only when they use their own shade. Each shaded face
#      gets two drawing modes round it, so that it alone is taken from the picture and what follows is added again. The colour of a
#      textured face is kept in 16 bits, so its upper part is lost.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the
#        packets. Exit: the place behind the last packet.
.section .text.DrawOdinLanceDarkeningMesh, "ax", @progbits
.globl DrawOdinLanceDarkeningMesh
DrawOdinLanceDarkeningMesh:
    addiu $sp, $sp, -0xB0
    sw $s5, 0x9C($sp)
    addu $s5, $a0, $zero
    sw $ra, 0xAC($sp)
    sw $fp, 0xA8($sp)
    sw $s7, 0xA4($sp)
    sw $s6, 0xA0($sp)
    sw $s4, 0x98($sp)
    sw $s3, 0x94($sp)
    sw $s2, 0x90($sp)
    sw $s1, 0x8C($sp)
    sw $s0, 0x88($sp)
    sw $a1, 0x28($sp)
    sw $a2, 0x30($sp)
    lw $v0, 0x0($s5)
    addu $s7, $zero, $zero
    lw $v1, 0x0($v0)
    addiu $s6, $v0, 0x4
    addu $s4, $s6, $v1
    lh $t8, 0x0($s4)
    addiu $s4, $s4, 0x2
    sw $t8, 0x38($sp)
    lhu $v0, 0x0($s4)
    addiu $s4, $s4, 0x2
    lhu $v1, 0xC($s5)
    lh $a0, 0x0($s4)
    andi $v0, $v0, 0x19F
    or $t3, $v1, $v0
    addu $a0, $s6, $a0
    sw $a0, 0x40($sp)
    lh $v0, 0x2($s4)
    lh $v1, 0x4($s4)
    addu $v0, $s6, $v0
    addu $fp, $s6, $v1
    blez $t8, .L801B04C0
     sw $v0, 0x48($sp)
    ori $v0, $zero, 0xE
    subu $s0, $v0, $a2
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t2, 0xFF00
    addiu $t0, $s4, 0x6
    addiu $a2, $a3, 0x7
.L801B026C:
    lw $t8, 0x40($sp)
    nop
    addu $t4, $t8, $zero
    lw $t8, 0x48($sp)
    nop
    addu $t5, $t8, $zero
    addu $t6, $fp, $zero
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
    nop
    addu $v0, $s6, $v0
    sw $v0, 0x40($sp)
    lh $v0, 0xC($t0)
    lh $v1, 0xE($t0)
    addu $v0, $s6, $v0
    addu $fp, $s6, $v1
    sw $v0, 0x48($sp)
    addiu $v0, $sp, 0x18
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x18($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B04A8
     nop
    lw $v0, 0x4($s5)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B0314
     ori $v0, $zero, 0x1
    j .L801B032C
     sw $v0, 0x1C($sp)
.L801B0314:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x1C
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B032C:
    lw $v0, 0x1C($sp)
    nop
    blez $v0, .L801B04A8
     nop
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v0, 0x700
    sw $v0, 0x0($a3)
    addiu $v0, $sp, 0x20
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lw $a0, 0x20($sp)
    lw $t8, 0x28($sp)
    lw $v1, 0x0($a3)
    srav $a0, $a0, $s0
    sll $a0, $a0, 2
    addu $a0, $a0, $t8
    lw $v0, 0x0($a0)
    and $v1, $v1, $t2
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t2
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
    sw $v0, 0x5($a2)
    lhu $v0, 0x6($t0)
    nop
    sh $v0, 0xD($a2)
    lhu $v0, 0x8($t0)
    sh $t3, 0xF($a2)
    sh $v0, 0x15($a2)
    lw $v0, 0x4($s5)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B0460
     lui $v1, 0x2400
    lbu $v0, 0x0($t0)
    lh $a0, 0xA($s5)
    sll $v1, $v0, 8
    or $v0, $v0, $v1
    beq $a0, $zero, .L801B0450
     sh $v0, 0x24($sp)
    addiu $v0, $sp, 0x24
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    lhu $t8, 0xA($s5)
    nop
    addu $t4, $t8, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x24
    j .L801B0480
     sb $v0, 0x0($a2)
.L801B0450:
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    j .L801B0480
     sw $v0, -0x3($a2)
.L801B0460:
    lh $a1, 0x24($sp)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sw $a0, -0x3($a2)
.L801B0480:
    lw $v0, 0x4($s5)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B04A4
     addiu $a3, $a3, 0x20
    lbu $v0, 0x0($a2)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($a2)
.L801B04A4:
    addiu $a2, $a2, 0x20
.L801B04A8:
    addiu $t0, $t0, 0x10
    lw $t8, 0x38($sp)
    addiu $s7, $s7, 0x1
    slt $v0, $s7, $t8
    bne $v0, $zero, .L801B026C
     addiu $s4, $s4, 0x10
.L801B04C0:
    lh $t8, 0x0($s4)
    addiu $s4, $s4, 0x4
    sw $t8, 0x38($sp)
    lh $v0, 0x0($s4)
    addu $s7, $zero, $zero
    addu $v0, $s6, $v0
    sw $v0, 0x40($sp)
    lh $v0, 0x2($s4)
    lh $v1, 0x4($s4)
    addu $v0, $s6, $v0
    addu $fp, $s6, $v1
    blez $t8, .L801B07A0
     sw $v0, 0x48($sp)
    lui $t2, 0x900
    ori $v0, $zero, 0xE
    lw $t8, 0x30($sp)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $s1, 0xFF00
    addiu $t0, $s4, 0x12
    addiu $a2, $a3, 0x7
    subu $s0, $v0, $t8
.L801B0518:
    lw $t8, 0x40($sp)
    nop
    addu $t4, $t8, $zero
    lw $t8, 0x48($sp)
    nop
    addu $t5, $t8, $zero
    addu $t6, $fp, $zero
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
    nop
    addu $v0, $s6, $v0
    sw $v0, 0x40($sp)
    lh $v0, 0x4($t0)
    lh $v1, 0x6($t0)
    addu $v0, $s6, $v0
    addu $fp, $s6, $v1
    sw $v0, 0x48($sp)
    addiu $v0, $sp, 0x18
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x18($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0788
     nop
    lw $v0, 0x4($s5)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B05C0
     ori $v0, $zero, 0x1
    j .L801B05D8
     sw $v0, 0x1C($sp)
.L801B05C0:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x1C
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B05D8:
    lw $v0, 0x1C($sp)
    nop
    bltz $v0, .L801B0788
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
    addu $v0, $s6, $v0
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
    addiu $v0, $sp, 0x20
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lw $a0, 0x20($sp)
    sw $t2, 0x0($a3)
    lw $t8, 0x28($sp)
    srav $a0, $a0, $s0
    sll $a0, $a0, 2
    addu $a0, $a0, $t8
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $t1
    or $v0, $v0, $t2
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $s1
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, -0xA($t0)
    nop
    sw $v0, 0x5($a2)
    lhu $v0, -0x6($t0)
    nop
    sh $v0, 0xD($a2)
    lhu $v0, -0x4($t0)
    nop
    sh $v0, 0x15($a2)
    lhu $v0, -0x2($t0)
    sh $t3, 0xF($a2)
    sh $v0, 0x1D($a2)
    lw $v0, 0x4($s5)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B073C
     lui $v1, 0x2C00
    lbu $v0, 0x0($t0)
    lh $a0, 0xA($s5)
    sll $v1, $v0, 8
    or $v0, $v1, $v0
    beq $a0, $zero, .L801B072C
     sh $v0, 0x24($sp)
    addiu $v0, $sp, 0x24
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    lhu $t8, 0xA($s5)
    nop
    addu $t4, $t8, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x2C
    j .L801B0760
     sb $v0, 0x0($a2)
.L801B072C:
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    j .L801B0760
     sw $v0, -0x3($a2)
.L801B073C:
    lbu $a1, 0xA($s5)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sh $a1, 0x24($sp)
    sw $a0, -0x3($a2)
.L801B0760:
    lw $v0, 0x4($s5)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B0784
     addiu $a3, $a3, 0x28
    lbu $v0, 0x0($a2)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($a2)
.L801B0784:
    addiu $a2, $a2, 0x28
.L801B0788:
    addiu $t0, $t0, 0x14
    lw $t8, 0x38($sp)
    addiu $s7, $s7, 0x1
    slt $v0, $s7, $t8
    bne $v0, $zero, .L801B0518
     addiu $s4, $s4, 0x14
.L801B07A0:
    lh $t8, 0x0($s4)
    addiu $s4, $s4, 0x4
    addu $s1, $a3, $zero
    sw $t8, 0x38($sp)
    lh $v0, 0x0($s4)
    addu $s7, $zero, $zero
    addu $v0, $s6, $v0
    sw $v0, 0x40($sp)
    lh $v0, 0x2($s4)
    lh $v1, 0x4($s4)
    addu $v0, $s6, $v0
    addu $fp, $s6, $v1
    blez $t8, .L801B0AB4
     sw $v0, 0x48($sp)
    ori $v0, $zero, 0xE
    addiu $s2, $s4, 0x10
    lw $t8, 0x30($sp)
    addiu $s3, $s1, 0x7
    subu $v0, $v0, $t8
    lui $t8, 0xFF
    ori $t8, $t8, 0xFFFF
    sw $v0, 0x50($sp)
    sw $t8, 0x58($sp)
.L801B07FC:
    lw $t8, 0x40($sp)
    nop
    addu $t4, $t8, $zero
    lw $t8, 0x48($sp)
    nop
    addu $t5, $t8, $zero
    addu $t6, $fp, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0x4($s2)
    nop
    addu $v0, $s6, $v0
    sw $v0, 0x40($sp)
    lh $v0, 0x6($s2)
    lh $v1, 0x8($s2)
    addu $v0, $s6, $v0
    addu $fp, $s6, $v1
    sw $v0, 0x48($sp)
    addiu $v0, $sp, 0x18
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x18($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0A9C
     nop
    lw $v0, 0x4($s5)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B08A4
     ori $v0, $zero, 0x1
    j .L801B08BC
     sw $v0, 0x1C($sp)
.L801B08A4:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x1C
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B08BC:
    lw $v0, 0x1C($sp)
    nop
    bltz $v0, .L801B0A9C
     nop
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v0, 0x600
    sw $v0, 0x0($s1)
    addiu $v0, $sp, 0x20
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    addiu $v0, $s1, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s1, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $s1, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lh $v0, 0xA($s5)
    nop
    beq $v0, $zero, .L801B098C
     addiu $v0, $s4, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s4, 0xC
    addu $t5, $v0, $zero
    addu $t6, $s2, $zero
    lwc2 $20, 0x0($t4)
    lwc2 $21, 0x0($t5)
    lwc2 $22, 0x0($t6)
    lwc2 $6, 0x0($t6)
    lhu $t8, 0xA($s5)
    nop
    addu $t4, $t8, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $v0, $s1, 0x4
    addu $t4, $v0, $zero
    addiu $v0, $s1, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $s1, 0x14
    addu $t6, $v0, $zero
    swc2 $20, 0x0($t4)
    swc2 $21, 0x0($t5)
    swc2 $22, 0x0($t6)
    ori $v0, $zero, 0x30
    j .L801B09B0
     sb $v0, 0x0($s3)
.L801B098C:
    lw $v0, -0x8($s2)
    nop
    sw $v0, -0x3($s3)
    lw $v0, -0x4($s2)
    nop
    sw $v0, 0x5($s3)
    lw $v0, 0x0($s2)
    nop
    sw $v0, 0xD($s3)
.L801B09B0:
    lw $v0, 0x4($s5)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B09D4
     addiu $s0, $s1, 0x1C
    lbu $v0, 0x0($s3)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($s3)
.L801B09D4:
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x20
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addu $a1, $s0, $zero
    addiu $s0, $s1, 0x28
    lw $a0, 0x20($sp)
    lw $t8, 0x50($sp)
    addiu $s3, $s3, 0x34
    srav $a0, $a0, $t8
    lw $t8, 0x28($sp)
    sll $a0, $a0, 2
    jal AddPrim
     addu $a0, $t8, $a0
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x40
    lui $t1, 0xFF00
    lw $t0, 0x20($sp)
    lw $t8, 0x50($sp)
    lw $v1, 0x0($s1)
    srav $t0, $t0, $t8
    lw $t8, 0x28($sp)
    sll $t0, $t0, 2
    addu $t0, $t0, $t8
    lw $v0, 0x0($t0)
    lw $t8, 0x58($sp)
    and $v1, $v1, $t1
    and $v0, $v0, $t8
    or $v1, $v1, $v0
    sw $v1, 0x0($s1)
    and $v1, $s1, $t8
    lw $v0, 0x0($t0)
    addiu $s1, $s1, 0x34
    and $v0, $v0, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($t0)
    jal SetDrawMode
     sw $zero, 0x10($sp)
    lw $a0, 0x20($sp)
    lw $t8, 0x50($sp)
    addu $a1, $s0, $zero
    srav $a0, $a0, $t8
    lw $t8, 0x28($sp)
    sll $a0, $a0, 2
    jal AddPrim
     addu $a0, $t8, $a0
.L801B0A9C:
    addiu $s2, $s2, 0x14
    lw $t8, 0x38($sp)
    addiu $s7, $s7, 0x1
    slt $v0, $s7, $t8
    bne $v0, $zero, .L801B07FC
     addiu $s4, $s4, 0x14
.L801B0AB4:
    lh $t8, 0x0($s4)
    addiu $s4, $s4, 0x4
    sw $t8, 0x38($sp)
    lh $v0, 0x0($s4)
    addu $s7, $zero, $zero
    addu $v0, $s6, $v0
    sw $v0, 0x40($sp)
    lh $v0, 0x2($s4)
    lh $v1, 0x4($s4)
    addu $v0, $s6, $v0
    addu $fp, $s6, $v1
    blez $t8, .L801B0E28
     sw $v0, 0x48($sp)
    ori $v0, $zero, 0xE
    addiu $s2, $s4, 0x14
    lw $t8, 0x30($sp)
    addiu $s3, $s1, 0x7
    subu $v0, $v0, $t8
    sw $v0, 0x60($sp)
.L801B0B00:
    lw $t8, 0x40($sp)
    nop
    addu $t4, $t8, $zero
    lw $t8, 0x48($sp)
    nop
    addu $t5, $t8, $zero
    addu $t6, $fp, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0x4($s2)
    nop
    addu $v0, $s6, $v0
    sw $v0, 0x40($sp)
    lh $v0, 0x6($s2)
    lh $v1, 0x8($s2)
    addu $v0, $s6, $v0
    addu $fp, $s6, $v1
    sw $v0, 0x48($sp)
    addiu $v0, $sp, 0x18
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x18($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0E10
     nop
    lw $v0, 0x4($s5)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B0BA8
     ori $v0, $zero, 0x1
    j .L801B0BC0
     sw $v0, 0x1C($sp)
.L801B0BA8:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x1C
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B0BC0:
    lw $v0, 0x1C($sp)
    nop
    bltz $v0, .L801B0E10
     addiu $v0, $s1, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s1, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $s1, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lh $v0, -0xE($s2)
    nop
    addu $v0, $s6, $v0
    addu $t4, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $s1, 0x20
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $sp, 0x20
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lui $v0, 0x800
    sw $v0, 0x0($s1)
    lh $v0, 0xA($s5)
    nop
    beq $v0, $zero, .L801B0CF0
     addiu $v0, $s4, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s4, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $s4, 0x10
    addu $t6, $v0, $zero
    lwc2 $20, 0x0($t4)
    lwc2 $21, 0x0($t5)
    lwc2 $22, 0x0($t6)
    lwc2 $6, 0x0($t6)
    lhu $t8, 0xA($s5)
    nop
    addu $t4, $t8, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $v0, $s1, 0x4
    addu $t4, $v0, $zero
    addiu $v0, $s1, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $s1, 0x14
    addu $t6, $v0, $zero
    swc2 $20, 0x0($t4)
    swc2 $21, 0x0($t5)
    swc2 $22, 0x0($t6)
    addu $t4, $s2, $zero
    lwc2 $6, 0x0($t4)
    lhu $t8, 0xA($s5)
    nop
    addu $t4, $t8, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $s1, 0x1C
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x38
    j .L801B0D20
     sb $v0, 0x0($s3)
.L801B0CF0:
    lw $v0, -0xC($s2)
    nop
    sw $v0, -0x3($s3)
    lw $v0, -0x8($s2)
    nop
    sw $v0, 0x5($s3)
    lw $v0, -0x4($s2)
    nop
    sw $v0, 0xD($s3)
    lw $v0, 0x0($s2)
    nop
    sw $v0, 0x15($s3)
.L801B0D20:
    lw $v0, 0x4($s5)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B0D44
     addiu $s0, $s1, 0x24
    lbu $v0, 0x0($s3)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($s3)
.L801B0D44:
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x20
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addu $a1, $s0, $zero
    addiu $s0, $s1, 0x30
    lw $a0, 0x20($sp)
    lw $t8, 0x60($sp)
    addiu $s3, $s3, 0x3C
    srav $a0, $a0, $t8
    lw $t8, 0x28($sp)
    sll $a0, $a0, 2
    jal AddPrim
     addu $a0, $t8, $a0
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x40
    lui $t2, 0xFF00
    lw $t0, 0x20($sp)
    lw $t8, 0x60($sp)
    lw $v1, 0x0($s1)
    srav $t0, $t0, $t8
    lw $t8, 0x28($sp)
    sll $t0, $t0, 2
    addu $t0, $t0, $t8
    lw $v0, 0x0($t0)
    and $v1, $v1, $t2
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    and $t1, $s1, $t1
    sw $v1, 0x0($s1)
    lw $v0, 0x0($t0)
    addiu $s1, $s1, 0x3C
    and $v0, $v0, $t2
    or $v0, $v0, $t1
    sw $v0, 0x0($t0)
    jal SetDrawMode
     sw $zero, 0x10($sp)
    lw $a0, 0x20($sp)
    lw $t8, 0x60($sp)
    addu $a1, $s0, $zero
    srav $a0, $a0, $t8
    lw $t8, 0x28($sp)
    sll $a0, $a0, 2
    jal AddPrim
     addu $a0, $t8, $a0
.L801B0E10:
    addiu $s2, $s2, 0x18
    lw $t8, 0x38($sp)
    addiu $s7, $s7, 0x1
    slt $v0, $s7, $t8
    bne $v0, $zero, .L801B0B00
     addiu $s4, $s4, 0x18
.L801B0E28:
    addu $v0, $s1, $zero
    lw $ra, 0xAC($sp)
    lw $fp, 0xA8($sp)
    lw $s7, 0xA4($sp)
    lw $s6, 0xA0($sp)
    lw $s5, 0x9C($sp)
    lw $s4, 0x98($sp)
    lw $s3, 0x94($sp)
    lw $s2, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0xB0
    jr $ra
     nop
