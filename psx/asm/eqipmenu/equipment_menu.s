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
    lui $at, %hi(D_800738AE)
    addiu $at, $at, %lo(D_800738AE)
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
    lui $at, %hi(D_80071E56)
    addiu $at, $at, %lo(D_80071E56)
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
    lui $at, %hi(D_80071C30)
    addiu $at, $at, %lo(D_80071C30)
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
    sw $s0, 0x40($sp)
    addu $s0, $zero, $zero
    sw $s2, 0x48($sp)
    lui $s2, %hi(D_801D831C)
    addiu $s2, $s2, %lo(D_801D831C)
    sw $s1, 0x44($sp)
    addu $s1, $s3, $zero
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
    addiu $a1, $s1, -0x3
    addu $a2, $s2, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addiu $s2, $s2, 0xC
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x7
    bne $v0, $zero, .L801D06B0
     addiu $s1, $s1, 0xC
    addu $s0, $zero, $zero
    addu $s1, $s3, $zero
.L801D06E0:
    addiu $a0, $s4, 0x74
    addu $a1, $s1, $zero
    ori $a2, $zero, 0xDA
    jal DrawMenuSignLow
     ori $a3, $zero, 0x5
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x7
    bne $v0, $zero, .L801D06E0
     addiu $s1, $s1, 0xC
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
    lui $at, %hi(D_8009C754)
    addiu $at, $at, %lo(D_8009C754)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    ori $s0, $zero, 0x7
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800738A4)
    addiu $at, $at, %lo(D_800738A4)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
    lui $at, %hi(D_8009C755)
    addiu $at, $at, %lo(D_8009C755)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    lui $at, %hi(D_800738A8)
    addiu $at, $at, %lo(D_800738A8)
    addu $at, $at, $v0
    lbu $s5, 0x0($at)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80071E46)
    addiu $at, $at, %lo(D_80071E46)
    addu $at, $at, $v0
    lbu $s6, 0x0($at)
    lui $at, %hi(D_80071E48)
    addiu $at, $at, %lo(D_80071E48)
    addu $at, $at, $v0
    lbu $s7, 0x0($at)
    lui $at, %hi(D_80071E47)
    addiu $at, $at, %lo(D_80071E47)
    addu $at, $at, $v0
    lbu $fp, 0x0($at)
    lui $at, %hi(D_80071E49)
    addiu $at, $at, %lo(D_80071E49)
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
    beq $v0, $zero, .L801D0B9C
     sw $t0, 0x30($sp)
    lui $v1, %hi(D_801D8AAB)
    lb $v1, %lo(D_801D8AAB)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D09B4
     nop
    beq $v1, $zero, .L801D08CC
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D0934
     slt $v0, $s0, $s2
    j .L801D09B8
     nop
.L801D08CC:
    lui $v0, %hi(D_801D8ABD)
    lb $v0, %lo(D_801D8ABD)($v0)
    lui $v1, %hi(D_801D8AB4)
    lh $v1, %lo(D_801D8AB4)($v1)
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
    lui $at, %hi(D_800738A4)
    addiu $at, $at, %lo(D_800738A4)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
    lui $at, %hi(D_800738A8)
    addiu $at, $at, %lo(D_800738A8)
    addu $at, $at, $v0
    lbu $s5, 0x0($at)
    j .L801D09B8
     slt $v0, $s0, $s2
.L801D0934:
    lui $v0, %hi(D_801D8ABD)
    lb $v0, %lo(D_801D8ABD)($v0)
    lui $v1, %hi(D_801D8AB4)
    lh $v1, %lo(D_801D8AB4)($v1)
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
    lui $at, %hi(D_80071E46)
    addiu $at, $at, %lo(D_80071E46)
    addu $at, $at, $v0
    lbu $s6, 0x0($at)
    lui $at, %hi(D_80071E48)
    addiu $at, $at, %lo(D_80071E48)
    addu $at, $at, $v0
    lbu $s7, 0x0($at)
    lui $at, %hi(D_80071E47)
    addiu $at, $at, %lo(D_80071E47)
    addu $at, $at, $v0
    lbu $fp, 0x0($at)
    lui $at, %hi(D_80071E49)
    addiu $at, $at, %lo(D_80071E49)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sw $v0, 0x38($sp)
.L801D09B4:
    slt $v0, $s0, $s2
.L801D09B8:
    beq $v0, $zero, .L801D09C8
     slt $v0, $s2, $s0
    j .L801D09D4
     ori $v1, $zero, 0x6
.L801D09C8:
    beq $v0, $zero, .L801D09D4
     ori $v1, $zero, 0x7
    ori $v1, $zero, 0x2
.L801D09D4:
    sw $v1, 0x10($sp)
    addiu $a0, $s4, 0x82
    addu $a1, $s3, $zero
    addu $a2, $s2, $zero
    jal DrawNumberLow
     ori $a3, $zero, 0x3
    slt $v0, $s1, $s5
    beq $v0, $zero, .L801D0A00
     slt $v0, $s5, $s1
    j .L801D0A0C
     ori $v1, $zero, 0x6
.L801D0A00:
    beq $v0, $zero, .L801D0A0C
     ori $v1, $zero, 0x7
    ori $v1, $zero, 0x2
.L801D0A0C:
    addiu $a0, $s4, 0x82
    addiu $a1, $s3, 0xC
    addu $a2, $s5, $zero
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $v1, 0x10($sp)
    lw $t1, 0x18($sp)
    nop
    slt $v0, $t1, $s6
    beq $v0, $zero, .L801D0A40
     nop
    j .L801D0A58
     ori $v1, $zero, 0x6
.L801D0A40:
    lw $t0, 0x18($sp)
    nop
    slt $v0, $s6, $t0
    beq $v0, $zero, .L801D0A58
     ori $v1, $zero, 0x7
    ori $v1, $zero, 0x2
.L801D0A58:
    addiu $a0, $s4, 0x82
    addiu $a1, $s3, 0x18
    addu $a2, $s6, $zero
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $v1, 0x10($sp)
    lw $t1, 0x20($sp)
    nop
    slt $v0, $t1, $s7
    beq $v0, $zero, .L801D0A8C
     nop
    j .L801D0AA4
     ori $v1, $zero, 0x6
.L801D0A8C:
    lw $t0, 0x20($sp)
    nop
    slt $v0, $s7, $t0
    beq $v0, $zero, .L801D0AA4
     ori $v1, $zero, 0x7
    ori $v1, $zero, 0x2
.L801D0AA4:
    sw $v1, 0x10($sp)
    addiu $a0, $s4, 0x82
    addiu $a1, $s3, 0x24
    addu $a2, $s7, $zero
    jal DrawNumberLow
     ori $a3, $zero, 0x3
    addu $t1, $zero, $zero
    slti $v0, $t1, 0x0
    beq $v0, $zero, .L801D0AD4
     addu $t0, $zero, $zero
    j .L801D0AE4
     ori $v1, $zero, 0x6
.L801D0AD4:
    slti $v0, $t0, 0x0
    beq $v0, $zero, .L801D0AE4
     ori $v1, $zero, 0x7
    ori $v1, $zero, 0x2
.L801D0AE4:
    addiu $a0, $s4, 0x82
    addiu $a1, $s3, 0x30
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $v1, 0x10($sp)
    lw $t1, 0x28($sp)
    nop
    slt $v0, $t1, $fp
    beq $v0, $zero, .L801D0B18
     nop
    j .L801D0B30
     ori $v1, $zero, 0x6
.L801D0B18:
    lw $t0, 0x28($sp)
    nop
    slt $v0, $fp, $t0
    beq $v0, $zero, .L801D0B30
     ori $v1, $zero, 0x7
    ori $v1, $zero, 0x2
.L801D0B30:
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
    beq $v0, $zero, .L801D0B68
     nop
    j .L801D0B84
     ori $v1, $zero, 0x6
