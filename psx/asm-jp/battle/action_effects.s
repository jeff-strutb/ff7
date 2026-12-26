# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D0578 StartHitMarkAfterDelayTask
# WHAT IT DOES: A task that starts the mark of a blow after a wait.
# HOW: Counts down, starts it and ends.
# Entry: nothing; the task holds the unit and the mark. Exit: nothing. The list of draw tasks calls it.
.section .text.StartHitMarkAfterDelayTask, "ax", @progbits
.globl StartHitMarkAfterDelayTask
StartHitMarkAfterDelayTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sll $v1, $v0, 5
    lui $at, %hi(D_801625F0)
    addiu $at, $at, %lo(D_801625F0)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800D05F8
     addu $a0, $v0, $zero
    lui $at, %hi(D_801625F4)
    addiu $at, $at, %lo(D_801625F4)
    addu $at, $at, $v1
    lh $a0, 0x0($at)
    lui $at, %hi(D_801625F2)
    addiu $at, $at, %lo(D_801625F2)
    addu $at, $at, $v1
    lh $a1, 0x0($at)
    jal StartHitMark
     nop
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $v1, $zero, -0x1
    sll $v0, $v0, 5
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800D060C
     nop
.L800D05F8:
    addiu $v0, $a0, -0x1
    lui $at, %hi(D_801625F0)
    addiu $at, $at, %lo(D_801625F0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800D060C:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D061C PlaySoundAfterDelayTask
# WHAT IT DOES: A task that plays a sound at the acting unit after a wait.
# HOW: Counts down, plays it and ends.
# Entry: nothing; the task holds the sound. Exit: nothing. The list of draw tasks calls it.
.section .text.PlaySoundAfterDelayTask, "ax", @progbits
.globl PlaySoundAfterDelayTask
PlaySoundAfterDelayTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sll $v1, $v0, 5
    lui $at, %hi(D_801625F0)
    addiu $at, $at, %lo(D_801625F0)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800D0694
     addu $a0, $v0, $zero
    lui $at, %hi(D_801625F2)
    addiu $at, $at, %lo(D_801625F2)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $v1, $zero, -0x1
    sll $v0, $v0, 5
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800D06A8
     nop
.L800D0694:
    addiu $v0, $a0, -0x1
    lui $at, %hi(D_801625F0)
    addiu $at, $at, %lo(D_801625F0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800D06A8:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D06B8 StartActionEffectTask
# WHAT IT DOES: A task that starts the effect of a unit's action after a wait.
# HOW: Counts down, then waits until the disc has given the effect's program, starts it and ends.
# Entry: nothing; the task holds the unit. Exit: nothing. The list of draw tasks calls it.
.section .text.StartActionEffectTask, "ax", @progbits
.globl StartActionEffectTask
StartActionEffectTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sll $a0, $v0, 5
    lui $at, %hi(D_801625F0)
    addiu $at, $at, %lo(D_801625F0)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800D073C
     addu $v1, $v0, $zero
    lui $v0, %hi(effectLoadRunning)
    lbu $v0, %lo(effectLoadRunning)($v0)
    nop
    bne $v0, $zero, .L800D0750
     nop
    lui $at, %hi(D_801625F2)
    addiu $at, $at, %lo(D_801625F2)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    jal StartActionEffect
     nop
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $v1, $zero, -0x1
    sll $v0, $v0, 5
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800D0750
     nop
.L800D073C:
    addiu $v0, $v1, -0x1
    lui $at, %hi(D_801625F0)
    addiu $at, $at, %lo(D_801625F0)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800D0750:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D0760 ShowActionNameTask
# WHAT IT DOES: A task that shows the name of the action that is carried out.
# HOW: Waits, then asks for the name in every picture until its time is over.
# Entry: nothing. Exit: nothing. The list of effect tasks calls it.
.section .text.ShowActionNameTask, "ax", @progbits
.globl ShowActionNameTask
ShowActionNameTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sll $v1, $v0, 5
    lui $at, %hi(D_80162D7A)
    addiu $at, $at, %lo(D_80162D7A)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800D0868
     addu $a0, $v0, $zero
    lui $at, %hi(D_80162D78)
    addiu $at, $at, %lo(D_80162D78)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800D07C4
     addiu $v0, $zero, -0x1
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800D087C
     nop
.L800D07C4:
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D03)
    addiu $at, $at, %lo(D_80151D03)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    lui $at, %hi(D_8015163A)
    addiu $at, $at, %lo(D_8015163A)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    jal ShowBattleActionName
     nop
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    nop
    sll $v1, $v1, 5
    lui $at, %hi(D_80162D78)
    addiu $at, $at, %lo(D_80162D78)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_80162D78)
    addiu $at, $at, %lo(D_80162D78)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800D087C
     nop
.L800D0868:
    addiu $v0, $a0, -0x1
    lui $at, %hi(D_80162D7A)
    addiu $at, $at, %lo(D_80162D7A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800D087C:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D088C LoadEffectProgram
# WHAT IT DOES: Begins to read an effect's program from the disc.
# HOW: It always goes to 801B0000.
# Entry: the first sector, the size. Exit: nothing.
.section .text.LoadEffectProgram, "ax", @progbits
.globl LoadEffectProgram
LoadEffectProgram:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a2, 0x801B
    jal DiscRead
     addu $a3, $zero, $zero
    jal CheckEffectThread
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D08B8 LimitMovementsHang
# WHAT IT DOES: Hangs the movements that a limit attack brings with it into the model of the one who uses it.
# HOW: Eight for the body and eight for the weapon. The model's table counts from the model's start, so the distance
#      from there is stored.
# Entry: the unit, the table of the attack's movements or nothing. Exit: nothing.
.section .text.LimitMovementsHang, "ax", @progbits
.globl LimitMovementsHang
LimitMovementsHang:
    beq $a1, $zero, .L800D0950
     addu $t1, $a0, $zero
    addu $a2, $zero, $zero
    andi $v0, $t1, 0xFF
    lui $v1, %hi(loadedModels)
    addiu $v1, $v1, %lo(loadedModels)
    sll $v0, $v0, 2
    addu $t0, $v0, $v1
    addu $a3, $a1, $zero
.L800D08DC:
    lw $v0, 0x4($a3)
    sll $v1, $a2, 2
    lw $a0, 0x0($t0)
    addiu $a2, $a2, 0x1
    addu $v1, $a0, $v1
    addu $v0, $a1, $v0
    subu $v0, $v0, $a0
    sw $v0, 0xBC($v1)
    slti $v0, $a2, 0x8
    bne $v0, $zero, .L800D08DC
     addiu $a3, $a3, 0x4
    addu $a2, $zero, $zero
    andi $v0, $t1, 0xFF
    lui $v1, %hi(loadedModels)
    addiu $v1, $v1, %lo(loadedModels)
    sll $v0, $v0, 2
    addu $t0, $v0, $v1
    addu $a3, $a1, $zero
.L800D0924:
    lw $v0, 0x24($a3)
    sll $v1, $a2, 2
    lw $a0, 0x0($t0)
    addiu $a2, $a2, 0x1
    addu $v1, $a0, $v1
    addu $v0, $a1, $v0
    subu $v0, $v0, $a0
    sw $v0, 0x18C($v1)
    slti $v0, $a2, 0x8
    bne $v0, $zero, .L800D0924
     addiu $a3, $a3, 0x4
.L800D0950:
    jr $ra
     nop

# @routine battle 800D0958 LimitMovementsKeep
# WHAT IT DOES: Keeps the movements of a model that a limit attack writes over.
# HOW: Copies the eight of the body and the eight of the weapon.
# Entry: the unit. Exit: nothing.
.section .text.LimitMovementsKeep, "ax", @progbits
.globl LimitMovementsKeep
LimitMovementsKeep:
    addu $a1, $zero, $zero
    andi $a0, $a0, 0xFF
    lui $v1, %hi(loadedModels)
    addiu $v1, $v1, %lo(loadedModels)
    sll $v0, $a0, 2
    addu $a3, $v0, $v1
    sll $a0, $a0, 5
    lui $v0, %hi(kept_weapon_movements)
    addiu $v0, $v0, %lo(kept_weapon_movements)
    addu $a2, $a0, $v0
    lui $v0, %hi(kept_body_movements)
    addiu $v0, $v0, %lo(kept_body_movements)
    addu $a0, $a0, $v0
.L800D098C:
    lw $v0, 0x0($a3)
    sll $v1, $a1, 2
    addu $v0, $v0, $v1
    lw $v0, 0xBC($v0)
    nop
    sw $v0, 0x0($a0)
    lw $v0, 0x0($a3)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $v1
    lw $v0, 0x18C($v0)
    addiu $a0, $a0, 0x4
    sw $v0, 0x0($a2)
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L800D098C
     addiu $a2, $a2, 0x4
    jr $ra
     nop

# @routine battle 800D09D0 LimitMovementsRestore
# WHAT IT DOES: Gives a model back the movements that a limit attack wrote over.
# HOW: The way back of LimitMovementsKeep.
# Entry: the unit. Exit: nothing.
.section .text.LimitMovementsRestore, "ax", @progbits
.globl LimitMovementsRestore
LimitMovementsRestore:
    addu $a1, $zero, $zero
    andi $a0, $a0, 0xFF
    lui $v1, %hi(loadedModels)
    addiu $v1, $v1, %lo(loadedModels)
    sll $v0, $a0, 2
    addu $t0, $v0, $v1
    sll $a0, $a0, 5
    lui $v0, %hi(kept_weapon_movements)
    addiu $v0, $v0, %lo(kept_weapon_movements)
    addu $a3, $a0, $v0
    lui $v0, %hi(kept_body_movements)
    addiu $v0, $v0, %lo(kept_body_movements)
    addu $a2, $a0, $v0
.L800D0A04:
    lw $v1, 0x0($a2)
    addiu $a2, $a2, 0x4
    sll $a0, $a1, 2
    lw $v0, 0x0($t0)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $a0
    sw $v1, 0xBC($v0)
    lw $v0, 0x0($t0)
    lw $v1, 0x0($a3)
    addu $v0, $v0, $a0
    sw $v1, 0x18C($v0)
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L800D0A04
     addiu $a3, $a3, 0x4
    jr $ra
     nop

# @routine battle 800D0A44 EffectNothing
# WHAT IT DOES: Nothing.
# HOW: It is empty.
# Entry: nothing. Exit: nothing. Nothing calls it.
.section .text.EffectNothing, "ax", @progbits
.globl EffectNothing
EffectNothing:
    jr $ra
     nop

# @routine battle 800D0A4C StartLastBossScene
# WHAT IT DOES: Starts the scene of the last fight, with its own program.
# HOW: Takes the turn marks of the party away and lets a task change the music two pictures later.
# Entry: nothing. Exit: nothing. Nothing in this segment calls it.
.section .text.StartLastBossScene, "ax", @progbits
.globl StartLastBossScene
StartLastBossScene:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a0, $zero, $zero
    lui $v1, %hi(D_80151D05)
    addiu $v1, $v1, %lo(D_80151D05)
.L800D0A60:
    lbu $v0, 0x0($v1)
    addiu $a0, $a0, 0x1
    ori $v0, $v0, 0x1
    sb $v0, 0x0($v1)
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800D0A60
     addiu $v1, $v1, 0xB9C
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0040
     nop
    lui $a0, %hi(FadeMusicAfterDelayTask)
    addiu $a0, $a0, %lo(FadeMusicAfterDelayTask)
    jal StartDrawTask
     nop
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    sll $v0, $v0, 5
    ori $v1, $zero, 0x2
    lui $at, %hi(D_801625F0)
    addiu $at, $at, %lo(D_801625F0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D0AD4 FadeMusicAfterDelayTask
# WHAT IT DOES: A task that lets the music fade after a wait.
# HOW: Counts down, asks for it and ends.
# Entry: nothing. Exit: nothing. The list of draw tasks calls it.
.section .text.FadeMusicAfterDelayTask, "ax", @progbits
.globl FadeMusicAfterDelayTask
FadeMusicAfterDelayTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sll $v1, $v0, 5
    lui $at, %hi(D_801625F0)
    addiu $at, $at, %lo(D_801625F0)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800D0B28
     addu $a0, $v0, $zero
    addiu $v0, $zero, -0x1
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal FadeOutBattleMusic
     nop
    j .L800D0B3C
     nop
.L800D0B28:
    addiu $v0, $a0, -0x1
    lui $at, %hi(D_801625F0)
    addiu $at, $at, %lo(D_801625F0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800D0B3C:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D0B4C StartItemEffect
# WHAT IT DOES: Starts the effect of an item, of a thrown weapon or of thrown money.
# HOW: Items and weapons have a table of entries by their number; money has one entry.
# Entry: the unit whose action it is. Exit: nothing.
.section .text.StartItemEffect, "ax", @progbits
.globl StartItemEffect
StartItemEffect:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    lui $at, %hi(hitTaskSilent)
    sb $zero, %lo(hitTaskSilent)($at)
    jal func_800D1530
     addu $s0, $a0, $zero
    andi $s0, $s0, 0xFF
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $a1, $v0, 2
    lui $at, %hi(D_80151D03)
    addiu $at, $at, %lo(D_80151D03)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x7
    beq $v1, $v0, .L800D0C0C
     slti $v0, $v1, 0x8
    beq $v0, $zero, .L800D0BBC
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L800D0BD0
     nop
    j .L800D0C6C
     nop
.L800D0BBC:
    ori $v0, $zero, 0x8
    beq $v1, $v0, .L800D0C2C
     nop
    j .L800D0C6C
     nop
.L800D0BD0:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    sll $v0, $v0, 2
    lui $at, %hi(item_effect_starts)
    addiu $at, $at, %lo(item_effect_starts)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    j .L800D0C60
     nop
.L800D0C0C:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B037C
     nop
    j .L800D0C6C
     nop
.L800D0C2C:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    sll $v0, $v0, 2
    lui $at, %hi(thrown_weapon_effect_starts)
    addiu $at, $at, %lo(thrown_weapon_effect_starts)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
.L800D0C60:
    nop
    jalr $v0
     nop
.L800D0C6C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D0C80 StartActionEffect
# WHAT IT DOES: Starts the effect of an action.
# HOW: Each command has a table of entries by the number of the attack. Five spells have another entry when they go
#      to several targets. Spell 25 stops the scripts of the party. A limit attack gives back a table of movements,
#      which is hung into the model; those of the numbers 45 to 48, 56 to 77 and 79 bring none.
# Entry: the unit whose action it is. Exit: nothing; hakou_actor_not_third_target says whether the user of limit 2 is another unit than
#      the one in third_result_target.
.section .text.StartActionEffect, "ax", @progbits
.globl StartActionEffect
StartActionEffect:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(hitTaskSilent)
    sb $zero, %lo(hitTaskSilent)($at)
    jal func_800D1530
     addu $s1, $a0, $zero
    andi $a0, $s1, 0xFF
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D03)
    addiu $at, $at, %lo(D_80151D03)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    addiu $v1, $v0, -0x2
    sltiu $v0, $v1, 0x1F
    beq $v0, $zero, .L800D10F8
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0B88)
    addiu $at, $at, %lo(D_800A0B88)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D0D00:
    lui $v0, %hi(severalTargets)
    lbu $v0, %lo(severalTargets)($v0)
    nop
    bne $v0, $zero, .L800D0D84
     andi $a0, $s1, 0xFF
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $a1, $v0, 2
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x19
    bne $v1, $v0, .L800D0D64
     ori $v0, $zero, 0x1
    lui $at, %hi(D_80151D06)
    sb $v0, %lo(D_80151D06)($at)
    lui $at, %hi(D_801528A2)
    sb $v0, %lo(D_801528A2)($at)
    lui $at, %hi(D_8015343E)
    sb $v0, %lo(D_8015343E)($at)
.L800D0D64:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    j .L800D0EB8
     nop
.L800D0D84:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    addiu $v1, $v0, -0x1D
    sltiu $v0, $v1, 0x10
    beq $v0, $zero, .L800D0E80
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0C08)
    addiu $at, $at, %lo(D_800A0C08)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D0DE0:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0000
     nop
    j .L800D10F8
     nop
