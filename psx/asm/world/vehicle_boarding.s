# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800BB8B0 ResetWorldBoarding
# WHAT IT DOES: Clears what the player is getting on or off.
# HOW: The list of models that wait below is empty, and no step is under way.
# Entry: nothing. Exit: nothing.
.section .text.ResetWorldBoarding, "ax", @progbits
.globl ResetWorldBoarding
ResetWorldBoarding:
    lui $v0, %hi(rider_models)
    addiu $v0, $v0, %lo(rider_models)
    lui $at, %hi(dismount_step)
    sw $zero, %lo(dismount_step)($at)
    lui $at, %hi(boarding_wait)
    sw $zero, %lo(boarding_wait)($at)
    lui $at, %hi(rider_models_end)
    sw $v0, %lo(rider_models_end)($at)
    lui $at, %hi(take_off_allowed)
    sw $zero, %lo(take_off_allowed)($at)
    lui $at, %hi(dismount_button_frames)
    sw $zero, %lo(dismount_button_frames)($at)
    jr $ra
     nop

# @routine world 800BB8E8 StepOffVehicle
# WHAT IT DOES: Moves the player off the thing he got off, or out of a place he may not be in.
# HOW: Puts him back to his last place and moves him the way he looks: models 5 and 13 by the given step, or by 100 in the
#      air and 800 on the ground; all others by 300 to the side.
# Entry: the step, 0 for the usual one. Exit: nothing.
.section .text.StepOffVehicle, "ax", @progbits
.globl StepOffVehicle
StepOffVehicle:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    sw $ra, 0x1C($sp)
    jal RestorePlayerEntityPosition
     addu $s0, $a0, $zero
    jal SelectPlayerEntity
     nop
    sh $zero, 0x12($sp)
    jal GetPlayerEntityModel
     sh $zero, 0x10($sp)
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x5
    beq $v1, $v0, .L800BB928
     ori $v0, $zero, 0xD
    bne $v1, $v0, .L800BB960
     ori $v0, $zero, 0x12C
.L800BB928:
    beq $s0, $zero, .L800BB938
     nop
    j .L800BB950
     sh $s0, 0x14($sp)
.L800BB938:
    jal HasPlayerEntityFreeHeight
     nop
    beq $v0, $zero, .L800BB94C
     ori $v1, $zero, 0x320
    ori $v1, $zero, 0x64
.L800BB94C:
    sh $v1, 0x14($sp)
.L800BB950:
    jal GetPlayerEntityFacing
     nop
    j .L800BB970
     addiu $a0, $sp, 0x10
.L800BB960:
    jal GetPlayerEntityFacing
     sh $v0, 0x14($sp)
    addiu $a0, $sp, 0x10
    addiu $v0, $v0, 0x400
.L800BB970:
    sll $v0, $v0, 16
    jal RotateWorldOffset
     sra $a1, $v0, 16
    lh $a0, 0x10($sp)
    lh $a1, 0x14($sp)
    jal MoveActiveEntity
     nop
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800BB9A0 PushBoardedModel
# WHAT IT DOES: Keeps the model the player had before he got on something.
# HOW: Puts it at the end of a list of eight. A full list stays as it is.
# Entry: the model's number. Exit: nothing.
.section .text.PushBoardedModel, "ax", @progbits
.globl PushBoardedModel
PushBoardedModel:
    lui $v1, %hi(rider_models_end)
    lw $v1, %lo(rider_models_end)($v1)
    lui $v0, %hi(rider_models_end)
    addiu $v0, $v0, %lo(rider_models_end)
    sltu $v0, $v1, $v0
    beq $v0, $zero, .L800BB9C8
     addiu $v0, $v1, 0x1
    lui $at, %hi(rider_models_end)
    sw $v0, %lo(rider_models_end)($at)
    sb $a0, 0x0($v1)
.L800BB9C8:
    jr $ra
     nop

