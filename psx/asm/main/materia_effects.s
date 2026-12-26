# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80019690 ApplyMegaAllMateria
# WHAT IT DOES: Applies the materia of kind 4, which lets everything reach all targets.
# HOW: Its level is added to the uses of all magic, and of the commands 5, 6, 9 to 11 and 17. Unless
#      the first command is 26 it becomes 24, an attack on all.
# Entry: the materia. Exit: the menus.
.section .text.ApplyMegaAllMateria, "ax", @progbits
.globl ApplyMegaAllMateria
ApplyMegaAllMateria:
    addiu $sp, $sp, -0x18
    andi $a2, $a0, 0xFF
    sll $v0, $a2, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    sw $ra, 0x10($sp)
    lui $at, %hi(D_800730DD)
    addiu $at, $at, %lo(D_800730DD)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    ori $v1, $zero, 0x4
    andi $v0, $v0, 0xF
    bne $v0, $v1, .L800197A8
     srl $a1, $a0, 8
    jal GetMateriaLevel
     addu $a0, $a2, $zero
    addu $a1, $v0, $zero
    addu $a0, $zero, $zero
    ori $a2, $zero, 0xFF
.L800196DC:
    lw $v0, %gp_rel(member_stats)($gp)
    sll $v1, $a0, 3
    addu $v1, $v0, $v1
    lbu $v0, 0x108($v1)
    nop
    beq $v0, $a2, .L80019708
     addiu $a0, $a0, 0x1
    lbu $v0, 0x10A($v1)
    nop
    addu $v0, $v0, $a1
    sb $v0, 0x10A($v1)
.L80019708:
    slti $v0, $a0, 0x38
    bne $v0, $zero, .L800196DC
     ori $a3, $zero, 0xFF
    lui $a2, %hi(D_800101E8)
    addiu $a2, $a2, %lo(D_800101E8)
    addu $a0, $zero, $zero
.L80019720:
    lw $v0, %gp_rel(member_stats)($gp)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x4C($v0)
    nop
    beq $v0, $a3, .L80019778
     addiu $v1, $v0, -0x5
    sltiu $v0, $v1, 0xD
    beq $v0, $zero, .L80019778
     sll $v0, $v1, 2
    addu $v0, $v0, $a2
    lw $v0, 0x0($v0)
    nop
    jr $v0
     nop
.L8001975C:
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    addu $v1, $v1, $a0
    lbu $v0, 0x50($v1)
    nop
    addu $v0, $v0, $a1
    sb $v0, 0x50($v1)
.L80019778:
    addiu $a0, $a0, 0x6
    slti $v0, $a0, 0x60
    bne $v0, $zero, .L80019720
     nop
    lw $v0, %gp_rel(member_stats)($gp)
    nop
    lbu $v1, 0x4C($v0)
    ori $v0, $zero, 0x1A
    beq $v1, $v0, .L800197A8
     ori $a0, $zero, 0x18
    jal WriteMenuCommand
     addu $a1, $zero, $zero
.L800197A8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table main 800101E8 D_800101E8
.section .rodata.D_800101E8, "a", @progbits
.globl D_800101E8
D_800101E8:
    .word .L8001975C
    .word .L8001975C
    .word .L80019778
    .word .L80019778
    .word .L8001975C
    .word .L8001975C
    .word .L8001975C
    .word .L80019778
    .word .L80019778
    .word .L80019778
    .word .L80019778
    .word .L80019778
    .word .L8001975C

# @routine main 800197B8 ApplyMateria
# WHAT IT DOES: Applies one materia to the values and commands of a member of the party.
# HOW: Its changes to the values come first. Then the low half of its kind says which routine does the
#      rest, and the upper half goes along.
# Entry: the materia, 255 for an empty slot. Exit: the member's lists, or the record for the menus.
.section .text.ApplyMateria, "ax", @progbits
.globl ApplyMateria
ApplyMateria:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $v0, $zero, .L80019800
     sw $s0, 0x10($sp)
    lw $a3, %gp_rel(materia_info)($gp)
    addu $v1, $zero, $zero
    andi $v0, $v1, 0xFF
.L800197E0:
    sll $v0, $v0, 1
    addu $v0, $v0, $a3
    sh $zero, 0xA($v0)
    addiu $v1, $v1, 0x1
    andi $v0, $v1, 0xFF
    sltiu $v0, $v0, 0x8
    bne $v0, $zero, .L800197E0
     andi $v0, $v1, 0xFF
.L80019800:
    addu $s1, $a0, $zero
    andi $s0, $s1, 0xFF
    ori $v0, $zero, 0xFF
    beq $s0, $v0, .L8001995C
     srl $s2, $a0, 8
    jal ApplyMateriaStatChanges
     addu $a0, $s0, $zero
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_800730DD)
    addiu $at, $at, %lo(D_800730DD)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    srl $a0, $v0, 4
    andi $v1, $v0, 0xF
    sltiu $v0, $v1, 0xD
    beq $v0, $zero, .L8001995C
     sll $v0, $v1, 2
    lui $at, %hi(D_80010220)
    addiu $at, $at, %lo(D_80010220)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L8001986C:
    andi $a1, $s1, 0xFF
    jal ApplyIndependentMateria
     addu $a2, $s2, $zero
    j .L8001995C
     nop
.L80019880:
    andi $a1, $s1, 0xFF
    jal ApplyPartyMateria
     addu $a2, $s2, $zero
    j .L8001995C
     nop
.L80019894:
    andi $a1, $s1, 0xFF
    jal ApplyAttackMateria
     addu $a2, $s2, $zero
    j .L8001995C
     nop
.L800198A8:
    andi $a1, $s1, 0xFF
    jal ApplyDoubleCommandMateria
     addu $a2, $s2, $zero
    j .L8001995C
     nop
.L800198BC:
    andi $a0, $s1, 0xFF
    jal DescribeMegaAllMateria
     addu $a1, $s2, $zero
    j .L8001995C
     nop
.L800198D0:
    andi $a1, $s1, 0xFF
    jal DescribeSupportMateria
     addu $a2, $s2, $zero
    j .L8001995C
     nop
.L800198E4:
    andi $a0, $s1, 0xFF
    jal ApplyCommandMateria
     addu $a1, $s2, $zero
    j .L8001995C
     nop
