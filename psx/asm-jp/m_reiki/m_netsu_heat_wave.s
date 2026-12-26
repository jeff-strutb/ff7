# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_reiki 801B016C DrawColdWaveBall
# WHAT IT DOES: Draws the ball of cold light in the middle of the battle.
# HOW: It grows by a quarter of its size in each frame. An outer shell with its own shade shows more as the light goes down, the inside is one of
#      ten models by turns, and a sprite lies over them. The point the camera looks at shakes up and down. The light goes down from frame 15 on;
#      the ball ends after 30 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; the camera's target is changed.
.section .text.DrawColdWaveBall, "ax", @progbits
.globl DrawColdWaveBall
DrawColdWaveBall:
    addiu $sp, $sp, -0x68
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sh $zero, 0x54($sp)
    sh $zero, 0x50($sp)
    sh $zero, 0x52($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    addiu $a0, $sp, 0x10
    lh $v0, 0x2($s1)
    lui $a1, %hi(cold_wave_ball_scale)
    addiu $a1, $a1, %lo(cold_wave_ball_scale)
    sll $v0, $v0, 10
    lui $at, %hi(D_801D626C)
    sw $v0, %lo(D_801D626C)($at)
    lui $at, %hi(D_801D6268)
    sw $v0, %lo(D_801D6268)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(cold_wave_ball_request)
    addiu $s0, $s0, %lo(cold_wave_ball_request)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $v0, %hi(cold_wave_ball_shell_model)
    addiu $v0, $v0, %lo(cold_wave_ball_shell_model)
    sw $v0, 0x0($s0)
    ori $v0, $zero, 0xA8
    lui $at, %hi(D_801D61CC)
    sw $v0, %lo(D_801D61CC)($at)
    ori $v0, $zero, 0x1000
    lui $a3, %hi(cold_wave_packets)
    lw $a3, %lo(cold_wave_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(cold_wave_ball_light)
    lh $v1, %lo(cold_wave_ball_light)($v1)
    nop
    sll $v1, $v1, 7
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D61D2)
    sh $v0, %lo(D_801D61D2)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, 0x6666
    lhu $t1, 0x2($s1)
    ori $v1, $v1, 0x6667
    sll $t1, $t1, 16
    sra $t0, $t1, 16
    mult $t0, $v1
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $v0, $zero
    lui $at, %hi(cold_wave_packets)
    sw $a3, %lo(cold_wave_packets)($at)
    addiu $a1, $a1, 0x70
    sra $t1, $t1, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $t1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $t0, $t0, $v0
    sll $t0, $t0, 16
    sra $t0, $t0, 14
    lui $at, %hi(cold_wave_ball_models)
    addiu $at, $at, %lo(cold_wave_ball_models)
    addu $at, $at, $t0
    lw $t0, 0x0($at)
    lui $v0, %hi(cold_wave_ball_light)
    lh $v0, %lo(cold_wave_ball_light)($v0)
    ori $v1, $zero, 0x28
    lui $at, %hi(D_801D61CC)
    sw $v1, %lo(D_801D61CC)($at)
    sll $v0, $v0, 3
    lui $at, %hi(D_801D61D2)
    sh $v0, %lo(D_801D61D2)($at)
    jal DrawEffectModel
     sw $t0, 0x0($a0)
    addiu $a0, $s1, 0x4
    ori $a1, $zero, 0x2000
    lui $at, %hi(cold_wave_packets)
    sw $v0, %lo(cold_wave_packets)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801D6204)
    addiu $v1, $v1, %lo(D_801D6204)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $a3, %hi(cold_wave_packets)
    lw $a3, %lo(cold_wave_packets)($a3)
    lui $v0, %hi(cold_wave_ball_light)
    lh $v0, %lo(cold_wave_ball_light)($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v0, 3
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D6206)
    sb $v0, %lo(D_801D6206)($at)
    lui $at, %hi(D_801D6205)
    sb $v0, %lo(D_801D6205)($at)
    jal DrawEffectSpriteFrame
     sb $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(cold_wave_packets)
    sw $v0, %lo(cold_wave_packets)($at)
    bne $v1, $zero, .L801B0418
     nop
    lui $a1, %hi(D_801035E6)
    addiu $a1, $a1, %lo(D_801035E6)
    lhu $a0, 0x0($a1)
    lhu $v0, 0x2($s1)
    addiu $a0, $a0, 0x20
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 10
    subu $a0, $a0, $v1
    sh $a0, 0x0($a1)
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B03F4
     ori $v1, $zero, 0x1E
    lui $v0, %hi(cold_wave_ball_light)
    lhu $v0, %lo(cold_wave_ball_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(cold_wave_ball_light)
    sh $v0, %lo(cold_wave_ball_light)($at)
.L801B03F4:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0418
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0418:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_reiki 801B065C DrawColdWaveFragment
# WHAT IT DOES: Draws one glowing fragment that flies up from the ground.
# HOW: One of sixteen pictures that faces the camera. It rises by 300 a frame and gets darker for 15 frames.
# Entry: nothing; the running task holds the place, and the picture in stepC. Exit: the packet pointer moves on.
.section .text.DrawColdWaveFragment, "ax", @progbits
.globl DrawColdWaveFragment
DrawColdWaveFragment:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D6244)
    addiu $v1, $v1, %lo(D_801D6244)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x16($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(cold_wave_packets)
    lw $a3, %lo(cold_wave_packets)($a3)
    sh $v0, 0x0($v1)
    lh $v1, 0x2($s0)
    addiu $v0, $zero, -0x80
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D6242)
    sb $v0, %lo(D_801D6242)($at)
    lui $at, %hi(D_801D6241)
    sb $v0, %lo(D_801D6241)($at)
    lui $at, %hi(D_801D6240)
    sb $v0, %lo(D_801D6240)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(cold_wave_packets)
    sw $v0, %lo(cold_wave_packets)($at)
    bne $v1, $zero, .L801B0730
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0x2($s0)
    addiu $v0, $v0, -0x12C
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B0730
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0730:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
