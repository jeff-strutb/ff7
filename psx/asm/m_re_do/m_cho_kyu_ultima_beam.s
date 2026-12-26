# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_re_do 801B04C8 RunBlueEnergyScreen
# WHAT IT DOES: Lets the whole screen glow blue while the ball flies.
# HOW: The glow gets stronger by 15 a frame for 16 frames, stays, gets weaker again from frame 35 on and ends at 50.
# Entry: nothing; the running task counts the frames. Exit: the battle's packet pointer moves on.
.section .text.RunBlueEnergyScreen, "ax", @progbits
.globl RunBlueEnergyScreen
RunBlueEnergyScreen:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(blue_energy_screen_glow)
    lh $a2, %lo(blue_energy_screen_glow)($a2)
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
    bne $v1, $zero, .L801B0594
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B0544
     nop
    lui $v0, %hi(blue_energy_screen_glow)
    lhu $v0, %lo(blue_energy_screen_glow)($v0)
    nop
    addiu $v0, $v0, 0xF
    lui $at, %hi(blue_energy_screen_glow)
    sh $v0, %lo(blue_energy_screen_glow)($at)
.L801B0544:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x23
    bne $v0, $zero, .L801B0570
     ori $v1, $zero, 0x32
    lui $v0, %hi(blue_energy_screen_glow)
    lhu $v0, %lo(blue_energy_screen_glow)($v0)
    nop
    addiu $v0, $v0, -0xF
    lui $at, %hi(blue_energy_screen_glow)
    sh $v0, %lo(blue_energy_screen_glow)($at)
