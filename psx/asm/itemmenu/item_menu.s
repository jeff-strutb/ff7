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
    lui $at, %hi(D_8009D2C8)
    addiu $at, $at, %lo(D_8009D2C8)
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
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0xA
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x140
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

# @routine itemmenu 801D0CAC MemberHasFullHp
# WHAT IT DOES: Tells whether a member of the party has all his hit points.
# HOW: Compares them with the most he can have.
# Entry: the member. Exit: 1 if so, else 0.
.section .text.MemberHasFullHp, "ax", @progbits
.globl MemberHasFullHp
MemberHasFullHp:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D85E)
    addiu $at, $at, %lo(D_8009D85E)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    nop
    xor $v0, $v0, $v1
    jr $ra
     sltiu $v0, $v0, 0x1

# @routine itemmenu 801D0D24 KnowsAllLowerLimits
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
.L801D0D58:
    jal GetCharacterLimitAttack
     addu $a1, $s0, $zero
    beq $v0, $s4, .L801D0D6C
     sllv $v0, $s3, $s0
    or $s1, $s1, $v0
.L801D0D6C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801D0D58
     addu $a0, $s2, $zero
    addiu $v1, $zero, -0x201
    sll $v0, $s2, 5
    addu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C75A)
    addiu $at, $at, %lo(D_8009C75A)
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

# @routine itemmenu 801D0DCC GetMenuItemRestrictions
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
    beq $s0, $v0, .L801D0E18
     ori $v0, $zero, 0x62
    bne $s0, $v0, .L801D0E38
     addu $v0, $v1, $zero
    lui $v0, %hi(D_8009D5E8)
    lbu $v0, %lo(D_8009D5E8)($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L801D0E38
     addu $v0, $v1, $zero
    j .L801D0E34
     ori $v1, $v1, 0x4
.L801D0E18:
    lui $v0, %hi(locked_menu_items)
    lhu $v0, %lo(locked_menu_items)($v0)
    nop
    andi $v0, $v0, 0x200
    beq $v0, $zero, .L801D0E38
     addu $v0, $v1, $zero
    ori $v1, $v1, 0x4
.L801D0E34:
    addu $v0, $v1, $zero
.L801D0E38:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine itemmenu 801D0E4C SetItemMessage
# WHAT IT DOES: Copies a text into the place for messages.
# HOW: Always 80 bytes, longer than the text.
# Entry: the text. Exit: item_menu_message.
.section .text.SetItemMessage, "ax", @progbits
.globl SetItemMessage
SetItemMessage:
    addu $v1, $zero, $zero
.L801D0E50:
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(item_menu_message)
    addiu $at, $at, %lo(item_menu_message)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x50
    bne $v0, $zero, .L801D0E50
     addiu $a0, $a0, 0x1
    jr $ra
     nop

# @routine itemmenu 801D0E80 RunItemMenu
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
    addiu $sp, $sp, -0x80
    sw $s7, 0x74($sp)
    addu $s7, $a0, $zero
    lui $a0, %hi(menu_picture)
    lw $a0, %lo(menu_picture)($a0)
    sw $ra, 0x78($sp)
    sw $s6, 0x70($sp)
    sw $s5, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    jal DrawMenuTitleLow
     sw $s0, 0x58($sp)
    lui $v1, %hi(item_menu_step)
    lw $v1, %lo(item_menu_step)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801D0FB8
     nop
    lui $v0, %hi(item_menu_wait)
    lw $v0, %lo(item_menu_wait)($v0)
    nop
    bne $v0, $zero, .L801D0F7C
     andi $v0, $s7, 0x2
    lui $v0, %hi(D_801D3DF9)
    lb $v0, %lo(D_801D3DF9)($v0)
    lui $v1, %hi(D_801D3DF0)
    lh $v1, %lo(D_801D3DF0)($v1)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(item_stock)
    addiu $at, $at, %lo(item_stock)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    andi $v1, $v0, 0x1FF
    ori $v0, $zero, 0x6
    beq $v1, $v0, .L801D0F30
     lui $v0, 0x5555
    ori $v0, $zero, 0x46
    bne $v1, $v0, .L801D0F58
     addu $a0, $zero, $zero
    lui $v0, 0x5555
.L801D0F30:
    ori $v0, $v0, 0x5556
    mult $s7, $v0
    addu $a0, $zero, $zero
    sra $v1, $s7, 31
    mfhi $t0
    subu $v1, $t0, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801D0F60
     subu $v0, $s7, $v0
.L801D0F58:
    lui $v0, %hi(D_801D3E0B)
    lb $v0, %lo(D_801D3E0B)($v0)
.L801D0F60:
    nop
    sll $a1, $v0, 3
    subu $a1, $a1, $v0
    sll $a1, $a1, 3
    jal DrawWindowHand
     addiu $a1, $a1, 0x4B
    andi $v0, $s7, 0x2
.L801D0F7C:
    beq $v0, $zero, .L801D0F9C
     ori $a0, $zero, 0xA9
    lui $a1, %hi(D_801D3DF9)
    lb $a1, %lo(D_801D3DF9)($a1)
    nop
    sll $a1, $a1, 4
    jal DrawWindowHand
     addiu $a1, $a1, 0x3C
.L801D0F9C:
    lui $v0, %hi(item_menu_wait)
    lw $v0, %lo(item_menu_wait)($v0)
    nop
    beq $v0, $zero, .L801D0FB8
     addiu $v0, $v0, -0x1
    lui $at, %hi(item_menu_wait)
    sw $v0, %lo(item_menu_wait)($at)
.L801D0FB8:
    jal MarkMenuPart
     ori $a0, $zero, 0x80
    lui $v1, %hi(item_menu_step)
    lw $v1, %lo(item_menu_step)($v1)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801D12D8
     sll $v0, $v1, 2
    lui $at, %hi(D_801D0020)
    addiu $at, $at, %lo(D_801D0020)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D0FF4:
    lui $v0, %hi(D_801D3DE6)
    lb $v0, %lo(D_801D3DE6)($v0)
    ori $a1, $zero, 0xC
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal DrawWindowHand
     addiu $a0, $a0, 0x8
    j .L801D12D8
     nop
.L801D101C:
    andi $v0, $s7, 0x2
    beq $v0, $zero, .L801D1048
     ori $a1, $zero, 0xC
    lui $v0, %hi(D_801D3DE6)
    lb $v0, %lo(D_801D3DE6)($v0)
    nop
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal DrawWindowHand
     addiu $a0, $a0, 0x8
.L801D1048:
    lui $s0, %hi(D_801D3DF9)
    addiu $s0, $s0, %lo(D_801D3DF9)
    lb $a1, 0x0($s0)
    ori $a0, $zero, 0xA9
    sll $a1, $a1, 4
    jal DrawWindowHand
     addiu $a1, $a1, 0x3C
    lb $v1, 0x0($s0)
    lui $v0, %hi(D_801D3DF0)
    lh $v0, %lo(D_801D3DF0)($v0)
    j .L801D1294
     addu $s4, $v1, $v0
.L801D1078:
    andi $v0, $s7, 0x2
    beq $v0, $zero, .L801D10A4
     ori $a1, $zero, 0xC
    lui $v0, %hi(D_801D3DE6)
    lb $v0, %lo(D_801D3DE6)($v0)
    nop
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal DrawWindowHand
     addiu $a0, $a0, 0x8
.L801D10A4:
    lui $v1, %hi(D_801D3DF9)
    lb $v1, %lo(D_801D3DF9)($v1)
    lui $v0, %hi(D_801D3DF0)
    lh $v0, %lo(D_801D3DF0)($v0)
    j .L801D1294
     addu $s4, $v1, $v0
.L801D10BC:
    andi $v0, $s7, 0x2
    beq $v0, $zero, .L801D10E8
     nop
    lui $v0, %hi(D_801D3DE6)
    lb $v0, %lo(D_801D3DE6)($v0)
    ori $a1, $zero, 0xC
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal DrawWindowHand
     addiu $a0, $a0, 0x8
.L801D10E8:
    lui $s0, %hi(D_801D3E1C)
    addiu $s0, $s0, %lo(D_801D3E1C)
    lb $v1, 0x0($s0)
    lui $a1, %hi(D_801D3E1D)
    lb $a1, %lo(D_801D3E1D)($a1)
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v0, $a0, 5
    addu $a0, $a0, $v0
    addu $a0, $a0, $v1
    addiu $a0, $a0, 0x3
    sll $a1, $a1, 4
    jal DrawWindowHand
     addiu $a1, $a1, 0x3C
    lui $v0, %hi(D_801D3E1D)
    lb $v0, %lo(D_801D3E1D)($v0)
    lui $v1, %hi(D_801D3E14)
    lh $v1, %lo(D_801D3E14)($v1)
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
    beq $a1, $v0, .L801D12D8
     ori $a0, $zero, 0xE
    j .L801D12BC
     nop
.L801D1168:
    andi $v0, $s7, 0x2
    beq $v0, $zero, .L801D1198
     addu $s0, $zero, $zero
    lui $v0, %hi(D_801D3DE6)
    lb $v0, %lo(D_801D3DE6)($v0)
    ori $a1, $zero, 0xC
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal DrawWindowHand
     addiu $a0, $a0, 0x8
    addu $s0, $zero, $zero
.L801D1198:
    lui $v0, %hi(D_801D3D74)
    addiu $v0, $v0, %lo(D_801D3D74)
    addu $s3, $v0, $zero
    lui $s2, %hi(D_801D3CF8)
    addiu $s2, $s2, %lo(D_801D3CF8)
    ori $s1, $zero, 0x6
    lh $a0, 0x0($s3)
    lui $v0, %hi(D_801D3E2F)
    lb $v0, %lo(D_801D3E2F)($v0)
    addiu $a0, $a0, -0x12
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(D_801D3D76)
    lh $v0, %lo(D_801D3D76)($v0)
    addiu $a1, $a1, 0x8
    jal DrawWindowHand
     addu $a1, $v0, $a1
.L801D11E0:
    addu $a2, $s2, $zero
    ori $a3, $zero, 0x7
    addiu $s2, $s2, 0xC
    addiu $s0, $s0, 0x1
    lh $a0, 0x0($s3)
    lh $a1, 0x2($s3)
    addiu $a0, $a0, 0x8
    jal DrawMenuTextLow
     addu $a1, $a1, $s1
    slti $v0, $s0, 0x8
    bne $v0, $zero, .L801D11E0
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
    lui $a0, %hi(D_801D3D74)
    addiu $a0, $a0, %lo(D_801D3D74)
    jal DrawMenuWindowLow
     nop
    j .L801D12D8
     nop
.L801D1250:
    andi $v0, $s7, 0x2
    beq $v0, $zero, .L801D127C
     ori $a1, $zero, 0xC
    lui $v0, %hi(D_801D3DE6)
    lb $v0, %lo(D_801D3DE6)($v0)
    nop
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal DrawWindowHand
     addiu $a0, $a0, 0x8
.L801D127C:
    lui $v1, %hi(D_801D3E41)
    lb $v1, %lo(D_801D3E41)($v1)
    lui $v0, %hi(D_801D3E38)
    lh $v0, %lo(D_801D3E38)($v0)
    nop
    addu $s4, $v1, $v0
.L801D1294:
    sll $v0, $s4, 1
    lui $at, %hi(item_stock)
    addiu $at, $at, %lo(item_stock)
    addu $at, $at, $v0
    lhu $a1, 0x0($at)
    ori $v0, $zero, 0xFFFF
    andi $v1, $a1, 0xFFFF
    beq $v1, $v0, .L801D12D8
     ori $a0, $zero, 0x4
    andi $a1, $a1, 0x1FF
.L801D12BC:
    jal GetKernelText
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x10
    ori $a1, $zero, 0x23
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
.L801D12D8:
    jal MarkMenuPart
     ori $a0, $zero, 0x8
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
    lui $v1, %hi(D_801D3DE6)
    lb $v1, %lo(D_801D3DE6)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D13EC
     ori $s1, $zero, 0xD
    addu $s0, $zero, $zero
    ori $s6, $zero, 0x30
    ori $s5, $zero, 0x100
    ori $s4, $zero, 0x38
    ori $s3, $zero, 0x36
    ori $s2, $zero, 0x3B
.L801D1334:
    lui $at, %hi(D_8009CBCF)
    addiu $at, $at, %lo(D_8009CBCF)
    addu $at, $at, $s1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L801D13AC
     ori $a0, $zero, 0x50
    addu $a1, $s2, $zero
    jal DrawMemberSummaryLow
     addu $a2, $s0, $zero
    ori $a0, $zero, 0x16
    addu $a1, $s3, $zero
    ori $a2, $zero, 0x30
    ori $a3, $zero, 0x30
    sw $zero, 0x10($sp)
    sw $s4, 0x14($sp)
    sw $s6, 0x18($sp)
    sw $s6, 0x1C($sp)
    sw $s1, 0x20($sp)
    jal DrawPartyPortraitLow
     sw $zero, 0x24($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x40
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    sh $s5, 0x44($sp)
    jal DrawModeAdd
     sh $s5, 0x46($sp)
.L801D13AC:
    addiu $s1, $s1, 0x1
    addiu $s4, $s4, 0x30
    addiu $s3, $s3, 0x38
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D1334
     addiu $s2, $s2, 0x38
    ori $v0, $zero, 0xAB
    sw $v0, 0x10($sp)
    addiu $a0, $sp, 0x38
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x32
    jal SetMenuRect
     ori $a3, $zero, 0xAA
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x38
.L801D13EC:
    addu $s2, $zero, $zero
    lui $s1, %hi(item_menu_words)
    addiu $s1, $s1, %lo(item_menu_words)
    ori $s0, $zero, 0x22
.L801D13FC:
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xD
    addu $a2, $s1, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $s1, $s1, 0xC
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801D13FC
     addiu $s0, $s0, 0x38
    addiu $a1, $sp, 0x40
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
    lui $v1, %hi(D_801D3DE6)
    lb $v1, %lo(D_801D3DE6)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D1774
     ori $v0, $zero, 0x5
    lui $v1, %hi(item_menu_step)
    lw $v1, %lo(item_menu_step)($v1)
    nop
    bne $v1, $v0, .L801D1518
     nop
    lui $v0, %hi(item_exchange_holding)
    lw $v0, %lo(item_exchange_holding)($v0)
    nop
    beq $v0, $zero, .L801D14F4
     andi $v0, $s7, 0x2
    beq $v0, $zero, .L801D14F4
     nop
    lui $v0, %hi(D_801D3E38)
    lh $v0, %lo(D_801D3E38)($v0)
    lui $v1, %hi(item_exchange_place)
    lw $v1, %lo(item_exchange_place)($v1)
    nop
    subu $v1, $v1, $v0
    lui $v0, %hi(D_801D3E45)
    lb $v0, %lo(D_801D3E45)($v0)
    sll $v1, $v1, 4
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    addiu $v0, $v1, 0xB
    sltiu $v0, $v0, 0x10F
    beq $v0, $zero, .L801D14F4
     ori $a0, $zero, 0xA5
    jal DrawWindowHand
     addiu $a1, $v1, 0x38
.L801D14F4:
    ori $a0, $zero, 0xA9
    lui $a1, %hi(D_801D3E41)
    lb $a1, %lo(D_801D3E41)($a1)
    ori $s5, $zero, 0x5
    sll $a1, $a1, 4
    jal DrawWindowHand
     addiu $a1, $a1, 0x3C
    j .L801D151C
     nop
.L801D1518:
    ori $s5, $zero, 0x1
.L801D151C:
    lui $a0, %hi(item_scroll_bar)
    addiu $a0, $a0, %lo(item_scroll_bar)
    ori $v1, $zero, 0xA
    ori $v0, $zero, 0x140
    sh $v1, 0x0($a0)
    lui $at, %hi(D_801D3E4E)
    sh $v0, %lo(D_801D3E4E)($at)
    sll $v0, $s5, 3
    addu $v0, $v0, $s5
    sll $s0, $v0, 1
    lui $at, %hi(D_801D3DDE)
    addiu $at, $at, %lo(D_801D3DDE)
    addu $at, $at, $s0
    lhu $a1, 0x0($at)
    ori $v0, $zero, 0x160
    lui $at, %hi(D_801D3E52)
    sh $v0, %lo(D_801D3E52)($at)
    ori $v0, $zero, 0x35
    lui $at, %hi(D_801D3E54)
    sh $v0, %lo(D_801D3E54)($at)
    ori $v0, $zero, 0xA5
    lui $at, %hi(D_801D3E56)
    sh $v1, %lo(D_801D3E56)($at)
    lui $at, %hi(D_801D3E58)
    sh $v0, %lo(D_801D3E58)($at)
    lui $at, %hi(D_801D3E50)
    sh $a1, %lo(D_801D3E50)($at)
    jal DrawScrollBarLow
     ori $s6, $zero, 0xA
    lui $at, %hi(D_801D3DE4)
    addiu $at, $at, %lo(D_801D3DE4)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D15B0
     nop
    ori $s6, $zero, 0xB
.L801D15B0:
    jal MarkMenuPart
     ori $a0, $zero, 0x9
    beq $s6, $zero, .L801D1664
     addu $s2, $zero, $zero
.L801D15C0:
    lui $at, %hi(D_801D3DDE)
    addiu $at, $at, %lo(D_801D3DDE)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addu $s1, $v0, $s2
    sll $v0, $s1, 1
    lui $at, %hi(item_stock)
    addiu $at, $at, %lo(item_stock)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    ori $v0, $zero, 0xFFFF
    andi $v1, $a0, 0xFFFF
    beq $v1, $v0, .L801D1654
     andi $s4, $a0, 0x1FF
    jal GetMenuItemRestrictions
     addu $a0, $s4, $zero
    andi $v0, $v0, 0x4
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    andi $s3, $v0, 0x7
    ori $a0, $zero, 0x4
    addu $a1, $s4, $zero
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0xD6
    addu $a2, $v0, $zero
    addu $a3, $s3, $zero
    lui $at, %hi(D_801D3DEB)
    addiu $at, $at, %lo(D_801D3DEB)
    addu $at, $at, $s0
    lb $a1, 0x0($at)
    sll $v0, $s2, 4
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x3A
    jal DrawMenuTextLow
     addu $a1, $v0, $a1
.L801D1654:
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $s6
    bne $v0, $zero, .L801D15C0
     nop
.L801D1664:
    beq $s6, $zero, .L801D1864
     addu $s2, $zero, $zero
    sll $v0, $s5, 3
    addu $v0, $v0, $s5
    sll $s5, $v0, 1
.L801D1678:
    lui $at, %hi(D_801D3DDE)
    addiu $at, $at, %lo(D_801D3DDE)
    addu $at, $at, $s5
    lh $v0, 0x0($at)
    nop
    addu $s1, $v0, $s2
    sll $v0, $s1, 1
    lui $at, %hi(item_stock)
    addiu $at, $at, %lo(item_stock)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0xFFFF
    andi $s1, $v1, 0xFFFF
    beq $s1, $v0, .L801D175C
     andi $s4, $v1, 0x1FF
    addu $a0, $s4, $zero
    jal GetMenuItemRestrictions
     srl $s1, $s1, 9
    andi $v0, $v0, 0x4
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    andi $s3, $v0, 0x7
    ori $a0, $zero, 0xC4
    addu $a2, $s4, $zero
    addu $a3, $zero, $zero
    lui $at, %hi(D_801D3DEB)
    addiu $at, $at, %lo(D_801D3DEB)
    addu $at, $at, $s5
    lb $a1, 0x0($at)
    sll $s0, $s2, 4
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x38
    jal DrawItemIconLow
     addu $a1, $s0, $a1
    ori $a0, $zero, 0x13F
    ori $a2, $zero, 0xD5
    lui $at, %hi(D_801D3DEB)
    addiu $at, $at, %lo(D_801D3DEB)
    addu $at, $at, $s5
    lb $a1, 0x0($at)
    addu $a3, $s3, $zero
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x3C
    jal DrawMenuSignLow
     addu $a1, $s0, $a1
    ori $a0, $zero, 0x140
    addu $a2, $s1, $zero
    lui $at, %hi(D_801D3DEB)
    addiu $at, $at, %lo(D_801D3DEB)
    addu $at, $at, $s5
    lb $a1, 0x0($at)
    ori $a3, $zero, 0x3
    sw $s3, 0x10($sp)
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x3B
    jal DrawNumberLow
     addu $a1, $s0, $a1
.L801D175C:
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $s6
    bne $v0, $zero, .L801D1678
     nop
    j .L801D1868
     addiu $a1, $sp, 0x40
.L801D1774:
    lui $a0, %hi(item_scroll_bar)
    addiu $a0, $a0, %lo(item_scroll_bar)
    ori $v1, $zero, 0xA
    sh $v1, 0x0($a0)
    lui $at, %hi(D_801D3E56)
    sh $v1, %lo(D_801D3E56)($at)
    lui $v1, %hi(D_801D3E14)
    lhu $v1, %lo(D_801D3E14)($v1)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_801D3E4E)
    sh $v0, %lo(D_801D3E4E)($at)
    ori $v0, $zero, 0x160
    lui $at, %hi(D_801D3E52)
    sh $v0, %lo(D_801D3E52)($at)
    ori $v0, $zero, 0x35
    lui $at, %hi(D_801D3E54)
    sh $v0, %lo(D_801D3E54)($at)
    ori $v0, $zero, 0xA5
    lui $at, %hi(D_801D3E58)
    sh $v0, %lo(D_801D3E58)($at)
    lui $at, %hi(D_801D3E50)
    sh $v1, %lo(D_801D3E50)($at)
    jal DrawScrollBarLow
     addu $s2, $zero, $zero
    jal MarkMenuPart
     ori $a0, $zero, 0x9
    addu $s0, $zero, $zero
.L801D17E0:
    sll $s5, $s2, 4
    lui $v0, %hi(D_801D3E14)
    lh $v0, %lo(D_801D3E14)($v0)
    ori $s3, $zero, 0x20
    addu $v0, $v0, $s2
    sll $s1, $v0, 1
.L801D17F8:
    addu $s4, $s1, $s0
    lui $at, %hi(key_item_list)
    addiu $at, $at, %lo(key_item_list)
    addu $at, $at, $s4
    lbu $a1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D1844
     ori $a0, $zero, 0xE
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a0, $s3, $zero
    addu $a2, $v0, $zero
    lui $a1, %hi(D_801D3E21)
    lb $a1, %lo(D_801D3E21)($a1)
    ori $a3, $zero, 0x7
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x3A
    jal DrawMenuTextLow
     addu $a1, $s5, $a1
.L801D1844:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L801D17F8
     addiu $s3, $s3, 0xA6
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0xC
    bne $v0, $zero, .L801D17E0
     addu $s0, $zero, $zero
.L801D1864:
    addiu $a1, $sp, 0x40
.L801D1868:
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
.L801D18BC:
    jal DrawMenuWindowLow
     addu $a0, $s1, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D18BC
     addiu $s1, $s1, 0x8
    jal GetMenuTransition
     nop
    bne $v0, $zero, .L801D293C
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
    beq $v0, $zero, .L801D293C
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_801D0038)
    addiu $at, $at, %lo(D_801D0038)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D1944:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D1A60
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x1
    lui $a0, %hi(D_801D3DE6)
    addiu $a0, $a0, %lo(D_801D3DE6)
    lb $v1, 0x0($a0)
    ori $a1, $zero, 0x1
    beq $v1, $a1, .L801D19B8
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D1994
     nop
    beq $v1, $zero, .L801D19A8
     nop
    j .L801D293C
     nop
.L801D1994:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D1A0C
     addiu $a0, $a0, 0x2C
    j .L801D293C
     nop
.L801D19A8:
    lui $at, %hi(item_menu_step)
    sw $a1, %lo(item_menu_step)($at)
    j .L801D293C
     nop
.L801D19B8:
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
    j .L801D293C
     nop
.L801D1A0C:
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
    j .L801D293C
     nop
.L801D1A60:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D293C
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x5
    jal StartMenuTransition
     addu $a1, $zero, $zero
    jal SetMenuScreen
     addu $a0, $zero, $zero
    j .L801D293C
     nop
.L801D1A9C:
    lui $v0, %hi(D_801D3DF6)
    lh $v0, %lo(D_801D3DF6)($v0)
    nop
    bne $v0, $zero, .L801D293C
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D2924
     andi $v0, $v1, 0x40
    lui $v1, %hi(D_801D3DF9)
    lb $v1, %lo(D_801D3DF9)($v1)
    lui $v0, %hi(D_801D3DF0)
    lh $v0, %lo(D_801D3DF0)($v0)
    nop
    addu $s4, $v1, $v0
    sll $v0, $s4, 1
    lui $at, %hi(item_stock)
    addiu $at, $at, %lo(item_stock)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    ori $v0, $zero, 0xFFFF
    andi $v1, $a0, 0xFFFF
    beq $v1, $v0, .L801D2724
     andi $s4, $a0, 0x1FF
    jal GetMenuItemRestrictions
     addu $a0, $s4, $zero
    andi $v0, $v0, 0x4
    bne $v0, $zero, .L801D2724
     ori $v0, $zero, 0x62
    beq $s4, $v0, .L801D1BA0
     ori $v0, $zero, 0x67
    bne $s4, $v0, .L801D1BE4
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    ori $v1, $zero, 0x1
    ori $v0, $zero, 0x6
    ori $a0, $zero, 0xFF
    lui $at, %hi(D_8009CA50)
    sb $v0, %lo(D_8009CA50)($at)
    ori $v0, $zero, 0x7
    lui $at, %hi(D_8009CA51)
    sb $v1, %lo(D_8009CA51)($at)
    lui $at, %hi(D_8009CA5E)
    sb $v1, %lo(D_8009CA5E)($at)
    lui $at, %hi(D_8009CA5F)
    sb $a0, %lo(D_8009CA5F)($at)
    lui $at, %hi(D_8009CA8C)
    sw $a1, %lo(D_8009CA8C)($at)
    lui $at, %hi(D_8009CAD5)
    sb $v1, %lo(D_8009CAD5)($at)
    lui $at, %hi(D_8009CAD4)
    sb $v0, %lo(D_8009CAD4)($at)
    lui $at, %hi(D_8009CAE2)
    sb $v1, %lo(D_8009CAE2)($at)
    lui $at, %hi(D_8009CAE3)
    sb $a0, %lo(D_8009CAE3)($at)
    lui $at, %hi(D_8009CB10)
    sw $a1, %lo(D_8009CB10)($at)
    j .L801D293C
     nop
