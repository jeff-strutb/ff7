# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B45F0 MoveBackRowMembers
# WHAT IT DOES: Moves the members of the back row away from the enemies.
# HOW: Adds to the depth of a member's place in the table when it looks towards zero, otherwise takes from it.
# Entry: nothing. Exit: nothing; the table of places itself is changed.
.section .text.MoveBackRowMembers, "ax", @progbits
.globl MoveBackRowMembers
MoveBackRowMembers:
    addu $a3, $zero, $zero
    lui $v1, %hi(shownFormation)
    lbu $v1, %lo(shownFormation)($v1)
    addu $a2, $zero, $zero
    lui $a0, %hi(partyTurns)
    addiu $a0, $a0, %lo(partyTurns)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $a1, $v0, 1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v1, $v0, $a0
.L800B4624:
    lui $at, %hi(D_80163ABA)
    addiu $at, $at, %lo(D_80163ABA)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B4694
     nop
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B466C
     nop
    lui $at, %hi(D_800E9410)
    addiu $at, $at, %lo(D_800E9410)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    j .L800B4684
     addiu $v0, $v0, 0x204
.L800B466C:
    lui $at, %hi(D_800E9410)
    addiu $at, $at, %lo(D_800E9410)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x204
.L800B4684:
    lui $at, %hi(D_800E9410)
    addiu $at, $at, %lo(D_800E9410)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
.L800B4694:
    addiu $a1, $a1, 0x6
    addiu $v1, $v1, 0x2
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x3
    bne $v0, $zero, .L800B4624
     addiu $a2, $a2, 0x10
    jr $ra
     nop

# @routine battle 800B46B4 TurnPartyAtStart
# WHAT IT DOES: Turns the party the way it looks when the battle begins.
# HOW: The turn comes from a table by formation. One formation and one battle begin with the party unturned.
# Entry: nothing. Exit: nothing.
.section .text.TurnPartyAtStart, "ax", @progbits
.globl TurnPartyAtStart
TurnPartyAtStart:
    lui $a2, %hi(battleModels)
    addiu $a2, $a2, %lo(battleModels)
    addu $a0, $zero, $zero
    lui $a3, %hi(shownFormation)
    lbu $a3, %lo(shownFormation)($a3)
    lui $v1, %hi(partyTurns)
    addiu $v1, $v1, %lo(partyTurns)
    sll $v0, $a3, 1
    addu $v0, $v0, $a3
    sll $v0, $v0, 1
    addu $a1, $v0, $v1
.L800B46E0:
    lhu $v0, 0x0($a1)
    nop
    lui $at, %hi(D_80151CF8)
    addiu $at, $at, %lo(D_80151CF8)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x2
    bne $a3, $v0, .L800B471C
     ori $v0, $zero, 0x3D6
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    j .L800B4768
     sh $zero, 0x164($a2)
.L800B471C:
    lui $v1, %hi(battleRequest)
    lhu $v1, %lo(battleRequest)($v1)
    nop
    bne $v1, $v0, .L800B474C
     nop
    sh $zero, 0x162($a2)
    lui $at, %hi(D_80151CF8)
    addiu $at, $at, %lo(D_80151CF8)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    j .L800B4768
     sh $zero, 0x164($a2)
.L800B474C:
    lhu $v0, 0x0($a1)
    nop
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sh $zero, 0x164($a2)
.L800B4768:
    addiu $a2, $a2, 0xB9C
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    addiu $a0, $a0, 0xB9C
    slti $v0, $a0, 0x22D4
    bne $v0, $zero, .L800B46E0
     addiu $a1, $a1, 0x2
    jr $ra
     nop

# @routine battle 800B4794 PlacePartyActorsAtStart
# WHAT IT DOES: Puts the party into place for the start of a battle.
# HOW: Turns the offsets in the model files into addresses, for the frog and for each member. Then it takes the
#      places from a table by formation: one table for a full party, another for two members; a single member
#      stands in the middle. The back row is moved away from the enemies.
# Entry: nothing. Exit: nothing.
.section .text.PlacePartyActorsAtStart, "ax", @progbits
.globl PlacePartyActorsAtStart
PlacePartyActorsAtStart:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x2
    ori $v0, $zero, 0xE8
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
.L800B47B0:
    lui $at, %hi(D_8015162E)
    addiu $at, $at, %lo(D_8015162E)
    addu $at, $at, $v0
    sb $s0, 0x0($at)
    addiu $s0, $s0, -0x1
    bgez $s0, .L800B47B0
     addiu $v0, $v0, -0x74
    lui $a0, %hi(frogModel)
    lw $a0, %lo(frogModel)($a0)
    lui $v1, %hi(frogModel)
    lw $v1, %lo(frogModel)($v1)
    lw $v0, 0x8($a0)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x8($a0)
    lui $v0, %hi(frogModel)
    lw $v0, %lo(frogModel)($v0)
    nop
    lw $a2, 0x8($v0)
    addu $a1, $zero, $zero
    addu $a0, $a2, $zero
.L800B4804:
    lui $v1, %hi(frogModel)
    lw $v1, %lo(frogModel)($v1)
    lw $v0, 0x68($a0)
    lw $v1, 0x8($v1)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $v1
    sw $v0, 0x68($a0)
    slti $v0, $a1, 0x4A
    bne $v0, $zero, .L800B4804
     addiu $a0, $a0, 0x4
    addu $a1, $zero, $zero
    addu $a0, $a2, $zero
