# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800C64AC StartSummonIntro
# WHAT IT DOES: Starts the summon that has been loaded.
# HOW: As an effect task, RunSummonIntroTask.
# Entry: nothing. Exit: nothing.
.section .text.StartSummonIntro, "ax", @progbits
.globl StartSummonIntro
StartSummonIntro:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, %hi(RunSummonIntroTask)
    addiu $a0, $a0, %lo(RunSummonIntroTask)
    jal StartEffectTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C64D4 FadeOutOtherEnemies
# WHAT IT DOES: Fades out the enemies that the attack is not aimed at.
# HOW: Asks all six to go, and takes that back for those that were hidden already and for all that stand on the place of
#      one aimed at. What was shown is kept for the end.
# Entry: nothing. Exit: savedActorDrawFlags.
.section .text.FadeOutOtherEnemies, "ax", @progbits
.globl FadeOutOtherEnemies
FadeOutOtherEnemies:
    ori $a3, $zero, 0x4
    lui $v1, %hi(D_80154792)
    addiu $v1, $v1, %lo(D_80154792)
    ori $a0, $zero, 0x2E70
.L800C64E4:
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addiu $a0, $a0, 0xB9C
    lui $at, %hi(savedActorDrawFlags)
    addiu $at, $at, %lo(savedActorDrawFlags)
    addu $at, $at, $a3
    sb $v0, 0x0($at)
    lbu $v0, 0x0($v1)
    addiu $a3, $a3, 0x1
    ori $v0, $v0, 0x2
    sb $v0, 0x0($v1)
    slti $v0, $a3, 0xA
    bne $v0, $zero, .L800C64E4
     addiu $v1, $v1, 0xB9C
    ori $a3, $zero, 0x4
    ori $t2, $zero, 0x18
    lui $t1, %hi(D_80154792)
    addiu $t1, $t1, %lo(D_80154792)
.L800C6534:
    lui $at, %hi(savedActorDrawFlags)
    addiu $at, $at, %lo(savedActorDrawFlags)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800C6564
     nop
    lbu $v0, 0x0($t1)
    nop
    andi $v0, $v0, 0xFD
    sb $v0, 0x0($t1)
.L800C6564:
    lui $v0, %hi(actionTargets)
    lh $v0, %lo(actionTargets)($v0)
    nop
    srav $v0, $v0, $a3
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800C660C
     nop
    ori $a2, $zero, 0x4
    addu $t0, $t2, $zero
    lui $a1, %hi(D_80154792)
    addiu $a1, $a1, %lo(D_80154792)
    ori $a0, $zero, 0x18
.L800C6594:
    lui $at, %hi(actorStartPlaces)
    addiu $at, $at, %lo(actorStartPlaces)
    addu $at, $at, $t0
    lh $v1, 0x0($at)
    lui $at, %hi(actorStartPlaces)
    addiu $at, $at, %lo(actorStartPlaces)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L800C65FC
     addiu $a2, $a2, 0x1
    lui $at, %hi(D_80163C84)
    addiu $at, $at, %lo(D_80163C84)
    addu $at, $at, $t0
    lh $v1, 0x0($at)
    lui $at, %hi(D_80163C84)
    addiu $at, $at, %lo(D_80163C84)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L800C65FC
     nop
    lbu $v0, 0x0($a1)
    nop
    andi $v0, $v0, 0xFD
    sb $v0, 0x0($a1)
.L800C65FC:
    addiu $a1, $a1, 0xB9C
    slti $v0, $a2, 0xA
    bne $v0, $zero, .L800C6594
     addiu $a0, $a0, 0x6
.L800C660C:
    addiu $t2, $t2, 0x6
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0xA
    bne $v0, $zero, .L800C6534
     addiu $t1, $t1, 0xB9C
    jr $ra
     nop

# @routine battle 800C6628 FadeInOtherEnemies
# WHAT IT DOES: Fades in the enemies that the attack was not aimed at.
# HOW: Those that were hidden before stay so. Another enemy on the place of one aimed at is shown without a fade.
# Entry: savedActorDrawFlags. Exit: nothing.
.section .text.FadeInOtherEnemies, "ax", @progbits
.globl FadeInOtherEnemies
FadeInOtherEnemies:
    ori $t0, $zero, 0x4
    lui $v0, %hi(D_80151909)
    addiu $v0, $v0, %lo(D_80151909)
    addiu $a0, $v0, 0x2E70
    addiu $v1, $v0, 0x2E89
.L800C663C:
    lui $v0, %hi(actionTargets)
    lh $v0, %lo(actionTargets)($v0)
    nop
    srav $v0, $v0, $t0
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800C6698
     nop
    lui $at, %hi(savedActorDrawFlags)
    addiu $at, $at, %lo(savedActorDrawFlags)
    addu $at, $at, $t0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x4
    bne $v0, $zero, .L800C6698
     nop
    lbu $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x4
    sb $v0, 0x0($v1)
    lbu $v0, 0x0($a0)
    nop
    andi $v0, $v0, 0xFB
    sb $v0, 0x0($a0)
.L800C6698:
    addiu $a0, $a0, 0xB9C
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0xA
    bne $v0, $zero, .L800C663C
     addiu $v1, $v1, 0xB9C
    ori $t0, $zero, 0x4
    ori $t2, $zero, 0x18
.L800C66B4:
    lui $v0, %hi(actionTargets)
    lh $v0, %lo(actionTargets)($v0)
    nop
    srav $v0, $v0, $t0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800C6784
     nop
    ori $a3, $zero, 0x4
    addu $t1, $t2, $zero
    lui $v0, %hi(D_80151909)
    addiu $v0, $v0, %lo(D_80151909)
    addiu $a2, $v0, 0x2E70
    addiu $a1, $v0, 0x2E89
    ori $a0, $zero, 0x18
.L800C66EC:
    beq $t0, $a3, .L800C676C
     nop
    lui $at, %hi(actorStartPlaces)
    addiu $at, $at, %lo(actorStartPlaces)
    addu $at, $at, $t1
    lh $v1, 0x0($at)
    lui $at, %hi(actorStartPlaces)
    addiu $at, $at, %lo(actorStartPlaces)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L800C676C
     nop
    lui $at, %hi(D_80163C84)
    addiu $at, $at, %lo(D_80163C84)
    addu $at, $at, $t1
    lh $v1, 0x0($at)
    lui $at, %hi(D_80163C84)
    addiu $at, $at, %lo(D_80163C84)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L800C676C
     nop
    lbu $v0, 0x0($a1)
    nop
    andi $v0, $v0, 0xFB
    sb $v0, 0x0($a1)
    lbu $v0, 0x0($a2)
    nop
    andi $v0, $v0, 0xFB
    sb $v0, 0x0($a2)
.L800C676C:
    addiu $a2, $a2, 0xB9C
    addiu $a1, $a1, 0xB9C
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0xA
    bne $v0, $zero, .L800C66EC
     addiu $a0, $a0, 0x6
.L800C6784:
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0xA
    bne $v0, $zero, .L800C66B4
     addiu $t2, $t2, 0x6
    jr $ra
     nop

# @routine battle 800C679C RunSummonIntroTask
# WHAT IT DOES: Effect task: sends the party away and starts the effect of a summon.
# HOW: 14 pictures for the fade, then the first routine of the loaded file. Where that routine lies differs a little from
#      file to file. The largest summon brings its own creatures, so nothing is set up for it.
# Entry: nothing. Exit: effectCreatureModel, the creature's model.
.section .text.RunSummonIntroTask, "ax", @progbits
.globl RunSummonIntroTask
RunSummonIntroTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sll $a1, $v0, 5
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    lui $at, %hi(specialActionEffect)
    sb $zero, %lo(specialActionEffect)($at)
    beq $v1, $zero, .L800C67E4
     addu $v0, $v1, $zero
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C686C
     nop
    j .L800C6CA8
     nop