.L801D1BA0:
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    ori $a0, $zero, 0x5
    lui $v0, %hi(D_8009D5E8)
    lbu $v0, %lo(D_8009D5E8)($v0)
    nop
    ori $v0, $v0, 0x1
    lui $at, %hi(D_8009D5E8)
    sb $v0, %lo(D_8009D5E8)($at)
    jal StartMenuTransition
     addu $a1, $zero, $zero
    jal SetMenuScreen
     addu $a0, $zero, $zero
    jal CloseMainMenu
     nop
    j .L801D293C
     nop
.L801D1BE4:
    jal PlayItemMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x2
    lui $at, %hi(item_menu_wait)
    sw $zero, %lo(item_menu_wait)($at)
    lui $at, %hi(item_menu_step)
    sw $v0, %lo(item_menu_step)($at)
    j .L801D293C
     nop
.L801D1C08:
    lui $v0, %hi(item_menu_wait)
    lw $v0, %lo(item_menu_wait)($v0)
    nop
    bne $v0, $zero, .L801D293C
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D2734
     andi $v0, $v1, 0x40
    lui $v0, %hi(D_801D3DF9)
    lb $v0, %lo(D_801D3DF9)($v0)
    lui $v1, %hi(D_801D3DF0)
    lh $v1, %lo(D_801D3DF0)($v1)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(item_stock)
    addiu $at, $at, %lo(item_stock)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $v1, %hi(D_801D3E0B)
    lb $v1, %lo(D_801D3E0B)($v1)
    andi $s4, $v0, 0x1FF
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $a0, $v0, .L801D1CA0
     sltiu $v0, $s4, 0x5F
    ori $v0, $zero, 0x6
    beq $s4, $v0, .L801D1C9C
     ori $v0, $zero, 0x46
    bne $s4, $v0, .L801D2724
     nop
.L801D1C9C:
    sltiu $v0, $s4, 0x5F
.L801D1CA0:
    beq $v0, $zero, .L801D293C
     nop
    sll $v0, $s4, 2
    lui $at, %hi(D_801D0050)
    addiu $at, $at, %lo(D_801D0050)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D1CC8:
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_8009C757)
    addiu $at, $at, %lo(D_8009C757)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    andi $v0, $v1, 0x20
    bne $v0, $zero, .L801D2724
     andi $v0, $v1, 0x10
    bne $v0, $zero, .L801D1D00
     andi $v0, $v1, 0xEF
    ori $v0, $v1, 0x20
.L801D1D00:
    lui $at, %hi(D_8009C757)
    addiu $at, $at, %lo(D_8009C757)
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
    bne $v0, $v1, .L801D293C
     nop
    j .L801D2748
     ori $v0, $zero, 0x1
.L801D1D40:
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_8009C757)
    addiu $at, $at, %lo(D_8009C757)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    andi $v0, $v1, 0x20
    bne $v0, $zero, .L801D1D78
     andi $v0, $v1, 0xDF
    andi $v0, $v1, 0x10
    bne $v0, $zero, .L801D2724
     ori $v0, $v1, 0x10
.L801D1D78:
    lui $at, %hi(D_8009C757)
    addiu $at, $at, %lo(D_8009C757)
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
    bne $v0, $v1, .L801D293C
     nop
    j .L801D2748
     ori $v0, $zero, 0x1