.L800B4834:
    lui $v1, %hi(frogModel)
    lw $v1, %lo(frogModel)($v1)
    lw $v0, 0x24($a0)
    lw $v1, 0x8($v1)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $v1
    sw $v0, 0x24($a0)
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L800B4834
     addiu $a0, $a0, 0x4
    lui $at, %hi(partyActorCount)
    sb $zero, %lo(partyActorCount)($at)
    addu $s0, $zero, $zero
    addiu $a3, $zero, -0x1
    lui $a2, %hi(loadedModels)
    addiu $a2, $a2, %lo(loadedModels)
    addu $a1, $zero, $zero
.L800B4878:
    lui $at, %hi(shown_actors)
    addiu $at, $at, %lo(shown_actors)
    addu $at, $at, $a1
    lb $v0, 0x0($at)
    nop
    beq $v0, $a3, .L800B48B8
     addiu $a1, $a1, 0x10
    lw $v0, 0x0($a2)
    lui $v1, %hi(partyActorCount)
    lbu $v1, %lo(partyActorCount)($v1)
    lw $a0, 0x8($v0)
    addiu $v1, $v1, 0x1
    lui $at, %hi(partyActorCount)
    sb $v1, %lo(partyActorCount)($at)
    addu $a0, $a0, $v0
    sw $a0, 0x8($v0)
.L800B48B8:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800B4878
     addiu $a2, $a2, 0x4
    addu $s0, $zero, $zero
    lui $s1, %hi(loadedModels)
    addiu $s1, $s1, %lo(loadedModels)
    addu $s2, $zero, $zero
.L800B48D8:
    lui $at, %hi(shown_actors)
    addiu $at, $at, %lo(shown_actors)
    addu $at, $at, $s2
    lb $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800B4964
     addu $a1, $zero, $zero
    lw $v0, 0x0($s1)
    nop
    lw $a2, 0x8($v0)
    addu $a3, $s1, $zero
    addu $a0, $a2, $zero
.L800B4908:
    lw $v1, 0x0($a3)
    lw $v0, 0x68($a0)
    lw $v1, 0x8($v1)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $v1
    sw $v0, 0x68($a0)
    slti $v0, $a1, 0x4A
    bne $v0, $zero, .L800B4908
     addiu $a0, $a0, 0x4
    addu $a1, $zero, $zero
    addu $a3, $s1, $zero
    addu $a0, $a2, $zero
.L800B4938:
    lw $v1, 0x0($a3)
    lw $v0, 0x24($a0)
    lw $v1, 0x8($v1)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $v1
    sw $v0, 0x24($a0)
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L800B4938
     addiu $a0, $a0, 0x4
    jal LimitMovementsKeep
     andi $a0, $s0, 0xFF
.L800B4964:
    addiu $s1, $s1, 0x4
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800B48D8
     addiu $s2, $s2, 0x10
    jal LoadPlayerActorData
     addu $a0, $zero, $zero
    jal LoadPlayerActorData
     ori $a0, $zero, 0x1
    jal LoadPlayerActorData
     ori $a0, $zero, 0x2
    addu $a0, $zero, $zero
    jal SetActorPicturePlace
     addu $a1, $zero, $zero
    ori $a0, $zero, 0x1
    jal SetActorPicturePlace
     ori $a1, $zero, 0x10
    ori $a0, $zero, 0x2
    jal SetActorPicturePlace
     ori $a1, $zero, 0x11
    lui $v1, %hi(partyActorCount)
    lbu $v1, %lo(partyActorCount)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B49D8
     ori $s0, $zero, 0x2
    beq $v1, $s0, .L800B4A64
     addiu $a2, $zero, -0x1
    j .L800B4CB8
     nop
.L800B49D8:
    jal MoveBackRowMembers
     addu $s0, $zero, $zero
    lui $v1, %hi(shownFormation)
    lbu $v1, %lo(shownFormation)($v1)
    addu $a0, $zero, $zero
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v1, $v0, 1
.L800B49F8:
    lui $at, %hi(actorStartPlaces)
    addiu $at, $at, %lo(actorStartPlaces)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800E940E)
    addiu $at, $at, %lo(D_800E940E)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    addiu $s0, $s0, 0x1
    lui $at, %hi(D_8016407E)
    addiu $at, $at, %lo(D_8016407E)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800E9410)
    addiu $at, $at, %lo(D_800E9410)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    addiu $v1, $v1, 0x6
    lui $at, %hi(D_80164080)
    addiu $at, $at, %lo(D_80164080)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800B49F8
     addiu $a0, $a0, 0x6
    j .L800B4D50
     nop
.L800B4A64:
    lui $v0, %hi(shownFormation)
    lbu $v0, %lo(shownFormation)($v0)
    addu $a1, $zero, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $a0, $v1, 2
    lui $v1, %hi(pairTurns)
    addiu $v1, $v1, %lo(pairTurns)
    sll $v0, $v0, 2
    addu $v1, $v0, $v1
.L800B4A8C:
    lui $at, %hi(shown_actors)
    addiu $at, $at, %lo(shown_actors)
    addu $at, $at, $a1
    lb $v0, 0x0($at)
    nop
    beq $v0, $a2, .L800B4B20
     nop
    lui $at, %hi(D_80163ABA)
    addiu $at, $at, %lo(D_80163ABA)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B4B18
     nop
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B4AF0
     nop
    lui $at, %hi(D_800E94B4)
    addiu $at, $at, %lo(D_800E94B4)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    j .L800B4B08
     addiu $v0, $v0, 0x204
.L800B4AF0:
    lui $at, %hi(D_800E94B4)
    addiu $at, $at, %lo(D_800E94B4)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x204
.L800B4B08:
    lui $at, %hi(D_800E94B4)
    addiu $at, $at, %lo(D_800E94B4)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800B4B18:
    addiu $a0, $a0, 0x6
    addiu $v1, $v1, 0x2
.L800B4B20:
    addiu $a1, $a1, 0x10
    slti $v0, $a1, 0x30
    bne $v0, $zero, .L800B4A8C
     addu $s0, $zero, $zero
    addiu $a2, $zero, -0x1
    addu $a0, $zero, $zero
    lui $v1, %hi(shownFormation)
    lbu $v1, %lo(shownFormation)($v1)
    addu $a1, $zero, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v1, $v0, 2
.L800B4B50:
    lui $at, %hi(shown_actors)
    addiu $at, $at, %lo(shown_actors)
    addu $at, $at, $a1
    lb $v0, 0x0($at)
    nop
    beq $v0, $a2, .L800B4BD8
     addiu $a1, $a1, 0x10
    lui $at, %hi(pairPlaces)
    addiu $at, $at, %lo(pairPlaces)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(actorStartPlaces)
    addiu $at, $at, %lo(actorStartPlaces)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800E94B2)
    addiu $at, $at, %lo(D_800E94B2)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8016407E)
    addiu $at, $at, %lo(D_8016407E)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800E94B4)
    addiu $at, $at, %lo(D_800E94B4)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    addiu $v1, $v1, 0x6
    lui $at, %hi(D_80164080)
    addiu $at, $at, %lo(D_80164080)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800B4BD8:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800B4B50
     addiu $a0, $a0, 0x6
    addiu $a3, $zero, -0x1
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    lui $a2, %hi(shownFormation)
    lbu $a2, %lo(shownFormation)($a2)
    lui $v1, %hi(pairTurns)
    addiu $v1, $v1, %lo(pairTurns)
    sll $v0, $a2, 2
    addu $v1, $v0, $v1
.L800B4C0C:
    lui $at, %hi(shown_actors)
    addiu $at, $at, %lo(shown_actors)
    addu $at, $at, $a1
    lb $v0, 0x0($at)
    nop
    beq $v0, $a3, .L800B4CA0
     nop
    lhu $v0, 0x0($v1)
    nop
    lui $at, %hi(D_80151CF8)
    addiu $at, $at, %lo(D_80151CF8)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x2
    bne $a2, $v0, .L800B4C64
     nop
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    j .L800B4C80
     addiu $v1, $v1, 0x2
.L800B4C64:
    lhu $v0, 0x0($v1)
    nop
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    addiu $v1, $v1, 0x2
.L800B4C80:
    lui $at, %hi(D_80151E44)
    addiu $at, $at, %lo(D_80151E44)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
.L800B4CA0:
    addiu $a1, $a1, 0x10
    slti $v0, $a1, 0x30
    bne $v0, $zero, .L800B4C0C
     addiu $a0, $a0, 0xB9C
    j .L800B4D58
     addu $s0, $zero, $zero
.L800B4CB8:
    jal MoveBackRowMembers
     addu $s0, $zero, $zero
    lui $v1, %hi(shownFormation)
    lbu $v1, %lo(shownFormation)($v1)
    addu $a0, $zero, $zero
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v1, $v0, 1
.L800B4CD8:
    lui $at, %hi(partyPlaces)
    addiu $at, $at, %lo(partyPlaces)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(actorStartPlaces)
    addiu $at, $at, %lo(actorStartPlaces)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800E940E)
    addiu $at, $at, %lo(D_800E940E)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    addiu $s0, $s0, 0x1
    lui $at, %hi(D_8016407E)
    addiu $at, $at, %lo(D_8016407E)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800E9410)
    addiu $at, $at, %lo(D_800E9410)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    addiu $v1, $v1, 0x6
    lui $at, %hi(D_80164080)
    addiu $at, $at, %lo(D_80164080)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800B4CD8
     addiu $a0, $a0, 0x6
.L800B4D50:
    jal TurnPartyAtStart
     addu $s0, $zero, $zero
.L800B4D58:
    addu $v1, $zero, $zero
