# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800A4144 LoadChasePictures
# WHAT IT DOES: loads the chase's 52 pictures into the texture memory and notes where they are.
# HOW: then the places of the five strength gauges on the screen, the player's in the middle below, the others in
#      the corners. Each picture file is opened a second time for nothing.
# Entry: chase_picture_files = the files. Exit: the texture pages and palettes, strength_gauges.
.section .text.LoadChasePictures, "ax", @progbits
.globl LoadChasePictures
LoadChasePictures:
    addiu $sp, $sp, -0x40
    sw $s1, 0x2C($sp)
    addu $s1, $zero, $zero
    sw $s0, 0x28($sp)
    lui $s0, %hi(chase_picture_files)
    addiu $s0, $s0, %lo(chase_picture_files)
    sw $ra, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
.L800A4168:
    lw $a0, 0x0($s0)
    jal LoadChasePictureFile
     addiu $s1, $s1, 0x1
    lw $a0, 0x0($s0)
    jal OpenTIM
     addiu $s0, $s0, 0x4
    jal ReadTIM
     addiu $a0, $sp, 0x10
    slti $v0, $s1, 0x34
    bne $v0, $zero, .L800A4168
     ori $a1, $zero, 0x1
    ori $a0, $zero, 0x1
    ori $a2, $zero, 0x2C0
    jal GetTPage
     ori $a3, $zero, 0x100
    addu $a0, $zero, $zero
    lui $at, %hi(chase_picture_pages)
    sh $v0, %lo(chase_picture_pages)($at)
    jal GetClut
     ori $a1, $zero, 0x1FD
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x2C0
    lui $at, %hi(chase_picture_palettes)
    sh $v0, %lo(chase_picture_palettes)($at)
    jal GetTPage
     ori $a3, $zero, 0x100
    addu $a0, $zero, $zero
    lui $at, %hi(D_800BD7F2)
    sh $v0, %lo(D_800BD7F2)($at)
    jal GetClut
     ori $a1, $zero, 0x1FD
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x2C0
    lui $at, %hi(D_80116692)
    sh $v0, %lo(D_80116692)($at)
    jal GetTPage
     ori $a3, $zero, 0x100
    addu $a0, $zero, $zero
    lui $at, %hi(D_800BD7F4)
    sh $v0, %lo(D_800BD7F4)($at)
    jal GetClut
     ori $a1, $zero, 0x1FD
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x280
    lui $at, %hi(D_80116694)
    sh $v0, %lo(D_80116694)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    addu $a0, $zero, $zero
    lui $at, %hi(road_texture_pages)
    sh $v0, %lo(road_texture_pages)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x280
    lui $at, %hi(road_palettes)
    sh $v0, %lo(road_palettes)($at)
    jal GetTPage
     ori $a3, $zero, 0x40
    addu $a0, $zero, $zero
    lui $at, %hi(D_800BC686)
    sh $v0, %lo(D_800BC686)($at)
    jal GetClut
     ori $a1, $zero, 0x1E1
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x280
    lui $at, %hi(D_801163BE)
    sh $v0, %lo(D_801163BE)($at)
    jal GetTPage
     ori $a3, $zero, 0x80
    ori $a0, $zero, 0x20
    lui $at, %hi(D_800BC688)
    sh $v0, %lo(D_800BC688)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x280
    lui $at, %hi(D_801163C0)
    sh $v0, %lo(D_801163C0)($at)
    jal GetTPage
     ori $a3, $zero, 0xC0
    ori $a0, $zero, 0x10
    lui $at, %hi(D_800BC68A)
    sh $v0, %lo(D_800BC68A)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x2C0
    lui $at, %hi(D_801163C2)
    sh $v0, %lo(D_801163C2)($at)
    jal GetTPage
     ori $a3, $zero, 0x40
    addu $a0, $zero, $zero
    lui $at, %hi(D_800BC68C)
    sh $v0, %lo(D_800BC68C)($at)
    jal GetClut
     ori $a1, $zero, 0x1FE
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x240
    lui $at, %hi(D_801163C4)
    sh $v0, %lo(D_801163C4)($at)
    jal GetTPage
     ori $a3, $zero, 0xC0
    ori $a0, $zero, 0xF0
    lui $at, %hi(D_800BC68E)
    sh $v0, %lo(D_800BC68E)($at)
    jal GetClut
     ori $a1, $zero, 0x1E3
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x240
    lui $at, %hi(D_801163C6)
    sh $v0, %lo(D_801163C6)($at)
    jal GetTPage
     ori $a3, $zero, 0x40
    ori $a0, $zero, 0xF0
    lui $at, %hi(D_800BC690)
    sh $v0, %lo(D_800BC690)($at)
    jal GetClut
     ori $a1, $zero, 0x1E2
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x240
    lui $at, %hi(D_801163C8)
    sh $v0, %lo(D_801163C8)($at)
    jal GetTPage
     ori $a3, $zero, 0x80
    ori $a0, $zero, 0xF0
    lui $at, %hi(D_800BC692)
    sh $v0, %lo(D_800BC692)($at)
    jal GetClut
     ori $a1, $zero, 0x1E4
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x2C0
    lui $at, %hi(D_801163CA)
    sh $v0, %lo(D_801163CA)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    ori $a0, $zero, 0xF0
    lui $at, %hi(D_800BC694)
    sh $v0, %lo(D_800BC694)($at)
    jal GetClut
     ori $a1, $zero, 0x1E1
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x2C0
    lui $at, %hi(D_801163CC)
    sh $v0, %lo(D_801163CC)($at)
    jal GetTPage
     ori $a3, $zero, 0xC0
    ori $a0, $zero, 0xF0
    lui $at, %hi(D_800BC696)
    sh $v0, %lo(D_800BC696)($at)
    jal GetClut
     ori $a1, $zero, 0x1E5
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x300
    lui $at, %hi(D_801163CE)
    sh $v0, %lo(D_801163CE)($at)
    jal GetTPage
     ori $a3, $zero, 0xC0
    ori $a0, $zero, 0xF0
    lui $at, %hi(D_800BC698)
    sh $v0, %lo(D_800BC698)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    ori $a0, $zero, 0x30
    lui $at, %hi(D_801163D0)
    sh $v0, %lo(D_801163D0)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x300
    lui $at, %hi(wall_palettes)
    sh $v0, %lo(wall_palettes)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x40
    lui $at, %hi(wall_texture_pages)
    sh $v0, %lo(wall_texture_pages)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x300
    lui $at, %hi(D_801163FE)
    sh $v0, %lo(D_801163FE)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x50
    lui $at, %hi(D_800BD53A)
    sh $v0, %lo(D_800BD53A)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x300
    lui $at, %hi(D_80116400)
    sh $v0, %lo(D_80116400)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x60
    lui $at, %hi(D_800BD53C)
    sh $v0, %lo(D_800BD53C)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x300
    lui $at, %hi(D_80116402)
    sh $v0, %lo(D_80116402)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x70
    lui $at, %hi(D_800BD53E)
    sh $v0, %lo(D_800BD53E)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x300
    lui $at, %hi(D_80116404)
    sh $v0, %lo(D_80116404)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x80
    lui $at, %hi(D_800BD540)
    sh $v0, %lo(D_800BD540)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x300
    lui $at, %hi(D_80116406)
    sh $v0, %lo(D_80116406)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x90
    lui $at, %hi(D_800BD542)
    sh $v0, %lo(D_800BD542)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x300
    lui $at, %hi(D_80116408)
    sh $v0, %lo(D_80116408)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    ori $a0, $zero, 0xA0
    lui $at, %hi(D_800BD544)
    sh $v0, %lo(D_800BD544)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x300
    lui $at, %hi(D_8011640A)
    sh $v0, %lo(D_8011640A)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    addu $a0, $zero, $zero
    lui $at, %hi(D_800BD546)
    sh $v0, %lo(D_800BD546)($at)
    jal GetClut
     ori $a1, $zero, 0x1E5
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x240
    lui $at, %hi(chase_unread_palette)
    sh $v0, %lo(chase_unread_palette)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x30
    lui $at, %hi(chase_unread_page)
    sh $v0, %lo(chase_unread_page)($at)
    jal GetClut
     ori $a1, $zero, 0x1E2
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x208
    lui $at, %hi(chase_unread_second_palette)
    sh $v0, %lo(chase_unread_second_palette)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x140
    ori $a3, $zero, 0x100
    lui $t0, %hi(D_80110D28)
    addiu $t0, $t0, %lo(D_80110D28)
    ori $s1, $zero, 0xD9
    ori $s3, $zero, 0x28
    ori $t7, $zero, 0xDC
    ori $s2, $zero, 0x31
    ori $s0, $zero, 0x5C
    lui $at, %hi(chase_unread_second_page)
    sh $v0, %lo(chase_unread_second_page)($at)
    ori $v0, $zero, 0x2A
    ori $t6, $zero, 0x6A
    ori $t5, $zero, 0x78
    ori $t4, $zero, 0x54
    ori $t2, $zero, 0x10
    ori $v1, $zero, 0xE
    ori $t3, $zero, 0x45
    ori $t1, $zero, 0x14
    sh $s1, 0x0($t0)
    lui $at, %hi(D_80110D35)
    sb $v0, %lo(D_80110D35)($at)
    lui $at, %hi(D_80110D36)
    sb $v0, %lo(D_80110D36)($at)
    lui $at, %hi(D_80110D37)
    sb $v0, %lo(D_80110D37)($at)
    ori $v0, $zero, 0x1D
    lui $at, %hi(D_80110D2C)
    sh $t7, %lo(D_80110D2C)($at)
    lui $at, %hi(D_80110D04)
    sh $t7, %lo(D_80110D04)($at)
    ori $t7, $zero, 0x25
    lui $at, %hi(D_80110D2A)
    sh $s3, %lo(D_80110D2A)($at)
    lui $at, %hi(D_80110D2E)
    sh $s2, %lo(D_80110D2E)($at)
    lui $at, %hi(D_80110D30)
    sb $zero, %lo(D_80110D30)($at)
    lui $at, %hi(D_80110D34)
    sb $zero, %lo(D_80110D34)($at)
    lui $at, %hi(D_80110D31)
    sb $s0, %lo(D_80110D31)($at)
    lui $at, %hi(D_80110D32)
    sb $t6, %lo(D_80110D32)($at)
    lui $at, %hi(D_80110D33)
    sb $t5, %lo(D_80110D33)($at)
    lui $at, %hi(D_80110D38)
    sb $t4, %lo(D_80110D38)($at)
    lui $at, %hi(D_80110D39)
    sb $t2, %lo(D_80110D39)($at)
    lui $at, %hi(D_80110D3A)
    sb $v1, %lo(D_80110D3A)($at)
    lui $at, %hi(D_80110D3B)
    sb $t3, %lo(D_80110D3B)($at)
    lui $at, %hi(D_80110D00)
    sh $s1, %lo(D_80110D00)($at)
    lui $at, %hi(D_80110D02)
    sh $t1, %lo(D_80110D02)($at)
    lui $at, %hi(D_80110D06)
    sh $v0, %lo(D_80110D06)($at)
    lui $at, %hi(D_80110D08)
    sb $zero, %lo(D_80110D08)($at)
    lui $at, %hi(D_80110D0C)
    sb $zero, %lo(D_80110D0C)($at)
    lui $at, %hi(D_80110D09)
    sb $s0, %lo(D_80110D09)($at)
    lui $at, %hi(D_80110D0D)
    sb $v1, %lo(D_80110D0D)($at)
    lui $at, %hi(D_80110D0A)
    sb $t6, %lo(D_80110D0A)($at)
    lui $at, %hi(D_80110D0E)
    sb $v1, %lo(D_80110D0E)($at)
    lui $at, %hi(D_80110D0B)
    sb $t5, %lo(D_80110D0B)($at)
    lui $at, %hi(D_80110D0F)
    sb $v1, %lo(D_80110D0F)($at)
    lui $at, %hi(D_80110D10)
    sb $t4, %lo(D_80110D10)($at)
    lui $at, %hi(D_80110D11)
    sb $t2, %lo(D_80110D11)($at)
    lui $at, %hi(D_80110D12)
    sb $v1, %lo(D_80110D12)($at)
    lui $at, %hi(D_80110D13)
    sb $t3, %lo(D_80110D13)($at)
    lui $at, %hi(D_80110D14)
    sh $t1, %lo(D_80110D14)($at)
    lui $at, %hi(D_80110D1A)
    sh $v0, %lo(D_80110D1A)($at)
    ori $v0, $zero, 0x1C
    ori $t3, $zero, 0x1
    lui $at, %hi(D_80110D21)
    sb $v0, %lo(D_80110D21)($at)
    lui $at, %hi(D_80110D22)
    sb $v0, %lo(D_80110D22)($at)
    lui $at, %hi(D_80110D23)
    sb $v0, %lo(D_80110D23)($at)
    ori $v0, $zero, 0x74
    lui $at, %hi(D_80110D16)
    sh $t1, %lo(D_80110D16)($at)
    lui $at, %hi(D_80110D18)
    sh $t7, %lo(D_80110D18)($at)
    lui $at, %hi(D_80110D1C)
    sb $zero, %lo(D_80110D1C)($at)
    lui $at, %hi(D_80110D20)
    sb $t2, %lo(D_80110D20)($at)
    lui $at, %hi(D_80110D1D)
    sb $s0, %lo(D_80110D1D)($at)
    lui $at, %hi(D_80110D1E)
    sb $t6, %lo(D_80110D1E)($at)
    lui $at, %hi(D_80110D1F)
    sb $t5, %lo(D_80110D1F)($at)
    lui $at, %hi(D_80110D24)
    sb $t4, %lo(D_80110D24)($at)
    lui $at, %hi(D_80110D25)
    sb $t2, %lo(D_80110D25)($at)
    lui $at, %hi(D_80110D26)
    sb $v1, %lo(D_80110D26)($at)
    lui $at, %hi(D_80110D27)
    sb $t3, %lo(D_80110D27)($at)
    lui $at, %hi(D_80110CEC)
    sh $t1, %lo(D_80110CEC)($at)
    lui $at, %hi(D_80110CEE)
    sh $s3, %lo(D_80110CEE)($at)
    lui $at, %hi(D_80110CF0)
    sh $t7, %lo(D_80110CF0)($at)
    lui $at, %hi(D_80110CF2)
    sh $s2, %lo(D_80110CF2)($at)
    lui $at, %hi(D_80110CF4)
    sb $zero, %lo(D_80110CF4)($at)
    lui $at, %hi(D_80110CF8)
    sb $t2, %lo(D_80110CF8)($at)
    lui $at, %hi(D_80110CF5)
    sb $s0, %lo(D_80110CF5)($at)
    lui $at, %hi(D_80110CF9)
    sb $zero, %lo(D_80110CF9)($at)
    lui $at, %hi(D_80110CF6)
    sb $t6, %lo(D_80110CF6)($at)
    lui $at, %hi(D_80110CFA)
    sb $zero, %lo(D_80110CFA)($at)
    lui $at, %hi(D_80110CF7)
    sb $t5, %lo(D_80110CF7)($at)
    lui $at, %hi(D_80110CFB)
    sb $zero, %lo(D_80110CFB)($at)
    lui $at, %hi(D_80110CFC)
    sb $t4, %lo(D_80110CFC)($at)
    lui $at, %hi(D_80110CFD)
    sb $t2, %lo(D_80110CFD)($at)
    lui $at, %hi(D_80110CFE)
    sb $v1, %lo(D_80110CFE)($at)
    lui $at, %hi(D_80110CFF)
    sb $t3, %lo(D_80110CFF)($at)
    sh $v0, -0x50($t0)
    ori $v0, $zero, 0xC8
    lui $at, %hi(D_80110CDA)
    sh $v0, %lo(D_80110CDA)($at)
    ori $v0, $zero, 0x8D
    lui $at, %hi(D_80110CDC)
    sh $v0, %lo(D_80110CDC)($at)
    ori $v0, $zero, 0x20
    ori $v1, $zero, 0x38
    sb $v0, -0x44($t0)
    ori $v0, $zero, 0x72
    sb $v0, -0x46($t0)
    ori $v0, $zero, 0x88
    sb $v0, -0x45($t0)
    ori $v0, $zero, 0x18
    sb $v0, -0x3F($t0)
    ori $v0, $zero, 0x16
    sh $s1, -0x4A($t0)
    sb $zero, -0x48($t0)
    sb $s0, -0x47($t0)
    sb $v1, -0x43($t0)
    sb $v1, -0x42($t0)
    sb $v1, -0x41($t0)
    sb $s0, -0x40($t0)
    sb $v0, -0x3E($t0)
    jal GetTPage
     sb $t3, -0x3D($t0)
    addu $a0, $zero, $zero
    lui $at, %hi(gauge_texture_page)
    sh $v0, %lo(gauge_texture_page)($at)
    jal GetClut
     ori $a1, $zero, 0x1F4
    lui $at, %hi(gauge_palette)
    sh $v0, %lo(gauge_palette)($at)
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine highway 800A4914 LoadChasePictureFile
# WHAT IT DOES: loads a picture file into the picture memory.
# HOW: all its pictures one after another, each palette before its picture.
# Entry: file = the file. Exit: nothing.
.section .text.LoadChasePictureFile, "ax", @progbits
.globl LoadChasePictureFile
LoadChasePictureFile:
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    jal OpenTIM
     nop
