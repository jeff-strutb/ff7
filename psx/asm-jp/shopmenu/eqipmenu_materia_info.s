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
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    sw $s3, 0x24($sp)
    addu $s3, $zero, $zero
    sw $s1, 0x1C($sp)
    ori $s1, $zero, 0x98
    sw $ra, 0x28($sp)
    sw $s0, 0x18($sp)
.L801D01FC:
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    nop
    addu $v0, $s3, $v0
    lh $a0, 0xA($v0)
    nop
    beq $a0, $zero, .L801D02CC
     nop
    jal ShopIsNegative
     nop
    beq $v0, $zero, .L801D0244
     ori $a0, $zero, 0xB4
    addu $a1, $s1, $zero
    ori $a2, $zero, 0xE1
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    j .L801D0258
     ori $s0, $zero, 0x2
.L801D0244:
    addu $a1, $s1, $zero
    ori $a2, $zero, 0xB3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    ori $s0, $zero, 0x6
.L801D0258:
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    nop
    addu $v0, $s3, $v0
    lh $a0, 0xA($v0)
    jal GetAbsoluteValue
     nop
    ori $a0, $zero, 0xBC
    addu $a1, $s1, $zero
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x2
    jal DrawNumberZerosLow
     sw $s0, 0x10($sp)
    ori $a0, $zero, 0x78
    addu $a1, $s1, $zero
    sll $v0, $s2, 4
    lui $a2, %hi(D_801D6134)
    addiu $a2, $a2, %lo(D_801D6134)
    addu $a2, $v0, $a2
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    slti $v0, $s2, 0x6
    bne $v0, $zero, .L801D02C8
     ori $a0, $zero, 0xCA
    addu $a1, $s1, $zero
    ori $a2, $zero, 0xD3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
.L801D02C8:
    addiu $s1, $s1, 0xB
.L801D02CC:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x8
    bne $v0, $zero, .L801D01FC
     addiu $s3, $s3, 0x2
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine shopmenu 801D0310 DrawShopMateriaDetailsLow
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
    beq $s5, $v0, .L801D0AB4
     sw $a2, 0x30($sp)
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0xB
    jal GetKernelText
     ori $a2, $zero, 0x8
    sll $v1, $s3, 2
    addu $v1, $v1, $s3
    sll $v1, $v1, 2
    lui $at, %hi(D_80072F44)
    addiu $at, $at, %lo(D_80072F44)
    addu $at, $at, $v1
    lbu $s0, 0x0($at)
    addu $v1, $v0, $zero
    slti $v0, $s0, 0x9
    beq $v0, $zero, .L801D03B4
     ori $a1, $zero, 0x76
    ori $a0, $zero, 0x26
    ori $a2, $zero, 0x6
    sll $v0, $s0, 1
    addu $v0, $v0, $v1
    lbu $a3, 0x1($v0)
    lbu $v0, 0x0($v0)
    sll $a3, $a3, 8
    jal DrawMenuLetterLow
     or $a3, $a3, $v0
.L801D03B4:
    jal GetMateriaName
     addu $a0, $s3, $zero
    ori $a0, $zero, 0x1E
    ori $a1, $zero, 0x64
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    jal GetMateriaColour
     addu $a0, $s3, $zero
    addu $s7, $v0, $zero
    ori $a0, $zero, 0x10
    ori $a1, $zero, 0x64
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
    beq $s3, $v0, .L801D0854
     ori $v0, $zero, 0x49
    beq $s3, $v0, .L801D0AB4
     ori $v0, $zero, 0x5A
    beq $s3, $v0, .L801D0854
     ori $v0, $zero, 0x2C
    beq $s3, $v0, .L801D0858
     ori $v0, $zero, 0x49
    lui $v1, %hi(shop_materia_info)
    lw $v1, %lo(shop_materia_info)($v1)
    nop
    lbu $v0, 0x1($v1)
    nop
    blez $v0, .L801D04C0
     addu $s1, $zero, $zero
    ori $s2, $zero, 0x10
    addu $s4, $s0, $zero
    lui $s0, 0x7C