.L800C67E4:
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    ori $v0, $zero, 0xE
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    ori $v0, $zero, 0xE
    lui $at, %hi(actorFadeFrames)
    sb $v0, %lo(actorFadeFrames)($at)
    jal PlayBattleSoundCentred
     ori $a0, $zero, 0x29
    addu $a0, $zero, $zero
    lui $v1, %hi(D_80151922)
    addiu $v1, $v1, %lo(D_80151922)
.L800C682C:
    lbu $v0, 0x0($v1)
    addiu $a0, $a0, 0x1
    ori $v0, $v0, 0x2
    sb $v0, 0x0($v1)
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800C682C
     addiu $v1, $v1, 0xB9C
    lui $v1, %hi(shownFormation)
    lbu $v1, %lo(shownFormation)($v1)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L800C6CA8
     nop
    jal FadeOutOtherEnemies
     nop
    j .L800C6CA8
     nop
.L800C686C:
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C6C94
     addu $v1, $v0, $zero
    lui $a0, %hi(D_80151909)
    addiu $a0, $a0, %lo(D_80151909)
    lbu $v0, 0x0($a0)
    ori $v1, $zero, 0x1
    lui $at, %hi(cinematicEffectActive)
    sb $v1, %lo(cinematicEffectActive)($at)
    ori $v0, $v0, 0x2
    sb $v0, 0x0($a0)
    lui $v0, %hi(D_801524A5)
    lbu $v0, %lo(D_801524A5)($v0)
    lui $v1, %hi(D_80153041)
    lbu $v1, %lo(D_80153041)($v1)
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    ori $v0, $v0, 0x2
    ori $v1, $v1, 0x2
    lui $at, %hi(D_801524A5)
    sb $v0, %lo(D_801524A5)($at)
    ori $v0, $zero, 0x2D
    lui $at, %hi(D_80153041)
    sb $v1, %lo(D_80153041)($at)
    sll $v1, $a0, 1
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151906)
    addiu $at, $at, %lo(D_80151906)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0x12
    beq $v0, $zero, .L800C6C50
     sll $v0, $v1, 2
    lui $at, %hi(D_800A07C4)
    addiu $at, $at, %lo(D_800A07C4)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800C6968:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0040
     nop
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
    j .L800C6C50
     nop
.L800C6990:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0040
     nop
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
    j .L800C6C50
     nop
.L800C69B8:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0040
     nop
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
    j .L800C6C50
     nop
.L800C69E0:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0040
     nop
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
    j .L800C6C50
     nop
.L800C6A08:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0038
     nop
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
    j .L800C6C50
     nop
.L800C6A30:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0040
     nop
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
    j .L800C6C50
     nop
.L800C6A58:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0040
     nop
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
    j .L800C6C50
     nop
.L800C6A80:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0054
     nop
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
    j .L800C6C50
     nop
.L800C6AA8:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0040
     nop
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
    j .L800C6C50
     nop
.L800C6AD0:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0038
     nop
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
    j .L800C6C50
     nop
.L800C6AF8:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0040
     nop
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
    j .L800C6C50
     nop
.L800C6B20:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0040
     nop
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
    j .L800C6C50
     nop
.L800C6B48:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0040
     nop
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
    j .L800C6C50
     nop
.L800C6B70:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0040
     nop
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
    j .L800C6C50
     nop
.L800C6B98:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0040
     nop
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
    j .L800C6C50
     nop
.L800C6BC0:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0060
     nop
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
    j .L800C6C50
     nop
.L800C6BE8:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0040
     nop
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
    j .L800C6C50
     nop
.L800C6C10:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0050
     nop
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800C6CA8
     nop
