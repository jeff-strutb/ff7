# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800A1158 BattleMainLoop
# WHAT IT DOES: Runs a battle from its first screen to its results, and the battles that follow it at once.
# HOW: Each battle loads a program that sets it up: one for the first, another for the later ones. Then the
#      queued actions run one at a time, with the poison and the clocks between them, until a bit of the end
#      flags is set and nothing waits. The arena chooses its next battle; elsewhere the formation names it.
#      The party is kept before and given back after. The last program shows the results.
# Entry: the request at battleRequest. Exit: nothing; game_mode is 1.
.section .text.BattleMainLoop, "ax", @progbits
.globl BattleMainLoop
BattleMainLoop:
    addiu $sp, $sp, -0x38
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x34($sp)
    sw $fp, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
.L800A1188:
    lui $at, %hi(party_members)
    addu $at, $at, $s0
    lbu $v0, %lo(party_members)($at)
    lui $at, %hi(savedPartyMembers)
    addu $at, $at, $s0
    sb $v0, %lo(savedPartyMembers)($at)
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L800A1188
     addiu $v0, $zero, -0x1
    lui $s1, %hi(battleRequest)
    lhu $s1, %lo(battleRequest)($s1)
    lui $at, %hi(battle_error)
    sw $v0, %lo(battle_error)($at)
    lui $v0, %hi(battleExitFlags)
    lhu $v0, %lo(battleExitFlags)($v0)
    lui $v1, %hi(D_8016376A)
    addiu $v1, $v1, %lo(D_8016376A)
    lui $at, %hi(mimicActionsLeft)
    sw $zero, %lo(mimicActionsLeft)($at)
    sh $v0, 0x0($v1)
    ori $v0, $zero, 0xFFFF
    beq $s1, $v0, .L800A1700
     addu $fp, $zero, $zero
    lui $s6, 0xFFF
    ori $s6, $s6, 0xFFFF
    lui $s5, %hi(D_800F83C6)
    addiu $s5, $s5, %lo(D_800F83C6)
    addu $s7, $v1, $zero
    addiu $fp, $fp, 0x1
.L800A1200:
    ori $v0, $zero, 0x1
    lui $at, %hi(currentBattleFormation)
    sw $s1, %lo(currentBattleFormation)($at)
    lui $at, %hi(battleExitFlags)
    sh $zero, %lo(battleExitFlags)($at)
    beq $fp, $v0, .L800A123C
     addu $s0, $zero, $zero
    lui $s3, %hi(RunNextBattleEntrance)
    addiu $s3, $s3, %lo(RunNextBattleEntrance)
    lui $s0, %hi(RunBattleAnimations)
    addiu $s0, $s0, %lo(RunBattleAnimations)
    lui $s2, %hi(SetupNextBattle)
    addiu $s2, $s2, %lo(SetupNextBattle)
    j .L800A1250
     ori $a0, $zero, 0x6
.L800A123C:
    lui $s3, %hi(RunBattleEntrance)
    addiu $s3, $s3, %lo(RunBattleEntrance)
    lui $s2, %hi(SetupBattle)
    addiu $s2, $s2, %lo(SetupBattle)
    ori $a0, $zero, 0x6
.L800A1250:
    lui $a1, 0x801C
    jal BattleFileLoad
     addu $a2, $zero, $zero
    jal DiscWait
     addu $a0, $s0, $zero
    lui $a0, 0x801C
    jal UnpackBinWithClearedEnd
     lui $a1, 0x801B
    jalr $s2
     addu $a0, $s1, $zero
    addu $s0, $zero, $zero
    lui $a1, %hi(D_800F5BC6)
    addiu $a1, $a1, %lo(D_800F5BC6)
    addu $a2, $zero, $zero
    lui $v1, %hi(D_800F83D0)
    addiu $v1, $v1, %lo(D_800F83D0)
    lhu $v0, 0x0($v1)
    addu $a0, $zero, $zero
    andi $v0, $v0, 0xFFFD
    sh $v0, 0x0($v1)
.L800A12A0:
    lui $at, %hi(actorValues)
    addu $at, $at, $a2
    lw $v0, %lo(actorValues)($at)
    addiu $a2, $a2, 0x68
    addiu $s0, $s0, 0x1
    and $v0, $v0, $s6
    lui $at, %hi(D_801636C0)
    addu $at, $at, $a0
    sw $v0, %lo(D_801636C0)($at)
    lui $at, %hi(D_801636C4)
    addu $at, $at, $a0
    sw $v0, %lo(D_801636C4)($at)
    lbu $v0, 0x0($a1)
    addiu $a0, $a0, 0x10
    ori $v0, $v0, 0xF
    sb $v0, 0x0($a1)
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800A12A0
     addiu $a1, $a1, 0x44
    jalr $s3
     ori $s0, $zero, 0x4
    ori $s4, $zero, 0xFF
    ori $s3, $zero, 0x110
    ori $s2, $zero, 0x40
    ori $s1, $zero, 0x1A0
