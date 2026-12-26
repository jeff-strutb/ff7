# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 800212A8 RunSpoilsScreenLow
# WHAT IT DOES: The screen with the gil and the items that a battle left. Counts the gil over to the
# party's, and lets the player take the items one by one or all.
# HOW: The last row leaves: what is not counted yet is added at once, and the screen gets dark. The cursor
# goes over places without an item. An item that is chosen again is left. While the screen gets darker or
# lighter nothing can be chosen.
# Entry: nothing. Exit: nothing.
.section .text.RunSpoilsScreenLow, "ax", @progbits
.globl RunSpoilsScreenLow
RunSpoilsScreenLow:
    addiu $sp, $sp, -0x48
    lh $v1, %gp_rel(results_state)($gp)
    ori $v0, $zero, 0x2
    sw $ra, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    bne $v1, $v0, .L80021350
     sw $s0, 0x38($sp)
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0x820
    beq $v0, $zero, .L80021350
     nop
    lh $v0, %gp_rel(results_shade)($gp)
    nop
    bne $v0, $zero, .L80021350
     ori $v0, $zero, 0x5
    lui $v1, %hi(D_800697F7)
    lb $v1, %lo(D_800697F7)($v1)
    nop
    bne $v1, $v0, .L80021350
     nop
    jal SoundPlayInMenu
     ori $a0, $zero, 0x1
    lui $a1, %hi(battle_gil)
    addiu $a1, $a1, %lo(battle_gil)
    lw $a0, 0x0($a1)
    nop
    beq $a0, $zero, .L8002133C
     nop
    lui $v1, %hi(party_gil)
    addiu $v1, $v1, %lo(party_gil)
    lw $v0, 0x0($v1)
    sw $zero, 0x0($a1)
    addu $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L8002133C:
    lhu $v0, %gp_rel(results_shade_speed)($gp)
    ori $v1, $zero, 0x3
    sh $v1, %gp_rel(results_state)($gp)
    subu $v0, $zero, $v0
    sh $v0, %gp_rel(results_shade_speed)($gp)
.L80021350:
    lhu $v0, %gp_rel(results_shade)($gp)
    lhu $v1, %gp_rel(results_shade_speed)($gp)
    nop
    addu $v0, $v0, $v1
    sh $v0, %gp_rel(results_shade)($gp)
    sll $v0, $v0, 16
    bgtz $v0, .L80021580
     ori $v0, $zero, 0x3
    lh $v1, %gp_rel(results_state)($gp)
    nop
    beq $v1, $v0, .L80021580
     ori $v0, $zero, 0x2
    lbu $v1, %gp_rel(results_exp_left)($gp)
    sh $v0, %gp_rel(results_state)($gp)
    sh $zero, %gp_rel(results_shade)($gp)
    beq $v1, $zero, .L80021398
     nop
    sb $zero, %gp_rel(results_exp_left)($gp)
.L80021398:
    lw $v0, %gp_rel(items_were_won)($gp)
    nop
    beq $v0, $zero, .L80021534
     nop
    lui $s1, %hi(D_800697F7)
    addiu $s1, $s1, %lo(D_800697F7)
    lbu $s0, 0x0($s1)
    addiu $a0, $s1, -0xB
    sll $s0, $s0, 24
    jal MenuCursorMove
     sra $s0, $s0, 24
    lbu $v0, 0x0($s1)
    nop
    sll $v0, $v0, 24
    sra $v1, $v0, 24
    sra $a0, $v0, 24
    beq $a0, $zero, .L8002144C
     subu $v1, $v1, $s0
    ori $v0, $zero, 0x5
    beq $a0, $v0, .L8002144C
     nop
    addu $s0, $s1, $zero
    addiu $a3, $zero, -0x1
    addu $a1, $v1, $zero
    ori $a2, $zero, 0x5
.L800213FC:
    lb $a0, 0x0($s0)
    nop
    addiu $v1, $a0, -0x1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(items_won)
    addiu $at, $at, %lo(items_won)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    bne $v0, $a3, .L8002144C
     addu $v0, $a0, $a1
    sb $v0, 0x0($s0)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    beq $v0, $zero, .L8002144C
     nop
    bne $v0, $a2, .L800213FC
     nop
.L8002144C:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v1, $v0, 0x820
    and $v0, $v0, $v1
    beq $v0, $zero, .L80021534
     nop
    lui $s0, %hi(D_800697F7)
    addiu $s0, $s0, %lo(D_800697F7)
    lb $v1, 0x0($s0)
    nop
    bne $v1, $zero, .L800214E4
     ori $v0, $zero, 0x5
    jal SoundPlayInMenu
     ori $a0, $zero, 0x1
    addu $s2, $zero, $zero
    ori $a0, $zero, 0x1
    sll $v1, $s2, 16
.L80021494:
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_8009D80C)
    addiu $at, $at, %lo(D_8009D80C)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L80021494
     sll $v1, $s2, 16
    ori $v0, $zero, 0x5
    lui $at, %hi(D_800697F7)
    sb $v0, %lo(D_800697F7)($at)
    j .L80021534
     nop
