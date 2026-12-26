# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_siva 801B1364 DrawShivaIceMesh
# WHAT IT DOES: Draws a whole block of ice.
# HOW: Goes through the triangles, then the quads. A face is left out when a corner lies too far out or when it shows its back. The depth of its
#      middle picks an entry of the order table; the packet is linked in behind the one that entry points to, not at the entry itself.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets.
#        Exit: the place behind the last packet.
.section .text.DrawShivaIceMesh, "ax", @progbits
.globl DrawShivaIceMesh
DrawShivaIceMesh:
    addiu $sp, $sp, -0x38
    sw $s3, 0x2C($sp)
    addu $s3, $a1, $zero
    sw $s5, 0x34($sp)
    addu $s5, $a2, $zero
    sw $s4, 0x30($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    lw $v0, 0x0($a0)
    addu $t8, $zero, $zero
    lw $v1, 0x0($v0)
    addiu $t3, $v0, 0x4
    addu $t1, $t3, $v1
    lh $s1, 0x0($t1)
    addiu $t1, $t1, 0x4
    lh $v0, 0x0($t1)
    lh $v1, 0x4($t1)
    addu $a2, $t3, $v0
    lh $v0, 0x2($t1)
    addu $t9, $t3, $v1
    blez $s1, .L801B1550
     addu $a1, $t3, $v0
    ori $v0, $zero, 0xE
    subu $s4, $v0, $s5
    lui $s0, 0xFF
    ori $s0, $s0, 0xFFFF
    lui $s2, 0xFF00
    addiu $t0, $t1, 0x12
    addiu $t2, $a3, 0x1C
.L801B13DC:
    addu $t4, $a2, $zero
    addu $t5, $a1, $zero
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
    addu $a2, $t3, $v0
    lh $v0, 0x4($t0)
    addu $t9, $t3, $v1
    addu $a1, $t3, $v0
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
    bne $v0, $zero, .L801B1540
     addiu $t1, $t1, 0x14
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x4($sp)
    nop
    blez $v0, .L801B1540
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
    nop
    srav $a0, $a0, $s4
    sll $a0, $a0, 2
    addu $a0, $a0, $s3
    lw $v0, 0x0($a0)
    lw $v1, 0x0($a3)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s2
    and $v0, $v0, $s0
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $a0, 0x0($a0)
    nop
    lw $v0, 0x0($a0)
    and $v1, $a3, $s0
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
    lhu $v0, -0xC($t0)
    nop
    sh $v0, -0x6($t2)
    lw $v0, -0xA($t0)
    nop
    sw $v0, -0x18($t2)
    lw $v0, -0x6($t0)
    nop
    sw $v0, -0x10($t2)
    lhu $v0, -0x2($t0)
    nop
    sh $v0, -0x8($t2)
    lhu $v0, 0x0($t0)
    addiu $a3, $a3, 0x20
    sh $v0, 0x0($t2)
    addiu $t2, $t2, 0x20
.L801B1540:
    addiu $t8, $t8, 0x1
    slt $v0, $t8, $s1
    bne $v0, $zero, .L801B13DC
     addiu $t0, $t0, 0x14
.L801B1550:
    lh $s1, 0x0($t1)
    addiu $t1, $t1, 0x4
    addu $t8, $zero, $zero
    lh $v0, 0x0($t1)
    lh $v1, 0x4($t1)
    addu $a2, $t3, $v0
    lh $v0, 0x2($t1)
    addu $t9, $t3, $v1
    blez $s1, .L801B1738
     addu $a1, $t3, $v0
    lui $s0, 0x900
    ori $v0, $zero, 0xE
    subu $s2, $v0, $s5
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $s4, 0xFF00
    addiu $t0, $t1, 0x16
    addiu $t1, $a3, 0x16
.L801B1598:
    addu $t4, $a2, $zero
    addu $t5, $a1, $zero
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
    addu $a2, $t3, $v0
    lh $v0, 0x4($t0)
    addu $t9, $t3, $v1
    addu $a1, $t3, $v0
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
    bne $v0, $zero, .L801B172C
     addiu $t8, $t8, 0x1
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B172C
     addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lh $v0, -0x10($t0)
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
    lw $v1, 0x8($sp)
    sw $s0, 0x0($a3)
    srav $v1, $v1, $s2
    sll $v1, $v1, 2
    addu $v1, $v1, $s3
    lw $v0, 0x0($v1)
    nop
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $t2
    or $v0, $v0, $s0
    sw $v0, 0x0($a3)
    lw $a0, 0x0($v1)
    nop
    lw $v0, 0x0($a0)
    and $v1, $a3, $t2
    and $v0, $v0, $s4
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, -0xE($t0)
    nop
    sw $v0, -0x12($t1)
    lw $v0, -0xA($t0)
    nop
    sw $v0, -0xA($t1)
    lhu $v0, -0x6($t0)
    nop
    sh $v0, -0x2($t1)
    lhu $v0, -0x4($t0)
    nop
    sh $v0, 0x6($t1)
    lhu $v0, -0x2($t0)
    nop
    sh $v0, 0xE($t1)
    lhu $v0, 0x0($t0)
    addiu $a3, $a3, 0x28
    sh $v0, 0x0($t1)
    addiu $t1, $t1, 0x28
.L801B172C:
    slt $v0, $t8, $s1
    bne $v0, $zero, .L801B1598
     addiu $t0, $t0, 0x18
.L801B1738:
    addu $v0, $a3, $zero
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_siva 801B1760 DrawShivaIcePieces
# WHAT IT DOES: Draws a block of ice as pieces, every triangle where its own matrix puts it.
# HOW: The corners are measured from the triangle's middle, so that it turns about itself. Both sides are drawn, half clear, and the colour goes
#      to the far colour by the request's fade. The packet is linked in as in DrawShivaIceMesh.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets, the matrices of
#        the pieces. Exit: the place behind the last packet.
.section .text.DrawShivaIcePieces, "ax", @progbits
.globl DrawShivaIcePieces
DrawShivaIcePieces:
    addiu $sp, $sp, -0x40
    sw $s5, 0x2C($sp)
    addu $s5, $a0, $zero
    sw $fp, 0x38($sp)
    addu $fp, $a1, $zero
    addu $a0, $a2, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $zero, $zero
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s0, 0x18($sp)
    lw $v0, 0x0($s5)
    lw $s0, 0x50($sp)
    lw $v1, 0x0($v0)
    addiu $a2, $v0, 0x4
    addu $t9, $a2, $v1
    lh $s4, 0x0($t9)
    addiu $t9, $t9, 0x4
    lh $v0, 0x0($t9)
    lh $v1, 0x4($t9)
    addu $t1, $a2, $v0
    lh $v0, 0x2($t9)
    addu $t3, $a2, $v1
    blez $s4, .L801B1B28
     addu $t2, $a2, $v0
    lui $s3, 0x5555
    ori $s3, $s3, 0x5556
    ori $v0, $zero, 0xE
    subu $v0, $v0, $a0
    sw $v0, 0x10($sp)
    lui $s2, 0xFF
    ori $s2, $s2, 0xFFFF
    lui $s6, 0xFF00
    addiu $t0, $t9, 0x12
    addiu $t8, $a3, 0x1C
.L801B17F8:
    lh $v0, 0x0($t1)
    lh $v1, 0x0($t2)
    lh $a0, 0x0($t3)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    mult $v0, $s3
    lui $a1, %hi(shiva_ice_face_work)
    lw $a1, %lo(shiva_ice_face_work)($a1)
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sh $v1, 0x20($a1)
    lh $v1, 0x2($t1)
    lh $v0, 0x2($t2)
    lh $a0, 0x2($t3)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s3
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x22($a1)
    lh $v1, 0x4($t1)
    lh $v0, 0x4($t2)
    lh $a0, 0x4($t3)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s3
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x24($a1)
    lhu $v0, 0x0($t1)
    lhu $v1, 0x20($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    lhu $v0, 0x2($t1)
    lhu $v1, 0x22($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($a1)
    lhu $v0, 0x4($t1)
    lhu $v1, 0x24($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x4($a1)
    lhu $v0, 0x0($t2)
    lhu $v1, 0x20($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x8($a1)
    lhu $v0, 0x2($t2)
    lhu $v1, 0x22($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xA($a1)
    lhu $v0, 0x4($t2)
    lhu $v1, 0x24($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xC($a1)
    lhu $v0, 0x0($t3)
    lhu $v1, 0x20($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($a1)
    lhu $v0, 0x2($t3)
    lhu $v1, 0x22($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x12($a1)
    lhu $v0, 0x4($t3)
    lhu $v1, 0x24($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x14($a1)
    addu $t4, $s0, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    addu $t4, $s0, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $s0, $s0, 0x20
    lui $s7, %hi(shiva_ice_face_work)
    lw $s7, %lo(shiva_ice_face_work)($s7)
    nop
    addu $t4, $s7, $zero
    lui $v0, %hi(shiva_ice_face_work)
    lw $v0, %lo(shiva_ice_face_work)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t5, $v0, $zero
    lui $v0, %hi(shiva_ice_face_work)
    lw $v0, %lo(shiva_ice_face_work)($v0)
    nop
    addiu $v0, $v0, 0x10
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
    lh $v0, 0x2($t0)
    lh $v1, 0x6($t0)
    addu $t1, $a2, $v0
    lh $v0, 0x4($t0)
    addu $t3, $a2, $v1
    addu $t2, $a2, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B1B18
     addiu $s1, $s1, 0x1
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v0, 0x700
    sw $v0, 0x0($a3)
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lw $a0, 0x4($sp)
    lw $s7, 0x10($sp)
    nop
    srav $a0, $a0, $s7
    sll $a0, $a0, 2
    addu $a0, $a0, $fp
    lw $v0, 0x0($a0)
    lw $v1, 0x0($a3)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s6
    and $v0, $v0, $s2
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $a0, 0x0($a0)
    nop
    lw $v0, 0x0($a0)
    and $v1, $a3, $s2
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
    lhu $v0, -0xC($t0)
    nop
    ori $v0, $v0, 0x20
    sh $v0, -0x6($t8)
    addiu $v0, $t9, 0x8
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    lhu $s7, 0xA($s5)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x26
    sb $v0, -0x15($t8)
    lw $v0, -0x6($t0)
    nop
    sw $v0, -0x10($t8)
    lhu $v0, -0x2($t0)
    nop
    sh $v0, -0x8($t8)
    lhu $v0, 0x0($t0)
    addiu $a3, $a3, 0x20
    sh $v0, 0x0($t8)
    addiu $t8, $t8, 0x20
.L801B1B18:
    addiu $t0, $t0, 0x14
    slt $v0, $s1, $s4
    bne $v0, $zero, .L801B17F8
     addiu $t9, $t9, 0x14
.L801B1B28:
    addu $v0, $a3, $zero
    lw $fp, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
