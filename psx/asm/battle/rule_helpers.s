# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B0EB4 IsActorOnPartySide
# WHAT IT DOES: Tells whether an actor fights for the party, counting confusion and manipulation.
# HOW: Being a member, being confused and being controlled each change the side once.
# Entry: the actor. Exit: 1 or 0.
.section .text.IsActorOnPartySide, "ax", @progbits
.globl IsActorOnPartySide
IsActorOnPartySide:
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $v0
    lw $v1, %lo(actorValues)($at)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L800B0EE8
     slti $a0, $a0, 0x4
    addiu $a0, $a0, 0x1
.L800B0EE8:
    lui $v0, 0x40
    and $v0, $v1, $v0
    beq $v0, $zero, .L800B0EFC
     nop
    addiu $a0, $a0, 0x1
.L800B0EFC:
    jr $ra
     andi $v0, $a0, 0x1

# @routine battle 800B0F04 RollEnemyItem
# WHAT IT DOES: Picks at random the item an enemy drops or has stolen from it.
# HOW: An enemy has four items. The high bits of the rate say whether one is dropped or stolen, the low six are
#      the chance out of 64, which is scaled by the caller's rate.
# Entry: the enemy's record, the kind (0 to steal), 1 to succeed always, the rate out of 256. Exit: the item or 0xFFFF.
.section .text.RollEnemyItem, "ax", @progbits
.globl RollEnemyItem
RollEnemyItem:
    addiu $sp, $sp, -0x38
    sw $s5, 0x24($sp)
    addu $s5, $a1, $zero
    sw $s6, 0x28($sp)
    addu $s6, $a2, $zero
    sw $s7, 0x2C($sp)
    addu $s7, $a3, $zero
    sw $s4, 0x20($sp)
    ori $s4, $zero, 0xFFFF
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $fp, 0x30($sp)
    addiu $fp, $zero, -0x40
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $s3, $zero
    sw $ra, 0x34($sp)
    sw $s0, 0x10($sp)
.L800B0F50:
    addu $v0, $s3, $s1
    lbu $v1, 0x88($v0)
    nop
    and $v0, $v1, $fp
    bne $v0, $s5, .L800B0FB4
     nop
    beq $s6, $zero, .L800B0F78
     andi $s0, $v1, 0x3F
    j .L800B0F90
     ori $s0, $zero, 0x100
.L800B0F78:
    mult $s0, $s7
    mflo $v0
    bgez $v0, .L800B0F90
     sra $s0, $v0, 8
    addiu $v0, $v0, 0xFF
    sra $s0, $v0, 8
.L800B0F90:
    jal BattleRandomByte
     nop
    andi $v0, $v0, 0x3F
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800B0FB8
     addiu $s1, $s1, 0x1
    lhu $s4, 0x8C($s2)
    j .L800B0FC8
     addu $v0, $s4, $zero
.L800B0FB4:
    addiu $s1, $s1, 0x1
.L800B0FB8:
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L800B0F50
     addiu $s2, $s2, 0x2
    addu $v0, $s4, $zero
.L800B0FC8:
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

# @routine battle 800B0FFC ShowBattleTextWithValues
# WHAT IT DOES: Queues a battle message with values to fill in.
# HOW: The filled text is kept with the battle messages; its number there, plus 256, goes into an animation record.
# Entry: the actor, the text, the colour, the values. Exit: nothing.
.section .text.ShowBattleTextWithValues, "ax", @progbits
.globl ShowBattleTextWithValues
ShowBattleTextWithValues:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addu $a0, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $s1, 0x14($sp)
    sw $ra, 0x1C($sp)
    jal GetUnpackedBattleText
     addu $s1, $a3, $zero
    addu $a0, $v0, $zero
    jal MakeBattleMessage
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x2
    addu $a2, $s2, $zero
    jal QueueAnimNote
     addiu $a3, $v0, 0x100
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800B1060 ShowBattleText
# WHAT IT DOES: Queues a battle message without values.
# HOW: Puts its number into an animation record that belongs to no actor.
# Entry: the text. Exit: nothing.
.section .text.ShowBattleText, "ax", @progbits
.globl ShowBattleText
ShowBattleText:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a3, $a0, $zero
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0x2
    jal QueueAnimNote
     ori $a2, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B108C QueueStatusRefresh
