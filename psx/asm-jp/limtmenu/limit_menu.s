# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine limtmenu 801D006C OpenLimitMenu
# WHAT IT DOES: Opens the limit menu.
# HOW: Sets up the cursors of the levels and of the row at the top. The other cursors are set when they
#      are needed.
# Entry: menu_member the member. Exit: nothing.
.section .text.OpenLimitMenu, "ax", @progbits
.globl OpenLimitMenu
OpenLimitMenu:
    addiu $sp, $sp, -0x48
    sw $s2, 0x40($sp)
    lui $s2, %hi(limit_menu_cursors)
    addiu $s2, $s2, %lo(limit_menu_cursors)
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x2
    sw $s1, 0x3C($sp)
    ori $s1, $zero, 0x2
    sw $s0, 0x38($sp)
    ori $s0, $zero, 0x1
    sw $ra, 0x44($sp)
    sw $s1, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $s1, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $s0, 0x2C($sp)
    sw $s0, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addiu $a0, $s2, 0x12
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x2
    sw $s0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $s0, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    lui $v0, %hi(menu_member)
    lw $v0, %lo(menu_member)($v0)
    lui $at, %hi(limit_menu_step)
    sw $s0, %lo(limit_menu_step)($at)
    lui $at, %hi(limit_menu_member)
    sw $v0, %lo(limit_menu_member)($at)
    lw $ra, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine limtmenu 801D013C DrawLimitMenuHeaderLow
# WHAT IT DOES: Draws the upper part of the menu: the member, his gauge and level, and the two choices.
# HOW: A full gauge changes its colour with the picture. Sadness and fury have colours of their own.
#      The Japanese release writes the words with the small signs.
# Entry: the number of the picture. Exit: nothing.
.section .text.DrawLimitMenuHeaderLow, "ax", @progbits
.globl DrawLimitMenuHeaderLow
DrawLimitMenuHeaderLow:
    addiu $sp, $sp, -0x48
    sw $s0, 0x30($sp)
    addu $s0, $a0, $zero
    ori $a0, $zero, 0x3E
    lui $a2, %hi(limit_menu_member)
    lw $a2, %lo(limit_menu_member)($a2)
    ori $a1, $zero, 0xE
    sw $ra, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    jal DrawMemberSummaryLow
     sw $s1, 0x34($sp)
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0x9
    ori $a2, $zero, 0x30
    ori $a3, $zero, 0x30
    lui $v1, %hi(limit_menu_member)
    lw $v1, %lo(limit_menu_member)($v1)
    ori $v0, $zero, 0x30
    sw $zero, 0x10($sp)
    sw $v0, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $zero, 0x24($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x38
    addiu $v1, $v1, 0xD
    sw $v0, 0x14($sp)
    jal DrawPartyPortraitLow
     sw $v1, 0x20($sp)
    lui $v0, %hi(limit_menu_member)
    lw $v0, %lo(limit_menu_member)($v0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lbu $s4, 0x0($at)
    nop
    sll $v0, $s4, 5
    addu $v0, $v0, $s4
    sll $a0, $v0, 2
    lui $at, %hi(D_8009BD97)
    addiu $at, $at, %lo(D_8009BD97)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L801D0260
     sra $v0, $s0, 1
    andi $v0, $v0, 0x7
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(limit_menu_gauge_colours)
    addiu $at, $at, %lo(limit_menu_gauge_colours)
    addu $at, $at, $v1
    lbu $s3, 0x0($at)
    lui $at, %hi(D_801D22D1)
    addiu $at, $at, %lo(D_801D22D1)
    addu $at, $at, $v1
    lbu $s2, 0x0($at)
    lui $at, %hi(D_801D22D2)
    addiu $at, $at, %lo(D_801D22D2)
    addu $at, $at, $v1
    lbu $s1, 0x0($at)
    j .L801D02D4
     ori $a0, $zero, 0xCA
.L801D0260:
    lui $at, %hi(D_8009BDA7)
    addiu $at, $at, %lo(D_8009BDA7)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    andi $v0, $v1, 0x10
    beq $v0, $zero, .L801D02A0
     andi $v0, $v1, 0x20
    lui $s3, %hi(limit_menu_gauge_colours)
    lbu $s3, %lo(limit_menu_gauge_colours)($s3)
    lui $s2, %hi(D_801D22D1)
    lbu $s2, %lo(D_801D22D1)($s2)
    lui $s1, %hi(D_801D22D2)
    lbu $s1, %lo(D_801D22D2)($s1)
    j .L801D02D4
     ori $a0, $zero, 0xCA
.L801D02A0:
    beq $v0, $zero, .L801D02C8
     ori $s3, $zero, 0x80
    lui $s3, %hi(D_801D22D6)
    lbu $s3, %lo(D_801D22D6)($s3)
    lui $s2, %hi(D_801D22D7)
    lbu $s2, %lo(D_801D22D7)($s2)
    lui $s1, %hi(D_801D22D8)
    lbu $s1, %lo(D_801D22D8)($s1)
    j .L801D02D4
     ori $a0, $zero, 0xCA
.L801D02C8:
    ori $s2, $zero, 0x20
    ori $s1, $zero, 0x50
    ori $a0, $zero, 0xCA
.L801D02D4:
    ori $a1, $zero, 0x2B
    lui $s0, %hi(D_801D21C9)
    addiu $s0, $s0, %lo(D_801D21C9)
    addu $a2, $s0, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0xFA
    ori $a1, $zero, 0x2B
    addiu $a2, $s0, 0x19
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0xBA
    ori $a1, $zero, 0x10
    lui $a2, %hi(limit_level_text)
    addiu $a2, $a2, %lo(limit_level_text)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    sll $v0, $s4, 5
    addu $v0, $v0, $s4
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BD97)
    addiu $at, $at, %lo(D_8009BD97)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    bgez $v0, .L801D0354
     ori $a0, $zero, 0xCB
    addiu $v0, $v0, 0xFF
.L801D0354:
    ori $a1, $zero, 0x1A
    sra $a2, $v0, 8
    ori $a3, $zero, 0x6
    sw $s3, 0x10($sp)
    sw $s2, 0x14($sp)
    jal DrawShadedBarLow
     sw $s1, 0x18($sp)
    ori $a0, $zero, 0xCA
    ori $a1, $zero, 0x19
    ori $a2, $zero, 0x88
    ori $a3, $zero, 0x8
    ori $v0, $zero, 0x40
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x8
    ori $s0, $zero, 0x7
    sw $v0, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    lui $v0, %hi(limit_menu_member)
    lw $v0, %lo(limit_menu_member)($v0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    ori $a0, $zero, 0xFA
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $a1, $zero, 0x10
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BD96)
    addiu $at, $at, %lo(D_8009BD96)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    ori $a3, $zero, 0x1
    jal DrawNumberLow
     sw $s0, 0x10($sp)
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
    lw $ra, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine limtmenu 801D044C RunLimitMenu
# WHAT IT DOES: One picture of the limit menu: draws all of it and does what the buttons ask.
# HOW: A level is white when the member knows one of its limits, and only such a level can be chosen.
#      limit_menu_step says which part has the cursor; the cursors before it blink. L1 and R1 go to the
#      other members. Setting a level empties the gauge and copies the level's limits to the data the
#      member fights with.
# Entry: the number of the picture. Exit: nothing, though a value is declared.
.section .text.RunLimitMenu, "ax", @progbits
.globl RunLimitMenu
RunLimitMenu:
    addiu $sp, $sp, -0xA0
    sw $s2, 0x80($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x84($sp)
    addu $s3, $zero, $zero
    lui $t2, %hi(party_members)
    addiu $t2, $t2, %lo(party_members)
    lui $t1, %hi(characterRecordNumbers)
    addiu $t1, $t1, %lo(characterRecordNumbers)
    ori $t0, $zero, 0x1
    addiu $a0, $sp, 0x40
    addu $a3, $zero, $zero
    sw $ra, 0x9C($sp)
    sw $fp, 0x98($sp)
    sw $s7, 0x94($sp)
    sw $s6, 0x90($sp)
    sw $s5, 0x8C($sp)
    sw $s4, 0x88($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
.L801D049C:
    sb $zero, 0x0($a0)
    addu $s0, $zero, $zero
    addu $a2, $a3, $zero
    addu $a1, $a0, $zero
.L801D04AC:
    lui $v0, %hi(limit_menu_member)
    lw $v0, %lo(limit_menu_member)($v0)
    nop
    addu $v0, $v0, $t2
    lbu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $t1
    lw $v1, 0x0($v0)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDAA)
    addiu $at, $at, %lo(D_8009BDAA)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $v1, $a2, $s0
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D0508
     nop
    sb $t0, 0x0($a1)
.L801D0508:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D04AC
     nop
    addiu $a0, $a0, 0x1
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x4
    bne $v0, $zero, .L801D049C
     addiu $a3, $a3, 0x3
    lui $a0, %hi(menu_picture)
    lw $a0, %lo(menu_picture)($a0)
    jal DrawMenuTitleLow
     nop
    jal GetMenuTransition
     nop
    bne $v0, $zero, .L801D08D8
     nop
    lui $v1, %hi(limit_menu_step)
    lw $v1, %lo(limit_menu_step)($v1)
    nop
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L801D08D8
     sll $v0, $v1, 2
    lui $at, %hi(D_801D0000)
    addiu $at, $at, %lo(D_801D0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D0580:
    andi $v0, $s2, 0x2
    beq $v0, $zero, .L801D05AC
     nop
    lui $v0, %hi(D_801D2304)
    lb $v0, %lo(D_801D2304)($v0)
    ori $a1, $zero, 0x2C
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 4
    jal DrawWindowHand
     addiu $a0, $a0, 0xB0
.L801D05AC:
    lui $s0, %hi(D_801D22BA)
    addiu $s0, $s0, %lo(D_801D22BA)
    lui $v1, %hi(D_801D22F2)
    lb $v1, %lo(D_801D22F2)($v1)
    lh $a1, 0x0($s0)
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v0, $a0, 5
    addu $a0, $a0, $v0
    lui $v0, %hi(D_801D22F3)
    lb $v0, %lo(D_801D22F3)($v0)
    addu $a0, $a0, $v1
    sll $v0, $v0, 6
    addiu $v0, $v0, 0x6
    addu $a1, $a1, $v0
    jal DrawWindowHand
     addiu $a1, $a1, 0x20
    lui $a2, %hi(D_801D21B0)
    addiu $a2, $a2, %lo(D_801D21B0)
    lh $a1, 0x0($s0)
    j .L801D07B4
     ori $a0, $zero, 0x18
.L801D0604:
    lui $v0, %hi(D_801D2304)
    lb $v0, %lo(D_801D2304)($v0)
    ori $a1, $zero, 0x2C
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 4
    jal DrawWindowHand
     addiu $a0, $a0, 0xB0
    j .L801D08D8
     nop
.L801D062C:
    andi $v0, $s2, 0x2
    beq $v0, $zero, .L801D0658
     nop
    lui $v0, %hi(D_801D2304)
    lb $v0, %lo(D_801D2304)($v0)
    ori $a1, $zero, 0x2C
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 4
    jal DrawWindowHand
     addiu $a0, $a0, 0xB0
.L801D0658:
    lui $s0, %hi(D_801D22BA)
    addiu $s0, $s0, %lo(D_801D22BA)
    lui $v1, %hi(D_801D2316)
    lb $v1, %lo(D_801D2316)($v1)
    lh $a1, 0x0($s0)
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v0, $a0, 5
    addu $a0, $a0, $v0
    lui $v0, %hi(D_801D2317)
    lb $v0, %lo(D_801D2317)($v0)
    addu $a0, $a0, $v1
    sll $v0, $v0, 6
    addiu $v0, $v0, 0x6
    addu $a1, $a1, $v0
    jal DrawWindowHand
     addiu $a1, $a1, 0x20
    lui $a2, %hi(D_801D2291)
    addiu $a2, $a2, %lo(D_801D2291)
    lh $a1, 0x0($s0)
    j .L801D07B4
     ori $a0, $zero, 0x18
.L801D06B0:
    andi $v0, $s2, 0x2
    beq $v0, $zero, .L801D06DC
     ori $a1, $zero, 0x2C
    lui $v0, %hi(D_801D2304)
    lb $v0, %lo(D_801D2304)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 4
    jal DrawWindowHand
     addiu $a0, $a0, 0xB0
.L801D06DC:
    lui $s0, %hi(D_801D2316)
    addiu $s0, $s0, %lo(D_801D2316)
    lui $s1, %hi(D_801D22BA)
    addiu $s1, $s1, %lo(D_801D22BA)
    lb $v1, 0x0($s0)
    lui $a1, %hi(D_801D2329)
    lb $a1, %lo(D_801D2329)($a1)
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v0, $a0, 5
    addu $a0, $a0, $v0
    addu $a0, $a0, $v1
    addiu $a0, $a0, 0x10
    sll $a1, $a1, 4
    addiu $a1, $a1, 0x2D
    lui $v0, %hi(D_801D2317)
    lb $v0, %lo(D_801D2317)($v0)
    lh $v1, 0x0($s1)
    sll $v0, $v0, 6
    addiu $v0, $v0, 0x4
    addu $v1, $v1, $v0
    jal DrawWindowHand
     addu $a1, $v1, $a1
    lui $v0, %hi(limit_menu_member)
    lw $v0, %lo(limit_menu_member)($v0)
    lb $a2, 0x0($s0)
    lui $v1, %hi(D_801D2317)
    lb $v1, %lo(D_801D2317)($v1)
    sll $a1, $a2, 1
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addu $a1, $a1, $a2
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $v1, %hi(D_801D2329)
    lb $v1, %lo(D_801D2329)($v1)
    addu $a1, $a1, $v0
    jal GetCharacterLimitAttack
     addu $a1, $a1, $v1
    ori $a0, $zero, 0x3
    addu $a1, $v0, $zero
    jal GetKernelText
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x18
    addu $a2, $v0, $zero
    lh $a1, 0x0($s1)
.L801D07B4:
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
    j .L801D08D8
     nop
.L801D07C8:
    lui $s0, %hi(D_801D22C8)
    addiu $s0, $s0, %lo(D_801D22C8)
    lh $a0, 0x0($s0)
    lui $v0, %hi(D_801D233B)
    lb $v0, %lo(D_801D233B)($v0)
    addiu $a0, $a0, 0x32
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    lui $v0, %hi(D_801D22CA)
    lh $v0, %lo(D_801D22CA)($v0)
    sll $a1, $a1, 2
    addu $a1, $a1, $v0
    jal DrawWindowHand
     addiu $a1, $a1, 0x38
    lui $s1, %hi(D_801D21FB)
    addiu $s1, $s1, %lo(D_801D21FB)
    addu $a2, $s1, $zero
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801D22CA)
    lh $a1, %lo(D_801D22CA)($a1)
    addiu $a0, $a0, 0x12
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
    addiu $a2, $s1, 0x19
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801D22CA)
    lh $a1, %lo(D_801D22CA)($a1)
    addiu $a0, $a0, 0xE
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x16
    addiu $a2, $s1, 0x32
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801D22CA)
    lh $a1, %lo(D_801D22CA)($a1)
    addiu $a0, $a0, 0x8
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x26
    addiu $a2, $s1, 0x4B
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801D22CA)
    lh $a1, %lo(D_801D22CA)($a1)
    addiu $a0, $a0, 0x4C
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x36
    addiu $a2, $s1, 0x64
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s0)
    lui $a1, %hi(D_801D22CA)
    lh $a1, %lo(D_801D22CA)($a1)
    addiu $a0, $a0, 0x4C
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x42
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    addiu $a3, $sp, 0x38
    ori $v0, $zero, 0x100
    sh $zero, 0x38($sp)
    sh $zero, 0x3A($sp)
    sh $v0, 0x3C($sp)
    jal DrawModeAdd
     sh $v0, 0x3E($sp)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
.L801D08D8:
    jal DrawLimitMenuHeaderLow
     addu $a0, $s2, $zero
    jal MarkMenuPart
     ori $a0, $zero, 0x8
    addu $s0, $zero, $zero
    sw $zero, 0x68($sp)
    ori $t3, $zero, 0x6
    sw $t3, 0x70($sp)
.L801D08F8:
    addu $s3, $zero, $zero
    sll $t3, $s0, 1
    addu $s5, $zero, $zero
    lw $fp, 0x70($sp)
    lw $s7, 0x68($sp)
    ori $s6, $zero, 0x20
    sw $t3, 0x48($sp)
.L801D0914:
    addu $a0, $s6, $zero
    lui $v0, %hi(limit_menu_texts)
    addiu $v0, $v0, %lo(limit_menu_texts)
    addu $s1, $zero, $zero
    lw $t3, 0x48($sp)
    lui $a1, %hi(D_801D22C2)
    lh $a1, %lo(D_801D22C2)($a1)
    ori $s2, $zero, 0x8
    sw $s7, 0x50($sp)
    addu $v1, $t3, $s3
    sll $a2, $v1, 1
    addu $a2, $a2, $v1
    sll $a2, $a2, 3
    addu $a2, $a2, $v1
    addu $a2, $a2, $v0
    addu $v0, $sp, $v1
    addu $a1, $a1, $fp
    lbu $v0, 0x40($v0)
    addiu $a1, $a1, 0x8
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    andi $s4, $v0, 0x7
    jal DrawMenuTextLow
     addu $a3, $s4, $zero
.L801D0974:
    lui $v0, %hi(limit_menu_member)
    lw $v0, %lo(limit_menu_member)($v0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $t3, %hi(characterRecordNumbers)
    addiu $t3, $t3, %lo(characterRecordNumbers)
    sll $v0, $v0, 2
    addu $v0, $v0, $t3
    lw $a0, 0x0($v0)
    lw $t3, 0x50($sp)
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDAA)
    addiu $at, $at, %lo(D_8009BDAA)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a1, $t3, $s1
    srav $v0, $v0, $a1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D0A14
     nop
    jal GetCharacterLimitAttack
     nop
    ori $a0, $zero, 0x3
    addu $a1, $v0, $zero
    jal GetKernelText
     ori $a2, $zero, 0x8
    addiu $a0, $s5, 0x2D
    addu $a2, $v0, $zero
    lui $a1, %hi(D_801D22C2)
    lh $a1, %lo(D_801D22C2)($a1)
    addu $a3, $s4, $zero
    addu $a1, $a1, $fp
    addu $a1, $a1, $s2
    jal DrawMenuTextLow
     addiu $a1, $a1, 0xC
.L801D0A14:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D0974
     addiu $s2, $s2, 0x10
    addiu $s5, $s5, 0xA6
    addiu $s7, $s7, 0x3
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x2
    bne $v0, $zero, .L801D0914
     addiu $s6, $s6, 0xA6
    lw $t3, 0x68($sp)
    addiu $s0, $s0, 0x1
    addiu $t3, $t3, 0x6
    sw $t3, 0x68($sp)
    lw $t3, 0x70($sp)
    slti $v0, $s0, 0x2
    addiu $t3, $t3, 0x40
    bne $v0, $zero, .L801D08F8
     sw $t3, 0x70($sp)
    addu $s1, $zero, $zero
    lui $s0, %hi(limit_menu_windows)
    addiu $s0, $s0, %lo(limit_menu_windows)
.L801D0A6C:
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D0A6C
     addiu $s0, $s0, 0x8
    jal GetMenuTransition
     nop
    bne $v0, $zero, .L801D1190
     nop
    jal IsMenuMessageOpen
     nop
    andi $v0, $v0, 0xFF
    bne $v0, $zero, .L801D1190
     nop
    lui $v0, %hi(limit_menu_step)
    lw $v0, %lo(limit_menu_step)($v0)
    nop
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 1
    lui $v0, %hi(limit_menu_cursors)
    addiu $v0, $v0, %lo(limit_menu_cursors)
    jal MenuCursorMove
     addu $a0, $a0, $v0
    lui $v1, %hi(limit_menu_step)
    lw $v1, %lo(limit_menu_step)($v1)
    nop
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L801D1190
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_801D0018)
    addiu $at, $at, %lo(D_801D0018)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D0B08:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x40
    bne $v0, $zero, .L801D1168
     ori $v0, $zero, 0x1
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D1190
     nop
    lui $a0, %hi(D_801D22F2)
    addiu $a0, $a0, %lo(D_801D22F2)
    lui $v0, %hi(D_801D22F3)
    lb $v0, %lo(D_801D22F3)($v0)
    lb $v1, 0x0($a0)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    addu $v0, $sp, $v0
    lbu $v0, 0x40($v0)
    nop
    beq $v0, $zero, .L801D0EA8
     addiu $a0, $a0, 0x3E
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x2
    ori $v1, $zero, 0x1
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v1, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $v1, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    ori $v0, $zero, 0x4
    lui $at, %hi(limit_menu_step)
    sw $v0, %lo(limit_menu_step)($at)
    j .L801D1190
     nop
.L801D0BBC:
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D0BF8
     andi $v0, $v1, 0x20
    jal PlayLimitMenuSound
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x5
    jal StartMenuTransition
     addu $a1, $zero, $zero
    jal SetMenuScreen
     addu $a0, $zero, $zero
    j .L801D1190
     nop
.L801D0BF8:
    beq $v0, $zero, .L801D0CB0
     andi $v0, $v1, 0x4
    lui $a0, %hi(D_801D2304)
    addiu $a0, $a0, %lo(D_801D2304)
    lb $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L801D0C60
     addu $a1, $zero, $zero
    addiu $a0, $a0, -0x1C
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x2
    ori $v0, $zero, 0x2
    sw $v0, 0x10($sp)
    sw $v0, 0x1C($sp)
    sw $v0, 0x20($sp)
    ori $v0, $zero, 0x1
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $v0, 0x2C($sp)
    sw $v0, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    j .L801D1188
     nop
.L801D0C60:
    addiu $a0, $a0, 0x8
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x2
    ori $s0, $zero, 0x2
    ori $v0, $zero, 0x1
    sw $s0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $s0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $v0, 0x2C($sp)
    sw $v0, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    lui $at, %hi(limit_menu_step)
    sw $s0, %lo(limit_menu_step)($at)
    j .L801D1190
     nop
.L801D0CB0:
    beq $v0, $zero, .L801D0D20
     andi $v0, $v1, 0x8
    jal PlayLimitMenuSound
     ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
    ori $v1, $zero, 0xFF
.L801D0CD0:
    lui $v0, %hi(limit_menu_member)
    lw $v0, %lo(limit_menu_member)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(limit_menu_member)
    sw $v0, %lo(limit_menu_member)($at)
    bgez $v0, .L801D0CF8
     nop
    lui $at, %hi(limit_menu_member)
    sw $a1, %lo(limit_menu_member)($at)
.L801D0CF8:
    lui $v0, %hi(limit_menu_member)
    lw $v0, %lo(limit_menu_member)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $v1, .L801D0CD0
     nop
    j .L801D1190
     nop
.L801D0D20:
    beq $v0, $zero, .L801D1190
     nop
    jal PlayLimitMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
    ori $v1, $zero, 0xFF
.L801D0D3C:
    lui $v0, %hi(limit_menu_member)
    lw $v0, %lo(limit_menu_member)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(limit_menu_member)
    sw $v0, %lo(limit_menu_member)($at)
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801D0D68
     nop
    lui $at, %hi(limit_menu_member)
    sw $zero, %lo(limit_menu_member)($at)
.L801D0D68:
    lui $v0, %hi(limit_menu_member)
    lw $v0, %lo(limit_menu_member)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $v1, .L801D0D3C
     nop
    j .L801D1190
     nop
.L801D0D90:
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D0EB8
     andi $v0, $v1, 0x40
    lui $v0, %hi(D_801D2317)
    lb $v0, %lo(D_801D2317)($v0)
    lui $v1, %hi(D_801D2316)
    lb $v1, %lo(D_801D2316)($v1)
    sll $v0, $v0, 1
    addu $a0, $v0, $v1
    addu $v0, $sp, $a0
    lbu $v0, 0x40($v0)
    nop
    beq $v0, $zero, .L801D0EA8
     ori $v0, $zero, 0x3
    lui $v1, %hi(limit_menu_member)
    lw $v1, %lo(limit_menu_member)($v1)
    lui $at, %hi(limit_menu_step)
    sw $v0, %lo(limit_menu_step)($at)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $s0, $zero, $zero
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    addu $t0, $zero, $zero
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDAA)
    addiu $at, $at, %lo(D_8009BDAA)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    sll $v0, $a0, 1
.L801D0E30:
    addu $v0, $v0, $a0
    addu $v0, $v0, $s0
    srav $v0, $v1, $v0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D0E4C
     nop
    addiu $t0, $t0, 0x1
.L801D0E4C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D0E30
     sll $v0, $a0, 1
    lui $a0, %hi(D_801D231E)
    addiu $a0, $a0, %lo(D_801D231E)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x1
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $t0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $v0, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    j .L801D1190
     nop
.L801D0EA8:
    jal PlayLimitMenuSound
     ori $a0, $zero, 0x3
    j .L801D1190
     nop
.L801D0EB8:
    beq $v0, $zero, .L801D1190
     nop
    j .L801D0EE4
     ori $v0, $zero, 0x1
.L801D0EC8:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D1190
     nop
    ori $v0, $zero, 0x2
.L801D0EE4:
    lui $at, %hi(limit_menu_step)
    sw $v0, %lo(limit_menu_step)($at)
    jal PlayLimitMenuSound
     ori $a0, $zero, 0x4
    j .L801D1190
     nop