.L801D1DB8:
    lui $at, %hi(D_801D3D25)
    addiu $at, $at, %lo(D_801D3D25)
    addu $at, $at, $s4
    lbu $v0, 0x0($at)
    nop
    bne $a0, $v0, .L801D1EE0
     ori $v0, $zero, 0x6
    jal KnowsAllLowerLimits
     nop
    beq $v0, $zero, .L801D1EA0
     addiu $v0, $s4, -0x57
    jal PlayItemMenuSound
     ori $a0, $zero, 0x180
    lui $at, %hi(D_801D3D25)
    addiu $at, $at, %lo(D_801D3D25)
    addu $at, $at, $s4
    lbu $v0, 0x0($at)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_8009C75A)
    addiu $at, $at, %lo(D_8009C75A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    ori $v0, $v0, 0x200
    lui $at, %hi(D_8009C75A)
    addiu $at, $at, %lo(D_8009C75A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal TakeItem
     ori $a0, $s4, 0x200
    jal FindItem
     addu $a0, $s4, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    bne $v0, $v1, .L801D1E64
     addiu $v0, $s4, -0x57
    ori $v0, $zero, 0x1
    lui $at, %hi(item_menu_step)
    sw $v0, %lo(item_menu_step)($at)
    addiu $v0, $s4, -0x57
.L801D1E64:
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    addu $a0, $a0, $v0
    sll $a0, $a0, 1
    lui $v0, %hi(item_replies)
    addiu $v0, $v0, %lo(item_replies)
    jal SetItemMessage
     addu $a0, $a0, $v0
    lui $a0, %hi(item_menu_message)
    addiu $a0, $a0, %lo(item_menu_message)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    j .L801D293C
     nop
.L801D1EA0:
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    addu $a0, $a0, $v0
    sll $a0, $a0, 1
    lui $v0, %hi(D_801D3282)
    addiu $v0, $v0, %lo(D_801D3282)
    addu $a0, $a0, $v0
.L801D1EC0:
    jal SetItemMessage
     nop
    lui $a0, %hi(item_menu_message)
    addiu $a0, $a0, %lo(item_menu_message)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    j .L801D2724
     nop
.L801D1EE0:
    bne $a0, $v0, .L801D1EF8
     slti $v0, $a0, 0x6
    lui $a0, %hi(D_801D3590)
    addiu $a0, $a0, %lo(D_801D3590)
    j .L801D1EC0
     nop
.L801D1EF8:
    bne $v0, $zero, .L801D1F0C
     addiu $v1, $a0, -0x1
    sll $v0, $v1, 1
    j .L801D1F14
     addu $v0, $v0, $v1
.L801D1F0C:
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
.L801D1F14:
    addiu $v0, $v0, 0x2
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $v0, %hi(item_replies)
    addiu $v0, $v0, %lo(item_replies)
    j .L801D1EC0
     addu $a0, $v1, $v0
.L801D1F34:
    addiu $v1, $s4, -0x47
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801D20F0
     sll $v0, $v1, 2
    lui $at, %hi(D_801D01D0)
    addiu $at, $at, %lo(D_801D01D0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D1F60:
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_8009C740)
    addiu $at, $at, %lo(D_8009C740)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0xFF
    beq $v0, $zero, .L801D2724
     addiu $v0, $v1, 0x1
    lui $at, %hi(D_8009C740)
    addiu $at, $at, %lo(D_8009C740)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L801D20F0
     nop
.L801D1FA4:
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_8009C741)
    addiu $at, $at, %lo(D_8009C741)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0xFF
    beq $v0, $zero, .L801D2724
     addiu $v0, $v1, 0x1
    lui $at, %hi(D_8009C741)
    addiu $at, $at, %lo(D_8009C741)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L801D20F0
     nop
.L801D1FE8:
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_8009C742)
    addiu $at, $at, %lo(D_8009C742)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0xFF
    beq $v0, $zero, .L801D2724
     addiu $v0, $v1, 0x1
    lui $at, %hi(D_8009C742)
    addiu $at, $at, %lo(D_8009C742)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L801D20F0
     nop
.L801D202C:
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_8009C743)
    addiu $at, $at, %lo(D_8009C743)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0xFF
    beq $v0, $zero, .L801D2724
     addiu $v0, $v1, 0x1
    lui $at, %hi(D_8009C743)
    addiu $at, $at, %lo(D_8009C743)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L801D20F0
     nop
.L801D2070:
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_8009C744)
    addiu $at, $at, %lo(D_8009C744)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0xFF
    beq $v0, $zero, .L801D2724
     addiu $v0, $v1, 0x1
    lui $at, %hi(D_8009C744)
    addiu $at, $at, %lo(D_8009C744)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L801D20F0
     nop
.L801D20B4:
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_8009C745)
    addiu $at, $at, %lo(D_8009C745)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0xFF
    beq $v0, $zero, .L801D2724
     addiu $v0, $v1, 0x1
    lui $at, %hi(D_8009C745)
    addiu $at, $at, %lo(D_8009C745)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
