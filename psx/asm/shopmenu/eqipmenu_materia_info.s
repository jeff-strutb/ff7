# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine shopmenu 801D01D8 DrawShopMateriaBonusesLow
# WHAT IT DOES: Draws the list of figures the materia changes when it is worn.
# HOW: Only figures that change get a row. A loss is red with a minus, a gain green with a plus. HP and MP
#      get a percent sign.
# Entry: shop_materia_info what the kernel told about the materia. Exit: nothing.
.section .text.DrawShopMateriaBonusesLow, "ax", @progbits
.globl DrawShopMateriaBonusesLow
DrawShopMateriaBonusesLow:
    addiu $sp, $sp, -0x38
    sw $s3, 0x24($sp)
    addu $s3, $zero, $zero
    sw $s5, 0x2C($sp)
    addu $s5, $zero, $zero
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    sw $s4, 0x28($sp)
    ori $s4, $zero, 0x98
    sw $s1, 0x1C($sp)
    ori $s1, $zero, 0x9A
    sw $ra, 0x30($sp)
    sw $s0, 0x18($sp)
.L801D020C:
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    nop
    addu $v0, $s2, $v0
    lh $a0, 0xA($v0)
    nop
    beq $a0, $zero, .L801D02F0
     nop
    jal ShopIsNegative
     nop
    beq $v0, $zero, .L801D0254
     ori $a0, $zero, 0xB4
    addu $a1, $s1, $zero
    ori $a2, $zero, 0xE1
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    j .L801D0268
     ori $s0, $zero, 0x2
.L801D0254:
    addu $a1, $s1, $zero
    ori $a2, $zero, 0xB3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    ori $s0, $zero, 0x6
