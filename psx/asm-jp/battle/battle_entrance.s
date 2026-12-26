# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B30E4 RunBattleEntrance
# WHAT IT DOES: Shows the entrance of a battle, from the dark screen to the actors standing in place.
# HOW: Sets the stage up and draws two pictures behind the closed screen. Then a state number leads through the
#      loading of the enemies, their fading in, the loading of the party and its fading in. Every step draws one
#      picture, so the screen moves while the disc is read.
# Entry: nothing. Exit: nothing; the state is 4, the battle can begin. The battle's loop takes its address.
.section .text.RunBattleEntrance, "ax", @progbits
.globl RunBattleEntrance
RunBattleEntrance:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(battle_frames)
    addiu $v0, $v0, %lo(battle_frames)
    lui $at, %hi(battle_frame)
    sw $v0, %lo(battle_frame)($at)
    ori $v0, $zero, 0x200
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(drawBufferStart)
    sw $zero, %lo(drawBufferStart)($at)
    lui $at, %hi(battle_frame_side)
    sw $zero, %lo(battle_frame_side)($at)
    lui $at, %hi(battleViewDistance)
    sh $v0, %lo(battleViewDistance)($at)
    jal LoadStageAndCameras
     nop
    jal SetupStageMatrices
     nop
    jal VSync
     addu $a0, $zero, $zero
    jal SetDispMask
     addu $a0, $zero, $zero
    lui $at, %hi(battleMenuBackBlue)
    sb $zero, %lo(battleMenuBackBlue)($at)
    lui $at, %hi(battleMenuBackGreen)
    sb $zero, %lo(battleMenuBackGreen)($at)
    lui $at, %hi(battleMenuBackRed)
    sb $zero, %lo(battleMenuBackRed)($at)
    jal SetBattleMenuBackground
     nop
    jal ResetBattleShow
     nop
    jal StartRecordCamera
     nop
    lui $a0, %hi(CloseScreenBandsTask)
    addiu $a0, $a0, %lo(CloseScreenBandsTask)
    jal StartDrawTask
     nop
    jal DrawBattleShowFrame
     nop
    jal DrawBattleShowFrame
     nop
.L800B3190:
    lui $v0, %hi(blank_picture)
    lhu $v0, %lo(blank_picture)($v0)
    nop
    bne $v0, $zero, .L800B3190
     nop
    jal OpenBattleMenuAtStart
     ori $s1, $zero, 0x3
    jal SetDispMask
     ori $a0, $zero, 0x1
    lui $s0, %hi(D_80151D1E)
    addiu $s0, $s0, %lo(D_80151D1E)
.L800B31BC:
    lui $v1, %hi(battleShowState)
    lbu $v1, %lo(battleShowState)($v1)
    nop
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L800B338C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A05BC)
    addiu $at, $at, %lo(D_800A05BC)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B31F0:
    ori $v0, $zero, 0x3D
    lui $at, %hi(entranceFramesLeft)
    sb $v0, %lo(entranceFramesLeft)($at)
    jal LoadEnemyModels
     nop
    jal DrawBattleShowFrame
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(battleShowState)
    sb $v0, %lo(battleShowState)($at)
    j .L800B31BC
     nop
.L800B3220:
    jal DrawBattleShowFrame
     nop
    lui $v1, %hi(formationShown)
    lbu $v1, %lo(formationShown)($v1)
    lui $v0, %hi(battleModelsReady)
    lbu $v0, %lo(battleModelsReady)($v0)
    nop
    bne $v1, $v0, .L800B31BC
     nop
    lui $v0, %hi(effectLoadRunning)
    lbu $v0, %lo(effectLoadRunning)($v0)
    nop
    bne $v0, $zero, .L800B31BC
     nop
    jal StartLoadingPartyModels
     nop
    jal PlaceEnemyActorsAtStart
     nop
    ori $v0, $zero, 0x6
    lui $at, %hi(battleShowState)
    sb $v0, %lo(battleShowState)($at)
    j .L800B31BC
     nop
