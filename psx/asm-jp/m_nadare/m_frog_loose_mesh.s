# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_nadare 801B0020 DrawNadareIceFaces
# WHAT IT DOES: Draws an effect's mesh as loose triangles, each at a place of its own.
# HOW: Each triangle is seen from its own middle, turned by one matrix for all of them, and stands at its place in the mesh plus the place given
#      for it. A textured one gets its own shade or the request's as its brightness, a shaded one is mixed with the far colour. Quads are not
#      drawn: the mesh must have none.
# Entry: the model, the order table, the shift taken from 14 to make a depth coarser, the place for the packets, the triangles' places, the
#        matrix of the view and the mesh's own, whose place is overwritten. Exit: the place behind the last packet.
.section .text.DrawNadareIceFaces, "ax", @progbits
.globl DrawNadareIceFaces
DrawNadareIceFaces:
    addiu $sp, $sp, -0x70
    sw $s4, 0x58($sp)
    addu $s4, $a0, $zero
    lui $t0, 0x1F80
    ori $t0, $t0, 0x300
    lui $t9, 0x1F80
    ori $t9, $t9, 0x328
    sw $s0, 0x48($sp)
    addu $s0, $zero, $zero
    sw $fp, 0x68($sp)
    sw $s7, 0x64($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $a1, 0x8($sp)
    sw $a2, 0x10($sp)
    lw $v0, 0x0($s4)
    lw $s3, 0x80($sp)
    lw $fp, 0x84($sp)
    lw $s1, 0x88($sp)
    lw $v1, 0x0($v0)
    addiu $a2, $v0, 0x4
    addu $t8, $a2, $v1
    lh $s7, 0x0($t8)
    addiu $t8, $t8, 0x2
    sw $s7, 0x40($sp)
    lhu $v0, 0x0($t8)
    addiu $t8, $t8, 0x2
    lhu $v1, 0xC($s4)
    lh $a0, 0x0($t8)
    andi $v0, $v0, 0x19F
    or $v1, $v1, $v0
    addu $t1, $a2, $a0
    sh $v1, 0x18($sp)
    lh $v0, 0x2($t8)
    lh $v1, 0x4($t8)
    addu $t2, $a2, $v0
    blez $s7, .L801B0564
     addu $t5, $a2, $v1
    lui $s6, 0x5555
    ori $s6, $s6, 0x5556
    ori $v0, $zero, 0xE
    lui $s5, 0xFF
    ori $s5, $s5, 0xFFFF
    addiu $t7, $t8, 0x6
    addiu $t3, $a3, 0x7
    lw $s7, 0x10($sp)
    addiu $s2, $s3, 0x4
    subu $v0, $v0, $s7
    sw $v0, 0x20($sp)
.L801B00F0:
    lh $v1, 0x0($t1)
    lh $v0, 0x0($t2)
    lh $a0, 0x0($t5)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s6
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x20($t0)
    lh $v1, 0x2($t1)
    lh $v0, 0x2($t2)
    lh $a0, 0x2($t5)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s6
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x22($t0)
    lh $v1, 0x4($t1)
    lh $v0, 0x4($t2)
    lh $a0, 0x4($t5)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s6
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x24($t0)
    lhu $v0, 0x0($t1)
    lhu $v1, 0x20($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($t0)
    lhu $v0, 0x2($t1)
    lhu $v1, 0x22($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($t0)
    lhu $v0, 0x4($t1)
    lhu $v1, 0x24($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x4($t0)
    lhu $v0, 0x0($t2)
    lhu $v1, 0x20($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x8($t0)
    lhu $v0, 0x2($t2)
    lhu $v1, 0x22($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xA($t0)
    lhu $v0, 0x4($t2)
    lhu $v1, 0x24($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xC($t0)
    lhu $v0, 0x0($t5)
    lhu $v1, 0x20($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($t0)
    lhu $v0, 0x2($t5)
    lhu $v1, 0x22($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x12($t0)
    lhu $v1, 0x4($t5)
    lhu $a0, 0x24($t0)
    lhu $v0, 0x20($t0)
    subu $v1, $v1, $a0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x14($t0)
    lh $v1, 0x0($s3)
    addiu $s3, $s3, 0x8
    addu $v0, $v0, $v1
    sw $v0, 0x14($s1)
    lhu $v0, 0x22($t0)
    lh $v1, -0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    sw $v0, 0x18($s1)
    lhu $v0, 0x24($t0)
    lh $v1, 0x0($s2)
    addiu $s2, $s2, 0x8
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    sw $v0, 0x1C($s1)
    lw $t4, 0x0($fp)
    lw $t5, 0x4($fp)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($fp)
    lw $t5, 0xC($fp)
    lw $t6, 0x10($fp)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lhu $t4, 0x0($s1)
    lhu $t5, 0x6($s1)
    lhu $t6, 0xC($s1)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($t9)
    sh $t5, 0x6($t9)
    sh $t6, 0xC($t9)
    addiu $v0, $s1, 0x2
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addiu $v0, $t9, 0x2
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($v0)
    sh $t5, 0x6($v0)
    sh $t6, 0xC($v0)
    addiu $v0, $s1, 0x4
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addiu $v0, $t9, 0x4
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($v0)
    sh $t5, 0x6($v0)
    sh $t6, 0xC($v0)
    lw $t4, 0x14($fp)
    lw $t5, 0x18($fp)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($fp)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $v0, $s1, 0x14
    lhu $t5, 0x4($v0)
    lhu $t4, 0x0($v0)
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    mtc2 $t4, $0
    lwc2 $1, 0x8($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $t9, 0x14
    swc2 $9, 0x0($v0)
    swc2 $10, 0x4($v0)
    swc2 $11, 0x8($v0)
    lw $t4, 0x0($t9)
    lw $t5, 0x4($t9)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($t9)
    lw $t5, 0xC($t9)
    lw $t6, 0x10($t9)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($t9)
    lw $t5, 0x18($t9)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($t9)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $v1, $t0, 0x8
    addiu $v0, $t0, 0x10
    lwc2 $0, 0x0($t0)
    lwc2 $1, 0x4($t0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0xA($t7)
    lh $v1, 0xE($t7)
    addu $t1, $a2, $v0
    lh $v0, 0xC($t7)
    addu $t5, $a2, $v1
    addu $t2, $a2, $v0
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($sp)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B054C
     nop
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v0, 0x700
    sw $v0, 0x0($a3)
    addiu $v0, $sp, 0x4
    swc2 $7, 0x0($v0)
    lw $a0, 0x4($sp)
    lw $s7, 0x20($sp)
    lw $v1, 0x0($a3)
    srav $a0, $a0, $s7
    lw $s7, 0x8($sp)
    sll $a0, $a0, 2
    addu $a0, $a0, $s7
    lui $s7, 0xFF00
    lw $v0, 0x0($a0)
    and $v1, $v1, $s7
    and $v0, $v0, $s5
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $s5
    and $v0, $v0, $s7
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    addiu $a0, $a3, 0x8
    addiu $v1, $a3, 0x10
    addiu $v0, $a3, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    lw $v0, 0x2($t7)
    nop
    sw $v0, 0x5($t3)
    lhu $v0, 0x6($t7)
    nop
    sh $v0, 0xD($t3)
    lhu $s7, 0x18($sp)
    lhu $v0, 0x8($t7)
    sh $s7, 0xF($t3)
    sh $v0, 0x15($t3)
    lw $v0, 0x4($s4)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B050C
     lui $v1, 0x2400
    lbu $a1, 0x0($t7)
    j .L801B0510
     nop
.L801B050C:
    lh $a1, 0xA($s4)
.L801B0510:
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sw $a0, -0x3($t3)
    lw $v0, 0x4($s4)
    lbu $v1, 0x0($t3)
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B0544
     addiu $a3, $a3, 0x20
    ori $v1, $v1, 0x2
.L801B0544:
    sb $v1, 0x0($t3)
    addiu $t3, $t3, 0x20
.L801B054C:
    addiu $t7, $t7, 0x10
    lw $s7, 0x40($sp)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s7
    bne $v0, $zero, .L801B00F0
     addiu $t8, $t8, 0x10
.L801B0564:
    addiu $t8, $t8, 0x4
    lh $s7, 0x0($t8)
    addiu $t8, $t8, 0x4
    addu $s0, $zero, $zero
    sw $s7, 0x40($sp)
    lh $v0, 0x0($t8)
    lh $v1, 0x4($t8)
    addu $t1, $a2, $v0
    lh $v0, 0x2($t8)
    addu $t5, $a2, $v1
    blez $s7, .L801B0A14
     addu $t2, $a2, $v0
    lui $s5, 0x5555
    ori $s5, $s5, 0x5556
    ori $v0, $zero, 0xE
    lui $s2, 0xFF
    ori $s2, $s2, 0xFFFF
    lui $s6, 0xFF00
    addiu $a1, $t8, 0x10
    addiu $t7, $a3, 0x14
    lw $s7, 0x10($sp)
    addiu $t3, $s3, 0x4
    subu $v0, $v0, $s7
    sw $v0, 0x28($sp)
.L801B05C4:
    lh $v1, 0x0($t1)
    lh $v0, 0x0($t2)
    lh $a0, 0x0($t5)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s5
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x20($t0)
    lh $v1, 0x2($t1)
    lh $v0, 0x2($t2)
    lh $a0, 0x2($t5)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s5
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x22($t0)
    lh $v1, 0x4($t1)
    lh $v0, 0x4($t2)
    lh $a0, 0x4($t5)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s5
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x24($t0)
    lhu $v0, 0x0($t1)
    lhu $v1, 0x20($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($t0)
    lhu $v0, 0x2($t1)
    lhu $v1, 0x22($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($t0)
    lhu $v0, 0x4($t1)
    lhu $v1, 0x24($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x4($t0)
    lhu $v0, 0x0($t2)
    lhu $v1, 0x20($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x8($t0)
    lhu $v0, 0x2($t2)
    lhu $v1, 0x22($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xA($t0)
    lhu $v0, 0x4($t2)
    lhu $v1, 0x24($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xC($t0)
    lhu $v0, 0x0($t5)
    lhu $v1, 0x20($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($t0)
    lhu $v0, 0x2($t5)
    lhu $v1, 0x22($t0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x12($t0)
    lhu $v1, 0x4($t5)
    lhu $a0, 0x24($t0)
    lhu $v0, 0x20($t0)
    subu $v1, $v1, $a0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x14($t0)
    lh $v1, 0x0($s3)
    addiu $s3, $s3, 0x8
    addu $v0, $v0, $v1
    sw $v0, 0x14($s1)
    lhu $v0, 0x22($t0)
    lh $v1, -0x2($t3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    sw $v0, 0x18($s1)
    lhu $v0, 0x24($t0)
    lh $v1, 0x0($t3)
    addiu $t3, $t3, 0x8
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    sw $v0, 0x1C($s1)
    lw $t4, 0x0($fp)
    lw $t5, 0x4($fp)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($fp)
    lw $t5, 0xC($fp)
    lw $t6, 0x10($fp)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lhu $t4, 0x0($s1)
    lhu $t5, 0x6($s1)
    lhu $t6, 0xC($s1)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($t9)
    sh $t5, 0x6($t9)
    sh $t6, 0xC($t9)
    addiu $v0, $s1, 0x2
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addiu $v0, $t9, 0x2
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($v0)
    sh $t5, 0x6($v0)
    sh $t6, 0xC($v0)
    addiu $v0, $s1, 0x4
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addiu $v0, $t9, 0x4
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($v0)
    sh $t5, 0x6($v0)
    sh $t6, 0xC($v0)
    lw $t4, 0x14($fp)
    lw $t5, 0x18($fp)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($fp)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $v0, $s1, 0x14
    lhu $t5, 0x4($v0)
    lhu $t4, 0x0($v0)
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    mtc2 $t4, $0
    lwc2 $1, 0x8($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $t9, 0x14
    swc2 $9, 0x0($v0)
    swc2 $10, 0x4($v0)
    swc2 $11, 0x8($v0)
    lw $t4, 0x0($t9)
    lw $t5, 0x4($t9)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($t9)
    lw $t5, 0xC($t9)
    lw $t6, 0x10($t9)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($t9)
    lw $t5, 0x18($t9)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($t9)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $v1, $t0, 0x8
    addiu $v0, $t0, 0x10
    lwc2 $0, 0x0($t0)
    lwc2 $1, 0x4($t0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0x4($a1)
    lh $v1, 0x8($a1)
    addu $t1, $a2, $v0
    lh $v0, 0x6($a1)
    addu $t5, $a2, $v1
    addu $t2, $a2, $v0
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($sp)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B09FC
     nop
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v0, 0x600
    sw $v0, 0x0($a3)
    addiu $v0, $sp, 0x4
    swc2 $7, 0x0($v0)
    lw $a0, 0x4($sp)
    lw $s7, 0x28($sp)
    lw $v1, 0x0($a3)
    srav $a0, $a0, $s7
    lw $s7, 0x8($sp)
    sll $a0, $a0, 2
    addu $a0, $a0, $s7
    lw $v0, 0x0($a0)
    and $v1, $v1, $s6
    and $v0, $v0, $s2
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $s2
    and $v0, $v0, $s6
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    addiu $a0, $a3, 0x8
    addiu $v1, $a3, 0x10
    addiu $v0, $a3, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    addiu $v1, $t8, 0x8
    addiu $v0, $t8, 0xC
    lwc2 $20, 0x0($v1)
    lwc2 $21, 0x0($v0)
    lwc2 $22, 0x0($a1)
    lwc2 $6, 0x0($a1)
    lhu $s7, 0xA($s4)
    nop
    mtc2 $s7, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $v1, $a3, 0x4
    addiu $v0, $a3, 0xC
    swc2 $20, 0x0($v1)
    swc2 $21, 0x0($v0)
    swc2 $22, 0x0($t7)
    lw $v0, 0x4($s4)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B09F0
     ori $v1, $zero, 0x30
    ori $v1, $zero, 0x32
.L801B09F0:
    sb $v1, -0xD($t7)
    addiu $t7, $t7, 0x1C
    addiu $a3, $a3, 0x1C
.L801B09FC:
    addiu $a1, $a1, 0x14
    lw $s7, 0x40($sp)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s7
    bne $v0, $zero, .L801B05C4
     addiu $t8, $t8, 0x14
.L801B0A14:
    addu $v0, $a3, $zero
    lw $fp, 0x68($sp)
    lw $s7, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_nadare 801B0A48 DrawNadarePlainMesh
# WHAT IT DOES: Draws an effect's mesh without fading it. Nothing here is known to call it.
# HOW: Goes through the four lists. A face is left out when a corner lies too far out or when it shows its back. The depth of its middle gives
#      its place in the order. A textured face has its own shade if the request says so, else the texture's plain colours. The request's fade is
#      not used.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets. Exit: the place
#        behind the last packet.
.section .text.DrawNadarePlainMesh, "ax", @progbits
.globl DrawNadarePlainMesh
DrawNadarePlainMesh:
    addiu $sp, $sp, -0x50
    sw $s1, 0x34($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x30($sp)
    addu $s0, $a1, $zero
    sw $s5, 0x44($sp)
    addu $s5, $a2, $zero
    sw $s6, 0x48($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    lw $v0, 0x0($s1)
    addu $t5, $zero, $zero
    lw $v1, 0x0($v0)
    addiu $t3, $v0, 0x4
    addu $t2, $t3, $v1
    lh $t9, 0x0($t2)
    addiu $t2, $t2, 0x2
    lhu $v0, 0x0($t2)
    addiu $t2, $t2, 0x2
    lhu $v1, 0xC($s1)
    lh $a0, 0x0($t2)
    andi $v0, $v0, 0x19F
    or $s3, $v1, $v0
    addu $t8, $t3, $a0
    lh $v0, 0x2($t2)
    lh $v1, 0x4($t2)
    addu $t7, $t3, $v0
    blez $t9, .L801B0C4C
     addu $t6, $t3, $v1
    ori $v0, $zero, 0xE
    subu $s4, $v0, $s5
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
    lui $s2, 0xFF00
    addiu $t0, $t2, 0x6
    addiu $t1, $a3, 0x4
.L801B0ADC:
    lwc2 $0, 0x0($t8)
    lwc2 $1, 0x4($t8)
    lwc2 $2, 0x0($t7)
    lwc2 $3, 0x4($t7)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0xA($t0)
    lh $v1, 0xE($t0)
    addu $t8, $t3, $v0
    lh $v0, 0xC($t0)
    addu $t6, $t3, $v1
    addu $t7, $t3, $v0
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($sp)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0C38
     addiu $v0, $sp, 0x4
    swc2 $24, 0x0($v0)
    lw $v0, 0x4($sp)
    nop
    blez $v0, .L801B0C38
     nop
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v0, 0x700
    sw $v0, 0x0($a3)
    addiu $v0, $sp, 0x8
    swc2 $7, 0x0($v0)
    lw $a0, 0x8($sp)
    lw $v1, 0x0($a3)
    srav $a0, $a0, $s4
    sll $a0, $a0, 2
    addu $a0, $a0, $s0
    lw $v0, 0x0($a0)
    and $v1, $v1, $s2
    and $v0, $v0, $a2
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $a2
    and $v0, $v0, $s2
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    addiu $a0, $a3, 0x8
    addiu $v1, $a3, 0x10
    addiu $v0, $a3, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    lw $v0, 0x2($t0)
    nop
    sw $v0, 0x8($t1)
    lhu $v0, 0x6($t0)
    nop
    sh $v0, 0x10($t1)
    lhu $v0, 0x8($t0)
    sh $s3, 0x12($t1)
    sh $v0, 0x18($t1)
    lw $v0, 0x4($s1)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B0C24
     lui $v1, 0x2400
    lbu $a1, 0x0($t0)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    j .L801B0C30
     sw $a0, 0x0($t1)
.L801B0C24:
    lui $v0, 0x2480
    ori $v0, $v0, 0x8080
    sw $v0, 0x0($t1)
.L801B0C30:
    addiu $t1, $t1, 0x20
    addiu $a3, $a3, 0x20
.L801B0C38:
    addiu $t0, $t0, 0x10
    addiu $t5, $t5, 0x1
    slt $v0, $t5, $t9
    bne $v0, $zero, .L801B0ADC
     addiu $t2, $t2, 0x10
.L801B0C4C:
    lh $t9, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $t5, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $t8, $t3, $v0
    lh $v0, 0x2($t2)
    addu $t6, $t3, $v1
    blez $t9, .L801B0E2C
     addu $t7, $t3, $v0
    lui $s2, 0x900
    ori $v0, $zero, 0xE
    subu $s4, $v0, $s5
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
    lui $s6, 0xFF00
    addiu $t0, $t2, 0x12
    addiu $t1, $a3, 0x4
.L801B0C94:
    lwc2 $0, 0x0($t8)
    lwc2 $1, 0x4($t8)
    lwc2 $2, 0x0($t7)
    lwc2 $3, 0x4($t7)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0x2($t0)
    lh $v1, 0x6($t0)
    addu $t8, $t3, $v0
    lh $v0, 0x4($t0)
    addu $t6, $t3, $v1
    addu $t7, $t3, $v0
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($sp)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0E18
     addiu $v0, $sp, 0x4
    swc2 $24, 0x0($v0)
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B0E18
     addiu $a0, $a3, 0x8
    addiu $v1, $a3, 0x10
    addiu $v0, $a3, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    lh $v0, -0xC($t0)
    nop
    addu $v0, $t3, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $a3, 0x20
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $sp, 0x8
    swc2 $7, 0x0($v0)
    lw $a0, 0x8($sp)
    sw $s2, 0x0($a3)
    srav $a0, $a0, $s4
    sll $a0, $a0, 2
    addu $a0, $a0, $s0
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $a2
    or $v0, $v0, $s2
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $a2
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
    lhu $v0, -0x2($t0)
    sh $s3, 0x12($t1)
    sh $v0, 0x20($t1)
    lw $v0, 0x4($s1)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B0E04
     lui $v1, 0x2C00
    lbu $a1, 0x0($t0)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    j .L801B0E10
     sw $a0, 0x0($t1)
.L801B0E04:
    lui $v0, 0x2C80
    ori $v0, $v0, 0x8080
    sw $v0, 0x0($t1)
.L801B0E10:
    addiu $t1, $t1, 0x28
    addiu $a3, $a3, 0x28
.L801B0E18:
    addiu $t0, $t0, 0x14
    addiu $t5, $t5, 0x1
    slt $v0, $t5, $t9
    bne $v0, $zero, .L801B0C94
     addiu $t2, $t2, 0x14
.L801B0E2C:
    lh $t9, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $t5, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $t8, $t3, $v0
    lh $v0, 0x2($t2)
    addu $t6, $t3, $v1
    blez $t9, .L801B0F98
     addu $t7, $t3, $v0
    ori $v0, $zero, 0xE
    subu $s1, $v0, $s5
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $a2, 0xFF00
    addiu $a1, $t2, 0x10
    addiu $t0, $a3, 0x14
.L801B0E70:
    lwc2 $0, 0x0($t8)
    lwc2 $1, 0x4($t8)
    lwc2 $2, 0x0($t7)
    lwc2 $3, 0x4($t7)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0x4($a1)
    lh $v1, 0x8($a1)
    addu $t8, $t3, $v0
    lh $v0, 0x6($a1)
    addu $t6, $t3, $v1
    addu $t7, $t3, $v0
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($sp)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0F88
     addiu $t2, $t2, 0x14
    addiu $v0, $sp, 0x4
    swc2 $24, 0x0($v0)
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B0F88
     nop
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v0, 0x600
    sw $v0, 0x0($a3)
    addiu $v0, $sp, 0x8
    swc2 $7, 0x0($v0)
    lw $a0, 0x8($sp)
    lw $v1, 0x0($a3)
    srav $a0, $a0, $s1
    sll $a0, $a0, 2
    addu $a0, $a0, $s0
    lw $v0, 0x0($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $a2
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    addiu $a0, $a3, 0x8
    addiu $v1, $a3, 0x10
    addiu $v0, $a3, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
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
.L801B0F88:
    addiu $t5, $t5, 0x1
    slt $v0, $t5, $t9
    bne $v0, $zero, .L801B0E70
     addiu $a1, $a1, 0x14
.L801B0F98:
    lh $t9, 0x0($t2)
    addiu $t2, $t2, 0x4
    addu $t5, $zero, $zero
    lh $v0, 0x0($t2)
    lh $v1, 0x4($t2)
    addu $t8, $t3, $v0
    lh $v0, 0x2($t2)
    addu $t6, $t3, $v1
    blez $t9, .L801B112C
     addu $t7, $t3, $v0
    lui $a2, 0x800
    ori $v0, $zero, 0xE
    subu $s1, $v0, $s5
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $s2, 0xFF00
    addiu $a1, $t2, 0x14
    addiu $t0, $a3, 0x1C
.L801B0FE0:
    lwc2 $0, 0x0($t8)
    lwc2 $1, 0x4($t8)
    lwc2 $2, 0x0($t7)
    lwc2 $3, 0x4($t7)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0x4($a1)
    lh $v1, 0x8($a1)
    addu $t8, $t3, $v0
    lh $v0, 0x6($a1)
    addu $t6, $t3, $v1
    addu $t7, $t3, $v0
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($sp)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B1120
     addiu $t5, $t5, 0x1
    addiu $v0, $sp, 0x4
    swc2 $24, 0x0($v0)
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B1120
     addiu $a0, $a3, 0x8
    addiu $v1, $a3, 0x10
    addiu $v0, $a3, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    lh $v0, -0xE($a1)
    nop
    addu $v0, $t3, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $a3, 0x20
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $sp, 0x8
    swc2 $7, 0x0($v0)
    lw $a0, 0x8($sp)
    sw $a2, 0x0($a3)
    srav $a0, $a0, $s1
    sll $a0, $a0, 2
    addu $a0, $a0, $s0
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $t1
    or $v0, $v0, $a2
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $s2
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
.L801B1120:
    slt $v0, $t5, $t9
    bne $v0, $zero, .L801B0FE0
     addiu $a1, $a1, 0x18
.L801B112C:
    addu $v0, $a3, $zero
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop
