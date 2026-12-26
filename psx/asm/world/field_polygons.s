# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800C08A8 ModelDraw
# WHAT IT DOES: Draws every part of a model.
# HOW: Sets each part's bone matrix in the geometry processor. While a drawing effect runs, the bones are without
#      the view, and the first matrix, which holds it, is multiplied in first. The original is assembly: its frame
#      of 0x3C bytes is not one the compiler makes.
# Entry: the model. Exit: nothing.
.section .text.ModelDraw, "ax", @progbits
.globl ModelDraw
ModelDraw:
    addiu $sp, $sp, -0x3C
    sw $s2, 0x20($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lw $s5, 0x0($s2)
    nop
    andi $v0, $s5, 0xFF
    beq $v0, $zero, .L800C0B18
     nop
    lhu $v0, 0x18($s2)
    lw $v1, 0x1C($s2)
    nop
    addu $a0, $v0, $v1
    srl $v0, $s5, 24
    lw $s1, 0x20($s2)
    beq $v0, $zero, .L800C0B18
     addu $s3, $zero, $zero
    lui $s4, %hi(D_1F80001C)
    addu $s0, $a0, $zero
.L800C0910:
    lw $s6, 0x0($s0)
    nop
    andi $v0, $s6, 0xFF
    beq $v0, $zero, .L800C0B04
     addiu $v0, $zero, -0x1
    sll $v1, $s5, 16
    sra $v1, $v1, 24
    beq $v1, $v0, .L800C0AAC
     nop
    lw $t5, 0x0($s1)
    lw $t6, 0x4($s1)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($s1)
    lw $t6, 0xC($s1)
    lw $t7, 0x10($s1)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    lw $t5, 0x14($s1)
    lw $t6, 0x18($s1)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($s1)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    sll $v0, $s6, 16
    srl $v0, $v0, 19
    addu $t4, $s1, $v0
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $v0, $9
    mfc2 $a1, $10
    mfc2 $s7, $11
    lhu $t5, 0x2($t4)
    lhu $t6, 0x8($t4)
    lhu $t7, 0xE($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    sh $v0, %lo(D_1F800000)($s4)
    sh $a1, %lo(D_1F800006)($s4)
    sh $s7, %lo(D_1F80000C)($s4)
    mfc2 $v0, $9
    mfc2 $a1, $10
    mfc2 $s7, $11
    lhu $t5, 0x4($t4)
    lhu $t6, 0xA($t4)
    lhu $t7, 0x10($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    sh $v0, %lo(D_1F800002)($s4)
    sh $a1, %lo(D_1F800008)($s4)
    sh $s7, %lo(D_1F80000E)($s4)
    mfc2 $v0, $9
    mfc2 $a1, $10
    mfc2 $s7, $11
    lhu $t6, 0x18($t4)
    lhu $t5, 0x14($t4)
    sll $t6, $t6, 16
    or $t5, $t5, $t6
    mtc2 $t5, $0
    lwc2 $1, 0x1C($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    sh $v0, %lo(D_1F800004)($s4)
    sh $a1, %lo(D_1F80000A)($s4)
    sh $s7, %lo(D_1F800010)($s4)
    swc2 $9, %lo(D_1F800014)($s4)
    swc2 $10, %lo(D_1F800018)($s4)
    swc2 $11, %lo(D_1F80001C)($s4)
    lw $t5, %lo(D_1F800000)($s4)
    lw $t6, %lo(D_1F800004)($s4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, %lo(D_1F800008)($s4)
    lw $t6, %lo(D_1F80000C)($s4)
    lw $t7, %lo(D_1F800010)($s4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    lw $t5, %lo(D_1F800014)($s4)
    lw $t6, %lo(D_1F800018)($s4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, %lo(D_1F80001C)($s4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    j .L800C0AFC
     nop
.L800C0AAC:
    andi $v0, $s6, 0xFF00
    sll $v0, $v0, 16
    srl $v0, $v0, 19
    addu $v0, $s1, $v0
    lw $t5, 0x0($v0)
    lw $t6, 0x4($v0)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($v0)
    lw $t6, 0xC($v0)
    lw $t7, 0x10($v0)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    lw $t5, 0x14($v0)
    lw $t6, 0x18($v0)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($v0)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
.L800C0AFC:
    jal ModelPartDraw
     addu $a0, $s0, $zero
.L800C0B04:
    srl $v0, $s5, 24
    addiu $s3, $s3, 0x1
    sltu $v0, $s3, $v0
    bne $v0, $zero, .L800C0910
     addiu $s0, $s0, 0x20
.L800C0B18:
    lw $ra, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x3C
    jr $ra
     nop

# @routine world 800C0B48 ModelPartDraw
# WHAT IT DOES: Draws one part of a model.
# HOW: Projects all its points to fast RAM, then fills in the corners of the packets, kind by kind. A polygon that
#      shows its back is left out of the ordering table; the others go in at their mean depth. The original is
#      assembly: what the compiler makes of plain loops, reworked by hand. The step of the pointer to the last corner
#      was moved up into the geometry processor's delay, with 0x34 taken off the offset behind it, the next polygon's
#      word is loaded ahead, and one shift is left whose result nothing reads.
# Entry: the part; the matrix is in the geometry processor, the buffer in world_model_ordering, the ordering table in
#        model_ot. Exit: nothing.
.section .text.ModelPartDraw, "ax", @progbits
.globl ModelPartDraw
ModelPartDraw:
    addiu $sp, $sp, -0x70
    sw $s7, 0x64($sp)
    addu $s7, $a0, $zero
    lui $v1, 0xAAAA
    sw $fp, 0x68($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    lbu $a2, 0x2($s7)
    ori $v1, $v1, 0xAAAB
    multu $a2, $v1
    lui $s0, 0x1F80
    ori $s0, $s0, 0x8
    addu $a3, $zero, $zero
    lw $v0, 0x18($s7)
    lui $s2, %hi(model_ot)
    lw $s2, %lo(model_ot)($s2)
    addiu $t0, $v0, 0x4
    mfhi $v0
    lui $a1, 0x1F80
    ori $a1, $a1, 0x8
    srl $v0, $v0, 1
    andi $s1, $v0, 0xFF
    beq $s1, $zero, .L800C0C0C
     nop
.L800C0BBC:
    lwc2 $0, 0x0($t0)
    lwc2 $1, 0x4($t0)
    lwc2 $2, 0x8($t0)
    lwc2 $3, 0xC($t0)
    lwc2 $4, 0x10($t0)
    lwc2 $5, 0x14($t0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $t0, $t0, 0x18
    addiu $a3, $a3, 0x1
    swc2 $12, 0x0($a1)
    swc2 $13, 0x8($a1)
    swc2 $14, 0x10($a1)
    swc2 $17, 0x4($a1)
    swc2 $18, 0xC($a1)
    swc2 $19, 0x14($a1)
    sltu $v0, $a3, $s1
    bne $v0, $zero, .L800C0BBC
     addiu $a1, $a1, 0x18
.L800C0C0C:
    sll $v1, $s1, 1
    addu $a3, $v1, $s1
    sltu $v0, $a3, $a2
    beq $v0, $zero, .L800C0C50
     sll $v0, $a3, 3
.L800C0C20:
    lwc2 $0, 0x0($t0)
    lwc2 $1, 0x4($t0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $t0, $t0, 0x8
    addiu $a3, $a3, 0x1
    swc2 $14, 0x0($a1)
    swc2 $19, 0x4($a1)
    sltu $v0, $a3, $a2
    bne $v0, $zero, .L800C0C20
     addiu $a1, $a1, 0x8
.L800C0C50:
    lui $v0, %hi(world_model_ordering)
    lbu $v0, %lo(world_model_ordering)($v0)
    lw $a2, 0x1C($s7)
    beq $v0, $zero, .L800C0C70
     addu $a3, $zero, $zero
    lhu $v0, 0x16($s7)
    nop
    addu $a2, $a2, $v0
.L800C0C70:
    lw $fp, 0x4($s7)
    lui $s6, 0xFF00
    lui $s3, 0xFF
    ori $s3, $s3, 0xFFFF
    andi $s1, $fp, 0xFF
    beq $s1, $zero, .L800C0D88
     andi $v0, $fp, 0xFF00
    addiu $t8, $a2, 0x2C
.L800C0C90:
    lw $v1, 0x0($t0)
    nop
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 3
    addu $t9, $s0, $v0
    andi $v0, $v1, 0xFF00
    srl $v0, $v0, 5
    addu $t3, $s0, $v0
    srl $v0, $v1, 13
    andi $v0, $v0, 0x7F8
    addu $t2, $s0, $v0
    srl $v1, $v1, 24
    sll $v1, $v1, 3
    addu $t1, $s0, $v1
    lw $v0, 0x0($t9)
    lw $v1, 0x0($t3)
    lw $a0, 0x0($t2)
    mtc2 $v0, $12
    mtc2 $a0, $14
    mtc2 $v1, $13
    addiu $a3, $a3, 0x1
    addiu $t0, $t0, 0x18
    .word 0x4B400006         # cop2 0x1400006
    lw $s4, 0x0($a2)
    sw $v0, -0x24($t8)
    sw $v1, -0x18($t8)
    sw $a0, -0xC($t8)
    and $t6, $s4, $s6
    addiu $t8, $t8, 0x34
    mfc2 $v0, $24
    nop
    bgtz $v0, .L800C0D1C
     lw $a1, 0x0($t1)
    j .L800C0D78
     sw $t6, 0x0($a2)
.L800C0D1C:
    lw $v1, 0x4($t9)
    sw $a1, -0x34($t8)
    lw $s5, 0x4($t3)
    lw $v0, 0x4($t2)
    lw $a0, 0x4($t1)
    addu $v1, $v1, $s5
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L800C0D48
     nop
    addiu $v0, $v0, 0xF
.L800C0D48:
    sra $v0, $v0, 4
    sll $v0, $v0, 2
    addu $t4, $v0, $s2
    lw $t5, 0x0($t4)
    nop
    and $v0, $t5, $s3
    or $v1, $t6, $v0
    sw $v1, 0x0($a2)
    and $a0, $a2, $s3
    and $v1, $t5, $s6
    or $v1, $v1, $a0
    sw $v1, 0x0($t4)
.L800C0D78:
    sltu $v0, $a3, $s1
    bne $v0, $zero, .L800C0C90
     addiu $a2, $a2, 0x34
    andi $v0, $fp, 0xFF00
.L800C0D88:
    srl $s1, $v0, 8
    beq $s1, $zero, .L800C0E7C
     addu $a3, $zero, $zero
    addiu $t8, $a2, 0x20
    lw $t6, 0x0($t0)
.L800C0D9C:
    nop
    andi $v0, $t6, 0xFF
    sll $v0, $v0, 3
    addu $t3, $s0, $v0
    andi $v0, $t6, 0xFF00
    srl $v0, $v0, 5
    addu $t2, $s0, $v0
    srl $v1, $t6, 13
    andi $v1, $v1, 0x7F8
    addu $a1, $s0, $v1
    lw $v0, 0x0($t3)
    lw $v1, 0x0($t2)
    lw $a0, 0x0($a1)
    mtc2 $v0, $12
    mtc2 $a0, $14
    mtc2 $v1, $13
    addiu $a3, $a3, 0x1
    addiu $t0, $t0, 0x14
    .word 0x4B400006         # cop2 0x1400006
    lw $s4, 0x0($a2)
    sw $v0, -0x18($t8)
    sw $v1, -0xC($t8)
    sw $a0, 0x0($t8)
    addiu $t8, $t8, 0x28
    mfc2 $v0, $24
    nop
    bgtz $v0, .L800C0E1C
     nop
    and $v0, $s4, $s6
    sw $v0, 0x0($a2)
    j .L800C0E70
     lw $t6, 0x0($t0)
.L800C0E1C:
    lwc2 $17, 0x4($t3)
    lwc2 $18, 0x4($t2)
    lwc2 $19, 0x4($a1)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lw $t6, 0x0($t0)
    and $v1, $s4, $s6
    and $s5, $a2, $s3
    mfc2 $v0, $7
    nop
    sll $v0, $v0, 2
    addu $t4, $v0, $s2
    lw $t5, 0x0($t4)
    nop
    and $v0, $t5, $s3
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
    and $v0, $t5, $s6
    or $v0, $v0, $s5
    sw $v0, 0x0($t4)
.L800C0E70:
    sltu $v0, $a3, $s1
    bne $v0, $zero, .L800C0D9C
     addiu $a2, $a2, 0x28
.L800C0E7C:
    srl $v0, $fp, 16
    andi $s1, $v0, 0xFF
    beq $s1, $zero, .L800C0F84
     addu $a3, $zero, $zero
    addiu $t8, $a2, 0x20
.L800C0E90:
    lw $v1, 0x0($t0)
    nop
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 3
    addu $t9, $s0, $v0
    andi $v0, $v1, 0xFF00
    srl $v0, $v0, 5
    addu $t3, $s0, $v0
    srl $v0, $v1, 13
    andi $v0, $v0, 0x7F8
    addu $t2, $s0, $v0
    srl $v1, $v1, 24
    sll $v1, $v1, 3
    addu $t1, $s0, $v1
    lw $v0, 0x0($t9)
    lw $v1, 0x0($t3)
    lw $a0, 0x0($t2)
    mtc2 $v0, $12
    mtc2 $a0, $14
    mtc2 $v1, $13
    addiu $a3, $a3, 0x1
    addiu $t0, $t0, 0xC
    .word 0x4B400006         # cop2 0x1400006
    lw $s4, 0x0($a2)
    sw $v0, -0x18($t8)
    sw $v1, -0x10($t8)
    sw $a0, -0x8($t8)
    and $t6, $s4, $s6
    addiu $t8, $t8, 0x28
    mfc2 $v0, $24
    nop
    bgtz $v0, .L800C0F1C
     lw $a1, 0x0($t1)
    j .L800C0F78
     sw $t6, 0x0($a2)
.L800C0F1C:
    lw $v1, 0x4($t9)
    sw $a1, -0x28($t8)
    lw $s5, 0x4($t3)
    lw $v0, 0x4($t2)
    lw $a0, 0x4($t1)
    addu $v1, $v1, $s5
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L800C0F48
     nop
    addiu $v0, $v0, 0xF
.L800C0F48:
    sra $v0, $v0, 4
    sll $v0, $v0, 2
    addu $t4, $v0, $s2
    lw $t5, 0x0($t4)
    nop
    and $v0, $t5, $s3
    or $v1, $t6, $v0
    sw $v1, 0x0($a2)
    and $a0, $a2, $s3
    and $v1, $t5, $s6
    or $v1, $v1, $a0
    sw $v1, 0x0($t4)
.L800C0F78:
    sltu $v0, $a3, $s1
    bne $v0, $zero, .L800C0E90
     addiu $a2, $a2, 0x28
.L800C0F84:
    srl $s1, $fp, 24
    beq $s1, $zero, .L800C1070
     addu $a3, $zero, $zero
    addiu $t8, $a2, 0x18
    lw $t6, 0x0($t0)
.L800C0F98:
    nop
    andi $v0, $t6, 0xFF
    sll $v0, $v0, 3
    addu $t3, $s0, $v0
    andi $v0, $t6, 0xFF00
    srl $v0, $v0, 5
    addu $t2, $s0, $v0
    srl $v1, $t6, 13
    andi $v1, $v1, 0x7F8
    addu $a1, $s0, $v1
    lw $v0, 0x0($t3)
    lw $v1, 0x0($t2)
    lw $a0, 0x0($a1)
    mtc2 $v0, $12
    mtc2 $a0, $14
    mtc2 $v1, $13
    addiu $a3, $a3, 0x1
    addiu $t0, $t0, 0xC
    .word 0x4B400006         # cop2 0x1400006
    lw $s4, 0x0($a2)
    sw $v0, -0x10($t8)
    sw $v1, -0x8($t8)
    sw $a0, 0x0($t8)
    addiu $t8, $t8, 0x20
    mfc2 $v0, $24
    nop
    bgtz $v0, .L800C1018
     nop
    and $v0, $s4, $s6
    sw $v0, 0x0($a2)
    j .L800C1064
     lw $t6, 0x0($t0)
.L800C1018:
    lwc2 $17, 0x4($t3)
    lwc2 $18, 0x4($t2)
    lwc2 $19, 0x4($a1)
    and $v1, $s4, $s6
    and $s5, $a2, $s3
    .word 0x4B58002D         # cop2 0x158002D
    lw $t6, 0x0($t0)
    mfc2 $v0, $7
    nop
    sll $v0, $v0, 2
    addu $t4, $v0, $s2
    lw $t5, 0x0($t4)
    nop
    and $v0, $t5, $s3
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
    and $v0, $t5, $s6
    or $v0, $v0, $s5
    sw $v0, 0x0($t4)
.L800C1064:
    sltu $v0, $a3, $s1
    bne $v0, $zero, .L800C0F98
     addiu $a2, $a2, 0x20
.L800C1070:
    lw $fp, 0x8($s7)
    nop
    andi $s1, $fp, 0xFF
    beq $s1, $zero, .L800C1164
     addu $a3, $zero, $zero
    addiu $t8, $a2, 0x10
    lw $t6, 0x0($t0)
.L800C108C:
    nop
    andi $v0, $t6, 0xFF
    sll $v0, $v0, 3
    addu $t3, $s0, $v0
    andi $v0, $t6, 0xFF00
    srl $v0, $v0, 5
    addu $t2, $s0, $v0
    srl $v1, $t6, 13
    andi $v1, $v1, 0x7F8
    addu $a1, $s0, $v1
    lw $v0, 0x0($t3)
    lw $v1, 0x0($t2)
    lw $a0, 0x0($a1)
    mtc2 $v0, $12
    mtc2 $a0, $14
    mtc2 $v1, $13
    addiu $a3, $a3, 0x1
    addiu $t0, $t0, 0x8
    .word 0x4B400006         # cop2 0x1400006
    lw $s4, 0x0($a2)
    sw $v0, -0x8($t8)
    sw $v1, -0x4($t8)
    sw $a0, 0x0($t8)
    addiu $t8, $t8, 0x14
    mfc2 $v0, $24
    nop
    bgtz $v0, .L800C110C
     nop
    and $v0, $s4, $s6
    sw $v0, 0x0($a2)
    j .L800C1158
     lw $t6, 0x0($t0)
.L800C110C:
    lwc2 $17, 0x4($t3)
    lwc2 $18, 0x4($t2)
    lwc2 $19, 0x4($a1)
    and $v1, $s4, $s6
    and $s5, $a2, $s3
    .word 0x4B58002D         # cop2 0x158002D
    lw $t6, 0x0($t0)
    mfc2 $v0, $7
    nop
    sll $v0, $v0, 2
    addu $t4, $v0, $s2
    lw $t5, 0x0($t4)
    nop
    and $v0, $t5, $s3
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
    and $v0, $t5, $s6
    or $v0, $v0, $s5
    sw $v0, 0x0($t4)
.L800C1158:
    sltu $v0, $a3, $s1
    bne $v0, $zero, .L800C108C
     addiu $a2, $a2, 0x14
.L800C1164:
    andi $v0, $fp, 0xFF00
    srl $s1, $v0, 8
    beq $s1, $zero, .L800C126C
     addu $a3, $zero, $zero
    addiu $t8, $a2, 0x14
.L800C1178:
    lw $v1, 0x0($t0)
    nop
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 3
    addu $t9, $s0, $v0
    andi $v0, $v1, 0xFF00
    srl $v0, $v0, 5
    addu $t3, $s0, $v0
    srl $v0, $v1, 13
    andi $v0, $v0, 0x7F8
    addu $t2, $s0, $v0
    srl $v1, $v1, 24
    sll $v1, $v1, 3
    addu $t1, $s0, $v1
    lw $v0, 0x0($t9)
    lw $v1, 0x0($t3)
    lw $a0, 0x0($t2)
    mtc2 $v0, $12
    mtc2 $a0, $14
    mtc2 $v1, $13
    addiu $t0, $t0, 0x8
    addiu $a3, $a3, 0x1
    .word 0x4B400006         # cop2 0x1400006
    lw $s4, 0x0($a2)
    sw $v0, -0xC($t8)
    sw $v1, -0x8($t8)
    sw $a0, -0x4($t8)
    and $t6, $s4, $s6
    addiu $t8, $t8, 0x18
    mfc2 $v0, $24
    nop
    bgtz $v0, .L800C1204
     lw $a1, 0x0($t1)
    j .L800C1260
     sw $t6, 0x0($a2)
.L800C1204:
    lw $v1, 0x4($t9)
    sw $a1, -0x18($t8)
    lw $s5, 0x4($t3)
    lw $v0, 0x4($t2)
    lw $a0, 0x4($t1)
    addu $v1, $v1, $s5
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L800C1230
     nop
    addiu $v0, $v0, 0xF
.L800C1230:
    sra $v0, $v0, 4
    sll $v0, $v0, 2
    addu $t4, $v0, $s2
    lw $t5, 0x0($t4)
    nop
    and $v0, $t5, $s3
    or $v1, $t6, $v0
    sw $v1, 0x0($a2)
    and $a0, $a2, $s3
    and $v1, $t5, $s6
    or $v1, $v1, $a0
    sw $v1, 0x0($t4)
.L800C1260:
    sltu $v0, $a3, $s1
    bne $v0, $zero, .L800C1178
     addiu $a2, $a2, 0x18
.L800C126C:
    srl $v0, $fp, 16
    andi $s1, $v0, 0xFF
    beq $s1, $zero, .L800C135C
     addu $a3, $zero, $zero
    addiu $t8, $a2, 0x18
    lw $t6, 0x0($t0)
.L800C1284:
    nop
    andi $v0, $t6, 0xFF
    sll $v0, $v0, 3
    addu $t3, $s0, $v0
    andi $v0, $t6, 0xFF00
    srl $v0, $v0, 5
    addu $t2, $s0, $v0
    srl $v1, $t6, 13
    andi $v1, $v1, 0x7F8
    addu $a1, $s0, $v1
    lw $v0, 0x0($t3)
    lw $v1, 0x0($t2)
    lw $a0, 0x0($a1)
    mtc2 $v0, $12
    mtc2 $a0, $14
    mtc2 $v1, $13
    addiu $a3, $a3, 0x1
    addiu $t0, $t0, 0x10
    .word 0x4B400006         # cop2 0x1400006
    lw $s4, 0x0($a2)
    sw $v0, -0x10($t8)
    sw $v1, -0x8($t8)
    sw $a0, 0x0($t8)
    addiu $t8, $t8, 0x1C
    mfc2 $v0, $24
    nop
    bgtz $v0, .L800C1304
     nop
    and $v0, $s4, $s6
    sw $v0, 0x0($a2)
    j .L800C1350
     lw $t6, 0x0($t0)
.L800C1304:
    lwc2 $17, 0x4($t3)
    lwc2 $18, 0x4($t2)
    lwc2 $19, 0x4($a1)
    and $v1, $s4, $s6
    and $s5, $a2, $s3
    .word 0x4B58002D         # cop2 0x158002D
    lw $t6, 0x0($t0)
    mfc2 $v0, $7
    nop
    sll $v0, $v0, 2
    addu $t4, $v0, $s2
    lw $a0, 0x0($t4)
    nop
    and $v0, $a0, $s3
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
    and $v0, $a0, $s6
    or $v0, $v0, $s5
    sw $v0, 0x0($t4)
.L800C1350:
    sltu $v0, $a3, $s1
    bne $v0, $zero, .L800C1284
     addiu $a2, $a2, 0x1C
.L800C135C:
    srl $s1, $fp, 24
    beq $s1, $zero, .L800C1460
     addu $a3, $zero, $zero
    addiu $t8, $a2, 0x20
.L800C136C:
    lw $v1, 0x0($t0)
    nop
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 3
    addu $t9, $s0, $v0
    andi $v0, $v1, 0xFF00
    srl $v0, $v0, 5
    addu $t3, $s0, $v0
    srl $v0, $v1, 13
    andi $v0, $v0, 0x7F8
    addu $t2, $s0, $v0
    srl $v1, $v1, 24
    sll $v1, $v1, 3
    addu $t1, $s0, $v1
    lw $v0, 0x0($t9)
    lw $v1, 0x0($t3)
    lw $a0, 0x0($t2)
    mtc2 $v0, $12
    mtc2 $a0, $14
    mtc2 $v1, $13
    addiu $a3, $a3, 0x1
    addiu $t0, $t0, 0x14
    .word 0x4B400006         # cop2 0x1400006
    lw $s4, 0x0($a2)
    sw $v0, -0x18($t8)
    sw $v1, -0x10($t8)
    sw $a0, -0x8($t8)
    and $t6, $s4, $s6
    addiu $t8, $t8, 0x24
    mfc2 $v0, $24
    nop
    bgtz $v0, .L800C13F8
     lw $a1, 0x0($t1)
    j .L800C1454
     sw $t6, 0x0($a2)
.L800C13F8:
    lw $v1, 0x4($t9)
    sw $a1, -0x24($t8)
    lw $s5, 0x4($t3)
    lw $v0, 0x4($t2)
    lw $a0, 0x4($t1)
    addu $v1, $v1, $s5
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L800C1424
     nop
    addiu $v0, $v0, 0xF
.L800C1424:
    sra $v0, $v0, 4
    sll $v0, $v0, 2
    addu $t4, $v0, $s2
    lw $t5, 0x0($t4)
    nop
    and $v0, $t5, $s3
    or $v1, $t6, $v0
    sw $v1, 0x0($a2)
    and $a0, $a2, $s3
    and $v1, $t5, $s6
    or $v1, $v1, $a0
    sw $v1, 0x0($t4)
.L800C1454:
    sltu $v0, $a3, $s1
    bne $v0, $zero, .L800C136C
     addiu $a2, $a2, 0x24
.L800C1460:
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

# @routine world 800C1490 ModelPose
# WHAT IT DOES: Works out where all of a model's bones are in one picture of an animation.
# HOW: Every bone hangs on its parent, whose matrix is already in fast RAM: its own turns are multiplied to it, y,
#      then x, then z, and its place is the parent's length along z with the animation's moves. An angle or a move
#      is either one number or an index of a row with one for each picture. Bones that carry a part get a copy of
#      their matrix in the model's memory. The original is assembly, which weaves the turns' products into the
#      geometry processor's delays.
# Entry: the model, the view's matrix, the number of the animation, the picture; the first word of fast RAM holds the
#        flags of PoseWork. Exit: the matrices of the model.
.section .text.ModelPose, "ax", @progbits
.globl ModelPose
ModelPose:
    addiu $sp, $sp, -0x70
    sw $s7, 0x64($sp)
    addu $s7, $a0, $zero
    addu $t3, $a2, $zero
    addu $t0, $a3, $zero
    sw $fp, 0x68($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    lbu $v0, 0x0($s7)
    nop
    beq $v0, $zero, .L800C1D28
     nop
    addu $t4, $a1, $zero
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
    addu $t4, $a1, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    lui $fp, %hi(D_1F800000)
    lw $v0, %lo(D_1F800000)($fp)
    lui $t9, %hi(sine_table)
    addiu $t9, $t9, %lo(sine_table)
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800C1788
     ori $fp, $fp, 0x20
    lhu $t6, 0xC($s7)
    lhu $t5, 0x8($s7)
    sll $t6, $t6, 16
    or $t5, $t5, $t6
    mtc2 $t5, $0
    lwc2 $1, 0x10($s7)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    lw $t4, 0x4($s7)
    nop
    sll $v0, $t4, 16
    srl $v0, $v0, 24
    swc2 $9, 0x14($fp)
    swc2 $10, 0x18($fp)
    swc2 $11, 0x1C($fp)
    sll $v0, $v0, 2
    sll $v1, $t4, 8
    srl $v1, $v1, 24
    addu $v0, $v0, $t9
    sll $v1, $v1, 2
    addu $v1, $v1, $t9
    lw $t1, 0x0($v0)
    srl $v0, $t4, 24
    lw $a2, 0x0($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $t9
    lw $a1, 0x0($v0)
    srl $v0, $t1, 16
    addu $s0, $v0, $zero
    addu $t2, $t1, $zero
    srl $a3, $a2, 16
    addu $v1, $a2, $zero
    sra $v0, $t1, 16
    subu $v0, $zero, $v0
    srl $s2, $a1, 16
    addu $s1, $a1, $zero
    mtc2 $v0, $8
    andi $v1, $v1, 0xFFFF
    mtc2 $v1, $9
    andi $a3, $a3, 0xFFFF
    mtc2 $a3, $10
    ori $s4, $zero, 0x1F80
    sll $s4, $s4, 16
    .word 0x4B98003D         # cop2 0x198003D
    mfc2 $t5, $25
    nop
    andi $t5, $t5, 0xFFFF
    mtc2 $t5, $9
    andi $t6, $t2, 0xFFFF
    mtc2 $t6, $10
    mfc2 $t7, $26
    nop
    andi $t7, $t7, 0xFFFF
    mtc2 $t7, $11
    ori $s4, $s4, 0x22
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    mtc2 $t2, $8
    mtc2 $v1, $9
    mtc2 $a3, $10
    sh $t5, 0x0($s4)
    sh $t6, 0x6($s4)
    .word 0x4B98003D         # cop2 0x198003D
    sh $t7, 0xC($s4)
    mfc2 $t1, $25
    nop
    andi $t1, $t1, 0xFFFF
    mfc2 $t2, $26
    nop
    andi $t2, $t2, 0xFFFF
    mtc2 $s1, $8
    mtc2 $t1, $9
    mtc2 $s0, $10
    mtc2 $t2, $11
    subu $a0, $zero, $a2
    andi $t7, $a0, 0xFFFF
    .word 0x4B90003D         # cop2 0x190003D
    mtc2 $s2, $8
    mtc2 $a3, $9
    mtc2 $zero, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mfc2 $t5, $25
    mfc2 $t6, $26
    mfc2 $t7, $27
    sra $t5, $t5, 12
    andi $t5, $t5, 0xFFFF
    mtc2 $t5, $9
    sra $t6, $t6, 12
    andi $t6, $t6, 0xFFFF
    mtc2 $t6, $10
    sra $t7, $t7, 12
    andi $t7, $t7, 0xFFFF
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    mtc2 $s2, $8
    mtc2 $t1, $9
    mtc2 $s0, $10
    mtc2 $t2, $11
    sh $t5, 0x0($fp)
    sh $t6, 0x6($fp)
    .word 0x4B90003D         # cop2 0x190003D
    sh $t7, 0xC($fp)
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    subu $v0, $zero, $v0
    mtc2 $v0, $8
    mtc2 $a3, $9
    mtc2 $zero, $10
    andi $t7, $a0, 0xFFFF
    mtc2 $t7, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mfc2 $t5, $25
    mfc2 $t6, $26
    mfc2 $t7, $27
    sra $t5, $t5, 12
    andi $t5, $t5, 0xFFFF
    mtc2 $t5, $9
    sra $t6, $t6, 12
    andi $t6, $t6, 0xFFFF
    mtc2 $t6, $10
    sra $t7, $t7, 12
    andi $t7, $t7, 0xFFFF
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x4($fp)
    sh $t6, 0xA($fp)
    sh $t7, 0x10($fp)
    j .L800C17C8
     nop
.L800C1788:
    lw $v0, 0x0($a1)
    lw $a0, 0x4($a1)
    sw $v0, 0x0($fp)
    sw $a0, 0x4($fp)
    lw $v0, 0x8($a1)
    lw $a0, 0xC($a1)
    sw $v0, 0x8($fp)
    sw $a0, 0xC($fp)
    lw $v0, 0x10($a1)
    lw $a0, 0x14($a1)
    sw $v0, 0x10($fp)
    sw $a0, 0x14($fp)
    lw $v0, 0x18($a1)
    lw $a0, 0x1C($a1)
    sw $v0, 0x18($fp)
    sw $a0, 0x1C($fp)
.L800C17C8:
    lhu $a0, 0x1A($s7)
    lw $v0, 0x1C($s7)
    addu $s3, $zero, $zero
    addu $a0, $a0, $v0
    sll $v0, $t3, 4
    addu $a0, $a0, $v0
    lw $a1, 0xC($a0)
    lhu $v0, 0x6($a0)
    sll $v1, $t0, 1
    addu $v0, $v0, $a1
    addu $v0, $v0, $v1
    sw $v0, -0x14($fp)
    lw $v1, 0x8($a0)
    nop
    srl $v0, $v1, 16
    andi $v1, $v1, 0xFFFF
    addu $v1, $v1, $a1
    addu $v0, $v0, $a1
    addu $t8, $v0, $t0
    sw $v1, -0x10($fp)
    lbu $s4, 0x2($s7)
    lhu $s6, 0x0($a0)
    beq $s4, $zero, .L800C1D28
     addiu $a2, $a1, 0x4
    addu $s5, $a2, $zero
.L800C182C:
    sll $v0, $s3, 2
    lw $v1, 0x1C($s7)
    sll $t1, $s3, 5
    addu $a2, $v0, $v1
    addiu $v1, $t1, 0x20
    lw $t4, 0x0($a2)
    addu $t0, $fp, $v1
    sll $v0, $t4, 8
    sra $v0, $v0, 24
    sra $v1, $t4, 24
    sll $v0, $v0, 5
    addiu $v0, $v0, 0x20
    beq $v1, $zero, .L800C1870
     addu $t2, $fp, $v0
    lw $v0, 0x20($s7)
    j .L800C1874
     addu $t3, $t1, $v0
.L800C1870:
    addu $t3, $zero, $zero
.L800C1874:
    sll $v0, $t4, 16
    sra $v0, $v0, 16
    sw $v0, 0x1C($t0)
    lw $t5, 0x0($t2)
    lw $t6, 0x4($t2)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t2)
    lw $t6, 0xC($t2)
    lw $t7, 0x10($t2)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    lw $t5, 0x14($t2)
    lw $t6, 0x18($t2)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t2)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    lw $a0, 0x0($s5)
    nop
    sll $a2, $a0, 16
    srl $a2, $a2, 24
    sll $v1, $a0, 8
    srl $v1, $v1, 24
    srl $t2, $a0, 24
    andi $v0, $v1, 0xFF
    mtc2 $s6, $8
    mtc2 $a2, $9
    mtc2 $v0, $10
    mtc2 $t2, $11
    nop
    nop
    .word 0x4B90003D         # cop2 0x190003D
    andi $v0, $a0, 0x1
    beq $v0, $zero, .L800C191C
     andi $v0, $a0, 0x2
    mfc2 $v0, $25
    nop
    addu $v0, $t8, $v0
    lbu $a2, 0x0($v0)
    andi $v0, $a0, 0x2
.L800C191C:
    beq $v0, $zero, .L800C1938
     andi $v0, $a0, 0x4
    mfc2 $v0, $26
    nop
    addu $v0, $t8, $v0
    lbu $v1, 0x0($v0)
    andi $v0, $a0, 0x4
.L800C1938:
    beq $v0, $zero, .L800C1954
     sll $v0, $a2, 2
    mfc2 $v0, $27
    nop
    addu $v0, $t8, $v0
    lbu $t2, 0x0($v0)
    sll $v0, $a2, 2
.L800C1954:
    addu $v0, $v0, $t9
    lw $t1, 0x0($v0)
    sll $v0, $v1, 2
    addu $v0, $v0, $t9
    lw $a2, 0x0($v0)
    sll $v0, $t2, 2
    addu $v0, $v0, $t9
    lw $a1, 0x0($v0)
    srl $s0, $t1, 16
    addu $t2, $t1, $zero
    srl $a3, $a2, 16
    addu $v1, $a2, $zero
    srl $s2, $a1, 16
    mtc2 $s0, $8
    andi $t5, $v1, 0xFFFF
    mtc2 $t5, $9
    mtc2 $a3, $10
    addu $s1, $a1, $zero
    subu $v0, $zero, $t1
    .word 0x4B98003D         # cop2 0x198003D
    mfc2 $t5, $25
    nop
    andi $t5, $t5, 0xFFFF
    mtc2 $t5, $9
    andi $t6, $v0, 0xFFFF
    mtc2 $t6, $10
    mfc2 $t7, $26
    nop
    andi $t7, $t7, 0xFFFF
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    sw $zero, 0x14($t0)
    sw $zero, 0x18($t0)
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    mtc2 $t2, $8
    andi $t4, $v1, 0xFFFF
    mtc2 $t4, $9
    mtc2 $a3, $10
    sh $t5, 0x4($t0)
    sh $t6, 0xA($t0)
    .word 0x4B98003D         # cop2 0x198003D
    beq $t3, $zero, .L800C1A14
     sh $t7, 0x10($t0)
    sh $t5, 0x4($t3)
.L800C1A14:
    mfc2 $t1, $25
    nop
    andi $t1, $t1, 0xFFFF
    mfc2 $t2, $26
    nop
    andi $t2, $t2, 0xFFFF
    mtc2 $s1, $8
    mtc2 $t1, $9
    mtc2 $s0, $10
    mtc2 $t2, $11
    nop
    nop
    .word 0x4B90003D         # cop2 0x190003D
    beq $t3, $zero, .L800C1A58
     nop
    nop
    sh $t6, 0xA($t3)
.L800C1A58:
    mtc2 $s2, $8
    mtc2 $a3, $9
    mtc2 $zero, $10
    subu $v0, $zero, $a2
    andi $v0, $v0, 0xFFFF
    mtc2 $v0, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    beq $t3, $zero, .L800C1A8C
     nop
    nop
    sh $t7, 0x10($t3)
.L800C1A8C:
    mfc2 $t5, $25
    nop
    sra $t5, $t5, 12
    andi $t5, $t5, 0xFFFF
    mtc2 $t5, $9
    mfc2 $t6, $26
    nop
    sra $t6, $t6, 12
    andi $t6, $t6, 0xFFFF
    mtc2 $t6, $10
    mfc2 $t7, $27
    nop
    sra $t7, $t7, 12
    andi $t7, $t7, 0xFFFF
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    mtc2 $s2, $8
    mtc2 $t1, $9
    mtc2 $s0, $10
    mtc2 $t2, $11
    sh $t5, 0x0($t0)
    sh $t6, 0x6($t0)
    .word 0x4B90003D         # cop2 0x190003D
    sh $t7, 0xC($t0)
    beq $t3, $zero, .L800C1B10
     nop
    nop
    sh $t5, 0x0($t3)
.L800C1B10:
    mtc2 $s1, $8
    sll $a3, $a3, 16
    sra $a3, $a3, 16
    sub $v0, $zero, $a3
    andi $v0, $v0, 0xFFFF
    mtc2 $v0, $9
    mtc2 $zero, $10
    andi $t4, $v1, 0xFFFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    beq $t3, $zero, .L800C1B4C
     addiu $v1, $t0, 0x2
    sh $t6, 0x6($t3)
.L800C1B4C:
    mfc2 $t5, $25
    nop
    sra $t5, $t5, 12
    andi $t5, $t5, 0xFFFF
    mtc2 $t5, $9
    mfc2 $t6, $26
    nop
    sra $t6, $t6, 12
    andi $t6, $t6, 0xFFFF
    mtc2 $t6, $10
    mfc2 $t4, $27
    nop
    sra $t4, $t4, 12
    andi $t4, $t4, 0xFFFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    beq $t3, $zero, .L800C1BA4
     nop
    nop
    sh $t7, 0xC($t3)
.L800C1BA4:
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    lw $v0, -0x20($fp)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800C1CBC
     andi $v0, $a0, 0x40
    mtc2 $s6, $8
    lw $a2, 0x4($s5)
    lui $t4, 0xFF
    beq $v0, $zero, .L800C1BFC
     and $v1, $a2, $t4
    srl $v0, $v1, 16
    mtc2 $v0, $9
    lw $v1, 0x1C($t0)
    nop
    .word 0x4B90003D         # cop2 0x190003D
    lw $t4, -0x14($fp)
    mfc2 $v0, $25
    j .L800C1C0C
     sll $v0, $v0, 1
.L800C1BFC:
    beq $v1, $t4, .L800C1C20
     srl $v0, $v1, 15
    lw $t4, -0x10($fp)
    lw $v1, 0x1C($t0)
.L800C1C0C:
    addu $v0, $v0, $t4
    lh $v0, 0x0($v0)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x1C($t0)
.L800C1C20:
    andi $v0, $a0, 0x10
    beq $v0, $zero, .L800C1C48
     andi $v1, $a2, 0xFF
    mtc2 $v1, $9
    lw $t4, -0x14($fp)
    nop
    .word 0x4B90003D         # cop2 0x190003D
    mfc2 $v0, $25
    j .L800C1C58
     sll $v0, $v0, 1
.L800C1C48:
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C1C6C
     sll $v0, $v1, 1
    lw $t4, -0x10($fp)
.L800C1C58:
    nop
    addu $v0, $v0, $t4
    lh $v0, 0x0($v0)
    nop
    sw $v0, 0x14($t0)
.L800C1C6C:
    andi $v0, $a0, 0x20
    beq $v0, $zero, .L800C1C98
     andi $v1, $a2, 0xFF00
    srl $v0, $v1, 8
    mtc2 $v0, $9
    lw $t4, -0x14($fp)
    nop
    .word 0x4B90003D         # cop2 0x190003D
    mfc2 $v0, $25
    j .L800C1CA8
     sll $v0, $v0, 1
.L800C1C98:
    ori $v0, $zero, 0xFF00
    beq $v1, $v0, .L800C1CBC
     srl $v0, $v1, 7
    lw $t4, -0x10($fp)
.L800C1CA8:
    nop
    addu $v0, $v0, $t4
    lh $v0, 0x0($v0)
    nop
    sw $v0, 0x18($t0)
.L800C1CBC:
    lhu $t4, 0x18($t0)
    lhu $v1, 0x14($t0)
    sll $t4, $t4, 16
    or $v1, $v1, $t4
    mtc2 $v1, $0
    lwc2 $1, 0x1C($t0)
    sh $t5, 0x2($t0)
    sh $t6, 0x8($t0)
    .word 0x4A480012         # cop2 0x0480012
    sh $t7, 0xE($t0)
    beq $t3, $zero, .L800C1CFC
     nop
    nop
    sh $t5, 0x2($t3)
    sh $t6, 0x8($t3)
    sh $t7, 0xE($t3)
.L800C1CFC:
    swc2 $9, 0x14($t0)
    swc2 $10, 0x18($t0)
    swc2 $11, 0x1C($t0)
    beq $t3, $zero, .L800C1D1C
     addiu $s3, $s3, 0x1
    swc2 $9, 0x14($t3)
    swc2 $10, 0x18($t3)
    swc2 $11, 0x1C($t3)
.L800C1D1C:
    slt $v0, $s3, $s4
    bne $v0, $zero, .L800C182C
     addiu $s5, $s5, 0x8
.L800C1D28:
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
