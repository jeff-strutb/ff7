# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800B86D8 ModelMixByDepth
# WHAT IT DOES: Effect 11: mixes colours into a model by how deep its points lie along an axis.
# HOW: Set up, it keeps two colours with their distances; distances along the view's depth change their sign. Then
#      every call works out for each part the matrix of its bone, in the view or in the field, and hands on only the
#      row of the axis it measures along, with the near distance taken off.
# Entry: the model, the effect's bytes: 0 and the model's number, then the near colour and its distance and the far
#        colour and its distance as eight shorts, and a byte of MIX_ bits; or 1 and the number. The first matrix of
#        the model holds the view. Exit: 1 when it is set up, 0 while it runs.
.section .text.ModelMixByDepth, "ax", @progbits
.globl ModelMixByDepth
ModelMixByDepth:
    addiu $sp, $sp, -0x68
    sw $s2, 0x50($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    lbu $v0, 0x1($a1)
    lbu $a0, 0x0($a1)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(D_800DFE3C)
    addiu $v0, $v0, %lo(D_800DFE3C)
    beq $a0, $zero, .L800B8734
     addu $t2, $v1, $v0
    ori $v0, $zero, 0x1
    beq $a0, $v0, .L800B8810
     nop
    j .L800B8CC8
     nop
.L800B8734:
    lbu $v0, 0x3($a1)
    lbu $v1, 0x2($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x0($t2)
    lbu $v0, 0x5($a1)
    lbu $v1, 0x4($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x2($t2)
    lbu $v0, 0x7($a1)
    lbu $v1, 0x6($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x4($t2)
    lbu $v0, 0x9($a1)
    lbu $v1, 0x8($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x6($t2)
    lbu $v0, 0xB($a1)
    lbu $v1, 0xA($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x8($t2)
    lbu $v0, 0xD($a1)
    lbu $v1, 0xC($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0xA($t2)
    lbu $v0, 0xF($a1)
    lbu $v1, 0xE($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0xC($t2)
    lbu $v0, 0x11($a1)
    lbu $v1, 0x10($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0xE($t2)
    lbu $v0, 0x12($a1)
    nop
    sb $v0, 0x10($t2)
    lhu $v0, 0x10($t2)
    ori $v1, $zero, 0x18
    andi $v0, $v0, 0x18
    bne $v0, $v1, .L800B8CC8
     ori $v0, $zero, 0x1
    lhu $v0, 0x6($t2)
    lhu $v1, 0xE($t2)
    subu $v0, $zero, $v0
    subu $v1, $zero, $v1
    sh $v0, 0x6($t2)
    j .L800B8CC4
     sh $v1, 0xE($t2)
.L800B8810:
    lhu $a0, 0x6($t2)
    lhu $t1, 0x0($t2)
    lbu $s5, 0x3($s2)
    lhu $v0, 0x2($t2)
    lhu $v1, 0x4($t2)
    lhu $a1, 0x8($t2)
    lhu $a2, 0xA($t2)
    lhu $a3, 0xC($t2)
    lhu $t0, 0xE($t2)
    lui $at, %hi(D_1F8003F6)
    sh $a0, %lo(D_1F8003F6)($at)
    lhu $a0, 0x18($s2)
    lui $at, %hi(D_1F8003F2)
    sh $v0, %lo(D_1F8003F2)($at)
    lw $v0, 0x1C($s2)
    lui $at, %hi(D_1F8003F0)
    sh $t1, %lo(D_1F8003F0)($at)
    lui $at, %hi(D_1F8003F4)
    sh $v1, %lo(D_1F8003F4)($at)
    lui $at, %hi(D_1F8003F8)
    sh $a1, %lo(D_1F8003F8)($at)
    lui $at, %hi(D_1F8003FA)
    sh $a2, %lo(D_1F8003FA)($at)
    lui $at, %hi(D_1F8003FC)
    sh $a3, %lo(D_1F8003FC)($at)
    lui $at, %hi(D_1F8003FE)
    sh $t0, %lo(D_1F8003FE)($at)
    lbu $v1, 0x10($t2)
    nop
    lui $at, %hi(D_1F8003EC)
    sw $v1, %lo(D_1F8003EC)($at)
    beq $s5, $zero, .L800B8CBC
     addu $s4, $a0, $v0
    lui $s0, %hi(D_1F80001C)
    addiu $s3, $sp, 0x10
    addu $s1, $s4, $zero
.L800B88A0:
    lui $v0, %hi(D_1F8003EC)
    lw $v0, %lo(D_1F8003EC)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800B8A58
     nop
    lw $t7, 0x20($s2)
    nop
    lw $t4, 0x0($t7)
    lw $t5, 0x4($t7)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($t7)
    lw $t5, 0xC($t7)
    lw $t6, 0x10($t7)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lbu $v0, 0x1($s1)
    lw $v1, 0x20($s2)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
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
    sh $t4, %lo(D_1F800000)($s0)
    sh $t5, %lo(D_1F800006)($s0)
    sh $t6, %lo(D_1F80000C)($s0)
    lbu $v0, 0x1($s1)
    lw $v1, 0x20($s2)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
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
    lui $t8, 0x1F80
    ori $t8, $t8, 0x2
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($t8)
    sh $t5, 0x6($t8)
    sh $t6, 0xC($t8)
    lbu $v0, 0x1($s1)
    lw $v1, 0x20($s2)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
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
    lui $t3, 0x1F80
    ori $t3, $t3, 0x4
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($t3)
    sh $t5, 0x6($t3)
    sh $t6, 0xC($t3)
    lw $t7, 0x20($s2)
    nop
    lw $t4, 0x14($t7)
    lw $t5, 0x18($t7)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($t7)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lbu $v0, 0x1($s1)
    lw $v1, 0x20($s2)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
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
    lui $t8, 0x1F80
    ori $t8, $t8, 0x14
    swc2 $9, 0x0($t8)
    swc2 $10, 0x4($t8)
    swc2 $11, 0x8($t8)
    j .L800B8AE4
     nop
.L800B8A58:
    lbu $v1, 0x1($s1)
    lw $v0, 0x20($s2)
    sll $v1, $v1, 5
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    nop
    sw $v0, %lo(D_1F800000)($s0)
    lw $v0, 0x4($v1)
    nop
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lw $v0, 0x8($v1)
    nop
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lw $v0, 0xC($v1)
    nop
    lui $at, %hi(D_1F80000C)
    sw $v0, %lo(D_1F80000C)($at)
    lw $v0, 0x10($v1)
    nop
    lui $at, %hi(D_1F800010)
    sw $v0, %lo(D_1F800010)($at)
    lw $v0, 0x14($v1)
    nop
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    lw $v0, 0x18($v1)
    nop
    lui $at, %hi(D_1F800018)
    sw $v0, %lo(D_1F800018)($at)
    lw $v0, 0x1C($v1)
    nop
    lui $at, %hi(D_1F80001C)
    sw $v0, %lo(D_1F80001C)($at)
.L800B8AE4:
    lui $a0, %hi(D_1F8003EC)
    lw $a0, %lo(D_1F8003EC)($a0)
    ori $v0, $zero, 0x4
    andi $v1, $a0, 0xC
    beq $v1, $v0, .L800B8B70
     sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L800B8B14
     nop
    beq $v1, $zero, .L800B8B28
     nop
    j .L800B8C9C
     nop
.L800B8B14:
    ori $v0, $zero, 0x8
    beq $v1, $v0, .L800B8C0C
     andi $v0, $a0, 0x10
    j .L800B8C9C
     nop
.L800B8B28:
    lhu $v1, %lo(D_1F800000)($s0)
    lhu $a0, %lo(D_1F800002)($s0)
    lui $a2, %hi(D_1F8003F6)
    lh $a2, %lo(D_1F8003F6)($a2)
    lw $v0, %lo(D_1F800014)($s0)
    lhu $a1, %lo(D_1F800004)($s0)
    subu $v0, $v0, $a2
    sh $v1, 0x10($sp)
    sh $a0, 0x12($sp)
    sh $a1, 0x14($sp)
    sw $v0, %lo(D_1F800014)($s0)
    lwc2 $0, 0x0($s3)
    lwc2 $1, 0x4($s3)
    .word 0x48C22800         # ctc2 $v0, $5
    .word 0x48C23000         # ctc2 $v0, $6
    .word 0x48C23800         # ctc2 $v0, $7
    j .L800B8C9C
     nop
.L800B8B70:
    andi $v0, $a0, 0x10
    bne $v0, $zero, .L800B8B90
     nop
    lui $v1, %hi(D_1F8003F6)
    lh $v1, %lo(D_1F8003F6)($v1)
    lw $v0, %lo(D_1F800018)($s0)
    j .L800B8BC8
     subu $v0, $v0, $v1
.L800B8B90:
    lhu $v0, %lo(D_1F800006)($s0)
    lhu $v1, %lo(D_1F80000A)($s0)
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F800006)($s0)
    lhu $v0, %lo(D_1F800008)($s0)
    subu $v1, $zero, $v1
    sh $v1, %lo(D_1F80000A)($s0)
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F800008)($s0)
    lw $v0, %lo(D_1F800018)($s0)
    lui $v1, %hi(D_1F8003F6)
    lh $v1, %lo(D_1F8003F6)($v1)
    subu $v0, $zero, $v0
    subu $v0, $v0, $v1
.L800B8BC8:
    sw $v0, %lo(D_1F800018)($s0)
    lhu $v0, %lo(D_1F800006)($s0)
    lhu $v1, %lo(D_1F800008)($s0)
    lhu $a0, %lo(D_1F80000A)($s0)
    sh $v0, 0x10($sp)
    sh $v1, 0x12($sp)
    sh $a0, 0x14($sp)
    lwc2 $0, 0x0($s3)
    lwc2 $1, 0x4($s3)
    lw $t3, %lo(D_1F800018)($s0)
    lw $t7, %lo(D_1F800018)($s0)
    lw $t8, %lo(D_1F800018)($s0)
    .word 0x48CB2800         # ctc2 $t3, $5
    .word 0x48CF3000         # ctc2 $t7, $6
    .word 0x48D83800         # ctc2 $t8, $7
    j .L800B8C9C
     nop
.L800B8C0C:
    bne $v0, $zero, .L800B8C28
     nop
    lui $v1, %hi(D_1F8003F6)
    lh $v1, %lo(D_1F8003F6)($v1)
    lw $v0, %lo(D_1F80001C)($s0)
    j .L800B8C60
     subu $v0, $v0, $v1
.L800B8C28:
    lhu $v0, %lo(D_1F80000C)($s0)
    lhu $v1, %lo(D_1F800010)($s0)
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F80000C)($s0)
    lhu $v0, %lo(D_1F80000E)($s0)
    subu $v1, $zero, $v1
    sh $v1, %lo(D_1F800010)($s0)
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F80000E)($s0)
    lw $v0, %lo(D_1F80001C)($s0)
    lui $v1, %hi(D_1F8003F6)
    lh $v1, %lo(D_1F8003F6)($v1)
    subu $v0, $zero, $v0
    subu $v0, $v0, $v1
.L800B8C60:
    sw $v0, %lo(D_1F80001C)($s0)
    lhu $v0, %lo(D_1F80000C)($s0)
    lhu $v1, %lo(D_1F80000E)($s0)
    lhu $a0, %lo(D_1F800010)($s0)
    sh $v0, 0x10($sp)
    sh $v1, 0x12($sp)
    sh $a0, 0x14($sp)
    lwc2 $0, 0x0($s3)
    lwc2 $1, 0x4($s3)
    lw $t3, %lo(D_1F80001C)($s0)
    lw $t7, %lo(D_1F80001C)($s0)
    lw $t8, %lo(D_1F80001C)($s0)
    .word 0x48CB2800         # ctc2 $t3, $5
    .word 0x48CF3000         # ctc2 $t7, $6
    .word 0x48D83800         # ctc2 $t8, $7
.L800B8C9C:
    jal ModelPartMixByDepth
     addu $a0, $s1, $zero
    addiu $s1, $s1, 0x20
    sll $v0, $s5, 5
    addu $v0, $v0, $s4
    sltu $v0, $s1, $v0
    bne $v0, $zero, .L800B88A0
     nop
.L800B8CBC:
    j .L800B8CC8
     addu $v0, $zero, $zero
.L800B8CC4:
    ori $v0, $zero, 0x1
.L800B8CC8:
    lw $ra, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine field 800B8CF0 ModelPartMixByDepth
# WHAT IT DOES: Colours the polygons of one part of a model by how deep their points lie.
# HOW: Works out the distance of every point, three at a time, and keeps in fast RAM whether it lies before the near
#      end and how far on the way to the far end. Corners of polygons with shades get their own colour, and before the
#      near end the colour mixed from the two ends added to it. Polygons of one colour take a count of their points
#      where the distance belongs. Polygons that are not in the picture are left out.
# Entry: the part; the row of the bone's matrix is the first vector of the geometry processor, its place less the
#        near distance the translation, and the two ends are in fast RAM. Exit: nothing.
.section .text.ModelPartMixByDepth, "ax", @progbits
.globl ModelPartMixByDepth
ModelPartMixByDepth:
    addiu $sp, $sp, -0x70
    sw $s5, 0x64($sp)
    addu $s5, $a0, $zero
    lui $v0, 0xAAAA
    ori $v0, $v0, 0xAAAB
    sw $s7, 0x6C($sp)
    sw $s6, 0x68($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    lbu $t9, 0x2($s5)
    addu $t8, $zero, $zero
    multu $t9, $v0
    lui $s0, 0x1F80
    lui $s7, %hi(D_1F8003F6)
    lhu $s7, %lo(D_1F8003F6)($s7)
    lui $v1, %hi(D_1F8003FE)
    lhu $v1, %lo(D_1F8003FE)($v1)
    lw $v0, 0x18($s5)
    subu $v1, $v1, $s7
    lw $t4, 0x4($v0)
    lw $t5, 0x8($v0)
    lw $t6, 0xC($v0)
    lw $t7, 0x10($v0)
    addiu $t0, $v0, 0x4
    mfhi $v0
    srl $a0, $v0, 1
    beq $a0, $zero, .L800B8EDC
     sh $v1, 0x48($sp)
    sll $v0, $v1, 16
    sra $a3, $v0, 16
    addu $t1, $a0, $zero
.L800B8D78:
    sll $a1, $t8, 1
    addu $a1, $a1, $t8
    .word 0x48CC0000         # ctc2 $t4, $0
    andi $t5, $t5, 0xFFFF
    sll $t4, $t6, 16
    or $t5, $t5, $t4
    .word 0x48CD0800         # ctc2 $t5, $1
    srl $t5, $t6, 16
    andi $t4, $t7, 0xFFFF
    sll $t4, $t4, 16
    or $t6, $t5, $t4
    .word 0x48CE1000         # ctc2 $t6, $2
    sll $a0, $a1, 3
    addu $v0, $t0, $a0
    lw $t4, 0x10($v0)
    lw $t5, 0x14($v0)
    .word 0x48CC1800         # ctc2 $t4, $3
    .word 0x48CD2000         # ctc2 $t5, $4
    lw $t6, 0x8($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $a0, 0x18
    addu $v0, $t0, $v0
    lw $t4, 0x0($v0)
    lw $t5, 0x4($v0)
    lw $t6, 0x8($v0)
    lw $t7, 0xC($v0)
    mfc2 $a2, $25
    nop
    sll $v1, $a2, 12
    div $zero, $v1, $a3
    bne $a3, $zero, .L800B8E04
     nop
    break 7
.L800B8E04:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L800B8E1C
     lui $at, 0x8000
    bne $v1, $at, .L800B8E1C
     nop
    break 6
.L800B8E1C:
    mflo $v1
    addiu $a1, $a1, 0x1
    addu $a0, $a0, $s0
    srl $v0, $a2, 31
    sw $v0, 0x0($a0)
    sw $v1, 0x4($a0)
    mfc2 $a2, $26
    nop
    sll $a0, $a2, 12
    div $zero, $a0, $a3
    bne $a3, $zero, .L800B8E50
     nop
    break 7
.L800B8E50:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L800B8E68
     lui $at, 0x8000
    bne $a0, $at, .L800B8E68
     nop
    break 6
.L800B8E68:
    mflo $a0
    sll $v1, $a1, 3
    addiu $a1, $a1, 0x1
    addu $v1, $v1, $s0
    srl $v0, $a2, 31
    sw $v0, 0x0($v1)
    sw $a0, 0x4($v1)
    mfc2 $a2, $27
    nop
    sll $v1, $a2, 12
    div $zero, $v1, $a3
    bne $a3, $zero, .L800B8EA0
     nop
    break 7
.L800B8EA0:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L800B8EB8
     lui $at, 0x8000
    bne $v1, $at, .L800B8EB8
     nop
    break 6
.L800B8EB8:
    mflo $v1
    addiu $t8, $t8, 0x1
    sll $a1, $a1, 3
    addu $a1, $a1, $s0
    srl $v0, $a2, 31
    sw $v0, 0x0($a1)
    sltu $v0, $t8, $t1
    bne $v0, $zero, .L800B8D78
     sw $v1, 0x4($a1)
.L800B8EDC:
    sll $v0, $t8, 1
    addu $t8, $t8, $v0
    sltu $v0, $t8, $t9
    beq $v0, $zero, .L800B8F80
     nop
    lhu $s6, 0x48($sp)
    nop
    sll $v0, $s6, 16
    sra $a3, $v0, 16
    sll $v0, $t8, 3
    addu $a0, $v0, $s0
    addu $a1, $v0, $t0
.L800B8F0C:
    lw $t4, 0x0($a1)
    lw $t5, 0x4($a1)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    mfc2 $a2, $25
    nop
    sll $v1, $a2, 12
    div $zero, $v1, $a3
    bne $a3, $zero, .L800B8F44
     nop
    break 7
.L800B8F44:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L800B8F5C
     lui $at, 0x8000
    bne $v1, $at, .L800B8F5C
     nop
    break 6
.L800B8F5C:
    mflo $v1
    addiu $a1, $a1, 0x8
    addiu $t8, $t8, 0x1
    srl $v0, $a2, 31
    sw $v0, 0x0($a0)
    sltu $v0, $t8, $t9
    sw $v1, 0x4($a0)
    bne $v0, $zero, .L800B8F0C
     addiu $a0, $a0, 0x8
.L800B8F80:
    lw $t1, 0x1C($s5)
    lhu $v0, 0xE($s5)
    lw $v1, 0x18($s5)
    lui $a0, %hi(model_buffer)
    lbu $a0, %lo(model_buffer)($a0)
    nop
    beq $a0, $zero, .L800B8FAC
     addu $t7, $v0, $v1
    lhu $v0, 0x16($s5)
    nop
    addu $t1, $t1, $v0
.L800B8FAC:
    ori $s6, $zero, 0x10
    mtc2 $s6, $8
    lui $v0, %hi(D_1F8003F0)
    lh $v0, %lo(D_1F8003F0)($v0)
    lui $v1, %hi(D_1F8003F4)
    lh $v1, %lo(D_1F8003F4)($v1)
    lui $a0, %hi(D_1F8003F8)
    lh $a0, %lo(D_1F8003F8)($a0)
    sll $s3, $v0, 4
    sll $s1, $v1, 4
    lui $v0, %hi(D_1F8003F2)
    lh $v0, %lo(D_1F8003F2)($v0)
    lui $v1, %hi(D_1F8003FA)
    lh $v1, %lo(D_1F8003FA)($v1)
    sll $s2, $v0, 4
    lui $v0, %hi(D_1F8003FC)
    lh $v0, %lo(D_1F8003FC)($v0)
    sll $t4, $a0, 4
    sll $t5, $v1, 4
    sll $t6, $v0, 4
    .word 0x48CCA800         # ctc2 $t4, $21
    .word 0x48CDB000         # ctc2 $t5, $22
    .word 0x48CEB800         # ctc2 $t6, $23
    lw $s4, 0x4($s5)
    nop
    andi $t9, $s4, 0xFF
    beq $t9, $zero, .L800B9140
     addu $t8, $zero, $zero
    addiu $t5, $t1, 0x7
.L800B9020:
    lw $v0, 0x0($t1)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B9128
     nop
    addu $a3, $zero, $zero
    addu $t3, $t1, $zero
    ori $t2, $zero, 0x4
    addu $t0, $t7, $zero
    lw $a2, 0x0($t7)
    lbu $t6, 0x0($t5)
.L800B904C:
    sll $v0, $a3, 3
    srlv $v0, $a2, $v0
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 3
    addu $v1, $v0, $s0
    lh $v0, 0x0($v1)
    lw $a1, 0x4($t0)
    beq $v0, $zero, .L800B9108
     addu $v0, $v1, $zero
    lw $v0, 0x4($v0)
    nop
    mtc2 $v0, $8
    mtc2 $s3, $9
    mtc2 $s2, $10
    mtc2 $s1, $11
    nop
    nop
    .word 0x4A980011         # cop2 0x0980011
    mfc2 $v0, $9
    mfc2 $v1, $10
    mfc2 $a0, $11
    ori $s6, $zero, 0x10
    mtc2 $s6, $8
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mtc2 $v0, $25
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mtc2 $v0, $26
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    mtc2 $v0, $27
    andi $t4, $a1, 0xFF
    mtc2 $t4, $9
    srl $t4, $a1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $a1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addu $v0, $t1, $t2
    swc2 $22, 0x0($v0)
    j .L800B9110
     addiu $t3, $t3, 0xC
.L800B9108:
    sw $a1, 0x4($t3)
    addiu $t3, $t3, 0xC
.L800B9110:
    addiu $t2, $t2, 0xC
    addiu $a3, $a3, 0x1
    sltiu $v0, $a3, 0x4
    bne $v0, $zero, .L800B904C
     addiu $t0, $t0, 0x4
    sb $t6, 0x0($t5)
.L800B9128:
    addiu $t8, $t8, 0x1
    addiu $t5, $t5, 0x34
    addiu $t1, $t1, 0x34
    sltu $v0, $t8, $t9
    bne $v0, $zero, .L800B9020
     addiu $t7, $t7, 0x18
.L800B9140:
    andi $v0, $s4, 0xFF00
    srl $t9, $v0, 8
    beq $t9, $zero, .L800B9274
     addu $t8, $zero, $zero
    addiu $t5, $t1, 0x7
.L800B9154:
    lw $v0, 0x0($t1)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B925C
     nop
    addu $a3, $zero, $zero
    addu $t3, $t1, $zero
    ori $t2, $zero, 0x4
    addu $t0, $t7, $zero
    lw $a2, 0x0($t7)
    lbu $t6, 0x0($t5)
.L800B9180:
    sll $v0, $a3, 3
    srlv $v0, $a2, $v0
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 3
    addu $v1, $v0, $s0
    lh $v0, 0x0($v1)
    lw $a1, 0x4($t0)
    beq $v0, $zero, .L800B923C
     addu $v0, $v1, $zero
    lw $v0, 0x4($v0)
    nop
    mtc2 $v0, $8
    mtc2 $s3, $9
    mtc2 $s2, $10
    mtc2 $s1, $11
    nop
    nop
    .word 0x4A980011         # cop2 0x0980011
    mfc2 $v0, $9
    mfc2 $v1, $10
    mfc2 $a0, $11
    ori $s6, $zero, 0x10
    mtc2 $s6, $8
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mtc2 $v0, $25
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mtc2 $v0, $26
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    mtc2 $v0, $27
    andi $t4, $a1, 0xFF
    mtc2 $t4, $9
    srl $t4, $a1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $a1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addu $v0, $t1, $t2
    swc2 $22, 0x0($v0)
    j .L800B9244
     addiu $t3, $t3, 0xC
.L800B923C:
    sw $a1, 0x4($t3)
    addiu $t3, $t3, 0xC
.L800B9244:
    addiu $t2, $t2, 0xC
    addiu $a3, $a3, 0x1
    sltiu $v0, $a3, 0x3
    bne $v0, $zero, .L800B9180
     addiu $t0, $t0, 0x4
    sb $t6, 0x0($t5)
.L800B925C:
    addiu $t8, $t8, 0x1
    addiu $t5, $t5, 0x28
    addiu $t1, $t1, 0x28
    sltu $v0, $t8, $t9
    bne $v0, $zero, .L800B9154
     addiu $t7, $t7, 0x14
.L800B9274:
    srl $v0, $s4, 16
    andi $t9, $v0, 0xFF
    beq $t9, $zero, .L800B940C
     addu $t8, $zero, $zero
    sll $v0, $s7, 16
    sra $t3, $v0, 16
    lhu $s6, 0x48($sp)
    addiu $t0, $t7, 0x4
    addiu $a3, $t1, 0x7
    sll $v0, $s6, 16
    sra $t2, $v0, 16
.L800B92A0:
    lw $v0, 0x0($t1)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B93F0
     nop
    lw $a2, 0x0($t7)
    lbu $t6, 0x0($a3)
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 3
    addu $v1, $v1, $s0
    srl $v0, $a2, 5
    andi $v0, $v0, 0x7F8
    addu $v0, $v0, $s0
    lw $a0, 0x0($v1)
    srl $v1, $a2, 13
    andi $v1, $v1, 0x7F8
    addu $v1, $v1, $s0
    lw $v0, 0x0($v0)
    lw $v1, 0x0($v1)
    addu $a0, $a0, $v0
    srl $v0, $a2, 24
    sll $v0, $v0, 3
    addu $v0, $v0, $s0
    lw $v0, 0x0($v0)
    addu $a0, $a0, $v1
    addu $a0, $a0, $v0
    addiu $v0, $a0, -0x2
    beq $v0, $zero, .L800B93E0
     subu $v0, $v0, $t3
    sll $v0, $v0, 12
    div $zero, $v0, $t2
    bne $t2, $zero, .L800B9328
     nop
    break 7
.L800B9328:
    addiu $at, $zero, -0x1
    bne $t2, $at, .L800B9340
     lui $at, 0x8000
    bne $v0, $at, .L800B9340
     nop
    break 6
.L800B9340:
    mflo $v0
    nop
    mtc2 $v0, $8
    mtc2 $s3, $9
    mtc2 $s2, $10
    mtc2 $s1, $11
    nop
    nop
    .word 0x4A980011         # cop2 0x0980011
    mfc2 $v0, $9
    mfc2 $v1, $10
    mfc2 $a0, $11
    ori $s6, $zero, 0x10
    mtc2 $s6, $8
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mtc2 $v0, $25
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mtc2 $v1, $26
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    mtc2 $a0, $27
    lw $a1, 0x0($t0)
    nop
    andi $t4, $a1, 0xFF
    mtc2 $t4, $9
    srl $t4, $a1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $a1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t1, 0x4
    swc2 $22, 0x0($v0)
    j .L800B93F0
     sb $t6, 0x0($a3)
.L800B93E0:
    lw $v0, 0x0($t0)
    nop
    sw $v0, -0x3($a3)
    sb $t6, 0x0($a3)
.L800B93F0:
    addiu $t8, $t8, 0x1
    addiu $a3, $a3, 0x28
    addiu $t1, $t1, 0x28
    addiu $t0, $t0, 0xC
    sltu $v0, $t8, $t9
    bne $v0, $zero, .L800B92A0
     addiu $t7, $t7, 0xC
.L800B940C:
    srl $t9, $s4, 24
    beq $t9, $zero, .L800B9594
     addu $t8, $zero, $zero
    sll $v0, $s7, 16
    sra $t3, $v0, 16
    lhu $s6, 0x48($sp)
    addiu $t0, $t7, 0x4
    addiu $a3, $t1, 0x7
    sll $v0, $s6, 16
    sra $t2, $v0, 16
.L800B9434:
    lw $v0, 0x0($t1)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B9578
     nop
    lw $a2, 0x0($t7)
    lbu $t6, 0x0($a3)
    andi $v0, $a2, 0xFF
    sll $v0, $v0, 3
    addu $v0, $v0, $s0
    srl $a0, $a2, 5
    andi $a0, $a0, 0x7F8
    addu $a0, $a0, $s0
    srl $v1, $a2, 13
    andi $v1, $v1, 0x7F8
    addu $v1, $v1, $s0
    lhu $v0, 0x0($v0)
    lhu $a0, 0x0($a0)
    lhu $v1, 0x0($v1)
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    addiu $v0, $v0, -0x2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $zero, .L800B9568
     subu $v0, $v0, $t3
    sll $v0, $v0, 12
    div $zero, $v0, $t2
    bne $t2, $zero, .L800B94B0
     nop
    break 7
.L800B94B0:
    addiu $at, $zero, -0x1
    bne $t2, $at, .L800B94C8
     lui $at, 0x8000
    bne $v0, $at, .L800B94C8
     nop
    break 6
.L800B94C8:
    mflo $v0
    nop
    mtc2 $v0, $8
    mtc2 $s3, $9
    mtc2 $s2, $10
    mtc2 $s1, $11
    nop
    nop
    .word 0x4A980011         # cop2 0x0980011
    mfc2 $v0, $9
    mfc2 $v1, $10
    mfc2 $a0, $11
    ori $s6, $zero, 0x10
    mtc2 $s6, $8
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mtc2 $v0, $25
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mtc2 $v0, $26
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    mtc2 $v0, $27
    lw $a1, 0x0($t0)
    nop
    andi $t4, $a1, 0xFF
    mtc2 $t4, $9
    srl $t4, $a1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $a1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t1, 0x4
    swc2 $22, 0x0($v0)
    j .L800B9578
     sb $t6, 0x0($a3)
.L800B9568:
    lw $v0, 0x0($t0)
    nop
    sw $v0, -0x3($a3)
    sb $t6, 0x0($a3)
.L800B9578:
    addiu $t8, $t8, 0x1
    addiu $a3, $a3, 0x20
    addiu $t1, $t1, 0x20
    addiu $t0, $t0, 0xC
    sltu $v0, $t8, $t9
    bne $v0, $zero, .L800B9434
     addiu $t7, $t7, 0xC
.L800B9594:
    lw $s4, 0x8($s5)
    nop
    andi $t9, $s4, 0xFF
    beq $t9, $zero, .L800B9724
     addu $t8, $zero, $zero
    sll $v0, $s7, 16
    sra $t3, $v0, 16
    lhu $s6, 0x48($sp)
    addiu $t0, $t7, 0x4
    addiu $a3, $t1, 0x7
    sll $v0, $s6, 16
    sra $t2, $v0, 16
.L800B95C4:
    lw $v0, 0x0($t1)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B9708
     nop
    lw $a2, 0x0($t7)
    lbu $t6, 0x0($a3)
    andi $v0, $a2, 0xFF
    sll $v0, $v0, 3
    addu $v0, $v0, $s0
    srl $a0, $a2, 5
    andi $a0, $a0, 0x7F8
    addu $a0, $a0, $s0
    srl $v1, $a2, 13
    andi $v1, $v1, 0x7F8
    addu $v1, $v1, $s0
    lhu $v0, 0x0($v0)
    lhu $a0, 0x0($a0)
    lhu $v1, 0x0($v1)
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    addiu $v0, $v0, -0x2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $zero, .L800B96F8
     subu $v0, $v0, $t3
    sll $v0, $v0, 12
    div $zero, $v0, $t2
    bne $t2, $zero, .L800B9640
     nop
    break 7
.L800B9640:
    addiu $at, $zero, -0x1
    bne $t2, $at, .L800B9658
     lui $at, 0x8000
    bne $v0, $at, .L800B9658
     nop
    break 6
.L800B9658:
    mflo $v0
    nop
    mtc2 $v0, $8
    mtc2 $s3, $9
    mtc2 $s2, $10
    mtc2 $s1, $11
    nop
    nop
    .word 0x4A980011         # cop2 0x0980011
    mfc2 $v0, $9
    mfc2 $v1, $10
    mfc2 $a0, $11
    ori $s6, $zero, 0x10
    mtc2 $s6, $8
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mtc2 $v0, $25
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mtc2 $v0, $26
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    mtc2 $v0, $27
    lw $a1, 0x0($t0)
    nop
    andi $t4, $a1, 0xFF
    mtc2 $t4, $9
    srl $t4, $a1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $a1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t1, 0x4
    swc2 $22, 0x0($v0)
    j .L800B9708
     sb $t6, 0x0($a3)
.L800B96F8:
    lw $v0, 0x0($t0)
    nop
    sw $v0, -0x3($a3)
    sb $t6, 0x0($a3)
.L800B9708:
    addiu $t8, $t8, 0x1
    addiu $a3, $a3, 0x14
    addiu $t1, $t1, 0x14
    addiu $t0, $t0, 0x8
    sltu $v0, $t8, $t9
    bne $v0, $zero, .L800B95C4
     addiu $t7, $t7, 0x8
.L800B9724:
    andi $v0, $s4, 0xFF00
    srl $t9, $v0, 8
    beq $t9, $zero, .L800B98C4
     addu $t8, $zero, $zero
    sll $v0, $s7, 16
    sra $t3, $v0, 16
    lhu $s6, 0x48($sp)
    addiu $t0, $t7, 0x4
    addiu $a3, $t1, 0x7
    sll $v0, $s6, 16
    sra $t2, $v0, 16
.L800B9750:
    lw $v0, 0x0($t1)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B98A8
     nop
    lw $a2, 0x0($t7)
    lbu $t6, 0x0($a3)
    andi $v1, $a2, 0xFF
    sll $v1, $v1, 3
    addu $v1, $v1, $s0
    srl $v0, $a2, 5
    andi $v0, $v0, 0x7F8
    addu $v0, $v0, $s0
    srl $a0, $a2, 13
    andi $a0, $a0, 0x7F8
    addu $a0, $a0, $s0
    lhu $v1, 0x0($v1)
    lhu $v0, 0x0($v0)
    lhu $a0, 0x0($a0)
    addu $v1, $v1, $v0
    srl $v0, $a2, 24
    sll $v0, $v0, 3
    addu $v0, $v0, $s0
    lhu $v0, 0x0($v0)
    addu $v1, $v1, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x2
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    beq $v0, $zero, .L800B9898
     subu $v0, $v0, $t3
    sll $v0, $v0, 12
    div $zero, $v0, $t2
    bne $t2, $zero, .L800B97E0
     nop
    break 7
.L800B97E0:
    addiu $at, $zero, -0x1
    bne $t2, $at, .L800B97F8
     lui $at, 0x8000
    bne $v0, $at, .L800B97F8
     nop
    break 6
.L800B97F8:
    mflo $v0
    nop
    mtc2 $v0, $8
    mtc2 $s3, $9
    mtc2 $s2, $10
    mtc2 $s1, $11
    nop
    nop
    .word 0x4A980011         # cop2 0x0980011
    mfc2 $v0, $9
    mfc2 $v1, $10
    mfc2 $a0, $11
    ori $s6, $zero, 0x10
    mtc2 $s6, $8
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mtc2 $v0, $25
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mtc2 $v0, $26
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    mtc2 $v0, $27
    lw $a1, 0x0($t0)
    nop
    andi $t4, $a1, 0xFF
    mtc2 $t4, $9
    srl $t4, $a1, 8
    andi $t4, $t4, 0xFF
    mtc2 $t4, $10
    srl $t4, $a1, 16
    andi $t4, $t4, 0xFF
    mtc2 $t4, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t1, 0x4
    swc2 $22, 0x0($v0)
    j .L800B98A8
     sb $t6, 0x0($a3)
.L800B9898:
    lw $v0, 0x0($t0)
    nop
    sw $v0, -0x3($a3)
    sb $t6, 0x0($a3)
.L800B98A8:
    addiu $t8, $t8, 0x1
    addiu $a3, $a3, 0x18
    addiu $t1, $t1, 0x18
    addiu $t0, $t0, 0x8
    sltu $v0, $t8, $t9
    bne $v0, $zero, .L800B9750
     addiu $t7, $t7, 0x8
.L800B98C4:
    srl $v0, $s4, 16
    andi $t9, $v0, 0xFF
    beq $t9, $zero, .L800B99D4
     addu $t8, $zero, $zero
    addiu $t4, $t1, 0x7
.L800B98D8:
    lw $v0, 0x0($t1)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B99BC
     nop
    addu $a3, $zero, $zero
    addu $t3, $t1, $zero
    addu $t0, $t7, $zero
    ori $t2, $zero, 0x4
    lw $a2, 0x0($t7)
    lbu $t6, 0x0($t4)
.L800B9904:
    andi $v0, $a2, 0xFF
    sll $v0, $v0, 3
    addu $v1, $v0, $s0
    lh $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L800B9994
     srl $a2, $a2, 8
    addu $v0, $v1, $zero
    lw $v0, 0x4($v0)
    nop
    mtc2 $v0, $8
    mtc2 $s3, $9
    mtc2 $s2, $10
    mtc2 $s1, $11
    nop
    nop
    .word 0x4A980011         # cop2 0x0980011
    lw $a1, 0x4($t0)
    ori $s6, $zero, 0x1
    sll $a0, $a1, 4
    andi $a0, $a0, 0xFF0
    mtc2 $s6, $8
    srl $v1, $a1, 4
    andi $v1, $v1, 0xFF0
    srl $v0, $a1, 12
    andi $v0, $v0, 0xFF0
    mtc2 $a0, $25
    mtc2 $v1, $26
    mtc2 $v0, $27
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addu $v0, $t1, $t2
    swc2 $22, 0x0($v0)
    j .L800B99A4
     addiu $t3, $t3, 0x8
.L800B9994:
    lw $a1, 0x4($t0)
    nop
    sw $a1, 0x4($t3)
    addiu $t3, $t3, 0x8
.L800B99A4:
    addiu $t0, $t0, 0x4
    addiu $a3, $a3, 0x1
    sltiu $v0, $a3, 0x3
    bne $v0, $zero, .L800B9904
     addiu $t2, $t2, 0x8
    sb $t6, 0x0($t4)
.L800B99BC:
    addiu $t8, $t8, 0x1
    addiu $t4, $t4, 0x1C
    addiu $t1, $t1, 0x1C
    sltu $v0, $t8, $t9
    bne $v0, $zero, .L800B98D8
     addiu $t7, $t7, 0x10
.L800B99D4:
    srl $t9, $s4, 24
    beq $t9, $zero, .L800B9AE0
     addu $t8, $zero, $zero
    addiu $t3, $t1, 0x7
.L800B99E4:
    lw $v0, 0x0($t1)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B9AC8
     nop
    addu $a3, $zero, $zero
    addu $t2, $t1, $zero
    addu $a0, $t7, $zero
    ori $t0, $zero, 0x4
    lw $a2, 0x0($t7)
    lbu $t6, 0x0($t3)
.L800B9A10:
    andi $v0, $a2, 0xFF
    sll $v0, $v0, 3
    addu $v1, $v0, $s0
    lh $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L800B9AA0
     srl $a2, $a2, 8
    addu $v0, $v1, $zero
    lw $v0, 0x4($v0)
    nop
    mtc2 $v0, $8
    mtc2 $s3, $9
    mtc2 $s2, $10
    mtc2 $s1, $11
    nop
    nop
    .word 0x4A980011         # cop2 0x0980011
    ori $s6, $zero, 0x1
    lw $a1, 0x4($a0)
    mtc2 $s6, $8
    sll $v0, $a1, 4
    andi $v0, $v0, 0xFF0
    mtc2 $v0, $25
    srl $v0, $a1, 4
    andi $v0, $v0, 0xFF0
    mtc2 $v0, $26
    srl $v0, $a1, 12
    andi $v0, $v0, 0xFF0
    mtc2 $v0, $27
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addu $v0, $t1, $t0
    swc2 $22, 0x0($v0)
    j .L800B9AB0
     addiu $t2, $t2, 0x8
.L800B9AA0:
    lw $a1, 0x4($a0)
    nop
    sw $a1, 0x4($t2)
    addiu $t2, $t2, 0x8
.L800B9AB0:
    addiu $a0, $a0, 0x4
    addiu $a3, $a3, 0x1
    sltiu $v0, $a3, 0x4
    bne $v0, $zero, .L800B9A10
     addiu $t0, $t0, 0x8
    sb $t6, 0x0($t3)
.L800B9AC8:
    addiu $t8, $t8, 0x1
    addiu $t3, $t3, 0x24
    addiu $t1, $t1, 0x24
    sltu $v0, $t8, $t9
    bne $v0, $zero, .L800B99E4
     addiu $t7, $t7, 0x14
.L800B9AE0:
    lw $s7, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop
