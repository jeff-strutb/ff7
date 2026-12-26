# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag 801B0074 SetUpIce3MeltPieces
# WHAT IT DOES: Makes a piece of every triangle of the block.
# HOW: The middle of the three corners is the piece's place. The upper ones start first: the delay grows with the square of the distance from the
#      top, and so does the speed. A random number gives the turns about x and z, forwards or backwards, and makes the speed two to
#      five times as high.
# Entry: the setup, the points, the list of triangles. Exit: where the list ends; the number of pieces grows.
.section .text.SetUpIce3MeltPieces, "ax", @progbits
.globl SetUpIce3MeltPieces
SetUpIce3MeltPieces:
    addiu $sp, $sp, -0x50
    sw $fp, 0x48($sp)
    addu $fp, $a0, $zero
    sw $s6, 0x40($sp)
    addu $s6, $a1, $zero
    sw $s2, 0x30($sp)
    addiu $s2, $a2, 0x4
    lui $v1, 0x49
    ori $v1, $v1, 0xDA40
    sw $ra, 0x4C($sp)
    sw $s7, 0x44($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    lw $v0, 0x14($fp)
    lw $s3, 0x24($fp)
    lw $a2, 0x0($a2)
    addu $s4, $zero, $zero
    sw $a2, 0x10($sp)
    lw $t2, 0x18($fp)
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B00DC
     nop
    break 7
.L801B00DC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B00F4
     lui $at, 0x8000
    bne $v1, $at, .L801B00F4
     nop
    break 6
.L801B00F4:
    mflo $s7
    blez $a2, .L801B032C
     sw $t2, 0x18($sp)
    lui $s5, 0x5555
    ori $s5, $s5, 0x5556
    sll $v0, $s3, 1
    addu $v0, $v0, $s3
    sll $s1, $v0, 3
.L801B0114:
    lhu $v0, 0x0($s2)
    nop
    addu $t1, $s6, $v0
    lh $v1, 0x0($t1)
    lh $s0, 0x2($t1)
    lhu $v0, 0x2($s2)
    lh $a0, 0x4($t1)
    addu $t1, $s6, $v0
    lh $a1, 0x0($t1)
    lh $a3, 0x2($t1)
    lhu $v0, 0x4($s2)
    lh $t0, 0x4($t1)
    addu $t1, $s6, $v0
    lh $v0, 0x0($t1)
    addu $v1, $v1, $a1
    addu $v1, $v1, $v0
    mult $v1, $s5
    lh $v0, 0x2($t1)
    mfhi $a2
    addu $s0, $s0, $a3
    addu $s0, $s0, $v0
    mult $s0, $s5
    lh $v0, 0x4($t1)
    mfhi $a1
    addu $a0, $a0, $t0
    addu $a0, $a0, $v0
    mult $a0, $s5
    sra $v0, $s0, 31
    subu $s0, $a1, $v0
    mfhi $a1
    lui $at, %hi(D_801D9612)
    addiu $at, $at, %lo(D_801D9612)
    addu $at, $at, $s1
    sh $s0, 0x0($at)
    addiu $s0, $s0, 0x898
    mult $s0, $s0
    mflo $v0
    div $zero, $v0, $s7
    bne $s7, $zero, .L801B01B8
     nop
    break 7
.L801B01B8:
    addiu $at, $zero, -0x1
    bne $s7, $at, .L801B01D0
     lui $at, 0x8000
    bne $v0, $at, .L801B01D0
     nop
    break 6
.L801B01D0:
    mflo $s0
    sra $v1, $v1, 31
    subu $a2, $a2, $v1
    lui $at, %hi(ice3_pieces)
    addiu $at, $at, %lo(ice3_pieces)
    addu $at, $at, $s1
    sh $a2, 0x0($at)
    sra $a0, $a0, 31
    subu $a1, $a1, $a0
    lui $at, %hi(D_801D9614)
    addiu $at, $at, %lo(D_801D9614)
    addu $at, $at, $s1
    sh $a1, 0x0($at)
    lui $v0, %hi(ice3_pieces)
    addiu $v0, $v0, %lo(ice3_pieces)
    addu $v0, $s1, $v0
    lui $at, %hi(D_801D9616)
    addiu $at, $at, %lo(D_801D9616)
    addu $at, $at, $s1
    sh $s0, 0x0($at)
    sh $zero, 0xE($v0)
    sh $zero, 0xC($v0)
    sh $zero, 0xA($v0)
    lui $at, %hi(D_801D9618)
    addiu $at, $at, %lo(D_801D9618)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    jal func_80042BE0
     nop
    addu $a0, $v0, $zero
    andi $v0, $a0, 0x800
    beq $v0, $zero, .L801B0264
     andi $v1, $a0, 0x7
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801B0274
     sll $v0, $v0, 2
.L801B0264:
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $zero, $v0
.L801B0274:
    lui $at, %hi(D_801D9620)
    addiu $at, $at, %lo(D_801D9620)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801D9622)
    addiu $at, $at, %lo(D_801D9622)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    lui $v0, 0x20
    ori $v0, $v0, 0x4080
    and $v0, $a0, $v0
    beq $v0, $zero, .L801B02BC
     sra $v1, $a0, 3
    andi $v1, $v1, 0x7
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801B02D0
     sll $v0, $v0, 2
