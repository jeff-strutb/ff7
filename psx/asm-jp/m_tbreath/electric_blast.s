# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tbreath 801B04C0 DrawElectricBlastBolt
# WHAT IT DOES: Draws one bolt that shoots out of the ball of lightning.
# HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made three times as large. One of two
#      animations runs, one picture for each frame, and the task ends with it.
# Entry: nothing; the running drawing task holds the place, the turn in step and which animation in stepC. Exit: the packet pointer moves on.
.section .text.DrawElectricBlastBolt, "ax", @progbits
.globl DrawElectricBlastBolt
DrawElectricBlastBolt:
    addiu $sp, $sp, -0x78
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B04F0:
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
    bne $v1, $zero, .L801B04F0
     sh $zero, 0x20($v0)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x44
    jal RotTrans
     addiu $a2, $sp, 0x58
    addiu $a0, $s1, 0xC
    addiu $a1, $sp, 0x10
    ori $v0, $zero, 0x3000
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
    lui $v1, %hi(D_801D716C)
    addiu $v1, $v1, %lo(D_801D716C)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x16($s1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(electric_blast_bolt_animations)
    addiu $at, $at, %lo(electric_blast_bolt_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s0, %hi(electric_blast_bolt_animations)
    addiu $s0, $s0, %lo(electric_blast_bolt_animations)
    bne $v0, $zero, .L801B0624
     nop
    lhu $v0, 0x2($s1)
    lh $v1, 0x16($s1)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    sh $v0, 0x2($s1)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0624
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0624:
    lw $ra, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_tbreath 801B071C DrawElectricBlastDome
# WHAT IT DOES: Draws the dome of light that grows where lightning has struck.
# HOW: Two models turn round the upright axis and grow all the time, with a sprite in the middle that changes between two sizes. The models get
#      darker in the last eight of 28 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawElectricBlastDome, "ax", @progbits
.globl DrawElectricBlastDome
DrawElectricBlastDome:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x14
    bne $v0, $zero, .L801B0764
     ori $v0, $zero, 0x1C
    j .L801B0768
     subu $v1, $v0, $v1
.L801B0764:
    ori $v1, $zero, 0x8
.L801B0768:
    addiu $a0, $sp, 0x50
    sh $zero, 0x54($sp)
    sh $zero, 0x50($sp)
    lhu $v0, 0x2($s2)
    addiu $a1, $sp, 0x10
    lui $at, %hi(electric_blast_dome_brightness)
    sw $v1, %lo(electric_blast_dome_brightness)($at)
    sll $v0, $v0, 6
    jal RotMatrixYXZ
     sh $v0, 0x52($sp)
    addiu $a0, $sp, 0x10
    lh $v0, 0x2($s2)
    lui $a1, %hi(electric_blast_dome_scale)
    addiu $a1, $a1, %lo(electric_blast_dome_scale)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_801D7298)
    sw $v0, %lo(D_801D7298)($at)
    lui $at, %hi(D_801D7294)
    sw $v0, %lo(D_801D7294)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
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
    lui $s0, %hi(D_801D7186)
    addiu $s0, $s0, %lo(D_801D7186)
    addiu $s1, $s0, -0xA
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(electric_blast_packet_pointer)
    lw $a3, %lo(electric_blast_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(electric_blast_dome_model_1)
    addiu $v0, $v0, %lo(electric_blast_dome_model_1)
    sw $v0, -0xA($s0)
    lui $v0, %hi(electric_blast_dome_brightness)
    lw $v0, %lo(electric_blast_dome_brightness)($v0)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 4
    jal DrawEffectModel
     sh $v0, 0x0($s0)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(electric_blast_dome_model_2)
    addiu $v0, $v0, %lo(electric_blast_dome_model_2)
    lui $at, %hi(electric_blast_packet_pointer)
    sw $a3, %lo(electric_blast_packet_pointer)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $s2, 0x4
    lhu $v1, 0x2($s2)
    addu $a2, $zero, $zero
    lui $at, %hi(electric_blast_packet_pointer)
    sw $v0, %lo(electric_blast_packet_pointer)($at)
    sll $v1, $v1, 16
    sra $a1, $v1, 16
    srl $v1, $v1, 31
    addu $v1, $a1, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $a1, $a1, $v1
    sll $a1, $a1, 16
    sra $a1, $a1, 6
    addiu $a1, $a1, 0x1000
    sll $a1, $a1, 16
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    lui $a0, %hi(electric_blast_dome_light_request)
    addiu $a0, $a0, %lo(electric_blast_dome_light_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(electric_blast_packet_pointer)
    lw $a3, %lo(electric_blast_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(electric_blast_packet_pointer)
    sw $v0, %lo(electric_blast_packet_pointer)($at)
    bne $v1, $zero, .L801B092C
     ori $v1, $zero, 0x1C
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B092C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B092C:
    lw $ra, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_tbreath 801B0948 DrawElectricBlastLightning
# WHAT IT DOES: Draws one stroke of lightning that strikes the stage.
# HOW: One of two animated sprites that face the camera. A list gives the picture for each of its 28 frames, so that the last ones come twice.
# Entry: nothing; the running drawing task holds the place and, in stepC, which sprite. Exit: the packet pointer moves on.
.section .text.DrawElectricBlastLightning, "ax", @progbits
.globl DrawElectricBlastLightning
DrawElectricBlastLightning:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2000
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
    lui $v1, %hi(D_801D71A0)
    addiu $v1, $v1, %lo(D_801D71A0)
    addiu $a0, $v1, -0x8
    lh $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v0, 1
    lui $at, %hi(electric_blast_lightning_pictures)
    addiu $at, $at, %lo(electric_blast_lightning_pictures)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x16($s0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(electric_blast_lightning_animations)
    addiu $at, $at, %lo(electric_blast_lightning_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0A18
     ori $v1, $zero, 0x1C
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0A18
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0A18:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tbreath 801B0A2C DrawElectricBlastBall
# WHAT IT DOES: Draws the ball of lightning and lets bolts shoot out of it.
# HOW: A shell and one of eight models that change from frame to frame grow around a sprite. For 12 frames one bolt starts in each, in a direction
#      from a list with a small random part. The point the camera looks at shakes up and down. The light goes down from frame 15 on; the ball ends at
#      30.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; drawing tasks more; the camera's target is changed.
.section .text.DrawElectricBlastBall, "ax", @progbits
.globl DrawElectricBlastBall
DrawElectricBlastBall:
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
    lui $a1, %hi(electric_blast_ball_scale)
    addiu $a1, $a1, %lo(electric_blast_ball_scale)
    sll $v0, $v0, 10
    lui $at, %hi(D_801D72A8)
    sw $v0, %lo(D_801D72A8)($at)
    lui $at, %hi(D_801D72A4)
    sw $v0, %lo(D_801D72A4)($at)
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
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $s0, %hi(electric_blast_ball_request)
    addiu $s0, $s0, %lo(electric_blast_ball_request)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $v0, %hi(electric_blast_ball_shell_model)
    addiu $v0, $v0, %lo(electric_blast_ball_shell_model)
    sw $v0, 0x0($s0)
    ori $v0, $zero, 0xA8
    lui $at, %hi(D_801D71E8)
    sw $v0, %lo(D_801D71E8)($at)
    ori $v0, $zero, 0x1000
    lui $a3, %hi(electric_blast_packet_pointer)
    lw $a3, %lo(electric_blast_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(electric_blast_ball_brightness)
    lh $v1, %lo(electric_blast_ball_brightness)($v1)
    nop
    sll $v1, $v1, 7
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D71EE)
    sh $v0, %lo(D_801D71EE)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    addu $a3, $v0, $zero
    lui $at, %hi(electric_blast_packet_pointer)
    sw $a3, %lo(electric_blast_packet_pointer)($at)
    bgez $v1, .L801B0B64
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x7
.L801B0B64:
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    lui $at, %hi(electric_blast_ball_models)
    addiu $at, $at, %lo(electric_blast_ball_models)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $v0, $zero, 0x28
    lui $at, %hi(D_801D71E8)
    sw $v0, %lo(D_801D71E8)($at)
    lui $v0, %hi(electric_blast_ball_brightness)
    lh $v0, %lo(electric_blast_ball_brightness)($v0)
    nop
    sll $v0, $v0, 3
    sw $v1, 0x0($a0)
    lui $at, %hi(D_801D71EE)
    sh $v0, %lo(D_801D71EE)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $s1, 0x4
    ori $a1, $zero, 0x2000
    lui $at, %hi(electric_blast_packet_pointer)
    sw $v0, %lo(electric_blast_packet_pointer)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801D7218)
    addiu $v1, $v1, %lo(D_801D7218)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $a3, %hi(electric_blast_packet_pointer)
    lw $a3, %lo(electric_blast_packet_pointer)($a3)
    lui $v0, %hi(electric_blast_ball_brightness)
    lh $v0, %lo(electric_blast_ball_brightness)($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v0, 3
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D721A)
    sb $v0, %lo(D_801D721A)($at)
    lui $at, %hi(D_801D7219)
    sb $v0, %lo(D_801D7219)($at)
    jal DrawEffectSpriteFrame
     sb $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(electric_blast_packet_pointer)
    sw $v0, %lo(electric_blast_packet_pointer)($at)
    bne $v1, $zero, .L801B0DBC
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xC
    beq $v0, $zero, .L801B0D2C
     nop
    lui $a0, %hi(DrawElectricBlastBolt)
    addiu $a0, $a0, %lo(DrawElectricBlastBolt)
    jal StartDrawTask
     nop
    sll $s0, $v0, 5
    lui $v0, %hi(drawTasks)
    addiu $v0, $v0, %lo(drawTasks)
    lhu $v1, 0x4($s1)
    addu $s0, $s0, $v0
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    sh $zero, 0xE($s0)
    sh $zero, 0xC($s0)
    jal func_80042BE0
     sh $v0, 0x8($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    lh $v1, 0x2($s1)
    nop
    sll $v1, $v1, 1
    lui $at, %hi(electric_blast_bolt_turns)
    addiu $at, $at, %lo(electric_blast_bolt_turns)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    nop
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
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
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x64
    jal func_80042BE0
     sh $a1, 0x10($s0)
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x16($s0)
.L801B0D2C:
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
    bne $v0, $zero, .L801B0D98
     ori $v1, $zero, 0x1E
    lui $v0, %hi(electric_blast_ball_brightness)
    lhu $v0, %lo(electric_blast_ball_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(electric_blast_ball_brightness)
    sh $v0, %lo(electric_blast_ball_brightness)($at)
.L801B0D98:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0DBC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0DBC:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_tbreath 801B10E4 DrawElectricBlastGroundRing
# WHAT IT DOES: Draws two rings that spread, one at the height of the ball and one on the ground, and lets puffs and stones fly up under them.
# HOW: Both turn and get darker; the upper one is larger. Two puffs, three glows and in every second frame a stone start on a circle that grows with
#      them. The two puffs are one task by mistake: the second round only gives it another place. The task ends after 20 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; tasks more.
.section .text.DrawElectricBlastGroundRing, "ax", @progbits
.globl DrawElectricBlastGroundRing
DrawElectricBlastGroundRing:
    addiu $sp, $sp, -0x78
    sw $s4, 0x60($sp)
    lui $s4, %hi(electric_blast_ring_turn)
    addiu $s4, $s4, %lo(electric_blast_ring_turn)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addu $a0, $s4, $zero
    sw $fp, 0x70($sp)
    lui $fp, %hi(effect_tasks)
    addiu $fp, $fp, %lo(effect_tasks)
    sw $s2, 0x58($sp)
    addiu $s2, $sp, 0x30
    sw $ra, 0x74($sp)
    sw $s7, 0x6C($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s3, 0x5C($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sh $zero, 0x0($s4)
    sll $v0, $v0, 5
    addu $s7, $v0, $fp
    lhu $v0, 0x2($s7)
    lui $at, %hi(D_801D7288)
    sh $zero, %lo(D_801D7288)($at)
    sll $v0, $v0, 6
    lui $at, %hi(D_801D7286)
    sh $v0, %lo(D_801D7286)($at)
    jal RotMatrixYXZ
     addu $a1, $s2, $zero
    addu $a0, $s2, $zero
    lui $s3, %hi(electric_blast_ring_scale)
    addiu $s3, $s3, %lo(electric_blast_ring_scale)
    lh $v1, 0x2($s7)
    addu $a1, $s3, $zero
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_801D72C8)
    sw $v0, %lo(D_801D72C8)($at)
    lui $at, %hi(D_801D72C4)
    sw $v0, %lo(D_801D72C4)($at)
    jal ScaleMatrix
     sw $v0, 0x0($s3)
    lui $s6, %hi(battle_camera_matrix)
    addiu $s6, $s6, %lo(battle_camera_matrix)
    lh $v0, 0x4($s7)
    addu $a0, $s6, $zero
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s7)
    addu $a1, $s2, $zero
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s7)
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
    lui $s1, %hi(D_801D727E)
    addiu $s1, $s1, %lo(D_801D727E)
    addiu $s5, $s1, -0xA
    addu $a0, $s5, $zero
    ori $a2, $zero, 0xC
    lui $v0, %hi(electric_blast_upper_ring_model)
    addiu $v0, $v0, %lo(electric_blast_upper_ring_model)
    lui $a3, %hi(electric_blast_packet_pointer)
    lw $a3, %lo(electric_blast_packet_pointer)($a3)
    lh $v1, 0x2($s7)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $s0, $zero, 0x80
    sw $v0, -0xA($s1)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $v0, $s0, $v0
    jal DrawEffectModel
     sh $v0, 0x0($s1)
    addu $a0, $s4, $zero
    lui $at, %hi(electric_blast_packet_pointer)
    sw $v0, %lo(electric_blast_packet_pointer)($at)
    jal RotMatrix
     addu $a1, $s2, $zero
    addu $a0, $s2, $zero
    lh $v1, 0x2($s7)
    addu $a1, $s3, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_801D72C8)
    sw $v0, %lo(D_801D72C8)($at)
    lui $at, %hi(D_801D72C4)
    sw $v0, %lo(D_801D72C4)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    addu $a0, $s6, $zero
    lh $v0, 0x4($s7)
    addu $a1, $s2, $zero
    sw $zero, 0x48($sp)
    sw $v0, 0x44($sp)
    lh $v0, 0x8($s7)
    addiu $a2, $sp, 0x10
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $s5, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(electric_blast_packet_pointer)
    lw $a3, %lo(electric_blast_packet_pointer)($a3)
    lh $v1, 0x2($s7)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(electric_blast_ground_ring_model)
    addiu $v0, $v0, %lo(electric_blast_ground_ring_model)
    sw $v0, -0xA($s1)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $s0, $s0, $v0
    jal DrawEffectModel
     sh $s0, 0x0($s1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(electric_blast_packet_pointer)
    sw $v0, %lo(electric_blast_packet_pointer)($at)
    bne $v1, $zero, .L801B1590
     addu $s1, $zero, $zero
    lui $a0, %hi(DrawElectricBlastFragment)
    addiu $a0, $a0, %lo(DrawElectricBlastFragment)
    lh $v0, 0x2($s7)
    nop
    sll $s0, $v0, 4
    subu $s0, $s0, $v0
    jal StartEffectTask
     sll $s4, $s0, 4
    sll $v0, $v0, 5
    addu $s2, $v0, $fp
    sll $s0, $s0, 20
    sra $s3, $s0, 16
.L801B134C:
    jal func_80042BE0
     nop
    bgez $v0, .L801B1360
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B1360:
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
     sh $v0, 0x4($s2)
    mult $v0, $s3
    sh $zero, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0x8($s2)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    addiu $a1, $s1, 0x1
    addu $s1, $a1, $zero
    sra $a0, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    bne $a1, $zero, .L801B134C
     sh $v0, 0x16($s2)
    lhu $v0, 0x2($s7)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B14D0
     nop
    lui $a0, %hi(DrawElectricBlastStone)
    addiu $a0, $a0, %lo(DrawElectricBlastStone)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s2, $v0, $v1
    bgez $v0, .L801B1438
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B1438:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    sll $s1, $s4, 16
    sra $s1, $s1, 16
    mult $v0, $s1
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x4($s2)
    mult $v0, $s1
    sh $zero, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0x8($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B14A0
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B14A0:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x16($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B14C4
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B14C4:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x14($s2)
.L801B14D0:
    addu $s1, $zero, $zero
    sll $v0, $s4, 16
    sra $s3, $v0, 16
.L801B14DC:
    lui $a0, %hi(DrawElectricBlastDust)
    addiu $a0, $a0, %lo(DrawElectricBlastDust)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s2, $v0, $v1
    bgez $v0, .L801B150C
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B150C:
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
     sh $v0, 0x4($s2)
    mult $v0, $s3
    addiu $v1, $s1, 0x1
    addu $s1, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    bne $v1, $zero, .L801B14DC
     sh $v0, 0x8($s2)
    lhu $v0, 0x2($s7)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s7)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1590
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s7)
.L801B1590:
    lw $ra, 0x74($sp)
    lw $fp, 0x70($sp)
    lw $s7, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_tbreath 801B15C4 RunElectricBlast
# WHAT IT DOES: Runs Electric Blast frame by frame.
# HOW: In the first eight frames lightning strikes at a random place up to 3000 from the middle of the stage, each time with a dome. Frame 20 starts
#      the ball and the rings with a sound, frame 32 the blue glow. Frame 48 makes the stage light again, frame 60 tells the battle of the hits, and
#      the task ends at 70.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunElectricBlast, "ax", @progbits
.globl RunElectricBlast
RunElectricBlast:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x58
    sw $s3, 0x4C($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1820
     addu $s2, $v0, $s3
    lhu $v0, 0x2($s2)
    nop
    sltiu $v0, $v0, 0x8
    beq $v0, $zero, .L801B1704
     nop
    lui $a0, %hi(DrawElectricBlastLightning)
    addiu $a0, $a0, %lo(DrawElectricBlastLightning)
    jal StartDrawTask
     lui $s0, 0x576
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    ori $s0, $s0, 0x19F1
    mult $v0, $s0
    sra $v1, $v0, 31
    sh $zero, 0x6($s1)
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xBB8
    jal func_80042BE0
     sh $v0, 0x4($s1)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xBB8
    jal func_80042BE0
     sh $v0, 0x8($s1)
    lui $a0, %hi(DrawElectricBlastDome)
    addiu $a0, $a0, %lo(DrawElectricBlastDome)
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x16($s1)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $v0, $v0, $s3
    sh $zero, 0x6($v0)
    sh $v1, 0x4($v0)
    lhu $v1, 0x8($s1)
    nop
    sh $v1, 0x8($v0)
.L801B1704:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B1770
     ori $v0, $zero, 0x20
    lui $a0, %hi(DrawElectricBlastBall)
    addiu $a0, $a0, %lo(DrawElectricBlastBall)
    jal StartEffectTask
     addiu $s0, $zero, -0x4B0
    sll $v0, $v0, 5
    addu $s1, $v0, $s3
    lui $a0, %hi(DrawElectricBlastGroundRing)
    addiu $a0, $a0, %lo(DrawElectricBlastGroundRing)
    sh $zero, 0x4($s1)
    sh $s0, 0x6($s1)
    jal StartEffectTask
     sh $zero, 0x8($s1)
    sll $v0, $v0, 5
    addu $s1, $v0, $s3
    ori $a0, $zero, 0x164
    addiu $a1, $zero, -0x1
    ori $a2, $zero, 0x40
    sh $zero, 0x4($s1)
    sh $s0, 0x6($s1)
    jal PlayBattleSoundAtActor
     sh $zero, 0x8($s1)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x20
.L801B1770:
    bne $v1, $v0, .L801B1788
     nop
    lui $a0, %hi(RunElectricBlastBlue)
    addiu $a0, $a0, %lo(RunElectricBlastBlue)
    jal StartEffectTask
     nop
.L801B1788:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x30
    bne $v1, $v0, .L801B17AC
     ori $v0, $zero, 0x3C
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x3C
.L801B17AC:
    bne $v1, $v0, .L801B17FC
     nop
    addu $s0, $zero, $zero
.L801B17B8:
    lui $v1, %hi(electric_blast_targets)
    lh $v1, %lo(electric_blast_targets)($v1)
    sll $v0, $s0, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B17E4
     addiu $v0, $s0, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s0, 0x1
.L801B17E4:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B17B8
     nop
.L801B17FC:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x46
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1820
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1820:
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_tbreath 801B1840 StartElectricBlastTask
# WHAT IT DOES: Starts Electric Blast.
# HOW: Starts the task that changes the packet buffers, loads the textures, keeps the targets and starts the one that runs the show. The stage goes
#      black. The attacker's and the targets' places are given to the task, but nothing uses them.
# Entry: the targets as bits, the attacker's number. Exit: the tasks run.
.section .text.StartElectricBlastTask, "ax", @progbits
.globl StartElectricBlastTask
StartElectricBlastTask:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(ElectricBlastPacketBufferTask)
    addiu $a0, $a0, %lo(ElectricBlastPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(electric_blast_textures)
    addiu $a0, $a0, %lo(electric_blast_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(RunElectricBlast)
    addiu $a0, $a0, %lo(RunElectricBlast)
    lui $at, %hi(electric_blast_targets)
    sh $s1, %lo(electric_blast_targets)($at)
    jal StartEffectTask
     nop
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
    lui $at, %hi(D_80151D14)
    addiu $at, $at, %lo(D_80151D14)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    jal GetTargetsCentre
     addiu $a1, $s0, 0xC
    ori $a0, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
    ori $a0, $zero, 0x173
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
