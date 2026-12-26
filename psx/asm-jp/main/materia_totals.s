# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8001ADE4 StorePartyRates
# WHAT IT DOES: Puts what a member's materia do outside battles into his values.
# HOW: Gil and chocobos stop at 32, more and fewer battles at 255.
# Entry: the sums. Exit: the five bonuses.
.section .text.StorePartyRates, "ax", @progbits
.globl StorePartyRates
StorePartyRates:
    lh $v0, %gp_rel(materia_party_bonuses)($gp)
    nop
    slti $v0, $v0, 0x21
    bne $v0, $zero, .L8001ADFC
     ori $v0, $zero, 0x20
    sh $v0, %gp_rel(materia_party_bonuses)($gp)
.L8001ADFC:
    lh $v0, %gp_rel(D_80062CC0)($gp)
    nop
    slti $v0, $v0, 0x21
    bne $v0, $zero, .L8001AE14
     ori $v0, $zero, 0x20
    sh $v0, %gp_rel(D_80062CC0)($gp)
.L8001AE14:
    lh $v0, %gp_rel(D_80062CBE)($gp)
    nop
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L8001AE2C
     ori $v0, $zero, 0xFF
    sh $v0, %gp_rel(D_80062CBE)($gp)
.L8001AE2C:
    lh $v0, %gp_rel(materia_encounter_less)($gp)
    nop
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L8001AE44
     ori $v0, $zero, 0xFF
    sh $v0, %gp_rel(materia_encounter_less)($gp)
.L8001AE44:
    lw $a0, %gp_rel(member_stats)($gp)
    lbu $v1, %gp_rel(materia_party_bonuses)($gp)
    lbu $v0, 0x43C($a0)
    nop
    addu $v0, $v0, $v1
    sb $v0, 0x43C($a0)
    lw $a0, %gp_rel(member_stats)($gp)
    lbu $v1, %gp_rel(D_80062CBE)($gp)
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
    lbu $v1, %gp_rel(D_80062CC0)($gp)
    lbu $v0, 0x43E($a0)
    nop
    addu $v0, $v0, $v1
    sb $v0, 0x43E($a0)
    lw $a0, %gp_rel(member_stats)($gp)
    lbu $v1, %gp_rel(D_80062CC2)($gp)
    lbu $v0, 0x43F($a0)
    nop
    addu $v0, $v0, $v1
    jr $ra
     sb $v0, 0x43F($a0)

# @routine main 8001AEC0 ApplyPercentBonuses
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
.L8001AEF8:
    lh $v0, 0x0($v1)
    nop
    slti $v0, $v0, 0x65
    bne $v0, $zero, .L8001AF10
     addiu $a1, $a1, 0x1
    sh $a0, 0x0($v1)
.L8001AF10:
    slti $v0, $a1, 0xB
    bne $v0, $zero, .L8001AEF8
     addiu $v1, $v1, 0x2
    lui $v1, %hi(D_8006938C)
    addiu $v1, $v1, %lo(D_8006938C)
    lh $v0, 0x0($v1)
    nop
    slti $v0, $v0, 0x21
    bne $v0, $zero, .L8001AF40
     addu $a1, $zero, $zero
    ori $v0, $zero, 0x20
    sh $v0, 0x0($v1)
.L8001AF40:
    lui $a0, %hi(stat_changes)
    addiu $a0, $a0, %lo(stat_changes)
.L8001AF48:
    lh $v0, 0x0($a0)
    nop
    addu $v1, $v0, $zero
    andi $v0, $v0, 0x8000
    bne $v0, $zero, .L8001AF68
     addiu $a1, $a1, 0x1
    andi $v0, $v1, 0xFF
    sh $v0, 0x0($a0)