.L800D0E00:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0000
     nop
    j .L800D10F8
     nop
.L800D0E20:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B000C
     nop
    j .L800D10F8
     nop
.L800D0E40:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0054
     nop
    j .L800D10F8
     nop
.L800D0E60:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0084
     nop
    j .L800D10F8
     nop
.L800D0E80:
    andi $a1, $s1, 0xFF
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
.L800D0EB8:
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    sll $v0, $v0, 2
    lui $at, %hi(magic_effect_starts)
    addiu $at, $at, %lo(magic_effect_starts)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jalr $v0
     nop
    j .L800D10F8
     nop
.L800D0EE8:
    andi $a1, $s1, 0xFF
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    sll $v0, $v0, 2
    lui $at, %hi(enemy_skill_effect_starts)
    addiu $at, $at, %lo(enemy_skill_effect_starts)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jalr $v0
     nop
    j .L800D10F8
     nop
.L800D0F50:
    andi $a0, $s1, 0xFF
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D0FC4
     andi $v1, $s1, 0xFF
    lui $v1, %hi(actingActor)
    lbu $v1, %lo(actingActor)($v1)
    lui $v0, %hi(third_result_target)
    lb $v0, %lo(third_result_target)($v0)
    nop
    bne $v1, $v0, .L800D0FB8
     ori $v0, $zero, 0x1
    lui $at, %hi(hakou_actor_not_third_target)
    sb $zero, %lo(hakou_actor_not_third_target)($at)
    j .L800D0FC4
     andi $v1, $s1, 0xFF