.L800A4924:
    jal ReadTIM
     addiu $a0, $sp, 0x10
    beq $v0, $zero, .L800A4974
     nop
    lw $a1, 0x18($sp)
    nop
    beq $a1, $zero, .L800A4950
     nop
    lw $a0, 0x14($sp)
    jal LoadImage
     nop
.L800A4950:
    lw $a1, 0x20($sp)
    nop
    beq $a1, $zero, .L800A4924
     nop
    lw $a0, 0x1C($sp)
    jal LoadImage
     nop
    j .L800A4924
     nop
.L800A4974:
    lw $ra, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine highway 800A4984 PlaceRoadPictures
# WHAT IT DOES: sets the places of the eleven road pictures and the eight wall pictures and cuts them up.
# HOW: a road picture is 256 by 64 and is cut into eighths and halves, a wall 64 by 32 and is cut into an upper and a
#      lower half. A corner is the last dot that belongs to the picture.
# Entry: the texture pages and palettes. Exit: road_pictures, road_part_pictures, road_half_pictures, wall_pictures, wall_upper_pictures,
#      wall_lower_pictures.
.section .text.PlaceRoadPictures, "ax", @progbits
.globl PlaceRoadPictures
PlaceRoadPictures:
    addiu $sp, $sp, -0x48
    sw $s1, 0x24($sp)
    lui $s1, %hi(road_pictures)
    addiu $s1, $s1, %lo(road_pictures)
    addu $a0, $s1, $zero
    lui $t2, %hi(wall_lower_pictures)
    addiu $t2, $t2, %lo(wall_lower_pictures)
    sw $s7, 0x3C($sp)
    lui $s7, %hi(wall_upper_pictures)
    addiu $s7, $s7, %lo(wall_upper_pictures)
    sw $s0, 0x20($sp)
    ori $s0, $zero, 0xFF
    sw $ra, 0x44($sp)
    sw $fp, 0x40($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $zero, 0x10($sp)
    sw $t2, 0x18($sp)
    sb $zero, 0x0($s1)
    lui $v0, %hi(road_texture_pages)
    lhu $v0, %lo(road_texture_pages)($v0)
    lui $v1, %hi(road_palettes)
    lhu $v1, %lo(road_palettes)($v1)
    ori $s2, $zero, 0x3F
    lui $at, %hi(D_8010FBF1)
    sb $zero, %lo(D_8010FBF1)($at)
    lui $at, %hi(D_8010FBF4)
    sb $s0, %lo(D_8010FBF4)($at)
    lui $at, %hi(D_8010FBF5)
    sb $zero, %lo(D_8010FBF5)($at)
    lui $at, %hi(D_8010FBF8)
    sb $zero, %lo(D_8010FBF8)($at)
    lui $at, %hi(D_8010FBF9)
    sb $s2, %lo(D_8010FBF9)($at)
    lui $at, %hi(D_8010FBFC)
    sb $s0, %lo(D_8010FBFC)($at)
    lui $at, %hi(D_8010FBFD)
    sb $s2, %lo(D_8010FBFD)($at)
    lui $at, %hi(D_8010FBF6)
    sh $v0, %lo(D_8010FBF6)($at)
    lui $at, %hi(D_8010FBF2)
    sh $v1, %lo(D_8010FBF2)($at)
    jal SplitRoadPicture
     addu $a1, $zero, $zero
    addu $a0, $s1, $zero
    jal HalveRoadPicture
     addu $a1, $zero, $zero
    addiu $s3, $s1, 0x10
    addu $a0, $s3, $zero
    ori $s6, $zero, 0x40
    sb $zero, 0x10($s1)
    lui $v0, %hi(D_800BC686)
    lhu $v0, %lo(D_800BC686)($v0)
    lui $v1, %hi(D_801163BE)
    lhu $v1, %lo(D_801163BE)($v1)
    ori $s5, $zero, 0x7F
    lui $at, %hi(D_8010FC01)
    sb $s6, %lo(D_8010FC01)($at)
    lui $at, %hi(D_8010FC04)
    sb $s0, %lo(D_8010FC04)($at)
    lui $at, %hi(D_8010FC05)
    sb $s6, %lo(D_8010FC05)($at)
    lui $at, %hi(D_8010FC08)
    sb $zero, %lo(D_8010FC08)($at)
    lui $at, %hi(D_8010FC09)
    sb $s5, %lo(D_8010FC09)($at)
    lui $at, %hi(D_8010FC0C)
    sb $s0, %lo(D_8010FC0C)($at)
    lui $at, %hi(D_8010FC0D)
    sb $s5, %lo(D_8010FC0D)($at)
    lui $at, %hi(D_8010FC06)
    sh $v0, %lo(D_8010FC06)($at)
    lui $at, %hi(D_8010FC02)
    sh $v1, %lo(D_8010FC02)($at)
    jal SplitRoadPicture
     ori $a1, $zero, 0x1
    addu $a0, $s3, $zero
    jal HalveRoadPicture
     ori $a1, $zero, 0x1
    addiu $s3, $s1, 0x20
    addu $a0, $s3, $zero
    ori $fp, $zero, 0x80
    sb $zero, 0x20($s1)
    lui $v0, %hi(D_800BC688)
    lhu $v0, %lo(D_800BC688)($v0)
    lui $v1, %hi(D_801163C0)
    lhu $v1, %lo(D_801163C0)($v1)
    ori $t2, $zero, 0xBF
    lui $at, %hi(D_8010FC19)
    sb $t2, %lo(D_8010FC19)($at)
    lui $at, %hi(D_8010FC11)
    sb $fp, %lo(D_8010FC11)($at)
    lui $at, %hi(D_8010FC14)
    sb $s0, %lo(D_8010FC14)($at)
    lui $at, %hi(D_8010FC15)
    sb $fp, %lo(D_8010FC15)($at)
    lui $at, %hi(D_8010FC18)
    sb $zero, %lo(D_8010FC18)($at)
    lui $at, %hi(D_8010FC1C)
    sb $s0, %lo(D_8010FC1C)($at)
    lui $at, %hi(D_8010FC1D)
    sb $t2, %lo(D_8010FC1D)($at)
    lui $at, %hi(D_8010FC16)
    sh $v0, %lo(D_8010FC16)($at)
    lui $at, %hi(D_8010FC12)
    sh $v1, %lo(D_8010FC12)($at)
    jal SplitRoadPicture
     ori $a1, $zero, 0x2
    addu $a0, $s3, $zero
    jal HalveRoadPicture
     ori $a1, $zero, 0x2
    addiu $s3, $s1, 0x30
    addu $a0, $s3, $zero
    sb $zero, 0x30($s1)
    lui $v0, %hi(D_800BC68A)
    lhu $v0, %lo(D_800BC68A)($v0)
    lui $v1, %hi(D_801163C2)
    lhu $v1, %lo(D_801163C2)($v1)
    ori $s4, $zero, 0xC0
    lui $at, %hi(D_8010FC21)
    sb $s4, %lo(D_8010FC21)($at)
    lui $at, %hi(D_8010FC24)
    sb $s0, %lo(D_8010FC24)($at)
    lui $at, %hi(D_8010FC25)
    sb $s4, %lo(D_8010FC25)($at)
    lui $at, %hi(D_8010FC28)
    sb $zero, %lo(D_8010FC28)($at)
    lui $at, %hi(D_8010FC29)
    sb $s0, %lo(D_8010FC29)($at)
    lui $at, %hi(D_8010FC2C)
    sb $s0, %lo(D_8010FC2C)($at)
    lui $at, %hi(D_8010FC2D)
    sb $s0, %lo(D_8010FC2D)($at)
    lui $at, %hi(D_8010FC26)
    sh $v0, %lo(D_8010FC26)($at)
    lui $at, %hi(D_8010FC22)
    sh $v1, %lo(D_8010FC22)($at)
    jal SplitRoadPicture
     ori $a1, $zero, 0x3
    addu $a0, $s3, $zero
    jal HalveRoadPicture
     ori $a1, $zero, 0x3
    addiu $s3, $s1, 0x40
    addu $a0, $s3, $zero
    lui $v0, %hi(D_800BC68C)
    lhu $v0, %lo(D_800BC68C)($v0)
    lui $v1, %hi(D_801163C4)
    lhu $v1, %lo(D_801163C4)($v1)
    sb $zero, 0x40($s1)
    lui $at, %hi(D_8010FC31)
    sb $s6, %lo(D_8010FC31)($at)
    lui $at, %hi(D_8010FC34)
    sb $s0, %lo(D_8010FC34)($at)
    lui $at, %hi(D_8010FC35)
    sb $s6, %lo(D_8010FC35)($at)
    lui $at, %hi(D_8010FC38)
    sb $zero, %lo(D_8010FC38)($at)
    lui $at, %hi(D_8010FC39)
    sb $s5, %lo(D_8010FC39)($at)
    lui $at, %hi(D_8010FC3C)
    sb $s0, %lo(D_8010FC3C)($at)
    lui $at, %hi(D_8010FC3D)
    sb $s5, %lo(D_8010FC3D)($at)
    lui $at, %hi(D_8010FC36)
    sh $v0, %lo(D_8010FC36)($at)
    lui $at, %hi(D_8010FC32)
    sh $v1, %lo(D_8010FC32)($at)
    jal SplitRoadPicture
     ori $a1, $zero, 0x4
    addu $a0, $s3, $zero
    jal HalveRoadPicture
     ori $a1, $zero, 0x4
    addiu $s3, $s1, 0x50
    addu $a0, $s3, $zero
    lui $v0, %hi(D_800BC68E)
    lhu $v0, %lo(D_800BC68E)($v0)
    lui $v1, %hi(D_801163C6)
    lhu $v1, %lo(D_801163C6)($v1)
    sb $zero, 0x50($s1)
    lui $at, %hi(D_8010FC41)
    sb $s4, %lo(D_8010FC41)($at)
    lui $at, %hi(D_8010FC44)
    sb $s0, %lo(D_8010FC44)($at)
    lui $at, %hi(D_8010FC45)
    sb $s4, %lo(D_8010FC45)($at)
    lui $at, %hi(D_8010FC48)
    sb $zero, %lo(D_8010FC48)($at)
    lui $at, %hi(D_8010FC49)
    sb $s0, %lo(D_8010FC49)($at)
    lui $at, %hi(D_8010FC4C)
    sb $s0, %lo(D_8010FC4C)($at)
    lui $at, %hi(D_8010FC4D)
    sb $s0, %lo(D_8010FC4D)($at)
    lui $at, %hi(D_8010FC46)
    sh $v0, %lo(D_8010FC46)($at)
    lui $at, %hi(D_8010FC42)
    sh $v1, %lo(D_8010FC42)($at)
    jal SplitRoadPicture
     ori $a1, $zero, 0x5
    addu $a0, $s3, $zero
    jal HalveRoadPicture
     ori $a1, $zero, 0x5
    addiu $s3, $s1, 0x60
    addu $a0, $s3, $zero
    lui $v0, %hi(D_800BC690)
    lhu $v0, %lo(D_800BC690)($v0)
    lui $v1, %hi(D_801163C8)
    lhu $v1, %lo(D_801163C8)($v1)
    sb $zero, 0x60($s1)
    lui $at, %hi(D_8010FC51)
    sb $s6, %lo(D_8010FC51)($at)
    lui $at, %hi(D_8010FC54)
    sb $s0, %lo(D_8010FC54)($at)
    lui $at, %hi(D_8010FC55)
    sb $s6, %lo(D_8010FC55)($at)
    lui $at, %hi(D_8010FC58)
    sb $zero, %lo(D_8010FC58)($at)
    lui $at, %hi(D_8010FC59)
    sb $s5, %lo(D_8010FC59)($at)
    lui $at, %hi(D_8010FC5C)
    sb $s0, %lo(D_8010FC5C)($at)
    lui $at, %hi(D_8010FC5D)
    sb $s5, %lo(D_8010FC5D)($at)
    lui $at, %hi(D_8010FC56)
    sh $v0, %lo(D_8010FC56)($at)
    lui $at, %hi(D_8010FC52)
    sh $v1, %lo(D_8010FC52)($at)
    jal SplitRoadPicture
     ori $a1, $zero, 0x6
    addu $a0, $s3, $zero
    jal HalveRoadPicture
     ori $a1, $zero, 0x6
    addiu $s3, $s1, 0x70
    addu $a0, $s3, $zero
    lui $v0, %hi(D_800BC692)
    lhu $v0, %lo(D_800BC692)($v0)
    lui $v1, %hi(D_801163CA)
    lhu $v1, %lo(D_801163CA)($v1)
    ori $t2, $zero, 0xBF
    sb $zero, 0x70($s1)
    lui $at, %hi(D_8010FC69)
    sb $t2, %lo(D_8010FC69)($at)
    lui $at, %hi(D_8010FC61)
    sb $fp, %lo(D_8010FC61)($at)
    lui $at, %hi(D_8010FC64)
    sb $s0, %lo(D_8010FC64)($at)
    lui $at, %hi(D_8010FC65)
    sb $fp, %lo(D_8010FC65)($at)
    lui $at, %hi(D_8010FC68)
    sb $zero, %lo(D_8010FC68)($at)
    lui $at, %hi(D_8010FC6C)
    sb $s0, %lo(D_8010FC6C)($at)
    lui $at, %hi(D_8010FC6D)
    sb $t2, %lo(D_8010FC6D)($at)
    lui $at, %hi(D_8010FC66)
    sh $v0, %lo(D_8010FC66)($at)
    lui $at, %hi(D_8010FC62)
    sh $v1, %lo(D_8010FC62)($at)
    jal SplitRoadPicture
     ori $a1, $zero, 0x7
    addu $a0, $s3, $zero
    jal HalveRoadPicture
     ori $a1, $zero, 0x7
    addiu $s3, $s1, 0x80
    addu $a0, $s3, $zero
    lui $v0, %hi(D_800BC694)
    lhu $v0, %lo(D_800BC694)($v0)
    lui $v1, %hi(D_801163CC)
    lhu $v1, %lo(D_801163CC)($v1)
    sb $zero, 0x80($s1)
    lui $at, %hi(D_8010FC71)
    sb $zero, %lo(D_8010FC71)($at)
    lui $at, %hi(D_8010FC74)
    sb $s0, %lo(D_8010FC74)($at)
    lui $at, %hi(D_8010FC75)
    sb $zero, %lo(D_8010FC75)($at)
    lui $at, %hi(D_8010FC78)
    sb $zero, %lo(D_8010FC78)($at)
    lui $at, %hi(D_8010FC79)
    sb $s2, %lo(D_8010FC79)($at)
    lui $at, %hi(D_8010FC7C)
    sb $s0, %lo(D_8010FC7C)($at)
    lui $at, %hi(D_8010FC7D)
    sb $s2, %lo(D_8010FC7D)($at)
    lui $at, %hi(D_8010FC76)
    sh $v0, %lo(D_8010FC76)($at)
    lui $at, %hi(D_8010FC72)
    sh $v1, %lo(D_8010FC72)($at)
    jal SplitRoadPicture
     ori $a1, $zero, 0x8
    addu $a0, $s3, $zero
    jal HalveRoadPicture
     ori $a1, $zero, 0x8
    addiu $s3, $s1, 0x90
    addu $a0, $s3, $zero
    lui $v0, %hi(D_800BC696)
    lhu $v0, %lo(D_800BC696)($v0)
    lui $v1, %hi(D_801163CE)
    lhu $v1, %lo(D_801163CE)($v1)
    sb $zero, 0x90($s1)
    lui $at, %hi(D_8010FC81)
    sb $s4, %lo(D_8010FC81)($at)
    lui $at, %hi(D_8010FC84)
    sb $s0, %lo(D_8010FC84)($at)
    lui $at, %hi(D_8010FC85)
    sb $s4, %lo(D_8010FC85)($at)
    lui $at, %hi(D_8010FC88)
    sb $zero, %lo(D_8010FC88)($at)
    lui $at, %hi(D_8010FC89)
    sb $s0, %lo(D_8010FC89)($at)
    lui $at, %hi(D_8010FC8C)
    sb $s0, %lo(D_8010FC8C)($at)
    lui $at, %hi(D_8010FC8D)
    sb $s0, %lo(D_8010FC8D)($at)
    lui $at, %hi(D_8010FC86)
    sh $v0, %lo(D_8010FC86)($at)
    lui $at, %hi(D_8010FC82)
    sh $v1, %lo(D_8010FC82)($at)
    jal SplitRoadPicture
     ori $a1, $zero, 0x9
    addu $a0, $s3, $zero
    jal HalveRoadPicture
     ori $a1, $zero, 0x9
    addiu $s3, $s1, 0xA0
    addu $a0, $s3, $zero
    lui $v0, %hi(D_800BC698)
    lhu $v0, %lo(D_800BC698)($v0)
    lui $v1, %hi(D_801163D0)
    lhu $v1, %lo(D_801163D0)($v1)
    sb $zero, 0xA0($s1)
    lui $at, %hi(D_8010FC91)
    sb $s4, %lo(D_8010FC91)($at)
    lui $at, %hi(D_8010FC94)
    sb $s0, %lo(D_8010FC94)($at)
    lui $at, %hi(D_8010FC95)
    sb $s4, %lo(D_8010FC95)($at)
    lui $at, %hi(D_8010FC98)
    sb $zero, %lo(D_8010FC98)($at)
    lui $at, %hi(D_8010FC99)
    sb $s0, %lo(D_8010FC99)($at)
    lui $at, %hi(D_8010FC9C)
    sb $s0, %lo(D_8010FC9C)($at)
    lui $at, %hi(D_8010FC9D)
    sb $s0, %lo(D_8010FC9D)($at)
    lui $at, %hi(D_8010FC96)
    sh $v0, %lo(D_8010FC96)($at)
    lui $at, %hi(D_8010FC92)
    sh $v1, %lo(D_8010FC92)($at)
    jal SplitRoadPicture
     ori $a1, $zero, 0xA
    addu $a0, $s3, $zero
    jal HalveRoadPicture
     ori $a1, $zero, 0xA
    lui $t1, %hi(wall_pictures)
    addiu $t1, $t1, %lo(wall_pictures)
    ori $v0, $zero, 0x1F
    sb $zero, 0x0($t1)
    lui $v1, %hi(wall_texture_pages)
    lhu $v1, %lo(wall_texture_pages)($v1)
    lui $a0, %hi(wall_palettes)
    lhu $a0, %lo(wall_palettes)($a0)
    lui $a1, %hi(D_800BD53A)
    lhu $a1, %lo(D_800BD53A)($a1)
    lui $a2, %hi(D_801163FE)
    lhu $a2, %lo(D_801163FE)($a2)
    lui $a3, %hi(D_800BD53C)
    lhu $a3, %lo(D_800BD53C)($a3)
    ori $t2, $zero, 0xBF
    lui $at, %hi(D_800BDF28)
    sb $t2, %lo(D_800BDF28)($at)
    lui $at, %hi(D_800BDF05)
    sb $zero, %lo(D_800BDF05)($at)
    lui $at, %hi(D_800BDF08)
    sb $s2, %lo(D_800BDF08)($at)
    lui $at, %hi(D_800BDF09)
    sb $zero, %lo(D_800BDF09)($at)
    lui $at, %hi(D_800BDF0C)
    sb $zero, %lo(D_800BDF0C)($at)
    lui $at, %hi(D_800BDF0D)
    sb $v0, %lo(D_800BDF0D)($at)
    lui $at, %hi(D_800BDF10)
    sb $s2, %lo(D_800BDF10)($at)
    lui $at, %hi(D_800BDF11)
    sb $v0, %lo(D_800BDF11)($at)
    lui $at, %hi(D_800BDF14)
    sb $s6, %lo(D_800BDF14)($at)
    lui $at, %hi(D_800BDF15)
    sb $zero, %lo(D_800BDF15)($at)
    lui $at, %hi(D_800BDF18)
    sb $s5, %lo(D_800BDF18)($at)
    lui $at, %hi(D_800BDF19)
    sb $zero, %lo(D_800BDF19)($at)
    lui $at, %hi(D_800BDF1C)
    sb $s6, %lo(D_800BDF1C)($at)
    lui $at, %hi(D_800BDF1D)
    sb $v0, %lo(D_800BDF1D)($at)
    lui $at, %hi(D_800BDF20)
    sb $s5, %lo(D_800BDF20)($at)
    lui $at, %hi(D_800BDF21)
    sb $v0, %lo(D_800BDF21)($at)
    lui $at, %hi(D_800BDF24)
    sb $fp, %lo(D_800BDF24)($at)
    lui $at, %hi(D_800BDF25)
    sb $zero, %lo(D_800BDF25)($at)
    lui $at, %hi(D_800BDF29)
    sb $zero, %lo(D_800BDF29)($at)
    lui $at, %hi(D_800BDF2C)
    sb $fp, %lo(D_800BDF2C)($at)
    lui $at, %hi(D_800BDF2D)
    sb $v0, %lo(D_800BDF2D)($at)
    lui $at, %hi(D_800BDF30)
    sb $t2, %lo(D_800BDF30)($at)
    lui $at, %hi(D_800BDF31)
    sb $v0, %lo(D_800BDF31)($at)
    lui $at, %hi(D_800BDF0A)
    sh $v1, %lo(D_800BDF0A)($at)
    lui $at, %hi(D_800BDF06)
    sh $a0, %lo(D_800BDF06)($at)
    lui $at, %hi(D_800BDF1A)
    sh $a1, %lo(D_800BDF1A)($at)
    lui $at, %hi(D_800BDF16)
    sh $a2, %lo(D_800BDF16)($at)
    lui $at, %hi(D_800BDF2A)
    sh $a3, %lo(D_800BDF2A)($at)
    lui $v1, %hi(D_80116400)
    lhu $v1, %lo(D_80116400)($v1)
    lui $a0, %hi(D_800BD53E)
    lhu $a0, %lo(D_800BD53E)($a0)
    lui $a1, %hi(D_80116402)
    lhu $a1, %lo(D_80116402)($a1)
    lui $a2, %hi(D_800BD540)
    lhu $a2, %lo(D_800BD540)($a2)
    lui $a3, %hi(D_80116404)
    lhu $a3, %lo(D_80116404)($a3)
    addu $s1, $t1, $zero
    lui $at, %hi(D_800BDF3D)
    sb $v0, %lo(D_800BDF3D)($at)
    lui $at, %hi(D_800BDF41)
    sb $v0, %lo(D_800BDF41)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_800BDF34)
    sb $s4, %lo(D_800BDF34)($at)
    lui $at, %hi(D_800BDF35)
    sb $zero, %lo(D_800BDF35)($at)
    lui $at, %hi(D_800BDF38)
    sb $s0, %lo(D_800BDF38)($at)
    lui $at, %hi(D_800BDF39)
    sb $zero, %lo(D_800BDF39)($at)
    lui $at, %hi(D_800BDF3C)
    sb $s4, %lo(D_800BDF3C)($at)
    lui $at, %hi(D_800BDF40)
    sb $s0, %lo(D_800BDF40)($at)
    lui $at, %hi(D_800BDF44)
    sb $zero, %lo(D_800BDF44)($at)
    lui $at, %hi(D_800BDF45)
    sb $v0, %lo(D_800BDF45)($at)
    lui $at, %hi(D_800BDF48)
    sb $s2, %lo(D_800BDF48)($at)
    lui $at, %hi(D_800BDF49)
    sb $v0, %lo(D_800BDF49)($at)
    lui $at, %hi(D_800BDF4C)
    sb $zero, %lo(D_800BDF4C)($at)
    lui $at, %hi(D_800BDF4D)
    sb $s2, %lo(D_800BDF4D)($at)
    lui $at, %hi(D_800BDF50)
    sb $s2, %lo(D_800BDF50)($at)
    lui $at, %hi(D_800BDF51)
    sb $s2, %lo(D_800BDF51)($at)
    lui $at, %hi(D_800BDF54)
    sb $s6, %lo(D_800BDF54)($at)
    lui $at, %hi(D_800BDF55)
    sb $v0, %lo(D_800BDF55)($at)
    lui $at, %hi(D_800BDF58)
    sb $s5, %lo(D_800BDF58)($at)
    lui $at, %hi(D_800BDF59)
    sb $v0, %lo(D_800BDF59)($at)
    lui $at, %hi(D_800BDF5C)
    sb $s6, %lo(D_800BDF5C)($at)
    lui $at, %hi(D_800BDF5D)
    sb $s2, %lo(D_800BDF5D)($at)
    lui $at, %hi(D_800BDF60)
    sb $s5, %lo(D_800BDF60)($at)
    lui $at, %hi(D_800BDF26)
    sh $v1, %lo(D_800BDF26)($at)
    lui $at, %hi(D_800BDF3A)
    sh $a0, %lo(D_800BDF3A)($at)
    lui $at, %hi(D_800BDF36)
    sh $a1, %lo(D_800BDF36)($at)
    lui $at, %hi(D_800BDF4A)
    sh $a2, %lo(D_800BDF4A)($at)
    lui $at, %hi(D_800BDF46)
    sh $a3, %lo(D_800BDF46)($at)
    lui $at, %hi(D_800BDF61)
    sb $s2, %lo(D_800BDF61)($at)
    lui $v1, %hi(D_800BD542)
    lhu $v1, %lo(D_800BD542)($v1)
    lui $a0, %hi(D_80116406)
    lhu $a0, %lo(D_80116406)($a0)
    lui $a1, %hi(D_800BD544)
    lhu $a1, %lo(D_800BD544)($a1)
    lui $a2, %hi(D_80116408)
    lhu $a2, %lo(D_80116408)($a2)
    lui $a3, %hi(D_800BD546)
    lhu $a3, %lo(D_800BD546)($a3)
    lui $t0, %hi(D_8011640A)
    lhu $t0, %lo(D_8011640A)($t0)
    lui $at, %hi(D_800BDF68)
    sb $t2, %lo(D_800BDF68)($at)
    lui $at, %hi(D_800BDF64)
    sb $fp, %lo(D_800BDF64)($at)
    lui $at, %hi(D_800BDF65)
    sb $v0, %lo(D_800BDF65)($at)
    lui $at, %hi(D_800BDF69)
    sb $v0, %lo(D_800BDF69)($at)
    lui $at, %hi(D_800BDF6C)
    sb $fp, %lo(D_800BDF6C)($at)
    lui $at, %hi(D_800BDF6D)
    sb $s2, %lo(D_800BDF6D)($at)
    lui $at, %hi(D_800BDF70)
    sb $t2, %lo(D_800BDF70)($at)
    lui $at, %hi(D_800BDF71)
    sb $s2, %lo(D_800BDF71)($at)
    lui $at, %hi(D_800BDF74)
    sb $s4, %lo(D_800BDF74)($at)
    lui $at, %hi(D_800BDF75)
    sb $v0, %lo(D_800BDF75)($at)
    lui $at, %hi(D_800BDF78)
    sb $s0, %lo(D_800BDF78)($at)
    lui $at, %hi(D_800BDF79)
    sb $v0, %lo(D_800BDF79)($at)
    lui $at, %hi(D_800BDF7C)
    sb $s4, %lo(D_800BDF7C)($at)
    lui $at, %hi(D_800BDF7D)
    sb $s2, %lo(D_800BDF7D)($at)
    lui $at, %hi(D_800BDF80)
    sb $s0, %lo(D_800BDF80)($at)
    lui $at, %hi(D_800BDF81)
    sb $s2, %lo(D_800BDF81)($at)
    lui $at, %hi(D_800BDF5A)
    sh $v1, %lo(D_800BDF5A)($at)
    lui $at, %hi(D_800BDF56)
    sh $a0, %lo(D_800BDF56)($at)
    lui $at, %hi(D_800BDF6A)
    sh $a1, %lo(D_800BDF6A)($at)
    lui $at, %hi(D_800BDF66)
    sh $a2, %lo(D_800BDF66)($at)
    lui $at, %hi(D_800BDF7A)
    sh $a3, %lo(D_800BDF7A)($at)
    lui $at, %hi(D_800BDF76)
    sh $t0, %lo(D_800BDF76)($at)