.L800198F8:
    andi $a1, $s1, 0xFF
    jal ApplyEnemySkillMateria
     addu $a2, $s2, $zero
    j .L8001995C
     nop
.L8001990C:
    jal ApplyMasterCommandMateria
     nop
    j .L8001995C
     nop
.L8001991C:
    andi $a0, $s1, 0xFF
    jal ApplyMagicMateria
     addu $a1, $s2, $zero
    j .L8001995C
     nop
.L80019930:
    jal ApplyMasterMagicMateria
     nop
    j .L8001995C
     nop
.L80019940:
    andi $a0, $s1, 0xFF
    jal ApplySummonMateria
     addu $a1, $s2, $zero
    j .L8001995C
     nop
.L80019954:
    jal ApplyMasterSummonMateria
     nop
.L8001995C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table main 80010220 D_80010220
.section .rodata.D_80010220, "a", @progbits
.globl D_80010220
D_80010220:
    .word .L8001986C
    .word .L80019880
    .word .L80019894
    .word .L800198A8
    .word .L800198BC
    .word .L800198D0
    .word .L800198E4
    .word .L800198F8
    .word .L8001990C
    .word .L8001991C
    .word .L80019930
    .word .L80019940
    .word .L80019954

# @routine main 80019978 ApplyMateriaStatChanges
# WHAT IT DOES: Adds the changes that a materia makes to strength, vitality, magic, spirit, dexterity,
#      luck, HP and MP.
# HOW: The materia names a row of a table; 255 is none. For the menus the row is copied.
# Entry: the materia. Exit: the sums, or the record for the menus.
.section .text.ApplyMateriaStatChanges, "ax", @progbits
.globl ApplyMateriaStatChanges
ApplyMateriaStatChanges:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    bne $v0, $zero, .L80019B80
     andi $v0, $a0, 0xFF
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $a1, $v1, 2
    lui $at, %hi(D_800730D8)
    addiu $at, $at, %lo(D_800730D8)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80019D14
     sll $v1, $v1, 4
    lui $a0, %hi(stat_changes)
    addiu $a0, $a0, %lo(stat_changes)
    lhu $v0, 0x0($a0)
    lui $at, %hi(materia_stat_changes)
    addiu $at, $at, %lo(materia_stat_changes)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lui $at, %hi(D_800730D8)
    addiu $at, $at, %lo(D_800730D8)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $v1, %hi(D_800694FE)
    lhu $v1, %lo(D_800694FE)($v1)
    sll $v0, $v0, 4
    lui $at, %hi(D_80049062)
    addiu $at, $at, %lo(D_80049062)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addu $v1, $v1, $v0
    lui $at, %hi(D_800694FE)
    sh $v1, %lo(D_800694FE)($at)
    lui $at, %hi(D_800730D8)
    addiu $at, $at, %lo(D_800730D8)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $v1, %hi(D_80069500)
    lhu $v1, %lo(D_80069500)($v1)
    sll $v0, $v0, 4
    lui $at, %hi(D_80049064)
    addiu $at, $at, %lo(D_80049064)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addu $v1, $v1, $v0
    lui $at, %hi(D_80069500)
    sh $v1, %lo(D_80069500)($at)
    lui $at, %hi(D_800730D8)
    addiu $at, $at, %lo(D_800730D8)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $v1, %hi(D_80069502)
    lhu $v1, %lo(D_80069502)($v1)
    sll $v0, $v0, 4
    lui $at, %hi(D_80049066)
    addiu $at, $at, %lo(D_80049066)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addu $v1, $v1, $v0
    lui $at, %hi(D_80069502)
    sh $v1, %lo(D_80069502)($at)
    lui $at, %hi(D_800730D8)
    addiu $at, $at, %lo(D_800730D8)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $v1, %hi(D_80069504)
    lhu $v1, %lo(D_80069504)($v1)
    sll $v0, $v0, 4
    lui $at, %hi(D_80049068)
    addiu $at, $at, %lo(D_80049068)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addu $v1, $v1, $v0
    lui $at, %hi(D_80069504)
    sh $v1, %lo(D_80069504)($at)
    lui $at, %hi(D_800730D8)
    addiu $at, $at, %lo(D_800730D8)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $v1, %hi(D_80069506)
    lhu $v1, %lo(D_80069506)($v1)
    sll $v0, $v0, 4
    lui $at, %hi(D_8004906A)
    addiu $at, $at, %lo(D_8004906A)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $a0, %hi(D_800694F4)
    addiu $a0, $a0, %lo(D_800694F4)
    addu $v1, $v1, $v0
    lui $at, %hi(D_80069506)
    sh $v1, %lo(D_80069506)($at)
    lui $at, %hi(D_800730D8)
    addiu $at, $at, %lo(D_800730D8)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lhu $v0, 0x0($a0)
    sll $v1, $v1, 4
    lui $at, %hi(D_8004906C)
    addiu $at, $at, %lo(D_8004906C)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lui $at, %hi(D_800730D8)
    addiu $at, $at, %lo(D_800730D8)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $v1, %hi(D_800694F6)
    lhu $v1, %lo(D_800694F6)($v1)
    sll $v0, $v0, 4
    lui $at, %hi(D_8004906E)
    addiu $at, $at, %lo(D_8004906E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addu $v1, $v1, $v0
    lui $at, %hi(D_800694F6)
    sh $v1, %lo(D_800694F6)($at)
    j .L80019D14
     nop
.L80019B80:
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $a0, $v1, 2
    lui $at, %hi(D_800730D8)
    addiu $at, $at, %lo(D_800730D8)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80019D14
     sll $v0, $v1, 4
    lw $v1, %gp_rel(materia_info)($gp)
    lui $at, %hi(materia_stat_changes)
    addiu $at, $at, %lo(materia_stat_changes)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xA($v1)
    lui $at, %hi(D_800730D8)
    addiu $at, $at, %lo(D_800730D8)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_80049062)
    addiu $at, $at, %lo(D_80049062)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xC($v1)
    lui $at, %hi(D_800730D8)
    addiu $at, $at, %lo(D_800730D8)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_80049064)
    addiu $at, $at, %lo(D_80049064)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xE($v1)
    lui $at, %hi(D_800730D8)
    addiu $at, $at, %lo(D_800730D8)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_80049066)
    addiu $at, $at, %lo(D_80049066)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x10($v1)
    lui $at, %hi(D_800730D8)
    addiu $at, $at, %lo(D_800730D8)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_80049068)
    addiu $at, $at, %lo(D_80049068)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x12($v1)
    lui $at, %hi(D_800730D8)
    addiu $at, $at, %lo(D_800730D8)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_8004906A)
    addiu $at, $at, %lo(D_8004906A)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x14($v1)
    lui $at, %hi(D_800730D8)
    addiu $at, $at, %lo(D_800730D8)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_8004906C)
    addiu $at, $at, %lo(D_8004906C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x16($v1)
    lui $at, %hi(D_800730D8)
    addiu $at, $at, %lo(D_800730D8)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_8004906E)
    addiu $at, $at, %lo(D_8004906E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x18($v1)
.L80019D14:
    jr $ra
     nop

# @routine main 80019D1C ApplyAttackMateria
# WHAT IT DOES: Applies a materia of kind 2, which puts another command in the attack's place.
# HOW: Only way 1 does something.
# Entry: the way, the materia and its AP. Exit: nothing.
.section .text.ApplyAttackMateria, "ax", @progbits
.globl ApplyAttackMateria
ApplyAttackMateria:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    andi $s1, $a1, 0xFF
    addu $a0, $s1, $zero
    sw $ra, 0x18($sp)
    jal GetMateriaLevel
     addu $a1, $a2, $zero
    addu $a0, $v0, $zero
    andi $s0, $s0, 0xFF
    ori $v0, $zero, 0x1
    bne $s0, $v0, .L80019D5C
     andi $a0, $a0, 0xFF
    jal ReplaceAttackCommand
     addu $a1, $s1, $zero
.L80019D5C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80019D74 ApplyVariantThreeMateria
# WHAT IT DOES: Applies the independent materia of way 3.
# HOW: Only materia 11 is known here.
# Entry: the level, the materia. Exit: nothing.
.section .text.ApplyVariantThreeMateria, "ax", @progbits
.globl ApplyVariantThreeMateria
ApplyVariantThreeMateria:
    addiu $sp, $sp, -0x18
    andi $a1, $a1, 0xFF
    ori $v0, $zero, 0xB
    bne $a1, $v0, .L80019D90
     sw $ra, 0x10($sp)
    jal ApplyLongRangeMateria
     andi $a0, $a0, 0xFF
.L80019D90:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80019DA0 ApplyCounterAttackMateria
# WHAT IT DOES: Adds the reaction of materia 13: a blow is answered with command 9.
# HOW: The chance is the materia's value for its level.
# Entry: the level, the materia. Exit: one reaction more, or 18 as the effect for the menus.
.section .text.ApplyCounterAttackMateria, "ax", @progbits
.globl ApplyCounterAttackMateria
ApplyCounterAttackMateria:
    addu $a3, $a0, $zero
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    bne $v0, $zero, .L80019E3C
     addu $a2, $a1, $zero
    lw $a0, %gp_rel(reaction_count)($gp)
    ori $v0, $zero, 0x8
    beq $a0, $v0, .L80019E44
     sll $v0, $a0, 1
    addu $v0, $v0, $a0
    lw $v1, %gp_rel(member_stats)($gp)
    ori $a1, $zero, 0x9
    addu $v1, $v1, $v0
    sb $a1, 0x24($v1)
    lw $a0, %gp_rel(reaction_count)($gp)
    lw $v1, %gp_rel(member_stats)($gp)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    sb $a1, 0x25($v1)
    lw $v0, %gp_rel(reaction_count)($gp)
    andi $a1, $a3, 0xFF
    addiu $v1, $v0, 0x1
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sw $v1, %gp_rel(reaction_count)($gp)
    andi $v1, $a2, 0xFF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_800730DE)
    addiu $v1, $v1, %lo(D_800730DE)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a1
    lw $v1, %gp_rel(member_stats)($gp)
    lbu $v0, 0x0($v0)
    addu $v1, $v1, $a0
    j .L80019E44
     sb $v0, 0x26($v1)
