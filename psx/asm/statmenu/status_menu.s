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
    lui $at, %hi(D_8009D890)
    addiu $at, $at, %lo(D_8009D890)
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
    lui $at, %hi(D_8009D894)
    addiu $at, $at, %lo(D_8009D894)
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
    lui $at, %hi(D_8009D88A)
    addiu $at, $at, %lo(D_8009D88A)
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
    lui $at, %hi(D_8009D88C)
    addiu $at, $at, %lo(D_8009D88C)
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
    lui $at, %hi(D_8009D88E)
    addiu $at, $at, %lo(D_8009D88E)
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
    addiu $sp, $sp, -0x38
    sw $s7, 0x2C($sp)
    addu $s7, $a0, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    lui $v1, %hi(status_page)
    lw $v1, %lo(status_page)($v1)
    ori $v0, $zero, 0x1
    sw $ra, 0x34($sp)
    sw $fp, 0x30($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $v1, $v0, .L801D0594
     sw $s0, 0x10($sp)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D079C
     addiu $s7, $s7, -0x10
    j .L801D0930
     nop
.L801D0594:
    addiu $a0, $s7, -0x10
    addiu $a1, $s3, -0x10
    lui $s0, %hi(status_menu_texts)
    addiu $s0, $s0, %lo(status_menu_texts)
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addu $a0, $s7, $zero
    addu $a1, $s3, $zero
    addiu $a2, $s0, 0x1E
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addu $a0, $s7, $zero
    addiu $a1, $s3, 0x22
    addiu $a2, $s0, 0x3C
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addu $a0, $s7, $zero
    addiu $a1, $s3, 0x44
    addiu $a2, $s0, 0x4B
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addu $a0, $s7, $zero
    addiu $a1, $s3, 0x66
    addiu $a2, $s0, 0x5A
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addu $s2, $zero, $zero
    addu $fp, $s3, $zero
.L801D0608:
    addiu $s1, $s7, 0x2D
    addu $s3, $zero, $zero
    addu $s5, $zero, $zero
    addu $s4, $fp, $zero
.L801D0618:
    ori $t0, $zero, 0x1
    beq $s2, $t0, .L801D068C
     sllv $a0, $t0, $s3
    slti $v0, $s2, 0x2
    beq $v0, $zero, .L801D0640
     nop
    beq $s2, $zero, .L801D065C
     nop
    j .L801D071C
     nop
.L801D0640:
    ori $v0, $zero, 0x2
    beq $s2, $v0, .L801D06BC
     ori $v0, $zero, 0x3
    beq $s2, $v0, .L801D06EC
     nop
    j .L801D071C
     nop
.L801D065C:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(member_properties)
    addiu $at, $at, %lo(member_properties)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    j .L801D071C
     and $s6, $v0, $a0
.L801D068C:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D88A)
    addiu $at, $at, %lo(D_8009D88A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    j .L801D071C
     and $s6, $v0, $a0
.L801D06BC:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D88C)
    addiu $at, $at, %lo(D_8009D88C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    j .L801D071C
     and $s6, $v0, $a0
.L801D06EC:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D88E)
    addiu $at, $at, %lo(D_8009D88E)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    and $s6, $v0, $a0
.L801D071C:
    lui $v0, %hi(status_element_names)
    addiu $v0, $v0, %lo(status_element_names)
    addu $s0, $s5, $v0
    jal GetTextWidthLow
     addu $a0, $s0, $zero
    addu $v0, $v0, $s1
    slti $v0, $v0, 0x15F
    bne $v0, $zero, .L801D0748
     nop
    addiu $s4, $s4, 0xE
    addiu $s1, $s7, 0x2D
.L801D0748:
    addu $a0, $s1, $zero
    addu $a1, $s4, $zero
    addu $a2, $s0, $zero
    sltu $a3, $zero, $s6
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
    jal GetTextWidthLow
     addu $a0, $s0, $zero
    addiu $v1, $s1, 0xA
    addu $s1, $v1, $v0
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x9
    bne $v0, $zero, .L801D0618
     addiu $s5, $s5, 0xA
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L801D0608
     addiu $fp, $fp, 0x22
    j .L801D0930
     nop
