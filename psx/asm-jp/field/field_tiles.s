# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800A2374 BackgroundTilesMake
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
.L800A23EC:
    lh $v1, 0x0($s4)
    ori $v0, $zero, 0x7FFF
    bne $v1, $v0, .L800A2404
     ori $v0, $zero, 0x7FFE
    j .L800A24F4
     addiu $s4, $s4, 0x2
.L800A2404:
    bne $v1, $v0, .L800A244C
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
    j .L800A24EC
     addiu $fp, $fp, 0xC
.L800A244C:
    lh $v0, 0x4($s4)
    nop
    beq $v0, $zero, .L800A24EC
     addu $s3, $v0, $zero
    addiu $s0, $s2, 0xE
    addiu $s1, $s7, 0x6
.L800A2464:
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
    bne $v1, $zero, .L800A2464
     addiu $s0, $s0, 0x10
.L800A24EC:
    j .L800A23EC
     addiu $s4, $s4, 0x6
.L800A24F4:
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
.L800A2528:
    lh $v1, 0x0($s4)
    ori $v0, $zero, 0x7FFF
    bne $v1, $v0, .L800A2540
     nop
    j .L800A2658
     addiu $s4, $s4, 0x2
.L800A2540:
    lh $v0, 0x4($s4)
    nop
    beq $v0, $zero, .L800A2650
     addu $s3, $v0, $zero
    addiu $s1, $s2, 0xE
    addiu $s0, $s7, 0xD
.L800A2558:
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
    bne $v0, $zero, .L800A25BC
     addiu $fp, $fp, 0xC
    addu $a0, $s2, $zero
    j .L800A25C4
     addu $a1, $zero, $zero
.L800A25BC:
    addu $a0, $s2, $zero
    ori $a1, $zero, 0x1
.L800A25C4:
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
    bne $v1, $zero, .L800A2558
     addiu $s5, $s5, 0x2
.L800A2650:
    j .L800A2528
     addiu $s4, $s4, 0x6
.L800A2658:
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
.L800A2688:
    lh $v1, 0x0($s4)
    ori $v0, $zero, 0x7FFF
    bne $v1, $v0, .L800A26A0
     ori $v0, $zero, 0x7FFE
    j .L800A27FC
     addiu $s4, $s4, 0x2
.L800A26A0:
    bne $v1, $v0, .L800A26D4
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
    j .L800A2688
     addiu $s4, $s4, 0x6
.L800A26D4:
    lh $v0, 0x4($s4)
    lhu $t0, 0x28($sp)
    addu $s3, $v0, $zero
    beq $v0, $zero, .L800A27F4
     sh $t0, 0x2($s4)
    addiu $s0, $s6, 0xE
.L800A26EC:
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
    bne $v0, $zero, .L800A2728
     addu $a0, $s6, $zero
    j .L800A272C
     addu $a1, $zero, $zero
.L800A2728:
    ori $a1, $zero, 0x1
.L800A272C:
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
    bne $a0, $zero, .L800A26EC
     addiu $s5, $s5, 0x2
.L800A27F4:
    j .L800A2688
     addiu $s4, $s4, 0x6
.L800A27FC:
    ori $s1, $zero, 0x80
.L800A2800:
    lh $v1, 0x0($s4)
    ori $v0, $zero, 0x7FFF
    beq $v1, $v0, .L800A296C
     ori $v0, $zero, 0x7FFE
    bne $v1, $v0, .L800A2844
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
    j .L800A2800
     addiu $s4, $s4, 0x6
.L800A2844:
    lh $v0, 0x4($s4)
    lhu $t0, 0x28($sp)
    addu $s3, $v0, $zero
    beq $v0, $zero, .L800A2964
     sh $t0, 0x2($s4)
    addiu $s0, $s6, 0xE
.L800A285C:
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
    bne $v0, $zero, .L800A2898
     addu $a0, $s6, $zero
    j .L800A289C
     addu $a1, $zero, $zero
.L800A2898:
    ori $a1, $zero, 0x1
.L800A289C:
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
    bne $a0, $zero, .L800A285C
     addiu $s5, $s5, 0x2
.L800A2964:
    j .L800A2800
     addiu $s4, $s4, 0x6
.L800A296C:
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

# @routine field 800A29A0 BackgroundTilesList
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
.L800A29EC:
    lh $v1, 0x0($t7)
    ori $v0, $zero, 0x7FFF
    bne $v1, $v0, .L800A2A04
     ori $v0, $zero, 0x7FFE
    j .L800A2B28
     addiu $t7, $t7, 0x2
.L800A2A04:
    bne $v1, $v0, .L800A2A70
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
    j .L800A2B1C
     sw $a0, 0x3FFC($a3)
.L800A2A70:
    lui $a0, %hi(D_800718B2)
    lh $a0, %lo(D_800718B2)($a0)
    nop
    addiu $v0, $a0, -0x100
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A2B1C
     slt $v0, $v1, $a0
    beq $v0, $zero, .L800A2B1C
     nop
    lh $v0, 0x0($t1)
    lhu $t3, -0x2($t1)
    beq $v0, $zero, .L800A2B1C
     addu $t4, $v0, $zero
    sll $v0, $t3, 16
