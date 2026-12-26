# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine eqipmenu 801D39C4 DrawMateriaSlotsLow
# WHAT IT DOES: Draws the slots of a weapon or an armor with the materia in them.
# HOW: Links first, then each materia as a half clear ball in its colour, with the slot under it.
# Entry: the place, the eight slots, the eight materia. Exit: nothing.
.section .text.DrawMateriaSlotsLow, "ax", @progbits
.globl DrawMateriaSlotsLow
DrawMateriaSlotsLow:
    addiu $sp, $sp, -0x58
    sw $fp, 0x50($sp)
    addu $fp, $a0, $zero
    sw $s7, 0x4C($sp)
    addu $s7, $a1, $zero
    sw $s4, 0x40($sp)
    addu $s4, $a2, $zero
    sw $s2, 0x38($sp)
    addu $s2, $zero, $zero
    sw $s5, 0x44($sp)
    ori $s5, $zero, 0x3
    sw $s3, 0x3C($sp)
    ori $s3, $zero, 0x10
    sw $s1, 0x34($sp)
    addu $s1, $fp, $zero
    sw $s0, 0x30($sp)
    addu $s0, $s4, $zero
    sw $ra, 0x54($sp)
    sw $s6, 0x48($sp)
    sw $a3, 0x28($sp)
.L801D3A14:
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $zero, .L801D3A68
     nop
    beq $v1, $s5, .L801D3A34
     ori $v0, $zero, 0x7
    bne $v1, $v0, .L801D3A68
     nop
.L801D3A34:
    addiu $a0, $s1, -0x8
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $s7, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x70
    ori $a3, $zero, 0x30
    ori $v0, $zero, 0x1
    sw $s3, 0x10($sp)
    sw $s3, 0x14($sp)
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
.L801D3A68:
    addiu $s1, $s1, 0x10
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x8
    bne $v0, $zero, .L801D3A14
     addiu $s0, $s0, 0x1
    addu $s2, $zero, $zero
    sll $s5, $s7, 16
    ori $s3, $zero, 0x10
    ori $s6, $zero, 0x1
    addu $s0, $fp, $zero
    addu $s1, $s4, $zero
    lw $s4, 0x28($sp)
.L801D3A98:
    lbu $v0, 0x0($s1)
    nop
    beq $v0, $zero, .L801D3B3C
     ori $v0, $zero, 0xFF
    lbu $a0, 0x0($s4)
    nop
    beq $a0, $v0, .L801D3AF0
     nop
    jal GetMateriaColour
     nop
    sll $a0, $s0, 16
    sra $a0, $a0, 16
    sra $a1, $s5, 16
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x20
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $s3, 0x10($sp)
    sw $s3, 0x14($sp)
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $s6, 0x1C($sp)
.L801D3AF0:
    lbu $v0, 0x0($s1)
    nop
    sltiu $v0, $v0, 0x5
    bne $v0, $zero, .L801D3B18
     sll $a0, $s0, 16
    sra $a0, $a0, 16
    sra $a1, $s5, 16
    ori $a2, $zero, 0x80
    j .L801D3B28
     ori $a3, $zero, 0x30
.L801D3B18:
    sra $a0, $a0, 16
    sra $a1, $s5, 16
    ori $a2, $zero, 0x70
    ori $a3, $zero, 0x20
.L801D3B28:
    sw $s3, 0x10($sp)
    sw $s3, 0x14($sp)
    sw $s6, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