# @routine world 800BB9D0 PopBoardedModel
# WHAT IT DOES: Takes back the model the player had before.
# HOW: The last of the list.
# Entry: nothing. Exit: its number, 0 for an empty list.
.section .text.PopBoardedModel, "ax", @progbits
.globl PopBoardedModel
PopBoardedModel:
    lui $v1, %hi(rider_models_end)
    lw $v1, %lo(rider_models_end)($v1)
    lui $v0, %hi(rider_models)
    addiu $v0, $v0, %lo(rider_models)
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800BBA00
     addiu $v0, $v1, -0x1
    lui $at, %hi(rider_models_end)
    sw $v0, %lo(rider_models_end)($at)
    lbu $v0, -0x1($v1)
    j .L800BBA04
     nop
.L800BBA00:
    addu $v0, $zero, $zero
.L800BBA04:
    jr $ra
     nop

# @routine world 800BBA0C GetBoardedModel
# WHAT IT DOES: Gives the model the player had before, and leaves it in the list.
# HOW: The last of the list.
# Entry: nothing. Exit: its number, 0 for an empty list.
.section .text.GetBoardedModel, "ax", @progbits
.globl GetBoardedModel
GetBoardedModel:
    lui $v1, %hi(rider_models_end)
    lw $v1, %lo(rider_models_end)($v1)
    lui $v0, %hi(rider_models)
    addiu $v0, $v0, %lo(rider_models)
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800BBA2C
     addu $a0, $zero, $zero
    lbu $a0, -0x1($v1)
.L800BBA2C:
    jr $ra
     addu $v0, $a0, $zero

# @routine world 800BBA34 SetFirstBoardedModel
# WHAT IT DOES: Changes the first model that waits below: the one on foot.
# HOW: Writes the first byte of the list.
# Entry: the model's number. Exit: nothing.
.section .text.SetFirstBoardedModel, "ax", @progbits
.globl SetFirstBoardedModel
SetFirstBoardedModel:
    lui $at, %hi(rider_models)
    sb $a0, %lo(rider_models)($at)
    jr $ra
     nop

# @routine world 800BBA44 IsPlayerRiding
# WHAT IT DOES: Says whether the player is on something.
# HOW: Then the list is not empty.
# Entry: nothing. Exit: 1 or 0.
.section .text.IsPlayerRiding, "ax", @progbits
.globl IsPlayerRiding
IsPlayerRiding:
    lui $v1, %hi(rider_models_end)
    lw $v1, %lo(rider_models_end)($v1)
    lui $v0, %hi(rider_models)
    addiu $v0, $v0, %lo(rider_models)
    jr $ra
     sltu $v0, $v0, $v1

# @routine world 800BBA5C BoardActiveEntity
# WHAT IT DOES: Has the player get on the entity he stands at.
# HOW: Model 5 with leave to dive only goes down. Otherwise the old model goes to the list, and the view moves over. A chocobo
#      carries the old entity with it; for a vehicle it is removed. The large airship also takes off and changes the
#      music, model 6 starts its sound.
# Entry: nothing. Exit: nothing.
.section .text.BoardActiveEntity, "ax", @progbits
.globl BoardActiveEntity
BoardActiveEntity:
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    jal GetPlayerEntityModel
     sw $s0, 0x20($sp)
    ori $v1, $zero, 0x5
    bne $v0, $v1, .L800BBAA4
     nop
    lui $v0, %hi(take_off_allowed)
    lw $v0, %lo(take_off_allowed)($v0)
    nop
    beq $v0, $zero, .L800BBAA4
     nop
    jal SetPlayerEntityFreeHeight
     ori $a0, $zero, 0x1
    jal SetWorldLiftDirection
     ori $a0, $zero, 0x1
    j .L800BBB9C
     nop
.L800BBAA4:
    jal CanPlayerBoardActiveEntity
     nop
    beq $v0, $zero, .L800BBB9C
     nop
    jal GetActiveEntityPosition
     addiu $a0, $sp, 0x10
    jal GetActiveEntityModel
     ori $s0, $zero, 0x3
    bne $v0, $s0, .L800BBAD0
     ori $a1, $zero, 0x1
    addiu $a1, $zero, -0x1
.L800BBAD0:
    jal MoveWorldViewCentre
     addiu $a0, $sp, 0x10
    jal GetPlayerEntityModel
     nop
    jal PushBoardedModel
     andi $a0, $v0, 0xFF
    jal IsActiveEntityChocobo
     nop
    beq $v0, $zero, .L800BBB14
     nop
    jal PutPlayerIntoActiveEntity
     nop
    ori $a0, $zero, 0x2
