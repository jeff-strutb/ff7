# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_saikyo 801B008C DrawSonicBlastWave
# WHAT IT DOES: Draws one wave that flies out of the ball and moves it on.
# HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight, a sixteenth of a turn in each frame. It
#      gets darker from frame 4 on and ends after 12 frames.
# Entry: nothing; the running drawing task holds the place, the step and the picture in stepC. Exit: the packet pointer moves on.
.section .text.DrawSonicBlastWave, "ax", @progbits
.globl DrawSonicBlastWave
DrawSonicBlastWave:
    addiu $sp, $sp, -0x78
    addu $a1, $zero, $zero
    lui $v1, %hi(currentDrawTask)
    lh $v1, %lo(currentDrawTask)($v1)
    lui $v0, %hi(drawTasks)
    addiu $v0, $v0, %lo(drawTasks)
    sw $ra, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x2($s1)
    addiu $a2, $sp, 0x10
    sll $v0, $v0, 8
    sh $v0, 0x54($sp)
.L801B00D0:
    sll $v0, $a1, 16
    addiu $a0, $a1, 0x1
    addu $a1, $a0, $zero
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addu $v1, $a2, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x3
    sh $zero, 0x4($v1)
    sh $zero, 0x2($v1)
    bne $a0, $zero, .L801B00D0
     sh $zero, 0x0($v1)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x24
    jal RotTrans
     addiu $a2, $sp, 0x58
    addiu $a0, $sp, 0x50
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x1400
    sh $v0, 0x20($sp)
    sh $v0, 0x18($sp)
    jal RotMatrixYXZ
     sh $v0, 0x10($sp)
    addiu $a0, $sp, 0x10
    jal MulMatrix
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B0190
     ori $v0, $zero, 0xC
    j .L801B0194
     subu $v0, $v0, $v1
.L801B0190:
    ori $v0, $zero, 0x8