.L801D3B3C:
    addiu $s0, $s0, 0x10
    addiu $s1, $s1, 0x1
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x8
    bne $v0, $zero, .L801D3A98
     addiu $s4, $s4, 0x4
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    addiu $a0, $sp, 0x20
    addiu $v0, $fp, -0x2
    sh $v0, 0x20($sp)
    ori $v0, $zero, 0x80
    sh $v0, 0x24($sp)
    ori $v0, $zero, 0xB
    sh $s7, 0x22($sp)
    jal DrawRectFrameLow
     sh $v0, 0x26($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine eqipmenu 801D3BD4 OpenMateriaMenu
# WHAT IT DOES: Opens the materia menu for the chosen member of the party.
# HOW: The cursor starts on the slots. All members are worked out afresh.
# Entry: menu_member the member. Exit: nothing.
.section .text.OpenMateriaMenu, "ax", @progbits
.globl OpenMateriaMenu
OpenMateriaMenu:
    addiu $sp, $sp, -0x50
    sw $s2, 0x40($sp)
    lui $s2, %hi(materia_cursors)
    addiu $s2, $s2, %lo(materia_cursors)
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $v0, %hi(menu_member)
    lw $v0, %lo(menu_member)($v0)
    ori $a3, $zero, 0x1
    sw $s3, 0x44($sp)
    sw $s1, 0x3C($sp)
    ori $s1, $zero, 0x1
    sw $s0, 0x38($sp)
    ori $s0, $zero, 0x2
    sw $ra, 0x48($sp)
    lui $at, %hi(materia_menu_step)
    sw $s1, %lo(materia_menu_step)($at)
    sw $s0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $s1, 0x30($sp)
    sw $zero, 0x34($sp)
    lui $at, %hi(materia_member)
    sw $v0, %lo(materia_member)($at)
    jal MenuCursorInit
     addu $s3, $zero, $zero
    addiu $a0, $s2, 0x12
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x8
    ori $v0, $zero, 0x8
    sw $s0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $s0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addiu $a0, $s2, 0x36
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0xA
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0xC8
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
.L801D3CD8:
    jal ComputeMemberStats
     addu $a0, $s3, $zero
    jal UpdateCharacterStats
     andi $a0, $s3, 0xFF
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801D3CD8
     nop
    jal UpdatePartyWideBonuses
     nop
    ori $a0, $zero, 0x73
    jal ModelOpen
     ori $a1, $zero, 0x9D
    ori $v0, $zero, 0x1
    lui $at, %hi(materia_menu_is_open)
    sw $v0, %lo(materia_menu_is_open)($at)
    lw $ra, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine eqipmenu 801D3D38 DrawMateriaMenuCursorsLow
# WHAT IT DOES: Draws the hands for the present step, the help text of what a hand points at, and the
#               small windows of Arrange and of the question before a materia is thrown away.
# HOW: The hand of the step before stays and blinks.
# Entry: the number of the picture. Exit: no result, though it is declared with one.
.section .text.DrawMateriaMenuCursorsLow, "ax", @progbits
.globl DrawMateriaMenuCursorsLow
DrawMateriaMenuCursorsLow:
    addiu $sp, $sp, -0x30
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    lui $v1, %hi(materia_member)
    lw $v1, %lo(materia_member)($v1)
    lui $a0, %hi(materia_menu_step)
    lw $a0, %lo(materia_menu_step)($a0)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(memberBattleRecords)
    addiu $v1, $v1, %lo(memberBattleRecords)
    addu $s1, $v0, $v1
    sltiu $v0, $a0, 0xB
    beq $v0, $zero, .L801D4340
     nop
    sll $v0, $a0, 2
    lui $at, %hi(D_801D0048)
    addiu $at, $at, %lo(D_801D0048)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D3DA8:
    lui $v0, %hi(D_801DF3A3)
    lb $v0, %lo(D_801DF3A3)($v0)
    j .L801D3DD0
     ori $a0, $zero, 0x8A
.L801D3DB8:
    lui $a0, %hi(D_801DF3B4)
    lb $a0, %lo(D_801DF3B4)($a0)
    lui $v0, %hi(D_801DF3B5)
    lb $v0, %lo(D_801DF3B5)($v0)
    sll $a0, $a0, 4
    addiu $a0, $a0, 0xBC
.L801D3DD0:
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    jal DrawWindowHand
     addiu $a1, $a1, 0x22
    j .L801D4340
     nop
.L801D3DEC:
    andi $v0, $s0, 0x2
    beq $v0, $zero, .L801D3E24
     nop
    lui $a0, %hi(D_801DF3B4)
    lb $a0, %lo(D_801DF3B4)($a0)
    lui $v0, %hi(D_801DF3B5)
    lb $v0, %lo(D_801DF3B5)($v0)
    sll $a0, $a0, 4
    addiu $a0, $a0, 0xBC
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    jal DrawWindowHand
     addiu $a1, $a1, 0x22
.L801D3E24:
    lui $v0, %hi(D_801DF3D9)
    lb $v0, %lo(D_801DF3D9)($v0)
    ori $a0, $zero, 0xD0
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    jal DrawWindowHand
     addiu $a1, $a1, 0x64
    j .L801D4340
     nop
.L801D3E4C:
    andi $v0, $s0, 0x2
    beq $v0, $zero, .L801D3E78
     nop
    lui $v0, %hi(D_801DF3A3)
    lb $v0, %lo(D_801DF3A3)($v0)
    ori $a0, $zero, 0x8A
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    jal DrawWindowHand
     addiu $a1, $a1, 0x22
.L801D3E78:
    lui $s0, %hi(D_801DF3EA)
    addiu $s0, $s0, %lo(D_801DF3EA)
    lb $v0, 0x0($s0)
    lui $a0, %hi(ability_windows)
    lh $a0, %lo(ability_windows)($a0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addiu $v1, $v1, -0x14
    beq $v0, $zero, .L801D3EB0
     addu $a0, $a0, $v1
    addiu $a0, $a0, 0x8
.L801D3EB0:
    lui $v0, %hi(D_801DF3EB)
    lb $v0, %lo(D_801DF3EB)($v0)
    nop
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(D_801D863E)
    lh $v0, %lo(D_801D863E)($v0)
    addiu $a1, $a1, 0x8
    jal DrawWindowHand
     addu $a1, $v0, $a1
    lb $v0, 0x0($s0)
    lui $v1, %hi(D_801DF3EB)
    lb $v1, %lo(D_801DF3EB)($v1)
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $s1, $v0
    lbu $a1, 0x4C($v0)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D4340
     ori $a0, $zero, 0x5
    j .L801D4148
     nop
.L801D3F18:
    andi $v0, $s0, 0x2
    beq $v0, $zero, .L801D3F44
     ori $a0, $zero, 0x8A
    lui $v0, %hi(D_801DF3A3)
    lb $v0, %lo(D_801DF3A3)($v0)
    nop
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    jal DrawWindowHand
     addiu $a1, $a1, 0x22
.L801D3F44:
    lui $s0, %hi(D_801DF3FC)
    addiu $s0, $s0, %lo(D_801DF3FC)
    lb $v0, 0x0($s0)
    lui $a1, %hi(D_801DF3FD)
    lb $a1, %lo(D_801DF3FD)($a1)
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 1
    lui $v0, %hi(D_801D8644)
    lh $v0, %lo(D_801D8644)($v0)
    sll $a1, $a1, 4
    addu $a0, $v0, $a0
    lui $v0, %hi(D_801D8646)
    lh $v0, %lo(D_801D8646)($v0)
    addiu $a1, $a1, 0x8
    jal DrawWindowHand
     addu $a1, $v0, $a1
    lui $v1, %hi(D_801DF3FD)
    lb $v1, %lo(D_801DF3FD)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lb $v1, 0x0($s0)
    lui $a0, %hi(D_801DF3F4)
    lh $a0, %lo(D_801DF3F4)($a0)
    addu $v1, $v1, $v0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $s1, $v1
    lbu $a1, 0x108($v1)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D4340
     addu $a0, $zero, $zero
    j .L801D4148
     nop
.L801D3FE0:
    andi $v0, $s0, 0x2
    beq $v0, $zero, .L801D400C
     ori $a0, $zero, 0x8A
    lui $v0, %hi(D_801DF3A3)
    lb $v0, %lo(D_801DF3A3)($v0)
    nop
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    jal DrawWindowHand
     addiu $a1, $a1, 0x22
.L801D400C:
    lui $s0, %hi(D_801DF40E)
    addiu $s0, $s0, %lo(D_801DF40E)
    lb $v0, 0x0($s0)
    lui $a1, %hi(D_801DF40F)
    lb $a1, %lo(D_801DF40F)($a1)
    sll $a0, $v0, 4
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    lui $v0, %hi(D_801D8644)
    lh $v0, %lo(D_801D8644)($v0)
    sll $a1, $a1, 4
    addu $a0, $v0, $a0
    lui $v0, %hi(D_801D8646)
    lh $v0, %lo(D_801D8646)($v0)
    addiu $a1, $a1, 0x8
    jal DrawWindowHand
     addu $a1, $v0, $a1
    lui $a0, %hi(D_801DF40F)
    lb $a0, %lo(D_801DF40F)($a0)
    lb $v0, 0x0($s0)
    lui $v1, %hi(D_801DF406)
    lh $v1, %lo(D_801DF406)($v1)
    sll $a0, $a0, 1
    addiu $a0, $a0, 0x38
    addu $v0, $v0, $a0
    sll $v1, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $s1, $v0
    lbu $a1, 0x108($v0)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D4340
     ori $a0, $zero, 0x1
    j .L801D4148
     nop
.L801D4098:
    andi $v0, $s0, 0x2
    beq $v0, $zero, .L801D40C4
     ori $a0, $zero, 0x8A
    lui $v0, %hi(D_801DF3A3)
    lb $v0, %lo(D_801DF3A3)($v0)
    nop
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    jal DrawWindowHand
     addiu $a1, $a1, 0x22
.L801D40C4:
    lui $s0, %hi(D_801DF420)
    addiu $s0, $s0, %lo(D_801DF420)
    lb $v0, 0x0($s0)
    lui $a1, %hi(D_801DF421)
    lb $a1, %lo(D_801DF421)($a1)
    sll $a0, $v0, 4
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    lui $v0, %hi(D_801D8644)
    lh $v0, %lo(D_801D8644)($v0)
    sll $a1, $a1, 4
    addu $a0, $v0, $a0
    lui $v0, %hi(D_801D8646)
    lh $v0, %lo(D_801D8646)($v0)
    addiu $a1, $a1, 0x8
    jal DrawWindowHand
     addu $a1, $v0, $a1
    lui $a0, %hi(D_801DF421)
    lb $a0, %lo(D_801DF421)($a0)
    lb $v0, 0x0($s0)
    lui $v1, %hi(D_801DF418)
    lh $v1, %lo(D_801DF418)($v1)
    sll $a0, $a0, 1
    addiu $a0, $a0, 0x48
    addu $v0, $v0, $a0
    sll $v1, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $s1, $v0
    lbu $a1, 0x108($v0)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D4340
     ori $a0, $zero, 0x2
.L801D4148:
    jal GetKernelText
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x10
    addu $a2, $v0, $zero
    lui $a1, %hi(D_801D867A)
    lh $a1, %lo(D_801D867A)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
    j .L801D4340
     nop
.L801D4174:
    lui $v0, %hi(D_801DF445)
    lb $v0, %lo(D_801DF445)($v0)
    ori $a0, $zero, 0xD0
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    jal DrawWindowHand
     addiu $a1, $a1, 0x64
.L801D4194:
    lui $v1, %hi(materia_menu_step)
    lw $v1, %lo(materia_menu_step)($v1)
    ori $v0, $zero, 0x9
    bne $v1, $v0, .L801D41B0
     andi $v0, $s0, 0x2
    beq $v0, $zero, .L801D41E8
     addu $s2, $zero, $zero
.L801D41B0:
    lui $a0, %hi(D_801D8698)
    lh $a0, %lo(D_801D8698)($a0)
    lui $v0, %hi(D_801DF433)
    lb $v0, %lo(D_801DF433)($v0)
    addiu $a0, $a0, -0x12
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(D_801D869A)
    lh $v0, %lo(D_801D869A)($v0)
    addiu $a1, $a1, 0x5
    jal DrawWindowHand
     addu $a1, $v0, $a1
    addu $s2, $zero, $zero
.L801D41E8:
    lui $s3, %hi(D_801D8698)
    addiu $s3, $s3, %lo(D_801D8698)
    lui $s1, %hi(D_801D8434)
    addiu $s1, $s1, %lo(D_801D8434)
    addu $s0, $zero, $zero
.L801D41FC:
    addu $a2, $s1, $zero
    ori $a3, $zero, 0x7
    addiu $s1, $s1, 0x10
    addiu $s2, $s2, 0x1
    lh $a0, 0x0($s3)
    lh $a1, 0x2($s3)
    addiu $a0, $a0, 0x8
    addu $a1, $a1, $s0
    jal DrawMenuSignsLow
     addiu $a1, $a1, 0x6
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L801D41FC
     addiu $s0, $s0, 0xC
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x10
    ori $v0, $zero, 0x100
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $v0, 0x14($sp)
    jal DrawModeAdd
     sh $v0, 0x16($sp)
    lui $a0, %hi(D_801D8698)
    addiu $a0, $a0, %lo(D_801D8698)
    j .L801D4338
     nop
.L801D4268:
    andi $v0, $s0, 0x2
    beq $v0, $zero, .L801D4294
     ori $a0, $zero, 0xD0
    lui $v0, %hi(D_801DF445)
    lb $v0, %lo(D_801DF445)($v0)
    nop
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    jal DrawWindowHand
     addiu $a1, $a1, 0x64
.L801D4294:
    lui $s1, %hi(D_801D86A0)
    addiu $s1, $s1, %lo(D_801D86A0)
    lh $a0, 0x0($s1)
    lui $v0, %hi(D_801DF457)
    lb $v0, %lo(D_801DF457)($v0)
    addiu $a0, $a0, 0x20
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(D_801D86A2)
    lh $v0, %lo(D_801D86A2)($v0)
    addiu $a1, $a1, 0x18
    jal DrawWindowHand
     addu $a1, $v0, $a1
    lui $s0, %hi(materia_trash_texts)
    addiu $s0, $s0, %lo(materia_trash_texts)
    addu $a2, $s0, $zero
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s1)
    lui $a1, %hi(D_801D86A2)
    lh $a1, %lo(D_801D86A2)($a1)
    addiu $a0, $a0, 0x8
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
    addiu $a2, $s0, 0x10
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s1)
    lui $a1, %hi(D_801D86A2)
    lh $a1, %lo(D_801D86A2)($a1)
    addiu $a0, $a0, 0x40
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x15
    addiu $a2, $s0, 0x20
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s1)
    lui $a1, %hi(D_801D86A2)
    lh $a1, %lo(D_801D86A2)($a1)
    addiu $a0, $a0, 0x40
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x22
    addu $a0, $s1, $zero