.L801D0B68:
    lw $t1, 0x38($sp)
    lw $t0, 0x30($sp)
    nop
    slt $v0, $t1, $t0
    beq $v0, $zero, .L801D0B84
     ori $v1, $zero, 0x7
    ori $v1, $zero, 0x2
.L801D0B84:
    addiu $a0, $s4, 0x82
    addiu $a1, $s3, 0x48
    lw $a2, 0x38($sp)
    ori $a3, $zero, 0x3
    jal DrawNumberLow
     sw $v1, 0x10($sp)
.L801D0B9C:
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

# @routine eqipmenu 801D0BD0 RunEquipMenu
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
    bne $v1, $a0, .L801D0DF0
     addiu $a1, $sp, 0x40
    lui $v1, %hi(equipment_list_length)
    lw $v1, %lo(equipment_list_length)($v1)
    nop
    slti $v0, $v1, 0x9
    bne $v0, $zero, .L801D0CC8
     ori $v0, $zero, 0x8
    lui $a0, %hi(equipment_scroll_bar)
    addiu $a0, $a0, %lo(equipment_scroll_bar)
    sh $v0, 0x0($a0)
    lui $at, %hi(D_801D8AF6)
    sh $v1, %lo(D_801D8AF6)($at)
    lui $v1, %hi(D_801D8AB4)
    lhu $v1, %lo(D_801D8AB4)($v1)
    ori $v0, $zero, 0x160
    lui $at, %hi(D_801D8AFA)
    sh $v0, %lo(D_801D8AFA)($at)
    ori $v0, $zero, 0x55
    lui $at, %hi(D_801D8AFC)
    sh $v0, %lo(D_801D8AFC)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(D_801D8AFE)
    sh $v0, %lo(D_801D8AFE)($at)
    ori $v0, $zero, 0x85
    lui $at, %hi(D_801D8B00)
    sh $v0, %lo(D_801D8B00)($at)
    lui $at, %hi(D_801D8AF8)
    sh $v1, %lo(D_801D8AF8)($at)
    jal DrawScrollBarLow
     nop
.L801D0CC8:
    jal MarkMenuPart
     ori $a0, $zero, 0x9
    lui $v1, %hi(equipment_list_length)
    lw $v1, %lo(equipment_list_length)($v1)
    nop
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L801D0CEC
     ori $s1, $zero, 0x8
    addu $s1, $v1, $zero
.L801D0CEC:
    lui $v1, %hi(D_801D8ABA)
    addiu $v1, $v1, %lo(D_801D8ABA)
    lh $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L801D0D08
     nop
    addiu $s1, $s1, 0x1
.L801D0D08:
    blez $s1, .L801D0DEC
     addu $s0, $zero, $zero
    addiu $s3, $v1, -0xF
    lui $s5, %hi(equipment_list)
    addiu $s5, $s5, %lo(equipment_list)
.L801D0D1C:
    lb $v1, 0x0($s3)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D0D74
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D0D44
     nop
    beq $v1, $zero, .L801D0D58
     nop
    j .L801D0DAC
     nop
.L801D0D44:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D0D90
     nop
    j .L801D0DAC
     nop
.L801D0D58:
    lh $v0, 0x9($s3)
    nop
    addu $v0, $s0, $v0
    addu $v0, $v0, $s5
    lbu $v0, 0x0($v0)
    j .L801D0DAC
     addiu $s2, $v0, 0x80
.L801D0D74:
    lh $v0, 0x9($s3)
    nop
    addu $v0, $s0, $v0
    addu $v0, $v0, $s5
    lbu $v0, 0x0($v0)
    j .L801D0DAC
     addiu $s2, $v0, 0x100
.L801D0D90:
    lh $v0, 0x9($s3)
    nop
    addu $v0, $s0, $v0
    addu $v0, $v0, $s5
    lbu $v0, 0x0($v0)
    nop
    addiu $s2, $v0, 0x120