.L80019E3C:
    ori $v0, $zero, 0x12
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L80019E44:
    jr $ra
     nop

# @routine main 80019E4C ApplyLongRangeMateria
# WHAT IT DOES: Applies materia 11.
# HOW: Sets bit 2 of the member's flags.
# Entry: the level, which nothing uses. Exit: the flag, or 18 as the effect for the menus.
.section .text.ApplyLongRangeMateria, "ax", @progbits
.globl ApplyLongRangeMateria
ApplyLongRangeMateria:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    bne $v0, $zero, .L80019E78
     ori $v0, $zero, 0x12
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    lbu $v0, 0x23($v1)
    nop
    ori $v0, $v0, 0x4
    j .L80019E7C
     sb $v0, 0x23($v1)
.L80019E78:
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L80019E7C:
    jr $ra
     nop

# @routine main 80019E84 ReplaceAttackCommand
# WHAT IT DOES: Puts the best command of a materia in the attack's place.
# HOW: Goes down from the level to the first that gives a command. For the menus all five are listed
#      and the one in use is marked, which at the last level is one place earlier.
# Entry: the level, the materia. Exit: the first command, or the record for the menus and effect 19.
.section .text.ReplaceAttackCommand, "ax", @progbits
.globl ReplaceAttackCommand
ReplaceAttackCommand:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    bne $v0, $zero, .L80019F18
     addu $a2, $zero, $zero
    andi $v0, $a0, 0xFF
    addiu $a2, $v0, -0x1
    blez $a2, .L80019EE0
     ori $a0, $zero, 0xFF
    andi $v0, $a1, 0xFF
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(D_800730DE)
    addiu $v0, $v0, %lo(D_800730DE)
    addu $v1, $v1, $v0
    addu $v1, $a2, $v1
.L80019EC4:
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a0, .L80019EE0
     nop
    addiu $a2, $a2, -0x1
    bgtz $a2, .L80019EC4
     addiu $v1, $v1, -0x1
.L80019EE0:
    andi $v1, $a1, 0xFF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_800730DE)
    addiu $v1, $v1, %lo(D_800730DE)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a2
    lbu $v0, 0x0($v0)
    nop
    lui $at, %hi(new_commands)
    sb $v0, %lo(new_commands)($at)
    j .L80019F88
     nop