.L801D079C:
    addiu $s3, $s3, -0x2
    addiu $a0, $s7, -0xE
    addiu $a1, $s3, -0xE
    lui $s0, %hi(D_801D1BF3)
    addiu $s0, $s0, %lo(D_801D1BF3)
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addiu $s1, $s7, -0xA
    addu $a0, $s1, $zero
    addu $a1, $s3, $zero
    addiu $a2, $s0, 0xF
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addu $a0, $s1, $zero
    addiu $a1, $s3, 0x48
    addiu $a2, $s0, 0x1E
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addu $s2, $zero, $zero
    addu $fp, $s3, $zero
.L801D07F0:
    ori $t0, $zero, 0x1
    bne $s2, $t0, .L801D0820
     addiu $s1, $s7, 0x23
    jal PacketPlaceKeep
     nop
    lui $a0, %hi(menu_picture)
    lw $a0, %lo(menu_picture)($a0)
    lui $v0, %hi(status_menu_packets)
    addiu $v0, $v0, %lo(status_menu_packets)
    sll $a0, $a0, 13
    jal PacketPlaceSet
     addu $a0, $a0, $v0
.L801D0820:
    addu $s3, $zero, $zero
    addu $s5, $zero, $zero
    addu $s4, $fp, $zero
.L801D082C:
    ori $v0, $zero, 0x13
    beq $s3, $v0, .L801D0908
     ori $t0, $zero, 0x1
    beq $s2, $zero, .L801D0850
     sllv $a0, $t0, $s3
    beq $s2, $t0, .L801D0880
     nop
    j .L801D08B0
     nop
.L801D0850:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D890)
    addiu $at, $at, %lo(D_8009D890)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    j .L801D08B0
     and $s6, $v0, $a0
.L801D0880:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D894)
    addiu $at, $at, %lo(D_8009D894)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    and $s6, $v0, $a0
.L801D08B0:
    lui $v0, %hi(status_names)
    addiu $v0, $v0, %lo(status_names)
    addu $s0, $s5, $v0
    jal GetTextWidthLow
     addu $a0, $s0, $zero
    addu $v0, $v0, $s1
    slti $v0, $v0, 0x15F
    bne $v0, $zero, .L801D08DC
     nop
    addiu $s4, $s4, 0xE
    addiu $s1, $s7, 0x23
.L801D08DC:
    addu $a0, $s1, $zero
    addu $a1, $s4, $zero
    addu $a2, $s0, $zero
    sltu $a3, $zero, $s6
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
    jal GetTextWidthLow
     addu $a0, $s0, $zero
    addiu $v1, $s1, 0x6
    addu $s1, $v1, $v0
.L801D0908:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x1B
    bne $v0, $zero, .L801D082C
     addiu $s5, $s5, 0x14
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801D07F0
     addiu $fp, $fp, 0x48
    jal PacketPlaceRestore
     nop
.L801D0930:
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

# @routine statmenu 801D0B74 DrawStatusEquipmentLow
# WHAT IT DOES: Draws what the member wears.
# HOW: The names of the three things, and below weapon and armor their materia.
# Entry: the place. Exit: nothing.
.section .text.DrawStatusEquipmentLow, "ax", @progbits
.globl DrawStatusEquipmentLow
DrawStatusEquipmentLow:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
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
    addu $s2, $v0, $a0
    lbu $a0, 0x1C($s2)
    addu $s3, $a1, $zero
    jal GetItemName
     addiu $a0, $a0, 0x80
    addiu $s0, $s4, 0x38
    addu $a0, $s0, $zero
    addu $a1, $s3, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lbu $a0, 0x1D($s2)
    jal GetItemName
     ori $a0, $a0, 0x100
    addu $a0, $s0, $zero
    addiu $s5, $s3, 0x20
    addu $a1, $s5, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lbu $a0, 0x1E($s2)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L801D0C58
     addiu $s1, $s4, 0x10
    jal GetItemName
     addiu $a0, $a0, 0x120
    addu $a0, $s0, $zero
    addiu $a1, $s3, 0x40
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $s1, $s4, 0x10
.L801D0C58:
    addu $a0, $s1, $zero
    addu $a1, $s3, $zero
    lui $s0, %hi(D_801D1D3D)
    addiu $s0, $s0, %lo(D_801D1D3D)
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addu $a0, $s1, $zero
    addu $a1, $s5, $zero
    addiu $a2, $s0, 0xF
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addu $a0, $s1, $zero
    addiu $a1, $s3, 0x40
    addiu $a2, $s0, 0x1E
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addiu $s0, $s4, 0x30
    addu $a0, $s0, $zero
    addiu $a1, $s3, 0x10
    lbu $v0, 0x1C($s2)
    addiu $a3, $s2, 0x40
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(D_800738BC)
    addiu $v0, $v0, %lo(D_800738BC)
    jal DrawStatusMateriaSlotsLow
     addu $a2, $a2, $v0
    addu $a0, $s0, $zero
    addiu $a1, $s3, 0x30
    lbu $v0, 0x1D($s2)
    addiu $a3, $s2, 0x60
    sll $a2, $v0, 3
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(D_80071E4D)
    addiu $v0, $v0, %lo(D_80071E4D)
    jal DrawStatusMateriaSlotsLow
     addu $a2, $a2, $v0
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

