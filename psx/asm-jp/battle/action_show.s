# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800A2EFC SaveAnimQueuePlace
# WHAT IT DOES: Remembers how long the lists of steps and hits are.
# HOW: Copies both counts.
# Entry: nothing. Exit: nothing; sets savedAnimRecordCount and savedTargetResultCount.
.section .text.SaveAnimQueuePlace, "ax", @progbits
.globl SaveAnimQueuePlace
SaveAnimQueuePlace:
    lui $v0, %hi(animRecordCount)
    lw $v0, %lo(animRecordCount)($v0)
    lui $v1, %hi(targetResultCount)
    lw $v1, %lo(targetResultCount)($v1)
    lui $at, %hi(savedAnimRecordCount)
    sw $v0, %lo(savedAnimRecordCount)($at)
    lui $at, %hi(savedTargetResultCount)
    sw $v1, %lo(savedTargetResultCount)($at)
    jr $ra
     nop

# @routine battle 800A2F24 RestoreAnimQueuePlace
# WHAT IT DOES: Takes back all steps and hits added since the lengths were remembered.
# HOW: Copies both counts back.
# Entry: nothing. Exit: nothing.
.section .text.RestoreAnimQueuePlace, "ax", @progbits
.globl RestoreAnimQueuePlace
RestoreAnimQueuePlace:
    lui $v0, %hi(savedAnimRecordCount)
    lw $v0, %lo(savedAnimRecordCount)($v0)
    lui $v1, %hi(savedTargetResultCount)
    lw $v1, %lo(savedTargetResultCount)($v1)
    lui $at, %hi(animRecordCount)
    sw $v0, %lo(animRecordCount)($at)
    lui $at, %hi(targetResultCount)
    sw $v1, %lo(targetResultCount)($at)
    jr $ra
     nop

# @routine battle 800A2F4C NewAnimRecord
# WHAT IT DOES: Gives a new step at the end of the show.
# HOW: Its hits begin where the list of hits ends now. A full list gives an error and the last entry again.
# Entry: nothing. Exit: the step.
.section .text.NewAnimRecord, "ax", @progbits
.globl NewAnimRecord
NewAnimRecord:
    lui $v1, %hi(animRecordCount)
    lw $v1, %lo(animRecordCount)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(animRecords)
    addiu $v1, $v1, %lo(animRecords)
    addu $s0, $v0, $v1
    sb $zero, 0x3($s0)
    sb $zero, 0x2($s0)
    lui $v0, %hi(targetResultCount)
    lw $v0, %lo(targetResultCount)($v0)
    lui $v1, %hi(animRecordCount)
    lw $v1, %lo(animRecordCount)($v1)
    sh $v0, 0xA($s0)
    slti $v0, $v1, 0x40
    beq $v0, $zero, .L800A2FB0
     addiu $v0, $v1, 0x1
    lui $at, %hi(animRecordCount)
    sw $v0, %lo(animRecordCount)($at)
    j .L800A2FBC
     addu $v0, $s0, $zero
.L800A2FB0:
    jal BattleErrorSet
     ori $a0, $zero, 0x28
    addu $v0, $s0, $zero
.L800A2FBC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A2FD0 NewTargetResult
# WHAT IT DOES: Gives a new hit at the end of the list of hits.
# HOW: It has no numbers yet. A full list gives an error and the last entry again.
# Entry: nothing. Exit: the hit.
.section .text.NewTargetResult, "ax", @progbits
.globl NewTargetResult
NewTargetResult:
    lui $v1, %hi(targetResultCount)
    lw $v1, %lo(targetResultCount)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(targetResults)
    addiu $v1, $v1, %lo(targetResults)
    addu $s0, $v0, $v1
    addiu $v0, $zero, -0x1
    sb $v0, 0x3($s0)
    lui $v1, %hi(targetResultCount)
    lw $v1, %lo(targetResultCount)($v1)
    nop
    slti $v0, $v1, 0x80
    beq $v0, $zero, .L800A302C
     addiu $v0, $v1, 0x1
    lui $at, %hi(targetResultCount)
    sw $v0, %lo(targetResultCount)($at)
    j .L800A3038
     addu $v0, $s0, $zero