.L801B0570:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0594
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0594:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_re_do 801B05A8 DrawBlueEnergyUnusedBurst
# WHAT IT DOES: Draws a burst that stays in its place.
# HOW: Runs as a draw task and ends after the last picture of the sprite. Nothing in this program starts it.
# Entry: nothing; the running draw task holds the place. Exit: the battle's packet pointer moves on.
.section .text.DrawBlueEnergyUnusedBurst, "ax", @progbits
.globl DrawBlueEnergyUnusedBurst
DrawBlueEnergyUnusedBurst:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2800
    addu $a2, $zero, $zero
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D562C)
    addiu $v1, $v1, %lo(D_801D562C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0650
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(D_801D5264)
    lw $v1, %lo(D_801D5264)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0650
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0650:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_re_do 801B0664 DrawBlueEnergyFragment
# WHAT IT DOES: Draws one glowing piece that the ball throws up from the ground and moves it on.
# HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made twice as large. It falls,
#      bounces off the ground and gets darker in its last 8 frames. It ends after 20 frames.
# Entry: nothing; the running task holds the place, the way, the turn in valueC and the picture in stepC. Exit: the battle's packet pointer
#        moves on.
.section .text.DrawBlueEnergyFragment, "ax", @progbits
.globl DrawBlueEnergyFragment
DrawBlueEnergyFragment:
    addiu $sp, $sp, -0x78
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B0698:
    sll $v0, $a0, 16
    addiu $v1, $a0, 0x1
    addu $a0, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0x2C($v0)
    sh $zero, 0x26($v0)
    bne $v1, $zero, .L801B0698
     sh $zero, 0x20($v0)
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B06E8
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0x14
    subu $s2, $v0, $v1
.L801B06E8:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    lhu $v0, 0x14($s1)
    addu $a0, $s0, $zero
    jal SetRotMatrix
     sh $v0, 0x54($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x44
    jal RotTrans
     addiu $a2, $sp, 0x58
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    ori $v0, $zero, 0x2000
    sh $v0, 0x40($sp)
    sh $v0, 0x38($sp)
    jal RotMatrixYXZ
     sh $v0, 0x30($sp)
    addiu $s0, $sp, 0x30
    addu $a0, $s0, $zero
    jal MulMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lhu $v0, 0x16($s1)
    ori $v1, $zero, 0x8
    lui $at, %hi(D_801D5638)
    sh $v0, %lo(D_801D5638)($at)
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0780
     ori $v0, $zero, 0x2E
    ori $v0, $zero, 0x2C
.L801B0780:
    lui $at, %hi(D_801D5637)
    sb $v0, %lo(D_801D5637)($at)
    sll $v0, $s2, 4
    lui $v1, %hi(D_801D5634)
    addiu $v1, $v1, %lo(D_801D5634)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D5636)
    sb $v0, %lo(D_801D5636)($at)
    lui $at, %hi(D_801D5635)
    sb $v0, %lo(D_801D5635)($at)
    sb $v0, 0x0($v1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0864
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x10($s1)
    lh $a0, 0x6($s1)
    addu $v0, $v0, $v1
    blez $a0, .L801B0828
     sh $v0, 0x8($s1)
    lh $v0, 0xE($s1)
    sh $zero, 0x6($s1)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
.L801B0828:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, 0x14
    sh $v0, 0xE($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x200
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0864
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0864:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_re_do 801B0880 DrawBlueEnergyStone
# WHAT IT DOES: Draws one rock that the ball tears out of the ground.
# HOW: One of four models. It rises by 200 a frame and turns, and ends at 20.
# Entry: nothing; the running task holds the place, the turn in valueC and the model in stepC. Exit: the packet pointer moves on.
.section .text.DrawBlueEnergyStone, "ax", @progbits
.globl DrawBlueEnergyStone
DrawBlueEnergyStone:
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
    lui $a1, %hi(blue_energy_stone_scale)
    addiu $a1, $a1, %lo(blue_energy_stone_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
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
    lui $t0, %hi(D_801D5656)
    addiu $t0, $t0, %lo(D_801D5656)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lh $v0, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    sh $v0, 0x0($t0)
    lh $v0, 0x16($s1)
    lui $a3, %hi(blue_energy_packets)
    lw $a3, %lo(blue_energy_packets)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(blue_energy_stone_models)
    addiu $at, $at, %lo(blue_energy_stone_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(blue_energy_packets)
    sw $v0, %lo(blue_energy_packets)($at)
    bne $v1, $zero, .L801B09C8
     nop
    lhu $v0, 0x6($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, -0xC8
    sh $v0, 0x6($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x100
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B09C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B09C8:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_re_do 801B0EAC DrawBlueEnergyShockWave
# WHAT IT DOES: Draws the wave that shoots out from the attacker when the ball is fired.
# HOW: Two models, turned the way the ball goes. They get longer by 900 a frame and thinner by 300. They fade from frame 13 on and end at 20.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawBlueEnergyShockWave, "ax", @progbits
.globl DrawBlueEnergyShockWave
DrawBlueEnergyShockWave:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(blue_energy_wave_turn)
    addiu $a0, $a0, %lo(blue_energy_wave_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s2, $v0, $v1
    lui $a0, %hi(blue_energy_ball_matrix)
    addiu $a0, $a0, %lo(blue_energy_ball_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lh $v1, 0x2($s2)
    addiu $a0, $sp, 0x10
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    ori $v0, $zero, 0x4000
    subu $v0, $v0, $v1
    sw $v0, 0x58($sp)
    sw $v0, 0x50($sp)
    lh $v1, 0x2($s2)
    addiu $a1, $sp, 0x50
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    jal ScaleMatrix
     sw $v0, 0x54($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $s0, %hi(D_801D56C2)
    addiu $s0, $s0, %lo(D_801D56C2)
    addiu $s1, $s0, -0xA
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $v0, %hi(blue_energy_wave_model_1)
    addiu $v0, $v0, %lo(blue_energy_wave_model_1)
    sw $v0, -0xA($s0)
    ori $v0, $zero, 0x1000
    lui $a3, %hi(blue_energy_packets)
    lw $a3, %lo(blue_energy_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(blue_energy_wave_brightness)
    lh $v1, %lo(blue_energy_wave_brightness)($v1)
    addiu $a1, $a1, 0x70
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($s0)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(blue_energy_wave_model_2)
    addiu $v0, $v0, %lo(blue_energy_wave_model_2)
    lui $at, %hi(blue_energy_packets)
    sw $a3, %lo(blue_energy_packets)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(blue_energy_packets)
    sw $v0, %lo(blue_energy_packets)($at)
    bne $v1, $zero, .L801B1084
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xD
    bne $v0, $zero, .L801B1060
     ori $v1, $zero, 0x14
    lui $v0, %hi(blue_energy_wave_brightness)
    lhu $v0, %lo(blue_energy_wave_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(blue_energy_wave_brightness)
    sh $v0, %lo(blue_energy_wave_brightness)($at)
.L801B1060:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1084
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1084:
    lw $ra, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop
