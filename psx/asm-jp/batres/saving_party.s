# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine batres 801B09C0 SaveBattleStateToParty
# WHAT IT DOES: Writes the party's HP, MP, limit gauge and lasting statuses back to the saved characters.
# HOW: Adds the AP to the count of the whole game, which is kept byte by byte. Members that were joined into
#      one each get the share given. 7777 HP become 1. One battle of the story teaches Cloud all his limits.
#      After the arena the fighter's record from before goes back.
# Entry: the share of HP and of MP. Exit: nothing.
.section .text.SaveBattleStateToParty, "ax", @progbits
.globl SaveBattleStateToParty
SaveBattleStateToParty:
    addiu $sp, $sp, -0x48
    sw $fp, 0x40($sp)
    addu $fp, $a0, $zero
    addu $a0, $zero, $zero
    addiu $v1, $sp, 0x10
    sw $ra, 0x44($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sw $a1, 0x18($sp)
.L801B09FC:
    lui $at, %hi(D_8009CBDA)
    addu $at, $at, $a0
    lbu $v0, %lo(D_8009CBDA)($at)
    addiu $a0, $a0, 0x1
    sb $v0, 0x0($v1)
    sltiu $v0, $a0, 0x4
    bne $v0, $zero, .L801B09FC
     addiu $v1, $v1, 0x1
    addu $a0, $zero, $zero
    lw $v0, 0x10($sp)
    lui $v1, %hi(battle_ap)
    lw $v1, %lo(battle_ap)($v1)
    addiu $a1, $sp, 0x10
    addu $v0, $v0, $v1
    sw $v0, 0x10($sp)
.L801B0A38:
    lbu $v0, 0x0($a1)
    lui $at, %hi(D_8009CBDA)
    addu $at, $at, $a0
    sb $v0, %lo(D_8009CBDA)($at)
    addiu $a0, $a0, 0x1
    sltiu $v0, $a0, 0x4
    bne $v0, $zero, .L801B0A38
     addiu $a1, $a1, 0x1
    addu $s4, $zero, $zero
    ori $s7, $zero, 0x7F
    ori $s6, $zero, 0x1
    addu $s5, $zero, $zero
    addu $s3, $zero, $zero
.L801B0A6C:
    lui $at, %hi(D_800F8808)
    addu $at, $at, $s3
    lw $a1, %lo(D_800F8808)($at)
    lui $v0, %hi(D_800F81CE)
    lhu $v0, %lo(D_800F81CE)($v0)
    lui $at, %hi(D_800F8804)
    addu $at, $at, $s3
    lhu $a3, %lo(D_800F8804)($at)
    lui $at, %hi(savedPartyMembers)
    addu $at, $at, $s4
    lbu $s2, %lo(savedPartyMembers)($at)
    srav $v0, $v0, $s4
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0AB0
     ori $v0, $zero, 0x1E61
    addu $a1, $fp, $zero
    lw $a3, 0x18($sp)
.L801B0AB0:
    bne $a1, $v0, .L801B0ABC
     addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
.L801B0ABC:
    addu $a2, $s3, $zero
    addu $v1, $zero, $zero
.L801B0AC4:
    lui $v0, %hi(character_records)
    addiu $v0, $v0, %lo(character_records)
    addu $s1, $v1, $v0
    lbu $v0, 0x0($s1)
    nop
    bne $s2, $v0, .L801B0B80
     nop
    sh $a1, 0x2C($s1)
    sh $a3, 0x30($s1)
    lui $at, %hi(D_800F6264)
    addu $at, $at, $s5
    lhu $v0, %lo(D_800F6264)($at)
    nop
    sb $v0, 0xF($s1)
    lui $at, %hi(actorValues)
    addu $at, $at, $a2
    lw $v0, %lo(actorValues)($at)
    nop
    andi $v0, $v0, 0x30
    sb $v0, 0x1F($s1)
    lui $v0, %hi(D_800F87CC)
    lhu $v0, %lo(D_800F87CC)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L801B0B90
     nop
    lbu $v0, 0x0($s1)
    nop
    bne $v0, $zero, .L801B0B90
     addu $s0, $zero, $zero
    addu $a0, $s2, $zero
.L801B0B40:
    jal GetCharacterLimitAttack
     addu $a1, $s0, $zero
    beq $v0, $s7, .L801B0B60
     sllv $v0, $s6, $s0
    lhu $v1, 0x22($s1)
    nop
    or $v1, $v1, $v0
    sh $v1, 0x22($s1)
.L801B0B60:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xC
    bne $v0, $zero, .L801B0B40
     addu $a0, $s2, $zero
    ori $v0, $zero, 0x4
    sb $v0, 0xE($s1)
    j .L801B0B90
     sb $zero, 0xF($s1)
.L801B0B80:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x9
    bne $v0, $zero, .L801B0AC4
     addiu $v1, $v1, 0x84
.L801B0B90:
    addiu $s5, $s5, 0x34
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x3
    bne $v0, $zero, .L801B0A6C
     addiu $s3, $s3, 0x68
    lui $v0, %hi(D_80163B66)
    lhu $v0, %lo(D_80163B66)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801B0C40
     addu $a0, $zero, $zero
    lui $v0, %hi(arenaSavedCharacter)
    addiu $v0, $v0, %lo(arenaSavedCharacter)
    lbu $a3, 0x0($v0)
    addu $a2, $v0, $zero
    addiu $t0, $a2, 0x80
    lui $a1, %hi(character_records)
    addiu $a1, $a1, %lo(character_records)
    addu $v1, $zero, $zero
.L801B0BDC:
    lui $at, %hi(character_records)
    addu $at, $at, $v1
    lbu $v0, %lo(character_records)($at)
    nop
    bne $a3, $v0, .L801B0C30
     addiu $a0, $a0, 0x1
    addu $a3, $a1, $zero
.L801B0BF8:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L801B0BF8
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    j .L801B0C40
     sw $v0, 0x0($a3)
.L801B0C30:
    addiu $a1, $a1, 0x84
    slti $v0, $a0, 0x9
    bne $v0, $zero, .L801B0BDC
     addiu $v1, $v1, 0x84
.L801B0C40:
    lw $ra, 0x44($sp)
    lw $fp, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine batres 801B0C74 SaveLearnedEnemySkills
# WHAT IT DOES: Writes enemy skills learned in the battle into a character's materia.
# HOW: Every materia of that kind in the weapon and the armour gets them, where others keep their AP.
# Entry: the character's record, a bit for each skill. Exit: nothing.
.section .text.SaveLearnedEnemySkills, "ax", @progbits
.globl SaveLearnedEnemySkills
SaveLearnedEnemySkills:
    sll $a1, $a1, 8
    ori $t0, $zero, 0xFF
    ori $a3, $zero, 0x7
    addiu $t1, $a0, 0x20
.L801B0C84:
    lw $a2, 0x40($a0)
    nop
    andi $v1, $a2, 0xFF
    beq $v1, $t0, .L801B0CC0
     sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80072F45)
    addu $at, $at, $v0
    lbu $v0, %lo(D_80072F45)($at)
    nop
    andi $v0, $v0, 0xF
    bne $v0, $a3, .L801B0CC0
     or $v0, $a2, $a1
    sw $v0, 0x40($a0)
