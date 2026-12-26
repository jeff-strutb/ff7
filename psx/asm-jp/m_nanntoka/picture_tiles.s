# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_nanntoka 801B008C CopyPandorasBoxPicture
# WHAT IT DOES: Copies the picture that was just drawn into the texture memory.
# HOW: Four copy commands: the left 240 columns go to a page of their own, the 80 on the right in three parts under each other beside it, the way
#      the tiles look for them.
# Entry: which place in the order of depth the commands get. Exit: the packet pointer moves on.
.section .text.CopyPandorasBoxPicture, "ax", @progbits
.globl CopyPandorasBoxPicture
CopyPandorasBoxPicture:
    lui $a3, 0xFF
    ori $v1, $zero, 0x5
    ori $v0, $zero, 0x1
    ori $a3, $a3, 0xFFFF
    lui $a1, %hi(pandoras_box_packet_pointer)
    lw $a1, %lo(pandoras_box_packet_pointer)($a1)
    ori $a2, $zero, 0xA8
    sb $v1, 0x3($a1)
    sb $v0, 0x7($a1)
    sb $v1, 0x1B($a1)
    sb $v0, 0x1F($a1)
    sb $v1, 0x33($a1)
    sb $v0, 0x37($a1)
    sb $v1, 0x4B($a1)
    sb $v0, 0x4F($a1)
    lui $t1, %hi(battle_frame)
    lw $t1, %lo(battle_frame)($t1)
    lui $v0, 0x8000
    sw $v0, 0x8($a1)
    sw $v0, 0x20($a1)
    sw $v0, 0x38($a1)
    sw $v0, 0x50($a1)
    lhu $v1, 0x5C($t1)
    sll $a0, $a0, 2
    addiu $v0, $v1, 0xF0
    sh $v1, 0xC($a1)
    sh $v0, 0x54($a1)
    sh $v0, 0x3C($a1)
    sh $v0, 0x24($a1)
    lhu $t0, 0x5E($t1)
    ori $v0, $zero, 0xF0
    sh $v0, 0x14($a1)
    ori $v0, $zero, 0x50
    sh $v0, 0x5C($a1)
    sh $v0, 0x44($a1)
    sh $v0, 0x2C($a1)
    sh $t0, 0x26($a1)
    lhu $v1, 0x26($a1)
    ori $v0, $zero, 0x38
    sh $a2, 0x16($a1)
    sh $v0, 0x5E($a1)
    sh $v0, 0x46($a1)
    sh $v0, 0x2E($a1)
    sh $t0, 0xE($a1)
    addiu $v0, $v1, 0x38
    addiu $v1, $v1, 0x70
    sh $v0, 0x3E($a1)
    ori $v0, $zero, 0x300
    sh $v1, 0x56($a1)
    sh $v0, 0x28($a1)
    lw $v1, 0x0($a1)
    addu $a0, $a0, $t1
    sh $v0, 0x10($a1)
    ori $v0, $zero, 0x350
    sh $v0, 0x40($a1)
    ori $v0, $zero, 0x3A0
    sh $a2, 0x5A($a1)
    sh $a2, 0x42($a1)
    sh $a2, 0x2A($a1)
    lui $a2, 0xFF00
    sh $v0, 0x58($a1)
    sh $zero, 0x12($a1)
    lw $v0, 0x70($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    lw $v0, 0x70($a0)
    and $v1, $a1, $a3
    and $v0, $v0, $a2
    or $v0, $v0, $v1
    sw $v0, 0x70($a0)
    lw $v1, 0x18($a1)
    and $v0, $v0, $a3
    and $v1, $v1, $a2
    or $v1, $v1, $v0
    addiu $v0, $a1, 0x18
    sw $v1, 0x18($a1)
    lw $v1, 0x70($a0)
    and $v0, $v0, $a3
    and $v1, $v1, $a2
    or $v1, $v1, $v0
    sw $v1, 0x70($a0)
    lw $v0, 0x30($a1)
    and $v1, $v1, $a3
    and $v0, $v0, $a2
    or $v0, $v0, $v1
    sw $v0, 0x30($a1)
    addiu $v0, $a1, 0x30
    lw $v1, 0x70($a0)
    and $v0, $v0, $a3
    and $v1, $v1, $a2
    or $v1, $v1, $v0
    sw $v1, 0x70($a0)
    lw $v0, 0x48($a1)
    and $v1, $v1, $a3
    and $v0, $v0, $a2
    or $v0, $v0, $v1
    sw $v0, 0x48($a1)
    addiu $v0, $a1, 0x60
    addiu $a1, $a1, 0x48
    lw $v1, 0x70($a0)
    and $a1, $a1, $a3
    lui $at, %hi(pandoras_box_packet_pointer)
    sw $v0, %lo(pandoras_box_packet_pointer)($at)
    and $v1, $v1, $a2
    or $v1, $v1, $a1
    jr $ra
     sw $v1, 0x70($a0)

# @routine m_nanntoka 801B0240 CutPandorasBoxTiles
# WHAT IT DOES: Cuts the last picture into 21 rows of 40 tiles and gives each one its place, its flight and its part of the texture.
# HOW: The tiles stand where they were on the screen, at four times the screen's distance. Those further out fly further out, all of them towards
#      the player, the upper ones faster. The ten columns on the right are in another place of the texture, in three parts of seven rows. There
#      are 15 turns that the tiles share; each next one may be faster.
# Entry: nothing. Exit: the tiles and the turns.
.section .text.CutPandorasBoxTiles, "ax", @progbits
.globl CutPandorasBoxTiles
CutPandorasBoxTiles:
    addiu $sp, $sp, -0x48
    ori $a0, $zero, 0x2
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x300
    addu $a3, $zero, $zero
    sw $ra, 0x44($sp)
    sw $fp, 0x40($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    jal GetTPage
     sw $s0, 0x20($sp)
    jal ReadGeomScreen
     sll $s3, $v0, 16
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x14
    sll $v0, $v0, 2
    jal ReadGeomOffset
     sw $v0, 0x18($sp)
    addu $s4, $zero, $zero
    addiu $s7, $zero, -0x30
    addu $s6, $zero, $zero
.L801B02A8:
    addu $s2, $zero, $zero
    addu $fp, $s7, $zero
    addiu $s5, $zero, -0x28
    addu $s1, $s6, $zero
.L801B02B8:
    lhu $t1, 0x18($sp)
    nop
    lui $at, %hi(D_801DBEFC)
    addiu $at, $at, %lo(D_801DBEFC)
    addu $at, $at, $s1
    sh $t1, 0x0($at)
    lhu $v0, 0x10($sp)
    sll $s0, $s2, 3
    addiu $v0, $v0, -0x4
    subu $v0, $s0, $v0
    lui $at, %hi(pandoras_box_tiles)
    addiu $at, $at, %lo(pandoras_box_tiles)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lhu $v0, 0x14($sp)
    sll $v1, $s4, 3
    addiu $v0, $v0, -0x4
    subu $v1, $v1, $v0
    lui $at, %hi(D_801DBEFA)
    addiu $at, $at, %lo(D_801DBEFA)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    jal func_80042BE0
     nop
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    lui $at, %hi(D_801DBEFE)
    addiu $at, $at, %lo(D_801DBEFE)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    addu $a1, $v0, $zero
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $a1, $v0
    andi $a0, $a1, 0x3
    sra $v0, $a1, 31
    subu $a0, $fp, $a0
    lui $at, %hi(D_801DBF02)
    addiu $at, $at, %lo(D_801DBF02)
    addu $at, $at, $s1
    sh $a0, 0x0($at)
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $a1, $a1, $v0
    ori $v0, $zero, 0x20
    subu $v0, $v0, $s4
    sll $v0, $v0, 1
    mult $v0, $a1
    addiu $v0, $s2, -0x14
    sra $v0, $v0, 1
    subu $v0, $s5, $v0
    addiu $s5, $s5, 0x2
    addiu $s2, $s2, 0x1
    lui $at, %hi(D_801DBF00)
    addiu $at, $at, %lo(D_801DBF00)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    sll $v0, $s4, 11
    or $v0, $v0, $s0
    lui $at, %hi(D_801DBF08)
    addiu $at, $at, %lo(D_801DBF08)
    addu $at, $at, $s1
    sw $v0, 0x0($at)
    addiu $v0, $v0, 0x8
    or $v0, $v0, $s3
    lui $at, %hi(D_801DBF0C)
    addiu $at, $at, %lo(D_801DBF0C)
    addu $at, $at, $s1
    sw $v0, 0x0($at)
    mflo $v0
    subu $v0, $zero, $v0
    lui $at, %hi(D_801DBF04)
    addiu $at, $at, %lo(D_801DBF04)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    slti $v0, $s2, 0x28
    bne $v0, $zero, .L801B02B8
     addiu $s1, $s1, 0x18
    addiu $s7, $s7, 0x2
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x15
    bne $v0, $zero, .L801B02A8
     addiu $s6, $s6, 0x3C0
    addu $s4, $zero, $zero
    ori $a1, $zero, 0x15
    lui $t0, 0xFFFF
    addu $a3, $zero, $zero
.L801B044C:
    ori $s2, $zero, 0x1E
    addu $s3, $zero, $zero
    sll $a2, $a1, 11
    addiu $a0, $a3, 0x2D0
.L801B045C:
    addiu $s2, $s2, 0x1
    sll $v0, $s3, 3
    addiu $s3, $s3, 0x1
    lui $at, %hi(D_801DBF0C)
    addiu $at, $at, %lo(D_801DBF0C)
    addu $at, $at, $a0
    lw $v1, 0x0($at)
    or $v0, $a2, $v0
    lui $at, %hi(D_801DBF08)
    addiu $at, $at, %lo(D_801DBF08)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    lui $at, %hi(D_801DBF08)
    addiu $at, $at, %lo(D_801DBF08)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    and $v1, $v1, $t0
    addiu $v0, $v0, 0x8
    or $v0, $v0, $v1
    lui $at, %hi(D_801DBF0C)
    addiu $at, $at, %lo(D_801DBF0C)
    addu $at, $at, $a0
    sw $v1, 0x0($at)
    lui $at, %hi(D_801DBF0C)
    addiu $at, $at, %lo(D_801DBF0C)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    slti $v0, $s2, 0x28
    bne $v0, $zero, .L801B045C
     addiu $a0, $a0, 0x18
    addiu $a3, $a3, 0x3C0
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x7
    bne $v0, $zero, .L801B044C
     addiu $a1, $a1, 0x1
    ori $s4, $zero, 0x7
    ori $a1, $zero, 0x15
    lui $t0, 0xFFFF
    ori $a3, $zero, 0x1A40
.L801B04F8:
    ori $s2, $zero, 0x1E
    ori $s3, $zero, 0xA
    sll $a2, $a1, 11
    addiu $a0, $a3, 0x2D0
.L801B0508:
    addiu $s2, $s2, 0x1
    sll $v0, $s3, 3
    addiu $s3, $s3, 0x1
    lui $at, %hi(D_801DBF0C)
    addiu $at, $at, %lo(D_801DBF0C)
    addu $at, $at, $a0
    lw $v1, 0x0($at)
    or $v0, $a2, $v0
    lui $at, %hi(D_801DBF08)
    addiu $at, $at, %lo(D_801DBF08)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    lui $at, %hi(D_801DBF08)
    addiu $at, $at, %lo(D_801DBF08)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    and $v1, $v1, $t0
    addiu $v0, $v0, 0x8
    or $v0, $v0, $v1
    lui $at, %hi(D_801DBF0C)
    addiu $at, $at, %lo(D_801DBF0C)
    addu $at, $at, $a0
    sw $v1, 0x0($at)
    lui $at, %hi(D_801DBF0C)
    addiu $at, $at, %lo(D_801DBF0C)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    slti $v0, $s2, 0x28
    bne $v0, $zero, .L801B0508
     addiu $a0, $a0, 0x18
    addiu $a3, $a3, 0x3C0
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0xE
    bne $v0, $zero, .L801B04F8
     addiu $a1, $a1, 0x1
    ori $s4, $zero, 0xE
    ori $a1, $zero, 0x15
    lui $t0, 0xFFFF
    ori $a3, $zero, 0x3480
.L801B05A4:
    ori $s2, $zero, 0x1E
    ori $s3, $zero, 0x14
    sll $a2, $a1, 11
    addiu $a0, $a3, 0x2D0
.L801B05B4:
    addiu $s2, $s2, 0x1
    sll $v0, $s3, 3
    addiu $s3, $s3, 0x1
    lui $at, %hi(D_801DBF0C)
    addiu $at, $at, %lo(D_801DBF0C)
    addu $at, $at, $a0
    lw $v1, 0x0($at)
    or $v0, $a2, $v0
    lui $at, %hi(D_801DBF08)
    addiu $at, $at, %lo(D_801DBF08)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    lui $at, %hi(D_801DBF08)
    addiu $at, $at, %lo(D_801DBF08)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    and $v1, $v1, $t0
    addiu $v0, $v0, 0x8
    or $v0, $v0, $v1
    lui $at, %hi(D_801DBF0C)
    addiu $at, $at, %lo(D_801DBF0C)
    addu $at, $at, $a0
    sw $v1, 0x0($at)
    lui $at, %hi(D_801DBF0C)
    addiu $at, $at, %lo(D_801DBF0C)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    slti $v0, $s2, 0x28
    bne $v0, $zero, .L801B05B4
     addiu $a0, $a0, 0x18
    addiu $a3, $a3, 0x3C0
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x15
    bne $v0, $zero, .L801B05A4
     addiu $a1, $a1, 0x1
    addu $s4, $zero, $zero
    ori $s0, $zero, 0x90
    ori $s2, $zero, 0x48
    addu $s1, $zero, $zero
.L801B0650:
    lui $v0, %hi(pandoras_box_tile_turns)
    addiu $v0, $v0, %lo(pandoras_box_tile_turns)
    addu $v0, $s1, $v0
    sh $zero, 0x4($v0)
    sh $zero, 0x2($v0)
    lui $at, %hi(pandoras_box_tile_turns)
    addiu $at, $at, %lo(pandoras_box_tile_turns)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    jal func_80042BE0
     addiu $s4, $s4, 0x1
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B068C
     nop
    break 7
.L801B068C:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B06A4
     lui $at, 0x8000
    bne $v0, $at, .L801B06A4
     nop
    break 6
.L801B06A4:
    mfhi $v1
    nop
    subu $v1, $v1, $s2
    lui $at, %hi(pandoras_box_tile_turn_steps)
    addiu $at, $at, %lo(pandoras_box_tile_turn_steps)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    jal func_80042BE0
     nop
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B06D8
     nop
    break 7
.L801B06D8:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B06F0
     lui $at, 0x8000
    bne $v0, $at, .L801B06F0
     nop
    break 6
.L801B06F0:
    mfhi $v1
    nop
    subu $v1, $v1, $s2
    lui $at, %hi(D_801E0E32)
    addiu $at, $at, %lo(D_801E0E32)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    jal func_80042BE0
     nop
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B0724
     nop
    break 7
.L801B0724:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B073C
     lui $at, 0x8000
    bne $v0, $at, .L801B073C
     nop
    break 6
.L801B073C:
    mfhi $v1
    addiu $s0, $s0, 0x60
    slti $v0, $s4, 0xF
    subu $v1, $v1, $s2
    addiu $s2, $s2, 0x30
    lui $at, %hi(D_801E0E34)
    addiu $at, $at, %lo(D_801E0E34)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    bne $v0, $zero, .L801B0650
     addiu $s1, $s1, 0x8
    lw $ra, 0x44($sp)
    lw $fp, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_nanntoka 801B079C DrawPandorasBoxTiles
# WHAT IT DOES: Draws the tiles of the broken picture and moves them on.
# HOW: The 15 turns go on first and give a matrix each. A tile is a square about its own middle. It falls a little faster in every frame and its
#      speed towards the player goes down by a sixteenth. One that is too near or too far out is left out.
# Entry: the working memory. Exit: the packet pointer moves on.
.section .text.DrawPandorasBoxTiles, "ax", @progbits
.globl DrawPandorasBoxTiles
DrawPandorasBoxTiles:
    addiu $sp, $sp, -0x30
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s6, 0x28($sp)
    addu $s6, $zero, $zero
    sw $s2, 0x18($sp)
    lui $s2, %hi(D_801E0DBC)
    addiu $s2, $s2, %lo(D_801E0DBC)
    sw $s4, 0x20($sp)
    addiu $s4, $s2, -0x2
    sw $s3, 0x1C($sp)
    addiu $s3, $s2, -0x4
    sw $s5, 0x24($sp)
    ori $s5, $zero, 0x50
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    addiu $v0, $zero, -0x10
    ori $v1, $zero, 0x10
    sw $ra, 0x2C($sp)
    sh $v0, 0x10($s0)
    sh $v0, 0x12($s0)
    sh $zero, 0x14($s0)
    sh $v1, 0x18($s0)
    sh $v0, 0x1A($s0)
    sh $zero, 0x1C($s0)
    sh $v0, 0x20($s0)
    sh $v1, 0x22($s0)
    sh $zero, 0x24($s0)
    sh $v1, 0x28($s0)
    sh $v1, 0x2A($s0)
    sh $zero, 0x2C($s0)
.L801B0818:
    lui $a0, %hi(pandoras_box_tile_turns)
    addiu $a0, $a0, %lo(pandoras_box_tile_turns)
    addu $a0, $s1, $a0
    jal RotMatrix
     addu $a1, $s0, $s5
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B08A0
     addiu $s5, $s5, 0x20
    lhu $v0, 0x0($s3)
    lui $at, %hi(pandoras_box_tile_turn_steps)
    addiu $at, $at, %lo(pandoras_box_tile_turn_steps)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s3)
    lhu $v0, 0x0($s4)
    lui $at, %hi(D_801E0E32)
    addiu $at, $at, %lo(D_801E0E32)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s4)
    lhu $v0, 0x0($s2)
    lui $at, %hi(D_801E0E34)
    addiu $at, $at, %lo(D_801E0E34)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s2)
