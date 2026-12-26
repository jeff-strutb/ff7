# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80017214 SplitMateriaWord
# WHAT IT DOES: Takes a materia's word apart and tells its level.
# HOW: The low byte is the number, the rest is the AP.
# Entry: the word, where AP and number go. Exit: the level.
.section .text.SplitMateriaWord, "ax", @progbits
.globl SplitMateriaWord
SplitMateriaWord:
    addiu $sp, $sp, -0x18
    addu $v0, $a0, $zero
    sw $ra, 0x10($sp)
    sb $v0, 0x0($a2)
    srl $v0, $v0, 8
    sw $v0, 0x0($a1)
    lbu $a0, 0x0($a2)
    jal GetMateriaLevel
     addu $a1, $v0, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80017248 AddMateriaAp
# WHAT IT DOES: Gives a member of the party's materia the AP won in a battle.
# HOW: Goes over the slots of the weapon, then of the armour. Each has a growth: none, once, twice or
#      three times. Enemy Skill and materia at their top are left alone. A bit is set for each materia
#      that gained a level. One that reached its last level is born anew and its AP are set to the
#      top.
# Entry: the member, the AP. Exit: the bits in raised_materia.
.section .text.AddMateriaAp, "ax", @progbits
.globl AddMateriaAp
AddMateriaAp:
    addiu $sp, $sp, -0x60
    sll $v0, $a0, 16
    sw $s0, 0x38($sp)
    sra $s0, $v0, 16
    sll $v0, $s0, 1
    sw $s6, 0x50($sp)
    sw $s2, 0x40($sp)
    lui $s2, %hi(raised_materia)
    addiu $s2, $s2, %lo(raised_materia)
    sw $ra, 0x5C($sp)
    sw $fp, 0x58($sp)
    sw $s7, 0x54($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s1, 0x3C($sp)
    sb $zero, %gp_rel(materia_info_only)($gp)
    lui $at, %hi(raised_materia)
    addiu $at, $at, %lo(raised_materia)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    sh $a1, 0x18($sp)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80017620
     addu $s6, $a0, $zero
    jal GetMemberBattleRecord
     addu $a0, $s0, $zero
    addu $s1, $zero, $zero
    lui $s4, 0xFF
    ori $s4, $s4, 0xFFFF
    lhu $s3, 0x18($sp)
    ori $s7, $zero, 0x1
    sw $v0, %gp_rel(member_stats)($gp)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    sll $s5, $s3, 1
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    addu $fp, $s5, $s3
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_8009BDC8)
    addiu $v1, $v1, %lo(D_8009BDC8)
    addu $s0, $v0, $v1
.L80017320:
    addiu $a1, $sp, 0x10
    lw $a0, 0x0($s0)
    jal SplitMateriaWord
     addiu $a2, $sp, 0x14
    addu $s2, $v0, $zero
    lbu $v1, 0x14($sp)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80017438
     ori $v0, $zero, 0x2C
    beq $v1, $v0, .L80017438
     nop
    lw $a0, 0x10($sp)
    nop
    beq $a0, $s4, .L80017438
     nop
    lw $v0, %gp_rel(member_stats)($gp)
    nop
    lbu $v1, 0x40E($v0)
    nop
    beq $v1, $s7, .L800173A4
     nop
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L80017390
     nop
    beq $v1, $zero, .L800173C4
     addiu $a1, $sp, 0x10
    j .L800173A4
     nop
.L80017390:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800173B0
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800173B8
     nop
.L800173A4:
    lw $v0, 0x10($sp)
    j .L800173BC
     addu $v0, $s3, $v0
.L800173B0:
    j .L800173BC
     addu $v0, $s5, $a0
.L800173B8:
    addu $v0, $fp, $a0
.L800173BC:
    sw $v0, 0x10($sp)
    addiu $a1, $sp, 0x10
.L800173C4:
    addiu $a2, $sp, 0x14
    lw $a0, 0x10($sp)
    lbu $v0, 0x14($sp)
    and $a0, $a0, $s4
    sll $a0, $a0, 8
    or $a0, $a0, $v0
    jal SplitMateriaWord
     sw $a0, 0x0($s0)
    addu $a2, $v0, $zero
    slt $v0, $s2, $a2
    beq $v0, $zero, .L80017438
     sll $v1, $s6, 16
    sra $v1, $v1, 15
    lui $a3, %hi(raised_materia)
    addiu $a3, $a3, %lo(raised_materia)
    addu $v1, $v1, $a3
    sllv $a0, $s7, $s1
    lhu $v0, 0x0($v1)
    lw $a1, %gp_rel(materia_level_count)($gp)
    or $v0, $v0, $a0
    bne $a2, $a1, .L80017438
     sh $v0, 0x0($v1)
    lbu $a0, 0x14($sp)
    jal AddNewMateria
     nop
    lbu $v0, 0x14($sp)
    addiu $v1, $zero, -0x100
    or $v0, $v0, $v1
    sw $v0, 0x0($s0)
