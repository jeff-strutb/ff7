# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gattai 801B0000 TransformWaitFrames
# WHAT IT DOES: Waits some frames and ends.
# HOW: Its only use is that a task of the effect is running, so the battle waits for it.
# Entry: nothing; the running task's place.vx holds the frames left. Exit: nothing.
.section .text.TransformWaitFrames, "ax", @progbits
.globl TransformWaitFrames
TransformWaitFrames:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    nop
    sll $v1, $v0, 5
    lui $at, %hi(D_80162D78)
    addiu $at, $at, %lo(D_80162D78)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801B003C
     addiu $v0, $zero, -0x1
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L801B003C:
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
    jr $ra
     nop

# @routine m_gattai 801B007C StartTransformLimitEffect
# WHAT IT DOES: Starts what is seen as a hero turns into a monster.
# HOW: A task holds the battle for 30 frames, a drawing task of the battle changes the hero's size for the 16 frames in
#      its place.vx (place.vy is the hero, frame the size's start), a sound plays, and the two others of the party are asked to
#      fade.
# Entry: targets (not used), the hero's number. Exit: 0.
.section .text.StartTransformLimitEffect, "ax", @progbits
.globl StartTransformLimitEffect
StartTransformLimitEffect:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $a0, %hi(TransformWaitFrames)
    addiu $a0, $a0, %lo(TransformWaitFrames)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(ScaleActorDrawTask)
    addiu $a0, $a0, %lo(ScaleActorDrawTask)
    sll $v0, $v0, 5
    ori $v1, $zero, 0x1E
    lui $at, %hi(D_80162D78)
    addiu $at, $at, %lo(D_80162D78)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    ori $v1, $zero, 0x10
    lui $at, %hi(D_801625F0)
    addiu $at, $at, %lo(D_801625F0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0x100
    lui $at, %hi(D_801625F2)
    addiu $at, $at, %lo(D_801625F2)
    addu $at, $at, $v0
    sh $s0, 0x0($at)
    lui $at, %hi(D_801625EE)
    addiu $at, $at, %lo(D_801625EE)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v0, $zero, 0xE
    lui $at, %hi(actorFadeFrames)
    sb $v0, %lo(actorFadeFrames)($at)
    jal PlayBattleSoundCentred
     ori $a0, $zero, 0x29
    bne $s0, $zero, .L801B0144
     ori $v0, $zero, 0x1
    lui $v0, %hi(D_801528BA)
    addiu $v0, $v0, %lo(D_801528BA)
    lbu $v1, 0x0($v0)
    lui $a0, %hi(D_80153456)
    lbu $a0, %lo(D_80153456)($a0)
    ori $v1, $v1, 0x2
    ori $a0, $a0, 0x2
    sb $v1, 0x0($v0)
    lui $at, %hi(D_80153456)
    sb $a0, %lo(D_80153456)($at)
    ori $v0, $zero, 0x1
.L801B0144:
    bne $s0, $v0, .L801B0178
     ori $v0, $zero, 0x2
    lui $v0, %hi(D_80151D1E)
    addiu $v0, $v0, %lo(D_80151D1E)
    lbu $v1, 0x0($v0)
    lui $a0, %hi(D_80153456)
    lbu $a0, %lo(D_80153456)($a0)
    ori $v1, $v1, 0x2
    ori $a0, $a0, 0x2
    sb $v1, 0x0($v0)
    lui $at, %hi(D_80153456)
    sb $a0, %lo(D_80153456)($at)
    ori $v0, $zero, 0x2
.L801B0178:
    bne $s0, $v0, .L801B01AC
     addu $v0, $zero, $zero
    lui $v0, %hi(D_80151D1E)
    addiu $v0, $v0, %lo(D_80151D1E)
    lbu $v1, 0x0($v0)
    lui $a0, %hi(D_801528BA)
    lbu $a0, %lo(D_801528BA)($a0)
    ori $v1, $v1, 0x2
    ori $a0, $a0, 0x2
    sb $v1, 0x0($v0)
    lui $at, %hi(D_801528BA)
    sb $a0, %lo(D_801528BA)($at)
    addu $v0, $zero, $zero
.L801B01AC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