.L801D0268:
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    nop
    addu $v0, $s2, $v0
    lh $a0, 0xA($v0)
    jal GetAbsoluteValue
     nop
    ori $a0, $zero, 0xBC
    addu $a1, $s1, $zero
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x2
    jal DrawNumberZerosLow
     sw $s0, 0x10($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x78
    addu $a1, $s4, $zero
    lui $a2, %hi(D_801D63D0)
    addiu $a2, $a2, %lo(D_801D63D0)
    addu $a2, $s5, $a2
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    slti $v0, $s3, 0x6
    bne $v0, $zero, .L801D02E8
     ori $a0, $zero, 0xCA
    addu $a1, $s1, $zero
    ori $a2, $zero, 0xD3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
.L801D02E8:
    addiu $s4, $s4, 0xB
    addiu $s1, $s1, 0xB
.L801D02F0:
    addiu $s5, $s5, 0x14
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x8
    bne $v0, $zero, .L801D020C
     addiu $s2, $s2, 0x2
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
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

# @routine shopmenu 801D0340 DrawShopMateriaDetailsLow
# WHAT IT DOES: Draws the window about one materia.
# HOW: The kernel has worked the materia out before, in shop_materia_info, and materia_effect_kind says what kind of thing
#      it gives. Master materia show only name and element. Enemy Skill shows the skills learned in a
#      list that slides by itself, and a star for each of the 24. In the Japanese release the element is
#      one letter of a text of the kernel and the labels are small letters.
# Entry: the materia, how far the list of skills has slid, and the drawing area. Exit: nothing.
.section .text.DrawShopMateriaDetailsLow, "ax", @progbits
.globl DrawShopMateriaDetailsLow
DrawShopMateriaDetailsLow:
    addiu $sp, $sp, -0x80
    sw $s5, 0x6C($sp)
    addu $s5, $a0, $zero
    sw $s3, 0x64($sp)
    andi $s3, $s5, 0xFF
    addiu $v0, $zero, -0x1
    sw $ra, 0x7C($sp)
    sw $fp, 0x78($sp)
    sw $s7, 0x74($sp)
    sw $s6, 0x70($sp)
    sw $s4, 0x68($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sw $a1, 0x28($sp)
    beq $s5, $v0, .L801D0C54
     sw $a2, 0x30($sp)
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0xB
    jal GetKernelText
     ori $a2, $zero, 0x8
    sll $v0, $s3, 2
    addu $v0, $v0, $s3
    sll $v0, $v0, 2
    lui $at, %hi(D_800730DC)
    addiu $at, $at, %lo(D_800730DC)
    addu $at, $at, $v0
    lbu $s0, 0x0($at)
    nop
    slti $v0, $s0, 0x9
    beq $v0, $zero, .L801D03E4
     ori $a1, $zero, 0x72
    ori $a0, $zero, 0x18
    sll $a2, $s0, 2
    addu $a2, $a2, $s0
    sll $a2, $a2, 1
    lui $v0, %hi(element_names)
    addiu $v0, $v0, %lo(element_names)
    addu $a2, $a2, $v0
    jal DrawMenuTextLow
     ori $a3, $zero, 0x6
.L801D03E4:
    jal GetMateriaName
     addu $a0, $s3, $zero
    ori $a0, $zero, 0x18
    ori $a1, $zero, 0x64
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    jal GetMateriaColour
     addu $a0, $s3, $zero
    addu $s7, $v0, $zero
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x63
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x20
    ori $v0, $zero, 0x10
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    sll $v0, $s7, 16
    sra $s0, $v0, 16
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $v0, $zero, 0x30
    beq $s3, $v0, .L801D09F4
     ori $v0, $zero, 0x49
    beq $s3, $v0, .L801D0C54
     ori $v0, $zero, 0x5A
    beq $s3, $v0, .L801D09F4
     ori $v0, $zero, 0x2C
    beq $s3, $v0, .L801D09F8
     ori $v0, $zero, 0x49
    lui $v1, %hi(shop_materia_info)
    lw $v1, %lo(shop_materia_info)($v1)
    nop
    lbu $v0, 0x1($v1)
    nop
    blez $v0, .L801D04F0
     addu $s1, $zero, $zero
    ori $s2, $zero, 0x10
    addu $s4, $s0, $zero
    lui $s0, 0x7C
.L801D0488:
    lbu $v0, 0x0($v1)
    nop
    slt $v0, $s1, $v0
    beq $v0, $zero, .L801D04AC
     sra $a0, $s0, 16
    ori $a1, $zero, 0x63
    ori $a2, $zero, 0x90
    j .L801D04B8
     ori $a3, $zero, 0x20
.L801D04AC:
    ori $a1, $zero, 0x63
    ori $a2, $zero, 0x90
    ori $a3, $zero, 0x30
.L801D04B8:
    sw $s2, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s4, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    lui $v0, 0xF
    lui $v1, %hi(shop_materia_info)
    lw $v1, %lo(shop_materia_info)($v1)
    addu $s0, $s0, $v0
    lbu $v0, 0x1($v1)
    addiu $s1, $s1, 0x1
    slt $v0, $s1, $v0
    bne $v0, $zero, .L801D0488
     nop
.L801D04F0:
    ori $a0, $zero, 0x96
    ori $a1, $zero, 0x7E
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    ori $s0, $zero, 0x7
    sw $s0, 0x10($sp)
    lw $a2, 0x4($v0)
    jal DrawNumberLow
     ori $a3, $zero, 0x7
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    srl $a2, $s5, 8
    beq $a2, $v0, .L801D0554
     ori $a0, $zero, 0x8F
    sw $s0, 0x10($sp)
    ori $a1, $zero, 0x72
    jal DrawNumberLow
     ori $a3, $zero, 0x8
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    j .L801D0584
     ori $a0, $zero, 0x3C
.L801D0554:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x96
    ori $a1, $zero, 0x72
    lui $a2, %hi(D_801D62F4)
    addiu $a2, $a2, %lo(D_801D62F4)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x3C
.L801D0584:
    ori $a1, $zero, 0x7E
    lui $s0, %hi(D_801D62E0)
    addiu $s0, $s0, %lo(D_801D62E0)
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x70
    ori $a1, $zero, 0x8C
    addiu $s1, $s0, -0x64
    addu $a2, $s1, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x7C
    ori $a1, $zero, 0x72
    addiu $a2, $s0, -0x14
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x8C
    addiu $a2, $s0, -0x78
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x70
    ori $a1, $zero, 0x8C
    addu $a2, $s1, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    lui $v1, %hi(materia_effect_kind)
    lbu $v1, %lo(materia_effect_kind)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D06A4
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L801D061C
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D0638
     addu $s1, $zero, $zero
    j .L801D0748
     sltiu $v0, $s3, 0x11
.L801D061C:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L801D06D8
     ori $v0, $zero, 0x13
    beq $v1, $v0, .L801D06DC
     addu $s1, $zero, $zero
    j .L801D0748
     sltiu $v0, $s3, 0x11
.L801D0638:
    ori $s0, $zero, 0x98
.L801D063C:
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    sll $v1, $s1, 1
    addu $v1, $v0, $v1
    lbu $a1, 0x1A($v1)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D068C
     addu $a0, $zero, $zero
    lbu $v0, 0x1B($v1)
    ori $a2, $zero, 0x8
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    jal GetKernelText
     andi $s7, $v0, 0x7
    ori $a0, $zero, 0x18
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     addu $a3, $s7, $zero
    addiu $s0, $s0, 0xC
.L801D068C:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x5
    beq $v0, $zero, .L801D09E4
     nop
    j .L801D063C
     nop
.L801D06A4:
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    ori $a0, $zero, 0x1
    lbu $a1, 0x1A($v0)
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x14
    ori $a1, $zero, 0x98
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    j .L801D09E4
     nop
.L801D06D8:
    addu $s1, $zero, $zero
.L801D06DC:
    ori $s0, $zero, 0x98
.L801D06E0:
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    sll $v1, $s1, 1
    addu $v1, $v0, $v1
    lbu $a1, 0x1A($v1)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D0730
     ori $a0, $zero, 0x5
    lbu $v0, 0x1B($v1)
    ori $a2, $zero, 0x8
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    jal GetKernelText
     andi $s7, $v0, 0x7
    ori $a0, $zero, 0x18
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     addu $a3, $s7, $zero
    addiu $s0, $s0, 0xC
.L801D0730:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x5
    beq $v0, $zero, .L801D09E4
     nop
    j .L801D06E0
     nop
.L801D0748:
    beq $v0, $zero, .L801D09B4
     sll $v0, $s3, 2
    lui $at, %hi(D_801D0000)
    addiu $at, $at, %lo(D_801D0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D076C:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D6484)
    addiu $a2, $a2, %lo(D_801D6484)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x54
    ori $a1, $zero, 0x9A
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    ori $a3, $zero, 0x2
    lbu $a2, 0x1B($v0)
    ori $v0, $zero, 0x6
    jal DrawNumberZerosLow
     sw $v0, 0x10($sp)
    ori $a0, $zero, 0x4C
    ori $a1, $zero, 0x9A
    ori $a2, $zero, 0xB3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    j .L801D0978
     ori $a0, $zero, 0x62
.L801D07C4:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D6470)
    addiu $a2, $a2, %lo(D_801D6470)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x54
    ori $a1, $zero, 0x9A
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    ori $a3, $zero, 0x2
    lbu $a2, 0x1B($v0)
    ori $v0, $zero, 0x6
    jal DrawNumberZerosLow
     sw $v0, 0x10($sp)
    ori $a0, $zero, 0x4C
    ori $a1, $zero, 0x9A
    ori $a2, $zero, 0xB3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    j .L801D0978
     ori $a0, $zero, 0x62
.L801D081C:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D636C)
    addiu $a2, $a2, %lo(D_801D636C)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x56
    ori $a1, $zero, 0x9A
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    ori $a3, $zero, 0x2
    lbu $a2, 0x1B($v0)
    ori $v0, $zero, 0x6
    jal DrawNumberZerosLow
     sw $v0, 0x10($sp)
    ori $a0, $zero, 0x4E
    ori $a1, $zero, 0x9A
    ori $a2, $zero, 0xB3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    j .L801D0978
     ori $a0, $zero, 0x64
