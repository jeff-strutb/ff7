# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800BDA24 SetupFortPictures
# WHAT IT DOES: Sets up all pictures of the battle's panels and puts the cursor near the middle of the view.
# HOW: Calls the setup for each picture in the order of their numbers; there is no picture 8. The pages stand at 896 and
#      960, and their palettes from line 240 on. The last sixteen are the damage numbers.
# Entry: nothing. Exit: fort_cursor is the cursor's place.
.section .text.SetupFortPictures, "ax", @progbits
.globl SetupFortPictures
SetupFortPictures:
    addiu $sp, $sp, -0x58
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x2
    addu $a3, $zero, $zero
    sw $fp, 0x50($sp)
    lui $v0, %hi(fort_view_x)
    lhu $v0, %lo(fort_view_x)($v0)
    lui $v1, %hi(fort_view_y)
    lhu $v1, %lo(fort_view_y)($v1)
    ori $t0, $zero, 0x30
    sw $s1, 0x34($sp)
    ori $s1, $zero, 0x3C0
    sw $t0, 0x10($sp)
    ori $t0, $zero, 0xF6
    sw $s4, 0x40($sp)
    lui $s4, %hi(fort_cursor)
    addiu $s4, $s4, %lo(fort_cursor)
    sw $ra, 0x54($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s0, 0x30($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $t0, 0x28($sp)
    sw $s4, 0x2C($sp)
    addiu $v0, $v0, 0x98
    addiu $v1, $v1, 0x60
    sh $v0, 0x0($s4)
    lui $at, %hi(D_8012C3A6)
    sh $v1, %lo(D_8012C3A6)($at)
    jal SetupFortPicture
     addu $fp, $zero, $zero
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x6
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xA0
    ori $s0, $zero, 0x380
    ori $s7, $zero, 0xF7
    lui $s2, %hi(fort_window_place)
    addiu $s2, $s2, %lo(fort_window_place)
    sw $zero, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s7, 0x28($sp)
    jal SetupFortPicture
     sw $s2, 0x2C($sp)
    ori $a0, $zero, 0x3
    ori $a1, $zero, 0x6
    ori $a2, $zero, 0x1
    addu $a3, $zero, $zero
    ori $t0, $zero, 0xD0
    ori $s3, $zero, 0xF0
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $s2, 0x2C($sp)
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x6
    ori $a2, $zero, 0x3
    addu $a3, $zero, $zero
    ori $s5, $zero, 0x1
    ori $s6, $zero, 0xF2
    sw $zero, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $s5, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s6, 0x28($sp)
    jal SetupFortPicture
     sw $s2, 0x2C($sp)
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x2
    ori $a3, $zero, 0x40
    ori $t0, $zero, 0x30
    sw $t0, 0x10($sp)
    ori $t0, $zero, 0xF6
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $t0, 0x28($sp)
    jal SetupFortPicture
     sw $s4, 0x2C($sp)
    ori $a0, $zero, 0x6
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xD0
    ori $s4, $zero, 0x78
    sw $s4, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $s2, 0x2C($sp)
    ori $a0, $zero, 0x7
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    addu $a3, $zero, $zero
    ori $t0, $zero, 0x30
    sw $t0, 0x10($sp)
    ori $t0, $zero, 0xF6
    sw $t0, 0x28($sp)
    lui $t0, %hi(fort_target)
    addiu $t0, $t0, %lo(fort_target)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    jal SetupFortPicture
     sw $t0, 0x2C($sp)
    ori $a0, $zero, 0x9
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xA0
    ori $v0, $zero, 0x8
    lui $t0, %hi(fort_target)
    addiu $t0, $t0, %lo(fort_target)
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $t0, 0x2C($sp)
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x2
    ori $a3, $zero, 0x20
    ori $t0, $zero, 0x50
    sw $t0, 0x10($sp)
    ori $t0, $zero, 0xF6
    sw $t0, 0x28($sp)
    lui $t0, %hi(fort_target)
    addiu $t0, $t0, %lo(fort_target)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    jal SetupFortPicture
     sw $t0, 0x2C($sp)
    ori $a0, $zero, 0xB
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x1
    addu $a3, $zero, $zero
    sw $zero, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s7, 0x28($sp)
    jal SetupFortPicture
     sw $s2, 0x2C($sp)
    ori $a0, $zero, 0xC
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x1
    addu $a3, $zero, $zero
    sw $zero, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s7, 0x28($sp)
    jal SetupFortPicture
     sw $s2, 0x2C($sp)
    ori $a0, $zero, 0xD
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x1
    addu $a3, $zero, $zero
    sw $zero, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s7, 0x28($sp)
    jal SetupFortPicture
     sw $s2, 0x2C($sp)
    ori $a0, $zero, 0xE
    ori $a1, $zero, 0x4
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x60
    sw $zero, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $s5, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s6, 0x28($sp)
    jal SetupFortPicture
     sw $s2, 0x2C($sp)
    ori $a0, $zero, 0xF
    ori $a1, $zero, 0x4
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x60
    sw $zero, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $s5, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s6, 0x28($sp)
    jal SetupFortPicture
     sw $s2, 0x2C($sp)
    ori $a0, $zero, 0x10
    ori $a1, $zero, 0x4
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x60
    sw $zero, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $s5, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s6, 0x28($sp)
    jal SetupFortPicture
     sw $s2, 0x2C($sp)
    ori $a0, $zero, 0x11
    ori $a1, $zero, 0x10
    ori $a2, $zero, 0x2
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x88
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $s5, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s6, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x10
    ori $a2, $zero, 0x1
    addu $a3, $zero, $zero
    ori $t0, $zero, 0xE0
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s7, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x13
    ori $a1, $zero, 0x8
    ori $a2, $zero, 0x2
    addu $a3, $zero, $zero
    ori $t0, $zero, 0x70
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $s5, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s6, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x14
    ori $a1, $zero, 0x6
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xA0
    sw $zero, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s7, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x15
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xF0
    ori $t0, $zero, 0x70
    sw $t0, 0x10($sp)
    ori $t0, $zero, 0xF5
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $t0, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x16
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x80
    sw $s4, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $s2, 0x2C($sp)
    ori $a0, $zero, 0x17
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x90
    sw $s4, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $s2, 0x2C($sp)
    ori $a0, $zero, 0x18
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xA0
    sw $s4, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $s2, 0x2C($sp)
    ori $a0, $zero, 0x19
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xB0
    sw $s4, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $s2, 0x2C($sp)
    ori $a0, $zero, 0x1A
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xC0
    sw $s4, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $s2, 0x2C($sp)
    ori $a0, $zero, 0x1B
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7
    addu $a3, $zero, $zero
    ori $t0, $zero, 0x10
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x1C
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x20
    ori $t0, $zero, 0x10
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x1D
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x20
    ori $s2, $zero, 0x20
    sw $s2, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x1E
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x20
    sw $zero, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x1F
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x10
    sw $s2, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x10
    ori $s2, $zero, 0x18
    sw $s2, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x21
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x10
    sw $s2, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x10
    sw $s2, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x23
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x10
    sw $s2, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x24
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x10
    ori $t0, $zero, 0x10
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x25
    ori $a1, $zero, 0x6
    ori $a2, $zero, 0x2
    addu $a3, $zero, $zero
    ori $s2, $zero, 0xA8
    sw $s2, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $s5, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s6, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x26
    ori $a1, $zero, 0x6
    ori $a2, $zero, 0x2
    ori $a3, $zero, 0x60
    sw $s2, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $s5, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s6, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x27
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x60
    ori $s2, $zero, 0xC0
    sw $s2, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x28
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x60
    ori $t0, $zero, 0xD0
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x29
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x60
    ori $t0, $zero, 0xE0
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x2A
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xA0
    sw $zero, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s7, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x2B
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xD0
    sw $zero, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s7, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x2C
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x1
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x80
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s7, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x2D
    ori $a1, $zero, 0x4
    ori $a2, $zero, 0x2
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x90
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x1F2
    sw $zero, 0x14($sp)
    sw $s5, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $v0, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x2E
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x2
    ori $a3, $zero, 0x20
    ori $t0, $zero, 0x50
    sw $t0, 0x10($sp)
    ori $t0, $zero, 0xF6
    sw $t0, 0x28($sp)
    lui $t0, %hi(fort_target)
    addiu $t0, $t0, %lo(fort_target)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    jal SetupFortPicture
     sw $t0, 0x2C($sp)
    ori $a0, $zero, 0x2F
    ori $a1, $zero, 0x6
    ori $a2, $zero, 0x4
    addu $a3, $zero, $zero
    ori $t0, $zero, 0x30
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $s5, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s6, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x30
    ori $a1, $zero, 0x5
    ori $a2, $zero, 0x2
    addu $a3, $zero, $zero
    sw $s2, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x31
    ori $a1, $zero, 0x6
    ori $a2, $zero, 0x3
    ori $a3, $zero, 0x60
    ori $v0, $zero, 0x40
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $s5, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s6, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x32
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    addu $a3, $zero, $zero
    ori $t0, $zero, 0xE0
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x33
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xE0
    ori $t0, $zero, 0x70
    sw $t0, 0x10($sp)
    ori $t0, $zero, 0xF5
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $t0, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x34
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xF0
    sw $s4, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x35
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xF0
    sw $s4, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x36
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xF0
    sw $s4, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x37
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xF0
    sw $s4, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x38
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xE0
    ori $t0, $zero, 0x50
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x39
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xE0
    ori $v0, $zero, 0x60
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s0, 0x24($sp)
    sw $s3, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    ori $a0, $zero, 0x3A
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x2
    ori $a3, $zero, 0x60
    ori $t0, $zero, 0x10
    sw $t0, 0x10($sp)
    ori $t0, $zero, 0xF6
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $s1, 0x24($sp)
    sw $t0, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    addiu $a0, $fp, 0x3B
.L800BE6F4:
    sll $a3, $fp, 4
    andi $a0, $a0, 0xFFFF
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    andi $a3, $a3, 0xFFF0
    ori $t0, $zero, 0xB0
    sw $t0, 0x10($sp)
    ori $t0, $zero, 0x3C0
    sw $t0, 0x1C($sp)
    ori $v0, $zero, 0xF0
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x20($sp)
    sw $t0, 0x24($sp)
    sw $v0, 0x28($sp)
    jal SetupFortPicture
     sw $zero, 0x2C($sp)
    addiu $fp, $fp, 0x1
    slti $v0, $fp, 0x10
    bne $v0, $zero, .L800BE6F4
     addiu $a0, $fp, 0x3B
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