.L80017438:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L80017320
     addiu $s0, $s0, 0x4
    addu $s1, $zero, $zero
    lui $s4, 0xFF
    sll $s0, $s6, 16
    sra $s0, $s0, 16
    ori $s4, $s4, 0xFFFF
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    lhu $s3, 0x18($sp)
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    sll $s5, $s3, 1
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA5)
    addiu $at, $at, %lo(D_8009BDA5)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    addu $a3, $s5, $s3
    jal GetArmorRecord
     sw $a3, 0x30($sp)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $s7, $zero, 0x1
    sll $v1, $v1, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    addu $fp, $v0, $zero
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_8009BDE8)
    addiu $v1, $v1, %lo(D_8009BDE8)
    addu $s0, $v0, $v1
.L800174F4:
    addiu $a1, $sp, 0x10
    lw $a0, 0x0($s0)
    jal SplitMateriaWord
     addiu $a2, $sp, 0x14
    addu $s2, $v0, $zero
    lbu $v1, 0x14($sp)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80017610
     ori $v0, $zero, 0x2C
    beq $v1, $v0, .L80017610
     nop
    lw $a0, 0x10($sp)
    nop
    beq $a0, $s4, .L80017610
     nop
    lbu $v1, 0x11($fp)
    nop
    beq $v1, $s7, .L80017570
     nop
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L8001755C
     nop
    beq $v1, $zero, .L80017598
     addiu $a1, $sp, 0x10
    j .L80017570
     nop
.L8001755C:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L8001757C
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L80017584
     nop
.L80017570:
    lw $v0, 0x10($sp)
    j .L80017590
     addu $v0, $s3, $v0
.L8001757C:
    j .L80017590
     addu $v0, $s5, $a0
.L80017584:
    lw $a3, 0x30($sp)
    nop
    addu $v0, $a3, $a0
.L80017590:
    sw $v0, 0x10($sp)
    addiu $a1, $sp, 0x10
.L80017598:
    addiu $a2, $sp, 0x14
    lw $a0, 0x10($sp)
    lbu $v0, 0x14($sp)
    and $a0, $a0, $s4
    sll $a0, $a0, 8
    or $a0, $a0, $v0
    jal SplitMateriaWord
     sw $a0, 0x0($s0)
    addu $a2, $v0, $zero
    slt $v0, $s2, $a2
    beq $v0, $zero, .L80017610
     sll $a0, $s6, 16
    sra $a0, $a0, 15
    lui $a3, %hi(raised_materia)
    addiu $a3, $a3, %lo(raised_materia)
    addu $a0, $a0, $a3
    addiu $v1, $s1, 0x8
    sllv $v1, $s7, $v1
    lhu $v0, 0x0($a0)
    lw $a1, %gp_rel(materia_level_count)($gp)
    or $v0, $v0, $v1
    bne $a2, $a1, .L80017610
     sh $v0, 0x0($a0)
    lbu $a0, 0x14($sp)
    jal AddNewMateria
     nop
    lbu $v0, 0x14($sp)
    addiu $v1, $zero, -0x100
    or $v0, $v0, $v1
    sw $v0, 0x0($s0)
.L80017610:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L800174F4
     addiu $s0, $s0, 0x4
.L80017620:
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

# @routine main 80017654 UpdatePartyWideBonuses
# WHAT IT DOES: Adds up what the party's materia do outside a battle: more gil, more or fewer
#      battles, chocobos met, first strikes.
# HOW: 16 means as always. The amounts of all three are added and kept below 32, the last below 85.
#      Whoever has the bit for a longer way under water, or another of its sort, sets it for all.
# Entry: the party. Exit: the four bytes from 80062F18 on, bit 7 of partyFieldFlags.
.section .text.UpdatePartyWideBonuses, "ax", @progbits
.globl UpdatePartyWideBonuses
UpdatePartyWideBonuses:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $v0, %hi(partyFieldFlags)
    addiu $v0, $v0, %lo(partyFieldFlags)
    sw $s3, 0x1C($sp)
    addu $s3, $v0, $zero
    sw $ra, 0x20($sp)
    lbu $v1, 0x0($s3)
    ori $v0, $zero, 0x10
    lui $at, %hi(gil_bonus)
    sb $v0, %lo(gil_bonus)($at)
    lui $at, %hi(encounter_rate)
    sb $v0, %lo(encounter_rate)($at)
    lui $at, %hi(chocobo_bonus)
    sb $zero, %lo(chocobo_bonus)($at)
    lui $at, %hi(preemptive_bonus)
    sb $v0, %lo(preemptive_bonus)($at)
    andi $v1, $v1, 0x7F
    sb $v1, 0x0($s3)
.L800176B4:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80017758
     nop
    jal GetMemberBattleRecord
     addu $a0, $s0, $zero
    lui $v1, %hi(gil_bonus)
    lbu $v1, %lo(gil_bonus)($v1)
    sw $v0, %gp_rel(member_stats)($gp)
    lbu $a0, 0x43C($v0)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(gil_bonus)
    sb $v1, %lo(gil_bonus)($at)
    lbu $a1, 0x43D($v0)
    lui $v1, %hi(chocobo_bonus)
    lbu $v1, %lo(chocobo_bonus)($v1)
    lbu $a0, 0x43E($v0)
    lbu $a2, 0x437($v0)
    addu $v1, $v1, $a0
    lui $at, %hi(chocobo_bonus)
    sb $v1, %lo(chocobo_bonus)($at)
    lui $v1, %hi(preemptive_bonus)
    lbu $v1, %lo(preemptive_bonus)($v1)
    lbu $a0, 0x43F($v0)
    addu $s2, $s2, $a1
    addu $v1, $v1, $a0
    lui $at, %hi(preemptive_bonus)
    sb $v1, %lo(preemptive_bonus)($at)
    lbu $v0, 0x23($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L80017758
     addu $s1, $s1, $a2
    lbu $v0, 0x0($s3)
    nop
    ori $v0, $v0, 0x80
    sb $v0, 0x0($s3)
.L80017758:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800176B4
     addiu $v1, $s2, 0x10
    slt $v0, $v1, $s1
    bne $v0, $zero, .L80017778
     ori $v0, $zero, 0x2
    subu $v0, $v1, $s1
.L80017778:
    lui $at, %hi(encounter_rate)
    sb $v0, %lo(encounter_rate)($at)
    lui $v0, %hi(gil_bonus)
    lbu $v0, %lo(gil_bonus)($v0)
    nop
    sltiu $v0, $v0, 0x21
    bne $v0, $zero, .L800177A0
     ori $v0, $zero, 0x20
    lui $at, %hi(gil_bonus)
    sb $v0, %lo(gil_bonus)($at)
.L800177A0:
    lui $v0, %hi(encounter_rate)
    lbu $v0, %lo(encounter_rate)($v0)
    nop
    sltiu $v0, $v0, 0x21
    bne $v0, $zero, .L800177C0
     ori $v0, $zero, 0x20
    lui $at, %hi(encounter_rate)
    sb $v0, %lo(encounter_rate)($at)
.L800177C0:
    lui $v0, %hi(chocobo_bonus)
    lbu $v0, %lo(chocobo_bonus)($v0)
    nop
    sltiu $v0, $v0, 0x21
    bne $v0, $zero, .L800177E0
     ori $v0, $zero, 0x20
    lui $at, %hi(chocobo_bonus)
    sb $v0, %lo(chocobo_bonus)($at)
.L800177E0:
    lui $v0, %hi(preemptive_bonus)
    lbu $v0, %lo(preemptive_bonus)($v0)
    nop
    sltiu $v0, $v0, 0x56
    bne $v0, $zero, .L80017800
     ori $v0, $zero, 0x55
    lui $at, %hi(preemptive_bonus)
    sb $v0, %lo(preemptive_bonus)($at)
.L80017800:
    lbu $v0, %gp_rel(preemptive_at_top_level)($gp)
    nop
    beq $v0, $zero, .L80017828
     nop
    lui $v0, %hi(preemptive_bonus)
    lbu $v0, %lo(preemptive_bonus)($v0)
    nop
    ori $v0, $v0, 0x80
    lui $at, %hi(preemptive_bonus)
    sb $v0, %lo(preemptive_bonus)($at)
.L80017828:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 80017848 UpdateCharacterStats
# WHAT IT DOES: Works out the values a member of the party fights with, from level, equipment and
#      materia.
# HOW: The materia of weapon and armour are copied side by side. Each adds its own, then the joined
#      pairs do. The sums are kept between 0 and 255. Spells that a pair boosted cost more. HP and MP
#      change places when a materia says so, are at least 10, and the saved game gets them.
# Entry: the member. Exit: the member's UnitStats and the saved character.
.section .text.UpdateCharacterStats, "ax", @progbits
.globl UpdateCharacterStats
UpdateCharacterStats:
    addiu $sp, $sp, -0x50
    sw $s4, 0x48($sp)
    addu $s4, $a0, $zero
    sw $s0, 0x38($sp)
    andi $s0, $s4, 0xFF
    sw $ra, 0x4C($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80017E20
     nop
    jal GetArmorSlots
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal GetMemberBattleRecord
     addu $s2, $v0, $zero
    addu $a1, $v0, $zero
    sw $a1, %gp_rel(member_stats)($gp)
    jal ResetStatWork
     addu $a0, $s0, $zero
    sb $zero, %gp_rel(materia_info_only)($gp)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    addu $s1, $zero, $zero
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lui $a0, %hi(worn_materia)
    addiu $a0, $a0, %lo(worn_materia)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_8009BDC8)
    addiu $v1, $v1, %lo(D_8009BDC8)
    addu $s0, $v0, $v1
.L800178F8:
    lw $v0, 0x0($s0)
    addiu $s0, $s0, 0x4
    addiu $s1, $s1, 0x1
    sw $v0, 0x0($a0)
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L800178F8
     addiu $a0, $a0, 0x4
    andi $v0, $s4, 0xFF
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    ori $s1, $zero, 0x8
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lui $a0, %hi(D_80069520)
    addiu $a0, $a0, %lo(D_80069520)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_8009BDE8)
    addiu $v1, $v1, %lo(D_8009BDE8)
    addu $s0, $v0, $v1
