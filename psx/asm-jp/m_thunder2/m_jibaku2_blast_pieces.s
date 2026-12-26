# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_thunder2 801B01A4 DrawGroundLightningSmoke
# WHAT IT DOES: Draws one cloud of smoke.
# HOW: It grows and gets darker all the time. After its eighth picture it keeps the last one until frame 24.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawGroundLightningSmoke, "ax", @progbits
.globl DrawGroundLightningSmoke
DrawGroundLightningSmoke:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    nop
    sll $v1, $v0, 16
    sra $s0, $v1, 16
    slti $v0, $s0, 0x8
    bne $v0, $zero, .L801B01EC
     addiu $a0, $s1, 0x4
    ori $s0, $zero, 0x7
.L801B01EC:
    sra $v0, $v1, 16
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 6
    addiu $a1, $a1, 0x2000
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v0, %hi(D_801D2198)
    addiu $v0, $v0, %lo(D_801D2198)
    addiu $a0, $v0, -0x8
    ori $a2, $zero, 0xC
    ori $v1, $zero, 0x60
    sh $s0, 0x0($v0)
    lh $v0, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ground_lightning_packet_pointer)
    lw $a3, %lo(ground_lightning_packet_pointer)($a3)
    sll $v0, $v0, 2
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D2196)
    sb $v1, %lo(D_801D2196)($at)
    lui $at, %hi(D_801D2195)
    sb $v1, %lo(D_801D2195)($at)
    lui $at, %hi(D_801D2194)
    sb $v1, %lo(D_801D2194)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ground_lightning_packet_pointer)
    sw $v0, %lo(ground_lightning_packet_pointer)($at)
    bne $v1, $zero, .L801B02A0
     ori $v1, $zero, 0x18
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B02A0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B02A0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_thunder2 801B04E8 DrawGroundLightningSpark
# WHAT IT DOES: Draws one streak of light that flies from the middle.
# HOW: A sprite with a turn of its own in space. It gets darker in each of its eight frames.
# Entry: nothing; the running drawing task holds place and step, and its turn in valueC and stepC. Exit: the packet pointer moves on.
.section .text.DrawGroundLightningSpark, "ax", @progbits
.globl DrawGroundLightningSpark
DrawGroundLightningSpark:
    addiu $sp, $sp, -0x70
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
.L801B051C:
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
    bne $v1, $zero, .L801B051C
     sh $zero, 0x20($v0)
    lhu $v0, 0x14($s2)
    lui $s1, %hi(battle_camera_matrix)
    addiu $s1, $s1, %lo(battle_camera_matrix)
    sh $zero, 0x50($sp)
    addiu $v0, $v0, 0x400
    sh $v0, 0x54($sp)
    lhu $v0, 0x16($s2)
    addu $a0, $s1, $zero
    jal SetRotMatrix
     sh $v0, 0x52($sp)
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addiu $a0, $s2, 0x4
    addiu $a1, $sp, 0x44
    jal RotTrans
     addiu $a2, $sp, 0x58
    addiu $s0, $sp, 0x30
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    ori $v0, $zero, 0x6000
    sh $v0, 0x40($sp)
    sh $v0, 0x38($sp)
    jal MulMatrix
     sh $v0, 0x30($sp)
    addiu $a0, $sp, 0x50
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    addu $a0, $s0, $zero
    jal MulMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, %hi(D_801D21AC)
    addiu $t0, $t0, %lo(D_801D21AC)
    addiu $a0, $t0, -0x4
    ori $a2, $zero, 0xC
    addiu $v1, $zero, -0x80
    lh $v0, 0x2($s2)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 4
    subu $v1, $v1, $v0
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D21AE)
    sb $v1, %lo(D_801D21AE)($at)
    lui $at, %hi(D_801D21AD)
    sb $v1, %lo(D_801D21AD)($at)
    jal DrawEffectSpriteFrame
     sb $v1, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B068C
     nop
    lhu $v0, 0x4($s2)
    lhu $a0, 0xC($s2)
    lhu $v1, 0x6($s2)
    lhu $a1, 0xE($s2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s2)
    lhu $v1, 0x8($s2)
    lhu $a0, 0x10($s2)
    sh $v0, 0x4($s2)
    lhu $v0, 0x2($s2)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s2)
    ori $v1, $zero, 0x8
    bne $v0, $v1, .L801B068C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B068C:
    lw $ra, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_thunder2 801B09F4 DrawGroundLightningShockWave
# WHAT IT DOES: Draws one whirl at the ground.
# HOW: A model that turns round its upright axis, grows and gets darker for 30 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawGroundLightningShockWave, "ax", @progbits
.globl DrawGroundLightningShockWave
DrawGroundLightningShockWave:
    addiu $sp, $sp, -0x68
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x58($sp)
    addiu $s0, $sp, 0x38
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x2($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    sll $v0, $v0, 6
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    lh $v0, 0x2($s1)
    lui $a1, %hi(ground_lightning_shock_wave_scale)
    addiu $a1, $a1, %lo(ground_lightning_shock_wave_scale)
    sll $v0, $v0, 8
    addiu $v0, $v0, 0x3000
    lui $at, %hi(D_801D2204)
    sw $v0, %lo(D_801D2204)($at)
    sw $v0, 0x0($a1)
    lh $v0, 0x2($s1)
    nop
    sll $v0, $v0, 8
    addiu $v0, $v0, 0x2000
    lui $at, %hi(D_801D2200)
    sw $v0, %lo(D_801D2200)($at)
    jal ScaleMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x4C($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x18
    sw $v0, 0x50($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x54($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, %hi(D_801D21EA)
    addiu $t0, $t0, %lo(D_801D21EA)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    ori $v0, $zero, 0x80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x2($s1)
    lui $a3, %hi(ground_lightning_packet_pointer)
    lw $a3, %lo(ground_lightning_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ground_lightning_packet_pointer)
    sw $v0, %lo(ground_lightning_packet_pointer)($at)
    bne $v1, $zero, .L801B0B38
     ori $v1, $zero, 0x1E
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0B38
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0B38:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop
