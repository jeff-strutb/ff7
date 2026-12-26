# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B8438 RunBattleScene
# WHAT IT DOES: Moves and draws everything of the battle for one picture.
# HOW: The stage comes first. The state of the show says whether the units' scripts run: not at all, the enemies'
#      alone, or all of them with the messages of the effects. Then the camera is chosen and the lists of small
#      tasks have their turn.
# Entry: nothing. Exit: nothing.
.section .text.RunBattleScene, "ax", @progbits
.globl RunBattleScene
RunBattleScene:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal DrawBattleStage
     nop
    lui $v0, %hi(entranceFramesLeft)
    lbu $v0, %lo(entranceFramesLeft)($v0)
    nop
    beq $v0, $zero, .L800B8464
     addiu $v0, $v0, -0x1
    lui $at, %hi(entranceFramesLeft)
    sb $v0, %lo(entranceFramesLeft)($at)
.L800B8464:
    lui $v1, %hi(battleShowState)
    lbu $v1, %lo(battleShowState)($v1)
    nop
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L800B84B8
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0614)
    addiu $at, $at, %lo(D_800A0614)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B8498:
    jal RunEnemyActorScripts
     nop
    jal RunActorTasks
     nop
    jal QueueEnemyModels
     nop
    j .L800B84F8
     nop
.L800B84B8:
    jal RunPartyActorScripts
     nop
    jal RunEnemyActorScripts
     nop
    lui $a0, %hi(actionEffectWaiting)
    lbu $a0, %lo(actionEffectWaiting)($a0)
    jal StartWaitingActionEffect
     nop
    jal RunActorTasks
     nop
    jal CheckEffectThread
     nop
    jal QueueActorModels
     nop
    jal HandleEffectMessages
     nop
.L800B84F8:
    jal CheckEffectThread
     nop
    jal ActorScreenPlacesUpdate
     nop
    lui $v0, %hi(D_80163B56)
    lhu $v0, %lo(D_80163B56)($v0)
    nop
    lui $at, %hi(activeActorsCopy)
    sh $v0, %lo(activeActorsCopy)($at)
    jal CheckBattleEndPicture
     nop
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    lui $a0, %hi(camera_script_number)
    lh $a0, %lo(camera_script_number)($a0)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal RunCameraScripts
     nop
    lui $a0, %hi(camera_script_number)
    lh $a0, %lo(camera_script_number)($a0)
    jal ChooseBattleCamera
     nop
    jal ReturnActorsToIdle
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    jal RunDrawTasks
     nop
    jal RunEffectTasks
     nop
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(battleCameraMatrix)
    addiu $a1, $a1, %lo(battleCameraMatrix)
    lui $a2, %hi(camera_eye)
    addiu $a2, $a2, %lo(camera_eye)
    lui $a3, %hi(camera_target)
    addiu $a3, $a3, %lo(camera_target)
    jal BuildBattleCameraMatrix
     nop
    jal TintActorPalettes
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table battle 800A0614 D_800A0614
.section .rodata.D_800A0614, "a", @progbits
.globl D_800A0614
D_800A0614:
    .word .L800B84F8
    .word .L800B84F8
    .word .L800B8498
    .word .L800B84B8
    .word .L800B84B8
    .word .L800B84B8
    .word .L800B84F8

