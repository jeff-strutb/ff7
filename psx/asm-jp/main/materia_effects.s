# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8001966C ApplyMegaAllMateria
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
    lui $at, %hi(D_80072F45)
    addiu $at, $at, %lo(D_80072F45)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    ori $v1, $zero, 0x4
    andi $v0, $v0, 0xF
    bne $v0, $v1, .L80019784
     srl $a1, $a0, 8
    jal GetMateriaLevel
     addu $a0, $a2, $zero
    addu $a1, $v0, $zero
    addu $a0, $zero, $zero
    ori $a2, $zero, 0xFF
.L800196B8:
    lw $v0, %gp_rel(member_stats)($gp)
    sll $v1, $a0, 3
    addu $v1, $v0, $v1
    lbu $v0, 0x108($v1)
    nop
    beq $v0, $a2, .L800196E4
     addiu $a0, $a0, 0x1
    lbu $v0, 0x10A($v1)
    nop
    addu $v0, $v0, $a1
    sb $v0, 0x10A($v1)
.L800196E4:
    slti $v0, $a0, 0x38
    bne $v0, $zero, .L800196B8
     ori $a3, $zero, 0xFF
    lui $a2, %hi(D_800101E8)
    addiu $a2, $a2, %lo(D_800101E8)
    addu $a0, $zero, $zero
.L800196FC:
    lw $v0, %gp_rel(member_stats)($gp)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x4C($v0)
    nop
    beq $v0, $a3, .L80019754
     addiu $v1, $v0, -0x5
    sltiu $v0, $v1, 0xD
    beq $v0, $zero, .L80019754
     sll $v0, $v1, 2
    addu $v0, $v0, $a2
    lw $v0, 0x0($v0)
    nop
    jr $v0
     nop
.L80019738:
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    addu $v1, $v1, $a0
    lbu $v0, 0x50($v1)
    nop
    addu $v0, $v0, $a1
    sb $v0, 0x50($v1)
.L80019754:
    addiu $a0, $a0, 0x6
    slti $v0, $a0, 0x60
    bne $v0, $zero, .L800196FC
     nop
    lw $v0, %gp_rel(member_stats)($gp)
    nop
    lbu $v1, 0x4C($v0)
    ori $v0, $zero, 0x1A
    beq $v1, $v0, .L80019784
     ori $a0, $zero, 0x18
    jal WriteMenuCommand
     addu $a1, $zero, $zero
.L80019784:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table main 800101E8 D_800101E8
.section .rodata.D_800101E8, "a", @progbits
.globl D_800101E8
D_800101E8:
    .word .L80019738
    .word .L80019738
    .word .L80019754
    .word .L80019754
    .word .L80019738
    .word .L80019738
    .word .L80019738
    .word .L80019754
    .word .L80019754
    .word .L80019754
    .word .L80019754
    .word .L80019754
    .word .L80019738

# @routine main 80019794 ApplyMateria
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
    beq $v0, $zero, .L800197DC
     sw $s0, 0x10($sp)
    lw $a3, %gp_rel(materia_info)($gp)
    addu $v1, $zero, $zero
    andi $v0, $v1, 0xFF
.L800197BC:
    sll $v0, $v0, 1
    addu $v0, $v0, $a3
    sh $zero, 0xA($v0)
    addiu $v1, $v1, 0x1
    andi $v0, $v1, 0xFF
    sltiu $v0, $v0, 0x8
    bne $v0, $zero, .L800197BC
     andi $v0, $v1, 0xFF
.L800197DC:
    addu $s1, $a0, $zero
    andi $s0, $s1, 0xFF
    ori $v0, $zero, 0xFF
    beq $s0, $v0, .L80019938
     srl $s2, $a0, 8
    jal ApplyMateriaStatChanges
     addu $a0, $s0, $zero
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_80072F45)
    addiu $at, $at, %lo(D_80072F45)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    srl $a0, $v0, 4
    andi $v1, $v0, 0xF
    sltiu $v0, $v1, 0xD
    beq $v0, $zero, .L80019938
     sll $v0, $v1, 2
    lui $at, %hi(D_80010220)
    addiu $at, $at, %lo(D_80010220)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L80019848:
    andi $a1, $s1, 0xFF
    jal ApplyIndependentMateria
     addu $a2, $s2, $zero
    j .L80019938
     nop
.L8001985C:
    andi $a1, $s1, 0xFF
    jal ApplyPartyMateria
     addu $a2, $s2, $zero
    j .L80019938
     nop
.L80019870:
    andi $a1, $s1, 0xFF
    jal ApplyAttackMateria
     addu $a2, $s2, $zero
    j .L80019938
     nop
.L80019884:
    andi $a1, $s1, 0xFF
    jal ApplyDoubleCommandMateria
     addu $a2, $s2, $zero
    j .L80019938
     nop
.L80019898:
    andi $a0, $s1, 0xFF
    jal DescribeMegaAllMateria
     addu $a1, $s2, $zero
    j .L80019938
     nop
