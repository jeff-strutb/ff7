# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_whirl 801B0020 WaterSpoutDropTake
# WHAT IT DOES: Finds a free entry for a new drop.
# HOW: Takes the first one that is free and sets its state, its age and the place in its tail to 0.
# Entry: nothing. Exit: the entry, or 0 when all 100 are in use.
.section .text.WaterSpoutDropTake, "ax", @progbits
.globl WaterSpoutDropTake
WaterSpoutDropTake:
    addu $a2, $zero, $zero
    addiu $a3, $zero, -0x1
    lui $a1, %hi(water_spout_drops)
    addiu $a1, $a1, %lo(water_spout_drops)
    addu $v1, $a1, $zero
    addu $a0, $zero, $zero
.L801B0038:
    lh $v0, 0x0($v1)
    nop
    bne $v0, $a3, .L801B0074
     addu $v0, $a1, $zero
    sh $zero, 0x0($v1)
    lui $at, %hi(D_801C2F22)
    addiu $at, $at, %lo(D_801C2F22)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_801C2F2A)
    addiu $at, $at, %lo(D_801C2F2A)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    j .L801B0090
     nop
.L801B0074:
    addiu $a1, $a1, 0x4C
    addiu $v1, $v1, 0x4C
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x64
    bne $v0, $zero, .L801B0038
     addiu $a0, $a0, 0x4C
    addu $v0, $zero, $zero
.L801B0090:
    jr $ra
     nop

# @routine m_whirl 801B07CC WaterSpoutStreakTake
# WHAT IT DOES: Finds a free entry for a new streak.
# HOW: Takes the first one that is free and sets its state, its age and the place in its band to 0.
# Entry: nothing. Exit: the entry, or 0 when all 100 are in use.
.section .text.WaterSpoutStreakTake, "ax", @progbits
.globl WaterSpoutStreakTake
WaterSpoutStreakTake:
    addu $a2, $zero, $zero
    addiu $a3, $zero, -0x1
    lui $a1, %hi(water_spout_streaks)
    addiu $a1, $a1, %lo(water_spout_streaks)
    addu $v1, $a1, $zero
    addu $a0, $zero, $zero
.L801B07E4:
    lh $v0, 0x0($v1)
    nop
    bne $v0, $a3, .L801B0820
     addu $v0, $a1, $zero
    sh $zero, 0x0($v1)
    lui $at, %hi(D_801C4CD2)
    addiu $at, $at, %lo(D_801C4CD2)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_801C4CDA)
    addiu $at, $at, %lo(D_801C4CDA)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    j .L801B083C
     nop
.L801B0820:
    addiu $a1, $a1, 0x4C
    addiu $v1, $v1, 0x4C
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x64
    bne $v0, $zero, .L801B07E4
     addiu $a0, $a0, 0x4C
    addu $v0, $zero, $zero
.L801B083C:
    jr $ra
     nop

# @routine m_whirl 801B0844 RunWaterSpoutDrops
# WHAT IT DOES: Runs all the drops.
# HOW: Moves and draws each one in use. With 1 in its state the task ends when no drop is left.
# Entry: nothing. Exit: nothing.
.section .text.RunWaterSpoutDrops, "ax", @progbits
.globl RunWaterSpoutDrops
RunWaterSpoutDrops:
    addiu $sp, $sp, -0x30
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s5, 0x24($sp)
    addiu $s5, $zero, -0x1
    sw $s1, 0x14($sp)
    lui $s1, %hi(water_spout_drops)
    addiu $s1, $s1, %lo(water_spout_drops)
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s4, 0x20($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
.L801B0894:
    lui $at, %hi(water_spout_drops)
    addiu $at, $at, %lo(water_spout_drops)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $s5, .L801B08BC
     addiu $s0, $s0, 0x4C
    jal RunWaterSpoutDrop
     addu $a0, $s1, $zero
    addiu $s3, $s3, 0x1
.L801B08BC:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x64
    bne $v0, $zero, .L801B0894
     addiu $s1, $s1, 0x4C
    lh $v1, 0x0($s4)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B08E8
     nop
    bne $s3, $zero, .L801B08E8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B08E8:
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

# @routine m_whirl 801B0910 RunWaterSpoutStreaks
# WHAT IT DOES: Runs all the streaks, and counts the frames.
# HOW: Moves and draws each one in use. With 1 in its state the task ends when no streak is left.
# Entry: nothing. Exit: the count goes on; nothing is known to read it.
.section .text.RunWaterSpoutStreaks, "ax", @progbits
.globl RunWaterSpoutStreaks
RunWaterSpoutStreaks:
    addiu $sp, $sp, -0x30
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s5, 0x24($sp)
    addiu $s5, $zero, -0x1
    sw $s1, 0x14($sp)
    lui $s1, %hi(water_spout_streaks)
    addiu $s1, $s1, %lo(water_spout_streaks)
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s4, 0x20($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
.L801B0960:
    lui $at, %hi(water_spout_streaks)
    addiu $at, $at, %lo(water_spout_streaks)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $s5, .L801B0988
     addiu $s0, $s0, 0x4C
    jal RunWaterSpoutStreak
     addu $a0, $s1, $zero
    addiu $s3, $s3, 0x1
.L801B0988:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x64
    bne $v0, $zero, .L801B0960
     addiu $s1, $s1, 0x4C
    lh $v1, 0x0($s4)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B09B4
     nop
    bne $s3, $zero, .L801B09B4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B09B4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B09E0
     nop
    lui $v0, %hi(water_spout_streak_frames)
    lw $v0, %lo(water_spout_streak_frames)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(water_spout_streak_frames)
    sw $v0, %lo(water_spout_streak_frames)($at)
.L801B09E0:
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