.L800B4D5C:
    lui $at, %hi(D_80163AB5)
    addiu $at, $at, %lo(D_80163AB5)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(actorIdleAnimations)
    addiu $at, $at, %lo(actorIdleAnimations)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800B4D5C
     addiu $v1, $v1, 0x10
    addu $s0, $zero, $zero
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L800B4D9C:
    lui $at, %hi(actorStartPlaces)
    addiu $at, $at, %lo(actorStartPlaces)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8016407E)
    addiu $at, $at, %lo(D_8016407E)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addiu $s0, $s0, 0x1
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80164080)
    addiu $at, $at, %lo(D_80164080)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addiu $a0, $a0, 0x6
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800B4D9C
     addiu $v1, $v1, 0xB9C
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800B4E30 LoadPlayerActorData
# WHAT IT DOES: Gives a member of the party what the file of its model says: size, shadow, height, camera places.
# HOW: Copies the values from the header of the model. The weapon is a model of its own that hangs on the body.
# Entry: the actor. Exit: nothing.
.section .text.LoadPlayerActorData, "ax", @progbits
.globl LoadPlayerActorData
LoadPlayerActorData:
    addiu $sp, $sp, -0x28
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    sw $s2, 0x18($sp)
    andi $s2, $s4, 0xFF
    sll $v0, $s2, 4
    sw $ra, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(shown_actors)
    addiu $at, $at, %lo(shown_actors)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800B5114
     sll $s0, $s2, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    addu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $at, %hi(D_8015162E)
    addiu $at, $at, %lo(D_8015162E)
    addu $at, $at, $s0
    lbu $s1, 0x0($at)
    lui $v0, %hi(loadedModels)
    addiu $v0, $v0, %lo(loadedModels)
    sll $s1, $s1, 2
    addu $s1, $s1, $v0
    lw $v0, 0x0($s1)
    andi $a0, $s4, 0xFF
    lw $a1, 0x4($v0)
    addu $a2, $zero, $zero
    jal ResetActorMatrices
     addu $a1, $a1, $v0
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    lw $v0, 0x0($s1)
    sll $v1, $v1, 3
    lw $s3, 0x8($v0)
    subu $v1, $v1, $s2
    lbu $v0, 0x2($s3)
    sll $v1, $v1, 2
    lui $at, %hi(D_80151D07)
    addiu $at, $at, %lo(D_80151D07)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lhu $v0, 0x4($s3)
    nop
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x6($s3)
    nop
    lui $at, %hi(D_80151CE8)
    addiu $at, $at, %lo(D_80151CE8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x8($s3)
    nop
    lui $at, %hi(D_80151CEA)
    addiu $at, $at, %lo(D_80151CEA)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0xA($s3)
    nop
    lui $at, %hi(D_80151CEC)
    addiu $at, $at, %lo(D_80151CEC)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x0($s3)
    nop
    lui $at, %hi(battleModels)
    addiu $at, $at, %lo(battleModels)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0xC($s3)
    nop
    lui $at, %hi(D_80151622)
    addiu $at, $at, %lo(D_80151622)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lhu $v0, 0xE($s3)
    addu $a1, $zero, $zero
    lui $at, %hi(D_80151624)
    addiu $at, $at, %lo(D_80151624)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $v0, %hi(D_80151600)
    addiu $v0, $v0, %lo(D_80151600)
    lhu $v1, 0x10($s3)
    addu $a0, $s0, $v0
    lui $at, %hi(actor_texture_scrolls)
    addiu $at, $at, %lo(actor_texture_scrolls)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    lui $at, %hi(D_80151626)
    addiu $at, $at, %lo(D_80151626)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    lhu $v0, 0x64($s3)
    addu $v1, $s3, $zero
    lui $at, %hi(D_8015162C)
    addiu $at, $at, %lo(D_8015162C)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
.L800B4FE4:
    lhu $v0, 0x44($v1)
    addiu $v1, $v1, 0x2
    addiu $a1, $a1, 0x1
    sh $v0, 0x0($a0)
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L800B4FE4
     addiu $a0, $a0, 0x2
    addu $a1, $zero, $zero
    andi $v1, $s4, 0xFF
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $a0, %hi(D_8015160A)
    addiu $a0, $a0, %lo(D_8015160A)
    addiu $v1, $a0, 0xC
    addu $a2, $v0, $v1
    addu $a0, $v0, $a0
    addu $v1, $s3, $zero
.L800B5034:
    lhu $v0, 0x4C($v1)
    addiu $a1, $a1, 0x1
    sh $v0, 0x0($a0)
    addiu $a0, $a0, 0x2
    lhu $v0, 0x58($v1)
    addiu $v1, $v1, 0x2
    sh $v0, 0x0($a2)
    slti $v0, $a1, 0x6
    bne $v0, $zero, .L800B5034
     addiu $a2, $a2, 0x2
    andi $s2, $s4, 0xFF
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $s2
    sll $s4, $v1, 2
    lui $at, %hi(D_80151D07)
    addiu $at, $at, %lo(D_80151D07)
    addu $at, $at, $s4
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800B50E8
     sll $s1, $s2, 6
    lui $a0, %hi(D_80151E20)
    addiu $a0, $a0, %lo(D_80151E20)
    addu $a0, $s4, $a0
    lui $s0, %hi(actorWeapons)
    addiu $s0, $s0, %lo(actorWeapons)
    jal SetMatrixParent
     addu $a1, $s1, $s0
    addiu $s0, $s0, 0x34
    addu $a0, $s1, $s0
    sll $a1, $s2, 8
    addu $a1, $a1, $s2
    sll $a1, $a1, 2
    subu $a1, $a1, $s2
    sll $a1, $a1, 2
    lui $v0, %hi(partyWeaponModels)
    addiu $v0, $v0, %lo(partyWeaponModels)
    addu $a1, $a1, $v0
    jal SetupWeaponSkeleton
     addu $a2, $s2, $zero
.L800B50E8:
    addu $s1, $zero, $zero
    lui $v0, %hi(actor_part_numbers)
    addiu $v0, $v0, %lo(actor_part_numbers)
    addu $v1, $s4, $v0
.L800B50F8:
    addu $v0, $s3, $s1
    lbu $v0, 0x12($v0)
    addiu $s1, $s1, 0x1
    sb $v0, 0x0($v1)
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L800B50F8
     addiu $v1, $v1, 0x1
.L800B5114:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800B5138 PlaceEnemyActorsAtStart
# WHAT IT DOES: Prepares the enemies for the start of a battle: their models, their places and their turns.
# HOW: Turns the offsets in the model files into addresses and copies what the files say. The formation tells which
#      way the enemies look; in the pincer kinds that depends on the side they stand on.
# Entry: nothing. Exit: nothing; the places are only noted, the enemies are put there later.
.section .text.PlaceEnemyActorsAtStart, "ax", @progbits
.globl PlaceEnemyActorsAtStart
PlaceEnemyActorsAtStart:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(picture_enemy_count)
    addiu $a0, $a0, %lo(picture_enemy_count)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lbu $v0, 0x0($a0)
    ori $s0, $zero, 0x4
    addiu $v0, $v0, 0x4
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800B5190
     nop
    ori $v1, $zero, 0x1D0
.L800B5168:
    lui $at, %hi(D_8015162E)
    addiu $at, $at, %lo(D_8015162E)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lbu $v0, 0x0($a0)
    addiu $s0, $s0, 0x1
    addiu $v0, $v0, 0x4
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800B5168
     addiu $v1, $v1, 0x74
.L800B5190:
    lui $a1, %hi(formationShown)
    addiu $a1, $a1, %lo(formationShown)
    lbu $v0, 0x0($a1)
    ori $s0, $zero, 0x3
    addiu $v0, $v0, 0x3
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800B51E8
     nop
    lui $a0, %hi(D_800F878C)
    addiu $a0, $a0, %lo(D_800F878C)
.L800B51B8:
    lw $v1, 0x0($a0)
    nop
    lw $v0, 0x8($v1)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x8($v1)
    lbu $v0, 0x0($a1)
    addiu $s0, $s0, 0x1
    addiu $v0, $v0, 0x3
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800B51B8
     addiu $a0, $a0, 0x4
.L800B51E8:
    lui $v1, %hi(formationShown)
    addiu $v1, $v1, %lo(formationShown)
    lbu $v0, 0x0($v1)
    ori $s0, $zero, 0x3
    addiu $v0, $v0, 0x3
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800B5268
     nop
    addu $t0, $v1, $zero
    lui $a2, %hi(D_800F878C)
    addiu $a2, $a2, %lo(D_800F878C)
.L800B5214:
    addu $a1, $zero, $zero
    lw $v0, 0x0($a2)
    addu $a3, $a2, $zero
    lw $a0, 0x8($v0)
.L800B5224:
    lw $v1, 0x0($a3)
    lw $v0, 0x24($a0)
    lw $v1, 0x8($v1)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $v1
    sw $v0, 0x24($a0)
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L800B5224
     addiu $a0, $a0, 0x4
    lbu $v0, 0x0($t0)
    addiu $s0, $s0, 0x1
    addiu $v0, $v0, 0x3
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800B5214
     addiu $a2, $a2, 0x4
    lui $v1, %hi(formationShown)
    addiu $v1, $v1, %lo(formationShown)
.L800B5268:
    lbu $v0, 0x0($v1)
    ori $s0, $zero, 0x3
    addiu $v0, $v0, 0x3
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800B52D4
     addu $t0, $v1, $zero
    lui $a2, %hi(D_800F878C)
    addiu $a2, $a2, %lo(D_800F878C)
.L800B5288:
    addu $a1, $zero, $zero
    lw $v0, 0x0($a2)
    addu $a3, $a2, $zero
    lw $a0, 0x8($v0)
.L800B5298:
    lw $v1, 0x0($a3)
    lw $v0, 0x68($a0)
    lw $v1, 0x8($v1)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $v1
    sw $v0, 0x68($a0)
    slti $v0, $a1, 0x20
    bne $v0, $zero, .L800B5298
     addiu $a0, $a0, 0x4
    lbu $v0, 0x0($t0)
    addiu $s0, $s0, 0x1
    addiu $v0, $v0, 0x3
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800B5288
     addiu $a2, $a2, 0x4
.L800B52D4:
    lui $v0, %hi(picture_enemy_count)
    lbu $v0, %lo(picture_enemy_count)($v0)
    j .L800B52F8
     ori $s0, $zero, 0x4
.L800B52E4:
    jal LoadEnemyActorData
     andi $a0, $s0, 0xFF
    lui $v0, %hi(picture_enemy_count)
    lbu $v0, %lo(picture_enemy_count)($v0)
    addiu $s0, $s0, 0x1
.L800B52F8:
    addiu $v0, $v0, 0x4
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800B52E4
     nop
    lui $v0, %hi(picture_enemy_count)
    lbu $v0, %lo(picture_enemy_count)($v0)
    ori $s0, $zero, 0x4
    addiu $v0, $v0, 0x4
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800B54A4
     ori $t3, $zero, 0x800
    lui $v0, %hi(battleModels)
    addiu $v0, $v0, %lo(battleModels)
    addiu $a1, $v0, 0x2E88
    addiu $a0, $v0, 0x2E70
    ori $t1, $zero, 0x2E70
    lui $a3, %hi(D_80164098)
    addiu $a3, $a3, %lo(D_80164098)
    ori $t0, $zero, 0x18
    addu $a2, $zero, $zero
    addu $t4, $zero, $zero
    ori $t2, $zero, 0x40
.L800B5350:
    lui $at, %hi(D_80163AB5)
    addiu $at, $at, %lo(D_80163AB5)
    addu $at, $at, $t2
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80163B84)
    addiu $at, $at, %lo(D_80163B84)
    addu $at, $at, $t4
    sb $v0, 0x0($at)
    lui $at, %hi(D_800F8206)
    addiu $at, $at, %lo(D_800F8206)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $v1, %hi(shownFormation)
    lbu $v1, %lo(shownFormation)($v1)
    lui $at, %hi(actorStartPlaces)
    addiu $at, $at, %lo(actorStartPlaces)
    addu $at, $at, $t0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F8208)
    addiu $at, $at, %lo(D_800F8208)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8016407E)
    addiu $at, $at, %lo(D_8016407E)
    addu $at, $at, $t0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F820A)
    addiu $at, $at, %lo(D_800F820A)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    addiu $v1, $v1, -0x1
    sh $v0, 0x0($a3)
    sltiu $v0, $v1, 0x7
    sh $zero, 0x164($a0)
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $t1
    sh $zero, 0x0($at)
    beq $v0, $zero, .L800B5448
     sll $v0, $v1, 2
    lui $at, %hi(D_800A05DC)
    addiu $at, $at, %lo(D_800A05DC)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B5414:
    sh $t3, 0x0($a1)
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $t1
    sh $zero, 0x0($at)
    j .L800B5470
     addiu $a1, $a1, 0xB9C
