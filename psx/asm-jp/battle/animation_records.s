# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B6D6C RunAnimRecords
# WHAT IT DOES: Plays the list of steps of an action one after the other and draws the pictures meanwhile.
# HOW: The kind of a step says what happens: a flash, a movement with its targets, a text, a change of size, the look
#      of statuses. A step with a movement ends when the show is idle again. The list ends at the actor -1.
# Entry: nothing. Exit: nothing; the list can be written anew.
.section .text.RunAnimRecords, "ax", @progbits
.globl RunAnimRecords
RunAnimRecords:
    lui $a0, %hi(animRecordPlace)
    lbu $a0, %lo(animRecordPlace)($a0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(animRecords)
    addiu $at, $at, %lo(animRecords)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800B772C
     sll $v0, $a0, 1
    lui $s4, 0x1F80
    ori $s4, $s4, 0x4
    lui $s3, 0x1F80
    ori $s3, $s3, 0x8
    addiu $s1, $zero, -0x1
    lui $s5, %hi(animRecords)
    addiu $s5, $s5, %lo(animRecords)
    ori $s2, $zero, 0x1
.L800B6DDC:
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80163B95)
    addiu $at, $at, %lo(D_80163B95)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L800B76F8
     sll $v0, $v1, 2
    lui $at, %hi(D_800A05FC)
    addiu $at, $at, %lo(D_800A05FC)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B6E20:
    lui $v1, %hi(animRecordPlace)
    lbu $v1, %lo(animRecordPlace)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(animRecords)
    addiu $at, $at, %lo(animRecords)
    addu $at, $at, $v0
    lb $a0, 0x0($at)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D1E)
    addiu $at, $at, %lo(D_80151D1E)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    ori $v1, $v1, 0x20
    lui $at, %hi(D_80151D1E)
    addiu $at, $at, %lo(D_80151D1E)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v0, %hi(animRecordPlace)
    lbu $v0, %lo(animRecordPlace)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $at, %hi(animRecords)
    addiu $at, $at, %lo(animRecords)
    addu $at, $at, $a0
    lb $v1, 0x0($at)
    lui $at, %hi(animRecords)
    addiu $at, $at, %lo(animRecords)
    addu $at, $at, $a0
    lb $a0, 0x0($at)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v1, $v1, 4
    lui $at, %hi(D_80163ABC)
    addiu $at, $at, %lo(D_80163ABC)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    sll $v0, $v0, 2
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x10
    beq $v1, $v0, .L800B6F74
     ori $v0, $zero, 0x20
    beq $v1, $v0, .L800B6F74
     sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151CF8)
    addiu $at, $at, %lo(D_80151CF8)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800B6F74:
    jal DrawBattleShowFrame
     nop
    j .L800B76E0
     nop
.L800B6F84:
    lui $a0, %hi(FadeToBlackTask)
    addiu $a0, $a0, %lo(FadeToBlackTask)
    jal StartDrawTask
     nop
    jal DrawBattleShowFrame
     nop
    j .L800B76E0
     nop
.L800B6FA4:
    lui $v0, %hi(animRecordPlace)
    lbu $v0, %lo(animRecordPlace)($v0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_80163B9A)
    addiu $at, $at, %lo(D_80163B9A)
    addu $at, $at, $v1
    lh $a0, 0x0($at)
    lui $at, %hi(D_80163B99)
    addiu $at, $at, %lo(D_80163B99)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    lui $at, %hi(D_80163B97)
    addiu $at, $at, %lo(D_80163B97)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    lui $at, %hi(D_80163B96)
    addiu $at, $at, %lo(D_80163B96)
    addu $at, $at, $v1
    lbu $a3, 0x0($at)
    jal QueueBattleMessage
     nop
    jal DrawBattleShowFrame
     nop
    j .L800B76E0
     nop
