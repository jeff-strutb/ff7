# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_cosmo 801B0094 FlashCosmoMemoryScreenTask
# WHAT IT DOES: Lights up the whole picture at the hit and lets the light die away.
# HOW: Adds a colour to the picture. Green and blue fade in 24 frames, red more slowly. The task ends after 60 frames.
# Entry: nothing; the running task counts the frames. Exit: the battle's packet pointer moves on.
.section .text.FlashCosmoMemoryScreenTask, "ax", @progbits
.globl FlashCosmoMemoryScreenTask
FlashCosmoMemoryScreenTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(cosmo_screen_red)
    lh $a0, %lo(cosmo_screen_red)($a0)
    lui $a1, %hi(cosmo_screen_green)
    lh $a1, %lo(cosmo_screen_green)($a1)
    lui $a2, %hi(cosmo_screen_blue)
    lh $a2, %lo(cosmo_screen_blue)($a2)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal AddScreenColour
     addu $s0, $v0, $v1
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0160
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x18
    beq $v0, $zero, .L801B0128
     nop
    lui $v0, %hi(cosmo_screen_green)
    lhu $v0, %lo(cosmo_screen_green)($v0)
    lui $v1, %hi(cosmo_screen_blue)
    lhu $v1, %lo(cosmo_screen_blue)($v1)
    addiu $v0, $v0, -0xA
    addiu $v1, $v1, -0xA
    lui $at, %hi(cosmo_screen_green)
    sh $v0, %lo(cosmo_screen_green)($at)
    lui $at, %hi(cosmo_screen_blue)
    sh $v1, %lo(cosmo_screen_blue)($at)
