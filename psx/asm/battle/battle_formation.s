# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B3D88 PrepareEnemyActors
# WHAT IT DOES: Makes the enemies ready to be shown.
# HOW: Puts them in place, resets their looks and lets their movements begin apart.
# Entry: nothing. Exit: nothing.
.section .text.PrepareEnemyActors, "ax", @progbits
.globl PrepareEnemyActors
PrepareEnemyActors:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal PutEnemiesAtPlaces
     nop
    ori $a0, $zero, 0x4
    jal ResetActorLooks
     ori $a1, $zero, 0xA
    jal StaggerEnemyScripts
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B3DBC PreparePartyActors
# WHAT IT DOES: Makes the party ready to be shown.
# HOW: Puts the members in place and resets their looks; the second call does nothing. One stage has no shadows.
# Entry: nothing. Exit: nothing.
.section .text.PreparePartyActors, "ax", @progbits
.globl PreparePartyActors
PreparePartyActors:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal PlacePartyActorsAtStart
     nop
    addu $a0, $zero, $zero
    jal ResetActorLooks
     ori $a1, $zero, 0x3
    ori $a0, $zero, 0x3
    jal ResetActorLooks
     ori $a1, $zero, 0x3
    lui $v1, %hi(battleSetup)
    lhu $v1, %lo(battleSetup)($v1)
    ori $v0, $zero, 0x39
    bne $v1, $v0, .L800B3E1C
     addu $a0, $zero, $zero
    lui $v1, %hi(D_80151909)
    addiu $v1, $v1, %lo(D_80151909)
.L800B3E00:
    lbu $v0, 0x0($v1)
    addiu $a0, $a0, 0x1
    ori $v0, $v0, 0x10
    sb $v0, 0x0($v1)
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L800B3E00
     addiu $v1, $v1, 0xB9C
.L800B3E1C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B3E2C ResetBattleShow
# WHAT IT DOES: Brings the show of the battle into its first state.
# HOW: Clears the flags, the lists of tasks and the messages.
# Entry: nothing. Exit: nothing.
.section .text.ResetBattleShow, "ax", @progbits
.globl ResetBattleShow
ResetBattleShow:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    ori $v1, $zero, 0x687C
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(battleShowState)
    sb $zero, %lo(battleShowState)($at)
    lui $at, %hi(emptyCallMade)
    sb $zero, %lo(emptyCallMade)($at)
    lui $at, %hi(screenFlashOn)
    sb $zero, %lo(screenFlashOn)($at)
    lui $at, %hi(battleShowIdle)
    sb $v0, %lo(battleShowIdle)($at)
    lui $at, %hi(cameraViewNumber)
    sb $zero, %lo(cameraViewNumber)($at)
    lui $at, %hi(cameraGlideOn)
    sb $v0, %lo(cameraGlideOn)($at)
    lui $at, %hi(animRecordPlace)
    sb $zero, %lo(animRecordPlace)($at)
    lui $at, %hi(hitsShownStart)
    sb $zero, %lo(hitsShownStart)($at)
    lui $at, %hi(hitsShown)
    sb $zero, %lo(hitsShown)($at)
    lui $at, %hi(actingActor)
    sb $zero, %lo(actingActor)($at)
    lui $at, %hi(singleTargetActor)
    sb $zero, %lo(singleTargetActor)($at)
    lui $at, %hi(turnMarkerHideUsed)
    sb $zero, %lo(turnMarkerHideUsed)($at)
    lui $at, %hi(turnMarkerHidden)
    sb $zero, %lo(turnMarkerHidden)($at)
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
    lui $at, %hi(victoryShown)
    sb $zero, %lo(victoryShown)($at)
    lui $at, %hi(escapeShown)
    sb $zero, %lo(escapeShown)($at)
    lui $at, %hi(defeatShown)
    sb $zero, %lo(defeatShown)($at)
    lui $at, %hi(endMusicStarted)
    sb $zero, %lo(endMusicStarted)($at)
    lui $at, %hi(actorMoveDelay)
    sb $zero, %lo(actorMoveDelay)($at)
    lui $at, %hi(readyMembersCopy)
    sh $zero, %lo(readyMembersCopy)($at)
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
.L800B3EE8:
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    addiu $v1, $v1, -0xB9C
    bgez $v1, .L800B3EE8
     nop
    ori $v1, $zero, 0x2
    lui $v0, %hi(D_800F9F30)
    addiu $v0, $v0, %lo(D_800F9F30)
