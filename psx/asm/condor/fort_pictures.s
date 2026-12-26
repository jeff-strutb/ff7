# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800A2640 DrawDamageNumbers
# WHAT IT DOES: Moves and draws the numbers of damage and healing.
# HOW: A number lives for 35 frames and rises one line every two frames. In its second frame its picture gets the
#      colours: palette 0 for damage, 4 for healing.
# Entry: nothing. Exit: nothing.
.section .text.DrawDamageNumbers, "ax", @progbits
.globl DrawDamageNumbers
DrawDamageNumbers:
    addiu $sp, $sp, -0x38
    sw $s4, 0x30($sp)
    addu $s4, $zero, $zero
    sw $s0, 0x20($sp)
    addu $s0, $zero, $zero
    sw $s2, 0x28($sp)
    ori $s2, $zero, 0x674
    sw $s1, 0x24($sp)
    ori $s1, $zero, 0x3B
    sw $ra, 0x34($sp)
    sw $s3, 0x2C($sp)
.L800A266C:
    lui $at, %hi(damage_numbers)
    addiu $at, $at, %lo(damage_numbers)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800A275C
     addu $v1, $v0, $zero
    addiu $v0, $v1, 0x1
    lui $at, %hi(damage_numbers)
    addiu $at, $at, %lo(damage_numbers)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(damage_numbers)
    addiu $at, $at, %lo(damage_numbers)
    addu $at, $at, $s0
    lhu $a0, 0x0($at)
    ori $v0, $zero, 0x2
    andi $v1, $a0, 0x7FFF
    bne $v1, $v0, .L800A26DC
     addu $s3, $v1, $zero
    andi $v0, $a0, 0x8000
    bne $v0, $zero, .L800A26D0
     andi $a0, $s1, 0xFFFF
    j .L800A26D4
     addu $a1, $zero, $zero
.L800A26D0:
    ori $a1, $zero, 0x4
.L800A26D4:
    jal SetFortPicturePalette
     nop
.L800A26DC:
    slti $v0, $s3, 0x24
    bne $v0, $zero, .L800A2700
     sll $v1, $s3, 16
    lui $at, %hi(damage_numbers)
    addiu $at, $at, %lo(damage_numbers)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    j .L800A2760
     addiu $s0, $s0, 0x8
.L800A2700:
    andi $a0, $s1, 0xFFFF
    ori $a1, $zero, 0xFFFF
    lui $at, %hi(D_8012C600)
    addiu $at, $at, %lo(D_8012C600)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    sra $v1, $v1, 17
    lui $at, %hi(D_8010BB9A)
    addiu $at, $at, %lo(D_8010BB9A)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lui $at, %hi(D_8012C602)
    addiu $at, $at, %lo(D_8012C602)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_8010BB9C)
    addiu $at, $at, %lo(D_8010BB9C)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal DrawFortPicture
     addu $a2, $zero, $zero
.L800A275C:
    addiu $s0, $s0, 0x8
.L800A2760:
    addiu $s2, $s2, 0x1C
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x10
    bne $v0, $zero, .L800A266C
     addiu $s1, $s1, 0x1
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine condor 800A2798 SetDamageNumber
# WHAT IT DOES: Writes a number of damage as its two last digits.
# HOW: Copies the digits into the sheet of damage numbers, which has room for sixteen side by side. The tens are left
#      blank for a number below 10.
# Entry: the damage number's slot, the number. Exit: damage_number_added counts the numbers that were written.
.section .text.SetDamageNumber, "ax", @progbits
.globl SetDamageNumber
SetDamageNumber:
    lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    mult $a1, $v0
    addu $t0, $a0, $zero
    lui $a0, 0x6666
    ori $a0, $a0, 0x6667
    sra $v0, $a1, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $a1, $v0
    mult $v0, $a0
    sll $a0, $t0, 3
    lui $v1, %hi(damage_number_pixels)
    addiu $v1, $v1, %lo(damage_number_pixels)
    addu $a0, $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    bne $v1, $zero, .L800A2810
     addu $a2, $zero, $zero
    slti $v0, $a1, 0x64
    bne $v0, $zero, .L800A2844
     nop