.L801D20F0:
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    lui $s0, %hi(D_801D3E0B)
    addiu $s0, $s0, %lo(D_801D3E0B)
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
    bne $v0, $v1, .L801D293C
     nop
    j .L801D2748
     ori $v0, $zero, 0x1
.L801D2140:
    lui $s0, %hi(D_801D3E0B)
    addiu $s0, $s0, %lo(D_801D3E0B)
    lb $a0, 0x0($s0)
    jal MemberHasFullHp
     nop
    bne $v0, $zero, .L801D2724
     nop
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2724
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
    bne $v0, $v1, .L801D293C
     nop
    j .L801D2748
     ori $v0, $zero, 0x1
.L801D21C8:
    lui $s0, %hi(D_801D3E0B)
    addiu $s0, $s0, %lo(D_801D3E0B)
    lb $a0, 0x0($s0)
    jal MemberHasFullHp
     nop
    bne $v0, $zero, .L801D2724
     nop
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2724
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
    bne $v0, $v1, .L801D293C
     nop
    j .L801D2748
     ori $v0, $zero, 0x1
.L801D2250:
    lui $s0, %hi(D_801D3E0B)
    addiu $s0, $s0, %lo(D_801D3E0B)
    lb $a0, 0x0($s0)
    jal MemberHasFullMp
     nop
    bne $v0, $zero, .L801D2724
     nop
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2724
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
    bne $v0, $v1, .L801D293C
     nop
    j .L801D2748
     ori $v0, $zero, 0x1
.L801D22D8:
    lui $s0, %hi(D_801D3E0B)
    addiu $s0, $s0, %lo(D_801D3E0B)
    lb $a0, 0x0($s0)
    jal MemberHasFullMp
     nop
    bne $v0, $zero, .L801D2724
     nop
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2724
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
    bne $v0, $v1, .L801D293C
     nop
    j .L801D2748
     ori $v0, $zero, 0x1
.L801D2360:
    lui $s0, %hi(D_801D3E0B)
    addiu $s0, $s0, %lo(D_801D3E0B)
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801D2724
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    lb $a0, 0x0($s0)
    nop
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $at, %hi(D_8009D85E)
    addiu $at, $at, %lo(D_8009D85E)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    nop
    bgez $a1, .L801D23D4
     nop
    addiu $a1, $a1, 0x3
.L801D23D4:
    jal HealMemberHp
     sra $a1, $a1, 2
    jal TakeItem
     ori $a0, $s4, 0x200
    jal FindItem
     addu $a0, $s4, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    bne $v0, $v1, .L801D293C
     nop
    j .L801D2748
     ori $v0, $zero, 0x1
.L801D2404:
    addu $s0, $zero, $zero
    addu $s1, $zero, $zero
    ori $s2, $zero, 0xFF
.L801D2410:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s2, .L801D2450
     nop
    jal MemberHasFullHp
     addu $a0, $s0, $zero
    beq $v0, $zero, .L801D244C
     nop
    jal MemberHasFullMp
     addu $a0, $s0, $zero
    bne $v0, $zero, .L801D2450
     nop
.L801D244C:
    ori $s1, $zero, 0x1
.L801D2450:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D2410
     nop
    beq $s1, $zero, .L801D2724
     addu $s0, $zero, $zero
    ori $s2, $zero, 0xFF
    addu $s1, $zero, $zero
.L801D2470:
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D24BC
     nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s2, .L801D24BC
     addu $a0, $s0, $zero
    jal HealMemberHp
     ori $a1, $zero, 0x2710
    addu $a0, $s0, $zero
    jal HealMemberMp
     ori $a1, $zero, 0x2710
.L801D24BC:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D2470
     addiu $s1, $s1, 0x440
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    jal TakeItem
     ori $a0, $s4, 0x200
    jal FindItem
     addu $a0, $s4, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    bne $v0, $v1, .L801D293C
     nop
    j .L801D2748
     ori $v0, $zero, 0x1
.L801D24FC:
    lui $s0, %hi(D_801D3E0B)
    addiu $s0, $s0, %lo(D_801D3E0B)
    lb $a0, 0x0($s0)
    jal MemberHasFullHp
     nop
    bne $v0, $zero, .L801D2724
     nop
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2724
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
    bne $v0, $v1, .L801D293C
     nop
    j .L801D2748
     ori $v0, $zero, 0x1
.L801D2584:
    lui $s0, %hi(D_801D3E0B)
    addiu $s0, $s0, %lo(D_801D3E0B)
    lb $a0, 0x0($s0)
    jal MemberHasFullHp
     nop
    beq $v0, $zero, .L801D25B4
     nop
    lb $a0, 0x0($s0)
    jal MemberHasFullMp
     nop
    bne $v0, $zero, .L801D2724
     nop
.L801D25B4:
    lb $v0, 0x0($s0)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D2724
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
    bne $v0, $v1, .L801D293C
     nop
    j .L801D2748
     ori $v0, $zero, 0x1
.L801D262C:
    addu $s0, $zero, $zero
    addu $s1, $zero, $zero
    ori $s2, $zero, 0xFF
.L801D2638:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s2, .L801D2678
     nop
    jal MemberHasFullHp
     addu $a0, $s0, $zero
    beq $v0, $zero, .L801D2674
     nop
    jal MemberHasFullMp
     addu $a0, $s0, $zero
    bne $v0, $zero, .L801D2678
     nop
.L801D2674:
    ori $s1, $zero, 0x1
.L801D2678:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D2638
     nop
    beq $s1, $zero, .L801D2724
     addu $s0, $zero, $zero
    ori $s2, $zero, 0xFF
    addu $s1, $zero, $zero
.L801D2698:
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D26E4
     nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s2, .L801D26E4
     addu $a0, $s0, $zero
    jal HealMemberHp
     ori $a1, $zero, 0x2710
    addu $a0, $s0, $zero
    jal HealMemberMp
     ori $a1, $zero, 0x2710