.L800214E4:
    beq $v1, $v0, .L80021534
     nop
    jal SoundPlayInMenu
     ori $a0, $zero, 0x1
    lb $v0, 0x0($s0)
    nop
    addiu $v0, $v0, -0x1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $at, %hi(D_8009D80C)
    addiu $at, $at, %lo(D_8009D80C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(D_8009D80C)
    addiu $at, $at, %lo(D_8009D80C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L80021534:
    lui $v1, %hi(battle_gil)
    addiu $v1, $v1, %lo(battle_gil)
    lw $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L80021670
     addiu $v0, $v0, -0x1
    lui $a0, %hi(party_gil)
    addiu $a0, $a0, %lo(party_gil)
    sw $v0, 0x0($v1)
    lw $v0, 0x0($a0)
    lbu $v1, %gp_rel(results_picture_count)($gp)
    addiu $v0, $v0, 0x1
    andi $v1, $v1, 0x2
    beq $v1, $zero, .L80021670
     sw $v0, 0x0($a0)
    jal SoundPlayFirstChannel
     ori $a0, $zero, 0x2C
    j .L80021674
     ori $a0, $zero, 0x150
.L80021580:
    lw $a0, %gp_rel(menu_picture)($gp)
    lui $s0, %hi(shade_tiles)
    addiu $s0, $s0, %lo(shade_tiles)
    sll $a0, $a0, 4
    jal SetTile
     addu $a0, $a0, $s0
    lw $a0, %gp_rel(menu_picture)($gp)
    ori $a1, $zero, 0x1
    sll $a0, $a0, 4
    jal SetSemiTrans
     addu $a0, $a0, $s0
    ori $v1, $zero, 0x180
    lw $v0, %gp_rel(menu_picture)($gp)
    lhu $a0, %gp_rel(results_shade)($gp)
    sll $v0, $v0, 4
    addu $v0, $v0, $s0
    sh $v1, 0xC($v0)
    sb $a0, 0x4($v0)
    lw $v1, %gp_rel(menu_picture)($gp)
    ori $a0, $zero, 0xE0
    sh $zero, 0x8($v0)
    sh $zero, 0xA($v0)
    sh $a0, 0xE($v0)
    lhu $v0, %gp_rel(results_shade)($gp)
    sll $v1, $v1, 4
    addu $v1, $v1, $s0
    sb $v0, 0x5($v1)
    lw $v0, %gp_rel(menu_picture)($gp)
    lhu $v1, %gp_rel(results_shade)($gp)
    sll $v0, $v0, 4
    addu $v0, $v0, $s0
    sb $v1, 0x6($v0)
    lw $a1, %gp_rel(menu_picture)($gp)
    lw $a0, %gp_rel(menu_picture_draw_list)($gp)
    sll $a1, $a1, 4
    jal AddPrim
     addu $a1, $a1, $s0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x5F
    addiu $a3, $sp, 0x20
    ori $v0, $zero, 0x100
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    sh $v0, 0x24($sp)
    jal DrawModeAdd
     sh $v0, 0x26($sp)
    lh $v0, %gp_rel(results_shade)($gp)
    nop
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L80021674
     ori $a0, $zero, 0x150
    lh $v1, %gp_rel(results_state)($gp)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L80021678
     ori $a1, $zero, 0x28
    ori $v0, $zero, 0xFF
    sh $v0, %gp_rel(results_shade)($gp)
    ori $v0, $zero, 0x4
    sh $v0, %gp_rel(results_state)($gp)
.L80021670:
    ori $a0, $zero, 0x150
.L80021674:
    ori $a1, $zero, 0x28
.L80021678:
    ori $a2, $zero, 0xF8
    ori $a3, $zero, 0x10
    ori $s0, $zero, 0x8
    ori $s1, $zero, 0x7
    sw $s0, 0x10($sp)
    sw $s0, 0x14($sp)
    sw $s1, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0x10A
    ori $a1, $zero, 0x28
    lui $a2, %hi(party_gil)
    lw $a2, %lo(party_gil)($a2)
    ori $a3, $zero, 0xA
    jal DrawNumberLow
     sw $s1, 0x10($sp)
    ori $a0, $zero, 0xA0
    ori $a1, $zero, 0x28
    ori $a2, $zero, 0xF8
    ori $a3, $zero, 0x10
    sw $s0, 0x10($sp)
    sw $s0, 0x14($sp)
    sw $s1, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0x6F
    ori $a1, $zero, 0x28
    lui $a2, %hi(battle_gil)
    lw $a2, %lo(battle_gil)($a2)
    ori $a3, $zero, 0x7
    jal DrawNumberLow
     sw $s1, 0x10($sp)
    lw $v0, %gp_rel(items_were_won)($gp)
    nop
    beq $v0, $zero, .L80021884
     addu $a0, $zero, $zero
    lui $a0, %hi(D_800697F7)
    lb $a0, %lo(D_800697F7)($a0)
    nop
    bne $a0, $zero, .L8002172C
     ori $v0, $zero, 0x5
    lui $v1, %hi(results_hand_take_all_y)
    lbu $v1, %lo(results_hand_take_all_y)($v1)
    j .L80021758
     addu $a1, $zero, $zero
.L8002172C:
    bne $a0, $v0, .L80021744
     ori $a1, $zero, 0x14
    lui $v1, %hi(results_hand_leave_y)
    lbu $v1, %lo(results_hand_leave_y)($v1)
    j .L80021758
     addu $a1, $zero, $zero
.L80021744:
    lui $v1, %hi(results_hand_items_y)
    lbu $v1, %lo(results_hand_items_y)($v1)
    addiu $v0, $a0, -0x1
    sll $v0, $v0, 5
    addu $v1, $v1, $v0
.L80021758:
    addu $a0, $a1, $zero
    sll $a1, $v1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0xE0
    ori $a3, $zero, 0x8
    ori $v0, $zero, 0x18
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x10
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x1
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $v0, 0x1C($sp)
    addu $s2, $zero, $zero
    ori $s0, $zero, 0x7
    sll $v0, $s2, 16
.L80021798:
    sra $a0, $v0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $a2, $v0, 1
    lui $at, %hi(items_won)
    addiu $at, $at, %lo(items_won)
    addu $at, $at, $a2
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L80021868
     addiu $v0, $s2, 0x1
    sll $v0, $a0, 5
    addiu $a1, $v0, 0x55
    lui $at, %hi(D_8009D80C)
    addiu $at, $at, %lo(D_8009D80C)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(D_8009D80A)
    addiu $at, $at, %lo(D_8009D80A)
    addu $at, $at, $a2
    lh $a2, 0x0($at)
    bne $v0, $zero, .L800217FC
     nop
    j .L80021800
     sw $s0, 0x10($sp)
.L800217FC:
    sw $zero, 0x10($sp)
.L80021800:
    ori $a0, $zero, 0x9C
    jal DrawNumberLow
     ori $a3, $zero, 0x2
    sll $v0, $s2, 16
    sra $a1, $v0, 16
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 1
    lui $at, %hi(D_8009D80C)
    addiu $at, $at, %lo(D_8009D80C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L80021868
     addiu $v0, $s2, 0x1
    ori $a0, $zero, 0x14C
    sll $a1, $a1, 5
    addiu $a1, $a1, 0x55
    lui $at, %hi(D_8009D80A)
    addiu $at, $at, %lo(D_8009D80A)
    addu $at, $at, $v1
    lh $a2, 0x0($at)
    ori $a3, $zero, 0x2
    jal DrawNumberLow
     sw $s0, 0x10($sp)
    addiu $v0, $s2, 0x1
.L80021868:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L80021798
     sll $v0, $s2, 16
    addu $a0, $zero, $zero
.L80021884:
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x5F
    addiu $a3, $sp, 0x20
    ori $v0, $zero, 0x100
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    sh $v0, 0x24($sp)
    jal DrawModeAdd
     sh $v0, 0x26($sp)
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x18
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x26
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x19
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0xC8
    ori $a1, $zero, 0x26
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lw $v0, %gp_rel(items_were_won)($gp)
    nop
    beq $v0, $zero, .L80021A70
     ori $a1, $zero, 0x15
    ori $a0, $zero, 0x8
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x10
    ori $a1, $zero, 0xC
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x1A
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x18
    ori $a1, $zero, 0x3E
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x1C
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0xC0
    ori $a1, $zero, 0x3E
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x1B
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x18
    ori $a1, $zero, 0xCA
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addu $s2, $zero, $zero
    sll $v0, $s2, 16
.L80021994:
    sra $s0, $v0, 16
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $s1, $v0, 1
    lui $at, %hi(items_won)
    addiu $at, $at, %lo(items_won)
    addu $at, $at, $s1
    lh $a1, 0x0($at)
    addiu $v0, $zero, -0x1
    beq $a1, $v0, .L80021A50
     addiu $v0, $s2, 0x1
    ori $a0, $zero, 0x4
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x30
    sll $v1, $s0, 5
    addiu $s0, $v1, 0x53
    addu $a1, $s0, $zero
    lui $at, %hi(D_8009D80C)
    addiu $at, $at, %lo(D_8009D80C)
    addu $at, $at, $s1
    lhu $a3, 0x0($at)
    addu $a2, $v0, $zero
    sltiu $a3, $a3, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
    lui $at, %hi(D_8009D80C)
    addiu $at, $at, %lo(D_8009D80C)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L80021A50
     addiu $v0, $s2, 0x1
    ori $a0, $zero, 0x4
    lui $at, %hi(items_won)
    addiu $at, $at, %lo(items_won)
    addu $at, $at, $s1
    lh $a1, 0x0($at)
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0xE0
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $v0, $s2, 0x1
.L80021A50:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L80021994
     sll $v0, $s2, 16
    j .L80021ABC
     addiu $s1, $sp, 0x28
.L80021A70:
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x16
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x10
    ori $a1, $zero, 0xC
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x1D
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x18
    ori $a1, $zero, 0x3E
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $s1, $sp, 0x28
.L80021ABC:
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x16C
    ori $v0, $zero, 0x20
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x20
    ori $a3, $zero, 0xB8
    ori $s0, $zero, 0x18
    jal SetMenuRect
     sw $s0, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    ori $a1, $zero, 0xB0
    ori $a2, $zero, 0x20
    ori $a3, $zero, 0xBC
    jal SetMenuRect
     sw $s0, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s1, $zero
    lw $v0, %gp_rel(items_were_won)($gp)
    nop
    beq $v0, $zero, .L80021B6C
     addu $a1, $zero, $zero
    addu $a0, $s1, $zero
    ori $a2, $zero, 0x38
    ori $a3, $zero, 0xB8
    ori $s0, $zero, 0xA8
    jal SetMenuRect
     sw $s0, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    ori $a1, $zero, 0xB0
    ori $a2, $zero, 0x38
    ori $a3, $zero, 0xBC
    j .L80021B80
     sw $s0, 0x10($sp)
.L80021B6C:
    ori $v0, $zero, 0xA8
    sw $v0, 0x10($sp)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0x38
    ori $a3, $zero, 0x16C
.L80021B80:
    jal SetMenuRect
     nop
    jal DrawMenuWindowLow
     addu $a0, $s1, $zero
    lw $ra, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine main 80021BAC DrawLevelUpBoxLow
# WHAT IT DOES: Draws the small box that says a member has reached a new level.
# HOW: A text and a window. In the Japanese release the text is in small signs.
# Entry: the place. Exit: nothing.
.section .text.DrawLevelUpBoxLow, "ax", @progbits
.globl DrawLevelUpBoxLow
DrawLevelUpBoxLow:
    addiu $sp, $sp, -0x38
    sw $s1, 0x2C($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x30($sp)
    addu $s2, $a1, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x18
    ori $v0, $zero, 0x100
    sw $ra, 0x34($sp)
    sw $s0, 0x28($sp)
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    sh $v0, 0x1C($sp)
    jal DrawModeAdd
     sh $v0, 0x1E($sp)
    addiu $a0, $s1, 0x8
    addiu $a1, $s2, 0x6
    lui $a2, %hi(level_up_text)
    addiu $a2, $a2, %lo(level_up_text)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x6
    addiu $s0, $sp, 0x20
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    addu $a2, $s2, $zero
    ori $a3, $zero, 0x50
    ori $v0, $zero, 0x14
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    lw $ra, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine main 80021C4C DrawMateriaLevelBoxLow
# WHAT IT DOES: Draws the box that says a materia has reached a new level.
# HOW: The materia in its colour, its name, the text, a window. In the Japanese release the text is in small
# signs.
# Entry: the place, the materia's number. Exit: nothing.
.section .text.DrawMateriaLevelBoxLow, "ax", @progbits
.globl DrawMateriaLevelBoxLow
DrawMateriaLevelBoxLow:
    addiu $sp, $sp, -0x48
    sw $s1, 0x34($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x38($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x3C($sp)
    addu $s3, $a2, $zero
    addu $a0, $s3, $zero
    sw $ra, 0x40($sp)
    jal GetMateriaColour
     sw $s0, 0x30($sp)
    addiu $a0, $s1, 0x8
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $s0, $s2, 0x5
    sll $a1, $s0, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x20
    ori $v1, $zero, 0x10
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v1, 0x10($sp)
    sw $v1, 0x14($sp)
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x20
    ori $v0, $zero, 0x100
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    sh $v0, 0x24($sp)
    jal DrawModeAdd
     sh $v0, 0x26($sp)
    jal GetMateriaName
     addu $a0, $s3, $zero
    addiu $a0, $s1, 0x18
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $a0, $s1, 0x38
    addiu $a1, $s2, 0x12
    lui $a2, %hi(level_up_text)
    addiu $a2, $a2, %lo(level_up_text)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x6
    addiu $s0, $sp, 0x28
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    addu $a2, $s2, $zero
    ori $a3, $zero, 0x82
    ori $v0, $zero, 0x20
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    lw $ra, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine main 80021D5C DrawMateriaBornBoxLow
# WHAT IT DOES: Draws the box that says a mastered materia has made a new one.
# HOW: The new materia in its colour, its name, the text, a window. In the Japanese release the text lies in
# the program, not among the texts of the menus.
# Entry: the place. Exit: nothing.
.section .text.DrawMateriaBornBoxLow, "ax", @progbits
.globl DrawMateriaBornBoxLow
DrawMateriaBornBoxLow:
    addiu $sp, $sp, -0x40
    sw $s1, 0x34($sp)
    addu $s1, $a0, $zero
    lbu $a0, %gp_rel(new_materia_shown)($gp)
    sw $s2, 0x38($sp)
    addu $s2, $a1, $zero
    sw $ra, 0x3C($sp)
    jal GetMateriaColour
     sw $s0, 0x30($sp)
    addiu $a0, $s1, 0x8
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $s0, $s2, 0x5
    sll $a1, $s0, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x20
    ori $v1, $zero, 0x10
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v1, 0x10($sp)
    sw $v1, 0x14($sp)
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x20
    ori $v0, $zero, 0x100
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    sh $v0, 0x24($sp)
    jal DrawModeAdd
     sh $v0, 0x26($sp)
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x25
    jal GetKernelText
     ori $a2, $zero, 0x8
    addiu $a0, $s1, 0x20
    addiu $a1, $s2, 0x12
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lbu $a0, %gp_rel(new_materia_shown)($gp)
    jal GetMateriaName
     nop
    addiu $a0, $s1, 0x18
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $s0, $sp, 0x28
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    addu $a2, $s2, $zero
    ori $a3, $zero, 0x82
    ori $v0, $zero, 0x23
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    lw $ra, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine main 80021E70 DrawLimitLearnedBoxLow
# WHAT IT DOES: Draws the box that says a member has learned a limit break.
# HOW: The text, the name of the limit break, a window. In the Japanese release the text lies in the program,
# not among the texts of the menus.
# Entry: the place, the member, which of the character's limit breaks. Exit: nothing.
.section .text.DrawLimitLearnedBoxLow, "ax", @progbits
.globl DrawLimitLearnedBoxLow
DrawLimitLearnedBoxLow:
    addiu $sp, $sp, -0x40
    sw $s1, 0x2C($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x30($sp)
    addu $s2, $a1, $zero
    sw $s0, 0x28($sp)
    addu $s0, $a2, $zero
    sw $s3, 0x34($sp)
    addu $s3, $a3, $zero
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x24
    sw $ra, 0x38($sp)
    jal GetKernelText
     ori $a2, $zero, 0x8
    addiu $a0, $s1, 0x2F
    addiu $a1, $s2, 0x12
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    jal GetCharacterLimitAttack
     addu $a1, $s3, $zero
    ori $a0, $zero, 0x3
    addu $a1, $v0, $zero
    jal GetKernelText
     ori $a2, $zero, 0x8
    addiu $a0, $s1, 0x8
    addiu $a1, $s2, 0x5
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x6
    addiu $s0, $sp, 0x20
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    addu $a2, $s2, $zero
    ori $a3, $zero, 0x82
    ori $v0, $zero, 0x23
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine main 80021F58 RunExpScreenLow
# WHAT IT DOES: The screen with experience and AP. Shows what the battle gave, counts it over to the three
# members, and tells of new levels, grown and new materia and learned limit breaks.
# HOW: The windows slide in. The first button starts the counting, and the next one after its end leaves.
# Boxes with news stay for a while: a grown materia comes before a limit break, and each member shows one
# at a time. What was told is remembered by the next slot or limit break to look at. In the Japanese release
# the words for the level and for what is missing to the next one are in small signs.
# Entry: nothing. Exit: nothing.
.section .text.RunExpScreenLow, "ax", @progbits
.globl RunExpScreenLow
RunExpScreenLow:
    lbu $v0, %gp_rel(results_counting)($gp)
    addiu $sp, $sp, -0x68
    sw $ra, 0x64($sp)
    sw $fp, 0x60($sp)
    sw $s7, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    beq $v0, $zero, .L80021FA0
     sw $s0, 0x40($sp)
    lui $a0, %hi(menu_pad_pressed)
    lhu $a0, %lo(menu_pad_pressed)($a0)
    jal StepExpGauges
     nop
    sw $v0, 0x38($sp)
.L80021FA0:
    lui $a2, 0x6666
    lh $v0, %gp_rel(menu_slide)($gp)
    ori $a2, $a2, 0x6667
    sll $v1, $v0, 5
    mult $v1, $a2
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a1, $a0, 3
    mfhi $a3
    subu $a1, $a1, $v0
    sll $a1, $a1, 3
    mult $a1, $a2
    sll $a0, $a0, 2
    mfhi $t1
    subu $a0, $a0, $v0
    sll $a0, $a0, 4
    mult $a0, $a2
    sra $v1, $v1, 31
    sra $v0, $a3, 3
    subu $v0, $v0, $v1
    ori $v1, $zero, 0x20
    subu $s5, $v1, $v0
    sra $a1, $a1, 31
    ori $v1, $zero, 0xB8
    sra $v0, $t1, 3
    subu $v0, $v0, $a1
    subu $s3, $v1, $v0
    sra $a0, $a0, 31
    mfhi $a2
    sra $v0, $a2, 3
    subu $s4, $v0, $a0
    lbu $v0, %gp_rel(results_counting)($gp)
    nop
    beq $v0, $zero, .L800220B4
     ori $s7, $zero, 0x20
    lbu $v0, %gp_rel(new_materia_time)($gp)
    nop
    bne $v0, $zero, .L80022098
     nop
    lbu $v0, %gp_rel(new_materia_next)($gp)
    lbu $v1, %gp_rel(new_materia_count)($gp)
    nop
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L80022088
     nop
    jal SoundPlaySecondChannel
     ori $a0, $zero, 0x1E1
    lbu $v1, %gp_rel(new_materia_next)($gp)
    ori $v0, $zero, 0x96
    sb $v0, %gp_rel(new_materia_time)($gp)
    andi $v0, $v1, 0xFF
    lui $at, %hi(new_materia)
    addiu $at, $at, %lo(new_materia)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    sb $v1, %gp_rel(new_materia_next)($gp)
    sb $v0, %gp_rel(new_materia_shown)($gp)
.L80022088:
    lbu $v0, %gp_rel(new_materia_time)($gp)
    nop
    beq $v0, $zero, .L800220B4
     nop
.L80022098:
    ori $a0, $zero, 0x75
    jal DrawMateriaBornBoxLow
     addiu $a1, $s5, 0xC
    lbu $v0, %gp_rel(new_materia_time)($gp)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, %gp_rel(new_materia_time)($gp)
.L800220B4:
    addiu $a0, $s3, 0x9E
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $s2, $s7, 0x8
    addu $a1, $s2, $zero
    ori $a2, $zero, 0xF8
    ori $a3, $zero, 0x8
    ori $s0, $zero, 0x8
    ori $s1, $zero, 0x7
    sw $s0, 0x10($sp)
    sw $s0, 0x14($sp)
    sw $s1, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addiu $a0, $s3, 0x5F
    addu $a1, $s2, $zero
    ori $a3, $zero, 0x9
    addu $s6, $zero, $zero
    lui $a2, %hi(battle_exp)
    lw $a2, %lo(battle_exp)($a2)
    lui $fp, %hi(results_news_shown)
    addiu $fp, $fp, %lo(results_news_shown)
    jal DrawNumberLow
     sw $s1, 0x10($sp)
    addiu $a0, $s4, 0x9E
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $t0, $zero, 0x20
    addiu $s2, $t0, 0x8
    addu $a1, $s2, $zero
    ori $a2, $zero, 0xF8
    ori $a3, $zero, 0x8
    sw $s0, 0x10($sp)
    sw $s0, 0x14($sp)
    sw $s1, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addiu $a0, $s4, 0x5F
    addu $a1, $s2, $zero
    lui $a2, %hi(battle_ap)
    lw $a2, %lo(battle_ap)($a2)
    ori $a3, $zero, 0x9
    jal DrawNumberLow
     sw $s1, 0x10($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3C0
    ori $a3, $zero, 0x100
    ori $v0, $zero, 0x100
    sh $zero, 0x28($sp)
    sh $zero, 0x2A($sp)
    sh $v0, 0x2C($sp)
    jal GetTPage
     sh $v0, 0x2E($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    andi $a2, $v0, 0xFFFF
    jal DrawModeAdd
     addiu $a3, $sp, 0x28
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x10
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x10
    addiu $a1, $s5, 0xC
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x13
    jal GetKernelText
     ori $a2, $zero, 0x8
    addiu $a0, $s3, 0x20
    ori $a1, $s7, 0x6
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x14
    jal GetKernelText
     ori $a2, $zero, 0x8
    addiu $a0, $s4, 0x30
    ori $t0, $zero, 0x20
    ori $a1, $t0, 0x6
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $s0, $sp, 0x30
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $s5, $zero
    ori $a3, $zero, 0x16C
    ori $v0, $zero, 0x20
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s3, $zero
    addu $a2, $s7, $zero
    ori $a3, $zero, 0xB8
    ori $s1, $zero, 0x18
    jal SetMenuRect
     sw $s1, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s4, $zero
    ori $a2, $zero, 0x20
    ori $a3, $zero, 0xBC
    jal SetMenuRect
     sw $s1, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    sll $v0, $s6, 16
.L80022280:
    sra $a2, $v0, 16
    sll $v0, $a2, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 3
    lh $v1, %gp_rel(menu_slide)($gp)
    addiu $v0, $v0, 0x38
    mult $v0, $v1
    mflo $v0
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a2
    lbu $a0, 0x0($at)
    nop
    sll $a1, $a0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $a1
    lbu $s3, 0x0($at)
    sra $v0, $v0, 31
    mfhi $t0
    sra $v1, $t0, 3
    subu $s1, $v1, $v0
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L80022998
     addu $s7, $s1, $zero
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $s2, $v0, 2
    lui $at, %hi(D_8009D7ED)
    addiu $at, $at, %lo(D_8009D7ED)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    beq $v1, $zero, .L80022998
     sll $s0, $v0, 1
    lui $at, %hi(results_news_shown)
    addiu $at, $at, %lo(results_news_shown)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $v1, .L80022350
     nop
    jal SoundPlayInMenu
     ori $a0, $zero, 0x180
    ori $v0, $zero, 0x50
    lui $at, %hi(D_80069833)
    addiu $at, $at, %lo(D_80069833)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
.L80022350:
    lui $at, %hi(D_80069833)
    addiu $at, $at, %lo(D_80069833)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L80022398
     ori $a0, $zero, 0x24
    sll $a1, $s1, 16
    sra $a1, $a1, 16
    jal DrawLevelUpBoxLow
     addiu $a1, $a1, 0x1E
    lui $at, %hi(D_80069833)
    addiu $at, $at, %lo(D_80069833)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    addu $v1, $s0, $fp
    addiu $v0, $v0, -0x1
    sb $v0, 0x3($v1)
.L80022398:
    lui $at, %hi(D_8009D7ED)
    addiu $at, $at, %lo(D_8009D7ED)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(results_news_shown)
    addiu $at, $at, %lo(results_news_shown)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lbu $v0, %gp_rel(results_counting)($gp)
    nop
    beq $v0, $zero, .L80022598
     sll $v0, $s6, 16
    lui $at, %hi(D_80069832)
    addiu $at, $at, %lo(D_80069832)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800224B0
     sll $v0, $s6, 16
.L800223E8:
    sll $v0, $s6, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v0, $v1, $v0
    sll $s0, $v0, 1
    lui $at, %hi(D_80069831)
    addiu $at, $at, %lo(D_80069831)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    ori $v0, $zero, 0x10
    andi $a0, $a1, 0xFF
    beq $a0, $v0, .L800224B0
     sll $v0, $s6, 16
    lui $v0, %hi(raised_materia)
    addiu $v0, $v0, %lo(raised_materia)
    addu $s1, $v1, $v0
    lhu $v0, 0x0($s1)
    nop
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L8002244C
     addiu $v1, $a1, 0x1
    addu $v0, $s0, $fp
    j .L800223E8
     sb $v1, 0x1($v0)
.L8002244C:
    jal SoundPlaySecondChannel
     ori $a0, $zero, 0x1E1
    lui $at, %hi(D_80069831)
    addiu $at, $at, %lo(D_80069831)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x50
    lui $at, %hi(D_80069832)
    addiu $at, $at, %lo(D_80069832)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $v1
    lhu $v1, 0x0($s1)
    nor $v0, $zero, $v0
    and $v1, $v1, $v0
    sh $v1, 0x0($s1)
    lui $at, %hi(D_80069831)
    addiu $at, $at, %lo(D_80069831)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    addu $v1, $s0, $fp
    addiu $v0, $v0, 0x1
    sb $v0, 0x1($v1)
    sll $v0, $s6, 16
.L800224B0:
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $at, %hi(D_80069835)
    addiu $at, $at, %lo(D_80069835)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L80022598
     sll $v0, $s6, 16
    lui $at, %hi(D_80069832)
    addiu $at, $at, %lo(D_80069832)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800225C4
     sll $v0, $s6, 16
.L800224F8:
    sll $v0, $s6, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $s0, $v1, 1
    lui $at, %hi(D_80069834)
    addiu $at, $at, %lo(D_80069834)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    ori $v0, $zero, 0xA
    andi $a0, $a1, 0xFF
    beq $a0, $v0, .L80022594
     sll $v0, $v1, 2
    lui $at, %hi(D_8009D7EE)
    addiu $at, $at, %lo(D_8009D7EE)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L8002255C
     addiu $v1, $a1, 0x1
    addu $v0, $s0, $fp
    j .L800224F8
     sb $v1, 0x4($v0)
.L8002255C:
    jal SoundPlaySecondChannel
     ori $a0, $zero, 0x1E1
    lui $at, %hi(D_80069834)
    addiu $at, $at, %lo(D_80069834)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    ori $v1, $zero, 0x50
    lui $at, %hi(D_80069835)
    addiu $at, $at, %lo(D_80069835)
    addu $at, $at, $s0
    sb $v1, 0x0($at)
    addu $v1, $s0, $fp
    addiu $v0, $v0, 0x1
    sb $v0, 0x4($v1)
.L80022594:
    sll $v0, $s6, 16
.L80022598:
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $at, %hi(D_80069832)
    addiu $at, $at, %lo(D_80069832)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L8002264C
     sll $v0, $s6, 16
.L800225C4:
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $at, %hi(D_80069831)
    addiu $at, $at, %lo(D_80069831)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    sll $v0, $s3, 5
    addu $v0, $v0, $s3
    sll $v0, $v0, 2
    lui $a0, %hi(D_8009C774)
    addiu $a0, $a0, %lo(D_8009C774)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    addu $v1, $v1, $v0
    lbu $a2, 0x0($v1)
    ori $a0, $zero, 0x75
    sll $a1, $s7, 16
    sra $a1, $a1, 16
    jal DrawMateriaLevelBoxLow
     addiu $a1, $a1, 0x4
    sll $v1, $s6, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_80069832)
    addiu $at, $at, %lo(D_80069832)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    addu $v0, $v0, $fp
    addiu $v1, $v1, -0x1
    sb $v1, 0x2($v0)
.L8002264C:
    sll $v0, $s6, 16
    sra $s1, $v0, 16
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $s0, $v0, 1
    lui $at, %hi(D_80069835)
    addiu $at, $at, %lo(D_80069835)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800226C0
     ori $a0, $zero, 0x75
    sll $a1, $s7, 16
    sra $a1, $a1, 16
    addiu $a1, $a1, 0x4
    lui $at, %hi(D_80069834)
    addiu $at, $at, %lo(D_80069834)
    addu $at, $at, $s0
    lbu $a3, 0x0($at)
    addu $a2, $s1, $zero
    jal DrawLimitLearnedBoxLow
     addiu $a3, $a3, -0x1
    lui $at, %hi(D_80069835)
    addiu $at, $at, %lo(D_80069835)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    addu $v1, $s0, $fp
    addiu $v0, $v0, -0x1
    sb $v0, 0x5($v1)
.L800226C0:
    sll $v0, $s1, 4
    addu $v0, $v0, $s1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    nop
    beq $v1, $zero, .L8002271C
     ori $s2, $zero, 0x2
    lui $at, %hi(D_8009D85E)
    addiu $at, $at, %lo(D_8009D85E)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    bgez $v0, .L80022708
     nop
    addiu $v0, $v0, 0x3
.L80022708:
    sra $v0, $v0, 2
    slt $v0, $v1, $v0
    beq $v0, $zero, .L8002271C
     ori $s2, $zero, 0x7
    ori $s2, $zero, 0x6
.L8002271C:
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x2B
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x6B
    sll $s4, $s7, 16
    sra $s4, $s4, 16
    addiu $s0, $s4, 0x22
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     addu $a3, $s2, $zero
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x2C
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0xB8
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     addu $a3, $s2, $zero
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x9
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0xE2
    addiu $a1, $s4, 0x9
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     addu $a3, $s2, $zero
    ori $a0, $zero, 0x58
    addiu $a1, $s4, 0xB
    sll $a2, $s3, 5
    addu $a2, $a2, $s3
    sll $a2, $a2, 2
    lui $v0, %hi(D_8009C748)
    addiu $v0, $v0, %lo(D_8009C748)
    addu $a2, $a2, $v0
    jal DrawMenuTextLow
     addu $a3, $s2, $zero
    ori $a0, $zero, 0x119
    addiu $a1, $s4, 0x19
    ori $a3, $zero, 0x6
    sll $s3, $s6, 16
    sra $s3, $s3, 16
    sll $s1, $s3, 1
    addu $s1, $s1, $s3
    sll $s5, $s1, 2
    lui $at, %hi(D_8009D7EC)
    addiu $at, $at, %lo(D_8009D7EC)
    addu $at, $at, $s5
    lbu $a2, 0x0($at)
    ori $v0, $zero, 0x80
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x20
    sw $v0, 0x14($sp)
    jal DrawShadedBarLow
     sw $v0, 0x18($sp)
    ori $a0, $zero, 0x118
    addiu $a1, $s7, 0x18
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x88
    ori $a3, $zero, 0x8
    ori $v0, $zero, 0x40
    ori $t0, $zero, 0x8
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x7
    sw $t0, 0x14($sp)
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0x152
    addiu $a1, $s7, 0xC
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0xF8
    ori $a3, $zero, 0x8
    ori $t0, $zero, 0x8
    sw $t0, 0x10($sp)
    sw $t0, 0x14($sp)
    sw $s2, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0x152
    addiu $a1, $s7, 0x24
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0xF8
    ori $a3, $zero, 0x8
    ori $t0, $zero, 0x8
    sw $t0, 0x10($sp)
    sw $t0, 0x14($sp)
    sw $s2, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0x10B
    addiu $a1, $s4, 0xC
    lui $at, %hi(D_8009D7E8)
    addiu $at, $at, %lo(D_8009D7E8)
    addu $at, $at, $s5
    lw $a2, 0x0($at)
    ori $a3, $zero, 0xA
    jal DrawNumberLow
     sw $s2, 0x10($sp)
    ori $a0, $zero, 0x10B
    addiu $s0, $s4, 0x24
    addu $a1, $s0, $zero
    lui $at, %hi(experience_shown)
    addiu $at, $at, %lo(experience_shown)
    addu $at, $at, $s5
    lw $a2, 0x0($at)
    ori $a3, $zero, 0xA
    jal DrawNumberLow
     sw $s2, 0x10($sp)
    ori $a0, $zero, 0x91
    addu $a1, $s0, $zero
    lui $at, %hi(D_8009D7ED)
    addiu $at, $at, %lo(D_8009D7ED)
    addu $at, $at, $s5
    lbu $a2, 0x0($at)
    ori $a3, $zero, 0x2
    jal DrawNumberLow
     sw $s2, 0x10($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    addiu $a3, $sp, 0x28
    ori $t0, $zero, 0x100
    sh $t0, 0x2C($sp)
    sh $zero, 0x28($sp)
    sh $zero, 0x2A($sp)
    jal DrawModeAdd
     sh $t0, 0x2E($sp)
    ori $a0, $zero, 0x16
    addiu $a1, $s4, 0x4
    ori $a2, $zero, 0x30
    ori $a3, $zero, 0x30
    sll $s1, $s1, 4
    addiu $s1, $s1, 0x38
    ori $v0, $zero, 0x30
    addiu $s3, $s3, 0xD
    sw $zero, 0x10($sp)
    sw $s1, 0x14($sp)
    sw $v0, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $s3, 0x20($sp)
    jal DrawPartyPortraitLow
     sw $zero, 0x24($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x28
    ori $t0, $zero, 0x100
    sh $t0, 0x2C($sp)
    sh $zero, 0x28($sp)
    sh $zero, 0x2A($sp)
    jal DrawModeAdd
     sh $t0, 0x2E($sp)
.L80022998:
    ori $v0, $zero, 0x38
    sw $v0, 0x10($sp)
    addiu $s0, $sp, 0x30
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    sll $a2, $s7, 16
    sra $a2, $a2, 16
    jal SetMenuRect
     ori $a3, $zero, 0x16C
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addiu $v0, $s6, 0x1
    addu $s6, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L80022280
     sll $v0, $s6, 16
    lh $v1, %gp_rel(menu_slide)($gp)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L80022A4C
     nop
    lbu $v0, %gp_rel(results_counting)($gp)
    nop
    beq $v0, $zero, .L80022A4C
     nop
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    beq $v0, $zero, .L80022A4C
     nop
    lw $t0, 0x38($sp)
    nop
    bne $t0, $zero, .L80022A4C
     ori $v0, $zero, 0x1
    sb $v0, %gp_rel(results_exp_left)($gp)
    addiu $v0, $zero, -0x6
    sh $v0, %gp_rel(results_shade_speed)($gp)
    ori $v0, $zero, 0x1
    sh $v0, %gp_rel(results_state)($gp)
    lhu $v0, %gp_rel(menu_slide_speed)($gp)
    ori $v1, $zero, 0xFF
    sh $v1, %gp_rel(results_shade)($gp)
    subu $v0, $zero, $v0
    sh $v0, %gp_rel(menu_slide_speed)($gp)
.L80022A4C:
    lhu $v0, %gp_rel(menu_slide)($gp)
    lhu $v1, %gp_rel(menu_slide_speed)($gp)
    lh $a0, %gp_rel(results_state)($gp)
    addu $v0, $v0, $v1
    sh $v0, %gp_rel(menu_slide)($gp)
    bne $a0, $zero, .L80022AD4
     sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L80022AD4
     ori $v0, $zero, 0x14
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    sh $v0, %gp_rel(menu_slide)($gp)
    beq $v1, $zero, .L80022AD4
     ori $v0, $zero, 0x1
    sb $v0, %gp_rel(results_counting)($gp)
    addu $s6, $zero, $zero
    sll $v1, $s6, 16
.L80022A98:
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_8009D80C)
    addiu $at, $at, %lo(D_8009D80C)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $s6, 0x1
    addu $s6, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L80022A98
     sll $v1, $s6, 16
.L80022AD4:
    lh $v0, %gp_rel(menu_slide)($gp)
    nop
    slti $v0, $v0, 0x65
    bne $v0, $zero, .L80022AEC
     ori $v0, $zero, 0x64
    sh $v0, %gp_rel(menu_slide)($gp)
.L80022AEC:
    lbu $v0, %gp_rel(results_counting)($gp)
    nop
    beq $v0, $zero, .L80022B28
     nop
    lw $t0, 0x38($sp)
    nop
    beq $t0, $zero, .L80022B28
     nop
    lbu $v0, %gp_rel(results_picture_count)($gp)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L80022B28
     nop
    jal SoundPlayFirstChannel
     ori $a0, $zero, 0x2D
.L80022B28:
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

# @routine main 80022B5C RunBattleResults
# WHAT IT DOES: Draws one picture of the screens after a battle and goes on to the next step.
# HOW: Runs at each blank, but does nothing while the chip still draws. Shows the picture that is ready and
# draws the list made last time. The very first time there is no list; then the palettes of the portraits
# are loaded. The last picture hands the items over and goes back.
# Entry: nothing. Exit: results_done is 255 at the end.
.section .text.RunBattleResults, "ax", @progbits
.globl RunBattleResults
RunBattleResults:
    addiu $sp, $sp, -0x20
    ori $a0, $zero, 0x1
    sw $ra, 0x1C($sp)
    jal DrawSync
     sw $s0, 0x18($sp)
    bne $v0, $zero, .L80022DD0
     nop
    lw $v0, %gp_rel(menu_picture)($gp)
    nop
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(menu_display_envs)
    addiu $v0, $v0, %lo(menu_display_envs)
    jal PutDispEnv
     addu $a0, $a0, $v0
    lw $v0, %gp_rel(menu_picture)($gp)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    jal PutDrawEnv
     addu $a0, $a0, $v0
    lh $v0, %gp_rel(results_first_picture_done)($gp)
    nop
    bne $v0, $zero, .L80022BFC
     ori $v0, $zero, 0x1
    sh $v0, %gp_rel(results_first_picture_done)($gp)
    jal ResetGraph
     ori $a0, $zero, 0x1
    lui $a0, %hi(party_palettes)
    addiu $a0, $a0, %lo(party_palettes)
    jal PartyPalettesLoad
     nop
    j .L80022C08
     nop
.L80022BFC:
    lw $a0, %gp_rel(menu_picture_draw_list)($gp)
    jal DrawOTag
     nop
.L80022C08:
    lw $v0, %gp_rel(menu_picture)($gp)
    lh $v1, %gp_rel(results_state)($gp)
    xori $v0, $v0, 0x1
    sw $v0, %gp_rel(menu_picture)($gp)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L80022C38
     ori $v0, $zero, 0xFF
    sb $v0, %gp_rel(results_done)($gp)
    jal TakeResultItems
     nop
    lui $at, %hi(blank_picture)
    sh $zero, %lo(blank_picture)($at)
.L80022C38:
    jal PadUpdateMenus
     nop
    lw $v0, %gp_rel(menu_picture)($gp)
    nop
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 4
    lui $v0, %hi(results_draw_lists)
    addiu $v0, $v0, %lo(results_draw_lists)
    addu $a0, $a0, $v0
    sw $a0, %gp_rel(menu_picture_draw_list)($gp)
    jal ClearOTag
     ori $a1, $zero, 0x14
    lw $v0, %gp_rel(menu_picture)($gp)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 10
    lui $v0, %hi(window_packet_buffers)
    addiu $v0, $v0, %lo(window_packet_buffers)
    jal PacketPlaceSet
     addu $a0, $a0, $v0
    lw $a0, %gp_rel(menu_picture_draw_list)($gp)
    jal DrawListSet
     nop
    lh $v1, %gp_rel(results_state)($gp)
    nop
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L80022DC0
     sll $v0, $v1, 2
    lui $at, %hi(D_8001032C)
    addiu $at, $at, %lo(D_8001032C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L80022CD4:
    jal RunExpScreenLow
     nop
    j .L80022DC0
     nop
.L80022CE4:
    jal RunExpScreenLow
     nop
.L80022CEC:
    jal RunSpoilsScreenLow
     nop
    j .L80022DC0
     nop
.L80022CFC:
    lw $a0, %gp_rel(menu_picture)($gp)
    lui $s0, %hi(shade_tiles)
    addiu $s0, $s0, %lo(shade_tiles)
    sll $a0, $a0, 4
    jal SetTile
     addu $a0, $a0, $s0
    lw $a0, %gp_rel(menu_picture)($gp)
    ori $a1, $zero, 0x1
    sll $a0, $a0, 4
    jal SetSemiTrans
     addu $a0, $a0, $s0
    ori $v1, $zero, 0x180
    lw $v0, %gp_rel(menu_picture)($gp)
    lhu $a0, %gp_rel(results_shade)($gp)
    sll $v0, $v0, 4
    addu $v0, $v0, $s0
    sh $v1, 0xC($v0)
    sb $a0, 0x4($v0)
    lw $v1, %gp_rel(menu_picture)($gp)
    ori $a0, $zero, 0xE0
    sh $zero, 0x8($v0)
    sh $zero, 0xA($v0)
    sh $a0, 0xE($v0)
    lhu $v0, %gp_rel(results_shade)($gp)
    sll $v1, $v1, 4
    addu $v1, $v1, $s0
    sb $v0, 0x5($v1)
    lw $v0, %gp_rel(menu_picture)($gp)
    lhu $v1, %gp_rel(results_shade)($gp)
    sll $v0, $v0, 4
    addu $v0, $v0, $s0
    sb $v1, 0x6($v0)
    lw $a1, %gp_rel(menu_picture)($gp)
    lw $a0, %gp_rel(menu_picture_draw_list)($gp)
    sll $a1, $a1, 4
    jal AddPrim
     addu $a1, $a1, $s0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $v0, $zero, 0x100
    ori $a2, $zero, 0x5F
    addiu $a3, $sp, 0x10
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $v0, 0x14($sp)
    jal DrawModeAdd
     sh $v0, 0x16($sp)
    ori $v0, $zero, 0x5
    sh $v0, %gp_rel(results_state)($gp)
.L80022DC0:
    lbu $v0, %gp_rel(results_picture_count)($gp)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, %gp_rel(results_picture_count)($gp)
.L80022DD0:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table main 8001032C D_8001032C
.section .rodata.D_8001032C, "a", @progbits
.globl D_8001032C
D_8001032C:
    .word .L80022CD4
    .word .L80022CE4
    .word .L80022CEC
    .word .L80022CEC
    .word .L80022CFC

# @routine main 80022DE4 InitBattleResults
# WHAT IT DOES: Sets the start values of the screens after a battle.
# HOW: Nothing was told of any member yet, the windows are outside, and the two pictures are set up. With
# items the cursor starts at the row that takes all, without at the row that leaves.
# Entry: nothing. Exit: nothing.
.section .text.InitBattleResults, "ax", @progbits
.globl InitBattleResults
InitBattleResults:
    addiu $sp, $sp, -0x20
    ori $v0, $zero, 0x1
    sw $ra, 0x18($sp)
    sh $zero, %gp_rel(results_first_picture_done)($gp)
    lui $at, %hi(menu_draw_flag)
    sb $v0, %lo(menu_draw_flag)($at)
    jal StepExpGauges
     addu $a0, $zero, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $v1, $zero, $zero
    sb $zero, %gp_rel(new_materia_next)($gp)
    sb $zero, %gp_rel(new_materia_time)($gp)
.L80022E18:
    lui $at, %hi(D_8009D7ED)
    addiu $at, $at, %lo(D_8009D7ED)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    addiu $a1, $a1, 0xC
    addiu $a0, $a0, 0x1
    lui $at, %hi(D_80069831)
    addiu $at, $at, %lo(D_80069831)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_80069832)
    addiu $at, $at, %lo(D_80069832)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_80069833)
    addiu $at, $at, %lo(D_80069833)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_80069834)
    addiu $at, $at, %lo(D_80069834)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_80069835)
    addiu $at, $at, %lo(D_80069835)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(results_news_shown)
    addiu $at, $at, %lo(results_news_shown)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L80022E18
     addiu $v1, $v1, 0x6
    lui $a0, %hi(menu_draw_envs)
    addiu $a0, $a0, %lo(menu_draw_envs)
    ori $v0, $zero, 0x64
    sh $v0, %gp_rel(menu_slide)($gp)
    addiu $v0, $zero, -0x3
    lui $a1, %hi(menu_display_envs)
    addiu $a1, $a1, %lo(menu_display_envs)
    sw $zero, %gp_rel(menu_picture)($gp)
    sh $zero, %gp_rel(results_state)($gp)
    sb $zero, %gp_rel(results_counting)($gp)
    sb $zero, %gp_rel(results_done)($gp)
    sh $v0, %gp_rel(menu_slide_speed)($gp)
    jal MenuPicturesSetUp
     nop
    addu $a0, $zero, $zero
    addiu $a3, $zero, -0x1
    ori $a2, $zero, 0x1
    lw $v1, %gp_rel(menu_picture)($gp)
    addu $a1, $zero, $zero
    sw $zero, %gp_rel(items_were_won)($gp)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $v1, %hi(results_draw_lists)
    addiu $v1, $v1, %lo(results_draw_lists)
    addu $v0, $v0, $v1
    sw $v0, %gp_rel(menu_picture_draw_list)($gp)
.L80022F08:
    lui $at, %hi(items_won)
    addiu $at, $at, %lo(items_won)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    beq $v0, $a3, .L80022F28
     nop
    sw $a2, %gp_rel(items_were_won)($gp)
.L80022F28:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x4
    bne $v0, $zero, .L80022F08
     addiu $a1, $a1, 0x6
    ori $a1, $zero, 0x1
    ori $v0, $zero, 0x6
    lui $at, %hi(D_800697F9)
    sb $v0, %lo(D_800697F9)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800697F0)
    sh $v0, %lo(D_800697F0)($at)
    lw $v0, %gp_rel(items_were_won)($gp)
    ori $v1, $zero, 0x6
    lui $at, %hi(D_800697F6)
    sb $zero, %lo(D_800697F6)($at)
    lui $at, %hi(results_cursor)
    sh $zero, %lo(results_cursor)($at)
    lui $at, %hi(D_800697EE)
    sh $zero, %lo(D_800697EE)($at)
    lui $at, %hi(D_800697F8)
    sb $a1, %lo(D_800697F8)($at)
    lui $at, %hi(D_800697F2)
    sh $v1, %lo(D_800697F2)($at)
    lui $at, %hi(D_800697FC)
    sb $zero, %lo(D_800697FC)($at)
    lui $at, %hi(D_800697FD)
    sb $a1, %lo(D_800697FD)($at)
    lui $at, %hi(D_800697FA)
    sb $zero, %lo(D_800697FA)($at)
    lui $at, %hi(D_800697FB)
    sb $zero, %lo(D_800697FB)($at)
    lui $at, %hi(D_800697F4)
    sh $zero, %lo(D_800697F4)($at)
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    andi $v0, $v0, 0x5
    lui $at, %hi(D_800697F7)
    sb $v0, %lo(D_800697F7)($at)
    jal SetDispMask
     ori $a0, $zero, 0x1
    jal VSync
     ori $a0, $zero, 0x28
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80022FE0 TakeResultItems
# WHAT IT DOES: Ends the screens after a battle.
# HOW: Puts the taken items into the stock and shows the picture that is ready.
# Entry: nothing. Exit: nothing.
.section .text.TakeResultItems, "ax", @progbits
.globl TakeResultItems
TakeResultItems:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal TakeBattleItems
     nop
    lw $v0, %gp_rel(menu_picture)($gp)
    nop
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(menu_display_envs)
    addiu $v0, $v0, %lo(menu_display_envs)
    jal PutDispEnv
     addu $a0, $a0, $v0
    lw $v0, %gp_rel(menu_picture)($gp)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    jal PutDrawEnv
     addu $a0, $a0, $v0
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
