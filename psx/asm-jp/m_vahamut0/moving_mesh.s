# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut0 801B1410 DrawBahamutZeroMovingMesh
# WHAT IT DOES: Draws an effect's mesh with its points moved a part of the way to another shape.
# HOW: Goes through the four lists. Each corner is moved in the fast RAM first; the mesh itself stays as it is. A face is left out when
#      a corner lies too far out or when it shows its back; textured faces can be wanted from both sides. The depth of
#      its middle gives its place in the order. Textured faces are faded when they use their own shade, shaded ones never.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets, how far
#        each point is from the other shape, how much of that way it goes (0x1000 is all). Exit: the place behind the last packet.
.section .text.DrawBahamutZeroMovingMesh, "ax", @progbits
.globl DrawBahamutZeroMovingMesh
DrawBahamutZeroMovingMesh:
    addiu $sp, $sp, -0xB0
    sw $fp, 0xA8($sp)
    sw $s7, 0xA4($sp)
    sw $s6, 0xA0($sp)
    sw $s5, 0x9C($sp)
    sw $s4, 0x98($sp)
    sw $s3, 0x94($sp)
    sw $s2, 0x90($sp)
    sw $s1, 0x8C($sp)
    sw $s0, 0x88($sp)
    sw $a0, 0x78($sp)
    sw $a1, 0x10($sp)
    sw $a2, 0x18($sp)
    lw $v0, 0x0($a0)
    lw $s7, 0xC0($sp)
    lw $a2, 0xC4($sp)
    sw $zero, 0x80($sp)
    lw $v1, 0x0($v0)
    addiu $s4, $v0, 0x4
    addu $t8, $s4, $v1
    lh $fp, 0x0($t8)
    addiu $t8, $t8, 0x2
    lhu $v0, 0x0($t8)
    addiu $t8, $t8, 0x2
    lhu $v1, 0xC($a0)
    andi $v0, $v0, 0x19F
    or $v1, $v1, $v0
    sh $v1, 0x20($sp)
    lh $v1, 0x0($t8)
    lh $a0, 0x2($t8)
    lh $v0, 0x4($t8)
    addu $t9, $s4, $v1
    addu $s1, $s4, $a0
    addu $s3, $s4, $v0
    addu $t3, $s7, $v1
    addu $s0, $s7, $a0
    blez $fp, .L801B1888
     addu $s2, $s7, $v0
    ori $v0, $zero, 0xE
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    addiu $t1, $t8, 0x6
    lw $s6, 0x18($sp)
    addiu $t0, $a3, 0x7
    subu $v0, $v0, $s6
    sw $v0, 0x28($sp)