.L80019F18:
    lw $a3, %gp_rel(materia_info)($gp)
    andi $v0, $a1, 0xFF
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(D_800730DE)
    addiu $v0, $v0, %lo(D_800730DE)
    addu $v1, $v1, $v0
    addu $a1, $a3, $zero
.L80019F3C:
    lbu $v0, 0x0($v1)
    addiu $v1, $v1, 0x1
    addiu $a2, $a2, 0x1
    sb $zero, 0x1B($a1)
    sb $v0, 0x1A($a1)
    slti $v0, $a2, 0x5
    bne $v0, $zero, .L80019F3C
     addiu $a1, $a1, 0x2
    lbu $v0, 0x1($a3)
    andi $a0, $a0, 0xFF
    bne $v0, $a0, .L80019F70
     addiu $v0, $a0, -0x1
    addiu $v0, $a0, -0x2
.L80019F70:
    sll $v0, $v0, 1
    addu $v0, $a3, $v0
    ori $v1, $zero, 0x1
    sb $v1, 0x1B($v0)
    ori $v0, $zero, 0x13
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L80019F88:
    jr $ra
     nop

# @routine main 80019F90 ApplyDoubleCommandMateria
# WHAT IT DOES: Applies a materia of kind 3, which lets magic, summons or items be used twice in a turn.
# HOW: Command 21 stands for magic and 22 for summons. They are only noted, and the plain command is
#      added when it is missing; the name is changed at the end. Command 23 replaces the items' one.
# Entry: the way, which nothing uses, the materia and its AP. Exit: the new commands, or the record for
#      the menus and effect 14.
.section .text.ApplyDoubleCommandMateria, "ax", @progbits
.globl ApplyDoubleCommandMateria
ApplyDoubleCommandMateria:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    andi $s0, $a1, 0xFF
    addu $a0, $s0, $zero
    addu $a1, $a2, $zero
    sw $ra, 0x18($sp)
    jal GetMateriaLevel
     sw $s1, 0x14($sp)
    lbu $v1, %gp_rel(materia_info_only)($gp)
    nop
    bne $v1, $zero, .L8001A128
     addu $s1, $v0, $zero
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $s0, $v0, 2
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x16
    beq $v1, $v0, .L8001A064
     slti $v0, $v1, 0x17
    beq $v0, $zero, .L8001A000
     ori $v0, $zero, 0x15
    beq $v1, $v0, .L8001A014
     ori $s0, $zero, 0x2
    j .L8001A15C
     nop
.L8001A000:
    ori $v0, $zero, 0x17
    beq $v1, $v0, .L8001A0E0
     nop
    j .L8001A15C
     nop
.L8001A014:
    sb $s0, %gp_rel(magic_command_state)($gp)
    jal FindCollectedCommand
     ori $a0, $zero, 0x2
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L8001A038
     sll $v0, $v1, 1
    j .L8001A088
     ori $a0, $zero, 0x2
.L8001A038:
    addu $v0, $v0, $v1
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $v0
    sb $s0, 0x0($at)
    lui $at, %hi(D_80069509)
    addiu $at, $at, %lo(D_80069509)
    addu $at, $at, $v0
    sb $s1, 0x0($at)
    j .L8001A15C
     nop
.L8001A064:
    ori $v0, $zero, 0x2
    sb $v0, %gp_rel(summon_command_state)($gp)
    jal FindCollectedCommand
     ori $a0, $zero, 0x3
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L8001A0B0
     sll $v0, $v1, 1
    ori $a0, $zero, 0x3
.L8001A088:
    jal CollectCommand
     nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(D_80069509)
    addiu $at, $at, %lo(D_80069509)
    addu $at, $at, $v1
    sb $s1, 0x0($at)
    j .L8001A15C
     nop
.L8001A0B0:
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x3
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(D_80069509)
    addiu $at, $at, %lo(D_80069509)
    addu $at, $at, $v0
    sb $s1, 0x0($at)
    j .L8001A15C
     nop
.L8001A0E0:
    jal FindCollectedCommand
     ori $a0, $zero, 0x4
    sll $v1, $v0, 1
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_80069509)
    addiu $at, $at, %lo(D_80069509)
    addu $at, $at, $v1
    sb $s1, 0x0($at)
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    j .L8001A15C
     nop
.L8001A128:
    ori $v0, $zero, 0xE
    sb $v0, %gp_rel(materia_effect_kind)($gp)
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lw $v1, %gp_rel(materia_info)($gp)
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x1A($v1)
    sb $s1, 0x1B($v1)
.L8001A15C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001A174 DescribeSupportMateria
# WHAT IT DOES: Tells the menus what a support materia does.
# HOW: Way 2 has its values in tens, way 3 has its level.
# Entry: the way, the materia and its AP. Exit: nothing.
.section .text.DescribeSupportMateria, "ax", @progbits
.globl DescribeSupportMateria
DescribeSupportMateria:
    addiu $sp, $sp, -0x18
    andi $a0, $a0, 0xFF
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L8001A19C
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x3
    beq $a0, $v0, .L8001A1B0
     andi $a0, $a1, 0xFF
    j .L8001A1B8
     nop
.L8001A19C:
    andi $a0, $a1, 0xFF
    jal DescribePercentSupport
     addu $a1, $a2, $zero
    j .L8001A1B8
     nop
.L8001A1B0:
    jal DescribeUsesSupport
     addu $a1, $a2, $zero
.L8001A1B8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A1C8 DescribeUsesSupport
# WHAT IT DOES: Tells the menus the effect and level of a support materia of way 3.
# HOW: The effects 81 and 99 are counted in uses, 87 is a chance.
# Entry: the materia and its AP. Exit: the record for the menus and effect 15 or 16.
.section .text.DescribeUsesSupport, "ax", @progbits
.globl DescribeUsesSupport
DescribeUsesSupport:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    andi $s0, $a0, 0xFF
    sw $ra, 0x14($sp)
    jal GetMateriaLevel
     addu $a0, $s0, $zero
    lbu $v1, %gp_rel(materia_info_only)($gp)
    nop
    beq $v1, $zero, .L8001A26C
     addu $a1, $v0, $zero
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lw $a0, %gp_rel(materia_info)($gp)
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sb $v1, 0x1A($a0)
    sb $a1, 0x1B($a0)
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x57
    beq $v1, $v0, .L8001A264
     slti $v0, $v1, 0x58
    beq $v0, $zero, .L8001A250
     ori $v0, $zero, 0x51
    beq $v1, $v0, .L8001A268
     ori $v0, $zero, 0xF
    j .L8001A26C
     nop