# @routine statmenu 801D0D28 DrawStatusValuesLow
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
    lui $s1, %hi(D_801D1C7A)
    addiu $s1, $s1, %lo(D_801D1C7A)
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
.L801D0D84:
    addu $a0, $s2, $zero
    addiu $a1, $s0, -0x2
    addu $a2, $s1, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addiu $s1, $s1, 0xF
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x6
    bne $v0, $zero, .L801D0D84
     addiu $s0, $s0, 0xC
    addiu $s1, $s2, 0x4A
    addu $a0, $s1, $zero
    addu $a1, $fp, $zero
    ori $a3, $zero, 0x5
    addu $s3, $zero, $zero
    lui $v1, %hi(status_menu_member)
    lw $v1, %lo(status_menu_member)($v1)
    lui $s4, %hi(D_801D1CD4)
    addiu $s4, $s4, %lo(D_801D1CD4)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009D84E)
    addiu $at, $at, %lo(D_8009D84E)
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
    lui $at, %hi(D_8009D852)
    addiu $at, $at, %lo(D_8009D852)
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
    lui $at, %hi(D_8009D84F)
    addiu $at, $at, %lo(D_8009D84F)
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
    lui $at, %hi(D_8009D851)
    addiu $at, $at, %lo(D_8009D851)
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
    lui $at, %hi(D_8009D853)
    addiu $at, $at, %lo(D_8009D853)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    addu $s1, $fp, $zero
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
.L801D0F40:
    addu $a0, $s2, $zero
    addiu $a1, $s1, -0x2
    addu $a2, $s4, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addiu $s4, $s4, 0xF
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x7
    bne $v0, $zero, .L801D0F40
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
    lui $at, %hi(D_8009D854)
    addiu $at, $at, %lo(D_8009D854)
    addu $at, $at, $t1
    lhu $a2, 0x0($at)
    lui $at, %hi(D_8009D856)
    addiu $at, $at, %lo(D_8009D856)
    addu $at, $at, $t1
    lhu $s4, 0x0($at)
    lui $at, %hi(D_8009D852)
    addiu $at, $at, %lo(D_8009D852)
    addu $at, $at, $t1
    lbu $s1, 0x0($at)
    lui $at, %hi(D_8009D858)
    addiu $at, $at, %lo(D_8009D858)
    addu $at, $at, $t1
    lhu $s5, 0x0($at)
    lui $at, %hi(D_8009D85A)
    addiu $at, $at, %lo(D_8009D85A)
    addu $at, $at, $t1
    lhu $s6, 0x0($at)
    sll $t0, $v0, 5
    addu $t0, $t0, $v0
    sll $t0, $t0, 2
    lui $at, %hi(D_8009C754)
    addiu $at, $at, %lo(D_8009C754)
    addu $at, $at, $t0
    lbu $v1, 0x0($at)
    lui $at, %hi(D_8009C755)
    addiu $at, $at, %lo(D_8009C755)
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
    lui $at, %hi(D_800738A8)
    addiu $at, $at, %lo(D_800738A8)
    addu $at, $at, $v0
    lbu $s3, 0x0($at)
    lui $at, %hi(D_80071E48)
    addiu $at, $at, %lo(D_80071E48)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_80071E49)
    addiu $at, $at, %lo(D_80071E49)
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

# @routine statmenu 801D116C DrawStatusGaugesLow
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
    lui $at, %hi(D_8009C747)
    addiu $at, $at, %lo(D_8009C747)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L801D1228
     addu $a2, $s0, $zero
    sra $v0, $a0, 1
    andi $v0, $v0, 0x7
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(status_menu_gauge_colours)
    addiu $at, $at, %lo(status_menu_gauge_colours)
    addu $at, $at, $v1
    lbu $t2, 0x0($at)
    lui $at, %hi(D_801D1DCD)
    addiu $at, $at, %lo(D_801D1DCD)
    addu $at, $at, $v1
    lbu $t1, 0x0($at)
    lui $at, %hi(D_801D1DCE)
    addiu $at, $at, %lo(D_801D1DCE)
    addu $at, $at, $v1
    lbu $t0, 0x0($at)
    j .L801D129C
     sll $v0, $a2, 5
