# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800C5CD4 ModelLight
# WHAT IT DOES: Lights a model with three lights.
# HOW: Gives the geometry processor the colours. For each part that is on, the directions of the lights are turned
#      by the matrix of its bone; then its polygons are lit.
# Entry: the model, 30 bytes: the colour everywhere, the colours of three lights, nine shorts with their
#        directions. Exit: 1.
.section .text.ModelLight, "ax", @progbits
.globl ModelLight
ModelLight:
    addiu $sp, $sp, -0x90
    sw $s5, 0x84($sp)
    addu $s5, $a0, $zero
    sw $ra, 0x88($sp)
    sw $s4, 0x80($sp)
    sw $s3, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    sw $s0, 0x70($sp)
    lhu $v1, 0x18($s5)
    lw $v0, 0x1C($s5)
    lw $s4, 0x20($s5)
    lbu $a3, 0x0($a1)
    lbu $t0, 0x1($a1)
    lbu $a2, 0x2($a1)
    addu $a0, $v1, $v0
    sll $t4, $a3, 4
    sll $t5, $t0, 4
    sll $t6, $a2, 4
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
    lbu $v0, 0x3($s5)
    nop
    beq $v0, $zero, .L800C60D8
     addu $s1, $zero, $zero
    lui $s3, 0x1F80
    ori $s3, $s3, 0x220
    addiu $s2, $sp, 0x10
    addu $s0, $a0, $zero
.L800C5EFC:
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L800C60BC
     addiu $s1, $s1, 0x1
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
    addu $v0, $s4, $v0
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
    sh $t4, 0x0($s3)
    sh $t5, 0x6($s3)
    sh $t6, 0xC($s3)
    lbu $v0, 0x1($s0)
    nop
    sll $v0, $v0, 5
    addu $v0, $s4, $v0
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
    addu $v0, $s4, $v0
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
    lui $t0, 0x1F80
    ori $t0, $t0, 0x224
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($t0)
    sh $t5, 0x6($t0)
    sh $t6, 0xC($t0)
    lw $t4, 0x14($s2)
    lw $t5, 0x18($s2)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s2)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lbu $v0, 0x1($s0)
    nop
    sll $v0, $v0, 5
    addu $v0, $s4, $v0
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
    lui $a2, 0x1F80
    ori $a2, $a2, 0x234
    swc2 $9, 0x0($a2)
    swc2 $10, 0x4($a2)
    swc2 $11, 0x8($a2)
    lw $t4, 0x0($s3)
    lw $t5, 0x4($s3)
    .word 0x48CC4000         # ctc2 $t4, $8
    .word 0x48CD4800         # ctc2 $t5, $9
    lw $t4, 0x8($s3)
    lw $t5, 0xC($s3)
    lw $t6, 0x10($s3)
    .word 0x48CC5000         # ctc2 $t4, $10
    .word 0x48CD5800         # ctc2 $t5, $11
    .word 0x48CE6000         # ctc2 $t6, $12
.L800C60BC:
    jal ModelPartLight
     addu $a0, $s0, $zero
    lbu $v0, 0x3($s5)
    nop
    sltu $v0, $s1, $v0
    bne $v0, $zero, .L800C5EFC
     addiu $s0, $s0, 0x20
.L800C60D8:
    ori $v0, $zero, 0x1
    lw $ra, 0x88($sp)
    lw $s5, 0x84($sp)
    lw $s4, 0x80($sp)
    lw $s3, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine world 800C6104 ModelPartLight
# WHAT IT DOES: Lights the polygons of one part of a model.
# HOW: Goes through the packets of the buffer that is drawn, kind by kind. Those not yet used are left out. The
#      geometry processor works each colour out from the one in the model's file and a normal, and the packet's code,
#      which it writes over, is put back.
# Entry: the part; the lights are in the geometry processor. Exit: nothing.
.section .text.ModelPartLight, "ax", @progbits
.globl ModelPartLight
ModelPartLight:
    addu $t8, $a0, $zero
    lhu $v0, 0xE($t8)
    lw $v1, 0x18($t8)
    lui $t6, %hi(model_normals)
    addiu $t6, $t6, %lo(model_normals)
    addu $t1, $v0, $v1
    lui $v0, %hi(world_model_ordering)
    lbu $v0, %lo(world_model_ordering)($v0)
    lw $a3, 0x1C($t8)
    beq $v0, $zero, .L800C613C
     addiu $sp, $sp, -0x40
    lhu $v0, 0x16($t8)
    nop
    addu $a3, $a3, $v0
