# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine eqipmenu 801D5084 MateriaExchangeSets
# WHAT IT DOES: Changes the materia of two weapons or two armors over.
# HOW: Only where both have a slot. The others stay.
# Entry: the slots of both, the materia of both. Exit: nothing.
.section .text.MateriaExchangeSets, "ax", @progbits
.globl MateriaExchangeSets
MateriaExchangeSets:
    addu $t0, $zero, $zero
.L801D5088:
    lbu $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801D50B8
     nop
    lbu $v0, 0x0($a1)
    nop
    beq $v0, $zero, .L801D50B8
     nop
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a2)
    sw $v0, 0x0($a2)
    sw $v1, 0x0($a3)
.L801D50B8:
    addiu $a3, $a3, 0x4
    addiu $a2, $a2, 0x4
    addiu $a1, $a1, 0x1
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x8
    bne $v0, $zero, .L801D5088
     addiu $a0, $a0, 0x1
    jr $ra
     nop

# @routine eqipmenu 801D50DC OpenMateriaExchange
# WHAT IT DOES: Opens Exchange: lists the characters there are and sets its three cursors.
# HOW: One bit of the saved game stands for each character. The rest of the list is 255.
# Entry: nothing. Exit: exchange_characters the characters, exchange_character_count how many.
.section .text.OpenMateriaExchange, "ax", @progbits
.globl OpenMateriaExchange
OpenMateriaExchange:
    addiu $sp, $sp, -0x48
    ori $a0, $zero, 0xFF
    ori $v1, $zero, 0x8
    lui $v0, %hi(D_801DF4FC)
    addiu $v0, $v0, %lo(D_801DF4FC)
    sw $ra, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
.L801D50FC:
    sb $a0, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801D50FC
     addiu $v0, $v0, -0x1
    addu $v1, $zero, $zero
    addu $t0, $zero, $zero
    lui $a1, %hi(available_characters)
    addiu $a1, $a1, %lo(available_characters)
    lui $a0, %hi(exchange_characters)
    addiu $a0, $a0, %lo(exchange_characters)
.L801D5124:
    lhu $v0, 0x0($a1)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D5148
     nop
    sb $v1, 0x0($a0)
    addiu $a0, $a0, 0x1
    addiu $t0, $t0, 0x1
.L801D5148:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x9
    bne $v0, $zero, .L801D5124
     addu $a2, $zero, $zero
    lui $s0, %hi(D_801DF45E)
    addiu $s0, $s0, %lo(D_801DF45E)
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0xA
    ori $s1, $zero, 0x1
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0xC8
    lui $at, %hi(exchange_character_count)
    sb $t0, %lo(exchange_character_count)($at)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addiu $a0, $s0, 0x12
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x8
    ori $v1, $zero, 0x2
    ori $v0, $zero, 0x8
    sw $v1, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $v1, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addiu $a0, $s0, 0x24
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x3
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    lw $ra, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine eqipmenu 801D5248 DrawExchangeMateriaTitleLow
# WHAT IT DOES: Draws one materia in the upper window of Exchange: ball, name and stars.
# HOW: The kernel works the materia out for its level. Master materia and Enemy Skill have no stars here.
# Entry: the place and the materia. Exit: its colour.
.section .text.DrawExchangeMateriaTitleLow, "ax", @progbits
.globl DrawExchangeMateriaTitleLow
DrawExchangeMateriaTitleLow:
    addiu $sp, $sp, -0x48
    sw $s1, 0x34($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x30($sp)
    addu $s0, $a1, $zero
    sw $s2, 0x38($sp)
    addu $s2, $a2, $zero
    sw $s3, 0x3C($sp)
    andi $s3, $s2, 0xFF
    addu $a0, $s3, $zero
    sw $ra, 0x44($sp)
    jal GetMateriaName
     sw $s4, 0x40($sp)
    addiu $a0, $s1, 0x10
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    jal GetMateriaColour
     addu $a0, $s3, $zero
    sll $s1, $s1, 16
    sra $a0, $s1, 16
    addiu $s0, $s0, -0x1
    sll $s0, $s0, 16
    sra $a1, $s0, 16
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x20
    ori $v1, $zero, 0x10
    addu $s4, $v0, $zero
    sll $v0, $s4, 16
    sra $s0, $v0, 16
    sw $v1, 0x10($sp)
    sw $v1, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    jal ApplyMateria
     addu $a0, $s2, $zero
    ori $v0, $zero, 0x30
    beq $s3, $v0, .L801D53A8
     ori $v0, $zero, 0x49
    beq $s3, $v0, .L801D53A8
     ori $v0, $zero, 0x5A
    beq $s3, $v0, .L801D53A8
     ori $v0, $zero, 0x2C
    beq $s3, $v0, .L801D53A8
     nop
    lui $v1, %hi(materia_shown_info)
    lw $v1, %lo(materia_shown_info)($v1)
    nop
    lbu $v0, 0x1($v1)
    nop
    blez $v0, .L801D53A8
     addu $s1, $zero, $zero
    ori $s2, $zero, 0x10
    addu $s3, $s0, $zero
    lui $s0, 0xAA
.L801D5340:
    lbu $v0, 0x0($v1)
    nop
    slt $v0, $s1, $v0
    beq $v0, $zero, .L801D5364
     sra $a0, $s0, 16
    ori $a1, $zero, 0xB
    ori $a2, $zero, 0x90
    j .L801D5370
     ori $a3, $zero, 0x20
.L801D5364:
    ori $a1, $zero, 0xB
    ori $a2, $zero, 0x90
    ori $a3, $zero, 0x30
.L801D5370:
    sw $s2, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s3, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    lui $v0, 0xF
    lui $v1, %hi(materia_shown_info)
    lw $v1, %lo(materia_shown_info)($v1)
    addu $s0, $s0, $v0
    lbu $v0, 0x1($v1)
    addiu $s1, $s1, 0x1
    slt $v0, $s1, $v0
    bne $v0, $zero, .L801D5340
     nop
.L801D53A8:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x20
    ori $v0, $zero, 0xFF
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    sh $v0, 0x24($sp)
    jal DrawModeAdd
     sh $v0, 0x26($sp)
    addu $v0, $s4, $zero
    lw $ra, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine eqipmenu 801D53F8 DrawMateriaExchangeLow
# WHAT IT DOES: Draws the picture of Exchange.
# HOW: Four characters at a time, five while the list slides. What is held keeps a blinking hand, if its
#      character is not above the first one seen.
# Entry: the number of the picture. Exit: nothing.
.section .text.DrawMateriaExchangeLow, "ax", @progbits
.globl DrawMateriaExchangeLow
DrawMateriaExchangeLow:
    addiu $sp, $sp, -0x60
    lui $a1, %hi(exchange_first)
    lw $a1, %lo(exchange_first)($a1)
    lui $v0, %hi(exchange_row)
    lw $v0, %lo(exchange_row)($v0)
    lui $v1, %hi(exchange_character_count)
    lbu $v1, %lo(exchange_character_count)($v1)
    addu $a2, $a0, $zero
    sw $ra, 0x58($sp)
    sw $s7, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    addu $v0, $a1, $v0
    addiu $s7, $v1, -0x4
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    lui $v1, %hi(character_records)
    addiu $v1, $v1, %lo(character_records)
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(exchange_holds)
    lw $a0, %lo(exchange_holds)($a0)
    nop
    beq $a0, $zero, .L801D5574
     addu $s1, $v0, $v1
    lui $v1, %hi(exchange_held_part)
    lw $v1, %lo(exchange_held_part)($v1)
    nop
    beq $v1, $zero, .L801D54A0
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D550C
     andi $v0, $a2, 0x2
    j .L801D5578
     ori $v0, $zero, 0x1
.L801D54A0:
    andi $v0, $a2, 0x2
    beq $v0, $zero, .L801D5578
     ori $v0, $zero, 0x1
    lui $v0, %hi(exchange_held_character)
    lw $v0, %lo(exchange_held_character)($v0)
    nop
    subu $a1, $v0, $a1
    bltz $a1, .L801D5574
     nop
    lui $a0, %hi(exchange_held_column)
    lw $a0, %lo(exchange_held_column)($a0)
    lui $v0, %hi(exchange_held_row)
    lw $v0, %lo(exchange_held_row)($v0)
    lui $a2, %hi(exchange_slide_step)
    lw $a2, %lo(exchange_slide_step)($a2)
    sll $a0, $a0, 4
    addiu $a0, $a0, 0x29
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 1
    j .L801D5560
     addiu $v0, $v0, 0x44
.L801D550C:
    beq $v0, $zero, .L801D5578
     ori $v0, $zero, 0x1
    lui $v0, %hi(exchange_held_character)
    lw $v0, %lo(exchange_held_character)($v0)
    nop
    subu $a1, $v0, $a1
    bltz $a1, .L801D5574
     ori $a0, $zero, 0x7
    lui $v0, %hi(exchange_held_row)
    lw $v0, %lo(exchange_held_row)($v0)
    lui $a2, %hi(exchange_slide_step)
    lw $a2, %lo(exchange_slide_step)($a2)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 1
    addiu $v0, $v0, 0x38
.L801D5560:
    addu $v1, $v1, $v0
    sll $a1, $a2, 2
    addu $a1, $a1, $a2
    jal DrawWindowHand
     addu $a1, $v1, $a1
.L801D5574:
    ori $v0, $zero, 0x1
.L801D5578:
    lui $v1, %hi(exchange_part)
    lw $v1, %lo(exchange_part)($v1)
    ori $s2, $zero, 0x1
    lui $at, %hi(materia_info_only)
    sb $v0, %lo(materia_info_only)($at)
    beq $v1, $s2, .L801D56EC
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D55AC
     nop
    beq $v1, $zero, .L801D55C0
     nop
    j .L801D57E0
     nop
.L801D55AC:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D57A0
     ori $a0, $zero, 0x9
    j .L801D57E0
     nop
.L801D55C0:
    lui $s0, %hi(D_801DF47A)
    addiu $s0, $s0, %lo(D_801DF47A)
    lb $a0, 0x0($s0)
    lui $v0, %hi(D_801DF47B)
    lb $v0, %lo(D_801DF47B)($v0)
    sll $a0, $a0, 4
    addiu $a0, $a0, 0x2B
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $v0, %hi(exchange_row)
    lw $v0, %lo(exchange_row)($v0)
    sll $v1, $v1, 2
    sll $a1, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 1
    addiu $a1, $a1, 0x46
    jal DrawWindowHand
     addu $a1, $v1, $a1
    jal MarkMenuPart
     ori $a0, $zero, 0x80
    lui $v0, %hi(D_801DF47B)
    lb $v0, %lo(D_801DF47B)($v0)
    nop
    beq $v0, $zero, .L801D563C
     nop
    beq $v0, $s2, .L801D5694
     nop
    j .L801D57E0
     nop
.L801D563C:
    lb $v0, 0x0($s0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lw $a1, 0x40($v0)
    addiu $v0, $zero, -0x1
    beq $a1, $v0, .L801D57E0
     ori $a0, $zero, 0x1
    jal GetMateriaHelpText
     andi $a1, $a1, 0xFF
    ori $a0, $zero, 0x10
    ori $a1, $zero, 0x23
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lb $v0, 0x0($s0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lw $a2, 0x40($v0)
    j .L801D5790
     ori $a0, $zero, 0x10
.L801D5694:
    lb $v0, 0x0($s0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lw $a1, 0x60($v0)
    addiu $v0, $zero, -0x1
    beq $a1, $v0, .L801D57E0
     ori $a0, $zero, 0x1
    jal GetMateriaHelpText
     andi $a1, $a1, 0xFF
    ori $a0, $zero, 0x10
    ori $a1, $zero, 0x23
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lb $v0, 0x0($s0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lw $a2, 0x60($v0)
    j .L801D5790
     ori $a0, $zero, 0x10
.L801D56EC:
    lui $s1, %hi(D_801DF469)
    addiu $s1, $s1, %lo(D_801DF469)
    lui $a0, %hi(D_801D86B8)
    lh $a0, %lo(D_801D86B8)($a0)
    lb $a1, 0x0($s1)
    lui $v0, %hi(D_801D86BA)
    lh $v0, %lo(D_801D86BA)($v0)
    addiu $a0, $a0, -0xB
    sll $a1, $a1, 4
    addiu $a1, $a1, 0x8
    jal DrawWindowHand
     addu $a1, $v0, $a1
    lb $v0, 0x0($s1)
    lui $v1, %hi(D_801DF460)
    lh $v1, %lo(D_801DF460)($v1)
    lui $s0, %hi(D_8009C4B0)
    addiu $s0, $s0, %lo(D_8009C4B0)
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C4B0)
    addiu $at, $at, %lo(D_8009C4B0)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    addiu $v0, $zero, -0x1
    beq $a1, $v0, .L801D57E0
     ori $a0, $zero, 0x1
    jal GetMateriaHelpText
     andi $a1, $a1, 0xFF
    ori $a0, $zero, 0x10
    ori $a1, $zero, 0x23
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lb $v0, 0x0($s1)
    lui $v1, %hi(D_801DF460)
    lh $v1, %lo(D_801DF460)($v1)
    ori $a0, $zero, 0x10
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $a2, 0x0($v0)
.L801D5790:
    jal DrawExchangeMateriaTitleLow
     ori $a1, $zero, 0xB
    j .L801D57E0
     nop
.L801D57A0:
    lui $v0, %hi(D_801DF48D)
    lb $v0, %lo(D_801DF48D)($v0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $v0, %hi(exchange_row)
    lw $v0, %lo(exchange_row)($v0)
    sll $v1, $v1, 2
    sll $a1, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 1
    addiu $a1, $a1, 0x3A
    jal DrawWindowHand
     addu $a1, $v1, $a1
.L801D57E0:
    jal DrawExchangeStockListLow
     ori $s4, $zero, 0x5
    lui $s0, %hi(D_801D86A8)
    addiu $s0, $s0, %lo(D_801D86A8)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    jal DrawMenuWindowLow
     addiu $a0, $s0, 0x8
    jal DrawMenuWindowLow
     addiu $a0, $s0, 0x10
    lui $v0, %hi(exchange_slide_way)
    lw $v0, %lo(exchange_slide_way)($v0)
    nop
    bne $v0, $zero, .L801D5820
     addiu $a1, $sp, 0x20
    ori $s4, $zero, 0x4
.L801D5820:
    addu $s2, $zero, $zero
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    ori $v0, $zero, 0x5
    sh $v0, 0x22($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x24($sp)
    ori $v0, $zero, 0xDB
    sh $v0, 0x26($sp)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    sh $zero, 0x20($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    beq $s4, $zero, .L801D5A1C
     addiu $a1, $sp, 0x20
    ori $s5, $zero, 0xFF
    lui $s6, %hi(materia_menu_texts)
    addiu $s6, $s6, %lo(materia_menu_texts)
    addu $s3, $zero, $zero
.L801D5884:
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    lui $v1, %hi(exchange_slide_step)
    lw $v1, %lo(exchange_slide_step)($v1)
    addu $s1, $v0, $s2
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    addiu $v0, $v0, 0x35
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $s1
    lbu $v1, 0x0($at)
    nop
    beq $v1, $s5, .L801D59E4
     addu $s0, $s3, $v0
    ori $a0, $zero, 0x43
    addiu $a1, $s0, 0xF
    sll $a3, $v1, 5
    addu $a3, $a3, $v1
    lui $v0, %hi(materia_menu_records)
    lw $v0, %lo(materia_menu_records)($v0)
    sll $a3, $a3, 2
    addu $a3, $a3, $v0
    lbu $v0, 0x1C($a3)
    addiu $a3, $a3, 0x40
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(D_80073724)
    addiu $v0, $v0, %lo(D_80073724)
    jal DrawMateriaSlotsLow
     addu $a2, $a2, $v0
    ori $a0, $zero, 0x43
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    addiu $a1, $s0, 0x1B
    sll $a3, $v0, 5
    addu $a3, $a3, $v0
    lui $v0, %hi(materia_menu_records)
    lw $v0, %lo(materia_menu_records)($v0)
    sll $a3, $a3, 2
    addu $a3, $a3, $v0
    lbu $v0, 0x1D($a3)
    addiu $a3, $a3, 0x60
    sll $a2, $v0, 3
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(D_80071CB5)
    addiu $v0, $v0, %lo(D_80071CB5)
    jal DrawMateriaSlotsLow
     addu $a2, $a2, $v0
    ori $a0, $zero, 0x21
    addiu $a1, $s0, 0x12
    addu $a2, $s6, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x21
    addiu $a1, $s0, 0x1E
    addiu $a2, $s6, 0x10
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x20
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    sh $s5, 0x24($sp)
    jal DrawModeAdd
     sh $s5, 0x26($sp)
    ori $a0, $zero, 0x21
    addiu $a1, $s0, 0x4
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    ori $a3, $zero, 0x7
    sll $a2, $v0, 5
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(D_8009BD98)
    addiu $v0, $v0, %lo(D_8009BD98)
    jal DrawMenuTextLow
     addu $a2, $a2, $v0
.L801D59E4:
    ori $v0, $zero, 0x2A
    sw $v0, 0x10($sp)
    addiu $a0, $sp, 0x18
    addu $a1, $zero, $zero
    addu $a2, $s0, $zero
    jal SetMenuRect
     ori $a3, $zero, 0xCD
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x18
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $s4
    bne $v0, $zero, .L801D5884
     addiu $s3, $s3, 0x2A
    addiu $a1, $sp, 0x20
.L801D5A1C:
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    ori $v0, $zero, 0x35
    sh $v0, 0x22($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x24($sp)
    ori $v0, $zero, 0xA8
    sh $v0, 0x26($sp)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    sh $zero, 0x20($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    blez $s7, .L801D5AD8
     ori $v0, $zero, 0x4
    lui $a0, %hi(materia_scroll_bar)
    addiu $a0, $a0, %lo(materia_scroll_bar)
    lui $a1, %hi(exchange_character_count)
    lbu $a1, %lo(exchange_character_count)($a1)
    lui $a2, %hi(exchange_first)
    lw $a2, %lo(exchange_first)($a2)
    sh $v0, 0x0($a0)
    lui $v1, %hi(D_801D86C0)
    lhu $v1, %lo(D_801D86C0)($v1)
    ori $v0, $zero, 0x38
    lui $at, %hi(D_801DF4D8)
    sh $v0, %lo(D_801DF4D8)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(D_801DF4DA)
    sh $v0, %lo(D_801DF4DA)($at)
    ori $v0, $zero, 0xA2
    lui $at, %hi(D_801DF4DC)
    sh $v0, %lo(D_801DF4DC)($at)
    addiu $v1, $v1, 0x6
    lui $at, %hi(D_801DF4D2)
    sh $a1, %lo(D_801DF4D2)($at)
    lui $at, %hi(D_801DF4D4)
    sh $a2, %lo(D_801DF4D4)($at)
    lui $at, %hi(D_801DF4D6)
    sh $v1, %lo(D_801DF4D6)($at)
    jal DrawScrollBarLow
     nop
.L801D5AD8:
    lui $a0, %hi(D_801D86C0)
    addiu $a0, $a0, %lo(D_801D86C0)
    jal DrawMenuWindowLow
     nop
    lw $ra, 0x58($sp)
    lw $s7, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine eqipmenu 801D5B18 RunMateriaExchange
# WHAT IT DOES: Does what the buttons ask in Exchange.
# HOW: Circle takes hold of a slot, or of a whole weapon, armor or both, and a second circle changes it over
#      with what is under the cursor. Triangle puts one materia into the stock. The cursor goes from part
#      to part at their borders, and the list of characters slides at its ends. Triangle on an armor looks
#      at the slot of the first cursor of the menu, not at that of Exchange, a fault of the original.
# Entry: nothing. Exit: no result, though it is declared with one.
.section .text.RunMateriaExchange, "ax", @progbits
.globl RunMateriaExchange
RunMateriaExchange:
    lui $v1, %hi(exchange_character_count)
    lbu $v1, %lo(exchange_character_count)($v1)
    addiu $sp, $sp, -0x48
    sw $s2, 0x30($sp)
    ori $s2, $zero, 0x3
    sw $ra, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s1, 0x2C($sp)
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L801D5B50
     sw $s0, 0x28($sp)
    addiu $s2, $v1, -0x1
.L801D5B50:
    lui $a0, %hi(exchange_slide_way)
    lw $a0, %lo(exchange_slide_way)($a0)
    nop
    bne $a0, $zero, .L801D6ABC
     addiu $s5, $v1, -0x4
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D5BE0
     andi $v0, $v1, 0x10
    lui $v0, %hi(exchange_holds)
    lw $v0, %lo(exchange_holds)($v0)
    nop
    bne $v0, $zero, .L801D6270
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x4
    addu $s0, $zero, $zero
    ori $v0, $zero, 0x8
    lui $at, %hi(exchange_is_open)
    sw $zero, %lo(exchange_is_open)($at)
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
.L801D5BB0:
    jal ComputeMemberStats
     addu $a0, $s0, $zero
    jal UpdateCharacterStats
     andi $a0, $s0, 0xFF
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D5BB0
     nop
    jal UpdatePartyWideBonuses
     nop
    j .L801D6B4C
     nop
.L801D5BE0:
    beq $v0, $zero, .L801D5DB0
     nop
    lui $v0, %hi(exchange_part)
    lw $v0, %lo(exchange_part)($v0)
    nop
    bne $v0, $zero, .L801D5DB0
     nop
    lui $v1, %hi(D_801DF47B)
    lb $v1, %lo(D_801DF47B)($v1)
    nop
    beq $v1, $zero, .L801D5C20
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D5CE4
     nop
    j .L801D6B4C
     nop
.L801D5C20:
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    lui $v1, %hi(exchange_row)
    lw $v1, %lo(exchange_row)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sll $a0, $v0, 5
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $at, %hi(D_8009BDA4)
    addiu $at, $at, %lo(D_8009BDA4)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_80073724)
    addiu $v1, $v1, %lo(D_80073724)
    addu $a1, $v0, $v1
    lui $v1, %hi(D_8009BDC8)
    addiu $v1, $v1, %lo(D_8009BDC8)
    lui $v0, %hi(D_801DF47A)
    lb $v0, %lo(D_801DF47A)($v0)
    addu $a0, $a0, $v1
    sll $v1, $v0, 2
    addu $v0, $a1, $v0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L801D6460
     addu $s1, $a0, $v1
    lw $a0, 0x0($s1)
    addiu $s2, $zero, -0x1
    beq $a0, $s2, .L801D6460
     nop
    jal AddMateria
     nop
    addu $s0, $v0, $zero
    beq $s0, $s2, .L801D5DA0
     nop
    j .L801D6460
     nop
.L801D5CE4:
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    lui $v1, %hi(exchange_row)
    lw $v1, %lo(exchange_row)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sll $a0, $v0, 5
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $at, %hi(D_8009BDA5)
    addiu $at, $at, %lo(D_8009BDA5)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_80071CB5)
    addiu $v1, $v1, %lo(D_80071CB5)
    addu $a1, $v0, $v1
    lui $v0, %hi(D_8009BDE8)
    addiu $v0, $v0, %lo(D_8009BDE8)
    addu $a0, $a0, $v0
    lui $v1, %hi(D_801DF47A)
    lb $v1, %lo(D_801DF47A)($v1)
    lui $v0, %hi(D_801DF3B4)
    lb $v0, %lo(D_801DF3B4)($v0)
    sll $v1, $v1, 2
    addu $v0, $a1, $v0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L801D6460
     addu $s1, $a0, $v1
    lw $a0, 0x0($s1)
    addiu $s2, $zero, -0x1
    beq $a0, $s2, .L801D6460
     nop
    jal AddMateria
     nop
    addu $s0, $v0, $zero
    bne $s0, $s2, .L801D6460
     nop
.L801D5DA0:
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1BF
    j .L801D6B4C
     sw $s0, 0x0($s1)
.L801D5DB0:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D6658
     ori $s4, $zero, 0x1
    lui $v0, %hi(exchange_holds)
    lw $v0, %lo(exchange_holds)($v0)
    nop
    bne $v0, $zero, .L801D5FA0
     nop
    lui $v1, %hi(exchange_part)
    lw $v1, %lo(exchange_part)($v1)
    nop
    lui $at, %hi(exchange_held_part)
    sw $v1, %lo(exchange_held_part)($at)
    beq $v1, $zero, .L801D5E08
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D5F58
     nop
    j .L801D6B4C
     nop
.L801D5E08:
    lui $v0, %hi(D_801DF47B)
    lb $v0, %lo(D_801DF47B)($v0)
    nop
    bne $v0, $zero, .L801D5E88
     nop
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    lui $v1, %hi(exchange_row)
    lw $v1, %lo(exchange_row)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA4)
    addiu $at, $at, %lo(D_8009BDA4)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $v1, %hi(D_80073724)
    addiu $v1, $v1, %lo(D_80073724)
    j .L801D5EE8
     sll $v0, $v0, 2
.L801D5E88:
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    lui $v1, %hi(exchange_row)
    lw $v1, %lo(exchange_row)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA5)
    addiu $at, $at, %lo(D_8009BDA5)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_80071CB5)
    addiu $v1, $v1, %lo(D_80071CB5)
.L801D5EE8:
    addu $a1, $v0, $v1
    lui $v1, %hi(D_801DF47A)
    lb $v1, %lo(D_801DF47A)($v1)
    nop
    addu $v0, $a1, $v1
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L801D6460
     ori $v0, $zero, 0x1
    lui $a2, %hi(D_801DF47B)
    lb $a2, %lo(D_801DF47B)($a2)
    lui $at, %hi(exchange_held_column)
    sw $v1, %lo(exchange_held_column)($at)
    lui $v1, %hi(exchange_first)
    lw $v1, %lo(exchange_first)($v1)
    lui $a1, %hi(exchange_row)
    lw $a1, %lo(exchange_row)($a1)
    lui $at, %hi(exchange_holds)
    sw $v0, %lo(exchange_holds)($at)
    addu $v1, $v1, $a1
    lui $at, %hi(exchange_held_row)
    sw $a2, %lo(exchange_held_row)($at)
    lui $at, %hi(exchange_held_character)
    sw $v1, %lo(exchange_held_character)($at)
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    j .L801D6B4C
     nop
.L801D5F58:
    lui $a1, %hi(D_801DF48D)
    lb $a1, %lo(D_801DF48D)($a1)
    lui $v1, %hi(exchange_first)
    lw $v1, %lo(exchange_first)($v1)
    lui $a0, %hi(exchange_row)
    lw $a0, %lo(exchange_row)($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(exchange_held_column)
    sw $zero, %lo(exchange_held_column)($at)
    lui $at, %hi(exchange_holds)
    sw $v0, %lo(exchange_holds)($at)
    addu $v1, $v1, $a0
    lui $at, %hi(exchange_held_row)
    sw $a1, %lo(exchange_held_row)($at)
    lui $at, %hi(exchange_held_character)
    sw $v1, %lo(exchange_held_character)($at)
    j .L801D6B4C
     nop
.L801D5FA0:
    lui $v1, %hi(exchange_held_part)
    lw $v1, %lo(exchange_held_part)($v1)
    nop
    beq $v1, $zero, .L801D5FC4
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D629C
     nop
    j .L801D6B4C
     nop
.L801D5FC4:
    lui $v0, %hi(exchange_part)
    lw $v0, %lo(exchange_part)($v0)
    nop
    bne $v0, $zero, .L801D60DC
     nop
    lui $v0, %hi(D_801DF47B)
    lb $v0, %lo(D_801DF47B)($v0)
    nop
    bne $v0, $zero, .L801D6058
     nop
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    lui $v1, %hi(exchange_row)
    lw $v1, %lo(exchange_row)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA4)
    addiu $at, $at, %lo(D_8009BDA4)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $v1, %hi(D_80073724)
    addiu $v1, $v1, %lo(D_80073724)
    j .L801D60B8
     sll $v0, $v0, 2
.L801D6058:
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    lui $v1, %hi(exchange_row)
    lw $v1, %lo(exchange_row)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA5)
    addiu $at, $at, %lo(D_8009BDA5)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_80071CB5)
    addiu $v1, $v1, %lo(D_80071CB5)
.L801D60B8:
    addu $a1, $v0, $v1
    lui $v0, %hi(D_801DF47A)
    lb $v0, %lo(D_801DF47A)($v0)
    nop
    addu $v0, $a1, $v0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L801D6460
     nop
.L801D60DC:
    lui $v0, %hi(exchange_held_row)
    lw $v0, %lo(exchange_held_row)($v0)
    nop
    bne $v0, $zero, .L801D611C
     nop
    lui $v0, %hi(exchange_held_character)
    lw $v0, %lo(exchange_held_character)($v0)
    nop
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $a0, %hi(D_8009BDC8)
    addiu $a0, $a0, %lo(D_8009BDC8)
    j .L801D6144
     sll $v0, $v1, 5
.L801D611C:
    lui $v0, %hi(exchange_held_character)
    lw $v0, %lo(exchange_held_character)($v0)
    nop
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $a0, %hi(D_8009BDE8)
    addiu $a0, $a0, %lo(D_8009BDE8)
    sll $v0, $v1, 5
.L801D6144:
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(exchange_held_column)
    lw $v1, %lo(exchange_held_column)($v1)
    addu $v0, $v0, $a0
    sll $v1, $v1, 2
    addu $s1, $v0, $v1
    lui $v1, %hi(exchange_part)
    lw $v1, %lo(exchange_part)($v1)
    nop
    beq $v1, $zero, .L801D6184
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D6238
     nop
    j .L801D6260
     nop
.L801D6184:
    lui $v0, %hi(D_801DF47B)
    lb $v0, %lo(D_801DF47B)($v0)
    nop
    bne $v0, $zero, .L801D61E8
     nop
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    lui $v1, %hi(exchange_row)
    lw $v1, %lo(exchange_row)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $a0, %hi(D_8009BDC8)
    addiu $a0, $a0, %lo(D_8009BDC8)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_801DF47A)
    lb $v1, %lo(D_801DF47A)($v1)
    addu $v0, $v0, $a0
    j .L801D625C
     sll $v1, $v1, 2
.L801D61E8:
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    lui $v1, %hi(exchange_row)
    lw $v1, %lo(exchange_row)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $a0, %hi(D_8009BDE8)
    addiu $a0, $a0, %lo(D_8009BDE8)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_801DF47A)
    lb $v1, %lo(D_801DF47A)($v1)
    addu $v0, $v0, $a0
    j .L801D625C
     sll $v1, $v1, 2
.L801D6238:
    lui $v0, %hi(D_801DF469)
    lb $v0, %lo(D_801DF469)($v0)
    lui $v1, %hi(D_801DF460)
    lh $v1, %lo(D_801DF460)($v1)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_8009C4B0)
    addiu $v1, $v1, %lo(D_8009C4B0)
.L801D625C:
    addu $a3, $v0, $v1
.L801D6260:
    lw $v0, 0x0($a3)
    lw $v1, 0x0($s1)
    sw $v0, 0x0($s1)
    sw $v1, 0x0($a3)
.L801D6270:
    lui $v1, %hi(exchange_part)
    lw $v1, %lo(exchange_part)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(exchange_holds)
    sw $zero, %lo(exchange_holds)($at)
    bne $v1, $v0, .L801D6B4C
     nop
    lui $at, %hi(exchange_part)
    sw $zero, %lo(exchange_part)($at)
    j .L801D6B4C
     nop
.L801D629C:
    lui $v0, %hi(exchange_held_row)
    lw $v0, %lo(exchange_held_row)($v0)
    nop
    beq $v0, $zero, .L801D62CC
     nop
    bltz $v0, .L801D6B4C
     nop
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L801D6B4C
     nop
    j .L801D644C
     nop
.L801D62CC:
    lui $v0, %hi(D_801DF48D)
    lb $v0, %lo(D_801DF48D)($v0)
    nop
    bne $v0, $zero, .L801D6460
     nop
    lui $s0, %hi(D_8009BDC8)
    addiu $s0, $s0, %lo(D_8009BDC8)
    lui $v0, %hi(exchange_held_character)
    lw $v0, %lo(exchange_held_character)($v0)
    lui $t0, %hi(D_80073724)
    addiu $t0, $t0, %lo(D_80073724)
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $v1, %hi(exchange_row)
    lw $v1, %lo(exchange_row)($v1)
    sll $a0, $v0, 5
    addu $a0, $a0, $v0
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    sll $a0, $a0, 2
    addu $v0, $v0, $v1
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addu $a2, $a0, $s0
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_8009BDA4)
    addiu $at, $at, %lo(D_8009BDA4)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addu $a3, $v1, $s0
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $at, %hi(D_8009BDA4)
    addiu $at, $at, %lo(D_8009BDA4)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $a0, $a0, $t0
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    jal MateriaExchangeSets
     addu $a1, $a1, $t0
    lui $v0, %hi(exchange_held_character)
    lw $v0, %lo(exchange_held_character)($v0)
    addiu $s0, $s0, 0x20
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $a0, %hi(exchange_row)
    lw $a0, %lo(exchange_row)($a0)
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    addu $a2, $v1, $s0
    addu $v0, $v0, $a0
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    lui $at, %hi(D_8009BDA5)
    addiu $at, $at, %lo(D_8009BDA5)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $a3, $v0, $s0
    sll $a0, $v1, 3
    addu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v1, %hi(D_80071CB5)
    addiu $v1, $v1, %lo(D_80071CB5)
    lui $at, %hi(D_8009BDA5)
    addiu $at, $at, %lo(D_8009BDA5)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addu $a0, $a0, $v1
    sll $a1, $v0, 3
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    j .L801D6640
     addu $a1, $a1, $v1
.L801D644C:
    lui $v0, %hi(D_801DF48D)
    lb $v0, %lo(D_801DF48D)($v0)
    nop
    bne $v0, $zero, .L801D6470
     ori $v0, $zero, 0x1
.L801D6460:
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x3
    j .L801D6B4C
     nop
.L801D6470:
    lui $v1, %hi(exchange_held_row)
    lw $v1, %lo(exchange_held_row)($v1)
    nop
    bne $v1, $v0, .L801D64E8
     nop
    lui $v0, %hi(exchange_held_character)
    lw $v0, %lo(exchange_held_character)($v0)
    nop
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $a0, %hi(D_8009BDC8)
    addiu $a0, $a0, %lo(D_8009BDC8)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA4)
    addiu $at, $at, %lo(D_8009BDA4)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    addu $s1, $v0, $a0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $v1, %hi(D_80073724)
    addiu $v1, $v1, %lo(D_80073724)
    j .L801D6544
     sll $v0, $v0, 2
.L801D64E8:
    lui $v0, %hi(exchange_held_character)
    lw $v0, %lo(exchange_held_character)($v0)
    nop
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_8009BDE8)
    addiu $v1, $v1, %lo(D_8009BDE8)
    addu $s1, $v0, $v1
    lui $at, %hi(D_8009BDA5)
    addiu $at, $at, %lo(D_8009BDA5)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    lui $v1, %hi(D_80071CB5)
    addiu $v1, $v1, %lo(D_80071CB5)
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
.L801D6544:
    addu $a2, $v0, $v1
    lui $v1, %hi(D_801DF48D)
    lb $v1, %lo(D_801DF48D)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801D65CC
     nop
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    lui $v1, %hi(exchange_row)
    lw $v1, %lo(exchange_row)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $a0, %hi(D_8009BDC8)
    addiu $a0, $a0, %lo(D_8009BDC8)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA4)
    addiu $at, $at, %lo(D_8009BDA4)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    addu $a3, $v0, $a0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $v1, %hi(D_80073724)
    addiu $v1, $v1, %lo(D_80073724)
    j .L801D6634
     sll $v0, $v0, 2
.L801D65CC:
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    lui $v1, %hi(exchange_row)
    lw $v1, %lo(exchange_row)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(exchange_characters)
    addiu $at, $at, %lo(exchange_characters)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_8009BDE8)
    addiu $v1, $v1, %lo(D_8009BDE8)
    addu $a3, $v0, $v1
    lui $at, %hi(D_8009BDA5)
    addiu $at, $at, %lo(D_8009BDA5)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    lui $v1, %hi(D_80071CB5)
    addiu $v1, $v1, %lo(D_80071CB5)
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
.L801D6634:
    addu $a1, $v0, $v1
    addu $a0, $a2, $zero
    addu $a2, $s1, $zero
.L801D6640:
    jal MateriaExchangeSets
     nop
    lui $at, %hi(exchange_holds)
    sw $zero, %lo(exchange_holds)($at)
    j .L801D6B4C
     nop
.L801D6658:
    lui $v1, %hi(exchange_part)
    lw $v1, %lo(exchange_part)($v1)
    nop
    beq $v1, $s4, .L801D6870
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D6684
     nop
    beq $v1, $zero, .L801D6698
     nop
    j .L801D6B4C
     nop
.L801D6684:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D68C4
     nop
    j .L801D6B4C
     nop
.L801D6698:
    lui $s0, %hi(D_801DF47A)
    addiu $s0, $s0, %lo(D_801DF47A)
    lui $s1, %hi(D_801DF47B)
    lb $s1, %lo(D_801DF47B)($s1)
    lb $s3, 0x0($s0)
    jal MenuCursorMove
     addiu $a0, $s0, -0xA
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D6708
     nop
    lb $v0, 0x0($s0)
    nop
    bne $s3, $v0, .L801D6708
     nop
    lui $v0, %hi(exchange_holds)
    lw $v0, %lo(exchange_holds)($v0)
    nop
    beq $v0, $zero, .L801D6B4C
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    lui $at, %hi(exchange_part)
    sw $s4, %lo(exchange_part)($at)
    j .L801D6B4C
     nop
.L801D6708:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x4000
    beq $v0, $zero, .L801D6758
     nop
    lui $s0, %hi(D_801DF47B)
    addiu $s0, $s0, %lo(D_801DF47B)
    lb $v0, 0x0($s0)
    nop
    bne $s1, $v0, .L801D6758
     nop
    lui $v1, %hi(exchange_row)
    lw $v1, %lo(exchange_row)($v1)
    nop
    slt $v0, $v1, $s2
    bne $v0, $zero, .L801D6990
     ori $v0, $zero, 0x3
    j .L801D69B8
     nop
.L801D6758:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L801D6800
     nop
    lui $s0, %hi(D_801DF47B)
    addiu $s0, $s0, %lo(D_801DF47B)
    lb $v0, 0x0($s0)
    nop
    bne $s1, $v0, .L801D6800
     nop
    lui $v0, %hi(exchange_row)
    lw $v0, %lo(exchange_row)($v0)
    nop
    beq $v0, $zero, .L801D67B4
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    lui $v0, %hi(exchange_row)
    lw $v0, %lo(exchange_row)($v0)
    j .L801D6A58
     ori $v1, $zero, 0x1
.L801D67B4:
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    nop
    blez $v0, .L801D6B4C
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x2
    lui $at, %hi(exchange_slide_way)
    sw $v0, %lo(exchange_slide_way)($at)
    addiu $v0, $zero, -0x7
    lui $at, %hi(exchange_slide_step)
    sw $v0, %lo(exchange_slide_step)($at)
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    ori $v1, $zero, 0x1
    sb $v1, 0x0($s0)
    j .L801D6B44
     addiu $v0, $v0, -0x1
.L801D6800:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D6B4C
     nop
    lui $v0, %hi(D_801DF47A)
    lb $v0, %lo(D_801DF47A)($v0)
    nop
    bne $s3, $v0, .L801D6B4C
     nop
    lui $v0, %hi(exchange_holds)
    lw $v0, %lo(exchange_holds)($v0)
    nop
    bne $v0, $zero, .L801D6B4C
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    lui $v0, %hi(D_801DF47B)
    lbu $v0, %lo(D_801DF47B)($v0)
    ori $v1, $zero, 0x2
    lui $at, %hi(exchange_part)
    sw $v1, %lo(exchange_part)($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_801DF48D)
    sb $v0, %lo(D_801DF48D)($at)
    j .L801D6B4C
     nop
.L801D6870:
    lui $a0, %hi(D_801DF45E)
    addiu $a0, $a0, %lo(D_801DF45E)
    jal MenuCursorMove
     nop
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D6B4C
     nop
    lui $v0, %hi(D_801DF466)
    lh $v0, %lo(D_801DF466)($v0)
    nop
    bne $v0, $zero, .L801D6B4C
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    lui $at, %hi(exchange_part)
    sw $zero, %lo(exchange_part)($at)
    j .L801D6B4C
     nop
.L801D68C4:
    lui $a0, %hi(D_801DF482)
    addiu $a0, $a0, %lo(D_801DF482)
    lui $s1, %hi(D_801DF48D)
    lb $s1, %lo(D_801DF48D)($s1)
    jal MenuCursorMove
     nop
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L801D6948
     nop
    lui $v0, %hi(D_801DF48D)
    lb $v0, %lo(D_801DF48D)($v0)
    nop
    beq $v0, $zero, .L801D6948
     nop
    lui $v0, %hi(exchange_holds)
    lw $v0, %lo(exchange_holds)($v0)
    nop
    bne $v0, $zero, .L801D6948
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    lui $v0, %hi(D_801DF48D)
    lbu $v0, %lo(D_801DF48D)($v0)
    lui $at, %hi(exchange_part)
    sw $zero, %lo(exchange_part)($at)
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801DF47B)
    sb $v0, %lo(D_801DF47B)($at)
    j .L801D6B4C
     nop
.L801D6948:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x4000
    beq $v0, $zero, .L801D6A00
     nop
    lui $s0, %hi(D_801DF48D)
    addiu $s0, $s0, %lo(D_801DF48D)
    lb $v0, 0x0($s0)
    nop
    bne $s1, $v0, .L801D6A00
     nop
    lui $v1, %hi(exchange_row)
    lw $v1, %lo(exchange_row)($v1)
    nop
    slt $v0, $v1, $s2
    beq $v0, $zero, .L801D69B8
     ori $v0, $zero, 0x3
.L801D6990:
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    lui $v0, %hi(exchange_row)
    lw $v0, %lo(exchange_row)($v0)
    sb $zero, 0x0($s0)
    addiu $v0, $v0, 0x1
    lui $at, %hi(exchange_row)
    sw $v0, %lo(exchange_row)($at)
    j .L801D6B4C
     nop
.L801D69B8:
    bne $v1, $v0, .L801D6B4C
     nop
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    nop
    slt $v0, $v0, $s5
    beq $v0, $zero, .L801D6B4C
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(exchange_slide_way)
    sw $v0, %lo(exchange_slide_way)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(exchange_slide_step)
    sw $v0, %lo(exchange_slide_step)($at)
    j .L801D6B4C
     sb $zero, 0x0($s0)
.L801D6A00:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L801D6B4C
     nop
    lui $s0, %hi(D_801DF48D)
    addiu $s0, $s0, %lo(D_801DF48D)
    lb $v0, 0x0($s0)
    nop
    bne $s1, $v0, .L801D6B4C
     nop
    lui $v0, %hi(exchange_row)
    lw $v0, %lo(exchange_row)($v0)
    nop
    beq $v0, $zero, .L801D6A70
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    lui $v0, %hi(exchange_row)
    lw $v0, %lo(exchange_row)($v0)
    ori $v1, $zero, 0x2
.L801D6A58:
    sb $v1, 0x0($s0)
    addiu $v0, $v0, -0x1
    lui $at, %hi(exchange_row)
    sw $v0, %lo(exchange_row)($at)
    j .L801D6B4C
     nop
.L801D6A70:
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    nop
    blez $v0, .L801D6B4C
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x2
    lui $at, %hi(exchange_slide_way)
    sw $v0, %lo(exchange_slide_way)($at)
    addiu $v0, $zero, -0x7
    lui $at, %hi(exchange_slide_step)
    sw $v0, %lo(exchange_slide_step)($at)
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    ori $v1, $zero, 0x2
    sb $v1, 0x0($s0)
    j .L801D6B44
     addiu $v0, $v0, -0x1
.L801D6ABC:
    ori $v0, $zero, 0x1
    beq $a0, $v0, .L801D6B08
     ori $v0, $zero, 0x2
    bne $a0, $v0, .L801D6B4C
     nop
    lui $v0, %hi(exchange_slide_step)
    lw $v0, %lo(exchange_slide_step)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(exchange_slide_step)
    sw $v0, %lo(exchange_slide_step)($at)
    bne $v0, $zero, .L801D6B4C
     nop
    lui $at, %hi(exchange_slide_step)
    sw $zero, %lo(exchange_slide_step)($at)
    lui $at, %hi(exchange_slide_way)
    sw $zero, %lo(exchange_slide_way)($at)
    j .L801D6B4C
     nop
.L801D6B08:
    lui $v0, %hi(exchange_slide_step)
    lw $v0, %lo(exchange_slide_step)($v0)
    addiu $v1, $zero, -0x8
    addiu $v0, $v0, -0x1
    lui $at, %hi(exchange_slide_step)
    sw $v0, %lo(exchange_slide_step)($at)
    bne $v0, $v1, .L801D6B4C
     nop
    lui $v0, %hi(exchange_first)
    lw $v0, %lo(exchange_first)($v0)
    lui $at, %hi(exchange_slide_step)
    sw $zero, %lo(exchange_slide_step)($at)
    lui $at, %hi(exchange_slide_way)
    sw $zero, %lo(exchange_slide_way)($at)
    addiu $v0, $v0, 0x1
.L801D6B44:
    lui $at, %hi(exchange_first)
    sw $v0, %lo(exchange_first)($at)
.L801D6B4C:
    lw $ra, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
