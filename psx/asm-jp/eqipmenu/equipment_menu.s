# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine eqipmenu 801D0184 DrawEquipmentSlotsLow
# WHAT IT DOES: Draws the materia slots of a weapon or an armor.
# HOW: The links lie over the slots, so they are drawn first. Slots 3 and 7 are the right ends of a
#      pair. Slots from 5 up have the look of equipment that lets materia grow.
# Entry: the place and the eight slots. Exit: nothing.
.section .text.DrawEquipmentSlotsLow, "ax", @progbits
.globl DrawEquipmentSlotsLow
DrawEquipmentSlotsLow:
    addiu $sp, $sp, -0x50
    sw $s7, 0x44($sp)
    addu $s7, $a0, $zero
    sw $s6, 0x40($sp)
    addu $s6, $a1, $zero
    sw $s4, 0x38($sp)
    addu $s4, $a2, $zero
    sw $s2, 0x30($sp)
    addu $s2, $zero, $zero
    sw $s5, 0x3C($sp)
    ori $s5, $zero, 0x3
    sw $s3, 0x34($sp)
    ori $s3, $zero, 0x10
    sw $s1, 0x2C($sp)
    addu $s1, $s7, $zero
    sw $s0, 0x28($sp)
    addu $s0, $s4, $zero
    sw $ra, 0x48($sp)
.L801D01CC:
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $zero, .L801D0220
     nop
    beq $v1, $s5, .L801D01EC
     ori $v0, $zero, 0x7
    bne $v1, $v0, .L801D0220
     nop
.L801D01EC:
    addiu $a0, $s1, -0x8
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $s6, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x70
    ori $a3, $zero, 0x30
    ori $v0, $zero, 0x1
    sw $s3, 0x10($sp)
    sw $s3, 0x14($sp)
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
.L801D0220:
    addiu $s1, $s1, 0x10
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x8
    bne $v0, $zero, .L801D01CC
     addiu $s0, $s0, 0x1
    sll $s3, $s6, 16
    ori $s2, $zero, 0x10
    ori $s5, $zero, 0x1
    addu $s1, $s7, $zero
    addu $s0, $s4, $zero
.L801D0248:
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801D0298
     sltiu $v0, $v0, 0x5
    bne $v0, $zero, .L801D0274
     sll $a0, $s1, 16
    sra $a0, $a0, 16
    sra $a1, $s3, 16
    ori $a2, $zero, 0x80
    j .L801D0284
     ori $a3, $zero, 0x30
.L801D0274:
    sra $a0, $a0, 16
    sra $a1, $s3, 16
    ori $a2, $zero, 0x70
    ori $a3, $zero, 0x20
.L801D0284:
    sw $s2, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s5, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
