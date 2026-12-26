# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_reiki 801B008C RunColdWaveBlueScreen
# WHAT IT DOES: Turns the whole picture blue and back again.
# HOW: The blue grows by 15 a frame for 16 frames and sinks the same way from frame 17 on. The task ends after 32 frames.
# Entry: nothing; the running task counts the frames. Exit: the blue in a global; the battle's packet pointer moves on.
.section .text.RunColdWaveBlueScreen, "ax", @progbits
.globl RunColdWaveBlueScreen
RunColdWaveBlueScreen:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(cold_wave_blue)
    lh $a2, %lo(cold_wave_blue)($a2)
    addu $a1, $zero, $zero
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal AddScreenColour
     addu $s0, $v0, $v1
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0158
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B0108
     nop
    lui $v0, %hi(cold_wave_blue)
    lhu $v0, %lo(cold_wave_blue)($v0)
    nop
    addiu $v0, $v0, 0xF
    lui $at, %hi(cold_wave_blue)
    sh $v0, %lo(cold_wave_blue)($at)
.L801B0108:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x11
    bne $v0, $zero, .L801B0134
     ori $v1, $zero, 0x20
    lui $v0, %hi(cold_wave_blue)
    lhu $v0, %lo(cold_wave_blue)($v0)
    nop
    addiu $v0, $v0, -0xF
    lui $at, %hi(cold_wave_blue)
    sh $v0, %lo(cold_wave_blue)($at)