.L801D4338:
    jal DrawMenuWindowLow
     nop
.L801D4340:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @table eqipmenu 801D0048 D_801D0048
.section .rodata.D_801D0048, "a", @progbits
.globl D_801D0048
D_801D0048:
    .word .L801D3DA8
    .word .L801D3DB8
    .word .L801D4340
    .word .L801D3DEC
    .word .L801D3E4C
    .word .L801D3F18
    .word .L801D3FE0
    .word .L801D4098
    .word .L801D4194
    .word .L801D4174
    .word .L801D4268

# @routine eqipmenu 801D4360 DrawMateriaHelpLow
# WHAT IT DOES: Writes the help text of the materia under the cursor.
# HOW: The cursor stands in the slots of weapon or armor, or in the stock.
# Entry: nothing. Exit: materia_under_cursor the number of that materia, 255 for an empty place, -1 if the
#        cursor is somewhere else. No result, though it is declared with one.
.section .text.DrawMateriaHelpLow, "ax", @progbits
.globl DrawMateriaHelpLow
DrawMateriaHelpLow:
    addiu $sp, $sp, -0x28
    sw $s2, 0x20($sp)
    addiu $s2, $zero, -0x1
    sw $s0, 0x18($sp)
    lui $s0, %hi(materia_menu_step)
    lw $s0, %lo(materia_menu_step)($s0)
    ori $v0, $zero, 0x3
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    lui $at, %hi(materia_under_cursor)
    sw $s2, %lo(materia_under_cursor)($at)
    beq $s0, $v0, .L801D4514
     slti $v0, $s0, 0x4
    beq $v0, $zero, .L801D45A4
     nop
    ori $v0, $zero, 0x1
    bne $s0, $v0, .L801D45A4
     nop
    jal MarkMenuPart
     ori $a0, $zero, 0x80
    lui $v0, %hi(D_801DF3B5)
    lb $v0, %lo(D_801DF3B5)($v0)
    nop
    beq $v0, $zero, .L801D43D4
     nop
    beq $v0, $s0, .L801D4474
     nop
    j .L801D45A4
     nop
