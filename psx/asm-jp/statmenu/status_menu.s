# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine statmenu 801D0040 StatusMenuOpen
# WHAT IT DOES: Opens the status menu.
# HOW: Sets up two cursors, which the menu does not use, and begins with the values.
# Entry: menu_member the member. Exit: nothing.
.section .text.StatusMenuOpen, "ax", @progbits
.globl StatusMenuOpen
StatusMenuOpen:
    addiu $sp, $sp, -0x50
    sw $s2, 0x48($sp)
    lui $s2, %hi(status_menu_cursors)
    addiu $s2, $s2, %lo(status_menu_cursors)
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    sw $s1, 0x44($sp)
    ori $s1, $zero, 0x3
    sw $s0, 0x40($sp)
    ori $s0, $zero, 0x1
    sw $ra, 0x4C($sp)
    sw $s1, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $s1, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $s0, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addiu $a0, $s2, 0x12
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x9
    sw $s1, 0x10($sp)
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
    lui $v0, %hi(menu_member)
    lw $v0, %lo(menu_member)($v0)
    lui $at, %hi(status_page)
    sw $zero, %lo(status_page)($at)
    lui $at, %hi(status_menu_member)
    sw $v0, %lo(status_menu_member)($at)
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine statmenu 801D0114 DrawStatusMemberLow
# WHAT IT DOES: Draws the member who is shown.
# HOW: His values and his portrait at the top left.
# Entry: status_menu_member the member. Exit: nothing.
.section .text.DrawStatusMemberLow, "ax", @progbits
.globl DrawStatusMemberLow
DrawStatusMemberLow:
    addiu $sp, $sp, -0x38
    ori $a0, $zero, 0x3E
    lui $a2, %hi(status_menu_member)
    lw $a2, %lo(status_menu_member)($a2)
    sw $ra, 0x30($sp)
    jal DrawMemberSummaryLow
     ori $a1, $zero, 0xE
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0x9
    ori $a2, $zero, 0x30
    ori $a3, $zero, 0x30
    lui $v1, %hi(status_menu_member)
    lw $v1, %lo(status_menu_member)($v1)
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
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x28
    ori $v0, $zero, 0x100
    sh $zero, 0x28($sp)
    sh $zero, 0x2A($sp)
    sh $v0, 0x2C($sp)
    jal DrawModeAdd
     sh $v0, 0x2E($sp)
    lw $ra, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine statmenu 801D01B4 TestMemberStatuses
# WHAT IT DOES: Draws the statuses as single signs, white for those the member has. Nothing is known to
#      reach it in the American release; the Japanese one draws its page with it.
# HOW: One text holds a sign for each element and then for each status. They stand in two rows of
#      thirteen; the last has its own place.
# Entry: the place, 0 for those he attacks with or 1 for those he is safe from. Exit: nothing.
.section .text.TestMemberStatuses, "ax", @progbits
.globl TestMemberStatuses
TestMemberStatuses:
    addiu $sp, $sp, -0x48
    sw $s4, 0x30($sp)
    addu $s4, $a0, $zero
    sw $s5, 0x34($sp)
    addu $s5, $a1, $zero
    sw $s2, 0x28($sp)
    addu $s2, $a2, $zero
    sw $s0, 0x20($sp)
    addu $s0, $zero, $zero
    sw $s6, 0x38($sp)
    ori $s6, $zero, 0x1
    sw $fp, 0x40($sp)
    addiu $fp, $s4, 0x6A
    sw $s3, 0x2C($sp)
    sll $s3, $s2, 5
    sw $s7, 0x3C($sp)
    addu $s7, $s5, $s3
    sw $ra, 0x44($sp)
    sw $s1, 0x24($sp)
    ori $v0, $zero, 0x13
.L801D0204:
    beq $s0, $v0, .L801D0338
     ori $a0, $zero, 0x8
    ori $a1, $zero, 0xB
    jal GetKernelText
     ori $a2, $zero, 0x8
    beq $s2, $zero, .L801D0230
     addu $t0, $v0, $zero
    beq $s2, $s6, .L801D0260
     ori $v0, $zero, 0x1A
    j .L801D0294
     nop
.L801D0230:
    lui $v1, %hi(status_menu_member)
    lw $v1, %lo(status_menu_member)($v1)
    nop
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEE0)
    addiu $at, $at, %lo(D_8009CEE0)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    j .L801D028C
     sllv $v0, $s6, $s0
.L801D0260:
    lui $v1, %hi(status_menu_member)
    lw $v1, %lo(status_menu_member)($v1)
    nop
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEE4)
    addiu $at, $at, %lo(D_8009CEE4)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    sllv $v0, $s2, $s0
.L801D028C:
    and $s1, $v1, $v0
    ori $v0, $zero, 0x1A
.L801D0294:
    beq $s0, $v0, .L801D0310
     lui $v0, 0x4EC4
    ori $v0, $v0, 0xEC4F
    mult $s0, $v0
    sra $v0, $s0, 31
    mfhi $t1
    sra $v1, $t1, 2
    subu $a2, $v1, $v0
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    subu $v0, $s0, $v0
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 1
    slti $v0, $s0, 0x14
    bne $v0, $zero, .L801D02E4
     addu $a0, $fp, $v1
    addiu $a0, $a0, -0xE
.L801D02E4:
    beq $a2, $zero, .L801D02F0
     addu $a1, $s5, $s3
    addiu $a1, $a1, 0x10
.L801D02F0:
    sltu $a2, $zero, $s1
    subu $a2, $zero, $a2
    sll $v0, $s0, 1
    addu $v0, $v0, $t0
    lbu $a3, 0x13($v0)
    lbu $v0, 0x12($v0)
    j .L801D032C
     andi $a2, $a2, 0x7
.L801D0310:
    addiu $a0, $s4, 0x112
    addiu $a1, $s7, 0x10
    sltu $a2, $zero, $s1
    subu $a2, $zero, $a2
    andi $a2, $a2, 0x7
    lbu $a3, 0x47($t0)
    lbu $v0, 0x46($t0)
.L801D032C:
    sll $a3, $a3, 8
    jal DrawMenuLetterLow
     or $a3, $a3, $v0
.L801D0338:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x1B
    bne $v0, $zero, .L801D0204
     ori $v0, $zero, 0x13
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

# @routine statmenu 801D037C DrawElementLetters
# WHAT IT DOES: Draws the elements as single signs, white for those that count. Nothing is known to reach
#      it in the American release; the Japanese one draws its page with it.
# HOW: The same text as for the statuses, which begins with the elements.
# Entry: the place, the kind: 0 attack, 1 halve, 2 invalid, 3 absorb. Exit: nothing.
.section .text.DrawElementLetters, "ax", @progbits
.globl DrawElementLetters
DrawElementLetters:
    addiu $sp, $sp, -0x40
    sw $s5, 0x34($sp)
    addu $s5, $a0, $zero
    sw $s6, 0x38($sp)
    addu $s6, $a1, $zero
    sw $s2, 0x28($sp)
    addu $s2, $a2, $zero
    sw $s0, 0x20($sp)
    addu $s0, $zero, $zero
    sw $s4, 0x30($sp)
    ori $s4, $zero, 0x1
    sw $s3, 0x2C($sp)
    ori $s3, $zero, 0x6A
    sw $ra, 0x3C($sp)
    sw $s1, 0x24($sp)
    ori $a0, $zero, 0x8
.L801D03BC:
    ori $a1, $zero, 0xB
    jal GetKernelText
     ori $a2, $zero, 0x8
    beq $s2, $s4, .L801D0438
     addu $a3, $v0, $zero
    slti $v0, $s2, 0x2
    beq $v0, $zero, .L801D03EC
     nop
    beq $s2, $zero, .L801D0408
     addu $a0, $s5, $s3
    j .L801D04CC
     nop
.L801D03EC:
    ori $v0, $zero, 0x2
    beq $s2, $v0, .L801D0468
     ori $v0, $zero, 0x3
    beq $s2, $v0, .L801D0498
     addu $a0, $s5, $s3
    j .L801D04CC
     nop
.L801D0408:
    lui $v1, %hi(status_menu_member)
    lw $v1, %lo(status_menu_member)($v1)
    nop
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(member_properties)
    addiu $at, $at, %lo(member_properties)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    j .L801D04C4
     sllv $v0, $s4, $s0
.L801D0438:
    lui $v1, %hi(status_menu_member)
    lw $v1, %lo(status_menu_member)($v1)
    nop
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEDA)
    addiu $at, $at, %lo(D_8009CEDA)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    j .L801D04C4
     sllv $v0, $s2, $s0
.L801D0468:
    lui $v1, %hi(status_menu_member)
    lw $v1, %lo(status_menu_member)($v1)
    nop
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEDC)
    addiu $at, $at, %lo(D_8009CEDC)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    j .L801D04C4
     sllv $v0, $s4, $s0
