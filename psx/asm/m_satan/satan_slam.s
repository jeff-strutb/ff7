# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_satan 801B5ACC UpdateSatanSlamGround
# WHAT IT DOES: Shows the ground of the effect from the moment it rises until it has broken.
# HOW: It rises in 16 frames, the flashes come, and the task waits until the second part of the effect begins. Then the ground changes
#      its shape, the ghosts come out and it breaks into pieces while the actors sink back. If the attacker is the only target it
#      breaks right after the flashes. In each frame the mesh is drawn, stretched to its height, and the actors on it are put to the
#      right height. 8 bytes of the stack are never used.
# Entry: nothing; the running drawing task holds the step and its frames. Exit: the packet pointer moves on; a bit of the state tells
#        when the ground is gone.
.section .text.UpdateSatanSlamGround, "ax", @progbits
.globl UpdateSatanSlamGround
UpdateSatanSlamGround:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x14($s1)
    nop
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L801B5EBC
     lui $s5, %hi(D_1F800028)
    sll $v0, $v1, 2
    lui $at, %hi(D_801B0070)
    addiu $at, $at, %lo(D_801B0070)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B5B38:
    lh $a0, 0x16($s1)
    nop
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $s2, $v0, $a0
    addiu $v1, $a0, 0x1
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $s3, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5EBC
     sll $s4, $a0, 8
    bne $a0, $zero, .L801B5BB0
     nop
    lui $a0, %hi(satan_targets)
    lw $a0, %lo(satan_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x14C
.L801B5BB0:
    lh $v0, 0x16($s1)
    nop
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B5EBC
     ori $v0, $zero, 0x1
    sh $v0, 0x14($s1)
    sh $zero, 0x16($s1)
.L801B5BCC:
    ori $s3, $zero, 0xDB6
    ori $s2, $zero, 0xDB6
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5EBC
     ori $s4, $zero, 0x1000
    lh $v1, 0x16($s1)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B5C48
     ori $v0, $zero, 0x15
    lui $a0, %hi(UpdateSatanSlamFlashes)
    addiu $a0, $a0, %lo(UpdateSatanSlamFlashes)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(satan_targets)
    lw $a0, %lo(satan_targets)($a0)
    ori $v1, $zero, 0xE49
    sh $zero, 0xC($v0)
    jal GetTargetsSoundPan
     sh $v1, 0xE($v0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x189
    lh $v1, 0x16($s1)
    ori $v0, $zero, 0x15
.L801B5C48:
    bne $v1, $v0, .L801B5C74
     lui $v0, 0x4000
    ori $v0, $v0, 0x40
    lui $v1, %hi(satan_state)
    lw $v1, %lo(satan_state)($v1)
    lhu $a0, 0x16($s1)
    or $v1, $v1, $v0
    addiu $a0, $a0, 0x1
    lui $at, %hi(satan_state)
    sw $v1, %lo(satan_state)($at)
    sh $a0, 0x16($s1)
.L801B5C74:
    lh $v0, 0x16($s1)
    nop
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L801B5EBC
     lui $v1, 0x2000
    lui $v0, %hi(satan_state)
    lw $v0, %lo(satan_state)($v0)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B5E4C
     ori $v0, $zero, 0x4
    j .L801B5E4C
     ori $v0, $zero, 0x2
.L801B5CA8:
    ori $s3, $zero, 0xDB6
    ori $s2, $zero, 0xDB6
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5EBC
     ori $s4, $zero, 0x1000
    lh $v1, 0x16($s1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B5CF4
     nop
    lui $a0, %hi(satan_targets)
    lw $a0, %lo(satan_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x14B
.L801B5CF4:
    lh $s0, 0x16($s1)
    lui $a0, %hi(D_801C58C8)
    addiu $a0, $a0, %lo(D_801C58C8)
    jal ResetSatanSlamPoints
     sll $s0, $s0, 8
    lui $a0, %hi(D_801BF984)
    addiu $a0, $a0, %lo(D_801BF984)
    lui $a1, %hi(satan_point_moves)
    addiu $a1, $a1, %lo(satan_point_moves)
    ori $a2, $zero, 0x135
    jal gteMIMefunc
     addu $a3, $s0, $zero
    lh $v0, 0x16($s1)
    nop
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B5EBC
     ori $v0, $zero, 0x3
    sh $v0, 0x14($s1)
    sh $zero, 0x16($s1)
.L801B5D40:
    ori $s3, $zero, 0xDB6
    ori $s2, $zero, 0xDB6
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5EBC
     ori $s4, $zero, 0x1000
    lh $v0, 0x16($s1)
    nop
    bne $v0, $zero, .L801B5D8C
     nop
    lui $a0, %hi(satan_targets)
    lw $a0, %lo(satan_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A5
.L801B5D8C:
    lh $v1, 0x16($s1)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L801B5DAC
     nop
    lui $a0, %hi(StartSatanSlamGhosts)
    addiu $a0, $a0, %lo(StartSatanSlamGhosts)
    jal StartEffectTask
     nop
.L801B5DAC:
    lh $v0, 0x16($s1)
    nop
    slti $v0, $v0, 0x46
    bne $v0, $zero, .L801B5EBC
     ori $v0, $zero, 0x4
    j .L801B5E50
     sh $v0, 0x14($s1)
.L801B5DC8:
    lh $a0, 0x16($s1)
    ori $s2, $zero, 0xDB6
    addiu $v1, $a0, 0x1
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    subu $s3, $s2, $v0
    bgez $s3, .L801B5DFC
     nop
    addu $s3, $zero, $zero
.L801B5DFC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5EBC
     ori $v0, $zero, 0x1
    bne $a0, $v0, .L801B5E38
     nop
    lui $a0, %hi(satan_targets)
    lw $a0, %lo(satan_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x152
.L801B5E38:
    lh $v0, 0x16($s1)
    nop
    slti $v0, $v0, 0x21
    bne $v0, $zero, .L801B5EBC
     ori $v0, $zero, 0x5
.L801B5E4C:
    sh $v0, 0x14($s1)
.L801B5E50:
    j .L801B5EBC
     sh $zero, 0x16($s1)
.L801B5E58:
    addu $s4, $zero, $zero
    addu $s3, $zero, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5EBC
     addu $s2, $zero, $zero
    lh $v0, 0x16($s1)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B5EBC
     ori $v0, $zero, 0x6
    sh $v0, 0x14($s1)
    sh $zero, 0x16($s1)
.L801B5E90:
    addu $s4, $zero, $zero
    addu $s3, $zero, $zero
    addu $s2, $zero, $zero
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
    lui $v0, %hi(satan_state)
    lw $v0, %lo(satan_state)($v0)
    lui $v1, 0x1000
    or $v0, $v0, $v1
    lui $at, %hi(satan_state)
    sw $v0, %lo(satan_state)($at)
.L801B5EBC:
    lui $a1, %hi(satan_ground_space)
    addiu $a1, $a1, %lo(satan_ground_space)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x18($sp)
    sw $v1, 0x1C($sp)
    sw $a0, 0x20($sp)
    lw $v0, 0xC($a1)
    lw $v1, 0x10($a1)
    lw $a0, 0x14($a1)
    sw $v0, 0x24($sp)
    sw $v1, 0x28($sp)
    sw $a0, 0x2C($sp)
    lw $v0, 0x18($a1)
    lw $v1, 0x1C($a1)
    sw $v0, 0x30($sp)
    sw $v1, 0x34($sp)
    addiu $s0, $sp, 0x18
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x38
    ori $v0, $zero, 0x1000
    sw $v0, 0x40($sp)
    sw $v0, 0x38($sp)
    jal ScaleMatrix
     sw $s2, 0x3C($sp)
    lui $v0, %hi(satan_ground_mesh)
    addiu $v0, $v0, %lo(satan_ground_mesh)
    sw $v0, %lo(D_1F800000)($s5)
    ori $v0, $zero, 0xC
    sw $v0, %lo(D_1F800008)($s5)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(satan_packet_pointer)
    lw $v1, %lo(satan_packet_pointer)($v1)
    addiu $v0, $v0, 0x70
    sw $v0, %lo(D_1F800004)($s5)
    sw $v1, %lo(D_1F80000C)($s5)
    lh $v0, 0x14($s1)
    nop
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L801B5FB0
     addu $a1, $s0, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v1, 0x8080
    ori $v1, $v1, 0x8080
    addu $a0, $s5, $zero
    addu $a1, $s4, $zero
    ori $v0, $zero, 0x2
    sw $v0, %lo(D_1F800010)($s5)
    jal DrawSatanSlamGround
     sw $v1, %lo(D_1F800028)($s5)
    j .L801B5FE0
     nop
.L801B5FB0:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    jal CompMatrix
     ori $a2, $s5, 0x30
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lh $a1, 0x16($s1)
    addu $a0, $s5, $zero
    jal DrawSatanSlamPieces
     addiu $a1, $a1, 0x4
.L801B5FE0:
    lui $at, %hi(satan_packet_pointer)
    sw $v0, %lo(satan_packet_pointer)($at)
    addu $a0, $s5, $zero
    jal LiftActorsOnSatanSlamGround
     addu $a1, $s3, $zero
    lui $v0, %hi(satan_state)
    lw $v0, %lo(satan_state)($v0)
    lui $v1, 0x4000
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B6038
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B6038
     nop
    lhu $v0, 0x2($s1)
    lhu $v1, 0x16($s1)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, 0x1
    sh $v0, 0x2($s1)
    sh $v1, 0x16($s1)
.L801B6038:
    lw $ra, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @table m_satan 801B0070 D_801B0070
.section .rodata.D_801B0070, "a", @progbits
.globl D_801B0070
D_801B0070:
    .word .L801B5B38
    .word .L801B5BCC
    .word .L801B5CA8
    .word .L801B5D40
    .word .L801B5DC8
    .word .L801B5E58
    .word .L801B5E90

# @routine m_satan 801B6060 RunSatanSlam
# WHAT IT DOES: Leads the effect: starts the ground, darkens the stage, lets the targets react and puts everything back at the end.
# HOW: The ground starts at frame 15 and the stage grows dark from frame 16. The hits are shown at frame 41, and again at frame 97
#      unless the attacker is the only target. When the ground is gone the stage grows light again. Eight frames later the actors get
#      their heights and shadows back, and bits of the state end the other tasks. It stands still while the effect waits for its second
#      part.
# Entry: nothing; the running drawing task. Exit: the fade of the stage.
.section .text.RunSatanSlam, "ax", @progbits
.globl RunSatanSlam
RunSatanSlam:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(satan_state)
    lw $v0, %lo(satan_state)($v0)
    lui $v1, 0x4000
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B637C
     sw $s0, 0x18($sp)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B637C
     nop
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $s0, %hi(drawTasks)
    addiu $s0, $s0, %lo(drawTasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lh $v1, 0x14($s1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801B60F0
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B6138
     nop
    bne $v1, $zero, .L801B6138
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B6138
     ori $v0, $zero, 0x1
    sh $v0, 0x14($s1)
.L801B60F0:
    lui $a0, %hi(UpdateSatanSlamGround)
    addiu $a0, $a0, %lo(UpdateSatanSlamGround)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    lwl $v1, 0x7($s1)
    lwr $v1, 0x4($s1)
    lwl $a0, 0xB($s1)
    lwr $a0, 0x8($s1)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    sh $zero, 0x16($v0)
    sh $zero, 0x14($v0)
    ori $v0, $zero, 0x2
    sh $v0, 0x14($s1)
.L801B6138:
    lui $a0, %hi(satan_state)
    lw $a0, %lo(satan_state)($a0)
    lui $v0, 0x1000
    and $v0, $a0, $v0
    beq $v0, $zero, .L801B6168
     lui $v0, 0xEFFF
    ori $v0, $v0, 0xFFFF
    lhu $v1, 0x2($s1)
    and $v0, $a0, $v0
    lui $at, %hi(satan_state)
    sw $v0, %lo(satan_state)($at)
    sh $v1, 0x16($s1)
.L801B6168:
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x10
    beq $v0, $zero, .L801B6184
     addu $v1, $a0, $zero
    j .L801B61E4
     addu $s2, $zero, $zero
.L801B6184:
    addiu $v0, $v1, -0x10
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L801B61C0
     nop
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lh $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x10
    j .L801B61E4
     sll $s2, $v0, 7
.L801B61C0:
    lh $v1, 0x16($s1)
    nop
    slt $v0, $a0, $v1
    bne $v0, $zero, .L801B61E4
     ori $s2, $zero, 0x800
    subu $v0, $a0, $v1
    sll $v0, $v0, 8
    ori $v1, $zero, 0x800
    subu $s2, $v1, $v0
.L801B61E4:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x29
    bne $v1, $v0, .L801B6230
     ori $v0, $zero, 0x61
    addu $s0, $zero, $zero
    ori $s3, $zero, 0x1
.L801B61FC:
    lui $v1, %hi(satan_targets)
    lw $v1, %lo(satan_targets)($v1)
    sllv $v0, $s3, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B621C
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B621C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B61FC
     ori $v0, $zero, 0x61
    lh $v1, 0x2($s1)
.L801B6230:
    nop
    bne $v1, $v0, .L801B628C
     lui $v1, 0x2000
    lui $v0, %hi(satan_state)
    lw $v0, %lo(satan_state)($v0)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B628C
     nop
    addu $s0, $zero, $zero
    ori $s3, $zero, 0x1
.L801B625C:
    lui $v1, %hi(satan_targets)
    lw $v1, %lo(satan_targets)($v1)
    sllv $v0, $s3, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B627C
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B627C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B625C
     nop
.L801B628C:
    lh $v0, 0x16($s1)
    lh $v1, 0x2($s1)
    addiu $v0, $v0, 0x8
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B6364
     lui $v1, 0x2000
    lui $v0, %hi(satan_state)
    lw $v0, %lo(satan_state)($v0)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B6334
     addu $a0, $zero, $zero
    addu $s0, $zero, $zero
    lui $v1, %hi(D_80151909)
    addiu $v1, $v1, %lo(D_80151909)
    addu $a1, $zero, $zero
.L801B62CC:
    lui $at, %hi(D_801E07CA)
    addiu $at, $at, %lo(D_801E07CA)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(satan_actor_flags)
    addiu $at, $at, %lo(satan_actor_flags)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L801B6320
     addiu $a1, $a1, 0x8
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xEF
    sb $v0, 0x0($v1)
.L801B6320:
    addiu $v1, $v1, 0xB9C
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B62CC
     addiu $a0, $a0, 0xB9C
.L801B6334:
    addu $s2, $zero, $zero
    lui $a0, 0x8000
    ori $a0, $a0, 0xC0
    lui $v1, %hi(satan_state)
    lw $v1, %lo(satan_state)($v1)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
    or $v1, $v1, $a0
    lui $at, %hi(satan_state)
    sw $v1, %lo(satan_state)($at)
.L801B6364:
    lui $at, %hi(stage_fade_level)
    sh $s2, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B637C:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_satan 801B639C SetUpSatanSlam
# WHAT IT DOES: Makes the effect ready, in the one frame it runs.
# HOW: Finds the middle of the targets and turns the ground the way the attacker looks. It copies the stage's ground into the texture
#      memory and keeps the actors' places and display flags. Then it prepares the lists of faces, the change of shape, the ghosts, the
#      pieces and the camera. As loaded, the two sets of points for the change of shape are the same, so its ways are 0 and the
#      ground takes the new shape at once.
# Entry: nothing. Exit: nothing.
.section .text.SetUpSatanSlam, "ax", @progbits
.globl SetUpSatanSlam
SetUpSatanSlam:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(RunSatanSlam)
    addiu $a0, $a0, %lo(RunSatanSlam)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $s0, $v0, $v1
    lui $a0, %hi(satan_targets)
    lw $a0, %lo(satan_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    lui $a0, %hi(satan_attacker)
    lw $a0, %lo(satan_attacker)($a0)
    ori $v0, $zero, 0x16A
    sh $zero, 0x6($s0)
    sh $zero, 0x14($s0)
    sh $v0, 0x16($s0)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lh $a2, 0x0($at)
    nop
    addiu $v0, $a2, -0x400
    sltiu $v0, $v0, 0x800
    beq $v0, $zero, .L801B6460
     ori $v0, $zero, 0x1
    lui $at, %hi(satan_turned_round)
    sw $zero, %lo(satan_turned_round)($at)
    j .L801B646C
     addiu $a0, $sp, 0x10
.L801B6460:
    lui $at, %hi(satan_turned_round)
    sw $v0, %lo(satan_turned_round)($at)
    addiu $a0, $sp, 0x10
.L801B646C:
    lui $v0, %hi(satan_turned_round)
    lw $v0, %lo(satan_turned_round)($v0)
    lui $a1, %hi(satan_ground_space)
    addiu $a1, $a1, %lo(satan_ground_space)
    sh $zero, 0x10($sp)
    sh $zero, 0x14($sp)
    sll $v0, $v0, 11
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s0)
    lui $at, %hi(D_801E083C)
    sw $zero, %lo(D_801E083C)($at)
    lui $at, %hi(D_801E0838)
    sw $v0, %lo(D_801E0838)($at)
    lh $v0, 0x8($s0)
    lui $a0, %hi(satan_picture_area)
    addiu $a0, $a0, %lo(satan_picture_area)
    lui $at, %hi(D_801E0840)
    sw $v0, %lo(D_801E0840)($at)
    jal CopyStageForSatanSlam
     nop
    addu $a2, $zero, $zero
    lui $t1, %hi(satan_actor_places)
    addiu $t1, $t1, %lo(satan_actor_places)
    lui $t0, %hi(D_80151A4C)
    addiu $t0, $t0, %lo(D_80151A4C)
    addu $a3, $zero, $zero
.L801B64D8:
    lwl $v0, 0x3($t0)
    lwr $v0, 0x0($t0)
    lwl $v1, 0x7($t0)
    lwr $v1, 0x4($t0)
    swl $v0, 0x3($t1)
    swr $v0, 0x0($t1)
    swl $v1, 0x7($t1)
    swr $v1, 0x4($t1)
    addiu $t1, $t1, 0x8
    addiu $t0, $t0, 0xB9C
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(satan_actor_flags)
    addiu $at, $at, %lo(satan_actor_flags)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0xA
    bne $v0, $zero, .L801B64D8
     addiu $a3, $a3, 0xB9C
    lui $s0, %hi(satan_ground_mesh)
    addiu $s0, $s0, %lo(satan_ground_mesh)
    lui $at, %hi(D_1F800000)
    sw $s0, %lo(D_1F800000)($at)
    jal BuildSatanSlamGrid
     lui $a0, 0x1F80
    addiu $a0, $s0, 0x4
    lui $s0, %hi(D_801C2514)
    addiu $s0, $s0, %lo(D_801C2514)
    lui $a2, %hi(satan_point_moves)
    addiu $a2, $a2, %lo(satan_point_moves)
    jal FindSatanSlamPointMoves
     addu $a1, $s0, $zero
    jal ClearSatanSlamGhosts
     nop
    jal ClearSatanSlamTrails
     nop
    lui $at, %hi(D_1F800004)
    sw $s0, %lo(D_1F800004)($at)
    jal PrepareSatanSlamPieces
     lui $a0, 0x1F80
    lui $a0, %hi(satan_camera_script)
    addiu $a0, $a0, %lo(satan_camera_script)
    lui $a2, %hi(satan_attacker)
    lw $a2, %lo(satan_attacker)($a2)
    lui $a1, %hi(satan_ground_space)
    addiu $a1, $a1, %lo(satan_ground_space)
    jal StartSatanSlamCamera
     nop
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_satan 801B65BC WaitForSatanSlamPart
# WHAT IT DOES: Waits until a part of the effect is over.
# HOW: Ends itself as soon as the bit it holds is set in the effect's state.
# Entry: nothing; the running task holds the bit. Exit: nothing.
.section .text.WaitForSatanSlamPart, "ax", @progbits
.globl WaitForSatanSlamPart
WaitForSatanSlamPart:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a0, $v0, $v1
    lh $v0, 0x14($a0)
    lui $v1, %hi(satan_state)
    lw $v1, %lo(satan_state)($v1)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B65F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($a0)
.L801B65F4:
    jr $ra
     nop

# @routine m_satan 801B65FC ChooseSatanSlamPackets
# WHAT IT DOES: Chooses in each frame where the effect's packets go.
# HOW: There are two rooms, one for each of the two pictures. Ends itself when the effect is over.
# Entry: nothing. Exit: the packet pointer.
.section .text.ChooseSatanSlamPackets, "ax", @progbits
.globl ChooseSatanSlamPackets
ChooseSatanSlamPackets:
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $v1, %hi(satan_packets_b)
    addiu $v1, $v1, %lo(satan_packets_b)
    bne $v0, $zero, .L801B661C
     nop
    lui $v1, %hi(satan_packets_a)
    addiu $v1, $v1, %lo(satan_packets_a)
.L801B661C:
    lui $v0, %hi(satan_state)
    lw $v0, %lo(satan_state)($v0)
    lui $at, %hi(satan_packet_pointer)
    sw $v1, %lo(satan_packet_pointer)($at)
    bgez $v0, .L801B6644
     addiu $v0, $zero, -0x1
    lui $v1, %hi(satan_packet_task)
    lw $v1, %lo(satan_packet_task)($v1)
    nop
    sw $v0, 0x0($v1)
.L801B6644:
    jr $ra
     nop

# @routine m_satan 801B664C StartSatanSlamTasks
# WHAT IT DOES: Starts the effect.
# HOW: Starts the task for the packets, loads the textures and one palette, and starts a task that waits for the end of the first part
#      and the one that makes the rest ready.
# Entry: the targets, a bit for each; the attacker. Exit: nothing.
.section .text.StartSatanSlamTasks, "ax", @progbits
.globl StartSatanSlamTasks
StartSatanSlamTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(ChooseSatanSlamPackets)
    addiu $a0, $a0, %lo(ChooseSatanSlamPackets)
    sw $ra, 0x18($sp)
    jal StartDrawTask
     addu $s1, $a1, $zero
    lui $a0, %hi(satan_textures)
    addiu $a0, $a0, %lo(satan_textures)
    ori $a1, $zero, 0x3
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $v0, $v0, $v1
    ori $a2, $zero, 0x80
    lui $at, %hi(satan_packet_task)
    sw $v0, %lo(satan_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(satan_palette_area)
    addiu $a0, $a0, %lo(satan_palette_area)
    lui $a1, %hi(satan_palette)
    addiu $a1, $a1, %lo(satan_palette)
    jal ImageQueueLoad
     nop
    lui $a0, %hi(WaitForSatanSlamPart)
    addiu $a0, $a0, %lo(WaitForSatanSlamPart)
    jal StartEffectTask
     nop
    lui $a0, %hi(SetUpSatanSlam)
    addiu $a0, $a0, %lo(SetUpSatanSlam)
    sll $v0, $v0, 5
    ori $v1, $zero, 0x40
    lui $at, %hi(D_8016298C)
    addiu $at, $at, %lo(D_8016298C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(satan_targets)
    sw $s0, %lo(satan_targets)($at)
    lui $at, %hi(satan_attacker)
    sw $s1, %lo(satan_attacker)($at)
    lui $at, %hi(satan_state)
    sw $zero, %lo(satan_state)($at)
    lui $at, %hi(cinematicEffectActive)
    sb $v0, %lo(cinematicEffectActive)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