.L801D0298:
    addiu $s0, $s0, 0x1
    addiu $v0, $s4, 0x8
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801D0248
     addiu $s1, $s1, 0x10
    addiu $a0, $sp, 0x20
    addiu $v0, $s7, -0x2
    sh $v0, 0x20($sp)
    ori $v0, $zero, 0x80
    sh $v0, 0x24($sp)
    ori $v0, $zero, 0xB
    sh $s6, 0x22($sp)
    jal DrawRectFrameLow
     sh $v0, 0x26($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    lw $ra, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine eqipmenu 801D0314 ListFittingEquipment
# WHAT IT DOES: Lists the weapons, armor or accessories of the stock that the member can wear.
# HOW: It goes through all places of the stock. The tables of equipment say with one bit for each
#      character who can wear a thing. The rest of the list is filled with 255.
# Entry: 0 weapons, 1 armor, 2 accessories. Exit: equipment_list the list, equipment_list_length its length.
.section .text.ListFittingEquipment, "ax", @progbits
.globl ListFittingEquipment
ListFittingEquipment:
    ori $v0, $zero, 0x1
    beq $a0, $v0, .L801D03F8
     slti $v0, $a0, 0x2
    beq $v0, $zero, .L801D0338
     nop
    beq $a0, $zero, .L801D034C
     addu $a2, $zero, $zero
    j .L801D0534
     nop
.L801D0338:
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L801D04A0
     addu $a2, $zero, $zero
    j .L801D0534
     nop
.L801D034C:
    addu $a1, $zero, $zero
    ori $t2, $zero, 0xFFFF
    lui $v0, %hi(item_stock)
    addiu $v0, $v0, %lo(item_stock)
    addiu $t1, $v0, -0x4
    addu $t0, $v0, $zero
    lui $a3, %hi(equipment_list)
    addiu $a3, $a3, %lo(equipment_list)
.L801D036C:
    lhu $v0, 0x0($t0)
    nop
    beq $v0, $t2, .L801D03E0
     andi $a0, $v0, 0x1FF
    addiu $v1, $a0, -0x80
    sltiu $v0, $v1, 0x80
    beq $v0, $zero, .L801D03E0
     addu $a0, $v1, $zero
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(equipment_member)
    lw $v1, %lo(equipment_member)($v1)
    lui $at, %hi(D_80073716)
    addiu $at, $at, %lo(D_80073716)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $v1, $v1, $t1
    lbu $v1, 0x0($v1)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D03E0
     nop
    sb $a0, 0x0($a3)
    addiu $a3, $a3, 0x1
    addiu $a1, $a1, 0x1
.L801D03E0:
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x140
    bne $v0, $zero, .L801D036C
     addiu $t0, $t0, 0x2
    j .L801D0534
     nop
.L801D03F8:
    addu $a2, $zero, $zero
    addu $a1, $zero, $zero
    ori $t2, $zero, 0xFFFF
    lui $v0, %hi(item_stock)
    addiu $v0, $v0, %lo(item_stock)
    addiu $t1, $v0, -0x4
    addu $t0, $v0, $zero
    lui $a3, %hi(equipment_list)
    addiu $a3, $a3, %lo(equipment_list)
.L801D041C:
    lhu $v0, 0x0($t0)
    nop
    beq $v0, $t2, .L801D0488
     andi $a0, $v0, 0x1FF
    addiu $v1, $a0, -0x100
    sltiu $v0, $v1, 0x20
    beq $v0, $zero, .L801D0488
     addu $a0, $v1, $zero
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(equipment_member)
    lw $v1, %lo(equipment_member)($v1)
    lui $at, %hi(D_80071CBE)
    addiu $at, $at, %lo(D_80071CBE)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $v1, $v1, $t1
    lbu $v1, 0x0($v1)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D0488
     nop
    sb $a0, 0x0($a3)
    addiu $a3, $a3, 0x1
    addiu $a1, $a1, 0x1
.L801D0488:
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x140
    bne $v0, $zero, .L801D041C
     addiu $t0, $t0, 0x2
    j .L801D0534
     nop
.L801D04A0:
    addu $a1, $zero, $zero
    ori $t2, $zero, 0xFFFF
    lui $v0, %hi(item_stock)
    addiu $v0, $v0, %lo(item_stock)
    addiu $t1, $v0, -0x4
    addu $t0, $v0, $zero
    lui $a3, %hi(equipment_list)
    addiu $a3, $a3, %lo(equipment_list)
.L801D04C0:
    lhu $v0, 0x0($t0)
    nop
    beq $v0, $t2, .L801D0524
     andi $a0, $v0, 0x1FF
    addiu $v1, $a0, -0x120
    sltiu $v0, $v1, 0x40
    beq $v0, $zero, .L801D0524
     addu $a0, $v1, $zero
    sll $v0, $a0, 4
    lui $v1, %hi(equipment_member)
    lw $v1, %lo(equipment_member)($v1)
    lui $at, %hi(D_80071A98)
    addiu $at, $at, %lo(D_80071A98)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $v1, $v1, $t1
    lbu $v1, 0x0($v1)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D0524
     nop
    sb $a0, 0x0($a3)
    addiu $a3, $a3, 0x1
    addiu $a1, $a1, 0x1
.L801D0524:
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x140
    bne $v0, $zero, .L801D04C0
     addiu $t0, $t0, 0x2
.L801D0534:
    lui $at, %hi(equipment_list_length)
    sw $a1, %lo(equipment_list_length)($at)
    slti $v0, $a1, 0x30
    beq $v0, $zero, .L801D056C
     nop
    ori $v1, $zero, 0xFF
.L801D054C:
    lui $at, %hi(equipment_list)
    addiu $at, $at, %lo(equipment_list)
    addu $at, $at, $a1
    sb $v1, 0x0($at)
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x30
    bne $v0, $zero, .L801D054C
     nop
.L801D056C:
    jr $ra
     nop

# @routine eqipmenu 801D0574 OpenEquipMenu
# WHAT IT DOES: Opens the equipment menu for the chosen member of the party.
# HOW: It sets the first step and the two cursors.
# Entry: menu_member the member. Exit: nothing.
.section .text.OpenEquipMenu, "ax", @progbits
.globl OpenEquipMenu
OpenEquipMenu:
    addiu $sp, $sp, -0x48
    sw $s1, 0x3C($sp)
    lui $s1, %hi(equipment_cursors)
    addiu $s1, $s1, %lo(equipment_cursors)
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $v1, %hi(menu_member)
    lw $v1, %lo(menu_member)($v1)
    ori $v0, $zero, 0x3
    sw $s0, 0x38($sp)
    ori $s0, $zero, 0x1
    sw $ra, 0x40($sp)
    lui $at, %hi(equipment_step)
    sw $zero, %lo(equipment_step)($at)
    lui $at, %hi(equipment_changed)
    sw $zero, %lo(equipment_changed)($at)
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $s0, 0x30($sp)
    sw $zero, 0x34($sp)
    lui $at, %hi(equipment_member)
    sw $v1, %lo(equipment_member)($at)
    jal MenuCursorInit
     ori $a3, $zero, 0x1
    addiu $a0, $s1, 0x12
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x8
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x10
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
    lw $ra, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine eqipmenu 801D064C EquipmentMenuClose
# WHAT IT DOES: Nothing. The menu has a routine for its end, and there is nothing to do.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.EquipmentMenuClose, "ax", @progbits
.globl EquipmentMenuClose
EquipmentMenuClose:
    jr $ra
     nop

# @routine eqipmenu 801D0654 DrawEquipmentStatsLow
# WHAT IT DOES: Draws the seven figures the equipment gives, and beside them what they would be with
#               the thing under the cursor.
# HOW: A figure that grows is green, one that falls red, one that stays white. Equipment gives no
#      magic attack, so that row is always 0. An accessory changes no figure here.
# Entry: the place of the first row. Exit: nothing.
.section .text.DrawEquipmentStatsLow, "ax", @progbits
.globl DrawEquipmentStatsLow
DrawEquipmentStatsLow:
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
    addiu $sp, $sp, -0x68
    sw $s4, 0x50($sp)
    addu $s4, $a0, $zero
    sw $s3, 0x4C($sp)
    addu $s3, $a1, $zero
    sw $s2, 0x48($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x44($sp)
    lui $s1, %hi(D_801D825C)
    addiu $s1, $s1, %lo(D_801D825C)
    sw $s0, 0x40($sp)
    addu $s0, $s3, $zero
    sw $ra, 0x64($sp)
    sw $fp, 0x60($sp)
    sw $s7, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $s5, 0x0($at)
.L801D06B0:
    addu $a0, $s4, $zero
    addu $a1, $s0, $zero
    addu $a2, $s1, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addiu $a0, $s4, 0x74
    addu $a1, $s0, $zero
    ori $a2, $zero, 0xDA
    jal DrawMenuSignLow
     ori $a3, $zero, 0x5
    addiu $s1, $s1, 0xE
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x7
    bne $v0, $zero, .L801D06B0
     addiu $s0, $s0, 0xC
    addiu $s1, $s4, 0x58
    addu $a0, $s1, $zero
    sll $v0, $s5, 2
    addu $a1, $s3, $zero
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $a3, $zero, 0x3
    sll $a2, $v0, 5
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $at, %hi(D_8009BDA4)
    addiu $at, $at, %lo(D_8009BDA4)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    ori $s0, $zero, 0x7
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8007370C)
    addiu $at, $at, %lo(D_8007370C)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
    lui $at, %hi(D_8009BDA5)
    addiu $at, $at, %lo(D_8009BDA5)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    lui $at, %hi(D_80073710)
    addiu $at, $at, %lo(D_80073710)
    addu $at, $at, $v0
    lbu $s5, 0x0($at)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80071CAE)
    addiu $at, $at, %lo(D_80071CAE)
    addu $at, $at, $v0
    lbu $s6, 0x0($at)
    lui $at, %hi(D_80071CB0)
    addiu $at, $at, %lo(D_80071CB0)
    addu $at, $at, $v0
    lbu $s7, 0x0($at)
    lui $at, %hi(D_80071CAF)
    addiu $at, $at, %lo(D_80071CAF)
    addu $at, $at, $v0
    lbu $fp, 0x0($at)
    lui $at, %hi(D_80071CB1)
    addiu $at, $at, %lo(D_80071CB1)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addu $a2, $s2, $zero
    sw $s0, 0x10($sp)
    jal DrawNumberLow
     sw $v0, 0x38($sp)
    addu $a0, $s1, $zero
    addiu $a1, $s3, 0xC
    addu $a2, $s5, $zero
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    addiu $a1, $s3, 0x18
    addu $a2, $s6, $zero
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    addiu $a1, $s3, 0x24
    addu $a2, $s7, $zero
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    addiu $a1, $s3, 0x30
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    addiu $a1, $s3, 0x3C
    addu $a2, $fp, $zero
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    addiu $a1, $s3, 0x48
    lw $a2, 0x38($sp)
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addu $s0, $s2, $zero
    lw $t0, 0x38($sp)
    lui $v0, %hi(equipment_step)
    lw $v0, %lo(equipment_step)($v0)
    addu $s1, $s5, $zero
    sw $s6, 0x18($sp)
    sw $s7, 0x20($sp)
    sw $fp, 0x28($sp)
    beq $v0, $zero, .L801D0B84
     sw $t0, 0x30($sp)
    lui $v1, %hi(D_801D88B3)
    lb $v1, %lo(D_801D88B3)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D099C
     nop
    beq $v1, $zero, .L801D08B4
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D091C
     slt $v0, $s0, $s2
    j .L801D09A0
     nop
.L801D08B4:
    lui $v0, %hi(D_801D88C5)
    lb $v0, %lo(D_801D88C5)($v0)
    lui $v1, %hi(D_801D88BC)
    lh $v1, %lo(D_801D88BC)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(equipment_list)
    addiu $at, $at, %lo(equipment_list)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8007370C)
    addiu $at, $at, %lo(D_8007370C)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
    lui $at, %hi(D_80073710)
    addiu $at, $at, %lo(D_80073710)
    addu $at, $at, $v0
    lbu $s5, 0x0($at)
    j .L801D09A0
     slt $v0, $s0, $s2
.L801D091C:
    lui $v0, %hi(D_801D88C5)
    lb $v0, %lo(D_801D88C5)($v0)
    lui $v1, %hi(D_801D88BC)
    lh $v1, %lo(D_801D88BC)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(equipment_list)
    addiu $at, $at, %lo(equipment_list)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80071CAE)
    addiu $at, $at, %lo(D_80071CAE)
    addu $at, $at, $v0
    lbu $s6, 0x0($at)
    lui $at, %hi(D_80071CB0)
    addiu $at, $at, %lo(D_80071CB0)
    addu $at, $at, $v0
    lbu $s7, 0x0($at)
    lui $at, %hi(D_80071CAF)
    addiu $at, $at, %lo(D_80071CAF)
    addu $at, $at, $v0
    lbu $fp, 0x0($at)
    lui $at, %hi(D_80071CB1)
    addiu $at, $at, %lo(D_80071CB1)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sw $v0, 0x38($sp)
.L801D099C:
    slt $v0, $s0, $s2
.L801D09A0:
    beq $v0, $zero, .L801D09B0
     slt $v0, $s2, $s0
    j .L801D09BC
     ori $v1, $zero, 0x6
.L801D09B0:
    beq $v0, $zero, .L801D09BC
     ori $v1, $zero, 0x7
    ori $v1, $zero, 0x2
.L801D09BC:
    sw $v1, 0x10($sp)
    addiu $a0, $s4, 0x82
    addu $a1, $s3, $zero
    addu $a2, $s2, $zero
    jal DrawNumberLow
     ori $a3, $zero, 0x3
    slt $v0, $s1, $s5
    beq $v0, $zero, .L801D09E8
     slt $v0, $s5, $s1
    j .L801D09F4
     ori $v1, $zero, 0x6
.L801D09E8:
    beq $v0, $zero, .L801D09F4
     ori $v1, $zero, 0x7
    ori $v1, $zero, 0x2
.L801D09F4:
    addiu $a0, $s4, 0x82
    addiu $a1, $s3, 0xC
    addu $a2, $s5, $zero
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $v1, 0x10($sp)
    lw $t1, 0x18($sp)
    nop
    slt $v0, $t1, $s6
    beq $v0, $zero, .L801D0A28
     nop
    j .L801D0A40
     ori $v1, $zero, 0x6
.L801D0A28:
    lw $t0, 0x18($sp)
    nop
    slt $v0, $s6, $t0
    beq $v0, $zero, .L801D0A40
     ori $v1, $zero, 0x7
    ori $v1, $zero, 0x2
.L801D0A40:
    addiu $a0, $s4, 0x82
    addiu $a1, $s3, 0x18
    addu $a2, $s6, $zero
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $v1, 0x10($sp)
    lw $t1, 0x20($sp)
    nop
    slt $v0, $t1, $s7
    beq $v0, $zero, .L801D0A74
     nop
    j .L801D0A8C
     ori $v1, $zero, 0x6
.L801D0A74:
    lw $t0, 0x20($sp)
    nop
    slt $v0, $s7, $t0
    beq $v0, $zero, .L801D0A8C
     ori $v1, $zero, 0x7
    ori $v1, $zero, 0x2
