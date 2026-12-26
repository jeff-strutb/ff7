# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800CD400 ActorMovementStep
# WHAT IT DOES: Shows the next picture of the movement a unit makes, its weapon included.
# HOW: The model has a table of movements. Those of the weapon come 52 places after those of the body for a member of
#      the party and 16 places after them for an enemy.
# Entry: the unit, the table of movements, the address its entries count from. Exit: nothing; the unit remembers
#      whether the movement still runs.
.section .text.ActorMovementStep, "ax", @progbits
.globl ActorMovementStep
ActorMovementStep:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a2, $zero
    sll $a0, $a0, 16
    sw $s1, 0x14($sp)
    sra $s1, $a0, 16
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sw $s0, 0x10($sp)
    sll $s0, $v0, 2
    sw $ra, 0x20($sp)
    lui $at, %hi(D_80151CEE)
    addiu $at, $at, %lo(D_80151CEE)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    addu $a0, $s1, $zero
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lw $a2, 0x0($v0)
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $s0
    lh $a1, 0x0($at)
    jal StepActorAnimation
     addu $a2, $s3, $a2
    lui $at, %hi(D_80151D1B)
    addiu $at, $at, %lo(D_80151D1B)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    slti $v0, $s1, 0x4
    beq $v0, $zero, .L800CD4E0
     nop
    lui $at, %hi(D_80151D07)
    addiu $at, $at, %lo(D_80151D07)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800CD538
     addu $a0, $s1, $zero
    lui $at, %hi(D_80151CEE)
    addiu $at, $at, %lo(D_80151CEE)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lw $a2, 0xD0($v0)
    j .L800CD520
     sll $v1, $a0, 6
.L800CD4E0:
    lui $at, %hi(D_80151D07)
    addiu $at, $at, %lo(D_80151D07)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800CD538
     addu $a0, $s1, $zero
    lui $at, %hi(D_80151CEE)
    addiu $at, $at, %lo(D_80151CEE)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    sll $v1, $a0, 6
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lw $a2, 0x40($v0)
.L800CD520:
    lui $at, %hi(D_800FAB10)
    addiu $at, $at, %lo(D_800FAB10)
    addu $at, $at, $v1
    lh $a1, 0x0($at)
    jal StepWeaponAnimation
     addu $a2, $s3, $a2
.L800CD538:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800CD558 ReadScriptWord
# WHAT IT DOES: Reads a value of two bytes from a unit's script.
# HOW: The low byte comes first. The unit's place in the script moves on by two.
# Entry: the unit, its script. Exit: the value.
.section .text.ReadScriptWord, "ax", @progbits
.globl ReadScriptWord
ReadScriptWord:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151D1C)
    addiu $at, $at, %lo(D_80151D1C)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addiu $a2, $v0, 0x1
    addu $a0, $v0, $a1
    addiu $v0, $v0, 0x2
    lui $at, %hi(D_80151D1C)
    addiu $at, $at, %lo(D_80151D1C)
    addu $at, $at, $v1
    sb $a2, 0x0($at)
    andi $a2, $a2, 0xFF
    lbu $a0, 0x0($a0)
    addu $a1, $a1, $a2
    lui $at, %hi(D_80151D1C)
    addiu $at, $at, %lo(D_80151D1C)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x0($a1)
    nop
    sll $v0, $v0, 8
    addu $v0, $v0, $a0
    sll $v0, $v0, 16
    jr $ra
     sra $v0, $v0, 16