.L800D0FB8:
    lui $at, %hi(hakou_actor_not_third_target)
    sb $v0, %lo(hakou_actor_not_third_target)($at)
    andi $v1, $s1, 0xFF
.L800D0FC4:
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $v1
    sll $s0, $s0, 2
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    sll $v0, $v0, 2
    lui $at, %hi(limit_effect_starts)
    addiu $at, $at, %lo(limit_effect_starts)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jalr $v0
     nop
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    addiu $v1, $v0, -0x2D
    sltiu $v0, $v1, 0x23
    beq $v0, $zero, .L800D1070
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0C48)
    addiu $at, $at, %lo(D_800A0C48)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D1068:
    lui $at, %hi(D_1F800000)
    sw $zero, %lo(D_1F800000)($at)
.L800D1070:
    lui $a1, %hi(D_1F800000)
    lw $a1, %lo(D_1F800000)($a1)
    jal LimitMovementsHang
     andi $a0, $s1, 0xFF
    j .L800D10F8
     nop
.L800D1088:
    andi $a1, $s1, 0xFF
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    sll $v0, $v0, 2
    lui $at, %hi(enemy_attack_effect_starts)
    addiu $at, $at, %lo(enemy_attack_effect_starts)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jalr $v0
     nop
    j .L800D10F8
     nop
