# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80025B38 MenuPictureAreaStore
# WHAT IT DOES: Keeps the part of video memory that the pictures of the menus' items take.
# HOW: Reads 48 by 120 from 832, 388.
# Entry: where to. Exit: nothing.
.section .text.MenuPictureAreaStore, "ax", @progbits
.globl MenuPictureAreaStore
MenuPictureAreaStore:
    addiu $sp, $sp, -0x20
    addu $a1, $a0, $zero
    ori $v0, $zero, 0x340
    sh $v0, 0x10($sp)
    ori $v0, $zero, 0x184
    sh $v0, 0x12($sp)
    ori $v0, $zero, 0x30
    sh $v0, 0x14($sp)
    ori $v0, $zero, 0x78
    addiu $a0, $sp, 0x10
    sw $ra, 0x18($sp)
    jal StoreImage
     sh $v0, 0x16($sp)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80025B7C MenuPictureAreaLoad
# WHAT IT DOES: Gives back what MenuPictureAreaStore kept.
# HOW: Writes the same part of video memory.
# Entry: where from. Exit: nothing.
.section .text.MenuPictureAreaLoad, "ax", @progbits
.globl MenuPictureAreaLoad
MenuPictureAreaLoad:
    addiu $sp, $sp, -0x20
    addu $a1, $a0, $zero
    ori $v0, $zero, 0x340
    sh $v0, 0x10($sp)
    ori $v0, $zero, 0x184
    sh $v0, 0x12($sp)
    ori $v0, $zero, 0x30
    sh $v0, 0x14($sp)
    ori $v0, $zero, 0x78
    addiu $a0, $sp, 0x10
    sw $ra, 0x18($sp)
    jal LoadImage
     sh $v0, 0x16($sp)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80025BC0 AllPalettesStore
# WHAT IT DOES: Keeps the nine palettes in video memory where those of all portraits go.
# HOW: Reads nine lines from 384, 0.
# Entry: where to. Exit: nothing.
.section .text.AllPalettesStore, "ax", @progbits
.globl AllPalettesStore
AllPalettesStore:
    addiu $sp, $sp, -0x20
    addu $a1, $a0, $zero
    ori $v0, $zero, 0x180
    sh $v0, 0x10($sp)
    ori $v0, $zero, 0x100
    sh $v0, 0x14($sp)
    ori $v0, $zero, 0x9
    addiu $a0, $sp, 0x10
    sw $ra, 0x18($sp)
    sh $zero, 0x12($sp)
    jal StoreImage
     sh $v0, 0x16($sp)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80025C00 AllPalettesLoad
# WHAT IT DOES: Gives back what AllPalettesStore kept.
# HOW: Writes the same nine lines.
# Entry: where from. Exit: nothing.
.section .text.AllPalettesLoad, "ax", @progbits
.globl AllPalettesLoad
AllPalettesLoad:
    addiu $sp, $sp, -0x20
    addu $a1, $a0, $zero
    ori $v0, $zero, 0x180
    sh $v0, 0x10($sp)
    ori $v0, $zero, 0x100
    sh $v0, 0x14($sp)
    ori $v0, $zero, 0x9
    addiu $a0, $sp, 0x10
    sw $ra, 0x18($sp)
    sh $zero, 0x12($sp)
    jal LoadImage
     sh $v0, 0x16($sp)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80025C40 PartyPalettesLoad
# WHAT IT DOES: Puts the palettes of the party's portraits into video memory.
# HOW: Writes three lines from 256, 493.
# Entry: where from. Exit: nothing.
.section .text.PartyPalettesLoad, "ax", @progbits
.globl PartyPalettesLoad
PartyPalettesLoad:
    addiu $sp, $sp, -0x20
    addu $a1, $a0, $zero
    ori $v1, $zero, 0x100
    ori $v0, $zero, 0x1ED
    sh $v0, 0x12($sp)
    ori $v0, $zero, 0x3
    addiu $a0, $sp, 0x10
    sw $ra, 0x18($sp)
    sh $v1, 0x10($sp)
    sh $v1, 0x14($sp)
    jal LoadImage
     sh $v0, 0x16($sp)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80025C80 PartyPalettesStore