# @routine battle 800CD5E4 PlaceActorBeforeTarget
# WHAT IT DOES: Puts a unit in front of its target at once, facing it.
# HOW: It stands on the line the target looks along, as far away as the distance and the target's own radius, each by
#      the scale of its unit.
# Entry: the unit, the target, the distance, the height. Exit: nothing.
.section .text.PlaceActorBeforeTarget, "ax", @progbits
.globl PlaceActorBeforeTarget
PlaceActorBeforeTarget:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    lui $s3, %hi(D_1F800000)
    andi $a1, $a1, 0xFF
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sw $s1, 0x14($sp)
    sll $s1, $v0, 5
    subu $s1, $s1, $v0
    sll $s1, $s1, 3
    subu $s1, $s1, $a1
    sll $s1, $s1, 2
    ori $a1, $zero, 0x800
    sll $a2, $a2, 16
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(D_80151CF8)
    addiu $at, $at, %lo(D_80151CF8)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    andi $a0, $a0, 0xFF
    subu $a1, $a1, $v0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    sw $a1, %lo(D_1F800000)($s3)
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    sra $a2, $a2, 16
    mult $a2, $v0
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    mflo $v1
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    mult $a0, $v0
    addu $s4, $a3, $zero
    lui $s2, 0x1F80
    ori $s2, $s2, 0x4
    addu $a0, $a1, $zero
    sra $v1, $v1, 12
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sw $v1, 0x0($s2)
    lw $v1, 0x0($s2)
    nop
    mult $v0, $v1
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    lw $a0, %lo(D_1F800000)($s3)
    jal rcos
     nop
    lw $v1, 0x0($s2)
    nop
    mult $v0, $v1
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $s0
    sh $s4, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    lhu $v0, %lo(D_1F800000)($s3)
    nop
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800CD798 ReturnActorToStartPlace
# WHAT IT DOES: Puts a unit back at once to where it stood when the battle began.
# HOW: Copies the place kept for it.
# Entry: the unit. Exit: nothing.
.section .text.ReturnActorToStartPlace, "ax", @progbits
.globl ReturnActorToStartPlace
ReturnActorToStartPlace:
    andi $a0, $a0, 0xFF
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v1, $v1, 1
    lui $at, %hi(actorStartPlaces)
    addiu $at, $at, %lo(actorStartPlaces)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    lui $at, %hi(D_8016407E)
    addiu $at, $at, %lo(D_8016407E)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    nop
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    lui $at, %hi(D_80164080)
    addiu $at, $at, %lo(D_80164080)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jr $ra
     nop

# @routine battle 800CD82C HoldCameraScriptsTask
# WHAT IT DOES: A task that sets camera_scripts_halted and ends.
# HOW: The scripts of the camera look at that byte.
# Entry: nothing. Exit: nothing. The list of draw tasks calls it.
.section .text.HoldCameraScriptsTask, "ax", @progbits
.globl HoldCameraScriptsTask
HoldCameraScriptsTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    ori $v1, $zero, 0x1
    lui $at, %hi(camera_scripts_halted)
    sb $v1, %lo(camera_scripts_halted)($at)
    addiu $v1, $zero, -0x1
    sll $v0, $v0, 5
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jr $ra
     nop