.L801D43D4:
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    lui $a0, %hi(materia_menu_records)
    lw $a0, %lo(materia_menu_records)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_801DF3B4)
    lb $v1, %lo(D_801DF3B4)($v1)
    addu $v0, $v0, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $a1, 0x40($v1)
    nop
    beq $a1, $s2, .L801D4438
     ori $a0, $zero, 0x1
    jal GetMateriaHelpText
     andi $a1, $a1, 0xFF
    ori $a0, $zero, 0x10
    addu $a2, $v0, $zero
    lui $a1, %hi(D_801D867A)
    lh $a1, %lo(D_801D867A)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
.L801D4438:
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    lui $a0, %hi(materia_menu_records)
    lw $a0, %lo(materia_menu_records)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_801DF3B4)
    lb $v1, %lo(D_801DF3B4)($v1)
    addu $v0, $v0, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lbu $v0, 0x40($v1)
    j .L801D4598
     nop
.L801D4474:
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    lui $a0, %hi(materia_menu_records)
    lw $a0, %lo(materia_menu_records)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_801DF3B4)
    lb $v1, %lo(D_801DF3B4)($v1)
    addu $v0, $v0, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $a1, 0x60($v1)
    nop
    beq $a1, $s2, .L801D44D8
     ori $a0, $zero, 0x1
    jal GetMateriaHelpText
     andi $a1, $a1, 0xFF
    ori $a0, $zero, 0x10
    addu $a2, $v0, $zero
    lui $a1, %hi(D_801D867A)
    lh $a1, %lo(D_801D867A)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