.L8001A250:
    ori $v0, $zero, 0x63
    beq $v1, $v0, .L8001A268
     ori $v0, $zero, 0xF
    j .L8001A26C
     nop
.L8001A264:
    ori $v0, $zero, 0x10
.L8001A268:
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A26C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A280 DescribePercentSupport
# WHAT IT DOES: Tells the menus the effect of a support materia of way 2.
# HOW: The amount is ten for each level. The effects 84 and 85 are counted in uses, the others not.
# Entry: the materia and its AP. Exit: the record for the menus and effect 15 or 16.
.section .text.DescribePercentSupport, "ax", @progbits
.globl DescribePercentSupport
DescribePercentSupport:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    andi $s0, $a0, 0xFF
    sw $ra, 0x14($sp)
    jal GetMateriaLevel
     addu $a0, $s0, $zero
    lbu $v1, %gp_rel(materia_info_only)($gp)
    nop
    beq $v1, $zero, .L8001A370
     addu $a1, $v0, $zero
    sll $v1, $s0, 2
    addu $v1, $v1, $s0
    sll $v1, $v1, 2
    lw $a0, %gp_rel(materia_info)($gp)
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x1A($a0)
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 1
    sb $v0, 0x1B($a0)
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addiu $v1, $v0, -0x54
    sltiu $v0, $v1, 0x11
    beq $v0, $zero, .L8001A370
     sll $v0, $v1, 2
    lui $at, %hi(D_80010258)
    addiu $at, $at, %lo(D_80010258)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L8001A320:
    j .L8001A36C
     ori $v0, $zero, 0x10
.L8001A328:
    j .L8001A36C
     ori $v0, $zero, 0x10
.L8001A330:
    j .L8001A36C
     ori $v0, $zero, 0x10
.L8001A338:
    j .L8001A36C
     ori $v0, $zero, 0x10
.L8001A340:
    j .L8001A36C
     ori $v0, $zero, 0x10
.L8001A348:
    j .L8001A36C
     ori $v0, $zero, 0x10
.L8001A350:
    j .L8001A36C
     ori $v0, $zero, 0x10
.L8001A358:
    j .L8001A36C
     ori $v0, $zero, 0x10
.L8001A360:
    j .L8001A36C
     ori $v0, $zero, 0x10
.L8001A368:
    ori $v0, $zero, 0xF
.L8001A36C:
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A370:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table main 80010258 D_80010258
.section .rodata.D_80010258, "a", @progbits
.globl D_80010258
D_80010258:
    .word .L8001A368
    .word .L8001A368
    .word .L8001A340
    .word .L8001A370
    .word .L8001A328
    .word .L8001A330
    .word .L8001A338
    .word .L8001A370
    .word .L8001A348
    .word .L8001A350
    .word .L8001A358
    .word .L8001A360
    .word .L8001A370
    .word .L8001A370
    .word .L8001A370
    .word .L8001A370
    .word .L8001A320

# @routine main 8001A384 DescribeMegaAllMateria
# WHAT IT DOES: Tells the menus what a materia of kind 4 does.
# HOW: Applying it is left to a routine that runs when the lists are complete.
# Entry: the materia and its AP. Exit: effect 11 for the menus.
.section .text.DescribeMegaAllMateria, "ax", @progbits
.globl DescribeMegaAllMateria
DescribeMegaAllMateria:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal GetMateriaLevel
     andi $a0, $a0, 0xFF
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    beq $v0, $zero, .L8001A3A8
     ori $v0, $zero, 0xB
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A3A8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A3B8 ApplyEnemySkillMateria
# WHAT IT DOES: Gives the member the enemy skills that the materia has learned.
# HOW: Instead of AP this materia has a bit for each of the 24 skills. Their attacks begin at 72.
# Entry: the way and the materia, which nothing uses, the skills. Exit: the spell lines from 72 on and
#      command 13, or effect 8 for the menus.
.section .text.ApplyEnemySkillMateria, "ax", @progbits
.globl ApplyEnemySkillMateria
ApplyEnemySkillMateria:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L8001A420
     sw $s0, 0x10($sp)
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    and $s1, $a2, $v0
    addu $s0, $zero, $zero
    andi $v0, $s1, 0x1
.L8001A3E4:
    beq $v0, $zero, .L8001A400
     sra $s1, $s1, 1
    addiu $a1, $s0, 0x48
    andi $a0, $s0, 0xFF
    andi $a1, $a1, 0xFF
    jal WriteMagicEntry
     addu $a2, $a1, $zero
.L8001A400:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x18
    bne $v0, $zero, .L8001A3E4
     andi $v0, $s1, 0x1
    jal CollectCommand
     ori $a0, $zero, 0xD
    j .L8001A428
     nop
.L8001A420:
    ori $v0, $zero, 0x8
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A428:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001A440 ApplyMasterCommandMateria
# WHAT IT DOES: Gives the member all commands that command materia have.
# HOW: The commands 5 to 7 and 9 to 12.
# Entry: nothing. Exit: the new commands, or effect 5 for the menus.
.section .text.ApplyMasterCommandMateria, "ax", @progbits
.globl ApplyMasterCommandMateria
ApplyMasterCommandMateria:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L8001A490
     sw $ra, 0x10($sp)
    jal CollectCommand
     ori $a0, $zero, 0x5
    jal CollectCommand
     ori $a0, $zero, 0x6
    jal CollectCommand
     ori $a0, $zero, 0x7
    jal CollectCommand
     ori $a0, $zero, 0x9
    jal CollectCommand
     ori $a0, $zero, 0xA
    jal CollectCommand
     ori $a0, $zero, 0xB
    jal CollectCommand
     ori $a0, $zero, 0xC
    j .L8001A498
     nop