.L801D0A8C:
    sw $v1, 0x10($sp)
    addiu $a0, $s4, 0x82
    addiu $a1, $s3, 0x24
    addu $a2, $s7, $zero
    jal DrawNumberLow
     ori $a3, $zero, 0x3
    addu $t1, $zero, $zero
    slti $v0, $t1, 0x0
    beq $v0, $zero, .L801D0ABC
     addu $t0, $zero, $zero
    j .L801D0ACC
     ori $v1, $zero, 0x6
.L801D0ABC:
    slti $v0, $t0, 0x0
    beq $v0, $zero, .L801D0ACC
     ori $v1, $zero, 0x7
    ori $v1, $zero, 0x2
.L801D0ACC:
    addiu $a0, $s4, 0x82
    addiu $a1, $s3, 0x30
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $v1, 0x10($sp)
    lw $t1, 0x28($sp)
    nop
    slt $v0, $t1, $fp
    beq $v0, $zero, .L801D0B00
     nop
    j .L801D0B18
     ori $v1, $zero, 0x6
.L801D0B00:
    lw $t0, 0x28($sp)
    nop
    slt $v0, $fp, $t0
    beq $v0, $zero, .L801D0B18
     ori $v1, $zero, 0x7
    ori $v1, $zero, 0x2
.L801D0B18:
    addiu $a0, $s4, 0x82
    addiu $a1, $s3, 0x3C
    addu $a2, $fp, $zero
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $v1, 0x10($sp)
    lw $t1, 0x30($sp)
    lw $t0, 0x38($sp)
    nop
    slt $v0, $t1, $t0
    beq $v0, $zero, .L801D0B50
     nop
    j .L801D0B6C
     ori $v1, $zero, 0x6
.L801D0B50:
    lw $t1, 0x38($sp)
    lw $t0, 0x30($sp)
    nop
    slt $v0, $t1, $t0
    beq $v0, $zero, .L801D0B6C
     ori $v1, $zero, 0x7
    ori $v1, $zero, 0x2
.L801D0B6C:
    addiu $a0, $s4, 0x82
    addiu $a1, $s3, 0x48
    lw $a2, 0x38($sp)
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $v1, 0x10($sp)
.L801D0B84:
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

# @routine eqipmenu 801D0BB8 RunEquipMenu
# WHAT IT DOES: One picture of the equipment menu: draws all of it and does what the buttons ask.
# HOW: What is drawn first lies on top, so the windows come last. L1 and R1 go to another member,
#      square to the materia menu, triangle takes the accessory off. Cross goes back, and to the
#      materia menu if a weapon or an armor was changed. Materia for which the new thing has no slot
#      go to the stock.
# Entry: the number of the picture; while the list is open the first cursor blinks with it. Exit: no result,
#        though it is declared with one.
.section .text.RunEquipMenu, "ax", @progbits
.globl RunEquipMenu
RunEquipMenu:
    addiu $sp, $sp, -0x80
    sw $s7, 0x74($sp)
    addu $s7, $a0, $zero
    lui $a0, %hi(menu_picture)
    lw $a0, %lo(menu_picture)($a0)
    sw $ra, 0x7C($sp)
    sw $fp, 0x78($sp)
    sw $s6, 0x70($sp)
    sw $s5, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    jal DrawMenuTitleLow
     sw $s0, 0x58($sp)
    lui $fp, %hi(character_records)
    addiu $fp, $fp, %lo(character_records)
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
    ori $a0, $zero, 0x1
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $v1, %hi(equipment_step)
    lw $v1, %lo(equipment_step)($v1)
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $s6, 0x0($at)
    bne $v1, $a0, .L801D0DD8
     addiu $a1, $sp, 0x40
    lui $v1, %hi(equipment_list_length)
    lw $v1, %lo(equipment_list_length)($v1)
    nop
    slti $v0, $v1, 0x9
    bne $v0, $zero, .L801D0CB0
     ori $v0, $zero, 0x8
    lui $a0, %hi(equipment_scroll_bar)
    addiu $a0, $a0, %lo(equipment_scroll_bar)
    sh $v0, 0x0($a0)
    lui $at, %hi(D_801D88FE)
    sh $v1, %lo(D_801D88FE)($at)
    lui $v1, %hi(D_801D88BC)
    lhu $v1, %lo(D_801D88BC)($v1)
    ori $v0, $zero, 0x160
    lui $at, %hi(D_801D8902)
    sh $v0, %lo(D_801D8902)($at)
    ori $v0, $zero, 0x55
    lui $at, %hi(D_801D8904)
    sh $v0, %lo(D_801D8904)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(D_801D8906)
    sh $v0, %lo(D_801D8906)($at)
    ori $v0, $zero, 0x85
    lui $at, %hi(D_801D8908)
    sh $v0, %lo(D_801D8908)($at)
    lui $at, %hi(D_801D8900)
    sh $v1, %lo(D_801D8900)($at)
    jal DrawScrollBarLow
     nop
.L801D0CB0:
    jal MarkMenuPart
     ori $a0, $zero, 0x9
    lui $v1, %hi(equipment_list_length)
    lw $v1, %lo(equipment_list_length)($v1)
    nop
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L801D0CD4
     ori $s1, $zero, 0x8
    addu $s1, $v1, $zero
.L801D0CD4:
    lui $v1, %hi(D_801D88C2)
    addiu $v1, $v1, %lo(D_801D88C2)
    lh $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L801D0CF0
     nop
    addiu $s1, $s1, 0x1
.L801D0CF0:
    blez $s1, .L801D0DD4
     addu $s0, $zero, $zero
    addiu $s3, $v1, -0xF
    lui $s5, %hi(equipment_list)
    addiu $s5, $s5, %lo(equipment_list)
.L801D0D04:
    lb $v1, 0x0($s3)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D0D5C
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D0D2C
     nop
    beq $v1, $zero, .L801D0D40
     nop
    j .L801D0D94
     nop
.L801D0D2C:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D0D78
     nop
    j .L801D0D94
     nop
.L801D0D40:
    lh $v0, 0x9($s3)
    nop
    addu $v0, $s0, $v0
    addu $v0, $v0, $s5
    lbu $v0, 0x0($v0)
    j .L801D0D94
     addiu $s2, $v0, 0x80