.L801B0134:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0158
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0158:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_reiki 801B04EC DrawColdWaveStone
# WHAT IT DOES: Draws one stone and moves it on.
# HOW: One of four models. It rises by 100 a frame, spins and gets darker. It ends after 15 frames.
# Entry: nothing; the running task holds the place, the turn in valueC and the model's number in stepC. Exit: the packet pointer moves on.
.section .text.DrawColdWaveStone, "ax", @progbits
.globl DrawColdWaveStone
DrawColdWaveStone:
    addiu $sp, $sp, -0x68
    addiu $a0, $sp, 0x50
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x14($s1)
    addiu $a1, $sp, 0x10
    jal RotMatrix
     sh $v0, 0x54($sp)
    addiu $a0, $sp, 0x10
    lui $a1, %hi(cold_wave_stone_scale)
    addiu $a1, $a1, %lo(cold_wave_stone_scale)
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_801D627C)
    sw $v0, %lo(D_801D627C)($at)
    lui $at, %hi(D_801D6278)
    sw $v0, %lo(D_801D6278)($at)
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
    lui $t0, %hi(D_801D6226)
    addiu $t0, $t0, %lo(D_801D6226)
    addiu $a0, $t0, -0xA
    ori $v0, $zero, 0x80
    ori $a2, $zero, 0xC
    lh $v1, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    sh $v0, 0x0($t0)
    lh $v0, 0x16($s1)
    lui $a3, %hi(cold_wave_packets)
    lw $a3, %lo(cold_wave_packets)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(cold_wave_stone_models)
    addiu $at, $at, %lo(cold_wave_stone_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(cold_wave_packets)
    sw $v0, %lo(cold_wave_packets)($at)
    bne $v1, $zero, .L801B0644
     nop
    lhu $v0, 0x6($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, -0x64
    sh $v0, 0x6($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x100
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0xF
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0644
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0644:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_reiki 801B0744 DrawColdWaveGroundRing
# WHAT IT DOES: Draws the ring of cold with the shine under it, and starts what flies up at its edge.
# HOW: The ring is a model that turns, grows and gets darker; the shine is a sprite flat on the ground that grows with it. Every frame a cloud, a
#      stone and four pieces of mist start at random places on the ring. The cloud's task is started before the loop that places two of them, so only
#      one cloud appears, at the second place. The task ends after 20 frames.
# Entry: nothing; the running task holds the place. Exit: both packet pointers move on.
.section .text.DrawColdWaveGroundRing, "ax", @progbits
.globl DrawColdWaveGroundRing
DrawColdWaveGroundRing:
    addiu $sp, $sp, -0x78
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $s6, 0x70($sp)
    lui $s6, %hi(effect_tasks)
    addiu $s6, $s6, %lo(effect_tasks)
    sw $s1, 0x5C($sp)
    addiu $s1, $sp, 0x38
    sw $ra, 0x74($sp)
    sw $s5, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s0, 0x58($sp)
    sh $zero, 0x10($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $s6
    lhu $v0, 0x2($s4)
    addu $a1, $s1, $zero
    sh $zero, 0x14($sp)
    sll $v0, $v0, 6
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    addu $a0, $s1, $zero
    lui $s2, %hi(cold_wave_ring_scale)
    addiu $s2, $s2, %lo(cold_wave_ring_scale)
    lh $v1, 0x2($s4)
    addu $a1, $s2, $zero
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_801D628C)
    sw $v0, %lo(D_801D628C)($at)
    lui $at, %hi(D_801D6288)
    sw $v0, %lo(D_801D6288)($at)
    jal ScaleMatrix
     sw $v0, 0x0($s2)
    lui $s3, %hi(battle_camera_matrix)
    addiu $s3, $s3, %lo(battle_camera_matrix)
    addu $a0, $s3, $zero
    lh $v0, 0x4($s4)
    addu $a1, $s1, $zero
    sw $v0, 0x4C($sp)
    lh $v0, 0x6($s4)
    addiu $s0, $sp, 0x18
    sw $v0, 0x50($sp)
    lh $v0, 0x8($s4)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x54($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, %hi(D_801D6252)
    addiu $t0, $t0, %lo(D_801D6252)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a3, %hi(cold_wave_packets)
    lw $a3, %lo(cold_wave_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s4)
    addiu $a1, $a1, 0x70
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    addiu $a0, $sp, 0x10
    addu $a1, $s1, $zero
    lui $at, %hi(cold_wave_packets)
    sw $v0, %lo(cold_wave_packets)($at)
    ori $v0, $zero, 0x400
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x10($sp)
    addu $a0, $s1, $zero
    lh $v1, 0x2($s4)
    addu $a1, $s2, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_801D628C)
    sw $v0, %lo(D_801D628C)($at)
    lui $at, %hi(D_801D6288)
    sw $v0, %lo(D_801D6288)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    addu $a0, $s3, $zero
    lh $v0, 0x4($s4)
    addu $a1, $s1, $zero
    sw $zero, 0x50($sp)
    sw $v0, 0x4C($sp)
    lh $v0, 0x8($s4)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x54($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, %hi(D_801D625C)
    addiu $t0, $t0, %lo(D_801D625C)
    addiu $a0, $t0, -0x4
    ori $a2, $zero, 0xC
    lh $v1, 0x2($s4)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addiu $v1, $zero, -0x80
    subu $v1, $v1, $v0
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D625E)
    sb $v1, %lo(D_801D625E)($at)
    lui $at, %hi(D_801D625D)
    sb $v1, %lo(D_801D625D)($at)
    jal DrawEffectSpriteFrame
     sb $v1, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0BB0
     addu $s2, $zero, $zero
    lui $a0, %hi(DrawColdWaveFragment)
    addiu $a0, $a0, %lo(DrawColdWaveFragment)
    lh $v0, 0x2($s4)
    nop
    sll $s0, $v0, 4
    subu $s0, $s0, $v0
    jal StartEffectTask
     sll $s5, $s0, 4
    sll $v0, $v0, 5
    addu $s1, $v0, $s6
    sll $s0, $s0, 20
    sra $s3, $s0, 16
.L801B0998:
    jal func_80042DA8
     nop
    bgez $v0, .L801B09AC
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B09AC:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    mult $v0, $s3
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x4($s1)
    mult $v0, $s3
    sh $zero, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0A0C
     sra $v0, $v0, 4
    addiu $v0, $v1, 0xF
    sra $v0, $v0, 4
.L801B0A0C:
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    sh $v0, 0x16($s1)
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0998
     nop
    lui $a0, %hi(DrawColdWaveStone)
    addiu $a0, $a0, %lo(DrawColdWaveStone)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $v0, $v1
    bgez $v0, .L801B0A64
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0A64:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    sll $v1, $s5, 16
    sra $s3, $v1, 16
    mult $v0, $s3
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x4($s1)
    mult $v0, $s3
    sh $zero, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0ACC
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B0ACC:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x16($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0AEC
     addu $s2, $zero, $zero
    addiu $v0, $v1, 0xFFF
.L801B0AEC:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x14($s1)
.L801B0AFC:
    lui $a0, %hi(DrawColdWaveDust)
    addiu $a0, $a0, %lo(DrawColdWaveDust)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $v0, $v1
    bgez $v0, .L801B0B2C
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0B2C:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    mult $v0, $s3
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x4($s1)
    mult $v0, $s3
    addiu $v1, $s2, 0x1
    addu $s2, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x4
    sh $zero, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    bne $v1, $zero, .L801B0AFC
     sh $v0, 0x8($s1)
    lhu $v0, 0x2($s4)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0BB0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0BB0:
    lw $ra, 0x74($sp)
    lw $s6, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_reiki 801B0BDC RunColdWaveEffect
# WHAT IT DOES: Runs Cold Wave.
# HOW: Frame 0 starts the wave and its ring above the ground and makes the stage dark, frame 12 the blue picture. The stage gets light again from
#      frame 28 on. All targets are hit in frame 35. The task ends after 50 frames.
# Entry: nothing; the running task counts the frames, the targets are in a global. Exit: the stage's colour.
.section .text.RunColdWaveEffect, "ax", @progbits
.globl RunColdWaveEffect
RunColdWaveEffect:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x50
    sw $s2, 0x48($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0D40
     addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0C8C
     nop
    lui $a0, %hi(DrawColdWaveBall)
    addiu $a0, $a0, %lo(DrawColdWaveBall)
    jal StartEffectTask
     addiu $s0, $zero, -0x4B0
    sll $v0, $v0, 5
    addu $v0, $v0, $s2
    lui $a0, %hi(DrawColdWaveGroundRing)
    addiu $a0, $a0, %lo(DrawColdWaveGroundRing)
    sh $zero, 0x4($v0)
    sh $s0, 0x6($v0)
    jal StartEffectTask
     sh $zero, 0x8($v0)
    sll $v0, $v0, 5
    addu $v0, $v0, $s2
    ori $a0, $zero, 0x1000
    sh $zero, 0x4($v0)
    sh $s0, 0x6($v0)
    sh $zero, 0x8($v0)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
.L801B0C8C:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L801B0CB4
     ori $v0, $zero, 0x1C
    lui $a0, %hi(RunColdWaveBlueScreen)
    addiu $a0, $a0, %lo(RunColdWaveBlueScreen)
    jal StartEffectTask
     nop
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x1C
.L801B0CB4:
    bne $v1, $v0, .L801B0CC4
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
.L801B0CC4:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x23
    bne $v1, $v0, .L801B0D1C
     nop
    addu $s0, $zero, $zero
.L801B0CD8:
    lui $v1, %hi(cold_wave_targets)
    lh $v1, %lo(cold_wave_targets)($v1)
    sll $v0, $s0, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0D04
     addiu $v0, $s0, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s0, 0x1
.L801B0D04:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0CD8
     nop
.L801B0D1C:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x32
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0D40
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0D40:
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_reiki 801B0D5C StartColdWaveTask
# WHAT IT DOES: Starts Cold Wave.
# HOW: Starts the task that changes the packet buffer, loads the textures, starts the task that runs the effect with the attacker's place and the
#      middle of the targets, and plays the sound.
# Entry: targets, attacker. Exit: the targets in a global.
.section .text.StartColdWaveTask, "ax", @progbits
.globl StartColdWaveTask
StartColdWaveTask:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(ColdWavePacketBufferTask)
    addiu $a0, $a0, %lo(ColdWavePacketBufferTask)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    lui $a0, %hi(cold_wave_textures)
    addiu $a0, $a0, %lo(cold_wave_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(RunColdWaveEffect)
    addiu $a0, $a0, %lo(RunColdWaveEffect)
    lui $at, %hi(cold_wave_targets)
    sh $s2, %lo(cold_wave_targets)($at)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    sll $a1, $s1, 1
    addu $a1, $a1, $s1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s1
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151918)
    addiu $at, $at, %lo(D_80151918)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s2, $zero
    jal GetTargetsCentre
     addiu $a1, $s0, 0xC
    ori $a0, $zero, 0x164
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