# @routine battle 800B85E0 CheckBattleEndPicture
# WHAT IT DOES: Changes the picture when the battle is over: the pose after a win, the way out, the music.
# HOW: Each of the four cases is done once; its mark is then 100. The camera takes one of its fixed numbers, -3 for
#      the pose and -1 for the others. After a win and after an escape the party shows its statuses as they are.
# Entry: nothing. Exit: nothing; the state of the show is 5 when a case came up.
.section .text.CheckBattleEndPicture, "ax", @progbits
.globl CheckBattleEndPicture
CheckBattleEndPicture:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(victoryShown)
    lbu $v1, %lo(victoryShown)($v1)
    ori $v0, $zero, 0x64
    beq $v1, $v0, .L800B86BC
     sw $ra, 0x10($sp)
    lui $v0, %hi(victoryPosePending)
    lhu $v0, %lo(victoryPosePending)($v0)
    nop
    beq $v0, $zero, .L800B86BC
     nop
    jal StartVictoryMusic
     nop
    ori $v0, $zero, 0x5
    lui $at, %hi(battleShowState)
    sb $v0, %lo(battleShowState)($at)
    jal CancelBattlePause
     nop
    lui $v1, %hi(animRecordPlace)
    lbu $v1, %lo(animRecordPlace)($v1)
    ori $v0, $zero, 0x64
    lui $at, %hi(victoryShown)
    sb $v0, %lo(victoryShown)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v1, $zero, -0x3
    lui $at, %hi(D_80163B9C)
    addiu $at, $at, %lo(D_80163B9C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartRecordCamera
     nop
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a0, $zero, $zero
    lui $v1, %hi(D_80151D1E)
    addiu $v1, $v1, %lo(D_80151D1E)
.L800B8678:
    lbu $v0, 0x0($v1)
    addiu $a1, $a1, 0x1
    ori $v0, $v0, 0x20
    sb $v0, 0x0($v1)
    lui $at, %hi(D_80163ABC)
    addiu $at, $at, %lo(D_80163ABC)
    addu $at, $at, $a2
    lw $v0, 0x0($at)
    addiu $a2, $a2, 0x10
    addiu $v1, $v1, 0xB9C
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800B8678
     addiu $a0, $a0, 0x74
.L800B86BC:
    lui $v1, %hi(defeatShown)
    lbu $v1, %lo(defeatShown)($v1)
    ori $v0, $zero, 0x64
    beq $v1, $v0, .L800B8734
     nop
    lui $v0, %hi(battleExitFlags)
    lhu $v0, %lo(battleExitFlags)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B8734
     ori $v0, $zero, 0x5
    lui $at, %hi(battleShowState)
    sb $v0, %lo(battleShowState)($at)
    jal CancelBattlePause
     nop
    lui $v1, %hi(animRecordPlace)
    lbu $v1, %lo(animRecordPlace)($v1)
    ori $v0, $zero, 0x64
    lui $at, %hi(defeatShown)
    sb $v0, %lo(defeatShown)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v1, $zero, -0x1
    lui $at, %hi(D_80163B9C)
    addiu $at, $at, %lo(D_80163B9C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartRecordCamera
     nop
.L800B8734:
    lui $v0, %hi(endMusicStarted)
    lbu $v0, %lo(endMusicStarted)($v0)
    nop
    bne $v0, $zero, .L800B8770
     nop
    lui $v0, %hi(battleEndMusicPending)
    lhu $v0, %lo(battleEndMusicPending)($v0)
    nop
    beq $v0, $zero, .L800B8770
     nop
    jal StartEndMusic
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(endMusicStarted)
    sb $v0, %lo(endMusicStarted)($at)
.L800B8770:
    lui $v1, %hi(escapeShown)
    lbu $v1, %lo(escapeShown)($v1)
    ori $v0, $zero, 0x64
    beq $v1, $v0, .L800B887C
     nop
    lui $v0, %hi(battleExitFlags)
    lhu $v0, %lo(battleExitFlags)($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800B887C
     addu $a1, $zero, $zero
    addu $a3, $zero, $zero
    lui $v1, %hi(D_80151D1E)
    addiu $v1, $v1, %lo(D_80151D1E)
    addu $a0, $zero, $zero
    addu $a2, $zero, $zero
.L800B87B0:
    lbu $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x1
    sb $v0, 0x0($v1)
    lui $at, %hi(D_80163AB5)
    addiu $at, $at, %lo(D_80163AB5)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addiu $a1, $a1, 0x1
    lui $at, %hi(D_80151CE2)
    addiu $at, $at, %lo(D_80151CE2)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lbu $v0, 0x0($v1)
    addiu $a2, $a2, 0xB9C
    ori $v0, $v0, 0x20
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0xB9C
    lui $at, %hi(D_80163ABC)
    addiu $at, $at, %lo(D_80163ABC)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    addiu $a0, $a0, 0x10
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $a3
    sw $v0, 0x0($at)
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800B87B0
     addiu $a3, $a3, 0x74
    ori $v0, $zero, 0x64
    lui $at, %hi(escapeShown)
    sb $v0, %lo(escapeShown)($at)
    ori $v0, $zero, 0x5
    lui $at, %hi(battleShowState)
    sb $v0, %lo(battleShowState)($at)
    jal CancelBattlePause
     nop
    lui $v1, %hi(animRecordPlace)
    lbu $v1, %lo(animRecordPlace)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v1, $zero, -0x1
    lui $at, %hi(D_80163B9C)
    addiu $at, $at, %lo(D_80163B9C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartRecordCamera
     nop
.L800B887C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