.L800B5430:
    lh $v0, 0x0($a3)
    nop
    bltz $v0, .L800B5464
     nop
    j .L800B545C
     sh $t3, 0x162($a0)
.L800B5448:
    lh $v0, 0x0($a3)
    nop
    bgez $v0, .L800B5464
     nop
    sh $t3, 0x162($a0)
.L800B545C:
    j .L800B546C
     sh $t3, 0x0($a1)
.L800B5464:
    sh $zero, 0x162($a0)
    sh $zero, 0x0($a1)
.L800B546C:
    addiu $a1, $a1, 0xB9C
.L800B5470:
    addiu $a0, $a0, 0xB9C
    addiu $t1, $t1, 0xB9C
    addiu $a3, $a3, 0x6
    addiu $t0, $t0, 0x6
    addiu $a2, $a2, 0xC
    addiu $t4, $t4, 0x1
    lui $v0, %hi(picture_enemy_count)
    lbu $v0, %lo(picture_enemy_count)($v0)
    addiu $s0, $s0, 0x1
    addiu $v0, $v0, 0x4
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800B5350
     addiu $t2, $t2, 0x10
.L800B54A4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table battle 800A05DC D_800A05DC
.section .rodata.D_800A05DC, "a", @progbits
.globl D_800A05DC
D_800A05DC:
    .word .L800B5414
    .word .L800B5448
    .word .L800B5430
    .word .L800B5448
    .word .L800B5430
    .word .L800B5430
    .word .L800B5430

