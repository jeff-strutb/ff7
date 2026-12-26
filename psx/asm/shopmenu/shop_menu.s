# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine shopmenu 801D01B8 ShopIsNegative
# WHAT IT DOES: Tells whether a number is below 0.
# HOW: One comparison.
# Entry: the number. Exit: 1 if it is, else 0.
.section .text.ShopIsNegative, "ax", @progbits
.globl ShopIsNegative
ShopIsNegative:
    jr $ra
     srl $v0, $a0, 31

# @routine shopmenu 801D0F90 CountMateriaInStock
# WHAT IT DOES: Counts how many of one kind of materia lie in the stock.
# HOW: It looks at the number of every place.
# Entry: the materia's number, 255 for an empty place. Exit: the count.
.section .text.CountMateriaInStock, "ax", @progbits
.globl CountMateriaInStock
CountMateriaInStock:
    ori $v0, $zero, 0xFF
    bne $a0, $v0, .L801D0FA4
     addu $a1, $zero, $zero
    j .L801D0FD8
     addu $v0, $zero, $zero
.L801D0FA4:
    addu $a2, $zero, $zero
    lui $v1, %hi(D_8009CE60)
    addiu $v1, $v1, %lo(D_8009CE60)
.L801D0FB0:
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a0, .L801D0FC4
     nop
    addiu $a2, $a2, 0x1
.L801D0FC4:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0xC8
    bne $v0, $zero, .L801D0FB0
     addiu $v1, $v1, 0x4
    addu $v0, $a2, $zero
.L801D0FD8:
    jr $ra
     nop

# @routine shopmenu 801D0FE0 ChooseShop
# WHAT IT DOES: Chooses the shop that is opened.
# HOW: The shop's record tells its title and who talks.
# Entry: the shop's number. Exit: shop_number the shop, shop_title the title, shop_speech the speech.
.section .text.ChooseShop, "ax", @progbits
.globl ChooseShop
ChooseShop:
    ori $v0, $zero, 0x1
    lui $at, %hi(menu_draw_flag)
    sb $v0, %lo(menu_draw_flag)($at)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(shop_number)
    sw $a0, %lo(shop_number)($at)
    lui $at, %hi(D_801D4715)
    addiu $at, $at, %lo(D_801D4715)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    lui $at, %hi(shop_speech)
    sw $v1, %lo(shop_speech)($at)
    lui $at, %hi(shops)
    addiu $at, $at, %lo(shops)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $at, %hi(shop_unread)
    sw $zero, %lo(shop_unread)($at)
    lui $at, %hi(shop_title)
    sw $v0, %lo(shop_title)($at)
    jr $ra
     nop

# @routine shopmenu 801D104C GetMateriaSellingPrice
# WHAT IT DOES: Gives the gil a materia of the stock sells for.
# HOW: It is worth its AP. A mastered one is worth 70 times its price. Materia with a price of 1 sells for 1.
# Entry: the word of the materia, -1 for an empty place. Exit: the gil.
.section .text.GetMateriaSellingPrice, "ax", @progbits
.globl GetMateriaSellingPrice
GetMateriaSellingPrice:
    addiu $v0, $zero, -0x1
    bne $a0, $v0, .L801D1060
     andi $v0, $a0, 0xFF
    j .L801D10A8
     addu $v0, $zero, $zero
.L801D1060:
    lui $v1, %hi(shop_prices)
    lw $v1, %lo(shop_prices)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x600($v0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D10A8
     srl $a0, $a0, 8
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    bne $a0, $v0, .L801D10A8
     addu $v0, $a0, $zero
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $a0, $v0, 1
    addu $v0, $a0, $zero
.L801D10A8:
    jr $ra
     nop

# @routine shopmenu 801D10B0 GetMasteredMateriaPrice
# WHAT IT DOES: Gives the gil a materia sells for once it is mastered.
# HOW: 70 times its price, but 1 where the price is 1.
# Entry: the word of the materia, -1 for an empty place. Exit: the gil.
.section .text.GetMasteredMateriaPrice, "ax", @progbits
.globl GetMasteredMateriaPrice
GetMasteredMateriaPrice:
    addiu $v0, $zero, -0x1
    bne $a0, $v0, .L801D10C4
     andi $v0, $a0, 0xFF
    j .L801D10FC
     addu $v0, $zero, $zero
.L801D10C4:
    lui $v1, %hi(shop_prices)
    lw $v1, %lo(shop_prices)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x600($v0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D10F8
     sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    j .L801D10FC
     sll $v0, $v0, 1
.L801D10F8:
    ori $v0, $zero, 0x1
.L801D10FC:
    jr $ra
     nop

# @routine shopmenu 801D1104 DrawShopTitleLow
# WHAT IT DOES: Draws the window with the shop's title.
# HOW: Half the title's width is taken off, so it stands in the middle.
# Entry: nothing. Exit: nothing.
.section .text.DrawShopTitleLow, "ax", @progbits
.globl DrawShopTitleLow
DrawShopTitleLow:
    addiu $sp, $sp, -0x20
    ori $a0, $zero, 0x80
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    jal MarkMenuPart
     sw $s0, 0x10($sp)
    lui $v0, %hi(shop_title)
    lw $v0, %lo(shop_title)($v0)
    lui $s0, %hi(shop_titles)
    addiu $s0, $s0, %lo(shop_titles)
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal GetTextWidthLow
     addu $a0, $a0, $s0
    lui $s1, %hi(shop_title_window)
    addiu $s1, $s1, %lo(shop_title_window)
    srl $v1, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    addiu $v1, $v1, -0x3B
    ori $a1, $zero, 0xB
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s1)
    lui $v0, %hi(shop_title)
    lw $v0, %lo(shop_title)($v0)
    subu $a0, $a0, $v1
    sll $a2, $v0, 2
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    jal DrawMenuTextLow
     addu $a2, $a2, $s0
    jal DrawMenuWindowLow
     addu $a0, $s1, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine shopmenu 801D11A4 DrawShopComparisonLow
# WHAT IT DOES: Draws the nine characters, and for a weapon or an armor what it would do to attack and defense.
# HOW: The members of the party get a frame that grows bright and dark. For each character with a record it
#      draws the portrait. If the thing under the cursor is a weapon or an armor the character can wear,
#      the old and the new figures stand beside it, green when they grow and red when they fall.
# Entry: the frame's number. Exit: nothing.
.section .text.DrawShopComparisonLow, "ax", @progbits
.globl DrawShopComparisonLow
DrawShopComparisonLow:
    addiu $sp, $sp, -0x68
    sw $s0, 0x40($sp)
    addu $s0, $a0, $zero
    sw $s3, 0x4C($sp)
    addu $s3, $zero, $zero
    sw $ra, 0x64($sp)
    sw $fp, 0x60($sp)
    sw $s7, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
.L801D11D8:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s3
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L801D1268
     lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    mult $a0, $v0
    andi $s2, $s0, 0x7F
    sra $a1, $a0, 31
    mfhi $t1
    subu $a1, $t1, $a1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    subu $a0, $a0, $v1
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    addiu $s4, $v0, 0xE
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    slti $v0, $s2, 0x40
    bne $v0, $zero, .L801D124C
     addiu $s6, $v1, 0x91
    ori $v0, $zero, 0x7F
    subu $s2, $v0, $s2
.L801D124C:
    sll $v0, $s2, 2
    sw $v0, 0x10($sp)
    addu $a0, $s4, $zero
    addu $a1, $s6, $zero
    ori $a2, $zero, 0x18
    jal DrawGreyOutlineLow
     ori $a3, $zero, 0x18
.L801D1268:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801D11D8
     nop
    jal SetMenuTextLimit
     ori $a0, $zero, 0x2
    addu $s3, $zero, $zero
    sw $zero, 0x38($sp)
.L801D1288:
    lui $v0, %hi(available_characters)
    lhu $v0, %lo(available_characters)($v0)
    nop
    srav $v0, $v0, $s3
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D1680
     lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    mult $s3, $v0
    sra $a1, $s3, 31
    mfhi $t1
    subu $a1, $t1, $a1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    subu $a0, $s3, $v1
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    addiu $s4, $v0, 0xE
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    slti $v0, $s3, 0x5
    bne $v0, $zero, .L801D12FC
     addiu $s6, $v1, 0x91
    ori $v0, $zero, 0x30
    j .L801D1300
     sw $v0, 0x10($sp)
.L801D12FC:
    sw $zero, 0x10($sp)
.L801D1300:
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $s3, $v0
    addu $a0, $s4, $zero
    addu $a1, $s6, $zero
    ori $a2, $zero, 0x18
    ori $a3, $zero, 0x18
    ori $v0, $zero, 0x30
    sw $v0, 0x18($sp)
    sw $v0, 0x1C($sp)
    sra $v0, $s3, 31
    sw $s3, 0x20($sp)
    sw $zero, 0x24($sp)
    mfhi $t1
    sra $t0, $t1, 1
    subu $t0, $t0, $v0
    sll $v1, $t0, 2
    addu $v1, $v1, $t0
    subu $v1, $s3, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    jal DrawCharacterPortraitLow
     sw $v0, 0x14($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    addiu $a3, $sp, 0x28
    ori $v0, $zero, 0x100
    sh $zero, 0x28($sp)
    sh $zero, 0x2A($sp)
    sh $v0, 0x2C($sp)
    jal DrawModeAdd
     sh $v0, 0x2E($sp)
    lw $t1, 0x38($sp)
    nop
    lui $at, %hi(D_8009C754)
    addiu $at, $at, %lo(D_8009C754)
    addu $at, $at, $t1
    lbu $v1, 0x0($at)
    lui $a0, %hi(D_801D95FC)
    lh $a0, %lo(D_801D95FC)($a0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C755)
    addiu $at, $at, %lo(D_8009C755)
    addu $at, $at, $t1
    lbu $v1, 0x0($at)
    lui $at, %hi(D_800738A4)
    addiu $at, $at, %lo(D_800738A4)
    addu $at, $at, $v0
    lbu $s5, 0x0($at)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_801D9605)
    lb $v1, %lo(D_801D9605)($v1)
    lui $at, %hi(D_80071E46)
    addiu $at, $at, %lo(D_80071E46)
    addu $at, $at, $v0
    lbu $fp, 0x0($at)
    addu $v1, $v1, $a0
    lui $a0, %hi(shop_number)
    lw $a0, %lo(shop_number)($a0)
    sll $v1, $v1, 3
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    lui $at, %hi(D_801D471C)
    addiu $at, $at, %lo(D_801D471C)
    addu $at, $at, $v1
    lw $a0, 0x0($at)
    sw $fp, 0x30($sp)
    lui $at, %hi(D_801D4718)
    addiu $at, $at, %lo(D_801D4718)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D1680
     addu $s7, $s5, $zero
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D1474
     nop
    beq $v1, $zero, .L801D1488
     slti $v0, $a0, 0x80
    j .L801D1548
     slt $v0, $s7, $s5
.L801D1474:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D1680
     slt $v0, $s7, $s5
    j .L801D1548
     nop
.L801D1488:
    bne $v0, $zero, .L801D1680
     slti $v0, $a0, 0x100
    beq $v0, $zero, .L801D14E8
     addiu $v0, $a0, -0x80
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_800738AE)
    addiu $at, $at, %lo(D_800738AE)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    srav $v0, $v0, $s3
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D1680
     nop
    lui $at, %hi(D_800738A4)
    addiu $at, $at, %lo(D_800738A4)
    addu $at, $at, $v1
    lbu $s5, 0x0($at)
    j .L801D1548
     slt $v0, $s7, $s5
.L801D14E8:
    slti $v0, $a0, 0x120
    beq $v0, $zero, .L801D153C
     addiu $v0, $a0, -0x100
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_80071E56)
    addiu $at, $at, %lo(D_80071E56)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    srav $v0, $v0, $s3
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D1680
     slt $v0, $s7, $s5
    lui $at, %hi(D_80071E46)
    addiu $at, $at, %lo(D_80071E46)
    addu $at, $at, $v1
    lbu $fp, 0x0($at)
    j .L801D1548
     nop
.L801D153C:
    slti $v0, $a0, 0x140
    bne $v0, $zero, .L801D1680
     slt $v0, $s7, $s5
.L801D1548:
    beq $v0, $zero, .L801D1558
     slt $v0, $s5, $s7
    j .L801D1564
     ori $s2, $zero, 0x6
.L801D1558:
    beq $v0, $zero, .L801D1564
     ori $s2, $zero, 0x7
    ori $s2, $zero, 0x2