.L801D0DAC:
    jal GetItemName
     addu $a0, $s2, $zero
    ori $a0, $zero, 0xF6
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x7
    sll $v0, $s0, 4
    lui $a1, %hi(D_801D8AC1)
    lb $a1, %lo(D_801D8AC1)($a1)
    addiu $s0, $s0, 0x1
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x5A
    jal DrawMenuTextLow
     addu $a1, $v0, $a1
    slt $v0, $s0, $s1
    bne $v0, $zero, .L801D0D1C
     nop
.L801D0DEC:
    addiu $a1, $sp, 0x40
.L801D0DF0:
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
    lui $s1, %hi(equipment_step)
    lw $s1, %lo(equipment_step)($s1)
    nop
    beq $s1, $zero, .L801D0E60
     ori $v0, $zero, 0x1
    beq $s1, $v0, .L801D0FA8
     andi $v0, $s7, 0x2
    j .L801D1178
     nop
.L801D0E60:
    lui $s1, %hi(D_801D8AAB)
    addiu $s1, $s1, %lo(D_801D8AAB)
    lb $a1, 0x0($s1)
    ori $a0, $zero, 0x7C
    sll $a1, $a1, 4
    jal DrawWindowHand
     ori $a1, $a1, 0xD
    lb $v1, 0x0($s1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D1178
     ori $a0, $zero, 0x10
    lui $s0, %hi(D_801D8370)
    addiu $s0, $s0, %lo(D_801D8370)
    addu $a2, $s0, $zero
    lui $s2, %hi(D_801D83E2)
    addiu $s2, $s2, %lo(D_801D83E2)
    lh $a1, 0x0($s2)
    ori $a3, $zero, 0x5
    jal DrawMenuTextLow
     addiu $a1, $a1, 0xA
    ori $a0, $zero, 0x10
    addiu $a2, $s0, 0xC
    lh $a1, 0x0($s2)
    ori $a3, $zero, 0x5
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x1E
    lb $v1, 0x0($s1)
    nop
    beq $v1, $zero, .L801D0EE8
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D0F48
     slti $v0, $s4, 0x4
    j .L801D1118
     nop
.L801D0EE8:
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $a2, %hi(D_800738BC)
    addiu $a2, $a2, %lo(D_800738BC)
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lh $a1, 0x0($s2)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C754)
    addiu $at, $at, %lo(D_8009C754)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
    j .L801D1084
     ori $a0, $zero, 0x5C
.L801D0F48:
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $a2, %hi(D_80071E4D)
    addiu $a2, $a2, %lo(D_80071E4D)
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lh $a1, 0x0($s2)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C755)
    addiu $at, $at, %lo(D_8009C755)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
    j .L801D10E8
     ori $a0, $zero, 0x5C
.L801D0FA8:
    beq $v0, $zero, .L801D0FC8
     ori $a0, $zero, 0x7C
    lui $a1, %hi(D_801D8AAB)
    lb $a1, %lo(D_801D8AAB)($a1)
    nop
    sll $a1, $a1, 4
    jal DrawWindowHand
     ori $a1, $a1, 0xD
.L801D0FC8:
    lui $s3, %hi(D_801D8ABD)
    addiu $s3, $s3, %lo(D_801D8ABD)
    lb $a1, 0x0($s3)
    ori $a0, $zero, 0xDD
    sll $a1, $a1, 4
    jal DrawWindowHand
     addiu $a1, $a1, 0x5C
    lui $v1, %hi(D_801D8AAB)
    lb $v1, %lo(D_801D8AAB)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D1178
     ori $a0, $zero, 0x10
    lui $s0, %hi(D_801D8370)
    addiu $s0, $s0, %lo(D_801D8370)
    addu $a2, $s0, $zero
    lui $s2, %hi(D_801D83E2)
    addiu $s2, $s2, %lo(D_801D83E2)
    lh $a1, 0x0($s2)
    ori $a3, $zero, 0x5
    jal DrawMenuTextLow
     addiu $a1, $a1, 0xA
    ori $a0, $zero, 0x10
    addiu $a2, $s0, 0xC
    lh $a1, 0x0($s2)
    ori $a3, $zero, 0x5
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x1E
    lui $v0, %hi(D_801D8AAB)
    lb $v0, %lo(D_801D8AAB)($v0)
    nop
    beq $v0, $zero, .L801D1058
     ori $a0, $zero, 0x5C
    beq $v0, $s1, .L801D10BC
     slti $v0, $s4, 0x4
    j .L801D1118
     nop
