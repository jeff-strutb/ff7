# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine itemmenu 801D031C ListKeyItems
# WHAT IT DOES: Makes the list of the key items the party has.
# HOW: The saved game has one bit for each. The rest of the list is filled with 255.
# Entry: nothing. Exit: key_item_list.
.section .text.ListKeyItems, "ax", @progbits
.globl ListKeyItems
ListKeyItems:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    lui $a2, %hi(key_item_list)
    addiu $a2, $a2, %lo(key_item_list)
.L801D032C:
    bgez $a0, .L801D0338
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x7
.L801D0338:
    sra $v0, $v0, 3
    lui $at, %hi(D_8009C918)
    addiu $at, $at, %lo(D_8009C918)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    andi $v1, $a0, 0x7
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D036C
     nop
    sb $a0, 0x0($a2)
    addiu $a2, $a2, 0x1
    addiu $a1, $a1, 0x1
.L801D036C:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x40
    bne $v0, $zero, .L801D032C
     nop
    slti $v0, $a1, 0x40
    beq $v0, $zero, .L801D03AC
     nop
    ori $v1, $zero, 0xFF
.L801D038C:
    lui $at, %hi(key_item_list)
    addiu $at, $at, %lo(key_item_list)
    addu $at, $at, $a1
    sb $v1, 0x0($at)
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x40
    bne $v0, $zero, .L801D038C
     nop
.L801D03AC:
    jr $ra
     nop

# @routine itemmenu 801D0BA0 OpenItemMenu
# WHAT IT DOES: Opens the item menu.
# HOW: Sets up three cursors, makes the list of key items and starts in the list of items.
# Entry: nothing. Exit: nothing.
.section .text.OpenItemMenu, "ax", @progbits
.globl OpenItemMenu
OpenItemMenu:
    addiu $sp, $sp, -0x48
    sw $s2, 0x40($sp)
    lui $s2, %hi(item_menu_cursors)
    addiu $s2, $s2, %lo(item_menu_cursors)
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x3
    sw $s0, 0x38($sp)
    ori $s0, $zero, 0x1
    sw $s1, 0x3C($sp)
    ori $s1, $zero, 0x3
    sw $ra, 0x44($sp)
    lui $at, %hi(item_menu_step)
    sw $s0, %lo(item_menu_step)($at)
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
    addiu $a0, $s2, 0x12
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x2
    ori $v0, $zero, 0xA
    ori $v1, $zero, 0x2
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0xA0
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
    addiu $a0, $s2, 0x24
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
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
    jal ListKeyItems
     nop
    lw $ra, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine itemmenu 801D0CB0 MemberHasFullHp
# WHAT IT DOES: Tells whether a member of the party has all his hit points.
# HOW: Compares them with the most he can have.
# Entry: the member. Exit: 1 if so, else 0.
.section .text.MemberHasFullHp, "ax", @progbits
.globl MemberHasFullHp
MemberHasFullHp:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAE)
    addiu $at, $at, %lo(D_8009CEAE)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    nop
    xor $v0, $v0, $v1
    jr $ra
     sltiu $v0, $v0, 0x1

# @routine itemmenu 801D0D28 KnowsAllLowerLimits
# WHAT IT DOES: Tells whether a character knows all his limit breaks but the last one.
# HOW: Makes the bits of all he can learn, without the one of the manual, and compares.
# Entry: the character. Exit: 1 if so, else 0.
.section .text.KnowsAllLowerLimits, "ax", @progbits
.globl KnowsAllLowerLimits
KnowsAllLowerLimits:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $s4, 0x20($sp)
    ori $s4, $zero, 0x7F
    sw $s3, 0x1C($sp)
    ori $s3, $zero, 0x1
    sw $ra, 0x24($sp)
    addu $a0, $s2, $zero
.L801D0D5C:
    jal GetCharacterLimitAttack
     addu $a1, $s0, $zero
    beq $v0, $s4, .L801D0D70
     sllv $v0, $s3, $s0
    or $s1, $s1, $v0
.L801D0D70:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801D0D5C
     addu $a0, $s2, $zero
    addiu $v1, $zero, -0x201
    sll $v0, $s2, 5
    addu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDAA)
    addiu $at, $at, %lo(D_8009BDAA)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    and $s1, $s1, $v1
    xor $v0, $v0, $s1
    sltiu $v0, $v0, 0x1
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine itemmenu 801D0DD0 GetMenuItemRestrictions
# WHAT IT DOES: Gives what cannot be done with an item here.
# HOW: The kernel's answer, and two items depend on the place: the Save Crystal needs a bit in the saved
#      game, and a tent cannot be used where saving is locked.
# Entry: the item. Exit: the bits; 4: it cannot be used in the menu.
.section .text.GetMenuItemRestrictions, "ax", @progbits
.globl GetMenuItemRestrictions
GetMenuItemRestrictions:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal GetItemRestrictions
     addu $s0, $a0, $zero
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x46
    beq $s0, $v0, .L801D0E1C
     ori $v0, $zero, 0x62
    bne $s0, $v0, .L801D0E3C
     addu $v0, $v1, $zero
    lui $v0, %hi(D_8009CC38)
    lbu $v0, %lo(D_8009CC38)($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L801D0E3C
     addu $v0, $v1, $zero
    j .L801D0E38
     ori $v1, $v1, 0x4
.L801D0E1C:
    lui $v0, %hi(locked_menu_items)
    lhu $v0, %lo(locked_menu_items)($v0)
    nop
    andi $v0, $v0, 0x200
    beq $v0, $zero, .L801D0E3C
     addu $v0, $v1, $zero
    ori $v1, $v1, 0x4
.L801D0E38:
    addu $v0, $v1, $zero
.L801D0E3C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine itemmenu 801D0E50 SetItemMessage
# WHAT IT DOES: Copies a text into the place for messages.
# HOW: Always 80 bytes, longer than the text.
# Entry: the text. Exit: item_menu_message.
.section .text.SetItemMessage, "ax", @progbits
.globl SetItemMessage
SetItemMessage:
    addu $v1, $zero, $zero
.L801D0E54:
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(item_menu_message)
    addiu $at, $at, %lo(item_menu_message)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x50
    bne $v0, $zero, .L801D0E54
     addiu $a0, $a0, 0x1
    jr $ra
     nop

# @routine itemmenu 801D0E84 RunItemMenu
# WHAT IT DOES: One picture of the item menu: draws all of it and does what the buttons ask.
# HOW: item_menu_step says which part has the cursor; the cursors before it blink. Lists are drawn inside a
#      smaller part of the picture, so that they can move by less than a line. Each item that can be used
#      here has its own case. When the last one is gone, the cursor goes back to the list. In the Japanese
#      release the list has two columns, and the party is seen only while somebody is chosen: its window
#      slides in from the side the item is not on. The item 103 does nothing special there.
# Entry: the number of the picture. Exit: nothing, though the code was compiled as if there were a result.
.section .text.RunItemMenu, "ax", @progbits
.globl RunItemMenu
RunItemMenu:
    addiu $sp, $sp, -0x98
    sw $s7, 0x8C($sp)
    addu $s7, $a0, $zero
    lui $a0, %hi(menu_picture)
    lw $a0, %lo(menu_picture)($a0)
    sw $ra, 0x94($sp)
    sw $fp, 0x90($sp)
    sw $s6, 0x88($sp)
    sw $s5, 0x84($sp)
    sw $s4, 0x80($sp)
    sw $s3, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    jal DrawMenuTitleLow
     sw $s0, 0x70($sp)
    lui $v1, %hi(item_menu_step)
    lw $v1, %lo(item_menu_step)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801D1118
     nop
    lui $v0, %hi(D_801D3FE0)
    lb $v0, %lo(D_801D3FE0)($v0)
    nop
    bne $v0, $zero, .L801D0F08
     nop
    lui $v1, %hi(item_menu_wait)
    lw $v1, %lo(item_menu_wait)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    j .L801D0F24
     addiu $v0, $v0, 0xB6
.L801D0F08:
    lui $v1, %hi(item_menu_wait)
    lw $v1, %lo(item_menu_wait)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $zero, $v0
.L801D0F24:
    sw $v0, 0x50($sp)
    lui $v0, %hi(item_menu_wait)
    lw $v0, %lo(item_menu_wait)($v0)
    nop
    bne $v0, $zero, .L801D0FE4
     addu $s0, $zero, $zero
    lui $v0, %hi(D_801D3FE1)
    lb $v0, %lo(D_801D3FE1)($v0)
    lui $v1, %hi(D_801D3FD8)
    lh $v1, %lo(D_801D3FD8)($v1)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(D_801D3FE0)
    lb $v1, %lo(D_801D3FE0)($v1)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(item_stock)
    addiu $at, $at, %lo(item_stock)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    andi $v1, $v0, 0x1FF
    ori $v0, $zero, 0x6
    beq $v1, $v0, .L801D0F98
     lui $v0, 0x5555
    ori $v0, $zero, 0x46
    bne $v1, $v0, .L801D0FC0
     lui $v0, 0x5555
.L801D0F98:
    ori $v0, $v0, 0x5556
    mult $s7, $v0
    lw $a0, 0x50($sp)
    sra $v1, $s7, 31
    mfhi $t0
    subu $v1, $t0, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801D0FCC
     subu $v0, $s7, $v0
.L801D0FC0:
    lui $v0, %hi(D_801D3FF3)
    lb $v0, %lo(D_801D3FF3)($v0)
    lw $a0, 0x50($sp)
.L801D0FCC:
    sll $a1, $v0, 3
    subu $a1, $a1, $v0
    sll $a1, $a1, 3
    jal DrawWindowHand
     addiu $a1, $a1, 0x4B
    addu $s0, $zero, $zero
.L801D0FE4:
    ori $s6, $zero, 0x30
    ori $s5, $zero, 0x100
    ori $s1, $zero, 0xD
    ori $s4, $zero, 0x38
    ori $s3, $zero, 0x36
    ori $s2, $zero, 0x3B
.L801D0FFC:
    lui $at, %hi(D_8009C21F)
    addiu $at, $at, %lo(D_8009C21F)
    addu $at, $at, $s1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L801D107C
     addu $a1, $s2, $zero
    lw $t0, 0x50($sp)
    addu $a2, $s0, $zero
    jal DrawMemberSummaryLow
     addiu $a0, $t0, 0x50
    addu $a1, $s3, $zero
    ori $a2, $zero, 0x30
    lw $t0, 0x50($sp)
    ori $a3, $zero, 0x30
    sw $zero, 0x10($sp)
    sw $s4, 0x14($sp)
    sw $s6, 0x18($sp)
    sw $s6, 0x1C($sp)
    sw $s1, 0x20($sp)
    sw $zero, 0x24($sp)
    jal DrawPartyPortraitLow
     addiu $a0, $t0, 0x16
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x40
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    sh $s5, 0x44($sp)
    jal DrawModeAdd
     sh $s5, 0x46($sp)
.L801D107C:
    addiu $s1, $s1, 0x1
    addiu $s4, $s4, 0x30
    addiu $s3, $s3, 0x38
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D0FFC
     addiu $s2, $s2, 0x38
    ori $v0, $zero, 0xAB
    addiu $a0, $sp, 0x38
    ori $a2, $zero, 0x32
    lw $a1, 0x50($sp)
    ori $a3, $zero, 0xAA
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x38
    andi $v0, $s7, 0x2
    beq $v0, $zero, .L801D10FC
     nop
    lui $v1, %hi(D_801D3FE0)
    lb $v1, %lo(D_801D3FE0)($v1)
    lui $a1, %hi(D_801D3FE1)
    lb $a1, %lo(D_801D3FE1)($a1)
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v0, $a0, 5
    addu $a0, $a0, $v0
    addu $a0, $a0, $v1
    addiu $a0, $a0, 0x3
    sll $a1, $a1, 4
    jal DrawWindowHand
     addiu $a1, $a1, 0x3C
.L801D10FC:
    lui $v0, %hi(item_menu_wait)
    lw $v0, %lo(item_menu_wait)($v0)
    nop
    beq $v0, $zero, .L801D1118
     addiu $v0, $v0, -0x1
    lui $at, %hi(item_menu_wait)
    sw $v0, %lo(item_menu_wait)($at)
.L801D1118:
    jal MarkMenuPart
     ori $a0, $zero, 0x80
    lui $v1, %hi(item_menu_step)
    lw $v1, %lo(item_menu_step)($v1)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801D1484
     sll $v0, $v1, 2
    lui $at, %hi(D_801D0020)
    addiu $at, $at, %lo(D_801D0020)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D1154:
    lui $v0, %hi(D_801D3FCE)
    lb $v0, %lo(D_801D3FCE)($v0)
    ori $a1, $zero, 0xC
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal DrawWindowHand
     addiu $a0, $a0, 0x8
    j .L801D1484
     nop
.L801D117C:
    andi $v0, $s7, 0x2
    beq $v0, $zero, .L801D11A8
     ori $a1, $zero, 0xC
    lui $v0, %hi(D_801D3FCE)
    lb $v0, %lo(D_801D3FCE)($v0)
    nop
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal DrawWindowHand
     addiu $a0, $a0, 0x8
.L801D11A8:
    lui $s0, %hi(D_801D3FE0)
    addiu $s0, $s0, %lo(D_801D3FE0)
    lb $v1, 0x0($s0)
    lui $a1, %hi(D_801D3FE1)
    lb $a1, %lo(D_801D3FE1)($a1)
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v0, $a0, 5
    addu $a0, $a0, $v0
    addu $a0, $a0, $v1
    addiu $a0, $a0, 0x3
    sll $a1, $a1, 4
    jal DrawWindowHand
     addiu $a1, $a1, 0x3C
    lui $v0, %hi(D_801D3FE1)
    lb $v0, %lo(D_801D3FE1)($v0)
    lui $v1, %hi(D_801D3FD8)
    lh $v1, %lo(D_801D3FD8)($v1)
    nop
    addu $v0, $v0, $v1
    lb $v1, 0x0($s0)
    j .L801D143C
     sll $v0, $v0, 1
.L801D1204:
    andi $v0, $s7, 0x2
    beq $v0, $zero, .L801D1230
     ori $a1, $zero, 0xC
    lui $v0, %hi(D_801D3FCE)
    lb $v0, %lo(D_801D3FCE)($v0)
    nop
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal DrawWindowHand
     addiu $a0, $a0, 0x8
.L801D1230:
    lui $v0, %hi(D_801D3FE1)
    lb $v0, %lo(D_801D3FE1)($v0)
    lui $v1, %hi(D_801D3FD8)
    lh $v1, %lo(D_801D3FD8)($v1)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(D_801D3FE0)
    lb $v1, %lo(D_801D3FE0)($v1)
    j .L801D143C
     sll $v0, $v0, 1
.L801D1258:
    andi $v0, $s7, 0x2
    beq $v0, $zero, .L801D1284
     nop
    lui $v0, %hi(D_801D3FCE)
    lb $v0, %lo(D_801D3FCE)($v0)
    ori $a1, $zero, 0xC
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal DrawWindowHand
     addiu $a0, $a0, 0x8
.L801D1284:
    lui $s0, %hi(D_801D4004)
    addiu $s0, $s0, %lo(D_801D4004)
    lb $v1, 0x0($s0)
    lui $a1, %hi(D_801D4005)
    lb $a1, %lo(D_801D4005)($a1)
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v0, $a0, 5
    addu $a0, $a0, $v0
    addu $a0, $a0, $v1
    addiu $a0, $a0, 0x3
    sll $a1, $a1, 4
    jal DrawWindowHand
     addiu $a1, $a1, 0x3C
    lui $v0, %hi(D_801D4005)
    lb $v0, %lo(D_801D4005)($v0)
    lui $v1, %hi(D_801D3FFC)
    lh $v1, %lo(D_801D3FFC)($v1)
    nop
    addu $v0, $v0, $v1
    lb $v1, 0x0($s0)
    sll $v0, $v0, 1
    addu $s4, $v0, $v1
    lui $at, %hi(key_item_list)
    addiu $at, $at, %lo(key_item_list)
    addu $at, $at, $s4
    lbu $a1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D1484
     ori $a0, $zero, 0xE
    j .L801D1468
     nop
.L801D1304:
    andi $v0, $s7, 0x2
    beq $v0, $zero, .L801D1334
     addu $s0, $zero, $zero
    lui $v0, %hi(D_801D3FCE)
    lb $v0, %lo(D_801D3FCE)($v0)
    ori $a1, $zero, 0xC
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal DrawWindowHand
     addiu $a0, $a0, 0x8
    addu $s0, $zero, $zero
.L801D1334:
    lui $v0, %hi(D_801D3F5C)
    addiu $v0, $v0, %lo(D_801D3F5C)
    addu $s3, $v0, $zero
    lui $s2, %hi(D_801D3EF0)
    addiu $s2, $s2, %lo(D_801D3EF0)
    ori $s1, $zero, 0x8
    lh $a0, 0x0($s3)
    lui $v0, %hi(D_801D4017)
    lb $v0, %lo(D_801D4017)($v0)
    addiu $a0, $a0, -0x12
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(D_801D3F5E)
    lh $v0, %lo(D_801D3F5E)($v0)
    addiu $a1, $a1, 0x8
    jal DrawWindowHand
     addu $a1, $v0, $a1
.L801D137C:
    addu $a2, $s2, $zero
    ori $a3, $zero, 0x7
    addiu $s2, $s2, 0x8
    addiu $s0, $s0, 0x1
    lh $a0, 0x0($s3)
    lh $a1, 0x2($s3)
    addiu $a0, $a0, 0x8
    jal DrawMenuSignsLow
     addu $a1, $a1, $s1
    slti $v0, $s0, 0x8
    bne $v0, $zero, .L801D137C
     addiu $s1, $s1, 0xC
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x40
    ori $v0, $zero, 0x100
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    sh $v0, 0x44($sp)
    jal DrawModeAdd
     sh $v0, 0x46($sp)
    lui $a0, %hi(D_801D3F5C)
    addiu $a0, $a0, %lo(D_801D3F5C)
    jal DrawMenuWindowLow
     nop
    j .L801D1484
     nop
.L801D13EC:
    andi $v0, $s7, 0x2
    beq $v0, $zero, .L801D1418
     ori $a1, $zero, 0xC
    lui $v0, %hi(D_801D3FCE)
    lb $v0, %lo(D_801D3FCE)($v0)
    nop
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal DrawWindowHand
     addiu $a0, $a0, 0x8
.L801D1418:
    lui $v0, %hi(D_801D4029)
    lb $v0, %lo(D_801D4029)($v0)
    lui $v1, %hi(D_801D4020)
    lh $v1, %lo(D_801D4020)($v1)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(D_801D4028)
    lb $v1, %lo(D_801D4028)($v1)
    sll $v0, $v0, 1
.L801D143C:
    addu $s4, $v0, $v1
    sll $v0, $s4, 1
    lui $at, %hi(item_stock)
    addiu $at, $at, %lo(item_stock)
    addu $at, $at, $v0
    lhu $a1, 0x0($at)
    ori $v0, $zero, 0xFFFF
    andi $v1, $a1, 0xFFFF
    beq $v1, $v0, .L801D1484
     ori $a0, $zero, 0x4
    andi $a1, $a1, 0x1FF
.L801D1468:
    jal GetKernelText
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x10
    ori $a1, $zero, 0x23
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
.L801D1484:
    jal MarkMenuPart
     ori $a0, $zero, 0x8
    addu $s3, $zero, $zero
    lui $s1, %hi(item_menu_words)
    addiu $s1, $s1, %lo(item_menu_words)
    ori $s0, $zero, 0x22
.L801D149C:
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xD
    addu $a2, $s1, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    addiu $s1, $s1, 0x8
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801D149C
     addiu $s0, $s0, 0x38
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $s0, $sp, 0x40
    addu $a3, $s0, $zero
    ori $v0, $zero, 0x100
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    sh $v0, 0x44($sp)
    jal DrawModeAdd
     sh $v0, 0x46($sp)
    addu $a1, $s0, $zero
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    ori $v0, $zero, 0x16C
    sh $v0, 0x44($sp)
    ori $v0, $zero, 0xE0
    sh $v0, 0x46($sp)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    lui $v1, %hi(D_801D3FCE)
    lb $v1, %lo(D_801D3FCE)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D1908
     ori $v0, $zero, 0x5
    lui $v1, %hi(item_menu_step)
    lw $v1, %lo(item_menu_step)($v1)
    nop
    bne $v1, $v0, .L801D1620
     nop
    lui $v0, %hi(item_exchange_holding)
    lw $v0, %lo(item_exchange_holding)($v0)
    nop
    beq $v0, $zero, .L801D15E0
     andi $v0, $s7, 0x2
    beq $v0, $zero, .L801D15E0
     nop
    lui $v0, %hi(D_801D4020)
    lh $v0, %lo(D_801D4020)($v0)
    lui $v1, %hi(item_exchange_place)
    lw $v1, %lo(item_exchange_place)($v1)
    nop
    subu $v1, $v1, $v0
    lui $v0, %hi(D_801D402D)
    lb $v0, %lo(D_801D402D)($v0)
    sll $v1, $v1, 4
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    addiu $v0, $v1, 0xB
    sltiu $v0, $v0, 0x10F
    beq $v0, $zero, .L801D15E0
     addiu $a1, $v1, 0x38
    lui $v0, %hi(item_exchange_column)
    lw $v0, %lo(item_exchange_column)($v0)
    nop
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $v1, $a0, 5
    addu $a0, $a0, $v1
    addu $a0, $a0, $v0
    jal DrawWindowHand
     addiu $a0, $a0, -0x1
.L801D15E0:
    ori $s7, $zero, 0x5
    lui $v1, %hi(D_801D4028)
    lb $v1, %lo(D_801D4028)($v1)
    lui $a1, %hi(D_801D4029)
    lb $a1, %lo(D_801D4029)($a1)
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v0, $a0, 5
    addu $a0, $a0, $v0
    addu $a0, $a0, $v1
    addiu $a0, $a0, 0x3
    sll $a1, $a1, 4
    jal DrawWindowHand
     addiu $a1, $a1, 0x3C
    j .L801D1624
     nop
.L801D1620:
    ori $s7, $zero, 0x1
.L801D1624:
    lui $a0, %hi(item_scroll_bar)
    addiu $a0, $a0, %lo(item_scroll_bar)
    ori $v1, $zero, 0xA
    ori $v0, $zero, 0xA0
    sh $v1, 0x0($a0)
    lui $at, %hi(D_801D4036)
    sh $v0, %lo(D_801D4036)($at)
    sll $v0, $s7, 3
    addu $v0, $v0, $s7
    sll $s0, $v0, 1
    lui $at, %hi(D_801D3FC6)
    addiu $at, $at, %lo(D_801D3FC6)
    addu $at, $at, $s0
    lhu $a1, 0x0($at)
    ori $v0, $zero, 0x160
    lui $at, %hi(D_801D403A)
    sh $v0, %lo(D_801D403A)($at)
    ori $v0, $zero, 0x35
    lui $at, %hi(D_801D403C)
    sh $v0, %lo(D_801D403C)($at)
    ori $v0, $zero, 0xA5
    lui $at, %hi(D_801D403E)
    sh $v1, %lo(D_801D403E)($at)
    lui $at, %hi(D_801D4040)
    sh $v0, %lo(D_801D4040)($at)
    lui $at, %hi(D_801D4038)
    sh $a1, %lo(D_801D4038)($at)
    jal DrawScrollBarLow
     nop
    lui $at, %hi(D_801D3FCC)
    addiu $at, $at, %lo(D_801D3FCC)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    ori $t0, $zero, 0xA
    beq $v0, $zero, .L801D16BC
     sw $t0, 0x48($sp)
    ori $t0, $zero, 0xB
    sw $t0, 0x48($sp)
.L801D16BC:
    jal MarkMenuPart
     ori $a0, $zero, 0x9
    lw $t0, 0x48($sp)
    nop
    beq $t0, $zero, .L801D17A8
     addu $s3, $zero, $zero
    addu $s5, $s0, $zero
    lui $fp, %hi(item_stock)
    addiu $fp, $fp, %lo(item_stock)
.L801D16E0:
    addu $s1, $zero, $zero
    sll $s6, $s3, 4
    lui $at, %hi(D_801D3FC6)
    addiu $at, $at, %lo(D_801D3FC6)
    addu $at, $at, $s5
    lh $v0, 0x0($at)
    ori $s0, $zero, 0x30
    addu $v0, $v0, $s3
    sll $v0, $v0, 1
    sw $v0, 0x50($sp)
.L801D1708:
    lw $t0, 0x50($sp)
    nop
    addu $v0, $t0, $s1
    sll $v0, $v0, 1
    addu $v0, $v0, $fp
    lhu $a0, 0x0($v0)
    ori $v0, $zero, 0xFFFF
    andi $v1, $a0, 0xFFFF
    beq $v1, $v0, .L801D1784
     andi $s4, $a0, 0x1FF
    jal GetMenuItemRestrictions
     addu $a0, $s4, $zero
    andi $v0, $v0, 0x4
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    andi $s2, $v0, 0x7
    ori $a0, $zero, 0x4
    addu $a1, $s4, $zero
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a0, $s0, $zero
    addu $a2, $v0, $zero
    lui $at, %hi(D_801D3FD3)
    addiu $at, $at, %lo(D_801D3FD3)
    addu $at, $at, $s5
    lb $a1, 0x0($at)
    addu $a3, $s2, $zero
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x3A
    jal DrawMenuTextLow
     addu $a1, $s6, $a1
.L801D1784:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801D1708
     addiu $s0, $s0, 0xA6
    lw $t0, 0x48($sp)
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $t0
    bne $v0, $zero, .L801D16E0
     nop
.L801D17A8:
    beq $t0, $zero, .L801D1A04
     addu $s3, $zero, $zero
    sll $v0, $s7, 3
    addu $v0, $v0, $s7
    sll $v0, $v0, 1
    sw $v0, 0x58($sp)
.L801D17C0:
    addu $s1, $zero, $zero
    sll $fp, $s3, 4
    ori $s7, $zero, 0x8E
    lw $t0, 0x58($sp)
    ori $s6, $zero, 0x8D
    lui $at, %hi(D_801D3FC6)
    addiu $at, $at, %lo(D_801D3FC6)
    addu $at, $at, $t0
    lh $v0, 0x0($at)
    ori $s5, $zero, 0x1E
    addu $v0, $v0, $s3
    sll $v0, $v0, 1
    sw $v0, 0x50($sp)
.L801D17F4:
    lw $t0, 0x50($sp)
    nop
    addu $v0, $t0, $s1
    sll $v0, $v0, 1
    lui $at, %hi(item_stock)
    addiu $at, $at, %lo(item_stock)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0xFFFF
    andi $s0, $v1, 0xFFFF
    beq $s0, $v0, .L801D18D4
     andi $s4, $v1, 0x1FF
    addu $a0, $s4, $zero
    jal GetMenuItemRestrictions
     srl $s0, $s0, 9
    andi $v0, $v0, 0x4
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    andi $s2, $v0, 0x7
    addu $a0, $s5, $zero
    lw $t0, 0x58($sp)
    addu $a2, $s4, $zero
    lui $at, %hi(D_801D3FD3)
    addiu $at, $at, %lo(D_801D3FD3)
    addu $at, $at, $t0
    lb $a1, 0x0($at)
    addu $a3, $zero, $zero
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x38
    jal DrawItemIconLow
     addu $a1, $fp, $a1
    addu $a0, $s6, $zero
    lw $t0, 0x58($sp)
    ori $a2, $zero, 0xD5
    lui $at, %hi(D_801D3FD3)
    addiu $at, $at, %lo(D_801D3FD3)
    addu $at, $at, $t0
    lb $a1, 0x0($at)
    addu $a3, $s2, $zero
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x3C
    jal DrawMenuSignLow
     addu $a1, $fp, $a1
    addu $a0, $s7, $zero
    lw $t0, 0x58($sp)
    addu $a2, $s0, $zero
    lui $at, %hi(D_801D3FD3)
    addiu $at, $at, %lo(D_801D3FD3)
    addu $at, $at, $t0
    lb $a1, 0x0($at)
    ori $a3, $zero, 0x3
    sw $s2, 0x10($sp)
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x3B
    jal DrawNumberLow
     addu $a1, $fp, $a1
.L801D18D4:
    addiu $s7, $s7, 0xA6
    addiu $s6, $s6, 0xA6
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801D17F4
     addiu $s5, $s5, 0xA6
    lw $t0, 0x48($sp)
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $t0
    bne $v0, $zero, .L801D17C0
     nop
    j .L801D1A08
     addiu $a1, $sp, 0x40
.L801D1908:
    lui $a0, %hi(item_scroll_bar)
    addiu $a0, $a0, %lo(item_scroll_bar)
    ori $v1, $zero, 0xA
    sh $v1, 0x0($a0)
    lui $at, %hi(D_801D403E)
    sh $v1, %lo(D_801D403E)($at)
    lui $v1, %hi(D_801D3FFC)
    lhu $v1, %lo(D_801D3FFC)($v1)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_801D4036)
    sh $v0, %lo(D_801D4036)($at)
    ori $v0, $zero, 0x160
    lui $at, %hi(D_801D403A)
    sh $v0, %lo(D_801D403A)($at)
    ori $v0, $zero, 0x35
    lui $at, %hi(D_801D403C)
    sh $v0, %lo(D_801D403C)($at)
    ori $v0, $zero, 0xA5
    lui $at, %hi(D_801D4040)
    sh $v0, %lo(D_801D4040)($at)
    lui $at, %hi(D_801D4038)
    sh $v1, %lo(D_801D4038)($at)
    jal DrawScrollBarLow
     addu $s3, $zero, $zero
    jal MarkMenuPart
     ori $a0, $zero, 0x9
.L801D1970:
    addu $s1, $zero, $zero
    sll $s2, $s3, 4
    lui $v0, %hi(D_801D3FFC)
    lh $v0, %lo(D_801D3FFC)($v0)
    ori $s0, $zero, 0x20
    addu $v0, $v0, $s3
    sll $v0, $v0, 1
    sw $v0, 0x50($sp)
.L801D1990:
    lw $t0, 0x50($sp)
    nop
    addu $s4, $t0, $s1
    lui $at, %hi(key_item_list)
    addiu $at, $at, %lo(key_item_list)
    addu $at, $at, $s4
    lbu $a1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D19E4
     ori $a0, $zero, 0xE
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a0, $s0, $zero
    addu $a2, $v0, $zero
    lui $a1, %hi(D_801D4009)
    lb $a1, %lo(D_801D4009)($a1)
    ori $a3, $zero, 0x7
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x3A
    jal DrawMenuTextLow
     addu $a1, $s2, $a1
.L801D19E4:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801D1990
     addiu $s0, $s0, 0xA6
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0xC
    bne $v0, $zero, .L801D1970
     nop
.L801D1A04:
    addiu $a1, $sp, 0x40
.L801D1A08:
    addu $s0, $zero, $zero
    lui $s1, %hi(item_menu_windows)
    addiu $s1, $s1, %lo(item_menu_windows)
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    ori $v0, $zero, 0x35
    sh $v0, 0x42($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x44($sp)
    ori $v0, $zero, 0xA5
    sh $v0, 0x46($sp)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    sh $zero, 0x40($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $v0
.L801D1A5C:
    jal DrawMenuWindowLow
     addu $a0, $s1, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D1A5C
     addiu $s1, $s1, 0x8
    jal GetMenuTransition
     nop
    bne $v0, $zero, .L801D2AA8
     nop
    lui $v0, %hi(item_menu_step)
    lw $v0, %lo(item_menu_step)($v0)
    nop
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 1
    lui $v0, %hi(item_menu_cursors)
    addiu $v0, $v0, %lo(item_menu_cursors)
    jal MenuCursorMove
     addu $a0, $a0, $v0
    lui $v1, %hi(item_menu_step)
    lw $v1, %lo(item_menu_step)($v1)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801D2AA8
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_801D0038)
    addiu $at, $at, %lo(D_801D0038)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D1AE4:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D1C00
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(D_801D3FCE)
    addiu $a0, $a0, %lo(D_801D3FCE)
    lb $v1, 0x0($a0)
    ori $a1, $zero, 0x1
    beq $v1, $a1, .L801D1B58
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D1B34
     nop
    beq $v1, $zero, .L801D1B48
     nop
    j .L801D2AA8
     nop
.L801D1B34:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D1BAC
     addiu $a0, $a0, 0x2C
    j .L801D2AA8
     nop
.L801D1B48:
    lui $at, %hi(item_menu_step)
    sw $a1, %lo(item_menu_step)($at)
    j .L801D2AA8
     nop
.L801D1B58:
    addiu $a0, $a0, 0x3E
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x8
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
    lui $at, %hi(item_menu_step)
    sw $v0, %lo(item_menu_step)($at)
    j .L801D2AA8
     nop
.L801D1BAC:
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x2
    ori $v0, $zero, 0xA
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x20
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
    ori $v0, $zero, 0x3
    lui $at, %hi(item_menu_step)
    sw $v0, %lo(item_menu_step)($at)
    j .L801D2AA8
     nop
.L801D1C00:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D2AA8
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x5
    jal StartMenuTransition
     addu $a1, $zero, $zero
    jal SetMenuScreen
     addu $a0, $zero, $zero
    j .L801D2AA8
     nop
.L801D1C3C:
    lui $v0, %hi(D_801D3FDE)
    lh $v0, %lo(D_801D3FDE)($v0)
    nop
    bne $v0, $zero, .L801D2AA8
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D2A90
     andi $v0, $v1, 0x40
    lui $v0, %hi(D_801D3FE1)
    lb $v0, %lo(D_801D3FE1)($v0)
    lui $v1, %hi(D_801D3FD8)
    lh $v1, %lo(D_801D3FD8)($v1)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(D_801D3FE0)
    lb $v1, %lo(D_801D3FE0)($v1)
    sll $v0, $v0, 1
    addu $s4, $v0, $v1
    sll $v0, $s4, 1
    lui $at, %hi(item_stock)
    addiu $at, $at, %lo(item_stock)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    ori $v0, $zero, 0xFFFF
    andi $v1, $a0, 0xFFFF
    beq $v1, $v0, .L801D2858
     andi $s4, $a0, 0x1FF
    jal GetMenuItemRestrictions
     addu $a0, $s4, $zero
    andi $v0, $v0, 0x4
    bne $v0, $zero, .L801D2858
     ori $v0, $zero, 0x62
    bne $s4, $v0, .L801D1D14
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    ori $a0, $zero, 0x5
    lui $v0, %hi(D_8009CC38)
    lbu $v0, %lo(D_8009CC38)($v0)
    nop
    ori $v0, $v0, 0x1
    lui $at, %hi(D_8009CC38)
    sb $v0, %lo(D_8009CC38)($at)
    jal StartMenuTransition
     addu $a1, $zero, $zero
    jal SetMenuScreen
     addu $a0, $zero, $zero
    jal CloseMainMenu
     nop
    j .L801D2AA8
     nop
.L801D1D14:
    jal PlayItemMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0xA
    lui $at, %hi(item_menu_wait)
    sw $v0, %lo(item_menu_wait)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(item_menu_step)
    sw $v0, %lo(item_menu_step)($at)
    j .L801D2AA8
     nop
.L801D1D3C:
    lui $v0, %hi(item_menu_wait)
    lw $v0, %lo(item_menu_wait)($v0)
    nop
    bne $v0, $zero, .L801D2AA8
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D2868
     andi $v0, $v1, 0x40
    lui $v0, %hi(D_801D3FE1)
    lb $v0, %lo(D_801D3FE1)($v0)
    lui $v1, %hi(D_801D3FD8)
    lh $v1, %lo(D_801D3FD8)($v1)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(D_801D3FE0)
    lb $v1, %lo(D_801D3FE0)($v1)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(item_stock)
    addiu $at, $at, %lo(item_stock)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $v1, %hi(D_801D3FF3)
    lb $v1, %lo(D_801D3FF3)($v1)
    andi $s4, $v0, 0x1FF
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $a0, $v0, .L801D1DE4
     sltiu $v0, $s4, 0x5F
    ori $v0, $zero, 0x6
    beq $s4, $v0, .L801D1DE0
     ori $v0, $zero, 0x46
    bne $s4, $v0, .L801D2858
     nop
.L801D1DE0:
    sltiu $v0, $s4, 0x5F
.L801D1DE4:
    beq $v0, $zero, .L801D2AA8
     nop
    sll $v0, $s4, 2
    lui $at, %hi(D_801D0050)
    addiu $at, $at, %lo(D_801D0050)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D1E0C:
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_8009BDA7)
    addiu $at, $at, %lo(D_8009BDA7)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    andi $v0, $v1, 0x20
    bne $v0, $zero, .L801D2858
     andi $v0, $v1, 0x10
    bne $v0, $zero, .L801D1E44
     andi $v0, $v1, 0xEF
    ori $v0, $v1, 0x20
.L801D1E44:
    lui $at, %hi(D_8009BDA7)
    addiu $at, $at, %lo(D_8009BDA7)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    jal TakeItem
     ori $a0, $s4, 0x200
    jal FindItem
     addu $a0, $s4, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    bne $v0, $v1, .L801D2AA8
     nop
    j .L801D287C
     ori $v0, $zero, 0x1
.L801D1E84:
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_8009BDA7)
    addiu $at, $at, %lo(D_8009BDA7)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    andi $v0, $v1, 0x20
    bne $v0, $zero, .L801D1EBC
     andi $v0, $v1, 0xDF
    andi $v0, $v1, 0x10
    bne $v0, $zero, .L801D2858
     ori $v0, $v1, 0x10
.L801D1EBC:
    lui $at, %hi(D_8009BDA7)
    addiu $at, $at, %lo(D_8009BDA7)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    jal TakeItem
     ori $a0, $s4, 0x200
    jal FindItem
     addu $a0, $s4, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    bne $v0, $v1, .L801D2AA8
     nop
    j .L801D287C
     ori $v0, $zero, 0x1
.L801D1EFC:
    lui $at, %hi(D_801D3F0D)
    addiu $at, $at, %lo(D_801D3F0D)
    addu $at, $at, $s4
    lbu $v0, 0x0($at)
    nop
    bne $a0, $v0, .L801D2014
     ori $v0, $zero, 0x6
    jal KnowsAllLowerLimits
     nop
    beq $v0, $zero, .L801D1FDC
     addiu $v0, $s4, -0x57
    jal PlayItemMenuSound
     ori $a0, $zero, 0x180
    lui $at, %hi(D_801D3F0D)
    addiu $at, $at, %lo(D_801D3F0D)
    addu $at, $at, $s4
    lbu $v0, 0x0($at)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_8009BDAA)
    addiu $at, $at, %lo(D_8009BDAA)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    ori $v0, $v0, 0x200
    lui $at, %hi(D_8009BDAA)
    addiu $at, $at, %lo(D_8009BDAA)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal TakeItem
     ori $a0, $s4, 0x200
    jal FindItem
     addu $a0, $s4, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    bne $v0, $v1, .L801D1FA8
     addiu $v0, $s4, -0x57
    ori $v0, $zero, 0x1
    lui $at, %hi(item_menu_step)
    sw $v0, %lo(item_menu_step)($at)
    addiu $v0, $s4, -0x57
.L801D1FA8:
    sll $a0, $v0, 4
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    lui $v0, %hi(item_replies)
    addiu $v0, $v0, %lo(item_replies)
    jal SetItemMessage
     addu $a0, $a0, $v0
    lui $a0, %hi(item_menu_message)
    addiu $a0, $a0, %lo(item_menu_message)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    j .L801D2AA8
     nop
.L801D1FDC:
    sll $a0, $v0, 4
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    lui $v0, %hi(D_801D33F8)
    addiu $v0, $v0, %lo(D_801D33F8)
    addu $a0, $a0, $v0
.L801D1FF4:
    jal SetItemMessage
     nop
    lui $a0, %hi(item_menu_message)
    addiu $a0, $a0, %lo(item_menu_message)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    j .L801D2858
     nop
.L801D2014:
    bne $a0, $v0, .L801D202C
     slti $v0, $a0, 0x6
    lui $a0, %hi(D_801D3790)
    addiu $a0, $a0, %lo(D_801D3790)
    j .L801D1FF4
     nop
.L801D202C:
    bne $v0, $zero, .L801D2040
     addiu $v1, $a0, -0x1
    sll $v0, $v1, 1
    j .L801D2048
     addu $v0, $v0, $v1
.L801D2040:
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
.L801D2048:
    addiu $v0, $v0, 0x2
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $v0, %hi(item_replies)
    addiu $v0, $v0, %lo(item_replies)
    j .L801D1FF4
     addu $a0, $v1, $v0