.L800C6C50:
    jal InitEffectCreature
     nop
    lui $a0, %hi(D_80153BDD)
    addiu $a0, $a0, %lo(D_80153BDD)
    lbu $v0, 0x0($a0)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    ori $v0, $v0, 0x10
    sll $v1, $v1, 5
    sb $v0, 0x0($a0)
    addiu $v0, $zero, -0x1
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800C6CA8
     nop
.L800C6C94:
    addiu $v0, $v1, -0x1
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
.L800C6CA8:
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @table battle 800A07C4 D_800A07C4
.section .rodata.D_800A07C4, "a", @progbits
.globl D_800A07C4
D_800A07C4:
    .word .L800C6A08
    .word .L800C6A80
    .word .L800C6AA8
    .word .L800C6AD0
    .word .L800C6A30
    .word .L800C6990
    .word .L800C6A58
    .word .L800C6968
    .word .L800C6B20
    .word .L800C6B70
    .word .L800C6AF8
    .word .L800C6B98
    .word .L800C69E0
    .word .L800C6B48
    .word .L800C6BC0
    .word .L800C6C10
    .word .L800C6BE8
    .word .L800C69B8

# @routine battle 800C6CB8 StartSpecialActionEffect
# WHAT IT DOES: Starts the effect of a limit break, an enemy skill or a special attack.
# HOW: The first routine of the loaded file is chosen by the kind of action and its number.
# Entry: nothing. Exit: effectCreatureModel, the creature's model.
.section .text.StartSpecialActionEffect, "ax", @progbits
.globl StartSpecialActionEffect
StartSpecialActionEffect:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(specialActionEffect)
    sb $v0, %lo(specialActionEffect)($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151907)
    addiu $at, $at, %lo(D_80151907)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    addiu $v1, $v0, -0x2
    sltiu $v0, $v1, 0x1F
    beq $v0, $zero, .L800C7074
     sll $v0, $v1, 2
    lui $at, %hi(D_800A080C)
    addiu $at, $at, %lo(D_800A080C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800C6D30:
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    nop
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_80151906)
    addiu $at, $at, %lo(D_80151906)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x39
    beq $v1, $v0, .L800C6DBC
     slti $v0, $v1, 0x39
    bne $v0, $zero, .L800C7074
     ori $v0, $zero, 0x3A
    beq $v1, $v0, .L800C6DA4
     ori $v0, $zero, 0x3D
    bne $v1, $v0, .L800C7074
     nop
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal func_801B0054
     nop
    j .L800C706C
     nop
.L800C6DA4:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal func_801B0054
     nop
    j .L800C706C
     nop
.L800C6DBC:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal func_801B0054
     nop
    j .L800C706C
     nop
.L800C6DD4:
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    nop
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_80151906)
    addiu $at, $at, %lo(D_80151906)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x12
    beq $v1, $v0, .L800C6E7C
     slti $v0, $v1, 0x13
    beq $v0, $zero, .L800C6E30
     ori $v0, $zero, 0x5
    beq $v1, $v0, .L800C6E94
     nop
    j .L800C7074
     nop
.L800C6E30:
    ori $v0, $zero, 0x14
    beq $v1, $v0, .L800C6E4C
     ori $v0, $zero, 0x15
    beq $v1, $v0, .L800C6E64
     nop
    j .L800C7074
     nop
.L800C6E4C:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal func_801B0054
     nop
    j .L800C706C
     nop
.L800C6E64:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal func_801B0084
     nop
    j .L800C706C
     nop
.L800C6E7C:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal func_801B04C0
     nop
    j .L800C706C
     nop
.L800C6E94:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal func_801B00B4
     nop
    j .L800C706C
     nop
.L800C6EAC:
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    nop
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_80151906)
    addiu $at, $at, %lo(D_80151906)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x32
    beq $v1, $v0, .L800C6F00
     ori $v0, $zero, 0x90
    beq $v1, $v0, .L800C6F18
     nop
    j .L800C7074
     nop
