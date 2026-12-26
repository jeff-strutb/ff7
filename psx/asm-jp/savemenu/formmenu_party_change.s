# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine savemenu 801D0574 FadeTileStep
# WHAT IT DOES: Fades the whole picture by one step.
# HOW: A half clear grey tile lies over it. The grey starts at 255 and stays between 0 and 255.
# Entry: how much the grey changes. Exit: the grey now.
.section .text.FadeTileStep, "ax", @progbits
.globl FadeTileStep
FadeTileStep:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x3
    sw $s0, 0x18($sp)
    lui $s0, %hi(next_packet)
    addiu $s0, $s0, %lo(next_packet)
    sw $ra, 0x20($sp)
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x60
    sb $v0, 0x7($v1)
    lw $a0, 0x0($s0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $zero, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $zero, 0xA($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x180
    sh $v0, 0xC($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0xE8
    sh $v0, 0xE($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(fade_grey)
    lw $v0, %lo(fade_grey)($v0)
    nop
    sb $v0, 0x4($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(fade_grey)
    lw $v0, %lo(fade_grey)($v0)
    nop
    sb $v0, 0x5($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(fade_grey)
    lw $v0, %lo(fade_grey)($v0)
    nop
    sb $v0, 0x6($v1)
    lw $a1, 0x0($s0)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0x10
    jal AddPrim
     sw $v0, 0x0($s0)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $v0, $zero, 0xFF
    ori $a2, $zero, 0x5F
    addiu $a3, $sp, 0x10
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $v0, 0x14($sp)
    jal DrawModeAdd
     sh $v0, 0x16($sp)
    lui $v0, %hi(fade_grey)
    lw $v0, %lo(fade_grey)($v0)
    nop
    addu $v0, $v0, $s1
    lui $at, %hi(fade_grey)
    sw $v0, %lo(fade_grey)($at)
    bgez $v0, .L801D06AC
     nop
    lui $at, %hi(fade_grey)
    sw $zero, %lo(fade_grey)($at)
.L801D06AC:
    lui $v0, %hi(fade_grey)
    lw $v0, %lo(fade_grey)($v0)
    nop
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L801D06CC
     ori $v0, $zero, 0xFF
    lui $at, %hi(fade_grey)
    sw $v0, %lo(fade_grey)($at)
.L801D06CC:
    lui $v0, %hi(fade_grey)
    lw $v0, %lo(fade_grey)($v0)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine savemenu 801D2D44 FadeLoadTileStep
# WHAT IT DOES: Fades the whole picture by one step.
# HOW: A half clear grey tile lies over it. The grey starts at 255 and stays between 0 and 255.
# Entry: how much the grey changes. Exit: the grey now.
.section .text.FadeLoadTileStep, "ax", @progbits
.globl FadeLoadTileStep
FadeLoadTileStep:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x3
    sw $s0, 0x18($sp)
    lui $s0, %hi(next_packet)
    addiu $s0, $s0, %lo(next_packet)
    sw $ra, 0x20($sp)
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x60
    sb $v0, 0x7($v1)
    lw $a0, 0x0($s0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $zero, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $zero, 0xA($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x180
    sh $v0, 0xC($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0xE8
    sh $v0, 0xE($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(load_fade_grey)
    lw $v0, %lo(load_fade_grey)($v0)
    nop
    sb $v0, 0x4($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(load_fade_grey)
    lw $v0, %lo(load_fade_grey)($v0)
    nop
    sb $v0, 0x5($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(load_fade_grey)
    lw $v0, %lo(load_fade_grey)($v0)
    nop
    sb $v0, 0x6($v1)
    lw $a1, 0x0($s0)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0x10
    jal AddPrim
     sw $v0, 0x0($s0)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $v0, $zero, 0xFF
    ori $a2, $zero, 0x5F
    addiu $a3, $sp, 0x10
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $v0, 0x14($sp)
    jal DrawModeAdd
     sh $v0, 0x16($sp)
    lui $v0, %hi(load_fade_grey)
    lw $v0, %lo(load_fade_grey)($v0)
    nop
    addu $v0, $v0, $s1
    lui $at, %hi(load_fade_grey)
    sw $v0, %lo(load_fade_grey)($at)
    bgez $v0, .L801D2E7C
     nop
    lui $at, %hi(load_fade_grey)
    sw $zero, %lo(load_fade_grey)($at)
.L801D2E7C:
    lui $v0, %hi(load_fade_grey)
    lw $v0, %lo(load_fade_grey)($v0)
    nop
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L801D2E9C
     ori $v0, $zero, 0xFF
    lui $at, %hi(load_fade_grey)
    sw $v0, %lo(load_fade_grey)($at)
.L801D2E9C:
    lui $v0, %hi(load_fade_grey)
    lw $v0, %lo(load_fade_grey)($v0)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
