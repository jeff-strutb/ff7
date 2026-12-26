# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8001281C FadeSetBlend
# WHAT IT DOES: Sets how the fade's colour is blended with the picture.
# HOW: Writes the blend into the drawing mode that stands in front of each picture's tiles.
# Entry: 1 to add the colour, 2 to take it away. Exit: fade_covers.
.section .text.FadeSetBlend, "ax", @progbits
.globl FadeSetBlend
FadeSetBlend:
    addiu $sp, $sp, -0x28
    addu $a1, $a0, $zero
    addu $a0, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    jal GetTPage
     sw $s0, 0x18($sp)
    lui $s1, %hi(fade_covers)
    addiu $s1, $s1, %lo(fade_covers)
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    andi $s0, $v0, 0xFFFF
    addu $a3, $s0, $zero
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addiu $a0, $s1, 0x30
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $s0, $zero
    jal SetDrawMode
     sw $zero, 0x10($sp)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 80012894 FadeInit
# WHAT IT DOES: Sets up the tiles of the fade.
# HOW: Two tiles for each of the two pictures, 160 by 224, black, side by side.
# Entry: nothing. Exit: fade_covers.
.section .text.FadeInit, "ax", @progbits
.globl FadeInit
FadeInit:
    addiu $sp, $sp, -0x30
    sw $s5, 0x24($sp)
    addu $s5, $zero, $zero
    sw $s3, 0x1C($sp)
    lui $s3, %hi(D_800996C4)
    addiu $s3, $s3, %lo(D_800996C4)
    sw $s6, 0x28($sp)
    addu $s6, $s3, $zero
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $ra, 0x2C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L800128CC:
    addu $s2, $zero, $zero
    addu $s1, $s4, $zero
    addu $s0, $s3, $zero
.L800128D8:
    jal SetTile
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $a0, $s0, $zero
    jal SetShadeTex
     ori $a1, $zero, 0x1
    addu $v0, $s1, $s6
    addiu $s1, $s1, 0x10
    addiu $s2, $s2, 0x1
    ori $a0, $zero, 0xA0
    ori $v1, $zero, 0xE0
    sb $zero, 0x4($v0)
    sb $zero, 0x5($v0)
    sb $zero, 0x6($v0)
    sh $a0, 0xC($v0)
    sh $v1, 0xE($v0)
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L800128D8
     addiu $s0, $s0, 0x10
    addiu $s3, $s3, 0x30
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x2
    bne $v0, $zero, .L800128CC
     addiu $s4, $s4, 0x30
    lui $at, %hi(D_800996CC)
    sh $zero, %lo(D_800996CC)($at)
    lui $at, %hi(D_800996CE)
    sh $zero, %lo(D_800996CE)($at)
    lui $at, %hi(D_800996DC)
    sh $a0, %lo(D_800996DC)($at)
    lui $at, %hi(D_800996DE)
    sh $zero, %lo(D_800996DE)($at)
    lui $at, %hi(D_800996FC)
    sh $zero, %lo(D_800996FC)($at)
    lui $at, %hi(D_800996FE)
    sh $zero, %lo(D_800996FE)($at)
    lui $at, %hi(D_8009970C)
    sh $a0, %lo(D_8009970C)($at)
    lui $at, %hi(D_8009970E)
    sh $zero, %lo(D_8009970E)($at)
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