.L800C6F00:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal func_801B0054
     nop
    j .L800C706C
     nop
.L800C6F18:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal func_801B00E8
     nop
    j .L800C706C
     nop
.L800C6F30:
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    nop
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_80151906)
    addiu $at, $at, %lo(D_80151906)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x8
    beq $v1, $v0, .L800C6FC0
     slti $v0, $v1, 0x9
    beq $v0, $zero, .L800C6F8C
     ori $v0, $zero, 0x7
    beq $v1, $v0, .L800C6FA8
     nop
    j .L800C7074
     nop
.L800C6F8C:
    ori $v0, $zero, 0xC
    beq $v1, $v0, .L800C705C
     ori $v0, $zero, 0x18
    beq $v1, $v0, .L800C6FD8
     nop
    j .L800C7074
     nop
.L800C6FA8:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal func_801B0054
     nop
    j .L800C706C
     nop
.L800C6FC0:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal func_801B0084
     nop
    j .L800C706C
     nop
.L800C6FD8:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal func_801B0054
     nop
    j .L800C706C
     nop
.L800C6FF0:
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    nop
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_80151906)
    addiu $at, $at, %lo(D_80151906)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x18
    beq $v1, $v0, .L800C7044
     ori $v0, $zero, 0x1D
    beq $v1, $v0, .L800C705C
     nop
    j .L800C7074
     nop
.L800C7044:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal func_801B0054
     nop
    j .L800C706C
     nop
.L800C705C:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal func_801B0498
     nop
.L800C706C:
    lui $at, %hi(effectCreatureModel)
    sw $v0, %lo(effectCreatureModel)($at)
.L800C7074:
    lui $at, %hi(D_80153BDE)
    sb $zero, %lo(D_80153BDE)($at)
    jal InitEffectCreature
     nop
    lui $v0, %hi(D_80153BDD)
    lbu $v0, %lo(D_80153BDD)($v0)
    nop
    ori $v0, $v0, 0x10
    lui $at, %hi(D_80153BDD)
    sb $v0, %lo(D_80153BDD)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table battle 800A080C D_800A080C
.section .rodata.D_800A080C, "a", @progbits
.globl D_800A080C
D_800A080C:
    .word .L800C6F30
    .word .L800C7074
    .word .L800C6FF0
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C6DD4
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C6D30
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C7074
    .word .L800C6EAC

# @routine battle 800C70AC EndSpecialActionTask
# WHAT IT DOES: Drawing task: brings the party back after an effect and lets the battle go on.
# HOW: Waits until no effect task is left, then 14 pictures for the fade.
# Entry: nothing. Exit: nothing.
.section .text.EndSpecialActionTask, "ax", @progbits
.globl EndSpecialActionTask
EndSpecialActionTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sll $a0, $v0, 5
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C71B0
     nop
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    bne $v0, $zero, .L800C7210
     addu $a1, $zero, $zero
    ori $a2, $zero, 0xFF
    lui $v1, %hi(D_80151909)
    addiu $v1, $v1, %lo(D_80151909)
    addiu $a0, $v1, 0x19
.L800C7100:
    lbu $v0, 0x0($a0)
    nop
    ori $v0, $v0, 0x4
    sb $v0, 0x0($a0)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a2, .L800C713C
     addiu $a0, $a0, 0xB9C
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
    sb $v0, 0x0($v1)
.L800C713C:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800C7100
     addiu $v1, $v1, 0xB9C
    lui $v1, %hi(shownFormation)
    lbu $v1, %lo(shownFormation)($v1)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L800C7168
     nop
    jal FadeInOtherEnemies
     nop
.L800C7168:
    lui $v1, %hi(currentDrawTask)
    lh $v1, %lo(currentDrawTask)($v1)
    ori $v0, $zero, 0xE
    lui $at, %hi(actorFadeFrames)
    sb $v0, %lo(actorFadeFrames)($at)
    ori $v0, $zero, 0x1
    sll $v1, $v1, 5
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    ori $v0, $zero, 0xE
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800C7210
     nop
