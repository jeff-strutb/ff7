# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B2A2C SetAiActor
# WHAT IT DOES: Sets the script variables that depend on the actor whose script runs.
# HOW: The members of each side are parted into the living and the dead, and the sides change places when the actor
#      fights for the party. Opponents turned to stone are left out. At first the script aims at all living
#      opponents.
# Entry: the actor, or a number below 0 for the scene; the priority of the actions the script queues; a value that
#        nothing reads. Exit: nothing.
.section .text.SetAiActor, "ax", @progbits
.globl SetAiActor
SetAiActor:
    addiu $sp, $sp, -0x28
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    sw $ra, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(aiActionPriority)
    sw $a1, %lo(aiActionPriority)($at)
    lui $at, %hi(aiSpareValue)
    sw $a2, %lo(aiSpareValue)($at)
    bltz $s4, .L800B2B38
     nop
    lui $v0, %hi(D_800F87B8)
    lhu $v0, %lo(D_800F87B8)($v0)
    lui $v1, %hi(D_80163B5A)
    lhu $v1, %lo(D_80163B5A)($v1)
    lui $a0, %hi(dead_actors)
    lhu $a0, %lo(dead_actors)($a0)
    lui $a1, %hi(enemyActorMask)
    lhu $a1, %lo(enemyActorMask)($a1)
    and $v0, $v1, $v0
    nor $a2, $zero, $a0
    and $s0, $v0, $a2
    and $s3, $v0, $a0
    and $v1, $v1, $a1
    and $s1, $v1, $a2
    and $s2, $v1, $a0
    jal IsActorOnPartySide
     addu $a0, $s4, $zero
    beq $v0, $zero, .L800B2AC4
     addu $v0, $s0, $zero
    addu $s0, $s1, $zero
    addu $s1, $v0, $zero
    addu $v0, $s3, $zero
    addu $s3, $s2, $zero
    addu $s2, $v0, $zero
.L800B2AC4:
    ori $v0, $zero, 0x1
    lui $v1, %hi(D_800F81CA)
    lhu $v1, %lo(D_800F81CA)($v1)
    sllv $v0, $v0, $s4
    lui $at, %hi(aiSelfMask)
    sh $v0, %lo(aiSelfMask)($at)
    lui $v0, %hi(D_80163B56)
    lhu $v0, %lo(D_80163B56)($v0)
    lui $a0, %hi(party_gil)
    lw $a0, %lo(party_gil)($a0)
    nor $v1, $zero, $v1
    and $s0, $s0, $v1
    lui $v1, %hi(D_800F87AA)
    lhu $v1, %lo(D_800F87AA)($v1)
    lui $at, %hi(aiAllies)
    sh $s1, %lo(aiAllies)($at)
    lui $at, %hi(aiDeadAllies)
    sh $s2, %lo(aiDeadAllies)($at)
    lui $at, %hi(aiDeadOpponents)
    sh $s3, %lo(aiDeadOpponents)($at)
    lui $at, %hi(aiOpponents)
    sh $s0, %lo(aiOpponents)($at)
    lui $at, %hi(D_800F87AE)
    sh $s0, %lo(D_800F87AE)($at)
    lui $at, %hi(aiPartyGil)
    sw $a0, %lo(aiPartyGil)($at)
    and $v0, $v0, $v1
    lui $at, %hi(aiActiveActors)
    sh $v0, %lo(aiActiveActors)($at)