.L800198AC:
    andi $a1, $s1, 0xFF
    jal DescribeSupportMateria
     addu $a2, $s2, $zero
    j .L80019938
     nop
.L800198C0:
    andi $a0, $s1, 0xFF
    jal ApplyCommandMateria
     addu $a1, $s2, $zero
    j .L80019938
     nop
.L800198D4:
    andi $a1, $s1, 0xFF
    jal ApplyEnemySkillMateria
     addu $a2, $s2, $zero
    j .L80019938
     nop
.L800198E8:
    jal ApplyMasterCommandMateria
     nop
    j .L80019938
     nop
.L800198F8:
    andi $a0, $s1, 0xFF
    jal ApplyMagicMateria
     addu $a1, $s2, $zero
    j .L80019938
     nop
.L8001990C:
    jal ApplyMasterMagicMateria
     nop
    j .L80019938
     nop
.L8001991C:
    andi $a0, $s1, 0xFF
    jal ApplySummonMateria
     addu $a1, $s2, $zero
    j .L80019938
     nop
.L80019930:
    jal ApplyMasterSummonMateria
     nop
.L80019938:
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
    .word .L80019848
    .word .L8001985C
    .word .L80019870
    .word .L80019884
    .word .L80019898
    .word .L800198AC
    .word .L800198C0
    .word .L800198D4
    .word .L800198E8
    .word .L800198F8
    .word .L8001990C
    .word .L8001991C
    .word .L80019930

# @routine main 80019954 ApplyMateriaStatChanges
# WHAT IT DOES: Adds the changes that a materia makes to strength, vitality, magic, spirit, dexterity,
#      luck, HP and MP.
# HOW: The materia names a row of a table; 255 is none. For the menus the row is copied.
# Entry: the materia. Exit: the sums, or the record for the menus.
.section .text.ApplyMateriaStatChanges, "ax", @progbits
.globl ApplyMateriaStatChanges
ApplyMateriaStatChanges:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    bne $v0, $zero, .L80019B5C
     andi $v0, $a0, 0xFF
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $a1, $v1, 2
    lui $at, %hi(D_80072F40)
    addiu $at, $at, %lo(D_80072F40)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80019CF0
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
    lui $at, %hi(D_80072F40)
    addiu $at, $at, %lo(D_80072F40)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $v1, %hi(D_80069392)
    lhu $v1, %lo(D_80069392)($v1)
    sll $v0, $v0, 4
    lui $at, %hi(D_80048E9A)
    addiu $at, $at, %lo(D_80048E9A)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addu $v1, $v1, $v0
    lui $at, %hi(D_80069392)
    sh $v1, %lo(D_80069392)($at)
    lui $at, %hi(D_80072F40)
    addiu $at, $at, %lo(D_80072F40)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $v1, %hi(D_80069394)
    lhu $v1, %lo(D_80069394)($v1)
    sll $v0, $v0, 4
    lui $at, %hi(D_80048E9C)
    addiu $at, $at, %lo(D_80048E9C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addu $v1, $v1, $v0
    lui $at, %hi(D_80069394)
    sh $v1, %lo(D_80069394)($at)
    lui $at, %hi(D_80072F40)
    addiu $at, $at, %lo(D_80072F40)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $v1, %hi(D_80069396)
    lhu $v1, %lo(D_80069396)($v1)
    sll $v0, $v0, 4
    lui $at, %hi(D_80048E9E)
    addiu $at, $at, %lo(D_80048E9E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addu $v1, $v1, $v0
    lui $at, %hi(D_80069396)
    sh $v1, %lo(D_80069396)($at)
    lui $at, %hi(D_80072F40)
    addiu $at, $at, %lo(D_80072F40)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $v1, %hi(D_80069398)
    lhu $v1, %lo(D_80069398)($v1)
    sll $v0, $v0, 4
    lui $at, %hi(D_80048EA0)
    addiu $at, $at, %lo(D_80048EA0)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addu $v1, $v1, $v0
    lui $at, %hi(D_80069398)
    sh $v1, %lo(D_80069398)($at)
    lui $at, %hi(D_80072F40)
    addiu $at, $at, %lo(D_80072F40)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $v1, %hi(D_8006939A)
    lhu $v1, %lo(D_8006939A)($v1)
    sll $v0, $v0, 4
    lui $at, %hi(D_80048EA2)
    addiu $at, $at, %lo(D_80048EA2)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $a0, %hi(D_80069388)
    addiu $a0, $a0, %lo(D_80069388)
    addu $v1, $v1, $v0
    lui $at, %hi(D_8006939A)
    sh $v1, %lo(D_8006939A)($at)
    lui $at, %hi(D_80072F40)
    addiu $at, $at, %lo(D_80072F40)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lhu $v0, 0x0($a0)
    sll $v1, $v1, 4
    lui $at, %hi(D_80048EA4)
    addiu $at, $at, %lo(D_80048EA4)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lui $at, %hi(D_80072F40)
    addiu $at, $at, %lo(D_80072F40)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $v1, %hi(D_8006938A)
    lhu $v1, %lo(D_8006938A)($v1)
    sll $v0, $v0, 4
    lui $at, %hi(D_80048EA6)
    addiu $at, $at, %lo(D_80048EA6)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addu $v1, $v1, $v0
    lui $at, %hi(D_8006938A)
    sh $v1, %lo(D_8006938A)($at)
    j .L80019CF0
     nop
.L80019B5C:
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $a0, $v1, 2
    lui $at, %hi(D_80072F40)
    addiu $at, $at, %lo(D_80072F40)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80019CF0
     sll $v0, $v1, 4
    lw $v1, %gp_rel(materia_info)($gp)
    lui $at, %hi(materia_stat_changes)
    addiu $at, $at, %lo(materia_stat_changes)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xA($v1)
    lui $at, %hi(D_80072F40)
    addiu $at, $at, %lo(D_80072F40)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_80048E9A)
    addiu $at, $at, %lo(D_80048E9A)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xC($v1)
    lui $at, %hi(D_80072F40)
    addiu $at, $at, %lo(D_80072F40)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_80048E9C)
    addiu $at, $at, %lo(D_80048E9C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xE($v1)
    lui $at, %hi(D_80072F40)
    addiu $at, $at, %lo(D_80072F40)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_80048E9E)
    addiu $at, $at, %lo(D_80048E9E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x10($v1)
    lui $at, %hi(D_80072F40)
    addiu $at, $at, %lo(D_80072F40)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_80048EA0)
    addiu $at, $at, %lo(D_80048EA0)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x12($v1)
    lui $at, %hi(D_80072F40)
    addiu $at, $at, %lo(D_80072F40)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_80048EA2)
    addiu $at, $at, %lo(D_80048EA2)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x14($v1)
    lui $at, %hi(D_80072F40)
    addiu $at, $at, %lo(D_80072F40)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_80048EA4)
    addiu $at, $at, %lo(D_80048EA4)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x16($v1)
    lui $at, %hi(D_80072F40)
    addiu $at, $at, %lo(D_80072F40)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_80048EA6)
    addiu $at, $at, %lo(D_80048EA6)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x18($v1)