.L800A5228:
    addu $a0, $s1, $zero
    lw $a2, 0x18($sp)
    jal HalveWallPicture
     addu $a1, $s7, $zero
    lw $t2, 0x18($sp)
    addiu $s7, $s7, 0x10
    addiu $t2, $t2, 0x10
    sw $t2, 0x18($sp)
    lw $t2, 0x10($sp)
    addiu $s1, $s1, 0x10
    addiu $t2, $t2, 0x1
    slti $v0, $t2, 0x8
    bne $v0, $zero, .L800A5228
     sw $t2, 0x10($sp)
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

# @routine highway 800A5294 HalveWallPicture
# WHAT IT DOES: cuts a wall picture into its upper and its lower half.
# HOW: both halves share the line in the middle.
# Entry: whole = the picture, upper, lower = room for the halves. Exit: the halves.
.section .text.HalveWallPicture, "ax", @progbits
.globl HalveWallPicture
HalveWallPicture:
    lbu $v0, 0x0($a0)
    lbu $v1, 0x1($a0)
    lbu $a3, 0x9($a0)
    sb $v0, 0x0($a1)
    lbu $v0, 0x1($a0)
    nop
    sb $v0, 0x1($a1)
    lbu $v0, 0x4($a0)
    addu $v1, $v1, $a3
    sb $v0, 0x4($a1)
    lbu $v0, 0x5($a0)
    addiu $v1, $v1, -0x1
    sb $v0, 0x5($a1)
    lbu $v0, 0x8($a0)
    srl $v1, $v1, 1
    sb $v1, 0x9($a1)
    sb $v0, 0x8($a1)
    lbu $v0, 0xC($a0)
    sb $v1, 0xD($a1)
    sb $v0, 0xC($a1)
    lhu $v0, 0x6($a0)
    nop
    sh $v0, 0x6($a1)
    lhu $v0, 0x2($a0)
    nop
    sh $v0, 0x2($a1)
    lbu $v0, 0x0($a0)
    sb $v1, 0x1($a2)
    sb $v0, 0x0($a2)
    lbu $v0, 0x4($a0)
    sb $v1, 0x5($a2)
    sb $v0, 0x4($a2)
    lbu $v0, 0x8($a0)
    nop
    sb $v0, 0x8($a2)
    lbu $v0, 0x9($a0)
    nop
    sb $v0, 0x9($a2)
    lbu $v0, 0xC($a0)
    nop
    sb $v0, 0xC($a2)
    lbu $v0, 0xD($a0)
    nop
    sb $v0, 0xD($a2)
    lhu $v0, 0x6($a0)
    nop
    sh $v0, 0x6($a2)
    lhu $v0, 0x2($a0)
    jr $ra
     sh $v0, 0x2($a2)