.L800B3F10:
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800B3F10
     addiu $v0, $v0, -0x4
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151906)
    addiu $at, $at, %lo(D_80151906)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(animRecordPlace)
    lbu $v1, %lo(animRecordPlace)($v1)
    ori $v0, $zero, 0xE
    lui $at, %hi(actorFadeFrames)
    sb $v0, %lo(actorFadeFrames)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v1, $zero, -0x2
    lui $at, %hi(D_801637A0)
    addiu $at, $at, %lo(D_801637A0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal ClearEffectTasks
     nop
    jal ClearBattleMessages
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B3FAC CountUsedEnemyKind
# WHAT IT DOES: Finds out whether a kind of enemy of the scene appears in the formation, and counts it.
# HOW: Looks through the six places.
# Entry: the kind, 0 to 2. Exit: 0 when it appears, otherwise -1.
.section .text.CountUsedEnemyKind, "ax", @progbits
.globl CountUsedEnemyKind
CountUsedEnemyKind:
    lui $a1, %hi(formationShown)
    addiu $a1, $a1, %lo(formationShown)
    addu $v1, $zero, $zero
.L800B3FB8:
    lui $at, %hi(D_80163658)
    addiu $at, $at, %lo(D_80163658)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $a0, .L800B3FE8
     addiu $v1, $v1, 0x10
    lbu $v1, 0x0($a1)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x1
    j .L800B3FF4
     sb $v1, 0x0($a1)
.L800B3FE8:
    slti $v0, $v1, 0x60
    bne $v0, $zero, .L800B3FB8
     addiu $v0, $zero, -0x1
.L800B3FF4:
    jr $ra
     nop

# @routine battle 800B3FFC ReadBattleFormation
# WHAT IT DOES: Reads the formation of the battle: which models have to be loaded and where each enemy stands.
# HOW: A kind that does not appear is taken out, and the numbers of the kinds after it go down by one. The models of
#      the enemies come after the three of the party in the list of models.
# Entry: nothing. Exit: nothing; the kinds, the enemies and their places are set.
.section .text.ReadBattleFormation, "ax", @progbits
.globl ReadBattleFormation
ReadBattleFormation:
    addiu $sp, $sp, -0x40
    sw $s0, 0x28($sp)
    addu $s0, $zero, $zero
    sw $s3, 0x34($sp)
    addiu $s3, $zero, -0x1
    lui $v1, %hi(formationShown)
    addiu $v1, $v1, %lo(formationShown)
    sw $s1, 0x2C($sp)
    addiu $s1, $v1, 0x4
    lui $v0, %hi(D_80163626)
    addiu $v0, $v0, %lo(D_80163626)
    sw $ra, 0x38($sp)
    sw $s2, 0x30($sp)
    lbu $a0, 0x0($v0)
    lui $a1, %hi(D_80163627)
    lbu $a1, %lo(D_80163627)($a1)
    addiu $s2, $v0, -0x1A
    lui $at, %hi(fixedCameraNumber)
    sb $zero, %lo(fixedCameraNumber)($at)
    sb $zero, 0x0($v1)
    lui $at, %hi(shownFormation)
    sb $a0, %lo(shownFormation)($at)
    lui $at, %hi(openingMovement)
    sb $a1, %lo(openingMovement)($at)
.L800B405C:
    jal CountUsedEnemyKind
     addu $a0, $s0, $zero
    beq $v0, $s3, .L800B4078
     addiu $s0, $s0, 0x1
    lh $v0, 0x0($s2)
    nop
    addiu $v0, $v0, 0x14
.L800B4078:
    sw $v0, 0x0($s1)
    addiu $s1, $s1, 0x4
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800B405C
     addiu $s2, $s2, 0x2
    lui $v0, %hi(picture_enemy_count)
    addiu $v0, $v0, %lo(picture_enemy_count)
    sb $zero, 0x0($v0)
    addiu $a1, $zero, -0x1
    addu $a0, $v0, $zero
    addu $v1, $zero, $zero
.L800B40A4:
    lui $at, %hi(D_80163658)
    addiu $at, $at, %lo(D_80163658)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $a1, .L800B40D0
     addiu $v1, $v1, 0x10
    lbu $v0, 0x0($a0)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x0($a0)
.L800B40D0:
    slti $v0, $v1, 0x60
    bne $v0, $zero, .L800B40A4
     nop
    addu $s0, $zero, $zero
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L800B40E8:
    lui $at, %hi(D_80163658)
    addiu $at, $at, %lo(D_80163658)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(picture_enemies)
    addiu $at, $at, %lo(picture_enemies)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8016365A)
    addiu $at, $at, %lo(D_8016365A)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_800F7E0A)
    addiu $at, $at, %lo(D_800F7E0A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8016365C)
    addiu $at, $at, %lo(D_8016365C)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_800F7E0C)
    addiu $at, $at, %lo(D_800F7E0C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8016365E)
    addiu $at, $at, %lo(D_8016365E)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addiu $s0, $s0, 0x1
    lui $at, %hi(D_800F7E0E)
    addiu $at, $at, %lo(D_800F7E0E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80163664)
    addiu $at, $at, %lo(D_80163664)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    addiu $a0, $a0, 0x10
    lui $at, %hi(D_800F7E10)
    addiu $at, $at, %lo(D_800F7E10)
    addu $at, $at, $v1
    sw $v0, 0x0($at)
    slti $v0, $s0, 0x6
    bne $v0, $zero, .L800B40E8
     addiu $v1, $v1, 0xC
    lui $a0, %hi(D_800F7DF8)
    addiu $a0, $a0, %lo(D_800F7DF8)
    lw $v1, 0x0($a0)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800B41F0
     addiu $v1, $a0, 0x10
    addu $s0, $zero, $zero
    addiu $a1, $zero, -0x1