.L80019CF0:
    jr $ra
     nop

# @routine main 80019CF8 ApplyAttackMateria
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
    bne $s0, $v0, .L80019D38
     andi $a0, $a0, 0xFF
    jal ReplaceAttackCommand
     addu $a1, $s1, $zero
.L80019D38:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80019D50 ApplyVariantThreeMateria
# WHAT IT DOES: Applies the independent materia of way 3.
# HOW: Only materia 11 is known here.
# Entry: the level, the materia. Exit: nothing.
.section .text.ApplyVariantThreeMateria, "ax", @progbits
.globl ApplyVariantThreeMateria
ApplyVariantThreeMateria:
    addiu $sp, $sp, -0x18
    andi $a1, $a1, 0xFF
    ori $v0, $zero, 0xB
    bne $a1, $v0, .L80019D6C
     sw $ra, 0x10($sp)
    jal ApplyLongRangeMateria
     andi $a0, $a0, 0xFF
.L80019D6C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80019D7C ApplyCounterAttackMateria
# WHAT IT DOES: Adds the reaction of materia 13: a blow is answered with command 9.
# HOW: The chance is the materia's value for its level.
# Entry: the level, the materia. Exit: one reaction more, or 18 as the effect for the menus.
.section .text.ApplyCounterAttackMateria, "ax", @progbits
.globl ApplyCounterAttackMateria
ApplyCounterAttackMateria:
    addu $a3, $a0, $zero
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    bne $v0, $zero, .L80019E18
     addu $a2, $a1, $zero
    lw $a0, %gp_rel(reaction_count)($gp)
    ori $v0, $zero, 0x8
    beq $a0, $v0, .L80019E20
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
    lui $v1, %hi(D_80072F46)
    addiu $v1, $v1, %lo(D_80072F46)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a1
    lw $v1, %gp_rel(member_stats)($gp)
    lbu $v0, 0x0($v0)
    addu $v1, $v1, $a0
    j .L80019E20
     sb $v0, 0x26($v1)
.L80019E18:
    ori $v0, $zero, 0x12
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L80019E20:
    jr $ra
     nop

# @routine main 80019E28 ApplyLongRangeMateria
# WHAT IT DOES: Applies materia 11.
# HOW: Sets bit 2 of the member's flags.
# Entry: the level, which nothing uses. Exit: the flag, or 18 as the effect for the menus.
.section .text.ApplyLongRangeMateria, "ax", @progbits
.globl ApplyLongRangeMateria
ApplyLongRangeMateria:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    bne $v0, $zero, .L80019E54
     ori $v0, $zero, 0x12
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    lbu $v0, 0x23($v1)
    nop
    ori $v0, $v0, 0x4
    j .L80019E58
     sb $v0, 0x23($v1)