# @routine battle 800B54B8 LoadEnemyActorData
# WHAT IT DOES: Gives an enemy what the file of its model says: size, shadow, height, camera places.
# HOW: Copies the values from the header of the model; an enemy that is a frog takes the frog's. The low bits of the
#      model's flags are the effect of its death. The weapon is the last part of the model file.
# Entry: the actor. Exit: nothing.
.section .text.LoadEnemyActorData, "ax", @progbits
.globl LoadEnemyActorData
LoadEnemyActorData:
    addiu $sp, $sp, -0x30
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    andi $a0, $s2, 0xFF
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(D_8015162E)
    addiu $at, $at, %lo(D_8015162E)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L800B5518
     addiu $v1, $a0, -0x4
    j .L800B5534
     ori $s5, $zero, 0x6
.L800B5518:
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(picture_enemies)
    addiu $at, $at, %lo(picture_enemies)
    addu $at, $at, $v0
    lh $s5, 0x0($at)
.L800B5534:
    lui $s0, %hi(loadedModels)
    addiu $s0, $s0, %lo(loadedModels)
    sll $s1, $s5, 2
    addu $s0, $s1, $s0
    lw $v0, 0x0($s0)
    andi $a0, $s2, 0xFF
    lw $a1, 0x4($v0)
    ori $a2, $zero, 0x1
    jal ResetActorMatrices
     addu $a1, $a1, $v0
    andi $a1, $s2, 0xFF
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    lw $v1, 0x0($s0)
    sll $v0, $v0, 3
    lw $s3, 0x8($v1)
    subu $v0, $v0, $a1
    lbu $v1, 0x2($s3)
    sll $a0, $v0, 2
    lui $at, %hi(D_80151D07)
    addiu $at, $at, %lo(D_80151D07)
    addu $at, $at, $a0
    sb $v1, 0x0($at)
    lhu $v0, 0x4($s3)
    nop
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x6($s3)
    nop
    lui $at, %hi(D_80151CE8)
    addiu $at, $at, %lo(D_80151CE8)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x8($s3)
    nop
    lui $at, %hi(D_80151CEA)
    addiu $at, $at, %lo(D_80151CEA)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0xA($s3)
    nop
    lui $at, %hi(D_80151CEC)
    addiu $at, $at, %lo(D_80151CEC)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $v0, %hi(battleModels)
    addiu $v0, $v0, %lo(battleModels)
    addu $v0, $a0, $v0
    sb $zero, 0x2A($v0)
    sb $zero, 0x29($v0)
    lui $at, %hi(D_80151D08)
    addiu $at, $at, %lo(D_80151D08)
    addu $at, $at, $a0
    sb $zero, 0x0($at)
    lui $at, %hi(loadedModelNumbers)
    addiu $at, $at, %lo(loadedModelNumbers)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(battleModels)
    addiu $at, $at, %lo(battleModels)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lh $v0, 0x0($s3)
    nop
    beq $v0, $zero, .L800B5678
     addu $a2, $zero, $zero
    lui $at, %hi(D_80151D07)
    addiu $at, $at, %lo(D_80151D07)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    ori $v0, $v0, 0x40
    lui $at, %hi(D_80151D07)
    addiu $at, $at, %lo(D_80151D07)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