.L801B14C8:
    lh $v0, 0x0($t3)
    nop
    mult $v0, $a2
    lui $a0, %hi(bahamut_zero_mesh_work)
    lw $a0, %lo(bahamut_zero_mesh_work)($a0)
    lhu $v0, 0x0($t9)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lh $v0, 0x2($t3)
    nop
    mult $v0, $a2
    lhu $v1, 0x2($t9)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x2($a0)
    lh $v0, 0x4($t3)
    nop
    mult $v0, $a2
    lhu $v1, 0x4($t9)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($a0)
    lh $v0, 0x0($s0)
    nop
    mult $v0, $a2
    lhu $v1, 0x0($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x8($a0)
    lh $v0, 0x2($s0)
    nop
    mult $v0, $a2
    lhu $v1, 0x2($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0xA($a0)
    lh $v0, 0x4($s0)
    nop
    mult $v0, $a2
    lhu $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0xC($a0)
    lh $v0, 0x0($s2)
    nop
    mult $v0, $a2
    lhu $v1, 0x0($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x10($a0)
    lh $v0, 0x2($s2)
    nop
    mult $v0, $a2
    lhu $v1, 0x2($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x12($a0)
    lh $v0, 0x4($s2)
    nop
    mult $v0, $a2
    lui $s5, %hi(bahamut_zero_mesh_work)
    lw $s5, %lo(bahamut_zero_mesh_work)($s5)
    lhu $v1, 0x4($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x14($a0)
    addu $t4, $s5, $zero
    lui $v0, %hi(bahamut_zero_mesh_work)
    lw $v0, %lo(bahamut_zero_mesh_work)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t5, $v0, $zero
    lui $v0, %hi(bahamut_zero_mesh_work)
    lw $v0, %lo(bahamut_zero_mesh_work)($v0)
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
    lh $a0, 0xA($t1)
    lh $v0, 0xC($t1)
    lh $v1, 0xE($t1)
    addu $t9, $s4, $a0
    addu $s1, $s4, $v0
    addu $s3, $s4, $v1
    addu $t3, $s7, $a0
    addu $s0, $s7, $v0
    addu $s2, $s7, $v1
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B186C
     nop
    lw $s6, 0x78($sp)
    nop
    lw $v0, 0x4($s6)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B16B4
     ori $v0, $zero, 0x1
    j .L801B16CC
     sw $v0, 0x4($sp)
.L801B16B4:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B16CC:
    lw $v0, 0x4($sp)
    nop
    blez $v0, .L801B186C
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
    lw $s5, 0x28($sp)
    lw $s6, 0x10($sp)
    lw $v1, 0x0($a3)
    srav $a0, $a0, $s5
    sll $a0, $a0, 2
    addu $a0, $a0, $s6
    lui $s5, 0xFF00
    lw $v0, 0x0($a0)
    and $v1, $v1, $s5
    and $v0, $v0, $t2
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t2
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
    lw $v0, 0x2($t1)
    nop
    sw $v0, 0x5($t0)
    lhu $v0, 0x6($t1)
    nop
    sh $v0, 0xD($t0)
    lhu $s6, 0x20($sp)
    lhu $v0, 0x8($t1)
    sh $s6, 0xF($t0)
    sh $v0, 0x15($t0)
    lw $s5, 0x78($sp)
    nop
    lw $v0, 0x4($s5)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B181C
     lui $v1, 0x2400
    lbu $a1, 0x0($t1)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    lh $v0, 0xA($s5)
    or $a1, $a1, $a0
    beq $v0, $zero, .L801B1814
     sw $a1, 0xC($sp)
    addiu $v0, $sp, 0xC
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    lhu $s6, 0xA($s5)
    nop
    addu $t4, $s6, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x24
    j .L801B183C
     sb $v0, 0x0($t0)
.L801B1814:
    j .L801B183C
     sw $a1, -0x3($t0)
.L801B181C:
    lw $a1, 0xC($sp)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sw $a0, -0x3($t0)
.L801B183C:
    lw $s5, 0x78($sp)
    nop
    lw $v0, 0x4($s5)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B1868
     addiu $a3, $a3, 0x20
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B1868:
    addiu $t0, $t0, 0x20
.L801B186C:
    addiu $t1, $t1, 0x10
    lw $s6, 0x80($sp)
    addiu $t8, $t8, 0x10
    addiu $s6, $s6, 0x1
    slt $v0, $s6, $fp
    bne $v0, $zero, .L801B14C8
     sw $s6, 0x80($sp)
.L801B1888:
    lh $fp, 0x0($t8)
    addiu $t8, $t8, 0x4
    lh $v0, 0x0($t8)
    sw $zero, 0x80($sp)
    lh $v1, 0x2($t8)
    lh $a0, 0x4($t8)
    addu $t9, $s4, $v0
    addu $s1, $s4, $v1
    addu $s3, $s4, $a0
    addu $t3, $s7, $v0
    addu $s0, $s7, $v1
    blez $fp, .L801B1D44
     addu $s2, $s7, $a0
    ori $v0, $zero, 0xE
    lui $s6, 0xFF
    ori $s6, $s6, 0xFFFF
    addiu $t2, $t8, 0x12
    lw $s5, 0x18($sp)
    addiu $t1, $a3, 0x7
    sw $s6, 0x38($sp)
    subu $v0, $v0, $s5
    sw $v0, 0x30($sp)
.L801B18E0:
    lh $v0, 0x0($t3)
    nop
    mult $v0, $a2
    lui $a0, %hi(bahamut_zero_mesh_work)
    lw $a0, %lo(bahamut_zero_mesh_work)($a0)
    lhu $v0, 0x0($t9)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lh $v0, 0x2($t3)
    nop
    mult $v0, $a2
    lhu $v1, 0x2($t9)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x2($a0)
    lh $v0, 0x4($t3)
    nop
    mult $v0, $a2
    lhu $v1, 0x4($t9)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($a0)
    lh $v0, 0x0($s0)
    nop
    mult $v0, $a2
    lhu $v1, 0x0($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x8($a0)
    lh $v0, 0x2($s0)
    nop
    mult $v0, $a2
    lhu $v1, 0x2($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0xA($a0)
    lh $v0, 0x4($s0)
    nop
    mult $v0, $a2
    lhu $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0xC($a0)
    lh $v0, 0x0($s2)
    nop
    mult $v0, $a2
    lhu $v1, 0x0($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x10($a0)
    lh $v0, 0x2($s2)
    nop
    mult $v0, $a2
    lhu $v1, 0x2($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x12($a0)
    lh $v0, 0x4($s2)
    nop
    mult $v0, $a2
    lui $s5, %hi(bahamut_zero_mesh_work)
    lw $s5, %lo(bahamut_zero_mesh_work)($s5)
    lhu $v1, 0x4($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x14($a0)
    addu $t4, $s5, $zero
    lui $v0, %hi(bahamut_zero_mesh_work)
    lw $v0, %lo(bahamut_zero_mesh_work)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t5, $v0, $zero
    lui $v0, %hi(bahamut_zero_mesh_work)
    lw $v0, %lo(bahamut_zero_mesh_work)($v0)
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
    lh $a0, 0x2($t2)
    lh $v0, 0x4($t2)
    lh $v1, 0x6($t2)
    addu $t9, $s4, $a0
    addu $s1, $s4, $v0
    addu $s3, $s4, $v1
    addu $t3, $s7, $a0
    addu $s0, $s7, $v0
    addu $s2, $s7, $v1
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B1D28
     nop
    lw $s6, 0x78($sp)
    nop
    lw $v0, 0x4($s6)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B1ACC
     ori $v0, $zero, 0x1
    j .L801B1AE4
     sw $v0, 0x4($sp)
.L801B1ACC:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B1AE4:
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B1D28
     addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lh $v1, -0xC($t2)
    nop
    addu $t0, $s7, $v1
    lh $v0, 0x0($t0)
    nop
    mult $v0, $a2
    lui $a0, %hi(bahamut_zero_mesh_work)
    lw $a0, %lo(bahamut_zero_mesh_work)($a0)
    addu $a1, $s4, $v1
    lhu $v0, 0x0($a1)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x18($a0)
    lh $v0, 0x2($t0)
    nop
    mult $v0, $a2
    lhu $v1, 0x2($a1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x1A($a0)
    lh $v0, 0x4($t0)
    nop
    mult $v0, $a2
    lhu $v1, 0x4($a1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x1C($a0)
    addiu $a0, $a0, 0x18
    addu $t4, $a0, $zero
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
    lui $s5, 0x900
    sw $s5, 0x0($a3)
    lw $s6, 0x30($sp)
    lw $s5, 0x10($sp)
    srav $a0, $a0, $s6
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    lw $s6, 0x38($sp)
    lui $s5, 0x900
    and $v0, $v0, $s6
    or $v0, $v0, $s5
    sw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    lui $v0, 0xFF00
    and $v1, $v1, $v0
    and $v0, $a3, $s6
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $v0, -0xA($t2)
    nop
    sw $v0, 0x5($t1)
    lhu $v0, -0x6($t2)
    nop
    sh $v0, 0xD($t1)
    lhu $v0, -0x4($t2)
    nop
    sh $v0, 0x15($t1)
    lhu $s6, 0x20($sp)
    lhu $v0, -0x2($t2)
    sh $s6, 0xF($t1)
    sh $v0, 0x1D($t1)
    lw $s5, 0x78($sp)
    nop
    lw $v0, 0x4($s5)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B1CD4
     lui $v1, 0x2C00
    lbu $a1, 0x0($t2)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    lh $v0, 0xA($s5)
    or $a0, $a0, $a1
    beq $v0, $zero, .L801B1CF4
     sw $a0, 0xC($sp)
    addiu $v0, $sp, 0xC
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    lhu $s6, 0xA($s5)
    nop
    addu $t4, $s6, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x2C
    j .L801B1CF8
     sb $v0, 0x0($t1)
.L801B1CD4:
    lbu $a1, 0xA($s5)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sw $a1, 0xC($sp)
.L801B1CF4:
    sw $a0, -0x3($t1)
.L801B1CF8:
    lw $s6, 0x78($sp)
    nop
    lw $v0, 0x4($s6)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B1D24
     addiu $a3, $a3, 0x28
    lbu $v0, 0x0($t1)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t1)
.L801B1D24:
    addiu $t1, $t1, 0x28
.L801B1D28:
    addiu $t2, $t2, 0x14
    lw $s5, 0x80($sp)
    addiu $t8, $t8, 0x14
    addiu $s5, $s5, 0x1
    slt $v0, $s5, $fp
    bne $v0, $zero, .L801B18E0
     sw $s5, 0x80($sp)
.L801B1D44:
    lh $fp, 0x0($t8)
    addiu $t8, $t8, 0x4
    lh $v0, 0x0($t8)
    sw $zero, 0x80($sp)
    lh $v1, 0x2($t8)
    lh $a0, 0x4($t8)
    addu $t9, $s4, $v0
    addu $s1, $s4, $v1
    addu $s3, $s4, $a0
    addu $t3, $s7, $v0
    addu $s0, $s7, $v1
    blez $fp, .L801B2084
     addu $s2, $s7, $a0
    ori $v0, $zero, 0xE
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t2, 0xFF00
    addiu $a1, $t8, 0x10
    lw $s6, 0x18($sp)
    addiu $t0, $a3, 0x7
    subu $v0, $v0, $s6
    sw $v0, 0x40($sp)
.L801B1D9C:
    lh $v0, 0x0($t3)
    nop
    mult $v0, $a2
    lui $a0, %hi(bahamut_zero_mesh_work)
    lw $a0, %lo(bahamut_zero_mesh_work)($a0)
    lhu $v0, 0x0($t9)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lh $v0, 0x2($t3)
    nop
    mult $v0, $a2
    lhu $v1, 0x2($t9)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x2($a0)
    lh $v0, 0x4($t3)
    nop
    mult $v0, $a2
    lhu $v1, 0x4($t9)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($a0)
    lh $v0, 0x0($s0)
    nop
    mult $v0, $a2
    lhu $v1, 0x0($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x8($a0)
    lh $v0, 0x2($s0)
    nop
    mult $v0, $a2
    lhu $v1, 0x2($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0xA($a0)
    lh $v0, 0x4($s0)
    nop
    mult $v0, $a2
    lhu $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0xC($a0)
    lh $v0, 0x0($s2)
    nop
    mult $v0, $a2
    lhu $v1, 0x0($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x10($a0)
    lh $v0, 0x2($s2)
    nop
    mult $v0, $a2
    lhu $v1, 0x2($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x12($a0)
    lh $v0, 0x4($s2)
    nop
    mult $v0, $a2
    lui $s5, %hi(bahamut_zero_mesh_work)
    lw $s5, %lo(bahamut_zero_mesh_work)($s5)
    lhu $v1, 0x4($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x14($a0)
    addu $t4, $s5, $zero
    lui $v0, %hi(bahamut_zero_mesh_work)
    lw $v0, %lo(bahamut_zero_mesh_work)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t5, $v0, $zero
    lui $v0, %hi(bahamut_zero_mesh_work)
    lw $v0, %lo(bahamut_zero_mesh_work)($v0)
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
    lh $a0, 0x4($a1)
    lh $v0, 0x6($a1)
    lh $v1, 0x8($a1)
    addu $t9, $s4, $a0
    addu $s1, $s4, $v0
    addu $s3, $s4, $v1
    addu $t3, $s7, $a0
    addu $s0, $s7, $v0
    addu $s2, $s7, $v1
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B2068
     nop
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x4($sp)
    nop
    blez $v0, .L801B2068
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
    lw $s6, 0x40($sp)
    lw $s5, 0x10($sp)
    lw $v1, 0x0($a3)
    srav $a0, $a0, $s6
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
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
    lw $v0, -0x8($a1)
    nop
    sw $v0, -0x3($t0)
    lw $v0, -0x4($a1)
    nop
    sw $v0, 0x5($t0)
    lw $v0, 0x0($a1)
    nop
    sw $v0, 0xD($t0)
    lw $s6, 0x78($sp)
    nop
    lw $v0, 0x4($s6)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B2064
     addiu $a3, $a3, 0x1C
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B2064:
    addiu $t0, $t0, 0x1C
.L801B2068:
    addiu $a1, $a1, 0x14
    lw $s5, 0x80($sp)
    addiu $t8, $t8, 0x14
    addiu $s5, $s5, 0x1
    slt $v0, $s5, $fp
    bne $v0, $zero, .L801B1D9C
     sw $s5, 0x80($sp)
.L801B2084:
    lh $fp, 0x0($t8)
    addiu $t8, $t8, 0x4
    lh $v0, 0x0($t8)
    sw $zero, 0x80($sp)
    lh $v1, 0x2($t8)
    lh $a0, 0x4($t8)
    addu $t9, $s4, $v0
    addu $s1, $s4, $v1
    addu $s3, $s4, $a0
    addu $t3, $s7, $v0
    addu $s0, $s7, $v1
    blez $fp, .L801B2470
     addu $s2, $s7, $a0
    ori $v0, $zero, 0xE
    lui $s5, 0xFF
    ori $s5, $s5, 0xFFFF
    addiu $t1, $t8, 0x14
    lw $s6, 0x18($sp)
    addiu $t2, $a3, 0x7
    sw $s5, 0x50($sp)
    subu $v0, $v0, $s6
    sw $v0, 0x48($sp)
.L801B20DC:
    lh $v0, 0x0($t3)
    nop
    mult $v0, $a2
    lui $a0, %hi(bahamut_zero_mesh_work)
    lw $a0, %lo(bahamut_zero_mesh_work)($a0)
    lhu $v0, 0x0($t9)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lh $v0, 0x2($t3)
    nop
    mult $v0, $a2
    lhu $v1, 0x2($t9)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x2($a0)
    lh $v0, 0x4($t3)
    nop
    mult $v0, $a2
    lhu $v1, 0x4($t9)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($a0)
    lh $v0, 0x0($s0)
    nop
    mult $v0, $a2
    lhu $v1, 0x0($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x8($a0)
    lh $v0, 0x2($s0)
    nop
    mult $v0, $a2
    lhu $v1, 0x2($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0xA($a0)
    lh $v0, 0x4($s0)
    nop
    mult $v0, $a2
    lhu $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0xC($a0)
    lh $v0, 0x0($s2)
    nop
    mult $v0, $a2
    lhu $v1, 0x0($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x10($a0)
    lh $v0, 0x2($s2)
    nop
    mult $v0, $a2
    lhu $v1, 0x2($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x12($a0)
    lh $v0, 0x4($s2)
    nop
    mult $v0, $a2
    lui $s6, %hi(bahamut_zero_mesh_work)
    lw $s6, %lo(bahamut_zero_mesh_work)($s6)
    lhu $v1, 0x4($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x14($a0)
    addu $t4, $s6, $zero
    lui $v0, %hi(bahamut_zero_mesh_work)
    lw $v0, %lo(bahamut_zero_mesh_work)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t5, $v0, $zero
    lui $v0, %hi(bahamut_zero_mesh_work)
    lw $v0, %lo(bahamut_zero_mesh_work)($v0)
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
    lh $a0, 0x4($t1)
    lh $v0, 0x6($t1)
    lh $v1, 0x8($t1)
    addu $t9, $s4, $a0
    addu $s1, $s4, $v0
    addu $s3, $s4, $v1
    addu $t3, $s7, $a0
    addu $s0, $s7, $v0
    addu $s2, $s7, $v1
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B2458
     nop
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B2458
     addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lh $v1, -0xE($t1)
    nop
    addu $t0, $s7, $v1
    lh $v0, 0x0($t0)
    nop
    mult $v0, $a2
    lui $a0, %hi(bahamut_zero_mesh_work)
    lw $a0, %lo(bahamut_zero_mesh_work)($a0)
    addu $a1, $s4, $v1
    lhu $v0, 0x0($a1)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x18($a0)
    lh $v0, 0x2($t0)
    nop
    mult $v0, $a2
    lhu $v1, 0x2($a1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x1A($a0)
    lh $v0, 0x4($t0)
    nop
    mult $v0, $a2
    lhu $v1, 0x4($a1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x1C($a0)
    addiu $a0, $a0, 0x18
    addu $t4, $a0, $zero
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
    lui $s5, 0x800
    sw $s5, 0x0($a3)
    lw $s6, 0x48($sp)
    lw $s5, 0x10($sp)
    srav $a0, $a0, $s6
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    lw $s6, 0x50($sp)
    lui $s5, 0x800
    and $v0, $v0, $s6
    or $v0, $v0, $s5
    lui $s6, 0xFF00
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    lw $s5, 0x50($sp)
    and $v0, $v0, $s6
    and $v1, $a3, $s5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, -0xC($t1)
    nop
    sw $v0, -0x3($t2)
    lw $v0, -0x8($t1)
    nop
    sw $v0, 0x5($t2)
    lw $v0, -0x4($t1)
    nop
    sw $v0, 0xD($t2)
    lw $v0, 0x0($t1)
    nop
    sw $v0, 0x15($t2)
    lw $s6, 0x78($sp)
    nop
    lw $v0, 0x4($s6)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B2454
     addiu $a3, $a3, 0x24
    lbu $v0, 0x0($t2)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t2)
.L801B2454:
    addiu $t2, $t2, 0x24
.L801B2458:
    lw $s5, 0x80($sp)
    addiu $t1, $t1, 0x18
    addiu $s5, $s5, 0x1
    slt $v0, $s5, $fp
    bne $v0, $zero, .L801B20DC
     sw $s5, 0x80($sp)
.L801B2470:
    addu $v0, $a3, $zero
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