.L800BBB04:
    jal PlayWorldMusic
     nop
    j .L800BBB9C
     nop
.L800BBB14:
    jal RemovePlayerEntityRider
     nop
    jal RemovePlayerEntity
     nop
    jal MakeActiveEntityPlayer
     nop
    jal GetPlayerEntityModel
     nop
    addu $v1, $v0, $zero
    beq $v1, $s0, .L800BBB50
     ori $v0, $zero, 0x6
    beq $v1, $v0, .L800BBB94
     nop
    j .L800BBB9C
     nop
.L800BBB50:
    jal SetPlayerEntityFreeHeight
     ori $a0, $zero, 0x1
    jal SetWorldLiftDirection
     ori $a0, $zero, 0x1
    jal StartHighwindBoardEffect
     nop
    jal GetWorldMusic
     nop
    slti $v0, $v0, 0x6
    beq $v0, $zero, .L800BBB9C
     nop
    jal IsWorldThemeHeldBack
     nop
    beq $v0, $zero, .L800BBB04
     ori $a0, $zero, 0x3
    j .L800BBB04
     ori $a0, $zero, 0x1
.L800BBB94:
    jal SetWorldVehicleSound
     ori $a0, $zero, 0x1EC
.L800BBB9C:
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine world 800BBBB0 CanPlayerDismountHere
# WHAT IT DOES: Says whether the player may get off on the ground below.
# HOW: Each kind of vehicle has a set of bits for the kinds of ground: chocobos and model 6 many, model 5 the ground 4 to 6,
#      the large airship only ground 0. Model 13 may anywhere.
# Entry: nothing. Exit: 1 or 0.
.section .text.CanPlayerDismountHere, "ax", @progbits
.globl CanPlayerDismountHere
CanPlayerDismountHere:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    jal GetPlayerTerrain
     sw $s0, 0x10($sp)
    jal IsPlayerOnChocobo
     addu $s0, $v0, $zero
    beq $v0, $zero, .L800BBBD8
     lui $v0, 0x221B
    j .L800BBC30
     ori $v0, $v0, 0xF03
.L800BBBD8:
    jal GetPlayerEntityModel
     nop
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x5
    beq $v1, $v0, .L800BBC30
     ori $v0, $zero, 0x70
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L800BBC0C
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800BBC38
     sltiu $v0, $s0, 0x1
    j .L800BBC38
     addu $v0, $zero, $zero
.L800BBC0C:
    ori $v0, $zero, 0x6
    beq $v1, $v0, .L800BBC2C
     lui $v0, 0x221B
    ori $v0, $zero, 0xD
    beq $v1, $v0, .L800BBC38
     ori $v0, $zero, 0x1
    j .L800BBC38
     addu $v0, $zero, $zero
.L800BBC2C:
    ori $v0, $v0, 0xF83
.L800BBC30:
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
.L800BBC38:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800BBC4C TryWorldDismount
# WHAT IT DOES: Starts getting off what the player rides.
# HOW: Only where CanPlayerDismountHere allows it. The airship, and model 5 in the air, first land; with all others the player's
#      control is taken. On ground 27 script 9 of the map starts, allowed or not.
# Entry: nothing. Exit: dismount_step is 1.
.section .text.TryWorldDismount, "ax", @progbits
.globl TryWorldDismount
TryWorldDismount:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    jal GetPlayerEntityModel
     sw $s0, 0x10($sp)
    lui $v1, %hi(dismount_step)
    lw $v1, %lo(dismount_step)($v1)
    nop
    bne $v1, $zero, .L800BBCF8
     addu $s0, $v0, $zero
    jal CanPlayerDismountHere
     nop
    beq $v0, $zero, .L800BBCDC
     ori $v0, $zero, 0x3
    beq $s0, $v0, .L800BBCA0
     ori $v0, $zero, 0x5
    bne $s0, $v0, .L800BBCB0
     addu $a0, $zero, $zero
    jal HasPlayerEntityFreeHeight
     nop
    beq $v0, $zero, .L800BBCB0
     addu $a0, $zero, $zero