.L8001AF68:
    slti $v0, $a1, 0x6
    bne $v0, $zero, .L8001AF48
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
    lui $v0, %hi(D_8006937A)
    lh $v0, %lo(D_8006937A)($v0)
    nop
    mult $s5, $v0
    mflo $t3
    mult $t3, $a1
    lh $s6, 0x4($fp)
    mfhi $a0
    lui $v0, %hi(D_8006937C)
    lh $v0, %lo(D_8006937C)($v0)
    nop
    mult $s6, $v0
    mflo $t7
    mult $t7, $a1
    lh $s7, 0x6($fp)
    mfhi $a3
    lui $v0, %hi(D_8006937E)
    lh $v0, %lo(D_8006937E)($v0)
    nop
    mult $s7, $v0
    mflo $s0
    mult $s0, $a1
    lh $t8, 0x8($fp)
    mfhi $t0
    lui $v0, %hi(D_80069380)
    lh $v0, %lo(D_80069380)($v0)
    nop
    mult $t8, $v0
    mflo $s1
    mult $s1, $a1
    lh $t9, 0xA($fp)
    mfhi $t1
    lui $v0, %hi(D_80069382)
    lh $v0, %lo(D_80069382)($v0)
    nop
    mult $t9, $v0
    mflo $s2
    mult $s2, $a1
    sw $t9, 0x30($sp)
    lh $t9, 0x14($fp)
    mfhi $t2
    lui $v0, %hi(D_80069388)
    lh $v0, %lo(D_80069388)($v0)
    nop
    mult $t9, $v0
    mflo $s4
    mult $s4, $a1
    sw $t9, 0x40($sp)
    lui $t9, %hi(equipment_strengths)
    lh $t9, %lo(equipment_strengths)($t9)
    mfhi $t5
    lui $v0, %hi(D_80069384)
    lh $v0, %lo(D_80069384)($v0)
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
    lui $t9, %hi(D_800693DE)
    lh $t9, %lo(D_800693DE)($t9)
    mfhi $t4
    lui $v0, %hi(D_80069386)
    lh $v0, %lo(D_80069386)($v0)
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
    lui $v0, %hi(D_80069392)
    lhu $v0, %lo(D_80069392)($v0)
    sra $a2, $a2, 16
    addu $s5, $s5, $v0
    sh $s5, 0x2($fp)
    lui $v0, %hi(D_80069394)
    lhu $v0, %lo(D_80069394)($v0)
    slti $a2, $a2, 0x100
    addu $s6, $s6, $v0
    sh $s6, 0x4($fp)
    lui $v0, %hi(D_80069396)
    lhu $v0, %lo(D_80069396)($v0)
    lui $v1, %hi(D_8006938A)
    lh $v1, %lo(D_8006938A)($v1)
    addu $s7, $s7, $v0
    mfhi $a0
    sh $s7, 0x6($fp)
    lui $v0, %hi(D_80069398)
    lhu $v0, %lo(D_80069398)($v0)
    mult $a3, $v1
    addu $t8, $t8, $v0
    sh $t8, 0x8($fp)
    lw $t9, 0x30($sp)
    lui $v0, %hi(D_8006939A)
    lhu $v0, %lo(D_8006939A)($v0)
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
    lui $at, %hi(D_800693DE)
    sh $t9, %lo(D_800693DE)($at)
    mfhi $v0
    sra $v0, $v0, 5
    subu $v0, $v0, $v1
    addu $a3, $a3, $v0
    bne $a2, $zero, .L8001B234
     sh $a3, 0x16($fp)
    ori $v0, $zero, 0xFF
    sh $v0, 0x0($fp)
.L8001B234:
    sll $v0, $s5, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L8001B254
     sll $v0, $s6, 16
    ori $v0, $zero, 0xFF
    sh $v0, 0x2($fp)
    sll $v0, $s6, 16
.L8001B254:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L8001B270
     sll $v0, $s7, 16
    ori $v0, $zero, 0xFF
    sh $v0, 0x4($fp)
    sll $v0, $s7, 16
