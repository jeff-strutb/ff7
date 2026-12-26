# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800A3020 BackgroundTilesMake
# WHAT IT DOES: Makes the sprites of all the background's tiles for one of the two pictures.
# HOW: Goes through the four layers of the tile map. Layer 1 changes its texture page between runs; in layer 2 every
#      tile has a drawing mode of its own, and its depth is kept in the sprite's red and green, which do not show;
#      layers 3 and 4 are of 32 by 32 and get the number of their first tile written into each run. The states in
#      which a tile shows go to a list beside the sprites.
# Entry: where the 16 by 16 sprites, the 32 by 32 sprites, the states and the drawing modes go.
# Exit: layer2_mode_shift what to take off a tile's number for its mode, layer2_mode_count the modes before layer 3's and
#      smallTileCount the tiles before layer 3's.
.section .text.BackgroundTilesMake, "ax", @progbits
.globl BackgroundTilesMake
BackgroundTilesMake:
    lui $v0, %hi(tile_section)
    lw $v0, %lo(tile_section)($v0)
    addiu $sp, $sp, -0x78
    sw $s2, 0x58($sp)
    addu $s2, $a0, $zero
    sw $s6, 0x68($sp)
    addu $s6, $a1, $zero
    sw $s5, 0x64($sp)
    addu $s5, $a2, $zero
    sw $ra, 0x74($sp)
    sw $fp, 0x70($sp)
    sw $s7, 0x6C($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sh $zero, 0x20($sp)
    sh $zero, 0x28($sp)
    lui $at, %hi(layer2_mode_shift)
    sh $zero, %lo(layer2_mode_shift)($at)
    lui $at, %hi(layer2_mode_count)
    sh $zero, %lo(layer2_mode_count)($at)
    lw $v0, 0x0($v0)
    addu $fp, $a3, $zero
    addiu $s4, $v0, 0x10
    lw $v1, 0x0($v0)
    lw $a0, 0x4($v0)
    addu $s7, $v0, $v1
    addu $v0, $v0, $a0
    sw $v0, 0x18($sp)
.L800A3098:
    lh $v1, 0x0($s4)
    ori $v0, $zero, 0x7FFF
    bne $v1, $v0, .L800A30B0
     ori $v0, $zero, 0x7FFE
    j .L800A31A0
     addiu $s4, $s4, 0x2
.L800A30B0:
    bne $v1, $v0, .L800A30F8
     addu $a0, $fp, $zero
    addu $a1, $zero, $zero
    lw $t0, 0x18($sp)
    ori $a2, $zero, 0x1
    lhu $a3, 0x0($t0)
    addiu $t0, $t0, 0x2
    sw $t0, 0x18($sp)
    jal SetDrawMode
     sw $zero, 0x10($sp)
    lui $v0, %hi(layer2_mode_shift)
    lhu $v0, %lo(layer2_mode_shift)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(layer2_mode_shift)
    sh $v0, %lo(layer2_mode_shift)($at)
    j .L800A3198
     addiu $fp, $fp, 0xC
.L800A30F8:
    lh $v0, 0x4($s4)
    nop
    beq $v0, $zero, .L800A3198
     addu $s3, $v0, $zero
    addiu $s0, $s2, 0xE
    addiu $s1, $s7, 0x6
.L800A3110:
    jal SetSprt16
     addu $a0, $s2, $zero
    addu $a0, $s2, $zero
    jal SetShadeTex
     ori $a1, $zero, 0x1
    addu $a0, $s2, $zero
    jal SetSemiTrans
     addu $a1, $zero, $zero
    ori $t0, $zero, 0x80
    sb $t0, -0xA($s0)
    sb $t0, -0x9($s0)
    sb $t0, -0x8($s0)
    lhu $v0, 0x0($s7)
    addiu $s7, $s7, 0x8
    addiu $s2, $s2, 0x10
    addiu $s5, $s5, 0x2
    addiu $v1, $s3, -0x1
    sh $v0, -0x6($s0)
    lhu $v0, -0x4($s1)
    addu $s3, $v1, $zero
    sh $v0, -0x4($s0)
    lbu $v0, -0x2($s1)
    sll $v1, $v1, 16
    sb $v0, -0x2($s0)
    lhu $t0, 0x20($sp)
    lbu $v0, -0x1($s1)
    addiu $t0, $t0, 0x1
    sh $t0, 0x20($sp)
    sb $v0, -0x1($s0)
    lhu $v0, 0x0($s1)
    addiu $s1, $s1, 0x8
    sh $v0, 0x0($s0)
    bne $v1, $zero, .L800A3110
     addiu $s0, $s0, 0x10
.L800A3198:
    j .L800A3098
     addiu $s4, $s4, 0x6
.L800A31A0:
    lui $v0, %hi(layer2_mode_shift)
    lhu $v0, %lo(layer2_mode_shift)($v0)
    lhu $t0, 0x20($sp)
    lui $v1, %hi(tile_section)
    lw $v1, %lo(tile_section)($v1)
    subu $v0, $t0, $v0
    lui $at, %hi(layer2_mode_shift)
    sh $v0, %lo(layer2_mode_shift)($at)
    lw $v1, 0x0($v1)
    nop
    lw $v0, 0x8($v1)
    nop
    addu $s7, $v1, $v0
.L800A31D4:
    lh $v1, 0x0($s4)
    ori $v0, $zero, 0x7FFF
    bne $v1, $v0, .L800A31EC
     nop
    j .L800A3304
     addiu $s4, $s4, 0x2
.L800A31EC:
    lh $v0, 0x4($s4)
    nop
    beq $v0, $zero, .L800A32FC
     addu $s3, $v0, $zero
    addiu $s1, $s2, 0xE
    addiu $s0, $s7, 0xD
.L800A3204:
    addu $a0, $fp, $zero
    addu $a1, $zero, $zero
    lhu $a3, -0x5($s0)
    ori $a2, $zero, 0x1
    jal SetDrawMode
     sw $zero, 0x10($sp)
    lui $v0, %hi(layer2_mode_count)
    lhu $v0, %lo(layer2_mode_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(layer2_mode_count)
    sh $v0, %lo(layer2_mode_count)($at)
    jal SetSprt16
     addu $a0, $s2, $zero
    addu $a0, $s2, $zero
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lbu $v0, -0x1($s0)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800A3268
     addiu $fp, $fp, 0xC
    addu $a0, $s2, $zero
    j .L800A3270
     addu $a1, $zero, $zero
.L800A3268:
    addu $a0, $s2, $zero
    ori $a1, $zero, 0x1
.L800A3270:
    jal SetSemiTrans
     addiu $s2, $s2, 0x10
    lbu $v0, -0x3($s0)
    nop
    sb $v0, -0xA($s1)
    lhu $v1, -0x3($s0)
    ori $v0, $zero, 0x80
    sb $v0, -0x8($s1)
    srl $v1, $v1, 8
    sb $v1, -0x9($s1)
    lhu $v0, 0x0($s7)
    addiu $v1, $s3, -0x1
    sh $v0, -0x6($s1)
    lhu $v0, -0xB($s0)
    addu $s3, $v1, $zero
    sh $v0, -0x4($s1)
    lbu $v0, -0x9($s0)
    addiu $s7, $s7, 0xE
    sb $v0, -0x2($s1)
    lhu $t0, 0x20($sp)
    lbu $v0, -0x8($s0)
    addiu $t0, $t0, 0x1
    sh $t0, 0x20($sp)
    sb $v0, -0x1($s1)
    lhu $v0, -0x7($s0)
    sll $v1, $v1, 16
    sh $v0, 0x0($s1)
    lbu $v0, -0x1($s0)
    addiu $s1, $s1, 0x10
    sb $v0, 0x0($s5)
    lbu $v0, 0x0($s0)
    addiu $s0, $s0, 0xE
    sb $v0, 0x1($s5)
    bne $v1, $zero, .L800A3204
     addiu $s5, $s5, 0x2
.L800A32FC:
    j .L800A31D4
     addiu $s4, $s4, 0x6
.L800A3304:
    lhu $t0, 0x20($sp)
    lui $v0, %hi(tile_section)
    lw $v0, %lo(tile_section)($v0)
    lui $at, %hi(smallTileCount)
    sh $t0, %lo(smallTileCount)($at)
    lw $v0, 0x0($v0)
    nop
    lw $v1, 0xC($v0)
    ori $s1, $zero, 0x80
    addu $v0, $v0, $v1
    lui $at, %hi(big_tile_source)
    sw $v0, %lo(big_tile_source)($at)
.L800A3334:
    lh $v1, 0x0($s4)
    ori $v0, $zero, 0x7FFF
    bne $v1, $v0, .L800A334C
     ori $v0, $zero, 0x7FFE
    j .L800A34A8
     addiu $s4, $s4, 0x2
.L800A334C:
    bne $v1, $v0, .L800A3380
     addu $a0, $fp, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    lw $t0, 0x18($sp)
    addiu $fp, $fp, 0xC
    lhu $a3, 0x0($t0)
    addiu $t0, $t0, 0x2
    sw $t0, 0x18($sp)
    jal SetDrawMode
     sw $zero, 0x10($sp)
    j .L800A3334
     addiu $s4, $s4, 0x6
.L800A3380:
    lh $v0, 0x4($s4)
    lhu $t0, 0x28($sp)
    addu $s3, $v0, $zero
    beq $v0, $zero, .L800A34A0
     sh $t0, 0x2($s4)
    addiu $s0, $s6, 0xE
.L800A3398:
    jal SetSprt
     addu $a0, $s6, $zero
    addu $a0, $s6, $zero
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lui $v0, %hi(big_tile_source)
    lw $v0, %lo(big_tile_source)($v0)
    nop
    lbu $v0, 0x8($v0)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800A33D4
     addu $a0, $s6, $zero
    j .L800A33D8
     addu $a1, $zero, $zero
.L800A33D4:
    ori $a1, $zero, 0x1
.L800A33D8:
    jal SetSemiTrans
     addiu $s6, $s6, 0x14
    sb $s1, -0xA($s0)
    sb $s1, -0x9($s0)
    sb $s1, -0x8($s0)
    lui $v1, %hi(big_tile_source)
    lw $v1, %lo(big_tile_source)($v1)
    nop
    lhu $v0, 0x0($v1)
    nop
    sh $v0, -0x6($s0)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, -0x4($s0)
    lbu $v0, 0x4($v1)
    nop
    sb $v0, -0x2($s0)
    lui $v0, %hi(big_tile_source)
    lw $v0, %lo(big_tile_source)($v0)
    nop
    lbu $v0, 0x5($v0)
    addiu $a0, $s3, -0x1
    sb $v0, -0x1($s0)
    lui $v1, %hi(big_tile_source)
    lw $v1, %lo(big_tile_source)($v1)
    ori $v0, $zero, 0x20
    sh $v0, 0x2($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($v1)
    addu $s3, $a0, $zero
    sh $v0, 0x0($s0)
    lbu $v0, 0x8($v1)
    sll $a0, $a0, 16
    sb $v0, 0x0($s5)
    lhu $t0, 0x28($sp)
    lui $v0, %hi(big_tile_source)
    lw $v0, %lo(big_tile_source)($v0)
    addiu $t0, $t0, 0x1
    sh $t0, 0x28($sp)
    lbu $v0, 0x9($v0)
    addiu $s0, $s0, 0x14
    sb $v0, 0x1($s5)
    lui $v0, %hi(big_tile_source)
    lw $v0, %lo(big_tile_source)($v0)
    nop
    addiu $v0, $v0, 0xA
    lui $at, %hi(big_tile_source)
    sw $v0, %lo(big_tile_source)($at)
    bne $a0, $zero, .L800A3398
     addiu $s5, $s5, 0x2
.L800A34A0:
    j .L800A3334
     addiu $s4, $s4, 0x6
.L800A34A8:
    ori $s1, $zero, 0x80
.L800A34AC:
    lh $v1, 0x0($s4)
    ori $v0, $zero, 0x7FFF
    beq $v1, $v0, .L800A3618
     ori $v0, $zero, 0x7FFE
    bne $v1, $v0, .L800A34F0
     addu $a0, $fp, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    lw $t0, 0x18($sp)
    addiu $fp, $fp, 0xC
    lhu $a3, 0x0($t0)
    addiu $t0, $t0, 0x2
    sw $t0, 0x18($sp)
    jal SetDrawMode
     sw $zero, 0x10($sp)
    j .L800A34AC
     addiu $s4, $s4, 0x6
.L800A34F0:
    lh $v0, 0x4($s4)
    lhu $t0, 0x28($sp)
    addu $s3, $v0, $zero
    beq $v0, $zero, .L800A3610
     sh $t0, 0x2($s4)
    addiu $s0, $s6, 0xE
.L800A3508:
    jal SetSprt
     addu $a0, $s6, $zero
    addu $a0, $s6, $zero
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lui $v0, %hi(big_tile_source)
    lw $v0, %lo(big_tile_source)($v0)
    nop
    lbu $v0, 0x8($v0)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800A3544
     addu $a0, $s6, $zero
    j .L800A3548
     addu $a1, $zero, $zero
.L800A3544:
    ori $a1, $zero, 0x1
.L800A3548:
    jal SetSemiTrans
     addiu $s6, $s6, 0x14
    sb $s1, -0xA($s0)
    sb $s1, -0x9($s0)
    sb $s1, -0x8($s0)
    lui $v1, %hi(big_tile_source)
    lw $v1, %lo(big_tile_source)($v1)
    nop
    lhu $v0, 0x0($v1)
    nop
    sh $v0, -0x6($s0)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, -0x4($s0)
    lbu $v0, 0x4($v1)
    nop
    sb $v0, -0x2($s0)
    lui $v0, %hi(big_tile_source)
    lw $v0, %lo(big_tile_source)($v0)
    nop
    lbu $v0, 0x5($v0)
    addiu $a0, $s3, -0x1
    sb $v0, -0x1($s0)
    lui $v1, %hi(big_tile_source)
    lw $v1, %lo(big_tile_source)($v1)
    ori $v0, $zero, 0x20
    sh $v0, 0x2($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($v1)
    addu $s3, $a0, $zero
    sh $v0, 0x0($s0)
    lbu $v0, 0x8($v1)
    sll $a0, $a0, 16
    sb $v0, 0x0($s5)
    lhu $t0, 0x28($sp)
    lui $v0, %hi(big_tile_source)
    lw $v0, %lo(big_tile_source)($v0)
    addiu $t0, $t0, 0x1
    sh $t0, 0x28($sp)
    lbu $v0, 0x9($v0)
    addiu $s0, $s0, 0x14
    sb $v0, 0x1($s5)
    lui $v0, %hi(big_tile_source)
    lw $v0, %lo(big_tile_source)($v0)
    nop
    addiu $v0, $v0, 0xA
    lui $at, %hi(big_tile_source)
    sw $v0, %lo(big_tile_source)($at)
    bne $a0, $zero, .L800A3508
     addiu $s5, $s5, 0x2
.L800A3610:
    j .L800A34AC
     addiu $s4, $s4, 0x6
.L800A3618:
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

# @routine field 800A364C BackgroundTilesList
# WHAT IT DOES: Lists the background's tiles that lie on the screen for drawing.
# HOW: Layer 1 goes last in the table, behind everything. Tiles of layer 2 go each to its own depth, with the mode in
#      front of them. Layers 3 and 4 have one depth each; tiles that left the screen come back in at the other side,
#      a layer's width or height away. The drawing area of each lies around them, so that it can scroll by itself.
#      A tile that belongs to a group shows only while the group is in its state. A list is drawn from its last entry
#      to its first, so what is put in last comes first.
# Entry: the buffer of the picture. Exit: the tiles of layers 3 and 4 may have moved.
.section .text.BackgroundTilesList, "ax", @progbits
.globl BackgroundTilesList
BackgroundTilesList:
    addiu $sp, $sp, -0x58
    addu $a3, $a0, $zero
    lui $t5, 0x1
    ori $t5, $t5, 0x24DC
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $v0, %hi(tile_section)
    lw $v0, %lo(tile_section)($v0)
    lui $t2, 0xFF00
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    lw $v0, 0x0($v0)
    lui $t6, %hi(layer2_view)
    addiu $t6, $t6, %lo(layer2_view)
    addiu $t7, $v0, 0x10
    addiu $t1, $v0, 0x14
.L800A3698:
    lh $v1, 0x0($t7)
    ori $v0, $zero, 0x7FFF
    bne $v1, $v0, .L800A36B0
     ori $v0, $zero, 0x7FFE
    j .L800A37D4
     addiu $t7, $t7, 0x2
.L800A36B0:
    bne $v1, $v0, .L800A371C
     nop
    lh $v1, -0x2($t1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    addu $v0, $v0, $t5
    lw $a0, 0x0($v0)
    lw $v1, 0x3FFC($a3)
    and $a0, $a0, $t2
    and $v1, $v1, $t0
    or $a0, $a0, $v1
    sw $a0, 0x0($v0)
    lw $a0, 0x3FFC($a3)
    lh $v1, -0x2($t1)
    and $a0, $a0, $t2
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $t5
    addu $v0, $a3, $v0
    and $v0, $v0, $t0
    or $a0, $a0, $v0
    j .L800A37C8
     sw $a0, 0x3FFC($a3)
.L800A371C:
    lui $a0, %hi(D_80071A4A)
    lh $a0, %lo(D_80071A4A)($a0)
    nop
    addiu $v0, $a0, -0x100
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A37C8
     slt $v0, $v1, $a0
    beq $v0, $zero, .L800A37C8
     nop
    lh $v0, 0x0($t1)
    lhu $t3, -0x2($t1)
    beq $v0, $zero, .L800A37C8
     addu $t4, $v0, $zero
    sll $v0, $t3, 16
.L800A3754:
    sra $a2, $v0, 12
    addu $a1, $a3, $a2
    lh $a0, 0x0($t6)
    lh $v1, 0x491C($a1)
    addiu $v0, $a0, -0x150
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A37B4
     addiu $t3, $t3, 0x1
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A37B8
     addiu $v0, $t4, -0x1
    lw $v0, 0x4914($a1)
    lw $v1, 0x3FFC($a3)
    and $v0, $v0, $t2
    and $v1, $v1, $t0
    or $v0, $v0, $v1
    sw $v0, 0x4914($a1)
    addiu $v0, $a2, 0x4914
    addu $v0, $a3, $v0
    lw $v1, 0x3FFC($a3)
    and $v0, $v0, $t0
    and $v1, $v1, $t2
    or $v1, $v1, $v0
    sw $v1, 0x3FFC($a3)
.L800A37B4:
    addiu $v0, $t4, -0x1
.L800A37B8:
    addu $t4, $v0, $zero
    sll $v0, $v0, 16
    bne $v0, $zero, .L800A3754
     sll $v0, $t3, 16
.L800A37C8:
    addiu $t1, $t1, 0x6
    j .L800A3698
     addiu $t7, $t7, 0x6
.L800A37D4:
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $t5, 0xFF00
    lui $t8, %hi(layer2_mode_shift)
    lh $t8, %lo(layer2_mode_shift)($t8)
.L800A37E8:
    lh $v1, 0x0($t7)
    ori $v0, $zero, 0x7FFF
    bne $v1, $v0, .L800A3800
     nop
    j .L800A396C
     addiu $t7, $t7, 0x2
.L800A3800:
    lui $a0, %hi(D_80071A4A)
    lh $a0, %lo(D_80071A4A)($a0)
    nop
    addiu $v0, $a0, -0x100
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A3964
     slt $v0, $v1, $a0
    beq $v0, $zero, .L800A3964
     nop
    lh $v0, 0x4($t7)
    lhu $t3, 0x2($t7)
    beq $v0, $zero, .L800A3964
     addu $t4, $v0, $zero
    lui $t6, 0x1
    ori $t6, $t6, 0x24DC
.L800A383C:
    sll $v0, $t3, 16
    sra $t1, $v0, 16
    sll $t2, $t1, 4
    addu $a1, $a3, $t2
    lui $a0, %hi(layer2_view)
    lh $a0, %lo(layer2_view)($a0)
    lh $v1, 0x491C($a1)
    addiu $v0, $a0, -0x150
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A3950
     slt $v0, $v1, $a0
    beq $v0, $zero, .L800A3950
     sll $v0, $t1, 1
    addu $v1, $a3, $v0
    lui $at, 0x1
    addu $at, $v1, $at
    lbu $v0, 0xD54($at)
    nop
    andi $v0, $v0, 0x3F
    beq $v0, $zero, .L800A38BC
     nop
    lui $at, 0x1
    addu $at, $v1, $at
    lbu $v1, 0xD55($at)
    lui $at, %hi(D_8009ACE6)
    addiu $at, $at, %lo(D_8009ACE6)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800A3954
     addiu $v0, $t4, -0x1
.L800A38BC:
    lbu $v0, 0x4919($a1)
    lbu $v1, 0x4918($a1)
    sll $v0, $v0, 8
    addu $v1, $v1, $v0
    sll $a2, $v1, 2
    addu $a2, $a2, $a3
    lw $v0, 0x4914($a1)
    lw $v1, 0x0($a2)
    and $v0, $v0, $t5
    and $v1, $v1, $t0
    or $v0, $v0, $v1
    sw $v0, 0x4914($a1)
    addiu $v0, $t2, 0x4914
    addu $v0, $a3, $v0
    lw $a1, 0x0($a2)
    and $v0, $v0, $t0
    and $a1, $a1, $t5
    or $a1, $a1, $v0
    subu $v0, $t1, $t8
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $a0, $v1, $a3
    addu $a0, $a0, $t6
    sw $a1, 0x0($a2)
    and $a1, $a1, $t0
    addu $v1, $v1, $t6
    lw $v0, 0x0($a0)
    addu $v1, $a3, $v1
    and $v0, $v0, $t5
    or $v0, $v0, $a1
    sw $v0, 0x0($a0)
    lw $v0, 0x0($a2)
    and $v1, $v1, $t0
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a2)
.L800A3950:
    addiu $v0, $t4, -0x1
.L800A3954:
    addu $t4, $v0, $zero
    sll $v0, $v0, 16
    bne $v0, $zero, .L800A383C
     addiu $t3, $t3, 0x1
.L800A3964:
    j .L800A37E8
     addiu $t7, $t7, 0x6
.L800A396C:
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lui $v0, %hi(D_8009ACA4)
    addiu $v0, $v0, %lo(D_8009ACA4)
    addu $t1, $v0, $zero
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $t6, 0xFF00
    addiu $v0, $a3, 0x4214
    and $s2, $v0, $t0
    lui $s0, 0x1
    ori $s0, $s0, 0x24DC
    addiu $t5, $t7, 0x4
    lui $a2, 0xFF00
    lhu $v0, 0x0($t1)
    lw $v1, 0x4294($a3)
    lui $t2, %hi(field_lines)
    lw $t2, %lo(field_lines)($t2)
    lui $s1, %hi(smallTileCount)
    lh $s1, %lo(smallTileCount)($s1)
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lw $v0, 0x0($v0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x4294($a3)
    lhu $a0, 0x0($t1)
    addiu $v0, $a3, 0x4294
    sll $a0, $a0, 2
    addu $a0, $a0, $a3
    lw $v1, 0x0($a0)
    and $v0, $v0, $a1
    and $v1, $v1, $a2
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
.L800A39FC:
    lh $v1, 0x0($t7)
    ori $v0, $zero, 0x7FFF
    bne $v1, $v0, .L800A3A58
     ori $v0, $zero, 0x7FFE
    lhu $v0, 0x0($t1)
    lw $v1, 0x4214($a3)
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lw $v0, 0x0($v0)
    and $v1, $v1, $t6
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x4214($a3)
    lhu $v1, 0x0($t1)
    nop
    sll $v1, $v1, 2
    addu $v1, $v1, $a3
    lw $v0, 0x0($v1)
    addiu $t7, $t7, 0x2
    and $v0, $v0, $t6
    or $v0, $v0, $s2
    j .L800A3CD8
     sw $v0, 0x0($v1)
.L800A3A58:
    bne $v1, $v0, .L800A3AEC
     nop
    lh $v0, -0x2($t5)
    lui $a2, %hi(layer2_mode_count)
    lh $a2, %lo(layer2_mode_count)($a2)
    nop
    addu $v0, $v0, $a2
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $a3
    addu $a0, $a0, $s0
    lhu $v0, 0x0($t1)
    lw $v1, 0x0($a0)
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lw $v0, 0x0($v0)
    and $v1, $v1, $t6
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lhu $a1, 0x0($t1)
    lh $v1, -0x2($t5)
    sll $a1, $a1, 2
    addu $a1, $a1, $a3
    addu $v1, $v1, $a2
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    addu $v0, $a3, $v0
    lw $a0, 0x0($a1)
    and $v0, $v0, $t0
    and $a0, $a0, $t6
    or $a0, $a0, $v0
    j .L800A3CCC
     sw $a0, 0x0($a1)
.L800A3AEC:
    lh $v0, 0x0($t5)
    lhu $t3, -0x2($t5)
    beq $v0, $zero, .L800A3CCC
     addu $t4, $v0, $zero
    ori $t8, $zero, 0xE554
.L800A3B00:
    sll $v0, $t3, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $a2, $a3, $v1
    lui $at, 0x1
    addu $at, $a2, $at
    lh $a0, -0x1AA4($at)
    lui $v1, %hi(layer3_view)
    lh $v1, %lo(layer3_view)($v1)
    nop
    addiu $v0, $v1, -0x160
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800A3B4C
     addu $a1, $a0, $zero
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A3B84
     sll $v0, $t3, 16
.L800A3B4C:
    addiu $v0, $v1, -0xA0
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A3B68
     nop
    lhu $v0, 0x18($t2)
    j .L800A3B74
     addu $v0, $a1, $v0
.L800A3B68:
    lhu $v0, 0x18($t2)
    nop
    subu $v0, $a1, $v0
.L800A3B74:
    lui $at, 0x1
    addu $at, $a2, $at
    sh $v0, -0x1AA4($at)
    sll $v0, $t3, 16
.L800A3B84:
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $a2, $a3, $v1
    lui $at, 0x1
    addu $at, $a2, $at
    lh $a0, -0x1AA2($at)
    lui $v1, %hi(D_80071A4E)
    lh $v1, %lo(D_80071A4E)($v1)
    nop
    addiu $v0, $v1, -0x100
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800A3BCC
     addu $a1, $a0, $zero
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A3C04
     sll $v0, $t3, 16
.L800A3BCC:
    addiu $v0, $v1, -0x70
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A3BE8
     nop
    lhu $v0, 0x1A($t2)
    j .L800A3BF4
     addu $v0, $a1, $v0
.L800A3BE8:
    lhu $v0, 0x1A($t2)
    nop
    subu $v0, $a1, $v0
.L800A3BF4:
    lui $at, 0x1
    addu $at, $a2, $at
    sh $v0, -0x1AA2($at)
    sll $v0, $t3, 16
.L800A3C04:
    sra $a1, $v0, 16
    addu $v0, $a1, $s1
    sll $v0, $v0, 1
    addu $v1, $a3, $v0
    lui $at, 0x1
    addu $at, $v1, $at
    lbu $v0, 0xD54($at)
    nop
    andi $v0, $v0, 0x3F
    beq $v0, $zero, .L800A3C5C
     sll $a0, $a1, 2
    lui $at, 0x1
    addu $at, $v1, $at
    lbu $v1, 0xD55($at)
    lui $at, %hi(D_8009ACE6)
    addiu $at, $at, %lo(D_8009ACE6)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800A3CBC
     addiu $v0, $t4, -0x1
.L800A3C5C:
    addu $a0, $a0, $a1
    sll $a0, $a0, 2
    addu $a1, $a0, $a3
    addu $a1, $a1, $t8
    addu $a0, $a0, $t8
    lhu $v0, 0x0($t1)
    lw $v1, 0x0($a1)
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lw $v0, 0x0($v0)
    and $v1, $v1, $t6
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    lhu $v1, 0x0($t1)
    addu $a0, $a3, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a3
    lw $v0, 0x0($v1)
    and $a0, $a0, $t0
    and $v0, $v0, $t6
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
    addiu $v0, $t4, -0x1
.L800A3CBC:
    addu $t4, $v0, $zero
    sll $v0, $v0, 16
    bne $v0, $zero, .L800A3B00
     addiu $t3, $t3, 0x1
.L800A3CCC:
    addiu $t5, $t5, 0x6
    j .L800A39FC
     addiu $t7, $t7, 0x6
.L800A3CD8:
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lui $v0, %hi(D_8009ACA2)
    addiu $v0, $v0, %lo(D_8009ACA2)
    addu $t2, $v0, $zero
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t8, 0xFF00
    addiu $v0, $a3, 0x4254
    and $s4, $v0, $t1
    lui $s1, 0x1
    ori $s1, $s1, 0x24DC
    lui $s2, %hi(layer4_view)
    addiu $s2, $s2, %lo(layer4_view)
    addiu $t6, $t7, 0x4
    lui $a2, 0xFF00
    lhu $v0, 0x0($t2)
    lw $v1, 0x42D4($a3)
    lui $t5, %hi(field_lines)
    lw $t5, %lo(field_lines)($t5)
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lw $v0, 0x0($v0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x42D4($a3)
    lhu $a0, 0x0($t2)
    lui $v0, %hi(smallTileCount)
    lhu $v0, %lo(smallTileCount)($v0)
    sll $a0, $a0, 2
    addu $a0, $a0, $a3
    sll $s3, $v0, 16
    addiu $v0, $a3, 0x42D4
    lw $v1, 0x0($a0)
    and $v0, $v0, $a1
    and $v1, $v1, $a2
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
.L800A3D74:
    lh $v1, 0x0($t7)
    ori $v0, $zero, 0x7FFF
    bne $v1, $v0, .L800A3DD0
     ori $v0, $zero, 0x7FFE
    lhu $v0, 0x0($t2)
    lw $v1, 0x4254($a3)
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lw $v0, 0x0($v0)
    and $v1, $v1, $t8
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x4254($a3)
    lhu $v1, 0x0($t2)
    nop
    sll $v1, $v1, 2
    addu $v1, $v1, $a3
    lw $v0, 0x0($v1)
    nop
    and $v0, $v0, $t8
    or $v0, $v0, $s4
    j .L800A4074
     sw $v0, 0x0($v1)
.L800A3DD0:
    bne $v1, $v0, .L800A3E64
     nop
    lh $v0, -0x2($t6)
    lui $a2, %hi(layer2_mode_count)
    lh $a2, %lo(layer2_mode_count)($a2)
    nop
    addu $v0, $v0, $a2
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $a3
    addu $a0, $a0, $s1
    lhu $v0, 0x0($t2)
    lw $v1, 0x0($a0)
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lw $v0, 0x0($v0)
    and $v1, $v1, $t8
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lhu $a1, 0x0($t2)
    lh $v1, -0x2($t6)
    sll $a1, $a1, 2
    addu $a1, $a1, $a3
    addu $v1, $v1, $a2
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    addu $v0, $a3, $v0
    lw $a0, 0x0($a1)
    and $v0, $v0, $t1
    and $a0, $a0, $t8
    or $a0, $a0, $v0
    j .L800A4068
     sw $a0, 0x0($a1)
.L800A3E64:
    lh $v0, 0x0($t6)
    lhu $t3, -0x2($t6)
    beq $v0, $zero, .L800A4068
     addu $t4, $v0, $zero
    sra $s0, $s3, 16
    ori $t9, $zero, 0xE554
.L800A3E7C:
    sll $v0, $t3, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $a2, $a3, $v1
    lui $at, 0x1
    addu $at, $a2, $at
    lh $a0, -0x1AA4($at)
    lh $v1, 0x0($s2)
    nop
    addiu $v0, $v1, -0x160
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800A3EC4
     addu $a1, $a0, $zero
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A3EFC
     sll $v0, $t3, 16
.L800A3EC4:
    addiu $v0, $v1, -0xA0
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A3EE0
     nop
    lhu $v0, 0x1C($t5)
    j .L800A3EEC
     addu $v0, $a1, $v0
.L800A3EE0:
    lhu $v0, 0x1C($t5)
    nop
    subu $v0, $a1, $v0
.L800A3EEC:
    lui $at, 0x1
    addu $at, $a2, $at
    sh $v0, -0x1AA4($at)
    sll $v0, $t3, 16
.L800A3EFC:
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $a2, $a3, $v1
    lui $at, 0x1
    addu $at, $a2, $at
    lh $a0, -0x1AA2($at)
    lui $v1, %hi(D_80071A52)
    lh $v1, %lo(D_80071A52)($v1)
    nop
    addiu $v0, $v1, -0x100
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800A3F44
     addu $a1, $a0, $zero
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A3F7C
     sll $v0, $t3, 16
.L800A3F44:
    addiu $v0, $v1, -0x70
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A3F60
     nop
    lhu $v0, 0x1E($t5)
    j .L800A3F6C
     addu $v0, $a1, $v0
.L800A3F60:
    lhu $v0, 0x1E($t5)
    nop
    subu $v0, $a1, $v0
.L800A3F6C:
    lui $at, 0x1
    addu $at, $a2, $at
    sh $v0, -0x1AA2($at)
    sll $v0, $t3, 16
.L800A3F7C:
    sra $a2, $v0, 16
    sll $v0, $a2, 2
    addu $v0, $v0, $a2
    sll $t0, $v0, 2
    addu $a0, $a3, $t0
    lh $a1, 0x0($s2)
    lui $at, 0x1
    addu $at, $a0, $at
    lh $v1, -0x1AA4($at)
    addiu $v0, $a1, -0x160
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A4054
     slt $v0, $v1, $a1
    beq $v0, $zero, .L800A4054
     addu $v0, $a2, $s0
    sll $v0, $v0, 1
    addu $v1, $a3, $v0
    lui $at, 0x1
    addu $at, $v1, $at
    lbu $v0, 0xD54($at)
    nop
    andi $v0, $v0, 0x3F
    beq $v0, $zero, .L800A4008
     addu $a0, $a0, $t9
    lui $at, 0x1
    addu $at, $v1, $at
    lbu $v1, 0xD55($at)
    lui $at, %hi(D_8009ACE6)
    addiu $at, $at, %lo(D_8009ACE6)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800A4058
     addiu $v0, $t4, -0x1
.L800A4008:
    lhu $v0, 0x0($t2)
    lw $v1, 0x0($a0)
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lw $v0, 0x0($v0)
    and $v1, $v1, $t8
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    addu $v0, $t0, $t9
    sw $v1, 0x0($a0)
    lhu $a0, 0x0($t2)
    addu $v0, $a3, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $a3
    lw $v1, 0x0($a0)
    and $v0, $v0, $t1
    and $v1, $v1, $t8
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
.L800A4054:
    addiu $v0, $t4, -0x1
.L800A4058:
    addu $t4, $v0, $zero
    sll $v0, $v0, 16
    bne $v0, $zero, .L800A3E7C
     addiu $t3, $t3, 0x1
.L800A4068:
    addiu $t6, $t6, 0x6
    j .L800A3D74
     addiu $t7, $t7, 0x6
.L800A4074:
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