.L801D1058:
    lui $a2, %hi(D_800738BC)
    addiu $a2, $a2, %lo(D_800738BC)
    lb $v0, 0x0($s3)
    lui $v1, %hi(D_801D8AB4)
    lh $v1, %lo(D_801D8AB4)($v1)
    lh $a1, 0x0($s2)
    addu $v0, $v0, $v1
    lui $at, %hi(equipment_list)
    addiu $at, $at, %lo(equipment_list)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
.L801D1084:
    addiu $a1, $a1, 0xA
    sll $s0, $s2, 1
    addu $s0, $s0, $s2
    sll $s0, $s0, 2
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    jal DrawEquipmentSlotsLow
     addu $a2, $s0, $a2
    lui $at, %hi(D_800738A6)
    addiu $at, $at, %lo(D_800738A6)
    addu $at, $at, $s0
    lbu $s4, 0x0($at)
    j .L801D1118
     slti $v0, $s4, 0x4
.L801D10BC:
    lui $a2, %hi(D_80071E4D)
    addiu $a2, $a2, %lo(D_80071E4D)
    lb $v0, 0x0($s3)
    lui $v1, %hi(D_801D8AB4)
    lh $v1, %lo(D_801D8AB4)($v1)
    lh $a1, 0x0($s2)
    addu $v0, $v0, $v1
    lui $at, %hi(equipment_list)
    addiu $at, $at, %lo(equipment_list)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
.L801D10E8:
    addiu $a1, $a1, 0xA
    sll $s0, $s2, 3
    addu $s0, $s0, $s2
    sll $s0, $s0, 2
    jal DrawEquipmentSlotsLow
     addu $a2, $s0, $a2
    lui $at, %hi(D_80071E55)
    addiu $at, $at, %lo(D_80071E55)
    addu $at, $at, $s0
    lbu $s4, 0x0($at)
    nop
    slti $v0, $s4, 0x4
.L801D1118:
    beq $v0, $zero, .L801D1128
     nop
    bgez $s4, .L801D1130
     sll $s0, $s4, 1
.L801D1128:
    ori $s4, $zero, 0x4
    sll $s0, $s4, 1
.L801D1130:
    addu $s0, $s0, $s4
    sll $s0, $s0, 2
    lui $v0, %hi(D_801D8388)
    addiu $v0, $v0, %lo(D_801D8388)
    addu $s0, $s0, $v0
    jal GetTextWidthLow
     addu $a0, $s0, $zero
    srl $v1, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    ori $a0, $zero, 0x92
    subu $a0, $a0, $v1
    addu $a2, $s0, $zero
    lui $a1, %hi(D_801D83E2)
    lh $a1, %lo(D_801D83E2)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x1E
.L801D1178:
    jal MarkMenuPart
     ori $a0, $zero, 0x8
    addu $s0, $zero, $zero
    lui $s2, %hi(equipment_menu_texts)
    addiu $s2, $s2, %lo(equipment_menu_texts)
    ori $s1, $zero, 0xB
.L801D1190:
    ori $a0, $zero, 0x96
    addu $a1, $s1, $zero
    addu $a2, $s2, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    addiu $s2, $s2, 0xC
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D1190
     addiu $s1, $s1, 0x10
    lui $a1, %hi(D_801D83EA)
    lh $a1, %lo(D_801D83EA)($a1)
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
    beq $a0, $s0, .L801D1300
     nop
    jal GetItemName
     addiu $a0, $a0, 0x120
    ori $a0, $zero, 0xB6
    ori $a1, $zero, 0x2B
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
.L801D1300:
    lui $v0, %hi(equipment_step)
    lw $v0, %lo(equipment_step)($v0)
    ori $a0, $zero, 0x1
    bne $v0, $a0, .L801D13F0
     nop
    lui $v1, %hi(D_801D8AAB)
    lb $v1, %lo(D_801D8AAB)($v1)
    nop
    beq $v1, $a0, .L801D1388
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D1340
     nop
    beq $v1, $zero, .L801D1354
     ori $a0, $zero, 0x4
    j .L801D1580
     addu $s1, $zero, $zero