.L801D0D5C:
    lh $v0, 0x9($s3)
    nop
    addu $v0, $s0, $v0
    addu $v0, $v0, $s5
    lbu $v0, 0x0($v0)
    j .L801D0D94
     addiu $s2, $v0, 0x100
.L801D0D78:
    lh $v0, 0x9($s3)
    nop
    addu $v0, $s0, $v0
    addu $v0, $v0, $s5
    lbu $v0, 0x0($v0)
    nop
    addiu $s2, $v0, 0x120
.L801D0D94:
    jal GetItemName
     addu $a0, $s2, $zero
    ori $a0, $zero, 0xF6
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x7
    sll $v0, $s0, 4
    lui $a1, %hi(D_801D88C9)
    lb $a1, %lo(D_801D88C9)($a1)
    addiu $s0, $s0, 0x1
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x5A
    jal DrawMenuTextLow
     addu $a1, $v0, $a1
    slt $v0, $s0, $s1
    bne $v0, $zero, .L801D0D04
     nop
.L801D0DD4:
    addiu $a1, $sp, 0x40
.L801D0DD8:
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    ori $v0, $zero, 0xB2
    sh $v0, 0x40($sp)
    ori $v0, $zero, 0x55
    sh $v0, 0x42($sp)
    ori $v0, $zero, 0xBA
    sh $v0, 0x44($sp)
    ori $v0, $zero, 0x85
    sh $v0, 0x46($sp)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    lui $s0, %hi(equipment_step)
    lw $s0, %lo(equipment_step)($s0)
    nop
    beq $s0, $zero, .L801D0E48
     ori $v0, $zero, 0x1
    beq $s0, $v0, .L801D0FA8
     andi $v0, $s7, 0x2
    j .L801D1190
     nop