.L8001A490:
    ori $v0, $zero, 0x5
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A498:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A4A8 ApplyMasterMagicMateria
# WHAT IT DOES: Gives the member all magic.
# HOW: Adds the 56 spells and the command for them.
# Entry: nothing. Exit: the new spells and commands, or effect 6 for the menus.
.section .text.ApplyMasterMagicMateria, "ax", @progbits
.globl ApplyMasterMagicMateria
ApplyMasterMagicMateria:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bne $v0, $zero, .L8001A4FC
     sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
.L8001A4C0:
    jal CollectSpell
     andi $a0, $s0, 0xFF
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x38
    bne $v0, $zero, .L8001A4C0
     nop
    jal CollectCommand
     ori $a0, $zero, 0x2
    lbu $v0, %gp_rel(magic_command_state)($gp)
    nop
    bne $v0, $zero, .L8001A504
     ori $v0, $zero, 0x1
    sb $v0, %gp_rel(magic_command_state)($gp)
    j .L8001A504
     nop
.L8001A4FC:
    ori $v0, $zero, 0x6
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A504:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A518 ApplyMasterSummonMateria
# WHAT IT DOES: Gives the member all summons, as often as wanted.
# HOW: 255 uses mean no end. The spell lines are filled at once, then the command is added.
# Entry: nothing. Exit: the summons and commands, or effect 7 for the menus.
.section .text.ApplyMasterSummonMateria, "ax", @progbits
.globl ApplyMasterSummonMateria
ApplyMasterSummonMateria:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bne $v0, $zero, .L8001A598
     sw $s0, 0x10($sp)
    ori $v1, $zero, 0xFF
    ori $s0, $zero, 0xF
    lui $v0, %hi(D_800694C3)
    addiu $v0, $v0, %lo(D_800694C3)
.L8001A53C:
    sb $v1, 0x0($v0)
    addiu $s0, $s0, -0x1
    bgez $s0, .L8001A53C
     addiu $v0, $v0, -0x1
    ori $s0, $zero, 0x38
    addiu $a0, $s0, -0x38
.L8001A554:
    andi $a0, $a0, 0xFF
    andi $a1, $s0, 0xFF
    jal WriteMagicEntry
     addu $a2, $a1, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x48
    bne $v0, $zero, .L8001A554
     addiu $a0, $s0, -0x38
    jal CollectCommand
     ori $a0, $zero, 0x3
    lbu $v0, %gp_rel(summon_command_state)($gp)
    nop
    bne $v0, $zero, .L8001A5A0
     ori $v0, $zero, 0x1
    sb $v0, %gp_rel(summon_command_state)($gp)
    j .L8001A5A0
     nop
.L8001A598:
    ori $v0, $zero, 0x7
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A5A0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A5B4 ApplyIndependentMateria
# WHAT IT DOES: Applies an independent materia.
# HOW: The way says which routine: 0 a flag, 2 a percentage by level, 4 the best percentage reached,
#      3 a special one.
# Entry: the way, the materia and its AP. Exit: nothing.
.section .text.ApplyIndependentMateria, "ax", @progbits
.globl ApplyIndependentMateria
ApplyIndependentMateria:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    andi $s1, $a1, 0xFF
    addu $a0, $s1, $zero
    sw $ra, 0x1C($sp)
    jal GetMateriaLevel
     addu $a1, $s2, $zero
    addu $a0, $v0, $zero
    andi $s0, $s0, 0xFF
    ori $v0, $zero, 0x2
    beq $s0, $v0, .L8001A638
     slti $v0, $s0, 0x3
    beq $v0, $zero, .L8001A60C
     nop
    beq $s0, $zero, .L8001A628
     addu $a0, $s1, $zero
    j .L8001A668
     nop
.L8001A60C:
    ori $v0, $zero, 0x3
    beq $s0, $v0, .L8001A65C
     ori $v0, $zero, 0x4
    beq $s0, $v0, .L8001A64C
     addu $a0, $s1, $zero
    j .L8001A668
     nop
.L8001A628:
    jal ApplyFlagMateria
     addu $a1, $s2, $zero
    j .L8001A668
     nop
.L8001A638:
    addu $a0, $s1, $zero
    jal ApplyPercentMateria
     addu $a1, $s2, $zero
    j .L8001A668
     nop
.L8001A64C:
    jal ApplyCoverMateria
     addu $a1, $s2, $zero
    j .L8001A668
     nop
.L8001A65C:
    andi $a0, $a0, 0xFF
    jal ApplyVariantThreeMateria
     addu $a1, $s1, $zero
.L8001A668:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001A684 ApplyFlagMateria
# WHAT IT DOES: Applies the independent materia that only set a flag.
# HOW: Effect 98 changes HP and MP over, bit 3. Effect 12 is bit 0, which the party keeps for the time
#      under water.
# Entry: the materia and its AP. Exit: the member's flags, or effect 17 for the menus.
.section .text.ApplyFlagMateria, "ax", @progbits
.globl ApplyFlagMateria
ApplyFlagMateria:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    andi $s0, $a0, 0xFF
    sw $ra, 0x14($sp)
    jal GetMateriaLevel
     addu $a0, $s0, $zero
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    bne $v0, $zero, .L8001A720
     sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $a0, $v0, 2
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x62
    bne $v1, $v0, .L8001A6FC
     ori $v0, $zero, 0xC
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    lbu $v0, 0x23($v1)
    nop
    ori $v0, $v0, 0x8
    sb $v0, 0x23($v1)
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xC
.L8001A6FC:
    bne $v1, $v0, .L8001A76C
     nop
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    lbu $v0, 0x23($v1)
    nop
    ori $v0, $v0, 0x1
    j .L8001A76C
     sb $v0, 0x23($v1)