.L800A2810:
    lui $a3, 0x8019
    ori $a3, $a3, 0x8880
    sll $v1, $v1, 2
.L800A281C:
    addu $v0, $v1, $a3
    addiu $v1, $v1, 0x80
    lw $v0, 0x0($v0)
    addiu $a2, $a2, 0x1
    sw $v0, 0x0($a0)
    slti $v0, $a2, 0x8
    bne $v0, $zero, .L800A281C
     addiu $a0, $a0, 0x80
    j .L800A285C
     lui $v0, 0x6666
.L800A2844:
    ori $a2, $zero, 0x7
.L800A2848:
    sw $zero, 0x0($a0)
    addiu $a2, $a2, -0x1
    bgez $a2, .L800A2848
     addiu $a0, $a0, 0x80
    lui $v0, 0x6666
.L800A285C:
    ori $v0, $v0, 0x6667
    mult $a1, $v0
    sll $v1, $t0, 3
    lui $v0, %hi(damage_number_pixels)
    addiu $v0, $v0, %lo(damage_number_pixels)
    addu $a0, $v1, $v0
    addu $a2, $zero, $zero
    lui $a3, 0x8019
    ori $a3, $a3, 0x8880
    sra $v1, $a1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $v1, $a1, $v0
    sll $v1, $v1, 2
.L800A28A4:
    addu $v0, $v1, $a3
    addiu $v1, $v1, 0x80
    lw $v0, 0x0($v0)
    addiu $a2, $a2, 0x1
    sw $v0, 0x4($a0)
    slti $v0, $a2, 0x8
    bne $v0, $zero, .L800A28A4
     addiu $a0, $a0, 0x80
    lui $v0, %hi(damage_number_added)
    lhu $v0, %lo(damage_number_added)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(damage_number_added)
    sh $v0, %lo(damage_number_added)($at)
    jr $ra
     nop

# @routine condor 800A28E4 SetupFortPicture
# WHAT IT DOES: Sets a picture up that is made of tiles.
# HOW: Takes the next free sprites of both draw buffers, one for each tile, and gives them their place on the
#      texture page. Palettes from line 256 on stand 64 to the left and 256 further up.
# Entry: the picture's number, its size in tiles, its place on the page, the page's depth, the kind of blending plus 1
#      or 0 for none, the page's place, the palette's place, the place it is drawn relative to. Exit: fort_next_sprite is the
#      next free sprite.
.section .text.SetupFortPicture, "ax", @progbits
.globl SetupFortPicture
SetupFortPicture:
    addiu $sp, $sp, -0x58
    lw $t0, 0x70($sp)
    lw $t1, 0x84($sp)
    sw $s7, 0x4C($sp)
    lhu $s7, 0x68($sp)
    sw $s2, 0x38($sp)
    lhu $s2, 0x6C($sp)
    sw $s3, 0x3C($sp)
    lhu $s3, 0x74($sp)
    sw $s5, 0x44($sp)
    lhu $s5, 0x78($sp)
    addu $t2, $a1, $zero
    sh $a3, 0x18($sp)
    lhu $a3, 0x7C($sp)
    lhu $a1, 0x80($sp)
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s6, 0x48($sp)
    sw $s4, 0x40($sp)
    sw $s1, 0x34($sp)
    addu $fp, $t0, $zero
    andi $v0, $fp, 0xFFFF
    bne $v0, $zero, .L800A294C
     sw $s0, 0x30($sp)
    j .L800A2950
     addu $s0, $zero, $zero
.L800A294C:
    addiu $s0, $t0, -0x1
.L800A2950:
    andi $v1, $a0, 0xFFFF
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(fort_pictures)
    addiu $v1, $v1, %lo(fort_pictures)
    addu $s1, $v0, $v1
    andi $a1, $a1, 0xFFFF
    lui $a0, %hi(fort_next_sprite)
    lhu $a0, %lo(fort_next_sprite)($a0)
    sltiu $v0, $a1, 0x100
    sh $t2, 0x2($s1)
    sh $a2, 0x4($s1)
    sh $zero, 0x6($s1)
    sh $zero, 0x8($s1)
    sw $t1, 0xC($s1)
    bne $v0, $zero, .L800A29A4
     sh $a0, 0x0($s1)
    addiu $a0, $a3, -0x40
    j .L800A29A8
     addiu $a1, $a1, -0x100