.L800A2AA8:
    sra $a2, $v0, 12
    addu $a1, $a3, $a2
    lh $a0, 0x0($t6)
    lh $v1, 0x491C($a1)
    addiu $v0, $a0, -0x150
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A2B08
     addiu $t3, $t3, 0x1
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A2B0C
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
.L800A2B08:
    addiu $v0, $t4, -0x1
.L800A2B0C:
    addu $t4, $v0, $zero
    sll $v0, $v0, 16
    bne $v0, $zero, .L800A2AA8
     sll $v0, $t3, 16
.L800A2B1C:
    addiu $t1, $t1, 0x6
    j .L800A29EC
     addiu $t7, $t7, 0x6
.L800A2B28:
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $t5, 0xFF00
    lui $t8, %hi(layer2_mode_shift)
    lh $t8, %lo(layer2_mode_shift)($t8)
.L800A2B3C:
    lh $v1, 0x0($t7)
    ori $v0, $zero, 0x7FFF
    bne $v1, $v0, .L800A2B54
     nop
    j .L800A2CC0
     addiu $t7, $t7, 0x2
.L800A2B54:
    lui $a0, %hi(D_800718B2)
    lh $a0, %lo(D_800718B2)($a0)
    nop
    addiu $v0, $a0, -0x100
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A2CB8
     slt $v0, $v1, $a0
    beq $v0, $zero, .L800A2CB8
     nop
    lh $v0, 0x4($t7)
    lhu $t3, 0x2($t7)
    beq $v0, $zero, .L800A2CB8
     addu $t4, $v0, $zero
    lui $t6, 0x1
    ori $t6, $t6, 0x24DC
.L800A2B90:
    sll $v0, $t3, 16
    sra $t1, $v0, 16
    sll $t2, $t1, 4
    addu $a1, $a3, $t2
    lui $a0, %hi(layer2_view)
    lh $a0, %lo(layer2_view)($a0)
    lh $v1, 0x491C($a1)
    addiu $v0, $a0, -0x150
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A2CA4
     slt $v0, $v1, $a0
    beq $v0, $zero, .L800A2CA4
     sll $v0, $t1, 1
    addu $v1, $a3, $v0
    lui $at, 0x1
    addu $at, $v1, $at
    lbu $v0, 0xD54($at)
    nop
    andi $v0, $v0, 0x3F
    beq $v0, $zero, .L800A2C10
     nop
    lui $at, 0x1
    addu $at, $v1, $at
    lbu $v1, 0xD55($at)
    lui $at, %hi(D_8009A336)
    addiu $at, $at, %lo(D_8009A336)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800A2CA8
     addiu $v0, $t4, -0x1
.L800A2C10:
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
.L800A2CA4:
    addiu $v0, $t4, -0x1
.L800A2CA8:
    addu $t4, $v0, $zero
    sll $v0, $v0, 16
    bne $v0, $zero, .L800A2B90
     addiu $t3, $t3, 0x1
.L800A2CB8:
    j .L800A2B3C
     addiu $t7, $t7, 0x6
.L800A2CC0:
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lui $v0, %hi(D_8009A2F4)
    addiu $v0, $v0, %lo(D_8009A2F4)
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
.L800A2D50:
    lh $v1, 0x0($t7)
    ori $v0, $zero, 0x7FFF
    bne $v1, $v0, .L800A2DAC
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
    j .L800A302C
     sw $v0, 0x0($v1)
.L800A2DAC:
    bne $v1, $v0, .L800A2E40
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
    j .L800A3020
     sw $a0, 0x0($a1)
.L800A2E40:
    lh $v0, 0x0($t5)
    lhu $t3, -0x2($t5)
    beq $v0, $zero, .L800A3020
     addu $t4, $v0, $zero
    ori $t8, $zero, 0xE554
.L800A2E54:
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
    beq $v0, $zero, .L800A2EA0
     addu $a1, $a0, $zero
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A2ED8
     sll $v0, $t3, 16
.L800A2EA0:
    addiu $v0, $v1, -0xA0
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A2EBC
     nop
    lhu $v0, 0x18($t2)
    j .L800A2EC8
     addu $v0, $a1, $v0
.L800A2EBC:
    lhu $v0, 0x18($t2)
    nop
    subu $v0, $a1, $v0
.L800A2EC8:
    lui $at, 0x1
    addu $at, $a2, $at
    sh $v0, -0x1AA4($at)
    sll $v0, $t3, 16
.L800A2ED8:
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $a2, $a3, $v1
    lui $at, 0x1
    addu $at, $a2, $at
    lh $a0, -0x1AA2($at)
    lui $v1, %hi(D_800718B6)
    lh $v1, %lo(D_800718B6)($v1)
    nop
    addiu $v0, $v1, -0x100
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800A2F20
     addu $a1, $a0, $zero
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A2F58
     sll $v0, $t3, 16