.L801B02BC:
    andi $v1, $v1, 0x7
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $zero, $v0
.L801B02D0:
    lui $at, %hi(D_801D9624)
    addiu $at, $at, %lo(D_801D9624)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    andi $v0, $a0, 0x3
    lw $t2, 0x18($sp)
    addiu $v0, $v0, 0x2
    addu $v1, $s0, $t2
    mult $v1, $v0
    addiu $s3, $s3, 0x1
    addiu $s2, $s2, 0x14
    addiu $s4, $s4, 0x1
    mflo $v0
    subu $v0, $zero, $v0
    lui $at, %hi(D_801D9626)
    addiu $at, $at, %lo(D_801D9626)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lw $t2, 0x10($sp)
    nop
    slt $v0, $s4, $t2
    bne $v0, $zero, .L801B0114
     addiu $s1, $s1, 0x18
.L801B032C:
    sw $s3, 0x24($fp)
    addu $v0, $s2, $zero
    lw $ra, 0x4C($sp)
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_brizag 801B0368 SetUpIce3Melt
# WHAT IT DOES: Makes the pieces the block will come apart into over a single target.
# HOW: The list of triangles stands behind the model's points. The stack lies in the fast RAM while it is read.
# Entry: the setup. Exit: nothing.
.section .text.SetUpIce3Melt, "ax", @progbits
.globl SetUpIce3Melt
SetUpIce3Melt:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $a1, 0x0($a0)
    lui $v1, 0x1F80
    ori $v1, $v1, 0x3FC
    lw $a2, 0x0($a1)
    addiu $a1, $a1, 0x4
    sw $zero, 0x24($a0)
    addu $a2, $a1, $a2
    addu $t0, $v1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal SetUpIce3MeltPieces
     addiu $a2, $a2, 0x8
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_brizag 801B03C0 DrawIce3MeltPieces
# WHAT IT DOES: Moves and draws the pieces of the block that comes apart.
# HOW: The corners are taken from the piece's middle, so that it turns about itself. Once its delay is over a piece turns and rises, faster and
#      faster, and grows older. From fadeAge on its colours go to the far colour in seven frames; after that it is left out.
# Entry: the drawing work, the points, the list of triangles, frames since the block broke. Exit: where the list ends; packets are added.
.section .text.DrawIce3MeltPieces, "ax", @progbits
.globl DrawIce3MeltPieces
DrawIce3MeltPieces:
    addiu $sp, $sp, -0x78
    sw $s0, 0x50($sp)
    addu $s0, $a0, $zero
    addu $t7, $a1, $zero
    sw $s5, 0x64($sp)
    addiu $s5, $a2, 0x4
    sw $fp, 0x70($sp)
    addu $fp, $zero, $zero
    ori $v0, $zero, 0xE
    sw $ra, 0x74($sp)
    sw $s7, 0x6C($sp)
    sw $s6, 0x68($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $a3, 0x10($sp)
    lw $t0, 0x24($s0)
    lw $s2, 0xC($s0)
    lw $v1, 0x8($s0)
    lw $t8, 0x0($a2)
    nop
    sw $t8, 0x18($sp)
    lw $t3, 0x6C($s0)
    lw $t2, 0x28($s0)
    blez $t8, .L801B0A4C
     subu $t9, $v0, $v1
    addiu $s7, $s0, 0x4C
    addiu $t8, $s0, 0x2C
    sw $t8, 0x48($sp)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    addiu $s6, $a2, 0x14
    sll $v0, $t0, 1
    addu $v0, $v0, $t0
    sll $v0, $v0, 3
    lui $v1, %hi(D_801D961E)
    addiu $v1, $v1, %lo(D_801D961E)
    addu $s4, $v0, $v1
    addu $s1, $v0, $zero
    addiu $s3, $s2, 0x7
.L801B0464:
    lh $v0, 0x0($s4)
    addiu $v1, $t2, 0x7
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B0A24
     nop
    lui $v0, %hi(ice3_pieces)
    addiu $v0, $v0, %lo(ice3_pieces)
    addu $a3, $s1, $v0
    lwl $v0, 0x3($a3)
    lwr $v0, 0x0($a3)
    lwl $v1, 0x7($a3)
    lwr $v1, 0x4($a3)
    swl $v0, 0xD7($s0)
    swr $v0, 0xD4($s0)
    swl $v1, 0xDB($s0)
    swr $v1, 0xD8($s0)
    lhu $v0, 0x0($s5)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xB7($s0)
    swr $v1, 0xB4($s0)
    swl $a0, 0xBB($s0)
    swr $a0, 0xB8($s0)
    lhu $v0, 0xB4($s0)
    lhu $v1, 0xD4($s0)
    lhu $a0, 0xD6($s0)
    lhu $a1, 0xD8($s0)
    subu $v0, $v0, $v1
    sh $v0, 0xB4($s0)
    lhu $v0, 0xB6($s0)
    lhu $v1, 0xB8($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xB6($s0)
    sh $v1, 0xB8($s0)
    lhu $v0, -0xE($s6)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xBF($s0)
    swr $v1, 0xBC($s0)
    swl $a0, 0xC3($s0)
    swr $a0, 0xC0($s0)
    lhu $v0, 0xBC($s0)
    lhu $v1, 0xD4($s0)
    lhu $a0, 0xD6($s0)
    lhu $a1, 0xD8($s0)
    subu $v0, $v0, $v1
    sh $v0, 0xBC($s0)
    lhu $v0, 0xBE($s0)
    lhu $v1, 0xC0($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xBE($s0)
    sh $v1, 0xC0($s0)
    lhu $v0, -0xC($s6)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xC7($s0)
    swr $v1, 0xC4($s0)
    swl $a0, 0xCB($s0)
    swr $a0, 0xC8($s0)
    lhu $v0, 0xC4($s0)
    lhu $a0, 0xD4($s0)
    lhu $v1, 0xC6($s0)
    lhu $a1, 0xD6($s0)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0xC4($s0)
    sh $v1, 0xC6($s0)
    lh $v0, 0xD4($s0)
    nop
    mult $v0, $t3
    mflo $a0
    lh $v0, 0xD6($s0)
    nop
    mult $v0, $t3
    mflo $a1
    lh $v0, 0xD8($s0)
    lhu $v1, 0xD8($s0)
    mult $v0, $t3
    lhu $v0, 0xC8($s0)
    sra $a0, $a0, 12
    subu $v0, $v0, $v1
    sh $v0, 0xC8($s0)
    lh $v0, 0xAC($s0)
    lh $v1, 0xB0($s0)
    addu $a0, $a0, $v0
    lh $v0, 0xAE($s0)
    sra $a1, $a1, 12
    sw $a0, 0x60($s0)
    addu $a1, $a1, $v0
    sw $a1, 0x64($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sw $v0, 0x68($s0)
    lui $at, %hi(D_801D9616)
    addiu $at, $at, %lo(D_801D9616)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lw $t8, 0x10($sp)
    nop
    slt $v0, $v0, $t8
    beq $v0, $zero, .L801B070C
     addiu $a2, $s0, 0x6C
    lui $at, %hi(D_801D9622)
    addiu $at, $at, %lo(D_801D9622)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lw $v1, 0x64($s0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    addu $v0, $v0, $v1
    bne $a0, $zero, .L801B070C
     sw $v0, 0x64($s0)
    lui $at, %hi(D_801D9618)
    addiu $at, $at, %lo(D_801D9618)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801D9620)
    addiu $at, $at, %lo(D_801D9620)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801D9624)
    addiu $at, $at, %lo(D_801D9624)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801D9626)
    addiu $at, $at, %lo(D_801D9626)
    addu $at, $at, $s1
    lhu $a1, 0x0($at)
    addu $v0, $v0, $v1
    lui $at, %hi(D_801D9618)
    addiu $at, $at, %lo(D_801D9618)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801D961C)
    addiu $at, $at, %lo(D_801D961C)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801D9622)
    addiu $at, $at, %lo(D_801D9622)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_801D961C)
    addiu $at, $at, %lo(D_801D961C)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801D9622)
    addiu $at, $at, %lo(D_801D9622)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    lhu $v0, 0x0($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0xE($a3)
.L801B070C:
    lui $a0, %hi(D_801D9618)
    addiu $a0, $a0, %lo(D_801D9618)
    addu $a0, $s1, $a0
    addu $a1, $s7, $zero
    sw $t0, 0x28($sp)
    sw $t1, 0x2C($sp)
    sw $t2, 0x30($sp)
    sw $t3, 0x34($sp)
    sw $t7, 0x38($sp)
    jal MakeIce3PieceMatrix
     sw $t9, 0x40($sp)
    lw $t8, 0x48($sp)
    nop
    lw $t4, 0x0($t8)
    lw $t5, 0x4($t8)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($t8)
    lw $t5, 0xC($t8)
    lw $t6, 0x10($t8)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lhu $t4, 0x0($s7)
    lhu $t5, 0x6($s7)
    lhu $t6, 0xC($s7)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($s7)
    sh $t5, 0x6($s7)
    sh $t6, 0xC($s7)
    addiu $v0, $s0, 0x4E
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
    sh $t4, 0x0($v0)
    sh $t5, 0x6($v0)
    sh $t6, 0xC($v0)
    addiu $v0, $s0, 0x50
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
    sh $t4, 0x0($v0)
    sh $t5, 0x6($v0)
    sh $t6, 0xC($v0)
    lw $t4, 0x14($t8)
    lw $t5, 0x18($t8)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($t8)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $v0, $s0, 0x60
    lhu $t5, 0x4($v0)
    lhu $t4, 0x0($v0)
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    mtc2 $t4, $0
    lwc2 $1, 0x8($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    swc2 $9, 0x0($v0)
    swc2 $10, 0x4($v0)
    swc2 $11, 0x8($v0)
    lw $t4, 0x0($s7)
    lw $t5, 0x4($s7)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s7)
    lw $t5, 0xC($s7)
    lw $t6, 0x10($s7)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s7)
    lw $t5, 0x18($s7)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s7)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $a0, $s0, 0xB4
    addiu $v1, $s0, 0xBC
    addiu $v0, $s0, 0xC4
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    ori $v0, $zero, 0x6
    sb $v0, -0x4($s3)
    ori $v0, $zero, 0x30
    sb $v0, 0x0($s3)
    lh $v1, 0x0($s4)
    lw $t2, 0x30($sp)
    lw $t0, 0x28($sp)
    lw $t1, 0x2C($sp)
    lw $t3, 0x34($sp)
    lw $t7, 0x38($sp)
    lw $t9, 0x40($sp)
    slt $v0, $t2, $v1
    bne $v0, $zero, .L801B0920
     subu $v0, $v1, $t2
    j .L801B0930
     addu $a1, $zero, $zero