.L800B327C:
    jal DrawBattleShowFrame
     nop
    jal PrepareEnemyActors
     nop
    lui $a1, %hi(picture_enemy_count)
    addiu $a1, $a1, %lo(picture_enemy_count)
    lbu $v0, 0x0($a1)
    ori $a0, $zero, 0x4
    addiu $v0, $v0, 0x4
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800B32E0
     ori $v0, $zero, 0x2
    lui $v1, %hi(D_80154B8E)
    addiu $v1, $v1, %lo(D_80154B8E)
.L800B32B4:
    lbu $v0, 0x0($v1)
    addiu $a0, $a0, 0x1
    ori $v0, $v0, 0x4
    sb $v0, 0x0($v1)
    lbu $v0, 0x0($a1)
    nop
    addiu $v0, $v0, 0x4
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800B32B4
     addiu $v1, $v1, 0xB9C
    ori $v0, $zero, 0x2
.L800B32E0:
    lui $at, %hi(battleShowState)
    sb $v0, %lo(battleShowState)($at)
    j .L800B31BC
     nop
.L800B32F0:
    jal DrawBattleShowFrame
     nop
    lui $v0, %hi(battleModelsReady)
    lbu $v0, %lo(battleModelsReady)($v0)
    nop
    bne $v0, $s1, .L800B31BC
     nop
    lui $v0, %hi(effectLoadRunning)
    lbu $v0, %lo(effectLoadRunning)($v0)
    nop
    bne $v0, $zero, .L800B31BC
     nop
    jal PreparePartyActors
     nop
    lbu $v0, 0x0($s0)
    lui $at, %hi(battleShowState)
    sb $s1, %lo(battleShowState)($at)
    lbu $v1, 0x1738($s0)
    ori $v0, $v0, 0x4
    sb $v0, 0x0($s0)
    lbu $v0, 0xB9C($s0)
    ori $v1, $v1, 0x4
    sb $v1, 0x1738($s0)
    ori $v0, $v0, 0x4
    j .L800B31BC
     sb $v0, 0xB9C($s0)
.L800B3358:
    jal DrawBattleShowFrame
     nop
    lui $v0, %hi(entranceFramesLeft)
    lbu $v0, %lo(entranceFramesLeft)($v0)
    nop
    bne $v0, $zero, .L800B31BC
     ori $v0, $zero, 0x4
    lui $at, %hi(battleShowState)
    sb $v0, %lo(battleShowState)($at)
    jal LoadGuestPalettes
     nop
    j .L800B31BC
     nop
.L800B338C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table battle 800A05BC D_800A05BC
.section .rodata.D_800A05BC, "a", @progbits
.globl D_800A05BC
D_800A05BC:
    .word .L800B31F0
    .word .L800B3220
    .word .L800B32F0
    .word .L800B3358
    .word .L800B338C
    .word .L800B338C
    .word .L800B327C

# @routine battle 800B33A4 RunNextBattleEntrance
# WHAT IT DOES: Brings the enemies of the next battle in when battles follow each other without a break.
# HOW: Takes the old enemies away and reads the new formation. It then waits until no enemy is still at work, puts
#      the enemies back to their places and leads through the loading and the fading in like the first entrance.
# Entry: nothing. Exit: nothing; the state is 4, the battle can begin. The battle's loop takes its address.
.section .text.RunNextBattleEntrance, "ax", @progbits
.globl RunNextBattleEntrance
RunNextBattleEntrance:
    addiu $sp, $sp, -0x30
    ori $v0, $zero, 0x5
    sw $s0, 0x18($sp)
    ori $s0, $zero, 0x4
    lui $v1, %hi(D_80154B75)
    addiu $v1, $v1, %lo(D_80154B75)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    lui $at, %hi(battleShowState)
    sb $v0, %lo(battleShowState)($at)