.L801D1564:
    addiu $s1, $s4, 0x1D
    addu $a0, $s1, $zero
    addiu $a1, $s6, 0xE
    lui $s0, %hi(D_801D678A)
    addiu $s0, $s0, %lo(D_801D678A)
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addu $a0, $s1, $zero
    addiu $a1, $s6, 0x2
    addiu $a2, $s0, -0x2
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addiu $a0, $s4, 0x30
    addiu $s0, $s6, 0x4
    addu $a1, $s0, $zero
    addu $a2, $s7, $zero
    ori $a3, $zero, 0x3
    ori $v0, $zero, 0x7
    jal DrawNumberLow
     sw $v0, 0x10($sp)
    addiu $a0, $s4, 0x45
    addu $a1, $s0, $zero
    ori $a2, $zero, 0xDA
    jal DrawMenuSignLow
     ori $a3, $zero, 0x5
    addiu $a0, $s4, 0x4D
    addu $a1, $s0, $zero
    addu $a2, $s5, $zero
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $s2, 0x10($sp)
    lw $t1, 0x30($sp)
    nop
    slt $v0, $t1, $fp
    beq $v0, $zero, .L801D1600
     slt $v0, $fp, $t1
    j .L801D160C
     ori $s2, $zero, 0x6
.L801D1600:
    beq $v0, $zero, .L801D160C
     ori $s2, $zero, 0x7
    ori $s2, $zero, 0x2
.L801D160C:
    addiu $a0, $s4, 0x30
    addiu $s0, $s6, 0x10
    addu $a1, $s0, $zero
    ori $a3, $zero, 0x3
    lw $a2, 0x30($sp)
    ori $v0, $zero, 0x7
    jal DrawNumberLow
     sw $v0, 0x10($sp)
    addiu $a0, $s4, 0x45
    addu $a1, $s0, $zero
    ori $a2, $zero, 0xDA
    jal DrawMenuSignLow
     ori $a3, $zero, 0x5
    addiu $a0, $s4, 0x4D
    addu $a1, $s0, $zero
    addu $a2, $fp, $zero
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $s2, 0x10($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    addiu $a3, $sp, 0x28
    ori $v0, $zero, 0x100
    sh $zero, 0x28($sp)
    sh $zero, 0x2A($sp)
    sh $v0, 0x2C($sp)
    jal DrawModeAdd
     sh $v0, 0x2E($sp)
.L801D1680:
    addiu $s3, $s3, 0x1
    lw $t1, 0x38($sp)
    slti $v0, $s3, 0x9
    addiu $t1, $t1, 0x84
    bne $v0, $zero, .L801D1288
     sw $t1, 0x38($sp)
    jal SetMenuTextLimit
     ori $a0, $zero, 0x80
    lw $ra, 0x64($sp)
    lw $fp, 0x60($sp)
    lw $s7, 0x5C($sp)
    lw $s6, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine shopmenu 801D16D4 CountOwnedShopGoods
# WHAT IT DOES: Tells how many of the thing under the cursor of the shop's list lie in the stock.
# HOW: Items are counted in their word of the stock, materia one by one. An unknown kind gives no number.
# Entry: nothing. Exit: the count.
.section .text.CountOwnedShopGoods, "ax", @progbits
.globl CountOwnedShopGoods
CountOwnedShopGoods:
    lui $v1, %hi(D_801D9605)
    lb $v1, %lo(D_801D9605)($v1)
    lui $v0, %hi(D_801D95FC)
    lh $v0, %lo(D_801D95FC)($v0)
    lui $a0, %hi(shop_number)
    lw $a0, %lo(shop_number)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801D4718)
    addiu $at, $at, %lo(D_801D4718)
    addu $at, $at, $v1
    lh $a1, 0x0($at)
    lui $at, %hi(D_801D471C)
    addiu $at, $at, %lo(D_801D471C)
    addu $at, $at, $v1
    lw $a0, 0x0($at)
    beq $a1, $v0, .L801D178C
     slti $v0, $a1, 0x2
    beq $v0, $zero, .L801D1758
     nop
    beq $a1, $zero, .L801D176C
     nop
    j .L801D17A0
     nop
.L801D1758:
    ori $v0, $zero, 0x2
    beq $a1, $v0, .L801D179C
     nop
    j .L801D17A0
     nop
.L801D176C:
    jal FindItem
     nop
    andi $a2, $v0, 0xFFFF
    ori $v0, $zero, 0xFFFF
    beq $a2, $v0, .L801D179C
     sra $a2, $a2, 9
    j .L801D17A0
     nop
.L801D178C:
    jal CountMateriaInStock
     andi $a0, $a0, 0xFF
    j .L801D17A0
     addu $a2, $v0, $zero
.L801D179C:
    addu $a2, $zero, $zero
.L801D17A0:
    lw $ra, 0x10($sp)
    addu $v0, $a2, $zero
    jr $ra
     addiu $sp, $sp, 0x18

# @routine shopmenu 801D17B0 CountEquippedMateria
# WHAT IT DOES: Counts how many of one kind of materia the characters wear.
# HOW: It looks through the slots of the weapon and of the armor of every character with a record.
# Entry: the materia's number, 255 for an empty place. Exit: the count.
.section .text.CountEquippedMateria, "ax", @progbits
.globl CountEquippedMateria
CountEquippedMateria:
    ori $v0, $zero, 0xFF
    bne $a0, $v0, .L801D17C4
     addu $a2, $zero, $zero
    j .L801D1860
     addu $v0, $zero, $zero
.L801D17C4:
    addu $a3, $zero, $zero
    lui $v0, %hi(available_characters)
    addiu $v0, $v0, %lo(available_characters)
    lhu $t2, 0x0($v0)
    andi $a0, $a0, 0xFF
    addiu $t1, $v0, -0xFF2
    addiu $t0, $v0, -0x1012
.L801D17E0:
    srav $v0, $t2, $a3
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D1848
     nop
    addu $v1, $zero, $zero
    addu $a1, $t0, $zero
.L801D17F8:
    lbu $v0, 0x0($a1)
    nop
    bne $v0, $a0, .L801D180C
     nop
    addiu $a2, $a2, 0x1
.L801D180C:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801D17F8
     addiu $a1, $a1, 0x4
    addu $v1, $zero, $zero
    addu $a1, $t1, $zero
.L801D1824:
    lbu $v0, 0x0($a1)
    nop
    bne $v0, $a0, .L801D1838
     nop
    addiu $a2, $a2, 0x1
.L801D1838:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801D1824
     addiu $a1, $a1, 0x4
.L801D1848:
    addiu $t1, $t1, 0x84
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x9
    bne $v0, $zero, .L801D17E0
     addiu $t0, $t0, 0x84
    addu $v0, $a2, $zero
.L801D1860:
    jr $ra
     nop

# @routine shopmenu 801D1868 CountEquippedShopGoods
# WHAT IT DOES: Counts how many of the thing under the cursor of the shop's list the characters wear.
# HOW: Every character with a record has one weapon, one armor, one accessory, and 16 materia slots.
# Entry: nothing. Exit: the count.
.section .text.CountEquippedShopGoods, "ax", @progbits
.globl CountEquippedShopGoods
CountEquippedShopGoods:
    addu $a1, $zero, $zero
    addu $t0, $zero, $zero
    lui $v0, %hi(D_801D9605)
    addiu $v0, $v0, %lo(D_801D9605)
    addu $t3, $v0, $zero
    addu $a3, $zero, $zero
    lui $a0, %hi(available_characters)
    addiu $a0, $a0, %lo(available_characters)
    addiu $t2, $a0, -0x1012
    lb $v1, 0x0($t3)
    lui $v0, %hi(D_801D95FC)
    lh $v0, %lo(D_801D95FC)($v0)
    lhu $t5, 0x0($a0)
    lui $a0, %hi(shop_number)
    lw $a0, %lo(shop_number)($a0)
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    lui $at, %hi(D_801D471C)
    addiu $at, $at, %lo(D_801D471C)
    addu $at, $at, $v1
    lw $a2, 0x0($at)
    addu $t4, $v0, $zero
    andi $t1, $a2, 0xFF
.L801D18DC:
    srav $v0, $t5, $t0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D1A10
     nop
    lb $v0, 0x0($t3)
    lh $v1, -0x9($t3)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $t4
    lui $at, %hi(D_801D4718)
    addiu $at, $at, %lo(D_801D4718)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D19B0
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D1A10
     nop
    bne $v1, $zero, .L801D1A10
     slti $v0, $a2, 0x80
    bne $v0, $zero, .L801D1A10
     slti $v0, $a2, 0x100
    beq $v0, $zero, .L801D1958
     nop
    lui $at, %hi(D_8009C754)
    addiu $at, $at, %lo(D_8009C754)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    j .L801D19A0
     addiu $v0, $v0, 0x80
.L801D1958:
    slti $v0, $a2, 0x120
    beq $v0, $zero, .L801D197C
     nop
    lui $at, %hi(D_8009C755)
    addiu $at, $at, %lo(D_8009C755)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    j .L801D19A0
     addiu $v0, $v0, 0x100
.L801D197C:
    slti $v0, $a2, 0x140
    beq $v0, $zero, .L801D1A10
     nop
    lui $at, %hi(D_8009C756)
    addiu $at, $at, %lo(D_8009C756)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x120
.L801D19A0:
    bne $v0, $a2, .L801D1A10
     nop
    j .L801D1A10
     addiu $a1, $a1, 0x1
.L801D19B0:
    addu $v1, $zero, $zero
    addu $a0, $t2, $zero
.L801D19B8:
    lbu $v0, 0x0($a0)
    nop
    bne $v0, $t1, .L801D19CC
     nop
    addiu $a1, $a1, 0x1
.L801D19CC:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801D19B8
     addiu $a0, $a0, 0x4
    addu $v1, $zero, $zero
    lui $v0, %hi(D_8009C798)
    addiu $v0, $v0, %lo(D_8009C798)
    addu $a0, $a3, $v0
.L801D19EC:
    lbu $v0, 0x0($a0)
    nop
    bne $v0, $t1, .L801D1A00
     nop
    addiu $a1, $a1, 0x1
.L801D1A00:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801D19EC
     addiu $a0, $a0, 0x4
.L801D1A10:
    addiu $a3, $a3, 0x84
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x9
    bne $v0, $zero, .L801D18DC
     addiu $t2, $t2, 0x84
    jr $ra
     addu $v0, $a1, $zero

# @routine shopmenu 801D1A2C CountEquippedItem
# WHAT IT DOES: Counts how many characters wear one weapon, armor or accessory.
# HOW: The number says which of the three it is. Other items give 0. For an accessory it looks at the armor
#      by mistake, so the count is wrong.
# Entry: the item's number. Exit: the count.
.section .text.CountEquippedItem, "ax", @progbits
.globl CountEquippedItem
CountEquippedItem:
    addu $v1, $zero, $zero
    addu $a2, $zero, $zero
    lui $v0, %hi(available_characters)
    addiu $v0, $v0, %lo(available_characters)
    lhu $t3, 0x0($v0)
    slti $t2, $a0, 0x80
    slti $t1, $a0, 0x100
    slti $t0, $a0, 0x120
    addiu $a1, $v0, -0x1035
    addu $a3, $zero, $zero
.L801D1A54:
    srav $v0, $t3, $a2
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D1AC4
     nop
    bne $t2, $zero, .L801D1AC4
     nop
    beq $t1, $zero, .L801D1A8C
     nop
    lui $at, %hi(D_8009C754)
    addiu $at, $at, %lo(D_8009C754)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    j .L801D1AB8
     addiu $v0, $v0, 0x80
.L801D1A8C:
    beq $t0, $zero, .L801D1AA0
     nop
    lbu $v0, 0x0($a1)
    j .L801D1AB8
     addiu $v0, $v0, 0x100
.L801D1AA0:
    slti $v0, $a0, 0x140
    beq $v0, $zero, .L801D1AC4
     nop
    lbu $v0, 0x0($a1)
    nop
    addiu $v0, $v0, 0x120
.L801D1AB8:
    bne $v0, $a0, .L801D1AC4
     nop
    addiu $v1, $v1, 0x1
.L801D1AC4:
    addiu $a1, $a1, 0x84
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x9
    bne $v0, $zero, .L801D1A54
     addiu $a3, $a3, 0x84
    jr $ra
     addu $v0, $v1, $zero

