# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800B45B4 ModelLampLight
# WHAT IT DOES: Effect 5: lights a model from a place near it.
# HOW: Gives the geometry processor the colour everywhere and the lamp's colour as the only light, then lights each
#      part that is on, with the matrix of its bone.
# Entry: the model, ten shorts: the lamp's place in the view, how far it reaches, its colour, the colour
#        everywhere. Exit: 1.
.section .text.ModelLampLight, "ax", @progbits
.globl ModelLampLight
ModelLampLight:
    addiu $sp, $sp, -0x48
    sw $s2, 0x38($sp)
    addu $s2, $a0, $zero
    addiu $a3, $zero, -0x100
    sw $ra, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    lhu $v1, 0x18($s2)
    lw $v0, 0x1C($s2)
    lbu $a2, 0xE($a1)
    addu $t0, $v1, $v0
    lbu $v0, 0xF($a1)
    lbu $a0, 0x10($a1)
    sll $v0, $v0, 8
    or $a2, $a2, $v0
    lbu $v0, 0x11($a1)
    lw $s3, 0x20($s2)
    sll $v0, $v0, 8
    or $a0, $a0, $v0
    lbu $v0, 0x13($a1)
    lbu $v1, 0x12($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sll $t4, $a2, 4
    sll $t5, $a0, 4
    sll $t6, $v1, 4
    .word 0x48CC6800         # ctc2 $t4, $13
    .word 0x48CD7000         # ctc2 $t5, $14
    .word 0x48CE7800         # ctc2 $t6, $15
    lui $a0, 0x1F80
    ori $a0, $a0, 0x200
    lbu $v1, 0x9($a1)
    lbu $v0, 0x8($a1)
    sll $v1, $v1, 8
    and $v1, $v1, $a3
    or $v0, $v0, $v1
    sll $v0, $v0, 4
    sh $v0, 0x0($a0)
    lbu $v0, 0xB($a1)
    lbu $v1, 0xA($a1)
    sll $v0, $v0, 8
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sll $v1, $v1, 4
    lui $at, %hi(D_1F800206)
    sh $v1, %lo(D_1F800206)($at)
    lbu $v0, 0xD($a1)
    lbu $v1, 0xC($a1)
    lui $at, %hi(D_1F800202)
    sh $zero, %lo(D_1F800202)($at)
    lui $at, %hi(D_1F800208)
    sh $zero, %lo(D_1F800208)($at)
    lui $at, %hi(D_1F80020E)
    sh $zero, %lo(D_1F80020E)($at)
    lui $at, %hi(D_1F800204)
    sh $zero, %lo(D_1F800204)($at)
    lui $at, %hi(D_1F80020A)
    sh $zero, %lo(D_1F80020A)($at)
    lui $at, %hi(D_1F800210)
    sh $zero, %lo(D_1F800210)($at)
    sll $v0, $v0, 8
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sll $v1, $v1, 4
    lui $at, %hi(D_1F80020C)
    sh $v1, %lo(D_1F80020C)($at)
    lw $t4, 0x0($a0)
    lw $t5, 0x4($a0)
    .word 0x48CC8000         # ctc2 $t4, $16
    .word 0x48CD8800         # ctc2 $t5, $17
    lw $t4, 0x8($a0)
    lw $t5, 0xC($a0)
    lw $t6, 0x10($a0)
    .word 0x48CC9000         # ctc2 $t4, $18
    .word 0x48CD9800         # ctc2 $t5, $19
    .word 0x48CEA000         # ctc2 $t6, $20
    lui $at, %hi(D_1F800206)
    sh $zero, %lo(D_1F800206)($at)
    lui $at, %hi(D_1F800208)
    sh $zero, %lo(D_1F800208)($at)
    lui $at, %hi(D_1F80020A)
    sh $zero, %lo(D_1F80020A)($at)
    lui $at, %hi(D_1F80020C)
    sh $zero, %lo(D_1F80020C)($at)
    lui $at, %hi(D_1F80020E)
    sh $zero, %lo(D_1F80020E)($at)
    lui $at, %hi(D_1F800210)
    sh $zero, %lo(D_1F800210)($at)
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
    lbu $v0, 0x1($a1)
    lbu $v1, 0x0($a1)
    sll $v0, $v0, 8
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sh $v1, 0x10($sp)
    lbu $v0, 0x3($a1)
    lbu $v1, 0x2($a1)
    sll $v0, $v0, 8
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sh $v1, 0x12($sp)
    lbu $v0, 0x5($a1)
    lbu $v1, 0x4($a1)
    sll $v0, $v0, 8
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sh $v1, 0x14($sp)
    lbu $v0, 0x7($a1)
    lbu $v1, 0x6($a1)
    sll $v0, $v0, 8
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sh $v1, 0x16($sp)
    lbu $v0, 0x3($s2)
    nop
    beq $v0, $zero, .L800B4834
     addu $s1, $zero, $zero
    addu $s0, $t0, $zero
.L800B47B4:
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L800B4820
     addiu $s1, $s1, 0x1
    lbu $v0, 0x1($s0)
    nop
    sll $v0, $v0, 5
    addu $v0, $s3, $v0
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
    addu $a0, $s0, $zero
    jal ModelPartLampLight
     addiu $a1, $sp, 0x10
.L800B4820:
    lbu $v0, 0x3($s2)
    nop
    sltu $v0, $s1, $v0
    bne $v0, $zero, .L800B47B4
     addiu $s0, $s0, 0x20
.L800B4834:
    ori $v0, $zero, 0x1
    lw $ra, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine field 800B4858 ModelPartLampLight
# WHAT IT DOES: Lights the polygons of one part of a model from a lamp.
# HOW: For every point, works out the way to the lamp, its length made 4096, and how strong the light is there: it
#      falls evenly to nothing at the lamp's reach. The reach grows by one with every part, so that it is never 0.
#      Then each corner is lit along the way of its point; flat polygons take that of their first.
# Entry: the part, the lamp's place with its reach in pad; colours and the bone's matrix are in the geometry
#        processor. Exit: nothing.
.section .text.ModelPartLampLight, "ax", @progbits
.globl ModelPartLampLight
ModelPartLampLight:
    addiu $sp, $sp, -0xB0
    addu $t9, $a0, $zero
    sw $s6, 0xA0($sp)
    addu $s6, $a1, $zero
    lui $t8, 0x1F80
    ori $t8, $t8, 0x40
    sw $s7, 0xA4($sp)
    lui $s7, 0x1F80
    ori $s7, $s7, 0x20
    sw $s4, 0x98($sp)
    addu $s4, $zero, $zero
    lui $a2, %hi(D_1F800008)
    sw $s5, 0x9C($sp)
    lui $s5, %hi(D_1F800004)
    sw $ra, 0xAC($sp)
    sw $fp, 0xA8($sp)
    sw $s3, 0x94($sp)
    sw $s2, 0x90($sp)
    sw $s1, 0x8C($sp)
    sw $s0, 0x88($sp)
    sw $s7, 0x10($sp)
    lbu $fp, 0x2($t9)
    lhu $v0, 0x6($s6)
    lw $v1, 0x18($t9)
    lhu $a0, 0x2($s6)
    lhu $a1, 0x4($s6)
    addiu $v0, $v0, 0x1
    sh $v0, 0x6($s6)
    lhu $v0, 0x0($s6)
    beq $fp, $zero, .L800B4A88
     addiu $v1, $v1, 0x4
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v0, 0x18($sp)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sw $v0, 0x20($sp)
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    lui $s3, 0x1F80
    ori $s3, $s3, 0x40
    addu $a3, $v1, $zero
    sw $v0, 0x28($sp)
.L800B4904:
    lwc2 $0, 0x0($a3)
    lwc2 $1, 0x4($a3)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    swc2 $25, %lo(D_1F800000)($a2)
    swc2 $26, %lo(D_1F800004)($a2)
    swc2 $27, %lo(D_1F800008)($a2)
    lw $s2, %lo(D_1F800000)($a2)
    lw $s7, 0x18($sp)
    nop
    subu $s2, $s7, $s2
    mult $s2, $s2
    lw $s1, %lo(D_1F800004)($a2)
    lw $s7, 0x20($sp)
    mflo $v0
    subu $s1, $s7, $s1
    mult $s1, $s1
    lw $s0, %lo(D_1F800008)($a2)
    lw $s7, 0x28($sp)
    mflo $v1
    subu $s0, $s7, $s0
    mult $s0, $s0
    sw $a2, 0x78($sp)
    sw $a3, 0x84($sp)
    sw $t8, 0x7C($sp)
    sw $t9, 0x80($sp)
    addu $v0, $v0, $v1
    mflo $a0
    jal SquareRoot0
     addu $a0, $v0, $a0
    addiu $v0, $v0, 0x2
    sll $s2, $s2, 12
    div $zero, $s2, $v0
    bne $v0, $zero, .L800B4998
     nop
    break 7
.L800B4998:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800B49B0
     lui $at, 0x8000
    bne $s2, $at, .L800B49B0
     nop
    break 6
.L800B49B0:
    mflo $s2
    sll $s1, $s1, 12
    div $zero, $s1, $v0
    bne $v0, $zero, .L800B49C8
     nop
    break 7
.L800B49C8:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800B49E0
     lui $at, 0x8000
    bne $s1, $at, .L800B49E0
     nop
    break 6
.L800B49E0:
    mflo $s1
    sll $s0, $s0, 12
    div $zero, $s0, $v0
    bne $v0, $zero, .L800B49F8
     nop
    break 7
.L800B49F8:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800B4A10
     lui $at, 0x8000
    bne $s0, $at, .L800B4A10
     nop
    break 6
.L800B4A10:
    mflo $s0
    sh $s2, 0x0($s3)
    sh $s1, 0x2($s3)
    sh $s0, 0x4($s3)
    lh $v1, 0x6($s6)
    lw $a2, 0x78($sp)
    lw $a3, 0x84($sp)
    lw $t8, 0x7C($sp)
    lw $t9, 0x80($sp)
    subu $v0, $v1, $v0
    bgez $v0, .L800B4A44
     addiu $a3, $a3, 0x8
    addu $v0, $zero, $zero
.L800B4A44:
    sll $v0, $v0, 12
    div $zero, $v0, $v1
    bne $v1, $zero, .L800B4A58
     nop
    break 7
.L800B4A58:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800B4A70
     lui $at, 0x8000
    bne $v0, $at, .L800B4A70
     nop
    break 6
.L800B4A70:
    mflo $v0
    addiu $s4, $s4, 0x1
    sh $v0, 0x6($s3)
    sltu $v0, $s4, $fp
    bne $v0, $zero, .L800B4904
     addiu $s3, $s3, 0x8
.L800B4A88:
    lw $s7, 0x10($sp)
    .word 0x484C0000         # cfc2 $t4, $0
    .word 0x484D0800         # cfc2 $t5, $1
    sw $t4, 0x0($s7)
    sw $t5, 0x4($s7)
    .word 0x484C1000         # cfc2 $t4, $2
    .word 0x484D1800         # cfc2 $t5, $3
    .word 0x484E2000         # cfc2 $t6, $4
    sw $t4, 0x8($s7)
    sw $t5, 0xC($s7)
    sw $t6, 0x10($s7)
    .word 0x484C2800         # cfc2 $t4, $5
    .word 0x484D3000         # cfc2 $t5, $6
    .word 0x484E3800         # cfc2 $t6, $7
    sw $t4, 0x14($s7)
    sw $t5, 0x18($s7)
    sw $t6, 0x1C($s7)
    lw $a0, 0x10($sp)
    lui $a1, 0x1F80
    sw $t8, 0x7C($sp)
    jal TransposeMatrix
     sw $t9, 0x80($sp)
    lui $s7, %hi(D_1F80001C)
    lw $t4, %lo(D_1F800000)($s7)
    lw $t5, %lo(D_1F800004)($s7)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, %lo(D_1F800008)($s7)
    lw $t5, %lo(D_1F80000C)($s7)
    lw $t6, %lo(D_1F800010)($s7)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, %lo(D_1F800014)($s7)
    lw $t5, %lo(D_1F800018)($s7)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, %lo(D_1F80001C)($s7)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lw $t9, 0x80($sp)
    lui $a0, %hi(model_buffer)
    lbu $a0, %lo(model_buffer)($a0)
    lw $t8, 0x7C($sp)
    lhu $v0, 0xE($t9)
    lw $v1, 0x18($t9)
    lw $a2, 0x1C($t9)
    beq $a0, $zero, .L800B4B54
     addu $a3, $v0, $v1
    lhu $v0, 0x16($t9)
    nop
    addu $a2, $a2, $v0
.L800B4B54:
    lw $s2, 0x4($t9)
    nop
    andi $fp, $s2, 0xFF
    beq $fp, $zero, .L800B4CC0
     addu $s4, $zero, $zero
    addiu $t7, $a2, 0x7
.L800B4B6C:
    lw $v0, 0x0($a2)
    nop
    beq $v0, $zero, .L800B4CA8
     nop
    addu $s0, $a3, $zero
    lbu $s1, 0x0($t7)
    addu $a1, $zero, $zero
    addiu $t3, $a2, 0x4
    ori $t2, $zero, 0x4
    addu $t1, $a3, $zero
    addu $t0, $a3, $zero
.L800B4B98:
    lbu $a0, 0x0($t0)
    nop
    sll $a0, $a0, 3
    addu $a0, $t8, $a0
    lhu $v0, 0x6($a0)
    lh $v1, 0x0($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800000)($s5)
    lhu $v1, 0x2($a0)
    lhu $v0, 0x6($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800002)($s5)
    lhu $v1, 0x4($a0)
    lhu $v0, 0x6($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800004)($s5)
    lwc2 $0, %lo(D_1F800000)($s5)
    lwc2 $1, %lo(D_1F800004)($s5)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, %lo(D_1F800000)($s5)
    sh $t5, %lo(D_1F800002)($s5)
    sh $t6, %lo(D_1F800004)($s5)
    lw $t4, %lo(D_1F800000)($s5)
    lw $t5, %lo(D_1F800004)($s5)
    .word 0x48CC4000         # ctc2 $t4, $8
    .word 0x48CD4800         # ctc2 $t5, $9
    lbu $v0, 0x7($t1)
    lui $s7, %hi(model_normals)
    addiu $s7, $s7, %lo(model_normals)
    sll $v0, $v0, 3
    addu $v0, $s7, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    addu $v0, $s0, $t2
    lwc2 $6, 0x0($v0)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, 0x0($t3)
    addiu $t3, $t3, 0xC
    addiu $t2, $t2, 0x4
    addiu $t1, $t1, 0x4
    addiu $a1, $a1, 0x1
    sltiu $v0, $a1, 0x4
    bne $v0, $zero, .L800B4B98
     addiu $t0, $t0, 0x1
    sb $s1, 0x0($t7)
.L800B4CA8:
    addiu $s4, $s4, 0x1
    addiu $t7, $t7, 0x34
    addiu $a2, $a2, 0x34
    sltu $v0, $s4, $fp
    bne $v0, $zero, .L800B4B6C
     addiu $a3, $a3, 0x18
.L800B4CC0:
    andi $v0, $s2, 0xFF00
    srl $fp, $v0, 8
    beq $fp, $zero, .L800B4E28
     addu $s4, $zero, $zero
    addiu $t7, $a2, 0x7
.L800B4CD4:
    lw $v0, 0x0($a2)
    nop
    beq $v0, $zero, .L800B4E10
     nop
    addu $s0, $a3, $zero
    lbu $s1, 0x0($t7)
    addu $a1, $zero, $zero
    addiu $t3, $a2, 0x4
    ori $t2, $zero, 0x4
    addu $t1, $a3, $zero
    addu $t0, $a3, $zero
.L800B4D00:
    lbu $a0, 0x0($t0)
    nop
    sll $a0, $a0, 3
    addu $a0, $t8, $a0
    lhu $v0, 0x6($a0)
    lh $v1, 0x0($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800000)($s5)
    lhu $v1, 0x2($a0)
    lhu $v0, 0x6($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800002)($s5)
    lhu $v1, 0x4($a0)
    lhu $v0, 0x6($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800004)($s5)
    lwc2 $0, %lo(D_1F800000)($s5)
    lwc2 $1, %lo(D_1F800004)($s5)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, %lo(D_1F800000)($s5)
    sh $t5, %lo(D_1F800002)($s5)
    sh $t6, %lo(D_1F800004)($s5)
    lw $t4, %lo(D_1F800000)($s5)
    lw $t5, %lo(D_1F800004)($s5)
    .word 0x48CC4000         # ctc2 $t4, $8
    .word 0x48CD4800         # ctc2 $t5, $9
    lbu $v0, 0x7($t1)
    lui $s7, %hi(model_normals)
    addiu $s7, $s7, %lo(model_normals)
    sll $v0, $v0, 3
    addu $v0, $s7, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    addu $v0, $s0, $t2
    lwc2 $6, 0x0($v0)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, 0x0($t3)
    addiu $t3, $t3, 0xC
    addiu $t2, $t2, 0x4
    addiu $t1, $t1, 0x4
    addiu $a1, $a1, 0x1
    sltiu $v0, $a1, 0x3
    bne $v0, $zero, .L800B4D00
     addiu $t0, $t0, 0x1
    sb $s1, 0x0($t7)
.L800B4E10:
    addiu $s4, $s4, 0x1
    addiu $t7, $t7, 0x28
    addiu $a2, $a2, 0x28
    sltu $v0, $s4, $fp
    bne $v0, $zero, .L800B4CD4
     addiu $a3, $a3, 0x14
.L800B4E28:
    srl $v0, $s2, 16
    andi $fp, $v0, 0xFF
    beq $fp, $zero, .L800B4F64
     addu $s4, $zero, $zero
    addiu $t1, $a3, 0x4
    addiu $t0, $a2, 0x7
.L800B4E40:
    lw $v0, 0x0($a2)
    nop
    beq $v0, $zero, .L800B4F48
     nop
    lbu $a0, 0x0($a3)
    nop
    sll $a0, $a0, 3
    addu $a0, $t8, $a0
    lhu $v0, 0x6($a0)
    lh $v1, 0x0($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    lbu $a1, 0x0($t0)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800000)($s5)
    lhu $v1, 0x2($a0)
    lhu $v0, 0x6($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800002)($s5)
    lhu $v1, 0x4($a0)
    lhu $v0, 0x6($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    addiu $v1, $a2, 0x4
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800004)($s5)
    lwc2 $0, %lo(D_1F800000)($s5)
    lwc2 $1, %lo(D_1F800004)($s5)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, %lo(D_1F800000)($s5)
    sh $t5, %lo(D_1F800002)($s5)
    sh $t6, %lo(D_1F800004)($s5)
    lw $t4, %lo(D_1F800000)($s5)
    lw $t5, %lo(D_1F800004)($s5)
    .word 0x48CC4000         # ctc2 $t4, $8
    .word 0x48CD4800         # ctc2 $t5, $9
    lbu $v0, 0x3($t1)
    lui $s7, %hi(model_normals)
    addiu $s7, $s7, %lo(model_normals)
    sll $v0, $v0, 3
    addu $v0, $s7, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    lwc2 $6, 0x0($t1)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, 0x0($v1)
    sb $a1, 0x0($t0)
.L800B4F48:
    addiu $s4, $s4, 0x1
    addiu $t0, $t0, 0x28
    addiu $a2, $a2, 0x28
    addiu $t1, $t1, 0xC
    sltu $v0, $s4, $fp
    bne $v0, $zero, .L800B4E40
     addiu $a3, $a3, 0xC
.L800B4F64:
    srl $fp, $s2, 24
    beq $fp, $zero, .L800B509C
     addu $s4, $zero, $zero
    addiu $t1, $a3, 0x4
    addiu $t0, $a2, 0x7
.L800B4F78:
    lw $v0, 0x0($a2)
    nop
    beq $v0, $zero, .L800B5080
     nop
    lbu $a0, 0x0($a3)
    nop
    sll $a0, $a0, 3
    addu $a0, $t8, $a0
    lhu $v0, 0x6($a0)
    lh $v1, 0x0($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    lbu $a1, 0x0($t0)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800000)($s5)
    lhu $v1, 0x2($a0)
    lhu $v0, 0x6($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800002)($s5)
    lhu $v1, 0x4($a0)
    lhu $v0, 0x6($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    addiu $v1, $a2, 0x4
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800004)($s5)
    lwc2 $0, %lo(D_1F800000)($s5)
    lwc2 $1, %lo(D_1F800004)($s5)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, %lo(D_1F800000)($s5)
    sh $t5, %lo(D_1F800002)($s5)
    sh $t6, %lo(D_1F800004)($s5)
    lw $t4, %lo(D_1F800000)($s5)
    lw $t5, %lo(D_1F800004)($s5)
    .word 0x48CC4000         # ctc2 $t4, $8
    .word 0x48CD4800         # ctc2 $t5, $9
    lbu $v0, 0x3($t1)
    lui $s7, %hi(model_normals)
    addiu $s7, $s7, %lo(model_normals)
    sll $v0, $v0, 3
    addu $v0, $s7, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    lwc2 $6, 0x0($t1)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, 0x0($v1)
    sb $a1, 0x0($t0)
.L800B5080:
    addiu $s4, $s4, 0x1
    addiu $t0, $t0, 0x20
    addiu $a2, $a2, 0x20
    addiu $t1, $t1, 0xC
    sltu $v0, $s4, $fp
    bne $v0, $zero, .L800B4F78
     addiu $a3, $a3, 0xC
.L800B509C:
    lw $s2, 0x8($t9)
    nop
    andi $fp, $s2, 0xFF
    beq $fp, $zero, .L800B51DC
     addu $s4, $zero, $zero
    addiu $t1, $a3, 0x4
    addiu $t0, $a2, 0x7
.L800B50B8:
    lw $v0, 0x0($a2)
    nop
    beq $v0, $zero, .L800B51C0
     nop
    lbu $a0, 0x0($a3)
    nop
    sll $a0, $a0, 3
    addu $a0, $t8, $a0
    lhu $v0, 0x6($a0)
    lh $v1, 0x0($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    lbu $a1, 0x0($t0)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800000)($s5)
    lhu $v1, 0x2($a0)
    lhu $v0, 0x6($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800002)($s5)
    lhu $v1, 0x4($a0)
    lhu $v0, 0x6($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    addiu $v1, $a2, 0x4
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800004)($s5)
    lwc2 $0, %lo(D_1F800000)($s5)
    lwc2 $1, %lo(D_1F800004)($s5)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, %lo(D_1F800000)($s5)
    sh $t5, %lo(D_1F800002)($s5)
    sh $t6, %lo(D_1F800004)($s5)
    lw $t4, %lo(D_1F800000)($s5)
    lw $t5, %lo(D_1F800004)($s5)
    .word 0x48CC4000         # ctc2 $t4, $8
    .word 0x48CD4800         # ctc2 $t5, $9
    lbu $v0, 0x3($t1)
    lui $s7, %hi(model_normals)
    addiu $s7, $s7, %lo(model_normals)
    sll $v0, $v0, 3
    addu $v0, $s7, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    lwc2 $6, 0x0($t1)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, 0x0($v1)
    sb $a1, 0x0($t0)
.L800B51C0:
    addiu $s4, $s4, 0x1
    addiu $t0, $t0, 0x14
    addiu $a2, $a2, 0x14
    addiu $t1, $t1, 0x8
    sltu $v0, $s4, $fp
    bne $v0, $zero, .L800B50B8
     addiu $a3, $a3, 0x8
.L800B51DC:
    andi $v0, $s2, 0xFF00
    srl $fp, $v0, 8
    beq $fp, $zero, .L800B5318
     addu $s4, $zero, $zero
    addiu $t1, $a3, 0x4
    addiu $t0, $a2, 0x7
.L800B51F4:
    lw $v0, 0x0($a2)
    nop
    beq $v0, $zero, .L800B52FC
     nop
    lbu $a0, 0x0($a3)
    nop
    sll $a0, $a0, 3
    addu $a0, $t8, $a0
    lhu $v0, 0x6($a0)
    lh $v1, 0x0($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    lbu $a1, 0x0($t0)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800000)($s5)
    lhu $v1, 0x2($a0)
    lhu $v0, 0x6($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800002)($s5)
    lhu $v1, 0x4($a0)
    lhu $v0, 0x6($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    addiu $v1, $a2, 0x4
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800004)($s5)
    lwc2 $0, %lo(D_1F800000)($s5)
    lwc2 $1, %lo(D_1F800004)($s5)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, %lo(D_1F800000)($s5)
    sh $t5, %lo(D_1F800002)($s5)
    sh $t6, %lo(D_1F800004)($s5)
    lw $t4, %lo(D_1F800000)($s5)
    lw $t5, %lo(D_1F800004)($s5)
    .word 0x48CC4000         # ctc2 $t4, $8
    .word 0x48CD4800         # ctc2 $t5, $9
    lbu $v0, 0x3($t1)
    lui $s7, %hi(model_normals)
    addiu $s7, $s7, %lo(model_normals)
    sll $v0, $v0, 3
    addu $v0, $s7, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    lwc2 $6, 0x0($t1)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, 0x0($v1)
    sb $a1, 0x0($t0)
.L800B52FC:
    addiu $s4, $s4, 0x1
    addiu $t0, $t0, 0x18
    addiu $a2, $a2, 0x18
    addiu $t1, $t1, 0x8
    sltu $v0, $s4, $fp
    bne $v0, $zero, .L800B51F4
     addiu $a3, $a3, 0x8
.L800B5318:
    srl $v0, $s2, 16
    andi $fp, $v0, 0xFF
    beq $fp, $zero, .L800B5480
     addu $s4, $zero, $zero
    addiu $t7, $a2, 0x7
.L800B532C:
    lw $v0, 0x0($a2)
    nop
    beq $v0, $zero, .L800B5468
     nop
    addu $s0, $a3, $zero
    lbu $s1, 0x0($t7)
    addu $a1, $zero, $zero
    addiu $t3, $a2, 0x4
    ori $t2, $zero, 0x4
    addu $t1, $a3, $zero
    addu $t0, $a3, $zero
.L800B5358:
    lbu $a0, 0x0($t0)
    nop
    sll $a0, $a0, 3
    addu $a0, $t8, $a0
    lhu $v0, 0x6($a0)
    lh $v1, 0x0($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800000)($s5)
    lhu $v1, 0x2($a0)
    lhu $v0, 0x6($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800002)($s5)
    lhu $v1, 0x4($a0)
    lhu $v0, 0x6($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800004)($s5)
    lwc2 $0, %lo(D_1F800000)($s5)
    lwc2 $1, %lo(D_1F800004)($s5)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, %lo(D_1F800000)($s5)
    sh $t5, %lo(D_1F800002)($s5)
    sh $t6, %lo(D_1F800004)($s5)
    lw $t4, %lo(D_1F800000)($s5)
    lw $t5, %lo(D_1F800004)($s5)
    .word 0x48CC4000         # ctc2 $t4, $8
    .word 0x48CD4800         # ctc2 $t5, $9
    lbu $v0, 0x7($t1)
    lui $s7, %hi(model_normals)
    addiu $s7, $s7, %lo(model_normals)
    sll $v0, $v0, 3
    addu $v0, $s7, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    addu $v0, $s0, $t2
    lwc2 $6, 0x0($v0)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, 0x0($t3)
    addiu $t3, $t3, 0x8
    addiu $t2, $t2, 0x4
    addiu $t1, $t1, 0x4
    addiu $a1, $a1, 0x1
    sltiu $v0, $a1, 0x3
    bne $v0, $zero, .L800B5358
     addiu $t0, $t0, 0x1
    sb $s1, 0x0($t7)
.L800B5468:
    addiu $s4, $s4, 0x1
    addiu $t7, $t7, 0x1C
    addiu $a2, $a2, 0x1C
    sltu $v0, $s4, $fp
    bne $v0, $zero, .L800B532C
     addiu $a3, $a3, 0x10
.L800B5480:
    srl $fp, $s2, 24
    beq $fp, $zero, .L800B55E4
     addu $s4, $zero, $zero
    addiu $t7, $a2, 0x7
.L800B5490:
    lw $v0, 0x0($a2)
    nop
    beq $v0, $zero, .L800B55CC
     nop
    addu $s0, $a3, $zero
    lbu $s1, 0x0($t7)
    addu $a1, $zero, $zero
    addiu $t3, $a2, 0x4
    ori $t2, $zero, 0x4
    addu $t1, $a3, $zero
    addu $t0, $a3, $zero
.L800B54BC:
    lbu $a0, 0x0($t0)
    nop
    sll $a0, $a0, 3
    addu $a0, $t8, $a0
    lhu $v0, 0x6($a0)
    lh $v1, 0x0($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800000)($s5)
    lhu $v1, 0x2($a0)
    lhu $v0, 0x6($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800002)($s5)
    lhu $v1, 0x4($a0)
    lhu $v0, 0x6($a0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800004)($s5)
    lwc2 $0, %lo(D_1F800000)($s5)
    lwc2 $1, %lo(D_1F800004)($s5)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, %lo(D_1F800000)($s5)
    sh $t5, %lo(D_1F800002)($s5)
    sh $t6, %lo(D_1F800004)($s5)
    lw $t4, %lo(D_1F800000)($s5)
    lw $t5, %lo(D_1F800004)($s5)
    .word 0x48CC4000         # ctc2 $t4, $8
    .word 0x48CD4800         # ctc2 $t5, $9
    lbu $v0, 0x7($t1)
    lui $s7, %hi(model_normals)
    addiu $s7, $s7, %lo(model_normals)
    sll $v0, $v0, 3
    addu $v0, $s7, $v0
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    addu $v0, $s0, $t2
    lwc2 $6, 0x0($v0)
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, 0x0($t3)
    addiu $t3, $t3, 0x8
    addiu $t2, $t2, 0x4
    addiu $t1, $t1, 0x4
    addiu $a1, $a1, 0x1
    sltiu $v0, $a1, 0x4
    bne $v0, $zero, .L800B54BC
     addiu $t0, $t0, 0x1
    sb $s1, 0x0($t7)
.L800B55CC:
    addiu $s4, $s4, 0x1
    addiu $t7, $t7, 0x24
    addiu $a2, $a2, 0x24
    sltu $v0, $s4, $fp
    bne $v0, $zero, .L800B5490
     addiu $a3, $a3, 0x14
.L800B55E4:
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