.L801D0498:
    lui $v1, %hi(status_menu_member)
    lw $v1, %lo(status_menu_member)($v1)
    nop
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEDE)
    addiu $at, $at, %lo(D_8009CEDE)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    sllv $v0, $s4, $s0
.L801D04C4:
    and $s1, $v1, $v0
    addu $a0, $s5, $s3
.L801D04CC:
    sll $a1, $s2, 4
    addu $a1, $s6, $a1
    sltu $a2, $zero, $s1
    subu $a2, $zero, $a2
    andi $a2, $a2, 0x7
    addiu $s3, $s3, 0xE
    sll $v0, $s0, 1
    addiu $s0, $s0, 0x1
    addu $v0, $v0, $a3
    lbu $a3, 0x1($v0)
    lbu $v0, 0x0($v0)
    sll $a3, $a3, 8
    jal DrawMenuLetterLow
     or $a3, $a3, $v0
    slti $v0, $s0, 0x9
    bne $v0, $zero, .L801D03BC
     ori $a0, $zero, 0x8
    lw $ra, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine statmenu 801D053C DrawStatusPropertiesLow
# WHAT IT DOES: Draws the page of the elements or that of the statuses.
# HOW: Writes all names, white for those that count, and goes to the next line at the right edge. The
#      second half of the statuses puts its packets into room of its own. In the Japanese release both
#      are one page, with a single sign for each element and each status.
# Entry: the place. Exit: nothing.
.section .text.DrawStatusPropertiesLow, "ax", @progbits
.globl DrawStatusPropertiesLow
DrawStatusPropertiesLow:
    addiu $sp, $sp, -0x40
    sw $s1, 0x24($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x28($sp)
    addu $s2, $a1, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    jal DrawElementLetters
     sw $s0, 0x20($sp)
    addu $a0, $s1, $zero
    addu $a1, $s2, $zero
    jal DrawElementLetters
     ori $a2, $zero, 0x1
    addu $a0, $s1, $zero
    addu $a1, $s2, $zero
    jal DrawElementLetters
     ori $a2, $zero, 0x2
    addu $a0, $s1, $zero
    addu $a1, $s2, $zero
    jal DrawElementLetters
     ori $a2, $zero, 0x3
    addu $a0, $s1, $zero
    addiu $s0, $s2, 0x44
    addu $a1, $s0, $zero
    jal TestMemberStatuses
     addu $a2, $zero, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal TestMemberStatuses
     ori $a2, $zero, 0x1
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3E
    addiu $s5, $sp, 0x18
    addu $a3, $s5, $zero
    ori $v0, $zero, 0xFF
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    sh $v0, 0x1C($sp)
    jal DrawModeAdd
     sh $v0, 0x1E($sp)
    addu $a0, $s1, $zero
    addiu $s4, $s2, 0x4
    addu $a1, $s4, $zero
    lui $s0, %hi(status_menu_texts)
    addiu $s0, $s0, %lo(status_menu_texts)
    addu $a2, $s0, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addiu $s3, $s1, 0x30
    addu $a0, $s3, $zero
    addu $a1, $s4, $zero
    addiu $s4, $s0, 0x14
    addu $a2, $s4, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addu $a0, $s3, $zero
    addiu $a1, $s2, 0x14
    addiu $a2, $s0, 0x28
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addu $a0, $s3, $zero
    addiu $a1, $s2, 0x24
    addiu $a2, $s0, 0x32
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addu $a0, $s3, $zero
    addiu $a1, $s2, 0x34
    addiu $a2, $s0, 0x3C
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addu $a0, $s1, $zero
    addiu $s1, $s2, 0x48
    addu $a1, $s1, $zero
    addiu $a2, $s0, 0xA
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addu $a0, $s3, $zero
    addu $a1, $s1, $zero
    addu $a2, $s4, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addu $a0, $s3, $zero
    addiu $a1, $s2, 0x68
    addiu $a2, $s0, 0x1E
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    jal DrawModeAdd
     addu $a3, $s5, $zero
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine statmenu 801D08F0 DrawStatusEquipmentLow
# WHAT IT DOES: Draws what the member wears.
# HOW: The names of the three things, and below weapon and armor their materia.
# Entry: the place. Exit: nothing.
.section .text.DrawStatusEquipmentLow, "ax", @progbits
.globl DrawStatusEquipmentLow
DrawStatusEquipmentLow:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addu $s4, $a0, $zero
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lui $a0, %hi(character_records)
    addiu $a0, $a0, %lo(character_records)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $s3, $v0, $a0
    lbu $a0, 0x1C($s3)
    addu $s2, $a1, $zero
    jal GetItemName
     addiu $a0, $a0, 0x80
    addiu $s0, $s4, 0x38
    addu $a0, $s0, $zero
    addu $a1, $s2, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lbu $a0, 0x1D($s3)
    jal GetItemName
     ori $a0, $a0, 0x100
    addu $a0, $s0, $zero
    addiu $a1, $s2, 0x20
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lbu $a0, 0x1E($s3)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L801D09CC
     addiu $s1, $s4, 0x10
    jal GetItemName
     addiu $a0, $a0, 0x120
    addu $a0, $s0, $zero
    addiu $a1, $s2, 0x40
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $s1, $s4, 0x10
.L801D09CC:
    addu $a0, $s1, $zero
    addiu $a1, $s2, 0x3
    lui $s0, %hi(D_801D1752)
    addiu $s0, $s0, %lo(D_801D1752)
    addu $a2, $s0, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addu $a0, $s1, $zero
    addiu $a1, $s2, 0x23
    addiu $a2, $s0, 0xA
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addu $a0, $s4, $zero
    addiu $a1, $s2, 0x43
    addiu $a2, $s0, 0x14
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addiu $s0, $s4, 0x30
    addu $a0, $s0, $zero
    addiu $a1, $s2, 0x10
    lbu $v0, 0x1C($s3)
    addiu $a3, $s3, 0x40
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(D_80073724)
    addiu $v0, $v0, %lo(D_80073724)
    jal DrawStatusMateriaSlotsLow
     addu $a2, $a2, $v0
    addu $a0, $s0, $zero
    addiu $a1, $s2, 0x30
    lbu $v0, 0x1D($s3)
    addiu $a3, $s3, 0x60
    sll $a2, $v0, 3
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(D_80071CB5)
    addiu $v0, $v0, %lo(D_80071CB5)
    jal DrawStatusMateriaSlotsLow
     addu $a2, $a2, $v0
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine statmenu 801D0A98 DrawStatusValuesLow
# WHAT IT DOES: Draws the member's six stats and the seven figures he fights with.
# HOW: The names first, then the numbers. A quarter of the dexterity is added to the armor's Defense%.
# Entry: the place. Exit: nothing.
.section .text.DrawStatusValuesLow, "ax", @progbits
.globl DrawStatusValuesLow
DrawStatusValuesLow:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    addiu $sp, $sp, -0x48
    sw $s2, 0x28($sp)
    addu $s2, $a0, $zero
    sw $fp, 0x40($sp)
    addu $fp, $a1, $zero
    sw $s3, 0x2C($sp)
    addu $s3, $zero, $zero
    sw $s1, 0x24($sp)
    lui $s1, %hi(D_801D16D0)
    addiu $s1, $s1, %lo(D_801D16D0)
    sw $s0, 0x20($sp)
    addu $s0, $fp, $zero
    sw $ra, 0x44($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $s5, 0x0($at)
.L801D0AF4:
    addu $a0, $s2, $zero
    addu $a1, $s0, $zero
    addu $a2, $s1, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addiu $s1, $s1, 0xA
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x6
    bne $v0, $zero, .L801D0AF4
     addiu $s0, $s0, 0xC
    addiu $s1, $s2, 0x4A
    addu $a0, $s1, $zero
    addu $a1, $fp, $zero
    ori $a3, $zero, 0x5
    addu $s3, $zero, $zero
    lui $v1, %hi(status_menu_member)
    lw $v1, %lo(status_menu_member)($v1)
    lui $s4, %hi(D_801D170C)
    addiu $s4, $s4, %lo(D_801D170C)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CE9E)
    addiu $at, $at, %lo(D_8009CE9E)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    ori $s0, $zero, 0x7
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    lui $v1, %hi(status_menu_member)
    lw $v1, %lo(status_menu_member)($v1)
    addiu $a1, $fp, 0xC
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEA2)
    addiu $at, $at, %lo(D_8009CEA2)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    ori $a3, $zero, 0x5
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    lui $v1, %hi(status_menu_member)
    lw $v1, %lo(status_menu_member)($v1)
    addiu $a1, $fp, 0x18
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CE9F)
    addiu $at, $at, %lo(D_8009CE9F)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    ori $a3, $zero, 0x5
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    lui $v1, %hi(status_menu_member)
    lw $v1, %lo(status_menu_member)($v1)
    addiu $a1, $fp, 0x24
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(member_records_at_mp)
    addiu $at, $at, %lo(member_records_at_mp)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    ori $a3, $zero, 0x5
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    lui $v1, %hi(status_menu_member)
    lw $v1, %lo(status_menu_member)($v1)
    addiu $a1, $fp, 0x30
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEA1)
    addiu $at, $at, %lo(D_8009CEA1)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    ori $a3, $zero, 0x5
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    addiu $a1, $fp, 0x3C
    ori $a3, $zero, 0x5
    lui $v1, %hi(status_menu_member)
    lw $v1, %lo(status_menu_member)($v1)
    addiu $fp, $fp, 0x4D
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEA3)
    addiu $at, $at, %lo(D_8009CEA3)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    addu $s1, $fp, $zero
    jal DrawNumberLow
     sw $s0, 0x10($sp)