.L8001B270:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L8001B28C
     sll $v0, $t8, 16
    ori $v0, $zero, 0xFF
    sh $v0, 0x6($fp)
    sll $v0, $t8, 16
.L8001B28C:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L8001B2A8
     sll $v0, $t0, 16
    ori $v0, $zero, 0xFF
    sh $v0, 0x8($fp)
    sll $v0, $t0, 16
.L8001B2A8:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L8001B2C4
     sll $v0, $a1, 16
    ori $v0, $zero, 0xFF
    sh $v0, 0xA($fp)
    sll $v0, $a1, 16
.L8001B2C4:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2710
    bne $v0, $zero, .L8001B2E0
     sll $v0, $a3, 16
    ori $v0, $zero, 0x270F
    sh $v0, 0x14($fp)
    sll $v0, $a3, 16
.L8001B2E0:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3E8
    bne $v0, $zero, .L8001B2F4
     ori $v0, $zero, 0x3E7
    sh $v0, 0x16($fp)
.L8001B2F4:
    lh $v0, 0x0($fp)
    nop
    bgez $v0, .L8001B308
     nop
    sh $zero, 0x0($fp)
.L8001B308:
    lh $v0, 0x2($fp)
    nop
    bgez $v0, .L8001B31C
     nop
    sh $zero, 0x2($fp)
.L8001B31C:
    lh $v0, 0x0($t1)
    nop
    bgez $v0, .L8001B330
     nop
    sh $zero, 0x0($t1)
.L8001B330:
    lh $v0, 0x0($t2)
    nop
    bgez $v0, .L8001B344
     nop
    sh $zero, 0x0($t2)
.L8001B344:
    lh $v0, 0x0($t3)
    nop
    bgez $v0, .L8001B358
     nop
    sh $zero, 0x0($t3)
.L8001B358:
    lh $v0, 0x0($t4)
    nop
    bgez $v0, .L8001B36C
     nop
    sh $zero, 0x0($t4)
.L8001B36C:
    lh $v0, 0x0($t5)
    nop
    bgez $v0, .L8001B380
     nop
    sh $zero, 0x0($t5)
.L8001B380:
    lh $v0, 0x0($a0)
    nop
    bgez $v0, .L8001B394
     nop
    sh $zero, 0x0($a0)
.L8001B394:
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
    lui $v0, %hi(D_8006938C)
    lbu $v0, %lo(D_8006938C)($v0)
    nop
    sb $v0, 0x0($v1)
    lw $v1, %gp_rel(member_stats)($gp)
    lui $v0, %hi(D_8006938E)
    lbu $v0, %lo(D_8006938E)($v0)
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

# @routine main 8001B47C ApplySummonMateria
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
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    bne $v1, $zero, .L8001B520
     addiu $v1, $a1, -0x38
    lui $at, %hi(D_80069310)
    addiu $at, $at, %lo(D_80069310)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L8001B4EC
     addu $v0, $v1, $a0
    lui $at, %hi(D_80069310)
    addiu $at, $at, %lo(D_80069310)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
.L8001B4EC:
    addiu $a0, $a1, -0x38
    andi $a0, $a0, 0xFF
    jal WriteMagicEntry
     addu $a2, $a1, $zero
    jal CollectCommand
     ori $a0, $zero, 0x3
    lbu $v0, %gp_rel(summon_command_state)($gp)
    nop
    bne $v0, $zero, .L8001B538
     ori $v0, $zero, 0x1
    sb $v0, %gp_rel(summon_command_state)($gp)
    j .L8001B538
     nop
.L8001B520:
    lw $v0, %gp_rel(materia_info)($gp)
    nop
    sb $v1, 0x1A($v0)
    sb $a0, 0x1B($v0)
    ori $v0, $zero, 0x2
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001B538:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001B54C WriteSummonUses
# WHAT IT DOES: Puts the uses of the summons into the member's spell lines.
# HOW: Three tables of sixteen, one for each count.
# Entry: nothing. Exit: the lines 56 to 71.
.section .text.WriteSummonUses, "ax", @progbits
.globl WriteSummonUses
WriteSummonUses:
    ori $a0, $zero, 0x1C0
    ori $a1, $zero, 0x38