.L8001A720:
    addu $v0, $v0, $s0
    sll $a0, $v0, 2
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x62
    bne $v1, $v0, .L8001A760
     ori $v0, $zero, 0xC
    ori $v0, $zero, 0x11
    sb $v0, %gp_rel(materia_effect_kind)($gp)
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xC
.L8001A760:
    bne $v1, $v0, .L8001A76C
     ori $v0, $zero, 0x11
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A76C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A780 ApplyPercentMateria
# WHAT IT DOES: Applies the independent materia that raise one of the member's values.
# HOW: The first value says which percentage, the one for the level how much. Materia 13 is a reaction.
# Entry: the materia and its AP. Exit: the percentages, or the record for the menus and effect 4.
.section .text.ApplyPercentMateria, "ax", @progbits
.globl ApplyPercentMateria
ApplyPercentMateria:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    andi $s0, $a0, 0xFF
    sw $ra, 0x14($sp)
    jal GetMateriaLevel
     addu $a0, $s0, $zero
    addu $a1, $v0, $zero
    ori $v0, $zero, 0xD
    bne $s0, $v0, .L8001A7B8
     andi $a0, $a1, 0xFF
    jal ApplyCounterAttackMateria
     ori $a1, $zero, 0xD
    j .L8001A860
     nop
.L8001A7B8:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    bne $v0, $zero, .L8001A818
     sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    lui $v1, %hi(stat_percents)
    addiu $v1, $v1, %lo(stat_percents)
    sll $a0, $a0, 1
    addu $a0, $a0, $v1
    lui $v1, %hi(D_800730DE)
    addiu $v1, $v1, %lo(D_800730DE)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a1
    lbu $v0, 0x0($v0)
    lhu $v1, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    j .L8001A860
     sh $v0, 0x0($a0)
.L8001A818:
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lw $a0, %gp_rel(materia_info)($gp)
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sb $v1, 0x1A($a0)
    lui $v1, %hi(D_800730DE)
    addiu $v1, $v1, %lo(D_800730DE)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a1
    lbu $v0, 0x0($v0)
    nop
    sb $v0, 0x1B($a0)
    ori $v0, $zero, 0x4
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A860:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A874 ApplyCoverMateria
# WHAT IT DOES: Applies the independent materia that raise a value only at some of their levels.
# HOW: Goes down from the level to the first one with a value. Without any the amount is not set.
# Entry: the materia and its AP. Exit: the percentages, or the record for the menus and effect 13.
.section .text.ApplyCoverMateria, "ax", @progbits
.globl ApplyCoverMateria
ApplyCoverMateria:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    andi $s0, $s1, 0xFF
    addu $a0, $s0, $zero
    sw $ra, 0x1C($sp)
    jal GetMateriaLevel
     sw $s2, 0x18($sp)
    addu $a0, $v0, $zero
    blez $a0, .L8001A8D8
     sll $v0, $s0, 2
    ori $a1, $zero, 0xFF
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $v1, %hi(D_800730DE)
    addiu $v1, $v1, %lo(D_800730DE)
    addu $v0, $v0, $v1
    addu $v1, $a0, $v0
.L8001A8C0:
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a1, .L8001A928
     addiu $a0, $a0, -0x1
    bgtz $a0, .L8001A8C0
     addiu $v1, $v1, -0x1
.L8001A8D8:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    bne $v0, $zero, .L8001A930
     andi $v1, $s1, 0xFF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $v0, %hi(stat_percents)
    addiu $v0, $v0, %lo(stat_percents)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $v0, $s2
    j .L8001A964
     sh $v0, 0x0($v1)
.L8001A928:
    j .L8001A8D8
     addu $s2, $v0, $zero
.L8001A930:
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lw $v1, %gp_rel(materia_info)($gp)
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x1A($v1)
    ori $v0, $zero, 0xD
    sb $s2, 0x1B($v1)
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A964:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001A980 ApplyPartyMateria
# WHAT IT DOES: Applies a materia of kind 1, which works for the whole party outside battles.
# HOW: Way 4 has the routine that knows the materia for fewer battles.
# Entry: the way, the materia and its AP. Exit: nothing.
.section .text.ApplyPartyMateria, "ax", @progbits
.globl ApplyPartyMateria
ApplyPartyMateria:
    addiu $sp, $sp, -0x18
    andi $a0, $a0, 0xFF
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L8001A9B0
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x4
    bne $a0, $v0, .L8001A9BC
     andi $a0, $a1, 0xFF
    jal ApplyEncounterMateria
     addu $a1, $a2, $zero
    j .L8001A9BC
     nop
.L8001A9B0:
    andi $a0, $a1, 0xFF
    jal ApplyPartyRateMateria
     addu $a1, $a2, $zero
.L8001A9BC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A9CC ApplyPartyRateMateria
# WHAT IT DOES: Applies the materia for more gil, more battles, chocobos and first strikes.
# HOW: The first value says which of the four, the best one reached how much. First strikes stop at 85,
#      and that materia at level 5 sets preemptive_at_top_level.
# Entry: the materia and its AP. Exit: the party's bonuses, or the record for the menus and effect 10.
.section .text.ApplyPartyRateMateria, "ax", @progbits
.globl ApplyPartyRateMateria
ApplyPartyRateMateria:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    andi $s0, $s1, 0xFF
    addu $a0, $s0, $zero
    sw $ra, 0x1C($sp)
    jal GetMateriaLevel
     sw $s2, 0x18($sp)
    addu $a1, $v0, $zero
    blez $a1, .L8001AA34
     addu $a0, $a1, $zero
    ori $a2, $zero, 0xFF
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $v1, %hi(D_800730DE)
    addiu $v1, $v1, %lo(D_800730DE)
    addu $v0, $v0, $v1
    addu $v1, $a1, $v0
.L8001AA1C:
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a2, .L8001AAC4
     addiu $a0, $a0, -0x1
    bgtz $a0, .L8001AA1C
     addiu $v1, $v1, -0x1
.L8001AA34:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    bne $v0, $zero, .L8001AACC
     andi $v1, $s1, 0xFF
    andi $a0, $s1, 0xFF
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $v0, %hi(materia_party_bonuses)
    addiu $v0, $v0, %lo(materia_party_bonuses)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $v0, $s2
    sh $v0, 0x0($v1)
    ori $v0, $zero, 0xA
    bne $a0, $v0, .L8001AB00
     nop
    lh $v0, %gp_rel(D_80062E72)($gp)
    nop
    slti $v0, $v0, 0x56
    bne $v0, $zero, .L8001AAB0
     ori $v0, $zero, 0x5
    ori $v0, $zero, 0x55
    sh $v0, %gp_rel(D_80062E72)($gp)
    ori $v0, $zero, 0x5
.L8001AAB0:
    bne $a1, $v0, .L8001AB00
     ori $v0, $zero, 0x1
    sb $v0, %gp_rel(preemptive_at_top_level)($gp)
    j .L8001AB00
     nop