.L801D2068:
    addiu $v1, $s4, -0x47
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801D2224
     sll $v0, $v1, 2
    lui $at, %hi(D_801D01D0)
    addiu $at, $at, %lo(D_801D01D0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D2094:
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_8009BD90)
    addiu $at, $at, %lo(D_8009BD90)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0xFF
    beq $v0, $zero, .L801D2858
     addiu $v0, $v1, 0x1
    lui $at, %hi(D_8009BD90)
    addiu $at, $at, %lo(D_8009BD90)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L801D2224
     nop
.L801D20D8:
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_8009BD91)
    addiu $at, $at, %lo(D_8009BD91)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0xFF
    beq $v0, $zero, .L801D2858
     addiu $v0, $v1, 0x1
    lui $at, %hi(D_8009BD91)
    addiu $at, $at, %lo(D_8009BD91)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L801D2224
     nop
.L801D211C:
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_8009BD92)
    addiu $at, $at, %lo(D_8009BD92)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0xFF
    beq $v0, $zero, .L801D2858
     addiu $v0, $v1, 0x1
    lui $at, %hi(D_8009BD92)
    addiu $at, $at, %lo(D_8009BD92)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L801D2224
     nop
.L801D2160:
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_8009BD93)
    addiu $at, $at, %lo(D_8009BD93)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0xFF
    beq $v0, $zero, .L801D2858
     addiu $v0, $v1, 0x1
    lui $at, %hi(D_8009BD93)
    addiu $at, $at, %lo(D_8009BD93)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L801D2224
     nop
.L801D21A4:
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_8009BD94)
    addiu $at, $at, %lo(D_8009BD94)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0xFF
    beq $v0, $zero, .L801D2858
     addiu $v0, $v1, 0x1
    lui $at, %hi(D_8009BD94)
    addiu $at, $at, %lo(D_8009BD94)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L801D2224
     nop
.L801D21E8:
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_8009BD95)
    addiu $at, $at, %lo(D_8009BD95)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0xFF
    beq $v0, $zero, .L801D2858
     addiu $v0, $v1, 0x1
    lui $at, %hi(D_8009BD95)
    addiu $at, $at, %lo(D_8009BD95)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
