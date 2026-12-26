# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800B714C GetWorldStoryStage
# WHAT IT DOES: Turns the story's progress into the number of a stage of the world map.
# HOW: 0 below 1000; 1 to 4 below 1580, by a bit of the saved variables and whether the progress is 1620 or more, which
#      cannot be there; 5 to 8 from 1580 on, by another bit and that same limit.
# Entry: nothing. Exit: 0 to 8.
.section .text.GetWorldStoryStage, "ax", @progbits
.globl GetWorldStoryStage
GetWorldStoryStage:
    lui $v1, %hi(savedVars)
    lhu $v1, %lo(savedVars)($v1)
    nop
    sltiu $v0, $v1, 0x3E8
    bne $v0, $zero, .L800B71C8
     addu $v0, $zero, $zero
    sltiu $v0, $v1, 0x62C
    beq $v0, $zero, .L800B719C
     nop
    lui $v0, %hi(partyFieldFlags)
    lbu $v0, %lo(partyFieldFlags)($v0)
    nop
    andi $a0, $v0, 0x1
    sltiu $v0, $v1, 0x654
    bne $v0, $zero, .L800B7194
     ori $v0, $a0, 0x2
    j .L800B71C8
     addiu $v0, $v0, 0x1
.L800B7194:
    j .L800B71C8
     addiu $v0, $a0, 0x1
.L800B719C:
    sltiu $v1, $v1, 0x654
    lui $v0, %hi(D_8009CC5E)
    lbu $v0, %lo(D_8009CC5E)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800B71C4
     xori $v1, $v1, 0x1
    ori $v0, $v1, 0x2
    j .L800B71C8
     addiu $v0, $v0, 0x5
.L800B71C4:
    addiu $v0, $v1, 0x5
.L800B71C8:
    jr $ra
     nop

# @routine world 800B71D0 IsWorldThemeHeldBack
# WHAT IT DOES: Says whether the story's progress is from 1000 to 1199.
# HOW: Compares.
# Entry: nothing. Exit: 1 or 0.
.section .text.IsWorldThemeHeldBack, "ax", @progbits
.globl IsWorldThemeHeldBack
IsWorldThemeHeldBack:
    lui $v0, %hi(savedVars)
    lhu $v0, %lo(savedVars)($v0)
    nop
    addiu $v0, $v0, -0x3E8
    jr $ra
     sltiu $v0, $v0, 0xC8

# @routine world 800B71E8 GetSavedWorldMapKind
# WHAT IT DOES: Gives the kind of map from the saved state.
# HOW: Reads the saved byte.
# Entry: nothing. Exit: 0 the overworld, 2 under water, 3 the snowfield.
.section .text.GetSavedWorldMapKind, "ax", @progbits
.globl GetSavedWorldMapKind
GetSavedWorldMapKind:
    lui $v0, %hi(D_8009CCD6)
    lbu $v0, %lo(D_8009CCD6)($v0)
    jr $ra
     nop