.L800B2B38:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800B2B5C QueueAiAction
# WHAT IT DOES: Queues the action a battle script has chosen.
# HOW: Numbers of summons and enemy skills are counted from the start of their own lists, and an attack of the scene
#      becomes its place in the list of the scene. The targets are those the script has set last.
# Entry: the actor, the command, its argument. Exit: nothing.
.section .text.QueueAiAction, "ax", @progbits
.globl QueueAiAction
QueueAiAction:
    addiu $sp, $sp, -0x38
    sw $s0, 0x28($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x2C($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x30($sp)
    ori $v0, $zero, 0x3
    sb $v0, 0x18($sp)
    ori $v0, $zero, 0xD
    sb $v0, 0x19($sp)
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    addiu $v1, $sp, 0x20
    addiu $a0, $sp, 0x18
    addiu $a3, $sp, 0x22
    ori $v0, $zero, 0x38
    sb $v0, 0x20($sp)
    ori $v0, $zero, 0x48
    sb $v0, 0x21($sp)
.L800B2BA8:
    lbu $v0, 0x0($a0)
    nop
    bne $a1, $v0, .L800B2BC4
     nop
    lbu $v0, 0x0($v1)
    nop
    subu $a2, $a2, $v0
.L800B2BC4:
    addiu $v1, $v1, 0x1
    sltu $v0, $v1, $a3
    bne $v0, $zero, .L800B2BA8
     addiu $a0, $a0, 0x1
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x20
    bne $v0, $v1, .L800B2BF4
     sll $a0, $a2, 16
    jal FindSceneAttackIndex
     sra $a0, $a0, 16
    addu $a2, $v0, $zero
.L800B2BF4:
    addiu $a0, $sp, 0x10
    sll $v1, $s0, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lui $a1, %hi(D_800F87AE)
    lhu $a1, %lo(D_800F87AE)($a1)
    lui $v1, %hi(aiActionPriority)
    lw $v1, %lo(aiActionPriority)($v1)
    sll $v0, $v0, 3
    lui $at, %hi(D_800F87F4)
    addu $at, $at, $v0
    sh $a1, %lo(D_800F87F4)($at)
    sb $v1, 0x10($sp)
    sb $s0, 0x12($sp)
    sb $s1, 0x13($sp)
    sh $a2, 0x14($sp)
    jal QueueBattleAction
     sh $a1, 0x16($sp)
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine battle 800B2C60 GetAttackMpCost
# WHAT IT DOES: Gives the MP cost of an attack, for the battle scripts.
# HOW: Looks up the record of the attack.
# Entry: the attack. Exit: the cost, 0 when there is no such attack.
.section .text.GetAttackMpCost, "ax", @progbits
.globl GetAttackMpCost
GetAttackMpCost:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    ori $v0, $zero, 0xFFFE
    slt $v0, $v0, $a0
    bne $v0, $zero, .L800B2C90
     sw $ra, 0x14($sp)
    jal GetAttackRecord
     nop
    beq $v0, $zero, .L800B2C90
     nop
    lhu $s0, 0x4($v0)
.L800B2C90:
    nop
    addu $v0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B2CAC MoveAiSavedByte
# WHAT IT DOES: Lets a battle script read or write a byte that is saved with the game.
# HOW: The byte goes through one script variable.
# Entry: 0 to read or 1 to write, the number of the byte. Exit: nothing.
.section .text.MoveAiSavedByte, "ax", @progbits
.globl MoveAiSavedByte
MoveAiSavedByte:
    beq $a0, $zero, .L800B2CC4
     ori $v0, $zero, 0x1
    beq $a0, $v0, .L800B2CE0
     nop
    j .L800B2CF4
     nop
.L800B2CC4:
    lui $at, %hi(savedVars)
    addu $at, $at, $a1
    lbu $v0, %lo(savedVars)($at)
    lui $at, %hi(aiSavedByte)
    sb $v0, %lo(aiSavedByte)($at)
    j .L800B2CF4
     nop
.L800B2CE0:
    lui $v0, %hi(aiSavedByte)
    lbu $v0, %lo(aiSavedByte)($v0)
    lui $at, %hi(savedVars)
    addu $at, $at, $a1
    sb $v0, %lo(savedVars)($at)
.L800B2CF4:
    jr $ra
     nop

# @routine battle 800B2CFC ReplaceActor
# WHAT IT DOES: Lets one actor take the place of another in the course of the battle.
# HOW: Notes the new actor with the old one and keeps death away from the old one. HP, MP, statuses, all timers and
#      the won bonuses go over to the new one.
# Entry: the new actor, the old one. Exit: nothing.
.section .text.ReplaceActor, "ax", @progbits
.globl ReplaceActor
ReplaceActor:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addu $a3, $a1, $zero
    sll $a1, $a3, 4
    addu $a1, $a1, $a3
    sll $a1, $a1, 2
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v1, $v1, 2
    sw $ra, 0x14($sp)
    lui $at, %hi(D_800F5FE8)
    addu $at, $at, $a1
    lw $v0, %lo(D_800F5FE8)($at)
    addu $v1, $v1, $s0
    lui $at, %hi(D_800F5FC0)
    addu $at, $at, $a1
    sb $s0, %lo(D_800F5FC0)($at)
    ori $v0, $v0, 0x1
    lui $at, %hi(D_800F5FE8)
    addu $at, $at, $a1
    sw $v0, %lo(D_800F5FE8)($at)
    sll $v0, $a3, 1
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    sll $v0, $v0, 3
    lui $at, %hi(D_800F8808)
    addu $at, $at, $v0
    lw $a0, %lo(D_800F8808)($at)
    sll $v1, $v1, 3
    lui $at, %hi(D_800F8808)
    addu $at, $at, $v1
    sw $a0, %lo(D_800F8808)($at)
    lui $at, %hi(D_800F8804)
    addu $at, $at, $v0
    lhu $a0, %lo(D_800F8804)($at)
    lui $at, %hi(D_800F8804)
    addu $at, $at, $v1
    sh $a0, %lo(D_800F8804)($at)
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    lw $a0, %lo(actorValues)($at)
    lui $at, %hi(actorValues)
    addu $at, $at, $v1
    sw $a0, %lo(actorValues)($at)
    lui $at, %hi(D_800F8820)
    addu $at, $at, $v0
    lw $v0, %lo(D_800F8820)($at)
    lui $a0, %hi(D_800F5FC4)
    addiu $a0, $a0, %lo(D_800F5FC4)
    lui $at, %hi(D_800F8820)
    addu $at, $at, $v1
    sw $v0, %lo(D_800F8820)($at)
    sll $v0, $s0, 4
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5FBA)
    addu $at, $at, $a1
    lhu $v1, %lo(D_800F5FBA)($at)
    addu $a2, $v0, $a0
    lui $at, %hi(D_800F5FBA)
    addu $at, $at, $v0
    sh $v1, %lo(D_800F5FBA)($at)
    lui $at, %hi(D_800F5FDC)
    addu $at, $at, $a1
    lbu $v1, %lo(D_800F5FDC)($at)
    addu $a0, $a1, $a0
    lui $at, %hi(D_800F5FDC)
    addu $at, $at, $v0
    sb $v1, %lo(D_800F5FDC)($at)
    lui $at, %hi(D_800F5FDD)
    addu $at, $at, $a1
    lbu $v1, %lo(D_800F5FDD)($at)
    addiu $a1, $a2, 0x10
    lui $at, %hi(D_800F5FDD)
    addu $at, $at, $v0
    sb $v1, %lo(D_800F5FDD)($at)
.L800B2E34:
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0x0($a2)
    addiu $a2, $a2, 0x1
    slt $v0, $a2, $a1
    bne $v0, $zero, .L800B2E34
     addiu $a0, $a0, 0x1
    sll $v0, $s0, 4
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $v1, %hi(D_800F5FD4)
    addiu $v1, $v1, %lo(D_800F5FD4)
    addu $a0, $v0, $v1
    sll $v0, $a3, 4
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $v1
    addiu $a1, $a0, 0x8
.L800B2E7C:
    lbu $v0, 0x0($v1)
    nop
    sb $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    slt $v0, $a0, $a1
    bne $v0, $zero, .L800B2E7C
     addiu $v1, $v1, 0x1
    jal UpdateActorTimeSteps
     addu $a0, $s0, $zero
    jal QueueStatusRefresh
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B2EBC GetAttackRecord
# WHAT IT DOES: Gives the record of an attack from the common table or from the scene.
# HOW: The first 256 are common; the others are looked for among the 32 of the scene.
# Entry: the attack. Exit: its record, or NULL.
.section .text.GetAttackRecord, "ax", @progbits
.globl GetAttackRecord
GetAttackRecord:
    slti $v0, $a0, 0x100
    beq $v0, $zero, .L800B2EF8
     addu $a3, $zero, $zero
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(attackRecords)
    addiu $v1, $v1, %lo(attackRecords)
    j .L800B2F28
     addu $a3, $v0, $v1
.L800B2EE4:
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addiu $v1, $v1, -0x380
    j .L800B2F28
     addu $a3, $v0, $v1
.L800B2EF8:
    addu $a2, $zero, $zero
    lui $a1, %hi(D_800F68E8)
    addiu $a1, $a1, %lo(D_800F68E8)
    addu $v1, $a1, $zero
.L800B2F08:
    lhu $v0, 0x0($a1)
    nop
    beq $v0, $a0, .L800B2EE4
     sll $v0, $a2, 3
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x20
    bne $v0, $zero, .L800B2F08
     addiu $a1, $a1, 0x2
.L800B2F28:
    jr $ra
     addu $v0, $a3, $zero