.L800B33D4:
    lbu $v0, 0x0($v1)
    addiu $s0, $s0, 0x1
    ori $v0, $v0, 0x40
    andi $v0, $v0, 0x7F
    sb $v0, 0x0($v1)
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800B33D4
     addiu $v1, $v1, 0xB9C
    jal CancelBattlePause
     nop
    jal ReadBattleFormation
     nop
    lui $v1, %hi(animRecordPlace)
    lbu $v1, %lo(animRecordPlace)($v1)
    ori $v0, $zero, 0x54
    lui $at, %hi(openingMovement)
    sb $v0, %lo(openingMovement)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v1, $zero, -0x2
    lui $at, %hi(D_80163B9C)
    addiu $at, $at, %lo(D_80163B9C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartRecordCamera
     nop
    ori $v0, $zero, 0x1
    sw $v0, 0x10($sp)
    lw $v0, 0x10($sp)
    lui $at, %hi(victoryShown)
    sb $zero, %lo(victoryShown)($at)
    lui $at, %hi(escapeShown)
    sb $zero, %lo(escapeShown)($at)
    lui $at, %hi(defeatShown)
    sb $zero, %lo(defeatShown)($at)
    beq $v0, $zero, .L800B3510
     ori $s0, $zero, 0x4
    lui $s0, %hi(first_enemy_look_flags)
    addiu $s0, $s0, %lo(first_enemy_look_flags)
.L800B3474:
    lhu $v1, 0x0($s0)
    ori $v0, $zero, 0x1
    sw $v0, 0x10($sp)
    andi $v1, $v1, 0x20
    bne $v1, $zero, .L800B34F4
     nop
    lhu $v0, 0x74($s0)
    nop
    andi $v0, $v0, 0x20
    bne $v0, $zero, .L800B34F4
     nop
    lhu $v0, 0xE8($s0)
    nop
    andi $v0, $v0, 0x20
    bne $v0, $zero, .L800B34F4
     nop
    lhu $v0, 0x15C($s0)
    nop
    andi $v0, $v0, 0x20
    bne $v0, $zero, .L800B34F4
     nop
    lhu $v0, 0x1D0($s0)
    nop
    andi $v0, $v0, 0x20
    bne $v0, $zero, .L800B34F4
     nop
    lhu $v0, 0x244($s0)
    nop
    andi $v0, $v0, 0x20
    bne $v0, $zero, .L800B34F4
     nop
    sw $zero, 0x10($sp)
.L800B34F4:
    jal DrawBattleShowFrame
     nop
    lw $v0, 0x10($sp)
    nop
    bne $v0, $zero, .L800B3474
     nop
    ori $s0, $zero, 0x4
.L800B3510:
    jal ResetActorPlace
     andi $a0, $s0, 0xFF
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800B3510
     ori $v0, $zero, 0x7
    lui $at, %hi(battleShowState)
    sb $v0, %lo(battleShowState)($at)
    ori $s3, $zero, 0x8
    ori $s2, $zero, 0x9
    ori $s1, $zero, 0xA
.L800B353C:
    lui $v1, %hi(battleShowState)
    lbu $v1, %lo(battleShowState)($v1)
    nop
    beq $v1, $s3, .L800B35A8
     slti $v0, $v1, 0x9
    beq $v0, $zero, .L800B3568
     ori $v0, $zero, 0x7
    beq $v1, $v0, .L800B3580
     ori $v0, $zero, 0x1E
    j .L800B3694
     nop
.L800B3568:
    beq $v1, $s2, .L800B35F8
     nop
    beq $v1, $s1, .L800B3668
     nop
    j .L800B3694
     nop
.L800B3580:
    lui $at, %hi(entranceFramesLeft)
    sb $v0, %lo(entranceFramesLeft)($at)
    jal LoadEnemyModels
     nop
    jal DrawBattleShowFrame
     nop
    lui $at, %hi(battleShowState)
    sb $s3, %lo(battleShowState)($at)
    j .L800B353C
     nop
.L800B35A8:
    jal DrawBattleShowFrame
     nop
    lui $v1, %hi(formationShown)
    lbu $v1, %lo(formationShown)($v1)
    lui $v0, %hi(battleModelsReady)
    lbu $v0, %lo(battleModelsReady)($v0)
    nop
    bne $v1, $v0, .L800B353C
     nop
    lui $v0, %hi(effectLoadRunning)
    lbu $v0, %lo(effectLoadRunning)($v0)
    nop
    bne $v0, $zero, .L800B353C
     nop
    jal PlaceEnemyActorsAtStart
     nop
    lui $at, %hi(battleShowState)
    sb $s2, %lo(battleShowState)($at)
    j .L800B353C
     nop
.L800B35F8:
    jal DrawBattleShowFrame
     ori $s0, $zero, 0x4
    jal PrepareEnemyActors
     nop
    lui $a0, %hi(picture_enemy_count)
    addiu $a0, $a0, %lo(picture_enemy_count)
    lbu $v0, 0x0($a0)
    nop
    addiu $v0, $v0, 0x4
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800B3658
     nop
    lui $v1, %hi(D_80154B8E)
    addiu $v1, $v1, %lo(D_80154B8E)
.L800B3630:
    lbu $v0, 0x0($v1)
    addiu $s0, $s0, 0x1
    ori $v0, $v0, 0x4
    sb $v0, 0x0($v1)
    lbu $v0, 0x0($a0)
    nop
    addiu $v0, $v0, 0x4
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800B3630
     addiu $v1, $v1, 0xB9C
.L800B3658:
    lui $at, %hi(battleShowState)
    sb $s1, %lo(battleShowState)($at)
    j .L800B353C
     nop
.L800B3668:
    jal DrawBattleShowFrame
     nop
    lui $v0, %hi(entranceFramesLeft)
    lbu $v0, %lo(entranceFramesLeft)($v0)
    nop
    bne $v0, $zero, .L800B353C
     ori $v0, $zero, 0x4
    lui $at, %hi(battleShowState)
    sb $v0, %lo(battleShowState)($at)
    j .L800B353C
     nop
.L800B3694:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800B36B4 StaggerEnemyScripts
# WHAT IT DOES: Lets the enemies begin their idle movement at different points, so they do not move in step.
# HOW: Runs the script of each enemy after the first a few steps ahead, four more for each. A formation can turn
#      this off.
# Entry: nothing. Exit: nothing.
.section .text.StaggerEnemyScripts, "ax", @progbits
.globl StaggerEnemyScripts
StaggerEnemyScripts:
    lui $v0, %hi(D_80163A20)
    lhu $v0, %lo(D_80163A20)($v0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800B3778
     sw $s0, 0x18($sp)
    lui $v0, %hi(picture_enemy_count)
    lbu $v0, %lo(picture_enemy_count)($v0)
    ori $s1, $zero, 0x5
    addiu $v0, $v0, 0x4
    slt $v0, $s1, $v0
    beq $v0, $zero, .L800B3778
     ori $s2, $zero, 0x4
    lui $s5, %hi(loadedModels)
    addiu $s5, $s5, %lo(loadedModels)
    ori $s4, $zero, 0xC
.L800B370C:
    blez $s2, .L800B3758
     addu $s0, $zero, $zero
    addu $s3, $s4, $zero
.L800B3718:
    lui $at, %hi(picture_enemies)
    addiu $at, $at, %lo(picture_enemies)
    addu $at, $at, $s3
    lh $v0, 0x0($at)
    addiu $s0, $s0, 0x1
    sll $v0, $v0, 2
    addu $v0, $v0, $s5
    lw $a3, 0x0($v0)
    addu $a0, $s1, $zero
    lw $a1, 0x8($a3)
    addiu $a2, $a3, 0xC
    jal RunActorScript
     addiu $a1, $a1, 0x68
    slt $v0, $s0, $s2
    bne $v0, $zero, .L800B3718
     nop
.L800B3758:
    addiu $s2, $s2, 0x4
    lui $v0, %hi(picture_enemy_count)
    lbu $v0, %lo(picture_enemy_count)($v0)
    addiu $s1, $s1, 0x1
    addiu $v0, $v0, 0x4
    slt $v0, $s1, $v0
    bne $v0, $zero, .L800B370C
     addiu $s4, $s4, 0xC
.L800B3778:
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine battle 800B37A0 SetBattleMenuBackground
# WHAT IT DOES: Hands the size of the picture and its background colour to the battle menu.
# HOW: Passes the values on.
# Entry: nothing. Exit: nothing.
.section .text.SetBattleMenuBackground, "ax", @progbits
.globl SetBattleMenuBackground
SetBattleMenuBackground:
    addiu $sp, $sp, -0x20
    ori $a0, $zero, 0x140
    lui $v0, %hi(battleMenuBackGreen)
    lbu $v0, %lo(battleMenuBackGreen)($v0)
    lui $v1, %hi(battleMenuBackBlue)
    lbu $v1, %lo(battleMenuBackBlue)($v1)
    lui $a2, %hi(battleViewDistance)
    lh $a2, %lo(battleViewDistance)($a2)
    lui $a3, %hi(battleMenuBackRed)
    lbu $a3, %lo(battleMenuBackRed)($a3)
    ori $a1, $zero, 0xF0
    sw $ra, 0x18($sp)
    sw $v0, 0x10($sp)
    jal SetBattleMenuScreen
     sw $v1, 0x14($sp)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800B37EC OpenBattleMenuAtStart
# WHAT IT DOES: Starts the battle menu and closes the change of screens.
# HOW: The menu moves at a rate of four.
# Entry: nothing. Exit: nothing; the change of screens stands at step 2.
.section .text.OpenBattleMenuAtStart, "ax", @progbits
.globl OpenBattleMenuAtStart
OpenBattleMenuAtStart:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x4
    sw $ra, 0x10($sp)
    lui $at, %hi(battleMenuRate)
    sb $v0, %lo(battleMenuRate)($at)
    jal SetBattleMenuRate
     ori $a0, $zero, 0x4
    jal InitBattleMenu
     nop
    addiu $a0, $zero, -0x1
    addiu $a1, $zero, -0x1
    jal OpenBattleWindow
     addu $a2, $zero, $zero
    ori $v0, $zero, 0x2
    lui $at, %hi(blank_picture)
    sh $v0, %lo(blank_picture)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B383C LoadStageAndCameras
# WHAT IT DOES: Loads the camera scripts of the formation and the stage of the battle.
# HOW: The formation has to be read first, because it chooses the scripts. The pictures of the stage go to the video
#      memory, then the rest of the stage is unpacked.
# Entry: nothing. Exit: nothing.
.section .text.LoadStageAndCameras, "ax", @progbits
.globl LoadStageAndCameras
LoadStageAndCameras:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal ReadBattleFormation
     nop
    lui $a2, 0x801A
    lui $v0, %hi(shownFormation)
    lbu $v0, %lo(shownFormation)($v0)
    lui $v1, %hi(cameraScriptFiles)
    addiu $v1, $v1, %lo(cameraScriptFiles)
    sll $v0, $v0, 3
    addu $a0, $v0, $v1
    addu $v1, $v1, $v0
    lw $a0, 0x0($a0)
    lw $a1, 0x4($v1)
    jal DiscReadPackedWait
     addu $a3, $zero, $zero
    lui $a2, 0x801B
    lui $v0, %hi(battleSetup)
    lhu $v0, %lo(battleSetup)($v0)
    lui $v1, %hi(stageFiles)
    addiu $v1, $v1, %lo(stageFiles)
    sll $v0, $v0, 3
    addu $a0, $v0, $v1
    addu $v1, $v1, $v0
    lw $a0, 0x0($a0)
    lw $a1, 0x4($v1)
    jal DiscReadPackedWait
     addu $a3, $zero, $zero
    jal StagePictureLoad
     nop
    lui $a0, %hi(stageFile)
    addiu $a0, $a0, %lo(stageFile)
    lui $a1, 0x801B
    jal MemoryCopyFast
     ori $a2, $zero, 0x8D04
    jal DrawSync
     addu $a0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
