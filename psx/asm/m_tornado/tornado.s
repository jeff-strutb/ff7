# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tornado 801B0A1C DrawTornadoFunnel
# WHAT IT DOES: Draws the funnel of the tornado, two models one in the other.
# HOW: It opens in 15 frames and then gets wider and higher for 30 while its fade goes back. It turns by a 32nd of a turn in each frame.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawTornadoFunnel, "ax", @progbits
.globl DrawTornadoFunnel
DrawTornadoFunnel:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $a2, 0x2($s2)
    nop
    slti $v0, $a2, 0xF
    beq $v0, $zero, .L801B0AD8
     lui $s0, %hi(D_1F80001C)
    lui $a0, 0x8888
    ori $a0, $a0, 0x8889
    sll $a1, $a2, 7
    mult $a1, $a0
    sll $v1, $a2, 2
    addu $v1, $v1, $a2
    sll $v1, $v1, 2
    mfhi $v0
    addu $v1, $v1, $a2
    sll $v1, $v1, 8
    mult $v1, $a0
    ori $a0, $zero, 0x1500
    addu $v0, $v0, $a1
    sra $v0, $v0, 3
    sra $a1, $a1, 31
    subu $v0, $v0, $a1
    lui $at, %hi(D_1F800024)
    sw $a0, %lo(D_1F800024)($at)
    lui $at, %hi(D_801C2F0A)
    sh $v0, %lo(D_801C2F0A)($at)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    j .L801B0B78
     sw $v0, 0x0($s1)
.L801B0AD8:
    addiu $a2, $a2, -0xF
    bgez $a2, .L801B0AF4
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801C2F0A)
    sh $v0, %lo(D_801C2F0A)($at)
    j .L801B0B50
     ori $v0, $zero, 0x1500
.L801B0AF4:
    slti $v0, $a2, 0x1E
    beq $v0, $zero, .L801B0B6C
     lui $a1, 0x8888
    ori $a1, $a1, 0x8889
    sll $v1, $a2, 7
    subu $v1, $zero, $v1
    mult $v1, $a1
    mfhi $v0
    sll $a0, $a2, 12
    mult $a0, $a1
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x80
    lui $at, %hi(D_801C2F0A)
    sh $v0, %lo(D_801C2F0A)($at)
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 4
    sra $a0, $a0, 31
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x1500
.L801B0B50:
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    sw $v0, 0x0($s1)
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    j .L801B0B78
     nop
.L801B0B6C:
    addiu $v0, $zero, -0x1
    j .L801B0C70
     sh $v0, 0x0($s2)