.L801B0128:
    lui $v0, %hi(cosmo_screen_red)
    lhu $v0, %lo(cosmo_screen_red)($v0)
    lhu $v1, 0x2($s0)
    addiu $v0, $v0, -0x4
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(cosmo_screen_red)
    sh $v0, %lo(cosmo_screen_red)($at)
    ori $v0, $zero, 0x3C
    bne $v1, $v0, .L801B0160
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0160:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_cosmo 801B0174 CosmoMemoryBurstDraw
# WHAT IT DOES: Draws one burst at the foot of the pillar of light.
# HOW: An animated sprite at four times its size that faces the camera, one picture for each frame. The task ends behind the last picture.
# Entry: nothing; the running drawing task holds the place. Exit: the battle's packet pointer moves on.
.section .text.CosmoMemoryBurstDraw, "ax", @progbits
.globl CosmoMemoryBurstDraw
CosmoMemoryBurstDraw:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x4000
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
    lui $v1, %hi(D_801DC8AC)
    addiu $v1, $v1, %lo(D_801DC8AC)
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
    bne $v1, $zero, .L801B021C
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(cosmo_burst_frames)
    lw $v1, %lo(cosmo_burst_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B021C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B021C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_cosmo 801B0230 CosmoMemoryGlintDraw
# WHAT IT DOES: Draws the glint where a ray has reached the ball of light.
# HOW: A sprite with one picture for the first frame and another for the rest. It gets darker and ends after 8 frames.
# Entry: nothing; the running drawing task holds the place. Exit: the battle's packet pointer moves on.
.section .text.CosmoMemoryGlintDraw, "ax", @progbits
.globl CosmoMemoryGlintDraw
CosmoMemoryGlintDraw:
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
    lui $v1, %hi(D_801DC8B8)
    addiu $v1, $v1, %lo(D_801DC8B8)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lh $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sltu $v0, $zero, $v0
    sh $v0, 0x0($v1)
    lh $v1, 0x2($s0)
    addiu $v0, $zero, -0x80
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    lui $at, %hi(D_801DC8B6)
    sb $v0, %lo(D_801DC8B6)($at)
    lui $at, %hi(D_801DC8B5)
    sb $v0, %lo(D_801DC8B5)($at)
    lui $at, %hi(D_801DC8B4)
    sb $v0, %lo(D_801DC8B4)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B02FC
     ori $v1, $zero, 0x8
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B02FC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B02FC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_cosmo 801B0310 DrawCosmoMemoryRockTask
# WHAT IT DOES: Draws one rock that flies up at the pillar of light and moves it on.
# HOW: One of four models; the first two are drawn at half their size, the others at twice. It rises and turns, and ends after 10 frames.
# Entry: nothing; the running task is the rock. Exit: the packet pointer moves on.
.section .text.DrawCosmoMemoryRockTask, "ax", @progbits
.globl DrawCosmoMemoryRockTask
DrawCosmoMemoryRockTask:
    addiu $sp, $sp, -0x78
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x16($s1)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B0350
     ori $v1, $zero, 0x2000
    ori $v1, $zero, 0x800
.L801B0350:
    addiu $a0, $sp, 0x60
    sw $v1, 0x58($sp)
    sw $v1, 0x54($sp)
    sw $v1, 0x50($sp)
    sh $zero, 0x62($sp)
    sh $zero, 0x60($sp)
    lhu $v0, 0x14($s1)
    addiu $a1, $sp, 0x10
    jal RotMatrix
     sh $v0, 0x64($sp)
    addiu $a0, $sp, 0x10
    jal ScaleMatrix
     addiu $a1, $sp, 0x50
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
    lui $a0, %hi(cosmo_rock_request)
    addiu $a0, $a0, %lo(cosmo_rock_request)
    ori $a2, $zero, 0xC
    lh $v0, 0x16($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(cosmo_packet_pointer)
    lw $a3, %lo(cosmo_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(cosmo_rock_models)
    addiu $at, $at, %lo(cosmo_rock_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(cosmo_packet_pointer)
    sw $v0, %lo(cosmo_packet_pointer)($at)
    bne $v1, $zero, .L801B0458
     nop
    lhu $v0, 0x6($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, -0x190
    sh $v0, 0x6($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x100
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0xA
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0458
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0458:
    lw $ra, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_cosmo 801B0470 DrawCosmoMemoryFlashTask
# WHAT IT DOES: Draws the flash when the ball of light goes off.
# HOW: A model that is turned towards the targets and gets larger with each frame while it fades to black. The task ends after 30 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawCosmoMemoryFlashTask, "ax", @progbits
.globl DrawCosmoMemoryFlashTask
DrawCosmoMemoryFlashTask:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(cosmo_flash_turn)
    addiu $a0, $a0, %lo(cosmo_flash_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s1, $v0, $v1
    lui $a0, %hi(cosmo_aim_matrix)
    addiu $a0, $a0, %lo(cosmo_aim_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s1)
    addiu $a1, $sp, 0x50
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    jal ScaleMatrix
     sw $v0, 0x50($sp)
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
    lui $v1, %hi(D_801DC8EE)
    addiu $v1, $v1, %lo(D_801DC8EE)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(cosmo_packet_pointer)
    lw $a3, %lo(cosmo_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 8
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(cosmo_packet_pointer)
    sw $v0, %lo(cosmo_packet_pointer)($at)
    bne $v1, $zero, .L801B05B4
     ori $v1, $zero, 0x1E
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B05B4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B05B4:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_cosmo 801B05CC DrawCosmoMemoryRingTask
# WHAT IT DOES: Draws one of the rings that run out over the ground from the pillar of light.
# HOW: A model that gets larger with each frame while it fades to black. The task ends after 30 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawCosmoMemoryRingTask, "ax", @progbits
.globl DrawCosmoMemoryRingTask
DrawCosmoMemoryRingTask:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(cosmo_ring_turn)
    addiu $a0, $a0, %lo(cosmo_ring_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s1, $v0, $v1
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s1)
    addiu $a1, $sp, 0x50
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    jal ScaleMatrix
     sw $v0, 0x50($sp)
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
    lui $v1, %hi(D_801DC906)
    addiu $v1, $v1, %lo(D_801DC906)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(cosmo_packet_pointer)
    lw $a3, %lo(cosmo_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 8
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(cosmo_packet_pointer)
    sw $v0, %lo(cosmo_packet_pointer)($at)
    bne $v1, $zero, .L801B06F4
     ori $v1, $zero, 0x1E
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B06F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B06F4:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_cosmo 801B070C DrawCosmoMemoryWaveTask
# WHAT IT DOES: Draws the wave that runs from the ball of light to the targets.
# HOW: Two models in one place, turned towards the targets: one stays, of the other eight follow each other. Both get narrower, and fade to black in
#      the last 8 of the 30 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawCosmoMemoryWaveTask, "ax", @progbits
.globl DrawCosmoMemoryWaveTask
DrawCosmoMemoryWaveTask:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(cosmo_wave_turn)
    addiu $a0, $a0, %lo(cosmo_wave_turn)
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
     addu $s1, $v0, $v1
    lui $a0, %hi(cosmo_aim_matrix)
    addiu $a0, $a0, %lo(cosmo_aim_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x50
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x4000
    sw $v0, 0x54($sp)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    ori $v0, $zero, 0x5000
    subu $v0, $v0, $v1
    sw $v0, 0x58($sp)
    jal ScaleMatrix
     sw $v0, 0x50($sp)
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
    lui $s0, %hi(D_801DC91A)
    addiu $s0, $s0, %lo(D_801DC91A)
    addiu $s2, $s0, -0xA
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $v0, %hi(cosmo_wave_still_model)
    addiu $v0, $v0, %lo(cosmo_wave_still_model)
    sw $v0, -0xA($s0)
    ori $v0, $zero, 0x1000
    lui $a3, %hi(cosmo_packet_pointer)
    lw $a3, %lo(cosmo_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(cosmo_wave_brightness)
    lh $v1, %lo(cosmo_wave_brightness)($v1)
    addiu $a1, $a1, 0x70
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($s0)
    lh $v1, 0x2($s1)
    addu $a3, $v0, $zero
    lui $at, %hi(cosmo_packet_pointer)
    sw $a3, %lo(cosmo_packet_pointer)($at)
    bgez $v1, .L801B0854
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x7
.L801B0854:
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $at, %hi(cosmo_wave_models)
    addiu $at, $at, %lo(cosmo_wave_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($s0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(cosmo_packet_pointer)
    sw $v0, %lo(cosmo_packet_pointer)($at)
    bne $v1, $zero, .L801B08FC
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x16
    bne $v0, $zero, .L801B08D8
     ori $v1, $zero, 0x1E
    lui $v0, %hi(cosmo_wave_brightness)
    lhu $v0, %lo(cosmo_wave_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(cosmo_wave_brightness)
    sh $v0, %lo(cosmo_wave_brightness)($at)
.L801B08D8:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B08FC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B08FC:
    lw $ra, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_cosmo 801B0918 DrawCosmoMemoryBlastTask
# WHAT IT DOES: Draws the pillar of light among the targets, throws up rocks and bursts round its foot and shakes the camera.
# HOW: Two models in one place that get wider and fade to black: one stays, of the other eight follow each other. In each frame one rock, up to frame
#      50, and four bursts start on the circle of its edge. The point the camera looks at goes up and down by turns. The task ends after 60 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; the camera's target.
.section .text.DrawCosmoMemoryBlastTask, "ax", @progbits
.globl DrawCosmoMemoryBlastTask
DrawCosmoMemoryBlastTask:
    addiu $sp, $sp, -0x80
    lui $a0, %hi(cosmo_pillar_turn)
    addiu $a0, $a0, %lo(cosmo_pillar_turn)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a1, $sp, 0x10
    sw $s2, 0x68($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x78($sp)
    sw $s5, 0x74($sp)
    sw $s4, 0x70($sp)
    sw $s3, 0x6C($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s3, $v0, $s2
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x50
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x7F00
    sw $v0, 0x54($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x1000
    sw $v0, 0x58($sp)
    jal ScaleMatrix
     sw $v0, 0x50($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s3)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s3)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s3)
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
    lh $v1, 0x2($s3)
    lui $s0, %hi(D_801DC952)
    addiu $s0, $s0, %lo(D_801DC952)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    sh $v0, 0x0($s0)
    lh $v1, 0x2($s3)
    addiu $s1, $s0, -0xA
    bgez $v1, .L801B0A18
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x7
.L801B0A18:
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    lui $a3, %hi(cosmo_packet_pointer)
    lw $a3, %lo(cosmo_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $at, %hi(cosmo_pillar_models)
    addiu $at, $at, %lo(cosmo_pillar_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($s0)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(cosmo_pillar_still_model)
    addiu $v0, $v0, %lo(cosmo_pillar_still_model)
    lui $at, %hi(cosmo_packet_pointer)
    sw $a3, %lo(cosmo_packet_pointer)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(cosmo_packet_pointer)
    sw $v0, %lo(cosmo_packet_pointer)($at)
    bne $v1, $zero, .L801B0CB4
     nop
    lh $v1, 0x2($s3)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    addiu $s1, $v0, 0x190
    slti $v1, $v1, 0x32
    beq $v1, $zero, .L801B0BA4
     addu $s5, $s1, $zero
    lui $a0, %hi(DrawCosmoMemoryRockTask)
    addiu $a0, $a0, %lo(DrawCosmoMemoryRockTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    jal func_80042DA8
     addu $s2, $v0, $s2
    bgez $v0, .L801B0AFC
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0AFC:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rsin
     addu $a0, $s0, $zero
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    mult $v0, $s1
    addu $a0, $s0, $zero
    lhu $v1, 0x4($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s2)
    mult $v0, $s1
    lhu $v1, 0x8($s3)
    sh $zero, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x8($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0B74
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B0B74:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x16($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0B98
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0B98:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x14($s2)
.L801B0BA4:
    addu $s4, $zero, $zero
    sll $v0, $s5, 16
    sra $s1, $v0, 16
.L801B0BB0:
    lui $a0, %hi(CosmoMemoryBurstDraw)
    addiu $a0, $a0, %lo(CosmoMemoryBurstDraw)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    jal func_80042DA8
     addu $s2, $v0, $v1
    bgez $v0, .L801B0BE0
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0BE0:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rsin
     addu $a0, $s0, $zero
    mult $v0, $s1
    addu $a0, $s0, $zero
    lhu $v1, 0x4($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s2)
    mult $v0, $s1
    addiu $v1, $s4, 0x1
    addu $s4, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lhu $a0, 0x8($s3)
    slti $v1, $v1, 0x4
    sh $zero, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    bne $v1, $zero, .L801B0BB0
     sh $a0, 0x8($s2)
    lui $a1, %hi(D_801031EA)
    addiu $a1, $a1, %lo(D_801031EA)
    lhu $a0, 0x0($a1)
    lhu $v0, 0x2($s3)
    addiu $a0, $a0, 0x40
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 9
    subu $a0, $a0, $v1
    sh $a0, 0x0($a1)
    lhu $v0, 0x2($s3)
    ori $v1, $zero, 0x3C
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0CB4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0CB4:
    lw $ra, 0x78($sp)
    lw $s5, 0x74($sp)
    lw $s4, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_cosmo 801B0CDC DrawCosmoMemoryRayTask
# WHAT IT DOES: Draws one ray that is drawn into the ball of light and moves it on.
# HOW: A model that points the way it flies. After 9 frames it ends and leaves a glint in its place.
# Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
.section .text.DrawCosmoMemoryRayTask, "ax", @progbits
.globl DrawCosmoMemoryRayTask
DrawCosmoMemoryRayTask:
    addiu $sp, $sp, -0x80
    sw $s0, 0x70($sp)
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x78($sp)
    sw $s1, 0x74($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    jal BuildDirectionMatrix
     addiu $a0, $s1, 0xC
    lui $a0, %hi(cosmo_ray_turn)
    addiu $a0, $a0, %lo(cosmo_ray_turn)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $a1, %hi(cosmo_ray_scale)
    addiu $a1, $a1, %lo(cosmo_ray_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x50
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
    lui $a0, %hi(cosmo_ray_request)
    addiu $a0, $a0, %lo(cosmo_ray_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(cosmo_packet_pointer)
    lw $a3, %lo(cosmo_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(cosmo_packet_pointer)
    sw $v0, %lo(cosmo_packet_pointer)($at)
    bne $v1, $zero, .L801B0E68
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x8($s1)
    lhu $a0, 0x10($s1)
    sh $v0, 0x4($s1)
    lhu $v0, 0x2($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s1)
    ori $v1, $zero, 0x9
    bne $v0, $v1, .L801B0E68
     nop
    lui $a0, %hi(CosmoMemoryGlintDraw)
    addiu $a0, $a0, %lo(CosmoMemoryGlintDraw)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    lhu $a0, 0x4($s1)
    addu $v0, $v0, $v1
    sh $a0, 0x4($v0)
    lhu $v1, 0x6($s1)
    nop
    sh $v1, 0x6($v0)
    lhu $v1, 0x8($s1)
    nop
    sh $v1, 0x8($v0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0E68:
    lw $ra, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_cosmo 801B0E80 DrawCosmoMemoryBallTask
# WHAT IT DOES: Draws the ball of light and sends the rays into it.
# HOW: Two models and a sprite with two pictures by turns, all at one size. It grows until frame 120 and shrinks quickly until frame 150, where it
#      ends. In each of the frames 20 to 109 one ray starts 4000 away, in a direction by chance, and gets there in 10 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; the ball's size.
.section .text.DrawCosmoMemoryBallTask, "ax", @progbits
.globl DrawCosmoMemoryBallTask
DrawCosmoMemoryBallTask:
    addiu $sp, $sp, -0x88
    lui $a0, %hi(cosmo_ball_turn)
    addiu $a0, $a0, %lo(cosmo_ball_turn)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(cosmo_ball_size)
    lh $v0, %lo(cosmo_ball_size)($v0)
    addiu $a1, $sp, 0x10
    sw $s2, 0x80($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x84($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $s2
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    jal RotMatrixYXZ
     sw $v0, 0x50($sp)
    addiu $a0, $sp, 0x10
    jal ScaleMatrix
     addiu $a1, $sp, 0x50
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
    lui $s0, %hi(cosmo_ball_request)
    addiu $s0, $s0, %lo(cosmo_ball_request)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(cosmo_packet_pointer)
    lw $a3, %lo(cosmo_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(cosmo_ball_model_1)
    addiu $v0, $v0, %lo(cosmo_ball_model_1)
    sw $v0, 0x0($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(cosmo_ball_model_2)
    addiu $v0, $v0, %lo(cosmo_ball_model_2)
    lui $at, %hi(cosmo_packet_pointer)
    sw $a3, %lo(cosmo_packet_pointer)($at)
    sw $v0, 0x0($a0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $s1, 0x4
    lui $a1, %hi(cosmo_ball_size)
    lh $a1, %lo(cosmo_ball_size)($a1)
    lui $at, %hi(cosmo_packet_pointer)
    sw $v0, %lo(cosmo_packet_pointer)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801DC9C0)
    addiu $t0, $t0, %lo(D_801DC9C0)
    addiu $a0, $t0, -0x8
    ori $a2, $zero, 0xC
    lui $a3, %hi(cosmo_packet_pointer)
    lw $a3, %lo(cosmo_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s1)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(cosmo_packet_pointer)
    sw $v0, %lo(cosmo_packet_pointer)($at)
    bne $v1, $zero, .L801B11D8
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x14
    sltiu $v0, $v0, 0x5A
    beq $v0, $zero, .L801B1178
     nop
    lui $a0, %hi(DrawCosmoMemoryRayTask)
    addiu $a0, $a0, %lo(DrawCosmoMemoryRayTask)
    jal StartEffectTask
     nop
    ori $v1, $zero, 0xFA0
    sll $v0, $v0, 5
    addu $s0, $v0, $s2
    sh $zero, 0x60($sp)
    sh $zero, 0x62($sp)
    jal func_80042DA8
     sh $v1, 0x64($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1068
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1068:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x68($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1088
     addiu $a0, $sp, 0x68
    addiu $v0, $v1, 0xFFF
.L801B1088:
    addiu $a1, $sp, 0x10
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x6A($sp)
    jal RotMatrixYXZ
     sh $zero, 0x6C($sp)
    addiu $a0, $sp, 0x10
    sw $zero, 0x2C($sp)
    sw $zero, 0x28($sp)
    jal SetRotMatrix
     sw $zero, 0x24($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x60
    addu $a1, $a0, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x70
    lhu $v0, 0x4($s1)
    lhu $v1, 0x60($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x62($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    lhu $v1, 0x64($sp)
    lui $a0, 0x6666
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lh $v1, 0x60($sp)
    ori $a0, $a0, 0x6667
    subu $v1, $zero, $v1
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lh $v1, 0x62($sp)
    nop
    subu $v1, $zero, $v1
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    lh $v1, 0x64($sp)
    nop
    subu $v1, $zero, $v1
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
.L801B1178:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x78
    beq $v0, $zero, .L801B119C
     nop
    lui $v0, %hi(cosmo_ball_size)
    lhu $v0, %lo(cosmo_ball_size)($v0)
    j .L801B11AC
     addiu $v0, $v0, 0x40
.L801B119C:
    lui $v0, %hi(cosmo_ball_size)
    lhu $v0, %lo(cosmo_ball_size)($v0)
    nop
    addiu $v0, $v0, -0x100
.L801B11AC:
    lui $at, %hi(cosmo_ball_size)
    sh $v0, %lo(cosmo_ball_size)($at)
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x96
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B11D8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B11D8:
    lw $ra, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_cosmo 801B11F4 DrawCosmoMemoryLightsTask
# WHAT IT DOES: Draws the lights that circle round the ball of light.
# HOW: Three circles of 16 lights, a third of a turn apart, that turn together. Each light is worked out in the circle and then turned and scaled
#      into its place. The circles get wider for 40 frames and narrower after it. The task ends after 120 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; the circles' size.
.section .text.DrawCosmoMemoryLightsTask, "ax", @progbits
.globl DrawCosmoMemoryLightsTask
DrawCosmoMemoryLightsTask:
    lui $v0, %hi(cosmo_lights_size)
    lh $v0, %lo(cosmo_lights_size)($v0)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    addiu $sp, $sp, -0x98
    sw $ra, 0x90($sp)
    sw $s5, 0x8C($sp)
    sw $s4, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sll $v1, $v1, 5
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    sw $v0, 0x50($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $v1, $v0
    lh $v0, 0x2($s1)
    addu $s4, $zero, $zero
    sll $v0, $v0, 23
    sra $s5, $v0, 16
.L801B1250:
    addu $s3, $zero, $zero
    sll $v0, $s4, 16
    sra $s2, $v0, 16
.L801B125C:
    sll $s0, $s3, 16
    sra $s0, $s0, 8
    addu $s0, $s0, $s5
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 9
    jal rsin
     sh $v0, 0x60($sp)
    addiu $a0, $sp, 0x68
    addiu $a1, $sp, 0x10
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 9
    sh $v0, 0x62($sp)
    sll $v0, $s2, 2
    addu $v0, $v0, $s2
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    sll $a2, $v0, 6
    sh $zero, 0x64($sp)
    lh $v1, 0x2($s1)
    addu $v0, $v0, $a2
    sh $v0, 0x6A($sp)
    sh $zero, 0x6C($sp)
    sll $v1, $v1, 6
    jal RotMatrix
     sh $v1, 0x68($sp)
    addiu $a0, $sp, 0x10
    jal ScaleMatrix
     addiu $a1, $sp, 0x50
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addiu $a0, $sp, 0x10
    jal SetRotMatrix
     sw $v0, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x60
    addu $a0, $s0, $zero
    addu $a1, $s0, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x70
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x1000
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(cosmo_light_request)
    addiu $a0, $a0, %lo(cosmo_light_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(cosmo_packet_pointer)
    lw $a3, %lo(cosmo_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    addiu $v1, $s3, 0x1
    addu $s3, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x10
    lui $at, %hi(cosmo_packet_pointer)
    sw $v0, %lo(cosmo_packet_pointer)($at)
    bne $v1, $zero, .L801B125C
     addiu $v0, $s4, 0x1
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B1250
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1418
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x28
    beq $v0, $zero, .L801B13DC
     nop
    lui $v0, %hi(cosmo_lights_size)
    lhu $v0, %lo(cosmo_lights_size)($v0)
    j .L801B13EC
     addiu $v0, $v0, 0x80
.L801B13DC:
    lui $v0, %hi(cosmo_lights_size)
    lhu $v0, %lo(cosmo_lights_size)($v0)
    nop
    addiu $v0, $v0, -0x48
.L801B13EC:
    lui $at, %hi(cosmo_lights_size)
    sh $v0, %lo(cosmo_lights_size)($at)
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x78
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1418
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1418:
    lw $ra, 0x90($sp)
    lw $s5, 0x8C($sp)
    lw $s4, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_cosmo 801B1440 DrawCosmoMemoryStarsTask
# WHAT IT DOES: Draws the three discs of stars that are drawn into the ball of light.
# HOW: One model three times along a slanting axis that turns slowly; each spins at a speed of its own, and the outer two are smaller. They come out
#      of black in 16 frames and shrink to nothing. The task ends after 120 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; the discs' brightness.
.section .text.DrawCosmoMemoryStarsTask, "ax", @progbits
.globl DrawCosmoMemoryStarsTask
DrawCosmoMemoryStarsTask:
    addiu $sp, $sp, -0xC0
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $s3, 0xAC($sp)
    addu $s3, $zero, $zero
    sw $s5, 0xB4($sp)
    addiu $s5, $sp, 0x90
    sw $s2, 0xA8($sp)
    addiu $s2, $sp, 0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0xB8($sp)
    sw $s4, 0xB0($sp)
    sw $s1, 0xA4($sp)
    sw $s0, 0xA0($sp)
    sll $v0, $v0, 5
    jal SetFarColor
     addu $s1, $v0, $v1
    addiu $s4, $sp, 0x70
    lui $v1, %hi(cosmo_stars_brightness)
    lh $v1, %lo(cosmo_stars_brightness)($v1)
    ori $v0, $zero, 0x1000
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    lui $at, %hi(D_801DC9EA)
    sh $v0, %lo(D_801DC9EA)($at)
.L801B14B4:
    sll $s0, $s3, 16
    sra $s0, $s0, 16
    addiu $v1, $s0, -0x1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lh $a0, 0x2($s1)
    ori $v1, $zero, 0x1000
    sh $zero, 0x80($sp)
    sh $zero, 0x82($sp)
    sh $v0, 0x84($sp)
    sh $zero, 0x94($sp)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    subu $v1, $v1, $v0
    sw $v1, 0x78($sp)
    sw $v1, 0x74($sp)
    sw $v1, 0x70($sp)
    lh $v0, 0x2($s1)
    addu $a1, $s2, $zero
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x400
    sh $v0, 0x92($sp)
    lh $v0, 0x2($s1)
    addu $a0, $s5, $zero
    sll $v0, $v0, 4
    jal RotMatrixYXZ
     sh $v0, 0x90($sp)
    addu $a0, $s2, $zero
    jal ScaleMatrix
     addu $a1, $s4, $zero
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s2, $zero
    jal SetRotMatrix
     sw $v0, 0x4C($sp)
    jal SetTransMatrix
     addu $a0, $s2, $zero
    addiu $a0, $sp, 0x80
    addu $a1, $a0, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x98
    sll $v0, $s0, 4
    lh $v1, 0x2($s1)
    addiu $v0, $v0, 0x30
    mult $v1, $v0
    addiu $a1, $sp, 0x10
    lui $v1, %hi(D_801DC9FE)
    addiu $v1, $v1, %lo(D_801DC9FE)
    addiu $a0, $v1, -0x2
    mflo $v0
    jal RotMatrix
     sh $v0, 0x0($v1)
    sh $zero, 0x94($sp)
    lh $v0, 0x2($s1)
    addu $a0, $s5, $zero
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x400
    sh $v0, 0x92($sp)
    lh $v0, 0x2($s1)
    addu $a1, $s2, $zero
    sll $v0, $v0, 4
    jal RotMatrixYXZ
     sh $v0, 0x90($sp)
    addu $a0, $s2, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $s2, $zero
    addu $a0, $s2, $zero
    lh $v1, 0x2($s1)
    addu $a1, $s4, $zero
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    ori $v1, $zero, 0x7F00
    subu $v1, $v1, $v0
    sw $v1, 0x78($sp)
    sw $v1, 0x74($sp)
    jal ScaleMatrix
     sw $v1, 0x70($sp)
    ori $v0, $zero, 0x1
    beq $s0, $v0, .L801B1638
     nop
    lui $a1, %hi(cosmo_stars_outer_scale)
    addiu $a1, $a1, %lo(cosmo_stars_outer_scale)
    jal ScaleMatrix
     addu $a0, $s2, $zero
.L801B1638:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s2, $zero
    addiu $s0, $sp, 0x50
    lh $v0, 0x80($sp)
    lh $v1, 0x82($sp)
    lh $a3, 0x84($sp)
    addu $a2, $s0, $zero
    sw $v0, 0x44($sp)
    sw $v1, 0x48($sp)
    jal CompMatrix
     sw $a3, 0x4C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(cosmo_stars_request)
    addiu $a0, $a0, %lo(cosmo_stars_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(cosmo_packet_pointer)
    lw $a3, %lo(cosmo_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $v1, $s3, 0x1
    addu $s3, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    lui $at, %hi(cosmo_packet_pointer)
    sw $v0, %lo(cosmo_packet_pointer)($at)
    bne $v1, $zero, .L801B14B4
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1724
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B1700
     ori $v1, $zero, 0x78
    lui $v0, %hi(cosmo_stars_brightness)
    lhu $v0, %lo(cosmo_stars_brightness)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(cosmo_stars_brightness)
    sh $v0, %lo(cosmo_stars_brightness)($at)
.L801B1700:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1724
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1724:
    lw $ra, 0xB8($sp)
    lw $s5, 0xB4($sp)
    lw $s4, 0xB0($sp)
    lw $s3, 0xAC($sp)
    lw $s2, 0xA8($sp)
    lw $s1, 0xA4($sp)
    lw $s0, 0xA0($sp)
    addiu $sp, $sp, 0xC0
    jr $ra
     nop

# @routine m_cosmo 801B174C DirectCosmoMemoryTask
# WHAT IT DOES: Runs Cosmo Memory: starts every part in its frame.
# HOW: Frame 20 the discs of stars and the ball of light, 50 the circling lights, 135 the flash, 140 the wave with its sound, 170 the light on the
#      whole picture and the pillar with two sounds, 170 to 195 a ring every five frames. The targets are hit in frame 230. In frame 250 the stage
#      gets its light back and the task ends. It stands still while the battle is paused.
# Entry: nothing; the running task holds the ball's place. Exit: the parts run as tasks.
.section .text.DirectCosmoMemoryTask, "ax", @progbits
.globl DirectCosmoMemoryTask
DirectCosmoMemoryTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x50
    sw $s1, 0x44($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1B38
     addu $s2, $v0, $s1
    lh $s0, 0x2($s2)
    ori $v0, $zero, 0x14
    bne $s0, $v0, .L801B1814
     nop
    lui $a0, %hi(DrawCosmoMemoryStarsTask)
    addiu $a0, $a0, %lo(DrawCosmoMemoryStarsTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $a1, $v0, $s1
    sh $v1, 0x4($a1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($a1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($a1)
    lh $v0, 0x2($s2)
    nop
    bne $v0, $s0, .L801B1814
     nop
    lui $a0, %hi(DrawCosmoMemoryBallTask)
    addiu $a0, $a0, %lo(DrawCosmoMemoryBallTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $a1, $v0, $s1
    sh $v1, 0x4($a1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($a1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($a1)
.L801B1814:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x32
    bne $v1, $v0, .L801B186C
     ori $v0, $zero, 0x87
    lui $a0, %hi(DrawCosmoMemoryLightsTask)
    addiu $a0, $a0, %lo(DrawCosmoMemoryLightsTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s2)
    addu $a1, $v0, $v1
    sh $a0, 0x4($a1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($a1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($a1)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x87
.L801B186C:
    bne $v1, $v0, .L801B18B4
     nop
    lui $a0, %hi(DrawCosmoMemoryFlashTask)
    addiu $a0, $a0, %lo(DrawCosmoMemoryFlashTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s2)
    addu $a1, $v0, $v1
    sh $a0, 0x4($a1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($a1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($a1)
.L801B18B4:
    lhu $a0, 0x2($s2)
    nop
    addiu $v0, $a0, -0xAA
    sltiu $v0, $v0, 0x1E
    beq $v0, $zero, .L801B1950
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
    bne $a0, $zero, .L801B1950
     nop
    lui $a0, %hi(DrawCosmoMemoryRingTask)
    addiu $a0, $a0, %lo(DrawCosmoMemoryRingTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(cosmo_targets_center)
    lhu $a0, %lo(cosmo_targets_center)($a0)
    addu $a1, $v0, $v1
    sh $a0, 0x4($a1)
    lui $v0, %hi(D_801DCA3E)
    lhu $v0, %lo(D_801DCA3E)($v0)
    nop
    sh $v0, 0x6($a1)
    lui $v0, %hi(D_801DCA40)
    lhu $v0, %lo(D_801DCA40)($v0)
    nop
    sh $v0, 0x8($a1)
.L801B1950:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x8C
    bne $v1, $v0, .L801B19D0
     nop
    lui $a0, %hi(DrawCosmoMemoryWaveTask)
    addiu $a0, $a0, %lo(DrawCosmoMemoryWaveTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s2)
    addu $a1, $v0, $v1
    sh $a0, 0x4($a1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($a1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($a1)
    ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal GetSoundPan
     addiu $a0, $a1, 0x4
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x182
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B19D0:
    lh $s0, 0x2($s2)
    ori $v0, $zero, 0xAA
    bne $s0, $v0, .L801B1AA8
     nop
    lui $a0, %hi(FlashCosmoMemoryScreenTask)
    addiu $a0, $a0, %lo(FlashCosmoMemoryScreenTask)
    jal StartEffectTask
     nop
    lh $v0, 0x2($s2)
    nop
    bne $v0, $s0, .L801B1AA8
     nop
    lui $a0, %hi(DrawCosmoMemoryBlastTask)
    addiu $a0, $a0, %lo(DrawCosmoMemoryBlastTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a1, $v0, $v1
    lui $a0, %hi(cosmo_targets_center)
    lhu $a0, %lo(cosmo_targets_center)($a0)
    addiu $s1, $a1, 0x4
    sh $a0, 0x4($a1)
    lui $v0, %hi(D_801DCA3E)
    lhu $v0, %lo(D_801DCA3E)($v0)
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    sh $v0, 0x6($a1)
    lui $v0, %hi(D_801DCA40)
    lhu $v0, %lo(D_801DCA40)($v0)
    addu $a0, $s1, $zero
    sh $v0, 0x8($a1)
    ori $v0, $zero, 0x28
    jal GetSoundPan
     sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x20D
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    addu $a0, $s1, $zero
    ori $v0, $zero, 0x29
    jal GetSoundPan
     sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x25A
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B1AA8:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xE6
    bne $v1, $v0, .L801B1B00
     nop
    addu $s0, $zero, $zero
.L801B1ABC:
    lui $v1, %hi(cosmo_targets)
    lh $v1, %lo(cosmo_targets)($v1)
    sll $v0, $s0, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B1AE8
     addiu $v0, $s0, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s0, 0x1
.L801B1AE8:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B1ABC
     nop
.L801B1B00:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0xFA
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1B38
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xC
    addiu $v0, $zero, -0x1
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
    sh $v0, 0x0($s2)
.L801B1B38:
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_cosmo 801B1B54 StartCosmoMemory
# WHAT IT DOES: Starts Cosmo Memory.
# HOW: Starts the task for the drawing buffers and the one that runs the effect, 1000 above the attacker. Works out the matrix that turns the flash
#      and the wave towards the targets. The stage goes dark, and two sounds begin.
# Entry: targets as bits, attacker. Exit: the targets, their middle and that matrix; the menu's text is hidden.
.section .text.StartCosmoMemory, "ax", @progbits
.globl StartCosmoMemory
StartCosmoMemory:
    addiu $sp, $sp, -0x30
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(CosmoMemoryPacketBufferTask)
    addiu $a0, $a0, %lo(CosmoMemoryPacketBufferTask)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    jal StartEffectTask
     sw $s2, 0x20($sp)
    addu $a0, $s0, $zero
    lui $s3, %hi(cosmo_targets_center)
    addiu $s3, $s3, %lo(cosmo_targets_center)
    lui $at, %hi(cosmo_targets)
    sh $a0, %lo(cosmo_targets)($at)
    jal GetTargetsCentre
     addu $a1, $s3, $zero
    lui $a0, %hi(DirectCosmoMemoryTask)
    addiu $a0, $a0, %lo(DirectCosmoMemoryTask)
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
    addiu $s2, $s0, 0x4
    lui $at, %hi(D_80151919)
    addiu $at, $at, %lo(D_80151919)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s2, $zero
    lhu $v0, 0x6($s0)
    lhu $v1, 0x4($s0)
    addiu $v0, $v0, -0x3E8
    sh $v0, 0x6($s0)
    lhu $v0, 0x0($s3)
    addiu $a0, $sp, 0x10
    sh $zero, 0x12($sp)
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lui $v0, %hi(D_801DCA40)
    lhu $v0, %lo(D_801DCA40)($v0)
    lhu $v1, 0x8($s0)
    lui $a1, %hi(cosmo_aim_matrix)
    addiu $a1, $a1, %lo(cosmo_aim_matrix)
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x14($sp)
    lui $a0, %hi(cosmo_textures)
    addiu $a0, $a0, %lo(cosmo_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    jal EffectTexturesLoad
     sh $s1, 0x1E($s0)
    ori $a0, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
    addu $a0, $s2, $zero
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    ori $v0, $zero, 0x28
    jal GetSoundPan
     sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x128
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    addu $a0, $s2, $zero
    ori $v0, $zero, 0x29
    jal GetSoundPan
     sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x1AA
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(cinematicEffectActive)
    sb $v0, %lo(cinematicEffectActive)($at)
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