.L800B41C8:
    lh $v0, 0x0($v1)
    nop
    beq $v0, $a1, .L800B41E0
     addu $a0, $v0, $zero
    addiu $v0, $a0, -0x1
    sh $v0, 0x0($v1)
.L800B41E0:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x6
    bne $v0, $zero, .L800B41C8
     addiu $v1, $v1, 0xC
.L800B41F0:
    lui $a0, %hi(D_800F7DFC)
    addiu $a0, $a0, %lo(D_800F7DFC)
    lw $v1, 0x0($a0)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800B4240
     addu $s0, $zero, $zero
    addiu $a1, $zero, -0x1
    addiu $v1, $a0, 0xC
.L800B4210:
    lh $a0, 0x0($v1)
    nop
    beq $a0, $a1, .L800B422C
     addu $v0, $a0, $zero
    beq $a0, $zero, .L800B422C
     addiu $v0, $v0, -0x1
    sh $v0, 0x0($v1)
.L800B422C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x6
    bne $v0, $zero, .L800B4210
     addiu $v1, $v1, 0xC
    addu $s0, $zero, $zero
.L800B4240:
    lui $a1, %hi(D_800F7DF8)
    addiu $a1, $a1, %lo(D_800F7DF8)
    addiu $a2, $zero, -0x1