.L800A302C:
    jal BattleErrorSet
     ori $a0, $zero, 0x28
    addu $v0, $s0, $zero
.L800A3038:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A304C KeepLastKillFlag
# WHAT IT DOES: Lets each unit fall only once in a show, at the last hit that kills it.
# HOW: Walks the hits and remembers the last fatal one of each unit; when another comes, the mark of the
#      one before is taken away.
# Entry: nothing. Exit: nothing.
.section .text.KeepLastKillFlag, "ax", @progbits
.globl KeepLastKillFlag
KeepLastKillFlag:
    addiu $sp, $sp, -0x30
    addiu $v1, $zero, -0x1
    ori $a0, $zero, 0x9
    addiu $v0, $sp, 0x24
.L800A305C:
    sw $v1, 0x0($v0)
    addiu $a0, $a0, -0x1
    bgez $a0, .L800A305C
     addiu $v0, $v0, -0x4
    lui $v0, %hi(targetResultCount)
    lw $v0, %lo(targetResultCount)($v0)
    nop
    blez $v0, .L800A3110
     addu $a0, $zero, $zero
    addiu $a3, $zero, -0x1
    addu $t0, $v0, $zero
    addu $a1, $zero, $zero
.L800A308C:
    lui $at, %hi(targetResults)
    addu $at, $at, $a1
    lb $v1, %lo(targetResults)($at)
    nop
    beq $v1, $a3, .L800A3100
     nop
    lui $at, %hi(D_800FADD0)
    addu $at, $at, $a1
    lhu $v0, %lo(D_800FADD0)($at)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800A3100
     sll $v0, $v1, 2
    addu $a2, $v0, $sp
    lw $v0, 0x0($a2)
    nop
    beq $v0, $a3, .L800A30FC
     sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_800FADD0)
    addu $at, $at, $v1
    lhu $v0, %lo(D_800FADD0)($at)
    nop
    andi $v0, $v0, 0xFFFB
    lui $at, %hi(D_800FADD0)
    addu $at, $at, $v1
    sh $v0, %lo(D_800FADD0)($at)
.L800A30FC:
    sw $a0, 0x0($a2)
.L800A3100:
    addiu $a0, $a0, 0x1
    slt $v0, $a0, $t0
    bne $v0, $zero, .L800A308C
     addiu $a1, $a1, 0xC
.L800A3110:
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800A311C NewDamageRecord
# WHAT IT DOES: Gives a hit its record of numbers.
# HOW: The records are used in a ring of 128. The new HP and MP start as unknown.
# Entry: the hit. Exit: the record.
.section .text.NewDamageRecord, "ax", @progbits
.globl NewDamageRecord
NewDamageRecord:
    lbu $a1, 0x0($a0)
    lui $v1, %hi(nextDamageRecord)
    lw $v1, %lo(nextDamageRecord)($v1)
    sll $a1, $a1, 24
    sra $a1, $a1, 24
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    sb $v1, 0x3($a0)
    lui $v1, %hi(damageRecords)
    addiu $v1, $v1, %lo(damageRecords)
    addu $v0, $v0, $v1
    lui $v1, %hi(nextDamageRecord)
    lw $v1, %lo(nextDamageRecord)($v1)
    ori $a0, $zero, 0xFFFF
    sh $a1, 0x0($v0)
    sh $a0, 0x6($v0)
    sh $a0, 0x8($v0)
    addiu $v1, $v1, 0x1
    andi $v1, $v1, 0x7F
    lui $at, %hi(nextDamageRecord)
    sw $v1, %lo(nextDamageRecord)($at)
    jr $ra
     nop

# @routine battle 800A317C EndTargetResults
# WHAT IT DOES: Ends the hits of a step.
# HOW: Adds a hit with nobody in it.
# Entry: nothing. Exit: nothing.
.section .text.EndTargetResults, "ax", @progbits
.globl EndTargetResults
EndTargetResults:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal NewTargetResult
     nop
    addiu $v1, $zero, -0x1
    lw $ra, 0x10($sp)
    sb $v1, 0x0($v0)
    jr $ra
     addiu $sp, $sp, 0x18