.L800BBCA0:
    jal SetWorldLiftDirection
     addiu $a0, $zero, -0x1
    j .L800BBCBC
     ori $v0, $zero, 0x1
.L800BBCB0:
    jal SetWorldPlayerControl
     ori $a1, $zero, 0x2
    ori $v0, $zero, 0x1
.L800BBCBC:
    lui $at, %hi(dismount_step)
    sw $v0, %lo(dismount_step)($at)
    addiu $v0, $s0, -0x3
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800BBCDC
     nop
    jal ClosePlayerEntity
     ori $a0, $zero, 0x1
.L800BBCDC:
    jal GetPlayerTerrain
     nop
    ori $v1, $zero, 0x1B
    bne $v0, $v1, .L800BBCF8
     nop
    jal CallWorldSystemScript
     ori $a0, $zero, 0x9
.L800BBCF8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800BBD0C RequestWorldDismount
# WHAT IT DOES: Asks for the player to get off what he rides.
# HOW: Sets the first step.
# Entry: nothing. Exit: nothing.
.section .text.RequestWorldDismount, "ax", @progbits
.globl RequestWorldDismount
RequestWorldDismount:
    ori $v0, $zero, 0x1
    lui $at, %hi(dismount_step)
    sw $v0, %lo(dismount_step)($at)
    jr $ra
     nop