# @routine world 800B71F8 LoadWorldState
# WHAT IT DOES: Puts entities, view and options back from the saved state.
# HOW: Error 2 when the last 128 bytes do not add up to 0. The view's angle is only taken after a battle, after reason
#      2, or at the first start. The three entities of the snowfield come back only after a battle and are
#      forgotten otherwise.
# Entry: where the reason stands why the map was left, and its number, each may be NULL; whether the menu locks are taken
#        away and the snowfield is left alone. Exit: nothing.
.section .text.LoadWorldState, "ax", @progbits
.globl LoadWorldState
LoadWorldState:
    addiu $sp, $sp, -0x38
    sw $s1, 0x24($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x28($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x2C($sp)
    addu $s3, $a2, $zero
    addu $v1, $zero, $zero
    sw $s0, 0x20($sp)
    ori $s0, $zero, 0x380
    sw $ra, 0x30($sp)
.L800B7224:
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    addiu $s0, $s0, 0x1
    addu $v1, $v1, $v0
    slti $v0, $s0, 0x400
    bne $v0, $zero, .L800B7224
     andi $v0, $v1, 0xFF
    beq $v0, $zero, .L800B7258
     nop
    jal ReportWorldError
     ori $a0, $zero, 0x2
.L800B7258:
    beq $s1, $zero, .L800B7278
     nop
    lw $v0, 0x0($s1)
    nop
    lui $at, %hi(world_exit_kind)
    sw $v0, %lo(world_exit_kind)($at)
    j .L800B7280
     nop
.L800B7278:
    lui $at, %hi(world_exit_kind)
    sw $zero, %lo(world_exit_kind)($at)
.L800B7280:
    beq $s2, $zero, .L800B72A0
     nop
    lw $v0, 0x0($s2)
    nop
    lui $at, %hi(world_exit_number)
    sw $v0, %lo(world_exit_number)($at)
    j .L800B72A8
     nop
.L800B72A0:
    lui $at, %hi(world_exit_number)
    sw $zero, %lo(world_exit_number)($at)
.L800B72A8:
    lui $v0, %hi(D_8009CCD0)
    lhu $v0, %lo(D_8009CCD0)($v0)
    nop
    srl $v0, $v0, 12
    andi $v0, $v0, 0x3
    sltiu $a0, $v0, 0x3
    subu $a0, $zero, $a0
    jal SetWorldViewMode
     and $a0, $v0, $a0
    lui $v1, %hi(world_exit_kind)
    lw $v1, %lo(world_exit_kind)($v1)
    nop
    bne $v1, $zero, .L800B72F4
     addiu $v0, $v1, -0x1
    lui $v0, %hi(world_exit_number)
    lw $v0, %lo(world_exit_number)($v0)
    nop
    beq $v0, $zero, .L800B7300
     addiu $v0, $v1, -0x1
.L800B72F4:
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800B7310
     nop
.L800B7300:
    lui $a0, %hi(D_8009CCD0)
    lhu $a0, %lo(D_8009CCD0)($a0)
    jal SetWorldViewAngle
     andi $a0, $a0, 0xFFF
.L800B7310:
    lui $s1, %hi(D_8009CCD0)
    addiu $s1, $s1, %lo(D_8009CCD0)
    lhu $a0, 0x0($s1)
    jal SetWorldRadarMode
     srl $a0, $a0, 14
    addiu $a0, $s1, -0x2EF
    addiu $a1, $s1, -0xAA4
    jal MatchFieldParty
     addu $a2, $zero, $zero
    lui $a0, %hi(play_seconds)
    lw $a0, %lo(play_seconds)($a0)
    jal SeedWorldRandom
     nop
    lui $a0, %hi(D_8009CCCC)
    lw $a0, %lo(D_8009CCCC)($a0)
    jal SetRopeBridges
     nop
    lui $a0, %hi(D_8009CC8E)
    lhu $a0, %lo(D_8009CC8E)($a0)
    jal SetWorldBridgeHold
     nop
    jal ResetWorldEntities
     addiu $a0, $s1, -0x40
    beq $s3, $zero, .L800B7394
     nop
    lui $v0, %hi(D_8009C8F6)
    lhu $v0, %lo(D_8009C8F6)($v0)
    nop
    andi $v0, $v0, 0xFCFF
    lui $at, %hi(D_8009C8F6)
    sh $v0, %lo(D_8009C8F6)($at)
    j .L800B7428
     nop
.L800B7394:
    lui $a0, %hi(D_8009CCD3)
    lbu $a0, %lo(D_8009CCD3)($a0)
    jal ResetSnowfield
     nop
    lui $v1, %hi(world_exit_kind)
    lw $v1, %lo(world_exit_kind)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800B7414
     ori $s0, $zero, 0x2
    addu $s0, $zero, $zero
    addiu $s1, $s1, -0x10
.L800B73C0:
    lw $v0, 0x0($s1)
    nop
    beq $v0, $zero, .L800B73FC
     nop
    jal AddWorldEntity
     nop
    jal SetActiveEntityModel
     addiu $a0, $s0, 0x15
    lhu $v0, 0x0($s1)
    sw $zero, 0x14($sp)
    sw $v0, 0x10($sp)
    lhu $v0, 0x2($s1)
    addiu $a0, $sp, 0x10
    jal PlaceActiveEntity
     sw $v0, 0x18($sp)
.L800B73FC:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800B73C0
     addiu $s1, $s1, 0x4
    j .L800B7428
     nop
.L800B7414:
    addiu $v0, $s1, -0x8
.L800B7418:
    sw $zero, 0x0($v0)
    addiu $s0, $s0, -0x1
    bgez $s0, .L800B7418
     addiu $v0, $v0, -0x4
.L800B7428:
    jal StopWorldCountdown
     nop
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine world 800B7450 SaveWorldState
# WHAT IT DOES: Writes entities, view and options into the saved state.
# HOW: The angle is only kept in the first way of looking or on the snowfield. A player in the airship who got in from
#      a chocobo is saved as model 43. The last byte makes the sum of the last 128 bytes 0.
# Entry: nothing. Exit: nothing.
.section .text.SaveWorldState, "ax", @progbits
.globl SaveWorldState
SaveWorldState:
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    jal GetWorldViewMode
     sw $s0, 0x20($sp)
    bne $v0, $zero, .L800B7488
     nop
    jal GetWorldMapKind
     nop
    ori $v1, $zero, 0x3
    beq $v0, $v1, .L800B7488
     nop
    jal SetWorldViewAngle
     addu $a0, $zero, $zero
.L800B7488:
    jal GetWorldViewAngle
     nop
    jal GetWorldViewMode
     addu $s0, $v0, $zero
    jal GetWorldRadarMode
     addu $s1, $v0, $zero
    andi $s0, $s0, 0xFFF
    sll $s1, $s1, 12
    andi $s1, $s1, 0x3000
    or $s0, $s0, $s1
    sll $v0, $v0, 14
    or $s0, $s0, $v0
    lui $at, %hi(D_8009CCD0)
    sh $s0, %lo(D_8009CCD0)($at)
    jal GetPlayerEntityModel
     nop
    lui $at, %hi(D_8009CCD5)
    sb $v0, %lo(D_8009CCD5)($at)
    lui $v1, %hi(D_8009CCD5)
    lbu $v1, %lo(D_8009CCD5)($v1)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800B7504
     nop
    jal GetBoardedModel
     nop
    jal IsChocoboModel
     andi $a0, $v0, 0xFF
    beq $v0, $zero, .L800B7504
     ori $v0, $zero, 0x2B
    lui $at, %hi(D_8009CCD5)
    sb $v0, %lo(D_8009CCD5)($at)
.L800B7504:
    jal SaveWorldEntityPlaces
     nop
    jal GetWorldMapKind
     nop
    lui $s1, %hi(D_8009CCD6)
    addiu $s1, $s1, %lo(D_8009CCD6)
    jal GetRopeBridges
     sb $v0, 0x0($s1)
    lui $at, %hi(D_8009CCCC)
    sw $v0, %lo(D_8009CCCC)($at)
    jal GetWorldBridgeHold
     nop
    lui $at, %hi(D_8009CC8E)
    sh $v0, %lo(D_8009CC8E)($at)
    lbu $v1, 0x0($s1)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800B75A8
     addu $v1, $zero, $zero
    jal GetSnowMarker
     addu $s0, $zero, $zero
    lui $at, %hi(D_8009CCD3)
    sb $v0, %lo(D_8009CCD3)($at)
    addiu $s1, $s1, -0x16
.L800B7560:
    jal SelectEntityByModel
     addiu $a0, $s0, 0x15
    beq $v0, $zero, .L800B7590
     nop
    jal GetActiveEntityPosition
     addiu $a0, $sp, 0x10
    lw $v0, 0x18($sp)
    lhu $v1, 0x10($sp)
    sll $v0, $v0, 16
    or $v1, $v1, $v0
    j .L800B7594
     sw $v1, 0x0($s1)
.L800B7590:
    sw $zero, 0x0($s1)
.L800B7594:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800B7560
     addiu $s1, $s1, 0x4
    addu $v1, $zero, $zero
.L800B75A8:
    ori $s0, $zero, 0x380
.L800B75AC:
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    addiu $s0, $s0, 0x1
    addu $v1, $v1, $v0
    slti $v0, $s0, 0x3FF
    bne $v0, $zero, .L800B75AC
     subu $v0, $zero, $v1
    lui $at, %hi(D_8009CCD7)
    sb $v0, %lo(D_8009CCD7)($at)
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine world 800B75F0 EndWorldMap
# WHAT IT DOES: Gives the reason why the map ends and saves its state.
# HOW: Writes the reason, its number and the battle where the caller wants them. Bit 29 of the battle says that a
#      countdown was started on the map. Two of the menu's locks are set.
# Entry: where the three go, each may be NULL. Exit: nothing.
.section .text.EndWorldMap, "ax", @progbits
.globl EndWorldMap
EndWorldMap:
    addiu $sp, $sp, -0x18
    beq $a0, $zero, .L800B760C
     sw $ra, 0x10($sp)
    lui $v0, %hi(world_exit_kind)
    lw $v0, %lo(world_exit_kind)($v0)
    nop
    sw $v0, 0x0($a0)
.L800B760C:
    beq $a1, $zero, .L800B7624
     nop
    lui $v0, %hi(world_exit_number)
    lw $v0, %lo(world_exit_number)($v0)
    nop
    sw $v0, 0x0($a1)
.L800B7624:
    beq $a2, $zero, .L800B764C
     nop
    lui $v0, %hi(world_countdown_started)
    lw $v0, %lo(world_countdown_started)($v0)
    lui $v1, %hi(world_exit_battle)
    lw $v1, %lo(world_exit_battle)($v1)
    beq $v0, $zero, .L800B7648
     lui $v0, 0x2000
    or $v1, $v1, $v0
.L800B7648:
    sw $v1, 0x0($a2)
.L800B764C:
    lui $v1, %hi(D_8009C8F6)
    addiu $v1, $v1, %lo(D_8009C8F6)
    lhu $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x300
    jal SaveWorldState
     sh $v0, 0x0($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B7678 BoardSavedVehicle
# WHAT IT DOES: Puts the player on the vehicle he was saved on.
# HOW: Finds the entity and boards it. Model 43 stands for a chocobo in the airship: he boards the chocobo, 19, and then
#      the airship, 3. The walking angle is taken from the vehicle.
# Entry: nothing. Exit: nothing.
.section .text.BoardSavedVehicle, "ax", @progbits
.globl BoardSavedVehicle
BoardSavedVehicle:
    lui $a0, %hi(D_8009CCD5)
    lbu $a0, %lo(D_8009CCD5)($a0)
    addiu $sp, $sp, -0x18
    sltiu $v0, $a0, 0x3
    bne $v0, $zero, .L800B76D4
     sw $ra, 0x10($sp)
    sltiu $v0, $a0, 0x2B
    bne $v0, $zero, .L800B76B0
     nop
    jal SelectEntityByModel
     ori $a0, $zero, 0x13
    jal BoardActiveEntity
     nop
    ori $a0, $zero, 0x3
.L800B76B0:
    jal SelectEntityByModel
     nop
    jal BoardActiveEntity
     nop
    jal GetActiveEntityFacing
     nop
    sll $v0, $v0, 16
    jal SetWorldWalkAngle
     sra $a0, $v0, 16
.L800B76D4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B76E4 SetWorldFieldEntry
# WHAT IT DOES: Ends the map with a place in a field, by its entry number.
# HOW: The table has two rows for each entry; bit 0 of the number chooses. The row goes to the request the field reads.
# Entry: the entry number times 256, with bit 0. Exit: reason 0 and the number.
.section .text.SetWorldFieldEntry, "ax", @progbits
.globl SetWorldFieldEntry
SetWorldFieldEntry:
    sra $v0, $a0, 8
    addiu $v0, $v0, -0x1
    sll $v0, $v0, 1
    andi $v0, $v0, 0x1FE
    andi $v1, $a0, 0x1
    or $v0, $v0, $v1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(worldFieldEntries)
    addiu $v0, $v0, %lo(worldFieldEntries)
    addu $v1, $v1, $v0
    lhu $v0, 0x6($v1)
    nop
    lui $at, %hi(D_8009A246)
    sh $v0, %lo(D_8009A246)($at)
    lhu $v0, 0x0($v1)
    nop
    lui $at, %hi(D_8009A248)
    sh $v0, %lo(D_8009A248)($at)
    lhu $v0, 0x2($v1)
    nop
    lui $at, %hi(D_8009A24A)
    sh $v0, %lo(D_8009A24A)($at)
    lhu $v0, 0x4($v1)
    lui $at, %hi(world_exit_kind)
    sw $zero, %lo(world_exit_kind)($at)
    lui $at, %hi(world_exit_number)
    sw $a0, %lo(world_exit_number)($at)
    lui $at, %hi(D_8009A266)
    sh $v0, %lo(D_8009A266)($at)
    lbu $v0, 0x8($v1)
    nop
    lui $at, %hi(D_8009A268)
    sh $v0, %lo(D_8009A268)($at)
    jr $ra
     nop

# @routine world 800B7778 SetWorldBattle
# WHAT IT DOES: Sets the battle the world map ends with.
# HOW: Keeps the battle and reason 1. A battle against Yuffie also sets entry 33, where its field follows.
# Entry: the battle's number; bit 30 marks the one against Yuffie. Exit: nothing.
.section .text.SetWorldBattle, "ax", @progbits
.globl SetWorldBattle
SetWorldBattle:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $v0, 0x4000
    and $v0, $s0, $v0
    beq $v0, $zero, .L800B779C
     sw $ra, 0x14($sp)
    jal SetWorldFieldEntry
     ori $a0, $zero, 0x2100
.L800B779C:
    ori $v0, $zero, 0x1
    lui $at, %hi(world_exit_kind)
    sw $v0, %lo(world_exit_kind)($at)
    lui $at, %hi(world_exit_battle)
    sw $s0, %lo(world_exit_battle)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B77C4 StartWorldCountdown
# WHAT IT DOES: Starts the countdown.
# HOW: Writes its time into the saved game and marks it as started, there and for EndWorldMap.
# Entry: the time in seconds. Exit: nothing.
.section .text.StartWorldCountdown, "ax", @progbits
.globl StartWorldCountdown
StartWorldCountdown:
    lui $v0, %hi(countdownTime)
    addiu $v0, $v0, %lo(countdownTime)
    sw $a0, 0x0($v0)
    ori $v0, $zero, 0x1
    lui $at, %hi(world_countdown_started)
    sw $v0, %lo(world_countdown_started)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8009C937)
    sb $v0, %lo(D_8009C937)($at)
    jr $ra
     nop

# @routine world 800B77F0 StopWorldCountdown
# WHAT IT DOES: Ends the countdown.
# HOW: Clears both marks.
# Entry: nothing. Exit: nothing.
.section .text.StopWorldCountdown, "ax", @progbits
.globl StopWorldCountdown
StopWorldCountdown:
    lui $at, %hi(world_countdown_started)
    sw $zero, %lo(world_countdown_started)($at)
    lui $at, %hi(D_8009C937)
    sb $zero, %lo(D_8009C937)($at)
    jr $ra
     nop

# @routine world 800B7808 SetWorldExitKindTwo
# WHAT IT DOES: Sets the reason why the map ends to 2.
# HOW: Clears its number and the battle.
# Entry: nothing. Exit: nothing.
.section .text.SetWorldExitKindTwo, "ax", @progbits
.globl SetWorldExitKindTwo
SetWorldExitKindTwo:
    ori $v0, $zero, 0x2
    lui $at, %hi(world_exit_kind)
    sw $v0, %lo(world_exit_kind)($at)
    lui $at, %hi(world_exit_number)
    sw $zero, %lo(world_exit_number)($at)
    lui $at, %hi(world_exit_battle)
    sw $zero, %lo(world_exit_battle)($at)
    jr $ra
     nop

# @routine world 800B782C GetWorldExitKind
# WHAT IT DOES: Gives the reason why the map ends or was left.
# HOW: Reads world_exit_kind.
# Entry: nothing. Exit: 0 a field, 1 a battle, or 2.
.section .text.GetWorldExitKind, "ax", @progbits
.globl GetWorldExitKind
GetWorldExitKind:
    lui $v0, %hi(world_exit_kind)
    lw $v0, %lo(world_exit_kind)($v0)
    jr $ra
     nop

# @routine world 800B783C GetWorldExitPlace
# WHAT IT DOES: Gives the number that goes with the reason.
# HOW: Reads world_exit_number.
# Entry: nothing. Exit: the number.
.section .text.GetWorldExitPlace, "ax", @progbits
.globl GetWorldExitPlace
GetWorldExitPlace:
    lui $v0, %hi(world_exit_number)
    lw $v0, %lo(world_exit_number)($v0)
    jr $ra
     nop

# @routine world 800B784C MatchFieldParty
# WHAT IT DOES: Brings the field's party up to that of the menu.
# HOW: Makes a set of bits of each. Who has gone leaves his place empty, 255; who has come takes the first empty one.
#      Those who stay keep their places.
# Entry: the field's three places, the menu's three, whether the scripts are told what changed. Exit: nothing.
.section .text.MatchFieldParty, "ax", @progbits
.globl MatchFieldParty
MatchFieldParty:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    ori $a3, $zero, 0x1
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lbu $a0, 0x0($s0)
    lbu $v1, 0x1($s0)
    lbu $v0, 0x2($s0)
    sllv $a0, $a3, $a0
    sllv $v1, $a3, $v1
    or $a0, $a0, $v1
    sllv $v0, $a3, $v0
    or $s2, $a0, $v0
    lbu $v1, 0x0($a1)
    lbu $v0, 0x1($a1)
    lbu $a0, 0x2($a1)
    sllv $v1, $a3, $v1
    sllv $v0, $a3, $v0
    or $v1, $v1, $v0
    sllv $a3, $a3, $a0
    beq $a2, $zero, .L800B78B8
     or $s1, $v1, $a3
    addu $a0, $s2, $zero
    jal NotePartyChangeModels
     addu $a1, $s1, $zero
.L800B78B8:
    nor $v0, $zero, $s1
    and $a2, $s2, $v0
    ori $a3, $zero, 0x1
    ori $a1, $zero, 0xFF
    addu $v1, $s0, $zero
    addiu $a0, $s0, 0x3
.L800B78D0:
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $a3, $v0
    and $v0, $a2, $v0
    beq $v0, $zero, .L800B78EC
     nop
    sb $a1, 0x0($v1)
.L800B78EC:
    addiu $v1, $v1, 0x1
    sltu $v0, $v1, $a0
    bne $v0, $zero, .L800B78D0
     nor $v0, $zero, $s2
    and $a2, $v0, $s1
    addu $a0, $zero, $zero
    beq $a2, $zero, .L800B796C
     addu $a3, $zero, $zero
    ori $t0, $zero, 0xFF
    addu $a1, $s0, $zero
.L800B7914:
    andi $v0, $a2, 0x1
    beq $v0, $zero, .L800B7960
     sltiu $v0, $a0, 0x3
    beq $v0, $zero, .L800B796C
     addu $v1, $a0, $s0
.L800B7928:
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $t0, .L800B7950
     sltiu $v0, $a0, 0x3
    addiu $v1, $v1, 0x1
    addiu $a0, $a0, 0x1
    sltiu $v0, $a0, 0x3
    bne $v0, $zero, .L800B7928
     addiu $a1, $a1, 0x1
    sltiu $v0, $a0, 0x3
.L800B7950:
    beq $v0, $zero, .L800B796C
     addiu $a0, $a0, 0x1
    sb $a3, 0x0($a1)
    addiu $a1, $a1, 0x1
.L800B7960:
    srl $a2, $a2, 1
    bne $a2, $zero, .L800B7914
     addiu $a3, $a3, 0x1
.L800B796C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800B7988 GetPartyLeaderModel
# WHAT IT DOES: Gives the model for the party's leader.
# HOW: Tifa's when character 2 is in the party, else Cid's when character 8 is, else Cloud's. Cloud's too while a place
#      holds 0, which is Cloud himself.
# Entry: nothing. Exit: 0 Cloud, 1 Tifa, 2 Cid.
.section .text.GetPartyLeaderModel, "ax", @progbits
.globl GetPartyLeaderModel
GetPartyLeaderModel:
    lui $a1, %hi(fieldParty)
    lbu $a1, %lo(fieldParty)($a1)
    nop
    beq $a1, $zero, .L800B7A08
     addu $v0, $zero, $zero
    lui $a0, %hi(D_8009C9E2)
    lbu $a0, %lo(D_8009C9E2)($a0)
    nop
    beq $a0, $zero, .L800B7A08
     nop
    lui $v1, %hi(D_8009C9E3)
    lbu $v1, %lo(D_8009C9E3)($v1)
    nop
    beq $v1, $zero, .L800B7A04
     ori $v0, $zero, 0x2
    beq $a1, $v0, .L800B79FC
     nop
    beq $a0, $v0, .L800B79FC
     nop
    beq $v1, $v0, .L800B79FC
     ori $v0, $zero, 0x8
    beq $a1, $v0, .L800B79F4
     nop
    beq $a0, $v0, .L800B79F4
     nop
    bne $v1, $v0, .L800B7A08
     addu $v0, $zero, $zero
.L800B79F4:
    j .L800B7A08
     ori $v0, $zero, 0x2
.L800B79FC:
    j .L800B7A08
     ori $v0, $zero, 0x1
.L800B7A04:
    addu $v0, $zero, $zero
.L800B7A08:
    jr $ra
     nop

# @routine world 800B7A10 UpdateWorldPartyAfterMenu
# WHAT IT DOES: Changes the player's model when the menu changed the party.
# HOW: Not under water. When the player rides something, the model that waits below is changed, else his own.
# Entry: nothing. Exit: nothing.
.section .text.UpdateWorldPartyAfterMenu, "ax", @progbits
.globl UpdateWorldPartyAfterMenu
UpdateWorldPartyAfterMenu:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    jal GetWorldMapKind
     sw $s0, 0x10($sp)
    lui $a0, %hi(fieldParty)
    addiu $a0, $a0, %lo(fieldParty)
    xori $v0, $v0, 0x2
    addiu $a1, $a0, -0x7B5
    jal MatchFieldParty
     sltu $a2, $zero, $v0
    jal GetWorldMapKind
     nop
    ori $v1, $zero, 0x2
    beq $v0, $v1, .L800B7A7C
     nop
    jal GetPartyLeaderModel
     nop
    jal IsPlayerRiding
     andi $s0, $v0, 0xFF
    lui $v1, %hi(SetPlayerEntityModel)
    addiu $v1, $v1, %lo(SetPlayerEntityModel)
    beq $v0, $zero, .L800B7A74
     nop
    lui $v1, %hi(SetFirstBoardedModel)
    addiu $v1, $v1, %lo(SetFirstBoardedModel)
.L800B7A74:
    jalr $v1
     addu $a0, $s0, $zero
.L800B7A7C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B7A90 SaveWorldPlaceName
# WHAT IT DOES: Writes the name of the region into the saved state.
# HOW: Copies one of the map's texts to bytes 872 to 895, up to and with the end mark 255.
# Entry: the text's number. Exit: nothing.
.section .text.SaveWorldPlaceName, "ax", @progbits
.globl SaveWorldPlaceName
SaveWorldPlaceName:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    jal GetWorldMessageText
     sra $a0, $a0, 16
    addu $a0, $v0, $zero
    ori $a2, $zero, 0xFF
    lui $v0, %hi(savedVars)
    addiu $v0, $v0, %lo(savedVars)
    addiu $v1, $v0, 0x368
    addiu $a1, $v0, 0x380
.L800B7ABC:
    lbu $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    sb $v0, 0x0($v1)
    beq $v0, $a2, .L800B7ADC
     addiu $v1, $v1, 0x1
    slt $v0, $v1, $a1
    bne $v0, $zero, .L800B7ABC
     nop
.L800B7ADC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
