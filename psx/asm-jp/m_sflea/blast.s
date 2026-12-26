# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sflea 801B0144 DrawShadowFlareTurningModel
# WHAT IT DOES: Draws a model that turns and grows, with a second angle added to its turn. Nothing is known to start this task.
# HOW: The place, the turn and the size make a matrix; the request for the model is made in the fast RAM. It fades from frame 22 on and ends after
#      frame 30.
# Entry: the running task: the place, the angle, the size and how fast both grow. Exit: nothing.
.section .text.DrawShadowFlareTurningModel, "ax", @progbits
.globl DrawShadowFlareTurningModel
DrawShadowFlareTurningModel:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xE($s1)
    lhu $v1, 0x10($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    addu $v0, $v0, $v1
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(shadow_flare_model)
    addiu $v0, $v0, %lo(shadow_flare_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    ori $a0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x16
    bne $v0, $zero, .L801B0260
     ori $a2, $zero, 0xC
    addiu $v0, $v1, -0x16
    sll $v0, $v0, 4
    subu $v0, $a0, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0260:
    lui $a0, 0x1F80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(shadow_flare_packets)
    lw $a3, %lo(shadow_flare_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(shadow_flare_packets)
    sw $v0, %lo(shadow_flare_packets)($at)
    slti $v1, $v1, 0x1E
    bne $v1, $zero, .L801B0298
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0298:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B02EC
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
    sll $v0, $v0, 16
    bgez $v0, .L801B02D0
     ori $v0, $zero, 0x7000
    sh $v0, 0x14($s1)
.L801B02D0:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0x12($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xE($s1)
    sh $v1, 0x2($s1)
.L801B02EC:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_sflea 801B0304 DrawShadowFlareGrowingModel
# WHAT IT DOES: Draws another model that turns and grows. Nothing is known to start this task.
# HOW: As in the routine before it, with one angle. It fades from frame 22 on and ends after frame 30.
# Entry: the running task: the place, the angle, the size and how fast both grow. Exit: nothing.
.section .text.DrawShadowFlareGrowingModel, "ax", @progbits
.globl DrawShadowFlareGrowingModel
DrawShadowFlareGrowingModel:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xE($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(shadow_flare_second_model)
    addiu $v0, $v0, %lo(shadow_flare_second_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    ori $a0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x16
    bne $v0, $zero, .L801B0418
     ori $a2, $zero, 0xC
    addiu $v0, $v1, -0x16
    sll $v0, $v0, 4
    subu $v0, $a0, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0418:
    lui $a0, 0x1F80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(shadow_flare_packets)
    lw $a3, %lo(shadow_flare_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(shadow_flare_packets)
    sw $v0, %lo(shadow_flare_packets)($at)
    slti $v1, $v1, 0x1E
    bne $v1, $zero, .L801B0450
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0450:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B04A4
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
    sll $v0, $v0, 16
    bgez $v0, .L801B0488
     ori $v0, $zero, 0x7000
    sh $v0, 0x14($s1)
.L801B0488:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0x12($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xE($s1)
    sh $v1, 0x2($s1)
.L801B04A4:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_sflea 801B04BC DrawShadowFlareLongModel
# WHAT IT DOES: Draws the same model as the routine before it, two frames longer. Nothing is known to start this task.
# HOW: The same steps. It fades from frame 24 on and ends after frame 32.
# Entry: the running task: the place, the angle, the size and how fast both grow. Exit: nothing.
.section .text.DrawShadowFlareLongModel, "ax", @progbits
.globl DrawShadowFlareLongModel
DrawShadowFlareLongModel:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xE($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(shadow_flare_second_model)
    addiu $v0, $v0, %lo(shadow_flare_second_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    ori $a0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x18
    bne $v0, $zero, .L801B05D0
     ori $a2, $zero, 0xC
    addiu $v0, $v1, -0x18
    sll $v0, $v0, 4
    subu $v0, $a0, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B05D0:
    lui $a0, 0x1F80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(shadow_flare_packets)
    lw $a3, %lo(shadow_flare_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(shadow_flare_packets)
    sw $v0, %lo(shadow_flare_packets)($at)
    slti $v1, $v1, 0x20
    bne $v1, $zero, .L801B0608
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0608:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B065C
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
    sll $v0, $v0, 16
    bgez $v0, .L801B0640
     ori $v0, $zero, 0x7000
    sh $v0, 0x14($s1)
.L801B0640:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0x12($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xE($s1)
    sh $v1, 0x2($s1)
.L801B065C:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_sflea 801B0674 DrawShadowFlareBlast
# WHAT IT DOES: Draws the flame of the blast.
# HOW: A sprite that grows. Its picture stays the first one for five frames, then steps once in each frame up to the sixteenth.
# Entry: the running task: the place, the size and its growth, the picture, how much nearer it is drawn. Exit: nothing.
.section .text.DrawShadowFlareBlast, "ax", @progbits
.globl DrawShadowFlareBlast
DrawShadowFlareBlast:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    addiu $a0, $s0, 0x4
    lh $a2, 0x12($s0)
    lh $a1, 0x14($s0)
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0x16
    bne $v0, $zero, .L801B06CC
     ori $v1, $zero, 0x80
    addiu $v0, $a0, -0x16
    sll $v0, $v0, 4
    subu $v1, $v1, $v0
.L801B06CC:
    lui $v0, %hi(D_801D3C64)
    addiu $v0, $v0, %lo(D_801D3C64)
    addiu $a0, $v0, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D3C66)
    sb $v1, %lo(D_801D3C66)($at)
    lui $at, %hi(D_801D3C65)
    sb $v1, %lo(D_801D3C65)($at)
    sb $v1, 0x0($v0)
    lhu $v0, 0xC($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(shadow_flare_packets)
    lw $a3, %lo(shadow_flare_packets)($a3)
    lui $at, %hi(D_801D3C68)
    sh $v0, %lo(D_801D3C68)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s0)
    lui $at, %hi(shadow_flare_packets)
    sw $v0, %lo(shadow_flare_packets)($at)
    slti $v1, $v1, 0x1E
    bne $v1, $zero, .L801B0730
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0730:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B07B4
     nop
    lhu $v0, 0x14($s0)
    lhu $v1, 0x16($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s0)
    sll $v0, $v0, 16
    bgez $v0, .L801B0768
     ori $v0, $zero, 0x7000
    sh $v0, 0x14($s0)
.L801B0768:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B078C
     nop
    lhu $v0, 0xC($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0xC($s0)
.L801B078C:
    lh $v0, 0xC($s0)
    nop
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B07A4
     ori $v0, $zero, 0xF
    sh $v0, 0xC($s0)
.L801B07A4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B07B4:
    lw $ra, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_sflea 801B07C8 DrawShadowFlareRing
# WHAT IT DOES: Draws the wave of the blast on the ground.
# HOW: One textured face laid flat that grows. It fades from frame 22 on and ends after frame 30.
# Entry: the running task: the place, the size and its growth. Exit: nothing.
.section .text.DrawShadowFlareRing, "ax", @progbits
.globl DrawShadowFlareRing
DrawShadowFlareRing:
    addiu $sp, $sp, -0x98
    addiu $a0, $sp, 0x28
    sw $s0, 0x88($sp)
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    ori $v0, $zero, 0x400
    sh $v0, 0x28($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x94($sp)
    sw $s2, 0x90($sp)
    sw $s1, 0x8C($sp)
    sh $zero, 0x2A($sp)
    sh $zero, 0x2C($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s2, $v1, $v0
    lh $v0, 0x4($s2)
    nop
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s2)
    ori $s1, $zero, 0x80
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s2)
    addu $a0, $s0, $zero
    sw $v0, 0x4C($sp)
    lh $v0, 0x14($s2)
    addiu $a1, $sp, 0x50
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    jal ScaleMatrix
     sw $v0, 0x50($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $v0, $zero, -0x120
    ori $v1, $zero, 0x120
    sh $v0, 0x60($sp)
    sh $v0, 0x62($sp)
    sh $zero, 0x64($sp)
    sh $v1, 0x68($sp)
    sh $v0, 0x6A($sp)
    sh $zero, 0x6C($sp)
    sh $v0, 0x70($sp)
    sh $v1, 0x72($sp)
    sh $zero, 0x74($sp)
    sh $v1, 0x78($sp)
    sh $v1, 0x7A($sp)
    sh $zero, 0x7C($sp)
    lh $v1, 0x2($s2)
    lui $s0, %hi(shadow_flare_packets)
    lw $s0, %lo(shadow_flare_packets)($s0)
    slti $v0, $v1, 0x16
    bne $v0, $zero, .L801B08D0
     addiu $a0, $sp, 0x60
    addiu $v0, $v1, -0x16
    sll $v0, $v0, 4
    subu $s1, $s1, $v0
.L801B08D0:
    sll $v0, $s1, 8
    or $v0, $s1, $v0
    sll $v1, $s1, 16
    or $s1, $v0, $v1
    addiu $a1, $sp, 0x68
    addiu $a2, $sp, 0x70
    addiu $v0, $s0, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s0, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $sp, 0x80
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x84
    addiu $a3, $sp, 0x78
    jal RotAverage4
     sw $v0, 0x24($sp)
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
    ori $v1, $zero, 0x9
    sb $v1, 0x3($s0)
    ori $v1, $zero, 0x2C
    sb $v1, 0x7($s0)
    lui $v1, 0x2E00
    or $v1, $s1, $v1
    sw $v1, 0x4($s0)
    ori $v1, $zero, 0x4F
    sh $v1, 0x16($s0)
    ori $v1, $zero, 0x7908
    sh $v1, 0xE($s0)
    ori $v1, $zero, 0x8000
    sh $v1, 0xC($s0)
    ori $v1, $zero, 0x8080
    sh $v1, 0x14($s0)
    ori $v1, $zero, 0xFF00
    sh $v1, 0x1C($s0)
    ori $v1, $zero, 0xFF80
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    lui $a1, 0xFF00
    sh $v1, 0x24($s0)
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    lw $a0, 0x0($s0)
    addu $v0, $v0, $v1
    lw $v1, 0x70($v0)
    and $a0, $a0, $a1
    and $v1, $v1, $a2
    or $a0, $a0, $v1
    sw $a0, 0x0($s0)
    lw $v1, 0x70($v0)
    and $a2, $s0, $a2
    and $v1, $v1, $a1
    or $v1, $v1, $a2
    sw $v1, 0x70($v0)
    lh $v0, 0x2($s2)
    addiu $s0, $s0, 0x28
    lui $at, %hi(shadow_flare_packets)
    sw $s0, %lo(shadow_flare_packets)($at)
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B09D8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B09D8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0A20
     nop
    lhu $v0, 0x14($s2)
    lhu $v1, 0x16($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s2)
    sll $v0, $v0, 16
    bgez $v0, .L801B0A10
     ori $v0, $zero, 0x7000
    sh $v0, 0x14($s2)
.L801B0A10:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0A20:
    lw $ra, 0x94($sp)
    lw $s2, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_sflea 801B0A3C DrawShadowFlareGroundSprite
# WHAT IT DOES: Draws a sprite laid flat on the ground that grows. Nothing is known to start this task.
# HOW: It takes the first picture of the animation, fades from frame 22 on and ends after frame 30.
# Entry: the running task: the place, the size and its growth. Exit: nothing.
.section .text.DrawShadowFlareGroundSprite, "ax", @progbits
.globl DrawShadowFlareGroundSprite
DrawShadowFlareGroundSprite:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x28
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    ori $v0, $zero, 0x400
    sh $v0, 0x10($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x3C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x40($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x44($sp)
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x18
    sw $v0, 0x20($sp)
    sw $v0, 0x1C($sp)
    jal ScaleMatrix
     sw $v0, 0x18($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x16
    bne $v0, $zero, .L801B0B04
     ori $v1, $zero, 0x80
    addiu $v0, $a0, -0x16
    sll $v0, $v0, 4
    subu $v1, $v1, $v0
.L801B0B04:
    lui $v0, %hi(D_801D3C70)
    addiu $v0, $v0, %lo(D_801D3C70)
    addiu $a0, $v0, -0x4
    lui $at, %hi(D_801D3C72)
    sb $v1, %lo(D_801D3C72)($at)
    lui $at, %hi(D_801D3C71)
    sb $v1, %lo(D_801D3C71)($at)
    sb $v1, 0x0($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(shadow_flare_packets)
    lw $a3, %lo(shadow_flare_packets)($a3)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D3C74)
    sh $zero, %lo(D_801D3C74)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(shadow_flare_packets)
    sw $v0, %lo(shadow_flare_packets)($at)
    slti $v1, $v1, 0x1E
    bne $v1, $zero, .L801B0B64
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0B64:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0BAC
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
    sll $v0, $v0, 16
    bgez $v0, .L801B0B9C
     ori $v0, $zero, 0x7000
    sh $v0, 0x14($s1)
.L801B0B9C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0BAC:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_sflea 801B0E10 StartShadowFlareBlast
# WHAT IT DOES: Starts the blast after 44 frames: the wave on the ground and the flame.
# HOW: Both grow so that they have the size of the target after 24 frames. The flame stands half that size above the place.
# Entry: the running task: the place and the size. Exit: nothing.
.section .text.StartShadowFlareBlast, "ax", @progbits
.globl StartShadowFlareBlast
StartShadowFlareBlast:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B0F60
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x2C
    bne $v1, $v0, .L801B0F50
     nop
    lui $a0, %hi(DrawShadowFlareRing)
    addiu $a0, $a0, %lo(DrawShadowFlareRing)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    addu $s0, $s0, $s2
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lui $v0, 0x4BDA
    sh $zero, 0x6($s0)
    sh $zero, 0x14($s0)
    lh $v1, 0x14($s1)
    ori $v0, $v0, 0x12F7
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $a0, %hi(DrawShadowFlareBlast)
    addiu $a0, $a0, %lo(DrawShadowFlareBlast)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 11
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x16($s0)
    sll $v0, $v0, 5
    addu $v0, $v0, $s2
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lhu $v1, 0x14($s1)
    sh $zero, 0xC($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 17
    subu $v1, $zero, $v1
    sh $v1, 0x6($v0)
    lhu $v1, 0x14($s1)
    lui $a1, 0x38E3
    sh $zero, 0x14($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 19
    sh $v1, 0x12($v0)
    lh $a0, 0x14($s1)
    ori $a1, $a1, 0x8E39
    sll $a0, $a0, 12
    mult $a0, $a1
    sra $a0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 11
    subu $v1, $v1, $a0
    sh $v1, 0x16($v0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0F50:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0F60:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