# @routine battle 800A31A0 QueueAnimNote
# WHAT IT DOES: Adds a step without hits to the show.
# HOW: Fills a new entry; it has no camera.
# Entry: the unit, the kind of step, what it shows, a value. Exit: nothing.
.section .text.QueueAnimNote, "ax", @progbits
.globl QueueAnimNote
QueueAnimNote:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $s3, 0x1C($sp)
    sw $ra, 0x20($sp)
    jal NewAnimRecord
     addu $s3, $a3, $zero
    addiu $v1, $zero, -0x1
    sb $s0, 0x0($v0)
    sb $s1, 0x1($v0)
    sb $s2, 0x5($v0)
    sh $s3, 0x6($v0)
    sh $v1, 0x8($v0)
    sh $v1, 0xA($v0)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800A3208 SetLastAnimRecordAction
# WHAT IT DOES: Sets two bytes of the newest step: for a text, how long it stays and how.
# HOW: Nothing happens when the show is empty.
# Entry: the two values. Exit: nothing.
.section .text.SetLastAnimRecordAction, "ax", @progbits
.globl SetLastAnimRecordAction
SetLastAnimRecordAction:
    lui $v1, %hi(animRecordCount)
    lw $v1, %lo(animRecordCount)($v1)
    nop
    beq $v1, $zero, .L800A3238
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_80163B88)
    addiu $v1, $v1, %lo(D_80163B88)
    addu $v0, $v0, $v1
    sb $a0, 0x3($v0)
    sb $a1, 0x2($v0)
.L800A3238:
    jr $ra
     nop

# @routine battle 800A3240 ClearLastAnimRecordCamera
# WHAT IT DOES: Takes the camera away from the newest step.
# HOW: Nothing happens when the show is empty.
# Entry: nothing. Exit: nothing.
.section .text.ClearLastAnimRecordCamera, "ax", @progbits
.globl ClearLastAnimRecordCamera
ClearLastAnimRecordCamera:
    lui $v0, %hi(animRecordCount)
    lw $v0, %lo(animRecordCount)($v0)
    nop
    beq $v0, $zero, .L800A3270
     addiu $v0, $v0, -0x1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addiu $v0, $zero, -0x1
    lui $at, %hi(D_80163B9C)
    addu $at, $at, $v1
    sh $v0, %lo(D_80163B9C)($at)
.L800A3270:
    jr $ra
     nop

# @routine battle 800A3278 ClearAnimQueue
# WHAT IT DOES: Empties the show.
# HOW: Clears both counts and ends the list at its first step.
# Entry: nothing. Exit: nothing.
.section .text.ClearAnimQueue, "ax", @progbits
.globl ClearAnimQueue
ClearAnimQueue:
    addiu $v0, $zero, -0x1
    lui $at, %hi(animRecordCount)
    sw $zero, %lo(animRecordCount)($at)
    lui $at, %hi(targetResultCount)
    sw $zero, %lo(targetResultCount)($at)
    lui $at, %hi(animRecords)
    sb $v0, %lo(animRecords)($at)
    jr $ra
     nop

# @routine battle 800A329C DropLastAnimRecord
# WHAT IT DOES: Takes back the newest step. Nothing is known to call it.
# HOW: Lowers the count when there is one.
# Entry: nothing. Exit: nothing.
.section .text.DropLastAnimRecord, "ax", @progbits
.globl DropLastAnimRecord
DropLastAnimRecord:
    lui $v0, %hi(animRecordCount)
    lw $v0, %lo(animRecordCount)($v0)
    nop
    beq $v0, $zero, .L800A32B8
     addiu $v0, $v0, -0x1
    lui $at, %hi(animRecordCount)
    sw $v0, %lo(animRecordCount)($at)
.L800A32B8:
    jr $ra
     nop

