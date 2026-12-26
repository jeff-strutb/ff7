# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine batini 801B0050 SetupBattle
# WHAT IT DOES: Sets up a battle.
# HOW: Works out the party's values, empties the queues, reads the scene, fills the records of the party and
#      of the enemies and runs their start scripts. In the last duel only the first command stays. When
#      several parties fight, each group of enemies keeps the HP that another party has left it.
# Entry: the number of the battle. Exit: nothing.
.section .text.SetupBattle, "ax", @progbits
.globl SetupBattle
SetupBattle:
    addiu $sp, $sp, -0x30
    sw $s5, 0x24($sp)
    addu $s5, $a0, $zero
    addiu $a0, $zero, -0x1
    sw $ra, 0x28($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    jal VSync
     sw $s0, 0x10($sp)
    jal SeedBattleRandom
     addu $a0, $v0, $zero
    jal VSync
     addiu $a0, $zero, -0x1
    addu $s0, $zero, $zero
.L801B0090:
    jal ComputeMemberStats
     addu $a0, $s0, $zero
    jal UpdateCharacterStats
     addu $a0, $s0, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801B0090
     nop
    jal UpdatePartyWideBonuses
     nop
    jal GetUnpackedBattleText
     ori $a0, $zero, 0x7E
    lbu $v1, 0x0($v0)
    lui $at, %hi(digitZeroChar)
    sw $v1, %lo(digitZeroChar)($at)
    lbu $v0, 0x1($v0)
    lui $at, %hi(battleLetterACode)
    sw $v0, %lo(battleLetterACode)($at)
    jal ClearAnimQueue
     nop
    jal BuildCommandStepIndex
     nop
    jal BuildDamageStepIndex
     nop
    ori $v1, $zero, 0xFF
    ori $v0, $zero, 0x1F8
.L801B00F8:
    lui $at, %hi(D_800F6D30)
    addu $at, $at, $v0
    sb $v1, %lo(D_800F6D30)($at)
    addiu $v0, $v0, -0x8
    bgez $v0, .L801B00F8
     nop
    ori $v1, $zero, 0xFF
    ori $v0, $zero, 0x48
.L801B0118:
    lui $at, %hi(D_800F6F30)
    addu $at, $at, $v0
    sb $v1, %lo(D_800F6F30)($at)
    addiu $v0, $v0, -0x8
    bgez $v0, .L801B0118
     nop
    addiu $v1, $zero, -0x1
    ori $v0, $zero, 0x8
.L801B0138:
    lui $at, %hi(D_800F6F82)
    addu $at, $at, $v0
    sb $v1, %lo(D_800F6F82)($at)
    addiu $v0, $v0, -0x8
    bgez $v0, .L801B0138
     nop
    jal ClearBattleEvents
     addu $s0, $zero, $zero
    addiu $v0, $zero, -0x1
    lui $at, %hi(startMessage)
    sw $v0, %lo(startMessage)($at)
    jal ShowBattleMessage
     addiu $a0, $zero, -0x1
    addiu $a1, $zero, -0x1
    ori $a0, $zero, 0x10
    addu $v1, $zero, $zero
.L801B0178:
    lui $at, %hi(D_800F87E4)
    addu $at, $at, $v1
    sb $a1, %lo(D_800F87E4)($at)
    lui $at, %hi(D_800F87EF)
    addu $at, $at, $v1
    sb $a0, %lo(D_800F87EF)($at)
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B0178
     addiu $v1, $v1, 0x68
    jal ClearReservedItems
     addu $s0, $zero, $zero
    jal SetupPartyActors
     addiu $s4, $zero, -0x1
    jal LoadBattleItems
     ori $s3, $zero, 0x1
    addu $a0, $s5, $zero
    jal LoadBattleScene
     addu $a1, $zero, $zero
    jal SetupEnemyActors
     nop
    lui $a0, %hi(game_settings)
    lbu $a0, %lo(game_settings)($a0)
    jal SetBattleTimeStep
     nop
    lui $s2, %hi(actorValues)
    addiu $s2, $s2, %lo(actorValues)
    lui $v0, %hi(menu_settings)
    lhu $v0, %lo(menu_settings)($v0)
    addu $s1, $s2, $zero
    andi $v0, $v0, 0xC0
    srl $v0, $v0, 6
    lui $at, %hi(D_800F81A6)
    sh $v0, %lo(D_800F81A6)($at)
.L801B0200:
    jal UpdateActorTimeSteps
     addu $a0, $s0, $zero
    lb $v0, 0x8($s1)
    nop
    beq $v0, $s4, .L801B0228
     sllv $v1, $s3, $s0
    lhu $v0, -0x32($s2)
    nop
    or $v0, $v0, $v1
    sh $v0, -0x32($s2)
.L801B0228:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B0200
     addiu $s1, $s1, 0x68
    lui $v0, %hi(D_80163A22)
    lbu $v0, %lo(D_80163A22)($v0)
    lui $at, %hi(D_800F87C8)
    sh $s5, %lo(D_800F87C8)($at)
    lui $at, %hi(D_800F87A4)
    sb $v0, %lo(D_800F87A4)($at)
    jal ApplyBattleFormationType
     addu $s0, $zero, $zero
    jal UpdateTargetMasks
     nop
    jal RunPartyStartScripts
     nop
    jal RunEnemyStartScripts
     nop
    jal RunFormationScripts
     nop
    jal UpdateTargetMasks
     nop
    jal SetStartGauges
     nop
    jal CopyHpMpToDisplay
     nop
    lui $v0, %hi(battleTimeStopped)
    lhu $v0, %lo(battleTimeStopped)($v0)
    nop
    ori $v0, $v0, 0x1
    lui $at, %hi(battleTimeStopped)
    sh $v0, %lo(battleTimeStopped)($at)
    addu $a0, $s0, $zero
.L801B02AC:
    jal QueueSupportReactions
     ori $a1, $zero, 0x1
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801B02AC
     addu $a0, $s0, $zero
    lui $v0, %hi(D_800F87CC)
    lhu $v0, %lo(D_800F87CC)($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B0310
     nop
    jal SetBattleTimeStep
     ori $a0, $zero, 0x80
    lui $at, %hi(D_800F81A6)
    sh $zero, %lo(D_800F81A6)($at)
    addu $s0, $zero, $zero
.L801B02F0:
    jal LimitMenuToFirstCommand
     addu $a0, $s0, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    beq $v0, $zero, .L801B0318
     nop
    j .L801B02F0
     nop
.L801B0310:
    jal StartLuckySevens
     nop
.L801B0318:
    lui $v0, %hi(D_800F87CC)
    lhu $v0, %lo(D_800F87CC)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L801B0468
     nop
    lui $v1, %hi(multiPartyBattleFlags)
    lw $v1, %lo(multiPartyBattleFlags)($v1)
    nop
    andi $v0, $v1, 0x4
    bne $v0, $zero, .L801B0360
     addu $s0, $zero, $zero
    ori $v0, $v1, 0x4
    lui $at, %hi(multiPartyBattleFlags)
    sw $v0, %lo(multiPartyBattleFlags)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(experience_count)
    sw $v0, %lo(experience_count)($at)
.L801B0360:
    lui $a2, %hi(D_80075B6C)
    addiu $a2, $a2, %lo(D_80075B6C)
    addiu $t1, $a2, -0x4
    addiu $t2, $zero, -0x1
    ori $a3, $zero, 0x1A0
    lui $a1, %hi(D_800F87D0)
    lhu $a1, %lo(D_800F87D0)($a1)
    ori $v1, $zero, 0x1
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $a0, $v0, 1
    sllv $a0, $v1, $a0
    addiu $v1, $a2, 0x4
    sll $v0, $v0, 3
    addu $t0, $v0, $v1
    sw $a1, 0x0($a2)
.L801B03A0:
    lw $v1, 0x0($t1)
    nop
    and $v0, $v1, $a0
    beq $v0, $zero, .L801B03C0
     nor $v0, $zero, $a0
    and $v0, $v1, $v0
    j .L801B0448
     sw $v0, 0x0($t1)
.L801B03C0:
    lui $at, %hi(D_800F87E4)
    addu $at, $at, $a3
    lb $v0, %lo(D_800F87E4)($at)
    nop
    beq $v0, $t2, .L801B0448
     nop
    lw $v0, 0x0($t0)
    lui $at, %hi(D_800F8808)
    addu $at, $at, $a3
    sw $v0, %lo(D_800F8808)($at)
    bne $v0, $zero, .L801B0448
     nop
    lui $at, %hi(actorValues)
    addu $at, $at, $a3
    lw $v0, %lo(actorValues)($at)
    lui $at, %hi(D_800F8820)
    addu $at, $at, $a3
    lw $v1, %lo(D_800F8820)($at)
    ori $v0, $v0, 0x1
    lui $at, %hi(actorValues)
    addu $at, $at, $a3
    sw $v0, %lo(actorValues)($at)
    lui $at, %hi(D_800F87E0)
    addu $at, $at, $a3
    lw $v0, %lo(D_800F87E0)($at)
    ori $v1, $v1, 0x1
    lui $at, %hi(D_800F8820)
    addu $at, $at, $a3
    sw $v1, %lo(D_800F8820)($at)
    addiu $v1, $zero, -0x19
    and $v0, $v0, $v1
    lui $at, %hi(D_800F87E0)
    addu $at, $at, $a3
    sw $v0, %lo(D_800F87E0)($at)
.L801B0448:
    sll $a0, $a0, 1
    addiu $t0, $t0, 0x4
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x6
    bne $v0, $zero, .L801B03A0
     addiu $a3, $a3, 0x68
    jal UpdateTargetMasks
     nop
.L801B0468:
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

# @routine batini 801B0490 SetupNextBattle
# WHAT IT DOES: Sets up the next battle of a row, with the same party.
# HOW: Drops the actions of the enemies, or in the arena those of everybody, and brings the party up to date
#      there. The pictures run on while the scene is read. The gauges of the enemies start half full or more.
# Entry: the number of the battle. Exit: nothing.
.section .text.SetupNextBattle, "ax", @progbits
.globl SetupNextBattle
SetupNextBattle:
    lui $v0, %hi(D_80163B68)
    lhu $v0, %lo(D_80163B68)($v0)
    addiu $sp, $sp, -0x30
    sw $s5, 0x24($sp)
    addu $s5, $a0, $zero
    sw $s1, 0x14($sp)
    ori $s1, $zero, 0x4
    sw $ra, 0x28($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    beq $v0, $zero, .L801B04F0
     sw $s0, 0x10($sp)
    addu $s1, $zero, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF
    jal QueueBattleEvent
     addu $a3, $zero, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xE
    jal QueueBattleEvent
     addu $a3, $zero, $zero
.L801B04F0:
    addu $s0, $zero, $zero
    addiu $a0, $zero, -0x1
    lui $v1, %hi(D_800F6D32)
    addiu $v1, $v1, %lo(D_800F6D32)
.L801B0500:
    lb $v0, 0x0($v1)
    nop
    slt $v0, $v0, $s1
    bne $v0, $zero, .L801B0518
     nop
    sb $a0, 0x0($v1)
.L801B0518:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x40
    bne $v0, $zero, .L801B0500
     addiu $v1, $v1, 0x8
    ori $v0, $zero, 0x68
.L801B052C:
    lui $at, %hi(D_800F6262)
    addu $at, $at, $v0
    sb $zero, %lo(D_800F6262)($at)
    addiu $v0, $v0, -0x34
    bgez $v0, .L801B052C
     nop
    lui $v0, %hi(D_80163B68)
    lhu $v0, %lo(D_80163B68)($v0)
    nop
    beq $v0, $zero, .L801B0560
     nop
    jal RefreshPartyBetweenBattles
     nop
.L801B0560:
    lui $a1, %hi(RunBattleAnimations)
    addiu $a1, $a1, %lo(RunBattleAnimations)
    jal LoadBattleScene
     addu $a0, $s5, $zero
    jal SetupEnemyActors
     addu $s0, $zero, $zero
    lui $v0, %hi(D_800F87AA)
    addiu $v0, $v0, %lo(D_800F87AA)
    sh $zero, 0x0($v0)
    addiu $s4, $zero, -0x1
    ori $s3, $zero, 0x1
    addiu $s2, $v0, 0x32
    addu $s1, $s2, $zero
.L801B0594:
    jal UpdateActorTimeSteps
     addu $a0, $s0, $zero
    lb $v0, 0x8($s1)
    nop
    beq $v0, $s4, .L801B05BC
     sllv $v1, $s3, $s0
    lhu $v0, -0x32($s2)
    nop
    or $v0, $v0, $v1
    sh $v0, -0x32($s2)
.L801B05BC:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B0594
     addiu $s1, $s1, 0x68
    ori $s0, $zero, 0x4
    lui $v0, %hi(D_80163A22)
    lbu $v0, %lo(D_80163A22)($v0)
    lui $at, %hi(D_800F87C8)
    sh $s5, %lo(D_800F87C8)($at)
    lui $at, %hi(D_800F87A4)
    sb $v0, %lo(D_800F87A4)($at)
    jal ApplyBattleFormationType
     ori $s1, $zero, 0x110
    jal UpdateTargetMasks
     nop
    jal RunEnemyStartScripts
     nop
    jal UpdateTargetMasks
     nop
.L801B0608:
    jal BattleRandomBelow
     ori $a0, $zero, 0x40
    andi $v0, $v0, 0xFF
    addiu $v0, $v0, 0x80
    sll $v0, $v0, 8
    lui $at, %hi(D_800F5FB8)
    addu $at, $at, $s1
    sh $v0, %lo(D_800F5FB8)($at)
    jal QueueStatusRefresh
     addu $a0, $s0, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B0608
     addiu $s1, $s1, 0x44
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

# @routine batini 801B0668 SetStartGauges
# WHAT IT DOES: Gives every unit's turn gauge the value it starts with.
# HOW: Each rolls a number and the highest comes to seven eighths. In an ambush the party starts empty and the
#      enemies are nearly full, otherwise the party is full and the enemies have an eighth of their roll. In
#      the last duel the party is full and the enemy empty.
# Entry: nothing. Exit: nothing.
.section .text.SetStartGauges, "ax", @progbits
.globl SetStartGauges
SetStartGauges:
    addiu $sp, $sp, -0x50
    sw $s4, 0x48($sp)
    lui $s4, %hi(D_80163B56)
    lhu $s4, %lo(D_80163B56)($s4)
    sw $s3, 0x44($sp)
    addu $s3, $zero, $zero
    sw $s0, 0x38($sp)
    addu $s0, $zero, $zero
    sw $s2, 0x40($sp)
    addiu $s2, $sp, 0x10
    sw $s1, 0x3C($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x4C($sp)
.L801B069C:
    lui $at, %hi(D_800F5FB8)
    addu $at, $at, $s1
    sh $zero, %lo(D_800F5FB8)($at)
    srav $v0, $s4, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B06D8
     addu $v1, $zero, $zero
    jal AiRandomWord
     nop
    andi $v0, $v0, 0xFFFF
    srl $v1, $v0, 1
    slt $v0, $s3, $v1
    beq $v0, $zero, .L801B06D8
     nop
    addu $s3, $v1, $zero
.L801B06D8:
    sw $v1, 0x0($s2)
    addiu $s2, $s2, 0x4
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B069C
     addiu $s1, $s1, 0x44
    addu $s0, $zero, $zero
    ori $a2, $zero, 0xFFFE
    addiu $a0, $sp, 0x10
    addu $a1, $zero, $zero
.L801B0700:
    srav $v0, $s4, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B07EC
     ori $v0, $zero, 0x2
    lui $v1, %hi(D_800F81C4)
    lhu $v1, %lo(D_800F81C4)($v1)
    nop
    beq $v1, $v0, .L801B0764
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L801B073C
     nop
    beq $v1, $zero, .L801B0750
     nop
    j .L801B0790
     slti $v0, $s0, 0x4
.L801B073C:
    ori $v0, $zero, 0x4
    beq $v1, $v0, .L801B0764
     ori $v0, $zero, 0x5
    bne $v1, $v0, .L801B078C
     nop
.L801B0750:
    lw $v0, 0x0($a0)
    ori $v1, $zero, 0xE000
    addu $v0, $v0, $v1
    j .L801B07AC
     subu $v0, $v0, $s3
.L801B0764:
    slti $v0, $s0, 0x4
    beq $v0, $zero, .L801B0778
     ori $v1, $zero, 0xF000
    j .L801B07B0
     sw $zero, 0x0($a0)
.L801B0778:
    lw $v0, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    j .L801B07AC
     subu $v0, $v0, $s3
.L801B078C:
    slti $v0, $s0, 0x4
.L801B0790:
    beq $v0, $zero, .L801B07A0
     nop
    j .L801B07B0
     sw $a2, 0x0($a0)
.L801B07A0:
    lw $v0, 0x0($a0)
    nop
    sra $v0, $v0, 3
.L801B07AC:
    sw $v0, 0x0($a0)
.L801B07B0:
    lui $v0, %hi(D_800F87CC)
    lhu $v0, %lo(D_800F87CC)($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B07DC
     slti $v0, $s0, 0x3
    beq $v0, $zero, .L801B07D8
     nop
    j .L801B07DC
     sw $a2, 0x0($a0)
.L801B07D8:
    sw $zero, 0x0($a0)
.L801B07DC:
    lw $v0, 0x0($a0)
    lui $at, %hi(D_800F5FB8)
    addu $at, $at, $a1
    sh $v0, %lo(D_800F5FB8)($at)
.L801B07EC:
    addiu $a0, $a0, 0x4
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B0700
     addiu $a1, $a1, 0x44
    addu $s0, $zero, $zero
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L801B080C:
    lui $at, %hi(D_800F5FB8)
    addu $at, $at, $a0
    lhu $v0, %lo(D_800F5FB8)($at)
    addiu $a0, $a0, 0x44
    addiu $s0, $s0, 0x1
    lui $at, %hi(D_8009CEB4)
    addu $at, $at, $v1
    sh $v0, %lo(D_8009CEB4)($at)
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801B080C
     addiu $v1, $v1, 0x440
    lw $ra, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine batini 801B085C SetBattleTimeStep
# WHAT IT DOES: Sets how fast the battle's time goes.
# HOW: From 240 frames for a turn at the fastest up to nearly 1200 at the slowest.
# Entry: the battle speed of the options. Exit: nothing.
.section .text.SetBattleTimeStep, "ax", @progbits
.globl SetBattleTimeStep
SetBattleTimeStep:
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 5
    bgez $v0, .L801B0878
     sra $v1, $v0, 8
    addiu $v0, $v0, 0xFF
    sra $v1, $v0, 8
.L801B0878:
    addiu $v1, $v1, 0x78
    sll $v1, $v1, 1
    lui $v0, 0x1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0894
     nop
    break 7
.L801B0894:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B08AC
     lui $at, 0x8000
    bne $v0, $at, .L801B08AC
     nop
    break 6
.L801B08AC:
    mflo $v0
    lui $at, %hi(D_800F81A2)
    sh $v0, %lo(D_800F81A2)($at)
    jr $ra
     nop
