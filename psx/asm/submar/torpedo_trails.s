# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800AA714 DrawTorpedoes
# WHAT IT DOES: Draws the torpedoes with their trails.
# HOW: Two corners lie to either side of the torpedo and of each of the five points of its trail, a 1024th of its
#      axis to the right away. The twelve corners are turned three at a time, and five shaded pieces join them. The
#      state of the torpedo gives the colour of the first two ends; from there the trail fades. A piece is left out
#      when one of its corners is out of range. Both tables are copied with one entry more than they have.
# Entry: the torpedoes. Exit: the packets in the order table.
.section .text.DrawTorpedoes, "ax", @progbits
.globl DrawTorpedoes
DrawTorpedoes:
    lui $t0, %hi(D_1F800094)
    lui $a3, %hi(torpedo_trail_colours)
    addiu $a3, $a3, %lo(torpedo_trail_colours)
    lui $a2, 0x1F80
    ori $a2, $a2, 0x9C
    addu $t4, $zero, $zero
    lui $v0, 0x3A00
    lui $at, %hi(D_1F80008C)
    sw $v0, %lo(D_1F80008C)($at)
    lui $v0, %hi(sub_draw_buffer)
    lh $v0, %lo(sub_draw_buffer)($v0)
    lui $a1, %hi(torpedo_trail_packets)
    addiu $a1, $a1, %lo(torpedo_trail_packets)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $a0, $v0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lui $at, %hi(D_1F800094)
    sw $v0, %lo(D_1F800094)($at)
    lui $v0, %hi(sub_order_tables)
    addiu $v0, $v0, %lo(sub_order_tables)
    sll $v1, $v1, 11
    addu $v1, $v1, $v0
    lui $at, %hi(D_1F800078)
    sw $v1, %lo(D_1F800078)($at)
.L800AA788:
    lw $v1, 0x0($a3)
    addiu $a3, $a3, 0x4
    addu $v0, $t4, $zero
    addiu $t4, $t4, 0x1
    sltiu $v0, $v0, 0x14
    sw $v1, 0x0($a2)
    bne $v0, $zero, .L800AA788
     addiu $a2, $a2, 0x4
    lui $a1, %hi(torpedo_trail_shades)
    addiu $a1, $a1, %lo(torpedo_trail_shades)
    addiu $a0, $t0, %lo(D_1F8000EC)
    addu $t4, $zero, $zero