.L801D0E48:
    lui $s1, %hi(D_801D88B3)
    addiu $s1, $s1, %lo(D_801D88B3)
    lb $a1, 0x0($s1)
    ori $a0, $zero, 0x7C
    sll $a1, $a1, 4
    jal DrawWindowHand
     ori $a1, $a1, 0xD
    lb $v1, 0x0($s1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D1190
     ori $a0, $zero, 0x8
    ori $a1, $zero, 0x28
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x10
    addu $a2, $v0, $zero
    lui $s0, %hi(D_801D833E)
    addiu $s0, $s0, %lo(D_801D833E)
    lh $a1, 0x0($s0)
    ori $a3, $zero, 0x5
    jal DrawMenuTextLow
     addiu $a1, $a1, 0xA
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x29
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x10
    addu $a2, $v0, $zero
    lh $a1, 0x0($s0)
    ori $a3, $zero, 0x5
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x1E
    lb $v1, 0x0($s1)
    nop
    beq $v1, $zero, .L801D0EE8
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D0F48
     slti $v0, $s4, 0x4
    j .L801D1130
     nop
.L801D0EE8:
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $a2, %hi(D_80073724)
    addiu $a2, $a2, %lo(D_80073724)
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lh $a1, 0x0($s0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA4)
    addiu $at, $at, %lo(D_8009BDA4)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
    j .L801D109C
     ori $a0, $zero, 0x5C
.L801D0F48:
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $a2, %hi(D_80071CB5)
    addiu $a2, $a2, %lo(D_80071CB5)
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lh $a1, 0x0($s0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA5)
    addiu $at, $at, %lo(D_8009BDA5)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
    j .L801D1100
     ori $a0, $zero, 0x5C
.L801D0FA8:
    beq $v0, $zero, .L801D0FC8
     ori $a0, $zero, 0x7C
    lui $a1, %hi(D_801D88B3)
    lb $a1, %lo(D_801D88B3)($a1)
    nop
    sll $a1, $a1, 4
    jal DrawWindowHand
     ori $a1, $a1, 0xD
.L801D0FC8:
    lui $s2, %hi(D_801D88C5)
    addiu $s2, $s2, %lo(D_801D88C5)
    lb $a1, 0x0($s2)
    ori $a0, $zero, 0xDD
    sll $a1, $a1, 4
    jal DrawWindowHand
     addiu $a1, $a1, 0x5C
    lui $v1, %hi(D_801D88B3)
    lb $v1, %lo(D_801D88B3)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D1190
     ori $a0, $zero, 0x8
    ori $a1, $zero, 0x28
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x10
    addu $a2, $v0, $zero
    lui $s1, %hi(D_801D833E)
    addiu $s1, $s1, %lo(D_801D833E)
    lh $a1, 0x0($s1)
    ori $a3, $zero, 0x5
    jal DrawMenuTextLow
     addiu $a1, $a1, 0xA
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x29
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x10
    addu $a2, $v0, $zero
    lh $a1, 0x0($s1)
    ori $a3, $zero, 0x5
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x1E
    lui $v0, %hi(D_801D88B3)
    lb $v0, %lo(D_801D88B3)($v0)
    nop
    beq $v0, $zero, .L801D1070
     ori $a0, $zero, 0x5C
    beq $v0, $s0, .L801D10D4
     slti $v0, $s4, 0x4
    j .L801D1130
     nop
.L801D1070:
    lui $a2, %hi(D_80073724)
    addiu $a2, $a2, %lo(D_80073724)
    lb $v0, 0x0($s2)
    lui $v1, %hi(D_801D88BC)
    lh $v1, %lo(D_801D88BC)($v1)
    lh $a1, 0x0($s1)
    addu $v0, $v0, $v1
    lui $at, %hi(equipment_list)
    addiu $at, $at, %lo(equipment_list)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
.L801D109C:
    addiu $a1, $a1, 0xA
    sll $s0, $s2, 1
    addu $s0, $s0, $s2
    sll $s0, $s0, 2
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    jal DrawEquipmentSlotsLow
     addu $a2, $s0, $a2
    lui $at, %hi(D_8007370E)
    addiu $at, $at, %lo(D_8007370E)
    addu $at, $at, $s0
    lbu $s4, 0x0($at)
    j .L801D1130
     slti $v0, $s4, 0x4
.L801D10D4:
    lui $a2, %hi(D_80071CB5)
    addiu $a2, $a2, %lo(D_80071CB5)
    lb $v0, 0x0($s2)
    lui $v1, %hi(D_801D88BC)
    lh $v1, %lo(D_801D88BC)($v1)
    lh $a1, 0x0($s1)
    addu $v0, $v0, $v1
    lui $at, %hi(equipment_list)
    addiu $at, $at, %lo(equipment_list)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
.L801D1100:
    addiu $a1, $a1, 0xA
    sll $s0, $s2, 3
    addu $s0, $s0, $s2
    sll $s0, $s0, 2
    jal DrawEquipmentSlotsLow
     addu $a2, $s0, $a2
    lui $at, %hi(D_80071CBD)
    addiu $at, $at, %lo(D_80071CBD)
    addu $at, $at, $s0
    lbu $s4, 0x0($at)
    nop
    slti $v0, $s4, 0x4
.L801D1130:
    beq $v0, $zero, .L801D1140
     nop
    bgez $s4, .L801D1148
     sll $s0, $s4, 3
.L801D1140:
    ori $s4, $zero, 0x4
    sll $s0, $s4, 3
.L801D1148:
    subu $s0, $s0, $s4
    sll $s0, $s0, 1
    lui $v0, %hi(D_801D82DA)
    addiu $v0, $v0, %lo(D_801D82DA)
    addu $s0, $s0, $v0
    jal GetTextWidthLow
     addu $a0, $s0, $zero
    srl $v1, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    ori $a0, $zero, 0x92
    subu $a0, $a0, $v1
    addu $a2, $s0, $zero
    lui $a1, %hi(D_801D833E)
    lh $a1, %lo(D_801D833E)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x1E
.L801D1190:
    jal MarkMenuPart
     ori $a0, $zero, 0x8
    addu $s0, $zero, $zero
    lui $s2, %hi(equipment_menu_texts)
    addiu $s2, $s2, %lo(equipment_menu_texts)
    ori $s1, $zero, 0xE
.L801D11A8:
    ori $a0, $zero, 0x96
    addu $a1, $s1, $zero
    addu $a2, $s2, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addiu $s2, $s2, 0xE
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D11A8
     addiu $s1, $s1, 0x10
    lui $a1, %hi(D_801D8346)
    lh $a1, %lo(D_801D8346)($a1)
    ori $a0, $zero, 0x20
    jal DrawEquipmentStatsLow
     addiu $a1, $a1, 0xC
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $s1, $sp, 0x40
    addu $a3, $s1, $zero
    ori $s0, $zero, 0x100
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    sh $s0, 0x44($sp)
    jal DrawModeAdd
     sh $s0, 0x46($sp)
    ori $a0, $zero, 0x42
    lui $a2, %hi(equipment_member)
    lw $a2, %lo(equipment_member)($a2)
    jal DrawMemberSummaryLow
     ori $a1, $zero, 0xD
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0x9
    ori $a2, $zero, 0x30
    ori $a3, $zero, 0x30
    lui $v1, %hi(equipment_member)
    lw $v1, %lo(equipment_member)($v1)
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
    addu $a3, $s1, $zero
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    sh $s0, 0x44($sp)
    jal DrawModeAdd
     sh $s0, 0x46($sp)
    jal MarkMenuPart
     ori $a0, $zero, 0xA
    sll $s0, $s6, 5
    addu $s0, $s0, $s6
    sll $s0, $s0, 2
    addu $s0, $s0, $fp
    lbu $a0, 0x1C($s0)
    jal GetItemName
     addiu $a0, $a0, 0x80
    ori $a0, $zero, 0xB6
    ori $a1, $zero, 0xB
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lbu $a0, 0x1D($s0)
    jal GetItemName
     ori $a0, $a0, 0x100
    ori $a0, $zero, 0xB6
    ori $a1, $zero, 0x1B
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lbu $a0, 0x1E($s0)
    ori $s0, $zero, 0xFF
    beq $a0, $s0, .L801D1318
     nop
    jal GetItemName
     addiu $a0, $a0, 0x120
    ori $a0, $zero, 0xC6
    ori $a1, $zero, 0x2B
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
.L801D1318:
    lui $v0, %hi(equipment_step)
    lw $v0, %lo(equipment_step)($v0)
    ori $a0, $zero, 0x1
    bne $v0, $a0, .L801D1408
     nop
    lui $v1, %hi(D_801D88B3)
    lb $v1, %lo(D_801D88B3)($v1)
    nop
    beq $v1, $a0, .L801D13A0
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D1358
     nop
    beq $v1, $zero, .L801D136C
     ori $a0, $zero, 0x4
    j .L801D1598
     addu $s1, $zero, $zero
.L801D1358:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D13D4
     ori $a0, $zero, 0x4
    j .L801D1598
     addu $s1, $zero, $zero
.L801D136C:
    lui $v0, %hi(D_801D88BC)
    lh $v0, %lo(D_801D88BC)($v0)
    lui $v1, %hi(D_801D88C5)
    lb $v1, %lo(D_801D88C5)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(equipment_list)
    addiu $at, $at, %lo(equipment_list)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    addu $a2, $zero, $zero
    j .L801D1570
     addiu $a1, $a1, 0x80
.L801D13A0:
    lui $v0, %hi(D_801D88BC)
    lh $v0, %lo(D_801D88BC)($v0)
    lui $v1, %hi(D_801D88C5)
    lb $v1, %lo(D_801D88C5)($v1)
    ori $a0, $zero, 0x4
    addu $v0, $v0, $v1
    lui $at, %hi(equipment_list)
    addiu $at, $at, %lo(equipment_list)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    addu $a2, $zero, $zero
    j .L801D1570
     ori $a1, $a1, 0x100
.L801D13D4:
    lui $v0, %hi(D_801D88BC)
    lh $v0, %lo(D_801D88BC)($v0)
    lui $v1, %hi(D_801D88C5)
    lb $v1, %lo(D_801D88C5)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(equipment_list)
    addiu $at, $at, %lo(equipment_list)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    addu $a2, $zero, $zero
    j .L801D1570
     addiu $a1, $a1, 0x120
.L801D1408:
    lui $v1, %hi(D_801D88B3)
    lb $v1, %lo(D_801D88B3)($v1)
    nop
    beq $v1, $a0, .L801D14A8
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D1434
     nop
    beq $v1, $zero, .L801D1448
     ori $a0, $zero, 0x4
    j .L801D1598
     addu $s1, $zero, $zero
.L801D1434:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D1508
     addu $s1, $zero, $zero
    j .L801D1598
     nop
.L801D1448:
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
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
    lw $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA4)
    addiu $at, $at, %lo(D_8009BDA4)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    addu $a2, $zero, $zero
    j .L801D1570
     addiu $a1, $a1, 0x80