# @routine main 800129AC ScreenCopyToOther
# WHAT IT DOES: Copies the picture that is shown to the place of the other one.
# HOW: Moves it inside the picture memory and waits until that is done.
# Entry: screen_buffer says which is shown. Exit: nothing.
.section .text.ScreenCopyToOther, "ax", @progbits
.globl ScreenCopyToOther
ScreenCopyToOther:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    lui $a3, %hi(display_settings)
    addiu $a3, $a3, %lo(display_settings)
    sw $ra, 0x10($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    sll $a0, $a0, 2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x1
    sll $a1, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    lui $at, %hi(display_settings)
    addiu $at, $at, %lo(display_settings)
    addu $at, $at, $a1
    lh $a1, 0x0($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_8007E1CE)
    addiu $at, $at, %lo(D_8007E1CE)
    addu $at, $at, $v1
    lh $a2, 0x0($at)
    jal MoveImage
     addu $a0, $a0, $a3
.L80012A48:
    jal DrawSync
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L80012A48
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80012A68 FadeDrawGrey
# WHAT IT DOES: Lays one grey over the picture.
# HOW: Empties the picture's list, colours its two tiles and links them behind the drawing mode.
# Entry: the grey. Exit: the list at fade_lists.
.section .text.FadeDrawGrey, "ax", @progbits
.globl FadeDrawGrey
FadeDrawGrey:
    addiu $sp, $sp, -0x38
    sw $s0, 0x28($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x2C($sp)
    lui $s1, %hi(fade_lists)
    addiu $s1, $s1, %lo(fade_lists)
    lui $a0, %hi(screen_buffer)
    lhu $a0, %lo(screen_buffer)($a0)
    ori $a1, $zero, 0x1
    sw $ra, 0x30($sp)
    sll $a0, $a0, 16
    sra $a0, $a0, 14
    jal ClearOTagR
     addu $a0, $a0, $s1
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_800996C8)
    addiu $at, $at, %lo(D_800996C8)
    addu $at, $at, $v0
    sb $s0, 0x0($at)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_800996C9)
    addiu $at, $at, %lo(D_800996C9)
    addu $at, $at, $v0
    sb $s0, 0x0($at)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    lui $a2, %hi(D_800996C4)
    addiu $a2, $a2, %lo(D_800996C4)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_800996CA)
    addiu $at, $at, %lo(D_800996CA)
    addu $at, $at, $v0
    sb $s0, 0x0($at)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    addiu $t1, $a2, 0x10
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $t1
    sb $s0, 0x4($v0)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    lui $a3, 0xFF
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $t1
    sb $s0, 0x5($v0)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    ori $a3, $a3, 0xFFFF
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $t1
    sb $s0, 0x6($v0)
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    lui $t0, 0xFF00
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 4
    addu $a0, $a0, $a2
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    lw $v1, 0x0($a0)
    lui $a1, %hi(screen_buffer)
    lhu $a1, %lo(screen_buffer)($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    addu $v0, $v0, $s1
    and $v1, $v1, $t0
    sll $a1, $a1, 16
    sra $a1, $a1, 14
    lw $v0, 0x0($v0)
    addu $a1, $a1, $s1
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $a0, 0x0($a1)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    and $a0, $a0, $t0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $a2
    and $v0, $v0, $a3
    or $a0, $a0, $v0
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    sw $a0, 0x0($a1)
    lui $a1, %hi(screen_buffer)
    lhu $a1, %lo(screen_buffer)($a1)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 4
    addu $a0, $a0, $t1
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    addu $v0, $v0, $s1
    sll $a1, $a1, 16
    sra $a1, $a1, 14
    addu $a1, $a1, $s1
    lw $v1, 0x0($a0)
    lw $v0, 0x0($v0)
    and $v1, $v1, $t0
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $a0, 0x0($a1)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    and $a0, $a0, $t0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $a2
    addiu $v0, $v0, 0x10
    and $v0, $v0, $a3
    or $a0, $a0, $v0
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    addiu $a2, $a2, -0xC
    sw $a0, 0x0($a1)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 4
    addu $a0, $a0, $a2
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    addu $v0, $v0, $s1
    lw $v1, 0x0($a0)
    lw $v0, 0x0($v0)
    and $v1, $v1, $t0
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lui $a0, %hi(screen_buffer)
    lhu $a0, %lo(screen_buffer)($a0)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    sll $a0, $a0, 16
    sra $a0, $a0, 14
    addu $a0, $a0, $s1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $a2
    lw $a1, 0x0($a0)
    and $v0, $v0, $a3
    and $a1, $a1, $t0
    or $a1, $a1, $v0
    sw $a1, 0x0($a0)
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine main 80012D8C FadeDrawAtLevel
# WHAT IT DOES: Lays a colour over the picture, as strong as the fade has got.
# HOW: Each part of the colour is taken times the level by 256. Then as the routine before it.
# Entry: red, green, blue. Exit: the list at fade_lists.
.section .text.FadeDrawAtLevel, "ax", @progbits
.globl FadeDrawAtLevel
FadeDrawAtLevel:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a2, $zero
    sw $s2, 0x18($sp)
    lui $s2, %hi(fade_lists)
    addiu $s2, $s2, %lo(fade_lists)
    lui $a0, %hi(screen_buffer)
    lhu $a0, %lo(screen_buffer)($a0)
    ori $a1, $zero, 0x1
    sw $ra, 0x20($sp)
    sll $a0, $a0, 16
    sra $a0, $a0, 14
    jal ClearOTagR
     addu $a0, $a0, $s2
    lui $a1, %hi(field_fade_amount)
    addiu $a1, $a1, %lo(field_fade_amount)
    sll $s0, $s0, 16
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    lhu $v0, 0x0($a1)
    sra $s0, $s0, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $s0
    lui $t0, %hi(D_800996C4)
    addiu $t0, $t0, %lo(D_800996C4)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    mflo $a0
    bgez $a0, .L80012E28
     addu $v1, $v0, $t0
    addiu $a0, $a0, 0xFF
.L80012E28:
    sra $v0, $a0, 8
    sb $v0, 0x4($v1)
    sll $v1, $s1, 16
    lui $a0, %hi(screen_buffer)
    lhu $a0, %lo(screen_buffer)($a0)
    lhu $v0, 0x0($a1)
    sra $a3, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $a3
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    mflo $v1
    bgez $v1, .L80012E74
     addu $a0, $v0, $t0
    addiu $v1, $v1, 0xFF
.L80012E74:
    sra $v0, $v1, 8
    sll $v1, $s3, 16
    sb $v0, 0x5($a0)
    lui $a0, %hi(screen_buffer)
    lhu $a0, %lo(screen_buffer)($a0)
    lhu $v0, 0x0($a1)
    sra $a2, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $a2
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    mflo $v1
    bgez $v1, .L80012EC0
     addu $a0, $v0, $t0
    addiu $v1, $v1, 0xFF
.L80012EC0:
    sra $v0, $v1, 8
    sb $v0, 0x6($a0)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    lhu $v0, 0x0($a1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $s0
    addiu $t1, $t0, 0x10
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    mflo $a0
    bgez $a0, .L80012F0C
     addu $v1, $v0, $t1
    addiu $a0, $a0, 0xFF
.L80012F0C:
    sra $v0, $a0, 8
    sb $v0, 0x4($v1)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    lhu $v0, 0x0($a1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $a3
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    mflo $a0
    bgez $a0, .L80012F54
     addu $v1, $v0, $t1
    addiu $a0, $a0, 0xFF
.L80012F54:
    sra $v0, $a0, 8
    sb $v0, 0x5($v1)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    lhu $v0, 0x0($a1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $a2
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    mflo $a0
    bgez $a0, .L80012F9C
     addu $v1, $v0, $t1
    addiu $a0, $a0, 0xFF
.L80012F9C:
    lui $a2, 0xFF
    sra $v0, $a0, 8
    ori $a2, $a2, 0xFFFF
    sb $v0, 0x6($v1)
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    lui $a3, 0xFF00
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 4
    addu $a0, $a0, $t0
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    lw $v1, 0x0($a0)
    lui $a1, %hi(screen_buffer)
    lhu $a1, %lo(screen_buffer)($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    addu $v0, $v0, $s2
    and $v1, $v1, $a3
    sll $a1, $a1, 16
    sra $a1, $a1, 14
    lw $v0, 0x0($v0)
    addu $a1, $a1, $s2
    and $v0, $v0, $a2
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $a0, 0x0($a1)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    and $a0, $a0, $a3
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $t0
    and $v0, $v0, $a2
    or $a0, $a0, $v0
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    sw $a0, 0x0($a1)
    lui $a1, %hi(screen_buffer)
    lhu $a1, %lo(screen_buffer)($a1)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 4
    addu $a0, $a0, $t1
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    addu $v0, $v0, $s2
    sll $a1, $a1, 16
    sra $a1, $a1, 14
    addu $a1, $a1, $s2
    lw $v1, 0x0($a0)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a3
    and $v0, $v0, $a2
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $a0, 0x0($a1)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    and $a0, $a0, $a3
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $t0
    addiu $v0, $v0, 0x10
    and $v0, $v0, $a2
    or $a0, $a0, $v0
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    addiu $t0, $t0, -0xC
    sw $a0, 0x0($a1)
    lui $a1, %hi(screen_buffer)
    lhu $a1, %lo(screen_buffer)($a1)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 4
    addu $a0, $a0, $t0
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    addu $v0, $v0, $s2
    sll $a1, $a1, 16
    sra $a1, $a1, 14
    addu $a1, $a1, $s2
    lw $v1, 0x0($a0)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a3
    and $v0, $v0, $a2
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $a0, 0x0($a1)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    and $a0, $a0, $a3
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $t0
    and $v0, $v0, $a2
    or $a0, $a0, $v0
    sw $a0, 0x0($a1)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 80013194 FadeDrawColour
# WHAT IT DOES: Lays a colour over the picture as it is.
# HOW: Empties the picture's list, colours its two tiles and links them behind the drawing mode.
# Entry: red, green, blue. Exit: the list at fade_lists.
.section .text.FadeDrawColour, "ax", @progbits
.globl FadeDrawColour
FadeDrawColour:
    addiu $sp, $sp, -0x40
    sw $s1, 0x2C($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x30($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x34($sp)
    addu $s3, $a2, $zero
    sw $s0, 0x28($sp)
    lui $s0, %hi(fade_lists)
    addiu $s0, $s0, %lo(fade_lists)
    lui $a0, %hi(screen_buffer)
    lhu $a0, %lo(screen_buffer)($a0)
    ori $a1, $zero, 0x1
    sw $ra, 0x38($sp)
    sll $a0, $a0, 16
    sra $a0, $a0, 14
    jal ClearOTagR
     addu $a0, $a0, $s0
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_800996C8)
    addiu $at, $at, %lo(D_800996C8)
    addu $at, $at, $v0
    sb $s1, 0x0($at)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_800996C9)
    addiu $at, $at, %lo(D_800996C9)
    addu $at, $at, $v0
    sb $s2, 0x0($at)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    lui $a2, %hi(D_800996C4)
    addiu $a2, $a2, %lo(D_800996C4)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_800996CA)
    addiu $at, $at, %lo(D_800996CA)
    addu $at, $at, $v0
    sb $s3, 0x0($at)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    addiu $t1, $a2, 0x10
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $t1
    sb $s1, 0x4($v0)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    lui $a3, 0xFF
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $t1
    sb $s2, 0x5($v0)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    ori $a3, $a3, 0xFFFF
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $t1
    sb $s3, 0x6($v0)
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    lui $t0, 0xFF00
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 4
    addu $a0, $a0, $a2
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    lw $v1, 0x0($a0)
    lui $a1, %hi(screen_buffer)
    lhu $a1, %lo(screen_buffer)($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    addu $v0, $v0, $s0
    and $v1, $v1, $t0
    sll $a1, $a1, 16
    sra $a1, $a1, 14
    lw $v0, 0x0($v0)
    addu $a1, $a1, $s0
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $a0, 0x0($a1)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    and $a0, $a0, $t0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $a2
    and $v0, $v0, $a3
    or $a0, $a0, $v0
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    sw $a0, 0x0($a1)
    lui $a1, %hi(screen_buffer)
    lhu $a1, %lo(screen_buffer)($a1)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 4
    addu $a0, $a0, $t1
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    addu $v0, $v0, $s0
    sll $a1, $a1, 16
    sra $a1, $a1, 14
    addu $a1, $a1, $s0
    lw $v1, 0x0($a0)
    lw $v0, 0x0($v0)
    and $v1, $v1, $t0
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $a0, 0x0($a1)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    and $a0, $a0, $t0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $a2
    addiu $v0, $v0, 0x10
    and $v0, $v0, $a3
    or $a0, $a0, $v0
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    addiu $a2, $a2, -0xC
    sw $a0, 0x0($a1)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 4
    addu $a0, $a0, $a2
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    addu $v0, $v0, $s0
    lw $v1, 0x0($a0)
    lw $v0, 0x0($v0)
    and $v1, $v1, $t0
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lui $a0, %hi(screen_buffer)
    lhu $a0, %lo(screen_buffer)($a0)
    lui $v1, %hi(screen_buffer)
    lhu $v1, %lo(screen_buffer)($v1)
    sll $a0, $a0, 16
    sra $a0, $a0, 14
    addu $a0, $a0, $s0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $a2
    lw $a1, 0x0($a0)
    and $v0, $v0, $a3
    and $a1, $a1, $t0
    or $a1, $a1, $v0
    sw $a1, 0x0($a0)
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine main 800134D0 LowerFadeAmount
# WHAT IT DOES: Moves a fade towards the clear picture.
# HOW: Takes the speed off the level. At 0, or when moviePlaying is 1, the fade is over.
# Entry: the fade. Exit: the level; the kind is 0 at the end.
.section .text.LowerFadeAmount, "ax", @progbits
.globl LowerFadeAmount
LowerFadeAmount:
    lui $v0, %hi(field_fade_amount)
    lhu $v0, %lo(field_fade_amount)($v0)
    lui $v1, %hi(field_fade_speed)
    lhu $v1, %lo(field_fade_speed)($v1)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(field_fade_amount)
    sh $v0, %lo(field_fade_amount)($at)
    lui $v0, %hi(field_fade_amount)
    lhu $v0, %lo(field_fade_amount)($v0)
    lui $at, %hi(field_map_hidden)
    sb $zero, %lo(field_map_hidden)($at)
    sll $v0, $v0, 16
    blez $v0, .L80013528
     nop
    lui $v0, %hi(moviePlaying)
    lhu $v0, %lo(moviePlaying)($v0)
    ori $v1, $zero, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L80013538
     nop
.L80013528:
    lui $at, %hi(field_fade_mode)
    sh $zero, %lo(field_fade_mode)($at)
    lui $at, %hi(field_fade_amount)
    sh $zero, %lo(field_fade_amount)($at)
.L80013538:
    jr $ra
     nop

# @routine main 80013540 RaiseFadeAmount
# WHAT IT DOES: Moves a fade towards the full colour.
# HOW: Adds the speed to the level and stops at 255.
# Entry: the fade. Exit: the level.
.section .text.RaiseFadeAmount, "ax", @progbits
.globl RaiseFadeAmount
RaiseFadeAmount:
    lui $v0, %hi(field_map_hidden)
    addiu $v0, $v0, %lo(field_map_hidden)
    sb $zero, 0x0($v0)
    lui $v0, %hi(field_fade_amount)
    lhu $v0, %lo(field_fade_amount)($v0)
    lui $v1, %hi(field_fade_speed)
    lhu $v1, %lo(field_fade_speed)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(field_fade_amount)
    sh $v0, %lo(field_fade_amount)($at)
    lui $v0, %hi(field_fade_amount)
    lhu $v0, %lo(field_fade_amount)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L80013594
     ori $v0, $zero, 0xFF
    lui $at, %hi(field_fade_amount)
    sh $v0, %lo(field_fade_amount)($at)
.L80013594:
    jr $ra
     nop

# @routine main 8001359C GetFadeStepValue
# WHAT IT DOES: Finds a value on the way from one to another.
# HOW: The distance times the step by the number of steps, added to the first.
# Entry: the first and the last value, the step, how many steps. Exit: the value.
.section .text.GetFadeStepValue, "ax", @progbits
.globl GetFadeStepValue
GetFadeStepValue:
    subu $a1, $a1, $a0
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    mult $a1, $a2
    mflo $v0
    sll $a3, $a3, 16
    sra $a3, $a3, 16
    div $zero, $v0, $a3
    bne $a3, $zero, .L800135D0
     nop
    break 7
.L800135D0:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L800135E8
     lui $at, 0x8000
    bne $v0, $at, .L800135E8
     nop
    break 6
.L800135E8:
    mflo $v0
    nop
    addu $a0, $a0, $v0
    sll $a0, $a0, 16
    jr $ra
     sra $v0, $a0, 16

# @routine main 80013600 FadeStepColour
# WHAT IT DOES: Moves a fade from one colour to another on by one step.
# HOW: Each part of the colour goes from its start to its goal by the count of steps. At the end the
#      goal becomes the start, so the colour stays.
# Entry: the fade. Exit: the colour now, and the tiles in the list.
.section .text.FadeStepColour, "ax", @progbits
.globl FadeStepColour
FadeStepColour:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(field_map_hidden)
    addiu $v0, $v0, %lo(field_map_hidden)
    sw $ra, 0x10($sp)
    sb $zero, 0x0($v0)
    lui $v0, %hi(field_fade_amount)
    lhu $v0, %lo(field_fade_amount)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(field_fade_amount)
    sh $v0, %lo(field_fade_amount)($at)
    lui $v0, %hi(field_fade_amount)
    lhu $v0, %lo(field_fade_amount)($v0)
    nop
    lui $v0, %hi(field_fade_amount)
    lhu $v0, %lo(field_fade_amount)($v0)
    lui $v1, %hi(field_fade_speed)
    lhu $v1, %lo(field_fade_speed)($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800136B4
     nop
    lui $v0, %hi(D_8009A2A2)
    lhu $v0, %lo(D_8009A2A2)($v0)
    nop
    lui $at, %hi(field_fade_from_red)
    sh $v0, %lo(field_fade_from_red)($at)
    lui $v0, %hi(D_8009A2A4)
    lhu $v0, %lo(D_8009A2A4)($v0)
    nop
    lui $at, %hi(field_fade_from_green)
    sh $v0, %lo(field_fade_from_green)($at)
    lui $v0, %hi(D_8009A2A6)
    lhu $v0, %lo(D_8009A2A6)($v0)
    nop
    lui $at, %hi(field_fade_from_blue)
    sh $v0, %lo(field_fade_from_blue)($at)
    lui $v0, %hi(field_fade_speed)
    lhu $v0, %lo(field_fade_speed)($v0)
    nop
    lui $at, %hi(field_fade_amount)
    sh $v0, %lo(field_fade_amount)($at)
.L800136B4:
    lui $a0, %hi(field_fade_from_red)
    lhu $a0, %lo(field_fade_from_red)($a0)
    lui $a1, %hi(D_8009A2A2)
    lhu $a1, %lo(D_8009A2A2)($a1)
    lui $a2, %hi(field_fade_amount)
    lhu $a2, %lo(field_fade_amount)($a2)
    lui $a3, %hi(field_fade_speed)
    lhu $a3, %lo(field_fade_speed)($a3)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    sll $a3, $a3, 16
    jal GetFadeStepValue
     sra $a3, $a3, 16
    lui $at, %hi(D_8009A296)
    sh $v0, %lo(D_8009A296)($at)
    lui $a0, %hi(field_fade_from_green)
    lhu $a0, %lo(field_fade_from_green)($a0)
    lui $a1, %hi(D_8009A2A4)
    lhu $a1, %lo(D_8009A2A4)($a1)
    lui $a2, %hi(field_fade_amount)
    lhu $a2, %lo(field_fade_amount)($a2)
    lui $a3, %hi(field_fade_speed)
    lhu $a3, %lo(field_fade_speed)($a3)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    sll $a3, $a3, 16
    jal GetFadeStepValue
     sra $a3, $a3, 16
    lui $at, %hi(D_8009A298)
    sh $v0, %lo(D_8009A298)($at)
    lui $a0, %hi(field_fade_from_blue)
    lhu $a0, %lo(field_fade_from_blue)($a0)
    lui $a1, %hi(D_8009A2A6)
    lhu $a1, %lo(D_8009A2A6)($a1)
    lui $a2, %hi(field_fade_amount)
    lhu $a2, %lo(field_fade_amount)($a2)
    lui $a3, %hi(field_fade_speed)
    lhu $a3, %lo(field_fade_speed)($a3)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    sll $a3, $a3, 16
    jal GetFadeStepValue
     sra $a3, $a3, 16
    lui $at, %hi(D_8009A29A)
    sh $v0, %lo(D_8009A29A)($at)
    lui $a0, %hi(D_8009A296)
    lhu $a0, %lo(D_8009A296)($a0)
    lui $a1, %hi(D_8009A298)
    lhu $a1, %lo(D_8009A298)($a1)
    lui $a2, %hi(D_8009A29A)
    lhu $a2, %lo(D_8009A29A)($a2)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $a2, $a2, 16
    jal FadeDrawColour
     sra $a2, $a2, 16
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800137DC LoadingFadeStep
# WHAT IT DOES: Goes on darkening the screen while the next program is loaded.
# HOW: Takes a grey away from the picture at each blank: 16 up to step 34, or 32 up to step 18. At the
#      last step nothing is left to draw and it turns itself off.
# Entry: loading_fade is 3 for the slow one. Exit: the tiles in the list.
.section .text.LoadingFadeStep, "ax", @progbits
.globl LoadingFadeStep
LoadingFadeStep:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(loading_fade)
    lbu $v1, %lo(loading_fade)($v1)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L80013854
     sw $ra, 0x10($sp)
    lui $v1, %hi(field_fade_amount)
    addiu $v1, $v1, %lo(field_fade_amount)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($v1)
    lhu $v0, 0x0($v1)
    nop
    lhu $v0, 0x0($v1)
    ori $v1, $zero, 0x22
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L80013844
     nop
    lui $at, %hi(field_fade_mode)
    sh $zero, %lo(field_fade_mode)($at)
    lui $at, %hi(blank_picture)
    sh $zero, %lo(blank_picture)($at)
    lui $at, %hi(loading_fade)
    sb $zero, %lo(loading_fade)($at)
.L80013844:
    jal FadeSetBlend
     ori $a0, $zero, 0x2
    j .L800138B0
     ori $a0, $zero, 0x10
.L80013854:
    lui $v1, %hi(field_fade_amount)
    addiu $v1, $v1, %lo(field_fade_amount)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($v1)
    lhu $v0, 0x0($v1)
    nop
    lhu $v0, 0x0($v1)
    ori $v1, $zero, 0x12
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800138A4
     nop
    lui $at, %hi(field_fade_mode)
    sh $zero, %lo(field_fade_mode)($at)
    lui $at, %hi(blank_picture)
    sh $zero, %lo(blank_picture)($at)
    lui $at, %hi(loading_fade)
    sb $zero, %lo(loading_fade)($at)
.L800138A4:
    jal FadeSetBlend
     ori $a0, $zero, 0x2
    ori $a0, $zero, 0x20
.L800138B0:
    jal FadeDrawGrey
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800138C8 UpdateFieldFade
# WHAT IT DOES: Draws one step of the field's fade.
# HOW: The kind says which: 0 none, 1, 2, 7 and 8 take a colour away, 5, 6, 9 and 10 add one. Of these 1, 2, 5
#      and 6 are as strong as the level, and 1, 5, 7 and 9 grow weaker, the others stronger. 3 and 13 darken
#      the picture at two speeds. 4 leaves it black. 11 and 12 go from one colour to another.
# Entry: the fade. Exit: the tiles in the list.
.section .text.UpdateFieldFade, "ax", @progbits
.globl UpdateFieldFade
UpdateFieldFade:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(field_fade_mode)
    addiu $v0, $v0, %lo(field_fade_mode)
    sw $ra, 0x10($sp)
    lhu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    sltiu $v0, $v1, 0xE
    beq $v0, $zero, .L80013C68
     sll $v0, $v1, 2
    lui $at, %hi(D_800100C8)
    addiu $at, $at, %lo(D_800100C8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L80013910:
    lui $v0, %hi(field_map_hidden)
    addiu $v0, $v0, %lo(field_map_hidden)
    sb $zero, 0x0($v0)
    lui $at, %hi(field_fade_from_red)
    sh $zero, %lo(field_fade_from_red)($at)
    lui $at, %hi(field_fade_from_green)
    sh $zero, %lo(field_fade_from_green)($at)
    lui $at, %hi(field_fade_from_blue)
    sh $zero, %lo(field_fade_from_blue)($at)
    j .L80013C68
     nop
.L8001393C:
    jal FadeSetBlend
     ori $a0, $zero, 0x2
    jal LowerFadeAmount
     nop
    lui $v0, %hi(D_8009A296)
    addiu $v0, $v0, %lo(D_8009A296)
    ori $a2, $zero, 0x100
    lhu $a0, 0x0($v0)
    lui $a1, %hi(D_8009A298)
    lhu $a1, %lo(D_8009A298)($a1)
    lui $v0, %hi(D_8009A29A)
    lhu $v0, %lo(D_8009A29A)($v0)
    subu $a0, $a2, $a0
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    subu $a1, $a2, $a1
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    j .L80013BB8
     subu $a2, $a2, $v0
.L8001398C:
    jal FadeSetBlend
     ori $a0, $zero, 0x2
    jal RaiseFadeAmount
     nop
    lui $v0, %hi(D_8009A296)
    addiu $v0, $v0, %lo(D_8009A296)
    ori $a2, $zero, 0x100
    lhu $a0, 0x0($v0)
    lui $a1, %hi(D_8009A298)
    lhu $a1, %lo(D_8009A298)($a1)
    lui $v0, %hi(D_8009A29A)
    lhu $v0, %lo(D_8009A29A)($v0)
    subu $a0, $a2, $a0
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    subu $a1, $a2, $a1
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    j .L80013BB8
     subu $a2, $a2, $v0
.L800139DC:
    jal FadeSetBlend
     ori $a0, $zero, 0x2
    jal LowerFadeAmount
     nop
    lui $v0, %hi(D_8009A296)
    addiu $v0, $v0, %lo(D_8009A296)
    ori $a2, $zero, 0x100
    lhu $a0, 0x0($v0)
    lui $a1, %hi(D_8009A298)
    lhu $a1, %lo(D_8009A298)($a1)
    lui $v0, %hi(D_8009A29A)
    lhu $v0, %lo(D_8009A29A)($v0)
    subu $a0, $a2, $a0
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    subu $a1, $a2, $a1
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    j .L80013C38
     subu $a2, $a2, $v0
.L80013A2C:
    jal FadeSetBlend
     ori $a0, $zero, 0x2
    jal RaiseFadeAmount
     nop
    lui $v0, %hi(D_8009A296)
    addiu $v0, $v0, %lo(D_8009A296)
    ori $a2, $zero, 0x100
    lhu $a0, 0x0($v0)
    lui $a1, %hi(D_8009A298)
    lhu $a1, %lo(D_8009A298)($a1)
    lui $v0, %hi(D_8009A29A)
    lhu $v0, %lo(D_8009A29A)($v0)
    subu $a0, $a2, $a0
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    subu $a1, $a2, $a1
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    j .L80013C38
     subu $a2, $a2, $v0
.L80013A7C:
    lui $v1, %hi(field_fade_amount)
    addiu $v1, $v1, %lo(field_fade_amount)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($v1)
    lhu $v0, 0x0($v1)
    nop
    lhu $v0, 0x0($v1)
    ori $v1, $zero, 0x22
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L80013B04
     nop
    jal FadeSetBlend
     ori $a0, $zero, 0x2
    jal FadeDrawGrey
     ori $a0, $zero, 0x10
    j .L80013C68
     nop
.L80013ACC:
    lui $v1, %hi(field_fade_amount)
    addiu $v1, $v1, %lo(field_fade_amount)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($v1)
    lhu $v0, 0x0($v1)
    nop
    lhu $v0, 0x0($v1)
    ori $v1, $zero, 0x12
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L80013B1C
     nop
.L80013B04:
    lui $at, %hi(field_fade_mode)
    sh $zero, %lo(field_fade_mode)($at)
    lui $at, %hi(blank_picture)
    sh $zero, %lo(blank_picture)($at)
    j .L80013C68
     nop
.L80013B1C:
    jal FadeSetBlend
     ori $a0, $zero, 0x2
    jal FadeDrawGrey
     ori $a0, $zero, 0x20
    j .L80013C68
     nop
.L80013B34:
    lui $v1, %hi(field_map_hidden)
    addiu $v1, $v1, %lo(field_map_hidden)
    ori $v0, $zero, 0x1
    sb $v0, 0x0($v1)
    j .L80013C68
     nop
.L80013B4C:
    jal FadeSetBlend
     ori $a0, $zero, 0x1
    jal LowerFadeAmount
     nop
    lui $v0, %hi(D_8009A296)
    addiu $v0, $v0, %lo(D_8009A296)
    lhu $a0, 0x0($v0)
    j .L80013B98
     nop
.L80013B70:
    ori $a0, $zero, 0x1
    lui $v0, %hi(field_map_hidden)
    addiu $v0, $v0, %lo(field_map_hidden)
    sb $zero, 0x0($v0)
    jal FadeSetBlend
     nop
    jal RaiseFadeAmount
     nop
    lui $a0, %hi(D_8009A296)
    lhu $a0, %lo(D_8009A296)($a0)
.L80013B98:
    lui $a1, %hi(D_8009A298)
    lhu $a1, %lo(D_8009A298)($a1)
    lui $a2, %hi(D_8009A29A)
    lhu $a2, %lo(D_8009A29A)($a2)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a1, $a1, 16
.L80013BB8:
    sll $a2, $a2, 16
    jal FadeDrawAtLevel
     sra $a2, $a2, 16
    j .L80013C68
     nop
.L80013BCC:
    jal FadeSetBlend
     ori $a0, $zero, 0x1
    jal LowerFadeAmount
     nop
    lui $v0, %hi(D_8009A296)
    addiu $v0, $v0, %lo(D_8009A296)
    lhu $a0, 0x0($v0)
    j .L80013C18
     nop
.L80013BF0:
    ori $a0, $zero, 0x1
    lui $v0, %hi(field_map_hidden)
    addiu $v0, $v0, %lo(field_map_hidden)
    sb $zero, 0x0($v0)
    jal FadeSetBlend
     nop
    jal RaiseFadeAmount
     nop
    lui $a0, %hi(D_8009A296)
    lhu $a0, %lo(D_8009A296)($a0)
.L80013C18:
    lui $a1, %hi(D_8009A298)
    lhu $a1, %lo(D_8009A298)($a1)
    lui $a2, %hi(D_8009A29A)
    lhu $a2, %lo(D_8009A29A)($a2)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a1, $a1, 16
.L80013C38:
    sll $a2, $a2, 16
    jal FadeDrawColour
     sra $a2, $a2, 16
    j .L80013C68
     nop
.L80013C4C:
    j .L80013C58
     ori $a0, $zero, 0x1
.L80013C54:
    ori $a0, $zero, 0x2
.L80013C58:
    jal FadeSetBlend
     nop
    jal FadeStepColour
     nop
.L80013C68:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table main 800100C8 D_800100C8
.section .rodata.D_800100C8, "a", @progbits
.globl D_800100C8
D_800100C8:
    .word .L80013910
    .word .L8001393C
    .word .L8001398C
    .word .L80013A7C
    .word .L80013B34
    .word .L80013B4C
    .word .L80013B70
    .word .L800139DC
    .word .L80013A2C
    .word .L80013BCC
    .word .L80013BF0
    .word .L80013C4C
    .word .L80013C54
    .word .L80013ACC