.L801B0B78:
    lui $a0, %hi(tornado_funnel_turn)
    addiu $a0, $a0, %lo(tornado_funnel_turn)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    jal ScaleMatrix
     addu $a1, $s1, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x8($s2)
    addu $a1, $s0, $zero
    sw $zero, %lo(D_1F800018)($s0)
    sw $v0, %lo(D_1F800014)($s0)
    lh $v0, 0xC($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, %lo(D_1F80001C)($s0)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(tornado_funnel_request)
    addiu $s0, $s0, %lo(tornado_funnel_request)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(tornado_packet)
    lw $a3, %lo(tornado_packet)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(tornado_funnel_model)
    addiu $v0, $v0, %lo(tornado_funnel_model)
    sw $v0, 0x0($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(tornado_second_funnel_model)
    addiu $v0, $v0, %lo(tornado_second_funnel_model)
    lui $at, %hi(tornado_packet)
    sw $a3, %lo(tornado_packet)($at)
    sw $v0, 0x0($a0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(tornado_packet)
    sw $v0, %lo(tornado_packet)($at)
    bne $v1, $zero, .L801B0C70
     nop
    lui $v0, %hi(D_801C2F12)
    lhu $v0, %lo(D_801C2F12)($v0)
    nop
    addiu $v0, $v0, 0x80
    lui $at, %hi(D_801C2F12)
    sh $v0, %lo(D_801C2F12)($at)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0C70:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tornado 801B0C8C RunTornado
# WHAT IT DOES: Leads the spell on one target.
# HOW: The stage goes dark at once. In frame 4 the funnel and the tasks for the dots and the streaks begin. For 30 frames there is a new dot in each
#      and a new streak in every fifth, far out at a random angle. The target is shown as hit in frame 34, and in the 15 frames from there all that
#      whirls gets darker.
# Entry: nothing; the running task holds the target. Exit: nothing.
.section .text.RunTornado, "ax", @progbits
.globl RunTornado
RunTornado:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0F48
     addu $s1, $v0, $s0
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B0D60
     ori $v0, $zero, 0x22
    lui $a0, %hi(RunTornadoDots)
    addiu $a0, $a0, %lo(RunTornadoDots)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunTornadoStreaks)
    addiu $a0, $a0, %lo(RunTornadoStreaks)
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    lui $at, %hi(tornado_dots_task)
    sw $v0, %lo(tornado_dots_task)($at)
    jal StartEffectTask
     sh $zero, 0x0($v0)
    lui $a0, %hi(DrawTornadoFunnel)
    addiu $a0, $a0, %lo(DrawTornadoFunnel)
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    lui $at, %hi(tornado_streaks_task)
    sw $v0, %lo(tornado_streaks_task)($at)
    jal StartEffectTask
     sh $zero, 0x0($v0)
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    lui $at, %hi(tornado_funnel_task)
    sw $v0, %lo(tornado_funnel_task)($at)
    lui $a2, %hi(tornado_centre)
    addiu $a2, $a2, %lo(tornado_centre)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    swl $v1, 0xB($v0)
    swr $v1, 0x8($v0)
    swl $a0, 0xF($v0)
    swr $a0, 0xC($v0)
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x22
.L801B0D60:
    bne $v1, $v0, .L801B0D74
     nop
    lh $a0, 0x4($s1)
    jal ShowTargetHit
     nop
.L801B0D74:
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0DA4
     ori $a0, $zero, 0x400
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
.L801B0DA4:
    lh $v1, 0x2($s1)
    nop
    addiu $a0, $v1, -0x4
    bltz $a0, .L801B0F28
     slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801B0EC0
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $a0, $v0
    sra $v0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    bne $a0, $v0, .L801B0E50
     nop
    jal NewTornadoStreak
     nop
    addu $s0, $v0, $zero
    beq $s0, $zero, .L801B0E50
     nop
    jal func_80042DA8
     nop
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    sh $zero, 0x6($s0)
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1388
    jal func_80042DA8
     sh $v0, 0x4($s0)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x8($s0)
.L801B0E50:
    jal NewTornadoDot
     nop
    addu $s0, $v0, $zero
    beq $s0, $zero, .L801B0F24
     nop
    jal func_80042DA8
     nop
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    sh $zero, 0x6($s0)
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1388
    jal func_80042DA8
     sh $v0, 0x4($s0)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x8($s0)
    j .L801B0F24
     sh $zero, 0x0($s0)
.L801B0EC0:
    addiu $a0, $v1, -0x22
    slti $v0, $a0, 0xF
    beq $v0, $zero, .L801B0F08
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $a0, 12
    subu $v1, $zero, $v1
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
    lui $at, %hi(tornado_brightness)
    sw $v0, %lo(tornado_brightness)($at)
    j .L801B0F24
     nop
.L801B0F08:
    lui $v0, %hi(tornado_dots_task)
    lw $v0, %lo(tornado_dots_task)($v0)
    lui $a0, %hi(tornado_streaks_task)
    lw $a0, %lo(tornado_streaks_task)($a0)
    addiu $v1, $zero, -0x1
    sh $v1, 0x0($v0)
    sh $v1, 0x0($a0)
.L801B0F24:
    lh $v1, 0x2($s1)
.L801B0F28:
    ori $v0, $zero, 0x31
    bne $v1, $v0, .L801B0F38
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0F38:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0F48:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tornado 801B0F60 StartTornadoOnTarget
# WHAT IT DOES: Starts the spell on one target.
# HOW: All dots and streaks are free at first. The tornado stands on the ground below the middle of the target's body.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartTornadoOnTarget, "ax", @progbits
.globl StartTornadoOnTarget
StartTornadoOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    addiu $v1, $zero, -0x1
    ori $v0, $zero, 0x1D64
    sw $ra, 0x1C($sp)
    sw $s0, 0x10($sp)
.L801B0F84:
    lui $at, %hi(tornado_dots)
    addiu $at, $at, %lo(tornado_dots)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    addiu $v0, $v0, -0x4C
    bgez $v0, .L801B0F84
     nop
    addiu $v1, $zero, -0x1
    ori $v0, $zero, 0x1D64
.L801B0FA8:
    lui $at, %hi(tornado_streaks)
    addiu $at, $at, %lo(tornado_streaks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    addiu $v0, $v0, -0x4C
    bgez $v0, .L801B0FA8
     addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $s0, %hi(tornado_centre)
    addiu $s0, $s0, %lo(tornado_centre)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    lui $a0, %hi(RunTornado)
    addiu $a0, $a0, %lo(RunTornado)
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_801C2F2A)
    sh $zero, %lo(D_801C2F2A)($at)
    lui $at, %hi(tornado_brightness)
    sw $v0, %lo(tornado_brightness)($at)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $s1, 0x4($v0)
    jal GetSoundPan
     sh $s2, 0x6($v0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x4E
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tornado 801B1070 TornadoPacketBufferTask
# WHAT IT DOES: Gives the spell the buffer it may fill with packets in this frame, while anything else of it runs.
# HOW: Changes between two buffers, as the other one is still being drawn. When it is the only task left the stage gets its light back and the
#      task ends.
# Entry: nothing. Exit: the packet pointer.
.section .text.TornadoPacketBufferTask, "ax", @progbits
.globl TornadoPacketBufferTask
TornadoPacketBufferTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    lui $v1, %hi(tornado_packets)
    addiu $v1, $v1, %lo(tornado_packets)
    sll $v0, $v0, 16
    addu $v0, $v0, $v1
    lui $at, %hi(tornado_packet)
    sw $v0, %lo(tornado_packet)($at)
    lhu $v0, 0x2($s0)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B10E0
     sh $v0, 0x2($s0)
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B10E0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tornado 801B10F4 StartTornadoTasks
# WHAT IT DOES: Starts the spell.
# HOW: Loads the textures, starts the task that gives the spell its packets, and lets it start on each target, 90 frames apart.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartTornadoTasks, "ax", @progbits
.globl StartTornadoTasks
StartTornadoTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(tornado_textures)
    addiu $a0, $a0, %lo(tornado_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(TornadoPacketBufferTask)
    addiu $a0, $a0, %lo(TornadoPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartTornadoOnTarget)
    addiu $a3, $a3, %lo(StartTornadoOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x5A
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