.L800B424C:
    lw $a0, 0x0($a1)
    nop
    bne $a0, $a2, .L800B4270
     addiu $s0, $s0, 0x1
    lw $v0, 0x4($a1)
    lw $v1, 0x8($a1)
    sw $a0, 0x8($a1)
    sw $v0, 0x0($a1)
    sw $v1, 0x4($a1)
.L800B4270:
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800B424C
     nop
    addu $s0, $zero, $zero
    lui $a0, %hi(D_800F7DFC)
    addiu $a0, $a0, %lo(D_800F7DFC)
    addiu $a1, $zero, -0x1
.L800B428C:
    lw $v1, 0x0($a0)
    nop
    bne $v1, $a1, .L800B42A8
     addiu $s0, $s0, 0x1
    lw $v0, 0x4($a0)
    sw $v1, 0x4($a0)
    sw $v0, 0x0($a0)
.L800B42A8:
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L800B428C
     nop
    addu $s0, $zero, $zero
    addiu $a1, $zero, -0x1
    lui $a0, %hi(picture_enemies)
    addiu $a0, $a0, %lo(picture_enemies)
.L800B42C4:
    lh $v0, 0x0($a0)
    nop
    beq $v0, $a1, .L800B42DC
     addu $v1, $v0, $zero
    addiu $v0, $v1, 0x3
    sh $v0, 0x0($a0)
.L800B42DC:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x6
    bne $v0, $zero, .L800B42C4
     addiu $a0, $a0, 0xC
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine battle 800B430C SetupStageMatrices
# WHAT IT DOES: Puts the matrices of the stage and of the camera into their first state.
# HOW: The kind of the stage in its file says how many parts hang on the camera's matrix and how far apart they are.
#      The actors go to the middle of the stage, and its colour stays unchanged.
# Entry: nothing. Exit: nothing.
.section .text.SetupStageMatrices, "ax", @progbits
.globl SetupStageMatrices
SetupStageMatrices:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $v1, %hi(stagePartMatrices)
    addiu $v1, $v1, %lo(stagePartMatrices)
    addu $a0, $zero, $zero
    ori $v0, $zero, 0x10
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lui $at, %hi(stageShakeCounter)
    sh $zero, %lo(stageShakeCounter)($at)
    lui $at, %hi(stageShakeCounter2)
    sh $v0, %lo(stageShakeCounter2)($at)
    lui $at, %hi(cameraShakeZ)
    sh $zero, %lo(cameraShakeZ)($at)
    lui $at, %hi(cameraShakeY)
    sh $zero, %lo(cameraShakeY)($at)
    lui $at, %hi(D_800FA664)
    sh $zero, %lo(D_800FA664)($at)
    lui $at, %hi(D_800FA660)
    sh $zero, %lo(D_800FA660)($at)
    lui $at, %hi(D_800FA65E)
    sh $zero, %lo(D_800FA65E)($at)
    lui $at, %hi(D_800FA65C)
    sh $zero, %lo(D_800FA65C)($at)