.L801D0874:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D6394)
    addiu $a2, $a2, %lo(D_801D6394)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x44
    ori $a1, $zero, 0x9A
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    ori $a3, $zero, 0x2
    lbu $a2, 0x1B($v0)
    ori $v0, $zero, 0x6
    jal DrawNumberZerosLow
     sw $v0, 0x10($sp)
    ori $a0, $zero, 0x3C
    ori $a1, $zero, 0x9A
    ori $a2, $zero, 0xB3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    j .L801D0978
     ori $a0, $zero, 0x52
.L801D08CC:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D63A8)
    addiu $a2, $a2, %lo(D_801D63A8)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x3C
    ori $a1, $zero, 0x9A
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    ori $a3, $zero, 0x2
    lbu $a2, 0x1B($v0)
    ori $v0, $zero, 0x6
    jal DrawNumberZerosLow
     sw $v0, 0x10($sp)
    ori $a0, $zero, 0x34
    ori $a1, $zero, 0x9A
    ori $a2, $zero, 0xB3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    j .L801D0978
     ori $a0, $zero, 0x4A
.L801D0924:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D6380)
    addiu $a2, $a2, %lo(D_801D6380)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x44
    ori $a1, $zero, 0x9A
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    ori $a3, $zero, 0x3
    lbu $a2, 0x1B($v0)
    ori $v0, $zero, 0x6
    jal DrawNumberZerosLow
     sw $v0, 0x10($sp)
    ori $a0, $zero, 0x3D
    ori $a1, $zero, 0x9A
    ori $a2, $zero, 0xB3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x59