# WHAT IT DOES: Queues an animation record that brings the look of an actor's statuses up to date.
# HOW: Such a record has a kind of its own.
# Entry: the actor. Exit: nothing.
.section .text.QueueStatusRefresh, "ax", @progbits
.globl QueueStatusRefresh
QueueStatusRefresh:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    ori $a1, $zero, 0x5
    addu $a2, $zero, $zero
    jal QueueAnimNote
     addu $a3, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B10B4 IsActorNearDeath
# WHAT IT DOES: Tells whether an actor has at most a quarter of its HP.
# HOW: Compares with the maximum shifted right by two.
# Entry: the actor. Exit: 1 or 0.
.section .text.IsActorNearDeath, "ax", @progbits
.globl IsActorNearDeath
IsActorNearDeath:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lui $at, %hi(D_800F8410)
    addu $at, $at, $v1
    lw $v0, %lo(D_800F8410)($at)
    lui $at, %hi(D_800F840C)
    addu $at, $at, $v1
    lw $v1, %lo(D_800F840C)($at)
    srl $v0, $v0, 2
    sltu $v0, $v0, $v1
    jr $ra
     xori $v0, $v0, 0x1

# @routine battle 800B10F0 QueueSingleAnimation
# WHAT IT DOES: Queues an animation of one actor with itself as the only target.
# HOW: Fills one animation record without a camera and one target result.
# Entry: the actor, the animation, the command, the action, the argument, the flags of the result and the statuses
#        it shows. Exit: nothing.
.section .text.QueueSingleAnimation, "ax", @progbits
.globl QueueSingleAnimation
QueueSingleAnimation:
    addiu $sp, $sp, -0x38
    sw $s5, 0x24($sp)
    lw $s5, 0x48($sp)
    sw $s6, 0x28($sp)
    lw $s6, 0x4C($sp)
    sw $s7, 0x2C($sp)
    lw $s7, 0x50($sp)
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a2, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a3, $zero
    sw $ra, 0x30($sp)
    jal NewAnimRecord
     sw $s0, 0x10($sp)
    jal NewTargetResult
     addu $s0, $v0, $zero
    ori $v1, $zero, 0x1
    sb $v1, 0x1($s0)
    addiu $v1, $zero, -0x1
    sh $v1, 0x8($s0)
    ori $v1, $zero, 0x33
    sb $s1, 0x0($s0)
    sb $s2, 0x5($s0)
    sb $s3, 0x3($s0)
    sb $s4, 0x2($s0)
    sb $zero, 0x4($s0)
    sh $s5, 0x6($s0)
    sb $s1, 0x0($v0)
    sb $s1, 0x1($v0)
    sb $v1, 0x2($v0)
    sh $s6, 0x4($v0)
    jal EndTargetResults
     sw $s7, 0x8($v0)
    lw $ra, 0x30($sp)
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

# @routine battle 800B11B4 FindSceneAttackIndex
# WHAT IT DOES: Finds the place of an attack in the attack list of the scene.
# HOW: Looks through the 32 numbers; an attack that is not there is reported as error 32.
# Entry: the attack. Exit: its place, 32 when it is missing.
.section .text.FindSceneAttackIndex, "ax", @progbits
.globl FindSceneAttackIndex
FindSceneAttackIndex:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $v1, %hi(D_800F64EC)
    addiu $v1, $v1, %lo(D_800F64EC)
    sw $ra, 0x14($sp)
.L800B11CC:
    lhu $v0, 0x0($v1)
    nop
    beq $v0, $a0, .L800B11F0
     ori $v0, $zero, 0x20
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x20
    bne $v0, $zero, .L800B11CC
     addiu $v1, $v1, 0x2
    ori $v0, $zero, 0x20
.L800B11F0:
    bne $s0, $v0, .L800B1204
     addu $v0, $s0, $zero
    jal BattleErrorSet
     ori $a0, $zero, 0x20
    addu $v0, $s0, $zero
