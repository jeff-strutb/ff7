# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800C5170 UpdateActorFrogForm
# WHAT IT DOES: Turns a unit into a frog, or back, when its states have changed.
# HOW: Takes the other model and starts its scripts again. The member who acts goes on with script 16 when it was in one
#      of the scripts 29 to 33. For an enemy two values are handed on that were never set.
# Entry: the unit. Exit: nothing.
.section .text.UpdateActorFrogForm, "ax", @progbits
.globl UpdateActorFrogForm
UpdateActorFrogForm:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    andi $a0, $s2, 0xFF
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v1, $v0, 2
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800C5244
     nop
    lui $at, %hi(D_80151608)
    addiu $at, $at, %lo(D_80151608)
    addu $at, $at, $v1
    lhu $a1, 0x0($at)
    nop
    andi $v0, $a1, 0x40
    bne $v0, $zero, .L800C5444
     ori $v0, $a1, 0x40
    lui $at, %hi(D_80151608)
    addiu $at, $at, %lo(D_80151608)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x6
    lui $at, %hi(D_8015162E)
    addiu $at, $at, %lo(D_8015162E)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x5
    lui $at, %hi(D_80151CE2)
    addiu $at, $at, %lo(D_80151CE2)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800C52E0
     andi $s0, $s2, 0xFF
.L800C5244:
    lui $at, %hi(D_80151608)
    addiu $at, $at, %lo(D_80151608)
    addu $at, $at, $v1
    lhu $a1, 0x0($at)
    nop
    andi $v0, $a1, 0x40
    beq $v0, $zero, .L800C5444
     andi $v0, $a1, 0xFFBF
    lui $at, %hi(D_80151608)
    addiu $at, $at, %lo(D_80151608)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    sltiu $v0, $a0, 0x4
    beq $v0, $zero, .L800C52A0
     sll $v0, $a0, 1
    lui $at, %hi(D_8015162E)
    addiu $at, $at, %lo(D_8015162E)
    addu $at, $at, $v1
    sb $s2, 0x0($at)
    jal LimitMovementsRestore
     andi $s0, $s2, 0xFF
    j .L800C52E4
     sll $v1, $s0, 1
.L800C52A0:
    addu $v0, $v0, $a0
    lui $at, %hi(D_8015162E)
    addiu $at, $at, %lo(D_8015162E)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    ori $v0, $zero, 0x1
    lui $at, %hi(D_80151D06)
    addiu $at, $at, %lo(D_80151D06)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    andi $s0, $s2, 0xFF
.L800C52E0:
    sll $v1, $s0, 1
.L800C52E4:
    addu $v1, $v1, $s0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $s1, $v0, 2
    lui $at, %hi(D_80151D1E)
    addiu $at, $at, %lo(D_80151D1E)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    ori $v0, $v0, 0x1
    lui $at, %hi(D_80151D1E)
    addiu $at, $at, %lo(D_80151D1E)
    addu $at, $at, $s1
    sb $v0, 0x0($at)
    sltiu $v0, $s0, 0x4
    beq $v0, $zero, .L800C542C
     nop
    jal LoadPlayerActorData
     addu $a0, $s0, $zero
    lui $v0, %hi(actingActor)
    lbu $v0, %lo(actingActor)($v0)
    nop
    bne $s0, $v0, .L800C53D0
     nop
    lui $at, %hi(D_80151CE2)
    addiu $at, $at, %lo(D_80151CE2)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, -0x1D
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800C5390
     andi $a0, $s2, 0xFF
    addiu $v0, $v1, -0x1F
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800C5390
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x21
    bne $v0, $v1, .L800C53D8
     sll $v0, $a0, 3
.L800C5390:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x10
    lui $at, %hi(D_80151D06)
    addiu $at, $at, %lo(D_80151D06)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_80151CE2)
    addiu $at, $at, %lo(D_80151CE2)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L800C53D0:
    andi $a0, $s2, 0xFF
    sll $v0, $a0, 3
.L800C53D8:
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_8015162E)
    addiu $at, $at, %lo(D_8015162E)
    addu $at, $at, $v0
    lbu $s3, 0x0($at)
    nop
    sll $v0, $s3, 2
    lui $at, %hi(loadedModels)
    addiu $at, $at, %lo(loadedModels)
    addu $at, $at, $v0
    lw $a3, 0x0($at)
    nop
    lw $a1, 0x8($a3)
    addiu $a2, $a3, 0xC
    jal RunActorScript
     addiu $a1, $a1, 0x68
    j .L800C5444
     nop
.L800C542C:
    jal LoadEnemyActorData
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s3, $zero
    jal RunEnemyActorScript
     addu $a2, $s4, $zero