.L801D0978:
    ori $a1, $zero, 0x9A
    ori $a2, $zero, 0xD3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    j .L801D09D4
     addu $a0, $zero, $zero
.L801D0990:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    sll $a2, $s3, 2
    addu $a2, $a2, $s3
    sll $a2, $a2, 2
    lui $v0, %hi(D_801D6434)
    addiu $v0, $v0, %lo(D_801D6434)
    j .L801D09C8
     addu $a2, $a2, $v0
.L801D09B4:
    jal GetMateriaName
     addu $a0, $s3, $zero
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    addu $a2, $v0, $zero
.L801D09C8:
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addu $a0, $zero, $zero
.L801D09D4:
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
.L801D09E4:
    jal DrawShopMateriaBonusesLow
     nop
    j .L801D0C54
     nop
.L801D09F4:
    ori $v0, $zero, 0x49
.L801D09F8:
    beq $s3, $v0, .L801D0C54
     slti $v0, $s3, 0x4A
    beq $v0, $zero, .L801D0C54
     ori $v0, $zero, 0x2C
    bne $s3, $v0, .L801D0C54
     addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    addiu $a1, $sp, 0x20
    lw $a0, 0x30($sp)
    ori $v0, $zero, 0x5
    sh $v0, 0x22($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x24($sp)
    ori $v0, $zero, 0xDB
    sh $zero, 0x20($sp)
    jal DrawAreaAdd
     sh $v0, 0x26($sp)
    lui $fp, 0x2AAA
    lw $t0, 0x28($sp)
    ori $fp, $fp, 0xAAAB
    mult $t0, $fp
    sra $s5, $s5, 8
    addu $s1, $zero, $zero
    addu $s4, $zero, $zero
    sw $s5, 0x38($sp)
    sra $t1, $t0, 31
    sw $t1, 0x48($sp)
    mfhi $t0
    sra $t0, $t0, 1
    sw $t0, 0x40($sp)
.L801D0A7C:
    addu $s0, $zero, $zero
    sll $s6, $s1, 1
    lw $t1, 0x40($sp)
    lw $t0, 0x48($sp)
    addu $s5, $s4, $zero
    subu $v0, $t1, $t0
    sll $s2, $v0, 1
    addu $v0, $s2, $v0
    lw $t1, 0x28($sp)
    sll $v0, $v0, 2
    subu $v0, $t1, $v0
    addiu $s3, $v0, -0x90
    addu $a0, $s6, $s0
.L801D0AB0:
    addu $a0, $a0, $s2
    mult $a0, $fp
    sra $v0, $a0, 31
    lw $t1, 0x38($sp)
    mfhi $t0
    sra $v1, $t0, 2
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $a1, $a0, $v0
    srav $v0, $t1, $a1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D0B10
     ori $a0, $zero, 0x2
    jal GetKernelText
     ori $a2, $zero, 0x8
    beq $s0, $zero, .L801D0B00
     ori $a0, $zero, 0x1D
    ori $a0, $zero, 0x7A
.L801D0B00:
    subu $a1, $s5, $s3
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
.L801D0B10:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L801D0AB0
     addu $a0, $s6, $s0
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x7
    bne $v0, $zero, .L801D0A7C
     addiu $s4, $s4, 0xC
    addiu $a1, $sp, 0x20
    ori $s1, $zero, 0x18
    ori $v0, $zero, 0x8F
    lw $a0, 0x30($sp)
    ori $s0, $zero, 0xB4
    sh $v0, 0x22($sp)
    ori $v0, $zero, 0x49
    sh $s1, 0x20($sp)
    sh $s0, 0x24($sp)
    jal DrawAreaAdd
     sh $v0, 0x26($sp)
    addiu $a0, $sp, 0x20
    ori $v0, $zero, 0x8E
    sh $v0, 0x22($sp)
    ori $v0, $zero, 0x4B
    sh $s1, 0x20($sp)
    sh $s0, 0x24($sp)
    jal DrawRectFrameLow
     sh $v0, 0x26($sp)
    addu $s1, $zero, $zero
    lui $s3, 0x2AAA
    ori $s3, $s3, 0xAAAB
    ori $s0, $zero, 0x10
    sll $v0, $s7, 16
    sra $s2, $v0, 16
.L801D0B94:
    lw $t0, 0x38($sp)
    nop
    srav $v0, $t0, $s1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D0BD4
     mult $s1, $s3
    ori $a2, $zero, 0x90
    ori $a3, $zero, 0x20
    sra $v0, $s1, 31
    sw $s0, 0x10($sp)
    sw $s0, 0x14($sp)
    sw $s2, 0x18($sp)
    sw $zero, 0x1C($sp)
    mfhi $t1
    j .L801D0BF8
     sra $v1, $t1, 1
.L801D0BD4:
    ori $a2, $zero, 0x90
    ori $a3, $zero, 0x30
    sra $v0, $s1, 31
    sw $s0, 0x10($sp)
    sw $s0, 0x14($sp)
    sw $s2, 0x18($sp)
    sw $zero, 0x1C($sp)
    mfhi $t0
    sra $v1, $t0, 1
.L801D0BF8:
    subu $v1, $v1, $v0
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    subu $v0, $s1, $a1
    sll $a0, $v0, 4
    subu $a0, $a0, $v0
    addiu $a0, $a0, 0x18
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addu $a1, $a1, $v1
    addiu $a1, $a1, 0x73
    sll $a1, $a1, 16
    jal DrawMenuSpriteLow
     sra $a1, $a1, 16
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x18
    bne $v0, $zero, .L801D0B94
     addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
.L801D0C54:
    lw $ra, 0x7C($sp)
    lw $fp, 0x78($sp)
    lw $s7, 0x74($sp)
    lw $s6, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @table shopmenu 801D0000 D_801D0000
.section .rodata.D_801D0000, "a", @progbits
.globl D_801D0000
D_801D0000:
    .word .L801D076C
    .word .L801D07C4
    .word .L801D081C
    .word .L801D0874
    .word .L801D08CC
    .word .L801D0990
    .word .L801D0990
    .word .L801D0990
    .word .L801D0990
    .word .L801D0990
    .word .L801D0990
    .word .L801D0990
    .word .L801D0990
    .word .L801D0990
    .word .L801D0990
    .word .L801D0990
    .word .L801D0924