.L801D44D8:
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    lui $a0, %hi(materia_menu_records)
    lw $a0, %lo(materia_menu_records)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_801DF3B4)
    lb $v1, %lo(D_801DF3B4)($v1)
    addu $v0, $v0, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lbu $v0, 0x60($v1)
    j .L801D4598
     nop
.L801D4514:
    jal MarkMenuPart
     ori $a0, $zero, 0x80
    lui $s0, %hi(D_801DF3D9)
    addiu $s0, $s0, %lo(D_801DF3D9)
    lb $v0, 0x0($s0)
    lh $v1, -0x9($s0)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C4B0)
    addiu $at, $at, %lo(D_8009C4B0)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    lui $s1, %hi(D_8009C4B0)
    addiu $s1, $s1, %lo(D_8009C4B0)
    beq $a1, $s2, .L801D457C
     ori $a0, $zero, 0x1
    jal GetMateriaHelpText
     andi $a1, $a1, 0xFF
    ori $a0, $zero, 0x10
    addu $a2, $v0, $zero
    lui $a1, %hi(D_801D867A)
    lh $a1, %lo(D_801D867A)($a1)
    ori $a3, $zero, 0x7
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x6
.L801D457C:
    lb $v0, 0x0($s0)
    lh $v1, -0x9($s0)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lbu $v0, 0x0($v0)
.L801D4598:
    nop
    lui $at, %hi(materia_under_cursor)
    sw $v0, %lo(materia_under_cursor)($at)