# @routine highway 800A535C SplitRoadPicture
# WHAT IT DOES: cuts a road picture into eight parts, four across and two down.
# HOW: each cut lies in the middle between two others; a part begins one dot after the last one ends.
# Entry: whole = the picture, number = its number. Exit: road_part_pictures from number * 8 on.
.section .text.SplitRoadPicture, "ax", @progbits
.globl SplitRoadPicture
SplitRoadPicture:
    sll $v1, $a1, 7
    sll $a1, $a1, 3
    addiu $t7, $a1, 0x1
    lbu $t1, 0x0($a0)
    lbu $t2, 0x4($a0)
    lbu $a3, 0x1($a0)
    lbu $a2, 0x9($a0)
    lbu $v0, 0x0($a0)
    addu $t3, $t1, $t2
    addiu $t3, $t3, -0x1
    sra $t3, $t3, 1
    addu $t6, $t3, $zero
    andi $t4, $t6, 0xFF
    addu $t1, $t1, $t4
    addiu $t1, $t1, -0x1
    sra $t1, $t1, 1
    addu $t5, $t1, $zero
    addu $a3, $a3, $a2
    lui $at, %hi(road_part_pictures)
    addiu $at, $at, %lo(road_part_pictures)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x1($a0)
    addiu $a3, $a3, -0x1
    lui $at, %hi(D_8011007C)
    addiu $at, $at, %lo(D_8011007C)
    addu $at, $at, $v1
    sb $t5, 0x0($at)
    lui $at, %hi(D_80110079)
    addiu $at, $at, %lo(D_80110079)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x1($a0)
    sra $a3, $a3, 1
    lui $at, %hi(D_8011007D)
    addiu $at, $at, %lo(D_8011007D)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x0($a0)
    addu $t0, $a3, $zero
    lui $at, %hi(D_80110081)
    addiu $at, $at, %lo(D_80110081)
    addu $at, $at, $v1
    sb $t0, 0x0($at)
    lui $at, %hi(D_80110084)
    addiu $at, $at, %lo(D_80110084)
    addu $at, $at, $v1
    sb $t5, 0x0($at)
    lui $at, %hi(D_80110085)
    addiu $at, $at, %lo(D_80110085)
    addu $at, $at, $v1
    sb $t0, 0x0($at)
    lui $at, %hi(D_80110080)
    addiu $at, $at, %lo(D_80110080)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lhu $v0, 0x2($a0)
    addiu $t1, $t1, 0x1
    lui $at, %hi(D_8011007A)
    addiu $at, $at, %lo(D_8011007A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x6($a0)
    addiu $t3, $t3, 0x1
    lui $at, %hi(D_8011007E)
    addiu $at, $at, %lo(D_8011007E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    sll $v0, $t7, 4
    lui $at, %hi(road_part_pictures)
    addiu $at, $at, %lo(road_part_pictures)
    addu $at, $at, $v0
    sb $t1, 0x0($at)
    lbu $v1, 0x1($a0)
    addu $t2, $t2, $t4
    lui $at, %hi(D_8011007C)
    addiu $at, $at, %lo(D_8011007C)
    addu $at, $at, $v0
    sb $t6, 0x0($at)
    lui $at, %hi(D_80110079)
    addiu $at, $at, %lo(D_80110079)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lbu $v1, 0x1($a0)
    addiu $t2, $t2, -0x1
    lui $at, %hi(D_80110080)
    addiu $at, $at, %lo(D_80110080)
    addu $at, $at, $v0
    sb $t1, 0x0($at)
    lui $at, %hi(D_80110081)
    addiu $at, $at, %lo(D_80110081)
    addu $at, $at, $v0
    sb $t0, 0x0($at)
    lui $at, %hi(D_80110084)
    addiu $at, $at, %lo(D_80110084)
    addu $at, $at, $v0
    sb $t6, 0x0($at)
    lui $at, %hi(D_80110085)
    addiu $at, $at, %lo(D_80110085)
    addu $at, $at, $v0
    sb $t0, 0x0($at)
    lui $at, %hi(D_8011007D)
    addiu $at, $at, %lo(D_8011007D)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lhu $v1, 0x2($a0)
    sra $t2, $t2, 1
    lui $at, %hi(D_8011007A)
    addiu $at, $at, %lo(D_8011007A)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v1, 0x6($a0)
    addiu $t7, $a1, 0x2
    lui $at, %hi(D_8011007E)
    addiu $at, $at, %lo(D_8011007E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v0, $t7, 4
    lui $at, %hi(road_part_pictures)
    addiu $at, $at, %lo(road_part_pictures)
    addu $at, $at, $v0
    sb $t3, 0x0($at)
    lbu $v1, 0x1($a0)
    addu $t4, $t2, $zero
    lui $at, %hi(D_8011007C)
    addiu $at, $at, %lo(D_8011007C)
    addu $at, $at, $v0
    sb $t4, 0x0($at)
    lui $at, %hi(D_80110079)
    addiu $at, $at, %lo(D_80110079)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lbu $v1, 0x1($a0)
    addiu $t2, $t2, 0x1
    lui $at, %hi(D_80110080)
    addiu $at, $at, %lo(D_80110080)
    addu $at, $at, $v0
    sb $t3, 0x0($at)
    lui $at, %hi(D_80110081)
    addiu $at, $at, %lo(D_80110081)
    addu $at, $at, $v0
    sb $t0, 0x0($at)
    lui $at, %hi(D_80110084)
    addiu $at, $at, %lo(D_80110084)
    addu $at, $at, $v0
    sb $t4, 0x0($at)
    lui $at, %hi(D_80110085)
    addiu $at, $at, %lo(D_80110085)
    addu $at, $at, $v0
    sb $t0, 0x0($at)
    lui $at, %hi(D_8011007D)
    addiu $at, $at, %lo(D_8011007D)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lhu $v1, 0x2($a0)
    addiu $t7, $a1, 0x3
    lui $at, %hi(D_8011007A)
    addiu $at, $at, %lo(D_8011007A)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $a2, 0x6($a0)
    sll $v1, $t7, 4
    lui $at, %hi(road_part_pictures)
    addiu $at, $at, %lo(road_part_pictures)
    addu $at, $at, $v1
    sb $t2, 0x0($at)
    lui $at, %hi(D_8011007E)
    addiu $at, $at, %lo(D_8011007E)
    addu $at, $at, $v0
    sh $a2, 0x0($at)
    lbu $v0, 0x1($a0)
    nop
    lui $at, %hi(D_80110079)
    addiu $at, $at, %lo(D_80110079)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x4($a0)
    nop
    lui $at, %hi(D_8011007C)
    addiu $at, $at, %lo(D_8011007C)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x1($a0)
    lui $at, %hi(D_80110080)
    addiu $at, $at, %lo(D_80110080)
    addu $at, $at, $v1
    sb $t2, 0x0($at)
    lui $at, %hi(D_80110081)
    addiu $at, $at, %lo(D_80110081)
    addu $at, $at, $v1
    sb $t0, 0x0($at)
    lui $at, %hi(D_8011007D)
    addiu $at, $at, %lo(D_8011007D)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x4($a0)
    lui $at, %hi(D_80110085)
    addiu $at, $at, %lo(D_80110085)
    addu $at, $at, $v1
    sb $t0, 0x0($at)
    lui $at, %hi(D_80110084)
    addiu $at, $at, %lo(D_80110084)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lhu $v0, 0x2($a0)
    addiu $a3, $a3, 0x1
    lui $at, %hi(D_8011007A)
    addiu $at, $at, %lo(D_8011007A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x6($a0)
    addiu $t7, $a1, 0x4
    lui $at, %hi(D_8011007E)
    addiu $at, $at, %lo(D_8011007E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lbu $v0, 0x0($a0)
    sll $a2, $t7, 4
    lui $at, %hi(D_80110079)
    addiu $at, $at, %lo(D_80110079)
    addu $at, $at, $a2
    sb $a3, 0x0($at)
    lui $at, %hi(road_part_pictures)
    addiu $at, $at, %lo(road_part_pictures)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
    lui $at, %hi(D_8011007C)
    addiu $at, $at, %lo(D_8011007C)
    addu $at, $at, $a2
    sb $t5, 0x0($at)
    lui $at, %hi(D_8011007D)
    addiu $at, $at, %lo(D_8011007D)
    addu $at, $at, $a2
    sb $a3, 0x0($at)
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(D_80110080)
    addiu $at, $at, %lo(D_80110080)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
    lbu $v0, 0x9($a0)
    lui $at, %hi(D_80110084)
    addiu $at, $at, %lo(D_80110084)
    addu $at, $at, $a2
    sb $t5, 0x0($at)
    lui $at, %hi(D_80110081)
    addiu $at, $at, %lo(D_80110081)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
    lbu $v0, 0x9($a0)
    nop
    lui $at, %hi(D_80110085)
    addiu $at, $at, %lo(D_80110085)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
    lhu $v0, 0x2($a0)
    addiu $t7, $a1, 0x5
    lui $at, %hi(D_8011007A)
    addiu $at, $at, %lo(D_8011007A)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lhu $v0, 0x6($a0)
    sll $v1, $t7, 4
    lui $at, %hi(road_part_pictures)
    addiu $at, $at, %lo(road_part_pictures)
    addu $at, $at, $v1
    sb $t1, 0x0($at)
    lui $at, %hi(D_80110079)
    addiu $at, $at, %lo(D_80110079)
    addu $at, $at, $v1
    sb $a3, 0x0($at)
    lui $at, %hi(D_8011007C)
    addiu $at, $at, %lo(D_8011007C)
    addu $at, $at, $v1
    sb $t6, 0x0($at)
    lui $at, %hi(D_8011007D)
    addiu $at, $at, %lo(D_8011007D)
    addu $at, $at, $v1
    sb $a3, 0x0($at)
    lui $at, %hi(D_80110080)
    addiu $at, $at, %lo(D_80110080)
    addu $at, $at, $v1
    sb $t1, 0x0($at)
    lui $at, %hi(D_8011007E)
    addiu $at, $at, %lo(D_8011007E)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lbu $v0, 0x9($a0)
    lui $at, %hi(D_80110084)
    addiu $at, $at, %lo(D_80110084)
    addu $at, $at, $v1
    sb $t6, 0x0($at)
    lui $at, %hi(D_80110081)
    addiu $at, $at, %lo(D_80110081)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x9($a0)
    nop
    lui $at, %hi(D_80110085)
    addiu $at, $at, %lo(D_80110085)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lhu $v0, 0x2($a0)
    addiu $t7, $a1, 0x6
    lui $at, %hi(D_8011007A)
    addiu $at, $at, %lo(D_8011007A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x6($a0)
    sll $a2, $t7, 4
    lui $at, %hi(road_part_pictures)
    addiu $at, $at, %lo(road_part_pictures)
    addu $at, $at, $a2
    sb $t3, 0x0($at)
    lui $at, %hi(D_80110079)
    addiu $at, $at, %lo(D_80110079)
    addu $at, $at, $a2
    sb $a3, 0x0($at)
    lui $at, %hi(D_8011007C)
    addiu $at, $at, %lo(D_8011007C)
    addu $at, $at, $a2
    sb $t4, 0x0($at)
    lui $at, %hi(D_8011007D)
    addiu $at, $at, %lo(D_8011007D)
    addu $at, $at, $a2
    sb $a3, 0x0($at)
    lui $at, %hi(D_80110080)
    addiu $at, $at, %lo(D_80110080)
    addu $at, $at, $a2
    sb $t3, 0x0($at)
    lui $at, %hi(D_8011007E)
    addiu $at, $at, %lo(D_8011007E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lbu $v0, 0x9($a0)
    nop
    lui $at, %hi(D_80110081)
    addiu $at, $at, %lo(D_80110081)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
    lui $at, %hi(D_80110084)
    addiu $at, $at, %lo(D_80110084)
    addu $at, $at, $a2
    sb $t4, 0x0($at)
    lbu $v0, 0x9($a0)
    nop
    lui $at, %hi(D_80110085)
    addiu $at, $at, %lo(D_80110085)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
    lhu $v0, 0x2($a0)
    addiu $t7, $a1, 0x7
    lui $at, %hi(D_8011007A)
    addiu $at, $at, %lo(D_8011007A)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lhu $v0, 0x6($a0)
    sll $v1, $t7, 4
    lui $at, %hi(road_part_pictures)
    addiu $at, $at, %lo(road_part_pictures)
    addu $at, $at, $v1
    sb $t2, 0x0($at)
    lui $at, %hi(D_80110079)
    addiu $at, $at, %lo(D_80110079)
    addu $at, $at, $v1
    sb $a3, 0x0($at)
    lui $at, %hi(D_8011007E)
    addiu $at, $at, %lo(D_8011007E)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lbu $v0, 0x4($a0)
    lui $at, %hi(D_8011007D)
    addiu $at, $at, %lo(D_8011007D)
    addu $at, $at, $v1
    sb $a3, 0x0($at)
    lui $at, %hi(D_80110080)
    addiu $at, $at, %lo(D_80110080)
    addu $at, $at, $v1
    sb $t2, 0x0($at)
    lui $at, %hi(D_8011007C)
    addiu $at, $at, %lo(D_8011007C)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x9($a0)
    nop
    lui $at, %hi(D_80110081)
    addiu $at, $at, %lo(D_80110081)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x4($a0)
    nop
    lui $at, %hi(D_80110084)
    addiu $at, $at, %lo(D_80110084)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x9($a0)
    nop
    lui $at, %hi(D_80110085)
    addiu $at, $at, %lo(D_80110085)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lhu $v0, 0x2($a0)
    nop
    lui $at, %hi(D_8011007A)
    addiu $at, $at, %lo(D_8011007A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x6($a0)
    nop
    lui $at, %hi(D_8011007E)
    addiu $at, $at, %lo(D_8011007E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jr $ra
     nop

# @routine highway 800A59D8 HalveRoadPicture
# WHAT IT DOES: cuts a road picture into its left and its right half.
# HOW: both halves share the column in the middle.
# Entry: whole = the picture, number = its number. Exit: road_half_pictures from number * 2 on.
.section .text.HalveRoadPicture, "ax", @progbits
.globl HalveRoadPicture
HalveRoadPicture:
    sll $v1, $a1, 5
    lbu $a2, 0x0($a0)
    lbu $a3, 0x4($a0)
    lbu $v0, 0x0($a0)
    addu $a2, $a2, $a3
    addiu $a2, $a2, -0x1
    lui $at, %hi(road_half_pictures)
    addiu $at, $at, %lo(road_half_pictures)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x1($a0)
    srl $a2, $a2, 1
    lui $at, %hi(D_8010FDC8)
    addiu $at, $at, %lo(D_8010FDC8)
    addu $at, $at, $v1
    sb $a2, 0x0($at)
    lui $at, %hi(D_8010FDC5)
    addiu $at, $at, %lo(D_8010FDC5)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x5($a0)
    nop
    lui $at, %hi(D_8010FDC9)
    addiu $at, $at, %lo(D_8010FDC9)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x8($a0)
    nop
    lui $at, %hi(D_8010FDCC)
    addiu $at, $at, %lo(D_8010FDCC)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x9($a0)
    lui $at, %hi(D_8010FDD0)
    addiu $at, $at, %lo(D_8010FDD0)
    addu $at, $at, $v1
    sb $a2, 0x0($at)
    lui $at, %hi(D_8010FDCD)
    addiu $at, $at, %lo(D_8010FDCD)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0xD($a0)
    nop
    lui $at, %hi(D_8010FDD1)
    addiu $at, $at, %lo(D_8010FDD1)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lhu $v0, 0x2($a0)
    sll $a1, $a1, 5
    lui $at, %hi(D_8010FDC6)
    addiu $at, $at, %lo(D_8010FDC6)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x6($a0)
    ori $a1, $a1, 0x10
    lui $at, %hi(D_8010FDCA)
    addiu $at, $at, %lo(D_8010FDCA)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(road_half_pictures)
    addiu $at, $at, %lo(road_half_pictures)
    addu $at, $at, $a1
    sb $a2, 0x0($at)
    lbu $v0, 0x1($a0)
    nop
    lui $at, %hi(D_8010FDC5)
    addiu $at, $at, %lo(D_8010FDC5)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    lbu $v0, 0x4($a0)
    nop
    lui $at, %hi(D_8010FDC8)
    addiu $at, $at, %lo(D_8010FDC8)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    lbu $v0, 0x5($a0)
    lui $at, %hi(D_8010FDCC)
    addiu $at, $at, %lo(D_8010FDCC)
    addu $at, $at, $a1
    sb $a2, 0x0($at)
    lui $at, %hi(D_8010FDC9)
    addiu $at, $at, %lo(D_8010FDC9)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    lbu $v0, 0x9($a0)
    nop
    lui $at, %hi(D_8010FDCD)
    addiu $at, $at, %lo(D_8010FDCD)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    lbu $v0, 0xC($a0)
    nop
    lui $at, %hi(D_8010FDD0)
    addiu $at, $at, %lo(D_8010FDD0)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    lbu $v0, 0xD($a0)
    nop
    lui $at, %hi(D_8010FDD1)
    addiu $at, $at, %lo(D_8010FDD1)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    lhu $v0, 0x2($a0)
    nop
    lui $at, %hi(D_8010FDC6)
    addiu $at, $at, %lo(D_8010FDC6)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lhu $v0, 0x6($a0)
    nop
    lui $at, %hi(D_8010FDCA)
    addiu $at, $at, %lo(D_8010FDCA)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    jr $ra
     nop