.L801D2224:
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    lui $s0, %hi(D_801D3FF3)
    addiu $s0, $s0, %lo(D_801D3FF3)
    lb $a0, 0x0($s0)
    jal ComputeMemberStats
     nop
    lbu $a0, 0x0($s0)
    jal UpdateCharacterStats
     nop
    jal TakeItem
     ori $a0, $s4, 0x200
    jal FindItem
     addu $a0, $s4, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    bne $v0, $v1, .L801D2AA8
     nop
    j .L801D287C
     ori $v0, $zero, 0x1
.L801D2274:
    lui $s0, %hi(D_801D3FF3)
    addiu $s0, $s0, %lo(D_801D3FF3)
    lb $a0, 0x0($s0)
    jal MemberHasFullHp
     nop
    bne $v0, $zero, .L801D2858
     nop
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2858
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    lb $a0, 0x0($s0)
    jal HealMemberHp
     ori $a1, $zero, 0x64
    jal TakeItem
     ori $a0, $s4, 0x200
    jal FindItem
     addu $a0, $s4, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    bne $v0, $v1, .L801D2AA8
     nop
    j .L801D287C
     ori $v0, $zero, 0x1
.L801D22FC:
    lui $s0, %hi(D_801D3FF3)
    addiu $s0, $s0, %lo(D_801D3FF3)
    lb $a0, 0x0($s0)
    jal MemberHasFullHp
     nop
    bne $v0, $zero, .L801D2858
     nop
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2858
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    lb $a0, 0x0($s0)
    jal HealMemberHp
     ori $a1, $zero, 0x1F4
    jal TakeItem
     ori $a0, $s4, 0x200
    jal FindItem
     addu $a0, $s4, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    bne $v0, $v1, .L801D2AA8
     nop
    j .L801D287C
     ori $v0, $zero, 0x1
.L801D2384:
    lui $s0, %hi(D_801D3FF3)
    addiu $s0, $s0, %lo(D_801D3FF3)
    lb $a0, 0x0($s0)
    jal MemberHasFullMp
     nop
    bne $v0, $zero, .L801D2858
     nop
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2858
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    lb $a0, 0x0($s0)
    jal HealMemberMp
     ori $a1, $zero, 0x64
    jal TakeItem
     ori $a0, $s4, 0x200
    jal FindItem
     addu $a0, $s4, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    bne $v0, $v1, .L801D2AA8
     nop
    j .L801D287C
     ori $v0, $zero, 0x1
.L801D240C:
    lui $s0, %hi(D_801D3FF3)
    addiu $s0, $s0, %lo(D_801D3FF3)
    lb $a0, 0x0($s0)
    jal MemberHasFullMp
     nop
    bne $v0, $zero, .L801D2858
     nop
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2858
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    lb $a0, 0x0($s0)
    jal HealMemberMp
     ori $a1, $zero, 0x2710
    jal TakeItem
     ori $a0, $s4, 0x200
    jal FindItem
     addu $a0, $s4, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    bne $v0, $v1, .L801D2AA8
     nop
    j .L801D287C
     ori $v0, $zero, 0x1
.L801D2494:
    lui $s0, %hi(D_801D3FF3)
    addiu $s0, $s0, %lo(D_801D3FF3)
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801D2858
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    lb $a0, 0x0($s0)
    nop
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $at, %hi(D_8009CEAE)
    addiu $at, $at, %lo(D_8009CEAE)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    nop
    bgez $a1, .L801D2508
     nop
    addiu $a1, $a1, 0x3
.L801D2508:
    jal HealMemberHp
     sra $a1, $a1, 2
    jal TakeItem
     ori $a0, $s4, 0x200
    jal FindItem
     addu $a0, $s4, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    bne $v0, $v1, .L801D2AA8
     nop
    j .L801D287C
     ori $v0, $zero, 0x1
.L801D2538:
    addu $s0, $zero, $zero
    addu $s1, $zero, $zero
    ori $s2, $zero, 0xFF
.L801D2544:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s2, .L801D2584
     nop
    jal MemberHasFullHp
     addu $a0, $s0, $zero
    beq $v0, $zero, .L801D2580
     nop
    jal MemberHasFullMp
     addu $a0, $s0, $zero
    bne $v0, $zero, .L801D2584
     nop
.L801D2580:
    ori $s1, $zero, 0x1
.L801D2584:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D2544
     nop
    beq $s1, $zero, .L801D2858
     addu $s0, $zero, $zero
    ori $s2, $zero, 0xFF
    addu $s1, $zero, $zero
.L801D25A4:
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D25F0
     nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s2, .L801D25F0
     addu $a0, $s0, $zero
    jal HealMemberHp
     ori $a1, $zero, 0x2710
    addu $a0, $s0, $zero
    jal HealMemberMp
     ori $a1, $zero, 0x2710
.L801D25F0:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D25A4
     addiu $s1, $s1, 0x440
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    jal TakeItem
     ori $a0, $s4, 0x200
    jal FindItem
     addu $a0, $s4, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    bne $v0, $v1, .L801D2AA8
     nop
    j .L801D287C
     ori $v0, $zero, 0x1
.L801D2630:
    lui $s0, %hi(D_801D3FF3)
    addiu $s0, $s0, %lo(D_801D3FF3)
    lb $a0, 0x0($s0)
    jal MemberHasFullHp
     nop
    bne $v0, $zero, .L801D2858
     nop
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2858
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    lb $a0, 0x0($s0)
    jal HealMemberHp
     ori $a1, $zero, 0x2710
    jal TakeItem
     ori $a0, $s4, 0x200
    jal FindItem
     addu $a0, $s4, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    bne $v0, $v1, .L801D2AA8
     nop
    j .L801D287C
     ori $v0, $zero, 0x1
.L801D26B8:
    lui $s0, %hi(D_801D3FF3)
    addiu $s0, $s0, %lo(D_801D3FF3)
    lb $a0, 0x0($s0)
    jal MemberHasFullHp
     nop
    beq $v0, $zero, .L801D26E8
     nop
    lb $a0, 0x0($s0)
    jal MemberHasFullMp
     nop
    bne $v0, $zero, .L801D2858
     nop
.L801D26E8:
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2858
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    lb $a0, 0x0($s0)
    jal HealMemberHp
     ori $a1, $zero, 0x2710
    lb $a0, 0x0($s0)
    jal HealMemberMp
     ori $a1, $zero, 0x2710
    jal TakeItem
     ori $a0, $s4, 0x200
    jal FindItem
     addu $a0, $s4, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    bne $v0, $v1, .L801D2AA8
     nop
    j .L801D287C
     ori $v0, $zero, 0x1
.L801D2760:
    addu $s0, $zero, $zero
    addu $s1, $zero, $zero
    ori $s2, $zero, 0xFF
.L801D276C:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s2, .L801D27AC
     nop
    jal MemberHasFullHp
     addu $a0, $s0, $zero
    beq $v0, $zero, .L801D27A8
     nop
    jal MemberHasFullMp
     addu $a0, $s0, $zero
    bne $v0, $zero, .L801D27AC
     nop
.L801D27A8:
    ori $s1, $zero, 0x1
.L801D27AC:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D276C
     nop
    beq $s1, $zero, .L801D2858
     addu $s0, $zero, $zero
    ori $s2, $zero, 0xFF
    addu $s1, $zero, $zero