.L800A1304:
    lui $at, %hi(D_800F842F)
    addu $at, $at, $s1
    lbu $a1, %lo(D_800F842F)($at)
    nop
    beq $a1, $s4, .L800A1324
     nop
    jal SetActorAimBone
     addu $a0, $s0, $zero
.L800A1324:
    lui $at, %hi(D_801636BC)
    addu $at, $at, $s2
    lbu $v0, %lo(D_801636BC)($at)
    addiu $s2, $s2, 0x10
    addiu $s1, $s1, 0x68
    addiu $s0, $s0, 0x1
    lui $at, %hi(D_800F5BE3)
    addu $at, $at, $s3
    sb $v0, %lo(D_800F5BE3)($at)
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800A1304
     addiu $s3, $s3, 0x44
    addu $s0, $zero, $zero
    addu $s1, $zero, $zero
.L800A135C:
    lui $at, %hi(D_800F5BBA)
    addu $at, $at, $s1
    lhu $v0, %lo(D_800F5BBA)($at)
    nop
    beq $v0, $zero, .L800A1384
     addu $a0, $zero, $zero
    addu $a1, $s0, $zero
    ori $a2, $zero, 0x6
    jal QueueBattleEvent
     addu $a3, $zero, $zero
.L800A1384:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800A135C
     addiu $s1, $s1, 0x44
    lui $s3, %hi(D_8016375A)
    lhu $s3, %lo(D_8016375A)($s3)
    jal RunPendingAnimations
     sh $zero, 0x0($s5)
.L800A13A4:
    lui $v0, %hi(D_800F83C6)
    lhu $v0, %lo(D_800F83C6)($v0)
    nop
    andi $v0, $v0, 0x25
    beq $v0, $zero, .L800A13C0
     ori $a0, $zero, 0x7
    ori $a0, $zero, 0x1
.L800A13C0:
    jal RunActionQueue
     addu $s0, $zero, $zero
    addu $s4, $v0, $zero
    addiu $v0, $zero, -0x1
    lui $at, %hi(D_800F7DDE)
    sh $v0, %lo(D_800F7DDE)($at)
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L800A13E0:
    lui $at, %hi(actorValues)
    addu $at, $at, $a0
    lw $v0, %lo(actorValues)($at)
    addiu $a0, $a0, 0x68
    addiu $s0, $s0, 0x1
    and $v0, $v0, $s6
    lui $at, %hi(D_801636C0)
    addu $at, $at, $v1
    sw $v0, %lo(D_801636C0)($at)
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800A13E0
     addiu $v1, $v1, 0x10
    jal RunBattleAnimations
     nop
    jal ApplyBattleTimePassed
     nop
    jal RunBattleEvents
     ori $a0, $zero, 0x2
.L800A1428:
    jal HandleStatusChanges
     nop
    bne $v0, $zero, .L800A1428
     nop
    jal ReturnReservedItems
     ori $a0, $zero, 0xA
    addu $s0, $zero, $zero
    addu $v1, $zero, $zero
.L800A1448:
    lui $at, %hi(D_800F5E68)
    addu $at, $at, $v1
    lhu $v0, %lo(D_800F5E68)($at)
    addiu $s0, $s0, 0x1
    lui $at, %hi(D_800F5E6A)
    addu $at, $at, $v1
    sh $v0, %lo(D_800F5E6A)($at)
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800A1448
     addiu $v1, $v1, 0x34
    addu $s0, $zero, $zero
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L800A147C:
    lui $at, %hi(actorValues)
    addu $at, $at, $a0
    lw $v0, %lo(actorValues)($at)
    addiu $a0, $a0, 0x68
    addiu $s0, $s0, 0x1
    and $v0, $v0, $s6
    lui $at, %hi(D_801636C0)
    addu $at, $at, $v1
    sw $v0, %lo(D_801636C0)($at)
    lui $at, %hi(D_801636C4)
    addu $at, $at, $v1
    sw $v0, %lo(D_801636C4)($at)
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800A147C
     addiu $v1, $v1, 0x10
    jal RunPendingAnimations
     nop
    jal RunBattleEvents
     ori $a0, $zero, 0x2
    jal UpdateTargetMasks
     nop
    jal CopyHpMpToDisplay
     nop
    lui $v1, %hi(D_800F7DDE)
    lh $v1, %lo(D_800F7DDE)($v1)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800A14F0
     addu $s0, $zero, $zero
    addu $s4, $zero, $zero
.L800A14F0:
    lui $s2, %hi(D_800F5E6C)
    addiu $s2, $s2, %lo(D_800F5E6C)
    lui $s1, %hi(D_800F8408)
    addiu $s1, $s1, %lo(D_800F8408)
.L800A1500:
    lhu $v1, 0x0($s2)
    lhu $v0, 0x0($s1)
    nop
    beq $v1, $v0, .L800A1524
     addu $a0, $zero, $zero
    addu $a1, $s0, $zero
    ori $a2, $zero, 0xC
    jal QueueBattleEvent
     ori $a3, $zero, 0xF
