# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800C31C0 ModelLightForGood
# WHAT IT DOES: Lights a model with three lights for good.
# HOW: Like ModelLight, but the colours go into the model's data. While a drawing effect runs, the bones' matrices are
#      without the view, which is the first of them, so that one is multiplied in.
# Entry: the model, 31 bytes: the colour everywhere, the colours of three lights, nine shorts with their
#        directions, not 0 to light it even when it is done. Exit: 1.
.section .text.ModelLightForGood, "ax", @progbits
.globl ModelLightForGood
ModelLightForGood:
    addiu $sp, $sp, -0x90
    sw $s4, 0x80($sp)
    addu $s4, $a0, $zero
    sw $ra, 0x8C($sp)
    sw $s6, 0x88($sp)
    sw $s5, 0x84($sp)
    sw $s3, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    sw $s0, 0x70($sp)
    lhu $v1, 0x18($s4)
    lw $v0, 0x1C($s4)
    lw $s1, 0x20($s4)
    lbu $a0, 0x0($a1)
    addu $a2, $v1, $v0
    lbu $v1, 0x1($a1)
    lbu $v0, 0x2($a1)
    sll $t4, $a0, 4
    sll $t5, $v1, 4
    sll $t6, $v0, 4
    .word 0x48CC6800         # ctc2 $t4, $13
    .word 0x48CD7000         # ctc2 $t5, $14
    .word 0x48CE7800         # ctc2 $t6, $15
    lui $v1, 0x1F80
    lbu $v0, 0x3($a1)
    ori $v1, $v1, 0x200
    sll $v0, $v0, 4
    sh $v0, 0x0($v1)
    lbu $v0, 0x4($a1)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_1F800206)
    sh $v0, %lo(D_1F800206)($at)
    lbu $v0, 0x5($a1)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_1F80020C)
    sh $v0, %lo(D_1F80020C)($at)
    lbu $v0, 0x6($a1)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_1F800202)
    sh $v0, %lo(D_1F800202)($at)
    lbu $v0, 0x7($a1)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_1F800208)
    sh $v0, %lo(D_1F800208)($at)
    lbu $v0, 0x8($a1)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_1F80020E)
    sh $v0, %lo(D_1F80020E)($at)
    lbu $v0, 0x9($a1)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_1F800204)
    sh $v0, %lo(D_1F800204)($at)
    lbu $v0, 0xA($a1)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_1F80020A)
    sh $v0, %lo(D_1F80020A)($at)
    lbu $v0, 0xB($a1)
    lui $at, %hi(D_1F80021C)
    sw $zero, %lo(D_1F80021C)($at)
    lui $at, %hi(D_1F800218)
    sw $zero, %lo(D_1F800218)($at)
    lui $at, %hi(D_1F800214)
    sw $zero, %lo(D_1F800214)($at)
    sll $v0, $v0, 4
    lui $at, %hi(D_1F800210)
    sh $v0, %lo(D_1F800210)($at)
    lw $t4, 0x0($v1)
    lw $t5, 0x4($v1)
    .word 0x48CC8000         # ctc2 $t4, $16
    .word 0x48CD8800         # ctc2 $t5, $17
    lw $t4, 0x8($v1)
    lw $t5, 0xC($v1)
    lw $t6, 0x10($v1)
    .word 0x48CC9000         # ctc2 $t4, $18
    .word 0x48CD9800         # ctc2 $t5, $19
    .word 0x48CEA000         # ctc2 $t6, $20
    lbu $v0, 0xD($a1)
    lbu $v1, 0xC($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x10($sp)
    lbu $v0, 0xF($a1)
    lbu $v1, 0xE($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x12($sp)
    lbu $v0, 0x11($a1)
    lbu $v1, 0x10($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x14($sp)
    lbu $v0, 0x13($a1)
    lbu $v1, 0x12($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x16($sp)
    lbu $v0, 0x15($a1)
    lbu $v1, 0x14($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x18($sp)
    lbu $v0, 0x17($a1)
    lbu $v1, 0x16($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x1A($sp)
    lbu $v0, 0x19($a1)
    lbu $v1, 0x18($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x1C($sp)
    lbu $v0, 0x1B($a1)
    lbu $v1, 0x1A($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x1E($sp)
    lbu $v0, 0x1D($a1)
    lbu $v1, 0x1C($a1)
    sw $zero, 0x2C($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x24($sp)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x20($sp)
    lbu $v0, 0x3($s4)
    lbu $s6, 0x1E($a1)
    beq $v0, $zero, .L800C38E8
     addu $s3, $zero, $zero
    lui $s5, 0x1F80
    ori $s5, $s5, 0x240
    addiu $s2, $sp, 0x10
    addu $s0, $a2, $zero
.L800C33EC:
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L800C38C8
     lui $a0, 0x1F80
    lb $v1, 0x1($s4)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800C3718
     ori $a0, $a0, 0x220
    lw $t4, 0x0($s1)
    lw $t5, 0x4($s1)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s1)
    lw $t5, 0xC($s1)
    lw $t6, 0x10($s1)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lbu $v0, 0x1($s0)
    nop
    sll $v0, $v0, 5
    addu $v0, $s1, $v0
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($a0)
    sh $t5, 0x6($a0)
    sh $t6, 0xC($a0)
    lbu $v0, 0x1($s0)
    nop
    sll $v0, $v0, 5
    addu $v0, $s1, $v0
    addiu $v0, $v0, 0x2
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lui $a3, 0x1F80
    ori $a3, $a3, 0x222
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($a3)
    sh $t5, 0x6($a3)
    sh $t6, 0xC($a3)
    lbu $v0, 0x1($s0)
    nop
    sll $v0, $v0, 5
    addu $v0, $s1, $v0
    addiu $v0, $v0, 0x4
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lui $a3, 0x1F80
    ori $a3, $a3, 0x224
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($a3)
    sh $t5, 0x6($a3)
    sh $t6, 0xC($a3)
    lw $t4, 0x14($s1)
    lw $t5, 0x18($s1)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s1)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lbu $v0, 0x1($s0)
    nop
    sll $v0, $v0, 5
    addu $v0, $s1, $v0
    addiu $v0, $v0, 0x14
    lhu $t5, 0x4($v0)
    lhu $t4, 0x0($v0)
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    mtc2 $t4, $0
    lwc2 $1, 0x8($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    lui $a3, 0x1F80
    ori $a3, $a3, 0x234
    swc2 $9, 0x0($a3)
    swc2 $10, 0x4($a3)
    swc2 $11, 0x8($a3)
    lw $t4, 0x0($s2)
    lw $t5, 0x4($s2)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s2)
    lw $t5, 0xC($s2)
    lw $t6, 0x10($s2)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lhu $t4, 0x0($a0)
    lhu $t5, 0x6($a0)
    lhu $t6, 0xC($a0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($s5)
    sh $t5, 0x6($s5)
    sh $t6, 0xC($s5)
    lui $a3, 0x1F80
    ori $a3, $a3, 0x222
    lhu $t4, 0x0($a3)
    lhu $t5, 0x6($a3)
    lhu $t6, 0xC($a3)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lui $a3, 0x1F80
    ori $a3, $a3, 0x242
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($a3)
    sh $t5, 0x6($a3)
    sh $t6, 0xC($a3)
    lui $a3, 0x1F80
    ori $a3, $a3, 0x224
    lhu $t4, 0x0($a3)
    lhu $t5, 0x6($a3)
    lhu $t6, 0xC($a3)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lui $a3, 0x1F80
    ori $a3, $a3, 0x244
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($a3)
    sh $t5, 0x6($a3)
    sh $t6, 0xC($a3)
    lw $t4, 0x14($s2)
    lw $t5, 0x18($s2)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s2)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lui $a3, 0x1F80
    ori $a3, $a3, 0x234
    lhu $t5, 0x4($a3)
    lhu $t4, 0x0($a3)
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    mtc2 $t4, $0
    lwc2 $1, 0x8($a3)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    lui $a3, 0x1F80
    ori $a3, $a3, 0x254
    swc2 $9, 0x0($a3)
    swc2 $10, 0x4($a3)
    swc2 $11, 0x8($a3)
    lw $t4, 0x0($s5)
    lw $t5, 0x4($s5)
    .word 0x48CC4000         # ctc2 $t4, $8
    .word 0x48CD4800         # ctc2 $t5, $9
    lw $t4, 0x8($s5)
    lw $t5, 0xC($s5)
    lw $t6, 0x10($s5)
    .word 0x48CC5000         # ctc2 $t4, $10
    .word 0x48CD5800         # ctc2 $t5, $11
    .word 0x48CE6000         # ctc2 $t6, $12
    j .L800C38CC
     addu $a0, $s0, $zero
.L800C3718:
    lw $t4, 0x0($s2)
    lw $t5, 0x4($s2)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s2)
    lw $t5, 0xC($s2)
    lw $t6, 0x10($s2)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lbu $v0, 0x1($s0)
    nop
    sll $v0, $v0, 5
    addu $v0, $s1, $v0
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($a0)
    sh $t5, 0x6($a0)
    sh $t6, 0xC($a0)
    lbu $v0, 0x1($s0)
    nop
    sll $v0, $v0, 5
    addu $v0, $s1, $v0
    addiu $v0, $v0, 0x2
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lui $a3, 0x1F80
    ori $a3, $a3, 0x222
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($a3)
    sh $t5, 0x6($a3)
    sh $t6, 0xC($a3)
    lbu $v0, 0x1($s0)
    nop
    sll $v0, $v0, 5
    addu $v0, $s1, $v0
    addiu $v0, $v0, 0x4
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lui $a3, 0x1F80
    ori $a3, $a3, 0x224
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($a3)
    sh $t5, 0x6($a3)
    sh $t6, 0xC($a3)
    lw $t4, 0x14($s2)
    lw $t5, 0x18($s2)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s2)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lbu $v0, 0x1($s0)
    nop
    sll $v0, $v0, 5
    addu $v0, $s1, $v0
    addiu $v0, $v0, 0x14
    lhu $t5, 0x4($v0)
    lhu $t4, 0x0($v0)
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    mtc2 $t4, $0
    lwc2 $1, 0x8($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    lui $a3, 0x1F80
    ori $a3, $a3, 0x234
    swc2 $9, 0x0($a3)
    swc2 $10, 0x4($a3)
    swc2 $11, 0x8($a3)
    lw $t4, 0x0($a0)
    lw $t5, 0x4($a0)
    .word 0x48CC4000         # ctc2 $t4, $8
    .word 0x48CD4800         # ctc2 $t5, $9
    lw $t4, 0x8($a0)
    lw $t5, 0xC($a0)
    lw $t6, 0x10($a0)
    .word 0x48CC5000         # ctc2 $t4, $10
    .word 0x48CD5800         # ctc2 $t5, $11
    .word 0x48CE6000         # ctc2 $t6, $12
.L800C38C8:
    addu $a0, $s0, $zero
.L800C38CC:
    jal ModelPartLightForGood
     addu $a1, $s6, $zero
    lbu $v0, 0x3($s4)
    addiu $s3, $s3, 0x1
    sltu $v0, $s3, $v0
    bne $v0, $zero, .L800C33EC
     addiu $s0, $s0, 0x20
.L800C38E8:
    ori $v0, $zero, 0x1
    lw $ra, 0x8C($sp)
    lw $s6, 0x88($sp)
    lw $s5, 0x84($sp)
    lw $s4, 0x80($sp)
    lw $s3, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine world 800C3918 ModelPartLightForGood
# WHAT IT DOES: Lights the colours of one part of a model in its data.
# HOW: Goes through its polygons kind by kind. Bit 1 of the part's first word says that it is done, so that no part
#      is lit twice.
# Entry: the part, not 0 to light it even when it is done; the lights are in the geometry processor. Exit: nothing.
.section .text.ModelPartLightForGood, "ax", @progbits
.globl ModelPartLightForGood
ModelPartLightForGood:
    addiu $sp, $sp, -0x40
    lw $v1, 0x18($a0)
    lui $t4, %hi(model_normals)
    addiu $t4, $t4, %lo(model_normals)
    lw $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800C3944
     lui $t1, %hi(D_1F800002)
    beq $a1, $zero, .L800C3D74
     nop
.L800C3944:
    addu $a2, $zero, $zero
    lhu $v0, 0xE($a0)
    lw $t5, 0x4($a0)
    nop
    andi $t2, $t5, 0xFF
    beq $t2, $zero, .L800C39E0
     addu $t0, $v0, $v1
.L800C3960:
    addu $t3, $t0, $zero
    addu $a1, $zero, $zero
    ori $a3, $zero, 0x4
    addu $v1, $t0, $zero
.L800C3970:
    lbu $v0, 0x7($v1)
    nop
    sll $v0, $v0, 3
    addu $v0, $t4, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    addu $v0, $t3, $a3
    lwc2 $6, 0x0($v0)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, %lo(D_1F800000)($t1)
    lbu $v0, %lo(D_1F800000)($t1)
    nop
    sb $v0, 0x4($v1)
    lbu $v0, %lo(D_1F800001)($t1)
    addiu $a3, $a3, 0x4
    sb $v0, 0x5($v1)
    lbu $v0, %lo(D_1F800002)($t1)
    addiu $a1, $a1, 0x1
    sb $v0, 0x6($v1)
    sltiu $v0, $a1, 0x4
    bne $v0, $zero, .L800C3970
     addiu $v1, $v1, 0x4
    addiu $a2, $a2, 0x1
    sltu $v0, $a2, $t2
    bne $v0, $zero, .L800C3960
     addiu $t0, $t0, 0x18
.L800C39E0:
    andi $v0, $t5, 0xFF00
    srl $t2, $v0, 8
    beq $t2, $zero, .L800C3A70
     addu $a2, $zero, $zero
.L800C39F0:
    addu $t3, $t0, $zero
    addu $a1, $zero, $zero
    ori $a3, $zero, 0x4
    addu $v1, $t0, $zero
.L800C3A00:
    lbu $v0, 0x7($v1)
    nop
    sll $v0, $v0, 3
    addu $v0, $t4, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    addu $v0, $t3, $a3
    lwc2 $6, 0x0($v0)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, %lo(D_1F800000)($t1)
    lbu $v0, %lo(D_1F800000)($t1)
    nop
    sb $v0, 0x4($v1)
    lbu $v0, %lo(D_1F800001)($t1)
    addiu $a3, $a3, 0x4
    sb $v0, 0x5($v1)
    lbu $v0, %lo(D_1F800002)($t1)
    addiu $a1, $a1, 0x1
    sb $v0, 0x6($v1)
    sltiu $v0, $a1, 0x3
    bne $v0, $zero, .L800C3A00
     addiu $v1, $v1, 0x4
    addiu $a2, $a2, 0x1
    sltu $v0, $a2, $t2
    bne $v0, $zero, .L800C39F0
     addiu $t0, $t0, 0x14
.L800C3A70:
    srl $v0, $t5, 16
    andi $t2, $v0, 0xFF
    beq $t2, $zero, .L800C3AE4
     addu $a2, $zero, $zero
    addiu $v1, $t0, 0x6
.L800C3A84:
    lbu $v0, 0x1($v1)
    nop
    sll $v0, $v0, 3
    addu $v0, $t4, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    addiu $v0, $t0, 0x4
    lwc2 $6, 0x0($v0)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, %lo(D_1F800000)($t1)
    lbu $v0, %lo(D_1F800000)($t1)
    nop
    sb $v0, -0x2($v1)
    lbu $v0, %lo(D_1F800001)($t1)
    addiu $a2, $a2, 0x1
    sb $v0, -0x1($v1)
    lbu $v0, %lo(D_1F800002)($t1)
    addiu $t0, $t0, 0xC
    sb $v0, 0x0($v1)
    sltu $v0, $a2, $t2
    bne $v0, $zero, .L800C3A84
     addiu $v1, $v1, 0xC
.L800C3AE4:
    srl $t2, $t5, 24
    beq $t2, $zero, .L800C3B54
     addu $a2, $zero, $zero
    addiu $v1, $t0, 0x6
.L800C3AF4:
    lbu $v0, 0x1($v1)
    nop
    sll $v0, $v0, 3
    addu $v0, $t4, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    addiu $v0, $t0, 0x4
    lwc2 $6, 0x0($v0)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, %lo(D_1F800000)($t1)
    lbu $v0, %lo(D_1F800000)($t1)
    nop
    sb $v0, -0x2($v1)
    lbu $v0, %lo(D_1F800001)($t1)
    addiu $a2, $a2, 0x1
    sb $v0, -0x1($v1)
    lbu $v0, %lo(D_1F800002)($t1)
    addiu $t0, $t0, 0xC
    sb $v0, 0x0($v1)
    sltu $v0, $a2, $t2
    bne $v0, $zero, .L800C3AF4
     addiu $v1, $v1, 0xC
.L800C3B54:
    lw $t5, 0x8($a0)
    nop
    andi $t2, $t5, 0xFF
    beq $t2, $zero, .L800C3BCC
     addu $a2, $zero, $zero
    addiu $v1, $t0, 0x6
.L800C3B6C:
    lbu $v0, 0x1($v1)
    nop
    sll $v0, $v0, 3
    addu $v0, $t4, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    addiu $v0, $t0, 0x4
    lwc2 $6, 0x0($v0)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, %lo(D_1F800000)($t1)
    lbu $v0, %lo(D_1F800000)($t1)
    nop
    sb $v0, -0x2($v1)
    lbu $v0, %lo(D_1F800001)($t1)
    addiu $a2, $a2, 0x1
    sb $v0, -0x1($v1)
    lbu $v0, %lo(D_1F800002)($t1)
    addiu $t0, $t0, 0x8
    sb $v0, 0x0($v1)
    sltu $v0, $a2, $t2
    bne $v0, $zero, .L800C3B6C
     addiu $v1, $v1, 0x8
.L800C3BCC:
    andi $v0, $t5, 0xFF00
    srl $t2, $v0, 8
    beq $t2, $zero, .L800C3C40
     addu $a2, $zero, $zero
    addiu $v1, $t0, 0x6
.L800C3BE0:
    lbu $v0, 0x1($v1)
    nop
    sll $v0, $v0, 3
    addu $v0, $t4, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    addiu $v0, $t0, 0x4
    lwc2 $6, 0x0($v0)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, %lo(D_1F800000)($t1)
    lbu $v0, %lo(D_1F800000)($t1)
    nop
    sb $v0, -0x2($v1)
    lbu $v0, %lo(D_1F800001)($t1)
    addiu $a2, $a2, 0x1
    sb $v0, -0x1($v1)
    lbu $v0, %lo(D_1F800002)($t1)
    addiu $t0, $t0, 0x8
    sb $v0, 0x0($v1)
    sltu $v0, $a2, $t2
    bne $v0, $zero, .L800C3BE0
     addiu $v1, $v1, 0x8
.L800C3C40:
    srl $v0, $t5, 16
    andi $t2, $v0, 0xFF
    beq $t2, $zero, .L800C3CD0
     addu $a2, $zero, $zero
.L800C3C50:
    addu $t3, $t0, $zero
    addu $a1, $zero, $zero
    ori $a3, $zero, 0x4
    addu $v1, $t0, $zero
.L800C3C60:
    lbu $v0, 0x7($v1)
    nop
    sll $v0, $v0, 3
    addu $v0, $t4, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    addu $v0, $t3, $a3
    lwc2 $6, 0x0($v0)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, %lo(D_1F800000)($t1)
    lbu $v0, %lo(D_1F800000)($t1)
    nop
    sb $v0, 0x4($v1)
    lbu $v0, %lo(D_1F800001)($t1)
    addiu $a3, $a3, 0x4
    sb $v0, 0x5($v1)
    lbu $v0, %lo(D_1F800002)($t1)
    addiu $a1, $a1, 0x1
    sb $v0, 0x6($v1)
    sltiu $v0, $a1, 0x3
    bne $v0, $zero, .L800C3C60
     addiu $v1, $v1, 0x4
    addiu $a2, $a2, 0x1
    sltu $v0, $a2, $t2
    bne $v0, $zero, .L800C3C50
     addiu $t0, $t0, 0x10
.L800C3CD0:
    srl $t2, $t5, 24
    beq $t2, $zero, .L800C3D5C
     addu $a2, $zero, $zero
.L800C3CDC:
    addu $t3, $t0, $zero
    addu $a1, $zero, $zero
    ori $a3, $zero, 0x4
    addu $v1, $t0, $zero
.L800C3CEC:
    lbu $v0, 0x7($v1)
    nop
    sll $v0, $v0, 3
    addu $v0, $t4, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    addu $v0, $t3, $a3
    lwc2 $6, 0x0($v0)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, %lo(D_1F800000)($t1)
    lbu $v0, %lo(D_1F800000)($t1)
    nop
    sb $v0, 0x4($v1)
    lbu $v0, %lo(D_1F800001)($t1)
    addiu $a3, $a3, 0x4
    sb $v0, 0x5($v1)
    lbu $v0, %lo(D_1F800002)($t1)
    addiu $a1, $a1, 0x1
    sb $v0, 0x6($v1)
    sltiu $v0, $a1, 0x4
    bne $v0, $zero, .L800C3CEC
     addiu $v1, $v1, 0x4
    addiu $a2, $a2, 0x1
    sltu $v0, $a2, $t2
    bne $v0, $zero, .L800C3CDC
     addiu $t0, $t0, 0x14
.L800C3D5C:
    lw $v1, 0x18($a0)
    nop
    lw $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x2
    sw $v0, 0x0($v1)
.L800C3D74:
    addiu $sp, $sp, 0x40
    jr $ra
     nop