.L8001AAC4:
    j .L8001AA34
     addu $s2, $v0, $zero
.L8001AACC:
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lw $v1, %gp_rel(materia_info)($gp)
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x1A($v1)
    ori $v0, $zero, 0xA
    sb $a1, 0x1B($v1)
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001AB00:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001AB1C ApplyEncounterMateria
# WHAT IT DOES: As the routine before, but materia 7 counts for fewer battles.
# HOW: Its amount has a sum of its own. The menus are told the other amount, which materia 7 leaves
#      unset.
# Entry: the materia and its AP. Exit: the party's bonuses, or the record for the menus and effect 9.
.section .text.ApplyEncounterMateria, "ax", @progbits
.globl ApplyEncounterMateria
ApplyEncounterMateria:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    andi $s0, $s1, 0xFF
    addu $a0, $s0, $zero
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    jal GetMateriaLevel
     sw $s2, 0x18($sp)
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x7
    bne $s0, $v0, .L8001AB9C
     addu $a0, $v1, $zero
    blez $a0, .L8001ABD8
     nop
    ori $a1, $zero, 0xFF
    lui $v0, %hi(D_8007316A)
    addiu $v0, $v0, %lo(D_8007316A)
    addu $v1, $a0, $v0
.L8001AB6C:
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a1, .L8001AB8C
     addiu $a0, $a0, -0x1
    bgtz $a0, .L8001AB6C
     addiu $v1, $v1, -0x1
    j .L8001ABD8
     nop
.L8001AB8C:
    j .L8001ABD8
     addu $s3, $v0, $zero
.L8001AB94:
    j .L8001ABD8
     addu $s2, $v0, $zero
.L8001AB9C:
    blez $a0, .L8001ABD8
     sll $v0, $s0, 2
    ori $a1, $zero, 0xFF
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $v1, %hi(D_800730DE)
    addiu $v1, $v1, %lo(D_800730DE)
    addu $v0, $v0, $v1
    addu $v1, $a0, $v0
.L8001ABC0:
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a1, .L8001AB94
     addiu $a0, $a0, -0x1
    bgtz $a0, .L8001ABC0
     addiu $v1, $v1, -0x1
.L8001ABD8:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    bne $v0, $zero, .L8001AC48
     andi $v1, $s1, 0xFF
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L8001AC0C
     sll $v0, $v1, 2
    lhu $v0, %gp_rel(materia_encounter_less)($gp)
    nop
    addu $v0, $v0, $s3
    sh $v0, %gp_rel(materia_encounter_less)($gp)
    j .L8001AC7C
     nop
.L8001AC0C:
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $v0, %hi(materia_party_bonuses)
    addiu $v0, $v0, %lo(materia_party_bonuses)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $v0, $s2
    j .L8001AC7C
     sh $v0, 0x0($v1)
.L8001AC48:
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lw $v1, %gp_rel(materia_info)($gp)
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x1A($v1)
    ori $v0, $zero, 0x9
    sb $s2, 0x1B($v1)
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001AC7C:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8001AC9C GetMateriaLevel
# WHAT IT DOES: Tells the level a materia has with its AP.
# HOW: Looks from the highest threshold down; they are in hundreds, and 0xFFFF is none. The number of
#      levels is counted too. For the menus the AP that are missing are worked out, 0 at the top.
# Entry: the materia, its AP. Exit: the level; materia_level_count, and the record for the menus.
.section .text.GetMateriaLevel, "ax", @progbits
.globl GetMateriaLevel
GetMateriaLevel:
    ori $t0, $zero, 0x1
    ori $a3, $zero, 0x3
    ori $t1, $zero, 0xFFFF
    andi $v0, $a0, 0xFF
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(D_800730D6)
    addiu $v0, $v0, %lo(D_800730D6)
    addu $v1, $v1, $v0
.L8001ACC4:
    lhu $a2, 0x0($v1)
    nop
    beq $a2, $t1, .L8001ACF4
     addiu $v1, $v1, -0x2
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    slt $v0, $a1, $v0
    beq $v0, $zero, .L8001ADBC
     nop
.L8001ACF4:
    addiu $a3, $a3, -0x1
    bgez $a3, .L8001ACC4
     nop
.L8001AD00:
    ori $v0, $zero, 0x1
    sw $v0, %gp_rel(materia_level_count)($gp)
    addu $a3, $zero, $zero
    ori $a2, $zero, 0xFFFF
    andi $v1, $a0, 0xFF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(materia_records)
    addiu $v1, $v1, %lo(materia_records)
    addu $v1, $v0, $v1
.L8001AD2C:
    lhu $v0, 0x0($v1)
    nop
    beq $v0, $a2, .L8001AD4C
     addiu $v1, $v1, 0x2
    lw $v0, %gp_rel(materia_level_count)($gp)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, %gp_rel(materia_level_count)($gp)
.L8001AD4C:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x4
    bne $v0, $zero, .L8001AD2C
     nop
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    beq $v0, $zero, .L8001AE00
     nop
    andi $v0, $a0, 0xFF
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $a0, %hi(D_800730CE)
    addiu $a0, $a0, %lo(D_800730CE)
    sll $v0, $t0, 1
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    ori $v0, $zero, 0xFFFF
    beq $v1, $v0, .L8001ADB0
     nop
    lw $v0, %gp_rel(materia_level_count)($gp)
    nop
    bne $t0, $v0, .L8001ADC4
     sll $v0, $v1, 1
.L8001ADB0:
    sw $zero, %gp_rel(materia_ap_missing)($gp)
    j .L8001ADDC
     nop
.L8001ADBC:
    j .L8001AD00
     addiu $t0, $a3, 0x2
.L8001ADC4:
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sw $v0, %gp_rel(materia_ap_missing)($gp)
.L8001ADDC:
    lw $v0, %gp_rel(materia_info)($gp)
    nop
    sb $t0, 0x0($v0)
    lbu $v1, %gp_rel(materia_level_count)($gp)
    nop
    sb $v1, 0x1($v0)
    lw $v1, %gp_rel(materia_ap_missing)($gp)
    nop
    sw $v1, 0x4($v0)
.L8001AE00:
    jr $ra
     addu $v0, $t0, $zero