.L80017960:
    lw $v0, 0x0($s0)
    addiu $s0, $s0, 0x4
    addiu $s1, $s1, 0x1
    sw $v0, 0x0($a0)
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L80017960
     addiu $a0, $a0, 0x4
    addu $s1, $zero, $zero
    lui $s0, %hi(worn_materia)
    addiu $s0, $s0, %lo(worn_materia)
.L80017988:
    lw $a0, 0x0($s0)
    addiu $s0, $s0, 0x4
    jal ApplyMateria
     addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L80017988
     nop
    lui $s0, %hi(worn_materia)
    addiu $s0, $s0, %lo(worn_materia)
    addu $s1, $zero, $zero
.L800179B0:
    lw $a2, 0x0($s0)
    addiu $s0, $s0, 0x4
    lw $a3, 0x0($s0)
    addiu $s0, $s0, 0x4
    lw $v1, %gp_rel(member_stats)($gp)
    sll $v0, $s1, 1
    addu $v0, $v0, $v1
    lbu $a0, 0x424($v0)
    lbu $a1, 0x425($v0)
    addiu $s1, $s1, 0x1
    sw $zero, 0x10($sp)
    sw $zero, 0x14($sp)
    jal ApplySlotPair
     sw $zero, 0x18($sp)
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L800179B0
     ori $s3, $zero, 0x1
    lui $s0, %hi(D_80069520)
    addiu $s0, $s0, %lo(D_80069520)
    addu $s1, $zero, $zero
.L80017A00:
    lbu $a0, 0x0($s2)
    addiu $s2, $s2, 0x1
    lbu $a1, 0x0($s2)
    addiu $s2, $s2, 0x1
    lw $a2, 0x0($s0)
    addiu $s0, $s0, 0x4
    lw $a3, 0x0($s0)
    addiu $s0, $s0, 0x4
    addiu $s1, $s1, 0x1
    sw $zero, 0x10($sp)
    sw $zero, 0x14($sp)
    jal ApplySlotPair
     sw $s3, 0x18($sp)
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L80017A00
     nop
    jal WriteSpellList
     nop
    jal WriteCommandMenu
     nop
    jal WriteSummonUses
     nop
    jal ApplyPercentBonuses
     nop
    lui $a1, %hi(equipment_strengths)
    addiu $a1, $a1, %lo(equipment_strengths)
    lw $a2, %gp_rel(member_stats)($gp)
    lhu $v0, 0x0($a1)
    lbu $v1, 0x2($a2)
    lui $s0, %hi(D_80069520)
    addiu $s0, $s0, %lo(D_80069520)
    addu $v1, $v1, $v0
    sh $v1, 0x0($a1)
    lbu $a0, 0x3($a2)
    lhu $v0, 0x2($a1)
    sll $v1, $v1, 16
    addu $a3, $a0, $v0
    sh $a3, 0x2($a1)
    lbu $a0, 0x4($a2)
    lhu $v0, 0x4($a1)
    sra $v1, $v1, 16
    addu $t0, $a0, $v0
    sh $t0, 0x4($a1)
    lbu $a0, 0x5($a2)
    lhu $v0, 0x6($a1)
    slti $v1, $v1, 0x100
    addu $a0, $a0, $v0
    bne $v1, $zero, .L80017ACC
     sh $a0, 0x6($a1)
    ori $v0, $zero, 0xFF
    sh $v0, 0x0($a1)
.L80017ACC:
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L80017AEC
     sll $v0, $t0, 16
    ori $v0, $zero, 0xFF
    sh $v0, 0x2($a1)
    sll $v0, $t0, 16
.L80017AEC:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L80017B08
     sll $v0, $a0, 16
    ori $v0, $zero, 0xFF
    sh $v0, 0x4($a1)
    sll $v0, $a0, 16
.L80017B08:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L80017B1C
     ori $v0, $zero, 0xFF
    sh $v0, 0x6($a1)
