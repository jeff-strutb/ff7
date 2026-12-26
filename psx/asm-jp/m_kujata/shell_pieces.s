# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kujata 801B1348 DrawKjataLightningShell
# WHAT IT DOES: Draws the shell while the pieces of the lightning move into their places in it.
# HOW: Each triangle goes from a place on the lightning to the triangle's own place, moved outwards. It is drawn
#      with a piece of the lightning's texture, and once the fade begins with its own texture over it.
# Entry: the model, the order table, the shift taken from 14 to make a depth coarser, the place for the packets, where
#        the pieces come from, how far out they end, the cuts of the lightning's texture, how far they are, how far the
#        lightning has faded, the matrix of the view and the shell's own. Exit: the place behind the last packet.
.section .text.DrawKjataLightningShell, "ax", @progbits
.globl DrawKjataLightningShell
DrawKjataLightningShell:
    addiu $sp, $sp, -0xA8
    sw $s5, 0x94($sp)
    lw $s5, 0xB8($sp)
    sw $s4, 0x90($sp)
    lw $s4, 0xBC($sp)
    sw $s3, 0x8C($sp)
    lw $s3, 0xC0($sp)
    sw $s7, 0x9C($sp)
    lw $s7, 0xC4($sp)
    sw $s6, 0x98($sp)
    lw $s6, 0xC8($sp)
    sw $s1, 0x84($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x80($sp)
    addu $s0, $a3, $zero
    sw $s2, 0x88($sp)
    lw $s2, 0xD0($sp)
    addu $a0, $zero, $zero
    sw $a1, 0x20($sp)
    addu $a1, $zero, $zero
    sw $a2, 0x28($sp)
    sw $s6, 0x78($sp)
    lw $s6, 0xCC($sp)
    addu $a2, $zero, $zero
    sw $ra, 0xA4($sp)
    sw $fp, 0xA0($sp)
    jal SetFarColor
     sw $s6, 0x38($sp)
    lui $a3, 0x1F80
    ori $a3, $a3, 0x300
    lui $t8, 0x1F80
    ori $t8, $t8, 0x328
    addu $fp, $zero, $zero
    lw $v0, 0x0($s1)
    nop
    lw $v1, 0x0($v0)
    addiu $t9, $v0, 0x4
    addu $a1, $t9, $v1
    lh $s6, 0x0($a1)
    addiu $a1, $a1, 0x2
    sw $s6, 0x40($sp)
    lhu $v0, 0x0($a1)
    addiu $a1, $a1, 0x2
    lhu $v1, 0xC($s1)
    lh $a0, 0x0($a1)
    lhu $s6, 0x78($sp)
    andi $v0, $v0, 0x19F
    or $v1, $v1, $v0
    sh $v1, 0x48($sp)
    lh $v0, 0x2($a1)
    lh $v1, 0x4($a1)
    addu $t0, $t9, $a0
    sh $s6, 0x30($sp)
    lw $s6, 0x40($sp)
    addu $t1, $t9, $v0
    blez $s6, .L801B1ABC
     addu $t2, $t9, $v1
    lui $s6, 0x5555
    ori $s6, $s6, 0x5556
    sll $v0, $s7, 16
    sra $s7, $v0, 16
    ori $v1, $zero, 0x1000
    sw $s6, 0x50($sp)
    subu $s6, $v1, $s7
    ori $v0, $zero, 0xE
    lui $s1, 0xFF
    ori $s1, $s1, 0xFFFF
    addiu $a2, $sp, 0x18
    sw $s6, 0x58($sp)
    lw $s6, 0x28($sp)
    addiu $t3, $a1, 0xE
    subu $v0, $v0, $s6
    lw $s6, 0x78($sp)
    addiu $a1, $s0, 0x1C
    sw $v0, 0x60($sp)
    sll $v0, $s6, 16
    sra $v0, $v0, 16
    subu $v1, $v1, $v0
    sw $v0, 0x78($sp)
    sw $v1, 0x68($sp)
.L801B1488:
    lh $v1, 0x0($t0)
    lh $v0, 0x0($t1)
    lh $a0, 0x0($t2)
    lw $s6, 0x50($sp)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s6
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x20($a3)
    lh $v1, 0x2($t0)
    lh $v0, 0x2($t1)
    lh $a0, 0x2($t2)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s6
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x22($a3)
    lh $v1, 0x4($t0)
    lh $v0, 0x4($t1)
    lh $a0, 0x4($t2)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s6
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x24($a3)
    lhu $v0, 0x0($t0)
    lhu $v1, 0x20($a3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($a3)
    lhu $v0, 0x2($t0)
    lhu $v1, 0x22($a3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($a3)
    lhu $v0, 0x4($t0)
    lhu $v1, 0x24($a3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x4($a3)
    lhu $v0, 0x0($t1)
    lhu $v1, 0x20($a3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x8($a3)
    lhu $v0, 0x2($t1)
    lhu $v1, 0x22($a3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xA($a3)
    lhu $v0, 0x4($t1)
    lhu $v1, 0x24($a3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xC($a3)
    lhu $v0, 0x0($t2)
    lhu $v1, 0x20($a3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($a3)
    lhu $v0, 0x2($t2)
    lhu $v1, 0x22($a3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x12($a3)
    lhu $v1, 0x4($t2)
    lhu $a0, 0x24($a3)
    lhu $v0, 0x20($a3)
    subu $v1, $v1, $a0
    sll $v0, $v0, 16
    sh $v1, 0x14($a3)
    lh $v1, 0x0($s4)
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    mult $v0, $s7
    lw $s6, 0x58($sp)
    mflo $v1
    lh $v0, 0x0($s5)
    nop
    mult $v0, $s6
    mflo $v0
    addu $v1, $v1, $v0
    sra $v1, $v1, 12
    sw $v1, 0x14($s2)
    lhu $v0, 0x22($a3)
    lh $v1, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    mult $v0, $s7
    mflo $v1
    lh $v0, 0x2($s5)
    nop
    mult $v0, $s6
    mflo $v0
    addu $v1, $v1, $v0
    sra $v1, $v1, 12
    sw $v1, 0x18($s2)
    lhu $v0, 0x24($a3)
    lh $v1, 0x4($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    mult $v0, $s7
    mflo $v1
    lh $v0, 0x4($s5)
    nop
    mult $v0, $s6
    addiu $s4, $s4, 0x8
    addiu $s5, $s5, 0x8
    mflo $v0
    addu $v1, $v1, $v0
    sra $v1, $v1, 12
    sw $v1, 0x1C($s2)
    lw $s6, 0x38($sp)
    nop
    addu $t4, $s6, $zero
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
    addu $t4, $s2, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $t8, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s2, 0x2
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addiu $v0, $t8, 0x2
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s2, 0x4
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addiu $v0, $t8, 0x4
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $s6, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $v0, $s2, 0x14
    addu $t4, $v0, $zero
    lhu $t6, 0x4($t4)
    lhu $t5, 0x0($t4)
    sll $t6, $t6, 16
    or $t5, $t5, $t6
    mtc2 $t5, $0
    lwc2 $1, 0x8($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $t8, 0x14
    addu $t4, $v0, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    addu $t4, $t8, $zero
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
    addu $t4, $t8, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addu $t4, $a3, $zero
    addiu $v0, $a3, 0x8
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x10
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
    lh $v0, 0x2($t3)
    lh $v1, 0x6($t3)
    addu $t0, $t9, $v0
    lh $v0, 0x4($t3)
    addu $t2, $t9, $v1
    addu $t1, $t9, $v0
    addiu $v0, $sp, 0x10
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x10($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B1AA4
     addiu $fp, $fp, 0x1
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $s6, 0x700
    addiu $v0, $sp, 0x14
    sw $s6, 0x0($s0)
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lw $a0, 0x14($sp)
    lw $s6, 0x60($sp)
    lw $v1, 0x0($s0)
    srav $a0, $a0, $s6
    lw $s6, 0x20($sp)
    sll $a0, $a0, 2
    addu $a0, $a0, $s6
    lui $s6, 0xFF00
    lw $v0, 0x0($a0)
    and $v1, $v1, $s6
    and $v0, $v0, $s1
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    lw $v0, 0x0($a0)
    and $v1, $s0, $s1
    and $v0, $v0, $s6
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    addiu $v0, $s0, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s0, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $s0, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lui $v1, 0x80
    ori $v1, $v1, 0x8080
    ori $v0, $zero, 0x2C
    sh $v0, -0x6($a1)
    sw $v1, 0x18($sp)
    addu $t4, $a2, $zero
    lwc2 $6, 0x0($t4)
    lhu $s6, 0x30($sp)
    nop
    addu $t4, $s6, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addu $t4, $a2, $zero
    swc2 $22, 0x0($t4)
    lw $v0, 0x18($sp)
    lui $s6, 0x2600
    or $v0, $v0, $s6
    sw $v0, -0x18($a1)
    lhu $v0, 0x0($s3)
    lui $v1, 0x7808
    or $v0, $v0, $v1
    sw $v0, -0x10($a1)
    lhu $v0, 0x2($s3)
    nop
    sh $v0, -0x8($a1)
    lhu $v0, 0x4($s3)
    addiu $s0, $s0, 0x20
    sh $v0, 0x0($a1)
    lw $s6, 0x78($sp)
    nop
    beq $s6, $zero, .L801B1AA4
     addiu $a1, $a1, 0x20
    lw $a0, 0x14($sp)
    lui $s6, 0x700
    sw $s6, 0x0($s0)
    lw $s6, 0x60($sp)
    and $v1, $s0, $s1
    srav $a0, $a0, $s6
    lw $s6, 0x20($sp)
    sll $a0, $a0, 2
    addu $a0, $a0, $s6
    lw $v0, 0x0($a0)
    lui $s6, 0x700
    and $v0, $v0, $s1
    or $v0, $v0, $s6
    sw $v0, 0x0($s0)
    lw $v0, 0x0($a0)
    lui $s6, 0xFF00
    and $v0, $v0, $s6
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    addiu $v0, $s0, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s0, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $s0, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lhu $s6, 0x48($sp)
    nop
    sh $s6, -0x6($a1)
    lh $v0, -0x8($t3)
    nop
    sll $v1, $v0, 8
    or $v1, $v1, $v0
    sll $v0, $v0, 16
    or $v1, $v1, $v0
    sw $v1, 0x18($sp)
    addu $t4, $a2, $zero
    lwc2 $6, 0x0($t4)
    lw $s6, 0x68($sp)
    nop
    addu $t4, $s6, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addu $t4, $a2, $zero
    swc2 $22, 0x0($t4)
    lw $v0, 0x18($sp)
    lui $s6, 0x2600
    or $v0, $v0, $s6
    sw $v0, -0x18($a1)
    lw $v0, -0x6($t3)
    nop
    sw $v0, -0x10($a1)
    lhu $v0, -0x2($t3)
    nop
    sh $v0, -0x8($a1)
    lhu $v0, 0x0($t3)
    addiu $s0, $s0, 0x20
    sh $v0, 0x0($a1)
    addiu $a1, $a1, 0x20
.L801B1AA4:
    addiu $t3, $t3, 0x10
    lw $s6, 0x40($sp)
    nop
    slt $v0, $fp, $s6
    bne $v0, $zero, .L801B1488
     addiu $s3, $s3, 0x6
.L801B1ABC:
    addu $v0, $s0, $zero
    lw $ra, 0xA4($sp)
    lw $fp, 0xA0($sp)
    lw $s7, 0x9C($sp)
    lw $s6, 0x98($sp)
    lw $s5, 0x94($sp)
    lw $s4, 0x90($sp)
    lw $s3, 0x8C($sp)
    lw $s2, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0xA8
    jr $ra
     nop

# @routine m_kujata 801B1AF4 DrawKjataClosingShell
# WHAT IT DOES: Draws the shell while its pieces come together.
# HOW: Each triangle stands apart from its place by a part of its own way out. It has its own texture, and the
#      lightning's over it while the fade lasts.
# Entry: the model, the order table, the shift taken from 14, the place for the packets, the ways out, the cuts of the
#        lightning's texture, how far out they are, the fade, the matrix of the view and the shell's own.
#        Exit: the place behind the last packet.
.section .text.DrawKjataClosingShell, "ax", @progbits
.globl DrawKjataClosingShell
DrawKjataClosingShell:
    addiu $sp, $sp, -0x88
    sw $s4, 0x70($sp)
    lw $s4, 0x98($sp)
    sw $s3, 0x6C($sp)
    lw $s3, 0x9C($sp)
    sw $s7, 0x7C($sp)
    lw $s7, 0xA0($sp)
    sw $s5, 0x74($sp)
    lw $s5, 0xA4($sp)
    sw $s1, 0x64($sp)
    addu $s1, $a0, $zero
    sw $fp, 0x80($sp)
    addu $fp, $a2, $zero
    sw $s0, 0x60($sp)
    addu $s0, $a3, $zero
    sw $s2, 0x68($sp)
    lw $s2, 0xAC($sp)
    addu $a0, $zero, $zero
    sw $a1, 0x20($sp)
    addu $a1, $zero, $zero
    sw $s5, 0x58($sp)
    lw $s5, 0xA8($sp)
    addu $a2, $zero, $zero
    sw $ra, 0x84($sp)
    sw $s6, 0x78($sp)
    jal SetFarColor
     sw $s5, 0x30($sp)
    lui $a3, 0x1F80
    ori $a3, $a3, 0x300
    lui $t8, 0x1F80
    ori $t8, $t8, 0x328
    addu $s6, $zero, $zero
    lw $v0, 0x0($s1)
    nop
    lw $v1, 0x0($v0)
    addiu $t9, $v0, 0x4
    addu $a1, $t9, $v1
    lh $s5, 0x0($a1)
    addiu $a1, $a1, 0x2
    sw $s5, 0x38($sp)
    lhu $v0, 0x0($a1)
    addiu $a1, $a1, 0x2
    lhu $v1, 0xC($s1)
    lh $a0, 0x0($a1)
    lhu $s5, 0x58($sp)
    andi $v0, $v0, 0x19F
    or $v1, $v1, $v0
    sh $v1, 0x40($sp)
    lh $v0, 0x2($a1)
    lh $v1, 0x4($a1)
    addu $t0, $t9, $a0
    sh $s5, 0x28($sp)
    lw $s5, 0x38($sp)
    addu $t1, $t9, $v0
    blez $s5, .L801B2218
     addu $t3, $t9, $v1
    lui $s5, 0x5555
    ori $s5, $s5, 0x5556
    sll $v0, $s7, 16
    sra $s7, $v0, 16
    ori $v0, $zero, 0xE
    subu $fp, $v0, $fp
    lui $s1, 0xFF
    ori $s1, $s1, 0xFFFF
    addiu $a2, $sp, 0x18
    addiu $t2, $a1, 0xE
    sw $s5, 0x48($sp)
    lw $s5, 0x58($sp)
    addiu $a1, $s0, 0x1C
    sll $v0, $s5, 16
    sra $v0, $v0, 16
    sw $v0, 0x58($sp)
.L801B1C14:
    lh $v1, 0x0($t0)
    lh $v0, 0x0($t1)
    lh $a0, 0x0($t3)
    lw $s5, 0x48($sp)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s5
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x20($a3)
    lh $v1, 0x2($t0)
    lh $v0, 0x2($t1)
    lh $a0, 0x2($t3)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s5
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x22($a3)
    lh $v1, 0x4($t0)
    lh $v0, 0x4($t1)
    lh $a0, 0x4($t3)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s5
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x24($a3)
    lhu $v0, 0x0($t0)
    lhu $v1, 0x20($a3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($a3)
    lhu $v0, 0x2($t0)
    lhu $v1, 0x22($a3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($a3)
    lhu $v0, 0x4($t0)
    lhu $v1, 0x24($a3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x4($a3)
    lhu $v0, 0x0($t1)
    lhu $v1, 0x20($a3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x8($a3)
    lhu $v0, 0x2($t1)
    lhu $v1, 0x22($a3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xA($a3)
    lhu $v0, 0x4($t1)
    lhu $v1, 0x24($a3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xC($a3)
    lhu $v0, 0x0($t3)
    lhu $v1, 0x20($a3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($a3)
    lhu $v0, 0x2($t3)
    lhu $v1, 0x22($a3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x12($a3)
    lhu $v0, 0x4($t3)
    lhu $v1, 0x24($a3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x14($a3)
    lh $v0, 0x0($s4)
    nop
    mult $v0, $s7
    lhu $v1, 0x20($a3)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sw $v1, 0x14($s2)
    lh $v0, 0x2($s4)
    nop
    mult $v0, $s7
    lhu $v1, 0x22($a3)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sw $v1, 0x18($s2)
    lh $v0, 0x4($s4)
    nop
    mult $v0, $s7
    lhu $v1, 0x24($a3)
    addiu $s4, $s4, 0x8
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sw $v1, 0x1C($s2)
    lw $s5, 0x30($sp)
    nop
    addu $t4, $s5, $zero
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
    addu $t4, $s2, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $t8, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s2, 0x2
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addiu $v0, $t8, 0x2
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s2, 0x4
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addiu $v0, $t8, 0x4
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $s5, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $v0, $s2, 0x14
    addu $t4, $v0, $zero
    lhu $t6, 0x4($t4)
    lhu $t5, 0x0($t4)
    sll $t6, $t6, 16
    or $t5, $t5, $t6
    mtc2 $t5, $0
    lwc2 $1, 0x8($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $t8, 0x14
    addu $t4, $v0, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    addu $t4, $t8, $zero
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
    addu $t4, $t8, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addu $t4, $a3, $zero
    addiu $v0, $a3, 0x8
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x10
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
    lh $v0, 0x2($t2)
    lh $v1, 0x6($t2)
    addu $t0, $t9, $v0
    lh $v0, 0x4($t2)
    addu $t3, $t9, $v1
    addu $t1, $t9, $v0
    addiu $v0, $sp, 0x10
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x10($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B2200
     addiu $s6, $s6, 0x1
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $s5, 0x700
    addiu $v0, $sp, 0x14
    sw $s5, 0x0($s0)
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lw $a0, 0x14($sp)
    lw $s5, 0x20($sp)
    lw $v1, 0x0($s0)
    srav $a0, $a0, $fp
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lui $s5, 0xFF00
    lw $v0, 0x0($a0)
    and $v1, $v1, $s5
    and $v0, $v0, $s1
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    lw $v0, 0x0($a0)
    and $v1, $s0, $s1
    and $v0, $v0, $s5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    addiu $v0, $s0, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s0, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $s0, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lhu $s5, 0x40($sp)
    nop
    sh $s5, -0x6($a1)
    lh $v0, -0x8($t2)
    nop
    sll $v1, $v0, 8
    or $v1, $v0, $v1
    sll $v0, $v0, 16
    or $v1, $v1, $v0
    sw $v1, 0x18($sp)
    addu $t4, $a2, $zero
    lwc2 $6, 0x0($t4)
    lhu $s5, 0x28($sp)
    nop
    addu $t4, $s5, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addu $t4, $a2, $zero
    swc2 $22, 0x0($t4)
    lw $v0, 0x18($sp)
    lui $s5, 0x2600
    or $v0, $v0, $s5
    sw $v0, -0x18($a1)
    lw $v0, -0x6($t2)
    nop
    sw $v0, -0x10($a1)
    lhu $v0, -0x2($t2)
    nop
    sh $v0, -0x8($a1)
    lhu $v0, 0x0($t2)
    addiu $s0, $s0, 0x20
    sh $v0, 0x0($a1)
    lw $s5, 0x58($sp)
    nop
    beq $s5, $zero, .L801B2200
     addiu $a1, $a1, 0x20
    lui $s5, 0x700
    lw $a0, 0x14($sp)
    and $v1, $s0, $s1
    sw $s5, 0x0($s0)
    lw $s5, 0x20($sp)
    srav $a0, $a0, $fp
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    lui $s5, 0x700
    and $v0, $v0, $s1
    or $v0, $v0, $s5
    sw $v0, 0x0($s0)
    lw $v0, 0x0($a0)
    lui $s5, 0xFF00
    and $v0, $v0, $s5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    addiu $v0, $s0, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s0, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $s0, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lui $v1, 0x80
    ori $v1, $v1, 0x8080
    ori $v0, $zero, 0x2C
    sh $v0, -0x6($a1)
    sw $v1, 0x18($sp)
    addu $t4, $a2, $zero
    lwc2 $6, 0x0($t4)
    lw $s5, 0x58($sp)
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $s5
    addu $t4, $v0, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addu $t4, $a2, $zero
    swc2 $22, 0x0($t4)
    lw $v0, 0x18($sp)
    lui $s5, 0x2600
    or $v0, $v0, $s5
    sw $v0, -0x18($a1)
    lhu $v0, 0x0($s3)
    lui $v1, 0x7808
    or $v0, $v0, $v1
    sw $v0, -0x10($a1)
    lhu $v0, 0x2($s3)
    nop
    sh $v0, -0x8($a1)
    lhu $v0, 0x4($s3)
    addiu $s0, $s0, 0x20
    sh $v0, 0x0($a1)
    addiu $a1, $a1, 0x20
.L801B2200:
    addiu $t2, $t2, 0x10
    lw $s5, 0x38($sp)
    nop
    slt $v0, $s6, $s5
    bne $v0, $zero, .L801B1C14
     addiu $s3, $s3, 0x6
.L801B2218:
    addu $v0, $s0, $zero
    lw $ra, 0x84($sp)
    lw $fp, 0x80($sp)
    lw $s7, 0x7C($sp)
    lw $s6, 0x78($sp)
    lw $s5, 0x74($sp)
    lw $s4, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_kujata 801B2250 DrawKjataBurstingShell
# WHAT IT DOES: Draws the shell while it bursts.
# HOW: Each triangle flies out along its own way and fades. While it does, a light that grows sits on every second one.
# Entry: the model, the order table, the shift taken from 14, the place for the packets, the ways out, how far out they
#        are, the fade, the matrix of the view and the shell's own. Exit: the place behind the last packet.
.section .text.DrawKjataBurstingShell, "ax", @progbits
.globl DrawKjataBurstingShell
DrawKjataBurstingShell:
    addiu $sp, $sp, -0x98
    sw $s6, 0x88($sp)
    lw $s6, 0xAC($sp)
    lw $t1, 0xB4($sp)
    sw $s1, 0x74($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x70($sp)
    addu $s0, $a3, $zero
    sw $s7, 0x8C($sp)
    lw $s7, 0xB8($sp)
    addu $a0, $zero, $zero
    sw $a1, 0x20($sp)
    addu $a1, $zero, $zero
    sw $a2, 0x28($sp)
    sw $t1, 0x38($sp)
    lhu $t1, 0xB0($sp)
    addu $a2, $zero, $zero
    sw $ra, 0x94($sp)
    sw $fp, 0x90($sp)
    sw $s5, 0x84($sp)
    sw $s4, 0x80($sp)
    sw $s3, 0x7C($sp)
    sw $s2, 0x78($sp)
    jal SetFarColor
     sh $t1, 0x30($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x300
    lui $s3, 0x1F80
    ori $s3, $s3, 0x328
    lw $v0, 0x0($s1)
    addu $t0, $zero, $zero
    lw $v1, 0x0($v0)
    addiu $fp, $v0, 0x4
    addu $a1, $fp, $v1
    lh $t1, 0x0($a1)
    addiu $a1, $a1, 0x2
    sw $t1, 0x40($sp)
    lhu $v0, 0x0($a1)
    addiu $a1, $a1, 0x2
    lhu $v1, 0xC($s1)
    lh $a0, 0x0($a1)
    andi $v0, $v0, 0x19F
    or $v1, $v1, $v0
    addu $s1, $fp, $a0
    sh $v1, 0x48($sp)
    lh $v0, 0x2($a1)
    lh $v1, 0x4($a1)
    addu $s4, $fp, $v0
    blez $t1, .L801B28F4
     addu $s5, $fp, $v1
    lui $t1, 0x5555
    ori $t1, $t1, 0x5556
    sll $v0, $s6, 16
    sra $v0, $v0, 16
    addiu $s6, $a1, 0xE
    sw $t1, 0x50($sp)
    sw $v0, 0x58($sp)
.L801B2334:
    lh $v1, 0x0($s1)
    lh $v0, 0x0($s4)
    lh $a0, 0x0($s5)
    lw $t1, 0x50($sp)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $t1
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x20($s2)
    lh $v1, 0x2($s1)
    lh $v0, 0x2($s4)
    lh $a0, 0x2($s5)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $t1
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x22($s2)
    lh $v1, 0x4($s1)
    lh $v0, 0x4($s4)
    lh $a0, 0x4($s5)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $t1
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x24($s2)
    lhu $v0, 0x0($s1)
    lhu $v1, 0x20($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s2)
    lhu $v0, 0x2($s1)
    lhu $v1, 0x22($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($s2)
    lhu $v0, 0x4($s1)
    lhu $v1, 0x24($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x0($s4)
    lhu $v1, 0x20($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x8($s2)
    lhu $v0, 0x2($s4)
    lhu $v1, 0x22($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xA($s2)
    lhu $v0, 0x4($s4)
    lhu $v1, 0x24($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xC($s2)
    lhu $v0, 0x0($s5)
    lhu $v1, 0x20($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($s2)
    lhu $v0, 0x2($s5)
    lhu $v1, 0x22($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x12($s2)
    lhu $v0, 0x4($s5)
    lhu $v1, 0x24($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x14($s2)
    lw $t1, 0xA8($sp)
    nop
    lh $v0, 0x0($t1)
    lw $t1, 0x58($sp)
    nop
    mult $v0, $t1
    lhu $v1, 0x20($s2)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sw $v1, 0x14($s7)
    lw $t1, 0xA8($sp)
    nop
    lh $v0, 0x2($t1)
    lw $t1, 0x58($sp)
    nop
    mult $v0, $t1
    lhu $v1, 0x22($s2)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sw $v1, 0x18($s7)
    lw $t1, 0xA8($sp)
    nop
    lh $v0, 0x4($t1)
    lw $t1, 0x58($sp)
    nop
    mult $v0, $t1
    lhu $v1, 0x24($s2)
    nop
    sll $v1, $v1, 16
    lw $t1, 0xA8($sp)
    sra $v1, $v1, 16
    addiu $t1, $t1, 0x8
    sw $t1, 0xA8($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sw $v1, 0x1C($s7)
    lw $t1, 0x38($sp)
    nop
    addu $t4, $t1, $zero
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
    addu $t4, $s7, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $s3, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s7, 0x2
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addiu $v0, $s3, 0x2
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s7, 0x4
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addiu $v0, $s3, 0x4
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $t1, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $v0, $s7, 0x14
    addu $t4, $v0, $zero
    lhu $t6, 0x4($t4)
    lhu $t5, 0x0($t4)
    sll $t6, $t6, 16
    or $t5, $t5, $t6
    mtc2 $t5, $0
    lwc2 $1, 0x8($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $s3, 0x14
    addu $t4, $v0, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    addu $t4, $s3, $zero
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
    addu $t4, $s3, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addu $t4, $s2, $zero
    addiu $v0, $s2, 0x8
    addu $t5, $v0, $zero
    addiu $v0, $s2, 0x10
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
    lh $v0, 0x2($s6)
    lh $v1, 0x6($s6)
    addu $s1, $fp, $v0
    lh $v0, 0x4($s6)
    addu $s5, $fp, $v1
    addu $s4, $fp, $v0
    addiu $v0, $sp, 0x10
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x10($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B28E0
     nop
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v0, 0x700
    sw $v0, 0x0($s0)
    addiu $v0, $sp, 0x14
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    ori $v0, $zero, 0xE
    lui $a2, 0xFF00
    lw $a0, 0x14($sp)
    lw $t1, 0x28($sp)
    lw $v1, 0x0($s0)
    subu $v0, $v0, $t1
    srav $a0, $a0, $v0
    lw $t1, 0x20($sp)
    sll $a0, $a0, 2
    addu $a0, $a0, $t1
    lw $v0, 0x0($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    lw $v0, 0x0($a0)
    and $a1, $s0, $a1
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0x0($a0)
    addiu $v0, $s0, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s0, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $s0, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lhu $t1, 0x48($sp)
    nop
    sh $t1, 0x16($s0)
    lh $v0, -0x8($s6)
    nop
    sll $v1, $v0, 8
    or $v1, $v0, $v1
    sll $v0, $v0, 16
    or $v1, $v1, $v0
    addiu $v0, $sp, 0x18
    sw $v1, 0x18($sp)
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    lhu $t1, 0x30($sp)
    nop
    addu $t4, $t1, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    lw $v0, 0x18($sp)
    lui $v1, 0x2600
    or $v0, $v0, $v1
    sw $v0, 0x4($s0)
    lw $v0, -0x6($s6)
    nop
    sw $v0, 0xC($s0)
    lhu $v0, -0x2($s6)
    nop
    sh $v0, 0x14($s0)
    lhu $v0, 0x0($s6)
    nop
    sh $v0, 0x1C($s0)
    sll $v0, $t1, 16
    sra $v1, $v0, 16
    beq $v1, $zero, .L801B28E0
     addiu $s0, $s0, 0x20
    andi $v0, $t0, 0x1
    bne $v0, $zero, .L801B28E0
     sll $v0, $v1, 1
    addu $a0, $s3, $zero
    sh $v0, 0x10($s3)
    sh $v0, 0x8($s3)
    sh $v0, 0x0($s3)
    sh $zero, 0xE($s3)
    sh $zero, 0xC($s3)
    sh $zero, 0xA($s3)
    sh $zero, 0x6($s3)
    sh $zero, 0x4($s3)
    sh $zero, 0x2($s3)
    jal SetRotMatrix
     sw $t0, 0x68($sp)
    lui $a0, %hi(shell_burst_light_sprite)
    addiu $a0, $a0, %lo(shell_burst_light_sprite)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $s0, $zero
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    addu $s0, $v0, $zero
    lw $t0, 0x68($sp)
.L801B28E0:
    lw $t1, 0x40($sp)
    addiu $t0, $t0, 0x1
    slt $v0, $t0, $t1
    bne $v0, $zero, .L801B2334
     addiu $s6, $s6, 0x10
.L801B28F4:
    addu $v0, $s0, $zero
    lw $ra, 0x94($sp)
    lw $fp, 0x90($sp)
    lw $s7, 0x8C($sp)
    lw $s6, 0x88($sp)
    lw $s5, 0x84($sp)
    lw $s4, 0x80($sp)
    lw $s3, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_kujata 801B292C DrawKjataGatheringLights
# WHAT IT DOES: Draws a light at every second triangle of the shell while the burst pieces are drawn back.
# HOW: The way out and the triangle's place shrink together, so all lights end in one point. The model itself is not
#      drawn.
# Entry: the model, the order table and the shift, both unused, the place for the packets, the ways out, how much of the
#        distance is left, the matrix of the view, the shell's own, the light. Exit: the place behind the last packet.
.section .text.DrawKjataGatheringLights, "ax", @progbits
.globl DrawKjataGatheringLights
DrawKjataGatheringLights:
    addiu $sp, $sp, -0x58
    addu $t0, $a3, $zero
    sw $s0, 0x30($sp)
    lui $s0, 0x1F80
    ori $s0, $s0, 0x300
    sw $s1, 0x34($sp)
    lui $s1, 0x1F80
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    lw $v0, 0x0($a0)
    lw $s4, 0x68($sp)
    lw $t1, 0x70($sp)
    lw $s3, 0x74($sp)
    addiu $s5, $v0, 0x4
    lw $v1, 0x0($v0)
    lw $v0, 0x6C($sp)
    addu $s2, $s5, $v1
    lh $t2, 0x0($s2)
    ori $s1, $s1, 0x328
    sw $t2, 0x18($sp)
    lw $t2, 0x78($sp)
    addu $s6, $zero, $zero
    sw $t2, 0x10($sp)
    lw $t2, 0x18($sp)
    nop
    blez $t2, .L801B2D80
     addiu $s2, $s2, 0x4
    lui $fp, 0x5555
    ori $fp, $fp, 0x5556
    sll $v0, $v0, 16
    sra $s7, $v0, 16
.L801B29C0:
    lh $a1, 0x0($s2)
    lh $a2, 0x2($s2)
    lh $a3, 0x4($s2)
    addu $a1, $s5, $a1
    addu $a2, $s5, $a2
    addu $a3, $s5, $a3
    lh $v1, 0x0($a1)
    lh $v0, 0x0($a2)
    lh $a0, 0x0($a3)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $fp
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x20($s0)
    lh $v1, 0x2($a1)
    lh $v0, 0x2($a2)
    lh $a0, 0x2($a3)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $fp
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x22($s0)
    lh $v1, 0x4($a1)
    lh $v0, 0x4($a2)
    lh $a0, 0x4($a3)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $fp
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x24($s0)
    lhu $v0, 0x0($a1)
    lhu $v1, 0x20($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lhu $v0, 0x2($a1)
    lhu $v1, 0x22($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($s0)
    lhu $v0, 0x4($a1)
    lhu $v1, 0x24($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x0($a2)
    lhu $v1, 0x20($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lhu $v0, 0x2($a2)
    lhu $v1, 0x22($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xA($s0)
    lhu $v0, 0x4($a2)
    lhu $v1, 0x24($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lhu $v0, 0x0($a3)
    lhu $v1, 0x20($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
    lhu $v0, 0x2($a3)
    lhu $v1, 0x22($s0)
    lhu $a0, 0x24($s0)
    subu $v0, $v0, $v1
    sh $v0, 0x12($s0)
    lhu $v1, 0x4($a3)
    lhu $v0, 0x20($s0)
    subu $v1, $v1, $a0
    sll $v0, $v0, 16
    sh $v1, 0x14($s0)
    lh $v1, 0x0($s4)
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    mult $v0, $s7
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x14($s3)
    lhu $v0, 0x22($s0)
    lh $v1, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    mult $v0, $s7
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x18($s3)
    lhu $v0, 0x24($s0)
    lh $v1, 0x4($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    mult $v0, $s7
    addiu $s4, $s4, 0x10
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x1C($s3)
    addu $t4, $t1, $zero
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
    addu $t4, $s3, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $s1, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s3, 0x2
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addiu $v0, $s1, 0x2
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s3, 0x4
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addiu $v0, $s1, 0x4
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $t1, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $v0, $s3, 0x14
    addu $t4, $v0, $zero
    lhu $t6, 0x4($t4)
    lhu $t5, 0x0($t4)
    sll $t6, $t6, 16
    or $t5, $t5, $t6
    mtc2 $t5, $0
    lwc2 $1, 0x8($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $s1, 0x14
    addu $t4, $v0, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    ori $v0, $zero, 0x2000
    sh $v0, 0x10($s1)
    sh $v0, 0x8($s1)
    sh $v0, 0x0($s1)
    sh $zero, 0xE($s1)
    sh $zero, 0xC($s1)
    sh $zero, 0xA($s1)
    sh $zero, 0x6($s1)
    sh $zero, 0x4($s1)
    sh $zero, 0x2($s1)
    addu $t4, $s1, $zero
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
    addu $t4, $s1, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $s2, $s2, 0x20
    addiu $s6, $s6, 0x2
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $a0, 0x10($sp)
    addu $a3, $t0, $zero
    sw $t1, 0x28($sp)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    addu $t0, $v0, $zero
    lw $t2, 0x18($sp)
    lw $t1, 0x28($sp)
    slt $v0, $s6, $t2
    bne $v0, $zero, .L801B29C0
     nop
.L801B2D80:
    addu $v0, $t0, $zero
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