.L800B7014:
    lui $v0, %hi(battleShowIdle)
    lbu $v0, %lo(battleShowIdle)($v0)
    nop
    beq $v0, $zero, .L800B76C4
     nop
    lui $v0, %hi(animRecordPlace)
    lbu $v0, %lo(animRecordPlace)($v0)
    lui $at, %hi(battleShowIdle)
    sb $zero, %lo(battleShowIdle)($at)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_80163B99)
    addiu $at, $at, %lo(D_80163B99)
    addu $at, $at, $v1
    lb $v0, 0x0($at)
    nop
    sll $v0, $v0, 8
    sw $v0, 0x0($s4)
    lui $at, %hi(animRecords)
    addiu $at, $at, %lo(animRecords)
    addu $at, $at, $v1
    lb $a0, 0x0($at)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    lui $a0, %hi(ScaleActorTask)
    addiu $a0, $a0, %lo(ScaleActorTask)
    jal StartEffectTask
     sw $v0, 0x0($s3)
    lw $a1, 0x0($s4)
    lw $a0, 0x0($s3)
    addu $a2, $v0, $zero
    slt $v0, $a1, $a0
    beq $v0, $zero, .L800B70F8
     nop
    lui $v1, %hi(animRecordPlace)
    lbu $v1, %lo(animRecordPlace)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80163B9A)
    addiu $at, $at, %lo(D_80163B9A)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    j .L800B7124
     subu $v0, $a0, $a1
.L800B70F8:
    lui $v1, %hi(animRecordPlace)
    lbu $v1, %lo(animRecordPlace)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80163B9A)
    addiu $at, $at, %lo(D_80163B9A)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    subu $v0, $a1, $a0
.L800B7124:
    div $zero, $v0, $v1
    bne $v1, $zero, .L800B7134
     nop
    break 7
.L800B7134:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800B714C
     lui $at, 0x8000
    bne $v0, $at, .L800B714C
     nop
    break 6
.L800B714C:
    mflo $v0
    sll $v1, $a2, 5
    lui $at, %hi(D_80162D76)
    addiu $at, $at, %lo(D_80162D76)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $v1, %hi(animRecordPlace)
    lbu $v1, %lo(animRecordPlace)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(animRecords)
    addiu $at, $at, %lo(animRecords)
    addu $at, $at, $v0
    lb $a0, 0x0($at)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D06)
    addiu $at, $at, %lo(D_80151D06)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v0, %hi(animRecordPlace)
    lbu $v0, %lo(animRecordPlace)($v0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(animRecords)
    addiu $at, $at, %lo(animRecords)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    sll $a0, $a2, 5
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    lui $at, %hi(D_80162D7A)
    addiu $at, $at, %lo(D_80162D7A)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80163B9A)
    addiu $at, $at, %lo(D_80163B9A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80162D78)
    addiu $at, $at, %lo(D_80162D78)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80163B9C)
    addiu $at, $at, %lo(D_80163B9C)
    addu $at, $at, $v1
    sh $s1, 0x0($at)
    j .L800B76C4
     nop
.L800B723C:
    lui $v0, %hi(battleShowIdle)
    lbu $v0, %lo(battleShowIdle)($v0)
    nop
    beq $v0, $zero, .L800B76C4
     nop
    lui $at, %hi(battleShowIdle)
    sb $zero, %lo(battleShowIdle)($at)
    jal StartRecordCamera
     nop
    lui $v1, %hi(animRecordPlace)
    lbu $v1, %lo(animRecordPlace)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800FADCD)
    addiu $at, $at, %lo(D_800FADCD)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(actingActor)
    sb $v0, %lo(actingActor)($at)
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
    lui $at, %hi(D_80151D06)
    addiu $at, $at, %lo(D_80151D06)
    addu $at, $at, $v0
    sb $s2, 0x0($at)
    jal BeginActorAction
     nop
    lui $v1, %hi(animRecordPlace)
    lbu $v1, %lo(animRecordPlace)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    lui $at, %hi(actionTargetCount)
    sb $zero, %lo(actionTargetCount)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(targetResults)
    addiu $at, $at, %lo(targetResults)
    addu $at, $at, $v0
    lb $v0, 0x0($at)
    nop
    beq $v0, $s1, .L800B73C4
     addiu $s0, $zero, -0x1
.L800B734C:
    jal AddActionTarget
     nop
    lui $v1, %hi(animRecordPlace)
    lbu $v1, %lo(animRecordPlace)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    addu $a0, $v0, $s5
    addiu $v1, $v1, 0x1
    sh $v1, 0xA($a0)
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(targetResults)
    addiu $at, $at, %lo(targetResults)
    addu $at, $at, $v0
    lb $v0, 0x0($at)
    nop
    bne $v0, $s0, .L800B734C
     nop
.L800B73C4:
    ori $v0, $zero, 0x1
    lui $at, %hi(actionEffectWaiting)
    sb $v0, %lo(actionEffectWaiting)($at)
    jal BuildTargetMasks
     nop
    j .L800B76C4
     nop