.L80017B1C:
    lh $v0, 0x0($a1)
    nop
    bgez $v0, .L80017B30
     nop
    sh $zero, 0x0($a1)
.L80017B30:
    lh $v0, 0x2($a1)
    nop
    bgez $v0, .L80017B44
     nop
    sh $zero, 0x2($a1)
.L80017B44:
    lh $v0, 0x4($a1)
    nop
    bgez $v0, .L80017B58
     nop
    sh $zero, 0x4($a1)
.L80017B58:
    lh $v0, 0x6($a1)
    nop
    bgez $v0, .L80017B6C
     addu $s1, $zero, $zero
    sh $zero, 0x6($a1)
.L80017B6C:
    lhu $v0, 0x0($a1)
    nop
    sh $v0, 0x8($a2)
    lhu $v0, 0x2($a1)
    nop
    sh $v0, 0xA($a2)
    lhu $v0, 0x4($a1)
    nop
    sh $v0, 0xC($a2)
    lhu $v0, 0x6($a1)
    addiu $s0, $s0, -0x20
    jal StorePartyRates
     sh $v0, 0xE($a2)
.L80017BA0:
    lw $a0, 0x0($s0)
    addiu $s0, $s0, 0x4
    jal ApplyMegaAllMateria
     addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L80017BA0
     nop
    jal ArrangeMagicMenu
     andi $a0, $s4, 0xFF
    addu $s1, $zero, $zero
    lui $a2, 0x6666
    ori $a2, $a2, 0x6667
.L80017BD0:
    lw $v0, %gp_rel(member_stats)($gp)
    sll $v1, $s1, 3
    addu $a1, $v0, $v1
    lbu $v0, 0x10F($a1)
    nop
    andi $v0, $v0, 0xE0
    beq $v0, $zero, .L80017C30
     srl $v0, $v0, 5
    lbu $a0, 0x109($a1)
    nop
    mult $a0, $v0
    mflo $v1
    mult $v1, $a2
    addiu $a0, $a0, 0x1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    slti $v0, $a0, 0x100
    bne $v0, $zero, .L80017C2C
     nop
    ori $a0, $zero, 0xFF
.L80017C2C:
    sb $a0, 0x109($a1)
.L80017C30:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x48
    bne $v0, $zero, .L80017BD0
     nop
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    lbu $v0, 0x23($v1)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L80017C70
     nop
    lhu $v0, 0x16($v1)
    lh $s1, 0x12($v1)
    sh $v0, 0x12($v1)
    sh $s1, 0x16($v1)
    lw $v1, %gp_rel(member_stats)($gp)
.L80017C70:
    nop
    lh $v0, 0x12($v1)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L80017C8C
     ori $v0, $zero, 0xA
    sh $v0, 0x12($v1)
.L80017C8C:
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    lh $v0, 0x16($v1)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L80017CAC
     ori $v0, $zero, 0xA
    sh $v0, 0x16($v1)
.L80017CAC:
    lw $a0, %gp_rel(member_stats)($gp)
    nop
    lh $v0, 0x12($a0)
    lh $v1, 0x10($a0)
    addu $a1, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L80017D1C
     andi $v0, $s4, 0xFF
    sh $a1, 0x10($a0)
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
    lui $at, %hi(D_8009BDB4)
    addiu $at, $at, %lo(D_8009BDB4)
    addu $at, $at, $v0
    sh $a1, 0x0($at)
    lw $a0, %gp_rel(member_stats)($gp)
.L80017D1C:
    nop
    lh $v0, 0x16($a0)
    lh $v1, 0x14($a0)
    addu $a1, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L80017D84
     andi $v0, $s4, 0xFF
    sh $a1, 0x14($a0)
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
    lui $at, %hi(D_8009BDB8)
    addiu $at, $at, %lo(D_8009BDB8)
    addu $at, $at, $v0
    sh $a1, 0x0($at)
.L80017D84:
    andi $a0, $s4, 0xFF
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lw $a1, %gp_rel(member_stats)($gp)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lhu $v1, 0x12($a1)
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDC0)
    addiu $at, $at, %lo(D_8009BDC0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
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
    lhu $v1, 0x16($a1)
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDC2)
    addiu $at, $at, %lo(D_8009BDC2)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L80017E20:
    lw $ra, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine main 80017E44 ApplySlotPair