.L800D10F0:
    jal StartSummonIntro
     nop
.L800D10F8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table battle 800A0B88 D_800A0B88
.section .rodata.D_800A0B88, "a", @progbits
.globl D_800A0B88
D_800A0B88:
    .word .L800D0D00
    .word .L800D10F0
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D0EE8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D0F50
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D10F8
    .word .L800D1088

# @table battle 800A0C08 D_800A0C08
.section .rodata.D_800A0C08, "a", @progbits
.globl D_800A0C08
D_800A0C08:
    .word .L800D0E60
    .word .L800D0E80
    .word .L800D0E80
    .word .L800D0E40
    .word .L800D0E80
    .word .L800D0E80
    .word .L800D0E20
    .word .L800D0E80
    .word .L800D0E80
    .word .L800D0E80
    .word .L800D0E80
    .word .L800D0E80
    .word .L800D0DE0
    .word .L800D0E80
    .word .L800D0E80
    .word .L800D0E00

# @table battle 800A0C48 D_800A0C48
.section .rodata.D_800A0C48, "a", @progbits
.globl D_800A0C48
D_800A0C48:
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1070
    .word .L800D1070
    .word .L800D1070
    .word .L800D1070
    .word .L800D1070
    .word .L800D1070
    .word .L800D1070
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1068
    .word .L800D1070
    .word .L800D1068