.L801D1340:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D13BC
     ori $a0, $zero, 0x4
    j .L801D1580
     addu $s1, $zero, $zero
.L801D1354:
    lui $v0, %hi(D_801D8AB4)
    lh $v0, %lo(D_801D8AB4)($v0)
    lui $v1, %hi(D_801D8ABD)
    lb $v1, %lo(D_801D8ABD)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(equipment_list)
    addiu $at, $at, %lo(equipment_list)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    addu $a2, $zero, $zero
    j .L801D1558
     addiu $a1, $a1, 0x80
.L801D1388:
    lui $v0, %hi(D_801D8AB4)
    lh $v0, %lo(D_801D8AB4)($v0)
    lui $v1, %hi(D_801D8ABD)
    lb $v1, %lo(D_801D8ABD)($v1)
    ori $a0, $zero, 0x4
    addu $v0, $v0, $v1
    lui $at, %hi(equipment_list)
    addiu $at, $at, %lo(equipment_list)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    addu $a2, $zero, $zero
    j .L801D1558
     ori $a1, $a1, 0x100
.L801D13BC:
    lui $v0, %hi(D_801D8AB4)
    lh $v0, %lo(D_801D8AB4)($v0)
    lui $v1, %hi(D_801D8ABD)
    lb $v1, %lo(D_801D8ABD)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(equipment_list)
    addiu $at, $at, %lo(equipment_list)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    addu $a2, $zero, $zero
    j .L801D1558
     addiu $a1, $a1, 0x120
.L801D13F0:
    lui $v1, %hi(D_801D8AAB)
    lb $v1, %lo(D_801D8AAB)($v1)
    nop
    beq $v1, $a0, .L801D1490
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D141C
     nop
    beq $v1, $zero, .L801D1430
     ori $a0, $zero, 0x4
    j .L801D1580
     addu $s1, $zero, $zero
.L801D141C:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D14F0
     addu $s1, $zero, $zero
    j .L801D1580
     nop
.L801D1430:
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
    lui $at, %hi(D_8009C754)
    addiu $at, $at, %lo(D_8009C754)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    addu $a2, $zero, $zero
    j .L801D1558
     addiu $a1, $a1, 0x80
.L801D1490:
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
    lui $at, %hi(D_8009C755)
    addiu $at, $at, %lo(D_8009C755)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    addu $a2, $zero, $zero
    j .L801D1558
     ori $a1, $a1, 0x100
.L801D14F0:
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
    lui $at, %hi(D_8009C756)
    addiu $at, $at, %lo(D_8009C756)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    nop
    beq $a1, $s0, .L801D157C
     ori $a0, $zero, 0x4
    addiu $a1, $a1, 0x120
    addu $a2, $zero, $zero
.L801D1558:
    jal GetKernelText
     nop
    ori $a0, $zero, 0x18
    addu $a2, $v0, $zero
    lui $a1, %hi(D_801D83DA)
    lh $a1, %lo(D_801D83DA)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
.L801D157C:
    addu $s1, $zero, $zero
.L801D1580:
    lui $s0, %hi(equipment_menu_windows)
    addiu $s0, $s0, %lo(equipment_menu_windows)
.L801D1588:
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x5
    bne $v0, $zero, .L801D1588
     addiu $s0, $s0, 0x8
    jal GetMenuTransition
     nop
    bne $v0, $zero, .L801D1B58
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
    beq $s5, $zero, .L801D15FC
     ori $v0, $zero, 0x1
    beq $s5, $v0, .L801D1908
     nop
    j .L801D1B58
     nop
.L801D15FC:
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x4
    beq $v0, $zero, .L801D1670
     ori $a1, $zero, 0x2
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
    ori $v1, $zero, 0xFF