# WHAT IT DOES: Keeps the palettes of the party's portraits.
# HOW: Reads the same three lines.
# Entry: where to. Exit: nothing.
.section .text.PartyPalettesStore, "ax", @progbits
.globl PartyPalettesStore
PartyPalettesStore:
    addiu $sp, $sp, -0x20
    addu $a1, $a0, $zero
    ori $v1, $zero, 0x100
    ori $v0, $zero, 0x1ED
    sh $v0, 0x12($sp)
    ori $v0, $zero, 0x3
    addiu $a0, $sp, 0x10
    sw $ra, 0x18($sp)
    sh $v1, 0x10($sp)
    sh $v1, 0x14($sp)
    jal StoreImage
     sh $v0, 0x16($sp)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80025CC0 PictureFileLoad
# WHAT IT DOES: Puts the pictures of a file into video memory at places given by the caller.
# HOW: The places in the file are written over, for the palette and for the picture.
# Entry: the file, the picture's place, the palette's place. Exit: nothing.
.section .text.PictureFileLoad, "ax", @progbits
.globl PictureFileLoad
PictureFileLoad:
    addiu $sp, $sp, -0x40
    sw $s3, 0x34($sp)
    lw $s3, 0x50($sp)
    sw $s0, 0x28($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x2C($sp)
    addu $s1, $a2, $zero
    sw $s2, 0x30($sp)
    sw $ra, 0x38($sp)
    jal OpenTIM
     addu $s2, $a3, $zero
.L80025CEC:
    jal ReadTIM
     addiu $a0, $sp, 0x10
    beq $v0, $zero, .L80025D84
     nop
    lw $v0, 0x18($sp)
    nop
    beq $v0, $zero, .L80025D3C
     nop
    lw $v0, 0x14($sp)
    nop
    sh $s2, 0x0($v0)
    lw $v0, 0x14($sp)
    nop
    sh $s3, 0x2($v0)
    lw $a0, 0x14($sp)
    lw $a1, 0x18($sp)
    jal LoadImage
     nop
    jal DrawSync
     addu $a0, $zero, $zero
.L80025D3C:
    lw $v0, 0x20($sp)
    nop
    beq $v0, $zero, .L80025CEC
     nop
    lw $v0, 0x1C($sp)
    nop
    sh $s0, 0x0($v0)
    lw $v0, 0x1C($sp)
    nop
    sh $s1, 0x2($v0)
    lw $a0, 0x1C($sp)
    lw $a1, 0x20($sp)
    jal LoadImage
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    j .L80025CEC
     nop
.L80025D84:
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine main 80025DA4 PortraitsLoadAll
# WHAT IT DOES: Loads the portraits of all nine characters.
# HOW: Reads one file after the other and puts them into two columns of five.
# Entry: nothing. Exit: nothing.
.section .text.PortraitsLoadAll, "ax", @progbits
.globl PortraitsLoadAll
PortraitsLoadAll:
    addiu $sp, $sp, -0x1038
    sw $s0, 0x1020($sp)
    addu $s0, $zero, $zero
    sw $s3, 0x102C($sp)
    addiu $s3, $sp, 0x20
    lui $v0, %hi(portrait_files)
    addiu $v0, $v0, %lo(portrait_files)
    sw $s2, 0x1028($sp)
    addiu $s2, $v0, 0x4
    sw $s1, 0x1024($sp)
    addu $s1, $v0, $zero
    sw $ra, 0x1030($sp)
    addu $a2, $s3, $zero
.L80025DD8:
    lw $a0, 0x0($s1)
    lw $a1, 0x0($s2)
    jal DiscReadWait
     addu $a3, $zero, $zero
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $s0, $v0
    addiu $s2, $s2, 0x8
    addiu $s1, $s1, 0x8
    addu $a0, $s3, $zero
    ori $a3, $zero, 0x180
    sra $v0, $s0, 31
    sw $s0, 0x10($sp)
    mfhi $t0
    sra $v1, $t0, 1
    subu $v1, $v1, $v0
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $a1, $a1, 3
    addiu $a1, $a1, 0x340
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $v0, $s0, $v0
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 4
    jal PictureFileLoad
     addiu $a2, $a2, 0x100
    jal DrawSync
     addu $a0, $zero, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x9
    bne $v0, $zero, .L80025DD8
     addu $a2, $s3, $zero
    lw $ra, 0x1030($sp)
    lw $s3, 0x102C($sp)
    lw $s2, 0x1028($sp)
    lw $s1, 0x1024($sp)
    lw $s0, 0x1020($sp)
    addiu $sp, $sp, 0x1038
    jr $ra
     nop

# @routine main 80025E80 PortraitsPutParty
# WHAT IT DOES: Puts the portraits of the party where the menus take them from.
# HOW: Copies picture and palette of each member inside video memory, then keeps the palettes. The test for
# an empty place never holds, since the place's byte has no sign.
# Entry: nothing. Exit: nothing.
.section .text.PortraitsPutParty, "ax", @progbits
.globl PortraitsPutParty
PortraitsPutParty:
    addiu $sp, $sp, -0x38
    addu $a0, $zero, $zero
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    jal DrawSync
     sw $s0, 0x18($sp)
    addu $s3, $zero, $zero
    ori $s5, $zero, 0x340
    ori $s4, $zero, 0x100
    ori $s1, $zero, 0x1ED
    ori $s2, $zero, 0x138
.L80025EBC:
    lui $at, %hi(D_8009C03F)
    addiu $at, $at, %lo(D_8009C03F)
    addu $at, $at, $s1
    lbu $s0, 0x0($at)
    addiu $v0, $zero, -0x1
    beq $s0, $v0, .L80025F8C
     ori $v0, $zero, 0x18
    sh $v0, 0x14($sp)
    ori $v0, $zero, 0x30
    sh $v0, 0x16($sp)
    slti $v0, $s0, 0x5
    sh $s5, 0x10($sp)
    bne $v0, $zero, .L80025F00
     sh $s4, 0x12($sp)
    ori $v0, $zero, 0x358
    j .L80025F04
     sh $v0, 0x10($sp)
.L80025F00:
    sh $s5, 0x10($sp)
.L80025F04:
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $s0, $v0
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x3C0
    addu $a2, $s2, $zero
    sra $v0, $s0, 31
    mfhi $a3
    sra $v1, $a3, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $v0, $s0, $v0
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x12($sp)
    sll $v1, $v1, 4
    addu $v0, $v0, $v1
    jal MoveImage
     sh $v0, 0x12($sp)
    jal DrawSync
     addu $a0, $zero, $zero
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x100
    addu $a2, $s1, $zero
    ori $v0, $zero, 0x180
    sh $v0, 0x10($sp)
    ori $v0, $zero, 0x1
    sh $s0, 0x12($sp)
    sh $s4, 0x14($sp)
    jal MoveImage
     sh $v0, 0x16($sp)
    jal DrawSync
     addu $a0, $zero, $zero
.L80025F8C:
    addiu $s1, $s1, 0x1
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L80025EBC
     addiu $s2, $s2, 0x30
    lui $a0, %hi(party_palettes)
    addiu $a0, $a0, %lo(party_palettes)
    jal PartyPalettesStore
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine main 80025FE0 PortraitsNothing
# WHAT IT DOES: Does nothing. Nothing is known to reach it.
# HOW: Returns at once.
# Entry: nothing. Exit: nothing.
.section .text.PortraitsNothing, "ax", @progbits
.globl PortraitsNothing
PortraitsNothing:
    jr $ra
     nop
