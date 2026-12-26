# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine batini 801B08C0 SetupPartyActors
# WHAT IT DOES: Fills the battle records of the party from the saved characters.
# HOW: For each filled place it looks for the character's record and copies level, HP, MP, weapon, armour and
#      limits. The speed that all time steps are measured by is the party's average dexterity plus 50. In
#      the arena the character is set aside as it is now, to be given back afterwards.
# Entry: nothing. Exit: nothing.
.section .text.SetupPartyActors, "ax", @progbits
.globl SetupPartyActors
SetupPartyActors:
    addiu $sp, $sp, -0x80
    lui $t4, %hi(battleWork)
    addiu $t4, $t4, %lo(battleWork)
    sw $s5, 0x6C($sp)
    addiu $s5, $t4, 0x344
    sw $s7, 0x74($sp)
    lui $s7, %hi(battleWork)
    addiu $s7, $s7, %lo(battleWork)
    sw $ra, 0x7C($sp)
    sw $fp, 0x78($sp)
    sw $s6, 0x70($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x20($sp)
    lui $at, %hi(D_800F83BC)
    sh $zero, %lo(D_800F83BC)($at)
    sw $zero, 0x10($sp)
    sw $zero, 0x30($sp)
    sw $zero, 0x38($sp)
    sw $zero, 0x40($sp)
    sw $zero, 0x48($sp)
    sw $zero, 0x50($sp)
.L801B0928:
    lw $t4, 0x10($sp)
    lui $at, %hi(party_members)
    addu $at, $at, $t4
    lbu $fp, %lo(party_members)($at)
    lw $t4, 0x40($sp)
    addiu $v0, $zero, -0x1
    lui $at, %hi(shown_actors)
    addu $at, $at, $t4
    sb $v0, %lo(shown_actors)($at)
    lui $t4, %hi(battleWork)
    addiu $t4, $t4, %lo(battleWork)
    addiu $v0, $t4, 0x2A8
    lw $t4, 0x50($sp)
    nop
    addu $s4, $t4, $v0
    lw $t4, 0x38($sp)
    lui $v0, %hi(memberBattleRecords)
    addiu $v0, $v0, %lo(memberBattleRecords)
    sll $v1, $t4, 6
    addu $s0, $v1, $v0
    lw $t4, 0x48($sp)
    lui $v0, %hi(actorValues)
    addiu $v0, $v0, %lo(actorValues)
    addu $s1, $t4, $v0
    ori $t4, $zero, 0xFF
    beq $fp, $t4, .L801B0E08
     nop
    addu $t2, $zero, $zero
    lw $t3, 0x40($sp)
    lw $t4, 0x30($sp)
    addu $t1, $zero, $zero
    sw $t4, 0x28($sp)
.L801B09A8:
    lui $v1, %hi(character_records)
    addiu $v1, $v1, %lo(character_records)
    lui $v0, %hi(D_8016376A)
    lhu $v0, %lo(D_8016376A)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801B0A10
     addu $s3, $t1, $v1
    lui $a3, %hi(arenaSavedCharacter)
    addiu $a3, $a3, %lo(arenaSavedCharacter)
    addu $a2, $s3, $zero
    addiu $t0, $s3, 0x80
.L801B09D8:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L801B09D8
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    nop
    sw $v0, 0x0($a3)
.L801B0A10:
    lbu $v0, 0x0($s3)
    nop
    bne $v0, $fp, .L801B0DF8
     ori $v0, $zero, 0x1
    ori $t4, $zero, 0xFF
    sb $t4, 0xC($s7)
    sb $v0, 0x29($s7)
    addiu $v0, $fp, 0x10
    ori $s6, $zero, 0x1
    sb $t4, 0xF($s7)
    lui $at, %hi(shown_actors)
    addu $at, $at, $t3
    sb $fp, %lo(shown_actors)($at)
    sb $fp, 0x8($s1)
    sb $v0, 0xC($s1)
    lbu $v1, 0x1($s3)
    ori $v0, $zero, 0x8
    sb $v0, 0x56($s1)
    ori $v0, $zero, 0x5
    sb $v0, 0x11($s1)
    ori $v0, $zero, 0x8
    lui $a0, %hi(D_800F83BC)
    addiu $a0, $a0, %lo(D_800F83BC)
    sb $zero, 0x16($s1)
    sw $v0, 0x4($s1)
    sb $v1, 0x9($s1)
    sw $s3, 0x0($s4)
    lw $t4, 0x10($sp)
    lhu $v0, 0x0($a0)
    sllv $v1, $s6, $t4
    or $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lbu $v0, 0x20($s3)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B0AB4
     nop
    lw $v0, 0x4($s1)
    nop
    ori $v0, $v0, 0x40
    sw $v0, 0x4($s1)
.L801B0AB4:
    lh $v0, 0x10($s0)
    addu $a0, $s0, $zero
    sw $v0, 0x2C($s1)
    lhu $v0, 0x14($s0)
    lw $v1, 0x2C($s1)
    addu $a1, $s4, $zero
    sh $v0, 0x28($s1)
    sh $v1, 0xE($s4)
    lhu $v0, 0x28($s1)
    addu $a2, $s1, $zero
    jal CopyMemberStats
     sh $v0, 0xC($s4)
    ori $v0, $zero, 0x10
    sb $v0, 0x12($s1)
    lbu $v0, 0x1F($s3)
    sw $zero, 0x44($s1)
    andi $v0, $v0, 0x30
    sw $v0, 0x0($s1)
    lw $v0, 0x48($s0)
    nop
    sw $v0, 0x34($s7)
    lbu $v0, 0x408($s0)
    nop
    sb $v0, 0x0($s5)
    lbu $v0, 0x409($s0)
    nop
    sb $v0, 0x1($s5)
    lbu $v0, 0x40A($s0)
    nop
    sb $v0, 0x2($s5)
    lbu $v0, 0x410($s0)
    nop
    sb $v0, 0x3($s5)
    lbu $v0, 0x42F($s0)
    nop
    sb $v0, 0x4($s5)
    lbu $v0, 0x40F($s0)
    nop
    sb $v0, 0x5($s5)
    lhu $v0, 0x418($s0)
    lhu $v1, 0x3C($s0)
    nop
    or $v0, $v0, $v1
    sh $v0, 0xE($s5)
    lhu $v0, 0x414($s0)
    nop
    sh $v0, 0x10($s5)
    lhu $v0, 0x430($s0)
    nop
    sh $v0, 0x12($s5)
    lw $v0, 0x44($s0)
    nop
    sw $v0, 0x14($s5)
    lbu $v1, 0x1D($s3)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(armorRecords)
    addiu $v1, $v1, %lo(armorRecords)
    addu $v0, $v0, $v1
    lbu $v1, 0x4($v0)
    nop
    sb $v1, 0xF($s1)
    lbu $v0, 0x5($v0)
    nop
    sb $v0, 0x4D($s1)
    lbu $a1, 0x1E($s3)
    lw $a0, 0x10($sp)
    jal ApplyAccessoryStatuses
     addiu $s2, $s0, 0x408
    addu $a0, $zero, $zero
    addu $a1, $s5, $zero
    ori $v0, $zero, 0xFFFF
    sh $zero, 0x50($s1)
    sh $v0, 0x52($s1)
.L801B0BE4:
    addu $v1, $s2, $a0
    lbu $v0, 0xB($s2)
    lbu $v1, 0x24($v1)
    and $v0, $v0, $s6
    beq $v0, $zero, .L801B0C00
     nop
    ori $v1, $v1, 0x100
.L801B0C00:
    sh $v1, 0x8($a1)
    sll $s6, $s6, 1
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L801B0BE4
     addiu $a1, $a1, 0x2
    lbu $v0, 0x29($s7)
    nop
    andi $v0, $v0, 0xFD
    sb $v0, 0x29($s7)
    lbu $v0, 0x23($s0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L801B0C4C
     nop
    lbu $v0, 0x0($s5)
    nop
    andi $v0, $v0, 0xDF
    sb $v0, 0x0($s5)
.L801B0C4C:
    lbu $v0, 0x0($s5)
    nop
    andi $v0, $v0, 0x20
    bne $v0, $zero, .L801B0C74
     ori $v0, $zero, 0x1
    lbu $v0, 0x29($s7)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x29($s7)
    ori $v0, $zero, 0x1
.L801B0C74:
    sh $zero, 0x4($s7)
    sb $zero, 0x22($s0)
    sh $zero, 0x18($s0)
    sh $zero, 0x1C($s0)
    sh $zero, 0x1E($s0)
    sh $zero, 0x1A($s0)
    sb $v0, 0x20($s0)
    ori $t4, $zero, 0xFF
    slti $v0, $fp, 0x9
    beq $v0, $zero, .L801B0D2C
     sb $t4, 0x5($s4)
    lbu $v0, 0xE($s3)
    nop
    addiu $v1, $v0, -0x1
    sltiu $v0, $v1, 0x4
    beq $v0, $zero, .L801B0D24
     addiu $a2, $s0, 0xAC
    lbu $v0, 0xF($s3)
    lui $a0, %hi(D_80082290)
    addiu $a0, $a0, %lo(D_80082290)
    sb $v1, 0x5($s4)
    sll $v1, $v1, 2
    sh $v0, 0x8($s4)
    sh $v0, 0xA($s4)
    sll $v0, $fp, 3
    subu $v0, $v0, $fp
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    lhu $v0, 0x8($s4)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 8
    sw $v1, 0x1C($s4)
    sh $v0, 0x1A($s0)
    lbu $v0, 0xE($s3)
    nop
    sb $v0, 0x20($s0)
    lhu $a1, 0x22($s3)
    jal SetupMemberLimitMenu
     addu $a0, $fp, $zero
    lw $v0, 0x1C($s4)
    nop
    bne $v0, $zero, .L801B0D2C
     nop
.L801B0D24:
    jal BattleErrorSet
     ori $a0, $zero, 0x26
.L801B0D2C:
    lw $v0, 0x4($s1)
    lw $v1, 0x2C($s1)
    ori $v0, $v0, 0x8
    bne $v1, $zero, .L801B0D50
     sw $v0, 0x4($s1)
    lw $v0, 0x0($s1)
    nop
    ori $v0, $v0, 0x1
    sw $v0, 0x0($s1)
.L801B0D50:
    lw $a0, 0x10($sp)
    jal SetupMemberMenuTargets
     nop
    lw $a0, 0x10($sp)
    jal SetupAttackCommand
     nop
    lhu $v0, 0x8($s4)
    ori $t4, $zero, 0xFF
    bne $v0, $t4, .L801B0DA8
     nop
    lw $a0, 0x10($sp)
    jal ReadyLimitCommand
     nop
    lw $t4, 0x28($sp)
    lui $at, %hi(D_800F5BC0)
    addu $at, $at, $t4
    lhu $v0, %lo(D_800F5BC0)($at)
    nop
    andi $v0, $v0, 0xFFFE
    lui $at, %hi(D_800F5BC0)
    addu $at, $at, $t4
    sh $v0, %lo(D_800F5BC0)($at)
.L801B0DA8:
    lw $v0, 0x0($s1)
    nop
    beq $v0, $zero, .L801B0DC4
     nop
    lw $a0, 0x10($sp)
    jal QueueStatusRefresh
     nop
.L801B0DC4:
    jal GetKnownEnemySkills
     addu $a0, $s3, $zero
    sw $v0, 0x24($s4)
    sw $v0, 0x28($s4)
    lw $t4, 0x20($sp)
    lbu $v0, 0x6($s3)
    addiu $t4, $t4, 0x1
    sw $t4, 0x20($sp)
    lw $t4, 0x18($sp)
    nop
    addu $t4, $t4, $v0
    j .L801B0E08
     sw $t4, 0x18($sp)
.L801B0DF8:
    addiu $t2, $t2, 0x1
    slti $v0, $t2, 0x9
    bne $v0, $zero, .L801B09A8
     addiu $t1, $t1, 0x84
.L801B0E08:
    lw $t4, 0x30($sp)
    nop
    addiu $t4, $t4, 0x44
    sw $t4, 0x30($sp)
    lw $t4, 0x38($sp)
    nop
    addiu $t4, $t4, 0x11
    sw $t4, 0x38($sp)
    lw $t4, 0x40($sp)
    nop
    addiu $t4, $t4, 0x10
    sw $t4, 0x40($sp)
    lw $t4, 0x48($sp)
    nop
    addiu $t4, $t4, 0x68
    sw $t4, 0x48($sp)
    lw $t4, 0x50($sp)
    addiu $s5, $s5, 0x18
    addiu $t4, $t4, 0x34
    sw $t4, 0x50($sp)
    lw $t4, 0x10($sp)
    addiu $s7, $s7, 0x44
    addiu $t4, $t4, 0x1
    slti $v0, $t4, 0x3
    bne $v0, $zero, .L801B0928
     sw $t4, 0x10($sp)
    lw $t4, 0x20($sp)
    nop
    beq $t4, $zero, .L801B0ED4
     nop
    lw $t4, 0x18($sp)
    nop
    addiu $v0, $t4, -0x1
    lw $t4, 0x20($sp)
    nop
    addu $v0, $v0, $t4
    div $zero, $v0, $t4
    bne $t4, $zero, .L801B0EA8
     nop
    break 7
.L801B0EA8:
    addiu $at, $zero, -0x1
    bne $t4, $at, .L801B0EC0
     lui $at, 0x8000
    bne $v0, $at, .L801B0EC0
     nop
    break 6
.L801B0EC0:
    mflo $v0
    nop
    addiu $v0, $v0, 0x32
    lui $at, %hi(D_800F7DA8)
    sh $v0, %lo(D_800F7DA8)($at)
.L801B0ED4:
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

# @routine batini 801B0F08 RefreshPartyBetweenBattles
# WHAT IT DOES: Brings the party's battle records up to date for the next battle of a row.
# HOW: Takes level, HP, MP and the values that a handicap may have changed. A handicap that brings a status
#      asks for the refresh itself, so it is only asked for here when there is none.
# Entry: nothing. Exit: nothing.
.section .text.RefreshPartyBetweenBattles, "ax", @progbits
.globl RefreshPartyBetweenBattles
RefreshPartyBetweenBattles:
    addiu $sp, $sp, -0x38
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $fp, 0x30($sp)
    lui $fp, %hi(battleWork)
    addiu $fp, $fp, %lo(battleWork)
    sw $s3, 0x1C($sp)
    addiu $s3, $fp, 0x344
    sw $s7, 0x2C($sp)
    addu $s7, $zero, $zero
    sw $s6, 0x28($sp)
    addu $s6, $zero, $zero
    sw $s5, 0x24($sp)
    addu $s5, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $fp, $zero
    sw $ra, 0x34($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L801B0F54:
    addiu $v0, $fp, 0x2A8
    addu $a1, $s5, $v0
    lui $v0, %hi(memberBattleRecords)
    addiu $v0, $v0, %lo(memberBattleRecords)
    addu $s0, $s6, $v0
    lui $v0, %hi(actorValues)
    addiu $v0, $v0, %lo(actorValues)
    addu $a2, $s7, $v0
    lui $at, %hi(party_members)
    addu $at, $at, $s4
    lbu $a3, %lo(party_members)($at)
    ori $v0, $zero, 0xFF
    beq $a3, $v0, .L801B10CC
     nop
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L801B0F94:
    lui $v0, %hi(character_records)
    addiu $v0, $v0, %lo(character_records)
    addu $s1, $v1, $v0
    lbu $v0, 0x0($s1)
    nop
    bne $v0, $a3, .L801B10C0
     addiu $a0, $a0, 0x1
    lbu $v0, 0x1($s1)
    nop
    sb $v0, 0x9($a2)
    lhu $v0, 0x2C($s1)
    nop
    sw $v0, 0x2C($a2)
    lhu $v0, 0x30($s1)
    lw $v1, 0x2C($a2)
    sh $v0, 0x28($a2)
    sh $v1, 0x3C($s2)
    lhu $v0, 0x28($a2)
    addu $a0, $s0, $zero
    jal CopyMemberStats
     sh $v0, 0x3E($s2)
    lw $v0, 0x48($s0)
    nop
    sw $v0, 0x34($s2)
    lhu $v0, 0x418($s0)
    lhu $v1, 0x3C($s0)
    nop
    or $v0, $v0, $v1
    sh $v0, 0xE($s3)
    lw $v0, 0x44($s0)
    nop
    sw $v0, 0x14($s3)
    lbu $v0, 0x410($s0)
    nop
    sb $v0, 0x3($s3)
    lbu $v0, 0x408($s0)
    nop
    sb $v0, 0x0($s3)
    lbu $v0, 0x29($s2)
    nop
    andi $v0, $v0, 0xFD
    sb $v0, 0x29($s2)
    lbu $v0, 0x23($s0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L801B1060
     nop
    lbu $v0, 0x0($s3)
    nop
    andi $v0, $v0, 0xDF
    sb $v0, 0x0($s3)
.L801B1060:
    lbu $v0, 0x0($s3)
    nop
    andi $v0, $v0, 0x20
    bne $v0, $zero, .L801B1084
     nop
    lbu $v0, 0x29($s2)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x29($s2)
.L801B1084:
    lbu $a1, 0x1E($s1)
    jal ApplyAccessoryStatuses
     addu $a0, $s4, $zero
    jal SetupMemberMenuTargets
     addu $a0, $s4, $zero
    jal SetupAttackCommand
     addu $a0, $s4, $zero
    jal ApplyArenaHandicaps
     addu $a0, $s4, $zero
    bne $v0, $zero, .L801B10CC
     nop
    jal QueueStatusRefresh
     addu $a0, $s4, $zero
    j .L801B10D0
     addiu $s3, $s3, 0x18
.L801B10C0:
    slti $v0, $a0, 0x9
    bne $v0, $zero, .L801B0F94
     addiu $v1, $v1, 0x84
.L801B10CC:
    addiu $s3, $s3, 0x18
.L801B10D0:
    addiu $s7, $s7, 0x68
    addiu $s6, $s6, 0x440
    addiu $s5, $s5, 0x34
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x3
    bne $v0, $zero, .L801B0F54
     addiu $s2, $s2, 0x44
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine batini 801B1120 RunPartyStartScripts
# WHAT IT DOES: Runs the start scripts of the party.
# HOW: Only of members that are there and alive.
# Entry: nothing. Exit: nothing.
.section .text.RunPartyStartScripts, "ax", @progbits
.globl RunPartyStartScripts
RunPartyStartScripts:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s3, 0x1C($sp)
    addiu $s3, $zero, -0x1
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x20($sp)
.L801B1148:
    lui $at, %hi(shown_actors)
    addu $at, $at, $s1
    lb $v0, %lo(shown_actors)($at)
    nop
    beq $v0, $s3, .L801B1188
     nop
    lui $at, %hi(actorValues)
    addu $at, $at, $s2
    lw $v0, %lo(actorValues)($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B1188
     addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    jal RunActorAiScript
     addu $a2, $zero, $zero
.L801B1188:
    addiu $s2, $s2, 0x68
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801B1148
     addiu $s1, $s1, 0x10
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine batini 801B11BC SetupMemberMenuTargets
# WHAT IT DOES: Says for each command of a member what it can be aimed at, and takes All from spells that
#      cannot have it.
# HOW: A command without targets of its own takes those of the weapon. Slash-All and the like open no
#      choice of a target; nor does an attack that strikes far off. The menu gets a column for each four
#      commands.
# Entry: the member. Exit: nothing.
.section .text.SetupMemberMenuTargets, "ax", @progbits
.globl SetupMemberMenuTargets
SetupMemberMenuTargets:
    sll $a1, $a0, 4
    addu $a1, $a1, $a0
    sll $v1, $a1, 6
    lui $v0, %hi(memberBattleRecords)
    addiu $v0, $v0, %lo(memberBattleRecords)
    addu $t0, $v1, $v0
    ori $v0, $zero, 0x1
    sb $v0, 0x21($t0)
    addu $a3, $zero, $zero
    ori $t1, $zero, 0xFF
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $t2, $v0, 3
    sll $a1, $a1, 2
    addu $a0, $t0, $zero
.L801B11F8:
    lbu $v1, 0x4C($a0)
    ori $a2, $zero, 0xFF
    beq $v1, $a2, .L801B12D8
     sll $v0, $v1, 3
    lui $at, %hi(D_800707C5)
    addu $at, $at, $v0
    lbu $a2, %lo(D_800707C5)($at)
    nop
    bne $a2, $t1, .L801B122C
     slti $v0, $v1, 0x1C
    lui $at, %hi(D_800F5EFC)
    addu $at, $at, $t2
    lbu $a2, %lo(D_800F5EFC)($at)
.L801B122C:
    beq $v0, $zero, .L801B1240
     slti $v0, $v1, 0x18
    bne $v0, $zero, .L801B1240
     nop
    sb $t1, 0x50($a0)
.L801B1240:
    lbu $v1, 0x4D($a0)
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L801B12C0
     nop
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $a1
    lbu $v0, %lo(D_800F5BE1)($at)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L801B1270
     nop
    sb $zero, 0x4D($a0)
.L801B1270:
    lbu $v0, 0x50($a0)
    nop
    beq $v0, $zero, .L801B1294
     ori $v0, $zero, 0x19
    lbu $v1, 0x4C($a0)
    nop
    beq $v1, $v0, .L801B129C
     ori $v0, $zero, 0x5
    ori $a2, $a2, 0xC
.L801B1294:
    lbu $v1, 0x4C($a0)
    ori $v0, $zero, 0x5
.L801B129C:
    beq $v1, $v0, .L801B12AC
     ori $v0, $zero, 0x11
    bne $v1, $v0, .L801B12C0
     nop
.L801B12AC:
    lbu $v0, 0x50($a0)
    nop
    beq $v0, $zero, .L801B12C0
     ori $a2, $a2, 0x10
    sb $zero, 0x4D($a0)
.L801B12C0:
    bgez $a3, .L801B12CC
     addu $v0, $a3, $zero
    addiu $v0, $a3, 0x3
.L801B12CC:
    sra $v0, $v0, 2
    addiu $v0, $v0, 0x1
    sb $v0, 0x21($t0)
.L801B12D8:
    sb $a2, 0x4E($a0)
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x10
    bne $v0, $zero, .L801B11F8
     addiu $a0, $a0, 0x6
    ori $t1, $zero, 0xFF
    addu $v1, $t0, $zero
    addiu $t0, $v1, 0x240
    addiu $a1, $v1, 0x1C0
    addu $a3, $a1, $zero
    addiu $a2, $v1, 0x300
.L801B1304:
    lbu $a0, 0x108($v1)
    nop
    beq $a0, $t1, .L801B1364
     slt $v0, $v1, $t0
    bne $v0, $zero, .L801B1324
     slt $v0, $v1, $a3
    j .L801B1330
     addiu $a0, $a0, 0x48
.L801B1324:
    bne $v0, $zero, .L801B133C
     sll $v0, $a0, 3
    addiu $a0, $a0, 0x38
.L801B1330:
    slt $v0, $v1, $a1
    beq $v0, $zero, .L801B1364
     sll $v0, $a0, 3
.L801B133C:
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_800708D0)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800708D0)($at)
    nop
    andi $v0, $v0, 0x8
    bne $v0, $zero, .L801B1364
     nop
    sb $zero, 0x10A($v1)
.L801B1364:
    addiu $v1, $v1, 0x8
    slt $v0, $v1, $a2
    bne $v0, $zero, .L801B1304
     nop
    jr $ra
     nop

# @routine batini 801B137C LimitMenuToFirstCommand
# WHAT IT DOES: Leaves a member nothing but the first command, for the last duel.
# HOW: Empties the three below it.
# Entry: the member. Exit: nothing.
.section .text.LimitMenuToFirstCommand, "ax", @progbits
.globl LimitMenuToFirstCommand
LimitMenuToFirstCommand:
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $v1, %hi(memberBattleRecords)
    addiu $v1, $v1, %lo(memberBattleRecords)
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x1
    sb $v1, 0x21($v0)
    ori $a0, $zero, 0x1
    ori $a2, $zero, 0xFF
    ori $a1, $zero, 0x3
    addiu $v1, $v0, 0x6
.L801B13AC:
    sb $a2, 0x4C($v1)
    sb $zero, 0x4D($v1)
    sb $zero, 0x4E($v1)
    sb $a1, 0x4F($v1)
    sb $zero, 0x50($v1)
    sb $zero, 0x51($v1)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x4
    bne $v0, $zero, .L801B13AC
     addiu $v1, $v1, 0x6
    jr $ra
     nop

# @routine batini 801B13DC SetupMemberLimitMenu
# WHAT IT DOES: Opens the limits of the present level that a character has learned.
# HOW: Looks each one up among the twelve of the character; its place there is its bit.
# Entry: the character, a bit for each limit it knows, the limits of its menu. Exit: nothing.
.section .text.SetupMemberLimitMenu, "ax", @progbits
.globl SetupMemberLimitMenu
SetupMemberLimitMenu:
    addiu $sp, $sp, -0x38
    sw $s7, 0x2C($sp)
    addu $s7, $a0, $zero
    sw $fp, 0x30($sp)
    addu $fp, $a1, $zero
    sw $s6, 0x28($sp)
    addu $s6, $a2, $zero
    sw $s5, 0x24($sp)
    addu $s5, $zero, $zero
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $s6, $zero
    sw $s1, 0x14($sp)
    addu $s1, $s6, $zero
    sw $ra, 0x34($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
.L801B1424:
    lbu $v1, 0x0($s1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L801B1498
     addu $s0, $zero, $zero
    addu $s2, $s1, $zero
    addu $a0, $s7, $zero
.L801B143C:
    jal GetCharacterLimitAttack
     addu $a1, $s0, $zero
    lbu $v1, 0x0($s2)
    nop
    beq $v0, $v1, .L801B1468
     ori $v0, $zero, 0xC
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xC
    bne $v0, $zero, .L801B143C
     addu $a0, $s7, $zero
    ori $v0, $zero, 0xC
.L801B1468:
    bne $s0, $v0, .L801B1480
     srav $v0, $fp, $s0
    jal BattleErrorSet
     ori $a0, $zero, 0x26
    j .L801B149C
     addiu $s3, $s3, 0x1C
.L801B1480:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1498
     nop
    lbu $v0, 0x14($s3)
    addiu $s5, $s5, 0x1
    sb $v0, 0x3($s2)
.L801B1498:
    addiu $s3, $s3, 0x1C
.L801B149C:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x3
    bne $v0, $zero, .L801B1424
     addiu $s1, $s1, 0x1
    sb $zero, 0x7($s6)
    sb $s5, 0x6($s6)
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine batini 801B14E8 GetMateriaEnemySkills
# WHAT IT DOES: Gives the enemy skills that one materia holds.
# HOW: They stand where other materia keep their AP. The top bit says that there is such a materia.
# Entry: the materia with its AP. Exit: a bit for each skill; 0 for materia of another kind.
.section .text.GetMateriaEnemySkills, "ax", @progbits
.globl GetMateriaEnemySkills
GetMateriaEnemySkills:
    andi $v1, $a0, 0xFF
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L801B1528
     addu $a1, $zero, $zero
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800730DD)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800730DD)($at)
    ori $v1, $zero, 0x7
    andi $v0, $v0, 0xF
    bne $v0, $v1, .L801B1528
     srl $v1, $a0, 8
    lui $v0, 0x8000
    or $a1, $v1, $v0
.L801B1528:
    jr $ra
     addu $v0, $a1, $zero

# @routine batini 801B1530 GetKnownEnemySkills
# WHAT IT DOES: Gives all the enemy skills a character knows.
# HOW: Joins those of the materia in its weapon and armour.
# Entry: the character's record. Exit: a bit for each skill, the top bit when it has the materia.
.section .text.GetKnownEnemySkills, "ax", @progbits
.globl GetKnownEnemySkills
GetKnownEnemySkills:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x1C($sp)
.L801B1550:
    lw $a0, 0x40($s0)
    jal GetMateriaEnemySkills
     addiu $s2, $s2, 0x1
    or $s1, $s1, $v0
    lw $a0, 0x60($s0)
    jal GetMateriaEnemySkills
     addiu $s0, $s0, 0x4
    or $s1, $s1, $v0
    slti $v0, $s2, 0x8
    bne $v0, $zero, .L801B1550
     addu $v0, $s1, $zero
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine batini 801B1598 ApplyAccessoryStatuses
# WHAT IT DOES: Gives a member the statuses that its accessory keeps up.
# HOW: Takes away those of the accessory before. The statuses are also made immune, so that nothing can end
#      or renew them; not so the two barriers.
# Entry: the member, the accessory or NOBODY. Exit: nothing.
.section .text.ApplyAccessoryStatuses, "ax", @progbits
.globl ApplyAccessoryStatuses
ApplyAccessoryStatuses:
    addu $t0, $a1, $zero
    lui $a2, %hi(battleWork)
    addiu $a2, $a2, %lo(battleWork)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $a1, $v0, 2
    addiu $v1, $a2, 0x2A8
    addu $a1, $a1, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(actorValues)
    addiu $v1, $v1, %lo(actorValues)
    addu $a3, $v0, $v1
    lw $v0, 0x20($a1)
    lw $v1, 0x0($a3)
    nor $v0, $zero, $v0
    and $v1, $v1, $v0
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $a0, $v0, $a2
    sw $v1, 0x0($a3)
    lw $v0, 0x20($a1)
    lw $v1, 0x34($a0)
    nor $v0, $zero, $v0
    and $v1, $v1, $v0
    ori $v0, $zero, 0xFF
    sw $v1, 0x34($a0)
    sw $zero, 0x20($a1)
    sb $v0, 0xD($a0)
    ori $v0, $zero, 0xFF
    beq $t0, $v0, .L801B172C
     sll $v0, $t0, 4
    lui $at, %hi(D_80071C29)
    addu $at, $at, $v0
    lbu $v0, %lo(D_80071C29)($at)
    nop
    andi $v1, $v0, 0xFF
    sb $v0, 0xD($a0)
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L801B172C
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addu $at, $at, $v0
    lw $v0, %lo(D_801B0000)($at)
    nop
    jr $v0
     nop
.L801B165C:
    lw $v0, 0x0($a3)
    nop
    ori $v0, $v0, 0x100
    sw $v0, 0x0($a3)
    lw $v0, 0x34($a0)
    nop
    ori $v0, $v0, 0x100
    sw $v0, 0x34($a0)
    lw $v0, 0x20($a1)
    j .L801B1728
     ori $v0, $v0, 0x100
.L801B1688:
    lw $v0, 0x0($a3)
    lui $v1, 0x80
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x34($a0)
    nop
    or $v0, $v0, $v1
    j .L801B171C
     sw $v0, 0x34($a0)
.L801B16AC:
    lw $v0, 0x0($a3)
    lui $v1, 0x20
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x34($a0)
    nop
    or $v0, $v0, $v1
    sw $v0, 0x34($a0)
    lw $v0, 0x20($a1)
    nop
    or $v0, $v0, $v1
    sw $v0, 0x20($a1)
    ori $v0, $zero, 0xFF
    j .L801B172C
     sb $v0, 0x12($a0)
.L801B16E8:
    lw $v0, 0x0($a3)
    lui $v1, 0x4
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x34($a0)
    nop
    or $v0, $v0, $v1
    j .L801B171C
     sw $v0, 0x34($a0)
.L801B170C:
    lw $v0, 0x0($a3)
    lui $v1, 0x3
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
.L801B171C:
    lw $v0, 0x20($a1)
    nop
    or $v0, $v0, $v1
.L801B1728:
    sw $v0, 0x20($a1)
.L801B172C:
    jr $ra
     nop

# @table batini 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B165C
    .word .L801B1688
    .word .L801B16AC
    .word .L801B16E8
    .word .L801B172C
    .word .L801B172C
    .word .L801B170C

# @routine batini 801B1734 ApplyArenaHandicaps
# WHAT IT DOES: Does to a member what the arena's reels have brought for the next battle.
# HOW: Half of the HP come back, or a status begins, unless the member is immune to it. A member that changed
#      its form cannot become a frog.
# Entry: the member; arenaHandicaps holds what the reels brought. Exit: 1 when a status was asked for.
.section .text.ApplyArenaHandicaps, "ax", @progbits
.globl ApplyArenaHandicaps
ApplyArenaHandicaps:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    lui $a0, 0xFFDF
    ori $a0, $a0, 0xFFFF
    sll $v1, $s1, 4
    addu $v1, $v1, $s1
    sll $v1, $v1, 2
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    sll $a1, $v0, 3
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(actorValues)
    addu $at, $at, $a1
    lw $v0, %lo(actorValues)($at)
    lui $at, %hi(D_800F5BEC)
    addu $at, $at, $v1
    lw $s3, %lo(D_800F5BEC)($at)
    and $v0, $v0, $a0
    lui $at, %hi(actorValues)
    addu $at, $at, $a1
    sw $v0, %lo(actorValues)($at)
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F5BE1)($at)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B17C4
     addu $s4, $zero, $zero
    ori $s3, $s3, 0x800
.L801B17C4:
    lui $v0, %hi(arenaHandicaps)
    lbu $v0, %lo(arenaHandicaps)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L801B1844
     addu $s0, $zero, $zero
    lui $at, %hi(D_800F8410)
    addu $at, $at, $a1
    lw $v1, %lo(D_800F8410)($at)
    lui $at, %hi(D_800F840C)
    addu $at, $at, $a1
    lw $v0, %lo(D_800F840C)($at)
    lui $at, %hi(D_800F8410)
    addu $at, $at, $a1
    lw $a0, %lo(D_800F8410)($at)
    srl $v1, $v1, 1
    addu $v0, $v0, $v1
    lui $at, %hi(D_800F840C)
    addu $at, $at, $a1
    sw $v0, %lo(D_800F840C)($at)
    sltu $v0, $a0, $v0
    beq $v0, $zero, .L801B182C
     nop
    lui $at, %hi(D_800F840C)
    addu $at, $at, $a1
    sw $a0, %lo(D_800F840C)($at)
.L801B182C:
    ori $a0, $zero, 0x2
    addu $a1, $s1, $zero
    ori $a2, $zero, 0x17
    jal QueueBattleEvent
     addu $a3, $zero, $zero
    addu $s0, $zero, $zero
.L801B1844:
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    sll $s2, $v0, 3
.L801B1858:
    lui $v0, %hi(arenaHandicaps)
    lbu $v0, %lo(arenaHandicaps)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B18C4
     ori $a0, $zero, 0x2
    addu $a1, $s1, $zero
    ori $a2, $zero, 0x17
    sll $v0, $s0, 2
    nor $t0, $zero, $s3
    lui $at, %hi(arenaHandicapEvents)
    addu $at, $at, $v0
    lw $a3, %lo(arenaHandicapEvents)($at)
    lui $at, %hi(arenaStatuses)
    addu $at, $at, $v0
    lw $v0, %lo(arenaStatuses)($at)
    lui $at, %hi(actorValues)
    addu $at, $at, $s2
    lw $v1, %lo(actorValues)($at)
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    lui $at, %hi(actorValues)
    addu $at, $at, $s2
    sw $v1, %lo(actorValues)($at)
    jal QueueBattleEvent
     ori $s4, $zero, 0x1
.L801B18C4:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L801B1858
     addu $v0, $s4, $zero
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine batini 801B18F8 CopyMemberStats
# WHAT IT DOES: Copies a member's worked-out values into its battle records.
# HOW: An attack of 0 counts as 1. The limits of HP and MP are 9999 and 999, changed over for one who wears
#      the materia that changes them.
# Entry: the values, the two records. Exit: nothing.
.section .text.CopyMemberStats, "ax", @progbits
.globl CopyMemberStats
CopyMemberStats:
    lbu $v0, 0x6($a0)
    nop
    sb $v0, 0x14($a2)
    lbu $v0, 0x7($a0)
    nop
    sb $v0, 0x15($a2)
    lh $v0, 0x12($a0)
    nop
    sw $v0, 0x30($a2)
    lhu $v0, 0x16($a0)
    nop
    sh $v0, 0x2A($a2)
    lhu $v0, 0x8($a0)
    nop
    sb $v0, 0xD($a2)
    lhu $v0, 0xC($a0)
    lbu $v1, 0xD($a2)
    sb $v0, 0xE($a2)
    lhu $v0, 0xA($a0)
    nop
    sh $v0, 0x20($a2)
    lhu $v0, 0xE($a0)
    bne $v1, $zero, .L801B1960
     sh $v0, 0x22($a2)
    ori $v0, $zero, 0x1
    sb $v0, 0xD($a2)
.L801B1960:
    lw $v0, 0x30($a2)
    nop
    sh $v0, 0x12($a1)
    lhu $v0, 0x2A($a2)
    nop
    sh $v0, 0x10($a1)
    lbu $v0, 0x23($a0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B1998
     ori $v0, $zero, 0x3E7
    sh $v0, 0x16($a1)
    j .L801B19A4
     ori $v0, $zero, 0x270F
.L801B1998:
    ori $v0, $zero, 0x270F
    sh $v0, 0x16($a1)
    ori $v0, $zero, 0x3E7
.L801B19A4:
    jr $ra
     sh $v0, 0x14($a1)