# @routine world 800BBD20 UpdateWorldBoarding
# WHAT IT DOES: Does the steps of getting on and off vehicles and chocobos.
# HOW: Gets on when asked to. Starts to get off when the button was held for less than 15 frames and let go. In the
#      second step the player has moved when there was room for him: then he stands beside the thing as the model that
#      waited below, with its own music, and the thing stays behind; a chocobo is left to run. When he has not moved, he stays
#      on, and the airship takes off again.
# Entry: 1 when the player wants to get on. Exit: nothing.
.section .text.UpdateWorldBoarding, "ax", @progbits
.globl UpdateWorldBoarding
UpdateWorldBoarding:
    addiu $sp, $sp, -0x48
    sw $s0, 0x30($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    jal GetPlayerEntityModel
     sw $s1, 0x34($sp)
    xori $v0, $v0, 0x3
    lui $v1, %hi(boarding_wait)
    lw $v1, %lo(boarding_wait)($v1)
    nop
    beq $v1, $zero, .L800BBD70
     sltiu $s2, $v0, 0x1
    addiu $v0, $v1, -0x1
    lui $at, %hi(boarding_wait)
    sw $v0, %lo(boarding_wait)($at)
    j .L800BC188
     nop
.L800BBD70:
    jal GetWorldLiftDirection
     nop
    bne $v0, $zero, .L800BC188
     nop
    jal GetWorldMapKind
     nop
    ori $v1, $zero, 0x3
    beq $v0, $v1, .L800BC188
     nop
    jal PadReadInOwnOrder
     nop
    lui $v1, %hi(dismount_step)
    lw $v1, %lo(dismount_step)($v1)
    nop
    bne $v1, $zero, .L800BBDCC
     addu $s4, $v0, $zero
    ori $v0, $zero, 0x1
    bne $s0, $v0, .L800BBDCC
     nop
    jal BoardActiveEntity
     nop
    j .L800BC158
     andi $v0, $s4, 0x40
.L800BBDCC:
    jal HasWorldPlayerControl
     nop
    beq $v0, $zero, .L800BBE48
     nop
    jal IsPlayerOnChocobo
     nop
    bne $v0, $zero, .L800BBDF0
     andi $v0, $s4, 0xF040
    andi $v0, $s4, 0x40
.L800BBDF0:
    bne $v0, $zero, .L800BBE48
     nop
    lui $v0, %hi(dismount_button_frames)
    lw $v0, %lo(dismount_button_frames)($v0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0xE
    beq $v0, $zero, .L800BBE48
     nop
    jal IsPlayerModelInMask
     ori $a0, $zero, 0x2000
    beq $v0, $zero, .L800BBE38
     nop
    jal GetPlayerTerrain
     nop
    ori $v1, $zero, 0x12
    bne $v0, $v1, .L800BBE48
     nop
.L800BBE38:
    jal TryWorldDismount
     nop
    j .L800BC158
     andi $v0, $s4, 0x40
.L800BBE48:
    lui $v1, %hi(dismount_step)
    lw $v1, %lo(dismount_step)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800BBE6C
     ori $v0, $zero, 0x2
    lui $at, %hi(dismount_step)
    sw $v0, %lo(dismount_step)($at)
    j .L800BC158
     andi $v0, $s4, 0x40
.L800BBE6C:
    bne $v1, $v0, .L800BC158
     andi $v0, $s4, 0x40
    lui $at, %hi(dismount_step)
    sw $zero, %lo(dismount_step)($at)
    jal SelectPlayerEntity
     nop
    jal GetActiveEntityModel
     nop
    addiu $a0, $sp, 0x10
    jal GetActiveEntityPosition
     addu $s1, $v0, $zero
    jal GetActiveEntityLastPosition
     addiu $a0, $sp, 0x20
    ori $a0, $zero, 0x1
    jal SetWorldPlayerControl
     ori $a1, $zero, 0x2
    lw $v1, 0x10($sp)
    lw $v0, 0x20($sp)
    nop
    bne $v1, $v0, .L800BBED4
     nop
    lw $v1, 0x18($sp)
    lw $v0, 0x28($sp)
    nop
    beq $v1, $v0, .L800BC0F0
     nop
.L800BBED4:
    jal DelayEncountersShortly
     nop
    beq $s2, $zero, .L800BBEF4
     nop
    jal SetPlayerEntityFreeHeight
     addu $a0, $zero, $zero
    jal ClosePlayerEntity
     addu $a0, $zero, $zero
.L800BBEF4:
    jal RestoreActiveEntityPosition
     nop
    jal SetWorldViewRoll
     addu $a0, $zero, $zero
    ori $v0, $zero, 0x5
    bne $s1, $v0, .L800BBF30
     ori $s3, $zero, 0x4
    jal HasPlayerEntityFreeHeight
     nop
    beq $v0, $zero, .L800BBF30
     nop
    jal SetPlayerEntityFreeHeight
     addu $a0, $zero, $zero
    j .L800BC158
     andi $v0, $s4, 0x40
.L800BBF30:
    bne $s1, $s3, .L800BBF44
     addu $a0, $s1, $zero
    jal ClosePlayerEntity
     addu $a0, $zero, $zero
    addu $a0, $s1, $zero
.L800BBF44:
    jal CallEntityScript
     ori $a1, $zero, 0x5
    bne $s1, $s3, .L800BBF5C
     nop
    jal ClosePlayerEntity
     ori $a0, $zero, 0x1
.L800BBF5C:
    jal IsActiveEntityChocobo
     nop
    beq $v0, $zero, .L800BC014
     addiu $a0, $sp, 0x20
    jal GetAngleToWorldPoint
     addiu $a1, $sp, 0x10
    addiu $v0, $v0, -0x400
    sll $v0, $v0, 16
    sra $s0, $v0, 16
    jal SetActiveEntityDirection
     addu $a0, $s0, $zero
    jal PopBoardedModel
     slti $s2, $s1, 0x29
    jal ReleaseActiveEntityRider
     nop
    beq $s2, $zero, .L800BBFA8
     nop
    jal MakeActiveEntityPlayer
     nop
.L800BBFA8:
    jal SetActiveEntityAnimation
     ori $a0, $zero, 0x2
    jal SetActiveEntityDirection
     addu $a0, $s0, $zero
    jal PlayWorldMusic
     ori $a0, $zero, 0x1
    addu $a0, $zero, $zero
    jal SetWorldPlayerControl
     ori $a1, $zero, 0x6
    bne $s1, $s3, .L800BBFE4
     nop
    jal RequestChocoboPath
     nop
    j .L800BC004
     nop
.L800BBFE4:
    bne $s2, $zero, .L800BC004
     nop
    jal GetPartyLeaderModel
     nop
    jal SelectEntityByModel
     addu $a0, $v0, $zero
    jal MakeActiveEntityPlayer
     nop
.L800BC004:
    jal SetScriptReturnPlace
     addiu $a0, $sp, 0x10
    j .L800BC158
     andi $v0, $s4, 0x40
.L800BC014:
    jal AddWorldEntity
     nop
    jal PopBoardedModel
     nop
    andi $s0, $v0, 0xFF
    jal IsChocoboModel
     addu $a0, $s0, $zero
    beq $v0, $zero, .L800BC070
     nop
    jal GetBoardedModel
     nop
    jal SetActiveEntityModel
     andi $a0, $v0, 0xFF
    jal MakeActiveEntityPlayer
     nop
    jal AddWorldEntity
     nop
    jal SetActiveEntityModel
     addu $a0, $s0, $zero
    jal PutPlayerIntoActiveEntity
     nop
    j .L800BC090
     nop
.L800BC070:
    jal SetActiveEntityModel
     addu $a0, $s0, $zero
    jal MakeActiveEntityPlayer
     nop
    beq $s2, $zero, .L800BC090
     nop
    jal RestoreWorldRadarMode
     nop
.L800BC090:
    jal PlacePlayerEntityAtRest
     addiu $a0, $sp, 0x10
    jal IsPlayerOnChocobo
     nop
    beq $v0, $zero, .L800BC0AC
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x2
.L800BC0AC:
    jal PlayWorldMusic
     nop
    ori $v0, $zero, 0x6
    bne $s1, $v0, .L800BC0C8
     ori $v0, $zero, 0x5
    j .L800BC0D4
     addiu $a0, $zero, -0x1EC
.L800BC0C8:
    bne $s1, $v0, .L800BC0E0
     addiu $a0, $sp, 0x10
    addiu $a0, $zero, -0x1ED
.L800BC0D4:
    jal SetWorldVehicleSound
     nop
    addiu $a0, $sp, 0x10
.L800BC0E0:
    jal MoveWorldViewCentre
     ori $a1, $zero, 0x1
    j .L800BC158
     andi $v0, $s4, 0x40
.L800BC0F0:
    jal GetPlayerEntityModel
     nop
    ori $v1, $zero, 0x3
    beq $v0, $v1, .L800BC118
     nop
    jal GetPlayerEntityModel
     nop
    ori $v1, $zero, 0x4
    bne $v0, $v1, .L800BC120
     nop
.L800BC118:
    jal ClosePlayerEntity
     addu $a0, $zero, $zero
.L800BC120:
    bne $s2, $zero, .L800BC14C
     nop
    jal GetPlayerEntityModel
     nop
    ori $v1, $zero, 0x5
    bne $v0, $v1, .L800BC158
     andi $v0, $s4, 0x40
    jal HasPlayerEntityFreeHeight
     nop
    beq $v0, $zero, .L800BC158
     andi $v0, $s4, 0x40
.L800BC14C:
    jal SetWorldLiftDirection
     ori $a0, $zero, 0x1
    andi $v0, $s4, 0x40
.L800BC158:
    beq $v0, $zero, .L800BC180
     nop
    lui $v0, %hi(dismount_button_frames)
    lw $v0, %lo(dismount_button_frames)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(dismount_button_frames)
    sw $v0, %lo(dismount_button_frames)($at)
    j .L800BC188
     nop
.L800BC180:
    lui $at, %hi(dismount_button_frames)
    sw $zero, %lo(dismount_button_frames)($at)
.L800BC188:
    lw $ra, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine world 800BC1AC GetWorldDismountStep
# WHAT IT DOES: Gives the step reached in getting off.
# HOW: Reads dismount_step.
# Entry: nothing. Exit: 0 none, 1 or 2.
.section .text.GetWorldDismountStep, "ax", @progbits
.globl GetWorldDismountStep
GetWorldDismountStep:
    lui $v0, %hi(dismount_step)
    lw $v0, %lo(dismount_step)($v0)
    jr $ra
     nop

# @routine world 800BC1BC AllowTinyBroncoFlight
# WHAT IT DOES: Sets whether model 5 changes between ground and air when the player asks to get on.
# HOW: Keeps the switch.
# Entry: 1 or 0. Exit: nothing.
.section .text.AllowTinyBroncoFlight, "ax", @progbits
.globl AllowTinyBroncoFlight
AllowTinyBroncoFlight:
    lui $at, %hi(take_off_allowed)
    sw $a0, %lo(take_off_allowed)($at)
    jr $ra
     nop
