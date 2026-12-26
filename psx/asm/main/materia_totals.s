# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8001AE08 StorePartyRates
# WHAT IT DOES: Puts what a member's materia do outside battles into his values.
# HOW: Gil and chocobos stop at 32, more and fewer battles at 255.
# Entry: the sums. Exit: the five bonuses.
.section .text.StorePartyRates, "ax", @progbits
.globl StorePartyRates
StorePartyRates:
    lh $v0, %gp_rel(materia_party_bonuses)($gp)
    nop
    slti $v0, $v0, 0x21
    bne $v0, $zero, .L8001AE20
     ori $v0, $zero, 0x20
    sh $v0, %gp_rel(materia_party_bonuses)($gp)
.L8001AE20:
    lh $v0, %gp_rel(D_80062E70)($gp)
    nop
    slti $v0, $v0, 0x21
    bne $v0, $zero, .L8001AE38
     ori $v0, $zero, 0x20
    sh $v0, %gp_rel(D_80062E70)($gp)
.L8001AE38:
    lh $v0, %gp_rel(D_80062E6E)($gp)
    nop
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L8001AE50
     ori $v0, $zero, 0xFF
    sh $v0, %gp_rel(D_80062E6E)($gp)
.L8001AE50:
    lh $v0, %gp_rel(materia_encounter_less)($gp)
    nop
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L8001AE68
     ori $v0, $zero, 0xFF
    sh $v0, %gp_rel(materia_encounter_less)($gp)
.L8001AE68:
    lw $a0, %gp_rel(member_stats)($gp)
    lbu $v1, %gp_rel(materia_party_bonuses)($gp)
    lbu $v0, 0x43C($a0)
    nop
    addu $v0, $v0, $v1
    sb $v0, 0x43C($a0)
    lw $a0, %gp_rel(member_stats)($gp)
    lbu $v1, %gp_rel(D_80062E6E)($gp)
    lbu $v0, 0x43D($a0)
    nop
    addu $v0, $v0, $v1
    sb $v0, 0x43D($a0)
    lw $a0, %gp_rel(member_stats)($gp)
    lbu $v1, %gp_rel(materia_encounter_less)($gp)
    lbu $v0, 0x437($a0)
    nop
    addu $v0, $v0, $v1
    sb $v0, 0x437($a0)
    lw $a0, %gp_rel(member_stats)($gp)
    lbu $v1, %gp_rel(D_80062E70)($gp)
    lbu $v0, 0x43E($a0)
    nop
    addu $v0, $v0, $v1
    sb $v0, 0x43E($a0)
    lw $a0, %gp_rel(member_stats)($gp)
    lbu $v1, %gp_rel(D_80062E72)($gp)
    lbu $v0, 0x43F($a0)
    nop
    addu $v0, $v0, $v1
    jr $ra
     sb $v0, 0x43F($a0)

# @routine main 8001AEE4 ApplyPercentBonuses
# WHAT IT DOES: Works the member's values out from the base and what the materia add.
# HOW: Each percentage is 100 at most. A value grows by its percentage and then by the plain change.
#      The six values stay between 0 and 255, HP under 10000 and MP under 1000.
# Entry: the values before materia, the percentages, the changes. Exit: the member's values.
.section .text.ApplyPercentBonuses, "ax", @progbits
.globl ApplyPercentBonuses
ApplyPercentBonuses:
    addiu $sp, $sp, -0xA0
    addu $a1, $zero, $zero
    ori $a0, $zero, 0x64
    lui $v1, %hi(stat_percents)
    addiu $v1, $v1, %lo(stat_percents)
    sw $fp, 0x98($sp)
    sw $s7, 0x94($sp)
    sw $s6, 0x90($sp)
    sw $s5, 0x8C($sp)
    sw $s4, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
.L8001AF1C:
    lh $v0, 0x0($v1)
    nop
    slti $v0, $v0, 0x65
    bne $v0, $zero, .L8001AF34
     addiu $a1, $a1, 0x1
    sh $a0, 0x0($v1)
.L8001AF34:
    slti $v0, $a1, 0xB
    bne $v0, $zero, .L8001AF1C
     addiu $v1, $v1, 0x2
    lui $v1, %hi(D_800694F8)
    addiu $v1, $v1, %lo(D_800694F8)
    lh $v0, 0x0($v1)
    nop
    slti $v0, $v0, 0x21
    bne $v0, $zero, .L8001AF64
     addu $a1, $zero, $zero
    ori $v0, $zero, 0x20
    sh $v0, 0x0($v1)
.L8001AF64:
    lui $a0, %hi(stat_changes)
    addiu $a0, $a0, %lo(stat_changes)
.L8001AF6C:
    lh $v0, 0x0($a0)
    nop
    addu $v1, $v0, $zero
    andi $v0, $v0, 0x8000
    bne $v0, $zero, .L8001AF8C
     addiu $a1, $a1, 0x1
    andi $v0, $v1, 0xFF
    sh $v0, 0x0($a0)
