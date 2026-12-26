# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_cbreath 801B01C8 DrawSnowBreathFlakes
# WHAT IT DOES: Draws all flakes of the stream.
# HOW: Each flake is one point of the screen. It gets farther from the middle as it gets older. Its angle and distance give a place that
#      is turned the way the stream goes; to it comes the stream's start and its step for each frame of the flake's
#      age. After frame 16 it gets darker.
# Entry: the stream's task. Exit: the packet pointer moves on.
.section .text.DrawSnowBreathFlakes, "ax", @progbits
.globl DrawSnowBreathFlakes
DrawSnowBreathFlakes:
    addiu $sp, $sp, -0x70
    sw $s2, 0x58($sp)
    addu $s2, $a0, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x20
    sw $s4, 0x60($sp)
    addu $s4, $zero, $zero
    sw $s5, 0x64($sp)
    lui $s5, 0x6666
    ori $s5, $s5, 0x6667
    sw $ra, 0x68($sp)
    sw $s3, 0x5C($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x10($sp)
    lhu $v0, 0x14($s2)
    addiu $s3, $sp, 0x18
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    sll $v0, $s4, 16
.L801B021C:
    sra $s1, $v0, 13
    lui $at, %hi(snow_flakes)
    addiu $at, $at, %lo(snow_flakes)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B0488
     addiu $v0, $s4, 0x1
    lui $at, %hi(D_801C1AE4)
    addiu $at, $at, %lo(D_801C1AE4)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    jal rcos
     nop
    lui $at, %hi(D_801C1AE2)
    addiu $at, $at, %lo(D_801C1AE2)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    mult $v0, $v1
    mflo $v1
    lui $at, %hi(D_801C1AE6)
    addiu $at, $at, %lo(D_801C1AE6)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    mult $v1, $v0
    mflo $v1
    mult $v1, $s5
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 8
    sra $v0, $v0, 20
    sh $v0, 0x18($sp)
    lui $at, %hi(D_801C1AE4)
    addiu $at, $at, %lo(D_801C1AE4)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    jal rsin
     nop
    lui $at, %hi(D_801C1AE2)
    addiu $at, $at, %lo(D_801C1AE2)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    mult $v0, $v1
    mflo $v1
    lui $at, %hi(D_801C1AE6)
    addiu $at, $at, %lo(D_801C1AE6)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    mult $v1, $v0
    mflo $v1
    mult $v1, $s5
    addiu $a0, $sp, 0x20
    addu $a1, $s3, $zero
    addu $a2, $s3, $zero
    sh $zero, 0x1C($sp)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 8
    sra $v0, $v0, 20
    jal ApplyMatrixSV
     sh $v0, 0x1A($sp)
    lhu $v1, 0xC($s2)
    lui $at, %hi(D_801C1AE6)
    addiu $at, $at, %lo(D_801C1AE6)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    mult $v1, $v0
    lhu $a0, 0x18($sp)
    lhu $v1, 0x4($s2)
    mflo $v0
    addu $v1, $v1, $v0
    addu $a0, $a0, $v1
    sh $a0, 0x18($sp)
    lhu $v1, 0xE($s2)
    lui $at, %hi(D_801C1AE6)
    addiu $at, $at, %lo(D_801C1AE6)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    mult $v1, $v0
    lhu $a0, 0x1A($sp)
    lhu $v1, 0x6($s2)
    mflo $v0
    addu $v1, $v1, $v0
    addu $a0, $a0, $v1
    sh $a0, 0x1A($sp)
    lhu $v1, 0x10($s2)
    lui $at, %hi(D_801C1AE6)
    addiu $at, $at, %lo(D_801C1AE6)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    mult $v1, $v0
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    lhu $a1, 0x1C($sp)
    addu $a0, $s0, $zero
    lhu $v1, 0x8($s2)
    mflo $v0
    addu $v1, $v1, $v0
    addu $a1, $a1, $v1
    jal SetRotMatrix
     sh $a1, 0x1C($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(snow_breath_packet)
    lw $s0, %lo(snow_breath_packet)($s0)
    jal SetTile1
     addu $a0, $s0, $zero
    addu $a0, $s3, $zero
    addiu $a1, $s0, 0x8
    addiu $a2, $sp, 0x40
    ori $v0, $zero, 0x6A
    addiu $a3, $sp, 0x44
    jal RotTransPers
     sb $v0, 0x7($s0)
    lui $at, %hi(D_801C1AE6)
    addiu $at, $at, %lo(D_801C1AE6)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    addu $a1, $v1, $zero
    slti $v1, $v1, 0x11
    bne $v1, $zero, .L801B0440
     addu $a0, $v0, $zero
    ori $v0, $zero, 0x19
    j .L801B0444
     subu $v0, $v0, $a1
.L801B0440:
    ori $v0, $zero, 0x8
.L801B0444:
    addu $a1, $s0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 12
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    sb $v0, 0x4($s0)
    sb $v0, 0x5($s0)
    sb $v0, 0x6($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0xC
    lui $at, %hi(snow_breath_packet)
    sw $v0, %lo(snow_breath_packet)($at)
    addiu $v0, $s4, 0x1
.L801B0488:
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B021C
     sll $v0, $s4, 16
    lw $ra, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_cbreath 801B04C8 RunSnowBreathStream
# WHAT IT DOES: Runs the flakes of the stream: draws them, starts new ones and ends old ones.
# HOW: Eight new ones in each of the frames 1 to 19, at random angles and distances. All turn round the middle by the same angle. When
#      the last one has ended, so does the task.
# Entry: nothing; the running task is the stream. Exit: the table of flakes is brought up to date.
.section .text.RunSnowBreathStream, "ax", @progbits
.globl RunSnowBreathStream
RunSnowBreathStream:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    jal DrawSnowBreathFlakes
     addu $a0, $s2, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B068C
     nop
    lh $v0, 0x1A($s2)
    nop
    beq $v0, $zero, .L801B0528
     addu $v1, $v0, $zero
    addiu $v0, $v1, 0x8
    sh $v0, 0x1A($s2)
.L801B0528:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x13
    beq $v0, $zero, .L801B05A4
     addu $s1, $zero, $zero
.L801B0540:
    jal NewSnowBreathFlake
     nop
    addu $s0, $v0, $zero
    beq $s0, $zero, .L801B058C
     addiu $v0, $s1, 0x1
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B0570
     sra $v0, $v0, 9
    addiu $v0, $v1, 0x1FF
    sra $v0, $v0, 9
.L801B0570:
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x2($s0)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x4($s0)
    addiu $v0, $s1, 0x1
.L801B058C:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B0540
     nop
.L801B05A4:
    addu $s1, $zero, $zero
    addu $a1, $zero, $zero
    lui $a3, %hi(snow_flakes)
    addiu $a3, $a3, %lo(snow_flakes)
    ori $a2, $zero, 0x19
    sll $v0, $s1, 16
.L801B05BC:
    sra $a0, $v0, 13
    lui $at, %hi(snow_flakes)
    addiu $at, $at, %lo(snow_flakes)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B0644
     addiu $v0, $s1, 0x1
    lui $at, %hi(D_801C1AE4)
    addiu $at, $at, %lo(D_801C1AE4)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801C1AE4)
    addiu $at, $at, %lo(D_801C1AE4)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801C1AE6)
    addiu $at, $at, %lo(D_801C1AE6)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $v1, $a0, $a3
    addiu $v0, $v0, 0x1
    sh $v0, 0x6($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $a2, .L801B0640
     addiu $a1, $a1, 0x1
    lui $at, %hi(snow_flakes)
    addiu $at, $at, %lo(snow_flakes)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
.L801B0640:
    addiu $v0, $s1, 0x1
.L801B0644:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B05BC
     sll $v0, $s1, 16
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x15
    bne $v0, $zero, .L801B068C
     sll $v0, $a1, 16
    bne $v0, $zero, .L801B068C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B068C:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_cbreath 801B06A8 DrawSnowBreathSwirl
# WHAT IT DOES: Draws the swirl from the one actor to the other.
# HOW: A model that turns round its own length and is as long as the way between the two. It gets lighter in the first eight frames and
#      darker from frame 26 on.
# Entry: nothing; the running task holds place, turn and length. Exit: the packet pointer moves on.
.section .text.DrawSnowBreathSwirl, "ax", @progbits
.globl DrawSnowBreathSwirl
DrawSnowBreathSwirl:
    addiu $sp, $sp, -0x60
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    addiu $a0, $s1, 0xC
    subu $v0, $zero, $v0
    sll $v0, $v0, 7
    jal RotMatrixYXZ
     sh $v0, 0xC($s1)
    addiu $a0, $sp, 0x10
    lui $v1, %hi(D_801C1AAC)
    addiu $v1, $v1, %lo(D_801C1AAC)
    addiu $a1, $v1, -0x4
    lh $a2, 0x18($s1)
    ori $v0, $zero, 0x1A00
    lui $at, %hi(D_801C1AB0)
    sw $v0, %lo(D_801C1AB0)($at)
    sw $v0, -0x4($v1)
    jal ScaleMatrix
     sw $a2, 0x0($v1)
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
    lui $v1, %hi(D_801C1AC2)
    addiu $v1, $v1, %lo(D_801C1AC2)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(snow_swirl_light)
    lhu $v0, %lo(snow_swirl_light)($v0)
    lui $a3, %hi(snow_breath_packet)
    lw $a3, %lo(snow_breath_packet)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 4
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(snow_breath_packet)
    sw $v0, %lo(snow_breath_packet)($at)
    bne $v1, $zero, .L801B0824
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B07D4
     nop
    lui $v0, %hi(snow_swirl_light)
    lhu $v0, %lo(snow_swirl_light)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(snow_swirl_light)
    sh $v0, %lo(snow_swirl_light)($at)
.L801B07D4:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x1A
    bne $v0, $zero, .L801B0800
     ori $v1, $zero, 0x21
    lui $v0, %hi(snow_swirl_light)
    lhu $v0, %lo(snow_swirl_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(snow_swirl_light)
    sh $v0, %lo(snow_swirl_light)($at)
.L801B0800:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0824
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0824:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_cbreath 801B083C DrawSnowBreathIce
# WHAT IT DOES: Draws the ice that grows round the target.
# HOW: A model that gets larger in every frame and moves on with the task's step while it sinks. From frame 13 on it fades to black.
# Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
.section .text.DrawSnowBreathIce, "ax", @progbits
.globl DrawSnowBreathIce
DrawSnowBreathIce:
    addiu $sp, $sp, -0x70
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    lui $a1, %hi(D_801B0000)
    addiu $a1, $a1, %lo(D_801B0000)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x40($sp)
    sw $v1, 0x44($sp)
    sw $a0, 0x48($sp)
    lw $v0, 0xC($a1)
    lw $v1, 0x10($a1)
    lw $a0, 0x14($a1)
    sw $v0, 0x4C($sp)
    sw $v1, 0x50($sp)
    sw $a0, 0x54($sp)
    lw $v0, 0x18($a1)
    lw $v1, 0x1C($a1)
    sw $v0, 0x58($sp)
    sw $v1, 0x5C($sp)
    addiu $s0, $sp, 0x40
    addu $a0, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    addiu $a1, $sp, 0x30
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    sw $v0, 0x38($sp)
    sw $v0, 0x34($sp)
    jal ScaleMatrix
     sw $v0, 0x30($sp)
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x54($sp)
    lh $v0, 0x6($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x58($sp)
    lh $v0, 0x8($s1)
    addiu $a2, $sp, 0x10
    jal CompMatrix
     sw $v0, 0x5C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $v0, %hi(snow_ice_fade_steps)
    lh $v0, %lo(snow_ice_fade_steps)($v0)
    lui $s0, %hi(D_801C1AD6)
    addiu $s0, $s0, %lo(D_801C1AD6)
    sll $v0, $v0, 9
    jal SetFarColor
     sh $v0, 0x0($s0)
    addiu $a0, $s0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(snow_breath_packet)
    lw $a3, %lo(snow_breath_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(snow_breath_packet)
    sw $v0, %lo(snow_breath_packet)($at)
    bne $v1, $zero, .L801B09E8
     nop
    lhu $v0, 0x6($s1)
    lhu $v1, 0x4($s1)
    lhu $a0, 0xC($s1)
    addiu $v0, $v0, 0x28
    addu $v1, $v1, $a0
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s1)
    lhu $a0, 0x10($s1)
    sh $v1, 0x4($s1)
    lh $v1, 0x2($s1)
    addu $v0, $v0, $a0
    slti $v1, $v1, 0xD
    bne $v1, $zero, .L801B09C4
     sh $v0, 0x8($s1)
    lui $v0, %hi(snow_ice_fade_steps)
    lhu $v0, %lo(snow_ice_fade_steps)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(snow_ice_fade_steps)
    sh $v0, %lo(snow_ice_fade_steps)($at)
.L801B09C4:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B09E8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B09E8:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_cbreath 801B0A00 RunSnowBreath
# WHAT IT DOES: Runs the breath of snow against one target.
# HOW: The first frame starts the stream and its swirl, turned to the target and as long as the way there. Frame 20 starts the ice, which
#      comes from the attacker's side. From frame 37 to 43 splashes start round the target; the hit comes in frame 40.
# Entry: nothing; the running task holds the start in place and the target's middle in step. Exit: nothing.
.section .text.RunSnowBreath, "ax", @progbits
.globl RunSnowBreath
RunSnowBreath:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0E34
     addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0BE0
     nop
    lh $v1, 0xC($s1)
    lh $a0, 0x4($s1)
    lh $v0, 0x10($s1)
    lh $a1, 0x8($s1)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $a0, %hi(RunSnowBreathStream)
    addiu $a0, $a0, %lo(RunSnowBreathStream)
    lui $at, %hi(snow_breath_turn)
    sh $v0, %lo(snow_breath_turn)($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s0, $v0, $s2
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    lui $a0, 0x6666
    sh $v0, 0x8($s0)
    lh $v1, 0xC($s1)
    lh $v0, 0x4($s1)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    sh $zero, 0xE($s0)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lh $v1, 0x10($s1)
    lh $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    lui $a0, %hi(DrawSnowBreathSwirl)
    addiu $a0, $a0, %lo(DrawSnowBreathSwirl)
    lui $v0, %hi(snow_breath_turn)
    lhu $v0, %lo(snow_breath_turn)($v0)
    sra $v1, $v1, 31
    sh $v0, 0x14($s0)
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x10($s0)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s0, $v0, $s2
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $a0, 0x8($s1)
    lui $v0, %hi(snow_breath_turn)
    lhu $v0, %lo(snow_breath_turn)($v0)
    ori $v1, $zero, 0x400
    sh $v1, 0x10($s0)
    addiu $v0, $v0, -0x400
    sh $v0, 0xE($s0)
    sh $a0, 0x8($s0)
    lhu $v1, 0xC($s1)
    lhu $v0, 0x4($s1)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x10($sp)
    lhu $v1, 0x10($s1)
    lhu $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x14($sp)
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $a0, 0x5D9F
    ori $a0, $a0, 0x7391
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 8
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $v1
    sh $v0, 0x18($s0)
    sh $v0, 0x1A($s0)
.L801B0BE0:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B0C94
     ori $v0, $zero, 0x28
    lui $a0, %hi(DrawSnowBreathIce)
    addiu $a0, $a0, %lo(DrawSnowBreathIce)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(snow_breath_turn)
    lh $a0, %lo(snow_breath_turn)($a0)
    addu $s0, $v0, $s2
    jal rsin
     addiu $a0, $a0, 0x800
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    lui $a0, %hi(snow_breath_turn)
    lh $a0, %lo(snow_breath_turn)($a0)
    srl $v1, $v1, 11
    sh $v1, 0xC($s0)
    jal rcos
     addiu $a0, $a0, 0x800
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    lh $a0, 0xC($s0)
    srl $v1, $v1, 11
    sh $v1, 0x10($s0)
    lhu $v1, 0xC($s1)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sh $v1, 0x4($s0)
    lhu $v0, 0xE($s1)
    lh $v1, 0x10($s0)
    addiu $v0, $v0, 0x190
    sh $v0, 0x6($s0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lhu $v1, 0x10($s1)
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sh $v1, 0x8($s0)
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x28
.L801B0C94:
    bne $v1, $v0, .L801B0CB8
     nop
    lh $a0, 0x1C($s1)
    jal ShowTargetHit
     nop
    ori $a0, $zero, 0x95
    lh $a1, 0x1C($s1)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B0CB8:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x25
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B0E10
     nop
    addu $s3, $zero, $zero
    lui $s2, 0x1062
    ori $s2, $s2, 0x4DD3
.L801B0CDC:
    lui $a0, %hi(DrawSnowBreathHit)
    addiu $a0, $a0, %lo(DrawSnowBreathHit)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x1C($s1)
    addu $s0, $v0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    jal func_80042BE0
     nop
    mult $v0, $s2
    lhu $a1, 0x4($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s0)
    mult $v0, $s2
    lhu $a1, 0x6($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s0)
    mult $v0, $s2
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lhu $a2, 0x8($s0)
    slti $a1, $a1, 0x2
    addiu $a2, $a2, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    bne $a1, $zero, .L801B0CDC
     sh $a2, 0x8($s0)
.L801B0E10:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x32
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0E34
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0E34:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_cbreath 801B0E54 StartSnowBreathOnTarget
# WHAT IT DOES: Starts the breath of snow at one target.
# HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartSnowBreathOnTarget, "ax", @progbits
.globl StartSnowBreathOnTarget
StartSnowBreathOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunSnowBreath)
    addiu $a0, $a0, %lo(RunSnowBreath)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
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
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151D13)
    addiu $at, $at, %lo(D_80151D13)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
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

# @routine m_cbreath 801B0F14 PlaySnowBreath
# WHAT IT DOES: Starts the breath of snow.
# HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four
#      frames between them, plays the sound and frees all flakes.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.PlaySnowBreath, "ax", @progbits
.globl PlaySnowBreath
PlaySnowBreath:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(SnowBreathPacketBufferTask)
    addiu $a0, $a0, %lo(SnowBreathPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(snow_breath_textures)
    addiu $a0, $a0, %lo(snow_breath_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartSnowBreathOnTarget)
    addiu $a3, $a3, %lo(StartSnowBreathOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0xB0
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    addu $v1, $zero, $zero
    sll $v0, $v1, 16
.L801B0F80:
    sra $v0, $v0, 13
    lui $at, %hi(snow_flakes)
    addiu $at, $at, %lo(snow_flakes)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $v1, 0x1
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B0F80
     sll $v0, $v1, 16
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