# @routine battle 800D1110 PreloadActionEffect
# WHAT IT DOES: Has the program of an action's effect read from the disc before it is needed.
# HOW: Each command has a table that turns the number of the attack into the number of the program. Five spells have
#      another program when they go to several targets.
# Entry: the unit whose action it is. Exit: nothing.
.section .text.PreloadActionEffect, "ax", @progbits
.globl PreloadActionEffect
PreloadActionEffect:
    addiu $sp, $sp, -0x18
    addu $a1, $a0, $zero
    andi $a0, $a1, 0xFF
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    sw $ra, 0x10($sp)
    lui $at, %hi(D_80151D03)
    addiu $at, $at, %lo(D_80151D03)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    addiu $v1, $v0, -0x2
    sltiu $v0, $v1, 0x1F
    beq $v0, $zero, .L800D1520
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0CD8)
    addiu $at, $at, %lo(D_800A0CD8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D117C:
    lui $v0, %hi(severalTargets)
    lbu $v0, %lo(severalTargets)($v0)
    nop
    bne $v0, $zero, .L800D11DC
     andi $a0, $a1, 0xFF
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(magic_effect_programs)
    addiu $at, $at, %lo(magic_effect_programs)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L800D14F8
     sll $v0, $v0, 3
.L800D11DC:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    addiu $v1, $v0, -0x1D
    sltiu $v0, $v1, 0x10
    beq $v0, $zero, .L800D12B0
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0D58)
    addiu $at, $at, %lo(D_800A0D58)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800D1238:
    lui $a0, %hi(D_800EF3A8)
    lw $a0, %lo(D_800EF3A8)($a0)
    lui $a1, %hi(D_800EF3AC)
    lw $a1, %lo(D_800EF3AC)($a1)
    j .L800D1518
     nop
.L800D1250:
    lui $a0, %hi(D_800EF240)
    lw $a0, %lo(D_800EF240)($a0)
    lui $a1, %hi(D_800EF244)
    lw $a1, %lo(D_800EF244)($a1)
    j .L800D1518
     nop
.L800D1268:
    lui $a0, %hi(D_800EF210)
    lw $a0, %lo(D_800EF210)($a0)
    lui $a1, %hi(D_800EF214)
    lw $a1, %lo(D_800EF214)($a1)
    j .L800D1518
     nop
.L800D1280:
    lui $a0, %hi(D_800EF938)
    lw $a0, %lo(D_800EF938)($a0)
    lui $a1, %hi(D_800EF93C)
    lw $a1, %lo(D_800EF93C)($a1)
    j .L800D1518
     nop