.L800B5678:
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lhu $v1, 0xC($s3)
    nop
    lui $at, %hi(D_80151622)
    addiu $at, $at, %lo(D_80151622)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v1, 0xE($s3)
    lui $a0, %hi(D_80151600)
    addiu $a0, $a0, %lo(D_80151600)
    lui $at, %hi(D_80151624)
    addiu $at, $at, %lo(D_80151624)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v1, 0xC($s3)
    addu $a1, $v0, $a0
    lui $at, %hi(actor_texture_scrolls)
    addiu $at, $at, %lo(actor_texture_scrolls)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v1, $v1, -0x384
    lui $at, %hi(D_80151626)
    addiu $at, $at, %lo(D_80151626)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v1, 0x64($s3)
    addu $a0, $s3, $zero
    lui $at, %hi(D_8015162C)
    addiu $at, $at, %lo(D_8015162C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L800B5704:
    lhu $v0, 0x44($a0)
    addiu $a0, $a0, 0x2
    addiu $a2, $a2, 0x1
    sh $v0, 0x0($a1)
    slti $v0, $a2, 0x4
    bne $v0, $zero, .L800B5704
     addiu $a1, $a1, 0x2
    addu $a2, $zero, $zero
    andi $v1, $s2, 0xFF
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $a0, %hi(D_8015160A)
    addiu $a0, $a0, %lo(D_8015160A)
    addiu $v1, $a0, 0xC
    addu $a1, $v0, $v1
    addu $a0, $v0, $a0
    addu $v1, $s3, $zero
.L800B5754:
    lhu $v0, 0x4C($v1)
    addiu $a2, $a2, 0x1
    sh $v0, 0x0($a0)
    addiu $a0, $a0, 0x2
    lhu $v0, 0x58($v1)
    addiu $v1, $v1, 0x2
    sh $v0, 0x0($a1)
    slti $v0, $a2, 0x6
    bne $v0, $zero, .L800B5754
     addiu $a1, $a1, 0x2
    andi $s2, $s2, 0xFF
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s2
    sll $s4, $v0, 2
    lui $at, %hi(D_80151D07)
    addiu $at, $at, %lo(D_80151D07)
    addu $at, $at, $s4
    lbu $v0, 0x0($at)
    sll $v1, $s2, 4
    andi $v0, $v0, 0x3F
    lui $at, %hi(D_80163AB8)
    addiu $at, $at, %lo(D_80163AB8)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_80151D07)
    addiu $at, $at, %lo(D_80151D07)
    addu $at, $at, $s4
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800B5838
     sll $s1, $s2, 6
    lui $a0, %hi(D_80151E20)
    addiu $a0, $a0, %lo(D_80151E20)
    addu $a0, $s4, $a0
    lui $s0, %hi(actorWeapons)
    addiu $s0, $s0, %lo(actorWeapons)
    jal SetMatrixParent
     addu $a1, $s1, $s0
    sll $v0, $s5, 2
    lui $at, %hi(loadedModels)
    addiu $at, $at, %lo(loadedModels)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    addiu $s0, $s0, 0x34
    lw $v0, 0x0($a1)
    addu $a0, $s1, $s0
    sll $v0, $v0, 2
    addu $v0, $a1, $v0
    lw $v0, -0x4($v0)
    addu $a2, $s2, $zero
    jal SetupWeaponSkeleton
     addu $a1, $v0, $a1
.L800B5838:
    addu $s5, $zero, $zero
    lui $v0, %hi(actor_part_numbers)
    addiu $v0, $v0, %lo(actor_part_numbers)
    addu $a0, $s4, $v0
.L800B5848:
    addu $v0, $s3, $s5
    lbu $v0, 0x12($v0)
    addiu $s5, $s5, 0x1
    sb $v0, 0x0($a0)
    slti $v0, $s5, 0x10
    bne $v0, $zero, .L800B5848
     addiu $a0, $a0, 0x1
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

# @routine battle 800B588C PutEnemiesAtPlaces
# WHAT IT DOES: Puts the enemies in their places and gives each kind of enemy its part of the video memory.
# HOW: The textures of a kind are set once, through the first enemy of that kind. The marks above an enemy hang on
#      its root.
# Entry: nothing. Exit: nothing.
.section .text.PutEnemiesAtPlaces, "ax", @progbits
.globl PutEnemiesAtPlaces
PutEnemiesAtPlaces:
    addiu $sp, $sp, -0x30
    lui $v1, %hi(formationShown)
    addiu $v1, $v1, %lo(formationShown)
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lbu $v0, 0x0($v1)
    nop
    blez $v0, .L800B5974
     addu $s2, $zero, $zero
    addiu $s0, $v1, 0x4
    lui $s3, 0x12
    lui $s1, 0x13
.L800B58CC:
    ori $a3, $zero, 0x4
    addu $t0, $s1, $zero
    addu $a1, $s3, $zero
    lui $a0, 0x4
    ori $a2, $zero, 0x2E70
