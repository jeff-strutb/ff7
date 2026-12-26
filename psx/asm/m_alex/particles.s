# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_alex 801B2AE4 ParticlesClear
# WHAT IT DOES: Empties the list of particles.
# HOW: A particle without a routine is free.
# Entry: nothing. Exit: nothing.
.section .text.ParticlesClear, "ax", @progbits
.globl ParticlesClear
ParticlesClear:
    ori $v1, $zero, 0xC7
    lui $v0, %hi(D_801F1C24)
    addiu $v0, $v0, %lo(D_801F1C24)
.L801B2AF0:
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B2AF0
     addiu $v0, $v0, -0x4
    jr $ra
     nop

# @routine m_alex 801B2B08 StartAlexanderParticle
# WHAT IT DOES: Starts a particle.
# HOW: Takes the first free place, gives it the routine and sets its state and frame to 0.
# Entry: the routine that runs it. Exit: its record, or 0 when the list is full.
.section .text.StartAlexanderParticle, "ax", @progbits
.globl StartAlexanderParticle
StartAlexanderParticle:
    addu $a2, $zero, $zero
    lui $a3, %hi(effect_particles)
    addiu $a3, $a3, %lo(effect_particles)
    addu $a1, $zero, $zero
    lui $v1, %hi(particle_routines)
    addiu $v1, $v1, %lo(particle_routines)
.L801B2B20:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801B2B5C
     addu $v0, $a3, $zero
    sw $a0, 0x0($v1)
    lui $at, %hi(effect_particles)
    addiu $at, $at, %lo(effect_particles)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    lui $at, %hi(D_801F064A)
    addiu $at, $at, %lo(D_801F064A)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    j .L801B2B78
     nop
.L801B2B5C:
    addiu $a3, $a3, 0x18
    addiu $a1, $a1, 0x18
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0xC8
    bne $v0, $zero, .L801B2B20
     addiu $v1, $v1, 0x4
    addu $v0, $zero, $zero
.L801B2B78:
    jr $ra
     nop

# @routine m_alex 801B2B80 RunAlexanderParticles
# WHAT IT DOES: Runs all particles, once in each frame.
# HOW: A particle whose state has become -1 is taken out. The task ends when no particle is left and no other task runs.
# Entry: nothing. Exit: nothing.
.section .text.RunAlexanderParticles, "ax", @progbits
.globl RunAlexanderParticles
RunAlexanderParticles:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(particle_routines)
    addiu $s0, $s0, %lo(particle_routines)
    sw $s2, 0x18($sp)
    lui $s2, %hi(effect_particles)
    addiu $s2, $s2, %lo(effect_particles)
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
.L801B2BD4:
    lw $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B2C14
     nop
    jalr $v0
     addu $a0, $s2, $zero
    lui $at, %hi(effect_particles)
    addiu $at, $at, %lo(effect_particles)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L801B2C10
     nop
    j .L801B2C14
     sw $zero, 0x0($s0)
.L801B2C10:
    addiu $s4, $s4, 0x1
.L801B2C14:
    addiu $s0, $s0, 0x4
    addiu $s2, $s2, 0x18
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0xC8
    bne $v0, $zero, .L801B2BD4
     addiu $s1, $s1, 0x18
    bne $s4, $zero, .L801B2C50
     nop
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B2C50
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B2C50:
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