.L8001AF8C:
    slti $v0, $a1, 0x6
    bne $v0, $zero, .L8001AF6C
     addiu $a0, $a0, 0x2
    lui $fp, %hi(stats_before_materia)
    addiu $fp, $fp, %lo(stats_before_materia)
    lh $a2, 0x0($fp)
    lui $v0, %hi(stat_percents)
    lh $v0, %lo(stat_percents)($v0)
    nop
    mult $a2, $v0
    mflo $t6
    lui $a1, 0x51EB
    ori $a1, $a1, 0x851F
    mult $t6, $a1
    lh $s5, 0x2($fp)
    mfhi $v1
    lui $v0, %hi(D_800694E6)
    lh $v0, %lo(D_800694E6)($v0)
    nop
    mult $s5, $v0
    mflo $t3
    mult $t3, $a1
    lh $s6, 0x4($fp)
    mfhi $a0
    lui $v0, %hi(D_800694E8)
    lh $v0, %lo(D_800694E8)($v0)
    nop
    mult $s6, $v0
    mflo $t7
    mult $t7, $a1
    lh $s7, 0x6($fp)
    mfhi $a3
    lui $v0, %hi(D_800694EA)
    lh $v0, %lo(D_800694EA)($v0)
    nop
    mult $s7, $v0
    mflo $s0
    mult $s0, $a1
    lh $t8, 0x8($fp)
    mfhi $t0
    lui $v0, %hi(D_800694EC)
    lh $v0, %lo(D_800694EC)($v0)
    nop
    mult $t8, $v0
    mflo $s1
    mult $s1, $a1
    lh $t9, 0xA($fp)
    mfhi $t1
    lui $v0, %hi(D_800694EE)
    lh $v0, %lo(D_800694EE)($v0)
    nop
    mult $t9, $v0
    mflo $s2
    mult $s2, $a1
    sw $t9, 0x30($sp)
    lh $t9, 0x14($fp)
    mfhi $t2
    lui $v0, %hi(D_800694F4)
    lh $v0, %lo(D_800694F4)($v0)
    nop
    mult $t9, $v0
    mflo $s4
    mult $s4, $a1
    sw $t9, 0x40($sp)
    lui $t9, %hi(equipment_strengths)
    lh $t9, %lo(equipment_strengths)($t9)
    mfhi $t5
    lui $v0, %hi(D_800694F0)
    lh $v0, %lo(D_800694F0)($v0)
    sra $t6, $t6, 31
    mult $t9, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $t6
    addu $a2, $a2, $v1
    addiu $t6, $fp, 0x2
    sra $t3, $t3, 31
    sra $a0, $a0, 5
    subu $a0, $a0, $t3
    addu $s5, $s5, $a0
    sra $t7, $t7, 31
    sra $a3, $a3, 5
    subu $a3, $a3, $t7
    mflo $s3
    addu $s6, $s6, $a3
    sra $s0, $s0, 31
    mult $s3, $a1
    sra $t0, $t0, 5
    subu $t0, $t0, $s0
    addu $s7, $s7, $t0
    sra $s1, $s1, 31
    sra $t1, $t1, 5
    subu $t1, $t1, $s1
    addu $t8, $t8, $t1
    addiu $t1, $fp, 0x4
    sra $s2, $s2, 31
    sw $t9, 0x50($sp)
    lui $t9, %hi(D_8006954A)
    lh $t9, %lo(D_8006954A)($t9)
    mfhi $t4
    lui $v0, %hi(D_800694F2)
    lh $v0, %lo(D_800694F2)($v0)
    sra $t2, $t2, 5
    mult $t9, $v0
    subu $t2, $t2, $s2
    sra $s4, $s4, 31
    sra $t5, $t5, 5
    subu $t5, $t5, $s4
    sw $t9, 0x70($sp)
    lh $a3, 0x16($fp)
    sra $s3, $s3, 31
    sra $t4, $t4, 5
    lui $v0, %hi(stat_changes)
    lhu $v0, %lo(stat_changes)($v0)
    subu $t4, $t4, $s3
    addu $a2, $a2, $v0
    mflo $t3
    sh $a2, 0x0($fp)
    sll $a2, $a2, 16
    mult $t3, $a1
    lui $v0, %hi(D_800694FE)
    lhu $v0, %lo(D_800694FE)($v0)
    sra $a2, $a2, 16
    addu $s5, $s5, $v0
    sh $s5, 0x2($fp)
    lui $v0, %hi(D_80069500)
    lhu $v0, %lo(D_80069500)($v0)
    slti $a2, $a2, 0x100
    addu $s6, $s6, $v0
    sh $s6, 0x4($fp)
    lui $v0, %hi(D_80069502)
    lhu $v0, %lo(D_80069502)($v0)
    lui $v1, %hi(D_800694F6)
    lh $v1, %lo(D_800694F6)($v1)
    addu $s7, $s7, $v0
    mfhi $a0
    sh $s7, 0x6($fp)
    lui $v0, %hi(D_80069504)
    lhu $v0, %lo(D_80069504)($v0)
    mult $a3, $v1
    addu $t8, $t8, $v0
    sh $t8, 0x8($fp)
    lw $t9, 0x30($sp)
    lui $v0, %hi(D_80069506)
    lhu $v0, %lo(D_80069506)($v0)
    addu $t0, $t9, $t2
    addu $t0, $t0, $v0
    addiu $t2, $fp, 0x6
    sh $t0, 0xA($fp)
    lw $t9, 0x40($sp)
    sra $t3, $t3, 31
    sra $a0, $a0, 5
    mflo $v1
    subu $a0, $a0, $t3
    addiu $t3, $fp, 0x8
    mult $v1, $a1
    addu $a1, $t9, $t5
    sra $v1, $v1, 31
    sh $a1, 0x14($fp)
    lw $t9, 0x50($sp)
    addiu $t5, $fp, 0x14
    addu $v0, $t9, $t4
    lw $t9, 0x70($sp)
    addiu $t4, $fp, 0xA
    lui $at, %hi(equipment_strengths)
    sh $v0, %lo(equipment_strengths)($at)
    addu $a0, $t9, $a0
    sw $a0, 0x70($sp)
    lhu $t9, 0x70($sp)
    addiu $a0, $fp, 0x16
    lui $at, %hi(D_8006954A)
    sh $t9, %lo(D_8006954A)($at)
    mfhi $v0
    sra $v0, $v0, 5
    subu $v0, $v0, $v1
    addu $a3, $a3, $v0
    bne $a2, $zero, .L8001B258
     sh $a3, 0x16($fp)
    ori $v0, $zero, 0xFF
    sh $v0, 0x0($fp)