.L801D0C88:
    addu $a0, $s2, $zero
    addu $a1, $s1, $zero
    addu $a2, $s4, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addiu $s4, $s4, 0xA
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x7
    bne $v0, $zero, .L801D0C88
     addiu $s1, $s1, 0xC
    addiu $s2, $s2, 0x4A
    addu $a0, $s2, $zero
    addu $a1, $fp, $zero
    ori $a3, $zero, 0x5
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    ori $s0, $zero, 0x7
    sll $t1, $v0, 4
    addu $t1, $t1, $v0
    sll $v0, $s5, 2
    sll $t1, $t1, 6
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $at, %hi(D_8009CEA4)
    addiu $at, $at, %lo(D_8009CEA4)
    addu $at, $at, $t1
    lhu $a2, 0x0($at)
    lui $at, %hi(D_8009CEA6)
    addiu $at, $at, %lo(D_8009CEA6)
    addu $at, $at, $t1
    lhu $s4, 0x0($at)
    lui $at, %hi(D_8009CEA2)
    addiu $at, $at, %lo(D_8009CEA2)
    addu $at, $at, $t1
    lbu $s1, 0x0($at)
    lui $at, %hi(D_8009CEA8)
    addiu $at, $at, %lo(D_8009CEA8)
    addu $at, $at, $t1
    lhu $s5, 0x0($at)
    lui $at, %hi(D_8009CEAA)
    addiu $at, $at, %lo(D_8009CEAA)
    addu $at, $at, $t1
    lhu $s6, 0x0($at)
    sll $t0, $v0, 5
    addu $t0, $t0, $v0
    sll $t0, $t0, 2
    lui $at, %hi(D_8009BDA4)
    addiu $at, $at, %lo(D_8009BDA4)
    addu $at, $at, $t0
    lbu $v1, 0x0($at)
    lui $at, %hi(D_8009BDA5)
    addiu $at, $at, %lo(D_8009BDA5)
    addu $at, $at, $t0
    lbu $t0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    sll $v1, $t0, 3
    addu $v1, $v1, $t0
    sll $v1, $v1, 2
    lui $at, %hi(D_80073710)
    addiu $at, $at, %lo(D_80073710)
    addu $at, $at, $v0
    lbu $s3, 0x0($at)
    lui $at, %hi(D_80071CB0)
    addiu $at, $at, %lo(D_80071CB0)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_80071CB1)
    addiu $at, $at, %lo(D_80071CB1)
    addu $at, $at, $v1
    lbu $s7, 0x0($at)
    srl $s1, $s1, 2
    sw $s0, 0x10($sp)
    jal DrawNumberLow
     addu $s1, $s1, $v0
    addu $a0, $s2, $zero
    addiu $a1, $fp, 0xC
    addu $a2, $s3, $zero
    ori $a3, $zero, 0x5
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    addiu $a1, $fp, 0x18
    addu $a2, $s4, $zero
    ori $a3, $zero, 0x5
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    addiu $a1, $fp, 0x24
    addu $a2, $s1, $zero
    ori $a3, $zero, 0x5
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    addiu $a1, $fp, 0x30
    addu $a2, $s5, $zero
    ori $a3, $zero, 0x5
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    addiu $a1, $fp, 0x3C
    addu $a2, $s6, $zero
    ori $a3, $zero, 0x5
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    addiu $a1, $fp, 0x48
    addu $a2, $s7, $zero
    ori $a3, $zero, 0x5
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    addiu $a3, $sp, 0x18
    ori $v0, $zero, 0xFF
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    sh $v0, 0x1C($sp)
    jal DrawModeAdd
     sh $v0, 0x1E($sp)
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