.L800AA7B8:
    lw $v1, 0x0($a1)
    addiu $a1, $a1, 0x4
    addu $v0, $t4, $zero
    addiu $t4, $t4, 0x1
    sltiu $v0, $v0, 0x6
    sw $v1, 0x0($a0)
    bne $v0, $zero, .L800AA7B8
     addiu $a0, $a0, 0x4
    addiu $v0, $t0, %lo(D_1F8000EC)
    sw $v0, %lo(D_1F800098)($t0)
    lui $v0, %hi(sub_camera_matrix)
    addiu $v0, $v0, %lo(sub_camera_matrix)
    lw $t4, 0x0($v0)
    lw $t5, 0x4($v0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($v0)
    lw $t5, 0xC($v0)
    lw $t6, 0x10($v0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($v0)
    lw $t5, 0x18($v0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($v0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addu $t4, $zero, $zero
    addiu $t7, $t0, %lo(D_1F800018)
    addiu $t8, $t0, %lo(D_1F800030)
    lui $t6, 0x800
    addu $t5, $zero, $zero
.L800AA83C:
    lui $at, %hi(D_800F5FE8)
    addiu $at, $at, %lo(D_800F5FE8)
    addu $at, $at, $t5
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800AAFD8
     ori $v0, $zero, 0x2
    bne $v1, $v0, .L800AA870
     ori $v0, $zero, 0x4
    lw $v1, %lo(D_1F800098)($t0)
    lw $v0, %lo(D_1F80009C)($t0)
    j .L800AA8C8
     sw $v0, 0x0($v1)
.L800AA870:
    bne $v1, $v0, .L800AA888
     ori $v0, $zero, 0x20
    lw $v1, %lo(D_1F800098)($t0)
    lw $v0, %lo(D_1F8000AC)($t0)
    j .L800AA8C8
     sw $v0, 0x0($v1)
.L800AA888:
    bne $v1, $v0, .L800AA8A0
     ori $v0, $zero, 0x8
    lw $v1, %lo(D_1F800098)($t0)
    lw $v0, %lo(D_1F8000CC)($t0)
    j .L800AA8C8
     sw $v0, 0x0($v1)
.L800AA8A0:
    bne $v1, $v0, .L800AA8B8
     nop
    lw $v1, %lo(D_1F800098)($t0)
    lw $v0, %lo(D_1F8000DC)($t0)
    j .L800AA8C8
     sw $v0, 0x0($v1)
.L800AA8B8:
    lw $v1, %lo(D_1F800098)($t0)
    lw $v0, %lo(D_1F8000BC)($t0)
    nop
    sw $v0, 0x0($v1)
.L800AA8C8:
    sw $v0, 0x4($v1)
    lui $v0, %hi(torpedoes)
    addiu $v0, $v0, %lo(torpedoes)
    addu $t3, $t5, $v0
    lhu $v1, 0x28($t3)
    lhu $a0, 0x2A($t3)
    lhu $a1, 0x2C($t3)
    sll $v1, $v1, 16
    sra $v1, $v1, 26
    sll $a0, $a0, 16
    sra $a0, $a0, 26
    sll $a1, $a1, 16
    sra $a1, $a1, 26
    sh $v1, %lo(D_1F800104)($t0)
    sh $a0, %lo(D_1F800106)($t0)
    sh $a1, %lo(D_1F800108)($t0)
    lw $t2, 0x8C($t3)
    lw $a3, 0x0($t3)
    lw $a2, 0x4($t3)
    lw $t1, 0x8($t3)
    sra $a3, $a3, 12
    sra $a2, $a2, 12
    sra $t1, $t1, 12
    addu $v0, $a3, $v1
    sh $v0, %lo(D_1F800000)($t0)
    addu $v0, $a2, $a0
    sh $v0, %lo(D_1F800002)($t0)
    addu $v0, $t1, $a1
    sh $v0, %lo(D_1F800004)($t0)
    subu $v0, $a3, $v1
    sh $v0, %lo(D_1F800008)($t0)
    subu $v0, $a2, $a0
    sh $v0, %lo(D_1F80000A)($t0)
    subu $v0, $t1, $a1
    sh $v0, %lo(D_1F80000C)($t0)
    lh $a3, 0x0($t2)
    lh $a2, 0x2($t2)
    lh $t1, 0x4($t2)
    addu $v0, $a3, $v1
    sh $v0, %lo(D_1F800010)($t0)
    addu $v0, $a2, $a0
    sh $v0, %lo(D_1F800012)($t0)
    addu $v0, $t1, $a1
    sh $v0, %lo(D_1F800014)($t0)
    subu $v0, $a3, $v1
    sh $v0, %lo(D_1F800018)($t0)
    subu $v0, $a2, $a0
    sh $v0, %lo(D_1F80001A)($t0)
    subu $v0, $t1, $a1
    sh $v0, %lo(D_1F80001C)($t0)
    lwc2 $0, %lo(D_1F800000)($t0)
    lwc2 $1, %lo(D_1F800004)($t0)
    lwc2 $2, %lo(D_1F800008)($t0)
    lwc2 $3, %lo(D_1F80000C)($t0)
    lwc2 $4, %lo(D_1F800010)($t0)
    lwc2 $5, %lo(D_1F800014)($t0)
    lw $t2, 0x90($t3)
    .word 0x4A280030         # cop2 0x0280030
    lh $a2, 0x2($t2)
    lh $t1, 0x4($t2)
    lh $a3, 0x0($t2)
    lw $t2, 0x94($t3)
    addu $v0, $a2, $a0
    sh $v0, %lo(D_1F800022)($t0)
    addu $v0, $t1, $a1
    sh $v0, %lo(D_1F800024)($t0)
    subu $v0, $a2, $a0
    sh $v0, %lo(D_1F80002A)($t0)
    subu $v0, $t1, $a1
    sh $v0, %lo(D_1F80002C)($t0)
    addu $v0, $a3, $v1
    sh $v0, %lo(D_1F800020)($t0)
    subu $v0, $a3, $v1
    sh $v0, %lo(D_1F800028)($t0)
    lh $a3, 0x0($t2)
    lh $a2, 0x2($t2)
    lh $t1, 0x4($t2)
    addu $v0, $a3, $v1
    sh $v0, %lo(D_1F800030)($t0)
    addu $v0, $a2, $a0
    sh $v0, %lo(D_1F800032)($t0)
    addu $v0, $t1, $a1
    subu $v1, $a3, $v1
    subu $a0, $a2, $a0
    subu $a1, $t1, $a1
    sh $v0, %lo(D_1F800034)($t0)
    sh $v1, %lo(D_1F800038)($t0)
    sh $a0, %lo(D_1F80003A)($t0)
    sh $a1, %lo(D_1F80003C)($t0)
    .word 0x4842F800         # cfc2 $v0, $31
    swc2 $12, %lo(D_1F800060)($t0)
    swc2 $13, %lo(D_1F800064)($t0)
    swc2 $14, %lo(D_1F800068)($t0)
    sw $v0, %lo(D_1F800084)($t0)
    mfc2 $v1, $17
    mfc2 $a0, $18
    mfc2 $a1, $19
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800AAA60
     slt $v0, $v1, $a1
    addu $v1, $a0, $zero
    slt $v0, $v1, $a1
.L800AAA60:
    beq $v0, $zero, .L800AAA6C
     nop
    addu $v1, $a1, $zero
.L800AAA6C:
    bgez $v1, .L800AAA78
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L800AAA78:
    sra $v1, $v0, 2
    sw $v1, %lo(D_1F80007C)($t0)
    lwc2 $0, 0x0($t7)
    lwc2 $1, 0x4($t7)
    lwc2 $2, 0x8($t7)
    lwc2 $3, 0xC($t7)
    lwc2 $4, 0x10($t7)
    lwc2 $5, 0x14($t7)
    lw $a2, 0x98($t3)
    .word 0x4A280030         # cop2 0x0280030
    lh $a3, 0x2($a2)
    lh $t1, 0x4($a2)
    lhu $a1, %lo(D_1F800106)($t0)
    lhu $a0, %lo(D_1F800108)($t0)
    lhu $v1, %lo(D_1F800104)($t0)
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    addu $v0, $a3, $a1
    sll $a0, $a0, 16
    lh $t2, 0x0($a2)
    lw $a2, 0x9C($t3)
    sra $a0, $a0, 16
    sh $v0, %lo(D_1F800042)($t0)
    addu $v0, $t1, $a0
    sh $v0, %lo(D_1F800044)($t0)
    subu $v0, $a3, $a1
    sh $v0, %lo(D_1F80004A)($t0)
    subu $v0, $t1, $a0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $v0, %lo(D_1F80004C)($t0)
    addu $v0, $t2, $v1
    sh $v0, %lo(D_1F800040)($t0)
    subu $v0, $t2, $v1
    sh $v0, %lo(D_1F800048)($t0)
    lh $t2, 0x0($a2)
    lh $a3, 0x2($a2)
    lh $t1, 0x4($a2)
    addu $v0, $t2, $v1
    sh $v0, %lo(D_1F800050)($t0)
    addu $v0, $a3, $a1
    sh $v0, %lo(D_1F800052)($t0)
    addu $v0, $t1, $a0
    subu $v1, $t2, $v1
    subu $a1, $a3, $a1
    subu $a0, $t1, $a0
    sh $v0, %lo(D_1F800054)($t0)
    sh $v1, %lo(D_1F800058)($t0)
    sh $a1, %lo(D_1F80005A)($t0)
    sh $a0, %lo(D_1F80005C)($t0)
    .word 0x4842F800         # cfc2 $v0, $31
    swc2 $12, %lo(D_1F80006C)($t0)
    swc2 $13, %lo(D_1F800070)($t0)
    swc2 $14, %lo(D_1F800074)($t0)
    sw $v0, %lo(D_1F800088)($t0)
    mfc2 $v1, $17
    mfc2 $a0, $18
    mfc2 $a1, $19
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800AAB74
     slt $v0, $v1, $a1
    addu $v1, $a0, $zero
    slt $v0, $v1, $a1
.L800AAB74:
    beq $v0, $zero, .L800AAB80
     nop
    addu $v1, $a1, $zero
.L800AAB80:
    bgez $v1, .L800AAB8C
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L800AAB8C:
    sra $v1, $v0, 2
    sw $v1, %lo(D_1F800080)($t0)
    lwc2 $0, 0x0($t8)
    lwc2 $1, 0x4($t8)
    lwc2 $2, 0x8($t8)
    lwc2 $3, 0xC($t8)
    lwc2 $4, 0x10($t8)
    lwc2 $5, 0x14($t8)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lw $v0, %lo(D_1F800084)($t0)
    nop
    bltz $v0, .L800AAC60
     nop
    lw $v0, %lo(D_1F80007C)($t0)
    nop
    slti $v0, $v0, 0x600
    beq $v0, $zero, .L800AAC60
     nop
    lw $v1, %lo(D_1F800094)($t0)
    lw $a2, %lo(D_1F800060)($t0)
    lw $a1, %lo(D_1F800098)($t0)
    lw $a3, %lo(D_1F800064)($t0)
    lw $v0, %lo(D_1F80008C)($t0)
    lw $a0, 0x0($a1)
    sw $a2, 0x8($v1)
    sw $a3, 0x10($v1)
    or $a0, $a0, $v0
    sw $a0, 0x4($v1)
    sw $a0, 0xC($v1)
    lw $a0, 0x4($a1)
    lw $a2, %lo(D_1F800068)($t0)
    lw $a3, %lo(D_1F80006C)($t0)
    sw $a0, 0x14($v1)
    sw $a2, 0x18($v1)
    sw $a0, 0x1C($v1)
    sw $a3, 0x20($v1)
    lw $v0, %lo(D_1F80007C)($t0)
    lw $a0, %lo(D_1F800078)($t0)
    sll $v0, $v0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    nop
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $t6
    sw $v0, 0x0($v1)
    sll $v0, $v1, 8
    addiu $v1, $v1, 0x24
    srl $v0, $v0, 8
    sw $v0, 0x0($a0)
    sw $v1, %lo(D_1F800094)($t0)
.L800AAC60:
    lw $v0, %lo(D_1F800088)($t0)
    nop
    bltz $v0, .L800AAD08
     nop
    lw $v0, %lo(D_1F80007C)($t0)
    nop
    slti $v0, $v0, 0x600
    beq $v0, $zero, .L800AAD08
     nop
    lw $v1, %lo(D_1F800094)($t0)
    lw $a2, %lo(D_1F800068)($t0)
    lw $a1, %lo(D_1F800098)($t0)
    lw $a3, %lo(D_1F80006C)($t0)
    lw $v0, %lo(D_1F80008C)($t0)
    lw $a0, 0x4($a1)
    sw $a2, 0x8($v1)
    sw $a3, 0x10($v1)
    or $a0, $a0, $v0
    sw $a0, 0x4($v1)
    sw $a0, 0xC($v1)
    lw $a0, 0x8($a1)
    lw $a2, %lo(D_1F800070)($t0)
    lw $a3, %lo(D_1F800074)($t0)
    sw $a0, 0x14($v1)
    sw $a2, 0x18($v1)
    sw $a0, 0x1C($v1)
    sw $a3, 0x20($v1)
    lw $v0, %lo(D_1F80007C)($t0)
    lw $a0, %lo(D_1F800078)($t0)
    sll $v0, $v0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    nop
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $t6
    sw $v0, 0x0($v1)
    sll $v0, $v1, 8
    addiu $v1, $v1, 0x24
    srl $v0, $v0, 8
    sw $v0, 0x0($a0)
    sw $v1, %lo(D_1F800094)($t0)
.L800AAD08:
    .word 0x4842F800         # cfc2 $v0, $31
    swc2 $12, %lo(D_1F800060)($t0)
    swc2 $13, %lo(D_1F800064)($t0)
    swc2 $14, %lo(D_1F800068)($t0)
    sw $v0, %lo(D_1F800084)($t0)
    mfc2 $v1, $17
    mfc2 $a0, $18
    mfc2 $a1, $19
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800AAD3C
     slt $v0, $v1, $a1
    addu $v1, $a0, $zero
    slt $v0, $v1, $a1
.L800AAD3C:
    beq $v0, $zero, .L800AAD48
     nop
    addu $v1, $a1, $zero
.L800AAD48:
    bgez $v1, .L800AAD54
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L800AAD54:
    sra $v1, $v0, 2
    addiu $v0, $t0, %lo(D_1F800048)
    sw $v1, %lo(D_1F80007C)($t0)
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    lwc2 $2, 0x8($v0)
    lwc2 $3, 0xC($v0)
    lwc2 $4, 0x10($v0)
    lwc2 $5, 0x14($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lw $v0, %lo(D_1F800088)($t0)
    nop
    bltz $v0, .L800AAE3C
     nop
    lw $v0, %lo(D_1F800084)($t0)
    nop
    bltz $v0, .L800AAE3C
     nop
    lw $v0, %lo(D_1F800080)($t0)
    nop
    slti $v0, $v0, 0x600
    beq $v0, $zero, .L800AAE3C
     nop
    lw $v1, %lo(D_1F800094)($t0)
    lw $a2, %lo(D_1F800070)($t0)
    lw $a1, %lo(D_1F800098)($t0)
    lw $a3, %lo(D_1F800074)($t0)
    lw $v0, %lo(D_1F80008C)($t0)
    lw $a0, 0x8($a1)
    sw $a2, 0x8($v1)
    sw $a3, 0x10($v1)
    or $a0, $a0, $v0
    sw $a0, 0x4($v1)
    sw $a0, 0xC($v1)
    lw $a0, 0xC($a1)
    lw $a2, %lo(D_1F800060)($t0)
    lw $a3, %lo(D_1F800064)($t0)
    sw $a0, 0x14($v1)
    sw $a2, 0x18($v1)
    sw $a0, 0x1C($v1)
    sw $a3, 0x20($v1)
    lw $v0, %lo(D_1F800080)($t0)
    lw $a0, %lo(D_1F800078)($t0)
    sll $v0, $v0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    nop
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $t6
    sw $v0, 0x0($v1)
    sll $v0, $v1, 8
    addiu $v1, $v1, 0x24
    srl $v0, $v0, 8
    sw $v0, 0x0($a0)
    sw $v1, %lo(D_1F800094)($t0)
.L800AAE3C:
    .word 0x4842F800         # cfc2 $v0, $31
    swc2 $12, %lo(D_1F80006C)($t0)
    swc2 $13, %lo(D_1F800070)($t0)
    swc2 $14, %lo(D_1F800074)($t0)
    sw $v0, %lo(D_1F800088)($t0)
    mfc2 $v1, $17
    mfc2 $a0, $18
    mfc2 $a1, $19
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800AAE70
     slt $v0, $v1, $a1
    addu $v1, $a0, $zero
    slt $v0, $v1, $a1
.L800AAE70:
    beq $v0, $zero, .L800AAE7C
     nop
    addu $v1, $a1, $zero
.L800AAE7C:
    bgez $v1, .L800AAE88
     addu $a0, $v1, $zero
    addiu $a0, $v1, 0x3
.L800AAE88:
    lw $v0, %lo(D_1F800084)($t0)
    sra $v1, $a0, 2
    bltz $v0, .L800AAF30
     sw $v1, %lo(D_1F800080)($t0)
    lw $v0, %lo(D_1F80007C)($t0)
    nop
    slti $v0, $v0, 0x600
    beq $v0, $zero, .L800AAF30
     nop
    lw $v1, %lo(D_1F800094)($t0)
    lw $a2, %lo(D_1F800060)($t0)
    lw $a1, %lo(D_1F800098)($t0)
    lw $a3, %lo(D_1F800064)($t0)
    lw $v0, %lo(D_1F80008C)($t0)
    lw $a0, 0xC($a1)
    sw $a2, 0x8($v1)
    sw $a3, 0x10($v1)
    or $a0, $a0, $v0
    sw $a0, 0x4($v1)
    sw $a0, 0xC($v1)
    lw $a0, 0x10($a1)
    lw $a2, %lo(D_1F800068)($t0)
    lw $a3, %lo(D_1F80006C)($t0)
    sw $a0, 0x14($v1)
    sw $a2, 0x18($v1)
    sw $a0, 0x1C($v1)
    sw $a3, 0x20($v1)
    lw $v0, %lo(D_1F80007C)($t0)
    lw $a0, %lo(D_1F800078)($t0)
    sll $v0, $v0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    nop
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $t6
    sw $v0, 0x0($v1)
    sll $v0, $v1, 8
    addiu $v1, $v1, 0x24
    srl $v0, $v0, 8
    sw $v0, 0x0($a0)
    sw $v1, %lo(D_1F800094)($t0)
.L800AAF30:
    lw $v0, %lo(D_1F800088)($t0)
    nop
    bltz $v0, .L800AAFD8
     nop
    lw $v0, %lo(D_1F800080)($t0)
    nop
    slti $v0, $v0, 0x600
    beq $v0, $zero, .L800AAFD8
     nop
    lw $v1, %lo(D_1F800094)($t0)
    lw $a2, %lo(D_1F800068)($t0)
    lw $a1, %lo(D_1F800098)($t0)
    lw $a3, %lo(D_1F80006C)($t0)
    lw $v0, %lo(D_1F80008C)($t0)
    lw $a0, 0x10($a1)
    sw $a2, 0x8($v1)
    sw $a3, 0x10($v1)
    or $a0, $a0, $v0
    sw $a0, 0x4($v1)
    sw $a0, 0xC($v1)
    lw $a0, 0x14($a1)
    lw $a2, %lo(D_1F800070)($t0)
    lw $a3, %lo(D_1F800074)($t0)
    sw $a0, 0x14($v1)
    sw $a2, 0x18($v1)
    sw $a0, 0x1C($v1)
    sw $a3, 0x20($v1)
    lw $v0, %lo(D_1F800080)($t0)
    lw $a0, %lo(D_1F800078)($t0)
    sll $v0, $v0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    nop
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $t6
    sw $v0, 0x0($v1)
    sll $v0, $v1, 8
    addiu $v1, $v1, 0x24
    srl $v0, $v0, 8
    sw $v0, 0x0($a0)
    sw $v1, %lo(D_1F800094)($t0)
.L800AAFD8:
    addiu $t4, $t4, 0x1
    sltiu $v0, $t4, 0x20
    bne $v0, $zero, .L800AA83C
     addiu $t5, $t5, 0xC8
    jr $ra
     nop