.L801D26E4:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D2698
     addiu $s1, $s1, 0x440
    jal PlayItemMenuSound
     ori $a0, $zero, 0x107
    jal TakeItem
     ori $a0, $s4, 0x200
    jal FindItem
     addu $a0, $s4, $zero
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFFFF
    bne $v0, $v1, .L801D293C
     nop
    j .L801D2748
     ori $v0, $zero, 0x1
.L801D2724:
    jal PlayItemMenuSound
     ori $a0, $zero, 0x3
    j .L801D293C
     nop
.L801D2734:
    beq $v0, $zero, .L801D293C
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x1
.L801D2748:
    lui $at, %hi(item_menu_step)
    sw $v0, %lo(item_menu_step)($at)
    j .L801D293C
     nop
.L801D2758:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    j .L801D2924
     andi $v0, $v0, 0x40
.L801D2768:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D2924
     andi $v0, $v1, 0x40
    jal PlayItemMenuSound
     ori $a0, $zero, 0x1
    lui $v0, %hi(D_801D3E2F)
    addiu $v0, $v0, %lo(D_801D3E2F)
    lb $a0, 0x0($v0)
    nop
    bne $a0, $zero, .L801D2810
     addu $a1, $zero, $zero
    addiu $a0, $v0, 0x7
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0xA
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x1
    sw $v0, 0x1C($sp)
    ori $v0, $zero, 0x140
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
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
    j .L801D293C
     nop
.L801D2810:
    jal SortItemStock
     nop
    j .L801D2934
     nop
.L801D2820:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D2920
     nop
    lui $v1, %hi(item_exchange_holding)
    lw $v1, %lo(item_exchange_holding)($v1)
    nop
    beq $v1, $zero, .L801D285C
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D28AC
     nop
    j .L801D293C
     nop
.L801D285C:
    jal PlayItemMenuSound
     ori $a0, $zero, 0x1
    lui $v0, %hi(D_801D3E40)
    lb $v0, %lo(D_801D3E40)($v0)
    lui $a0, %hi(D_801D3E38)
    lh $a0, %lo(D_801D3E38)($a0)
    lui $v1, %hi(item_exchange_holding)
    lw $v1, %lo(item_exchange_holding)($v1)
    lui $at, %hi(item_exchange_column)
    sw $v0, %lo(item_exchange_column)($at)
    lui $v0, %hi(D_801D3E41)
    lb $v0, %lo(D_801D3E41)($v0)
    addiu $v1, $v1, 0x1
    lui $at, %hi(item_exchange_holding)
    sw $v1, %lo(item_exchange_holding)($at)
    addu $v0, $v0, $a0
    lui $at, %hi(item_exchange_place)
    sw $v0, %lo(item_exchange_place)($at)
    j .L801D293C
     nop
.L801D28AC:
    jal PlayItemMenuSound
     ori $a0, $zero, 0x1
    lui $a1, %hi(item_stock)
    addiu $a1, $a1, %lo(item_stock)
    lui $a2, %hi(D_801D3E41)
    addiu $a2, $a2, %lo(D_801D3E41)
    lui $v1, %hi(item_exchange_place)
    lw $v1, %lo(item_exchange_place)($v1)
    lb $v0, 0x0($a2)
    lui $a0, %hi(D_801D3E38)
    lh $a0, %lo(D_801D3E38)($a0)
    sll $v1, $v1, 1
    addu $v1, $v1, $a1
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $a1
    lhu $v0, 0x0($v0)
    lhu $a0, 0x0($v1)
    sh $v0, 0x0($v1)
    lb $v0, 0x0($a2)
    lui $v1, %hi(D_801D3E38)
    lh $v1, %lo(D_801D3E38)($v1)
    lui $at, %hi(item_exchange_holding)
    sw $zero, %lo(item_exchange_holding)($at)
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $a1
    j .L801D293C
     sh $a0, 0x0($v0)
.L801D2920:
    andi $v0, $v1, 0x40
.L801D2924:
    beq $v0, $zero, .L801D293C
     nop
    jal PlayItemMenuSound
     ori $a0, $zero, 0x4
.L801D2934:
    lui $at, %hi(item_menu_step)
    sw $zero, %lo(item_menu_step)($at)
.L801D293C:
    lw $ra, 0x78($sp)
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

# @table itemmenu 801D0020 D_801D0020
.section .rodata.D_801D0020, "a", @progbits
.globl D_801D0020
D_801D0020:
    .word .L801D0FF4
    .word .L801D101C
    .word .L801D1078
    .word .L801D10BC
    .word .L801D1168
    .word .L801D1250

# @table itemmenu 801D0038 D_801D0038
.section .rodata.D_801D0038, "a", @progbits
.globl D_801D0038
D_801D0038:
    .word .L801D1944
    .word .L801D1A9C
    .word .L801D1C08
    .word .L801D2758
    .word .L801D2768
    .word .L801D2820

# @table itemmenu 801D0050 D_801D0050
.section .rodata.D_801D0050, "a", @progbits
.globl D_801D0050
D_801D0050:
    .word .L801D2140
    .word .L801D21C8
    .word .L801D24FC
    .word .L801D2250
    .word .L801D22D8
    .word .L801D2584
    .word .L801D262C
    .word .L801D2360
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D1CC8
    .word .L801D1D40
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D2404
    .word .L801D1F34
    .word .L801D1F34
    .word .L801D1F34
    .word .L801D1F34
    .word .L801D1F34
    .word .L801D1F34
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D293C
    .word .L801D1DB8
    .word .L801D1DB8
    .word .L801D1DB8
    .word .L801D1DB8
    .word .L801D1DB8
    .word .L801D1DB8
    .word .L801D1DB8
    .word .L801D1DB8

# @table itemmenu 801D01D0 D_801D01D0
.section .rodata.D_801D01D0, "a", @progbits
.globl D_801D01D0
D_801D01D0:
    .word .L801D1F60
    .word .L801D1FA4
    .word .L801D1FE8
    .word .L801D202C
    .word .L801D2070
    .word .L801D20B4