# @routine battle 800A32C0 UpdateGaugeWait
# WHAT IT DOES: Tells the menu whether the battle is busy with a show.
# HOW: Only in the modes where time waits. When a unit's own turn begins the menu learns whether more of
#      them are queued; when the show is empty it is told only if it was busy before.
# Entry: 0 when nothing is shown. Exit: nothing.
.section .text.UpdateGaugeWait, "ax", @progbits
.globl UpdateGaugeWait
UpdateGaugeWait:
    lui $v0, %hi(D_800F81A6)
    lhu $v0, %lo(D_800F81A6)($v0)
    addiu $sp, $sp, -0x18
    beq $v0, $zero, .L800A3344
     sw $ra, 0x10($sp)
    beq $a0, $zero, .L800A3320
     ori $v0, $zero, 0x6
    lui $v1, %hi(D_800F81B6)
    lhu $v1, %lo(D_800F81B6)($v1)
    nop
    bne $v1, $v0, .L800A3344
     nop
    lui $v1, %hi(D_800F6F96)
    lbu $v1, %lo(D_800F6F96)($v1)
    lui $v0, %hi(D_800F6F9D)
    lbu $v0, %lo(D_800F6F9D)($v0)
    nop
    beq $v1, $v0, .L800A3310
     ori $a3, $zero, 0x1
    ori $a3, $zero, 0x3
.L800A3310:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    j .L800A333C
     ori $a2, $zero, 0x7
.L800A3320:
    jal GetOrSetGaugeWait
     addiu $a0, $zero, -0x1
    beq $v0, $zero, .L800A3344
     addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x7
    addu $a3, $zero, $zero
.L800A333C:
    jal QueueBattleEvent
     nop
.L800A3344:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A3354 RunBattleAnimations
# WHAT IT DOES: Plays the show that was gathered and empties it.
# HOW: Ends the list, gives the enemies in it their standing animation as it is now, and lets the drawing
#      part run. After it all six enemies get theirs. With an empty list it draws one picture.
# Entry: nothing. Exit: nothing.
.section .text.RunBattleAnimations, "ax", @progbits
.globl RunBattleAnimations
RunBattleAnimations:
    lui $a0, %hi(animRecordCount)
    lw $a0, %lo(animRecordCount)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal UpdateGaugeWait
     nop
    lui $v0, %hi(animRecordCount)
    lw $v0, %lo(animRecordCount)($v0)
    nop
    beq $v0, $zero, .L800A3390
     nop
    jal NewAnimRecord
     nop
    addiu $v1, $zero, -0x1
    sb $v1, 0x0($v0)
.L800A3390:
    jal BattleErrorStop
     nop
    addu $a1, $zero, $zero
    addiu $a3, $zero, -0x1
    addu $a2, $zero, $zero
.L800A33A4:
    lui $at, %hi(animRecords)
    addu $at, $at, $a2
    lb $a0, %lo(animRecords)($at)
    nop
    beq $a0, $a3, .L800A3404
     addiu $v0, $a0, -0x4
    sltiu $v0, $v0, 0x6
    beq $v0, $zero, .L800A33F4
     sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F87EC)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800F87EC)($at)
    sll $v0, $a0, 4
    lui $at, %hi(D_80163AB5)
    addu $at, $at, $v0
    sb $v1, %lo(D_80163AB5)($at)
.L800A33F4:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x40
    bne $v0, $zero, .L800A33A4
     addiu $a2, $a2, 0xC
.L800A3404:
    jal RunAnimRecords
     nop
    jal ClearAnimQueue
     nop
    ori $a1, $zero, 0x4
    ori $a0, $zero, 0x1A0
    ori $v1, $zero, 0x40
.L800A3420:
    lui $at, %hi(D_800F87EC)
    addu $at, $at, $a0
    lbu $v0, %lo(D_800F87EC)($at)
    addiu $a0, $a0, 0x68
    addiu $a1, $a1, 0x1
    lui $at, %hi(D_80163AB5)
    addu $at, $at, $v1
    sb $v0, %lo(D_80163AB5)($at)
    slti $v0, $a1, 0xA
    bne $v0, $zero, .L800A3420
     addiu $v1, $v1, 0x10
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A345C RunPendingAnimations
# WHAT IT DOES: Plays the show when there is one.
# HOW: One test.
# Entry: nothing. Exit: nothing.
.section .text.RunPendingAnimations, "ax", @progbits
.globl RunPendingAnimations
RunPendingAnimations:
    lui $v0, %hi(animRecordCount)
    lw $v0, %lo(animRecordCount)($v0)
    addiu $sp, $sp, -0x18
    beq $v0, $zero, .L800A3478
     sw $ra, 0x10($sp)
    jal RunBattleAnimations
     nop