# @routine shopmenu 801D1AE0 StartShopScreen
# WHAT IT DOES: Gets the shop ready.
# HOW: It sets the prices and three cursors, saves three parts of the video memory that the shop paints
#      over, and loads the portraits of all characters.
# Entry: nothing. Exit: shop_step the first step.
.section .text.StartShopScreen, "ax", @progbits
.globl StartShopScreen
StartShopScreen:
    addiu $sp, $sp, -0x50
    sw $s1, 0x44($sp)
    lui $s1, %hi(shop_cursors)
    addiu $s1, $s1, %lo(shop_cursors)
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x3
    lui $v0, %hi(shop_price_table)
    addiu $v0, $v0, %lo(shop_price_table)
    sw $s0, 0x40($sp)
    ori $s0, $zero, 0x1
    lui $at, %hi(shop_prices)
    sw $v0, %lo(shop_prices)($at)
    ori $v0, $zero, 0x3
    sw $ra, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $s0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $s0, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addiu $a0, $s1, 0x24
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x2
    ori $s2, $zero, 0xA
    ori $v1, $zero, 0x2
    ori $v0, $zero, 0xA0
    sw $s2, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v1, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $v1, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addiu $a0, $s1, 0x36
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0xC8
    sw $s2, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    lui $a0, %hi(shop_saved_portrait_palettes)
    addiu $a0, $a0, %lo(shop_saved_portrait_palettes)
    jal PartyPalettesStore
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    lui $a0, %hi(shop_saved_texture)
    addiu $a0, $a0, %lo(shop_saved_texture)
    jal MenuPictureAreaStore
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    lui $a0, %hi(shop_saved_palettes)
    addiu $a0, $a0, %lo(shop_saved_palettes)
    jal AllPalettesStore
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    jal PortraitsLoadAll
     nop
    lui $at, %hi(shop_step)
    sw $zero, %lo(shop_step)($at)
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine shopmenu 801D1C4C GetShopBuyLimit
# WHAT IT DOES: Tells how many more of the thing under the cursor can be bought.
# HOW: 99 less what is worn and what lies in the stock.
# Entry: nothing. Exit: the count.
.section .text.GetShopBuyLimit, "ax", @progbits
.globl GetShopBuyLimit
GetShopBuyLimit:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    jal CountEquippedShopGoods
     sw $s0, 0x10($sp)
    jal CountOwnedShopGoods
     addu $s0, $v0, $zero
    ori $v1, $zero, 0x63
    subu $v1, $v1, $s0
    subu $v0, $v1, $v0
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine shopmenu 801D1C84 IsMateriaPlaceFree
# WHAT IT DOES: Tells whether the stock of materia has an empty place.
# HOW: It looks at all places, also after it found one.
# Entry: nothing. Exit: 1 if there is one, else 0.
.section .text.IsMateriaPlaceFree, "ax", @progbits
.globl IsMateriaPlaceFree
IsMateriaPlaceFree:
    addu $a1, $zero, $zero
    addu $a0, $zero, $zero
    addiu $a2, $zero, -0x1
    lui $v1, %hi(D_8009CE60)
    addiu $v1, $v1, %lo(D_8009CE60)
.L801D1C98:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $a2, .L801D1CAC
     nop
    ori $a1, $zero, 0x1
.L801D1CAC:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0xC8
    bne $v0, $zero, .L801D1C98
     addiu $v1, $v1, 0x4
    jr $ra
     addu $v0, $a1, $zero

# @routine shopmenu 801D1CC4 UpdateShopScreen
# WHAT IT DOES: Draws the shop and does what the buttons ask, for one picture.
# HOW: shop_step is the step; the steps that ask for a number draw the list behind them too. Items sell for
#      half their price, materia for its AP. The buttons only count while the shop is fully open.
# Entry: the frame's number, for things that blink. Exit: shop_state is SHOP_CLOSED when the shop is left. It is declared
#        to give a number, but gives none.
.section .text.UpdateShopScreen, "ax", @progbits
.globl UpdateShopScreen
UpdateShopScreen:
    lui $v1, %hi(shop_state)
    lw $v1, %lo(shop_state)($v1)
    addiu $sp, $sp, -0x1E8
    sw $s7, 0x1DC($sp)
    addu $s7, $a0, $zero
    sw $ra, 0x1E4($sp)
    sw $fp, 0x1E0($sp)
    sw $s6, 0x1D8($sp)
    sw $s5, 0x1D4($sp)
    sw $s4, 0x1D0($sp)
    sw $s3, 0x1CC($sp)
    sw $s2, 0x1C8($sp)
    sw $s1, 0x1C4($sp)
    bne $v1, $zero, .L801D1D18
     sw $s0, 0x1C0($sp)
    jal FadeTileStep
     addiu $a0, $zero, -0xA
    bne $v0, $zero, .L801D1D40
     ori $v0, $zero, 0x1
    j .L801D1D38
     nop
.L801D1D18:
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801D1D40
     nop
    jal FadeTileStep
     ori $a0, $zero, 0xA
    ori $v1, $zero, 0xFF
    bne $v0, $v1, .L801D1D40
     addiu $v0, $zero, -0x1
.L801D1D38:
    lui $at, %hi(shop_state)
    sw $v0, %lo(shop_state)($at)
.L801D1D40:
    lui $v0, %hi(shop_materia_facts)
    addiu $v0, $v0, %lo(shop_materia_facts)
    lui $at, %hi(shop_materia_info)
    sw $v0, %lo(shop_materia_info)($at)
    lui $at, %hi(materia_info)
    sw $v0, %lo(materia_info)($at)
    jal DrawShopTitleLow
     nop
    lui $v1, %hi(shop_step)
    lw $v1, %lo(shop_step)($v1)
    nop
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L801D36B8
     sll $v0, $v1, 2
    lui $at, %hi(D_801D0048)
    addiu $at, $at, %lo(D_801D0048)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D1D94:
    jal MarkMenuPart
     ori $a0, $zero, 0x80
    lui $s0, %hi(D_801D70AC)
    addiu $s0, $s0, %lo(D_801D70AC)
    lui $v1, %hi(D_801D965E)
    lb $v1, %lo(D_801D965E)($v1)
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801D70AE)
    lh $a1, %lo(D_801D70AE)($a1)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x6
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x13
    jal DrawWindowHand
     addiu $a1, $a1, 0x8
    lui $s1, %hi(D_801D6804)
    addiu $s1, $s1, %lo(D_801D6804)
    addu $a2, $s1, $zero
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801D70AE)
    lh $a1, %lo(D_801D70AE)($a1)
    addiu $a0, $a0, 0xC
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    andi $v0, $s7, 0x2
    beq $v0, $zero, .L801D1E4C
     addiu $a2, $s1, -0x78
    lui $v1, %hi(D_801D95F2)
    lb $v1, %lo(D_801D95F2)($v1)
    lui $a0, %hi(D_801D7094)
    lh $a0, %lo(D_801D7094)($a0)
    lui $a1, %hi(D_801D7096)
    lh $a1, %lo(D_801D7096)($a1)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x13
    jal DrawWindowHand
     addiu $a1, $a1, 0x8
    addiu $a2, $s1, -0x78
.L801D1E4C:
    ori $a3, $zero, 0x7
    lh $a0, -0x18($s0)
    lui $a1, %hi(D_801D7096)
    lh $a1, %lo(D_801D7096)($a1)
    addiu $a0, $a0, 0x8
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
    jal DrawMenuWindowLow
     addiu $a0, $s0, -0x18
    jal DrawMenuWindowLow
     addiu $a0, $s0, -0x10
    ori $a0, $zero, 0xC
    ori $a1, $zero, 0xB
    lui $v0, %hi(shop_speech)
    lw $v0, %lo(shop_speech)($v0)
    ori $a3, $zero, 0x7
    sll $a2, $v0, 3
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(D_801D4406)
    addiu $v0, $v0, %lo(D_801D4406)
    jal DrawMenuTextLow
     addu $a2, $a2, $v0
    j .L801D36BC
     addu $a0, $zero, $zero
.L801D1EC0:
    jal MarkMenuPart
     ori $a0, $zero, 0x80
    ori $a0, $zero, 0xC
    ori $a1, $zero, 0xB
    lui $v0, %hi(shop_speech)
    lw $v0, %lo(shop_speech)($v0)
    ori $a3, $zero, 0x7
    sll $a2, $v0, 3
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(shop_speeches)
    addiu $v0, $v0, %lo(shop_speeches)
    jal DrawMenuTextLow
     addu $a2, $a2, $v0
    lui $s0, %hi(D_801D7094)
    addiu $s0, $s0, %lo(D_801D7094)
    lui $v1, %hi(D_801D95F2)
    lb $v1, %lo(D_801D95F2)($v1)
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801D7096)
    lh $a1, %lo(D_801D7096)($a1)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x13
    jal DrawWindowHand
     addiu $a1, $a1, 0x8
    lui $a2, %hi(shop_labels)
    addiu $a2, $a2, %lo(shop_labels)
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801D7096)
    lh $a1, %lo(D_801D7096)($a1)
    addiu $a0, $a0, 0x8
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
    j .L801D36B0
     addu $a0, $s0, $zero
.L801D1F6C:
    lui $s0, %hi(D_801D9629)
    addiu $s0, $s0, %lo(D_801D9629)
    lb $v0, 0x0($s0)
    lh $v1, -0x9($s0)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009CE60)
    addiu $at, $at, %lo(D_8009CE60)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    jal CountMateriaInStock
     addiu $s3, $s0, -0x9
    lb $v1, 0x0($s0)
    lh $a0, -0x9($s0)
    nop
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_8009CE60)
    addiu $at, $at, %lo(D_8009CE60)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    jal CountEquippedMateria
     addu $s5, $v0, $zero
    addu $s6, $v0, $zero
    lb $v0, 0x0($s0)
    ori $a0, $zero, 0xD0
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    jal DrawWindowHand
     addiu $a1, $a1, 0x64
    ori $a0, $zero, 0xC
    ori $a1, $zero, 0xB
    lui $v0, %hi(shop_speech)
    lw $v0, %lo(shop_speech)($v0)
    ori $a3, $zero, 0x7
    sll $a2, $v0, 3
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(D_801D4406)
    addiu $v0, $v0, %lo(D_801D4406)
    jal DrawMenuTextLow
     addu $a2, $a2, $v0
    lb $v0, 0x0($s0)
    lh $v1, -0x9($s0)
    lui $s2, %hi(D_8009CE60)
    addiu $s2, $s2, %lo(D_8009CE60)
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009CE60)
    addiu $at, $at, %lo(D_8009CE60)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    addiu $v0, $zero, -0x1
    beq $a1, $v0, .L801D2088
     andi $a1, $a1, 0xFF
    ori $a0, $zero, 0xD
    jal GetKernelText
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x10
    addu $a2, $v0, $zero
    lui $a1, %hi(D_801D70BE)
    lh $a1, %lo(D_801D70BE)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