.L801D45A4:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine eqipmenu 801D45C0 DrawStockMateriaInfoLow
# WHAT IT DOES: Draws the window about the materia of the stock that a cursor points at.
# HOW: The kernel works the materia out first, told not to apply it.
# Entry: the cursor. Exit: nothing.
.section .text.DrawStockMateriaInfoLow, "ax", @progbits
.globl DrawStockMateriaInfoLow
DrawStockMateriaInfoLow:
    addiu $sp, $sp, -0x20
    ori $v0, $zero, 0x1
    sw $s0, 0x18($sp)
    sll $s0, $a0, 3
    addu $s0, $s0, $a0
    sll $s0, $s0, 1
    sw $ra, 0x1C($sp)
    lui $at, %hi(materia_info_only)
    sb $v0, %lo(materia_info_only)($at)
    lui $at, %hi(D_801DF3A3)
    addiu $at, $at, %lo(D_801DF3A3)
    addu $at, $at, $s0
    lb $v0, 0x0($at)
    lui $at, %hi(D_801DF39A)
    addiu $at, $at, %lo(D_801DF39A)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C4B0)
    addiu $at, $at, %lo(D_8009C4B0)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    jal ApplyMateria
     nop
    lui $at, %hi(D_801DF3A3)
    addiu $at, $at, %lo(D_801DF3A3)
    addu $at, $at, $s0
    lb $v0, 0x0($at)
    lui $at, %hi(D_801DF39A)
    addiu $at, $at, %lo(D_801DF39A)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    lui $a1, %hi(materia_menu_picture)
    lw $a1, %lo(materia_menu_picture)($a1)
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    lui $at, %hi(D_8009C4B0)
    addiu $at, $at, %lo(D_8009C4B0)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    sll $a2, $v1, 1
    addu $a2, $a2, $v1
    sll $a2, $a2, 3
    subu $a2, $a2, $v1
    sll $a2, $a2, 2
    jal DrawMateriaInfoLow
     addu $a2, $a2, $v0
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine eqipmenu 801D46A8 DrawMateriaStockListLow
# WHAT IT DOES: Draws ten rows of the stock of materia with a scroll bar.
# HOW: Names first, then the balls in their colours. The primitives go to a pool of the menu's own. While
#      the list slides there is an eleventh row, cut off by the drawing area.
# Entry: the cursor of the list. Exit: nothing.
.section .text.DrawMateriaStockListLow, "ax", @progbits
.globl DrawMateriaStockListLow
DrawMateriaStockListLow:
    addiu $sp, $sp, -0x58
    sw $s4, 0x48($sp)
    addu $s4, $a0, $zero
    sw $ra, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    jal PacketPlaceKeep
     sw $s0, 0x38($sp)
    lui $v0, %hi(menu_picture)
    lw $v0, %lo(menu_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 8
    lui $v0, %hi(materia_list_packets)
    addiu $v0, $v0, %lo(materia_list_packets)
    jal PacketPlaceSet
     addu $a0, $a0, $v0
    jal MarkMenuPart
     ori $a0, $zero, 0xA
    addiu $a1, $sp, 0x20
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
    sll $v0, $s4, 3
    addu $v0, $v0, $s4
    sll $v1, $v0, 1
    lui $at, %hi(D_801DF3A0)
    addiu $at, $at, %lo(D_801DF3A0)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801D4788
     ori $s3, $zero, 0xA
    ori $s3, $zero, 0xB
.L801D4788:
    beq $s3, $zero, .L801D4818
     addu $s0, $zero, $zero
    addu $s2, $v1, $zero
    lui $s5, %hi(D_8009C4B0)
    addiu $s5, $s5, %lo(D_8009C4B0)
    addu $s1, $zero, $zero
.L801D47A0:
    lui $at, %hi(D_801DF39A)
    addiu $at, $at, %lo(D_801DF39A)
    addu $at, $at, $s2
    lh $v0, 0x0($at)
    nop
    addu $v0, $s0, $v0
    sll $v0, $v0, 2
    addu $v0, $v0, $s5
    lw $a0, 0x0($v0)
    addiu $v0, $zero, -0x1
    beq $a0, $v0, .L801D4808
     nop
    jal GetMateriaName
     andi $a0, $a0, 0xFF
    ori $a0, $zero, 0xF6
    addu $a2, $v0, $zero
    lui $at, %hi(D_801DF3A7)
    addiu $at, $at, %lo(D_801DF3A7)
    addu $at, $at, $s2
    lb $v0, 0x0($at)
    ori $a3, $zero, 0x7
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    addiu $a1, $a1, 0x62
    jal DrawMenuTextLow
     addu $a1, $s1, $a1
.L801D4808:
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s3
    bne $v0, $zero, .L801D47A0
     addiu $s1, $s1, 0xC
.L801D4818:
    lui $a0, %hi(materia_scroll_bar)
    addiu $a0, $a0, %lo(materia_scroll_bar)
    ori $v1, $zero, 0xA
    ori $v0, $zero, 0xC8
    sh $v1, 0x0($a0)
    lui $at, %hi(D_801DF4D2)
    sh $v0, %lo(D_801DF4D2)($at)
    sll $v0, $s4, 3
    addu $v0, $v0, $s4
    sll $s1, $v0, 1
    lui $at, %hi(D_801DF39A)
    addiu $at, $at, %lo(D_801DF39A)
    addu $at, $at, $s1
    lhu $a1, 0x0($at)
    ori $v0, $zero, 0x160
    lui $at, %hi(D_801DF4D6)
    sh $v0, %lo(D_801DF4D6)($at)
    ori $v0, $zero, 0x61
    lui $at, %hi(D_801DF4D8)
    sh $v0, %lo(D_801DF4D8)($at)
    ori $v0, $zero, 0x79
    lui $at, %hi(D_801DF4DA)
    sh $v1, %lo(D_801DF4DA)($at)
    lui $at, %hi(D_801DF4DC)
    sh $v0, %lo(D_801DF4DC)($at)
    lui $at, %hi(D_801DF4D4)
    sh $a1, %lo(D_801DF4D4)($at)
    jal DrawScrollBarLow
     addu $s0, $zero, $zero
    beq $s3, $zero, .L801D4964
     addu $a0, $zero, $zero
    addu $s2, $s1, $zero
    lui $s4, %hi(D_8009C4B0)
    addiu $s4, $s4, %lo(D_8009C4B0)
    addu $s1, $zero, $zero
.L801D48A4:
    lui $at, %hi(D_801DF39A)
    addiu $at, $at, %lo(D_801DF39A)
    addu $at, $at, $s2
    lh $v0, 0x0($at)
    nop
    addu $v0, $s0, $v0
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lbu $a0, 0x0($v0)
    jal GetMateriaColour
     nop
    lui $at, %hi(D_801DF39A)
    addiu $at, $at, %lo(D_801DF39A)
    addu $at, $at, $s2
    lh $v1, 0x0($at)
    addu $a1, $v0, $zero
    addu $v1, $s0, $v1
    sll $v1, $v1, 2
    addu $v1, $v1, $s4
    lw $v1, 0x0($v1)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L801D4950
     ori $a0, $zero, 0xE8
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x20
    lui $at, %hi(D_801DF3A7)
    addiu $at, $at, %lo(D_801DF3A7)
    addu $at, $at, $s2
    lb $v1, 0x0($at)
    ori $v0, $zero, 0x10
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    sw $v0, 0x18($sp)
    sw $zero, 0x1C($sp)
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    addiu $a1, $a1, 0x62
    addu $a1, $s1, $a1
    sll $a1, $a1, 16
    jal DrawMenuSpriteLow
     sra $a1, $a1, 16
.L801D4950:
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s3
    bne $v0, $zero, .L801D48A4
     addiu $s1, $s1, 0xC
    addu $a0, $zero, $zero
.L801D4964:
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    addiu $a1, $sp, 0x20
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    ori $v0, $zero, 0x61
    sh $v0, 0x22($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x24($sp)
    ori $v0, $zero, 0x79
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
    jal PacketPlaceRestore
     nop
    lw $ra, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine eqipmenu 801D49F0 DrawExchangeStockListLow
# WHAT IT DOES: Draws the stock of materia beside the characters of Exchange.
# HOW: As the list of the materia menu, higher on the screen and with wider rows.
# Entry: nothing. Exit: nothing.
.section .text.DrawExchangeStockListLow, "ax", @progbits
.globl DrawExchangeStockListLow
DrawExchangeStockListLow:
    addiu $sp, $sp, -0x58
    sw $ra, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    jal PacketPlaceKeep
     sw $s0, 0x38($sp)
    lui $v0, %hi(menu_picture)
    lw $v0, %lo(menu_picture)($v0)
    ori $s3, $zero, 0xA
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 8
    lui $v0, %hi(materia_list_packets)
    addiu $v0, $v0, %lo(materia_list_packets)
    jal PacketPlaceSet
     addu $a0, $a0, $v0
    jal MarkMenuPart
     ori $a0, $zero, 0xA
    addiu $a1, $sp, 0x20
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
    ori $s5, $zero, 0xF6
    lui $v1, %hi(D_801DF466)
    addiu $v1, $v1, %lo(D_801DF466)
    lh $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L801D4AC4
     ori $s6, $zero, 0x3B
    ori $s3, $zero, 0xB
.L801D4AC4:
    beq $s3, $zero, .L801D4B34
     addu $s0, $zero, $zero
    addiu $s2, $v1, -0x6
    lui $s4, %hi(D_8009C4B0)
    addiu $s4, $s4, %lo(D_8009C4B0)
    ori $s1, $zero, 0x3B
.L801D4ADC:
    lh $v0, 0x0($s2)
    nop
    addu $v0, $s0, $v0
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lw $a0, 0x0($v0)
    addiu $v0, $zero, -0x1
    beq $a0, $v0, .L801D4B24
     nop
    jal GetMateriaName
     andi $a0, $a0, 0xFF
    addu $a0, $s5, $zero
    addu $a2, $v0, $zero
    lb $a1, 0xD($s2)
    ori $a3, $zero, 0x7
    sll $a1, $a1, 2
    jal DrawMenuTextLow
     addu $a1, $s1, $a1
.L801D4B24:
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s3
    bne $v0, $zero, .L801D4ADC
     addiu $s1, $s1, 0x10
.L801D4B34:
    lui $a0, %hi(materia_scroll_bar)
    addiu $a0, $a0, %lo(materia_scroll_bar)
    ori $v1, $zero, 0xA
    ori $v0, $zero, 0xC8
    sh $v1, 0x0($a0)
    lui $at, %hi(D_801DF4D2)
    sh $v0, %lo(D_801DF4D2)($at)
    ori $v0, $zero, 0x160
    lui $at, %hi(D_801DF4D6)
    sh $v0, %lo(D_801DF4D6)($at)
    ori $v0, $zero, 0x38
    lui $s1, %hi(D_801DF460)
    addiu $s1, $s1, %lo(D_801DF460)
    lui $at, %hi(D_801DF4D8)
    sh $v0, %lo(D_801DF4D8)($at)
    lui $at, %hi(D_801DF4DA)
    sh $v1, %lo(D_801DF4DA)($at)
    lhu $v1, 0x0($s1)
    ori $v0, $zero, 0xA2
    lui $at, %hi(D_801DF4DC)
    sh $v0, %lo(D_801DF4DC)($at)
    lui $at, %hi(D_801DF4D4)
    sh $v1, %lo(D_801DF4D4)($at)
    jal DrawScrollBarLow
     addu $s0, $zero, $zero
    beq $s3, $zero, .L801D4C48
     addiu $v0, $s5, -0x10
    addu $s2, $s1, $zero
    lui $s4, %hi(D_8009C4B0)
    addiu $s4, $s4, %lo(D_8009C4B0)
    sll $s5, $v0, 16
    addiu $s1, $zero, -0x1
.L801D4BB4:
    lh $v0, 0x0($s2)
    nop
    addu $v0, $s0, $v0
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lbu $a0, 0x0($v0)
    jal GetMateriaColour
     nop
    lh $v1, 0x0($s2)
    addu $a1, $v0, $zero
    addu $v1, $s0, $v1
    sll $v1, $v1, 2
    addu $v1, $v1, $s4
    lw $v1, 0x0($v1)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L801D4C38
     sra $a0, $s5, 16
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x20
    ori $v0, $zero, 0x10
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    sw $v0, 0x18($sp)
    sw $zero, 0x1C($sp)
    lb $v0, 0xD($s2)
    addu $a1, $s6, $s1
    sll $v0, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 16
    jal DrawMenuSpriteLow
     sra $a1, $a1, 16
.L801D4C38:
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s3
    bne $v0, $zero, .L801D4BB4
     addiu $s1, $s1, 0x10
.L801D4C48:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    addiu $a1, $sp, 0x20
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    ori $v0, $zero, 0x38
    sh $v0, 0x22($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x24($sp)
    ori $v0, $zero, 0xA2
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
    jal PacketPlaceRestore
     nop
    lw $ra, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine eqipmenu 801D4CDC DrawMateriaMenuBodyLow
# WHAT IT DOES: Draws what the lower half of the menu shows in the present step: a materia with its
#               data, the stock, or what the member can do.
# HOW: Check opens the windows of commands and spells by the kind of the command under the cursor.
# Entry: nothing. Exit: no result, though it is declared with one.
.section .text.DrawMateriaMenuBodyLow, "ax", @progbits
.globl DrawMateriaMenuBodyLow
DrawMateriaMenuBodyLow:
    lui $v1, %hi(materia_menu_step)
    lw $v1, %lo(materia_menu_step)($v1)
    addiu $sp, $sp, -0x20
    sltiu $v0, $v1, 0xB
    beq $v0, $zero, .L801D4F24
     sw $ra, 0x18($sp)
    sll $v0, $v1, 2
    lui $at, %hi(D_801D0078)
    addiu $at, $at, %lo(D_801D0078)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D4D14:
    jal MateriaMenuDrawNothing
     nop
    jal MarkMenuPart
     ori $a0, $zero, 0xA
    lui $v1, %hi(D_801DF3B5)
    lb $v1, %lo(D_801DF3B5)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(materia_info_only)
    sb $v0, %lo(materia_info_only)($at)
    beq $v1, $zero, .L801D4D50
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D4DD8
     addu $a0, $zero, $zero
    j .L801D4E80
     nop
.L801D4D50:
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    lui $a0, %hi(materia_menu_records)
    lw $a0, %lo(materia_menu_records)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_801DF3B4)
    lb $v1, %lo(D_801DF3B4)($v1)
    addu $v0, $v0, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $a0, 0x40($v1)
    jal ApplyMateria
     nop
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    lui $a1, %hi(materia_menu_picture)
    lw $a1, %lo(materia_menu_picture)($a1)
    lui $a0, %hi(materia_menu_records)
    lw $a0, %lo(materia_menu_records)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_801DF3B4)
    lb $v1, %lo(D_801DF3B4)($v1)
    addu $v0, $v0, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(menu_picture)
    lw $v0, %lo(menu_picture)($v0)
    lw $a0, 0x40($v1)
    j .L801D4E5C
     sll $a2, $v0, 1
.L801D4DD8:
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    lui $a0, %hi(materia_menu_records)
    lw $a0, %lo(materia_menu_records)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_801DF3B4)
    lb $v1, %lo(D_801DF3B4)($v1)
    addu $v0, $v0, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $a0, 0x60($v1)
    jal ApplyMateria
     nop
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    lui $a1, %hi(materia_menu_picture)
    lw $a1, %lo(materia_menu_picture)($a1)
    lui $a0, %hi(materia_menu_records)
    lw $a0, %lo(materia_menu_records)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_801DF3B4)
    lb $v1, %lo(D_801DF3B4)($v1)
    addu $v0, $v0, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(menu_picture)
    lw $v0, %lo(menu_picture)($v0)
    lw $a0, 0x60($v1)
    sll $a2, $v0, 1