.L801B0CC0:
    lw $a2, 0x60($a0)
    nop
    andi $v1, $a2, 0xFF
    beq $v1, $t0, .L801B0CFC
     sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80072F45)
    addu $at, $at, $v0
    lbu $v0, %lo(D_80072F45)($at)
    nop
    andi $v0, $v0, 0xF
    bne $v0, $a3, .L801B0CFC
     or $v0, $a2, $a1
    sw $v0, 0x60($a0)
.L801B0CFC:
    addiu $a0, $a0, 0x4
    slt $v0, $a0, $t1
    bne $v0, $zero, .L801B0C84
     nop
    jr $ra
     nop

# @routine batres 801B0D14 GiveExpToAbsentMembers
# WHAT IT DOES: Gives the characters who did not fight half of the experience.
# HOW: What their most HP and MP rise by is added to what they have, unless they are at 0 HP.
# Entry: a bit for each character that is available and was not in the party. Exit: nothing.
.section .text.GiveExpToAbsentMembers, "ax", @progbits
.globl GiveExpToAbsentMembers
GiveExpToAbsentMembers:
    addiu $sp, $sp, -0x30
    sw $s5, 0x24($sp)
    addu $s5, $a0, $zero
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $ra, 0x28($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L801B0D40:
    lui $at, %hi(character_records)
    addu $at, $at, $s3
    lbu $v1, %lo(character_records)($at)
    nop
    sltiu $v0, $v1, 0x9
    beq $v0, $zero, .L801B0DE8
     srav $v0, $s5, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0DE8
     addiu $a2, $zero, -0x1
    lui $v0, %hi(character_records)
    addiu $v0, $v0, %lo(character_records)
    addu $s0, $s3, $v0
    addu $a0, $s0, $zero
    lui $a1, %hi(battle_exp)
    lw $a1, %lo(battle_exp)($a1)
    lhu $s1, 0x2E($s0)
    lhu $s2, 0x32($s0)
    srl $v0, $a1, 31
    addu $a1, $a1, $v0
    jal GiveCharacterExp
     sra $a1, $a1, 1
    lhu $a0, 0x2C($s0)
    nop
    beq $a0, $zero, .L801B0DE8
     nop
    lhu $v1, 0x2E($s0)
    nop
    slt $v0, $s1, $v1
    beq $v0, $zero, .L801B0DC4
     subu $v0, $v1, $s1
    addu $v0, $a0, $v0
    sh $v0, 0x2C($s0)
.L801B0DC4:
    lhu $v1, 0x32($s0)
    nop
    slt $v0, $s2, $v1
    beq $v0, $zero, .L801B0DE8
     subu $v1, $v1, $s2
    lhu $v0, 0x30($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x30($s0)
.L801B0DE8:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x9
    bne $v0, $zero, .L801B0D40
     addiu $s3, $s3, 0x84
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine batres 801B0E20 ResetBattleSpoils
# WHAT IT DOES: Empties what a battle brings in, before it is counted.
# HOW: Also tells the screen of the results which places of the party are empty.
# Entry: nothing. Exit: nothing.
.section .text.ResetBattleSpoils, "ax", @progbits
.globl ResetBattleSpoils
ResetBattleSpoils:
    addiu $sp, $sp, -0x18
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addiu $a2, $zero, -0x1
    addu $v1, $zero, $zero
    sw $ra, 0x10($sp)
    lui $at, %hi(battle_exp)
    sw $zero, %lo(battle_exp)($at)
    lui $at, %hi(battle_ap)
    sw $zero, %lo(battle_ap)($at)
    lui $at, %hi(battle_gil)
    sw $zero, %lo(battle_gil)($at)
.L801B0E50:
    lui $at, %hi(items_won)
    addu $at, $at, $v1
    sh $a2, %lo(items_won)($at)
    lui $at, %hi(D_8009CE5C)
    addu $at, $at, $v1
    sh $zero, %lo(D_8009CE5C)($at)
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L801B0E50
     addiu $v1, $v1, 0x6
    addu $a1, $zero, $zero
    addu $v1, $zero, $zero
.L801B0E80:
    lui $at, %hi(D_8009CE3E)
    addu $at, $at, $v1
    sh $zero, %lo(D_8009CE3E)($at)
    lui $at, %hi(D_8009CE3D)
    addu $at, $at, $v1
    sb $zero, %lo(D_8009CE3D)($at)
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L801B0E80
     addiu $v1, $v1, 0xC
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xFF
    ori $v1, $zero, 0x1
.L801B0EB4:
    lui $at, %hi(party_members)
    addu $at, $at, $a1
    lbu $v0, %lo(party_members)($at)
    nop
    bne $v0, $a2, .L801B0ED0
     sllv $v0, $v1, $a1
    or $a0, $a0, $v0
.L801B0ED0:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L801B0EB4
     nop
    jal ResetExpGauges
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