.L801D2088:
    jal MarkMenuPart
     ori $a0, $zero, 0xA
    lb $v0, 0x0($s0)
    lh $v1, -0x9($s0)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lw $a0, 0x0($v0)
    ori $v0, $zero, 0x1
    lui $at, %hi(materia_info_only)
    sb $v0, %lo(materia_info_only)($at)
    jal ApplyMateria
     nop
    addu $a1, $s7, $zero
    lb $v0, 0x0($s0)
    lh $v1, -0x9($s0)
    lui $s0, %hi(shop_draw_environments)
    addiu $s0, $s0, %lo(shop_draw_environments)
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lui $v1, %hi(shop_picture)
    lw $v1, %lo(shop_picture)($v1)
    lw $a0, 0x0($v0)
    sll $a2, $v1, 1
    addu $a2, $a2, $v1
    sll $a2, $a2, 3
    subu $a2, $a2, $v1
    sll $a2, $a2, 2
    jal DrawShopMateriaDetailsLow
     addu $a2, $a2, $s0
    addiu $a1, $sp, 0x40
    lui $v1, %hi(shop_picture)
    lw $v1, %lo(shop_picture)($v1)
    ori $v0, $zero, 0x5
    sh $v0, 0x42($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x44($sp)
    ori $v0, $zero, 0xDB
    sh $zero, 0x40($sp)
    sh $v0, 0x46($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $s0
    lui $v0, %hi(D_801D9626)
    lh $v0, %lo(D_801D9626)($v0)
    ori $t1, $zero, 0xA
    beq $v0, $zero, .L801D2168
     sw $t1, 0x148($sp)
    ori $t1, $zero, 0xB
    sw $t1, 0x148($sp)
.L801D2168:
    lw $t1, 0x148($sp)
    nop
    beq $t1, $zero, .L801D21E0
     addu $s1, $zero, $zero
    addu $s0, $zero, $zero
.L801D217C:
    lh $v0, 0x0($s3)
    nop
    addu $v0, $s1, $v0
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lw $a0, 0x0($v0)
    addiu $v0, $zero, -0x1
    beq $a0, $v0, .L801D21CC
     nop
    jal GetMateriaName
     andi $a0, $a0, 0xFF
    ori $a0, $zero, 0xF6
    addu $a2, $v0, $zero
    lb $v0, 0xD($s3)
    ori $a3, $zero, 0x7
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    addiu $a1, $a1, 0x62
    jal DrawMenuTextLow
     addu $a1, $s0, $a1
.L801D21CC:
    lw $t1, 0x148($sp)
    addiu $s1, $s1, 0x1
    slt $v0, $s1, $t1
    bne $v0, $zero, .L801D217C
     addiu $s0, $s0, 0xC
.L801D21E0:
    lui $a0, %hi(shop_scroll_bar)
    addiu $a0, $a0, %lo(shop_scroll_bar)
    ori $v1, $zero, 0xA
    ori $v0, $zero, 0xC8
    sh $v1, 0x0($a0)
    lui $at, %hi(D_801D969E)
    sh $v0, %lo(D_801D969E)($at)
    ori $v0, $zero, 0x160
    lui $at, %hi(D_801D96A2)
    sh $v0, %lo(D_801D96A2)($at)
    ori $v0, $zero, 0x61
    lui $s0, %hi(D_801D9620)
    addiu $s0, $s0, %lo(D_801D9620)
    lui $at, %hi(D_801D96A4)
    sh $v0, %lo(D_801D96A4)($at)
    lui $at, %hi(D_801D96A6)
    sh $v1, %lo(D_801D96A6)($at)
    lhu $v1, 0x0($s0)
    ori $v0, $zero, 0x79
    lui $at, %hi(D_801D96A8)
    sh $v0, %lo(D_801D96A8)($at)
    lui $at, %hi(D_801D96A0)
    sh $v1, %lo(D_801D96A0)($at)
    jal DrawScrollBarLow
     addu $s1, $zero, $zero
    lw $t1, 0x148($sp)
    nop
    beq $t1, $zero, .L801D22FC
     addu $s3, $s0, $zero
    lui $s4, %hi(D_8009CE60)
    addiu $s4, $s4, %lo(D_8009CE60)
    addu $s2, $zero, $zero
.L801D2260:
    lh $v0, 0x0($s3)
    nop
    addu $v0, $s1, $v0
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lbu $a0, 0x0($v0)
    jal GetMateriaColour
     nop
    lh $v1, 0x0($s3)
    addu $s0, $v0, $zero
    addu $v1, $s1, $v1
    sll $v1, $v1, 2
    addu $v1, $v1, $s4
    lw $v1, 0x0($v1)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L801D22E8
     ori $a0, $zero, 0xE8
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x20
    ori $v0, $zero, 0x10
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    sll $v0, $s0, 16
    lb $v1, 0xD($s3)
    sra $v0, $v0, 16
    sw $v0, 0x18($sp)
    sw $zero, 0x1C($sp)
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    addiu $a1, $a1, 0x62
    addu $a1, $s2, $a1
    sll $a1, $a1, 16
    jal DrawMenuSpriteLow
     sra $a1, $a1, 16
.L801D22E8:
    lw $t1, 0x148($sp)
    addiu $s1, $s1, 0x1
    slt $v0, $s1, $t1
    bne $v0, $zero, .L801D2260
     addiu $s2, $s2, 0xC
.L801D22FC:
    addiu $s3, $sp, 0x40
    addu $a1, $s3, $zero
    lui $v1, %hi(shop_picture)
    lw $v1, %lo(shop_picture)($v1)
    ori $v0, $zero, 0x61
    sh $v0, 0x42($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x44($sp)
    ori $v0, $zero, 0x79
    sh $v0, 0x46($sp)
    lui $v0, %hi(shop_draw_environments)
    addiu $v0, $v0, %lo(shop_draw_environments)
    sh $zero, 0x40($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    lui $s1, %hi(D_801D9629)
    addiu $s1, $s1, %lo(D_801D9629)
    lb $v0, 0x0($s1)
    lui $v1, %hi(D_801D9620)
    lh $v1, %lo(D_801D9620)($v1)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009CE60)
    addiu $at, $at, %lo(D_8009CE60)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    jal GetMateriaSellingPrice
     ori $s0, $zero, 0x7
    ori $a3, $zero, 0xA
    lui $s2, %hi(D_801D708C)
    addiu $s2, $s2, %lo(D_801D708C)
    lh $a0, 0x0($s2)
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    lui $a2, %hi(party_gil)
    lw $a2, %lo(party_gil)($a2)
    sw $s0, 0x10($sp)
    addiu $a0, $a0, 0x23
    addiu $a1, $a1, -0x4
    jal DrawNumberLow
     addu $a2, $v0, $a2
    lb $v0, 0x0($s1)
    lui $v1, %hi(D_801D9620)
    lh $v1, %lo(D_801D9620)($v1)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009CE60)
    addiu $at, $at, %lo(D_8009CE60)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    jal GetMasteredMateriaPrice
     nop
    ori $a0, $zero, 0x7C
    addu $a2, $v0, $zero
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    ori $a3, $zero, 0xA
    sw $s0, 0x10($sp)
    jal DrawNumberLow
     addiu $a1, $a1, -0x1
    lb $v0, 0x0($s1)
    lui $v1, %hi(D_801D9620)
    lh $v1, %lo(D_801D9620)($v1)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009CE60)
    addiu $at, $at, %lo(D_8009CE60)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    jal GetMateriaSellingPrice
     nop
    ori $a0, $zero, 0x7C
    addu $a2, $v0, $zero
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    ori $a3, $zero, 0xA
    sw $s0, 0x10($sp)
    jal DrawNumberLow
     addiu $a1, $a1, -0xD
    lui $a2, %hi(party_gil)
    lw $a2, %lo(party_gil)($a2)
    ori $a3, $zero, 0xA
    sw $s0, 0x10($sp)
    lh $a0, 0x0($s2)
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    addiu $a0, $a0, 0x23
    jal DrawNumberLow
     addiu $a1, $a1, 0xB
    ori $a0, $zero, 0x23
    addu $a2, $s5, $zero
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    ori $a3, $zero, 0x8
    sw $s0, 0x10($sp)
    jal DrawNumberLow
     addiu $a1, $a1, 0xB
    ori $a0, $zero, 0x8A
    addu $a2, $s6, $zero
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    ori $a3, $zero, 0x8
    sw $s0, 0x10($sp)
    jal DrawNumberLow
     addiu $a1, $a1, 0xB
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    addu $a3, $s3, $zero
    ori $v0, $zero, 0xFF
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    sh $v0, 0x44($sp)
    jal DrawModeAdd
     sh $v0, 0x46($sp)
    lui $s0, %hi(D_801D67A0)
    addiu $s0, $s0, %lo(D_801D67A0)
    addu $a2, $s0, $zero
    ori $a3, $zero, 0x5
    lh $a0, 0x0($s2)
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    addiu $a0, $a0, 0x12
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x9
    ori $a0, $zero, 0x12
    addiu $a2, $s0, 0x14
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    ori $a3, $zero, 0x5
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x9
    ori $a0, $zero, 0x71
    addiu $a2, $s0, 0x28
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    ori $a3, $zero, 0x5
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x9
    addiu $a2, $s0, 0x78
    ori $a3, $zero, 0x5
    lh $a0, 0x0($s2)
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    addiu $a0, $a0, -0x26
    jal DrawMenuTextLow
     addiu $a1, $a1, -0x6
    ori $a0, $zero, 0x12
    addiu $a2, $s0, 0x8C
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    ori $a3, $zero, 0x5
    jal DrawMenuTextLow
     addiu $a1, $a1, -0x3
    ori $a0, $zero, 0x12
    addiu $a2, $s0, 0xA0
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    ori $a3, $zero, 0x5
    jal DrawMenuTextLow
     addiu $a1, $a1, -0xF
    jal DrawMenuWindowLow
     addiu $a0, $s2, 0x28
    jal DrawMenuWindowLow
     addiu $a0, $s2, 0x30
    jal DrawMenuWindowLow
     addiu $a0, $s2, 0x38
    j .L801D36B0
     addiu $a0, $s2, 0x40
.L801D25C0:
    addiu $a0, $sp, 0x38
    ori $a3, $zero, 0xE6
    lui $s0, %hi(D_801D70A6)
    addiu $s0, $s0, %lo(D_801D70A6)
    lui $a1, %hi(D_801D70A8)
    lh $a1, %lo(D_801D70A8)($a1)
    lui $t0, %hi(D_801D9605)
    lb $t0, %lo(D_801D9605)($t0)
    lh $v0, -0x2($s0)
    lui $v1, %hi(D_801D95FC)
    lh $v1, %lo(D_801D95FC)($v1)
    lui $a2, %hi(shop_number)
    lw $a2, %lo(shop_number)($a2)
    addiu $a1, $a1, -0xE6
    addu $a1, $v0, $a1
    addu $v1, $t0, $v1
    sll $v1, $v1, 3
    sll $v0, $a2, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    sll $t0, $t0, 4
    addiu $t0, $t0, 0x6
    lui $at, %hi(D_801D471C)
    addiu $at, $at, %lo(D_801D471C)
    addu $at, $at, $v1
    lw $s3, 0x0($at)
    lui $v0, %hi(D_801D706E)
    lhu $v0, %lo(D_801D706E)($v0)
    lui $v1, %hi(D_801D70AA)
    lh $v1, %lo(D_801D70AA)($v1)
    addu $v0, $v0, $t0
    sll $a2, $v0, 16
    sra $a2, $a2, 16
    addu $a2, $a2, $v1
    addiu $a2, $a2, -0x3
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0x100
    sh $v0, 0x44($sp)
    sh $v0, 0x46($sp)
    ori $v0, $zero, 0x30
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    jal SetMenuRect
     sw $v0, 0x10($sp)
    ori $a3, $zero, 0xA
    lh $a0, -0x2($s0)
    ori $s1, $zero, 0x7
    sw $s1, 0x10($sp)
    lh $a1, 0x0($s0)
    lui $a2, %hi(shop_amount)
    lw $a2, %lo(shop_amount)($a2)
    addiu $a0, $a0, 0x28
    jal DrawNumberLow
     addiu $a1, $a1, 0xA
    andi $v0, $s3, 0x1FF
    sll $v0, $v0, 2
    lui $v1, %hi(shop_prices)
    lw $v1, %lo(shop_prices)($v1)
    lui $a2, %hi(shop_amount)
    lw $a2, %lo(shop_amount)($a2)
    addu $v0, $v0, $v1
    lw $v0, 0x0($v0)
    nop
    mult $v0, $a2
    ori $a3, $zero, 0xA
    lh $a0, -0x2($s0)
    lh $a1, 0x0($s0)
    addiu $a0, $a0, 0x28
    addiu $a1, $a1, 0x17
    mflo $a2
    jal DrawNumberLow
     sw $s1, 0x10($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    jal DrawModeAdd
     addiu $a3, $sp, 0x40
    lui $s1, %hi(D_801D67F0)
    addiu $s1, $s1, %lo(D_801D67F0)
    addu $a2, $s1, $zero
    ori $a3, $zero, 0x5
    lh $a0, -0x2($s0)
    lh $a1, 0x0($s0)
    addiu $a0, $a0, 0x6
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x8
    addiu $a2, $s1, -0x14
    ori $a3, $zero, 0x5
    lh $a0, -0x2($s0)
    lh $a1, 0x0($s0)
    addiu $a0, $a0, 0x6
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x15
    addiu $s0, $s0, -0x2
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addiu $v0, $s3, -0x80
    sltiu $v0, $v0, 0x80
    bne $v0, $zero, .L801D2768
     ori $s0, $zero, 0x1
    addiu $v0, $s3, -0x100
    sltiu $v0, $v0, 0x20
    sll $s0, $v0, 1
.L801D2768:
    beq $s0, $zero, .L801D2918
     ori $a0, $zero, 0x8
    ori $a1, $zero, 0x28
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x5
    lh $a0, 0x38($sp)
    lh $a1, 0x3A($sp)
    addiu $a0, $a0, 0x10
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x9
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x29
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x5
    lh $a0, 0x38($sp)
    lh $a1, 0x3A($sp)
    addiu $a0, $a0, 0x10
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x1D
    ori $v0, $zero, 0x1
    beq $s0, $v0, .L801D27E0
     ori $v0, $zero, 0x2
    beq $s0, $v0, .L801D2844
     sll $a2, $s3, 3
    j .L801D2894
     slti $v0, $s2, 0x4
.L801D27E0:
    sll $a2, $s3, 1
    addu $a2, $a2, $s3
    sll $a2, $a2, 2
    subu $a2, $a2, $s3
    sll $a2, $a2, 2
    lui $v0, %hi(D_800722BC)
    addiu $v0, $v0, %lo(D_800722BC)
    addu $a2, $a2, $v0
    lh $a0, 0x38($sp)
    lh $a1, 0x3A($sp)
    addiu $a0, $a0, 0x5C
    jal DrawShopMateriaSlotsLow
     addiu $a1, $a1, 0x9
    addiu $v1, $s3, -0x80
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800738A6)
    addiu $at, $at, %lo(D_800738A6)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
    j .L801D2894
     slti $v0, $s2, 0x4
.L801D2844:
    addu $a2, $a2, $s3
    sll $a2, $a2, 2
    lui $v0, %hi(D_8006FA4D)
    addiu $v0, $v0, %lo(D_8006FA4D)
    addu $a2, $a2, $v0
    lh $a0, 0x38($sp)
    lh $a1, 0x3A($sp)
    addiu $a0, $a0, 0x5C
    jal DrawShopMateriaSlotsLow
     addiu $a1, $a1, 0x9
    addiu $v1, $s3, -0x100
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80071E55)
    addiu $at, $at, %lo(D_80071E55)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
    nop
    slti $v0, $s2, 0x4