.L800B1204:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B1218 ApplyStatBonus
# WHAT IT DOES: Changes a value by the bonus an actor has won or lost in battle.
# HOW: The bonus is a percentage that is added.
# Entry: the actor, the value, which of its eight bonuses. Exit: the changed value.
.section .text.ApplyStatBonus, "ax", @progbits
.globl ApplyStatBonus
ApplyStatBonus:
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(D_800F5BD8)
    addiu $v1, $v1, %lo(D_800F5BD8)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a2
    lb $v1, 0x0($v0)
    nop
    mult $a1, $v1
    mflo $v1
    lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $a3
    sra $v0, $a3, 5
    subu $v0, $v0, $v1
    jr $ra
     addu $v0, $a1, $v0

# @routine battle 800B1268 ChangeStatBonus
# WHAT IT DOES: Changes the bonuses of an actor within their limits.
# HOW: Each bit of the mask stands for a bonus. None goes beyond 100 percent up or down.
# Entry: the actor, the change, the mask. Exit: nothing.
.section .text.ChangeStatBonus, "ax", @progbits
.globl ChangeStatBonus
ChangeStatBonus:
    addu $a3, $zero, $zero
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(D_800F5BD8)
    addiu $v1, $v1, %lo(D_800F5BD8)
    addu $a0, $v0, $v1
.L800B1284:
    srav $v0, $a2, $a3
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B12C4
     nop
    lb $v0, 0x0($a0)
    nop
    addu $v1, $v0, $a1
    slti $v0, $v1, 0x65
    bne $v0, $zero, .L800B12B4
     slti $v0, $v1, -0x64
    ori $v1, $zero, 0x64
    slti $v0, $v1, -0x64
.L800B12B4:
    beq $v0, $zero, .L800B12C0
     nop
    addiu $v1, $zero, -0x64
.L800B12C0:
    sb $v1, 0x0($a0)
.L800B12C4:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x8
    bne $v0, $zero, .L800B1284
     addiu $a0, $a0, 0x1
    jr $ra
     nop

# @routine battle 800B12DC IsFrontOrBackAttack
# WHAT IT DOES: Tells whether the battle is a normal, preemptive or back attack, in which the sides face each other.
# HOW: These are the types 0 to 2.
# Entry: nothing. Exit: 1 or 0.
.section .text.IsFrontOrBackAttack, "ax", @progbits
.globl IsFrontOrBackAttack
IsFrontOrBackAttack:
    lui $a0, %hi(D_800F7DC8)
    lhu $a0, %lo(D_800F7DC8)($a0)
    nop
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L800B12FC
     addu $v1, $zero, $zero
    nor $v0, $zero, $a0
    srl $v1, $v0, 31
.L800B12FC:
    jr $ra
     addu $v0, $v1, $zero

# @routine battle 800B1304 CancelActorActions
# WHAT IT DOES: Strikes the queued actions of an actor from a given priority on.
# HOW: Leaves the entries in the queue and takes the actor out of them.
# Entry: the actor, the priority. Exit: nothing.
.section .text.CancelActorActions, "ax", @progbits
.globl CancelActorActions
CancelActorActions:
    ori $t1, $zero, 0xFF
    addiu $t0, $zero, -0x1
    lui $v1, %hi(D_800F6936)
    addiu $v1, $v1, %lo(D_800F6936)
    addu $a2, $zero, $zero
    addiu $a3, $v1, 0x200
.L800B131C:
    lb $v0, 0x0($v1)
    nop
    bne $v0, $a0, .L800B1350
     nop
    lui $at, %hi(D_800F6934)
    addu $at, $at, $a2
    lbu $v0, %lo(D_800F6934)($at)
    nop
    beq $v0, $t1, .L800B1350
     slt $v0, $v0, $a1
    bne $v0, $zero, .L800B1350
     nop
    sb $t0, 0x0($v1)
.L800B1350:
    addiu $v1, $v1, 0x8
    slt $v0, $v1, $a3
    bne $v0, $zero, .L800B131C
     addiu $a2, $a2, 0x8
    jr $ra
     nop
