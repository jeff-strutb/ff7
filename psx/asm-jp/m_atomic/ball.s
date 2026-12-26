# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_atomic 801B0B44 DrawAtomicBall
# WHAT IT DOES: Draws the ball and lets it rise.
# HOW: The halo and two shells do not turn; a third shell does. The ball rises slower and slower until it stands still; then
#      the halo starts to run through its pictures. In the last eight of its 80 frames all gets darker.
# Entry: nothing; the running task is the ball. Exit: the packet pointer moves on.
.section .text.DrawAtomicBall, "ax", @progbits
.globl DrawAtomicBall
DrawAtomicBall:
    addiu $sp, $sp, -0x88
    addiu $a0, $sp, 0x10
    sw $s3, 0x74($sp)
    addiu $s3, $sp, 0x38
    addu $a1, $s3, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x80($sp)
    sw $s5, 0x7C($sp)
    sw $s4, 0x78($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    jal RotMatrixYXZ
     addu $s5, $v1, $v0
    lui $a1, %hi(atomic_ball_scale)
    addiu $a1, $a1, %lo(atomic_ball_scale)
    jal ScaleMatrix
     addu $a0, $s3, $zero
    lui $s4, %hi(battle_camera_matrix)
    addiu $s4, $s4, %lo(battle_camera_matrix)
    addu $a0, $s4, $zero
    lh $v0, 0x4($s5)
    addu $a1, $s3, $zero
    sw $v0, 0x4C($sp)
    lh $v0, 0x6($s5)
    addiu $s1, $sp, 0x18
    sw $v0, 0x50($sp)
    lh $v0, 0x8($s5)
    addu $a2, $s1, $zero
    jal CompMatrix
     sw $v0, 0x54($sp)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $t0, %hi(D_801D69CA)
    addiu $t0, $t0, %lo(D_801D69CA)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    ori $v0, $zero, 0x8
    lui $v1, %hi(atomic_ball_light)
    lhu $v1, %lo(atomic_ball_light)($v1)
    lui $a3, %hi(atomic_packet)
    lw $a3, %lo(atomic_packet)($a3)
    subu $v0, $v0, $v1
    lui $v1, %hi(atomic_ball_picture)
    lh $v1, %lo(atomic_ball_picture)($v1)
    sll $v0, $v0, 4
    sh $v0, 0x0($t0)
    sll $v1, $v1, 1
    lui $at, %hi(atomic_ball_pictures)
    addiu $at, $at, %lo(atomic_ball_pictures)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v0, 2
    lui $at, %hi(atomic_ball_models)
    addiu $at, $at, %lo(atomic_ball_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($t0)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    lui $at, %hi(atomic_packet)
    sw $v0, %lo(atomic_packet)($at)
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $s0, %hi(D_801D69DA)
    addiu $s0, $s0, %lo(D_801D69DA)
    addiu $s2, $s0, -0xA
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(atomic_packet)
    lw $a3, %lo(atomic_packet)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(atomic_ball_model_a)
    addiu $v0, $v0, %lo(atomic_ball_model_a)
    sw $v0, -0xA($s0)
    lui $v0, %hi(atomic_ball_light)
    lh $v0, %lo(atomic_ball_light)($v0)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 9
    jal DrawEffectModel
     sh $v0, 0x0($s0)
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(atomic_ball_model_b)
    addiu $v0, $v0, %lo(atomic_ball_model_b)
    lui $at, %hi(atomic_packet)
    sw $a3, %lo(atomic_packet)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $sp, 0x10
    sh $zero, 0x10($sp)
    lh $v1, 0x2($s5)
    addu $a1, $s3, $zero
    lui $at, %hi(atomic_packet)
    sw $v0, %lo(atomic_packet)($at)
    sll $v1, $v1, 6
    sh $v1, 0x14($sp)
    jal RotMatrixYXZ
     sh $v1, 0x12($sp)
    lui $a1, %hi(atomic_ball_turning_scale)
    addiu $a1, $a1, %lo(atomic_ball_turning_scale)
    jal ScaleMatrix
     addu $a0, $s3, $zero
    lh $v0, 0x4($s5)
    addu $a0, $s4, $zero
    sw $v0, 0x4C($sp)
    lh $v0, 0x6($s5)
    addu $a1, $s3, $zero
    sw $v0, 0x50($sp)
    lh $v0, 0x8($s5)
    addu $a2, $s1, $zero
    jal CompMatrix
     sw $v0, 0x54($sp)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(atomic_packet)
    lw $a3, %lo(atomic_packet)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(atomic_ball_turning_model)
    addiu $v0, $v0, %lo(atomic_ball_turning_model)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(atomic_packet)
    sw $v0, %lo(atomic_packet)($at)
    bne $v1, $zero, .L801B0E60
     nop
    lh $v0, 0xE($s5)
    nop
    bgez $v0, .L801B0DD0
     addu $a0, $v0, $zero
    lhu $v0, 0x6($s5)
    lhu $v1, 0xE($s5)
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0xA
    sh $v0, 0x6($s5)
    sh $v1, 0xE($s5)
    lh $v0, 0xE($s5)
.L801B0DD0:
    nop
    bne $v0, $zero, .L801B0E04
     ori $v0, $zero, 0x20
    lui $v1, %hi(atomic_ball_picture)
    lh $v1, %lo(atomic_ball_picture)($v1)
    nop
    beq $v1, $v0, .L801B0DF8
     addu $a0, $v1, $zero
    j .L801B0DFC
     addiu $v0, $a0, 0x1
.L801B0DF8:
    ori $v0, $zero, 0x1
.L801B0DFC:
    lui $at, %hi(atomic_ball_picture)
    sh $v0, %lo(atomic_ball_picture)($at)
.L801B0E04:
    lh $v0, 0x2($s5)
    nop
    slti $v0, $v0, 0x49
    bne $v0, $zero, .L801B0E30
     nop
    lui $v0, %hi(atomic_ball_light)
    lhu $v0, %lo(atomic_ball_light)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(atomic_ball_light)
    sh $v0, %lo(atomic_ball_light)($at)
.L801B0E30:
    lhu $v1, 0x2($s5)
    lui $v0, %hi(atomic_ball_light)
    lhu $v0, %lo(atomic_ball_light)($v0)
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s5)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $v0, 0x16($s5)
    ori $v0, $zero, 0x50
    bne $v1, $v0, .L801B0E60
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B0E60:
    lw $ra, 0x80($sp)
    lw $s5, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_atomic 801B0E88 DrawAtomicGround
# WHAT IT DOES: Draws the light on the ground.
# HOW: A model that grows for eight frames, stays, and goes to black in the last eight of its 100 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawAtomicGround, "ax", @progbits
.globl DrawAtomicGround
DrawAtomicGround:
    addiu $sp, $sp, -0x60
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    lui $a2, %hi(D_801B0000)
    addiu $a2, $a2, %lo(D_801B0000)
    lw $v1, 0x0($a2)
    lw $a0, 0x4($a2)
    lw $a1, 0x8($a2)
    sw $v1, 0x30($sp)
    sw $a0, 0x34($sp)
    sw $a1, 0x38($sp)
    lw $v1, 0xC($a2)
    lw $a0, 0x10($a2)
    lw $a1, 0x14($a2)
    sw $v1, 0x3C($sp)
    sw $a0, 0x40($sp)
    sw $a1, 0x44($sp)
    lw $v1, 0x18($a2)
    lw $a0, 0x1C($a2)
    sw $v1, 0x48($sp)
    sw $a0, 0x4C($sp)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a2, %hi(atomic_ground_scale)
    addiu $a2, $a2, %lo(atomic_ground_scale)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $t0, $a2, 0x4
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0F28
     addiu $a3, $a2, 0x8
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801B0F2C
     sll $v0, $v0, 9
.L801B0F28:
    ori $v0, $zero, 0x3000
.L801B0F2C:
    addiu $s0, $sp, 0x30
    addu $a0, $s0, $zero
    lui $a1, %hi(atomic_ground_scale)
    addiu $a1, $a1, %lo(atomic_ground_scale)
    sw $v0, 0x0($a3)
    sw $v0, 0x0($t0)
    jal ScaleMatrix
     sw $v0, 0x0($a2)
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s1)
    addiu $a2, $sp, 0x10
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801D6A42)
    addiu $v1, $v1, %lo(D_801D6A42)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(atomic_ground_light)
    lh $v0, %lo(atomic_ground_light)($v0)
    lui $a3, %hi(atomic_packet)
    lw $a3, %lo(atomic_packet)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 9
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(atomic_packet)
    sw $v0, %lo(atomic_packet)($at)
    bne $v1, $zero, .L801B1038
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x5D
    bne $v0, $zero, .L801B1014
     ori $v1, $zero, 0x64
    lui $v0, %hi(atomic_ground_light)
    lhu $v0, %lo(atomic_ground_light)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(atomic_ground_light)
    sh $v0, %lo(atomic_ground_light)($at)
.L801B1014:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1038
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1038:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
