# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_odin1 801B0E60 DrawOdinLanceFlatSprite
# WHAT IT DOES: Draws a frame of a sprite at a place, without a turn. Nothing is known to call it.
# HOW: The place is brought to the screen once; all pieces lie at its depth. Their size there comes from the distance of the screen.
# Entry: the place, the size (0x1000 is 1), the sprite, the order table, the shift that is taken from 14 to make a depth coarser, the place
#        for the packets. Exit: the place behind the last packet.
.section .text.DrawOdinLanceFlatSprite, "ax", @progbits
.globl DrawOdinLanceFlatSprite
DrawOdinLanceFlatSprite:
    addiu $sp, $sp, -0x48
    sw $s4, 0x40($sp)
    lw $s4, 0x58($sp)
    sw $s3, 0x3C($sp)
    lw $s3, 0x5C($sp)
    sw $s0, 0x30($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x34($sp)
    addu $s1, $a2, $zero
    sw $s2, 0x38($sp)
    addu $s2, $a3, $zero
    sw $ra, 0x44($sp)
    addu $t4, $a0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    lui $t8, %hi(odin_lance_flat_sprite_work)
    lw $t8, %lo(odin_lance_flat_sprite_work)($t8)
    nop
    addu $t4, $t8, $zero
    swc2 $14, 0x0($t4)
    lui $v0, %hi(odin_lance_flat_sprite_work)
    lw $v0, %lo(odin_lance_flat_sprite_work)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t4, $v0, $zero
    swc2 $8, 0x0($t4)
    lui $v0, %hi(odin_lance_flat_sprite_work)
    lw $v0, %lo(odin_lance_flat_sprite_work)($v0)
    nop
    addiu $v0, $v0, 0xC
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lui $v0, %hi(odin_lance_flat_sprite_work)
    lw $v0, %lo(odin_lance_flat_sprite_work)($v0)
    nop
    addiu $v0, $v0, 0x4
    addu $t4, $v0, $zero
    mfc2 $t5, $19
    nop
    sra $t5, $t5, 2
    sw $t5, 0x0($t4)
    lui $v0, %hi(odin_lance_flat_sprite_work)
    lw $v0, %lo(odin_lance_flat_sprite_work)($v0)
    nop
    lw $v0, 0xC($v0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B11A4
     addu $v0, $s3, $zero
    jal ReadGeomScreen
     nop
    lui $a0, %hi(odin_lance_flat_sprite_work)
    lw $a0, %lo(odin_lance_flat_sprite_work)($a0)
    nop
    lw $v1, 0x4($a0)
    sll $v0, $v0, 10
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0F64
     nop
    break 7
.L801B0F64:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0F7C
     lui $at, 0x8000
    bne $v0, $at, .L801B0F7C
     nop
    break 6
.L801B0F7C:
    mflo $v0
    addu $t3, $s3, $zero
    addu $t2, $zero, $zero
    sw $v0, 0x10($a0)
    lw $v0, 0x0($s1)
    lhu $a1, 0x8($s1)
    nop
    blez $a1, .L801B0FC4
     addiu $a0, $v0, 0x8
.L801B0FA0:
    lh $v0, 0x2($a0)
    addiu $t2, $t2, 0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addiu $v1, $v1, 0x4
    slt $v0, $t2, $a1
    bne $v0, $zero, .L801B0FA0
     addu $a0, $a0, $v1
.L801B0FC4:
    lh $t6, 0x2($a0)
    addiu $a0, $a0, 0x4
    blez $t6, .L801B11A0
     addu $t2, $zero, $zero
    ori $v0, $zero, 0xE
    subu $t5, $v0, $s4
    lui $t4, 0xFF
    ori $t4, $t4, 0xFFFF
    lui $t7, 0xFF00
    addiu $t1, $a0, 0xA
    addiu $t0, $t3, 0x1D
.L801B0FF0:
    lui $v0, 0x900
    sw $v0, 0x0($t3)
    lw $v0, 0x4($s1)
    nop
    sw $v0, -0x19($t0)
    lhu $v0, 0x4($t1)
    lui $a3, %hi(odin_lance_flat_sprite_work)
    lw $a3, %lo(odin_lance_flat_sprite_work)($a3)
    sh $v0, -0xF($t0)
    lhu $v0, 0x2($t1)
    nop
    sh $v0, -0x7($t0)
    lh $v1, -0x6($t1)
    lw $v0, 0x10($a3)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 9
    mult $v0, $s0
    lhu $a0, 0x0($a3)
    lhu $a1, 0x6($t1)
    lhu $a2, 0x8($t1)
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    addu $v0, $a0, $zero
    sh $v0, -0x5($t0)
    sh $v0, -0x15($t0)
    lw $v1, 0x10($a3)
    andi $v0, $a1, 0xFF
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 9
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    sh $a0, 0x3($t0)
    sh $a0, -0xD($t0)
    lh $v1, -0x4($t1)
    lw $v0, 0x10($a3)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 9
    mult $v0, $s0
    lhu $a0, 0x2($a3)
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    addu $v0, $a0, $zero
    sh $v0, -0xB($t0)
    sh $v0, -0x13($t0)
    lw $v1, 0x10($a3)
    andi $v0, $a2, 0xFF
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 9
    mult $v0, $s0
    addiu $t2, $t2, 0x1
    sll $a1, $a1, 16
    sra $a1, $a1, 24
    sll $a2, $a2, 16
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    sh $a0, 0x5($t0)
    sh $a0, -0x3($t0)
    lbu $v0, -0x2($t1)
    sra $a2, $a2, 24
    addu $a1, $v0, $a1
    sb $v0, -0x1($t0)
    sb $v0, -0x11($t0)
    sb $a1, 0x7($t0)
    sb $a1, -0x9($t0)
    lbu $v0, 0x0($t1)
    addiu $t1, $t1, 0x14
    addu $a2, $v0, $a2
    sb $v0, -0x8($t0)
    sb $v0, -0x10($t0)
    sb $a2, 0x8($t0)
    sb $a2, 0x0($t0)
    lui $a0, %hi(odin_lance_flat_sprite_work)
    lw $a0, %lo(odin_lance_flat_sprite_work)($a0)
    addiu $t0, $t0, 0x28
    lw $v0, 0x4($a0)
    lw $v1, 0x0($t3)
    srav $v0, $v0, $t5
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lw $v0, 0x0($v0)
    and $v1, $v1, $t7
    and $v0, $v0, $t4
    or $v1, $v1, $v0
    sw $v1, 0x0($t3)
    lw $v1, 0x4($a0)
    and $a0, $t3, $t4
    srav $v1, $v1, $t5
    sll $v1, $v1, 2
    addu $v1, $v1, $s2
    lw $v0, 0x0($v1)
    nop
    and $v0, $v0, $t7
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
    slt $v0, $t2, $t6
    bne $v0, $zero, .L801B0FF0
     addiu $t3, $t3, 0x28
.L801B11A0:
    addu $v0, $t3, $zero
.L801B11A4:
    lw $ra, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_odin1 801B11C8 DrawOdinLanceStretchedSprite
# WHAT IT DOES: Draws a frame of a sprite whose left edge lies at one place and whose right edge at another. Nothing is known to call it.
# HOW: As DrawOdinLanceFlatSprite, with both places brought to the screen. The depth is that of the second one.
# Entry: the two places, the size (0x1000 is 1), the sprite, the order table, the shift that is taken from 14 to make a depth coarser, the
#        place for the packets. Exit: the place behind the last packet.
.section .text.DrawOdinLanceStretchedSprite, "ax", @progbits
.globl DrawOdinLanceStretchedSprite
DrawOdinLanceStretchedSprite:
    addiu $sp, $sp, -0x48
    sw $s3, 0x3C($sp)
    lw $s3, 0x58($sp)
    sw $s4, 0x40($sp)
    lw $s4, 0x5C($sp)
    sw $s1, 0x34($sp)
    lw $s1, 0x60($sp)
    sw $s0, 0x30($sp)
    addu $s0, $a2, $zero
    sw $s2, 0x38($sp)
    addu $s2, $a3, $zero
    sw $ra, 0x44($sp)
    addu $t4, $a0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    lui $t8, %hi(odin_lance_stretched_sprite_work)
    lw $t8, %lo(odin_lance_stretched_sprite_work)($t8)
    nop
    addu $t4, $t8, $zero
    swc2 $14, 0x0($t4)
    lui $v0, %hi(odin_lance_stretched_sprite_work)
    lw $v0, %lo(odin_lance_stretched_sprite_work)($v0)
    nop
    addiu $v0, $v0, 0xC
    addu $t4, $v0, $zero
    swc2 $8, 0x0($t4)
    lui $v0, %hi(odin_lance_stretched_sprite_work)
    lw $v0, %lo(odin_lance_stretched_sprite_work)($v0)
    nop
    addiu $v0, $v0, 0x10
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lui $v0, %hi(odin_lance_stretched_sprite_work)
    lw $v0, %lo(odin_lance_stretched_sprite_work)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t4, $v0, $zero
    mfc2 $t5, $19
    nop
    sra $t5, $t5, 2
    sw $t5, 0x0($t4)
    lui $v0, %hi(odin_lance_stretched_sprite_work)
    lw $v0, %lo(odin_lance_stretched_sprite_work)($v0)
    nop
    lw $v0, 0x10($v0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B160C
     addu $v0, $s1, $zero
    addu $t4, $a1, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    lui $v0, %hi(odin_lance_stretched_sprite_work)
    lw $v0, %lo(odin_lance_stretched_sprite_work)($v0)
    nop
    addiu $v0, $v0, 0x4
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    lui $v0, %hi(odin_lance_stretched_sprite_work)
    lw $v0, %lo(odin_lance_stretched_sprite_work)($v0)
    nop
    addiu $v0, $v0, 0xC
    addu $t4, $v0, $zero
    swc2 $8, 0x0($t4)
    lui $v0, %hi(odin_lance_stretched_sprite_work)
    lw $v0, %lo(odin_lance_stretched_sprite_work)($v0)
    nop
    addiu $v0, $v0, 0x10
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lui $v0, %hi(odin_lance_stretched_sprite_work)
    lw $v0, %lo(odin_lance_stretched_sprite_work)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t4, $v0, $zero
    mfc2 $t5, $19
    nop
    sra $t5, $t5, 2
    sw $t5, 0x0($t4)
    lui $v0, %hi(odin_lance_stretched_sprite_work)
    lw $v0, %lo(odin_lance_stretched_sprite_work)($v0)
    nop
    lw $v0, 0x10($v0)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B160C
     addu $v0, $s1, $zero
    jal ReadGeomScreen
     nop
    lui $a0, %hi(odin_lance_stretched_sprite_work)
    lw $a0, %lo(odin_lance_stretched_sprite_work)($a0)
    nop
    lw $v1, 0x8($a0)
    sll $v0, $v0, 10
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1378
     nop
    break 7
.L801B1378:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1390
     lui $at, 0x8000
    bne $v0, $at, .L801B1390
     nop
    break 6
.L801B1390:
    mflo $v0
    addu $t3, $s1, $zero
    addu $t2, $zero, $zero
    sw $v0, 0x14($a0)
    lw $v0, 0x0($s2)
    lhu $a1, 0x8($s2)
    nop
    blez $a1, .L801B13D8
     addiu $a0, $v0, 0x8
.L801B13B4:
    lh $v0, 0x2($a0)
    addiu $t2, $t2, 0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addiu $v1, $v1, 0x4
    slt $v0, $t2, $a1
    bne $v0, $zero, .L801B13B4
     addu $a0, $a0, $v1
.L801B13D8:
    lh $t6, 0x2($a0)
    addiu $a0, $a0, 0x4
    blez $t6, .L801B1608
     addu $t2, $zero, $zero
    ori $v0, $zero, 0xE
    subu $t5, $v0, $s4
    lui $t4, 0xFF
    ori $t4, $t4, 0xFFFF
    lui $t7, 0xFF00
    addiu $t1, $a0, 0xA
    addiu $t0, $t3, 0x1D
.L801B1404:
    lui $v0, 0x900
    sw $v0, 0x0($t3)
    lw $v0, 0x4($s2)
    nop
    sw $v0, -0x19($t0)
    lhu $v0, 0x4($t1)
    lui $a1, %hi(odin_lance_stretched_sprite_work)
    lw $a1, %lo(odin_lance_stretched_sprite_work)($a1)
    sh $v0, -0xF($t0)
    lhu $v0, 0x2($t1)
    nop
    sh $v0, -0x7($t0)
    lh $v1, -0x6($t1)
    lw $v0, 0x14($a1)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 9
    mult $v0, $s0
    lhu $a2, 0x6($t1)
    lhu $a3, 0x8($t1)
    andi $a0, $a2, 0xFF
    lhu $v0, 0x0($a1)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, -0x5($t0)
    sh $v0, -0x15($t0)
    lh $v0, -0x6($t1)
    lw $v1, 0x14($a1)
    addu $v0, $v0, $a0
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 9
    mult $v0, $s0
    lhu $v1, 0x4($a1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x3($t0)
    sh $v1, -0xD($t0)
    lh $v1, -0x4($t1)
    lw $v0, 0x14($a1)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 9
    mult $v0, $s0
    lhu $v1, 0x2($a1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, -0x13($t0)
    lw $v0, 0x14($a1)
    andi $a0, $a3, 0xFF
    mult $a0, $v0
    mflo $v0
    sra $v0, $v0, 9
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, -0x3($t0)
    lh $v1, -0x4($t1)
    lw $v0, 0x14($a1)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 9
    mult $v0, $s0
    lhu $v1, 0x6($a1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, -0xB($t0)
    lw $v0, 0x14($a1)
    nop
    mult $a0, $v0
    mflo $v0
    sra $v0, $v0, 9
    mult $v0, $s0
    addiu $t2, $t2, 0x1
    sll $a2, $a2, 16
    sra $a2, $a2, 24
    sll $a3, $a3, 16
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x5($t0)
    lbu $v0, -0x2($t1)
    sra $a3, $a3, 24
    addu $a2, $v0, $a2
    sb $v0, -0x1($t0)
    sb $v0, -0x11($t0)
    sb $a2, 0x7($t0)
    sb $a2, -0x9($t0)
    lbu $v0, 0x0($t1)
    addiu $t1, $t1, 0x14
    addu $a3, $v0, $a3
    sb $v0, -0x8($t0)
    sb $v0, -0x10($t0)
    sb $a3, 0x8($t0)
    sb $a3, 0x0($t0)
    lui $a0, %hi(odin_lance_stretched_sprite_work)
    lw $a0, %lo(odin_lance_stretched_sprite_work)($a0)
    addiu $t0, $t0, 0x28
    lw $v0, 0x8($a0)
    lw $v1, 0x0($t3)
    srav $v0, $v0, $t5
    sll $v0, $v0, 2
    addu $v0, $v0, $s3
    lw $v0, 0x0($v0)
    and $v1, $v1, $t7
    and $v0, $v0, $t4
    or $v1, $v1, $v0
    sw $v1, 0x0($t3)
    lw $v1, 0x8($a0)
    and $a0, $t3, $t4
    srav $v1, $v1, $t5
    sll $v1, $v1, 2
    addu $v1, $v1, $s3
    lw $v0, 0x0($v1)
    nop
    and $v0, $v0, $t7
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
    slt $v0, $t2, $t6
    bne $v0, $zero, .L801B1404
     addiu $t3, $t3, 0x28
.L801B1608:
    addu $v0, $t3, $zero
.L801B160C:
    lw $ra, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