.L801D4E5C:
    addu $a2, $a2, $v0
    sll $a2, $a2, 3
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    jal DrawMateriaInfoLow
     addu $a2, $a2, $v0
    addu $a0, $zero, $zero
.L801D4E80:
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    j .L801D4FD4
     nop
.L801D4E98:
    jal DrawStockMateriaInfoLow
     ori $a0, $zero, 0x3
    jal DrawMateriaStockListLow
     ori $a0, $zero, 0x3
    j .L801D4FD4
     nop
.L801D4EB0:
    lui $v0, %hi(D_801DF3A3)
    lb $v0, %lo(D_801DF3A3)($v0)
    nop
    bne $v0, $zero, .L801D4EE0
     nop
    jal DrawMemberCommandsLow
     nop
.L801D4ECC:
    lui $v0, %hi(D_801DF3A3)
    lb $v0, %lo(D_801DF3A3)($v0)
    nop
    beq $v0, $zero, .L801D4FD4
     nop
.L801D4EE0:
    lui $v1, %hi(materia_menu_step)
    lw $v1, %lo(materia_menu_step)($v1)
    nop
    beq $v1, $zero, .L801D4F04
     ori $v0, $zero, 0x8
    beq $v1, $v0, .L801D4F04
     nop
    jal DrawStockMateriaInfoLow
     ori $a0, $zero, 0x9
