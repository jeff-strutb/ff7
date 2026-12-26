# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine ending 800A0030 FirstPictureShow
# WHAT IT DOES: Shows the publisher's picture when the console is switched on.
# HOW: Reads the file by its name, again until it is read without a fault, and unpacks it. The picture comes up out of
#      the dark in 127 steps, stays for 300 pictures and goes the same way. Its lines go into video memory every
#      time, those the beam is not at. The first value of picture is not set.
# Entry: nothing. Exit: nothing. Without the file a message goes to the makers' console.
.section .text.FirstPictureShow, "ax", @progbits
.globl FirstPictureShow
FirstPictureShow:
    addiu $sp, $sp, -0x58
    ori $a0, $zero, 0x280
    ori $a1, $zero, 0x1E0
    ori $a2, $zero, 0x200
    addu $a3, $zero, $zero
    sw $ra, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sw $zero, 0x10($sp)
    jal ScreenSet
     sw $zero, 0x14($sp)
.L800A006C:
    lui $a1, %hi(D_800A0018)
    addiu $a1, $a1, %lo(D_800A0018)
    jal CdSearchFile
     addiu $a0, $sp, 0x20
    bgtz $v0, .L800A00A4
     slti $v0, $v0, -0x1
    bne $v0, $zero, .L800A00A8
     ori $a0, $zero, 0x2
    lui $a0, %hi(D_800A0000)
    addiu $a0, $a0, %lo(D_800A0000)
    jal printf
     nop
    j .L800A049C
     nop
.L800A00A4:
    ori $a0, $zero, 0x2
.L800A00A8:
    addiu $a1, $sp, 0x20
    jal CdControlB
     addu $a2, $zero, $zero
    lui $a1, 0x8018
    lw $a0, 0x24($sp)
    ori $a2, $zero, 0x80
    addiu $a0, $a0, 0x7FF
    jal CdRead
     srl $a0, $a0, 11
    ori $a0, $zero, 0x1
.L800A00D0:
    jal CdReadSync
     addu $a1, $zero, $zero
    bgtz $v0, .L800A00D0
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L800A006C
     lui $a0, 0x8018
    jal FileUnpack
     lui $a1, 0x8010
    jal SetDispMask
     ori $a0, $zero, 0x1
    ori $s5, $zero, 0xFE
    ori $s4, $zero, 0xFE
    ori $s3, $zero, 0xFE
.L800A0104:
    sltiu $s2, $s2, 0x1
    jal ScreenShowNext
     addu $a0, $zero, $zero
    jal GetODE
     nop
    xori $a0, $v0, 0x1
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 8
    lui $v1, 0x8010
    addu $s0, $v0, $v1
    ori $v0, $zero, 0x280
    sh $v0, 0x1C($sp)
    ori $v0, $zero, 0x1
    sh $v0, 0x1E($sp)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E0
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    beq $v0, $zero, .L800A0194
     sh $a0, 0x1A($sp)