.L801D2894:
    beq $v0, $zero, .L801D28A4
     nop
    bgez $s2, .L801D28AC
     sll $s0, $s2, 1
.L801D28A4:
    ori $s2, $zero, 0x4
    sll $s0, $s2, 1
.L801D28AC:
    addu $s0, $s0, $s2
    sll $s0, $s0, 2
    subu $s0, $s0, $s2
    sll $s0, $s0, 1
    lui $v0, %hi(shop_growth_texts)
    addiu $v0, $v0, %lo(shop_growth_texts)
    addu $s0, $s0, $v0
    jal GetTextWidthLow
     addu $a0, $s0, $zero
    addu $a2, $s0, $zero
    ori $a3, $zero, 0x7
    srl $v1, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    addiu $v1, $v1, -0x92
    lh $a0, 0x38($sp)
    lh $a1, 0x3A($sp)
    subu $a0, $a0, $v1
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x1D
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    jal DrawModeAdd
     addiu $a3, $sp, 0x40
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x38
.L801D2918:
    jal MarkMenuPart
     ori $a0, $zero, 0x80
    jal CountOwnedShopGoods
     nop
    jal CountEquippedShopGoods
     addu $s5, $v0, $zero
    addu $s6, $v0, $zero
    lui $v1, %hi(shop_step)
    lw $v1, %lo(shop_step)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D2958
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L801D2994
     ori $a0, $zero, 0xC
    j .L801D29D4
     ori $a3, $zero, 0xA
.L801D2958:
    ori $a0, $zero, 0xC
    ori $a1, $zero, 0xB
    lui $v0, %hi(shop_speech)
    lw $v0, %lo(shop_speech)($v0)
    ori $a3, $zero, 0x7
    sll $a2, $v0, 3
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    subu $a2, $a2, $v0
    lui $v0, %hi(D_801D43AA)
    addiu $v0, $v0, %lo(D_801D43AA)
    j .L801D29C8
     sll $a2, $a2, 2
.L801D2994:
    ori $a1, $zero, 0xB
    lui $v0, %hi(shop_speech)
    lw $v0, %lo(shop_speech)($v0)
    ori $a3, $zero, 0x7
    sll $a2, $v0, 3
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(D_801D43D8)
    addiu $v0, $v0, %lo(D_801D43D8)
.L801D29C8:
    jal DrawMenuTextLow
     addu $a2, $a2, $v0
    ori $a3, $zero, 0xA
.L801D29D4:
    ori $s0, $zero, 0x7
    lui $a2, %hi(party_gil)
    lw $a2, %lo(party_gil)($a2)
    lui $s1, %hi(D_801D708C)
    addiu $s1, $s1, %lo(D_801D708C)
    sw $s0, 0x10($sp)
    lh $a0, 0x0($s1)
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    addiu $a0, $a0, 0x23
    jal DrawNumberLow
     addiu $a1, $a1, 0x16
    addu $a2, $s5, $zero
    ori $a3, $zero, 0xA
    sw $s0, 0x10($sp)
    lh $a0, 0x0($s1)
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    addiu $a0, $a0, 0x23
    jal DrawNumberLow
     addiu $a1, $a1, 0x38
    addu $a2, $s6, $zero
    ori $a3, $zero, 0xA
    sw $s0, 0x10($sp)
    lh $a0, 0x0($s1)
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    addiu $a0, $a0, 0x23
    jal DrawNumberLow
     addiu $a1, $a1, 0x50
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    addiu $a3, $sp, 0x40
    ori $v0, $zero, 0x100
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    sh $v0, 0x44($sp)
    jal DrawModeAdd
     sh $v0, 0x46($sp)
    lui $s0, %hi(D_801D67A0)
    addiu $s0, $s0, %lo(D_801D67A0)
    addu $a2, $s0, $zero
    ori $a3, $zero, 0x5
    lh $a0, 0x0($s1)
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    addiu $a0, $a0, 0x12
    jal DrawMenuTextLow
     addiu $a1, $a1, 0xA
    addiu $a2, $s0, 0x14
    ori $a3, $zero, 0x5
    lh $a0, 0x0($s1)
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    addiu $a0, $a0, 0x12
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x2C
    addiu $a2, $s0, 0x28
    ori $a3, $zero, 0x5
    lh $a0, 0x0($s1)
    lui $a1, %hi(D_801D708E)
    lh $a1, %lo(D_801D708E)($a1)
    addiu $a0, $a0, 0x12
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x44
    lui $v1, %hi(D_801D9605)
    lb $v1, %lo(D_801D9605)($v1)
    lui $v0, %hi(D_801D95FC)
    lh $v0, %lo(D_801D95FC)($v0)
    lui $a0, %hi(shop_number)
    lw $a0, %lo(shop_number)($a0)
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    lui $at, %hi(D_801D471C)
    addiu $at, $at, %lo(D_801D471C)
    addu $at, $at, $v1
    lw $s3, 0x0($at)
    lui $at, %hi(D_801D4718)
    addiu $at, $at, %lo(D_801D4718)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D2B58
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D2B84
     nop
    bne $v1, $zero, .L801D2B84
     addu $a1, $s3, $zero
    j .L801D2B60
     ori $a0, $zero, 0x4
.L801D2B58:
    ori $a0, $zero, 0xD
    andi $a1, $s3, 0xFF
.L801D2B60:
    jal GetKernelText
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x10
    addu $a2, $v0, $zero
    lui $a1, %hi(D_801D7066)
    lh $a1, %lo(D_801D7066)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