# WHAT IT DOES: Lets two materia work together when their slots are joined.
# HOW: A joined pair of slots has the numbers 2 and 3, or 6 and 7 where materia can grow.
# Entry: the two slots, the two materia, a value for each, whether they are on the armour. Exit:
#        nothing.
.section .text.ApplySlotPair, "ax", @progbits
.globl ApplySlotPair
ApplySlotPair:
    addiu $sp, $sp, -0x38
    sw $s3, 0x24($sp)
    lbu $s3, 0x48($sp)
    sw $s5, 0x2C($sp)
    addu $s5, $a2, $zero
    sw $s6, 0x30($sp)
    addu $s6, $a3, $zero
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    sw $s4, 0x28($sp)
    lbu $s4, 0x4C($sp)
    andi $v1, $s0, 0xFF
    sw $s1, 0x1C($sp)
    lbu $s1, 0x50($sp)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L80017EBC
     sw $ra, 0x34($sp)
    andi $v1, $s2, 0xFF
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L80017EBC
     andi $v1, $s0, 0xFF
    sw $s1, 0x10($sp)
    addu $a0, $s5, $zero
    addu $a1, $s6, $zero
    addu $a2, $s3, $zero
    jal ApplyLinkedMateria
     addu $a3, $s4, $zero
    andi $v1, $s0, 0xFF
.L80017EBC:
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L80017EE8
     andi $v1, $s2, 0xFF
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L80017EE8
     addu $a0, $s5, $zero
    sw $s1, 0x10($sp)
    addu $a1, $s6, $zero
    addu $a2, $s3, $zero
    jal ApplyLinkedMateria
     addu $a3, $s4, $zero
.L80017EE8:
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine main 80017F14 ApplyLinkedMateria
# WHAT IT DOES: Finds out which of two joined materia supports the other.
# HOW: Exactly one of the two must be a support materia, kind 5. Otherwise nothing happens.
# Entry: the two materia, a value for each, whether they are on the armour. Exit: nothing.
.section .text.ApplyLinkedMateria, "ax", @progbits
.globl ApplyLinkedMateria
ApplyLinkedMateria:
    addiu $sp, $sp, -0x28
    lbu $t1, 0x38($sp)
    addu $t0, $a0, $zero
    sb $t0, 0x18($sp)
    lbu $v1, 0x18($sp)
    sw $ra, 0x20($sp)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80072F45)
    addiu $at, $at, %lo(D_80072F45)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    sb $a1, 0x19($sp)
    lbu $a0, 0x19($sp)
    andi $v0, $v0, 0xF
    sb $v0, 0x10($sp)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80072F45)
    addiu $at, $at, %lo(D_80072F45)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xF
    sb $v0, 0x11($sp)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80017FF4
     nop
    beq $a0, $v0, .L80017FF4
     ori $a0, $zero, 0x5
    lbu $v1, 0x10($sp)
    nop
    beq $v1, $a0, .L80017FBC
     nop
    lbu $v0, 0x11($sp)
    nop
    bne $v0, $a0, .L80017FF4
     nop
    bne $v1, $a0, .L80017FE0
     nop
.L80017FBC:
    lbu $v0, 0x11($sp)
    nop
    beq $v0, $a0, .L80017FF4
     nop
    bne $v1, $a0, .L80017FE4
     addu $a0, $a1, $zero
    addu $a0, $t0, $zero
    j .L80017FEC
     andi $a2, $a3, 0xFF
.L80017FE0:
    addu $a0, $a1, $zero
.L80017FE4:
    addu $a1, $t0, $zero
    andi $a2, $a2, 0xFF
.L80017FEC:
    jal ApplySupportMateria
     addu $a3, $t1, $zero
.L80017FF4:
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 80018004 ApplySupportMateria
# WHAT IT DOES: Applies a support materia to the materia it is joined with.
# HOW: The materia's values for its five levels are copied to where the others find them. Its effect
#      then says which routine does the work.
# Entry: the support materia, its partner, a value nothing uses, whether they are on the armour.
#        Exit: nothing.
.section .text.ApplySupportMateria, "ax", @progbits
.globl ApplySupportMateria
ApplySupportMateria:
    addiu $sp, $sp, -0x28
    addu $v0, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s1, 0x14($sp)
    addu $s1, $v0, $zero
    sw $s0, 0x10($sp)
    andi $s0, $s1, 0xFF
    addu $a0, $s0, $zero
    srl $a1, $v0, 8
    sw $s3, 0x1C($sp)
    sw $ra, 0x20($sp)
    jal GetMateriaLevel
     addu $s3, $a3, $zero
    addu $a1, $v0, $zero
    addu $v1, $zero, $zero
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $a0, $v0, 2
    lui $a2, %hi(D_80072F47)
    addiu $a2, $a2, %lo(D_80072F47)
    addu $v0, $a0, $v1
.L8001805C:
    addu $v0, $v0, $a2
    lbu $v0, 0x0($v0)
    nop
    lui $at, %hi(support_level_values)
    addiu $at, $at, %lo(support_level_values)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L8001805C
     addu $v0, $a0, $v1
    andi $v1, $s1, 0xFF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80072F46)
    addiu $at, $at, %lo(D_80072F46)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    addiu $v1, $v0, -0x51
    sltiu $v0, $v1, 0x13
    beq $v0, $zero, .L800181DC
     sll $v0, $v1, 2
    lui $at, %hi(D_80010158)
    addiu $at, $at, %lo(D_80010158)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800180D8:
    andi $a0, $s1, 0xFF
    andi $a1, $a1, 0xFF
    jal AddQuadraUses
     addu $a2, $s2, $zero
    j .L800181DC
     nop