.L801D0458:
    lbu $v0, 0x0($v1)
    nop
    slt $v0, $s1, $v0
    beq $v0, $zero, .L801D047C
     sra $a0, $s0, 16
    ori $a1, $zero, 0x63
    ori $a2, $zero, 0x90
    j .L801D0488
     ori $a3, $zero, 0x20
.L801D047C:
    ori $a1, $zero, 0x63
    ori $a2, $zero, 0x90
    ori $a3, $zero, 0x30
.L801D0488:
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
    bne $v0, $zero, .L801D0458
     nop
.L801D04C0:
    ori $a0, $zero, 0x96
    ori $a1, $zero, 0x7E
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    ori $s1, $zero, 0x7
    sw $s1, 0x10($sp)
    lw $a2, 0x4($v0)
    jal DrawNumberLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x3C
    ori $a1, $zero, 0x7E
    lui $s0, %hi(D_801D6074)
    addiu $s0, $s0, %lo(D_801D6074)
    addu $a2, $s0, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    srl $a2, $s5, 8
    beq $a2, $v0, .L801D052C
     ori $a0, $zero, 0x8F
    sw $s1, 0x10($sp)
    ori $a1, $zero, 0x72
    jal DrawNumberLow
     ori $a3, $zero, 0x8
    j .L801D0544
     ori $a0, $zero, 0x7C
.L801D052C:
    ori $a0, $zero, 0x96
    ori $a1, $zero, 0x72
    addiu $a2, $s0, 0x10
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x7C
.L801D0544:
    ori $a1, $zero, 0x72
    lui $s0, %hi(D_801D6064)
    addiu $s0, $s0, %lo(D_801D6064)
    addu $a2, $s0, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x8C
    addiu $a2, $s0, -0x50
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x70
    ori $a1, $zero, 0x8C
    addiu $a2, $s0, -0x40
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    lui $v1, %hi(materia_effect_kind)
    lbu $v1, %lo(materia_effect_kind)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D064C
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L801D05C4
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D05E0
     addu $s1, $zero, $zero
    j .L801D06F0
     sltiu $v0, $s3, 0x11
.L801D05C4:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L801D0680
     ori $v0, $zero, 0x13
    beq $v1, $v0, .L801D0684
     addu $s1, $zero, $zero
    j .L801D06F0
     sltiu $v0, $s3, 0x11
.L801D05E0:
    ori $s0, $zero, 0x98
.L801D05E4:
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    sll $v1, $s1, 1
    addu $v1, $v0, $v1
    lbu $a1, 0x1A($v1)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D0634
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
.L801D0634:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x5
    beq $v0, $zero, .L801D0844
     nop
    j .L801D05E4
     nop
.L801D064C:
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
    j .L801D0844
     nop
.L801D0680:
    addu $s1, $zero, $zero
.L801D0684:
    ori $s0, $zero, 0x98
.L801D0688:
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    sll $v1, $s1, 1
    addu $v1, $v0, $v1
    lbu $a1, 0x1A($v1)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D06D8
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
.L801D06D8:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x5
    beq $v0, $zero, .L801D0844
     nop
    j .L801D0688
     nop
.L801D06F0:
    beq $v0, $zero, .L801D0814
     sll $v0, $s3, 2
    lui $at, %hi(D_801D0000)
    addiu $at, $at, %lo(D_801D0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D0714:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D61C4)
    addiu $a2, $a2, %lo(D_801D61C4)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    j .L801D07D0
     ori $a0, $zero, 0x3C
.L801D0734:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D61B4)
    addiu $a2, $a2, %lo(D_801D61B4)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    j .L801D07D0
     ori $a0, $zero, 0x3C