.L8001B554:
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_80069310)
    addiu $at, $at, %lo(D_80069310)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a0
    sb $v1, 0x10A($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_80069320)
    addiu $at, $at, %lo(D_80069320)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a0
    sb $v1, 0x10B($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_80069330)
    addiu $at, $at, %lo(D_80069330)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a0
    addiu $a0, $a0, 0x8
    sb $v1, 0x10C($v0)
    slti $v0, $a0, 0x240
    bne $v0, $zero, .L8001B554
     addiu $a1, $a1, 0x1
    jr $ra
     nop

# @routine main 8001B5C0 ApplyMagicMateria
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
    bne $v1, $zero, .L8001B658
     addu $a1, $v0, $zero
    addiu $s0, $a1, -0x1
    bltz $s0, .L8001B634
     sll $v0, $s1, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $v1, %hi(D_80072F46)
    addiu $v1, $v1, %lo(D_80072F46)
    addu $v0, $v0, $v1
    addu $s1, $s0, $v0
.L8001B610:
    lbu $a0, 0x0($s1)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L8001B628
     addiu $s1, $s1, -0x1
    jal CollectSpell
     nop
.L8001B628:
    addiu $s0, $s0, -0x1
    bgez $s0, .L8001B610
     nop
.L8001B634:
    jal CollectCommand
     ori $a0, $zero, 0x2
    lbu $v0, %gp_rel(magic_command_state)($gp)
    nop
    bne $v0, $zero, .L8001B6C8
     ori $v0, $zero, 0x1
    sb $v0, %gp_rel(magic_command_state)($gp)
    j .L8001B6C8
     nop
.L8001B658:
    addu $s0, $zero, $zero
    lw $a2, %gp_rel(materia_info)($gp)
    sll $v0, $s1, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $v1, %hi(D_80072F46)
    addiu $v1, $v1, %lo(D_80072F46)
    addu $a0, $v0, $v1
    addu $v1, $a2, $zero
.L8001B67C:
    lbu $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    addiu $s0, $s0, 0x1
    sb $zero, 0x1B($v1)
    sb $v0, 0x1A($v1)
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L8001B67C
     addiu $v1, $v1, 0x2
    blez $a1, .L8001B6C0
     addu $s0, $zero, $zero
    ori $a0, $zero, 0x1
    addu $v1, $a2, $zero
.L8001B6AC:
    sb $a0, 0x1B($v1)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $a1
    bne $v0, $zero, .L8001B6AC
     addiu $v1, $v1, 0x2
.L8001B6C0:
    ori $v0, $zero, 0x1
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001B6C8:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8001B6E0 ApplyCommandMateria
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
    bne $v1, $zero, .L8001B788
     addu $a2, $v0, $zero
    addiu $a0, $a2, -0x1
    bltz $a0, .L8001B754
     ori $a1, $zero, 0xFF
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $v1, %hi(D_80072F46)
    addiu $v1, $v1, %lo(D_80072F46)
    addu $v0, $v0, $v1
    addu $v1, $a0, $v0
.L8001B738:
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a1, .L8001B754
     nop
    addiu $a0, $a0, -0x1
    bgez $a0, .L8001B738
     addiu $v1, $v1, -0x1
.L8001B754:
    andi $v0, $s1, 0xFF
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(D_80072F46)
    addiu $v0, $v0, %lo(D_80072F46)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    lbu $a0, 0x0($v1)
    jal CollectCommand
     nop
    j .L8001B7F8
     nop
.L8001B788:
    addu $a0, $zero, $zero
    lw $a3, %gp_rel(materia_info)($gp)
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $v1, %hi(D_80072F46)
    addiu $v1, $v1, %lo(D_80072F46)
    addu $a1, $v0, $v1
    addu $v1, $a3, $zero
