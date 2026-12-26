# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800A460C RunWorldMapFrame
# WHAT IT DOES: Runs the world map from the moment it is entered until it is left.
# HOW: Chooses the map: the one in the save data, or by the place the player comes from under water, the
#      snowfield or the overworld. The file depends on the map and on how far the story is; the Cosmo area has
#      two files of its own. Everything is set up, the first sections of the map are loaded, and then each
#      frame moves the player, runs the scripts, loads and draws the ground, and draws the models, the sky and
#      the small map. The height the view follows goes softly after the player's. In the air and under water
#      the player is kept 200 above the ground. When the submarine dives or rises, the other map is
#      started in the same call. At the end the state is written to the save data.
# Entry: why the map is entered, the number of the place, where the battle's number goes, and the packed pictures or
#        NULL.
# Exit: the number of the picture buffer in use; the first three tell where to go next.
.section .text.RunWorldMapFrame, "ax", @progbits
.globl RunWorldMapFrame
RunWorldMapFrame:
    addiu $sp, $sp, -0x48
    sw $s2, 0x28($sp)
    addu $s2, $a0, $zero
    sw $s4, 0x30($sp)
    addu $s4, $a1, $zero
    sw $s7, 0x3C($sp)
    addu $s7, $a2, $zero
    sw $s6, 0x38($sp)
    ori $s6, $zero, 0x2
    sw $s5, 0x34($sp)
    ori $s5, $zero, 0x3
    sw $s3, 0x2C($sp)
    lui $s3, %hi(world_view_angle)
    addiu $s3, $s3, %lo(world_view_angle)
    sw $ra, 0x40($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    lui $at, %hi(world_progress)
    sw $zero, %lo(world_progress)($at)
    lui $at, %hi(world_packed_pictures)
    sw $a3, %lo(world_packed_pictures)($at)
    lui $at, %hi(world_progress)
    sw $zero, %lo(world_progress)($at)
.L800A4668:
    lw $v0, 0x0($s2)
    nop
    beq $v0, $zero, .L800A4688
     ori $v0, $zero, 0x6
    jal GetSavedWorldMapKind
     nop
    j .L800A46DC
     addu $v1, $v0, $zero
.L800A4688:
    lui $a1, %hi(world_progress)
    lw $a1, %lo(world_progress)($a1)
    nop
    beq $a1, $v0, .L800A46DC
     ori $v1, $zero, 0x2
    lw $a0, 0x0($s4)
    nop
    addiu $v0, $a0, -0x1E
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800A46DC
     ori $v0, $zero, 0x2A
    beq $a0, $v0, .L800A46DC
     ori $v0, $zero, 0x38
    beq $a0, $v0, .L800A46DC
     ori $v0, $zero, 0x7
    beq $a1, $v0, .L800A46DC
     addu $v1, $zero, $zero
    slti $v0, $a0, 0x3C
    xori $v0, $v0, 0x1
    subu $v0, $zero, $v0
    andi $v1, $v0, 0x3
.L800A46DC:
    lui $at, %hi(world_map_kind)
    sw $v1, %lo(world_map_kind)($at)
    jal GetWorldStoryStage
     nop
    lw $v1, 0x0($s2)
    nop
    bne $v1, $zero, .L800A4724
     addu $s0, $v0, $zero
    lw $v0, 0x0($s4)
    nop
    addiu $v0, $v0, -0x24
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L800A4724
     nop
    blez $s0, .L800A4750
     ori $a0, $zero, 0x9
    j .L800A4750
     ori $a0, $zero, 0xA
.L800A4724:
    lui $v0, %hi(world_map_kind)
    lw $v0, %lo(world_map_kind)($v0)
    nop
    beq $v0, $zero, .L800A4748
     addu $v0, $s0, $zero
    lui $v0, %hi(world_map_kind)
    lhu $v0, %lo(world_map_kind)($v0)
    nop
    addiu $v0, $v0, 0x9
.L800A4748:
    sll $v0, $v0, 16
    sra $a0, $v0, 16
.L800A4750:
    jal LoadWorldMapData
     nop
    jal EndWorldSounds
     nop
    addiu $v0, $s0, -0x3
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800A4784
     addu $a0, $zero, $zero
    ori $v0, $zero, 0x6
    beq $s0, $v0, .L800A4784
     ori $v0, $zero, 0x8
    bne $s0, $v0, .L800A4788
     nop
.L800A4784:
    ori $a0, $zero, 0x1
.L800A4788:
    jal SetHighwindUpgraded
     nop
    lui $at, %hi(world_view_mode)
    sw $zero, %lo(world_view_mode)($at)
    jal InitWorldRadar
     nop
    jal ResetWorldBlocks
     nop
    addu $a0, $s2, $zero
    lui $a2, %hi(world_map_kind)
    lw $a2, %lo(world_map_kind)($a2)
    addu $a1, $s4, $zero
    xori $a2, $a2, 0x3
    jal LoadWorldState
     sltu $a2, $zero, $a2
    lui $v0, %hi(world_map_kind)
    lw $v0, %lo(world_map_kind)($v0)
    nop
    bne $v0, $s6, .L800A47E0
     nop
    jal SetWorldViewMode
     ori $a0, $zero, 0x2
.L800A47E0:
    lui $at, %hi(world_view_roll)
    sw $zero, %lo(world_view_roll)($at)
    jal SetWorldFlightCamera
     nop
    jal ResetWorldPrims
     nop
    jal ResetWorldLoader
     nop
    jal ResetWorldPoints
     nop
    jal ResetWorldFadeLayers
     nop
    jal ResetChocoboPath
     nop
    jal ResetWorldEncounters
     nop
    jal SetWorldEncountersOn
     ori $a0, $zero, 0x1
    jal ResetWorldLoadWait
     nop
    lui $a0, %hi(world_message_file)
    addiu $a0, $a0, %lo(world_message_file)
    jal StartWorldMessages
     nop
    jal InitMidgarZolom
     nop
    jal SkyCloudsInit
     nop
    jal ResetWorldEffects
     nop
    jal ClearWorldEntityDrawKinds
     nop
    jal ResetWorldBoarding
     nop
    jal SetWorldMusicVolume
     ori $a0, $zero, 0x7F
    lui $a0, %hi(world_script_code)
    addiu $a0, $a0, %lo(world_script_code)
    jal StartWorldScripts
     nop
    jal CallWorldSystemScript
     addu $a0, $zero, $zero
    jal RunWorldScripts
     nop
    jal GetPlayerEntityModel
     nop
    bne $v0, $s5, .L800A48A4
     ori $v1, $zero, 0x7D0
    ori $v1, $zero, 0xFA0
.L800A48A4:
    lui $at, %hi(world_highest_place)
    sw $v1, %lo(world_highest_place)($at)
    lw $v0, 0x0($s2)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800A48E0
     nop
    lui $v0, %hi(world_progress)
    lw $v0, %lo(world_progress)($v0)
    nop
    addiu $v0, $v0, -0x6
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800A490C
     nop
.L800A48E0:
    jal BoardSavedVehicle
     nop
    lui $v0, %hi(world_progress)
    lw $v0, %lo(world_progress)($v0)
    nop
    addiu $v0, $v0, -0x6
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800A490C
     nop
    jal SetWorldStepOut
     ori $a0, $zero, 0xBB8
.L800A490C:
    lui $v0, %hi(world_map_kind)
    lw $v0, %lo(world_map_kind)($v0)
    nop
    bne $v0, $s6, .L800A4930
     nop
    jal SetPlayerEntityFreeHeight
     ori $a0, $zero, 0x1
    jal SetPlayerEntityHeight
     addiu $a0, $zero, -0xBB8
.L800A4930:
    jal LoadFirstWorldBlocks
     nop
    jal GetPartyLeaderModel
     nop
    sll $v0, $v0, 16
    jal GetWorldModel
     sra $a0, $v0, 16
    jal GetWorldMusic
     nop
    slti $v0, $v0, 0x6
    beq $v0, $zero, .L800A4968
     nop
    jal SetWorldMusicChangeOn
     ori $a0, $zero, 0x1
.L800A4968:
    jal GetWorldMusic
     nop
    beq $v0, $zero, .L800A4988
     nop
    jal RestartWorldMusic
     nop
    j .L800A4990
     nop
.L800A4988:
    jal PlayWorldMusic
     ori $a0, $zero, 0x1
.L800A4990:
    jal MoveWorldPlayer
     nop
    addiu $v0, $zero, -0xF
    lui $at, %hi(world_progress)
    sw $v0, %lo(world_progress)($at)
.L800A49A4:
    jal SetWorldScreenOffset
     nop
    lui $at, %hi(worldViewBlocked)
    sw $zero, %lo(worldViewBlocked)($at)
    jal StartWorldEntityFrame
     nop
    jal GetPlayerEntityPosition
     addiu $a0, $sp, 0x10
    lw $v1, 0x14($sp)
    lui $v0, %hi(worldViewHeight)
    lw $v0, %lo(worldViewHeight)($v0)
    nop
    subu $s0, $v1, $v0
    bgtz $s0, .L800A49E4
     nop
    subu $s0, $v0, $v1
.L800A49E4:
    lui $v0, %hi(world_camera_mode)
    lw $v0, %lo(world_camera_mode)($v0)
    nop
    beq $v0, $s6, .L800A4A74
     nop
    jal IsPlayerEntityMoving
     nop
    bne $v0, $zero, .L800A4A14
     nop
    slti $v0, $s0, 0xC9
    bne $v0, $zero, .L800A4A34
     nop
.L800A4A14:
    lui $v0, %hi(worldViewHeight)
    lw $v0, %lo(worldViewHeight)($v0)
    lw $a0, 0x14($sp)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    addu $v1, $v1, $a0
    j .L800A4A68
     sra $v0, $v1, 3
.L800A4A34:
    slti $v0, $s0, 0x33
    bne $v0, $zero, .L800A4A64
     nop
    lw $v0, 0x14($sp)
    lui $v1, %hi(worldViewHeight)
    lw $v1, %lo(worldViewHeight)($v1)
    nop
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800A4A68
     addiu $v0, $v1, 0x32
    j .L800A4A68
     addiu $v0, $v1, -0x32
.L800A4A64:
    lw $v0, 0x14($sp)
.L800A4A68:
    nop
    lui $at, %hi(worldViewHeight)
    sw $v0, %lo(worldViewHeight)($at)
.L800A4A74:
    jal MoveWorldPlayer
     nop
    jal UpdateWorldCameraMode
     nop
    jal GetPlayerEntityPosition
     addiu $a0, $sp, 0x10
    jal UpdateWorldPointLight
     addiu $a0, $sp, 0x10
    jal RunWorldScripts
     nop
    lh $a0, 0x0($s3)
    jal MakeWorldViewMatrix
     nop
    lh $a0, 0x0($s3)
    jal UpdateWorldBlocks
     ori $a1, $zero, 0x1
    jal CallTerrainScript
     nop
    jal LiftBlockedWorldView
     nop
    jal UpdateWorldMapState
     nop
    lui $v0, %hi(world_progress)
    lw $v0, %lo(world_progress)($v0)
    nop
    slti $v0, $v0, 0x9
    beq $v0, $zero, .L800A4AEC
     nop
    jal UpdateWorldMessages
     nop
.L800A4AEC:
    jal UpdateRopeBridges
     nop
    lui $v0, %hi(world_view_mode)
    lw $v0, %lo(world_view_mode)($v0)
    nop
    bne $v0, $s5, .L800A4B1C
     nop
    lui $v0, %hi(world_lift_direction)
    lw $v0, %lo(world_lift_direction)($v0)
    nop
    beq $v0, $zero, .L800A4B40
     nop
.L800A4B1C:
    lui $v0, %hi(world_map_kind)
    lw $v0, %lo(world_map_kind)($v0)
    nop
    bne $v0, $s6, .L800A4BDC
     nop
    jal IsWorldGroundFound
     nop
    beq $v0, $zero, .L800A4BDC
     nop
.L800A4B40:
    jal GetPlayerEntityPosition
     addiu $a0, $sp, 0x10
    jal GetPlayerGroundHeight
     nop
    addu $s1, $v0, $zero
    lw $v0, 0x14($sp)
    addiu $s0, $s1, 0xC8
    slt $v0, $s0, $v0
    lui $at, %hi(world_is_high)
    sw $v0, %lo(world_is_high)($at)
    bne $v0, $zero, .L800A4BDC
     nop
    lui $v0, %hi(world_lift_direction)
    lw $v0, %lo(world_lift_direction)($v0)
    nop
    bne $v0, $zero, .L800A4BDC
     nop
    jal IsPlayerModelInMask
     ori $a0, $zero, 0x2000
    beq $v0, $zero, .L800A4BA8
     addu $a0, $s0, $zero
    slti $v0, $a0, -0xBB7
    bne $v0, $zero, .L800A4BC4
     nop
    j .L800A4BC4
     addiu $a0, $zero, -0xBB8
.L800A4BA8:
    jal GetPlayerEntityModel
     nop
    beq $v0, $s5, .L800A4BC4
     addu $a0, $s0, $zero
    slti $v0, $s1, 0x7D0
    beq $v0, $zero, .L800A4BD4
     nop
.L800A4BC4:
    jal SetPlayerEntityHeight
     nop
    j .L800A4BDC
     nop
.L800A4BD4:
    jal RestorePlayerEntityPosition
     nop
.L800A4BDC:
    lh $a0, 0x0($s3)
    jal PlaceWorldSky
     nop
    lh $a0, 0x0($s3)
    jal DrawWorldClouds
     nop
    jal UpdateWorldLoadWait
     nop
    jal UpdateWorldFadeLayers
     nop
    lui $v0, %hi(world_progress)
    lw $v0, %lo(world_progress)($v0)
    nop
    slti $v0, $v0, 0x9
    beq $v0, $zero, .L800A4C3C
     nop
    lui $v0, %hi(world_map_kind)
    lw $v0, %lo(world_map_kind)($v0)
    nop
    beq $v0, $s5, .L800A4C3C
     nop
    lh $a0, 0x0($s3)
    jal DrawWorldRadar
     nop
.L800A4C3C:
    jal UpdateWorldBoarding
     addu $a0, $zero, $zero
    jal UpdateChocoboPath
     nop
    lui $a0, %hi(world_screen_distance)
    lw $a0, %lo(world_screen_distance)($a0)
    jal SetGeomScreen
     nop
    lui $v0, %hi(world_progress)
    lw $v0, %lo(world_progress)($v0)
    nop
    bltz $v0, .L800A4C78
     nop
    jal DrawWorldEntities
     nop
.L800A4C78:
    jal UpdateWorldEffects
     ori $s0, $zero, 0x1
    jal UpdateMidgarZolom
     nop
    jal UpdateWorldModelLoad
     nop
    lui $v0, %hi(world_progress)
    lw $v0, %lo(world_progress)($v0)
    nop
    bne $v0, $s0, .L800A4CAC
     nop
    jal UpdateWorldEncounters
     nop
.L800A4CAC:
    lui $v0, %hi(worldFrameStep)
    lw $v0, %lo(worldFrameStep)($v0)
    lui $a0, %hi(worldFrameStep)
    lhu $a0, %lo(worldFrameStep)($a0)
    bne $v0, $s0, .L800A4CC8
     nop
    addiu $a0, $a0, -0x1
.L800A4CC8:
    sll $a0, $a0, 16
    jal EndWorldPicture
     sra $a0, $a0, 16
    jal PadReadBoth
     nop
    andi $v0, $v0, 0x90F
    ori $v1, $zero, 0x90F
    bne $v0, $v1, .L800A4CF4
     nop
    jal LeaveWorldForEnding
     nop
.L800A4CF4:
    lui $v0, %hi(world_progress)
    lw $v0, %lo(world_progress)($v0)
    nop
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L800A49A4
     nop
    jal CallWorldSystemScript
     ori $a0, $zero, 0x1
.L800A4D14:
    jal AreWorldScriptsRunning
     nop
    beq $v0, $zero, .L800A4D34
     nop
    jal RunWorldScripts
     nop
    j .L800A4D14
     nop
.L800A4D34:
    jal FinishWorldBlockLoad
     nop
    addu $a0, $s2, $zero
    addu $a1, $s4, $zero
    jal EndWorldMap
     addu $a2, $s7, $zero
    lw $v1, 0x0($s2)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A4D6C
     nop
    jal ClaimWorldLoader
     ori $a0, $zero, 0x3
    jal RefreshWorldPartyStats
     nop
.L800A4D6C:
    jal EndWorldSounds
     nop
.L800A4D74:
    jal DrawSync
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L800A4D74
     nop
    jal DrawingStop
     nop
    lui $v0, %hi(world_progress)
    lw $v0, %lo(world_progress)($v0)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L800A4668
     nop
    jal GetWorldBufferIndex
     nop
    lw $ra, 0x40($sp)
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