.L800C71B0:
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C71FC
     addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
    lui $at, %hi(D_80153BDE)
    sb $v0, %lo(D_80153BDE)($at)
    j .L800C7210
     nop
.L800C71FC:
    addiu $v0, $v1, -0x1
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800C7210:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800C7220 FadeOutEffectCreatureTask
# WHAT IT DOES: Drawing task: fades the creature of an effect out.
# HOW: 14 pictures, in which it still moves and is drawn.
# Entry: nothing. Exit: nothing.
.section .text.FadeOutEffectCreatureTask, "ax", @progbits
.globl FadeOutEffectCreatureTask
FadeOutEffectCreatureTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sll $a1, $v0, 5
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C728C
     nop
    lui $a0, %hi(D_80153BF6)
    addiu $a0, $a0, %lo(D_80153BF6)
    lbu $v0, 0x0($a0)
    ori $v1, $zero, 0xE
    lui $at, %hi(actorFadeFrames)
    sb $v1, %lo(actorFadeFrames)($at)
    ori $v0, $v0, 0x2
    sb $v0, 0x0($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    j .L800C72F0
     ori $v0, $zero, 0xE
.L800C728C:
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C72EC
     addu $v1, $v0, $zero
    lui $v1, %hi(D_80153BDD)
    addiu $v1, $v1, %lo(D_80153BDD)
    lbu $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x2
    andi $v0, $v0, 0xEF
    sb $v0, 0x0($v1)
    addiu $v0, $zero, -0x1
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_80153BDE)
    sb $v0, %lo(D_80153BDE)($at)
    j .L800C7330
     nop
.L800C72EC:
    addiu $v0, $v1, -0x1
.L800C72F0:
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    jal StartRequestedFades
     ori $a0, $zero, 0x3
    jal RunEffectCreatureScript
     nop
    lui $v0, %hi(D_80153BDD)
    lbu $v0, %lo(D_80153BDD)($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800C7330
     nop
    jal DrawBattleActor
     ori $a0, $zero, 0x3
.L800C7330:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800C7340 RunEffectCreatureTask
# WHAT IT DOES: Effect task: moves and draws the creature of an effect.
# HOW: The first time it is put on its place. When its script has ended, the task that closes the effect takes over. An
#      effect that is no summon is not drawn in its first picture.
# Entry: nothing. Exit: nothing.
.section .text.RunEffectCreatureTask, "ax", @progbits
.globl RunEffectCreatureTask
RunEffectCreatureTask:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effectCreatureState)
    lbu $v1, %lo(effectCreatureState)($v1)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800C73A8
     sw $ra, 0x10($sp)
    addiu $v1, $zero, -0x1
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(specialActionEffect)
    lbu $a0, %lo(specialActionEffect)($a0)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    bne $a0, $zero, .L800C7398
     nop
    lui $a0, %hi(EndSpecialActionTask)
    addiu $a0, $a0, %lo(EndSpecialActionTask)
    j .L800C73A0
     nop
.L800C7398:
    lui $a0, %hi(FadeOutEffectCreatureTask)
    addiu $a0, $a0, %lo(FadeOutEffectCreatureTask)
.L800C73A0:
    jal StartDrawTask
     nop