.L8001B258:
    sll $v0, $s5, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L8001B278
     sll $v0, $s6, 16
    ori $v0, $zero, 0xFF
    sh $v0, 0x2($fp)
    sll $v0, $s6, 16
.L8001B278:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L8001B294
     sll $v0, $s7, 16
    ori $v0, $zero, 0xFF
    sh $v0, 0x4($fp)
    sll $v0, $s7, 16
.L8001B294:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L8001B2B0
     sll $v0, $t8, 16
    ori $v0, $zero, 0xFF
    sh $v0, 0x6($fp)
    sll $v0, $t8, 16
.L8001B2B0:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L8001B2CC
     sll $v0, $t0, 16
    ori $v0, $zero, 0xFF
    sh $v0, 0x8($fp)
    sll $v0, $t0, 16
.L8001B2CC:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L8001B2E8
     sll $v0, $a1, 16
    ori $v0, $zero, 0xFF
    sh $v0, 0xA($fp)
    sll $v0, $a1, 16
.L8001B2E8:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2710
    bne $v0, $zero, .L8001B304
     sll $v0, $a3, 16
    ori $v0, $zero, 0x270F
    sh $v0, 0x14($fp)
    sll $v0, $a3, 16
.L8001B304:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3E8
    bne $v0, $zero, .L8001B318
     ori $v0, $zero, 0x3E7
    sh $v0, 0x16($fp)
.L8001B318:
    lh $v0, 0x0($fp)
    nop
    bgez $v0, .L8001B32C
     nop
    sh $zero, 0x0($fp)
.L8001B32C:
    lh $v0, 0x2($fp)
    nop
    bgez $v0, .L8001B340
     nop
    sh $zero, 0x2($fp)
.L8001B340:
    lh $v0, 0x0($t1)
    nop
    bgez $v0, .L8001B354
     nop
    sh $zero, 0x0($t1)
.L8001B354:
    lh $v0, 0x0($t2)
    nop
    bgez $v0, .L8001B368
     nop
    sh $zero, 0x0($t2)
.L8001B368:
    lh $v0, 0x0($t3)
    nop
    bgez $v0, .L8001B37C
     nop
    sh $zero, 0x0($t3)
.L8001B37C:
    lh $v0, 0x0($t4)
    nop
    bgez $v0, .L8001B390
     nop
    sh $zero, 0x0($t4)
.L8001B390:
    lh $v0, 0x0($t5)
    nop
    bgez $v0, .L8001B3A4
     nop
    sh $zero, 0x0($t5)
.L8001B3A4:
    lh $v0, 0x0($a0)
    nop
    bgez $v0, .L8001B3B8
     nop
    sh $zero, 0x0($a0)
.L8001B3B8:
    lw $v1, %gp_rel(member_stats)($gp)
    lhu $v0, -0x6($a0)
    nop
    sh $v0, 0xC($v1)
    lhu $v0, -0x4($a0)
    nop
    sh $v0, 0xE($v1)
    lbu $v0, 0x0($fp)
    nop
    sb $v0, 0x2($v1)
    lw $v1, %gp_rel(member_stats)($gp)
    lbu $v0, 0x0($t6)
    nop
    sb $v0, 0x3($v1)
    lw $v1, %gp_rel(member_stats)($gp)
    lbu $v0, 0x0($t1)
    nop
    sb $v0, 0x4($v1)
    lw $v1, %gp_rel(member_stats)($gp)
    lbu $v0, 0x0($t2)
    nop
    sb $v0, 0x5($v1)
    lw $v1, %gp_rel(member_stats)($gp)
    lbu $v0, 0x0($t3)
    nop
    sb $v0, 0x6($v1)
    lw $v1, %gp_rel(member_stats)($gp)
    lbu $v0, 0x0($t4)
    nop
    sb $v0, 0x7($v1)
    lw $v1, %gp_rel(member_stats)($gp)
    lhu $v0, 0x0($t5)
    nop
    sh $v0, 0x12($v1)
    lhu $v0, 0x0($a0)
    nop
    sh $v0, 0x16($v1)
    lui $v0, %hi(D_800694F8)
    lbu $v0, %lo(D_800694F8)($v0)
    nop
    sb $v0, 0x0($v1)
    lw $v1, %gp_rel(member_stats)($gp)
    lui $v0, %hi(D_800694FA)
    lbu $v0, %lo(D_800694FA)($v0)
    nop
    sb $v0, 0x1($v1)
    lw $fp, 0x98($sp)
    lw $s7, 0x94($sp)
    lw $s6, 0x90($sp)
    lw $s5, 0x8C($sp)
    lw $s4, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop

# @routine main 8001B4A0 ApplySummonMateria
# WHAT IT DOES: Gives the member the summon of a summon materia.
# HOW: Two of one kind add up their uses, but not when they have no end. The spell line is filled at
#      once, then the command is added.
# Entry: the materia and its AP. Exit: the summon and the command, or the record for the menus and
#      effect 2.
.section .text.ApplySummonMateria, "ax", @progbits
.globl ApplySummonMateria
ApplySummonMateria:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    andi $s0, $a0, 0xFF
    sw $ra, 0x14($sp)
    jal GetMateriaLevel
     addu $a0, $s0, $zero
    addu $a0, $v0, $zero
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lbu $v1, %gp_rel(materia_info_only)($gp)
    lui $at, %hi(D_800730DE)
    addiu $at, $at, %lo(D_800730DE)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    bne $v1, $zero, .L8001B544
     addiu $v1, $a1, -0x38
    lui $at, %hi(D_8006947C)
    addiu $at, $at, %lo(D_8006947C)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L8001B510
     addu $v0, $v1, $a0
    lui $at, %hi(D_8006947C)
    addiu $at, $at, %lo(D_8006947C)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
.L8001B510:
    addiu $a0, $a1, -0x38
    andi $a0, $a0, 0xFF
    jal WriteMagicEntry
     addu $a2, $a1, $zero
    jal CollectCommand
     ori $a0, $zero, 0x3
    lbu $v0, %gp_rel(summon_command_state)($gp)
    nop
    bne $v0, $zero, .L8001B55C
     ori $v0, $zero, 0x1
    sb $v0, %gp_rel(summon_command_state)($gp)
    j .L8001B55C
     nop
.L8001B544:
    lw $v0, %gp_rel(materia_info)($gp)
    nop
    sb $v1, 0x1A($v0)
    sb $a0, 0x1B($v0)
    ori $v0, $zero, 0x2
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001B55C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001B570 WriteSummonUses
# WHAT IT DOES: Puts the uses of the summons into the member's spell lines.
# HOW: Three tables of sixteen, one for each count.
# Entry: nothing. Exit: the lines 56 to 71.
.section .text.WriteSummonUses, "ax", @progbits
.globl WriteSummonUses
WriteSummonUses:
    ori $a0, $zero, 0x1C0
    ori $a1, $zero, 0x38
.L8001B578:
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_8006947C)
    addiu $at, $at, %lo(D_8006947C)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a0
    sb $v1, 0x10A($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_8006948C)
    addiu $at, $at, %lo(D_8006948C)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a0
    sb $v1, 0x10B($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_8006949C)
    addiu $at, $at, %lo(D_8006949C)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a0
    addiu $a0, $a0, 0x8
    sb $v1, 0x10C($v0)
    slti $v0, $a0, 0x240
    bne $v0, $zero, .L8001B578
     addiu $a1, $a1, 0x1
    jr $ra
     nop

# @routine main 8001B5E4 ApplyMagicMateria
# WHAT IT DOES: Gives the member the spells of a magic materia.
# HOW: All spells up to the materia's level, the last first, then the command. The menus get all five
#      with a mark at those reached.
# Entry: the materia and its AP. Exit: the new spells and the command, or the record for the menus and
#      effect 1.
.section .text.ApplyMagicMateria, "ax", @progbits
.globl ApplyMagicMateria
ApplyMagicMateria:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    andi $s1, $a0, 0xFF
    addu $a0, $s1, $zero
    sw $ra, 0x20($sp)
    jal GetMateriaLevel
     sw $s0, 0x18($sp)
    lbu $v1, %gp_rel(materia_info_only)($gp)
    nop
    bne $v1, $zero, .L8001B67C
     addu $a1, $v0, $zero
    addiu $s0, $a1, -0x1
    bltz $s0, .L8001B658
     sll $v0, $s1, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $v1, %hi(D_800730DE)
    addiu $v1, $v1, %lo(D_800730DE)
    addu $v0, $v0, $v1
    addu $s1, $s0, $v0
.L8001B634:
    lbu $a0, 0x0($s1)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L8001B64C
     addiu $s1, $s1, -0x1
    jal CollectSpell
     nop
.L8001B64C:
    addiu $s0, $s0, -0x1
    bgez $s0, .L8001B634
     nop
.L8001B658:
    jal CollectCommand
     ori $a0, $zero, 0x2
    lbu $v0, %gp_rel(magic_command_state)($gp)
    nop
    bne $v0, $zero, .L8001B6EC
     ori $v0, $zero, 0x1
    sb $v0, %gp_rel(magic_command_state)($gp)
    j .L8001B6EC
     nop
.L8001B67C:
    addu $s0, $zero, $zero
    lw $a2, %gp_rel(materia_info)($gp)
    sll $v0, $s1, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $v1, %hi(D_800730DE)
    addiu $v1, $v1, %lo(D_800730DE)
    addu $a0, $v0, $v1
    addu $v1, $a2, $zero
.L8001B6A0:
    lbu $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    addiu $s0, $s0, 0x1
    sb $zero, 0x1B($v1)
    sb $v0, 0x1A($v1)
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L8001B6A0
     addiu $v1, $v1, 0x2
    blez $a1, .L8001B6E4
     addu $s0, $zero, $zero
    ori $a0, $zero, 0x1
    addu $v1, $a2, $zero
.L8001B6D0:
    sb $a0, 0x1B($v1)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $a1
    bne $v0, $zero, .L8001B6D0
     addiu $v1, $v1, 0x2