.L800A29A4:
    addu $a0, $a3, $zero
.L800A29A8:
    jal GetClut
     nop
    addu $s4, $v0, $zero
    addu $a0, $s2, $zero
    andi $a1, $s0, 0xFFFF
    addu $a2, $s3, $zero
    jal GetTPage
     addu $a3, $s5, $zero
    addiu $a0, $s1, 0x10
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    lhu $v0, 0x4($s1)
    nop
    blez $v0, .L800A2B0C
     addu $s3, $zero, $zero
    lui $s5, %hi(D_80120C2C)
    addiu $s5, $s5, %lo(D_80120C2C)
    addiu $s6, $s5, 0x69BC
.L800A29FC:
    lhu $v0, 0x2($s1)
    nop
    blez $v0, .L800A2AF8
     addu $s0, $zero, $zero
    addu $s2, $s7, $zero
    andi $v0, $fp, 0xFFFF
.L800A2A14:
    beq $v0, $zero, .L800A2A4C
     ori $a1, $zero, 0x1
    lui $a0, %hi(fort_next_sprite)
    lh $a0, %lo(fort_next_sprite)($a0)
    nop
    sll $a0, $a0, 4
    jal SetSemiTrans
     addu $a0, $a0, $s5
    lui $a0, %hi(fort_next_sprite)
    lh $a0, %lo(fort_next_sprite)($a0)
    ori $a1, $zero, 0x1
    sll $a0, $a0, 4
    jal SetSemiTrans
     addu $a0, $a0, $s6
.L800A2A4C:
    lui $v0, %hi(fort_next_sprite)
    lh $v0, %lo(fort_next_sprite)($v0)
    sll $v1, $s0, 4
    sll $v0, $v0, 4
    lui $at, %hi(D_80120C3A)
    addiu $at, $at, %lo(D_80120C3A)
    addu $at, $at, $v0
    sh $s4, 0x0($at)
    lui $at, %hi(D_801275F6)
    addiu $at, $at, %lo(D_801275F6)
    addu $at, $at, $v0
    sh $s4, 0x0($at)
    lhu $t3, 0x18($sp)
    addu $v0, $v0, $s5
    addu $v1, $t3, $v1
    sb $v1, 0xC($v0)
    lui $v0, %hi(fort_next_sprite)
    lh $v0, %lo(fort_next_sprite)($v0)
    nop
    sll $v0, $v0, 4
    addu $v0, $v0, $s5
    sb $s2, 0xD($v0)
    lui $v0, %hi(fort_next_sprite)
    lh $v0, %lo(fort_next_sprite)($v0)
    nop
    sll $v0, $v0, 4
    addu $v0, $v0, $s6
    sb $v1, 0xC($v0)
    lui $v0, %hi(fort_next_sprite)
    lh $v0, %lo(fort_next_sprite)($v0)
    addiu $s0, $s0, 0x1
    sll $v0, $v0, 4
    addu $v0, $v0, $s6
    sb $s2, 0xD($v0)
    lui $v0, %hi(fort_next_sprite)
    lhu $v0, %lo(fort_next_sprite)($v0)
    lhu $v1, 0x2($s1)
    addiu $v0, $v0, 0x1
    slt $v1, $s0, $v1
    lui $at, %hi(fort_next_sprite)
    sh $v0, %lo(fort_next_sprite)($at)
    bne $v1, $zero, .L800A2A14
     andi $v0, $fp, 0xFFFF
.L800A2AF8:
    lhu $v0, 0x4($s1)
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $v0
    bne $v0, $zero, .L800A29FC
     addiu $s7, $s7, 0x10
.L800A2B0C:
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