.L801D1620:
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(equipment_member)
    sw $v0, %lo(equipment_member)($at)
    bgez $v0, .L801D1648
     nop
    lui $at, %hi(equipment_member)
    sw $a1, %lo(equipment_member)($at)
.L801D1648:
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $v1, .L801D1620
     nop
    j .L801D16D0
     nop
.L801D1670:
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L801D16D0
     ori $v1, $zero, 0xFF
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
.L801D1684:
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(equipment_member)
    sw $v0, %lo(equipment_member)($at)
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801D16B0
     nop
    lui $at, %hi(equipment_member)
    sw $zero, %lo(equipment_member)($at)
.L801D16B0:
    lui $v0, %hi(equipment_member)
    lw $v0, %lo(equipment_member)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $v1, .L801D1684
     nop
.L801D16D0:
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D1748
     nop
    lui $v0, %hi(equipment_changed)
    lw $v0, %lo(equipment_changed)($v0)
    nop
    beq $v0, $zero, .L801D1724
     nop
    lui $v0, %hi(materia_menu_allowed)
    lh $v0, %lo(materia_menu_allowed)($v0)
    nop
    bne $v0, $zero, .L801D1850
     nop
    lui $v0, %hi(materia_menu_visible)
    lbu $v0, %lo(materia_menu_visible)($v0)
    nop
    bne $v0, $zero, .L801D1850
     nop
.L801D1724:
    jal PlayEquipMenuSound
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x5
    jal StartMenuTransition
     addu $a1, $zero, $zero
    jal SetMenuScreen
     addu $a0, $zero, $zero
    j .L801D1B58
     nop
.L801D1748:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D1820
     andi $v0, $v1, 0x80
    lui $s0, %hi(D_801D8AAB)
    addiu $s0, $s0, %lo(D_801D8AAB)
    lb $a0, 0x0($s0)
    jal ListFittingEquipment
     nop
    lui $v0, %hi(equipment_list_length)
    lw $v0, %lo(equipment_list_length)($v0)
    nop
    beq $v0, $zero, .L801D17A0
     nop
    lui $v0, %hi(D_8009D4F7)
    lbu $v0, %lo(D_8009D4F7)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D17B0
     nop
.L801D17A0:
    jal PlayEquipMenuSound
     ori $a0, $zero, 0x3
    j .L801D1B58
     nop
.L801D17B0:
    jal PlayEquipMenuSound
     ori $a0, $zero, 0x1
    lui $v1, %hi(equipment_list_length)
    lw $v1, %lo(equipment_list_length)($v1)
    ori $t0, $zero, 0x1
    lui $at, %hi(equipment_step)
    sw $t0, %lo(equipment_step)($at)
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L801D17DC
     ori $s1, $zero, 0x8
    addu $s1, $v1, $zero
.L801D17DC:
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
    j .L801D1B58
     nop
.L801D1820:
    beq $v0, $zero, .L801D1888
     nop
    lui $v0, %hi(materia_menu_allowed)
    lh $v0, %lo(materia_menu_allowed)($v0)
    nop
    bne $v0, $zero, .L801D1850
     nop
    lui $v0, %hi(materia_menu_visible)
    lbu $v0, %lo(materia_menu_visible)($v0)
    nop
    beq $v0, $zero, .L801D1888
     nop
.L801D1850:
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
    j .L801D1B58
     nop
.L801D1888:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L801D1B58
     nop
    lui $v0, %hi(D_8009D4F7)
    lbu $v0, %lo(D_8009D4F7)($v0)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801D1B58
     nop
    lui $v1, %hi(D_801D8AAB)
    lb $v1, %lo(D_801D8AAB)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801D1B58
     nop
    jal PlayEquipMenuSound
     ori $a0, $zero, 0x4
    sll $v0, $s6, 5
    addu $v0, $v0, $s6
    sll $v0, $v0, 2
    addu $s0, $v0, $fp
    lbu $a0, 0x1E($s0)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L801D18FC
     addiu $a0, $a0, 0x120
    jal AddItem
     ori $a0, $a0, 0x200