# @routine statmenu 801D0EB4 DrawStatusGaugesLow
# WHAT IT DOES: Draws the experience, the bar to the next level and the limit gauge.
# HOW: A full gauge changes its colour with the pictures. Otherwise its colour tells of sadness or fury.
# Entry: the number of the picture. Exit: nothing.
.section .text.DrawStatusGaugesLow, "ax", @progbits
.globl DrawStatusGaugesLow
DrawStatusGaugesLow:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    addiu $sp, $sp, -0x40
    sw $ra, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $s0, 0x0($at)
    nop
    sll $v0, $s0, 5
    addu $v0, $v0, $s0
    sll $a1, $v0, 2
    lui $at, %hi(D_8009BD97)
    addiu $at, $at, %lo(D_8009BD97)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L801D0F70
     addu $a2, $s0, $zero
    sra $v0, $a0, 1
    andi $v0, $v0, 0x7
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(status_menu_gauge_colours)
    addiu $at, $at, %lo(status_menu_gauge_colours)
    addu $at, $at, $v1
    lbu $t2, 0x0($at)
    lui $at, %hi(D_801D181D)
    addiu $at, $at, %lo(D_801D181D)
    addu $at, $at, $v1
    lbu $t1, 0x0($at)
    lui $at, %hi(D_801D181E)
    addiu $at, $at, %lo(D_801D181E)
    addu $at, $at, $v1
    lbu $t0, 0x0($at)
    j .L801D0FE4
     sll $v0, $a2, 5