# @routine condor 800A2B40 DrawFortPicture
# WHAT IT DOES: Draws a picture that is made of tiles.
# HOW: Adds the picture's shift to its place, puts its sprites side by side relative to the view and adds the draw mode
#      last, so that it comes first.
# Entry: the picture's number, its place, or 65535 to keep the place it has. Exit: nothing.
.section .text.DrawFortPicture, "ax", @progbits
.globl DrawFortPicture
DrawFortPicture:
    addiu $sp, $sp, -0x28
    addu $a3, $a1, $zero
    andi $a0, $a0, 0xFFFF
    lui $v0, %hi(fort_current_buffer)
    lw $v0, %lo(fort_current_buffer)($v0)
    lui $v1, %hi(fort_pictures)
    addiu $v1, $v1, %lo(fort_pictures)
    addiu $t2, $v0, 0x70
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $a1, $v0, $v1
    andi $v1, $a3, 0xFFFF
    ori $v0, $zero, 0xFFFF
    beq $v1, $v0, .L800A2B88
     sw $ra, 0x20($sp)
    sh $a3, 0x6($a1)
    sh $a2, 0x8($a1)
.L800A2B88:
    lw $a0, 0xC($a1)
    nop
    beq $a0, $zero, .L800A2BC0
     addu $t1, $zero, $zero
    lhu $v0, 0x6($a1)
    lhu $v1, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($a1)
    lhu $v0, 0x8($a1)
    lhu $v1, 0x2($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($a1)
.L800A2BC0:
    lhu $v0, 0x0($a1)
    lui $v1, %hi(fort_current_buffer)
    lw $v1, %lo(fort_current_buffer)($v1)
    lhu $a0, 0x4($a1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $a0, $zero, .L800A2C98
     addu $a2, $v0, $v1
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800A2BFC:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800A2C80
     addu $a0, $zero, $zero
    addiu $a3, $a2, 0xA
.L800A2C10:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a0
    subu $v0, $v0, $t4
    sh $v0, -0x2($a3)
    lhu $v0, 0x8($a1)
    addiu $a0, $a0, 0x10
    addu $v0, $v0, $t1
    subu $v0, $v0, $t3
    sh $v0, 0x0($a3)
    addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x0($t2)
    and $v0, $v0, $t5
    and $v1, $v1, $t0
    or $v0, $v0, $v1
    sw $v0, 0x0($a2)
    lw $v0, 0x0($t2)
    and $v1, $a2, $t0
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($t2)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800A2C10
     addiu $a2, $a2, 0x10
.L800A2C80:
    lhu $v0, 0x4($a1)
    addiu $t1, $t1, 0x10
    sll $v0, $v0, 4
    slt $v0, $t1, $v0
    bne $v0, $zero, .L800A2BFC
     nop
.L800A2C98:
    addu $a0, $t2, $zero
    jal AddPrim
     addiu $a1, $a1, 0x10
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine condor 800A2CB4 SetFortPicturePalette
# WHAT IT DOES: Gives a picture another palette.
# HOW: Sets it in the picture's sprites in both draw buffers. The palettes stand from line 240 on.
# Entry: the picture's number, the palette's number. Exit: nothing.
.section .text.SetFortPicturePalette, "ax", @progbits
.globl SetFortPicturePalette
SetFortPicturePalette:
    addiu $sp, $sp, -0x28
    andi $a0, $a0, 0xFFFF
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(fort_pictures)
    addiu $v1, $v1, %lo(fort_pictures)
    addu $v0, $v0, $v1
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lhu $a0, 0x2($v0)
    lhu $v1, 0x4($v0)
    nop
    mult $a0, $v1
    andi $a1, $a1, 0xFFFF
    addiu $a1, $a1, 0xF0
    lhu $v1, 0x0($v0)
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    ori $a0, $zero, 0x380
    sll $v1, $v1, 4
    addu $s1, $v1, $v0
    addiu $v0, $v0, 0x69BC
    mflo $s2
    jal GetClut
     addu $s0, $v1, $v0
    addu $v1, $zero, $zero
    blez $s2, .L800A2D4C
     addu $a0, $v0, $zero
.L800A2D30:
    sh $a0, 0xE($s0)
    sh $a0, 0xE($s1)
    addiu $s1, $s1, 0x10
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $s2
    bne $v0, $zero, .L800A2D30
     addiu $s0, $s0, 0x10
.L800A2D4C:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