.L801B0194:
    sll $v1, $v0, 4
    lui $a0, %hi(sonic_blast_wave_request)
    addiu $a0, $a0, %lo(sonic_blast_wave_request)
    ori $a2, $zero, 0xC
    lh $v0, 0x16($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(sonic_blast_wave_animations)
    addiu $at, $at, %lo(sonic_blast_wave_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D600E)
    sb $v1, %lo(D_801D600E)($at)
    lui $at, %hi(D_801D600D)
    sb $v1, %lo(D_801D600D)($at)
    lui $at, %hi(D_801D600C)
    sb $v1, %lo(D_801D600C)($at)
    jal DrawEffectSpriteFrame
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B025C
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
    ori $v1, $zero, 0xC
    bne $v0, $v1, .L801B025C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B025C:
    lw $ra, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_saikyo 801B0274 RunSonicBlastOrangeScreen
# WHAT IT DOES: Lights the whole screen up in orange and takes the light away again.
# HOW: The light grows by 15 a frame for 16 frames, stays for one and goes back by as much. The task ends after 32 frames.
# Entry: nothing. Exit: the packet pointer moves on.
.section .text.RunSonicBlastOrangeScreen, "ax", @progbits
.globl RunSonicBlastOrangeScreen
RunSonicBlastOrangeScreen:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a1, %hi(sonic_blast_screen_light)
    lhu $a1, %lo(sonic_blast_screen_light)($a1)
    addu $a2, $zero, $zero
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    sll $a1, $a1, 16
    sra $a0, $a1, 16
    jal AddScreenColour
     sra $a1, $a1, 18
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0348
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B02F8
     nop
    lui $v0, %hi(sonic_blast_screen_light)
    lhu $v0, %lo(sonic_blast_screen_light)($v0)
    nop
    addiu $v0, $v0, 0xF
    lui $at, %hi(sonic_blast_screen_light)
    sh $v0, %lo(sonic_blast_screen_light)($at)
.L801B02F8:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x11
    bne $v0, $zero, .L801B0324
     ori $v1, $zero, 0x20
    lui $v0, %hi(sonic_blast_screen_light)
    lhu $v0, %lo(sonic_blast_screen_light)($v0)
    nop
    addiu $v0, $v0, -0xF
    lui $at, %hi(sonic_blast_screen_light)
    sh $v0, %lo(sonic_blast_screen_light)($at)
.L801B0324:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0348
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0348:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_saikyo 801B035C DrawSonicBlastBall
# WHAT IT DOES: Draws the ball of light and lets waves fly out of it.
# HOW: A shell and one of eight models that change from frame to frame grow around a sprite. For 12 frames 4 waves start in directions taken by
#      chance. The point the camera looks at shakes up and down. The light goes down from frame 15 on; the ball ends at 30.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; drawing tasks more; the camera's target is changed.
.section .text.DrawSonicBlastBall, "ax", @progbits
.globl DrawSonicBlastBall
DrawSonicBlastBall:
    addiu $sp, $sp, -0x78
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sh $zero, 0x54($sp)
    sh $zero, 0x50($sp)
    sh $zero, 0x52($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    addiu $a0, $sp, 0x10
    lh $v0, 0x2($s1)
    lui $a1, %hi(sonic_blast_ball_scale)
    addiu $a1, $a1, %lo(sonic_blast_ball_scale)
    sll $v0, $v0, 10
    lui $at, %hi(D_801D60CC)
    sw $v0, %lo(D_801D60CC)($at)
    lui $at, %hi(D_801D60C8)
    sw $v0, %lo(D_801D60C8)($at)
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
    lui $s0, %hi(sonic_blast_ball_request)
    addiu $s0, $s0, %lo(sonic_blast_ball_request)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $v0, %hi(sonic_blast_ball_shell_model)
    addiu $v0, $v0, %lo(sonic_blast_ball_shell_model)
    sw $v0, 0x0($s0)
    ori $v0, $zero, 0xA8
    lui $at, %hi(D_801D6038)
    sw $v0, %lo(D_801D6038)($at)
    ori $v0, $zero, 0x1000
    lui $a3, %hi(sonic_blast_packets)
    lw $a3, %lo(sonic_blast_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(sonic_blast_ball_light)
    lh $v1, %lo(sonic_blast_ball_light)($v1)
    nop
    sll $v1, $v1, 7
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D603E)
    sh $v0, %lo(D_801D603E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    addu $a3, $v0, $zero
    lui $at, %hi(sonic_blast_packets)
    sw $a3, %lo(sonic_blast_packets)($at)
    bgez $v1, .L801B0498
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x7
.L801B0498:
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    lui $at, %hi(sonic_blast_ball_models)
    addiu $at, $at, %lo(sonic_blast_ball_models)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $v0, $zero, 0x28
    lui $at, %hi(D_801D6038)
    sw $v0, %lo(D_801D6038)($at)
    lui $v0, %hi(sonic_blast_ball_light)
    lh $v0, %lo(sonic_blast_ball_light)($v0)
    nop
    sll $v0, $v0, 3
    sw $v1, 0x0($a0)
    lui $at, %hi(D_801D603E)
    sh $v0, %lo(D_801D603E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $s1, 0x4
    ori $a1, $zero, 0x2000
    lui $at, %hi(sonic_blast_packets)
    sw $v0, %lo(sonic_blast_packets)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801D6068)
    addiu $v1, $v1, %lo(D_801D6068)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $a3, %hi(sonic_blast_packets)
    lw $a3, %lo(sonic_blast_packets)($a3)
    lui $v0, %hi(sonic_blast_ball_light)
    lh $v0, %lo(sonic_blast_ball_light)($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v0, 3
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D606A)
    sb $v0, %lo(D_801D606A)($at)
    lui $at, %hi(D_801D6069)
    sb $v0, %lo(D_801D6069)($at)
    jal DrawEffectSpriteFrame
     sb $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(sonic_blast_packets)
    sw $v0, %lo(sonic_blast_packets)($at)
    bne $v1, $zero, .L801B073C
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xC
    beq $v0, $zero, .L801B06AC
     nop
    addu $s2, $zero, $zero
.L801B058C:
    lui $a0, %hi(DrawSonicBlastWave)
    addiu $a0, $a0, %lo(DrawSonicBlastWave)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    lhu $a0, 0x4($s1)
    addu $s0, $v0, $v1
    sh $a0, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x8($s0)
    ori $v0, $zero, 0x190
    sh $v0, 0x5A($sp)
    sh $zero, 0x5C($sp)
    jal func_80042BE0
     sh $zero, 0x58($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B05F4
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B05F4:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x50($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0614
     addiu $a0, $sp, 0x50
    addiu $v0, $v1, 0xFFF
.L801B0614:
    addiu $a1, $sp, 0x10
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x54($sp)
    jal RotMatrixYXZ
     sh $zero, 0x52($sp)
    addiu $a0, $sp, 0x10
    sw $zero, 0x2C($sp)
    sw $zero, 0x28($sp)
    jal SetRotMatrix
     sw $zero, 0x24($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x58
    addiu $a1, $s0, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x60
    jal func_80042BE0
     nop
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    addiu $a1, $s2, 0x1
    addu $s2, $a1, $zero
    sra $a0, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x4
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    bne $a1, $zero, .L801B058C
     sh $v0, 0x16($s0)
.L801B06AC:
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
    bne $v0, $zero, .L801B0718
     ori $v1, $zero, 0x1E
    lui $v0, %hi(sonic_blast_ball_light)
    lhu $v0, %lo(sonic_blast_ball_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(sonic_blast_ball_light)
    sh $v0, %lo(sonic_blast_ball_light)($at)
.L801B0718:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B073C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B073C:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_saikyo 801B0810 DrawSonicBlastStone
# WHAT IT DOES: Draws one stone that flies up from the ground and moves it on.
# HOW: It goes 400 up and turns by a sixteenth in each frame, and gets darker. It ends after 15 frames.
# Entry: nothing; the running task holds the place, the turn in valueC and which model it is in stepC. Exit: the packet pointer moves on.
.section .text.DrawSonicBlastStone, "ax", @progbits
.globl DrawSonicBlastStone
DrawSonicBlastStone:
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
    lui $a1, %hi(sonic_blast_stone_scale)
    addiu $a1, $a1, %lo(sonic_blast_stone_scale)
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_801D60DC)
    sw $v0, %lo(D_801D60DC)($at)
    lui $at, %hi(D_801D60D8)
    sw $v0, %lo(D_801D60D8)($at)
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
    lui $t0, %hi(D_801D608A)
    addiu $t0, $t0, %lo(D_801D608A)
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
    lui $a3, %hi(sonic_blast_packets)
    lw $a3, %lo(sonic_blast_packets)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(sonic_blast_stone_models)
    addiu $at, $at, %lo(sonic_blast_stone_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(sonic_blast_packets)
    sw $v0, %lo(sonic_blast_packets)($at)
    bne $v1, $zero, .L801B0968
     nop
    lhu $v0, 0x6($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, -0x190
    sh $v0, 0x6($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x100
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0xF
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0968
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0968:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_saikyo 801B0A68 DrawSonicBlastGroundRing
# WHAT IT DOES: Draws two rings that spread, one at the height of the ball and one on the ground, and lets dust and stones fly up under them.
# HOW: Both turn and get darker; the upper one is larger. Two clouds, three pieces of dust and in every second frame a stone start on a circle that
#      grows with them. The two clouds are one task by mistake: the second round only gives it another place. The task ends after 20 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; tasks more.
.section .text.DrawSonicBlastGroundRing, "ax", @progbits
.globl DrawSonicBlastGroundRing
DrawSonicBlastGroundRing:
    addiu $sp, $sp, -0x78
    sw $s4, 0x60($sp)
    lui $s4, %hi(sonic_blast_ring_turn)
    addiu $s4, $s4, %lo(sonic_blast_ring_turn)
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
    lui $at, %hi(D_801D60C0)
    sh $zero, %lo(D_801D60C0)($at)
    sll $v0, $v0, 6
    lui $at, %hi(D_801D60BE)
    sh $v0, %lo(D_801D60BE)($at)
    jal RotMatrixYXZ
     addu $a1, $s2, $zero
    addu $a0, $s2, $zero
    lui $s3, %hi(sonic_blast_ring_scale)
    addiu $s3, $s3, %lo(sonic_blast_ring_scale)
    lh $v1, 0x2($s7)
    addu $a1, $s3, $zero
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_801D60EC)
    sw $v0, %lo(D_801D60EC)($at)
    lui $at, %hi(D_801D60E8)
    sw $v0, %lo(D_801D60E8)($at)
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
    lui $s1, %hi(D_801D60B6)
    addiu $s1, $s1, %lo(D_801D60B6)
    addiu $s5, $s1, -0xA
    addu $a0, $s5, $zero
    ori $a2, $zero, 0xC
    lui $v0, %hi(sonic_blast_upper_ring_model)
    addiu $v0, $v0, %lo(sonic_blast_upper_ring_model)
    lui $a3, %hi(sonic_blast_packets)
    lw $a3, %lo(sonic_blast_packets)($a3)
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
    lui $at, %hi(sonic_blast_packets)
    sw $v0, %lo(sonic_blast_packets)($at)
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
    lui $at, %hi(D_801D60EC)
    sw $v0, %lo(D_801D60EC)($at)
    lui $at, %hi(D_801D60E8)
    sw $v0, %lo(D_801D60E8)($at)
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
    lui $a3, %hi(sonic_blast_packets)
    lw $a3, %lo(sonic_blast_packets)($a3)
    lh $v1, 0x2($s7)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(sonic_blast_ground_ring_model)
    addiu $v0, $v0, %lo(sonic_blast_ground_ring_model)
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
    lui $at, %hi(sonic_blast_packets)
    sw $v0, %lo(sonic_blast_packets)($at)
    bne $v1, $zero, .L801B0F08
     addu $s1, $zero, $zero
    lui $a0, %hi(DrawSonicBlastFragment)
    addiu $a0, $a0, %lo(DrawSonicBlastFragment)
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
.L801B0CD0:
    jal func_80042BE0
     nop
    bgez $v0, .L801B0CE4
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0CE4:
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
    addu $v1, $v0, $zero
    bgez $v1, .L801B0D44
     sra $v0, $v0, 4
    addiu $v0, $v1, 0xF
    sra $v0, $v0, 4
.L801B0D44:
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    sh $v0, 0x16($s2)
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0CD0
     nop
    lhu $v0, 0x2($s7)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B0E48
     nop
    lui $a0, %hi(DrawSonicBlastStone)
    addiu $a0, $a0, %lo(DrawSonicBlastStone)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s2, $v0, $v1
    bgez $v0, .L801B0DB0
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0DB0:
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
    bgez $v1, .L801B0E18
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B0E18:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x16($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0E3C
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0E3C:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x14($s2)
.L801B0E48:
    addu $s1, $zero, $zero
    sll $v0, $s4, 16
    sra $s3, $v0, 16
.L801B0E54:
    lui $a0, %hi(DrawSonicBlastDust)
    addiu $a0, $a0, %lo(DrawSonicBlastDust)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s2, $v0, $v1
    bgez $v0, .L801B0E84
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0E84:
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
    bne $v1, $zero, .L801B0E54
     sh $v0, 0x8($s2)
    lhu $v0, 0x2($s7)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s7)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0F08
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s7)
.L801B0F08:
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

# @routine m_saikyo 801B0F3C RunSonicBlast
# WHAT IT DOES: Runs Sonic Blast frame by frame.
# HOW: Frame 0 starts the ball and the rings over the middle of the stage, with a sound. Frame 12 lights the screen up, frame 28 makes the stage
#      light again, frame 40 tells the battle of the hits, and the task ends at 50.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunSonicBlast, "ax", @progbits
.globl RunSonicBlast
RunSonicBlast:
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
    bne $v1, $zero, .L801B108C
     addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0FD8
     nop
    lui $a0, %hi(DrawSonicBlastBall)
    addiu $a0, $a0, %lo(DrawSonicBlastBall)
    jal StartEffectTask
     addiu $s0, $zero, -0x4B0
    sll $v0, $v0, 5
    addu $v0, $v0, $s2
    lui $a0, %hi(DrawSonicBlastGroundRing)
    addiu $a0, $a0, %lo(DrawSonicBlastGroundRing)
    sh $zero, 0x4($v0)
    sh $s0, 0x6($v0)
    jal StartEffectTask
     sh $zero, 0x8($v0)
    sll $v0, $v0, 5
    addu $v0, $v0, $s2
    ori $a0, $zero, 0x164
    addiu $a1, $zero, -0x1
    ori $a2, $zero, 0x40
    sh $zero, 0x4($v0)
    sh $s0, 0x6($v0)
    jal PlayBattleSoundAtActor
     sh $zero, 0x8($v0)
.L801B0FD8:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L801B1000
     ori $v0, $zero, 0x1C
    lui $a0, %hi(RunSonicBlastOrangeScreen)
    addiu $a0, $a0, %lo(RunSonicBlastOrangeScreen)
    jal StartEffectTask
     nop
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x1C
.L801B1000:
    bne $v1, $v0, .L801B1010
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
.L801B1010:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B1068
     nop
    addu $s0, $zero, $zero
.L801B1024:
    lui $v1, %hi(sonic_blast_targets)
    lh $v1, %lo(sonic_blast_targets)($v1)
    sll $v0, $s0, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B1050
     addiu $v0, $s0, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s0, 0x1
.L801B1050:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B1024
     nop
.L801B1068:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x32
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B108C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B108C:
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_saikyo 801B10A8 StartSonicBlastTask
# WHAT IT DOES: Starts Sonic Blast.
# HOW: Starts the task that changes the packet buffers, loads the textures, keeps the targets and starts the one that runs the show. The stage goes
#      black. The attacker's and the targets' places are given to the task, but nothing uses them.
# Entry: the targets as bits, the attacker's number. Exit: the tasks run.
.section .text.StartSonicBlastTask, "ax", @progbits
.globl StartSonicBlastTask
StartSonicBlastTask:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(SonicBlastPacketBufferTask)
    addiu $a0, $a0, %lo(SonicBlastPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(sonic_blast_textures)
    addiu $a0, $a0, %lo(sonic_blast_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(RunSonicBlast)
    addiu $a0, $a0, %lo(RunSonicBlast)
    lui $at, %hi(sonic_blast_targets)
    sh $s1, %lo(sonic_blast_targets)($at)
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
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