.L801D4F04:
    jal DrawMateriaStockListLow
     ori $a0, $zero, 0x9
    j .L801D4FD4
     nop
.L801D4F14:
    jal DrawMemberCommandsLow
     nop
    j .L801D4FD4
     nop
.L801D4F24:
    jal DrawMemberCommandsLow
     nop
    lui $v1, %hi(D_801DF3EA)
    lb $v1, %lo(D_801DF3EA)($v1)
    lui $v0, %hi(D_801DF3EB)
    lb $v0, %lo(D_801DF3EB)($v0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(materia_commands)
    lw $v1, %lo(materia_commands)($v1)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lbu $v0, 0x1($v0)
    nop
    addiu $v1, $v0, -0x1
    sltiu $v0, $v1, 0x9
    beq $v0, $zero, .L801D4FD4
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_801D00A8)
    addiu $at, $at, %lo(D_801D00A8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D4F94:
    lui $a0, %hi(attackRecords)
    addiu $a0, $a0, %lo(attackRecords)
    jal DrawMemberMagicListLow
     nop
    j .L801D4FD4
     nop
.L801D4FAC:
    lui $a0, %hi(D_80070D4C)
    addiu $a0, $a0, %lo(D_80070D4C)
    jal DrawMemberSummonListLow
     nop
    j .L801D4FD4
     nop
.L801D4FC4:
    lui $a0, %hi(D_80070F0C)
    addiu $a0, $a0, %lo(D_80070F0C)
    jal DrawMemberEnemySkillListLow
     nop
.L801D4FD4:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table eqipmenu 801D0078 D_801D0078
.section .rodata.D_801D0078, "a", @progbits
.globl D_801D0078
D_801D0078:
    .word .L801D4EB0
    .word .L801D4D14
    .word .L801D4F24
    .word .L801D4E98
    .word .L801D4F14
    .word .L801D4F24
    .word .L801D4F24
    .word .L801D4F24
    .word .L801D4ECC
    .word .L801D4ECC
    .word .L801D4ECC

# @table eqipmenu 801D00A8 D_801D00A8
.section .rodata.D_801D00A8, "a", @progbits
.globl D_801D00A8
D_801D00A8:
    .word .L801D4F94
    .word .L801D4FAC
    .word .L801D4FD4
    .word .L801D4FC4
    .word .L801D4FD4
    .word .L801D4FD4
    .word .L801D4FD4
    .word .L801D4F94
    .word .L801D4FAC

# @routine eqipmenu 801D4FE4 DrawMateriaMenuHeaderLow
# WHAT IT DOES: Draws the member's name, level and points, and the portrait.
# HOW: The portraits of the party lie under each other, each with colours of its own.
# Entry: materia_member the member. Exit: nothing.
.section .text.DrawMateriaMenuHeaderLow, "ax", @progbits
.globl DrawMateriaMenuHeaderLow
DrawMateriaMenuHeaderLow:
    addiu $sp, $sp, -0x38
    ori $a0, $zero, 0x3E
    lui $a2, %hi(materia_member)
    lw $a2, %lo(materia_member)($a2)
    sw $ra, 0x30($sp)
    jal DrawMemberSummaryLow
     ori $a1, $zero, 0x13
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0xE
    ori $a2, $zero, 0x30
    ori $a3, $zero, 0x30
    lui $v1, %hi(materia_member)
    lw $v1, %lo(materia_member)($v1)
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