.L800B58E0:
    lui $at, %hi(battleModels)
    addiu $at, $at, %lo(battleModels)
    addu $at, $at, $a2
    lh $v1, 0x0($at)
    lw $v0, 0x0($s0)
    nop
    bne $v1, $v0, .L800B593C
     lui $v0, 0x1
    lui $v1, %hi(battleSetup)
    lhu $v1, %lo(battleSetup)($v1)
    ori $v0, $zero, 0x4E
    bne $v1, $v0, .L800B5928
     nop
    sra $a0, $a0, 16
    jal SetActorPicturePlace
     sra $a1, $t0, 16
    j .L800B5954
     lui $v0, 0x1
.L800B5928:
    sra $a0, $a0, 16
    jal SetActorPicturePlace
     sra $a1, $a1, 16
    j .L800B5954
     lui $v0, 0x1
.L800B593C:
    addu $a0, $a0, $v0
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0xA
    bne $v0, $zero, .L800B58E0
     addiu $a2, $a2, 0xB9C
    lui $v0, 0x1
.L800B5954:
    addu $s3, $s3, $v0
    addu $s1, $s1, $v0
    lui $v0, %hi(formationShown)
    lbu $v0, %lo(formationShown)($v0)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800B58CC
     addiu $s0, $s0, 0x4
.L800B5974:
    lui $v1, %hi(battleSetup)
    lhu $v1, %lo(battleSetup)($v1)
    ori $v0, $zero, 0x240
    lui $at, %hi(D_80153FCA)
    sh $v0, %lo(D_80153FCA)($at)
    ori $v0, $zero, 0x4E
    bne $v1, $v0, .L800B59A4
     ori $v0, $zero, 0x300
    lui $at, %hi(D_80154B66)
    sh $zero, %lo(D_80154B66)($at)
    j .L800B59B0
     ori $s2, $zero, 0x4
.L800B59A4:
    lui $at, %hi(D_80154B66)
    sh $v0, %lo(D_80154B66)($at)
    ori $s2, $zero, 0x4
.L800B59B0:
    ori $s1, $zero, 0x18
    lui $v1, %hi(D_80155702)
    addiu $v1, $v1, %lo(D_80155702)
    addiu $s4, $v1, -0xA3E
    addiu $s3, $v1, -0xA72
    ori $s0, $zero, 0x2E70
    ori $v0, $zero, 0x3C0
    sh $v0, 0x0($v1)
    ori $v0, $zero, 0x480
    lui $at, %hi(D_8015629E)
    sh $v0, %lo(D_8015629E)($at)
    ori $v0, $zero, 0x540
    lui $at, %hi(D_80156E3A)
    sh $v0, %lo(D_80156E3A)($at)
    ori $v0, $zero, 0x600
    lui $at, %hi(D_801579D6)
    sh $v0, %lo(D_801579D6)($at)
    ori $v0, $zero, 0x6C0
    lui $at, %hi(D_80158572)
    sh $v0, %lo(D_80158572)($at)
.L800B5A00:
    addu $a0, $s3, $zero
    jal SetMatrixParent
     addiu $a1, $s4, 0x9F4
    addiu $s4, $s4, 0xB9C
    lui $at, %hi(actorStartPlaces)
    addiu $at, $at, %lo(actorStartPlaces)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    addiu $s3, $s3, 0xB9C
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_8016407E)
    addiu $at, $at, %lo(D_8016407E)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    addiu $s2, $s2, 0x1
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80164080)
    addiu $at, $at, %lo(D_80164080)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    addiu $s1, $s1, 0x6
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    slti $v0, $s2, 0xA
    bne $v0, $zero, .L800B5A00
     addiu $s0, $s0, 0xB9C
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800B5AAC ResetActorPlace
# WHAT IT DOES: Puts an actor back at its start place in its normal size.
# HOW: Clears its statuses and flags too and lets every part of its body stand at its usual height.
# Entry: the actor. Exit: nothing.
.section .text.ResetActorPlace, "ax", @progbits
.globl ResetActorPlace
ResetActorPlace:
    addiu $sp, $sp, -0x8
    andi $a2, $a0, 0xFF
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $a2
    sll $v0, $v0, 1
    lui $at, %hi(actorStartPlaces)
    addiu $at, $at, %lo(actorStartPlaces)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    sll $a0, $a0, 2
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lui $at, %hi(D_8016407E)
    addiu $at, $at, %lo(D_8016407E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    ori $a1, $zero, 0x1000
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lui $at, %hi(D_80164080)
    addiu $at, $at, %lo(D_80164080)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $v1, %hi(actorLooks)
    addiu $v1, $v1, %lo(actorLooks)
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $a0
    sh $a1, 0x0($at)
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v0, $a2, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $v1
    sh $a1, 0x3C($v1)
    sh $a1, 0x3A($v1)
    lui $at, %hi(D_80151634)
    addiu $at, $at, %lo(D_80151634)
    addu $at, $at, $v0
    sh $a1, 0x0($at)
    lui $at, %hi(D_80151608)
    addiu $at, $at, %lo(D_80151608)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    blez $v0, .L800B5C10
     addu $a0, $zero, $zero
    addu $a1, $zero, $zero
.L800B5BC0:
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $a1, $v0
    lui $at, %hi(D_80151E7E)
    addiu $at, $at, %lo(D_80151E7E)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $a0, $a0, 0x1
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800B5BC0
     addiu $a1, $a1, 0x34
.L800B5C10:
    addiu $sp, $sp, 0x8
    jr $ra
     nop