.L800A1524:
    lhu $v0, 0x0($s1)
    addiu $s1, $s1, 0x68
    addiu $s0, $s0, 0x1
    sh $v0, 0x0($s2)
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800A1500
     addiu $s2, $s2, 0x34
    lhu $v0, 0x0($s5)
    nop
    andi $a0, $v0, 0xFFDD
    sh $a0, 0x0($s5)
    lui $v0, %hi(D_800F7DCE)
    lhu $v0, %lo(D_800F7DCE)($v0)
    lui $v1, %hi(D_8016375A)
    lhu $v1, %lo(D_8016375A)($v1)
    nor $v0, $zero, $v0
    and $v1, $v1, $v0
    andi $v0, $v1, 0xF
    bne $v0, $zero, .L800A157C
     andi $v0, $v1, 0x3F0
    j .L800A1584
     ori $v0, $a0, 0x22
.L800A157C:
    bne $v0, $zero, .L800A1588
     ori $v0, $a0, 0x20
.L800A1584:
    sh $v0, 0x0($s5)
.L800A1588:
    lhu $v0, 0x0($s7)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800A15E0
     nop
    lui $v0, %hi(countdownTime)
    addiu $v0, $v0, %lo(countdownTime)
    lw $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L800A15E0
     nop
    lhu $v0, 0x0($s5)
    lui $a0, %hi(battleExitFlags)
    addiu $a0, $a0, %lo(battleExitFlags)
    ori $v0, $v0, 0x30
    sh $v0, 0x0($s5)
    lhu $v0, 0x0($a0)
    lhu $v1, -0x146($s7)
    ori $v0, $v0, 0x2
    andi $v1, $v1, 0xFFF7
    sh $v0, 0x0($a0)
    sh $v1, -0x146($s7)
.L800A15E0:
    lui $v0, %hi(D_800F83D0)
    lhu $v0, %lo(D_800F83D0)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800A1654
     nop
    lui $v1, %hi(D_800F6B9B)
    lbu $v1, %lo(D_800F6B9B)($v1)
    lui $v0, %hi(D_800F6B94)
    lbu $v0, %lo(D_800F6B94)($v0)
    nop
    bne $v1, $v0, .L800A1654
     nop
    lui $v0, %hi(D_8016375A)
    lhu $v0, %lo(D_8016375A)($v0)
    nop
    and $v0, $v0, $s3
    andi $v1, $v0, 0x3F0
    andi $v0, $s3, 0x3F0
    beq $v0, $v1, .L800A164C
     nop
    beq $v1, $zero, .L800A164C
     nop
    jal RunPartySwitchPrompt
     nop
    bne $v0, $zero, .L800A167C
     nop
.L800A164C:
    lui $s3, %hi(D_8016375A)
    lhu $s3, %lo(D_8016375A)($s3)
.L800A1654:
    lui $v1, %hi(D_800F83C6)
    lhu $v1, %lo(D_800F83C6)($v1)
    nop
    andi $v0, $v1, 0x8
    bne $v0, $zero, .L800A167C
     nop
    beq $v1, $zero, .L800A13A4
     nop
    beq $s4, $zero, .L800A13A4
     nop
.L800A167C:
    lui $v0, %hi(D_8016376A)
    lhu $v0, %lo(D_8016376A)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A16B0
     nop
    lhu $v1, 0x0($s5)
    nop
    andi $v0, $v1, 0x4
    beq $v0, $zero, .L800A16B0
     andi $v0, $v1, 0xFFFB
    ori $v0, $v0, 0x2
    sh $v0, 0x0($s5)
.L800A16B0:
    lui $v0, %hi(D_800F83C6)
    lhu $v0, %lo(D_800F83C6)($v0)
    nop
    andi $v0, $v0, 0x1E
    bne $v0, $zero, .L800A16F0
     ori $s1, $zero, 0xFFFF
    lui $v0, %hi(D_8016376A)
    lhu $v0, %lo(D_8016376A)($v0)
    lui $s1, %hi(D_80163616)
    lhu $s1, %lo(D_80163616)($s1)
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A16F4
     ori $v0, $zero, 0xFFFF
    jal RunBattleArenaInterval
     nop
    addu $s1, $v0, $zero
.L800A16F0:
    ori $v0, $zero, 0xFFFF
.L800A16F4:
    bne $s1, $v0, .L800A1200
     addiu $fp, $fp, 0x1
    addiu $fp, $fp, -0x1
.L800A1700:
    ori $a0, $zero, 0x8
    lui $a1, 0x801C
    jal BattleFileLoad
     addu $a2, $zero, $zero
    lui $a0, %hi(RunBattleAnimations)
    addiu $a0, $a0, %lo(RunBattleAnimations)
    jal DiscWait
     addu $s0, $zero, $zero
    lui $a0, 0x801C
    jal UnpackBinWithClearedEnd
     lui $a1, 0x801B
    jal func_801B0000
     nop
.L800A1734:
    lui $at, %hi(savedPartyMembers)
    addu $at, $at, $s0
    lbu $v0, %lo(savedPartyMembers)($at)
    lui $at, %hi(party_members)
    addu $at, $at, $s0
    sb $v0, %lo(party_members)($at)
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L800A1734
     ori $v0, $zero, 0x1
    lui $at, %hi(game_mode)
    sh $v0, %lo(game_mode)($at)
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