.L800180F0:
    andi $a0, $s1, 0xFF
    andi $a1, $a1, 0xFF
    jal AddAllTargetUses
     addu $a2, $s2, $zero
    j .L800181DC
     nop
.L80018108:
    j .L80018138
     ori $v0, $zero, 0x1
.L80018110:
    j .L80018138
     ori $v0, $zero, 0x2
.L80018118:
    andi $a0, $a1, 0xFF
    jal RaiseTurboLevel
     addu $a1, $s2, $zero
    j .L800181DC
     nop
.L8001812C:
    j .L80018138
     ori $v0, $zero, 0x8
.L80018134:
    ori $v0, $zero, 0x10
.L80018138:
    sb $v0, %gp_rel(support_link_bit)($gp)
    jal AddBonusFlagToLinked
     addu $a0, $s2, $zero
    j .L800181DC
     nop
.L8001814C:
    j .L80018158
     ori $v0, $zero, 0x1
.L80018154:
    ori $v0, $zero, 0x4
.L80018158:
    sw $v0, %gp_rel(reaction_event)($gp)
    andi $a0, $s1, 0xFF
    andi $a1, $a1, 0xFF
    jal LinkFirstOrLastAction
     addu $a2, $s2, $zero
    j .L800181DC
     nop
.L80018174:
    ori $v0, $zero, 0x7
    sw $v0, %gp_rel(reaction_event)($gp)
    andi $a0, $s1, 0xFF
    andi $a1, $a1, 0xFF
    jal LinkMagicCounter
     addu $a2, $s2, $zero
    j .L800181DC
     nop
.L80018194:
    ori $v0, $zero, 0x8
    sw $v0, %gp_rel(reaction_event)($gp)
    andi $a0, $s1, 0xFF
    andi $a1, $a1, 0xFF
    jal LinkCommandCounter
     addu $a2, $s2, $zero
    j .L800181DC
     nop
.L800181B4:
    andi $a0, $a1, 0xFF
    addu $a1, $s2, $zero
    jal AddMateriaElement
     andi $a2, $s3, 0xFF
    j .L800181DC
     nop
.L800181CC:
    andi $a0, $a1, 0xFF
    addu $a1, $s2, $zero
    jal AddMateriaStatuses
     andi $a2, $s3, 0xFF
.L800181DC:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @table main 80010158 D_80010158
.section .rodata.D_80010158, "a", @progbits
.globl D_80010158
D_80010158:
    .word .L800180F0
    .word .L800181DC
    .word .L800181DC
    .word .L80018194
    .word .L80018174
    .word .L80018154
    .word .L8001814C
    .word .L80018118
    .word .L80018108
    .word .L80018110
    .word .L800181DC
    .word .L80018134
    .word .L8001812C
    .word .L800181B4
    .word .L800181CC
    .word .L800181DC
    .word .L800181DC
    .word .L800181DC
    .word .L800180D8

# @routine main 800181FC AddMateriaElement
# WHAT IT DOES: Puts the element of a materia into the weapon or the armour.
# HOW: In the weapon the attack has it. In the armour the level says whether the element is halved,
#      has no effect, or heals.
# Entry: the support materia's level, the partner, whether it is the armour. Exit: the stats.
.section .text.AddMateriaElement, "ax", @progbits
.globl AddMateriaElement
AddMateriaElement:
    andi $a1, $a1, 0xFF
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80072F44)
    addiu $at, $at, %lo(D_80072F44)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0x20
    beq $v0, $zero, .L800182D0
     sll $v0, $v1, 1
    lui $at, %hi(element_bits)
    addiu $at, $at, %lo(element_bits)
    addu $at, $at, $v0
    lhu $a1, 0x0($at)
    andi $v0, $a2, 0xFF
    bne $v0, $zero, .L80018264
     andi $a0, $a0, 0xFF
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    lhu $v0, 0x3C($v1)
    nop
    or $v0, $a1, $v0
    j .L800182D0
     sh $v0, 0x3C($v1)
.L80018264:
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L8001829C
     slti $v0, $a0, 0x3
    beq $v0, $zero, .L800182B8
     ori $v0, $zero, 0x1
    bne $a0, $v0, .L800182B8
     nop
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    lhu $v0, 0x3E($v1)
    nop
    or $v0, $a1, $v0
    j .L800182D0
     sh $v0, 0x3E($v1)
.L8001829C:
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    lhu $v0, 0x40($v1)
    nop
    or $v0, $a1, $v0
    j .L800182D0
     sh $v0, 0x40($v1)