.L801D0F70:
    lui $at, %hi(D_8009BDA7)
    addiu $at, $at, %lo(D_8009BDA7)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    andi $v0, $v1, 0x10
    beq $v0, $zero, .L801D0FB0
     andi $v0, $v1, 0x20
    lui $t2, %hi(status_menu_gauge_colours)
    lbu $t2, %lo(status_menu_gauge_colours)($t2)
    lui $t1, %hi(D_801D181D)
    lbu $t1, %lo(D_801D181D)($t1)
    lui $t0, %hi(D_801D181E)
    lbu $t0, %lo(D_801D181E)($t0)
    j .L801D0FE4
     sll $v0, $a2, 5
.L801D0FB0:
    beq $v0, $zero, .L801D0FD8
     ori $t2, $zero, 0x80
    lui $t2, %hi(D_801D1822)
    lbu $t2, %lo(D_801D1822)($t2)
    lui $t1, %hi(D_801D1823)
    lbu $t1, %lo(D_801D1823)($t1)
    lui $t0, %hi(D_801D1824)
    lbu $t0, %lo(D_801D1824)($t0)
    j .L801D0FE4
     sll $v0, $a2, 5
.L801D0FD8:
    ori $t1, $zero, 0x20
    ori $t0, $zero, 0x50
    sll $v0, $a2, 5
.L801D0FE4:
    addu $v0, $v0, $a2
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
    bgez $v0, .L801D101C
     ori $a0, $zero, 0xFD
    addiu $v0, $v0, 0xFF
