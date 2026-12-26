# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_fubuki 801B0168 DrawHubukiBackdrop
# WHAT IT DOES: Draws the moving backdrop of the snowstorm behind everything else.
# HOW: One large sprite straight in front of the camera, drawn into the order list that lies under the battle's. It drifts right and down by 4 a
#      frame. Its brightness rises for 8 frames and falls from frame 38 on.
# Entry: nothing; the running task holds the place. Exit: the battle's packet pointer moves on.
.section .text.DrawHubukiBackdrop, "ax", @progbits
.globl DrawHubukiBackdrop
DrawHubukiBackdrop:
    addiu $sp, $sp, -0x50
    sw $ra, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    lui $a1, %hi(D_801B0000)
    addiu $a1, $a1, %lo(D_801B0000)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x20($sp)
    sw $v1, 0x24($sp)
    sw $a0, 0x28($sp)
    lw $v0, 0xC($a1)
    lw $v1, 0x10($a1)
    lw $a0, 0x14($a1)
    sw $v0, 0x2C($sp)
    sw $v1, 0x30($sp)
    sw $a0, 0x34($sp)
    lw $v0, 0x18($a1)
    lw $v1, 0x1C($a1)
    sw $v0, 0x38($sp)
    sw $v1, 0x3C($sp)
    addiu $s0, $sp, 0x20
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    ori $v0, $zero, 0xC00
    sw $v0, 0x18($sp)
    sw $v0, 0x14($sp)
    sw $v0, 0x10($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sll $v1, $v1, 5
    jal ScaleMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    jal SetRotMatrix
     sw $v0, 0x3C($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v1, %hi(D_801D1B04)
    addiu $v1, $v1, %lo(D_801D1B04)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0x1
    lui $v0, %hi(hubuki_backdrop_level)
    lh $v0, %lo(hubuki_backdrop_level)($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v0, 4
    lui $at, %hi(D_801D1B06)
    sb $v0, %lo(D_801D1B06)($at)
    lui $at, %hi(D_801D1B05)
    sb $v0, %lo(D_801D1B05)($at)
    sb $v0, 0x0($v1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x4070
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0314
     nop
    lhu $v0, 0x4($s1)
    lh $v1, 0x2($s1)
    addiu $v0, $v0, 0x4
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    slti $v1, $v1, 0x8
    addiu $v0, $v0, 0x4
    beq $v1, $zero, .L801B02C4
     sh $v0, 0x6($s1)
    lui $v0, %hi(hubuki_backdrop_level)
    lhu $v0, %lo(hubuki_backdrop_level)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(hubuki_backdrop_level)
    sh $v0, %lo(hubuki_backdrop_level)($at)
.L801B02C4:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x26
    bne $v0, $zero, .L801B02F0
     ori $v1, $zero, 0x2D
    lui $v0, %hi(hubuki_backdrop_level)
    lhu $v0, %lo(hubuki_backdrop_level)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(hubuki_backdrop_level)
    sh $v0, %lo(hubuki_backdrop_level)($at)
.L801B02F0:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0314
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0314:
    lw $ra, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_fubuki 801B032C DrawHubukiSnow
# WHAT IT DOES: Draws the falling snow.
# HOW: Each flake is a half clear dot, all at one depth close to the camera.
# Entry: how bright, 0 to 15. Exit: the battle's packet pointer moves on.
.section .text.DrawHubukiSnow, "ax", @progbits
.globl DrawHubukiSnow
DrawHubukiSnow:
    addu $t1, $zero, $zero
    ori $t5, $zero, 0x6A
    lui $t4, 0x200
    sll $a0, $a0, 16
    sra $t0, $a0, 12
    ori $t3, $zero, 0x40
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $t2, 0xFF00
.L801B0350:
    sll $v1, $t1, 16
    sra $v1, $v1, 13
    addiu $a1, $t1, 0x1
    addu $t1, $a1, $zero
    lui $a0, %hi(battle_packet_pointer)
    lw $a0, %lo(battle_packet_pointer)($a0)
    sll $a1, $a1, 16
    sb $t5, 0x7($a0)
    sw $t4, 0x0($a0)
    lui $at, %hi(hubuki_flakes)
    addiu $at, $at, %lo(hubuki_flakes)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    sra $a1, $a1, 16
    sh $v0, 0x8($a0)
    lui $at, %hi(D_801D1B50)
    addiu $at, $at, %lo(D_801D1B50)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    slti $a1, $a1, 0x190
    sb $t0, 0x4($a0)
    sb $t0, 0x5($a0)
    sb $t0, 0x6($a0)
    lui $a2, %hi(battle_frame)
    lw $a2, %lo(battle_frame)($a2)
    lw $v1, 0x0($a0)
    addu $a2, $t3, $a2
    sh $v0, 0xA($a0)
    lw $v0, 0x70($a2)
    and $v1, $v1, $t2
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    addiu $v0, $a0, 0xC
    sw $v1, 0x0($a0)
    lw $v1, 0x70($a2)
    and $a0, $a0, $a3
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    and $v1, $v1, $t2
    or $v1, $v1, $a0
    bne $a1, $zero, .L801B0350
     sw $v1, 0x70($a2)
    jr $ra
     nop

# @routine m_fubuki 801B0400 RunHubukiSnow
# WHAT IT DOES: Shows the snow for 50 frames and lets it fall.
# HOW: Every second flake falls twice as fast. They come in again at the other side. The brightness rises for 8 frames and falls from frame 43
#      on.
# Entry: nothing. Exit: nothing.
.section .text.RunHubukiSnow, "ax", @progbits
.globl RunHubukiSnow
RunHubukiSnow:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(hubuki_snow_level)
    lh $a0, %lo(hubuki_snow_level)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal DrawHubukiSnow
     addu $s0, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B05A8
     addu $t0, $zero, $zero
    lui $t1, 0x6666
    ori $t1, $t1, 0x6667
    sll $v0, $t0, 16
.L801B0450:
    sra $a3, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $a3, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v0, $a3, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 15
    addiu $v0, $v0, 0x2
    sll $a3, $a3, 3
    sll $v0, $v0, 16
    lui $at, %hi(hubuki_flakes)
    addiu $at, $at, %lo(hubuki_flakes)
    addu $at, $at, $a3
    lh $a0, 0x0($at)
    sra $v0, $v0, 16
    addu $a0, $a0, $v0
    mult $a0, $t1
    addiu $a1, $t0, 0x1
    addu $t0, $a1, $zero
    lui $at, %hi(D_801D1B50)
    addiu $at, $at, %lo(D_801D1B50)
    addu $at, $at, $a3
    lh $a2, 0x0($at)
    mfhi $v1
    sll $a1, $a1, 16
    addu $a2, $a2, $v0
    mult $a2, $t1
    sra $a1, $a1, 16
    slti $a1, $a1, 0x190
    sra $v0, $a0, 31
    sra $v1, $v1, 7
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    subu $a0, $a0, $v0
    sra $v0, $a2, 31
    lui $at, %hi(hubuki_flakes)
    addiu $at, $at, %lo(hubuki_flakes)
    addu $at, $at, $a3
    sh $a0, 0x0($at)
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    subu $a2, $a2, $v0
    lui $at, %hi(D_801D1B50)
    addiu $at, $at, %lo(D_801D1B50)
    addu $at, $at, $a3
    sh $a2, 0x0($at)
    bne $a1, $zero, .L801B0450
     sll $v0, $t0, 16
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B0558
     nop
    lui $v0, %hi(hubuki_snow_level)
    lhu $v0, %lo(hubuki_snow_level)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(hubuki_snow_level)
    sh $v0, %lo(hubuki_snow_level)($at)
.L801B0558:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x2B
    bne $v0, $zero, .L801B0584
     ori $v1, $zero, 0x32
    lui $v0, %hi(hubuki_snow_level)
    lhu $v0, %lo(hubuki_snow_level)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(hubuki_snow_level)
    sh $v0, %lo(hubuki_snow_level)($at)
.L801B0584:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B05A8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B05A8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_fubuki 801B05BC DrawHubukiBlast
# WHAT IT DOES: Draws the blast of snow from the attacker to the target.
# HOW: A model as long as the way between the two. It turns about that way and gets thinner in its 30 frames.
# Entry: nothing; the running task holds the attacker's place, and the length in valueD. Exit: the battle's packet pointer moves on.
.section .text.DrawHubukiBlast, "ax", @progbits
.globl DrawHubukiBlast
DrawHubukiBlast:
    addiu $sp, $sp, -0x60
    lui $a2, %hi(D_801D1B32)
    addiu $a2, $a2, %lo(D_801D1B32)
    addiu $a0, $a2, -0x2
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    addiu $a1, $sp, 0x10
    sll $v0, $v0, 7
    jal RotMatrix
     sh $v0, 0x0($a2)
    lui $a0, %hi(hubuki_blast_direction)
    addiu $a0, $a0, %lo(hubuki_blast_direction)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    addiu $a0, $sp, 0x10
    lh $v0, 0x18($s1)
    lui $a2, %hi(D_801D1B14)
    addiu $a2, $a2, %lo(D_801D1B14)
    sw $v0, 0x0($a2)
    lh $v1, 0x2($s1)
    addiu $a1, $a2, -0x4
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    ori $v1, $zero, 0x5DC0
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D1B18)
    sw $v1, %lo(D_801D1B18)($at)
    jal ScaleMatrix
     sw $v1, -0x4($a2)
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
    lui $t0, %hi(D_801D1B2A)
    addiu $t0, $t0, %lo(D_801D1B2A)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x2($s1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0718
     ori $v1, $zero, 0x1E
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0718
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0718:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_fubuki 801B0730 DrawHubukiWave
# WHAT IT DOES: Draws one wave of snow at the target.
# HOW: A model that grows from nothing. It moves back towards the attacker and down and fades in its last 8 frames.
# Entry: nothing; the running task holds the place and the step. Exit: the battle's packet pointer moves on.
.section .text.DrawHubukiWave, "ax", @progbits
.globl DrawHubukiWave
DrawHubukiWave:
    addiu $sp, $sp, -0x78
    sw $ra, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    lui $a2, %hi(D_801B0000)
    addiu $a2, $a2, %lo(D_801B0000)
    lw $v1, 0x0($a2)
    lw $a0, 0x4($a2)
    lw $a1, 0x8($a2)
    sw $v1, 0x40($sp)
    sw $a0, 0x44($sp)
    sw $a1, 0x48($sp)
    lw $v1, 0xC($a2)
    lw $a0, 0x10($a2)
    lw $a1, 0x14($a2)
    sw $v1, 0x4C($sp)
    sw $a0, 0x50($sp)
    sw $a1, 0x54($sp)
    lw $v1, 0x18($a2)
    lw $a0, 0x1C($a2)
    sw $v1, 0x58($sp)
    sw $a0, 0x5C($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B07C4
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0x14
    subu $s2, $v0, $v1
.L801B07C4:
    addiu $s0, $sp, 0x40
    addu $a0, $s0, $zero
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
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a1, %hi(D_801D1B42)
    addiu $a1, $a1, %lo(D_801D1B42)
    addiu $a0, $a1, -0xA
    ori $a2, $zero, 0xC
    sll $v1, $s2, 16
    sra $v1, $v1, 7
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B08E0
     nop
    lhu $v1, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v0, 0x6($s1)
    addu $v1, $v1, $a0
    sh $v1, 0x4($s1)
    lhu $v1, 0x8($s1)
    lhu $a0, 0x10($s1)
    addiu $v0, $v0, 0x28
    sh $v0, 0x6($s1)
    lhu $v0, 0x2($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s1)
    ori $v1, $zero, 0x14
    bne $v0, $v1, .L801B08E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B08E0:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_fubuki 801B08FC RunHubuki
# WHAT IT DOES: Runs the snowstorm at one target frame by frame.
# HOW: Frame 0 starts the snow and the blast, 8 the backdrop with its sound and hides the stage. From 15 to 29 a wave starts every fifth frame,
#      from 42 to 48 two splashes a frame. Frame 45 tells the battle of the hit. Frame 65 shows the stage again and ends it.
# Entry: nothing; the running task holds the attacker's place, the target's place in step, and the target. Exit: nothing.
.section .text.RunHubuki, "ax", @progbits
.globl RunHubuki
RunHubuki:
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
    bne $v1, $zero, .L801B0D8C
     addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0A70
     nop
    lui $a0, %hi(RunHubukiSnow)
    addiu $a0, $a0, %lo(RunHubukiSnow)
    jal StartEffectTask
     nop
    lh $v1, 0xC($s1)
    lh $a0, 0x4($s1)
    lh $v0, 0x10($s1)
    lh $a1, 0x8($s1)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $a0, %hi(DrawHubukiBlast)
    addiu $a0, $a0, %lo(DrawHubukiBlast)
    lui $at, %hi(hubuki_way_angle)
    sh $v0, %lo(hubuki_way_angle)($at)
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
    nop
    sh $v0, 0x8($s0)
    lhu $v0, 0xC($s1)
    lhu $v1, 0x4($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0xE($s1)
    lhu $v1, 0x6($s1)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lhu $v0, 0x10($s1)
    lhu $v1, 0x8($s1)
    lui $a1, %hi(hubuki_blast_direction)
    addiu $a1, $a1, %lo(hubuki_blast_direction)
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x10($sp)
    nop
    mult $v0, $v0
    mflo $v1
    lh $v0, 0x12($sp)
    nop
    mult $v0, $v0
    mflo $a0
    lh $v0, 0x14($sp)
    nop
    mult $v0, $v0
    addu $v1, $v1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $v1, $a0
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
.L801B0A70:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B0AD4
     nop
    lui $a0, %hi(DrawHubukiBackdrop)
    addiu $a0, $a0, %lo(DrawHubukiBackdrop)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s2
    ori $a0, $zero, 0xB0
    addiu $a1, $zero, -0x1
    ori $a2, $zero, 0x40
    addiu $v0, $zero, -0x64
    sh $v0, 0x4($s0)
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0x7D0
    jal PlayBattleSoundAtActor
     sh $v0, 0x8($s0)
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    ori $v0, $v0, 0x7
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
.L801B0AD4:
    lhu $a0, 0x2($s1)
    nop
    addiu $v0, $a0, -0xF
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B0BC0
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B0BC0
     nop
    lui $a0, %hi(DrawHubukiWave)
    addiu $a0, $a0, %lo(DrawHubukiWave)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(hubuki_way_angle)
    lh $a0, %lo(hubuki_way_angle)($a0)
    addu $s0, $v0, $s2
    jal rsin
     addiu $a0, $a0, 0x800
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    lui $a0, %hi(hubuki_way_angle)
    lh $a0, %lo(hubuki_way_angle)($a0)
    srl $v1, $v1, 10
    sh $v1, 0xC($s0)
    jal rcos
     addiu $a0, $a0, 0x800
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    lh $a0, 0xC($s0)
    srl $v1, $v1, 10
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
.L801B0BC0:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x2D
    bne $v1, $v0, .L801B0BEC
     nop
    lh $a0, 0x1C($s1)
    jal ShowTargetHit
     nop
    ori $a0, $zero, 0x95
    lh $a1, 0x1C($s1)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B0BEC:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x2A
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B0D44
     nop
    addu $s3, $zero, $zero
    lui $s2, 0x1062
    ori $s2, $s2, 0x4DD3
.L801B0C10:
    lui $a0, %hi(DrawHubukiBurst)
    addiu $a0, $a0, %lo(DrawHubukiBurst)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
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
    bne $a1, $zero, .L801B0C10
     sh $a2, 0x8($s0)
.L801B0D44:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x41
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0D8C
     addu $a0, $zero, $zero
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    andi $v0, $v0, 0xF8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0D8C:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_fubuki 801B0DAC StartHubukiOnTarget
# WHAT IT DOES: Starts the snowstorm at one target.
# HOW: Notes the places of the attacker's part the storm comes from and of the target's middle, and scatters the flakes over the screen.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartHubukiOnTarget, "ax", @progbits
.globl StartHubukiOnTarget
StartHubukiOnTarget:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $a0, %hi(RunHubuki)
    addiu $a0, $a0, %lo(RunHubuki)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    jal StartEffectTask
     sw $s2, 0x18($sp)
    addu $a0, $s0, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    addiu $a2, $s0, 0x4
    addu $s2, $zero, $zero
    lui $s3, 0x6666
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D13)
    addiu $at, $at, %lo(D_80151D13)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     ori $s3, $s3, 0x6667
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
.L801B0E68:
    jal func_80042BE0
     sll $s0, $s2, 16
    mult $v0, $s3
    sra $s0, $s0, 13
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    lui $at, %hi(hubuki_flakes)
    addiu $at, $at, %lo(hubuki_flakes)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    mult $v0, $s3
    addiu $a1, $s2, 0x1
    addu $s2, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x190
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D1B50)
    addiu $at, $at, %lo(D_801D1B50)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    bne $a1, $zero, .L801B0E68
     nop
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_fubuki 801B0F20 StartHubukiTargets
# WHAT IT DOES: Starts the whole effect.
# HOW: The buffer for drawing commands, the textures, the storm at each target 4 frames after the last, and a dark stage.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartHubukiTargets, "ax", @progbits
.globl StartHubukiTargets
StartHubukiTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(HubukiPacketBufferTask)
    addiu $a0, $a0, %lo(HubukiPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(hubuki_textures)
    addiu $a0, $a0, %lo(hubuki_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartHubukiOnTarget)
    addiu $a3, $a3, %lo(StartHubukiOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x5
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
