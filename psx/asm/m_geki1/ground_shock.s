# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_geki1 801B008C DrawGroundShockExplosion
# WHAT IT DOES: Draws one explosion.
# HOW: One of two animated sprites that faces the camera, one picture for each frame.
# Entry: nothing; the running drawing task holds the place and, in stepC, which sprite. Exit: the packet pointer moves on.
.section .text.DrawGroundShockExplosion, "ax", @progbits
.globl DrawGroundShockExplosion
DrawGroundShockExplosion:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $a0, %hi(ground_shock_explosion_sprite)
    addiu $a0, $a0, %lo(ground_shock_explosion_sprite)
    lh $v0, 0x16($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(ground_shock_explosion_animations)
    addiu $at, $at, %lo(ground_shock_explosion_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $a2, $zero, 0xC
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($s0)
    nop
    lui $at, %hi(D_801BD490)
    sh $v0, %lo(D_801BD490)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(ground_shock_explosion_animations)
    addiu $s1, $s1, %lo(ground_shock_explosion_animations)
    bne $v0, $zero, .L801B0168
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x16($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0168
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0168:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_geki1 801B0238 DrawGroundShockFragment
# WHAT IT DOES: Draws one glowing piece that is thrown up and moves it on.
# HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made larger. The first four pictures are
#      smaller. It falls, bounces off the ground and gets darker in its last 8 frames. It ends after 15 frames.
# Entry: nothing; the running task holds the place, the way, the turn in valueC and the picture in stepC. Exit: the packet pointer moves on.
.section .text.DrawGroundShockFragment, "ax", @progbits
.globl DrawGroundShockFragment
DrawGroundShockFragment:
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
.L801B026C:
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
    bne $v1, $zero, .L801B026C
     sh $zero, 0x20($v0)
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B02BC
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0xF
    subu $s2, $v0, $v1
.L801B02BC:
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
    ori $v1, $zero, 0x2000
    lh $v0, 0x16($s1)
    nop
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L801B0310
     addiu $s0, $sp, 0x30
    ori $v1, $zero, 0x1400
.L801B0310:
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    sh $v1, 0x40($sp)
    sh $v1, 0x38($sp)
    jal RotMatrixYXZ
     sh $v1, 0x30($sp)
    addu $a0, $s0, $zero
    jal MulMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lhu $v0, 0x16($s1)
    ori $v1, $zero, 0x8
    lui $at, %hi(D_801BD4B0)
    sh $v0, %lo(D_801BD4B0)($at)
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0368
     ori $v0, $zero, 0x2E
    ori $v0, $zero, 0x2C
.L801B0368:
    lui $at, %hi(D_801BD4AF)
    sb $v0, %lo(D_801BD4AF)($at)
    sll $v0, $s2, 4
    lui $v1, %hi(D_801BD4AC)
    addiu $v1, $v1, %lo(D_801BD4AC)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801BD4AE)
    sb $v0, %lo(D_801BD4AE)($at)
    lui $at, %hi(D_801BD4AD)
    sb $v0, %lo(D_801BD4AD)($at)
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
    bne $v1, $zero, .L801B044C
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
    blez $a0, .L801B0410
     sh $v0, 0x8($s1)
    lh $v0, 0xE($s1)
    sh $zero, 0x6($s1)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
.L801B0410:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, 0x14
    sh $v0, 0xE($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x200
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0xF
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B044C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B044C:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_geki1 801B0468 DrawGroundShockFlare
# WHAT IT DOES: Draws one flare of the wave.
# HOW: A model that points away from the attacker. The later in the wave, the larger it is. It gets darker for 4 frames and ends.
# Entry: nothing; the running task holds the place in step and its number in the wave in stepC. Exit: the packet pointer moves on.
.section .text.DrawGroundShockFlare, "ax", @progbits
.globl DrawGroundShockFlare
DrawGroundShockFlare:
    addiu $sp, $sp, -0x98
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x90($sp)
    sw $s1, 0x8C($sp)
    sw $s0, 0x88($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0xC($s1)
    lui $v1, %hi(ground_shock_start_place)
    lhu $v1, %lo(ground_shock_start_place)($v1)
    addiu $a0, $sp, 0x70
    sh $zero, 0x72($sp)
    subu $v0, $v0, $v1
    sh $v0, 0x70($sp)
    lhu $v0, 0x10($s1)
    lui $v1, %hi(D_801D54D4)
    lhu $v1, %lo(D_801D54D4)($v1)
    addiu $a1, $sp, 0x10
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x74($sp)
    lui $a0, %hi(ground_shock_flare_turn)
    addiu $a0, $a0, %lo(ground_shock_flare_turn)
    addiu $s0, $sp, 0x30
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    jal MulMatrix0
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    lh $v1, 0x16($s1)
    addiu $a1, $sp, 0x78
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 7
    addiu $v0, $v0, 0xE00
    sw $v0, 0x80($sp)
    sw $v0, 0x7C($sp)
    jal ScaleMatrix
     sw $v0, 0x78($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    lh $v0, 0xC($s1)
    addiu $s0, $sp, 0x50
    sw $zero, 0x48($sp)
    sw $v0, 0x44($sp)
    lh $v0, 0x10($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, %hi(D_801BD4C6)
    addiu $t0, $t0, %lo(D_801BD4C6)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(ground_shock_packets)
    lw $a3, %lo(ground_shock_packets)($a3)
    addiu $a1, $a1, 0x70
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    ori $v0, $zero, 0x60
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ground_shock_packets)
    sw $v0, %lo(ground_shock_packets)($at)
    bne $v1, $zero, .L801B05D4
     ori $v1, $zero, 0x4
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B05D4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B05D4:
    lw $ra, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_geki1 801B05EC RunGroundShockWave
# WHAT IT DOES: Moves the wave over the ground to the target.
# HOW: Each frame leaves a flare at the wave's place, moves the place on, and starts one glowing piece and one burst of dust there. It ends after 12
#      frames.
# Entry: nothing; the running task holds the place and the step. Exit: nothing.
.section .text.RunGroundShockWave, "ax", @progbits
.globl RunGroundShockWave
RunGroundShockWave:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0834
     addu $s2, $v0, $s3
    lui $a0, %hi(DrawGroundShockFlare)
    addiu $a0, $a0, %lo(DrawGroundShockFlare)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0xC($s1)
    lhu $v0, 0x8($s2)
    sh $zero, 0xE($s1)
    sh $v0, 0x10($s1)
    lhu $v0, 0x2($s2)
    lui $a0, %hi(DrawGroundShockFragment)
    addiu $a0, $a0, %lo(DrawGroundShockFragment)
    sh $v0, 0x16($s1)
    lhu $v0, 0x4($s2)
    lhu $a1, 0xC($s2)
    lhu $v1, 0x8($s2)
    lhu $a2, 0x10($s2)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x4($s2)
    jal StartEffectTask
     sh $v1, 0x8($s2)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0x4($s1)
    lhu $v0, 0x8($s2)
    sh $zero, 0x6($s1)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    bgez $v0, .L801B06B4
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B06B4:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rsin
     sh $v1, 0xC($s1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal func_80042DA8
     sh $v1, 0x10($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    subu $v0, $zero, $v0
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x64
    jal func_80042DA8
     sh $v0, 0xE($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0760
     lui $s0, 0x1B4E
    addiu $v0, $v1, 0xF
.L801B0760:
    lui $a0, %hi(DrawGroundShockSmoke)
    addiu $a0, $a0, %lo(DrawGroundShockSmoke)
    sra $v0, $v0, 4
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x4
    jal StartEffectTask
     sh $v0, 0x16($s1)
    sll $v0, $v0, 5
    jal func_80042DA8
     addu $s1, $v0, $s3
    ori $s0, $s0, 0x81B5
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    lhu $v1, 0x4($s2)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x12C
    jal func_80042DA8
     sh $v1, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x8($s2)
    sra $a0, $v0, 31
    sh $zero, 0x6($s1)
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x12C
    sh $a1, 0x8($s1)
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0xC
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0834
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0834:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_geki1 801B0854 RunGroundShock
# WHAT IT DOES: Runs Ground Shock at one target.
# HOW: Frame 0 starts the wave, frame 10 eight glowing pieces and a sound, frames 7 to 13 two explosions each while the camera shakes up and down.
#      The target is hit in frame 12. The task ends after 35 frames. It stands still while the battle is paused.
# Entry: nothing; the running task holds the target's place in step and the target's number. Exit: nothing.
.section .text.RunGroundShock, "ax", @progbits
.globl RunGroundShock
RunGroundShock:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x58
    sw $s0, 0x40($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0D74
     addu $s4, $v0, $s0
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B0938
     nop
    lui $a0, %hi(RunGroundShockWave)
    addiu $a0, $a0, %lo(RunGroundShockWave)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(ground_shock_start_place)
    addiu $a0, $a0, %lo(ground_shock_start_place)
    lhu $v1, 0x0($a0)
    addu $s3, $v0, $s0
    sh $zero, 0x6($s3)
    sh $v1, 0x4($s3)
    lui $v0, %hi(D_801D54D4)
    lhu $v0, %lo(D_801D54D4)($v0)
    lui $a1, 0x6666
    sh $v0, 0x8($s3)
    lh $v1, 0xC($s4)
    lh $v0, 0x0($a0)
    ori $a1, $a1, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xC($s3)
    lh $v1, 0x10($s4)
    lui $v0, %hi(D_801D54D4)
    lh $v0, %lo(D_801D54D4)($v0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a1
    sh $zero, 0xE($s3)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x10($s3)
.L801B0938:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B0B10
     nop
    addu $s2, $zero, $zero
    lui $s1, 0x51EB
    ori $s1, $s1, 0x851F
.L801B0954:
    lui $a0, %hi(DrawGroundShockFragment)
    addiu $a0, $a0, %lo(DrawGroundShockFragment)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s3, $v0, $v1
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0xC($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042DA8
     sh $a0, 0x4($s3)
    mult $v0, $s1
    lhu $a1, 0x10($s4)
    sra $v1, $v0, 31
    sh $zero, 0x6($s3)
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0xC8
    jal func_80042DA8
     sh $a1, 0x8($s3)
    bgez $v0, .L801B0A08
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0A08:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rsin
     sh $v1, 0xC($s3)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal func_80042DA8
     sh $v1, 0x10($s3)
    subu $v0, $zero, $v0
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x64
    jal func_80042DA8
     sh $v0, 0xE($s3)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addiu $a1, $s2, 0x1
    addu $s2, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x8
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B0954
     sh $v0, 0x16($s3)
    ori $v0, $zero, 0x29
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x14
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B0B10:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x7
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B0D34
     nop
    lui $s1, %hi(DrawGroundShockExplosion)
    addiu $s1, $s1, %lo(DrawGroundShockExplosion)
    jal StartDrawTask
     addu $a0, $s1, $zero
    sll $v0, $v0, 5
    lui $s2, %hi(drawTasks)
    addiu $s2, $s2, %lo(drawTasks)
    jal func_80042DA8
     addu $s3, $v0, $s2
    lui $s0, 0x1B4E
    ori $s0, $s0, 0x81B5
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xC($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x4($s3)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xE($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x6($s3)
    mult $v0, $s0
    lui $s0, 0x51EB
    ori $s0, $s0, 0x851F
    addu $a0, $s1, $zero
    lhu $a2, 0x10($s4)
    sra $a1, $v0, 31
    sh $zero, 0x16($s3)
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    addiu $a2, $a2, -0x258
    jal StartDrawTask
     sh $a2, 0x8($s3)
    sll $v0, $v0, 5
    jal func_80042DA8
     addu $s3, $v0, $s2
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lhu $a0, 0xC($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x320
    jal func_80042DA8
     sh $a0, 0x4($s3)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lhu $a0, 0xE($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x320
    jal func_80042DA8
     sh $a0, 0x6($s3)
    mult $v0, $s0
    lhu $a1, 0x10($s4)
    ori $v1, $zero, 0x1
    sh $v1, 0x16($s3)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x320
    sh $a1, 0x8($s3)
    lui $a1, %hi(D_801031EA)
    addiu $a1, $a1, %lo(D_801031EA)
    lhu $a0, 0x0($a1)
    lhu $v0, 0x2($s4)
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
.L801B0D34:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L801B0D50
     nop
    lh $a0, 0x1C($s4)
    jal ShowTargetHit
     nop
.L801B0D50:
    lhu $v0, 0x2($s4)
    ori $v1, $zero, 0x23
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0D74
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0D74:
    lw $ra, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_geki1 801B0D98 StartGroundShockOnTarget
# WHAT IT DOES: Starts Ground Shock at one target.
# HOW: Starts the task that runs it, with the middle of the target. The attacker's middle, where the wave starts, goes into a global.
# Entry: target, attacker. Exit: nothing.
.section .text.StartGroundShockOnTarget, "ax", @progbits
.globl StartGroundShockOnTarget
StartGroundShockOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunGroundShock)
    addiu $a0, $a0, %lo(RunGroundShock)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    lui $a2, %hi(ground_shock_start_place)
    addiu $a2, $a2, %lo(ground_shock_start_place)
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $s0, $s0, $v0
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    sh $s1, 0x1C($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_geki1 801B0E5C StartGroundShock
# WHAT IT DOES: Starts the attack Ground Shock.
# HOW: Starts the task for the packet buffers, sends the textures to video RAM, lets the attack start at each target 4 frames apart, and plays its
#      sound.
# Entry: targets as bits, attacker. Exit: nothing.
.section .text.StartGroundShock, "ax", @progbits
.globl StartGroundShock
StartGroundShock:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(GroundShockPacketBufferTask)
    addiu $a0, $a0, %lo(GroundShockPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(ground_shock_textures)
    addiu $a0, $a0, %lo(ground_shock_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartGroundShockOnTarget)
    addiu $a3, $a3, %lo(StartGroundShockOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x173
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