.L80019E54:
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L80019E58:
    jr $ra
     nop

# @routine main 80019E60 ReplaceAttackCommand
# WHAT IT DOES: Puts the best command of a materia in the attack's place.
# HOW: Goes down from the level to the first that gives a command. For the menus all five are listed
#      and the one in use is marked, which at the last level is one place earlier.
# Entry: the level, the materia. Exit: the first command, or the record for the menus and effect 19.
.section .text.ReplaceAttackCommand, "ax", @progbits
.globl ReplaceAttackCommand
ReplaceAttackCommand:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    bne $v0, $zero, .L80019EF4
     addu $a2, $zero, $zero
    andi $v0, $a0, 0xFF
    addiu $a2, $v0, -0x1
    blez $a2, .L80019EBC
     ori $a0, $zero, 0xFF
    andi $v0, $a1, 0xFF
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(D_80072F46)
    addiu $v0, $v0, %lo(D_80072F46)
    addu $v1, $v1, $v0
    addu $v1, $a2, $v1
.L80019EA0:
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a0, .L80019EBC
     nop
    addiu $a2, $a2, -0x1
    bgtz $a2, .L80019EA0
     addiu $v1, $v1, -0x1
.L80019EBC:
    andi $v1, $a1, 0xFF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_80072F46)
    addiu $v1, $v1, %lo(D_80072F46)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a2
    lbu $v0, 0x0($v0)
    nop
    lui $at, %hi(new_commands)
    sb $v0, %lo(new_commands)($at)
    j .L80019F64
     nop
.L80019EF4:
    lw $a3, %gp_rel(materia_info)($gp)
    andi $v0, $a1, 0xFF
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(D_80072F46)
    addiu $v0, $v0, %lo(D_80072F46)
    addu $v1, $v1, $v0
    addu $a1, $a3, $zero
.L80019F18:
    lbu $v0, 0x0($v1)
    addiu $v1, $v1, 0x1
    addiu $a2, $a2, 0x1
    sb $zero, 0x1B($a1)
    sb $v0, 0x1A($a1)
    slti $v0, $a2, 0x5
    bne $v0, $zero, .L80019F18
     addiu $a1, $a1, 0x2
    lbu $v0, 0x1($a3)
    andi $a0, $a0, 0xFF
    bne $v0, $a0, .L80019F4C
     addiu $v0, $a0, -0x1
    addiu $v0, $a0, -0x2
.L80019F4C:
    sll $v0, $v0, 1
    addu $v0, $a3, $v0
    ori $v1, $zero, 0x1
    sb $v1, 0x1B($v0)
    ori $v0, $zero, 0x13
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L80019F64:
    jr $ra
     nop

# @routine main 80019F6C ApplyDoubleCommandMateria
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
    bne $v1, $zero, .L8001A104
     addu $s1, $v0, $zero
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $s0, $v0, 2
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x16
    beq $v1, $v0, .L8001A040
     slti $v0, $v1, 0x17
    beq $v0, $zero, .L80019FDC
     ori $v0, $zero, 0x15
    beq $v1, $v0, .L80019FF0
     ori $s0, $zero, 0x2
    j .L8001A138
     nop
.L80019FDC:
    ori $v0, $zero, 0x17
    beq $v1, $v0, .L8001A0BC
     nop
    j .L8001A138
     nop
.L80019FF0:
    sb $s0, %gp_rel(magic_command_state)($gp)
    jal FindCollectedCommand
     ori $a0, $zero, 0x2
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L8001A014
     sll $v0, $v1, 1
    j .L8001A064
     ori $a0, $zero, 0x2
.L8001A014:
    addu $v0, $v0, $v1
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $v0
    sb $s0, 0x0($at)
    lui $at, %hi(D_8006939D)
    addiu $at, $at, %lo(D_8006939D)
    addu $at, $at, $v0
    sb $s1, 0x0($at)
    j .L8001A138
     nop
.L8001A040:
    ori $v0, $zero, 0x2
    sb $v0, %gp_rel(summon_command_state)($gp)
    jal FindCollectedCommand
     ori $a0, $zero, 0x3
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L8001A08C
     sll $v0, $v1, 1
    ori $a0, $zero, 0x3
.L8001A064:
    jal CollectCommand
     nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(D_8006939D)
    addiu $at, $at, %lo(D_8006939D)
    addu $at, $at, $v1
    sb $s1, 0x0($at)
    j .L8001A138
     nop
.L8001A08C:
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x3
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(D_8006939D)
    addiu $at, $at, %lo(D_8006939D)
    addu $at, $at, $v0
    sb $s1, 0x0($at)
    j .L8001A138
     nop
.L8001A0BC:
    jal FindCollectedCommand
     ori $a0, $zero, 0x4
    sll $v1, $v0, 1
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_8006939D)
    addiu $at, $at, %lo(D_8006939D)
    addu $at, $at, $v1
    sb $s1, 0x0($at)
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    j .L8001A138
     nop