.L801D1228:
    lui $at, %hi(D_8009C757)
    addiu $at, $at, %lo(D_8009C757)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    andi $v0, $v1, 0x10
    beq $v0, $zero, .L801D1268
     andi $v0, $v1, 0x20
    lui $t2, %hi(status_menu_gauge_colours)
    lbu $t2, %lo(status_menu_gauge_colours)($t2)
    lui $t1, %hi(D_801D1DCD)
    lbu $t1, %lo(D_801D1DCD)($t1)
    lui $t0, %hi(D_801D1DCE)
    lbu $t0, %lo(D_801D1DCE)($t0)
    j .L801D129C
     sll $v0, $a2, 5
.L801D1268:
    beq $v0, $zero, .L801D1290
     ori $t2, $zero, 0x80
    lui $t2, %hi(D_801D1DD2)
    lbu $t2, %lo(D_801D1DD2)($t2)
    lui $t1, %hi(D_801D1DD3)
    lbu $t1, %lo(D_801D1DD3)($t1)
    lui $t0, %hi(D_801D1DD4)
    lbu $t0, %lo(D_801D1DD4)($t0)
    j .L801D129C
     sll $v0, $a2, 5
.L801D1290:
    ori $t1, $zero, 0x20
    ori $t0, $zero, 0x50
    sll $v0, $a2, 5
.L801D129C:
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C747)
    addiu $at, $at, %lo(D_8009C747)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    bgez $v0, .L801D12D4
     ori $a0, $zero, 0xFD
    addiu $v0, $v0, 0xFF
.L801D12D4:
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
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x2C
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x94
    ori $a1, $zero, 0x24
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x94
    ori $a1, $zero, 0x30
    lui $a2, %hi(D_801D1D6A)
    addiu $a2, $a2, %lo(D_801D1D6A)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0xCE
    ori $a1, $zero, 0x1B
    ori $a3, $zero, 0x6
    sll $s1, $s0, 5
    addu $s1, $s1, $s0
    sll $s1, $s1, 2
    lui $at, %hi(D_8009C759)
    addiu $at, $at, %lo(D_8009C759)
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
    lui $at, %hi(D_8009C774)
    addiu $at, $at, %lo(D_8009C774)
    addu $at, $at, $s1
    lw $a2, 0x0($at)
    ori $a3, $zero, 0xA
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    ori $a0, $zero, 0xEC
    ori $a1, $zero, 0x26
    lui $at, %hi(D_8009C7B8)
    addiu $at, $at, %lo(D_8009C7B8)
    addu $at, $at, $s1
    lw $a2, 0x0($at)
    ori $a3, $zero, 0xA
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    ori $a0, $zero, 0xD4
    ori $a1, $zero, 0x32
    lui $at, %hi(D_8009C746)
    addiu $at, $at, %lo(D_8009C746)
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

# @routine statmenu 801D14E0 DrawStatusCommandsLow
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
    beq $fp, $zero, .L801D15E4
     addu $s3, $zero, $zero
    slti $t0, $fp, 0x2
    sw $t0, 0x38($sp)
    ori $s4, $zero, 0x6
.L801D1550:
    addu $s1, $zero, $zero
    slt $v0, $zero, $s3
    subu $s6, $zero, $v0
    lw $t0, 0x28($sp)
    lw $s2, 0x30($sp)
    addu $s5, $t0, $s4
.L801D1568:
    sll $v0, $s3, 2
    addu $v0, $s1, $v0
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addu $v1, $s7, $v1
    lbu $a1, 0x4C($v1)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D15C4
     nop
    lw $t0, 0x38($sp)
    nop
    bne $t0, $zero, .L801D15A4
     addu $s0, $zero, $zero
    andi $s0, $s6, 0x8
.L801D15A4:
    ori $a0, $zero, 0x5
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a0, $s5, $s0
    addiu $a1, $s2, 0x5
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
.L801D15C4:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L801D1568
     addiu $s2, $s2, 0xC
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $fp
    bne $v0, $zero, .L801D1550
     addiu $s4, $s4, 0x2C