.L800A3478:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A3488 ClearKillFlags
# WHAT IT DOES: Keeps a unit on its feet in the hits that are queued.
# HOW: Takes the falling mark from all of its hits.
# Entry: the unit. Exit: nothing.
.section .text.ClearKillFlags, "ax", @progbits
.globl ClearKillFlags
ClearKillFlags:
    addu $a1, $zero, $zero
    lui $v1, %hi(targetResults)
    addiu $v1, $v1, %lo(targetResults)
.L800A3494:
    lb $v0, 0x0($v1)
    nop
    bne $v0, $a0, .L800A34B4
     nop
    lhu $v0, 0x4($v1)
    nop
    andi $v0, $v0, 0xFFFB
    sh $v0, 0x4($v1)
.L800A34B4:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x80
    bne $v0, $zero, .L800A3494
     addiu $v1, $v1, 0xC
    jr $ra
     nop

# @routine battle 800A34CC ReplaceTargetReaction
# WHAT IT DOES: Changes the animation of a unit in the hits that are queued.
# HOW: Only where it is the one given; with the last parameter 1, only where the unit also falls.
# Entry: the unit, the old animation, the new one, the choice. Exit: nothing.
.section .text.ReplaceTargetReaction, "ax", @progbits
.globl ReplaceTargetReaction
ReplaceTargetReaction:
    addu $t0, $zero, $zero
    ori $t1, $zero, 0x1
    lui $v1, %hi(targetResults)
    addiu $v1, $v1, %lo(targetResults)
.L800A34DC:
    lb $v0, 0x0($v1)
    nop
    bne $v0, $a0, .L800A351C
     nop
    lb $v0, 0x2($v1)
    nop
    bne $v0, $a1, .L800A351C
     nop
    bne $a3, $t1, .L800A3518
     nop
    lhu $v0, 0x4($v1)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800A351C
     nop
.L800A3518:
    sb $a2, 0x2($v1)
.L800A351C:
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x80
    bne $v0, $zero, .L800A34DC
     addiu $v1, $v1, 0xC
    jr $ra
     nop

# @routine battle 800A3534 ShowDamageOnGauges
# WHAT IT DOES: Lets the menu show the HP and MP a hit leaves, when the hit is seen.
# HOW: For party members only. A value above the maximum is the mark for unknown and changes nothing.
# Entry: not used, the number of the record. Exit: nothing.
.section .text.ShowDamageOnGauges, "ax", @progbits
.globl ShowDamageOnGauges
ShowDamageOnGauges:
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    bltz $a1, .L800A35F0
     sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $a0, $v0, 1
    lui $at, %hi(damageRecords)
    addu $at, $at, $a0
    lh $v1, %lo(damageRecords)($at)
    nop
    sltiu $v0, $v1, 0x3
    beq $v0, $zero, .L800A35F0
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $a2, $v0, 3
    lui $at, %hi(D_800FA33E)
    addu $at, $at, $a0
    lhu $a1, %lo(D_800FA33E)($at)
    lui $at, %hi(D_800F880C)
    addu $at, $at, $a2
    lw $v0, %lo(D_800F880C)($at)
    nop
    sltu $v0, $v0, $a1
    bne $v0, $zero, .L800A35B4
     sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5FF0)
    addu $at, $at, $v0
    sh $a1, %lo(D_800F5FF0)($at)
.L800A35B4:
    lui $at, %hi(D_800FA340)
    addu $at, $at, $a0
    lhu $a0, %lo(D_800FA340)($at)
    lui $at, %hi(D_800F8806)
    addu $at, $at, $a2
    lhu $v0, %lo(D_800F8806)($at)
    nop
    sltu $v0, $v0, $a0
    bne $v0, $zero, .L800A35F0
     sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5FF2)
    addu $at, $at, $v0
    sh $a0, %lo(D_800F5FF2)($at)
.L800A35F0:
    jr $ra
     nop