.L800C5444:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800C5468 UpdateActorSmallForm
# WHAT IT DOES: Makes a unit small, or large again, when its states have changed.
# HOW: Starts the drawing task ScaleActorDrawTask, which changes the scale in 16 pictures.
# Entry: the unit. Exit: nothing.
.section .text.UpdateActorSmallForm, "ax", @progbits
.globl UpdateActorSmallForm
UpdateActorSmallForm:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    andi $v0, $s0, 0xFF
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sw $ra, 0x14($sp)
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800C5524
     nop
    lui $at, %hi(D_80151608)
    addiu $at, $at, %lo(D_80151608)
    addu $at, $at, $v1
    lhu $a1, 0x0($at)
    nop
    andi $v0, $a1, 0x80
    bne $v0, $zero, .L800C55A4
     ori $v0, $a1, 0x80
    lui $a0, %hi(ScaleActorDrawTask)
    addiu $a0, $a0, %lo(ScaleActorDrawTask)
    lui $at, %hi(D_80151608)
    addiu $at, $at, %lo(D_80151608)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    andi $v1, $s0, 0xFF
    lui $at, %hi(D_801625F2)
    addiu $at, $at, %lo(D_801625F2)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0x10
    lui $at, %hi(D_801625F0)
    addiu $at, $at, %lo(D_801625F0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800C5594
     addiu $v1, $zero, -0x80
.L800C5524:
    lui $at, %hi(D_80151608)
    addiu $at, $at, %lo(D_80151608)
    addu $at, $at, $v1
    lhu $a1, 0x0($at)
    nop
    andi $v0, $a1, 0x80
    beq $v0, $zero, .L800C55A4
     andi $v0, $a1, 0xFF7F
    lui $a0, %hi(ScaleActorDrawTask)
    addiu $a0, $a0, %lo(ScaleActorDrawTask)
    lui $at, %hi(D_80151608)
    addiu $at, $at, %lo(D_80151608)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    andi $v1, $s0, 0xFF
    lui $at, %hi(D_801625F2)
    addiu $at, $at, %lo(D_801625F2)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0x10
    lui $at, %hi(D_801625F0)
    addiu $at, $at, %lo(D_801625F0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0x80
.L800C5594:
    lui $at, %hi(D_801625EE)
    addiu $at, $at, %lo(D_801625EE)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L800C55A4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C55B8 ScaleActorDrawTask
# WHAT IT DOES: Drawing task: makes a unit larger or smaller step by step.
# HOW: The step stands where other tasks count their pictures.
# Entry: nothing. Exit: nothing.
.section .text.ScaleActorDrawTask, "ax", @progbits
.globl ScaleActorDrawTask
ScaleActorDrawTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    nop
    sll $a1, $v0, 5
    lui $at, %hi(D_801625F0)
    addiu $at, $at, %lo(D_801625F0)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C55FC
     addiu $v0, $zero, -0x1
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    j .L800C568C
     nop
.L800C55FC:
    lui $at, %hi(D_801625F2)
    addiu $at, $at, %lo(D_801625F2)
    addu $at, $at, $a1
    lh $a0, 0x0($at)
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
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801625EE)
    addiu $at, $at, %lo(D_801625EE)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_801625F0)
    addiu $at, $at, %lo(D_801625F0)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801625F0)
    addiu $at, $at, %lo(D_801625F0)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
.L800C568C:
    jr $ra
     nop

# @routine battle 800C5694 ScaleActorTask
# WHAT IT DOES: Effect task: makes a unit larger or smaller step by step, and tells its script when that is done.
# HOW: As ScaleActorDrawTask, from the list of effects.
# Entry: nothing. Exit: nothing.
.section .text.ScaleActorTask, "ax", @progbits
.globl ScaleActorTask
ScaleActorTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    nop
    sll $a1, $v0, 5
    lui $at, %hi(D_80162D78)
    addiu $at, $at, %lo(D_80162D78)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C5718
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_80162D7A)
    addiu $at, $at, %lo(D_80162D7A)
    addu $at, $at, $a1
    lh $a0, 0x0($at)
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x1
    lui $at, %hi(D_80151D06)
    addiu $at, $at, %lo(D_80151D06)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    j .L800C57A8
     nop
.L800C5718:
    lui $at, %hi(D_80162D7A)
    addiu $at, $at, %lo(D_80162D7A)
    addu $at, $at, $a1
    lh $a0, 0x0($at)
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
    lhu $v1, 0x0($at)
    lui $at, %hi(D_80162D76)
    addiu $at, $at, %lo(D_80162D76)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_80162D78)
    addiu $at, $at, %lo(D_80162D78)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_80162D78)
    addiu $at, $at, %lo(D_80162D78)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
.L800C57A8:
    jr $ra
     nop