.L801D101C:
    ori $a1, $zero, 0x33
    sra $a2, $v0, 8
    ori $a3, $zero, 0x6
    sw $t2, 0x10($sp)
    sw $t1, 0x14($sp)
    jal DrawShadedBarLow
     sw $t0, 0x18($sp)
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x9
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x94
    ori $a1, $zero, 0xB
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0xCE
    ori $a1, $zero, 0x1B
    ori $a3, $zero, 0x6
    sll $s1, $s0, 5
    addu $s1, $s1, $s0
    sll $s1, $s1, 2
    lui $at, %hi(D_8009BDA9)
    addiu $at, $at, %lo(D_8009BDA9)
    addu $at, $at, $s1
    lbu $a2, 0x0($at)
    ori $v0, $zero, 0x80
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x20
    sw $v0, 0x14($sp)
    jal DrawShadedBarLow
     sw $v0, 0x18($sp)
    ori $a0, $zero, 0xCD
    ori $a1, $zero, 0x1A
    ori $a2, $zero, 0x88
    ori $a3, $zero, 0x8
    ori $s3, $zero, 0x40
    ori $s2, $zero, 0x8
    ori $s0, $zero, 0x7
    sw $s3, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0x10A
    ori $a1, $zero, 0xD
    ori $a2, $zero, 0xF8
    ori $a3, $zero, 0x8
    sw $s2, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0x132
    ori $a1, $zero, 0x26
    ori $a2, $zero, 0xF8
    ori $a3, $zero, 0x8
    sw $s2, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0xC4
    ori $a1, $zero, 0xD
    lui $at, %hi(D_8009BDC4)
    addiu $at, $at, %lo(D_8009BDC4)
    addu $at, $at, $s1
    lw $a2, 0x0($at)
    ori $a3, $zero, 0xA
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    ori $a0, $zero, 0xEC
    ori $a1, $zero, 0x26
    lui $at, %hi(D_8009BE08)
    addiu $at, $at, %lo(D_8009BE08)
    addu $at, $at, $s1
    lw $a2, 0x0($at)
    ori $a3, $zero, 0xA
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x2C
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x94
    ori $a1, $zero, 0x26
    addu $a2, $v0, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x94
    ori $a1, $zero, 0x32
    lui $a2, %hi(D_801D1770)
    addiu $a2, $a2, %lo(D_801D1770)
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0xD4
    ori $a1, $zero, 0x32
    lui $at, %hi(D_8009BD96)
    addiu $at, $at, %lo(D_8009BD96)
    addu $at, $at, $s1
    lbu $a2, 0x0($at)
    ori $a3, $zero, 0x1
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    ori $a0, $zero, 0xFC
    ori $a1, $zero, 0x32
    ori $a2, $zero, 0x88
    ori $a3, $zero, 0x8
    sw $s3, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    addiu $a3, $sp, 0x20
    ori $v0, $zero, 0xFF
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    sh $v0, 0x24($sp)
    jal DrawModeAdd
     sh $v0, 0x26($sp)
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine statmenu 801D1228 DrawStatusCommandsLow
# WHAT IT DOES: Draws the window with the member's commands.
# HOW: Four below each other, in as many columns as he has. The columns after the first stand 8 further
#      right.
# Entry: the place. Exit: nothing.
.section .text.DrawStatusCommandsLow, "ax", @progbits
.globl DrawStatusCommandsLow
DrawStatusCommandsLow:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    addiu $sp, $sp, -0x70
    sw $ra, 0x6C($sp)
    sw $fp, 0x68($sp)
    sw $s7, 0x64($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sw $a0, 0x28($sp)
    sw $a1, 0x30($sp)
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $v0, %hi(memberBattleRecords)
    addiu $v0, $v0, %lo(memberBattleRecords)
    addu $s7, $v1, $v0
    lbu $fp, 0x21($s7)
    nop
    beq $fp, $zero, .L801D132C
     addu $s3, $zero, $zero
    slti $t0, $fp, 0x2
    sw $t0, 0x38($sp)
    ori $s4, $zero, 0x6
.L801D1298:
    addu $s1, $zero, $zero
    slt $v0, $zero, $s3
    subu $s6, $zero, $v0
    lw $t0, 0x28($sp)
    lw $s2, 0x30($sp)
    addu $s5, $t0, $s4
.L801D12B0:
    sll $v0, $s3, 2
    addu $v0, $s1, $v0
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addu $v1, $s7, $v1
    lbu $a1, 0x4C($v1)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D130C
     nop
    lw $t0, 0x38($sp)
    nop
    bne $t0, $zero, .L801D12EC
     addu $s0, $zero, $zero
    andi $s0, $s6, 0x8
.L801D12EC:
    ori $a0, $zero, 0x5
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a0, $s5, $s0
    addiu $a1, $s2, 0x7
    addu $a2, $v0, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
.L801D130C:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L801D12B0
     addiu $s2, $s2, 0xC
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $fp
    bne $v0, $zero, .L801D1298
     addiu $s4, $s4, 0x2C
.L801D132C:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x18
    ori $v0, $zero, 0xFF
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    sh $v0, 0x1C($sp)
    jal DrawModeAdd
     sh $v0, 0x1E($sp)
    addiu $s0, $sp, 0x20
    sll $v0, $fp, 1
    lw $a1, 0x28($sp)
    lw $a2, 0x30($sp)
    lui $at, %hi(D_801D17D2)
    addiu $at, $at, %lo(D_801D17D2)
    addu $at, $at, $v0
    lh $a3, 0x0($at)
    lui $v0, %hi(D_801D17E2)
    lh $v0, %lo(D_801D17E2)($v0)
    addu $a0, $s0, $zero
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    lw $ra, 0x6C($sp)
    lw $fp, 0x68($sp)
    lw $s7, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine statmenu 801D13C4 UpdateStatusScreen
# WHAT IT DOES: One picture of the status menu: draws the page and does what the buttons ask.
# HOW: Circle goes from page to page, L1 and R1 to the other members, Cross back to the main menu. There
#      are three pages, two in the Japanese release.
# Entry: the number of the picture. Exit: nothing.
.section .text.UpdateStatusScreen, "ax", @progbits
.globl UpdateStatusScreen
UpdateStatusScreen:
    addiu $sp, $sp, -0x30
    sw $s0, 0x20($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(menu_picture)
    lw $a0, %lo(menu_picture)($a0)
    sw $ra, 0x28($sp)
    jal DrawMenuTitleLow
     sw $s1, 0x24($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $v0, $zero, 0xFF
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x18
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    sh $v0, 0x1C($sp)
    jal DrawModeAdd
     sh $v0, 0x1E($sp)
    jal DrawStatusMemberLow
     nop
    lui $v1, %hi(status_page)
    lw $v1, %lo(status_page)($v1)
    nop
    beq $v1, $zero, .L801D1438
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D1464
     ori $a0, $zero, 0x26
    j .L801D1478
     addu $s1, $zero, $zero
.L801D1438:
    ori $a0, $zero, 0xB2
    jal DrawStatusCommandsLow
     ori $a1, $zero, 0x45
    ori $a0, $zero, 0xAA
    jal DrawStatusEquipmentLow
     ori $a1, $zero, 0x8B
    ori $a0, $zero, 0x24
    jal DrawStatusValuesLow
     ori $a1, $zero, 0x3D
    j .L801D146C
     nop
.L801D1464:
    jal DrawStatusPropertiesLow
     ori $a1, $zero, 0x49
.L801D146C:
    jal DrawStatusGaugesLow
     addu $a0, $s0, $zero
    addu $s1, $zero, $zero
.L801D1478:
    lui $s0, %hi(status_menu_window)
    addiu $s0, $s0, %lo(status_menu_window)
.L801D1480:
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addiu $s1, $s1, 0x1
    blez $s1, .L801D1480
     addiu $s0, $s0, 0x8
    jal GetMenuTransition
     nop
    bne $v0, $zero, .L801D1648
     nop
    lui $v1, %hi(status_page)
    lw $v1, %lo(status_page)($v1)
    nop
    beq $v1, $zero, .L801D14C8
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D14FC
     nop
    j .L801D1560
     nop
.L801D14C8:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D152C
     nop
    jal PlayStatusMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(status_page)
    sw $v0, %lo(status_page)($at)
    j .L801D1560
     nop
.L801D14FC:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D152C
     nop
    jal PlayStatusMenuSound
     ori $a0, $zero, 0x1
    lui $at, %hi(status_page)
    sw $zero, %lo(status_page)($at)
    j .L801D1560
     nop
.L801D152C:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D1560
     nop
    jal PlayStatusMenuSound
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x5
    jal StartMenuTransition
     addu $a1, $zero, $zero
    jal SetMenuScreen
     addu $a0, $zero, $zero
.L801D1560:
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x4
    beq $v0, $zero, .L801D15E0
     andi $v0, $v1, 0x8
    jal PlayStatusMenuSound
     ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
    ori $v1, $zero, 0xFF
.L801D1590:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(status_menu_member)
    sw $v0, %lo(status_menu_member)($at)
    bgez $v0, .L801D15B8
     nop
    lui $at, %hi(status_menu_member)
    sw $a1, %lo(status_menu_member)($at)
.L801D15B8:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $v1, .L801D1590
     nop
    j .L801D1648
     nop
.L801D15E0:
    beq $v0, $zero, .L801D1648
     nop
    jal PlayStatusMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
    ori $v1, $zero, 0xFF
.L801D15FC:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(status_menu_member)
    sw $v0, %lo(status_menu_member)($at)
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801D1628
     nop
    lui $at, %hi(status_menu_member)
    sw $zero, %lo(status_menu_member)($at)
.L801D1628:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $v1, .L801D15FC
     nop
.L801D1648:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine statmenu 801D1660 StatusMenuClose
# WHAT IT DOES: Nothing. The menu has a routine for its end, and there is nothing to do.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.StatusMenuClose, "ax", @progbits
.globl StatusMenuClose
StatusMenuClose:
    jr $ra
     nop