.L800B73E0:
    lui $v0, %hi(battleShowIdle)
    lbu $v0, %lo(battleShowIdle)($v0)
    nop
    beq $v0, $zero, .L800B76BC
     nop
    lui $at, %hi(battleShowIdle)
    sb $zero, %lo(battleShowIdle)($at)
    jal StartRecordCamera
     nop
    lui $v1, %hi(animRecordPlace)
    lbu $v1, %lo(animRecordPlace)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(animRecords)
    addiu $at, $at, %lo(animRecords)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(actingActor)
    sb $v0, %lo(actingActor)($at)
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
    lui $at, %hi(D_80151D1E)
    addiu $at, $at, %lo(D_80151D1E)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    ori $v1, $v1, 0x1
    lui $at, %hi(D_80151D1E)
    addiu $at, $at, %lo(D_80151D1E)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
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
    lui $at, %hi(D_80151D06)
    addiu $at, $at, %lo(D_80151D06)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    jal BeginActorAction
     nop
    lui $a1, %hi(animRecordPlace)
    lbu $a1, %lo(animRecordPlace)($a1)
    nop
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    lui $at, %hi(actionTargetCount)
    sb $zero, %lo(actionTargetCount)($at)
    j .L800B7690
     sll $v0, $v1, 1
.L800B7500:
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800FADCD)
    addiu $at, $at, %lo(D_800FADCD)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(hitSourceActor)
    sb $v0, %lo(hitSourceActor)($at)
    jal AddActionTarget
     nop
    lui $v0, %hi(actionTargetCount)
    lbu $v0, %lo(actionTargetCount)($v0)
    nop
    bne $v0, $s2, .L800B7624
     ori $v0, $zero, 0xF
    lui $v0, %hi(animRecordPlace)
    lbu $v0, %lo(animRecordPlace)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(targetResults)
    addiu $at, $at, %lo(targetResults)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $at, %hi(singleTargetActor)
    sb $v0, %lo(singleTargetActor)($at)
    lui $at, %hi(attackedActor)
    sb $v0, %lo(attackedActor)($at)
    lui $at, %hi(cameraSubject)
    sb $v0, %lo(cameraSubject)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 2
    lui $at, %hi(D_800FADCE)
    addiu $at, $at, %lo(D_800FADCE)
    addu $at, $at, $a0
    lb $v1, 0x0($at)
    ori $v0, $zero, 0x9
    bne $v1, $v0, .L800B7614
     nop
    lui $at, %hi(D_800FADCD)
    addiu $at, $at, %lo(D_800FADCD)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(attackedActor)
    sb $v0, %lo(attackedActor)($at)
.L800B7614:
    lui $at, %hi(severalTargets)
    sb $zero, %lo(severalTargets)($at)
    j .L800B7644
     nop
.L800B7624:
    lui $at, %hi(singleTargetActor)
    sb $v0, %lo(singleTargetActor)($at)
    lui $at, %hi(cameraSubject)
    sb $v0, %lo(cameraSubject)($at)
    lui $at, %hi(attackedActor)
    sb $v0, %lo(attackedActor)($at)
    lui $at, %hi(severalTargets)
    sb $s2, %lo(severalTargets)($at)
.L800B7644:
    lui $a1, %hi(animRecordPlace)
    lbu $a1, %lo(animRecordPlace)($a1)
    nop
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    addu $a0, $v0, $s5
    addiu $v1, $v1, 0x1
    sh $v1, 0xA($a0)
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
.L800B7690:
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(targetResults)
    addiu $at, $at, %lo(targetResults)
    addu $at, $at, $v0
    lb $v0, 0x0($at)
    nop
    bne $v0, $s1, .L800B7500
     sll $v0, $a1, 1
    jal BuildTargetMasks
     nop
.L800B76BC:
    lui $at, %hi(actionEffectWaiting)
    sb $zero, %lo(actionEffectWaiting)($at)
.L800B76C4:
    jal DrawBattleShowFrame
     nop
    lui $v0, %hi(battleShowIdle)
    lbu $v0, %lo(battleShowIdle)($v0)
    nop
    beq $v0, $zero, .L800B76F8
     nop
.L800B76E0:
    lui $v0, %hi(animRecordPlace)
    lbu $v0, %lo(animRecordPlace)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(animRecordPlace)
    sb $v0, %lo(animRecordPlace)($at)