.L8001A104:
    ori $v0, $zero, 0xE
    sb $v0, %gp_rel(materia_effect_kind)($gp)
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lw $v1, %gp_rel(materia_info)($gp)
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x1A($v1)
    sb $s1, 0x1B($v1)
.L8001A138:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001A150 DescribeSupportMateria
# WHAT IT DOES: Tells the menus what a support materia does.
# HOW: Way 2 has its values in tens, way 3 has its level.
# Entry: the way, the materia and its AP. Exit: nothing.
.section .text.DescribeSupportMateria, "ax", @progbits
.globl DescribeSupportMateria
DescribeSupportMateria:
    addiu $sp, $sp, -0x18
    andi $a0, $a0, 0xFF
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L8001A178
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x3
    beq $a0, $v0, .L8001A18C
     andi $a0, $a1, 0xFF
    j .L8001A194
     nop
.L8001A178:
    andi $a0, $a1, 0xFF
    jal DescribePercentSupport
     addu $a1, $a2, $zero
    j .L8001A194
     nop
.L8001A18C:
    jal DescribeUsesSupport
     addu $a1, $a2, $zero
.L8001A194:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A1A4 DescribeUsesSupport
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
    beq $v1, $zero, .L8001A248
     addu $a1, $v0, $zero
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lw $a0, %gp_rel(materia_info)($gp)
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sb $v1, 0x1A($a0)
    sb $a1, 0x1B($a0)
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x57
    beq $v1, $v0, .L8001A240
     slti $v0, $v1, 0x58
    beq $v0, $zero, .L8001A22C
     ori $v0, $zero, 0x51
    beq $v1, $v0, .L8001A244
     ori $v0, $zero, 0xF
    j .L8001A248
     nop
.L8001A22C:
    ori $v0, $zero, 0x63
    beq $v1, $v0, .L8001A244
     ori $v0, $zero, 0xF
    j .L8001A248
     nop
.L8001A240:
    ori $v0, $zero, 0x10
.L8001A244:
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A248:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A25C DescribePercentSupport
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
    beq $v1, $zero, .L8001A34C
     addu $a1, $v0, $zero
    sll $v1, $s0, 2
    addu $v1, $v1, $s0
    sll $v1, $v1, 2
    lw $a0, %gp_rel(materia_info)($gp)
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x1A($a0)
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 1
    sb $v0, 0x1B($a0)
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addiu $v1, $v0, -0x54
    sltiu $v0, $v1, 0x11
    beq $v0, $zero, .L8001A34C
     sll $v0, $v1, 2
    lui $at, %hi(D_80010258)
    addiu $at, $at, %lo(D_80010258)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L8001A2FC:
    j .L8001A348
     ori $v0, $zero, 0x10
.L8001A304:
    j .L8001A348
     ori $v0, $zero, 0x10
.L8001A30C:
    j .L8001A348
     ori $v0, $zero, 0x10
.L8001A314:
    j .L8001A348
     ori $v0, $zero, 0x10
.L8001A31C:
    j .L8001A348
     ori $v0, $zero, 0x10
.L8001A324:
    j .L8001A348
     ori $v0, $zero, 0x10
.L8001A32C:
    j .L8001A348
     ori $v0, $zero, 0x10
.L8001A334:
    j .L8001A348
     ori $v0, $zero, 0x10
.L8001A33C:
    j .L8001A348
     ori $v0, $zero, 0x10
.L8001A344:
    ori $v0, $zero, 0xF
.L8001A348:
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A34C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table main 80010258 D_80010258
.section .rodata.D_80010258, "a", @progbits
.globl D_80010258
D_80010258:
    .word .L8001A344
    .word .L8001A344
    .word .L8001A31C
    .word .L8001A34C
    .word .L8001A304
    .word .L8001A30C
    .word .L8001A314
    .word .L8001A34C
    .word .L8001A324
    .word .L8001A32C
    .word .L8001A334
    .word .L8001A33C
    .word .L8001A34C
    .word .L8001A34C
    .word .L8001A34C
    .word .L8001A34C
    .word .L8001A2FC

# @routine main 8001A360 DescribeMegaAllMateria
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
    beq $v0, $zero, .L8001A384
     ori $v0, $zero, 0xB
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A384:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A394 ApplyEnemySkillMateria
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
    bne $v0, $zero, .L8001A3FC
     sw $s0, 0x10($sp)
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    and $s1, $a2, $v0
    addu $s0, $zero, $zero
    andi $v0, $s1, 0x1
.L8001A3C0:
    beq $v0, $zero, .L8001A3DC
     sra $s1, $s1, 1
    addiu $a1, $s0, 0x48
    andi $a0, $s0, 0xFF
    andi $a1, $a1, 0xFF
    jal WriteMagicEntry
     addu $a2, $a1, $zero