.L801B0920:
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v0, $v1, 6
    addu $a1, $v1, $v0
.L801B0930:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $s0, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($s0)
    nop
    blez $v0, .L801B0A24
     addiu $a0, $s2, 0x8
    addiu $v1, $s2, 0x10
    addiu $v0, $s2, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $s0, 0x1C
    swc2 $7, 0x0($v0)
    addiu $v1, $s5, 0x8
    addiu $v0, $s5, 0xC
    lwc2 $20, 0x0($v1)
    lwc2 $21, 0x0($v0)
    lwc2 $22, 0x0($s6)
    lwc2 $6, 0x0($s6)
    mtc2 $a1, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $a0, $s2, 0x4
    addiu $v1, $s2, 0xC
    addiu $v0, $s2, 0x14
    swc2 $20, 0x0($a0)
    swc2 $21, 0x0($v1)
    swc2 $22, 0x0($v0)
    ori $v0, $zero, 0x32
    lui $a1, 0xFF00
    sb $v0, 0x0($s3)
    addiu $s3, $s3, 0x1C
    and $a0, $s2, $t1
    lw $v0, 0x1C($s0)
    lw $v1, 0x4($s0)
    srav $v0, $v0, $t9
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s2)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a1
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    lw $v1, 0x1C($s0)
    lw $v0, 0x4($s0)
    srav $v1, $v1, $t9
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $s2, $s2, 0x1C
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B0A24:
    addiu $fp, $fp, 0x1
    addiu $s4, $s4, 0x18
    addiu $s1, $s1, 0x18
    addiu $t0, $t0, 0x1
    addiu $s6, $s6, 0x14
    lw $t8, 0x18($sp)
    nop
    slt $v0, $fp, $t8
    bne $v0, $zero, .L801B0464
     addiu $s5, $s5, 0x14