.L800B76F8:
    lui $a0, %hi(animRecordPlace)
    lbu $a0, %lo(animRecordPlace)($a0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(animRecords)
    addiu $at, $at, %lo(animRecords)
    addu $at, $at, $v0
    lb $v0, 0x0($at)
    nop
    bne $v0, $s1, .L800B6DDC
     sll $v0, $a0, 1
.L800B772C:
    lui $at, %hi(animRecordPlace)
    sb $zero, %lo(animRecordPlace)($at)
    jal DrawBattleShowFrame
     nop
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

# @table battle 800A05FC D_800A05FC
.section .rodata.D_800A05FC, "a", @progbits
.globl D_800A05FC
D_800A05FC:
    .word .L800B6F84
    .word .L800B73E0
    .word .L800B6FA4
    .word .L800B723C
    .word .L800B7014
    .word .L800B6E20

# @routine battle 800B7764 BeginActorAction
# WHAT IT DOES: Gives the actor at work the animation, the command and the action of the current step.
# HOW: In a back attack the party, in a preemptive one the enemies turn round as soon as they act.
# Entry: nothing. Exit: nothing; the list of targets is empty.
.section .text.BeginActorAction, "ax", @progbits
.globl BeginActorAction
BeginActorAction:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(shownFormation)
    lbu $v1, %lo(shownFormation)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800B77D0
     sw $ra, 0x10($sp)
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    nop
    sltiu $v0, $a0, 0x4
    beq $v0, $zero, .L800B77D0
     sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    ori $v0, $zero, 0x800
    lui $at, %hi(D_80151CF8)
    addiu $at, $at, %lo(D_80151CF8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800B77D0:
    lui $v1, %hi(shownFormation)
    lbu $v1, %lo(shownFormation)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800B7838
     nop
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    nop
    sltiu $v0, $a0, 0x4
    bne $v0, $zero, .L800B7838
     sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    ori $v0, $zero, 0x800
    lui $at, %hi(D_80151CF8)
    addiu $at, $at, %lo(D_80151CF8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800B7838:
    lui $v0, %hi(animRecordPlace)
    lbu $v0, %lo(animRecordPlace)($v0)
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lui $at, %hi(D_80163B99)
    addiu $at, $at, %lo(D_80163B99)
    addu $at, $at, $a2
    lbu $a1, 0x0($at)
    sll $v0, $v0, 2
    sll $a1, $a1, 24
    sra $a1, $a1, 24
    lui $at, %hi(D_80151CE2)
    addiu $at, $at, %lo(D_80151CE2)
    addu $at, $at, $v0
    sh $a1, 0x0($at)
    lui $at, %hi(D_80163B96)
    addiu $at, $at, %lo(D_80163B96)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    nop
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    lui $a1, %hi(animRecordPlace)
    lbu $a1, %lo(animRecordPlace)($a1)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80163B97)
    addiu $at, $at, %lo(D_80163B97)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    sll $v1, $v1, 2
    lui $at, %hi(D_80151D03)
    addiu $at, $at, %lo(D_80151D03)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $v0, %hi(actingActor)
    lbu $v0, %lo(actingActor)($v0)
    lui $a0, %hi(animRecordPlace)
    lbu $a0, %lo(animRecordPlace)($a0)
    lui $at, %hi(hitsShown)
    sb $zero, %lo(hitsShown)($at)
    lui $at, %hi(keepAttackerTurned)
    sb $zero, %lo(keepAttackerTurned)($at)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80163B9A)
    addiu $at, $at, %lo(D_80163B9A)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $v1, $v1, 2
    lui $at, %hi(D_8015163A)
    addiu $at, $at, %lo(D_8015163A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal ClearActionTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B798C ClearActionTargets
# WHAT IT DOES: Empties the list of targets of the action that is shown.
# HOW: Clears all 78 places.
# Entry: nothing. Exit: nothing.
.section .text.ClearActionTargets, "ax", @progbits
.globl ClearActionTargets
ClearActionTargets:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0xFF
    addu $v1, $zero, $zero
.L800B7998:
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $a0
    sb $a1, 0x0($at)
    lui $at, %hi(targetLooks)
    addiu $at, $at, %lo(targetLooks)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_801640BE)
    addiu $at, $at, %lo(D_801640BE)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_801640C0)
    addiu $at, $at, %lo(D_801640C0)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x4E
    bne $v0, $zero, .L800B7998
     addiu $v1, $v1, 0x8
    jr $ra
     nop