.L8001A3DC:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x18
    bne $v0, $zero, .L8001A3C0
     andi $v0, $s1, 0x1
    jal CollectCommand
     ori $a0, $zero, 0xD
    j .L8001A404
     nop
.L8001A3FC:
    ori $v0, $zero, 0x8
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A404:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001A41C ApplyMasterCommandMateria
# WHAT IT DOES: Gives the member all commands that command materia have.
# HOW: The commands 5 to 7 and 9 to 12.
# Entry: nothing. Exit: the new commands, or effect 5 for the menus.
.section .text.ApplyMasterCommandMateria, "ax", @progbits
.globl ApplyMasterCommandMateria
ApplyMasterCommandMateria:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L8001A46C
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
    j .L8001A474
     nop
.L8001A46C:
    ori $v0, $zero, 0x5
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A474:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A484 ApplyMasterMagicMateria
# WHAT IT DOES: Gives the member all magic.
# HOW: Adds the 56 spells and the command for them.
# Entry: nothing. Exit: the new spells and commands, or effect 6 for the menus.
.section .text.ApplyMasterMagicMateria, "ax", @progbits
.globl ApplyMasterMagicMateria
ApplyMasterMagicMateria:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bne $v0, $zero, .L8001A4D8
     sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
.L8001A49C:
    jal CollectSpell
     andi $a0, $s0, 0xFF
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x38
    bne $v0, $zero, .L8001A49C
     nop
    jal CollectCommand
     ori $a0, $zero, 0x2
    lbu $v0, %gp_rel(magic_command_state)($gp)
    nop
    bne $v0, $zero, .L8001A4E0
     ori $v0, $zero, 0x1
    sb $v0, %gp_rel(magic_command_state)($gp)
    j .L8001A4E0
     nop
.L8001A4D8:
    ori $v0, $zero, 0x6
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A4E0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A4F4 ApplyMasterSummonMateria
# WHAT IT DOES: Gives the member all summons, as often as wanted.
# HOW: 255 uses mean no end. The spell lines are filled at once, then the command is added.
# Entry: nothing. Exit: the summons and commands, or effect 7 for the menus.
.section .text.ApplyMasterSummonMateria, "ax", @progbits
.globl ApplyMasterSummonMateria
ApplyMasterSummonMateria:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bne $v0, $zero, .L8001A574
     sw $s0, 0x10($sp)
    ori $v1, $zero, 0xFF
    ori $s0, $zero, 0xF
    lui $v0, %hi(D_80069357)
    addiu $v0, $v0, %lo(D_80069357)
.L8001A518:
    sb $v1, 0x0($v0)
    addiu $s0, $s0, -0x1
    bgez $s0, .L8001A518
     addiu $v0, $v0, -0x1
    ori $s0, $zero, 0x38
    addiu $a0, $s0, -0x38
.L8001A530:
    andi $a0, $a0, 0xFF
    andi $a1, $s0, 0xFF
    jal WriteMagicEntry
     addu $a2, $a1, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x48
    bne $v0, $zero, .L8001A530
     addiu $a0, $s0, -0x38
    jal CollectCommand
     ori $a0, $zero, 0x3
    lbu $v0, %gp_rel(summon_command_state)($gp)
    nop
    bne $v0, $zero, .L8001A57C
     ori $v0, $zero, 0x1
    sb $v0, %gp_rel(summon_command_state)($gp)
    j .L8001A57C
     nop
.L8001A574:
    ori $v0, $zero, 0x7
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A57C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A590 ApplyIndependentMateria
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
    beq $s0, $v0, .L8001A614
     slti $v0, $s0, 0x3
    beq $v0, $zero, .L8001A5E8
     nop
    beq $s0, $zero, .L8001A604
     addu $a0, $s1, $zero
    j .L8001A644
     nop
.L8001A5E8:
    ori $v0, $zero, 0x3
    beq $s0, $v0, .L8001A638
     ori $v0, $zero, 0x4
    beq $s0, $v0, .L8001A628
     addu $a0, $s1, $zero
    j .L8001A644
     nop
.L8001A604:
    jal ApplyFlagMateria
     addu $a1, $s2, $zero
    j .L8001A644
     nop
.L8001A614:
    addu $a0, $s1, $zero
    jal ApplyPercentMateria
     addu $a1, $s2, $zero
    j .L8001A644
     nop
.L8001A628:
    jal ApplyCoverMateria
     addu $a1, $s2, $zero
    j .L8001A644
     nop
.L8001A638:
    andi $a0, $a0, 0xFF
    jal ApplyVariantThreeMateria
     addu $a1, $s1, $zero
.L8001A644:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001A660 ApplyFlagMateria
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
    bne $v0, $zero, .L8001A6FC
     sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $a0, $v0, 2
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x62
    bne $v1, $v0, .L8001A6D8
     ori $v0, $zero, 0xC
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    lbu $v0, 0x23($v1)
    nop
    ori $v0, $v0, 0x8
    sb $v0, 0x23($v1)
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xC
.L8001A6D8:
    bne $v1, $v0, .L8001A748
     nop
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    lbu $v0, 0x23($v1)
    nop
    ori $v0, $v0, 0x1
    j .L8001A748
     sb $v0, 0x23($v1)