.L801D27CC:
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2818
     nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s2, .L801D2818
     addu $a0, $s0, $zero
    jal HealMemberHp
     ori $a1, $zero, 0x2710
    addu $a0, $s0, $zero
    jal HealMemberMp
     ori $a1, $zero, 0x2710
.L801D2818:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D27CC
     addiu $s1, $s1, 0x440
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    jal TakeItem
     ori $a0, $s4, 0x200
    jal FindItem
     addu $a0, $s4, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    bne $v0, $v1, .L801D2AA8
     nop
    j .L801D287C
     ori $v0, $zero, 0x1
.L801D2858:
    jal PlayItemMenuSound
     ori $a0, $zero, 0x3
    j .L801D2AA8
     nop
.L801D2868:
    beq $v0, $zero, .L801D2AA8
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x1
.L801D287C:
    lui $at, %hi(item_menu_step)
    sw $v0, %lo(item_menu_step)($at)
    j .L801D2AA8
     nop
.L801D288C:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    j .L801D2A90
     andi $v0, $v0, 0x40
.L801D289C:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D2A90
     andi $v0, $v1, 0x40
    jal PlayItemMenuSound
     ori $a0, $zero, 0x1
    lui $v0, %hi(D_801D4017)
    addiu $v0, $v0, %lo(D_801D4017)
    lb $a0, 0x0($v0)
    nop
    bne $a0, $zero, .L801D2944
     addu $a1, $zero, $zero
    addiu $a0, $v0, 0x7
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x2
    ori $v0, $zero, 0xA
    ori $v1, $zero, 0x2
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0xA0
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
    ori $v0, $zero, 0x5
    lui $at, %hi(item_exchange_holding)
    sw $zero, %lo(item_exchange_holding)($at)
    lui $at, %hi(item_exchange_column)
    sw $zero, %lo(item_exchange_column)($at)
    lui $at, %hi(item_exchange_place)
    sw $zero, %lo(item_exchange_place)($at)
    lui $at, %hi(item_menu_step)
    sw $v0, %lo(item_menu_step)($at)
    j .L801D2AA8
     nop
.L801D2944:
    jal SortItemStock
     nop
    j .L801D2AA0
     nop
.L801D2954:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D2A8C
     nop
    lui $v1, %hi(item_exchange_holding)
    lw $v1, %lo(item_exchange_holding)($v1)
    nop
    beq $v1, $zero, .L801D2990
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D29E0
     nop
    j .L801D2AA8
     nop
.L801D2990:
    jal PlayItemMenuSound
     ori $a0, $zero, 0x1
    lui $v0, %hi(D_801D4028)
    lb $v0, %lo(D_801D4028)($v0)
    lui $a0, %hi(D_801D4020)
    lh $a0, %lo(D_801D4020)($a0)
    lui $v1, %hi(item_exchange_holding)
    lw $v1, %lo(item_exchange_holding)($v1)
    lui $at, %hi(item_exchange_column)
    sw $v0, %lo(item_exchange_column)($at)
    lui $v0, %hi(D_801D4029)
    lb $v0, %lo(D_801D4029)($v0)
    addiu $v1, $v1, 0x1
    lui $at, %hi(item_exchange_holding)
    sw $v1, %lo(item_exchange_holding)($at)
    addu $v0, $v0, $a0
    lui $at, %hi(item_exchange_place)
    sw $v0, %lo(item_exchange_place)($at)
    j .L801D2AA8
     nop
.L801D29E0:
    jal PlayItemMenuSound
     ori $a0, $zero, 0x1
    lui $a2, %hi(item_stock)
    addiu $a2, $a2, %lo(item_stock)
    lui $a3, %hi(D_801D4028)
    addiu $a3, $a3, %lo(D_801D4028)
    lui $a0, %hi(item_exchange_place)
    lw $a0, %lo(item_exchange_place)($a0)
    lui $v0, %hi(item_exchange_column)
    lw $v0, %lo(item_exchange_column)($v0)
    lui $v1, %hi(D_801D4029)
    lb $v1, %lo(D_801D4029)($v1)
    lb $a1, 0x0($a3)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 1
    addu $a0, $a0, $a2
    sll $v1, $v1, 1
    addu $v1, $v1, $a1
    lui $v0, %hi(D_801D4020)
    lh $v0, %lo(D_801D4020)($v0)
    lhu $a1, 0x0($a0)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $a2
    lhu $v0, 0x0($v0)
    lui $at, %hi(item_exchange_holding)
    sw $zero, %lo(item_exchange_holding)($at)
    sh $v0, 0x0($a0)
    lui $v0, %hi(D_801D4020)
    lh $v0, %lo(D_801D4020)($v0)
    lui $v1, %hi(D_801D4029)
    lb $v1, %lo(D_801D4029)($v1)
    lb $a0, 0x0($a3)
    sll $v0, $v0, 1
    sll $v1, $v1, 1
    addu $v1, $v1, $a0
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $a2
    j .L801D2AA8
     sh $a1, 0x0($v0)
.L801D2A8C:
    andi $v0, $v1, 0x40
.L801D2A90:
    beq $v0, $zero, .L801D2AA8
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x4
.L801D2AA0:
    lui $at, %hi(item_menu_step)
    sw $zero, %lo(item_menu_step)($at)
.L801D2AA8:
    lw $ra, 0x94($sp)
    lw $fp, 0x90($sp)
    lw $s7, 0x8C($sp)
    lw $s6, 0x88($sp)
    lw $s5, 0x84($sp)
    lw $s4, 0x80($sp)
    lw $s3, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @table itemmenu 801D0020 D_801D0020
.section .rodata.D_801D0020, "a", @progbits
.globl D_801D0020
D_801D0020:
    .word .L801D1154
    .word .L801D117C
    .word .L801D1204
    .word .L801D1258
    .word .L801D1304
    .word .L801D13EC

# @table itemmenu 801D0038 D_801D0038
.section .rodata.D_801D0038, "a", @progbits
.globl D_801D0038
D_801D0038:
    .word .L801D1AE4
    .word .L801D1C3C
    .word .L801D1D3C
    .word .L801D288C
    .word .L801D289C
    .word .L801D2954

# @table itemmenu 801D0050 D_801D0050
.section .rodata.D_801D0050, "a", @progbits
.globl D_801D0050
D_801D0050:
    .word .L801D2274
    .word .L801D22FC
    .word .L801D2630
    .word .L801D2384
    .word .L801D240C
    .word .L801D26B8
    .word .L801D2760
    .word .L801D2494
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D1E0C
    .word .L801D1E84
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2538
    .word .L801D2068
    .word .L801D2068
    .word .L801D2068
    .word .L801D2068
    .word .L801D2068
    .word .L801D2068
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D2AA8
    .word .L801D1EFC
    .word .L801D1EFC
    .word .L801D1EFC
    .word .L801D1EFC
    .word .L801D1EFC
    .word .L801D1EFC
    .word .L801D1EFC
    .word .L801D1EFC

# @table itemmenu 801D01D0 D_801D01D0
.section .rodata.D_801D01D0, "a", @progbits
.globl D_801D01D0
D_801D01D0:
    .word .L801D2094
    .word .L801D20D8
    .word .L801D211C
    .word .L801D2160
    .word .L801D21A4
    .word .L801D21E8