.L8001B6E4:
    ori $v0, $zero, 0x1
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001B6EC:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8001B704 ApplyCommandMateria
# WHAT IT DOES: Gives the member the command of a command materia.
# HOW: Goes down from the level to the first that gives one. The menus get all five and a mark at the
#      one in use, which at the last level is one place earlier.
# Entry: the materia and its AP. Exit: the new command, or the record for the menus and effect 3.
.section .text.ApplyCommandMateria, "ax", @progbits
.globl ApplyCommandMateria
ApplyCommandMateria:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    andi $s0, $s1, 0xFF
    sw $ra, 0x18($sp)
    jal GetMateriaLevel
     addu $a0, $s0, $zero
    lbu $v1, %gp_rel(materia_info_only)($gp)
    nop
    bne $v1, $zero, .L8001B7AC
     addu $a2, $v0, $zero
    addiu $a0, $a2, -0x1
    bltz $a0, .L8001B778
     ori $a1, $zero, 0xFF
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $v1, %hi(D_800730DE)
    addiu $v1, $v1, %lo(D_800730DE)
    addu $v0, $v0, $v1
    addu $v1, $a0, $v0
.L8001B75C:
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a1, .L8001B778
     nop
    addiu $a0, $a0, -0x1
    bgez $a0, .L8001B75C
     addiu $v1, $v1, -0x1
.L8001B778:
    andi $v0, $s1, 0xFF
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(D_800730DE)
    addiu $v0, $v0, %lo(D_800730DE)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    lbu $a0, 0x0($v1)
    jal CollectCommand
     nop
    j .L8001B81C
     nop
.L8001B7AC:
    addu $a0, $zero, $zero
    lw $a3, %gp_rel(materia_info)($gp)
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $v1, %hi(D_800730DE)
    addiu $v1, $v1, %lo(D_800730DE)
    addu $a1, $v0, $v1
    addu $v1, $a3, $zero
.L8001B7D0:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, 0x1
    sb $zero, 0x1B($v1)
    sb $v0, 0x1A($v1)
    slti $v0, $a0, 0x5
    bne $v0, $zero, .L8001B7D0
     addiu $v1, $v1, 0x2
    lbu $v0, 0x1($a3)
    nop
    bne $v0, $a2, .L8001B804
     addiu $v0, $a2, -0x1
    addiu $v0, $a2, -0x2
.L8001B804:
    sll $v0, $v0, 1
    addu $v0, $a3, $v0
    ori $v1, $zero, 0x1
    sb $v1, 0x1B($v0)
    ori $v0, $zero, 0x3
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001B81C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001B834 CollectCommand
# WHAT IT DOES: Adds a command to those the materia give, unless it is there.
# HOW: new_command_count counts them.
# Entry: the command. Exit: its line.
.section .text.CollectCommand, "ax", @progbits
.globl CollectCommand
CollectCommand:
    addu $v1, $zero, $zero
    andi $a2, $a0, 0xFF
    addu $a1, $zero, $zero