.L8001A6FC:
    addu $v0, $v0, $s0
    sll $a0, $v0, 2
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x62
    bne $v1, $v0, .L8001A73C
     ori $v0, $zero, 0xC
    ori $v0, $zero, 0x11
    sb $v0, %gp_rel(materia_effect_kind)($gp)
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xC
.L8001A73C:
    bne $v1, $v0, .L8001A748
     ori $v0, $zero, 0x11
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A748:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A75C ApplyPercentMateria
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
    bne $s0, $v0, .L8001A794
     andi $a0, $a1, 0xFF
    jal ApplyCounterAttackMateria
     ori $a1, $zero, 0xD
    j .L8001A83C
     nop
.L8001A794:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    bne $v0, $zero, .L8001A7F4
     sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    lui $v1, %hi(stat_percents)
    addiu $v1, $v1, %lo(stat_percents)
    sll $a0, $a0, 1
    addu $a0, $a0, $v1
    lui $v1, %hi(D_80072F46)
    addiu $v1, $v1, %lo(D_80072F46)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a1
    lbu $v0, 0x0($v0)
    lhu $v1, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    j .L8001A83C
     sh $v0, 0x0($a0)
.L8001A7F4:
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lw $a0, %gp_rel(materia_info)($gp)
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sb $v1, 0x1A($a0)
    lui $v1, %hi(D_80072F46)
    addiu $v1, $v1, %lo(D_80072F46)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a1
    lbu $v0, 0x0($v0)
    nop
    sb $v0, 0x1B($a0)
    ori $v0, $zero, 0x4
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A83C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A850 ApplyCoverMateria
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
    blez $a0, .L8001A8B4
     sll $v0, $s0, 2
    ori $a1, $zero, 0xFF
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $v1, %hi(D_80072F46)
    addiu $v1, $v1, %lo(D_80072F46)
    addu $v0, $v0, $v1
    addu $v1, $a0, $v0
.L8001A89C:
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a1, .L8001A904
     addiu $a0, $a0, -0x1
    bgtz $a0, .L8001A89C
     addiu $v1, $v1, -0x1
.L8001A8B4:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    bne $v0, $zero, .L8001A90C
     andi $v1, $s1, 0xFF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $v0, %hi(stat_percents)
    addiu $v0, $v0, %lo(stat_percents)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $v0, $s2
    j .L8001A940
     sh $v0, 0x0($v1)
.L8001A904:
    j .L8001A8B4
     addu $s2, $v0, $zero
.L8001A90C:
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lw $v1, %gp_rel(materia_info)($gp)
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x1A($v1)
    ori $v0, $zero, 0xD
    sb $s2, 0x1B($v1)
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001A940:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001A95C ApplyPartyMateria
# WHAT IT DOES: Applies a materia of kind 1, which works for the whole party outside battles.
# HOW: Way 4 has the routine that knows the materia for fewer battles.
# Entry: the way, the materia and its AP. Exit: nothing.
.section .text.ApplyPartyMateria, "ax", @progbits
.globl ApplyPartyMateria
ApplyPartyMateria:
    addiu $sp, $sp, -0x18
    andi $a0, $a0, 0xFF
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L8001A98C
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x4
    bne $a0, $v0, .L8001A998
     andi $a0, $a1, 0xFF
    jal ApplyEncounterMateria
     addu $a1, $a2, $zero
    j .L8001A998
     nop
.L8001A98C:
    andi $a0, $a1, 0xFF
    jal ApplyPartyRateMateria
     addu $a1, $a2, $zero
.L8001A998:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001A9A8 ApplyPartyRateMateria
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
    blez $a1, .L8001AA10
     addu $a0, $a1, $zero
    ori $a2, $zero, 0xFF
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $v1, %hi(D_80072F46)
    addiu $v1, $v1, %lo(D_80072F46)
    addu $v0, $v0, $v1
    addu $v1, $a1, $v0
.L8001A9F8:
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a2, .L8001AAA0
     addiu $a0, $a0, -0x1
    bgtz $a0, .L8001A9F8
     addiu $v1, $v1, -0x1
.L8001AA10:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    bne $v0, $zero, .L8001AAA8
     andi $v1, $s1, 0xFF
    andi $a0, $s1, 0xFF
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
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
    bne $a0, $v0, .L8001AADC
     nop
    lh $v0, %gp_rel(D_80062CC2)($gp)
    nop
    slti $v0, $v0, 0x56
    bne $v0, $zero, .L8001AA8C
     ori $v0, $zero, 0x5
    ori $v0, $zero, 0x55
    sh $v0, %gp_rel(D_80062CC2)($gp)
    ori $v0, $zero, 0x5
