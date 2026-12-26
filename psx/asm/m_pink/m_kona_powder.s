# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_pink 801B1030 RunPinkParticles
# WHAT IT DOES: Draws and moves all hearts.
# HOW: Goes through the 150 places and frees those that are done. It ends when the pink of the screen is over.
# Entry: nothing. Exit: the global with the heart's number is 150.
.section .text.RunPinkParticles, "ax", @progbits
.globl RunPinkParticles
RunPinkParticles:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    lui $s0, %hi(pink_particles)
    addiu $s0, $s0, %lo(pink_particles)
    sw $s3, 0x1C($sp)
    ori $s3, $zero, 0x1
    sw $s2, 0x18($sp)
    addiu $s2, $zero, -0x1
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x14($sp)
    lui $at, %hi(pink_particle_number)
    sh $zero, %lo(pink_particle_number)($at)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
.L801B1078:
    lh $v0, 0x0($s0)
    nop
    bne $v0, $s3, .L801B10A8
     nop
    jal DrawPinkParticle
     nop
    lh $v0, 0x0($s0)
    nop
    bne $v0, $s2, .L801B10A8
     nop
    sh $zero, 0x2($s0)
    sh $zero, 0x0($s0)
.L801B10A8:
    lui $v0, %hi(pink_particle_number)
    lhu $v0, %lo(pink_particle_number)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(pink_particle_number)
    sh $v0, %lo(pink_particle_number)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x96
    bne $v0, $zero, .L801B1078
     addiu $s0, $s0, 0x20
    lui $v1, %hi(pink_hearts_done)
    lh $v1, %lo(pink_hearts_done)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B10EC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B10EC:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_pink 801B110C StartPinkParticles
# WHAT IT DOES: Frees all places for hearts and starts the task that draws them.
# HOW: Clears the state and the frame of each.
# Entry: nothing. Exit: nothing.
.section .text.StartPinkParticles, "ax", @progbits
.globl StartPinkParticles
StartPinkParticles:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $v1, %hi(pink_particles)
    addiu $v1, $v1, %lo(pink_particles)
    addu $a0, $zero, $zero
.L801B1120:
    sh $zero, 0x2($v1)
    sh $zero, 0x0($v1)
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x96
    bne $v0, $zero, .L801B1120
     addiu $v1, $v1, 0x20
    lui $a0, %hi(RunPinkParticles)
    addiu $a0, $a0, %lo(RunPinkParticles)
    jal StartEffectTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_pink 801B1164 TakePinkParticle
# WHAT IT DOES: Takes a free place for a heart.
# HOW: The first one that is free is marked as used. When there is none it plays a sound and gives back no number of its own: the caller gets
#      whatever the sound routine left behind.
# Entry: nothing. Exit: the heart's number.
.section .text.TakePinkParticle, "ax", @progbits
.globl TakePinkParticle
TakePinkParticle:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $v1, %hi(pink_particles)
    addiu $v1, $v1, %lo(pink_particles)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
.L801B117C:
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801B1198
     sll $v0, $a0, 16
    sh $a1, 0x0($v1)
    j .L801B11C4
     sra $v0, $v0, 16
.L801B1198:
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x96
    bne $v0, $zero, .L801B117C
     addiu $v1, $v1, 0x20
    ori $a0, $zero, 0x6
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B11C4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