.L8001B840:
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a2, .L8001B8A0
     addu $v0, $v1, $zero
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L8001B840
     addiu $a1, $a1, 0x3
    lbu $v1, %gp_rel(new_command_count)($gp)
    nop
    addiu $v0, $v1, 0x1
    sb $v0, %gp_rel(new_command_count)($gp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lbu $v0, %gp_rel(new_command_count)($gp)
    nop
    addiu $v0, $v0, -0x1
.L8001B8A0:
    jr $ra
     nop

# @routine main 8001B8A8 DropCommandReplacedByMug
# WHAT IT DOES: Takes command 5 away when the member has command 17, which does it too.
# HOW: Looks for the one, then empties the lines of the other.
# Entry: nothing. Exit: the new commands.
.section .text.DropCommandReplacedByMug, "ax", @progbits
.globl DropCommandReplacedByMug
DropCommandReplacedByMug:
    addu $a1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x11
    addu $v1, $zero, $zero
.L8001B8B8:
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $a2, .L8001B8DC
     addiu $a0, $a0, 0x1
    j .L8001B8E8
     ori $a1, $zero, 0x1
.L8001B8DC:
    slti $v0, $a0, 0x10
    bne $v0, $zero, .L8001B8B8
     addiu $v1, $v1, 0x3
.L8001B8E8:
    addu $a0, $zero, $zero
    ori $t0, $zero, 0x1
    ori $a3, $zero, 0x5
    ori $a2, $zero, 0xFF
    addu $v1, $zero, $zero
.L8001B8FC:
    bne $a1, $t0, .L8001B930
     addiu $a0, $a0, 0x1
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $a3, .L8001B934
     slti $v0, $a0, 0x10
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $v1
    sb $a2, 0x0($at)
.L8001B930:
    slti $v0, $a0, 0x10
.L8001B934:
    bne $v0, $zero, .L8001B8FC
     addiu $v1, $v1, 0x3
    jr $ra
     nop

# @routine main 8001B944 WriteCommandMenu
# WHAT IT DOES: Puts the new commands into the member's command menu.
# HOW: Magic and summons become the commands that act twice when a materia said so. The menu has a
#      column for every four.
# Entry: nothing. Exit: the member's commands; menu_command_count is their number, the reactions start anew.
.section .text.WriteCommandMenu, "ax", @progbits
.globl WriteCommandMenu
WriteCommandMenu:
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sw $zero, %gp_rel(menu_command_count)($gp)
    sw $zero, %gp_rel(reaction_count)($gp)
    jal DropCommandReplacedByMug
     ori $s2, $zero, 0x2
    lui $s0, %hi(new_commands)
    addiu $s0, $s0, %lo(new_commands)
    addu $s1, $zero, $zero
.L8001B974:
    lbu $v1, 0x0($s0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L8001B9FC
     nop
    bne $v1, $s2, .L8001B9AC
     ori $v0, $zero, 0x3
    lbu $v0, %gp_rel(magic_command_state)($gp)
    nop
    bne $v0, $s2, .L8001B9AC
     ori $v0, $zero, 0x3
    ori $v0, $zero, 0x15
    sb $v0, 0x0($s0)
    lbu $v1, 0x0($s0)
    ori $v0, $zero, 0x3
.L8001B9AC:
    bne $v1, $v0, .L8001B9D4
     nop
    lbu $v0, %gp_rel(summon_command_state)($gp)
    nop
    bne $v0, $s2, .L8001B9D4
     ori $v0, $zero, 0x16
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $s1
    sb $v0, 0x0($at)
.L8001B9D4:
    lbu $a0, 0x0($s0)
    jal GetCommandMenuPlace
     nop
    lbu $a0, 0x0($s0)
    jal WriteMenuCommand
     andi $a1, $v0, 0xFF
    lw $v0, %gp_rel(menu_command_count)($gp)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, %gp_rel(menu_command_count)($gp)
.L8001B9FC:
    addiu $s0, $s0, 0x3
    lui $v0, %hi(bonuses_before_materia)
    addiu $v0, $v0, %lo(bonuses_before_materia)
    slt $v0, $s0, $v0
    bne $v0, $zero, .L8001B974
     addiu $s1, $s1, 0x3
    lw $v1, %gp_rel(menu_command_count)($gp)
    lw $a0, %gp_rel(member_stats)($gp)
    addiu $v0, $v1, -0x1
    bgez $v0, .L8001BA30
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x2
    sra $v0, $v0, 2
.L8001BA30:
    addiu $v0, $v0, 0x1
    sb $v0, 0x21($a0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001BA54 GetCommandMenuPlace
# WHAT IT DOES: Finds the place of a command in the menu.
# HOW: The attack and what replaces it come first, then magic, summons and items. The others take the
#      places of magic and summons when those are missing, then the first free one from the fifth on.
#      With none free there is no return, and 0 is what is left in the register.
# Entry: the command. Exit: the place.
.section .text.GetCommandMenuPlace, "ax", @progbits
.globl GetCommandMenuPlace
GetCommandMenuPlace:
    ori $v0, $zero, 0x18
    beq $a0, $v0, .L8001BA80
     ori $v0, $zero, 0x19
    beq $a0, $v0, .L8001BA80
     ori $v0, $zero, 0x1A
    beq $a0, $v0, .L8001BA80
     ori $v0, $zero, 0x1B
    beq $a0, $v0, .L8001BA80
     ori $v0, $zero, 0x1
    bne $a0, $v0, .L8001BA88
     ori $v0, $zero, 0x4
.L8001BA80:
    j .L8001BB28
     addu $v0, $zero, $zero
.L8001BA88:
    beq $a0, $v0, .L8001BA98
     ori $v0, $zero, 0x17
    bne $a0, $v0, .L8001BAA0
     ori $v0, $zero, 0x2
.L8001BA98:
    j .L8001BB28
     ori $v0, $zero, 0x3
.L8001BAA0:
    beq $a0, $v0, .L8001BAD4
     ori $v0, $zero, 0x15
    beq $a0, $v0, .L8001BAD4
     ori $v0, $zero, 0x3
    beq $a0, $v0, .L8001BAF4
     ori $v0, $zero, 0x16
    beq $a0, $v0, .L8001BB28
     ori $v0, $zero, 0x2
    lbu $v0, %gp_rel(magic_command_state)($gp)
    nop
    bne $v0, $zero, .L8001BADC
     ori $v0, $zero, 0x1
    sb $v0, %gp_rel(magic_command_state)($gp)
.L8001BAD4:
    j .L8001BB28
     ori $v0, $zero, 0x1
.L8001BADC:
    lbu $v0, %gp_rel(summon_command_state)($gp)
    nop
    bne $v0, $zero, .L8001BAFC
     ori $v1, $zero, 0x4
    ori $v0, $zero, 0x1
    sb $v0, %gp_rel(summon_command_state)($gp)
.L8001BAF4:
    j .L8001BB28
     ori $v0, $zero, 0x2
.L8001BAFC:
    lw $v0, %gp_rel(member_stats)($gp)
    ori $a1, $zero, 0xFF
    addiu $a0, $v0, 0x18
.L8001BB08:
    lbu $v0, 0x4C($a0)
    nop
    beq $v0, $a1, .L8001BB28
     addu $v0, $v1, $zero
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L8001BB08
     addiu $a0, $a0, 0x6
.L8001BB28:
    jr $ra
     nop

# @routine main 8001BB30 WriteMenuCommand
# WHAT IT DOES: Writes a command into a place of the member's menu.
# HOW: What it opens and its targets come from the command's own record, the uses from the new
#      commands.
# Entry: the command, the place. Exit: the line.
.section .text.WriteMenuCommand, "ax", @progbits
.globl WriteMenuCommand
WriteMenuCommand:
    addu $a3, $zero, $zero
    andi $v0, $a0, 0xFF
    addu $t0, $v0, $zero
    andi $a1, $a1, 0xFF
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 1
    addu $a2, $v0, $zero
    lw $v1, %gp_rel(member_stats)($gp)
    addu $a1, $zero, $zero
    addu $v1, $v1, $a2
    sb $a0, 0x4C($v1)
    lw $v0, %gp_rel(member_stats)($gp)
    sll $a0, $t0, 3
    addu $v0, $v0, $a2
    sb $zero, 0x4F($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(commandRecords)
    addiu $at, $at, %lo(commandRecords)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a2
    sb $v1, 0x4D($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_800707C5)
    addiu $at, $at, %lo(D_800707C5)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a2
    sb $v1, 0x4E($v0)
.L8001BBA8:
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    bne $t0, $v0, .L8001BC00
     nop
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_80069509)
    addiu $at, $at, %lo(D_80069509)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a2
    sb $v1, 0x50($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_8006950A)
    addiu $at, $at, %lo(D_8006950A)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a2
    j .L8001BC10
     sb $v1, 0x51($v0)
.L8001BC00:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x10
    bne $v0, $zero, .L8001BBA8
     addiu $a1, $a1, 0x3
.L8001BC10:
    jr $ra
     nop

# @routine main 8001BC18 WriteSpellList
# WHAT IT DOES: Puts the new spells into the member's magic menu.
# HOW: Line by line, empty ones too.
# Entry: nothing. Exit: the lines 0 to 55.
.section .text.WriteSpellList, "ax", @progbits
.globl WriteSpellList
WriteSpellList:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x18($sp)
.L8001BC30:
    lui $at, %hi(new_spells)
    addiu $at, $at, %lo(new_spells)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    andi $a1, $s1, 0xFF
    jal WriteMagicEntry
     addu $a2, $a0, $zero
    sll $a0, $s1, 3
    addiu $s1, $s1, 0x1
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_80069555)
    addiu $at, $at, %lo(D_80069555)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a0
    sb $v1, 0x10A($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_80069556)
    addiu $at, $at, %lo(D_80069556)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a0
    sb $v1, 0x10B($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_80069557)
    addiu $at, $at, %lo(D_80069557)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a0
    sb $v1, 0x10C($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_80069558)
    addiu $at, $at, %lo(D_80069558)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a0
    sb $v1, 0x10F($v0)
    slti $v0, $s1, 0x38
    bne $v0, $zero, .L8001BC30
     addiu $s0, $s0, 0x5
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001BCE8 CollectSpell
# WHAT IT DOES: Adds a spell to those the materia give, unless it is there.
# HOW: new_spell_count counts them.
# Entry: the spell. Exit: the new spells.
.section .text.CollectSpell, "ax", @progbits
.globl CollectSpell
CollectSpell:
    addu $a1, $zero, $zero
    andi $a2, $a0, 0xFF
    addu $v1, $zero, $zero
.L8001BCF4:
    lui $at, %hi(new_spells)
    addiu $at, $at, %lo(new_spells)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a2, .L8001BD48
     nop
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x38
    bne $v0, $zero, .L8001BCF4
     addiu $v1, $v1, 0x5
    lbu $v1, %gp_rel(new_spell_count)($gp)
    nop
    addiu $v0, $v1, 0x1
    sb $v0, %gp_rel(new_spell_count)($gp)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lui $at, %hi(new_spells)
    addiu $at, $at, %lo(new_spells)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
.L8001BD48:
    jr $ra
     nop

# @routine main 8001BD50 WriteMagicEntry
# WHAT IT DOES: Writes a spell into a line of the member's list.
# HOW: The cost and the targets come from the attack's record.
# Entry: the spell's number in the menu, the line, the attack. Exit: the line.
.section .text.WriteMagicEntry, "ax", @progbits
.globl WriteMagicEntry
WriteMagicEntry:
    andi $a1, $a1, 0xFF
    sll $a1, $a1, 3
    andi $a2, $a2, 0xFF
    sll $v1, $a2, 3
    subu $v1, $v1, $a2
    lw $v0, %gp_rel(member_stats)($gp)
    sll $v1, $v1, 2
    addu $v0, $v0, $a1
    sb $a0, 0x108($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_800708C8)
    addiu $at, $at, %lo(D_800708C8)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    addu $v0, $v0, $a1
    sb $a0, 0x109($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_800708D0)
    addiu $at, $at, %lo(D_800708D0)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a1
    jr $ra
     sb $v1, 0x10D($v0)

# @routine main 8001BDB0 ResetStatWork
# WHAT IT DOES: Empties all lists and sums before a member's materia are applied.
# HOW: The member's own values are taken as the start, and four more come from his equipment. Attack
#      and items are always among the commands.
# Entry: the member, his values. Exit: the lists, the sums and the member's menus.
.section .text.ResetStatWork, "ax", @progbits
.globl ResetStatWork
ResetStatWork:
    addiu $sp, $sp, -0x18
    addu $v1, $zero, $zero
    ori $t0, $zero, 0xFF
    lui $a3, %hi(new_spells)
    addiu $a3, $a3, %lo(new_spells)
    addu $a2, $zero, $zero
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sb $zero, %gp_rel(new_command_count)($gp)
    sb $zero, %gp_rel(new_spell_count)($gp)
    sb $zero, %gp_rel(summon_command_state)($gp)
    sb $zero, %gp_rel(magic_command_state)($gp)
.L8001BDE0:
    lui $at, %hi(new_spells)
    addiu $at, $at, %lo(new_spells)
    addu $at, $at, $a2
    sb $t0, 0x0($at)
    sb $zero, 0x3($a3)
    sb $zero, 0x2($a3)
    addiu $a3, $a3, 0x5
    lui $at, %hi(D_80069555)
    addiu $at, $at, %lo(D_80069555)
    addu $at, $at, $a2
    sb $zero, 0x0($at)
    lui $at, %hi(D_80069558)
    addiu $at, $at, %lo(D_80069558)
    addu $at, $at, $a2
    sb $zero, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x38
    bne $v0, $zero, .L8001BDE0
     addiu $a2, $a2, 0x5
    addu $v1, $zero, $zero
    ori $a3, $zero, 0xFF
    addu $a2, $a1, $zero
.L8001BE38:
    sb $a3, 0x108($a2)
    sb $zero, 0x10C($a2)
    sb $zero, 0x10B($a2)
    sb $zero, 0x10A($a2)
    sb $zero, 0x10F($a2)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x60
    bne $v0, $zero, .L8001BE38
     addiu $a2, $a2, 0x8
    addu $v1, $zero, $zero
.L8001BE60:
    lui $at, %hi(summon_quadra_uses)
    addiu $at, $at, %lo(summon_quadra_uses)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(summon_quadra_times)
    addiu $at, $at, %lo(summon_quadra_times)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(summon_uses)
    addiu $at, $at, %lo(summon_uses)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L8001BE60
     nop
    ori $v1, $zero, 0xB
    lui $v0, %hi(D_800694FA)
    addiu $v0, $v0, %lo(D_800694FA)
.L8001BEAC:
    sh $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L8001BEAC
     addiu $v0, $v0, -0x2
    ori $v1, $zero, 0x5
    lui $v0, %hi(D_80069506)
    addiu $v0, $v0, %lo(D_80069506)
.L8001BEC8:
    sh $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L8001BEC8
     addiu $v0, $v0, -0x2
    addu $v1, $zero, $zero
    ori $a3, $zero, 0xFF
    addu $a2, $zero, $zero
.L8001BEE4:
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $a2
    sb $a3, 0x0($at)
    lui $at, %hi(D_80069509)
    addiu $at, $at, %lo(D_80069509)
    addu $at, $at, $a2
    sb $zero, 0x0($at)
    lui $at, %hi(D_8006950A)
    addiu $at, $at, %lo(D_8006950A)
    addu $at, $at, $a2
    sb $zero, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L8001BEE4
     addiu $a2, $a2, 0x3
    addu $v1, $zero, $zero
    ori $a3, $zero, 0xFF
    ori $a2, $zero, 0x1
.L8001BF30:
    sb $a3, 0x4C($a1)
    sb $a2, 0x4F($a1)
    sb $zero, 0x51($a1)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L8001BF30
     addiu $a1, $a1, 0x6
    addu $v1, $zero, $zero
    addu $a1, $zero, $zero
.L8001BF54:
    lw $v0, %gp_rel(member_stats)($gp)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a1
    sb $zero, 0x26($v0)
    sb $zero, 0x25($v0)
    sb $zero, 0x24($v0)
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L8001BF54
     addiu $a1, $a1, 0x3
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    lbu $v0, 0x2($v1)
    nop
    lui $at, %hi(stats_before_materia)
    sh $v0, %lo(stats_before_materia)($at)
    lbu $v0, 0x3($v1)
    nop
    lui $at, %hi(D_8006953E)
    sh $v0, %lo(D_8006953E)($at)
    lbu $v0, 0x4($v1)
    nop
    lui $at, %hi(D_80069540)
    sh $v0, %lo(D_80069540)($at)
    lbu $v0, 0x5($v1)
    nop
    lui $at, %hi(D_80069542)
    sh $v0, %lo(D_80069542)($at)
    lbu $v0, 0x6($v1)
    nop
    lui $at, %hi(D_80069544)
    sh $v0, %lo(D_80069544)($at)
    lbu $v0, 0x7($v1)
    nop
    lui $at, %hi(D_80069546)
    sh $v0, %lo(D_80069546)($at)
    lhu $v0, 0x12($v1)
    nop
    lui $at, %hi(D_80069550)
    sh $v0, %lo(D_80069550)($at)
    lhu $v0, 0x16($v1)
    andi $s0, $a0, 0xFF
    lui $at, %hi(D_80069552)
    sh $v0, %lo(D_80069552)($at)
    lbu $v0, 0x0($v1)
    addu $a0, $s0, $zero
    lui $at, %hi(bonuses_before_materia)
    sh $v0, %lo(bonuses_before_materia)($at)
    lbu $v0, 0x1($v1)
    addu $a1, $zero, $zero
    lui $at, %hi(D_8006953A)
    sh $v0, %lo(D_8006953A)($at)
    jal GetEquipmentStrength
     sb $zero, 0x23($v1)
    addu $a0, $s0, $zero
    lui $at, %hi(equipment_strengths)
    sh $v0, %lo(equipment_strengths)($at)
    jal GetEquipmentStrength
     ori $a1, $zero, 0x1
    addu $a0, $s0, $zero
    lui $at, %hi(D_8006954A)
    sh $v0, %lo(D_8006954A)($at)
    jal GetEquipmentStrength
     ori $a1, $zero, 0x2
    addu $a0, $s0, $zero
    lui $at, %hi(D_8006954C)
    sh $v0, %lo(D_8006954C)($at)
    jal GetEquipmentStrength
     ori $a1, $zero, 0x3
    lui $at, %hi(D_8006954E)
    sh $v0, %lo(D_8006954E)($at)
    jal CollectCommand
     ori $a0, $zero, 0x1
    jal CollectCommand
     ori $a0, $zero, 0x4
    ori $v1, $zero, 0x3
    lui $v0, %hi(D_80062E72)
    addiu $v0, $v0, %lo(D_80062E72)
.L8001C088:
    sh $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L8001C088
     addiu $v0, $v0, -0x2
    lw $v0, %gp_rel(member_stats)($gp)
    sh $zero, %gp_rel(materia_encounter_less)($gp)
    sb $zero, 0x43C($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    nop
    sb $zero, 0x43D($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    nop
    sb $zero, 0x437($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    nop
    sb $zero, 0x43E($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    nop
    sb $zero, 0x43F($v0)
    sb $zero, %gp_rel(preemptive_at_top_level)($gp)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