.L801D0EFC:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D1178
     andi $v0, $v1, 0x40
    lui $v0, %hi(limit_menu_step)
    lw $v0, %lo(limit_menu_step)($v0)
    nop
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $at, %hi(D_801D22F3)
    addiu $at, $at, %lo(D_801D22F3)
    addu $at, $at, $v1
    lb $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801D1180
     ori $a0, $zero, 0x1
    jal PlayLimitMenuSound
     ori $a0, $zero, 0x1
    addu $s1, $zero, $zero
    lui $s4, %hi(party_members)
    addiu $s4, $s4, %lo(party_members)
    lui $s3, %hi(characterRecordNumbers)
    addiu $s3, $s3, %lo(characterRecordNumbers)
    lui $s2, %hi(D_801D22F2)
    addiu $s2, $s2, %lo(D_801D22F2)
    lui $v0, %hi(limit_menu_member)
    lw $v0, %lo(limit_menu_member)($v0)
    lui $s5, %hi(member_limits)
    addiu $s5, $s5, %lo(member_limits)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addiu $s6, $s5, 0x8
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    addu $s0, $zero, $zero
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BD97)
    addiu $at, $at, %lo(D_8009BD97)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
.L801D0FC4:
    lui $v0, %hi(limit_menu_member)
    lw $v0, %lo(limit_menu_member)($v0)
    lb $a2, 0x0($s2)
    lb $v1, 0x1($s2)
    addu $v0, $v0, $s4
    sll $a1, $a2, 1
    lbu $v0, 0x0($v0)
    addu $a1, $a1, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $s3
    lw $a0, 0x0($v0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $a1, $a1, $v0
    jal GetCharacterLimitAttack
     addu $a1, $a1, $s1
    lui $a0, %hi(limit_menu_member)
    lw $a0, %lo(limit_menu_member)($a0)
    nop
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    addu $v1, $v1, $s5
    addu $v1, $v1, $s1
    sb $v0, 0x0($v1)
    lui $v0, %hi(limit_menu_member)
    lw $v0, %lo(limit_menu_member)($v0)
    lb $a2, 0x0($s2)
    lb $v1, 0x1($s2)
    addu $v0, $v0, $s4
    sll $a1, $a2, 1
    lbu $v0, 0x0($v0)
    addu $a1, $a1, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $s3
    lw $a0, 0x0($v0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $a1, $a1, $v0
    jal GetCharacterLimitAttack
     addu $a1, $a1, $s1
    addiu $s1, $s1, 0x1
    lui $v1, %hi(limit_menu_member)
    lw $v1, %lo(limit_menu_member)($v1)
    lui $t3, %hi(limit_attacks)
    addiu $t3, $t3, %lo(limit_attacks)
    sll $a0, $v1, 4
    addu $a0, $a0, $v1
    sll $a0, $a0, 6
    addu $a0, $a0, $s6
    addu $a0, $s0, $a0
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $t3
    lw $v0, 0x0($v1)
    lw $a1, 0x4($v1)
    lw $a2, 0x8($v1)
    lw $a3, 0xC($v1)
    sw $v0, 0x0($a0)
    sw $a1, 0x4($a0)
    sw $a2, 0x8($a0)
    sw $a3, 0xC($a0)
    lw $v0, 0x10($v1)
    lw $a1, 0x14($v1)
    lw $a2, 0x18($v1)
    sw $v0, 0x10($a0)
    sw $a1, 0x14($a0)
    sw $a2, 0x18($a0)
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D0FC4
     addiu $s0, $s0, 0x1C
    lui $a0, %hi(D_801D2278)
    addiu $a0, $a0, %lo(D_801D2278)
    lui $v0, %hi(limit_menu_member)
    lw $v0, %lo(limit_menu_member)($v0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $v1, %hi(D_801D22F3)
    lb $v1, %lo(D_801D22F3)($v1)
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    sll $v1, $v1, 1
    sll $a2, $v0, 5
    addu $a2, $a2, $v0
    lui $v0, %hi(D_801D22F2)
    lbu $v0, %lo(D_801D22F2)($v0)
    sll $a2, $a2, 2
    addu $v0, $v0, $v1
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8009BD96)
    addiu $at, $at, %lo(D_8009BD96)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    ori $v0, $zero, 0x1
.L801D1168:
    lui $at, %hi(limit_menu_step)
    sw $v0, %lo(limit_menu_step)($at)
    j .L801D1190
     nop
.L801D1178:
    beq $v0, $zero, .L801D1190
     ori $a0, $zero, 0x4
.L801D1180:
    jal PlayLimitMenuSound
     nop
.L801D1188:
    lui $at, %hi(limit_menu_step)
    sw $zero, %lo(limit_menu_step)($at)
.L801D1190:
    lw $ra, 0x9C($sp)
    lw $fp, 0x98($sp)
    lw $s7, 0x94($sp)
    lw $s6, 0x90($sp)
    lw $s5, 0x8C($sp)
    lw $s4, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop

# @table limtmenu 801D0000 D_801D0000
.section .rodata.D_801D0000, "a", @progbits
.globl D_801D0000
D_801D0000:
    .word .L801D0580
    .word .L801D0604
    .word .L801D062C
    .word .L801D06B0
    .word .L801D07C8

# @table limtmenu 801D0018 D_801D0018
.section .rodata.D_801D0018, "a", @progbits
.globl D_801D0018
D_801D0018:
    .word .L801D0B08
    .word .L801D0BBC
    .word .L801D0D90
    .word .L801D0EC8
    .word .L801D0EFC

# @routine limtmenu 801D11C4 LimitMenuClose
# WHAT IT DOES: Nothing. The menu has a routine for its end, and there is nothing to do.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.LimitMenuClose, "ax", @progbits
.globl LimitMenuClose
LimitMenuClose:
    jr $ra
     nop

# @routine limtmenu 801D11CC LoadPartyLimits
# WHAT IT DOES: Gives all members the limits of the level that is set for them.
# HOW: Copies the numbers and the data of the three places, for everybody in the party.
# Entry: nothing. Exit: nothing.
.section .text.LoadPartyLimits, "ax", @progbits
.globl LoadPartyLimits
LoadPartyLimits:
    addiu $sp, $sp, -0x38
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    lui $a2, %hi(member_limits)
    addiu $a2, $a2, %lo(member_limits)
    sw $fp, 0x30($sp)
    addiu $fp, $a2, 0x8
    sw $s7, 0x2C($sp)
    addu $s7, $zero, $zero
    sw $ra, 0x34($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L801D120C:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s4
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L801D12FC
     sll $v0, $v1, 2
    addu $s1, $zero, $zero
    lui $a2, %hi(characterRecordNumbers)
    addiu $a2, $a2, %lo(characterRecordNumbers)
    addu $v0, $v0, $a2
    lw $s3, 0x0($v0)
    addu $s6, $s7, $zero
    sll $v0, $s3, 5
    addu $v0, $v0, $s3
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BD96)
    addiu $at, $at, %lo(D_8009BD96)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    addu $s2, $fp, $zero
    addiu $v1, $v1, -0x1
    sll $v0, $v1, 1
    addu $s5, $v0, $v1
.L801D126C:
    addu $a0, $s3, $zero
    addu $s0, $s5, $s1
    jal GetCharacterLimitAttack
     addu $a1, $s0, $zero
    lui $a2, %hi(member_limits)
    addiu $a2, $a2, %lo(member_limits)
    addu $v1, $s6, $a2
    addu $v1, $v1, $s1
    sb $v0, 0x0($v1)
    addu $a0, $s3, $zero
    jal GetCharacterLimitAttack
     addu $a1, $s0, $zero
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $a2, %hi(limit_attacks)
    addiu $a2, $a2, %lo(limit_attacks)
    addu $v1, $v1, $a2
    lw $v0, 0x0($v1)
    lw $a0, 0x4($v1)
    lw $a1, 0x8($v1)
    lw $a2, 0xC($v1)
    sw $v0, 0x0($s2)
    sw $a0, 0x4($s2)
    sw $a1, 0x8($s2)
    sw $a2, 0xC($s2)
    lw $v0, 0x10($v1)
    lw $a0, 0x14($v1)
    lw $a1, 0x18($v1)
    sw $v0, 0x10($s2)
    sw $a0, 0x14($s2)
    sw $a1, 0x18($s2)
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D126C
     addiu $s2, $s2, 0x1C
.L801D12FC:
    addiu $fp, $fp, 0x440
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x3
    bne $v0, $zero, .L801D120C
     addiu $s7, $s7, 0x440
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