.L801B08A0:
    addiu $s2, $s2, 0x8
    addiu $s4, $s4, 0x8
    addiu $s3, $s3, 0x8
    addiu $s6, $s6, 0x1
    slti $v0, $s6, 0xF
    bne $v0, $zero, .L801B0818
     addiu $s1, $s1, 0x8
    lui $t1, %hi(pandoras_box_packet_pointer)
    lw $t1, %lo(pandoras_box_packet_pointer)($t1)
    addu $s6, $zero, $zero
    addiu $s1, $s0, 0x10
    lui $t3, 0xFF
    ori $t3, $t3, 0xFFFF
    lui $s2, 0xFF00
    addu $t7, $zero, $zero
.L801B08DC:
    addu $t2, $zero, $zero
    addu $a3, $t7, $zero
    addiu $t0, $t1, 0x7
.L801B08E8:
    lui $at, %hi(pandoras_box_tiles)
    addiu $at, $at, %lo(pandoras_box_tiles)
    addu $at, $at, $a3
    lh $v0, 0x0($at)
    nop
    sll $v0, $v0, 2
    sw $v0, 0x44($s0)
    lui $at, %hi(D_801DBEFA)
    addiu $at, $at, %lo(D_801DBEFA)
    addu $at, $at, $a3
    lh $v0, 0x0($at)
    nop
    sll $v0, $v0, 2
    sw $v0, 0x48($s0)
    lui $at, %hi(D_801DBEFC)
    addiu $at, $at, %lo(D_801DBEFC)
    addu $at, $at, $a3
    lh $v0, 0x0($at)
    nop
    sw $v0, 0x4C($s0)
    lui $at, %hi(D_801DBEFE)
    addiu $at, $at, %lo(D_801DBEFE)
    addu $at, $at, $a3
    lh $v0, 0x0($at)
    nop
    sll $v0, $v0, 5
    addiu $v0, $v0, 0x50
    addu $v0, $s0, $v0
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
    addiu $v0, $s0, 0x30
    lw $t4, 0x14($v0)
    lw $t5, 0x18($v0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($v0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $v1, $s0, 0x18
    addiu $v0, $s0, 0x20
    lwc2 $0, 0x0($s1)
    lwc2 $1, 0x4($s1)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0AC0
     addiu $v0, $s0, 0xC
    lui $at, %hi(D_801DBF04)
    addiu $at, $at, %lo(D_801DBF04)
    addu $at, $at, $a3
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801DBEFC)
    addiu $at, $at, %lo(D_801DBEFC)
    addu $at, $at, $a3
    lhu $a1, 0x0($at)
    lui $at, %hi(pandoras_box_tiles)
    addiu $at, $at, %lo(pandoras_box_tiles)
    addu $at, $at, $a3
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801DBF00)
    addiu $at, $at, %lo(D_801DBF00)
    addu $at, $at, $a3
    lhu $a0, 0x0($at)
    sll $v0, $v0, 16
    sra $a2, $v0, 16
    addu $a1, $a1, $a2
    sra $v0, $v0, 20
    subu $a2, $a2, $v0
    addu $v1, $v1, $a0
    lui $at, %hi(D_801DBEFA)
    addiu $at, $at, %lo(D_801DBEFA)
    addu $at, $at, $a3
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801DBF02)
    addiu $at, $at, %lo(D_801DBF02)
    addu $at, $at, $a3
    lhu $a0, 0x0($at)
    lui $at, %hi(pandoras_box_tiles)
    addiu $at, $at, %lo(pandoras_box_tiles)
    addu $at, $at, $a3
    sh $v1, 0x0($at)
    lui $at, %hi(D_801DBF02)
    addiu $at, $at, %lo(D_801DBF02)
    addu $at, $at, $a3
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801DBEFC)
    addiu $at, $at, %lo(D_801DBEFC)
    addu $at, $at, $a3
    sh $a1, 0x0($at)
    lui $at, %hi(D_801DBF04)
    addiu $at, $at, %lo(D_801DBF04)
    addu $at, $at, $a3
    sh $a2, 0x0($at)
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0x5
    lui $at, %hi(D_801DBEFA)
    addiu $at, $at, %lo(D_801DBEFA)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    lui $at, %hi(D_801DBF02)
    addiu $at, $at, %lo(D_801DBF02)
    addu $at, $at, $a3
    sh $v1, 0x0($at)
    addiu $v0, $s0, 0xC