.L801D18FC:
    ori $v0, $zero, 0xFF
    j .L801D1B18
     sb $v0, 0x1E($s0)
.L801D1908:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D1B48
     andi $v0, $v1, 0x40
    jal PlayEquipMenuSound
     ori $a0, $zero, 0x1BF
    lui $v0, %hi(D_801D8ABD)
    lb $v0, %lo(D_801D8ABD)($v0)
    lui $v1, %hi(D_801D8AB4)
    lh $v1, %lo(D_801D8AB4)($v1)
    lui $at, %hi(equipment_step)
    sw $zero, %lo(equipment_step)($at)
    addu $v0, $v0, $v1
    lui $v1, %hi(D_801D8AAB)
    lb $v1, %lo(D_801D8AAB)($v1)
    lui $at, %hi(equipment_list)
    addiu $at, $at, %lo(equipment_list)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
    beq $v1, $s5, .L801D1A3C
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D197C
     nop
    beq $v1, $zero, .L801D1990
     sll $v0, $s6, 5
    j .L801D1B10
     nop
.L801D197C:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D1AE4
     sll $v0, $s6, 5
    j .L801D1B10
     nop
.L801D1990:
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
    lui $v0, %hi(D_800738BC)
    addiu $v0, $v0, %lo(D_800738BC)
    addu $s3, $v1, $v0
    lui $at, %hi(equipment_changed)
    sw $s5, %lo(equipment_changed)($at)
    addiu $s4, $s4, 0x80
.L801D19E0:
    lbu $v0, 0x0($s3)
    nop
    bne $v0, $zero, .L801D1A20
     nop
    lw $v0, 0x40($s0)
    nop
    beq $v0, $s6, .L801D1A20
     nop
    jal ClearNewMateria
     nop
    lw $a0, 0x40($s0)
    jal AddNewMateria
     nop
    jal ClearNewMateria
     nop
    sw $s6, 0x40($s0)
.L801D1A20:
    addiu $s0, $s0, 0x4
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L801D19E0
     addiu $s3, $s3, 0x1
    j .L801D1AD4
     nop
.L801D1A3C:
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
.L801D1A80:
    lbu $v0, 0x0($s3)
    nop
    bne $v0, $zero, .L801D1AC0
     nop
    lw $v0, 0x60($s0)
    nop
    beq $v0, $s5, .L801D1AC0
     nop
    jal ClearNewMateria
     nop
    lw $a0, 0x60($s0)
    jal AddNewMateria
     nop
    jal ClearNewMateria
     nop
    sw $s5, 0x60($s0)
.L801D1AC0:
    addiu $s0, $s0, 0x4
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L801D1A80
     addiu $s3, $s3, 0x1
.L801D1AD4:
    jal AddItem
     ori $a0, $s4, 0x200
    j .L801D1B10
     nop
.L801D1AE4:
    addu $v0, $v0, $s6
    sll $v0, $v0, 2
    addu $v0, $v0, $fp
    lbu $s4, 0x1E($v0)
    sb $s2, 0x1E($v0)
    ori $v0, $zero, 0xFF
    beq $s4, $v0, .L801D1B0C
     addiu $s4, $s4, 0x120
    jal AddItem
     ori $a0, $s4, 0x200
.L801D1B0C:
    addiu $s2, $s2, 0x120
.L801D1B10:
    jal TakeItem
     ori $a0, $s2, 0x200
.L801D1B18:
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
    j .L801D1B58
     nop
.L801D1B48:
    beq $v0, $zero, .L801D1B58
     nop
    lui $at, %hi(equipment_step)
    sw $zero, %lo(equipment_step)($at)
.L801D1B58:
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

# @routine eqipmenu 801D1B8C EquipmentMenuLoad
# WHAT IT DOES: Nothing. It stands where a menu loads what it needs.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.EquipmentMenuLoad, "ax", @progbits
.globl EquipmentMenuLoad
EquipmentMenuLoad:
    jr $ra
     nop