.L800B4370:
    sh $zero, 0x24($v1)
    sh $zero, 0x22($v1)
    lui $at, %hi(D_800F8178)
    addiu $at, $at, %lo(D_800F8178)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    sh $zero, 0x2C($v1)
    sh $zero, 0x2A($v1)
    addiu $v1, $v1, 0x34
    lui $at, %hi(D_800F8180)
    addiu $at, $at, %lo(D_800F8180)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800B4370
     addiu $a0, $a0, 0x34
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    lui $s1, %hi(stagePartMatrices)
    addiu $s1, $s1, %lo(stagePartMatrices)
    jal SetMatrixParent
     addu $a1, $s1, $zero
    lui $v0, %hi(D_801590E8)
    addiu $v0, $v0, %lo(D_801590E8)
    lw $v1, 0x0($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, -0x4($v0)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800B4428
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L800B440C
     nop
    beq $v1, $zero, .L800B446C
     addu $s0, $zero, $zero
    j .L800B4544
     addu $a1, $zero, $zero
.L800B440C:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800B4508
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L800B44E4
     nop
    j .L800B4540
     addu $s0, $zero, $zero
.L800B4428:
    addu $a0, $s0, $zero
    jal SetMatrixParent
     addiu $a1, $s1, 0x34
    addu $a0, $s0, $zero
    jal SetMatrixParent
     addiu $a1, $s1, 0x68
    addu $a0, $s0, $zero
    jal SetMatrixParent
     addiu $a1, $s1, 0x9C
    addu $a0, $s0, $zero
    jal SetMatrixParent
     addiu $a1, $s1, 0xD0
    ori $v0, $zero, 0x30D4
    lui $at, %hi(D_800F8252)
    sh $v0, %lo(D_800F8252)($at)
    j .L800B4540
     addu $s0, $zero, $zero
.L800B446C:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    jal SetMatrixParent
     addu $a1, $s1, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800B446C
     addiu $s1, $s1, 0x34
    ori $v0, $zero, 0x7530
    lui $at, %hi(D_800F81EC)
    sh $v0, %lo(D_800F81EC)($at)
    ori $v0, $zero, 0x4E20
    lui $at, %hi(D_800F8220)
    sh $v0, %lo(D_800F8220)($at)
    ori $v0, $zero, 0x2710
    lui $at, %hi(D_800F8254)
    sh $v0, %lo(D_800F8254)($at)
    addiu $v0, $zero, -0x2710
    lui $at, %hi(D_800F82BC)
    sh $v0, %lo(D_800F82BC)($at)
    addiu $v0, $zero, -0x4E20
    lui $at, %hi(D_800F82F0)
    sh $v0, %lo(D_800F82F0)($at)
    ori $v0, $zero, 0x63C0
    lui $at, %hi(D_800F8288)
    sh $zero, %lo(D_800F8288)($at)
    lui $at, %hi(D_800F8324)
    sh $v0, %lo(D_800F8324)($at)
    j .L800B4540
     addu $s0, $zero, $zero
.L800B44E4:
    addu $a0, $s0, $zero
    jal SetMatrixParent
     addiu $a1, $s1, 0x138
    addu $a0, $s0, $zero
    jal SetMatrixParent
     addiu $a1, $s1, 0x104
    addu $a0, $s0, $zero
    jal SetMatrixParent
     addiu $a1, $s1, 0xD0
.L800B4508:
    lui $s1, %hi(battle_camera_matrix)
    addiu $s1, $s1, %lo(battle_camera_matrix)
    addu $a0, $s1, $zero
    lui $s0, %hi(D_800F818C)
    addiu $s0, $s0, %lo(D_800F818C)
    jal SetMatrixParent
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal SetMatrixParent
     addiu $a1, $s0, 0x34
    addu $a0, $s1, $zero
    jal SetMatrixParent
     addiu $a1, $s0, 0x68
    addu $s0, $zero, $zero
.L800B4540:
    addu $a1, $zero, $zero
.L800B4544:
    lui $v1, %hi(battleModels)
    addiu $v1, $v1, %lo(battleModels)
    addu $a0, $zero, $zero
.L800B4550:
    sh $zero, 0x16C($v1)
    sh $zero, 0x16A($v1)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_80151234)
    addiu $at, $at, %lo(D_80151234)
    addu $at, $at, $a1
    sb $zero, 0x0($at)
    addiu $a1, $a1, 0x74
    addiu $v1, $v1, 0xB9C
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800B4550
     addiu $a0, $a0, 0xB9C
    lui $v1, %hi(battleSetup)
    lhu $v1, %lo(battleSetup)($v1)
    ori $v0, $zero, 0x1F
    lui $at, %hi(stageCounterSpare)
    sb $v0, %lo(stageCounterSpare)($at)
    ori $v0, $zero, 0x3A
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_fade_level)
    sh $zero, %lo(stage_fade_level)($at)
    bne $v1, $v0, .L800B45D8
     nop
    jal SetupStageRain
     nop
.L800B45D8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