# @routine battle 800CD860 StartActorMoveToTarget
# WHAT IT DOES: Sends a unit on its way to a place in front of what it attacks.
# HOW: With one target the unit stops in front of it, as far away as the distance and the target's radius. With
#      several, the turn, the radius and the scale are the averages of all of them. The way is cut into equal steps.
#      A unit that aims at itself does not move. The start and end height and the two lengths of time come from fast
#      RAM, where the script put them.
# Entry: the unit, its script, which is not used, the distance, the task that shall move it, the number of
#        pictures, the place to go to. Exit: nothing.
.section .text.StartActorMoveToTarget, "ax", @progbits
.globl StartActorMoveToTarget
StartActorMoveToTarget:
    addiu $sp, $sp, -0x30
    sw $s3, 0x1C($sp)
    lw $s3, 0x44($sp)
    lui $v0, %hi(severalTargets)
    lbu $v0, %lo(severalTargets)($v0)
    sw $s5, 0x24($sp)
    addu $s5, $a3, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s4, 0x20($sp)
    lhu $s4, 0x40($sp)
    addu $a3, $a2, $zero
    sw $ra, 0x28($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L800CD974
     sw $s0, 0x10($sp)
    sll $a1, $a2, 16
    sll $a0, $a0, 16
    sra $a0, $a0, 16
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
    sra $a1, $a1, 16
    mult $a1, $v0
    lui $a0, %hi(attackedActor)
    lbu $a0, %lo(attackedActor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    mflo $a1
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    mult $v1, $v0
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151628)
    addiu $at, $at, %lo(D_80151628)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x800
    sra $a1, $a1, 12
    subu $s0, $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    j .L800CDAF0
     addu $s1, $a1, $v0
.L800CD974:
    addu $t1, $zero, $zero
    addu $t2, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $t0, $zero, $zero
    lui $t3, %hi(actionTargets)
    lh $t3, %lo(actionTargets)($t3)
    addu $a0, $zero, $zero
.L800CD994:
    srav $v0, $t3, $t0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800CD9EC
     addiu $t0, $t0, 0x1
    addiu $t2, $t2, 0x1
    lui $at, %hi(D_80151CF8)
    addiu $at, $at, %lo(D_80151CF8)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    addu $t1, $t1, $v0
    addu $v1, $a2, $v1
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $a2, $v1, $zero
    addu $v0, $a1, $v0
    addu $a1, $v0, $zero
.L800CD9EC:
    slti $v0, $t0, 0xA
    bne $v0, $zero, .L800CD994
     addiu $a0, $a0, 0xB9C
    andi $v0, $t2, 0xFF
    div $zero, $t1, $v0
    bne $v0, $zero, .L800CDA0C
     nop
    break 7
.L800CDA0C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800CDA24
     lui $at, 0x8000
    bne $t1, $at, .L800CDA24
     nop
    break 6
.L800CDA24:
    mflo $t1
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    div $zero, $a2, $v0
    bne $v0, $zero, .L800CDA40
     nop
    break 7
.L800CDA40:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800CDA58
     lui $at, 0x8000
    bne $a2, $at, .L800CDA58
     nop
    break 6
.L800CDA58:
    mflo $a2
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    div $zero, $a1, $v0
    bne $v0, $zero, .L800CDA74
     nop
    break 7
.L800CDA74:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800CDA8C
     lui $at, 0x8000
    bne $a1, $at, .L800CDA8C
     nop
    break 6
.L800CDA8C:
    mflo $a1
    sll $a3, $a3, 16
    sll $a0, $s2, 16
    sra $a0, $a0, 16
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
    sra $a3, $a3, 16
    mult $a3, $v0
    mflo $v1
    mult $a2, $a1
    ori $v0, $zero, 0x800
    sra $v1, $v1, 12
    subu $s0, $v0, $t1
    mflo $v0
    sra $v0, $v0, 12
    addu $s1, $v1, $v0
.L800CDAF0:
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rsin
     addu $a0, $s0, $zero
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    mult $v0, $s1
    addu $a0, $s0, $zero
    lhu $v1, 0x0($s3)
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     subu $s0, $v1, $v0
    mult $v0, $s1
    addu $a0, $s5, $zero
    lhu $v1, 0x4($s3)
    mflo $v0
    sra $v0, $v0, 12
    jal StartActorTask
     addu $s1, $v1, $v0
    addu $t2, $v0, $zero
    andi $v0, $t2, 0xFF
    sll $a2, $v0, 5
    lui $v1, %hi(attackedActor)
    lbu $v1, %lo(attackedActor)($v1)
    sll $v0, $s2, 16
    lui $at, %hi(D_801624B2)
    addiu $at, $at, %lo(D_801624B2)
    addu $at, $at, $a2
    sh $v1, 0x0($at)
    lui $v1, %hi(attackedActor)
    lbu $v1, %lo(attackedActor)($v1)
    sra $a1, $v0, 16
    lui $at, %hi(D_801624B0)
    addiu $at, $at, %lo(D_801624B0)
    addu $at, $at, $a2
    sh $s2, 0x0($at)
    bne $v1, $a1, .L800CDBB4
     sll $a0, $s0, 16
    lui $at, %hi(D_801624B4)
    addiu $at, $at, %lo(D_801624B4)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
    lui $at, %hi(D_801624B6)
    addiu $at, $at, %lo(D_801624B6)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
    j .L800CDC8C
     andi $v0, $t2, 0xFF
.L800CDBB4:
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    sra $a0, $a0, 16
    sll $a1, $s4, 16
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    sra $a1, $a1, 16
    subu $a0, $a0, $v0
    div $zero, $a0, $a1
    bne $a1, $zero, .L800CDC00
     nop
    break 7
.L800CDC00:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800CDC18
     lui $at, 0x8000
    bne $a0, $at, .L800CDC18
     nop
    break 6
.L800CDC18:
    mflo $a0
    sll $v0, $s1, 16
    lui $at, %hi(D_801624B4)
    addiu $at, $at, %lo(D_801624B4)
    addu $at, $at, $a2
    sh $a0, 0x0($at)
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    sra $v0, $v0, 16
    subu $v0, $v0, $v1
    div $zero, $v0, $a1
    bne $a1, $zero, .L800CDC58
     nop
    break 7
.L800CDC58:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800CDC70
     lui $at, 0x8000
    bne $v0, $at, .L800CDC70
     nop
    break 6
.L800CDC70:
    mflo $v0
    nop
    lui $at, %hi(D_801624B6)
    addiu $at, $at, %lo(D_801624B6)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    andi $v0, $t2, 0xFF
.L800CDC8C:
    lui $a0, %hi(D_1F800000)
    lw $a0, %lo(D_1F800000)($a0)
    lui $a1, %hi(D_1F800004)
    lw $a1, %lo(D_1F800004)($a1)
    lui $v1, %hi(D_1F800008)
    lbu $v1, %lo(D_1F800008)($v1)
    sll $v0, $v0, 5
    lui $at, %hi(D_801624C1)
    addiu $at, $at, %lo(D_801624C1)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(D_1F80000C)
    lbu $v1, %lo(D_1F80000C)($v1)
    nop
    lui $at, %hi(D_801624C2)
    addiu $at, $at, %lo(D_801624C2)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(actorMoveDelay)
    lbu $v1, %lo(actorMoveDelay)($v1)
    lui $at, %hi(D_801624AC)
    addiu $at, $at, %lo(D_801624AC)
    addu $at, $at, $v0
    sh $s4, 0x0($at)
    lui $at, %hi(D_801624B8)
    addiu $at, $at, %lo(D_801624B8)
    addu $at, $at, $v0
    sw $a0, 0x0($at)
    lui $at, %hi(D_801624BC)
    addiu $at, $at, %lo(D_801624BC)
    addu $at, $at, $v0
    sw $a1, 0x0($at)
    lui $at, %hi(D_801624C0)
    addiu $at, $at, %lo(D_801624C0)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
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

# @routine battle 800CDD44 RestartActorScript
# WHAT IT DOES: Starts a unit's script from its first byte.
# HOW: Marks it as running and takes a wait away.
# Entry: the unit. Exit: nothing.
.section .text.RestartActorScript, "ax", @progbits
.globl RestartActorScript
RestartActorScript:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x1
    lui $at, %hi(D_80151D1B)
    addiu $at, $at, %lo(D_80151D1B)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(D_80151D1C)
    addiu $at, $at, %lo(D_80151D1C)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_80151D1D)
    addiu $at, $at, %lo(D_80151D1D)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    jr $ra
     nop