.L8001B7AC:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, 0x1
    sb $zero, 0x1B($v1)
    sb $v0, 0x1A($v1)
    slti $v0, $a0, 0x5
    bne $v0, $zero, .L8001B7AC
     addiu $v1, $v1, 0x2
    lbu $v0, 0x1($a3)
    nop
    bne $v0, $a2, .L8001B7E0
     addiu $v0, $a2, -0x1
    addiu $v0, $a2, -0x2
.L8001B7E0:
    sll $v0, $v0, 1
    addu $v0, $a3, $v0
    ori $v1, $zero, 0x1
    sb $v1, 0x1B($v0)
    ori $v0, $zero, 0x3
    sb $v0, %gp_rel(materia_effect_kind)($gp)
.L8001B7F8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001B810 CollectCommand
# WHAT IT DOES: Adds a command to those the materia give, unless it is there.
# HOW: new_command_count counts them.
# Entry: the command. Exit: its line.
.section .text.CollectCommand, "ax", @progbits
.globl CollectCommand
CollectCommand:
    addu $v1, $zero, $zero
    andi $a2, $a0, 0xFF
    addu $a1, $zero, $zero
.L8001B81C:
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a2, .L8001B87C
     addu $v0, $v1, $zero
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L8001B81C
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
.L8001B87C:
    jr $ra
     nop

# @routine main 8001B884 DropCommandReplacedByMug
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
.L8001B894:
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $a2, .L8001B8B8
     addiu $a0, $a0, 0x1
    j .L8001B8C4
     ori $a1, $zero, 0x1
.L8001B8B8:
    slti $v0, $a0, 0x10
    bne $v0, $zero, .L8001B894
     addiu $v1, $v1, 0x3
.L8001B8C4:
    addu $a0, $zero, $zero
    ori $t0, $zero, 0x1
    ori $a3, $zero, 0x5
    ori $a2, $zero, 0xFF
    addu $v1, $zero, $zero
.L8001B8D8:
    bne $a1, $t0, .L8001B90C
     addiu $a0, $a0, 0x1
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $a3, .L8001B910
     slti $v0, $a0, 0x10
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $v1
    sb $a2, 0x0($at)
.L8001B90C:
    slti $v0, $a0, 0x10
.L8001B910:
    bne $v0, $zero, .L8001B8D8
     addiu $v1, $v1, 0x3
    jr $ra
     nop

