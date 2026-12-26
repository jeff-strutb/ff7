# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hado 801B13F4 RunWaveShot
# WHAT IT DOES: Runs the wave shot on one target frame by frame.
# HOW: Frame 0 starts the light at the attacker, the beam and the ball. Explosions show at random places around the target in
#      frames 7 to 13, two a frame. Frame 10 opens the dome with a ring and throws up 20 fragments with a sound. Frame 35 tells
#      the battle of the hit. The task ends at 45 and the stage gets light again.
# Entry: nothing; the running task has the place the shot leaves from, and the target's middle where others have their step.
# Exit: nothing.
.section .text.RunWaveShot, "ax", @progbits
.globl RunWaveShot
RunWaveShot:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x40
    sw $s3, 0x34($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1830
     addu $s2, $v0, $s3
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B15AC
     nop
    lui $a0, %hi(DrawWaveShotMuzzleLight)
    addiu $a0, $a0, %lo(DrawWaveShotMuzzleLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B15AC
     nop
    lui $a0, %hi(DrawWaveShotBeam)
    addiu $a0, $a0, %lo(DrawWaveShotBeam)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lhu $v1, 0xC($s2)
    lhu $v0, 0x4($s1)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x10($sp)
    lhu $v1, 0xE($s2)
    lhu $v0, 0x6($s1)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x12($sp)
    lhu $v1, 0x10($s2)
    lhu $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x14($sp)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $a0, 0x576
    ori $a0, $a0, 0x19F1
    addu $s0, $v0, $zero
    sll $v0, $s0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 9
    mult $v1, $a0
    lui $a0, %hi(DrawWaveShotBall)
    addiu $a0, $a0, %lo(DrawWaveShotBall)
    sra $v1, $v1, 31
    sh $zero, 0x1A($s1)
    mfhi $v0
    sra $v0, $v0, 6
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x18($s1)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    sh $s0, 0x18($s1)
    sh $zero, 0x1A($s1)
    sh $v0, 0x8($s1)
.L801B15AC:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x7
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B16C8
     nop
    addu $s0, $zero, $zero
    lui $s3, 0x1B4E
    ori $s3, $s3, 0x81B5
.L801B15D0:
    lui $a0, %hi(DrawWaveShotExplosion)
    addiu $a0, $a0, %lo(DrawWaveShotExplosion)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $v0, $v1
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xC($s2)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x4($s1)
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xE($s2)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x6($s1)
    mult $v0, $s3
    addiu $a1, $s0, 0x1
    addu $s0, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0x10($s2)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    bne $a1, $zero, .L801B15D0
     sh $v1, 0x8($s1)
.L801B16C8:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B17EC
     ori $v0, $zero, 0x23
    lui $a0, %hi(DrawWaveShotDome)
    addiu $a0, $a0, %lo(DrawWaveShotDome)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    lhu $v1, 0xC($s2)
    addu $s1, $v0, $s0
    sh $zero, 0x6($s1)
    sh $v1, 0x4($s1)
    lhu $v0, 0x10($s2)
    lui $a0, %hi(DrawWaveShotRing)
    addiu $a0, $a0, %lo(DrawWaveShotRing)
    sh $zero, 0x16($s1)
    jal StartEffectTask
     sh $v0, 0x8($s1)
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lhu $v1, 0xC($s2)
    addiu $v0, $zero, -0x12C
    sh $v0, 0x6($s1)
    sh $v1, 0x4($s1)
    lhu $v0, 0x10($s2)
    addu $s0, $zero, $zero
    sh $v0, 0x8($s1)
.L801B1740:
    lui $a0, %hi(DrawWaveShotFragment)
    addiu $a0, $a0, %lo(DrawWaveShotFragment)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addiu $a0, $zero, -0xFA
    lhu $v0, 0xC($s2)
    ori $a1, $zero, 0x64
    sh $v0, 0x4($s1)
    lhu $v0, 0x10($s2)
    addiu $a2, $s1, 0xC
    sh $zero, 0x6($s1)
    jal RandomPointOnSphere
     sh $v0, 0x8($s1)
    jal func_80042DA8
     nop
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    addiu $a1, $s0, 0x1
    addu $s0, $a1, $zero
    sra $a0, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x14
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    bne $a1, $zero, .L801B1740
     sh $v0, 0x16($s1)
    ori $a0, $zero, 0x176
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x23
.L801B17EC:
    bne $v1, $v0, .L801B1800
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
.L801B1800:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x2D
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1830
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
.L801B1830:
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