.L800D1298:
    lui $a0, %hi(D_800EF170)
    lw $a0, %lo(D_800EF170)($a0)
    lui $a1, %hi(D_800EF174)
    lw $a1, %lo(D_800EF174)($a1)
    j .L800D1518
     nop
.L800D12B0:
    andi $a0, $a1, 0xFF
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(magic_effect_programs)
    addiu $at, $at, %lo(magic_effect_programs)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L800D14F8
     sll $v0, $v0, 3
.L800D1300:
    lui $a0, %hi(D_800EF828)
    lw $a0, %lo(D_800EF828)($a0)
    lui $a1, %hi(D_800EF82C)
    lw $a1, %lo(D_800EF82C)($a1)
    j .L800D1518
     nop
.L800D1318:
    andi $a0, $a1, 0xFF
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(thrown_weapon_effect_programs)
    addiu $at, $at, %lo(thrown_weapon_effect_programs)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L800D14F8
     sll $v0, $v0, 3
.L800D1368:
    andi $a0, $a1, 0xFF
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(enemy_skill_effect_programs)
    addiu $at, $at, %lo(enemy_skill_effect_programs)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L800D14F8
     sll $v0, $v0, 3
.L800D13B8:
    andi $a0, $a1, 0xFF
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(limit_effect_programs)
    addiu $at, $at, %lo(limit_effect_programs)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L800D14F8
     sll $v0, $v0, 3
.L800D1408:
    andi $a0, $a1, 0xFF
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(item_effect_programs)
    addiu $at, $at, %lo(item_effect_programs)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L800D14F8
     sll $v0, $v0, 3
.L800D1458:
    andi $a0, $a1, 0xFF
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(enemy_attack_effect_programs)
    addiu $at, $at, %lo(enemy_attack_effect_programs)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    j .L800D14F8
     sll $v0, $v0, 3
.L800D14A8:
    andi $a0, $a1, 0xFF
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D02)
    addiu $at, $at, %lo(D_80151D02)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(summon_effect_programs)
    addiu $at, $at, %lo(summon_effect_programs)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    sll $v0, $v0, 3
.L800D14F8:
    lui $at, %hi(effect_program_files)
    addiu $at, $at, %lo(effect_program_files)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    lui $at, %hi(D_800EF144)
    addiu $at, $at, %lo(D_800EF144)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
.L800D1518:
    jal LoadEffectProgram
     nop
.L800D1520:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table battle 800A0CD8 D_800A0CD8
.section .rodata.D_800A0CD8, "a", @progbits
.globl D_800A0CD8
D_800A0CD8:
    .word .L800D117C
    .word .L800D14A8
    .word .L800D1408
    .word .L800D1520
    .word .L800D1520
    .word .L800D1300
    .word .L800D1318
    .word .L800D1520
    .word .L800D1520
    .word .L800D1520
    .word .L800D1520
    .word .L800D1368
    .word .L800D1520
    .word .L800D1520
    .word .L800D1520
    .word .L800D1520
    .word .L800D1520
    .word .L800D1520
    .word .L800D13B8
    .word .L800D1520
    .word .L800D1520
    .word .L800D1520
    .word .L800D1520
    .word .L800D1520
    .word .L800D1520
    .word .L800D1520
    .word .L800D1520
    .word .L800D1520
    .word .L800D1520
    .word .L800D1520
    .word .L800D1458

# @table battle 800A0D58 D_800A0D58
.section .rodata.D_800A0D58, "a", @progbits
.globl D_800A0D58
D_800A0D58:
    .word .L800D1238
    .word .L800D12B0
    .word .L800D12B0
    .word .L800D1280
    .word .L800D12B0
    .word .L800D12B0
    .word .L800D1298
    .word .L800D12B0
    .word .L800D12B0
    .word .L800D12B0
    .word .L800D12B0
    .word .L800D12B0
    .word .L800D1250
    .word .L800D12B0
    .word .L800D12B0
    .word .L800D1268