.L801B0AC0:
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0xC($s0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0BA8
     addiu $t2, $t2, 0x1
    addiu $a0, $t1, 0x8
    addiu $v1, $t1, 0x10
    addiu $v0, $t1, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    addiu $v0, $s0, 0x28
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    lui $v0, 0x80
    lui $at, %hi(D_801DBF08)
    addiu $at, $at, %lo(D_801DBF08)
    addu $at, $at, $a3
    lw $a2, 0x0($at)
    ori $v0, $v0, 0x8080
    sw $v0, -0x3($t0)
    sw $a2, 0x5($t0)
    lui $at, %hi(D_801DBF0C)
    addiu $at, $at, %lo(D_801DBF0C)
    addu $at, $at, $a3
    lw $v1, 0x0($at)
    addiu $v0, $a2, 0x800
    sw $v0, 0x15($t0)
    addiu $v0, $a2, 0x808
    sw $v0, 0x1D($t0)
    addiu $v0, $t1, 0x20
    sw $v1, 0xD($t0)
    swc2 $14, 0x0($v0)
    ori $v0, $zero, 0x9
    sb $v0, -0x4($t0)
    ori $v0, $zero, 0x2C
    sb $v0, 0x0($t0)
    addiu $t0, $t0, 0x28
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v0, 0x0($t1)
    lw $v1, 0x80($a0)
    and $v0, $v0, $s2
    and $v1, $v1, $t3
    or $v0, $v0, $v1
    and $v1, $t1, $t3
    sw $v0, 0x0($t1)
    lw $v0, 0x80($a0)
    addiu $t1, $t1, 0x28
    and $v0, $v0, $s2
    or $v0, $v0, $v1
    sw $v0, 0x80($a0)
.L801B0BA8:
    slti $v0, $t2, 0x28
    bne $v0, $zero, .L801B08E8
     addiu $a3, $a3, 0x18
    addiu $s6, $s6, 0x1
    slti $v0, $s6, 0x15
    bne $v0, $zero, .L801B08DC
     addiu $t7, $t7, 0x3C0
    lui $at, %hi(pandoras_box_packet_pointer)
    sw $t1, %lo(pandoras_box_packet_pointer)($at)
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_nanntoka 801B0BF8 RunPandorasBoxTiles
# WHAT IT DOES: Runs the tiles of the broken picture.
# HOW: They are gone after 30 frames.
# Entry: nothing. Exit: the packet pointer moves on.
.section .text.RunPandorasBoxTiles, "ax", @progbits
.globl RunPandorasBoxTiles
RunPandorasBoxTiles:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, 0x1F80
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal DrawPandorasBoxTiles
     addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B0C3C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0C3C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0C60
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0C60:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_nanntoka 801B0C74 DrawPandorasBoxFullPicture
# WHAT IT DOES: Draws one of ten pictures over the whole screen, half clear. Nothing known starts it.
# HOW: 170 quads two lines high, one for each line of the screen, so that they cover each other by half. Each takes its line out of a picture 119
#      lines high. The step to the lower corners goes into the halfword after the texture's place, where it has no effect. It ends after 10
#      frames, a picture for each.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawPandorasBoxFullPicture, "ax", @progbits
.globl DrawPandorasBoxFullPicture
DrawPandorasBoxFullPicture:
    addiu $sp, $sp, -0x8
    addu $t2, $zero, $zero
    ori $t1, $zero, 0x140
    addu $t5, $zero, $zero
    sw $s1, 0x4($sp)
    lui $s1, 0x6666
    ori $s1, $s1, 0x6667
    lui $t8, 0x2
    lui $t4, 0x1
    lui $t3, 0xFF
    ori $t3, $t3, 0xFFFF
    lui $t7, 0xFF00
    addu $t0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a3, %hi(pandoras_box_packet_pointer)
    lw $a3, %lo(pandoras_box_packet_pointer)($a3)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s0, 0x0($sp)
    sll $v0, $v0, 5
    addu $t6, $v0, $v1
    lh $v0, 0x2($t6)
    addiu $a2, $a3, 0x7
    sll $v0, $v0, 3
    lui $at, %hi(pandoras_box_picture_edges)
    addiu $at, $at, %lo(pandoras_box_picture_edges)
    addu $at, $at, $v0
    lw $s0, 0x0($at)
    lui $at, %hi(D_801C3E98)
    addiu $at, $at, %lo(D_801C3E98)
    addu $at, $at, $v0
    lw $t9, 0x0($at)
.L801B0CF8:
    lui $a1, 0x60
    ori $a1, $a1, 0x6060
    addu $v1, $t2, $t8
    sw $t2, 0x1($a2)
    addu $t2, $t2, $t4
    addu $v0, $t1, $t8
    mult $t0, $s1
    sw $t1, 0x9($a2)
    addu $t1, $t1, $t4
    sra $a0, $t0, 31
    addiu $t0, $t0, 0x7
    addiu $t5, $t5, 0x1
    sw $v0, 0x19($a2)
    ori $v0, $zero, 0x9
    sb $v0, -0x4($a2)
    ori $v0, $zero, 0x2E
    sw $v1, 0x11($a2)
    sw $a1, -0x3($a2)
    sb $v0, 0x0($a2)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 8
    addu $v1, $s0, $v0
    addu $v0, $t9, $v0
    sw $v1, 0x5($a2)
    addu $v1, $v1, $t4
    sw $v0, 0xD($a2)
    addu $v0, $v0, $t4
    sw $v1, 0x15($a2)
    sw $v0, 0x1D($a2)
    addiu $a2, $a2, 0x28
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($a3)
    lw $v0, 0x80($a0)
    and $v1, $v1, $t7
    and $v0, $v0, $t3
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    and $v1, $a3, $t3
    lw $v0, 0x80($a0)
    nop
    and $v0, $v0, $t7
    or $v0, $v0, $v1
    sw $v0, 0x80($a0)
    slti $v0, $t5, 0xAA
    bne $v0, $zero, .L801B0CF8
     addiu $a3, $a3, 0x28
    lh $v0, 0x2($t6)
    lui $at, %hi(pandoras_box_packet_pointer)
    sw $a3, %lo(pandoras_box_packet_pointer)($at)
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L801B0DD8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($t6)
.L801B0DD8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0DFC
     nop
    lhu $v0, 0x2($t6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($t6)
.L801B0DFC:
    lw $s1, 0x4($sp)
    lw $s0, 0x0($sp)
    addiu $sp, $sp, 0x8
    jr $ra
     nop