# @routine main 8001B920 WriteCommandMenu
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
.L8001B950:
    lbu $v1, 0x0($s0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L8001B9D8
     nop
    bne $v1, $s2, .L8001B988
     ori $v0, $zero, 0x3
    lbu $v0, %gp_rel(magic_command_state)($gp)
    nop
    bne $v0, $s2, .L8001B988
     ori $v0, $zero, 0x3
    ori $v0, $zero, 0x15
    sb $v0, 0x0($s0)
    lbu $v1, 0x0($s0)
    ori $v0, $zero, 0x3
.L8001B988:
    bne $v1, $v0, .L8001B9B0
     nop
    lbu $v0, %gp_rel(summon_command_state)($gp)
    nop
    bne $v0, $s2, .L8001B9B0
     ori $v0, $zero, 0x16
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $s1
    sb $v0, 0x0($at)
.L8001B9B0:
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
.L8001B9D8:
    addiu $s0, $s0, 0x3
    lui $v0, %hi(bonuses_before_materia)
    addiu $v0, $v0, %lo(bonuses_before_materia)
    slt $v0, $s0, $v0
    bne $v0, $zero, .L8001B950
     addiu $s1, $s1, 0x3
    lw $v1, %gp_rel(menu_command_count)($gp)
    lw $a0, %gp_rel(member_stats)($gp)
    addiu $v0, $v1, -0x1
    bgez $v0, .L8001BA0C
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x2
    sra $v0, $v0, 2
.L8001BA0C:
    addiu $v0, $v0, 0x1
    sb $v0, 0x21($a0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001BA30 GetCommandMenuPlace
# WHAT IT DOES: Finds the place of a command in the menu.
# HOW: The attack and what replaces it come first, then magic, summons and items. The others take the
#      places of magic and summons when those are missing, then the first free one from the fifth on.
#      With none free there is no return, and 0 is what is left in the register.
# Entry: the command. Exit: the place.
.section .text.GetCommandMenuPlace, "ax", @progbits
.globl GetCommandMenuPlace
GetCommandMenuPlace:
    ori $v0, $zero, 0x18
    beq $a0, $v0, .L8001BA5C
     ori $v0, $zero, 0x19
    beq $a0, $v0, .L8001BA5C
     ori $v0, $zero, 0x1A
    beq $a0, $v0, .L8001BA5C
     ori $v0, $zero, 0x1B
    beq $a0, $v0, .L8001BA5C
     ori $v0, $zero, 0x1
    bne $a0, $v0, .L8001BA64
     ori $v0, $zero, 0x4
.L8001BA5C:
    j .L8001BB04
     addu $v0, $zero, $zero
.L8001BA64:
    beq $a0, $v0, .L8001BA74
     ori $v0, $zero, 0x17
    bne $a0, $v0, .L8001BA7C
     ori $v0, $zero, 0x2
.L8001BA74:
    j .L8001BB04
     ori $v0, $zero, 0x3
.L8001BA7C:
    beq $a0, $v0, .L8001BAB0
     ori $v0, $zero, 0x15
    beq $a0, $v0, .L8001BAB0
     ori $v0, $zero, 0x3
    beq $a0, $v0, .L8001BAD0
     ori $v0, $zero, 0x16
    beq $a0, $v0, .L8001BB04
     ori $v0, $zero, 0x2
    lbu $v0, %gp_rel(magic_command_state)($gp)
    nop
    bne $v0, $zero, .L8001BAB8
     ori $v0, $zero, 0x1
    sb $v0, %gp_rel(magic_command_state)($gp)
.L8001BAB0:
    j .L8001BB04
     ori $v0, $zero, 0x1
.L8001BAB8:
    lbu $v0, %gp_rel(summon_command_state)($gp)
    nop
    bne $v0, $zero, .L8001BAD8
     ori $v1, $zero, 0x4
    ori $v0, $zero, 0x1
    sb $v0, %gp_rel(summon_command_state)($gp)
.L8001BAD0:
    j .L8001BB04
     ori $v0, $zero, 0x2
.L8001BAD8:
    lw $v0, %gp_rel(member_stats)($gp)
    ori $a1, $zero, 0xFF
    addiu $a0, $v0, 0x18
.L8001BAE4:
    lbu $v0, 0x4C($a0)
    nop
    beq $v0, $a1, .L8001BB04
     addu $v0, $v1, $zero
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L8001BAE4
     addiu $a0, $a0, 0x6
.L8001BB04:
    jr $ra
     nop

# @routine main 8001BB0C WriteMenuCommand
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
    lui $at, %hi(D_8007062D)
    addiu $at, $at, %lo(D_8007062D)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a2
    sb $v1, 0x4E($v0)
.L8001BB84:
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    bne $t0, $v0, .L8001BBDC
     nop
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_8006939D)
    addiu $at, $at, %lo(D_8006939D)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a2
    sb $v1, 0x50($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_8006939E)
    addiu $at, $at, %lo(D_8006939E)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a2
    j .L8001BBEC
     sb $v1, 0x51($v0)
.L8001BBDC:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x10
    bne $v0, $zero, .L8001BB84
     addiu $a1, $a1, 0x3
.L8001BBEC:
    jr $ra
     nop

# @routine main 8001BBF4 WriteSpellList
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
.L8001BC0C:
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
    lui $at, %hi(D_800693E9)
    addiu $at, $at, %lo(D_800693E9)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a0
    sb $v1, 0x10A($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_800693EA)
    addiu $at, $at, %lo(D_800693EA)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a0
    sb $v1, 0x10B($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_800693EB)
    addiu $at, $at, %lo(D_800693EB)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a0
    sb $v1, 0x10C($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_800693EC)
    addiu $at, $at, %lo(D_800693EC)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a0
    sb $v1, 0x10F($v0)
    slti $v0, $s1, 0x38
    bne $v0, $zero, .L8001BC0C
     addiu $s0, $s0, 0x5
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001BCC4 CollectSpell
# WHAT IT DOES: Adds a spell to those the materia give, unless it is there.
# HOW: new_spell_count counts them.
# Entry: the spell. Exit: the new spells.
.section .text.CollectSpell, "ax", @progbits
.globl CollectSpell
CollectSpell:
    addu $a1, $zero, $zero
    andi $a2, $a0, 0xFF
    addu $v1, $zero, $zero
.L8001BCD0:
    lui $at, %hi(new_spells)
    addiu $at, $at, %lo(new_spells)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a2, .L8001BD24
     nop
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x38
    bne $v0, $zero, .L8001BCD0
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
.L8001BD24:
    jr $ra
     nop

# @routine main 8001BD2C WriteMagicEntry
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
    lui $at, %hi(D_80070730)
    addiu $at, $at, %lo(D_80070730)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    addu $v0, $v0, $a1
    sb $a0, 0x109($v0)
    lw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(D_80070738)
    addiu $at, $at, %lo(D_80070738)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    addu $v0, $v0, $a1
    jr $ra
     sb $v1, 0x10D($v0)

# @routine main 8001BD8C ResetStatWork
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
.L8001BDBC:
    lui $at, %hi(new_spells)
    addiu $at, $at, %lo(new_spells)
    addu $at, $at, $a2
    sb $t0, 0x0($at)
    sb $zero, 0x3($a3)
    sb $zero, 0x2($a3)
    addiu $a3, $a3, 0x5
    lui $at, %hi(D_800693E9)
    addiu $at, $at, %lo(D_800693E9)
    addu $at, $at, $a2
    sb $zero, 0x0($at)
    lui $at, %hi(D_800693EC)
    addiu $at, $at, %lo(D_800693EC)
    addu $at, $at, $a2
    sb $zero, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x38
    bne $v0, $zero, .L8001BDBC
     addiu $a2, $a2, 0x5
    addu $v1, $zero, $zero
    ori $a3, $zero, 0xFF
    addu $a2, $a1, $zero
.L8001BE14:
    sb $a3, 0x108($a2)
    sb $zero, 0x10C($a2)
    sb $zero, 0x10B($a2)
    sb $zero, 0x10A($a2)
    sb $zero, 0x10F($a2)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x60
    bne $v0, $zero, .L8001BE14
     addiu $a2, $a2, 0x8
    addu $v1, $zero, $zero
.L8001BE3C:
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
    bne $v0, $zero, .L8001BE3C
     nop
    ori $v1, $zero, 0xB
    lui $v0, %hi(D_8006938E)
    addiu $v0, $v0, %lo(D_8006938E)
.L8001BE88:
    sh $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L8001BE88
     addiu $v0, $v0, -0x2
    ori $v1, $zero, 0x5
    lui $v0, %hi(D_8006939A)
    addiu $v0, $v0, %lo(D_8006939A)
.L8001BEA4:
    sh $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L8001BEA4
     addiu $v0, $v0, -0x2
    addu $v1, $zero, $zero
    ori $a3, $zero, 0xFF
    addu $a2, $zero, $zero
.L8001BEC0:
    lui $at, %hi(new_commands)
    addiu $at, $at, %lo(new_commands)
    addu $at, $at, $a2
    sb $a3, 0x0($at)
    lui $at, %hi(D_8006939D)
    addiu $at, $at, %lo(D_8006939D)
    addu $at, $at, $a2
    sb $zero, 0x0($at)
    lui $at, %hi(D_8006939E)
    addiu $at, $at, %lo(D_8006939E)
    addu $at, $at, $a2
    sb $zero, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L8001BEC0
     addiu $a2, $a2, 0x3
    addu $v1, $zero, $zero
    ori $a3, $zero, 0xFF
    ori $a2, $zero, 0x1
.L8001BF0C:
    sb $a3, 0x4C($a1)
    sb $a2, 0x4F($a1)
    sb $zero, 0x51($a1)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L8001BF0C
     addiu $a1, $a1, 0x6
    addu $v1, $zero, $zero
    addu $a1, $zero, $zero
.L8001BF30:
    lw $v0, %gp_rel(member_stats)($gp)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a1
    sb $zero, 0x26($v0)
    sb $zero, 0x25($v0)
    sb $zero, 0x24($v0)
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L8001BF30
     addiu $a1, $a1, 0x3
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    lbu $v0, 0x2($v1)
    nop
    lui $at, %hi(stats_before_materia)
    sh $v0, %lo(stats_before_materia)($at)
    lbu $v0, 0x3($v1)
    nop
    lui $at, %hi(D_800693D2)
    sh $v0, %lo(D_800693D2)($at)
    lbu $v0, 0x4($v1)
    nop
    lui $at, %hi(D_800693D4)
    sh $v0, %lo(D_800693D4)($at)
    lbu $v0, 0x5($v1)
    nop
    lui $at, %hi(D_800693D6)
    sh $v0, %lo(D_800693D6)($at)
    lbu $v0, 0x6($v1)
    nop
    lui $at, %hi(D_800693D8)
    sh $v0, %lo(D_800693D8)($at)
    lbu $v0, 0x7($v1)
    nop
    lui $at, %hi(D_800693DA)
    sh $v0, %lo(D_800693DA)($at)
    lhu $v0, 0x12($v1)
    nop
    lui $at, %hi(D_800693E4)
    sh $v0, %lo(D_800693E4)($at)
    lhu $v0, 0x16($v1)
    andi $s0, $a0, 0xFF
    lui $at, %hi(D_800693E6)
    sh $v0, %lo(D_800693E6)($at)
    lbu $v0, 0x0($v1)
    addu $a0, $s0, $zero
    lui $at, %hi(bonuses_before_materia)
    sh $v0, %lo(bonuses_before_materia)($at)
    lbu $v0, 0x1($v1)
    addu $a1, $zero, $zero
    lui $at, %hi(D_800693CE)
    sh $v0, %lo(D_800693CE)($at)
    jal GetEquipmentStrength
     sb $zero, 0x23($v1)
    addu $a0, $s0, $zero
    lui $at, %hi(equipment_strengths)
    sh $v0, %lo(equipment_strengths)($at)
    jal GetEquipmentStrength
     ori $a1, $zero, 0x1
    addu $a0, $s0, $zero
    lui $at, %hi(D_800693DE)
    sh $v0, %lo(D_800693DE)($at)
    jal GetEquipmentStrength
     ori $a1, $zero, 0x2
    addu $a0, $s0, $zero
    lui $at, %hi(D_800693E0)
    sh $v0, %lo(D_800693E0)($at)
    jal GetEquipmentStrength
     ori $a1, $zero, 0x3
    lui $at, %hi(D_800693E2)
    sh $v0, %lo(D_800693E2)($at)
    jal CollectCommand
     ori $a0, $zero, 0x1
    jal CollectCommand
     ori $a0, $zero, 0x4
    ori $v1, $zero, 0x3
    lui $v0, %hi(D_80062CC2)
    addiu $v0, $v0, %lo(D_80062CC2)
.L8001C064:
    sh $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L8001C064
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
