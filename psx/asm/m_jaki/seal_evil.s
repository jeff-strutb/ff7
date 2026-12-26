# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_jaki 801B0028 ClearSealEvilParticles
# WHAT IT DOES: Makes the whole list of particles free.
# HOW: A particle is in use when it has a routine.
# Entry: nothing. Exit: the list.
.section .text.ClearSealEvilParticles, "ax", @progbits
.globl ClearSealEvilParticles
ClearSealEvilParticles:
    ori $v1, $zero, 0x95
    lui $v0, %hi(D_801D4A0C)
    addiu $v0, $v0, %lo(D_801D4A0C)
.L801B0034:
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B0034
     addiu $v0, $v0, -0x4
    jr $ra
     nop

# @routine m_jaki 801B004C TakeSealEvilParticle
# WHAT IT DOES: Takes a free particle and gives it its routine.
# HOW: Goes through the list from its start.
# Entry: the routine that draws and moves it. Exit: the particle, or 0 when all are in use.
.section .text.TakeSealEvilParticle, "ax", @progbits
.globl TakeSealEvilParticle
TakeSealEvilParticle:
    addu $a2, $zero, $zero
    lui $a3, %hi(seal_evil_particles)
    addiu $a3, $a3, %lo(seal_evil_particles)
    addu $a1, $zero, $zero
    lui $v1, %hi(seal_evil_particle_routines)
    addiu $v1, $v1, %lo(seal_evil_particle_routines)
.L801B0064:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801B00A0
     addu $v0, $a3, $zero
    sw $a0, 0x0($v1)
    lui $at, %hi(seal_evil_particles)
    addiu $at, $at, %lo(seal_evil_particles)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    lui $at, %hi(D_801D3752)
    addiu $at, $at, %lo(D_801D3752)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    j .L801B00BC
     nop
.L801B00A0:
    addiu $a3, $a3, 0x1C
    addiu $a1, $a1, 0x1C
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x96
    bne $v0, $zero, .L801B0064
     addiu $v1, $v1, 0x4
    addu $v0, $zero, $zero
.L801B00BC:
    jr $ra
     nop

# @routine m_jaki 801B00C4 RunSealEvilParticles
# WHAT IT DOES: Draws and moves all particles.
# HOW: A particle whose kind has become -1 is free again. The task ends when no particle is left and no other task runs.
# Entry: nothing; the running task. Exit: the list.
.section .text.RunSealEvilParticles, "ax", @progbits
.globl RunSealEvilParticles
RunSealEvilParticles:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(seal_evil_particle_routines)
    addiu $s0, $s0, %lo(seal_evil_particle_routines)
    sw $s2, 0x18($sp)
    lui $s2, %hi(seal_evil_particles)
    addiu $s2, $s2, %lo(seal_evil_particles)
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
.L801B0118:
    lw $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B0158
     nop
    jalr $v0
     addu $a0, $s2, $zero
    lui $at, %hi(seal_evil_particles)
    addiu $at, $at, %lo(seal_evil_particles)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L801B0154
     nop
    j .L801B0158
     sw $zero, 0x0($s0)
.L801B0154:
    addiu $s4, $s4, 0x1
.L801B0158:
    addiu $s0, $s0, 0x4
    addiu $s2, $s2, 0x1C
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x96
    bne $v0, $zero, .L801B0118
     addiu $s1, $s1, 0x1C
    bne $s4, $zero, .L801B0194
     nop
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B0194
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B0194:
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

# @routine m_jaki 801B01BC DrawSealEvilSpark
# WHAT IT DOES: Draws one spark and moves it on.
# HOW: A sprite that faces the camera. It gets bright in two frames and dark in three.
# Entry: the spark. Exit: the packet pointer moves on.
.section .text.DrawSealEvilSpark, "ax", @progbits
.globl DrawSealEvilSpark
DrawSealEvilSpark:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L801B0204
     sll $v0, $v1, 6
    addiu $v1, $v1, -0x2
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L801B0224
     sll $v0, $v1, 7
    subu $v0, $zero, $v0
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    addiu $v0, $v0, -0x80
.L801B0204:
    lui $at, %hi(D_801B242A)
    sb $v0, %lo(D_801B242A)($at)
    lui $at, %hi(D_801B2429)
    sb $v0, %lo(D_801B2429)($at)
    lui $at, %hi(D_801B2428)
    sb $v0, %lo(D_801B2428)($at)
    j .L801B0230
     addiu $a0, $s0, 0x4
.L801B0224:
    addiu $v0, $zero, -0x1
    j .L801B02B0
     sh $v0, 0x0($s0)