.L8001AA8C:
    bne $a1, $v0, .L8001AADC
     ori $v0, $zero, 0x1
    sb $v0, %gp_rel(preemptive_at_top_level)($gp)
    j .L8001AADC
     nop
.L8001AAA0:
    j .L8001AA10
     addu $s2, $v0, $zero
.L8001AAA8:
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lw $v1, %gp_rel(materia_info)($gp)
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x1A($v1)
    ori $v0, $zero, 0xA
    sb $a1, 0x1B($v1)
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001AADC:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001AAF8 ApplyEncounterMateria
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
    bne $s0, $v0, .L8001AB78
     addu $a0, $v1, $zero
    blez $a0, .L8001ABB4
     nop
    ori $a1, $zero, 0xFF
    lui $v0, %hi(D_80072FD2)
    addiu $v0, $v0, %lo(D_80072FD2)
    addu $v1, $a0, $v0
.L8001AB48:
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a1, .L8001AB68
     addiu $a0, $a0, -0x1
    bgtz $a0, .L8001AB48
     addiu $v1, $v1, -0x1
    j .L8001ABB4
     nop
.L8001AB68:
    j .L8001ABB4
     addu $s3, $v0, $zero
.L8001AB70:
    j .L8001ABB4
     addu $s2, $v0, $zero
.L8001AB78:
    blez $a0, .L8001ABB4
     sll $v0, $s0, 2
    ori $a1, $zero, 0xFF
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $v1, %hi(D_80072F46)
    addiu $v1, $v1, %lo(D_80072F46)
    addu $v0, $v0, $v1
    addu $v1, $a0, $v0
.L8001AB9C:
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a1, .L8001AB70
     addiu $a0, $a0, -0x1
    bgtz $a0, .L8001AB9C
     addiu $v1, $v1, -0x1
.L8001ABB4:
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    bne $v0, $zero, .L8001AC24
     andi $v1, $s1, 0xFF
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L8001ABE8
     sll $v0, $v1, 2
    lhu $v0, %gp_rel(materia_encounter_less)($gp)
    nop
    addu $v0, $v0, $s3
    sh $v0, %gp_rel(materia_encounter_less)($gp)
    j .L8001AC58
     nop
.L8001ABE8:
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $v0, %hi(materia_party_bonuses)
    addiu $v0, $v0, %lo(materia_party_bonuses)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $v0, $s2
    j .L8001AC58
     sh $v0, 0x0($v1)
.L8001AC24:
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lw $v1, %gp_rel(materia_info)($gp)
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x1A($v1)
    ori $v0, $zero, 0x9
    sb $s2, 0x1B($v1)
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001AC58:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8001AC78 GetMateriaLevel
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
    lui $v0, %hi(D_80072F3E)
    addiu $v0, $v0, %lo(D_80072F3E)
    addu $v1, $v1, $v0
.L8001ACA0:
    lhu $a2, 0x0($v1)
    nop
    beq $a2, $t1, .L8001ACD0
     addiu $v1, $v1, -0x2
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    slt $v0, $a1, $v0
    beq $v0, $zero, .L8001AD98
     nop
.L8001ACD0:
    addiu $a3, $a3, -0x1
    bgez $a3, .L8001ACA0
     nop
.L8001ACDC:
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
.L8001AD08:
    lhu $v0, 0x0($v1)
    nop
    beq $v0, $a2, .L8001AD28
     addiu $v1, $v1, 0x2
    lw $v0, %gp_rel(materia_level_count)($gp)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, %gp_rel(materia_level_count)($gp)
.L8001AD28:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x4
    bne $v0, $zero, .L8001AD08
     nop
    lbu $v0, %gp_rel(materia_info_only)($gp)
    nop
    beq $v0, $zero, .L8001ADDC
     nop
    andi $v0, $a0, 0xFF
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $a0, %hi(D_80072F36)
    addiu $a0, $a0, %lo(D_80072F36)
    sll $v0, $t0, 1
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    ori $v0, $zero, 0xFFFF
    beq $v1, $v0, .L8001AD8C
     nop
    lw $v0, %gp_rel(materia_level_count)($gp)
    nop
    bne $t0, $v0, .L8001ADA0
     sll $v0, $v1, 1
.L8001AD8C:
    sw $zero, %gp_rel(materia_ap_missing)($gp)
    j .L8001ADB8
     nop
.L8001AD98:
    j .L8001ACDC
     addiu $t0, $a3, 0x2
.L8001ADA0:
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sw $v0, %gp_rel(materia_ap_missing)($gp)
.L8001ADB8:
    lw $v0, %gp_rel(materia_info)($gp)
    nop
    sb $t0, 0x0($v0)
    lbu $v1, %gp_rel(materia_level_count)($gp)
    nop
    sb $v1, 0x1($v0)
    lw $v1, %gp_rel(materia_ap_missing)($gp)
    nop
    sw $v1, 0x4($v0)
.L8001ADDC:
    jr $ra
     addu $v0, $t0, $zero