.L801D0754:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D60E4)
    addiu $a2, $a2, %lo(D_801D60E4)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    j .L801D07D0
     ori $a0, $zero, 0x34
.L801D0774:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D6104)
    addiu $a2, $a2, %lo(D_801D6104)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    j .L801D07D0
     ori $a0, $zero, 0x34
.L801D0794:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D6114)
    addiu $a2, $a2, %lo(D_801D6114)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    j .L801D07D0
     ori $a0, $zero, 0x24
.L801D07B4:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D60F4)
    addiu $a2, $a2, %lo(D_801D60F4)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x2C
.L801D07D0:
    ori $a1, $zero, 0x98
    lui $v0, %hi(shop_materia_info)
    lw $v0, %lo(shop_materia_info)($v0)
    ori $a3, $zero, 0x3
    lbu $a2, 0x1B($v0)
    ori $v0, $zero, 0x6
    jal DrawNumberLow
     sw $v0, 0x10($sp)
    j .L801D0834
     addu $a0, $zero, $zero
.L801D07F8:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    sll $v0, $s3, 4
    lui $a2, %hi(D_801D6184)
    addiu $a2, $a2, %lo(D_801D6184)
    j .L801D0828
     addu $a2, $v0, $a2
.L801D0814:
    jal GetMateriaName
     addu $a0, $s3, $zero
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    addu $a2, $v0, $zero
.L801D0828:
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    addu $a0, $zero, $zero
.L801D0834:
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
.L801D0844:
    jal DrawShopMateriaBonusesLow
     nop
    j .L801D0AB4
     nop
.L801D0854:
    ori $v0, $zero, 0x49
.L801D0858:
    beq $s3, $v0, .L801D0AB4
     slti $v0, $s3, 0x4A
    beq $v0, $zero, .L801D0AB4
     ori $v0, $zero, 0x2C
    bne $s3, $v0, .L801D0AB4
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
.L801D08DC:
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
.L801D0910:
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
    beq $v0, $zero, .L801D0970
     ori $a0, $zero, 0x2
    jal GetKernelText
     ori $a2, $zero, 0x8
    beq $s0, $zero, .L801D0960
     ori $a0, $zero, 0x1D
    ori $a0, $zero, 0x7A
.L801D0960:
    subu $a1, $s5, $s3
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
.L801D0970:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L801D0910
     addu $a0, $s6, $s0
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x7
    bne $v0, $zero, .L801D08DC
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
.L801D09F4:
    lw $t0, 0x38($sp)
    nop
    srav $v0, $t0, $s1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D0A34
     mult $s1, $s3
    ori $a2, $zero, 0x90
    ori $a3, $zero, 0x20
    sra $v0, $s1, 31
    sw $s0, 0x10($sp)
    sw $s0, 0x14($sp)
    sw $s2, 0x18($sp)
    sw $zero, 0x1C($sp)
    mfhi $t1
    j .L801D0A58
     sra $v1, $t1, 1
.L801D0A34:
    ori $a2, $zero, 0x90
    ori $a3, $zero, 0x30
    sra $v0, $s1, 31
    sw $s0, 0x10($sp)
    sw $s0, 0x14($sp)
    sw $s2, 0x18($sp)
    sw $zero, 0x1C($sp)
    mfhi $t0
    sra $v1, $t0, 1
.L801D0A58:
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
    bne $v0, $zero, .L801D09F4
     addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
.L801D0AB4:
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
    .word .L801D0714
    .word .L801D0734
    .word .L801D0754
    .word .L801D0774
    .word .L801D0794
    .word .L801D07F8
    .word .L801D07F8
    .word .L801D07F8
    .word .L801D07F8
    .word .L801D07F8
    .word .L801D07F8
    .word .L801D07F8
    .word .L801D07F8
    .word .L801D07F8
    .word .L801D07F8
    .word .L801D07F8
    .word .L801D07B4