.L801B0230:
    lh $a1, 0x18($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801B242C)
    addiu $v1, $v1, %lo(D_801B242C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x0($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(seal_evil_next_packet)
    lw $a3, %lo(seal_evil_next_packet)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $at, %hi(seal_evil_next_packet)
    sw $v0, %lo(seal_evil_next_packet)($at)
    lhu $v0, 0x2($s0)
    lhu $v1, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $a1, 0x10($s0)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s0)
    lhu $v0, 0x6($s0)
    lhu $a0, 0xE($s0)
    sh $v1, 0x4($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s0)
    sh $v1, 0x8($s0)
.L801B02B0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_jaki 801B02C4 DrawSealEvilStreak
# WHAT IT DOES: Draws one streak of light and moves it on.
# HOW: A sprite that lies along its own way and is turned about it to the camera. It gets bright in two frames and dark in three.
# Entry: the streak. Exit: the packet pointer moves on.
.section .text.DrawSealEvilStreak, "ax", @progbits
.globl DrawSealEvilStreak
DrawSealEvilStreak:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x18($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x20
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B0300
     lui $s1, 0x1F80
    j .L801B0330
     sll $v0, $v1, 6
.L801B0300:
    addiu $v1, $v1, -0x2
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L801B0350
     lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
.L801B0330:
    lui $at, %hi(D_801B2436)
    sb $v0, %lo(D_801B2436)($at)
    lui $at, %hi(D_801B2435)
    sb $v0, %lo(D_801B2435)($at)
    lui $at, %hi(D_801B2434)
    sb $v0, %lo(D_801B2434)($at)
    j .L801B035C
     nop
.L801B0350:
    addiu $v0, $zero, -0x1
    j .L801B0438
     sh $v0, 0x0($s0)
.L801B035C:
    lw $v1, 0x14($s0)
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x14($v1)
    lw $v1, 0x14($s0)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x18($v1)
    lw $v1, 0x14($s0)
    lh $v0, 0x8($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x1C($v1)
    lw $a1, 0x14($s0)
    jal CompMatrix
     addu $a2, $s1, $zero
    jal OrthonormalizeFromSecondColumn
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    lh $v0, 0x18($s0)
    addu $a1, $s2, $zero
    sw $v0, 0x8($a1)
    sw $v0, 0x4($a1)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(seal_evil_streak_request)
    addiu $a0, $a0, %lo(seal_evil_streak_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(seal_evil_next_packet)
    lw $a3, %lo(seal_evil_next_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(seal_evil_next_packet)
    sw $v0, %lo(seal_evil_next_packet)($at)
    lhu $v0, 0x2($s0)
    lhu $v1, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $a1, 0x10($s0)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s0)
    lhu $v0, 0x6($s0)
    lhu $a0, 0xE($s0)
    sh $v1, 0x4($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s0)
    sh $v1, 0x8($s0)
.L801B0438:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_jaki 801B0454 StartSealEvilParticles
# WHAT IT DOES: Starts the particles of one target, for 15 frames.
# HOW: Each begins five steps away in a direction by chance, from level to straight up, and so reaches the target when it goes dark. A streak also
#      gets a matrix that lays it along its way, from a list that goes round.
# Entry: nothing; the running task holds the target's middle. Exit: the list of particles.
.section .text.StartSealEvilParticles, "ax", @progbits
.globl StartSealEvilParticles
StartSealEvilParticles:
    addiu $sp, $sp, -0x40
    sw $s4, 0x30($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x8
    sw $s2, 0x28($sp)
    addu $s2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s3, 0x2C($sp)
    sw $s1, 0x24($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lui $v0, %hi(seal_evil_sparks_per_frame)
    lw $v0, %lo(seal_evil_sparks_per_frame)($v0)
    lui $s1, %hi(D_1F800004)
    sw $ra, 0x38($sp)
    sw $s5, 0x34($sp)
    blez $v0, .L801B0630
     sw $s0, 0x20($sp)
.L801B04A8:
    lui $a0, %hi(DrawSealEvilSpark)
    addiu $a0, $a0, %lo(DrawSealEvilSpark)
    jal TakeSealEvilParticle
     nop
    addu $s0, $v0, $zero
    jal func_80042DA8
     sh $zero, %lo(D_1F800000)($s1)
    andi $v0, $v0, 0xFFF
    jal func_80042DA8
     sh $v0, %lo(D_1F800002)($s1)
    addu $a0, $s1, $zero
    addu $a1, $s4, $zero
    andi $v0, $v0, 0x7FF
    subu $v0, $zero, $v0
    jal RotMatrixYXZ
     sh $v0, %lo(D_1F800004)($s1)
    jal func_80042DA8
     nop
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    addu $a0, $s4, $zero
    addu $a1, $s1, $zero
    addu $a2, $s1, $zero
    sra $v1, $v0, 31
    sh $zero, %lo(D_1F800002)($s1)
    sh $zero, %lo(D_1F800004)($s1)
    mfhi $a3
    sra $a3, $a3, 5
    subu $a3, $a3, $v1
    sll $v1, $a3, 5
    subu $v1, $v1, $a3
    sll $v1, $v1, 2
    addu $v1, $v1, $a3
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1F4
    jal ApplyMatrixSV
     sh $v0, %lo(D_1F800000)($s1)
    lh $a0, %lo(D_1F800000)($s1)
    lhu $v1, 0x4($s3)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    sh $v1, 0x4($s0)
    lhu $v0, %lo(D_1F800002)($s1)
    lhu $a0, 0x6($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    addu $a0, $a0, $v1
    sh $a0, 0x6($s0)
    lhu $v0, %lo(D_1F800004)($s1)
    lhu $a0, 0x8($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    addu $a0, $a0, $v1
    sh $a0, 0x8($s0)
    lhu $v0, %lo(D_1F800000)($s1)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0xC($s0)
    lhu $v0, %lo(D_1F800002)($s1)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0xE($s0)
    lhu $v0, %lo(D_1F800004)($s1)
    nop
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B05E0
     addiu $s2, $s2, 0x1
    addiu $v0, $v1, 0xFFF
.L801B05E0:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    jal func_80042DA8
     sh $v0, 0x18($s0)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $a0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    lui $v1, %hi(seal_evil_sparks_per_frame)
    lw $v1, %lo(seal_evil_sparks_per_frame)($v1)
    subu $v0, $v0, $a0
    slt $v1, $s2, $v1
    bne $v1, $zero, .L801B04A8
     sh $v0, 0x0($s0)
.L801B0630:
    lui $v0, %hi(seal_evil_streaks_per_frame)
    lw $v0, %lo(seal_evil_streaks_per_frame)($v0)
    nop
    blez $v0, .L801B0858
     addu $s2, $zero, $zero
    lui $s5, %hi(seal_evil_streak_matrices)
    addiu $s5, $s5, %lo(seal_evil_streak_matrices)
.L801B064C:
    lui $a0, %hi(DrawSealEvilStreak)
    addiu $a0, $a0, %lo(DrawSealEvilStreak)
    jal TakeSealEvilParticle
     nop
    addu $s0, $v0, $zero
    jal func_80042DA8
     sh $zero, %lo(D_1F800000)($s1)
    andi $v0, $v0, 0xFFF
    jal func_80042DA8
     sh $v0, %lo(D_1F800002)($s1)
    addu $a0, $s1, $zero
    addu $a1, $s4, $zero
    andi $v0, $v0, 0x7FF
    subu $v0, $zero, $v0
    jal RotMatrixYXZ
     sh $v0, %lo(D_1F800004)($s1)
    jal func_80042DA8
     nop
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    addu $a0, $s4, $zero
    addu $a1, $s1, $zero
    addu $a2, $s1, $zero
    sra $v1, $v0, 31
    sh $zero, %lo(D_1F800002)($s1)
    sh $zero, %lo(D_1F800004)($s1)
    mfhi $a3
    sra $a3, $a3, 5
    subu $a3, $a3, $v1
    sll $v1, $a3, 5
    subu $v1, $v1, $a3
    sll $v1, $v1, 2
    addu $v1, $v1, $a3
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1F4
    jal ApplyMatrixSV
     sh $v0, %lo(D_1F800000)($s1)
    lh $a0, %lo(D_1F800000)($s1)
    lhu $v1, 0x4($s3)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    sh $v1, 0x4($s0)
    lhu $v0, %lo(D_1F800002)($s1)
    lhu $a0, 0x6($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    addu $a0, $a0, $v1
    sh $a0, 0x6($s0)
    lhu $v0, %lo(D_1F800004)($s1)
    lhu $a0, 0x8($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    addu $a0, $a0, $v1
    sh $a0, 0x8($s0)
    lhu $v0, %lo(D_1F800000)($s1)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0xC($s0)
    lhu $v0, %lo(D_1F800002)($s1)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0xE($s0)
    lhu $v0, %lo(D_1F800004)($s1)
    nop
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0784
     addiu $s2, $s2, 0x1
    addiu $v0, $v1, 0xFFF
.L801B0784:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    jal func_80042DA8
     sh $v0, 0x18($s0)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    addu $a0, $s1, $zero
    addu $a1, $s4, $zero
    sra $v1, $v0, 31
    mfhi $a2
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x0($s0)
    addu $a0, $s4, $zero
    lui $a2, %hi(seal_evil_next_matrix)
    lw $a2, %lo(seal_evil_next_matrix)($a2)
    lui $a1, %hi(seal_evil_streak_turn)
    addiu $a1, $a1, %lo(seal_evil_streak_turn)
    sll $a2, $a2, 5
    jal MulMatrix0
     addu $a2, $a2, $s5
    lui $v1, 0x1B4E
    lui $v0, %hi(seal_evil_next_matrix)
    lw $v0, %lo(seal_evil_next_matrix)($v0)
    ori $v1, $v1, 0x81B5
    addiu $a0, $v0, 0x1
    mult $a0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $s5
    sw $v0, 0x14($s0)
    sra $v0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $v0, %hi(seal_evil_streaks_per_frame)
    lw $v0, %lo(seal_evil_streaks_per_frame)($v0)
    subu $a0, $a0, $v1
    lui $at, %hi(seal_evil_next_matrix)
    sw $a0, %lo(seal_evil_next_matrix)($at)
    slt $v0, $s2, $v0
    bne $v0, $zero, .L801B064C
     nop
.L801B0858:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B0880
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0880:
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_jaki 801B08A8 RunSealEvilOnTarget
# WHAT IT DOES: Runs the effect on one target.
# HOW: The particles start at once, the target is hit in frame 15, and the task ends in frame 35.
# Entry: nothing; the running task holds the target and its middle. Exit: the particles' task.
.section .text.RunSealEvilOnTarget, "ax", @progbits
.globl RunSealEvilOnTarget
RunSealEvilOnTarget:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B0918
     nop
    lui $a0, %hi(StartSealEvilParticles)
    addiu $a0, $a0, %lo(StartSealEvilParticles)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
.L801B0918:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B093C
     ori $v0, $zero, 0x23
    lh $a0, 0x0($s0)
    jal ShowTargetHit
     nop
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x23
.L801B093C:
    bne $v1, $v0, .L801B0948
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0948:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_jaki 801B09F0 RunSealEvilLights
# WHAT IT DOES: Makes the sounds and lets the screen flash white twice.
# HOW: A timetable: the first sound at once, white with a sound in frames 25 and 30, back from white from frames 26 and 31 on.
# Entry: nothing; the running task counts the frames. Exit: it ends in frame 35.
.section .text.RunSealEvilLights, "ax", @progbits
.globl RunSealEvilLights
RunSealEvilLights:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0ACC
     addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B0A50
     nop
    lui $a0, %hi(seal_evil_targets)
    lw $a0, %lo(seal_evil_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x241
.L801B0A50:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x19
    beq $v1, $v0, .L801B0A78
     ori $v0, $zero, 0x1A
    bne $v1, $v0, .L801B0A70
     ori $v0, $zero, 0x1E
    j .L801B0AA0
     ori $a0, $zero, 0x5
.L801B0A70:
    bne $v1, $v0, .L801B0A98
     ori $v0, $zero, 0x1F
.L801B0A78:
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x189
    j .L801B0AA8
     nop
.L801B0A98:
    bne $v1, $v0, .L801B0AA8
     ori $a0, $zero, 0xA
.L801B0AA0:
    jal FadeScreenFromWhite
     nop
.L801B0AA8:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x23
    bne $v1, $v0, .L801B0ABC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0ABC:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0ACC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_jaki 801B0B40 StartSealEvil
# WHAT IT DOES: Starts Seal Evil: its textures, its packets, its lists and one task for each target.
# HOW: The more targets there are, the fewer particles each gets in a frame, as they share 14.
# Entry: the targets, one bit for each actor; the caster. Exit: the running tasks.
.section .text.StartSealEvil, "ax", @progbits
.globl StartSealEvil
StartSealEvil:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(seal_evil_textures)
    addiu $a0, $a0, %lo(seal_evil_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $at, %hi(seal_evil_targets)
    sw $s0, %lo(seal_evil_targets)($at)
    jal CountTargets
     addu $a0, $s0, $zero
    ori $v1, $zero, 0xE
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B0B94
     nop
    break 7
.L801B0B94:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0BAC
     lui $at, 0x8000
    bne $v1, $at, .L801B0BAC
     nop
    break 6
.L801B0BAC:
    mflo $v1
    nop
    lui $at, %hi(seal_evil_streaks_per_frame)
    sw $v1, %lo(seal_evil_streaks_per_frame)($at)
    lui $at, %hi(seal_evil_sparks_per_frame)
    sw $v1, %lo(seal_evil_sparks_per_frame)($at)
    jal ClearSealEvilParticles
     nop
    lui $a0, %hi(SealEvilPacketBufferTask)
    addiu $a0, $a0, %lo(SealEvilPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartSealEvilOnTarget)
    addiu $a3, $a3, %lo(StartSealEvilOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lui $a0, %hi(RunSealEvilParticles)
    addiu $a0, $a0, %lo(RunSealEvilParticles)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunSealEvilLights)
    addiu $a0, $a0, %lo(RunSealEvilLights)
    jal StartEffectTask
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
