# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine formmenu 801D01D8 FadeTileStep
# WHAT IT DOES: Fades the whole picture by one step.
# HOW: A half clear grey tile lies over it. The grey starts at 255 and stays between 0 and 255.
# Entry: how much the grey changes. Exit: the grey now.
.section .text.FadeTileStep, "ax", @progbits
.globl FadeTileStep
FadeTileStep:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x3
    sw $s0, 0x18($sp)
    lui $s0, %hi(next_packet)
    addiu $s0, $s0, %lo(next_packet)
    sw $ra, 0x20($sp)
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x60
    sb $v0, 0x7($v1)
    lw $a0, 0x0($s0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $zero, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $zero, 0xA($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x180
    sh $v0, 0xC($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0xE8
    sh $v0, 0xE($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(fade_grey)
    lw $v0, %lo(fade_grey)($v0)
    nop
    sb $v0, 0x4($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(fade_grey)
    lw $v0, %lo(fade_grey)($v0)
    nop
    sb $v0, 0x5($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(fade_grey)
    lw $v0, %lo(fade_grey)($v0)
    nop
    sb $v0, 0x6($v1)
    lw $a1, 0x0($s0)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0x10
    jal AddPrim
     sw $v0, 0x0($s0)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $v0, $zero, 0xFF
    ori $a2, $zero, 0x5F
    addiu $a3, $sp, 0x10
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $v0, 0x14($sp)
    jal DrawModeAdd
     sh $v0, 0x16($sp)
    lui $v0, %hi(fade_grey)
    lw $v0, %lo(fade_grey)($v0)
    nop
    addu $v0, $v0, $s1
    lui $at, %hi(fade_grey)
    sw $v0, %lo(fade_grey)($at)
    bgez $v0, .L801D0310
     nop
    lui $at, %hi(fade_grey)
    sw $zero, %lo(fade_grey)($at)
.L801D0310:
    lui $v0, %hi(fade_grey)
    lw $v0, %lo(fade_grey)($v0)
    nop
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L801D0330
     ori $v0, $zero, 0xFF
    lui $at, %hi(fade_grey)
    sw $v0, %lo(fade_grey)($at)
.L801D0330:
    lui $v0, %hi(fade_grey)
    lw $v0, %lo(fade_grey)($v0)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine formmenu 801D0560 DrawPhsEquipmentLow
# WHAT IT DOES: Draws the names of the weapon, the armor and the accessory of the character that is
#               looked at, and the materia in them.
# HOW: Without an accessory its line stays empty.
# Entry: the place. Exit: nothing.
.section .text.DrawPhsEquipmentLow, "ax", @progbits
.globl DrawPhsEquipmentLow
DrawPhsEquipmentLow:
    addiu $sp, $sp, -0x28
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    lui $v1, %hi(phs_looked_at)
    lw $v1, %lo(phs_looked_at)($v1)
    lui $a0, %hi(character_records)
    addiu $a0, $a0, %lo(character_records)
    sw $ra, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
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
    beq $a0, $v0, .L801D0618
     addiu $s1, $s4, 0x10
    jal GetItemName
     addiu $a0, $a0, 0x120
    addu $a0, $s0, $zero
    addiu $a1, $s2, 0x40
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addiu $s1, $s4, 0x10
.L801D0618:
    addu $a0, $s1, $zero
    addiu $a1, $s2, 0x3
    lui $s0, %hi(phs_equipment_words)
    addiu $s0, $s0, %lo(phs_equipment_words)
    addu $a2, $s0, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addu $a0, $s1, $zero
    addiu $a1, $s2, 0x23
    addiu $a2, $s0, 0xF
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    addu $a0, $s4, $zero
    addiu $a1, $s2, 0x43
    addiu $a2, $s0, 0x1E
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
    jal DrawPhsMateriaSlotsLow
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
    jal DrawPhsMateriaSlotsLow
     addu $a2, $a2, $v0
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine formmenu 801D06E4 DrawPhsExperienceLow
# WHAT IT DOES: Draws the experience of the character that is looked at, what is missing to the next
#               level, and the gauge between the two.
# HOW: The words are set so that they end at one place. In the Japanese release they have fixed places.
# Entry: the number of the picture, not used. Exit: nothing.
.section .text.DrawPhsExperienceLow, "ax", @progbits
.globl DrawPhsExperienceLow
DrawPhsExperienceLow:
    addiu $sp, $sp, -0x38
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x9
    sw $s0, 0x28($sp)
    lui $s0, %hi(phs_looked_at)
    lw $s0, %lo(phs_looked_at)($s0)
    ori $a2, $zero, 0x8
    sw $ra, 0x34($sp)
    sw $s2, 0x30($sp)
    jal GetKernelText
     sw $s1, 0x2C($sp)
    ori $a0, $zero, 0xDD
    ori $a1, $zero, 0x5C
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x111
    ori $a1, $zero, 0x6C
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
    ori $a0, $zero, 0x110
    ori $a1, $zero, 0x6B
    ori $a2, $zero, 0x88
    ori $a3, $zero, 0x8
    ori $v0, $zero, 0x40
    ori $s0, $zero, 0x8
    ori $s2, $zero, 0x7
    sw $v0, 0x10($sp)
    sw $s0, 0x14($sp)
    sw $s2, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0x15A
    ori $a1, $zero, 0x5E
    ori $a2, $zero, 0xF8
    ori $a3, $zero, 0x8
    sw $s0, 0x10($sp)
    sw $s0, 0x14($sp)
    sw $s2, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0x15A
    ori $a1, $zero, 0x77
    ori $a2, $zero, 0xF8
    ori $a3, $zero, 0x8
    sw $s0, 0x10($sp)
    sw $s0, 0x14($sp)
    sw $s2, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $a0, $zero, 0x114
    ori $a1, $zero, 0x5E
    lui $at, %hi(D_8009BDC4)
    addiu $at, $at, %lo(D_8009BDC4)
    addu $at, $at, $s1
    lw $a2, 0x0($at)
    ori $a3, $zero, 0xA
    jal DrawNumberLow
     sw $s2, 0x10($sp)
    ori $a0, $zero, 0x114
    ori $a1, $zero, 0x77
    lui $at, %hi(D_8009BE08)
    addiu $at, $at, %lo(D_8009BE08)
    addu $at, $at, $s1
    lw $a2, 0x0($at)
    ori $a3, $zero, 0xA
    jal DrawNumberLow
     sw $s2, 0x10($sp)
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x2C
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0xB4
    ori $a1, $zero, 0x77
    addu $a2, $v0, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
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
    lw $ra, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine formmenu 801D088C PickPhsFirst
# WHAT IT DOES: Picks up the character under the cursor.
# HOW: Who must stay where he is cannot be picked up; then only the sound for a mistake is played.
# Entry: nothing. Exit: phs_first_place the place that was picked, phs_holding is set.
.section .text.PickPhsFirst, "ax", @progbits
.globl PickPhsFirst
PickPhsFirst:
    lui $v1, %hi(phs_step)
    lw $v1, %lo(phs_step)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(phs_first_step)
    sw $v1, %lo(phs_first_step)($at)
    beq $v1, $zero, .L801D08BC
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D0918
     nop
    j .L801D0990
     nop
.L801D08BC:
    lui $a1, %hi(D_8009CDD8)
    addiu $a1, $a1, %lo(D_8009CDD8)
    lui $v1, %hi(D_801D2003)
    lb $v1, %lo(D_801D2003)($v1)
    lhu $v0, 0x0($a1)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801D0960
     addiu $v0, $a1, -0xBAC
    addu $v0, $v1, $v0
    lui $at, %hi(phs_first)
    sb $a0, %lo(phs_first)($at)
    lui $at, %hi(phs_first_place)
    sw $v0, %lo(phs_first_place)($at)
    lui $at, %hi(phs_first_row)
    sw $v1, %lo(phs_first_row)($at)
    j .L801D0994
     ori $v0, $zero, 0x1
.L801D0918:
    lui $v0, %hi(phs_reserve)
    addiu $v0, $v0, %lo(phs_reserve)
    lui $a1, %hi(D_801D2015)
    lb $a1, %lo(D_801D2015)($a1)
    lui $a2, %hi(D_801D2014)
    lb $a2, %lo(D_801D2014)($a2)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    addu $v1, $v1, $a2
    addu $v1, $v1, $v0
    lui $v0, %hi(D_8009CDD8)
    lhu $v0, %lo(D_8009CDD8)($v0)
    lbu $a0, 0x0($v1)
    nop
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D0970
     nop
.L801D0960:
    jal PlayPhsMenuSound
     ori $a0, $zero, 0x3
    j .L801D099C
     nop
.L801D0970:
    lui $at, %hi(phs_first)
    sb $a0, %lo(phs_first)($at)
    lui $at, %hi(phs_first_place)
    sw $v1, %lo(phs_first_place)($at)
    lui $at, %hi(phs_first_column)
    sw $a2, %lo(phs_first_column)($at)
    lui $at, %hi(phs_first_row)
    sw $a1, %lo(phs_first_row)($at)
.L801D0990:
    ori $v0, $zero, 0x1
.L801D0994:
    lui $at, %hi(phs_holding)
    sw $v0, %lo(phs_holding)($at)
.L801D099C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine formmenu 801D09AC PickPhsSecond
# WHAT IT DOES: Changes the character that was picked up with the one under the cursor.
# HOW: If it is the same one, his equipment is shown instead. Then the values of the party are worked
#      out again.
# Entry: phs_first_place the first place. Exit: phs_second_place the second one, phs_holding is cleared.
.section .text.PickPhsSecond, "ax", @progbits
.globl PickPhsSecond
PickPhsSecond:
    lui $v1, %hi(phs_step)
    lw $v1, %lo(phs_step)($v1)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $v1, $zero, .L801D09DC
     sw $s0, 0x10($sp)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D0A30
     nop
    j .L801D0A98
     nop
.L801D09DC:
    lui $a1, %hi(D_8009CDD8)
    addiu $a1, $a1, %lo(D_8009CDD8)
    lui $a0, %hi(D_801D2003)
    lb $a0, %lo(D_801D2003)($a0)
    lhu $v0, 0x0($a1)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801D0A78
     addiu $v0, $a1, -0xBAC
    addu $v0, $a0, $v0
    lui $at, %hi(phs_second)
    sb $v1, %lo(phs_second)($at)
    lui $at, %hi(phs_second_place)
    sw $v0, %lo(phs_second_place)($at)
    j .L801D0A98
     nop
.L801D0A30:
    lui $a1, %hi(phs_reserve)
    addiu $a1, $a1, %lo(phs_reserve)
    lui $a0, %hi(D_801D2015)
    lb $a0, %lo(D_801D2015)($a0)
    lui $v1, %hi(D_801D2014)
    lb $v1, %lo(D_801D2014)($v1)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    addu $a0, $v0, $a1
    lui $v0, %hi(D_8009CDD8)
    lhu $v0, %lo(D_8009CDD8)($v0)
    lbu $v1, 0x0($a0)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D0A88
     nop
.L801D0A78:
    jal PlayPhsMenuSound
     ori $a0, $zero, 0x3
    j .L801D0B60
     nop
.L801D0A88:
    lui $at, %hi(phs_second)
    sb $v1, %lo(phs_second)($at)
    lui $at, %hi(phs_second_place)
    sw $a0, %lo(phs_second_place)($at)
.L801D0A98:
    lui $v0, %hi(phs_first_place)
    lw $v0, %lo(phs_first_place)($v0)
    lui $a0, %hi(phs_second_place)
    lw $a0, %lo(phs_second_place)($a0)
    lui $at, %hi(phs_holding)
    sw $zero, %lo(phs_holding)($at)
    lbu $v1, 0x0($v0)
    lbu $v0, 0x0($a0)
    nop
    bne $v1, $v0, .L801D0AF4
     ori $v0, $zero, 0xFF
    beq $v1, $v0, .L801D0AF4
     ori $v1, $zero, 0x2
    lui $v0, %hi(phs_step)
    lw $v0, %lo(phs_step)($v0)
    lui $at, %hi(phs_step)
    sw $v1, %lo(phs_step)($at)
    lui $at, %hi(phs_step_before)
    sw $v0, %lo(phs_step_before)($at)
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(phs_looked_at)
    sw $v0, %lo(phs_looked_at)($at)
.L801D0AF4:
    lui $v1, %hi(phs_first_place)
    lw $v1, %lo(phs_first_place)($v1)
    lui $v0, %hi(phs_second_place)
    lw $v0, %lo(phs_second_place)($v0)
    lbu $a0, 0x0($v1)
    lbu $v0, 0x0($v0)
    addu $s0, $zero, $zero
    sb $v0, 0x0($v1)
    lui $v0, %hi(phs_second_place)
    lw $v0, %lo(phs_second_place)($v0)
    ori $s1, $zero, 0xFF
    sb $a0, 0x0($v0)
.L801D0B24:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s1, .L801D0B50
     nop
    jal ComputeMemberStats
     addu $a0, $s0, $zero
    jal UpdateCharacterStats
     andi $a0, $s0, 0xFF
.L801D0B50:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D0B24
     nop
.L801D0B60:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine formmenu 801D0B78 PickPhsCharacter
# WHAT IT DOES: Does what circle asks for: the first time it picks up, the second time it changes over.
# HOW: phs_holding says whether somebody is picked up.
# Entry: nothing. Exit: nothing.
.section .text.PickPhsCharacter, "ax", @progbits
.globl PickPhsCharacter
PickPhsCharacter:
    lui $v1, %hi(phs_holding)
    lw $v1, %lo(phs_holding)($v1)
    addiu $sp, $sp, -0x18
    beq $v1, $zero, .L801D0BA0
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D0BB0
     nop
    j .L801D0BB8
     nop
.L801D0BA0:
    jal PickPhsFirst
     nop
    j .L801D0BB8
     nop
.L801D0BB0:
    jal PickPhsSecond
     nop
.L801D0BB8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine formmenu 801D0BC8 OpenPhsScreen
# WHAT IT DOES: Opens the screen.
# HOW: Each of the nine characters stands in the party's first place once, so that his values are
#      worked out. The pictures in video memory that the portraits will cover are kept aside. Who is
#      there but not in the party goes into the list of the others.
# Entry: 1 when the field opened the screen alone. Exit: nothing.
.section .text.OpenPhsScreen, "ax", @progbits
.globl OpenPhsScreen
OpenPhsScreen:
    addiu $sp, $sp, -0x50
    sw $s2, 0x48($sp)
    lui $s2, %hi(party_members)
    lbu $s2, %lo(party_members)($s2)
    sw $s1, 0x44($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x40($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x4C($sp)
.L801D0BEC:
    lui $at, %hi(party_members)
    sb $s0, %lo(party_members)($at)
    jal ComputeMemberStats
     addu $a0, $zero, $zero
    jal UpdateCharacterStats
     addu $a0, $zero, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x9
    bne $v0, $zero, .L801D0BEC
     nop
    lui $at, %hi(party_members)
    sb $s2, %lo(party_members)($at)
    jal ComputeMemberStats
     addu $a0, $zero, $zero
    jal UpdateCharacterStats
     addu $a0, $zero, $zero
    lui $at, %hi(phs_alone)
    sw $s1, %lo(phs_alone)($at)
    lui $at, %hi(phs_holding)
    sw $zero, %lo(phs_holding)($at)
    beq $s1, $zero, .L801D0C54
     nop
    lui $a0, %hi(phs_kept_party_palettes)
    addiu $a0, $a0, %lo(phs_kept_party_palettes)
    jal PartyPalettesStore
     nop
.L801D0C54:
    jal DrawSync
     addu $a0, $zero, $zero
    lui $a0, %hi(phs_kept_pictures)
    addiu $a0, $a0, %lo(phs_kept_pictures)
    jal MenuPictureAreaStore
     ori $s1, $zero, 0x3
    jal DrawSync
     addu $a0, $zero, $zero
    lui $a0, %hi(phs_kept_palettes)
    addiu $a0, $a0, %lo(phs_kept_palettes)
    jal AllPalettesStore
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    jal PortraitsLoadAll
     nop
    lui $s0, %hi(phs_cursors)
    addiu $s0, $s0, %lo(phs_cursors)
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x1
    sw $s1, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $s1, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $v0, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addiu $a0, $s0, 0x12
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x3
    sw $s1, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $s1, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    ori $v1, $zero, 0xFF
    ori $s0, $zero, 0x8
    lui $v0, %hi(D_801D3318)
    addiu $v0, $v0, %lo(D_801D3318)
    lui $at, %hi(phs_step)
    sw $zero, %lo(phs_step)($at)
.L801D0D30:
    sb $v1, 0x0($v0)
    addiu $s0, $s0, -0x1
    bgez $s0, .L801D0D30
     addiu $v0, $v0, -0x1
    addu $s0, $zero, $zero
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
    lui $v1, %hi(phs_reserve)
    addiu $v1, $v1, %lo(phs_reserve)
.L801D0D54:
    lbu $v0, 0x0($a0)
    nop
    beq $v0, $s0, .L801D0DA4
     nop
    lbu $v0, 0x1($a0)
    nop
    beq $v0, $s0, .L801D0DA4
     nop
    lbu $v0, 0x2($a0)
    nop
    beq $v0, $s0, .L801D0DA4
     nop
    lhu $v0, 0xBAE($a0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D0DA4
     nop
    sb $s0, 0x0($v1)
    addiu $v1, $v1, 0x1
.L801D0DA4:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x9
    bne $v0, $zero, .L801D0D54
     nop
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine formmenu 801D0DD0 IsPhsPartyComplete
# WHAT IT DOES: Tells whether the party has as many members as it must have.
# HOW: Three, or what the field asked for when the screen stands alone.
# Entry: nothing. Exit: 1 if so, else 0.
.section .text.IsPhsPartyComplete, "ax", @progbits
.globl IsPhsPartyComplete
IsPhsPartyComplete:
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0xFF
.L801D0DDC:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a1, .L801D0DFC
     nop
    addiu $a0, $a0, 0x1
.L801D0DFC:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L801D0DDC
     nop
    lui $v0, %hi(phs_alone)
    lw $v0, %lo(phs_alone)($v0)
    nop
    beq $v0, $zero, .L801D0E28
     ori $v0, $zero, 0x3
    lui $v0, %hi(phs_party_size)
    lw $v0, %lo(phs_party_size)($v0)
.L801D0E28:
    nop
    bne $a0, $v0, .L801D0E38
     addu $v0, $zero, $zero
    ori $v0, $zero, 0x1
.L801D0E38:
    jr $ra
     nop

# @routine formmenu 801D0E40 StepPhsScreen
# WHAT IT DOES: One picture of the screen: does what the buttons ask and draws all of it.
# HOW: Alone it fades in and out by itself, and start or cross leaves it. As a part of the main menu only
#      cross leaves it. The party must be complete then. What is drawn first lies on top.
# Entry: the number of the picture; what waits blinks with it. Exit: nothing.
.section .text.StepPhsScreen, "ax", @progbits
.globl StepPhsScreen
StepPhsScreen:
    lui $v0, %hi(phs_alone)
    lw $v0, %lo(phs_alone)($v0)
    addiu $sp, $sp, -0x60
    sw $s2, 0x40($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x3C($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x5C($sp)
    sw $fp, 0x58($sp)
    sw $s7, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    beq $v0, $zero, .L801D0EF8
     sw $s0, 0x38($sp)
    lui $v1, %hi(phs_state)
    lw $v1, %lo(phs_state)($v1)
    nop
    bne $v1, $zero, .L801D0EAC
     ori $v0, $zero, 0x2
    jal FadeTileStep
     addiu $a0, $zero, -0xF
    bne $v0, $zero, .L801D0ED0
     ori $v0, $zero, 0x1
    j .L801D0EC8
     nop
.L801D0EAC:
    bne $v1, $v0, .L801D0ED0
     nop
    jal FadeTileStep
     ori $a0, $zero, 0xF
    ori $v1, $zero, 0xFF
    bne $v0, $v1, .L801D0ED0
     addiu $v0, $zero, -0x1
.L801D0EC8:
    lui $at, %hi(phs_state)
    sw $v0, %lo(phs_state)($at)
.L801D0ED0:
    lui $v0, %hi(phs_alone)
    lw $v0, %lo(phs_alone)($v0)
    nop
    beq $v0, $zero, .L801D0EF8
     ori $v0, $zero, 0x1
    lui $v1, %hi(phs_state)
    lw $v1, %lo(phs_state)($v1)
    nop
    beq $v1, $v0, .L801D0F1C
     nop
.L801D0EF8:
    jal GetMenuTransition
     nop
    bne $v0, $zero, .L801D1208
     nop
    lui $v0, %hi(phs_alone)
    lw $v0, %lo(phs_alone)($v0)
    nop
    bne $v0, $zero, .L801D121C
     nop
.L801D0F1C:
    lui $v0, %hi(phs_step)
    lw $v0, %lo(phs_step)($v0)
    lui $a0, %hi(phs_cursors)
    addiu $a0, $a0, %lo(phs_cursors)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $at, %hi(D_801D2002)
    addiu $at, $at, %lo(D_801D2002)
    addu $at, $at, $v1
    lb $s0, 0x0($at)
    jal MenuCursorMove
     addu $a0, $v1, $a0
    lui $v1, %hi(phs_step)
    lw $v1, %lo(phs_step)($v1)
    ori $a0, $zero, 0x1
    beq $v1, $a0, .L801D1004
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D0F7C
     nop
    beq $v1, $zero, .L801D0F90
     nop
    j .L801D10BC
     nop
.L801D0F7C:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D1088
     nop
    j .L801D10BC
     nop
.L801D0F90:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D0FC0
     andi $v0, $v1, 0x2000
    jal PlayPhsMenuSound
     ori $a0, $zero, 0x1
    jal PickPhsCharacter
     nop
    j .L801D10BC
     nop
.L801D0FC0:
    beq $v0, $zero, .L801D0FD8
     andi $v0, $v1, 0x40
    lui $at, %hi(phs_step)
    sw $a0, %lo(phs_step)($at)
    j .L801D10BC
     nop
.L801D0FD8:
    beq $v0, $zero, .L801D10BC
     nop
    lui $v0, %hi(phs_holding)
    lw $v0, %lo(phs_holding)($v0)
    nop
    beq $v0, $zero, .L801D10BC
     nop
    jal PlayPhsMenuSound
     ori $a0, $zero, 0x4
    j .L801D1078
     nop
.L801D1004:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D1034
     nop
    jal PlayPhsMenuSound
     ori $a0, $zero, 0x1
    jal PickPhsCharacter
     nop
    j .L801D104C
     nop
.L801D1034:
    bne $s0, $zero, .L801D104C
     andi $v0, $v1, 0x8000
    beq $v0, $zero, .L801D104C
     nop
    lui $at, %hi(phs_step)
    sw $zero, %lo(phs_step)($at)
.L801D104C:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D10BC
     nop
    lui $v0, %hi(phs_holding)
    lw $v0, %lo(phs_holding)($v0)
    nop
    beq $v0, $zero, .L801D10BC
     nop
.L801D1078:
    lui $at, %hi(phs_holding)
    sw $zero, %lo(phs_holding)($at)
    j .L801D10BC
     ori $s1, $zero, 0x1
.L801D1088:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x60
    beq $v0, $zero, .L801D10BC
     nop
    jal PlayPhsMenuSound
     ori $a0, $zero, 0x4
    lui $v0, %hi(phs_step_before)
    lw $v0, %lo(phs_step_before)($v0)
    ori $s1, $zero, 0x1
    lui $at, %hi(phs_step)
    sw $v0, %lo(phs_step)($at)
.L801D10BC:
    lui $v0, %hi(phs_alone)
    lw $v0, %lo(phs_alone)($v0)
    nop
    beq $v0, $zero, .L801D1138
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x800
    bne $v0, $zero, .L801D1104
     andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D1208
     nop
    lui $v0, %hi(phs_holding)
    lw $v0, %lo(phs_holding)($v0)
    nop
    bne $v0, $zero, .L801D1208
     nop
.L801D1104:
    bne $s1, $zero, .L801D1208
     nop
    jal IsPhsPartyComplete
     nop
    beq $v0, $zero, .L801D1200
     ori $a0, $zero, 0x3
    jal PlayPhsMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x2
    lui $at, %hi(phs_state)
    sw $v0, %lo(phs_state)($at)
    j .L801D1208
     nop
.L801D1138:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D1208
     nop
    lui $v0, %hi(phs_holding)
    lw $v0, %lo(phs_holding)($v0)
    nop
    bne $v0, $zero, .L801D1208
     nop
    bne $s1, $zero, .L801D1208
     nop
    jal IsPhsPartyComplete
     nop
    bne $v0, $zero, .L801D1184
     nop
    j .L801D1200
     ori $a0, $zero, 0x3
.L801D1184:
    jal DrawSync
     addu $a0, $zero, $zero
    jal ComputePartyStats
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(party_limits_stale)
    sw $v0, %lo(party_limits_stale)($at)
    ori $a0, $zero, 0x5
    jal StartMenuTransition
     addu $a1, $zero, $zero
    jal SetMenuScreen
     addu $a0, $zero, $zero
    lui $a0, %hi(phs_kept_pictures)
    addiu $a0, $a0, %lo(phs_kept_pictures)
    jal MenuPictureAreaLoad
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    lui $a0, %hi(phs_kept_palettes)
    addiu $a0, $a0, %lo(phs_kept_palettes)
    jal AllPalettesLoad
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    lui $a0, %hi(party_palettes)
    addiu $a0, $a0, %lo(party_palettes)
    jal PartyPalettesLoad
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    ori $a0, $zero, 0x4
.L801D1200:
    jal PlayPhsMenuSound
     nop
.L801D1208:
    lui $v0, %hi(phs_alone)
    lw $v0, %lo(phs_alone)($v0)
    nop
    beq $v0, $zero, .L801D12C8
     nop
.L801D121C:
    jal MarkMenuPart
     ori $a0, $zero, 0x80
    ori $a0, $zero, 0x126
    ori $a1, $zero, 0xB
    lui $s0, %hi(phs_texts)
    addiu $s0, $s0, %lo(phs_texts)
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lui $a0, %hi(phs_title_window)
    addiu $a0, $a0, %lo(phs_title_window)
    jal DrawMenuWindowLow
     nop
    andi $v0, $s2, 0x80
    beq $v0, $zero, .L801D1284
     ori $a0, $zero, 0x10
    ori $a1, $zero, 0xB
    lui $v0, %hi(phs_party_size)
    lw $v0, %lo(phs_party_size)($v0)
    ori $a3, $zero, 0x7
    sll $a2, $v0, 2
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    addiu $v0, $s0, 0x14
    j .L801D12EC
     addu $a2, $a2, $v0
.L801D1284:
    lui $v0, %hi(phs_groups)
    lw $v0, %lo(phs_groups)($v0)
    nop
    beq $v0, $zero, .L801D12B8
     slti $v0, $v0, 0x6
    beq $v0, $zero, .L801D12AC
     ori $a0, $zero, 0x10
    ori $a1, $zero, 0xB
    j .L801D12E8
     addiu $a2, $s0, 0x14
.L801D12AC:
    ori $a1, $zero, 0xB
    j .L801D12E8
     addiu $a2, $s0, 0x28
.L801D12B8:
    ori $a0, $zero, 0x10
    ori $a1, $zero, 0xB
    j .L801D12E8
     addiu $a2, $s0, 0x64
.L801D12C8:
    lui $a0, %hi(menu_picture)
    lw $a0, %lo(menu_picture)($a0)
    jal DrawMenuTitleLow
     nop
    ori $a0, $zero, 0x10
    ori $a1, $zero, 0xB
    lui $a2, %hi(D_801D1CE8)
    addiu $a2, $a2, %lo(D_801D1CE8)
.L801D12E8:
    ori $a3, $zero, 0x7
.L801D12EC:
    jal DrawMenuTextLow
     nop
    lui $v0, %hi(phs_holding)
    lw $v0, %lo(phs_holding)($v0)
    nop
    beq $v0, $zero, .L801D13BC
     nop
    lui $v1, %hi(phs_first_step)
    lw $v1, %lo(phs_first_step)($v1)
    nop
    beq $v1, $zero, .L801D132C
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D1358
     andi $v0, $s2, 0x2
    j .L801D13BC
     nop
.L801D132C:
    andi $v0, $s2, 0x2
    beq $v0, $zero, .L801D13BC
     addiu $a0, $zero, -0x3
    lui $v0, %hi(phs_first_row)
    lw $v0, %lo(phs_first_row)($v0)
    lui $a1, %hi(D_801D1F7A)
    lh $a1, %lo(D_801D1F7A)($a1)
    sll $v0, $v0, 6
    addu $a1, $a1, $v0
    j .L801D13B4
     addiu $a1, $a1, 0x1D
.L801D1358:
    beq $v0, $zero, .L801D13BC
     nop
    lui $v0, %hi(phs_first_column)
    lw $v0, %lo(phs_first_column)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    lui $v0, %hi(D_801D1F88)
    lh $v0, %lo(D_801D1F88)($v0)
    sll $a0, $a0, 4
    addu $a0, $a0, $v0
    lui $v0, %hi(phs_first_row)
    lw $v0, %lo(phs_first_row)($v0)
    addiu $a0, $a0, 0x9
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    subu $a1, $a1, $v0
    lui $v0, %hi(D_801D1F8A)
    lh $v0, %lo(D_801D1F8A)($v0)
    sll $a1, $a1, 1
    addu $a1, $a1, $v0
    addiu $a1, $a1, 0x19
.L801D13B4:
    jal DrawWindowHand
     nop
.L801D13BC:
    lui $v1, %hi(phs_step)
    lw $v1, %lo(phs_step)($v1)
    ori $a0, $zero, 0x1
    beq $v1, $a0, .L801D1428
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D13E8
     nop
    beq $v1, $zero, .L801D13FC
     ori $v0, $zero, 0x2
    j .L801D1718
     nop
.L801D13E8:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D15A0
     nop
    j .L801D170C
     nop
.L801D13FC:
    addu $a0, $zero, $zero
    lui $v0, %hi(D_801D2003)
    lb $v0, %lo(D_801D2003)($v0)
    lui $a1, %hi(D_801D1F7A)
    lh $a1, %lo(D_801D1F7A)($a1)
    sll $v0, $v0, 6
    addu $a1, $a1, $v0
    jal DrawWindowHand
     addiu $a1, $a1, 0x20
    j .L801D170C
     nop
.L801D1428:
    lui $s0, %hi(D_801D2014)
    addiu $s0, $s0, %lo(D_801D2014)
    lb $v0, 0x0($s0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    lui $v0, %hi(D_801D1F88)
    lh $v0, %lo(D_801D1F88)($v0)
    sll $a0, $a0, 4
    addu $a0, $a0, $v0
    lui $v0, %hi(D_801D2015)
    lb $v0, %lo(D_801D2015)($v0)
    addiu $a0, $a0, 0xC
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    subu $a1, $a1, $v0
    lui $v0, %hi(D_801D1F8A)
    lh $v0, %lo(D_801D1F8A)($v0)
    sll $a1, $a1, 1
    addu $a1, $a1, $v0
    jal DrawWindowHand
     addiu $a1, $a1, 0x1C
    lui $v1, %hi(D_801D2015)
    lb $v1, %lo(D_801D2015)($v1)
    lb $a0, 0x0($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    lui $at, %hi(phs_reserve)
    addiu $at, $at, %lo(phs_reserve)
    addu $at, $at, $v0
    lbu $s0, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $s0, $v0, .L801D170C
     addu $a2, $s0, $zero
    lui $a0, %hi(D_801D1F80)
    lh $a0, %lo(D_801D1F80)($a0)
    lui $a1, %hi(D_801D1F82)
    lh $a1, %lo(D_801D1F82)($a1)
    addiu $a0, $a0, 0x52
    jal DrawCharacterSummaryLow
     addiu $a1, $a1, 0x8
    jal GetMenuTransition
     nop
    ori $v1, $zero, 0x5
    beq $v0, $v1, .L801D170C
     nop
    lui $v0, %hi(D_801D1F80)
    lh $v0, %lo(D_801D1F80)($v0)
    lui $v1, %hi(D_801D1F82)
    lh $v1, %lo(D_801D1F82)($v1)
    addiu $a0, $v0, 0x18
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L801D1514
     addiu $a1, $v1, 0x4
    ori $v0, $zero, 0x30
    j .L801D1518
     sw $v0, 0x10($sp)
.L801D1514:
    sw $zero, 0x10($sp)
.L801D1518:
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $s0, $v0
    ori $a2, $zero, 0x30
    ori $a3, $zero, 0x30
    ori $v0, $zero, 0x30
    sra $v1, $s0, 31
    sw $v0, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $s0, 0x20($sp)
    sw $zero, 0x24($sp)
    mfhi $t1
    sra $v0, $t1, 1
    subu $v0, $v0, $v1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    subu $v1, $s0, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    jal DrawCharacterPortraitLow
     sw $v0, 0x14($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x30
    ori $v0, $zero, 0xFF
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $v0, 0x34($sp)
    jal DrawModeAdd
     sh $v0, 0x36($sp)
    j .L801D170C
     nop
.L801D15A0:
    lui $v0, %hi(phs_step_before)
    lw $v0, %lo(phs_step_before)($v0)
    nop
    bne $v0, $a0, .L801D16CC
     andi $v0, $s2, 0x2
    lui $s1, %hi(D_801D1F80)
    addiu $s1, $s1, %lo(D_801D1F80)
    lh $a0, 0x0($s1)
    lui $a1, %hi(D_801D2015)
    lb $a1, %lo(D_801D2015)($a1)
    lui $v1, %hi(D_801D2014)
    lb $v1, %lo(D_801D2014)($v1)
    addiu $a0, $a0, 0x52
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    addu $v0, $v0, $v1
    lui $a1, %hi(D_801D1F82)
    lh $a1, %lo(D_801D1F82)($a1)
    lui $at, %hi(phs_reserve)
    addiu $at, $at, %lo(phs_reserve)
    addu $at, $at, $v0
    lbu $s0, 0x0($at)
    addiu $a1, $a1, 0x8
    jal DrawCharacterSummaryLow
     addu $a2, $s0, $zero
    jal GetMenuTransition
     nop
    ori $v1, $zero, 0x5
    beq $v0, $v1, .L801D16FC
     ori $a0, $zero, 0xB4
    lh $v0, 0x0($s1)
    lui $v1, %hi(D_801D1F82)
    lh $v1, %lo(D_801D1F82)($v1)
    addiu $a0, $v0, 0x18
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L801D1640
     addiu $a1, $v1, 0x4
    ori $v0, $zero, 0x30
    j .L801D1644
     sw $v0, 0x10($sp)
.L801D1640:
    sw $zero, 0x10($sp)
.L801D1644:
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $s0, $v0
    ori $a2, $zero, 0x30
    ori $a3, $zero, 0x30
    ori $v0, $zero, 0x30
    sra $v1, $s0, 31
    sw $v0, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $s0, 0x20($sp)
    sw $zero, 0x24($sp)
    mfhi $t1
    sra $v0, $t1, 1
    subu $v0, $v0, $v1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    subu $v1, $s0, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    jal DrawCharacterPortraitLow
     sw $v0, 0x14($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x30
    ori $v0, $zero, 0xFF
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $v0, 0x34($sp)
    jal DrawModeAdd
     sh $v0, 0x36($sp)
    j .L801D16FC
     ori $a0, $zero, 0xB4
.L801D16CC:
    beq $v0, $zero, .L801D16F8
     nop
    addu $a0, $zero, $zero
    lui $v0, %hi(D_801D2003)
    lb $v0, %lo(D_801D2003)($v0)
    lui $a1, %hi(D_801D1F7A)
    lh $a1, %lo(D_801D1F7A)($a1)
    sll $v0, $v0, 6
    addu $a1, $a1, $v0
    jal DrawWindowHand
     addiu $a1, $a1, 0x20
.L801D16F8:
    ori $a0, $zero, 0xB4
.L801D16FC:
    jal DrawPhsEquipmentLow
     ori $a1, $zero, 0x8B
    jal DrawPhsExperienceLow
     addu $a0, $s2, $zero
.L801D170C:
    lui $v1, %hi(phs_step)
    lw $v1, %lo(phs_step)($v1)
    ori $v0, $zero, 0x2
.L801D1718:
    beq $v1, $v0, .L801D1840
     ori $s3, $zero, 0xFF
    addu $s6, $zero, $zero
    ori $s5, $zero, 0x6
    addu $s4, $zero, $zero
.L801D172C:
    addu $s1, $zero, $zero
    addu $fp, $s4, $zero
    addu $s7, $s5, $zero
    ori $s2, $zero, 0x1C
.L801D173C:
    addu $v0, $fp, $s1
    lui $t1, %hi(phs_reserve)
    addiu $t1, $t1, %lo(phs_reserve)
    addu $v0, $v0, $t1
    lbu $s0, 0x0($v0)
    nop
    beq $s0, $s3, .L801D181C
     nop
    jal GetMenuTransition
     nop
    ori $v1, $zero, 0x5
    beq $v0, $v1, .L801D181C
     nop
    lui $v0, %hi(D_801D1F88)
    lh $v0, %lo(D_801D1F88)($v0)
    lui $v1, %hi(D_801D1F8A)
    lh $v1, %lo(D_801D1F8A)($v1)
    addu $a0, $v0, $s2
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L801D179C
     addu $a1, $v1, $s7
    ori $v0, $zero, 0x30
    j .L801D17A0
     sw $v0, 0x10($sp)
.L801D179C:
    sw $zero, 0x10($sp)
.L801D17A0:
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $s0, $v0
    ori $a2, $zero, 0x28
    ori $a3, $zero, 0x28
    ori $v0, $zero, 0x30
    sw $v0, 0x18($sp)
    sw $v0, 0x1C($sp)
    sra $v0, $s0, 31
    sw $s0, 0x20($sp)
    sw $zero, 0x24($sp)
    mfhi $t1
    sra $t0, $t1, 1
    subu $t0, $t0, $v0
    sll $v1, $t0, 2
    addu $v1, $v1, $t0
    subu $v1, $s0, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    jal DrawCharacterPortraitLow
     sw $v0, 0x14($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x30
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $s3, 0x34($sp)
    jal DrawModeAdd
     sh $s3, 0x36($sp)
.L801D181C:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D173C
     addiu $s2, $s2, 0x30
    addiu $s5, $s5, 0x2E
    addiu $s6, $s6, 0x1
    slti $v0, $s6, 0x3
    bne $v0, $zero, .L801D172C
     addiu $s4, $s4, 0x3
.L801D1840:
    addu $s2, $zero, $zero
    ori $s4, $zero, 0xFF
    lui $s5, %hi(D_801D1F7A)
    addiu $s5, $s5, %lo(D_801D1F7A)
    ori $s3, $zero, 0x30
.L801D1854:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s4, .L801D1950
     ori $a0, $zero, 0x54
    addu $a2, $s2, $zero
    sll $v0, $v0, 2
    sll $s1, $s2, 6
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $s0, 0x0($at)
    lh $v0, 0x0($s5)
    addiu $a1, $s1, 0xC
    jal DrawMemberSummaryLow
     addu $a1, $v0, $a1
    jal GetMenuTransition
     nop
    ori $v1, $zero, 0x5
    beq $v0, $v1, .L801D1950
     addiu $v1, $s1, 0x8
    lh $v0, 0x0($s5)
    nop
    addu $a1, $v0, $v1
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L801D18D0
     nop
    j .L801D18D4
     sw $s3, 0x10($sp)
.L801D18D0:
    sw $zero, 0x10($sp)
.L801D18D4:
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $s0, $v0
    ori $a0, $zero, 0x14
    ori $a2, $zero, 0x30
    ori $a3, $zero, 0x30
    sra $v0, $s0, 31
    sw $s3, 0x18($sp)
    sw $s3, 0x1C($sp)
    sw $s0, 0x20($sp)
    sw $zero, 0x24($sp)
    mfhi $t1
    sra $t0, $t1, 1
    subu $t0, $t0, $v0
    sll $v1, $t0, 2
    addu $v1, $v1, $t0
    subu $v1, $s0, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    jal DrawCharacterPortraitLow
     sw $v0, 0x14($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x30
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $s4, 0x34($sp)
    jal DrawModeAdd
     sh $s4, 0x36($sp)
.L801D1950:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801D1854
     nop
    addu $s2, $zero, $zero
    lui $s0, %hi(phs_windows)
    addiu $s0, $s0, %lo(phs_windows)
.L801D196C:
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L801D196C
     addiu $s0, $s0, 0x8
    lw $ra, 0x5C($sp)
    lw $fp, 0x58($sp)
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

# @routine formmenu 801D19B8 PhsRestoreVideo
# WHAT IT DOES: Puts back the parts of video memory that were kept aside when the screen was opened.
# HOW: The palettes of the new party's portraits are kept for the menus first.
# Entry: nothing. Exit: nothing.
.section .text.PhsRestoreVideo, "ax", @progbits
.globl PhsRestoreVideo
PhsRestoreVideo:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, %hi(party_palettes)
    addiu $a0, $a0, %lo(party_palettes)
    jal PartyPalettesStore
     nop
    lui $a0, %hi(phs_kept_party_palettes)
    addiu $a0, $a0, %lo(phs_kept_party_palettes)
    jal PartyPalettesLoad
     nop
    lui $a0, %hi(phs_kept_pictures)
    addiu $a0, $a0, %lo(phs_kept_pictures)
    jal MenuPictureAreaLoad
     nop
    lui $a0, %hi(phs_kept_palettes)
    addiu $a0, $a0, %lo(phs_kept_palettes)
    jal AllPalettesLoad
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine formmenu 801D1A10 RunPhsMenu
# WHAT IT DOES: Runs the screen by itself until the player has made his party.
# HOW: It has two pictures of its own to draw and to show, and puts every packet into a list of one
#      entry. In the end both pictures are shown once more.
# Entry: how many the party needs, 0 for three. From 4 on it is the case of a split into groups: 4 to 7
#        want three, 8 wants two. Exit: nothing.
.section .text.RunPhsMenu, "ax", @progbits
.globl RunPhsMenu
RunPhsMenu:
    addiu $sp, $sp, -0x620
    sw $ra, 0x618($sp)
    sw $s1, 0x614($sp)
    sw $s0, 0x610($sp)
    lui $at, %hi(phs_party_size)
    sw $a0, %lo(phs_party_size)($at)
    lui $at, %hi(phs_groups)
    sw $zero, %lo(phs_groups)($at)
    bne $a0, $zero, .L801D1A40
     slti $v0, $a0, 0x4
    j .L801D1A80
     ori $v0, $zero, 0x3
.L801D1A40:
    beq $v0, $zero, .L801D1A58
     nop
    lui $at, %hi(phs_party_size)
    sw $a0, %lo(phs_party_size)($at)
    j .L801D1A88
     nop
.L801D1A58:
    lui $at, %hi(phs_groups)
    sw $a0, %lo(phs_groups)($at)
    addiu $a0, $a0, -0x4
    bltz $a0, .L801D1A88
     slti $v0, $a0, 0x4
    bne $v0, $zero, .L801D1A80
     ori $v0, $zero, 0x3
    ori $v0, $zero, 0x4
    bne $a0, $v0, .L801D1A88
     ori $v0, $zero, 0x2
.L801D1A80:
    lui $at, %hi(phs_party_size)
    sw $v0, %lo(phs_party_size)($at)
.L801D1A88:
    jal PartyPalettesStore
     addiu $a0, $sp, 0x10
    lui $a0, %hi(party_palettes)
    addiu $a0, $a0, %lo(party_palettes)
    jal PartyPalettesLoad
     addu $s0, $zero, $zero
    lui $a0, %hi(phs_draw_envs)
    addiu $a0, $a0, %lo(phs_draw_envs)
    lui $a1, %hi(phs_display_envs)
    addiu $a1, $a1, %lo(phs_display_envs)
    jal MenuPicturesSetUp
     nop
    lui $at, %hi(phs_state)
    sw $zero, %lo(phs_state)($at)
    jal OpenPhsScreen
     ori $a0, $zero, 0x1
    lui $at, %hi(phs_picture)
    sw $zero, %lo(phs_picture)($at)
.L801D1AD0:
    jal PadUpdateMenus
     nop
    lui $v0, %hi(phs_picture)
    lw $v0, %lo(phs_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 12
    lui $v0, %hi(window_packet_buffers)
    addiu $v0, $v0, %lo(window_packet_buffers)
    jal PacketPlaceSet
     addu $a0, $a0, $v0
    lui $a0, %hi(phs_picture)
    lw $a0, %lo(phs_picture)($a0)
    lui $v0, %hi(phs_drawing_lists)
    addiu $v0, $v0, %lo(phs_drawing_lists)
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lui $at, %hi(phs_drawing_list)
    sw $a0, %lo(phs_drawing_list)($at)
    jal ClearOTag
     ori $a1, $zero, 0x1
    lui $a0, %hi(phs_drawing_list)
    lw $a0, %lo(phs_drawing_list)($a0)
    jal DrawListSet
     nop
    jal StepPhsScreen
     addu $a0, $s0, $zero
    lui $v1, %hi(phs_state)
    lw $v1, %lo(phs_state)($v1)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L801D1BEC
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    lui $v0, %hi(phs_picture)
    lw $v0, %lo(phs_picture)($v0)
    nop
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(phs_display_envs)
    addiu $v0, $v0, %lo(phs_display_envs)
    jal PutDispEnv
     addu $a0, $a0, $v0
    lui $v0, %hi(phs_picture)
    lw $v0, %lo(phs_picture)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(phs_draw_envs)
    addiu $v0, $v0, %lo(phs_draw_envs)
    jal PutDrawEnv
     addu $a0, $a0, $v0
    lui $a0, %hi(phs_drawing_list)
    lw $a0, %lo(phs_drawing_list)($a0)
    jal DrawOTag
     addiu $s0, $s0, 0x1
    lui $v0, %hi(phs_picture)
    lw $v0, %lo(phs_picture)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(phs_picture)
    sw $v0, %lo(phs_picture)($at)
    j .L801D1AD0
     nop
.L801D1BEC:
    jal PhsRestoreVideo
     addu $s0, $zero, $zero
    jal PartyPalettesLoad
     addiu $a0, $sp, 0x10
    ori $s1, $zero, 0xFF
.L801D1C00:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s1, .L801D1C2C
     nop
    jal ComputeMemberStats
     addu $a0, $s0, $zero
    jal UpdateCharacterStats
     andi $a0, $s0, 0xFF
.L801D1C2C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801D1C00
     nop
    jal VSync
     addu $a0, $zero, $zero
    lui $s1, %hi(phs_display_envs)
    addiu $s1, $s1, %lo(phs_display_envs)
    jal PutDispEnv
     addu $a0, $s1, $zero
    lui $s0, %hi(phs_draw_envs)
    addiu $s0, $s0, %lo(phs_draw_envs)
    jal PutDrawEnv
     addu $a0, $s0, $zero
    jal VSync
     addu $a0, $zero, $zero
    jal PutDispEnv
     addiu $a0, $s1, 0x14
    jal PutDrawEnv
     addiu $a0, $s0, 0x5C
    lw $ra, 0x618($sp)
    lw $s1, 0x614($sp)
    lw $s0, 0x610($sp)
    addiu $sp, $sp, 0x620
    jr $ra
     nop
