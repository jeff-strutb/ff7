# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_alex 801B2D94 ShakeAlexanderCamera
# WHAT IT DOES: Shakes the camera while the ground breaks open.
# HOW: Eye and target go one way in odd frames and the other way in even ones: 40 frames up and down by 50, 30 frames along z by 50, then
#      up and down again, dying out in 10 frames.
# Entry: nothing; the running task counts the frames. Exit: the camera's two places.
.section .text.ShakeAlexanderCamera, "ax", @progbits
.globl ShakeAlexanderCamera
ShakeAlexanderCamera:
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B2F30
     addu $a3, $v0, $v1
    lh $v1, 0x2($a3)
    lui $at, %hi(ground_shake_depth)
    sw $zero, %lo(ground_shake_depth)($at)
    lui $at, %hi(ground_shake_height)
    sw $zero, %lo(ground_shake_height)($at)
    slti $v0, $v1, 0x28
    bne $v0, $zero, .L801B2E50
     ori $v0, $zero, 0x32
    addiu $v1, $v1, -0x28
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B2DF8
     ori $v0, $zero, 0x32
    lui $at, %hi(ground_shake_depth)
    sw $v0, %lo(ground_shake_depth)($at)
    j .L801B2E58
     nop
.L801B2DF8:
    addiu $v1, $v1, -0x1E
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B2E14
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B2F30
     sh $v0, 0x0($a3)
.L801B2E14:
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    sra $v0, $v0, 12
.L801B2E50:
    lui $at, %hi(ground_shake_height)
    sw $v0, %lo(ground_shake_height)($at)
.L801B2E58:
    lhu $v0, 0x2($a3)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B2EC0
     nop
    lui $a1, %hi(D_801590FE)
    addiu $a1, $a1, %lo(D_801590FE)
    lui $a2, %hi(D_801035E6)
    addiu $a2, $a2, %lo(D_801035E6)
    lhu $v0, 0x0($a1)
    lui $a0, %hi(ground_shake_height)
    lhu $a0, %lo(ground_shake_height)($a0)
    lhu $v1, 0x0($a2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a0
    sh $v0, 0x0($a1)
    sh $v1, 0x0($a2)
    lui $v0, %hi(D_80159100)
    lhu $v0, %lo(D_80159100)($v0)
    lui $a0, %hi(ground_shake_depth)
    lhu $a0, %lo(ground_shake_depth)($a0)
    lui $v1, %hi(D_801035E8)
    lhu $v1, %lo(D_801035E8)($v1)
    addu $v0, $v0, $a0
    j .L801B2F10
     addu $v1, $v1, $a0
.L801B2EC0:
    lui $a1, %hi(D_801590FE)
    addiu $a1, $a1, %lo(D_801590FE)
    lui $a2, %hi(D_801035E6)
    addiu $a2, $a2, %lo(D_801035E6)
    lhu $v0, 0x0($a1)
    lui $a0, %hi(ground_shake_height)
    lhu $a0, %lo(ground_shake_height)($a0)
    lhu $v1, 0x0($a2)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a0
    sh $v0, 0x0($a1)
    sh $v1, 0x0($a2)
    lui $v0, %hi(D_80159100)
    lhu $v0, %lo(D_80159100)($v0)
    lui $a0, %hi(ground_shake_depth)
    lhu $a0, %lo(ground_shake_depth)($a0)
    lui $v1, %hi(D_801035E8)
    lhu $v1, %lo(D_801035E8)($v1)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a0
.L801B2F10:
    lui $at, %hi(D_80159100)
    sh $v0, %lo(D_80159100)($at)
    lui $at, %hi(D_801035E8)
    sh $v1, %lo(D_801035E8)($at)
    lhu $v0, 0x2($a3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a3)
.L801B2F30:
    jr $ra
     nop

# @routine m_alex 801B402C ShakeAlexanderCameraStep
# WHAT IT DOES: Shakes the camera up and down for ten frames.
# HOW: Starts at 40 and gets weaker in each frame; odd frames add it and even frames take it away.
# Entry: nothing; the running task counts the frames. Exit: the camera's two places.
.section .text.ShakeAlexanderCameraStep, "ax", @progbits
.globl ShakeAlexanderCameraStep
ShakeAlexanderCameraStep:
    addiu $sp, $sp, -0x8
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B410C
     addu $a3, $v0, $v1
    lui $v0, 0x6666
    lh $a0, 0x2($a3)
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    andi $a0, $a0, 0x1
    mfhi $v0
    sra $v0, $v0, 2
    subu $a2, $v0, $v1
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $a2
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    beq $a0, $zero, .L801B40BC
     sra $a2, $v0, 12
    lui $a0, %hi(D_801590FE)
    addiu $a0, $a0, %lo(D_801590FE)
    lui $a1, %hi(D_801035E6)
    addiu $a1, $a1, %lo(D_801035E6)
    lhu $v0, 0x0($a0)
    lhu $v1, 0x0($a1)
    addu $v0, $v0, $a2
    j .L801B40DC
     addu $v1, $v1, $a2
.L801B40BC:
    lui $a0, %hi(D_801590FE)
    addiu $a0, $a0, %lo(D_801590FE)
    lui $a1, %hi(D_801035E6)
    addiu $a1, $a1, %lo(D_801035E6)
    lhu $v0, 0x0($a0)
    lhu $v1, 0x0($a1)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a2
.L801B40DC:
    sh $v0, 0x0($a0)
    sh $v1, 0x0($a1)
    lhu $v0, 0x2($a3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B410C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($a3)
.L801B410C:
    addiu $sp, $sp, 0x8
    jr $ra
     nop