.L800C613C:
    lw $t7, 0x4($t8)
    nop
    andi $t3, $t7, 0xFF
    beq $t3, $zero, .L800C61E0
     addu $t0, $zero, $zero
    addiu $t2, $a3, 0x7
.L800C6154:
    lw $v0, 0x0($a3)
    nop
    beq $v0, $zero, .L800C61C8
     nop
    addu $t4, $t1, $zero
    lbu $t5, 0x0($t2)
    addu $v1, $zero, $zero
    addiu $a2, $a3, 0x4
    ori $a1, $zero, 0x4
    addu $a0, $t1, $zero
.L800C617C:
    lbu $v0, 0x7($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $t6, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    addu $v0, $t4, $a1
    lwc2 $6, 0x0($v0)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, 0x0($a2)
    addiu $a2, $a2, 0xC
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, 0x1
    sltiu $v0, $v1, 0x4
    bne $v0, $zero, .L800C617C
     addiu $a0, $a0, 0x4
    sb $t5, 0x0($t2)
.L800C61C8:
    addiu $t0, $t0, 0x1
    addiu $t2, $t2, 0x34
    addiu $a3, $a3, 0x34
    sltu $v0, $t0, $t3
    bne $v0, $zero, .L800C6154
     addiu $t1, $t1, 0x18
.L800C61E0:
    andi $v0, $t7, 0xFF00
    srl $t3, $v0, 8
    beq $t3, $zero, .L800C6280
     addu $t0, $zero, $zero
    addiu $t2, $a3, 0x7
.L800C61F4:
    lw $v0, 0x0($a3)
    nop
    beq $v0, $zero, .L800C6268
     nop
    addu $t4, $t1, $zero
    lbu $t5, 0x0($t2)
    addu $v1, $zero, $zero
    addiu $a2, $a3, 0x4
    ori $a1, $zero, 0x4
    addu $a0, $t1, $zero
.L800C621C:
    lbu $v0, 0x7($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $t6, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    addu $v0, $t4, $a1
    lwc2 $6, 0x0($v0)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, 0x0($a2)
    addiu $a2, $a2, 0xC
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, 0x1
    sltiu $v0, $v1, 0x3
    bne $v0, $zero, .L800C621C
     addiu $a0, $a0, 0x4
    sb $t5, 0x0($t2)
.L800C6268:
    addiu $t0, $t0, 0x1
    addiu $t2, $t2, 0x28
    addiu $a3, $a3, 0x28
    sltu $v0, $t0, $t3
    bne $v0, $zero, .L800C61F4
     addiu $t1, $t1, 0x14
.L800C6280:
    srl $v0, $t7, 16
    andi $t3, $v0, 0xFF
    beq $t3, $zero, .L800C62F4
     addu $t0, $zero, $zero
    addiu $a2, $t1, 0x4
    addiu $a1, $a3, 0x7
.L800C6298:
    lw $v0, 0x0($a3)
    nop
    beq $v0, $zero, .L800C62D8
     addiu $a0, $a3, 0x4
    lbu $v0, 0x3($a2)
    lbu $v1, 0x0($a1)
    sll $v0, $v0, 3
    addu $v0, $t6, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    lwc2 $6, 0x0($a2)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, 0x0($a0)
    sb $v1, 0x0($a1)
.L800C62D8:
    addiu $t0, $t0, 0x1
    addiu $a1, $a1, 0x28
    addiu $a3, $a3, 0x28
    addiu $a2, $a2, 0xC
    sltu $v0, $t0, $t3
    bne $v0, $zero, .L800C6298
     addiu $t1, $t1, 0xC
.L800C62F4:
    srl $t3, $t7, 24
    beq $t3, $zero, .L800C6364
     addu $t0, $zero, $zero
    addiu $a2, $t1, 0x4
    addiu $a1, $a3, 0x7
.L800C6308:
    lw $v0, 0x0($a3)
    nop
    beq $v0, $zero, .L800C6348
     addiu $a0, $a3, 0x4
    lbu $v0, 0x3($a2)
    lbu $v1, 0x0($a1)
    sll $v0, $v0, 3
    addu $v0, $t6, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    lwc2 $6, 0x0($a2)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, 0x0($a0)
    sb $v1, 0x0($a1)
.L800C6348:
    addiu $t0, $t0, 0x1
    addiu $a1, $a1, 0x20
    addiu $a3, $a3, 0x20
    addiu $a2, $a2, 0xC
    sltu $v0, $t0, $t3
    bne $v0, $zero, .L800C6308
     addiu $t1, $t1, 0xC
.L800C6364:
    lw $t7, 0x8($t8)
    nop
    andi $t3, $t7, 0xFF
    beq $t3, $zero, .L800C63DC
     addu $t0, $zero, $zero
    addiu $a2, $t1, 0x4
    addiu $a1, $a3, 0x7
.L800C6380:
    lw $v0, 0x0($a3)
    nop
    beq $v0, $zero, .L800C63C0
     addiu $a0, $a3, 0x4
    lbu $v0, 0x3($a2)
    lbu $v1, 0x0($a1)
    sll $v0, $v0, 3
    addu $v0, $t6, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    lwc2 $6, 0x0($a2)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, 0x0($a0)
    sb $v1, 0x0($a1)
.L800C63C0:
    addiu $t0, $t0, 0x1
    addiu $a1, $a1, 0x14
    addiu $a3, $a3, 0x14
    addiu $a2, $a2, 0x8
    sltu $v0, $t0, $t3
    bne $v0, $zero, .L800C6380
     addiu $t1, $t1, 0x8
.L800C63DC:
    andi $v0, $t7, 0xFF00
    srl $t3, $v0, 8
    beq $t3, $zero, .L800C6450
     addu $t0, $zero, $zero
    addiu $a2, $t1, 0x4
    addiu $a1, $a3, 0x7
.L800C63F4:
    lw $v0, 0x0($a3)
    nop
    beq $v0, $zero, .L800C6434
     addiu $a0, $a3, 0x4
    lbu $v0, 0x3($a2)
    lbu $v1, 0x0($a1)
    sll $v0, $v0, 3
    addu $v0, $t6, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    lwc2 $6, 0x0($a2)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, 0x0($a0)
    sb $v1, 0x0($a1)
.L800C6434:
    addiu $t0, $t0, 0x1
    addiu $a1, $a1, 0x18
    addiu $a3, $a3, 0x18
    addiu $a2, $a2, 0x8
    sltu $v0, $t0, $t3
    bne $v0, $zero, .L800C63F4
     addiu $t1, $t1, 0x8
.L800C6450:
    srl $v0, $t7, 16
    andi $t3, $v0, 0xFF
    beq $t3, $zero, .L800C64F0
     addu $t0, $zero, $zero
    addiu $t2, $a3, 0x7
.L800C6464:
    lw $v0, 0x0($a3)
    nop
    beq $v0, $zero, .L800C64D8
     nop
    addu $t4, $t1, $zero
    lbu $t5, 0x0($t2)
    addu $v1, $zero, $zero
    addiu $a2, $a3, 0x4
    ori $a1, $zero, 0x4
    addu $a0, $t1, $zero
.L800C648C:
    lbu $v0, 0x7($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $t6, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    addu $v0, $t4, $a1
    lwc2 $6, 0x0($v0)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, 0x0($a2)
    addiu $a2, $a2, 0x8
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, 0x1
    sltiu $v0, $v1, 0x3
    bne $v0, $zero, .L800C648C
     addiu $a0, $a0, 0x4
    sb $t5, 0x0($t2)
.L800C64D8:
    addiu $t0, $t0, 0x1
    addiu $t2, $t2, 0x1C
    addiu $a3, $a3, 0x1C
    sltu $v0, $t0, $t3
    bne $v0, $zero, .L800C6464
     addiu $t1, $t1, 0x10
.L800C64F0:
    srl $t3, $t7, 24
    beq $t3, $zero, .L800C658C
     addu $t0, $zero, $zero
    addiu $t2, $a3, 0x7
.L800C6500:
    lw $v0, 0x0($a3)
    nop
    beq $v0, $zero, .L800C6574
     nop
    addu $t4, $t1, $zero
    lbu $t5, 0x0($t2)
    addu $v1, $zero, $zero
    addiu $a2, $a3, 0x4
    ori $a1, $zero, 0x4
    addu $a0, $t1, $zero
.L800C6528:
    lbu $v0, 0x7($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $t6, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    addu $v0, $t4, $a1
    lwc2 $6, 0x0($v0)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, 0x0($a2)
    addiu $a2, $a2, 0x8
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, 0x1
    sltiu $v0, $v1, 0x4
    bne $v0, $zero, .L800C6528
     addiu $a0, $a0, 0x4
    sb $t5, 0x0($t2)
.L800C6574:
    addiu $t0, $t0, 0x1
    addiu $t2, $t2, 0x24
    addiu $a3, $a3, 0x24
    sltu $v0, $t0, $t3
    bne $v0, $zero, .L800C6500
     addiu $t1, $t1, 0x14
.L800C658C:
    addiu $sp, $sp, 0x40
    jr $ra
     nop