.L801D15E4:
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
    lui $at, %hi(D_801D1D82)
    addiu $at, $at, %lo(D_801D1D82)
    addu $at, $at, $v0
    lh $a3, 0x0($at)
    lui $v0, %hi(D_801D1D92)
    lh $v0, %lo(D_801D1D92)($v0)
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

# @routine statmenu 801D167C UpdateStatusScreen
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
    lui $v0, %hi(status_page)
    lw $v0, %lo(status_page)($v0)
    nop
    bne $v0, $zero, .L801D1708
     ori $a0, $zero, 0xB2
    jal DrawStatusCommandsLow
     ori $a1, $zero, 0x45
    ori $a0, $zero, 0xAA
    jal DrawStatusEquipmentLow
     ori $a1, $zero, 0x8D
    ori $a0, $zero, 0x24
    jal DrawStatusValuesLow
     ori $a1, $zero, 0x3D
    j .L801D1720
     nop
.L801D1708:
    bltz $v0, .L801D1728
     slti $v0, $v0, 0x3
    beq $v0, $zero, .L801D1728
     ori $a0, $zero, 0x26
    jal DrawStatusPropertiesLow
     ori $a1, $zero, 0x4D
.L801D1720:
    jal DrawStatusGaugesLow
     addu $a0, $s0, $zero
.L801D1728:
    addu $s1, $zero, $zero
    lui $s0, %hi(status_menu_window)
    addiu $s0, $s0, %lo(status_menu_window)
.L801D1734:
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addiu $s1, $s1, 0x1
    blez $s1, .L801D1734
     addiu $s0, $s0, 0x8
    jal GetMenuTransition
     nop
    bne $v0, $zero, .L801D1948
     ori $s0, $zero, 0x1
    lui $v1, %hi(status_page)
    lw $v1, %lo(status_page)($v1)
    nop
    beq $v1, $s0, .L801D17C8
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D1784
     nop
    beq $v1, $zero, .L801D1798
     nop
    j .L801D1860
     nop
.L801D1784:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D17FC
     nop
    j .L801D1860
     nop
.L801D1798:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D182C
     nop
    jal PlayStatusMenuSound
     ori $a0, $zero, 0x1
    lui $at, %hi(status_page)
    sw $s0, %lo(status_page)($at)
    j .L801D1860
     nop
.L801D17C8:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D182C
     nop
    jal PlayStatusMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x2
    lui $at, %hi(status_page)
    sw $v0, %lo(status_page)($at)
    j .L801D1860
     nop
.L801D17FC:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D182C
     nop
    jal PlayStatusMenuSound
     ori $a0, $zero, 0x1
    lui $at, %hi(status_page)
    sw $zero, %lo(status_page)($at)
    j .L801D1860
     nop
.L801D182C:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D1860
     nop
    jal PlayStatusMenuSound
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x5
    jal StartMenuTransition
     addu $a1, $zero, $zero
    jal SetMenuScreen
     addu $a0, $zero, $zero
.L801D1860:
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x4
    beq $v0, $zero, .L801D18E0
     andi $v0, $v1, 0x8
    jal PlayStatusMenuSound
     ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
    ori $v1, $zero, 0xFF
.L801D1890:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(status_menu_member)
    sw $v0, %lo(status_menu_member)($at)
    bgez $v0, .L801D18B8
     nop
    lui $at, %hi(status_menu_member)
    sw $a1, %lo(status_menu_member)($at)
.L801D18B8:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $v1, .L801D1890
     nop
    j .L801D1948
     nop
.L801D18E0:
    beq $v0, $zero, .L801D1948
     nop
    jal PlayStatusMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
    ori $v1, $zero, 0xFF
.L801D18FC:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(status_menu_member)
    sw $v0, %lo(status_menu_member)($at)
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801D1928
     nop
    lui $at, %hi(status_menu_member)
    sw $zero, %lo(status_menu_member)($at)
.L801D1928:
    lui $v0, %hi(status_menu_member)
    lw $v0, %lo(status_menu_member)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $v1, .L801D18FC
     nop
.L801D1948:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine statmenu 801D1960 StatusMenuClose
# WHAT IT DOES: Nothing. The menu has a routine for its end, and there is nothing to do.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.StatusMenuClose, "ax", @progbits
.globl StatusMenuClose
StatusMenuClose:
    jr $ra
     nop