.L801D14A8:
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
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
    lw $v1, 0x0($at)
    ori $a0, $zero, 0x4
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA5)
    addiu $at, $at, %lo(D_8009BDA5)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    addu $a2, $zero, $zero
    j .L801D1570
     ori $a1, $a1, 0x100
.L801D1508:
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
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
    lw $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA6)
    addiu $at, $at, %lo(D_8009BDA6)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    nop
    beq $a1, $s0, .L801D1594
     ori $a0, $zero, 0x4
    addiu $a1, $a1, 0x120
    addu $a2, $zero, $zero
.L801D1570:
    jal GetKernelText
     nop
    ori $a0, $zero, 0x18
    addu $a2, $v0, $zero
    lui $a1, %hi(D_801D8336)
    lh $a1, %lo(D_801D8336)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
.L801D1594:
    addu $s1, $zero, $zero
.L801D1598:
    lui $s0, %hi(equipment_menu_windows)
    addiu $s0, $s0, %lo(equipment_menu_windows)
.L801D15A0:
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x5
    bne $v0, $zero, .L801D15A0
     addiu $s0, $s0, 0x8
    jal GetMenuTransition
     nop
    bne $v0, $zero, .L801D1B70
     nop
    lui $v0, %hi(equipment_step)
    lw $v0, %lo(equipment_step)($v0)
    nop
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 1
    lui $v0, %hi(equipment_cursors)
    addiu $v0, $v0, %lo(equipment_cursors)
    jal MenuCursorMove
     addu $a0, $a0, $v0
    lui $s5, %hi(equipment_step)
    lw $s5, %lo(equipment_step)($s5)
    nop
    beq $s5, $zero, .L801D1614
     ori $v0, $zero, 0x1
    beq $s5, $v0, .L801D1920
     nop
    j .L801D1B70
     nop
.L801D1614:
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x4
    beq $v0, $zero, .L801D1688
     ori $a1, $zero, 0x2
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
    ori $v1, $zero, 0xFF
.L801D1638:
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(equipment_member)
    sw $v0, %lo(equipment_member)($at)
    bgez $v0, .L801D1660
     nop
    lui $at, %hi(equipment_member)
    sw $a1, %lo(equipment_member)($at)
.L801D1660:
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $v1, .L801D1638
     nop
    j .L801D16E8
     nop
.L801D1688:
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L801D16E8
     ori $v1, $zero, 0xFF
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
.L801D169C:
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(equipment_member)
    sw $v0, %lo(equipment_member)($at)
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801D16C8
     nop
    lui $at, %hi(equipment_member)
    sw $zero, %lo(equipment_member)($at)
.L801D16C8:
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $v1, .L801D169C
     nop
.L801D16E8:
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D1760
     nop
    lui $v0, %hi(equipment_changed)
    lw $v0, %lo(equipment_changed)($v0)
    nop
    beq $v0, $zero, .L801D173C
     nop
    lui $v0, %hi(materia_menu_allowed)
    lh $v0, %lo(materia_menu_allowed)($v0)
    nop
    bne $v0, $zero, .L801D1868
     nop
    lui $v0, %hi(materia_menu_visible)
    lbu $v0, %lo(materia_menu_visible)($v0)
    nop
    bne $v0, $zero, .L801D1868
     nop
.L801D173C:
    jal PlayEquipMenuSound
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x5
    jal StartMenuTransition
     addu $a1, $zero, $zero
    jal SetMenuScreen
     addu $a0, $zero, $zero
    j .L801D1B70
     nop
.L801D1760:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D1838
     andi $v0, $v1, 0x80
    lui $s0, %hi(D_801D88B3)
    addiu $s0, $s0, %lo(D_801D88B3)
    lb $a0, 0x0($s0)
    jal ListFittingEquipment
     nop
    lui $v0, %hi(equipment_list_length)
    lw $v0, %lo(equipment_list_length)($v0)
    nop
    beq $v0, $zero, .L801D17B8
     nop
    lui $v0, %hi(D_8009CB47)
    lbu $v0, %lo(D_8009CB47)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D17C8
     nop
.L801D17B8:
    jal PlayEquipMenuSound
     ori $a0, $zero, 0x3
    j .L801D1B70
     nop
.L801D17C8:
    jal PlayEquipMenuSound
     ori $a0, $zero, 0x1
    lui $v1, %hi(equipment_list_length)
    lw $v1, %lo(equipment_list_length)($v1)
    ori $t0, $zero, 0x1
    lui $at, %hi(equipment_step)
    sw $t0, %lo(equipment_step)($at)
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L801D17F4
     ori $s1, $zero, 0x8
    addu $s1, $v1, $zero
.L801D17F4:
    addiu $a0, $s0, 0x7
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    sw $s1, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $t0, 0x1C($sp)
    sw $v1, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    j .L801D1B70
     nop
.L801D1838:
    beq $v0, $zero, .L801D18A0
     nop
    lui $v0, %hi(materia_menu_allowed)
    lh $v0, %lo(materia_menu_allowed)($v0)
    nop
    bne $v0, $zero, .L801D1868
     nop
    lui $v0, %hi(materia_menu_visible)
    lbu $v0, %lo(materia_menu_visible)($v0)
    nop
    beq $v0, $zero, .L801D18A0
     nop
.L801D1868:
    jal PlayEquipMenuSound
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x4
    jal StartMenuTransition
     ori $a1, $zero, 0x3
    jal SetMenuScreen
     ori $a0, $zero, 0x3
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
    nop
    lui $at, %hi(menu_member)
    sw $v0, %lo(menu_member)($at)
    j .L801D1B70
     nop