.L800C73A8:
    lui $v0, %hi(effectCreatureState)
    lbu $v0, %lo(effectCreatureState)($v0)
    nop
    bne $v0, $zero, .L800C740C
     ori $v0, $zero, 0x1
    lui $v1, %hi(creaturePlaceX)
    lhu $v1, %lo(creaturePlaceX)($v1)
    lui $a0, %hi(creaturePlaceY)
    lhu $a0, %lo(creaturePlaceY)($a0)
    lui $a1, %hi(creaturePlaceZ)
    lhu $a1, %lo(creaturePlaceZ)($a1)
    lui $a2, %hi(creatureFacing)
    lhu $a2, %lo(creatureFacing)($a2)
    lui $at, %hi(effectCreatureState)
    sb $v0, %lo(effectCreatureState)($at)
    lui $at, %hi(cameraGlideOn)
    sb $v0, %lo(cameraGlideOn)($at)
    lui $at, %hi(battle_creature_place)
    sh $v1, %lo(battle_creature_place)($at)
    lui $at, %hi(D_80153D22)
    sh $a0, %lo(D_80153D22)($at)
    lui $at, %hi(D_80153D24)
    sh $a1, %lo(D_80153D24)($at)
    lui $at, %hi(D_80153D1A)
    sh $a2, %lo(D_80153D1A)($at)
.L800C740C:
    jal StartRequestedFades
     ori $a0, $zero, 0x3
    jal RunEffectCreatureScript
     nop
    lui $v0, %hi(specialActionEffect)
    lbu $v0, %lo(specialActionEffect)($v0)
    nop
    beq $v0, $zero, .L800C7474
     nop
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    nop
    sll $v1, $v0, 5
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C7474
     ori $v0, $zero, 0x1
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800C7494
     nop
.L800C7474:
    lui $v0, %hi(D_80153BDD)
    lbu $v0, %lo(D_80153BDD)($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800C7494
     nop
    jal DrawBattleActor
     ori $a0, $zero, 0x3
.L800C7494:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C74A4 RunEffectCreatureScript
# WHAT IT DOES: Runs the script of an effect's creature for one picture.
# HOW: Its scripts stand at the start of the second half of its file.
# Entry: nothing. Exit: nothing.
.section .text.RunEffectCreatureScript, "ax", @progbits
.globl RunEffectCreatureScript
RunEffectCreatureScript:
    lui $v0, %hi(D_80153BDD)
    lbu $v0, %lo(D_80153BDD)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800C74D4
     sw $ra, 0x10($sp)
    lui $a3, %hi(effectCreatureModel)
    lw $a3, %lo(effectCreatureModel)($a3)
    ori $a0, $zero, 0x3
    lw $a1, 0x8($a3)
    jal RunActorScript
     addiu $a2, $a3, 0xC
.L800C74D4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C74E4 InitEffectCreature
# WHAT IT DOES: Sets up the creature of an effect as a unit of its own.
# HOW: Turns the offsets of its file into addresses, sets up its bones, its size, its place and how the camera looks at it,
#      and loads its picture. An effect without a creature only gets the flags.
# Entry: effectCreatureModel. Exit: nothing.
.section .text.InitEffectCreature, "ax", @progbits
.globl InitEffectCreature
InitEffectCreature:
    lui $v0, %hi(actionEffectWaiting)
    lbu $v0, %lo(actionEffectWaiting)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(effectCreatureModel)
    lw $s0, %lo(effectCreatureModel)($s0)
    bne $v0, $zero, .L800C768C
     sw $ra, 0x14($sp)
    lw $v0, 0x8($s0)
    addu $a1, $zero, $zero
    addu $v0, $v0, $s0
    addu $a0, $v0, $zero
    sw $a0, 0x8($s0)
.L800C7518:
    lw $v0, 0x0($a0)
    lw $v1, 0x8($s0)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $v1
    sw $v0, 0x0($a0)
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L800C7518
     addiu $a0, $a0, 0x4
    ori $a0, $zero, 0x3
    lui $v0, %hi(effectCreatureModel)
    lw $v0, %lo(effectCreatureModel)($v0)
    lw $a1, 0x4($s0)
    addu $a2, $zero, $zero
    jal ResetActorMatrices
     addu $a1, $v0, $a1
    addu $a1, $zero, $zero
    lui $v1, %hi(D_8015138F)
    addiu $v1, $v1, %lo(D_8015138F)
    addiu $t0, $v1, -0x19
    lui $v0, %hi(creatureCameraViews)
    addiu $v0, $v0, %lo(creatureCameraViews)
    addiu $a3, $v0, 0xC
    addiu $a2, $v1, -0x25
    addu $a0, $v0, $zero
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_80153BC0)
    sh $zero, %lo(D_80153BC0)($at)
    lui $at, %hi(D_80153BC2)
    sh $zero, %lo(D_80153BC2)($at)
    lui $at, %hi(D_80153BDF)
    sb $zero, %lo(D_80153BDF)($at)
    lui $at, %hi(D_80153BBE)
    sh $v0, %lo(D_80153BBE)($at)
    sb $zero, 0x0($v1)
    ori $v1, $zero, 0x1C0
    ori $v0, $zero, 0x200
    lui $at, %hi(D_8015138C)
    sh $zero, %lo(D_8015138C)($at)
    lui $at, %hi(D_80151360)
    sh $v1, %lo(D_80151360)($at)
    lui $at, %hi(D_80151362)
    sh $v0, %lo(D_80151362)($at)
    lui $at, %hi(D_80151364)
    sh $v1, %lo(D_80151364)($at)
    lui $at, %hi(D_80151366)
    sh $zero, %lo(D_80151366)($at)