# @routine battle 800B79F0 AddActionTarget
# WHAT IT DOES: Adds a target to the action that is shown, with what happens to it.
# HOW: Copies the result of the target and the numbers of its hit; they are shown when the hit is seen.
# Entry: nothing; the current step points at the result. Exit: nothing; there is one target more.
.section .text.AddActionTarget, "ax", @progbits
.globl AddActionTarget
AddActionTarget:
    lui $v1, %hi(animRecordPlace)
    lbu $v1, %lo(animRecordPlace)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    lui $a0, %hi(actionTargetCount)
    lbu $a0, %lo(actionTargetCount)($a0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(targetResults)
    addiu $at, $at, %lo(targetResults)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    sll $v0, $a0, 3
    lui $at, %hi(targetLooks)
    addiu $at, $at, %lo(targetLooks)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $a0
    sb $v1, 0x0($at)
    lui $v1, %hi(animRecordPlace)
    lbu $v1, %lo(animRecordPlace)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a3, $v0, 2
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    lui $a2, %hi(actionTargetCount)
    lbu $a2, %lo(actionTargetCount)($a2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800FADD0)
    addiu $at, $at, %lo(D_800FADD0)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $a0, $a2, 3
    lui $at, %hi(D_801640BE)
    addiu $at, $at, %lo(D_801640BE)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800FADD4)
    addiu $at, $at, %lo(D_800FADD4)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_801640C0)
    addiu $at, $at, %lo(D_801640C0)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    lui $at, %hi(targetLooks)
    addiu $at, $at, %lo(targetLooks)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lui $at, %hi(D_800FADCE)
    addiu $at, $at, %lo(D_800FADCE)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    sll $a1, $a1, 24
    sra $a1, $a1, 24
    lui $at, %hi(D_80151CE4)
    addiu $at, $at, %lo(D_80151CE4)
    addu $at, $at, $v0
    sh $a1, 0x0($at)
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    sll $a0, $a2, 1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800FADCF)
    addiu $at, $at, %lo(D_800FADCF)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    addu $a0, $a0, $a2
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_800FA33A)
    addiu $at, $at, %lo(D_800FA33A)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $a0, $a0, 2
    lui $at, %hi(pendingHits)
    addiu $at, $at, %lo(pendingHits)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800FADCF)
    addiu $at, $at, %lo(D_800FADCF)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_800FA33C)
    addiu $at, $at, %lo(D_800FA33C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_800F9DEA)
    addiu $at, $at, %lo(D_800F9DEA)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800FADCF)
    addiu $at, $at, %lo(D_800FADCF)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    lui $at, %hi(D_800F9DF0)
    addiu $at, $at, %lo(D_800F9DF0)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $a3
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_800F9DF2)
    addiu $at, $at, %lo(D_800F9DF2)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800FADCF)
    addiu $at, $at, %lo(D_800FADCF)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800B7D04
     sll $v0, $v1, 3
    addiu $v0, $zero, -0x1
    lui $at, %hi(D_800F9DEC)
    addiu $at, $at, %lo(D_800F9DEC)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    j .L800B7D80
     nop
.L800B7D04:
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_800FA342)
    addiu $at, $at, %lo(D_800FA342)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_800F9DEC)
    addiu $at, $at, %lo(D_800F9DEC)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80163B9E)
    addiu $at, $at, %lo(D_80163B9E)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800FADCF)
    addiu $at, $at, %lo(D_800FADCF)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_800FA344)
    addiu $at, $at, %lo(D_800FA344)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
.L800B7D80:
    nop
    lui $at, %hi(D_800F9DEE)
    addiu $at, $at, %lo(D_800F9DEE)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $v0, %hi(actionTargetCount)
    lbu $v0, %lo(actionTargetCount)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(actionTargetCount)
    sb $v0, %lo(actionTargetCount)($at)
    jr $ra
     nop