.L801D18A0:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L801D1B70
     nop
    lui $v0, %hi(D_8009CB47)
    lbu $v0, %lo(D_8009CB47)($v0)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801D1B70
     nop
    lui $v1, %hi(D_801D88B3)
    lb $v1, %lo(D_801D88B3)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801D1B70
     nop
    jal PlayEquipMenuSound
     ori $a0, $zero, 0x4
    sll $v0, $s6, 5
    addu $v0, $v0, $s6
    sll $v0, $v0, 2
    addu $s0, $v0, $fp
    lbu $a0, 0x1E($s0)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L801D1914
     addiu $a0, $a0, 0x120
    jal AddItem
     ori $a0, $a0, 0x200
.L801D1914:
    ori $v0, $zero, 0xFF
    j .L801D1B30
     sb $v0, 0x1E($s0)
.L801D1920:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D1B60
     andi $v0, $v1, 0x40
    jal PlayEquipMenuSound
     ori $a0, $zero, 0x1BF
    lui $v0, %hi(D_801D88C5)
    lb $v0, %lo(D_801D88C5)($v0)
    lui $v1, %hi(D_801D88BC)
    lh $v1, %lo(D_801D88BC)($v1)
    lui $at, %hi(equipment_step)
    sw $zero, %lo(equipment_step)($at)
    addu $v0, $v0, $v1
    lui $v1, %hi(D_801D88B3)
    lb $v1, %lo(D_801D88B3)($v1)
    lui $at, %hi(equipment_list)
    addiu $at, $at, %lo(equipment_list)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
    beq $v1, $s5, .L801D1A54
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D1994
     nop
    beq $v1, $zero, .L801D19A8
     sll $v0, $s6, 5
    j .L801D1B28
     nop
.L801D1994:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D1AFC
     sll $v0, $s6, 5
    j .L801D1B28
     nop
.L801D19A8:
    addu $v0, $v0, $s6
    sll $v0, $v0, 2
    addu $v0, $v0, $fp
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v1, $v1, 2
    lbu $s4, 0x1C($v0)
    subu $v1, $v1, $s2
    sb $s2, 0x1C($v0)
    addiu $s2, $s2, 0x80
    addu $s1, $zero, $zero
    addiu $s6, $zero, -0x1
    addu $s0, $v0, $zero
    sll $v1, $v1, 2
    lui $v0, %hi(D_80073724)
    addiu $v0, $v0, %lo(D_80073724)
    addu $s3, $v1, $v0
    lui $at, %hi(equipment_changed)
    sw $s5, %lo(equipment_changed)($at)
    addiu $s4, $s4, 0x80
.L801D19F8:
    lbu $v0, 0x0($s3)
    nop
    bne $v0, $zero, .L801D1A38
     nop
    lw $v0, 0x40($s0)
    nop
    beq $v0, $s6, .L801D1A38
     nop
    jal ClearNewMateria
     nop
    lw $a0, 0x40($s0)
    jal AddNewMateria
     nop
    jal ClearNewMateria
     nop
    sw $s6, 0x40($s0)
.L801D1A38:
    addiu $s0, $s0, 0x4
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L801D19F8
     addiu $s3, $s3, 0x1
    j .L801D1AEC
     nop
.L801D1A54:
    sll $v0, $s6, 5
    addu $v0, $v0, $s6
    sll $v0, $v0, 2
    addu $v0, $v0, $fp
    lbu $s4, 0x1D($v0)
    sb $s2, 0x1D($v0)
    addiu $s2, $s2, 0x100
    addu $s1, $zero, $zero
    addiu $s5, $zero, -0x1
    lui $a0, %hi(equipment_member)
    lw $a0, %lo(equipment_member)($a0)
    addu $s0, $v0, $zero
    lui $at, %hi(equipment_changed)
    sw $v1, %lo(equipment_changed)($at)
    jal GetArmorSlots
     addiu $s4, $s4, 0x100
    addu $s3, $v0, $zero
.L801D1A98:
    lbu $v0, 0x0($s3)
    nop
    bne $v0, $zero, .L801D1AD8
     nop
    lw $v0, 0x60($s0)
    nop
    beq $v0, $s5, .L801D1AD8
     nop
    jal ClearNewMateria
     nop
    lw $a0, 0x60($s0)
    jal AddNewMateria
     nop
    jal ClearNewMateria
     nop
    sw $s5, 0x60($s0)
.L801D1AD8:
    addiu $s0, $s0, 0x4
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L801D1A98
     addiu $s3, $s3, 0x1
.L801D1AEC:
    jal AddItem
     ori $a0, $s4, 0x200
    j .L801D1B28
     nop
.L801D1AFC:
    addu $v0, $v0, $s6
    sll $v0, $v0, 2
    addu $v0, $v0, $fp
    lbu $s4, 0x1E($v0)
    sb $s2, 0x1E($v0)
    ori $v0, $zero, 0xFF
    beq $s4, $v0, .L801D1B24
     addiu $s4, $s4, 0x120
    jal AddItem
     ori $a0, $s4, 0x200
.L801D1B24:
    addiu $s2, $s2, 0x120
.L801D1B28:
    jal TakeItem
     ori $a0, $s2, 0x200
.L801D1B30:
    lui $a0, %hi(equipment_member)
    lw $a0, %lo(equipment_member)($a0)
    jal ComputeMemberStats
     nop
    lui $a0, %hi(equipment_member)
    lbu $a0, %lo(equipment_member)($a0)
    jal UpdateCharacterStats
     nop
    jal UpdatePartyWideBonuses
     nop
    j .L801D1B70
     nop
.L801D1B60:
    beq $v0, $zero, .L801D1B70
     nop
    lui $at, %hi(equipment_step)
    sw $zero, %lo(equipment_step)($at)
.L801D1B70:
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

# @routine eqipmenu 801D1BA4 EquipmentMenuLoad
# WHAT IT DOES: Nothing. It stands where a menu loads what it needs.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.EquipmentMenuLoad, "ax", @progbits
.globl EquipmentMenuLoad
EquipmentMenuLoad:
    jr $ra
     nop