# @routine battle 800CDDA4 UpdateScriptGaugeHold
# WHAT IT DOES: Holds the gauges of the party while a script asks for it.
# HOW: Copies script_switches to the lowest bit of battleMessageFlags, which the gauges look at.
# Entry: nothing. Exit: nothing.
.section .text.UpdateScriptGaugeHold, "ax", @progbits
.globl UpdateScriptGaugeHold
UpdateScriptGaugeHold:
    lui $v0, %hi(script_switches)
    lbu $v0, %lo(script_switches)($v0)
    nop
    beq $v0, $zero, .L800CDDC8
     nop
    lui $v0, %hi(battleMessageFlags)
    lhu $v0, %lo(battleMessageFlags)($v0)
    j .L800CDDD8
     ori $v0, $v0, 0x1
.L800CDDC8:
    lui $v0, %hi(battleMessageFlags)
    lhu $v0, %lo(battleMessageFlags)($v0)
    nop
    andi $v0, $v0, 0xFFFE
.L800CDDD8:
    lui $at, %hi(battleMessageFlags)
    sh $v0, %lo(battleMessageFlags)($at)
    jr $ra
     nop

# @routine battle 800CDDE8 StartCommandAuraTask
# WHAT IT DOES: A task that starts the glow around the one who gives a command, with its sound.
# HOW: Does so at once and ends.
# Entry: nothing; the task holds the sound and the kind of glow. Exit: nothing. The list of draw tasks calls it.
.section .text.StartCommandAuraTask, "ax", @progbits
.globl StartCommandAuraTask
StartCommandAuraTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(D_801625F0)
    addiu $at, $at, %lo(D_801625F0)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    sll $v0, $v0, 5
    lui $at, %hi(D_801625EE)
    addiu $at, $at, %lo(D_801625EE)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    jal StartLimitAura
     nop
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $v1, $zero, -0x1
    sll $v0, $v0, 5
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