.L801D2B84:
    addiu $a1, $sp, 0x40
    lui $v1, %hi(shop_picture)
    lw $v1, %lo(shop_picture)($v1)
    ori $v0, $zero, 0x5
    sh $v0, 0x42($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x44($sp)
    ori $v0, $zero, 0xDB
    sh $v0, 0x46($sp)
    lui $v0, %hi(shop_draw_environments)
    addiu $v0, $v0, %lo(shop_draw_environments)
    sh $zero, 0x40($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    lui $v1, %hi(D_801D9602)
    addiu $v1, $v1, %lo(D_801D9602)
    lh $v0, 0x0($v1)
    ori $t1, $zero, 0x5
    beq $v0, $zero, .L801D2BF0
     sw $t1, 0x148($sp)
    ori $t1, $zero, 0x6
    sw $t1, 0x148($sp)
.L801D2BF0:
    lw $t1, 0x148($sp)
    nop
    beq $t1, $zero, .L801D2DD8
     addu $s2, $zero, $zero
    addiu $s4, $v1, -0x6
.L801D2C04:
    lui $v1, %hi(shop_number)
    lw $v1, %lo(shop_number)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $a1, $v0, 2
    lh $v1, 0x0($s4)
    lui $at, %hi(D_801D4716)
    addiu $at, $at, %lo(D_801D4716)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    addu $a0, $s2, $v1
    slt $v0, $a0, $v0
    beq $v0, $zero, .L801D2DD8
     sll $a0, $a0, 3
    addu $a0, $a0, $a1
    lui $at, %hi(D_801D471C)
    addiu $at, $at, %lo(D_801D471C)
    addu $at, $at, $a0
    lw $s3, 0x0($at)
    lb $v1, 0xD($s4)
    lui $v0, %hi(D_801D706E)
    lh $v0, %lo(D_801D706E)($v0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $s2, 4
    addiu $v0, $v0, 0x8
    addu $s1, $v1, $v0
    lui $at, %hi(D_801D4718)
    addiu $at, $at, %lo(D_801D4718)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D2D0C
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D2D9C
     nop
    bne $v1, $zero, .L801D2DA0
     addu $a0, $zero, $zero
    ori $a0, $zero, 0x4
    addu $a1, $s3, $zero
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x2C
    addu $a1, $s1, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x1A
    addiu $a1, $s1, -0x3
    addu $a2, $s3, $zero
    jal DrawShopItemIconLow
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x9C
    ori $v0, $zero, 0x7
    sw $v0, 0x10($sp)
    andi $v0, $s3, 0x1FF
    lui $v1, %hi(shop_prices)
    lw $v1, %lo(shop_prices)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a2, 0x0($v0)
    j .L801D2D94
     addu $a1, $s1, $zero
.L801D2D0C:
    ori $a0, $zero, 0xD
    andi $s0, $s3, 0xFF
    addu $a1, $s0, $zero
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x28
    addu $a1, $s1, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    jal GetMateriaColour
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x1A
    sll $a1, $s1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x20
    ori $v1, $zero, 0x10
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v1, 0x10($sp)
    sw $v1, 0x14($sp)
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0x9C
    addu $a1, $s1, $zero
    ori $v0, $zero, 0x7
    sw $v0, 0x10($sp)
    lui $v0, %hi(shop_prices)
    lw $v0, %lo(shop_prices)($v0)
    sll $s0, $s0, 2
    addu $s0, $s0, $v0
    lw $a2, 0x600($s0)
.L801D2D94:
    jal DrawNumberLow
     ori $a3, $zero, 0xA
.L801D2D9C:
    addu $a0, $zero, $zero
.L801D2DA0:
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    addiu $a3, $sp, 0x40
    ori $v0, $zero, 0x100
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    sh $v0, 0x44($sp)
    jal DrawModeAdd
     sh $v0, 0x46($sp)
    lw $t1, 0x148($sp)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $t1
    bne $v0, $zero, .L801D2C04
     nop
.L801D2DD8:
    lui $v0, %hi(shop_number)
    lw $v0, %lo(shop_number)($v0)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_801D4716)
    addiu $at, $at, %lo(D_801D4716)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801D2EA8
     ori $v0, $zero, 0x5
    lui $a0, %hi(shop_scroll_bar)
    addiu $a0, $a0, %lo(shop_scroll_bar)
    sh $v0, 0x0($a0)
    lui $at, %hi(D_801D4716)
    addiu $at, $at, %lo(D_801D4716)
    addu $at, $at, $v1
    lhu $a2, 0x0($at)
    lui $a3, %hi(D_801D95FC)
    lhu $a3, %lo(D_801D95FC)($a3)
    lui $v1, %hi(D_801D706C)
    lhu $v1, %lo(D_801D706C)($v1)
    lui $a1, %hi(D_801D7070)
    lhu $a1, %lo(D_801D7070)($a1)
    ori $v0, $zero, 0xA
    lui $at, %hi(D_801D96A6)
    sh $v0, %lo(D_801D96A6)($at)
    lui $v0, %hi(D_801D706E)
    lhu $v0, %lo(D_801D706E)($v0)
    addu $v1, $v1, $a1
    addiu $v1, $v1, -0xD
    lui $at, %hi(D_801D96A2)
    sh $v1, %lo(D_801D96A2)($at)
    lui $v1, %hi(D_801D7072)
    lhu $v1, %lo(D_801D7072)($v1)
    addiu $v0, $v0, 0x3
    lui $at, %hi(D_801D969E)
    sh $a2, %lo(D_801D969E)($at)
    lui $at, %hi(D_801D96A0)
    sh $a3, %lo(D_801D96A0)($at)
    lui $at, %hi(D_801D96A4)
    sh $v0, %lo(D_801D96A4)($at)
    addiu $v1, $v1, -0x6
    lui $at, %hi(D_801D96A8)
    sh $v1, %lo(D_801D96A8)($at)
    jal DrawScrollBarLow
     nop
.L801D2EA8:
    lui $v0, %hi(shop_picture)
    lw $v0, %lo(shop_picture)($v0)
    lui $v1, %hi(D_801D706C)
    lhu $v1, %lo(D_801D706C)($v1)
    lui $a2, %hi(D_801D7070)
    lhu $a2, %lo(D_801D7070)($a2)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(shop_draw_environments)
    addiu $v0, $v0, %lo(shop_draw_environments)
    addu $a0, $a0, $v0
    lui $v0, %hi(D_801D706E)
    lhu $v0, %lo(D_801D706E)($v0)
    sh $v1, 0x40($sp)
    lui $v1, %hi(D_801D7072)
    lhu $v1, %lo(D_801D7072)($v1)
    addiu $a1, $sp, 0x40
    sh $a2, 0x44($sp)
    addiu $v0, $v0, 0x4
    addiu $v1, $v1, -0x7
    sh $v0, 0x42($sp)
    jal DrawAreaAdd
     sh $v1, 0x46($sp)
    lui $v1, %hi(shop_step)
    lw $v1, %lo(shop_step)($v1)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801D2F30
     addu $a0, $zero, $zero
    andi $v0, $s7, 0x2
    beq $v0, $zero, .L801D2F50
     nop
.L801D2F30:
    lui $a1, %hi(D_801D9605)
    lb $a1, %lo(D_801D9605)($a1)
    lui $v0, %hi(D_801D706E)
    lh $v0, %lo(D_801D706E)($v0)
    sll $a1, $a1, 4
    addiu $a1, $a1, 0xB
    jal DrawWindowHand
     addu $a1, $v0, $a1
.L801D2F50:
    jal DrawShopComparisonLow
     addu $a0, $s7, $zero
    lui $s0, %hi(D_801D7064)
    addiu $s0, $s0, %lo(D_801D7064)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    jal DrawMenuWindowLow
     addiu $a0, $s0, 0x10
    jal DrawMenuWindowLow
     addiu $a0, $s0, 0x28
    j .L801D36B0
     addiu $a0, $s0, 0x8
.L801D2F80:
    lui $v0, %hi(D_801D9616)
    lb $v0, %lo(D_801D9616)($v0)
    nop
    bne $v0, $zero, .L801D2FB4
     nop
    lui $v1, %hi(shop_amount_slide)
    lw $v1, %lo(shop_amount_slide)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    j .L801D2FD0
     addiu $v0, $v0, 0xB6
.L801D2FB4:
    lui $v1, %hi(shop_amount_slide)
    lw $v1, %lo(shop_amount_slide)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $zero, $v0
.L801D2FD0:
    sw $v0, 0x150($sp)
    lui $s0, %hi(D_801D9616)
    addiu $s0, $s0, %lo(D_801D9616)
    lui $v1, %hi(D_801D960E)
    lh $v1, %lo(D_801D960E)($v1)
    lui $v0, %hi(D_801D9617)
    lb $v0, %lo(D_801D9617)($v0)
    lb $a0, 0x0($s0)
    sll $v1, $v1, 1
    sll $v0, $v0, 1
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $at, %hi(item_stock)
    addiu $at, $at, %lo(item_stock)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    nop
    srl $s5, $a0, 9
    jal CountEquippedItem
     andi $a0, $a0, 0x1FF
    addu $s6, $v0, $zero
    ori $a0, $zero, 0xC
    ori $a1, $zero, 0xB
    ori $a3, $zero, 0x7
    lui $v1, %hi(D_801D960E)
    lh $v1, %lo(D_801D960E)($v1)
    lui $v0, %hi(D_801D9617)
    lb $v0, %lo(D_801D9617)($v0)
    lb $a2, 0x0($s0)
    sll $v1, $v1, 1
    sll $v0, $v0, 1
    addu $v0, $v0, $a2
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $v0, %hi(shop_speech)
    lw $v0, %lo(shop_speech)($v0)
    lui $at, %hi(item_stock)
    addiu $at, $at, %lo(item_stock)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    sll $a2, $v0, 3
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(D_801D4434)
    addiu $v0, $v0, %lo(D_801D4434)
    addu $a2, $a2, $v0
    jal DrawMenuTextLow
     andi $s3, $v1, 0x1FF
    ori $a1, $zero, 0x3A
    lui $s1, %hi(D_801D67F0)
    addiu $s1, $s1, %lo(D_801D67F0)
    addu $a2, $s1, $zero
    lw $t1, 0x150($sp)
    ori $a3, $zero, 0x5
    addiu $s0, $t1, 0x12
    jal DrawMenuTextLow
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x46
    addiu $a2, $s1, -0x14
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x52
    addiu $a2, $s1, 0x28
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    ori $a1, $zero, 0x85
    addiu $a2, $s1, -0x50
    lw $t1, 0x150($sp)
    ori $a3, $zero, 0x5
    addiu $s0, $t1, 0x42
    jal DrawMenuTextLow
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xA7
    addiu $a2, $s1, -0x3C
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xBF
    addiu $a2, $s1, -0x28
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    ori $a1, $zero, 0x3C
    ori $a3, $zero, 0xA
    lw $t1, 0x150($sp)
    lui $a2, %hi(shop_amount)
    lw $a2, %lo(shop_amount)($a2)
    ori $s1, $zero, 0x7
    sw $s1, 0x10($sp)
    addiu $s2, $t1, 0x53
    jal DrawNumberLow
     addu $a0, $s2, $zero
    lui $v0, %hi(shop_prices)
    lw $v0, %lo(shop_prices)($v0)
    sll $s0, $s3, 2
    addu $v0, $s0, $v0
    lw $a2, 0x0($v0)
    lui $v0, %hi(shop_amount)
    lw $v0, %lo(shop_amount)($v0)
    srl $a2, $a2, 1
    mult $a2, $v0
    addu $a0, $s2, $zero
    ori $a1, $zero, 0x48
    ori $a3, $zero, 0xA
    mflo $a2
    jal DrawNumberLow
     sw $s1, 0x10($sp)
    lui $v0, %hi(shop_prices)
    lw $v0, %lo(shop_prices)($v0)
    nop
    addu $s0, $s0, $v0
    lw $v0, 0x0($s0)
    lui $v1, %hi(shop_amount)
    lw $v1, %lo(shop_amount)($v1)
    srl $v0, $v0, 1
    mult $v0, $v1
    addu $a0, $s2, $zero
    ori $a1, $zero, 0x60
    lui $a2, %hi(party_gil)
    lw $a2, %lo(party_gil)($a2)
    ori $a3, $zero, 0xA
    sw $s1, 0x10($sp)
    mflo $v1
    jal DrawNumberLow
     addu $a2, $a2, $v1
    addu $a0, $s2, $zero
    ori $a1, $zero, 0x93
    lui $a2, %hi(party_gil)
    lw $a2, %lo(party_gil)($a2)
    ori $a3, $zero, 0xA
    jal DrawNumberLow
     sw $s1, 0x10($sp)
    addu $a0, $s2, $zero
    ori $a1, $zero, 0xB5
    addu $a2, $s5, $zero
    ori $a3, $zero, 0xA
    jal DrawNumberLow
     sw $s1, 0x10($sp)
    addu $a0, $s2, $zero
    ori $a1, $zero, 0xCD
    addu $a2, $s6, $zero
    ori $a3, $zero, 0xA
    jal DrawNumberLow
     sw $s1, 0x10($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    addiu $a3, $sp, 0x40
    ori $v0, $zero, 0x100
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    sh $v0, 0x44($sp)
    jal DrawModeAdd
     sh $v0, 0x46($sp)
    addiu $a0, $sp, 0x38
    ori $a2, $zero, 0x32
    ori $a3, $zero, 0xAA
    lw $a1, 0x150($sp)
    ori $v0, $zero, 0xAB
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x38
    lui $v0, %hi(shop_amount_slide)
    lw $v0, %lo(shop_amount_slide)($v0)
    nop
    beq $v0, $zero, .L801D3294
     addiu $v0, $v0, -0x1
    lui $at, %hi(shop_amount_slide)
    sw $v0, %lo(shop_amount_slide)($at)
.L801D3294:
    lui $v1, %hi(shop_step)
    lw $v1, %lo(shop_step)($v1)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L801D32BC
     ori $a1, $zero, 0xB
    andi $v0, $s7, 0x2
    beq $v0, $zero, .L801D332C
     nop
    j .L801D32F8
     nop
.L801D32BC:
    ori $a0, $zero, 0xC
    lui $v0, %hi(shop_speech)
    lw $v0, %lo(shop_speech)($v0)
    ori $a3, $zero, 0x7
    sll $a2, $v0, 3
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(D_801D4406)
    addiu $v0, $v0, %lo(D_801D4406)
    jal DrawMenuTextLow
     addu $a2, $a2, $v0
.L801D32F8:
    lui $v1, %hi(D_801D9616)
    lb $v1, %lo(D_801D9616)($v1)
    lui $a1, %hi(D_801D9617)
    lb $a1, %lo(D_801D9617)($a1)
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v0, $a0, 5
    addu $a0, $a0, $v0
    addu $a0, $a0, $v1
    addiu $a0, $a0, 0x3
    sll $a1, $a1, 4
    jal DrawWindowHand
     addiu $a1, $a1, 0x3C
.L801D332C:
    lui $v0, %hi(D_801D9617)
    lb $v0, %lo(D_801D9617)($v0)
    lui $v1, %hi(D_801D960E)
    lh $v1, %lo(D_801D960E)($v1)
    lui $s0, %hi(item_stock)
    addiu $s0, $s0, %lo(item_stock)
    addu $v0, $v0, $v1
    lui $v1, %hi(D_801D9616)
    lb $v1, %lo(D_801D9616)($v1)
    sll $v0, $v0, 1
    addu $s3, $v0, $v1
    sll $v0, $s3, 1
    lui $at, %hi(item_stock)
    addiu $at, $at, %lo(item_stock)
    addu $at, $at, $v0
    lhu $a1, 0x0($at)
    ori $v0, $zero, 0xFFFF
    andi $v1, $a1, 0xFFFF
    beq $v1, $v0, .L801D339C
     andi $a1, $a1, 0x1FF
    ori $a0, $zero, 0x4
    jal GetKernelText
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x10
    ori $a1, $zero, 0x23
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
.L801D339C:
    addiu $a1, $sp, 0x40
    lui $v1, %hi(shop_picture)
    lw $v1, %lo(shop_picture)($v1)
    ori $v0, $zero, 0x5
    sh $v0, 0x42($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x44($sp)
    ori $v0, $zero, 0xDB
    sh $v0, 0x46($sp)
    lui $v0, %hi(shop_draw_environments)
    addiu $v0, $v0, %lo(shop_draw_environments)
    sh $zero, 0x40($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    lui $a0, %hi(shop_scroll_bar)
    addiu $a0, $a0, %lo(shop_scroll_bar)
    ori $v1, $zero, 0xA
    sh $v1, 0x0($a0)
    lui $at, %hi(D_801D96A6)
    sh $v1, %lo(D_801D96A6)($at)
    lui $v1, %hi(D_801D960E)
    lhu $v1, %lo(D_801D960E)($v1)
    ori $v0, $zero, 0xA0
    lui $at, %hi(D_801D969E)
    sh $v0, %lo(D_801D969E)($at)
    ori $v0, $zero, 0x160
    lui $at, %hi(D_801D96A2)
    sh $v0, %lo(D_801D96A2)($at)
    ori $v0, $zero, 0x35
    lui $at, %hi(D_801D96A4)
    sh $v0, %lo(D_801D96A4)($at)
    ori $v0, $zero, 0xA5
    lui $at, %hi(D_801D96A8)
    sh $v0, %lo(D_801D96A8)($at)
    lui $at, %hi(D_801D96A0)
    sh $v1, %lo(D_801D96A0)($at)
    jal DrawScrollBarLow
     nop
    jal MarkMenuPart
     ori $a0, $zero, 0x9
    lui $v0, %hi(D_801D9614)
    lh $v0, %lo(D_801D9614)($v0)
    ori $t1, $zero, 0xB
    bne $v0, $zero, .L801D346C
     sw $t1, 0x148($sp)
    ori $t1, $zero, 0xA
    sw $t1, 0x148($sp)
.L801D346C:
    lw $t1, 0x148($sp)
    nop
    beq $t1, $zero, .L801D3538
     addu $s4, $zero, $zero
    addu $s6, $s0, $zero
.L801D3480:
    addu $s1, $zero, $zero
    sll $s5, $s4, 4
    lui $v0, %hi(D_801D960E)
    lh $v0, %lo(D_801D960E)($v0)
    ori $s2, $zero, 0x2C
    addu $v0, $v0, $s4
    sll $v0, $v0, 1
    sw $v0, 0x150($sp)
.L801D34A0:
    lw $t1, 0x150($sp)
    nop
    addu $v0, $t1, $s1
    sll $v0, $v0, 1
    addu $v0, $v0, $s6
    lhu $a0, 0x0($v0)
    ori $v0, $zero, 0xFFFF
    andi $v1, $a0, 0xFFFF
    beq $v1, $v0, .L801D3514
     andi $s3, $a0, 0x1FF
    jal GetItemRestrictions
     addu $a0, $s3, $zero
    andi $v0, $v0, 0x1
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    andi $s0, $v0, 0x7
    ori $a0, $zero, 0x4
    addu $a1, $s3, $zero
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a0, $s2, $zero
    addu $a2, $v0, $zero
    lui $a1, %hi(D_801D961B)
    lb $a1, %lo(D_801D961B)($a1)
    addu $a3, $s0, $zero
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x3A
    jal DrawMenuTextLow
     addu $a1, $s5, $a1
.L801D3514:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801D34A0
     addiu $s2, $s2, 0xA6
    lw $t1, 0x148($sp)
    addiu $s4, $s4, 0x1
    slt $v0, $s4, $t1
    bne $v0, $zero, .L801D3480
     nop
.L801D3538:
    beq $t1, $zero, .L801D3650
     addu $s4, $zero, $zero
.L801D3540:
    addu $s1, $zero, $zero
    sll $s7, $s4, 4
    ori $s6, $zero, 0x92
    ori $s5, $zero, 0x91
    lui $v0, %hi(D_801D960E)
    lh $v0, %lo(D_801D960E)($v0)
    ori $s2, $zero, 0x1A
    addu $v0, $v0, $s4
    sll $v0, $v0, 1
    sw $v0, 0x150($sp)
.L801D3568:
    lw $t1, 0x150($sp)
    nop
    addu $v0, $t1, $s1
    sll $v0, $v0, 1
    lui $at, %hi(item_stock)
    addiu $at, $at, %lo(item_stock)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0xFFFF
    andi $a2, $v1, 0xFFFF
    beq $a2, $v0, .L801D3624
     andi $s3, $v1, 0x1FF
    srl $fp, $a2, 9
    jal GetItemRestrictions
     addu $a0, $s3, $zero
    andi $v0, $v0, 0x1
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    andi $s0, $v0, 0x7
    addu $a0, $s2, $zero
    addu $a2, $s3, $zero
    lui $a1, %hi(D_801D961B)
    lb $a1, %lo(D_801D961B)($a1)
    addu $a3, $zero, $zero
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x38
    jal DrawShopItemIconLow
     addu $a1, $s7, $a1
    addu $a0, $s5, $zero
    ori $a2, $zero, 0xD5
    lui $a1, %hi(D_801D961B)
    lb $a1, %lo(D_801D961B)($a1)
    addu $a3, $s0, $zero
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x3C
    jal DrawMenuSignLow
     addu $a1, $s7, $a1
    addu $a0, $s6, $zero
    addu $a2, $fp, $zero
    lui $a1, %hi(D_801D961B)
    lb $a1, %lo(D_801D961B)($a1)
    ori $a3, $zero, 0x3
    sw $s0, 0x10($sp)
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x3B
    jal DrawNumberLow
     addu $a1, $s7, $a1
.L801D3624:
    addiu $s6, $s6, 0xA6
    addiu $s5, $s5, 0xA6
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801D3568
     addiu $s2, $s2, 0xA6
    lw $t1, 0x148($sp)
    addiu $s4, $s4, 0x1
    slt $v0, $s4, $t1
    bne $v0, $zero, .L801D3540
     nop
.L801D3650:
    addiu $a1, $sp, 0x40
    lui $v1, %hi(shop_picture)
    lw $v1, %lo(shop_picture)($v1)
    ori $v0, $zero, 0x35
    sh $v0, 0x42($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x44($sp)
    ori $v0, $zero, 0xA5
    sh $v0, 0x46($sp)
    lui $v0, %hi(shop_draw_environments)
    addiu $v0, $v0, %lo(shop_draw_environments)
    sh $zero, 0x40($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    lui $s0, %hi(D_801D7064)
    addiu $s0, $s0, %lo(D_801D7064)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addiu $a0, $s0, 0x38
.L801D36B0:
    jal DrawMenuWindowLow
     nop
.L801D36B8:
    addu $a0, $zero, $zero
.L801D36BC:
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    addiu $a3, $sp, 0x40
    ori $v0, $zero, 0x100
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    sh $v0, 0x44($sp)
    jal DrawModeAdd
     sh $v0, 0x46($sp)
    lui $a0, %hi(shop_windows)
    addiu $a0, $a0, %lo(shop_windows)
    jal DrawMenuWindowLow
     nop
    lui $v1, %hi(shop_state)
    lw $v1, %lo(shop_state)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801D4074
     nop
    lui $v0, %hi(shop_step)
    lw $v0, %lo(shop_step)($v0)
    nop
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 1
    lui $v0, %hi(shop_cursors)
    addiu $v0, $v0, %lo(shop_cursors)
    jal MenuCursorMove
     addu $a0, $a0, $v0
    lui $v1, %hi(shop_step)
    lw $v1, %lo(shop_step)($v1)
    nop
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L801D4074
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_801D0068)
    addiu $at, $at, %lo(D_801D0068)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D3764:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D38D8
     ori $s2, $zero, 0x1
    lui $s0, %hi(D_801D95F2)
    addiu $s0, $s0, %lo(D_801D95F2)
    lb $v1, 0x0($s0)
    nop
    beq $v1, $s2, .L801D3868
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D37AC
     nop
    beq $v1, $zero, .L801D37C0
     nop
    j .L801D4074
     nop
.L801D37AC:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D38BC
     nop
    j .L801D4074
     nop
.L801D37C0:
    jal PlayShopMenuSound
     ori $a0, $zero, 0x1
    lui $v0, %hi(shop_number)
    lw $v0, %lo(shop_number)($v0)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_801D4716)
    addiu $at, $at, %lo(D_801D4716)
    addu $at, $at, $v1
    lh $a0, 0x0($at)
    nop
    slti $v0, $a0, 0x6
    beq $v0, $zero, .L801D380C
     ori $s1, $zero, 0x5
    addu $s1, $a0, $zero
.L801D380C:
    addiu $a0, $s0, 0x8
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $s1, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s2, 0x1C($sp)
    lui $at, %hi(D_801D4716)
    addiu $at, $at, %lo(D_801D4716)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    ori $a3, $zero, 0x1
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $zero, 0x30($sp)
    sw $zero, 0x34($sp)
    jal MenuCursorInit
     sw $v0, 0x20($sp)
    lui $at, %hi(shop_step)
    sw $s2, %lo(shop_step)($at)
    j .L801D4074
     nop
.L801D3868:
    addiu $a0, $s0, 0x62
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x2
    ori $v0, $zero, 0x2
    sw $v1, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $v1, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $v1, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    ori $v0, $zero, 0x6
    lui $at, %hi(shop_step)
    sw $v0, %lo(shop_step)($at)
    j .L801D4074
     nop
.L801D38BC:
    jal PlayShopMenuSound
     ori $a0, $zero, 0x1
    addiu $v0, $zero, -0x1
    lui $at, %hi(shop_state)
    sw $v0, %lo(shop_state)($at)
    j .L801D4074
     nop
.L801D38D8:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D4074
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x2
    lui $at, %hi(shop_state)
    sw $v0, %lo(shop_state)($at)
    j .L801D406C
     nop
.L801D38F8:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D4058
     ori $s0, $zero, 0x1
    lui $v1, %hi(D_801D9605)
    lb $v1, %lo(D_801D9605)($v1)
    lui $v0, %hi(D_801D95FC)
    lh $v0, %lo(D_801D95FC)($v0)
    lui $a0, %hi(shop_number)
    lw $a0, %lo(shop_number)($a0)
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    lui $at, %hi(D_801D471C)
    addiu $at, $at, %lo(D_801D471C)
    addu $at, $at, $v1
    lw $s3, 0x0($at)
    lui $at, %hi(D_801D4718)
    addiu $at, $at, %lo(D_801D4718)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    nop
    beq $v1, $s0, .L801D39E4
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D4074
     nop
    bne $v1, $zero, .L801D4074
     nop
    lui $v1, %hi(shop_prices)
    lw $v1, %lo(shop_prices)($v1)
    sll $v0, $s3, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($v0)
    lui $v0, %hi(party_gil)
    lw $v0, %lo(party_gil)($v0)
    nop
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L801D406C
     ori $a0, $zero, 0x3
    jal GetShopBuyLimit
     nop
    blez $v0, .L801D406C
     ori $a0, $zero, 0x3
    jal PlayShopMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x4
    lui $at, %hi(shop_step)
    sw $v0, %lo(shop_step)($at)
    lui $at, %hi(shop_amount)
    sw $s0, %lo(shop_amount)($at)
    j .L801D4074
     nop
.L801D39E4:
    andi $s3, $s3, 0xFF
    sll $s1, $s3, 2
    lui $v0, %hi(shop_prices)
    lw $v0, %lo(shop_prices)($v0)
    lui $s0, %hi(party_gil)
    addiu $s0, $s0, %lo(party_gil)
    addu $v0, $s1, $v0
    lw $v1, 0x600($v0)
    lw $v0, 0x0($s0)
    nop
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L801D406C
     ori $a0, $zero, 0x3
    jal IsMateriaPlaceFree
     nop
    beq $v0, $zero, .L801D406C
     ori $a0, $zero, 0x3
    jal AddMateria
     addu $a0, $s3, $zero
    lui $v0, %hi(shop_prices)
    lw $v0, %lo(shop_prices)($v0)
    lw $v1, 0x0($s0)
    addu $v0, $s1, $v0
    lw $v0, 0x600($v0)
    ori $a0, $zero, 0x108
    subu $v1, $v1, $v0
    j .L801D406C
     sw $v1, 0x0($s0)
.L801D3A54:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D3AFC
     andi $v0, $v1, 0x40
    lui $v0, %hi(D_801D960E)
    lh $v0, %lo(D_801D960E)($v0)
    lui $v1, %hi(D_801D9617)
    lb $v1, %lo(D_801D9617)($v1)
    lui $a0, %hi(D_801D9616)
    lb $a0, %lo(D_801D9616)($a0)
    sll $v0, $v0, 1
    sll $v1, $v1, 1
    addu $v1, $v1, $a0
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(item_stock)
    addiu $at, $at, %lo(item_stock)
    addu $at, $at, $v0
    lhu $s3, 0x0($at)
    ori $v0, $zero, 0xFFFF
    beq $s3, $v0, .L801D406C
     ori $a0, $zero, 0x3
    jal GetItemRestrictions
     andi $a0, $s3, 0x1FF
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801D406C
     ori $a0, $zero, 0x3
    jal PlayShopMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0xA
    lui $at, %hi(shop_amount_slide)
    sw $v0, %lo(shop_amount_slide)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(shop_amount)
    sw $v0, %lo(shop_amount)($at)
    ori $v0, $zero, 0x5
    lui $at, %hi(shop_step)
    sw $v0, %lo(shop_step)($at)
    j .L801D4074
     nop
.L801D3AFC:
    beq $v0, $zero, .L801D4074
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x6
    lui $at, %hi(shop_step)
    sw $v0, %lo(shop_step)($at)
    j .L801D406C
     nop
.L801D3B18:
    lui $v0, %hi(D_801D9626)
    lh $v0, %lo(D_801D9626)($v0)
    nop
    bne $v0, $zero, .L801D4074
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D3BEC
     addiu $s1, $zero, -0x1
    lui $v0, %hi(D_801D9629)
    lb $v0, %lo(D_801D9629)($v0)
    lui $v1, %hi(D_801D9620)
    lh $v1, %lo(D_801D9620)($v1)
    lui $s0, %hi(D_8009CE60)
    addiu $s0, $s0, %lo(D_8009CE60)
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009CE60)
    addiu $at, $at, %lo(D_8009CE60)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    beq $v0, $s1, .L801D406C
     ori $a0, $zero, 0x3
    jal PlayShopMenuSound
     ori $a0, $zero, 0x108
    lui $v0, %hi(D_801D9629)
    lb $v0, %lo(D_801D9629)($v0)
    lui $v1, %hi(D_801D9620)
    lh $v1, %lo(D_801D9620)($v1)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $a0, 0x0($v0)
    jal GetMateriaSellingPrice
     nop
    lui $a0, %hi(party_gil)
    lw $a0, %lo(party_gil)($a0)
    lui $v1, %hi(D_801D9629)
    lb $v1, %lo(D_801D9629)($v1)
    lui $a1, %hi(D_801D9620)
    lh $a1, %lo(D_801D9620)($a1)
    addu $a0, $a0, $v0
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    lui $at, %hi(party_gil)
    sw $a0, %lo(party_gil)($at)
    j .L801D4074
     sw $s1, 0x0($v1)
.L801D3BEC:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D4074
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x6
    lui $at, %hi(shop_step)
    sw $v0, %lo(shop_step)($at)
    j .L801D406C
     nop
.L801D3C0C:
    lui $v1, %hi(D_801D9605)
    lb $v1, %lo(D_801D9605)($v1)
    lui $v0, %hi(D_801D95FC)
    lh $v0, %lo(D_801D95FC)($v0)
    lui $a0, %hi(shop_number)
    lw $a0, %lo(shop_number)($a0)
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    lui $at, %hi(D_801D471C)
    addiu $at, $at, %lo(D_801D471C)
    addu $at, $at, $v1
    lw $s3, 0x0($at)
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D3CC8
     sll $v0, $s3, 2
    lui $v1, %hi(shop_prices)
    lw $v1, %lo(shop_prices)($v1)
    lui $a0, %hi(shop_amount)
    lw $a0, %lo(shop_amount)($a0)
    addu $v0, $v0, $v1
    lw $v0, 0x0($v0)
    nop
    mult $v0, $a0
    mflo $a0
    jal TakeGil
     nop
    jal PlayShopMenuSound
     ori $a0, $zero, 0x108
    lui $a0, %hi(shop_amount)
    lw $a0, %lo(shop_amount)($a0)
    nop
    sll $a0, $a0, 9
    jal AddItem
     or $a0, $s3, $a0
    ori $v0, $zero, 0x1
    lui $at, %hi(shop_step)
    sw $v0, %lo(shop_step)($at)
    j .L801D4074
     nop
.L801D3CC8:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D3D1C
     nop
    jal GetShopBuyLimit
     nop
    lui $a0, %hi(shop_amount)
    lw $a0, %lo(shop_amount)($a0)
    nop
    slt $v0, $a0, $v0
    beq $v0, $zero, .L801D3D1C
     sll $v0, $s3, 2
    lui $v1, %hi(shop_prices)
    lw $v1, %lo(shop_prices)($v1)
    nop
    addu $v0, $v0, $v1
    lw $v0, 0x0($v0)
    j .L801D3D70
     addiu $v1, $a0, 0x1
.L801D3D1C:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L801D3D9C
     nop
    lui $s0, %hi(shop_amount)
    lw $s0, %lo(shop_amount)($s0)
    jal GetShopBuyLimit
     addiu $s0, $s0, 0xA
    slt $s0, $s0, $v0
    beq $s0, $zero, .L801D3D9C
     sll $v0, $s3, 2
    lui $v1, %hi(shop_prices)
    lw $v1, %lo(shop_prices)($v1)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(shop_amount)
    lw $v1, %lo(shop_amount)($v1)
    lw $v0, 0x0($v0)
    addiu $v1, $v1, 0xA
.L801D3D70:
    mult $v0, $v1
    lui $v0, %hi(party_gil)
    lw $v0, %lo(party_gil)($v0)
    mflo $t1
    sltu $v0, $v0, $t1
    bne $v0, $zero, .L801D4074
     nop
.L801D3D8C:
    lui $at, %hi(shop_amount)
    sw $v1, %lo(shop_amount)($at)
    j .L801D4074
     nop
.L801D3D9C:
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L801D3DC4
     nop
    lui $v0, %hi(shop_amount)
    lw $v0, %lo(shop_amount)($v0)
    j .L801D3F90
     addiu $v0, $v0, -0x1
.L801D3DC4:
    andi $v0, $v1, 0x4000
    bne $v0, $zero, .L801D3F80
     nop
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D4074
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x1
    lui $at, %hi(shop_step)
    sw $v0, %lo(shop_step)($at)
    j .L801D406C
     nop
.L801D3DFC:
    lui $v0, %hi(shop_amount_slide)
    lw $v0, %lo(shop_amount_slide)($v0)
    nop
    bne $v0, $zero, .L801D4074
     nop
    lui $v0, %hi(D_801D960E)
    lh $v0, %lo(D_801D960E)($v0)
    lui $v1, %hi(D_801D9617)
    lb $v1, %lo(D_801D9617)($v1)
    lui $a0, %hi(D_801D9616)
    lb $a0, %lo(D_801D9616)($a0)
    sll $v0, $v0, 1
    sll $v1, $v1, 1
    addu $v1, $v1, $a0
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(item_stock)
    addiu $at, $at, %lo(item_stock)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    srl $fp, $v0, 9
    andi $s3, $v0, 0x1FF
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D3EC0
     andi $v0, $v1, 0x40
    lui $a0, %hi(shop_amount)
    lw $a0, %lo(shop_amount)($a0)
    nop
    sll $a0, $a0, 9
    jal TakeItem
     or $a0, $s3, $a0
    lui $v1, %hi(shop_prices)
    lw $v1, %lo(shop_prices)($v1)
    sll $v0, $s3, 2
    addu $v0, $v0, $v1
    lw $a0, 0x0($v0)
    lui $v0, %hi(shop_amount)
    lw $v0, %lo(shop_amount)($v0)
    srl $a0, $a0, 1
    mult $a0, $v0
    mflo $a0
    jal AddGil
     nop
    jal PlayShopMenuSound
     ori $a0, $zero, 0x108
    j .L801D4048
     ori $v0, $zero, 0x2
.L801D3EC0:
    beq $v0, $zero, .L801D3ED8
     ori $v0, $zero, 0x2
    lui $at, %hi(shop_step)
    sw $v0, %lo(shop_step)($at)
    j .L801D406C
     ori $a0, $zero, 0x4
.L801D3ED8:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D3F18
     nop
    lui $v1, %hi(shop_amount)
    lw $v1, %lo(shop_amount)($v1)
    nop
    slt $v0, $v1, $fp
    beq $v0, $zero, .L801D3F18
     addiu $v0, $v1, 0x1
    lui $at, %hi(shop_amount)
    sw $v0, %lo(shop_amount)($at)
    j .L801D4074
     nop
.L801D3F18:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L801D3F4C
     nop
    lui $v0, %hi(shop_amount)
    lw $v0, %lo(shop_amount)($v0)
    nop
    addiu $v1, $v0, 0xA
    slt $v0, $v1, $fp
    bne $v0, $zero, .L801D3D8C
     nop
.L801D3F4C:
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L801D3F74
     nop
    lui $v0, %hi(shop_amount)
    lw $v0, %lo(shop_amount)($v0)
    j .L801D3F90
     addiu $v0, $v0, -0x1
.L801D3F74:
    andi $v0, $v1, 0x4000
    beq $v0, $zero, .L801D4074
     nop
.L801D3F80:
    lui $v0, %hi(shop_amount)
    lw $v0, %lo(shop_amount)($v0)
    nop
    addiu $v0, $v0, -0xA
.L801D3F90:
    lui $at, %hi(shop_amount)
    sw $v0, %lo(shop_amount)($at)
    bgtz $v0, .L801D4074
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(shop_amount)
    sw $v0, %lo(shop_amount)($at)
    j .L801D4074
     nop
.L801D3FB4:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D405C
     andi $v0, $v1, 0x40
    jal PlayShopMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(D_801D965E)
    addiu $a0, $a0, %lo(D_801D965E)
    lb $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801D4044
     addiu $a0, $a0, -0x40
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0xA
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x1
    sw $v0, 0x1C($sp)
    ori $v0, $zero, 0xC8
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    ori $v0, $zero, 0x3
    lui $at, %hi(shop_step)
    sw $v0, %lo(shop_step)($at)
    j .L801D4074
     nop
.L801D4044:
    ori $v0, $zero, 0x2
.L801D4048:
    lui $at, %hi(shop_step)
    sw $v0, %lo(shop_step)($at)
    j .L801D4074
     nop
.L801D4058:
    andi $v0, $v1, 0x40
.L801D405C:
    beq $v0, $zero, .L801D4074
     ori $a0, $zero, 0x4
    lui $at, %hi(shop_step)
    sw $zero, %lo(shop_step)($at)
.L801D406C:
    jal PlayShopMenuSound
     nop
.L801D4074:
    lw $ra, 0x1E4($sp)
    lw $fp, 0x1E0($sp)
    lw $s7, 0x1DC($sp)
    lw $s6, 0x1D8($sp)
    lw $s5, 0x1D4($sp)
    lw $s4, 0x1D0($sp)
    lw $s3, 0x1CC($sp)
    lw $s2, 0x1C8($sp)
    lw $s1, 0x1C4($sp)
    lw $s0, 0x1C0($sp)
    addiu $sp, $sp, 0x1E8
    jr $ra
     nop

# @table shopmenu 801D0048 D_801D0048
.section .rodata.D_801D0048, "a", @progbits
.globl D_801D0048
D_801D0048:
    .word .L801D1EC0
    .word .L801D2918
    .word .L801D3294
    .word .L801D1F6C
    .word .L801D25C0
    .word .L801D2F80
    .word .L801D1D94

# @table shopmenu 801D0068 D_801D0068
.section .rodata.D_801D0068, "a", @progbits
.globl D_801D0068
D_801D0068:
    .word .L801D3764
    .word .L801D38F8
    .word .L801D3A54
    .word .L801D3B18
    .word .L801D3C0C
    .word .L801D3DFC
    .word .L801D3FB4

# @routine shopmenu 801D40A8 RestoreShopVideoMemory
# WHAT IT DOES: Puts the video memory back as it was before the shop.
# HOW: The three parts that StartShopScreen saved are loaded again.
# Entry: nothing. Exit: nothing.
.section .text.RestoreShopVideoMemory, "ax", @progbits
.globl RestoreShopVideoMemory
RestoreShopVideoMemory:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, %hi(shop_saved_portrait_palettes)
    addiu $a0, $a0, %lo(shop_saved_portrait_palettes)
    jal PartyPalettesLoad
     nop
    lui $a0, %hi(shop_saved_texture)
    addiu $a0, $a0, %lo(shop_saved_texture)
    jal MenuPictureAreaLoad
     nop
    lui $a0, %hi(shop_saved_palettes)
    addiu $a0, $a0, %lo(shop_saved_palettes)
    jal AllPalettesLoad
     nop
    jal VSync
     addu $a0, $zero, $zero
    lui $a0, %hi(shop_display_environments)
    addiu $a0, $a0, %lo(shop_display_environments)
    jal PutDispEnv
     nop
    lui $a0, %hi(D_801D9564)
    addiu $a0, $a0, %lo(D_801D9564)
    jal PutDrawEnv
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine shopmenu 801D4118 RunShopMenu
# WHAT IT DOES: Runs a shop until the player leaves it.
# HOW: It draws one picture while the other is shown and changes them over.
# Entry: the shop's number. Exit: nothing.
.section .text.RunShopMenu, "ax", @progbits
.globl RunShopMenu
RunShopMenu:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(shop_draw_environments)
    addiu $a0, $a0, %lo(shop_draw_environments)
    lui $a1, %hi(shop_display_environments)
    addiu $a1, $a1, %lo(shop_display_environments)
    sw $ra, 0x14($sp)
    jal MenuPicturesSetUp
     nop
    jal ChooseShop
     addu $a0, $s0, $zero
    lui $at, %hi(shop_state)
    sw $zero, %lo(shop_state)($at)
    jal StartShopScreen
     addu $s0, $zero, $zero
    lui $at, %hi(shop_picture)
    sw $zero, %lo(shop_picture)($at)
.L801D4160:
    jal PadUpdateMenus
     nop
    lui $v0, %hi(shop_picture)
    lw $v0, %lo(shop_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 10
    lui $v0, %hi(window_packet_buffers)
    addiu $v0, $v0, %lo(window_packet_buffers)
    jal PacketPlaceSet
     addu $a0, $a0, $v0
    lui $a0, %hi(shop_picture)
    lw $a0, %lo(shop_picture)($a0)
    lui $v0, %hi(shop_draw_lists)
    addiu $v0, $v0, %lo(shop_draw_lists)
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lui $at, %hi(shop_draw_list)
    sw $a0, %lo(shop_draw_list)($at)
    jal ClearOTag
     ori $a1, $zero, 0x1
    lui $a0, %hi(shop_draw_list)
    lw $a0, %lo(shop_draw_list)($a0)
    jal DrawListSet
     nop
    jal UpdateShopScreen
     addu $a0, $s0, $zero
    lui $v1, %hi(shop_state)
    lw $v1, %lo(shop_state)($v1)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L801D4284
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    lui $v0, %hi(shop_picture)
    lw $v0, %lo(shop_picture)($v0)
    nop
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(shop_display_environments)
    addiu $v0, $v0, %lo(shop_display_environments)
    jal PutDispEnv
     addu $a0, $a0, $v0
    lui $v0, %hi(shop_picture)
    lw $v0, %lo(shop_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(shop_draw_environments)
    addiu $v0, $v0, %lo(shop_draw_environments)
    jal PutDrawEnv
     addu $a0, $a0, $v0
    lui $a0, %hi(shop_draw_list)
    lw $a0, %lo(shop_draw_list)($a0)
    jal DrawOTag
     addiu $s0, $s0, 0x1
    lui $v0, %hi(shop_picture)
    lw $v0, %lo(shop_picture)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(shop_picture)
    sw $v0, %lo(shop_picture)($at)
    j .L801D4160
     nop
.L801D4284:
    jal RestoreShopVideoMemory
     nop
    jal VSync
     addu $a0, $zero, $zero
    lui $a0, %hi(D_801D95D4)
    addiu $a0, $a0, %lo(D_801D95D4)
    jal PutDispEnv
     nop
    lui $a0, %hi(shop_draw_environments)
    addiu $a0, $a0, %lo(shop_draw_environments)
    jal PutDrawEnv
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