.L801B0A4C:
    addu $v0, $s5, $zero
    sw $t0, 0x24($s0)
    sw $s2, 0xC($s0)
    lw $ra, 0x74($sp)
    lw $fp, 0x70($sp)
    lw $s7, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_brizag 801B0DD0 DrawIce3MeltBlock
# WHAT IT DOES: Draws the block of ice in its pieces while it melts away.
# HOW: Finds the list behind the points and has all triangles drawn, with the stack in the fast RAM.
# Entry: the drawing work, frames since the block broke. Exit: the packet pointer after the last packet.
.section .text.DrawIce3MeltBlock, "ax", @progbits
.globl DrawIce3MeltBlock
DrawIce3MeltBlock:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addu $a3, $a1, $zero
    sw $ra, 0x14($sp)
    lw $a1, 0x0($s0)
    lui $v1, 0xFFFF
    lw $a2, 0x0($a1)
    addiu $a1, $a1, 0x4
    addu $a2, $a1, $a2
    lw $v0, 0x0($a2)
    lui $t1, 0x1F80
    ori $t1, $t1, 0x3FC
    sw $zero, 0x24($s0)
    and $v0, $v0, $v1
    sw $v0, 0x10($s0)
    addu $t0, $t1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal DrawIce3MeltPieces
     addiu $a2, $a2, 0x8
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    lw $v0, 0xC($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