.L800A2F20:
    addiu $v0, $v1, -0x70
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A2F3C
     nop
    lhu $v0, 0x1A($t2)
    j .L800A2F48
     addu $v0, $a1, $v0
.L800A2F3C:
    lhu $v0, 0x1A($t2)
    nop
    subu $v0, $a1, $v0
.L800A2F48:
    lui $at, 0x1
    addu $at, $a2, $at
    sh $v0, -0x1AA2($at)
    sll $v0, $t3, 16
.L800A2F58:
    sra $a1, $v0, 16
    addu $v0, $a1, $s1
    sll $v0, $v0, 1
    addu $v1, $a3, $v0
    lui $at, 0x1
    addu $at, $v1, $at
    lbu $v0, 0xD54($at)
    nop
    andi $v0, $v0, 0x3F
    beq $v0, $zero, .L800A2FB0
     sll $a0, $a1, 2
    lui $at, 0x1
    addu $at, $v1, $at
    lbu $v1, 0xD55($at)
    lui $at, %hi(D_8009A336)
    addiu $at, $at, %lo(D_8009A336)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800A3010
     addiu $v0, $t4, -0x1
.L800A2FB0:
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
.L800A3010:
    addu $t4, $v0, $zero
    sll $v0, $v0, 16
    bne $v0, $zero, .L800A2E54
     addiu $t3, $t3, 0x1
.L800A3020:
    addiu $t5, $t5, 0x6
    j .L800A2D50
     addiu $t7, $t7, 0x6
.L800A302C:
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lui $v0, %hi(D_8009A2F2)
    addiu $v0, $v0, %lo(D_8009A2F2)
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
.L800A30C8:
    lh $v1, 0x0($t7)
    ori $v0, $zero, 0x7FFF
    bne $v1, $v0, .L800A3124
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
    j .L800A33C8
     sw $v0, 0x0($v1)
.L800A3124:
    bne $v1, $v0, .L800A31B8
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
    j .L800A33BC
     sw $a0, 0x0($a1)
.L800A31B8:
    lh $v0, 0x0($t6)
    lhu $t3, -0x2($t6)
    beq $v0, $zero, .L800A33BC
     addu $t4, $v0, $zero
    sra $s0, $s3, 16
    ori $t9, $zero, 0xE554
.L800A31D0:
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
    beq $v0, $zero, .L800A3218
     addu $a1, $a0, $zero
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A3250
     sll $v0, $t3, 16
.L800A3218:
    addiu $v0, $v1, -0xA0
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A3234
     nop
    lhu $v0, 0x1C($t5)
    j .L800A3240
     addu $v0, $a1, $v0
.L800A3234:
    lhu $v0, 0x1C($t5)
    nop
    subu $v0, $a1, $v0
.L800A3240:
    lui $at, 0x1
    addu $at, $a2, $at
    sh $v0, -0x1AA4($at)
    sll $v0, $t3, 16
.L800A3250:
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $a2, $a3, $v1
    lui $at, 0x1
    addu $at, $a2, $at
    lh $a0, -0x1AA2($at)
    lui $v1, %hi(D_800718BA)
    lh $v1, %lo(D_800718BA)($v1)
    nop
    addiu $v0, $v1, -0x100
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800A3298
     addu $a1, $a0, $zero
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A32D0
     sll $v0, $t3, 16
.L800A3298:
    addiu $v0, $v1, -0x70
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A32B4
     nop
    lhu $v0, 0x1E($t5)
    j .L800A32C0
     addu $v0, $a1, $v0
.L800A32B4:
    lhu $v0, 0x1E($t5)
    nop
    subu $v0, $a1, $v0
.L800A32C0:
    lui $at, 0x1
    addu $at, $a2, $at
    sh $v0, -0x1AA2($at)
    sll $v0, $t3, 16
.L800A32D0:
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
    beq $v0, $zero, .L800A33A8
     slt $v0, $v1, $a1
    beq $v0, $zero, .L800A33A8
     addu $v0, $a2, $s0
    sll $v0, $v0, 1
    addu $v1, $a3, $v0
    lui $at, 0x1
    addu $at, $v1, $at
    lbu $v0, 0xD54($at)
    nop
    andi $v0, $v0, 0x3F
    beq $v0, $zero, .L800A335C
     addu $a0, $a0, $t9
    lui $at, 0x1
    addu $at, $v1, $at
    lbu $v1, 0xD55($at)
    lui $at, %hi(D_8009A336)
    addiu $at, $at, %lo(D_8009A336)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800A33AC
     addiu $v0, $t4, -0x1
.L800A335C:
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
.L800A33A8:
    addiu $v0, $t4, -0x1
.L800A33AC:
    addu $t4, $v0, $zero
    sll $v0, $v0, 16
    bne $v0, $zero, .L800A31D0
     addiu $t3, $t3, 0x1
.L800A33BC:
    addiu $t6, $t6, 0x6
    j .L800A30C8
     addiu $t7, $t7, 0x6
.L800A33C8:
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