# @routine battle 800B7DB4 BuildTargetMasks
# WHAT IT DOES: Makes a mask of all targets, and one for each thing that can happen to them.
# HOW: Goes through the list of targets and their flags.
# Entry: nothing. Exit: nothing; the seven masks are set.
.section .text.BuildTargetMasks, "ax", @progbits
.globl BuildTargetMasks
BuildTargetMasks:
    addiu $sp, $sp, -0x8
    lui $v0, %hi(actionTargetCount)
    lbu $v0, %lo(actionTargetCount)($v0)
    lui $at, %hi(magicBarrierTargets)
    sh $zero, %lo(magicBarrierTargets)($at)
    lui $at, %hi(barrierHalvedTargets)
    sh $zero, %lo(barrierHalvedTargets)($at)
    lui $at, %hi(statusChangeTargets)
    sh $zero, %lo(statusChangeTargets)($at)
    lui $at, %hi(deathTargets)
    sh $zero, %lo(deathTargets)($at)
    lui $at, %hi(barrier_targets)
    sh $zero, %lo(barrier_targets)($at)
    lui $at, %hi(hitTargetMask)
    sh $zero, %lo(hitTargetMask)($at)
    lui $at, %hi(actionTargets)
    sh $zero, %lo(actionTargets)($at)
    blez $v0, .L800B7F60
     addu $t0, $zero, $zero
    ori $a3, $zero, 0x1
    lui $a1, %hi(targetLooks)
    addiu $a1, $a1, %lo(targetLooks)
    addiu $a2, $a1, 0x2
.L800B7E10:
    lbu $v0, 0x0($a1)
    lui $a0, %hi(actionTargets)
    lhu $a0, %lo(actionTargets)($a0)
    lhu $v1, 0x0($a2)
    sllv $v0, $a3, $v0
    or $v0, $v0, $a0
    andi $v1, $v1, 0x1
    lui $at, %hi(actionTargets)
    sh $v0, %lo(actionTargets)($at)
    beq $v1, $zero, .L800B7E58
     nop
    lbu $v0, 0x0($a1)
    lui $v1, %hi(hitTargetMask)
    lhu $v1, %lo(hitTargetMask)($v1)
    sllv $v0, $a3, $v0
    or $v0, $v0, $v1
    lui $at, %hi(hitTargetMask)
    sh $v0, %lo(hitTargetMask)($at)
.L800B7E58:
    lhu $v0, 0x0($a2)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B7E88
     nop
    lbu $v0, 0x0($a1)
    lui $v1, %hi(barrier_targets)
    lhu $v1, %lo(barrier_targets)($v1)
    sllv $v0, $a3, $v0
    or $v0, $v0, $v1
    lui $at, %hi(barrier_targets)
    sh $v0, %lo(barrier_targets)($at)
.L800B7E88:
    lhu $v0, 0x0($a2)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800B7EB8
     nop
    lbu $v0, 0x0($a1)
    lui $v1, %hi(deathTargets)
    lhu $v1, %lo(deathTargets)($v1)
    sllv $v0, $a3, $v0
    or $v0, $v0, $v1
    lui $at, %hi(deathTargets)
    sh $v0, %lo(deathTargets)($at)
.L800B7EB8:
    lhu $v0, 0x0($a2)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800B7EE8
     nop
    lbu $v0, 0x0($a1)
    lui $v1, %hi(statusChangeTargets)
    lhu $v1, %lo(statusChangeTargets)($v1)
    sllv $v0, $a3, $v0
    or $v0, $v0, $v1
    lui $at, %hi(statusChangeTargets)
    sh $v0, %lo(statusChangeTargets)($at)
.L800B7EE8:
    lhu $v0, 0x0($a2)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800B7F18
     nop
    lbu $v0, 0x0($a1)
    lui $v1, %hi(barrierHalvedTargets)
    lhu $v1, %lo(barrierHalvedTargets)($v1)
    sllv $v0, $a3, $v0
    or $v0, $v0, $v1
    lui $at, %hi(barrierHalvedTargets)
    sh $v0, %lo(barrierHalvedTargets)($at)
.L800B7F18:
    lhu $v0, 0x0($a2)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800B7F48
     addiu $a2, $a2, 0x8
    lbu $v0, 0x0($a1)
    lui $v1, %hi(magicBarrierTargets)
    lhu $v1, %lo(magicBarrierTargets)($v1)
    sllv $v0, $a3, $v0
    or $v0, $v0, $v1
    lui $at, %hi(magicBarrierTargets)
    sh $v0, %lo(magicBarrierTargets)($at)
.L800B7F48:
    lui $v0, %hi(actionTargetCount)
    lbu $v0, %lo(actionTargetCount)($v0)
    addiu $t0, $t0, 0x1
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800B7E10
     addiu $a1, $a1, 0x8
.L800B7F60:
    addiu $sp, $sp, 0x8
    jr $ra
     nop