.L800A015C:
    addiu $a0, $sp, 0x18
    jal LoadImage
     addu $a1, $s0, $zero
    jal DrawSync
     addu $a0, $zero, $zero
    lhu $v0, 0x1A($sp)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x1A($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E0
    bne $v0, $zero, .L800A015C
     addiu $s0, $s0, 0xA00
.L800A0194:
    sll $s1, $s2, 2
    lui $v0, %hi(first_picture_lists)
    addiu $v0, $v0, %lo(first_picture_lists)
    addu $s1, $s1, $v0
    addu $a0, $s1, $zero
    jal ClearOTagR
     ori $a1, $zero, 0x1
    sll $s0, $s2, 4
    lui $v0, %hi(first_picture_tiles)
    addiu $v0, $v0, %lo(first_picture_tiles)
    addu $s0, $s0, $v0
    jal SetTile
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x1E
    sh $v0, 0x8($a1)
    ori $v0, $zero, 0xC8
    sh $v0, 0xA($a1)
    ori $v0, $zero, 0x244
    sh $v0, 0xC($a1)
    ori $v0, $zero, 0x4A
    sh $v0, 0xE($a1)
    sb $s3, 0x4($a1)
    sb $s4, 0x5($a1)
    jal AddPrim
     sb $s5, 0x6($a1)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x2
    addu $a2, $zero, $zero
    jal GetTPage
     addu $a3, $zero, $zero
    sll $s0, $s2, 1
    addu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $v1, %hi(first_picture_modes)
    addiu $v1, $v1, %lo(first_picture_modes)
    addu $s0, $s0, $v1
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addu $a0, $s1, $zero
    jal AddPrim
     addu $a1, $s0, $zero
    jal DrawOTag
     addu $a0, $s1, $zero
    addiu $s3, $s3, -0x2
    addiu $s4, $s4, -0x2
    bgtz $s3, .L800A0104
     addiu $s5, $s5, -0x2
    addu $s1, $zero, $zero
.L800A0278:
    sltiu $s2, $s2, 0x1
    jal ScreenShowNext
     addu $a0, $zero, $zero
    jal GetODE
     nop
    xori $a0, $v0, 0x1
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 8
    lui $v1, 0x8010
    addu $s0, $v0, $v1
    ori $v0, $zero, 0x280
    sh $v0, 0x1C($sp)
    ori $v0, $zero, 0x1
    sh $v0, 0x1E($sp)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E0
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    beq $v0, $zero, .L800A0308
     sh $a0, 0x1A($sp)
.L800A02D0:
    addiu $a0, $sp, 0x18
    jal LoadImage
     addu $a1, $s0, $zero
    jal DrawSync
     addu $a0, $zero, $zero
    lhu $v0, 0x1A($sp)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x1A($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E0
    bne $v0, $zero, .L800A02D0
     addiu $s0, $s0, 0xA00
.L800A0308:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x12C
    bne $v0, $zero, .L800A0278
     slti $v0, $s3, 0xFE
    beq $v0, $zero, .L800A0494
     nop
.L800A0320:
    sltiu $s2, $s2, 0x1
    jal ScreenShowNext
     addu $a0, $zero, $zero
    jal GetODE
     nop
    xori $a0, $v0, 0x1
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 8
    lui $v1, 0x8010
    addu $s0, $v0, $v1
    ori $v0, $zero, 0x280
    sh $v0, 0x1C($sp)
    ori $v0, $zero, 0x1
    sh $v0, 0x1E($sp)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E0
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    beq $v0, $zero, .L800A03B0
     sh $a0, 0x1A($sp)
.L800A0378:
    addiu $a0, $sp, 0x18
    jal LoadImage
     addu $a1, $s0, $zero
    jal DrawSync
     addu $a0, $zero, $zero
    lhu $v0, 0x1A($sp)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x1A($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E0
    bne $v0, $zero, .L800A0378
     addiu $s0, $s0, 0xA00
.L800A03B0:
    sll $s1, $s2, 2
    lui $v0, %hi(first_picture_lists)
    addiu $v0, $v0, %lo(first_picture_lists)
    addu $s1, $s1, $v0
    addu $a0, $s1, $zero
    jal ClearOTagR
     ori $a1, $zero, 0x1
    sll $s0, $s2, 4
    lui $v0, %hi(first_picture_tiles)
    addiu $v0, $v0, %lo(first_picture_tiles)
    addu $s0, $s0, $v0
    jal SetTile
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x1E
    sh $v0, 0x8($a1)
    ori $v0, $zero, 0xC8
    sh $v0, 0xA($a1)
    ori $v0, $zero, 0x244
    sh $v0, 0xC($a1)
    ori $v0, $zero, 0x4A
    sh $v0, 0xE($a1)
    sb $s3, 0x4($a1)
    sb $s4, 0x5($a1)
    jal AddPrim
     sb $s5, 0x6($a1)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x2
    addu $a2, $zero, $zero
    jal GetTPage
     addu $a3, $zero, $zero
    sll $s0, $s2, 1
    addu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $v1, %hi(first_picture_modes)
    addiu $v1, $v1, %lo(first_picture_modes)
    addu $s0, $s0, $v1
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addu $a0, $s1, $zero
    jal AddPrim
     addu $a1, $s0, $zero
    jal DrawOTag
     addu $a0, $s1, $zero
    addiu $s3, $s3, 0x2
    addiu $s4, $s4, 0x2
    slti $v0, $s3, 0xFE
    bne $v0, $zero, .L800A0320
     addiu $s5, $s5, 0x2
.L800A0494:
    jal SetDispMask
     addu $a0, $zero, $zero
.L800A049C:
    lw $ra, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