.L800182B8:
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    lhu $v0, 0x42($v1)
    nop
    or $v0, $a1, $v0
    sh $v0, 0x42($v1)
.L800182D0:
    jr $ra
     nop

# @routine main 800182D8 AddMateriaStatuses
# WHAT IT DOES: Puts the states a materia causes into the weapon or the armour.
# HOW: Three bytes make the bits of the states. The weapon causes them, the armour keeps them off.
# Entry: the support materia's level, which nothing uses, the partner, whether it is the armour.
#        Exit: the stats.
.section .text.AddMateriaStatuses, "ax", @progbits
.globl AddMateriaStatuses
AddMateriaStatuses:
    andi $a1, $a1, 0xFF
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    andi $a2, $a2, 0xFF
    lui $at, %hi(D_80072F42)
    addiu $at, $at, %lo(D_80072F42)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $at, %hi(D_80072F41)
    addiu $at, $at, %lo(D_80072F41)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    lui $at, %hi(D_80072F43)
    addiu $at, $at, %lo(D_80072F43)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    sll $v1, $v1, 8
    addu $a0, $a0, $v1
    sll $v0, $v0, 16
    bne $a2, $zero, .L8001834C
     addu $a0, $a0, $v0
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    lw $v0, 0x44($v1)
    nop
    or $v0, $a0, $v0
    j .L80018364
     sw $v0, 0x44($v1)
.L8001834C:
    lw $v1, %gp_rel(member_stats)($gp)
    nop
    lw $v0, 0x48($v1)
    nop
    or $v0, $a0, $v0
    sw $v0, 0x48($v1)
.L80018364:
    jr $ra
     nop

# @routine main 8001836C LinkCommandCounter
# WHAT IT DOES: Applies a support materia that works on commands, the one with effect 84.
# HOW: The partner's kind says which commands: 6 its own, 8 all of the kind that master materia give.
# Entry: the support materia and its level, the partner. Exit: nothing.
.section .text.LinkCommandCounter, "ax", @progbits
.globl LinkCommandCounter
LinkCommandCounter:
    addiu $sp, $sp, -0x18
    addu $a0, $a1, $zero
    andi $a1, $a2, 0xFF
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    sw $ra, 0x10($sp)
    lui $at, %hi(D_80072F45)
    addiu $at, $at, %lo(D_80072F45)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    sh $zero, %gp_rel(reaction_event_step)($gp)
    andi $v1, $v0, 0xF
    ori $v0, $zero, 0x6
    beq $v1, $v0, .L800183C0
     srl $a2, $a2, 8
    ori $v0, $zero, 0x8
    beq $v1, $v0, .L800183D0
     andi $a0, $a0, 0xFF
    j .L800183D8
     nop
.L800183C0:
    jal AddLinkedCommand
     andi $a0, $a0, 0xFF
    j .L800183D8
     nop
.L800183D0:
    jal AddLinkedMasterAction
     ori $a1, $zero, 0xFD
.L800183D8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800183E8 LinkMagicCounter
# WHAT IT DOES: Applies a support materia that works on magic and summons, the one with effect 85.
# HOW: The partner's kind says which: 9 its own spells, 10 all spells, 11 its own summons, 12 all
#      summons.
# Entry: the support materia and its level, the partner. Exit: nothing.
.section .text.LinkMagicCounter, "ax", @progbits
.globl LinkMagicCounter
LinkMagicCounter:
    addiu $sp, $sp, -0x18
    addu $a0, $a1, $zero
    andi $a1, $a2, 0xFF
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    sw $ra, 0x10($sp)
    lui $at, %hi(D_80072F45)
    addiu $at, $at, %lo(D_80072F45)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    sh $zero, %gp_rel(reaction_event_step)($gp)
    andi $v1, $v0, 0xF
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L80018454
     srl $a2, $a2, 8
    slti $v0, $v1, 0x9
    bne $v0, $zero, .L8001848C
     ori $v0, $zero, 0xA
    beq $v1, $v0, .L80018464
     ori $v0, $zero, 0xB
    beq $v1, $v0, .L80018470
     ori $v0, $zero, 0xC
    beq $v1, $v0, .L80018480
     andi $a0, $a0, 0xFF
    j .L8001848C
     nop
.L80018454:
    jal AddLinkedMagic
     andi $a0, $a0, 0xFF
    j .L8001848C
     nop
.L80018464:
    andi $a0, $a0, 0xFF
    j .L80018484
     ori $a1, $zero, 0xFE
.L80018470:
    jal AddLinkedSummon
     andi $a0, $a0, 0xFF
    j .L8001848C
     nop
.L80018480:
    ori $a1, $zero, 0xFF
.L80018484:
    jal AddLinkedMasterAction
     nop
.L8001848C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