.L800C75D0:
    lhu $v0, 0x0($a0)
    addiu $a0, $a0, 0x2
    addiu $a1, $a1, 0x1
    sh $v0, 0x0($a2)
    lhu $v0, 0x0($a3)
    addiu $a3, $a3, 0x2
    addiu $a2, $a2, 0x2
    sh $v0, 0x0($t0)
    slti $v0, $a1, 0x6
    bne $v0, $zero, .L800C75D0
     addiu $t0, $t0, 0x2
    ori $a1, $zero, 0xF
    lui $v0, %hi(D_80153BCC)
    addiu $v0, $v0, %lo(D_80153BCC)
    addiu $v1, $v0, 0x26
    lui $at, %hi(D_80153BCE)
    sh $zero, %lo(D_80153BCE)($at)
    sh $zero, 0x0($v0)
    lui $at, %hi(D_8015138A)
    sh $zero, %lo(D_8015138A)($at)
    lui $at, %hi(D_80153D24)
    sh $zero, %lo(D_80153D24)($at)
    lui $at, %hi(D_80153D22)
    sh $zero, %lo(D_80153D22)($at)
    lui $at, %hi(battle_creature_place)
    sh $zero, %lo(battle_creature_place)($at)
    lui $at, %hi(battle_creature_turn_z)
    sh $zero, %lo(battle_creature_turn_z)($at)
    lui $at, %hi(battle_creature_turn_x)
    sh $zero, %lo(battle_creature_turn_x)($at)
    lui $at, %hi(D_80153D1A)
    sh $zero, %lo(D_80153D1A)($at)
.L800C7650:
    sb $zero, 0x0($v1)
    addiu $a1, $a1, -0x1
    bgez $a1, .L800C7650
     addiu $v1, $v1, -0x1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lw $v0, 0x0($s0)
    lui $v1, %hi(effectCreatureModel)
    lw $v1, %lo(effectCreatureModel)($v1)
    sll $v0, $v0, 2
    addu $v0, $s0, $v0
    lw $a0, 0x0($v0)
    addu $a3, $zero, $zero
    jal EffectTexturesLoad
     addu $a0, $v1, $a0
.L800C768C:
    ori $v0, $zero, 0x80
    lui $at, %hi(D_80153BDD)
    sb $v0, %lo(D_80153BDD)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_80153BF6)
    sb $v0, %lo(D_80153BF6)($at)
    lui $at, %hi(D_80163787)
    sb $zero, %lo(D_80163787)($at)
    lui $at, %hi(D_80153BBA)
    sh $zero, %lo(D_80153BBA)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
