# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_otsunami 801B0BC8 StartBigWaveTask
# WHAT IT DOES: Starts the attack with the great wave.
# HOW: Sends the textures to video RAM, makes the table of sines and starts the task that runs the wave. The wave runs the other way when the
#      attacker stands behind the targets.
# Entry: the targets as a set of bits, the attacker. Exit: the targets are kept in a global.
.section .text.StartBigWaveTask, "ax", @progbits
.globl StartBigWaveTask
StartBigWaveTask:
    addiu $sp, $sp, -0x28
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(BigWavePacketBufferTask)
    addiu $a0, $a0, %lo(BigWavePacketBufferTask)
    sw $ra, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    lui $a0, %hi(big_wave_textures)
    addiu $a0, $a0, %lo(big_wave_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $s1, $zero, $zero
    lui $s3, %hi(big_wave_sines)
    addiu $s3, $s3, %lo(big_wave_sines)
    lui $at, %hi(big_wave_targets)
    sh $s4, %lo(big_wave_targets)($at)
    sll $s0, $s1, 16
.L801B0C28:
    sra $s0, $s0, 16
    jal rsin
     addu $a0, $s0, $zero
    sll $s0, $s0, 1
    addu $s0, $s0, $s3
    sh $v0, 0x0($s0)
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1000
    bne $v0, $zero, .L801B0C28
     sll $s0, $s1, 16
    lui $a0, %hi(RunBigWave)
    addiu $a0, $a0, %lo(RunBigWave)
    jal StartEffectTask
     nop
    addu $a0, $s2, $zero
    sll $a1, $s2, 1
    addu $a1, $a1, $s2
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s2
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151D14)
    addiu $at, $at, %lo(D_80151D14)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s4, $zero
    jal GetTargetsCentre
     addiu $a1, $s0, 0xC
    lh $v1, 0x8($s0)
    lh $v0, 0x10($s0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B0CF0
     ori $a0, $zero, 0x132
    lui $v0, %hi(big_wave_direction)
    lh $v0, %lo(big_wave_direction)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(big_wave_direction)
    sh $v0, %lo(big_wave_direction)($at)
.L801B0CF0:
    addu $a1, $s2, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
