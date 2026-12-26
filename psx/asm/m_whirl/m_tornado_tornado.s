# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_whirl 801B0A08 DrawWaterSpoutWhirl
# WHAT IT DOES: Draws the whirl of water, two models one in the other.
# HOW: It opens in 15 frames and then gets wider and higher for 30 while its fade goes back. It turns by a 32nd of a turn in each frame.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawWaterSpoutWhirl, "ax", @progbits
.globl DrawWaterSpoutWhirl
DrawWaterSpoutWhirl:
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
    beq $v0, $zero, .L801B0AC4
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
    lui $at, %hi(D_801C2EF6)
    sh $v0, %lo(D_801C2EF6)($at)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    j .L801B0B64
     sw $v0, 0x0($s1)
.L801B0AC4:
    addiu $a2, $a2, -0xF
    bgez $a2, .L801B0AE0
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801C2EF6)
    sh $v0, %lo(D_801C2EF6)($at)
    j .L801B0B3C
     ori $v0, $zero, 0x1500
.L801B0AE0:
    slti $v0, $a2, 0x1E
    beq $v0, $zero, .L801B0B58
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
    lui $at, %hi(D_801C2EF6)
    sh $v0, %lo(D_801C2EF6)($at)
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 4
    sra $a0, $a0, 31
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x1500
.L801B0B3C:
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    sw $v0, 0x0($s1)
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    j .L801B0B64
     nop
.L801B0B58:
    addiu $v0, $zero, -0x1
    j .L801B0C5C
     sh $v0, 0x0($s2)
.L801B0B64:
    lui $a0, %hi(water_spout_whirl_turn)
    addiu $a0, $a0, %lo(water_spout_whirl_turn)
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
    lui $s0, %hi(water_spout_whirl_request)
    addiu $s0, $s0, %lo(water_spout_whirl_request)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(water_spout_packet_pointer)
    lw $a3, %lo(water_spout_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(water_spout_whirl_model)
    addiu $v0, $v0, %lo(water_spout_whirl_model)
    sw $v0, 0x0($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(water_spout_second_whirl_model)
    addiu $v0, $v0, %lo(water_spout_second_whirl_model)
    lui $at, %hi(water_spout_packet_pointer)
    sw $a3, %lo(water_spout_packet_pointer)($at)
    sw $v0, 0x0($a0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(water_spout_packet_pointer)
    sw $v0, %lo(water_spout_packet_pointer)($at)
    bne $v1, $zero, .L801B0C5C
     nop
    lui $v0, %hi(D_801C2EFE)
    lhu $v0, %lo(D_801C2EFE)($v0)
    nop
    addiu $v0, $v0, 0x80
    lui $at, %hi(D_801C2EFE)
    sh $v0, %lo(D_801C2EFE)($at)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0C5C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_whirl 801B0C78 RunWaterSpout
# WHAT IT DOES: Leads the attack on one target.
# HOW: The stage goes dark at once. In frame 4 the whirl and the tasks for the drops and the streaks begin. For 30 frames there is a new drop in each
#      and a new streak in every fifth, far out at a random angle. The target is shown as hit in frame 34, and in the 15 frames from there all that
#      whirls gets darker.
# Entry: nothing; the running task holds the target. Exit: nothing.
.section .text.RunWaterSpout, "ax", @progbits
.globl RunWaterSpout
RunWaterSpout:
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
    bne $v1, $zero, .L801B0F34
     addu $s1, $v0, $s0
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B0D4C
     ori $v0, $zero, 0x22
    lui $a0, %hi(RunWaterSpoutDrops)
    addiu $a0, $a0, %lo(RunWaterSpoutDrops)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunWaterSpoutStreaks)
    addiu $a0, $a0, %lo(RunWaterSpoutStreaks)
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    lui $at, %hi(water_spout_drops_task)
    sw $v0, %lo(water_spout_drops_task)($at)
    jal StartEffectTask
     sh $zero, 0x0($v0)
    lui $a0, %hi(DrawWaterSpoutWhirl)
    addiu $a0, $a0, %lo(DrawWaterSpoutWhirl)
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    lui $at, %hi(water_spout_streaks_task)
    sw $v0, %lo(water_spout_streaks_task)($at)
    jal StartEffectTask
     sh $zero, 0x0($v0)
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    lui $at, %hi(water_spout_whirl_task)
    sw $v0, %lo(water_spout_whirl_task)($at)
    lui $a2, %hi(water_spout_centre)
    addiu $a2, $a2, %lo(water_spout_centre)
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
.L801B0D4C:
    bne $v1, $v0, .L801B0D60
     nop
    lh $a0, 0x4($s1)
    jal ShowTargetHit
     nop
.L801B0D60:
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0D90
     ori $a0, $zero, 0x400
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
.L801B0D90:
    lh $v1, 0x2($s1)
    nop
    addiu $a0, $v1, -0x4
    bltz $a0, .L801B0F14
     slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801B0EAC
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $a0, $v0
    sra $v0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    bne $a0, $v0, .L801B0E3C
     nop
    jal WaterSpoutStreakTake
     nop
    addu $s0, $v0, $zero
    beq $s0, $zero, .L801B0E3C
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
.L801B0E3C:
    jal WaterSpoutDropTake
     nop
    addu $s0, $v0, $zero
    beq $s0, $zero, .L801B0F10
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
    j .L801B0F10
     sh $zero, 0x0($s0)
.L801B0EAC:
    addiu $a0, $v1, -0x22
    slti $v0, $a0, 0xF
    beq $v0, $zero, .L801B0EF4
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
    lui $at, %hi(water_spout_brightness)
    sw $v0, %lo(water_spout_brightness)($at)
    j .L801B0F10
     nop
.L801B0EF4:
    lui $v0, %hi(water_spout_drops_task)
    lw $v0, %lo(water_spout_drops_task)($v0)
    lui $a0, %hi(water_spout_streaks_task)
    lw $a0, %lo(water_spout_streaks_task)($a0)
    addiu $v1, $zero, -0x1
    sh $v1, 0x0($v0)
    sh $v1, 0x0($a0)
.L801B0F10:
    lh $v1, 0x2($s1)
.L801B0F14:
    ori $v0, $zero, 0x31
    bne $v1, $v0, .L801B0F24
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0F24:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0F34:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_whirl 801B0F4C StartWaterSpoutAtTarget
# WHAT IT DOES: Starts the attack on one target.
# HOW: All drops and streaks are free at first. The whirl stands on the ground below the middle of the target's body.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartWaterSpoutAtTarget, "ax", @progbits
.globl StartWaterSpoutAtTarget
StartWaterSpoutAtTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    addiu $v1, $zero, -0x1
    ori $v0, $zero, 0x1D64
    sw $ra, 0x1C($sp)
    sw $s0, 0x10($sp)
.L801B0F70:
    lui $at, %hi(water_spout_drops)
    addiu $at, $at, %lo(water_spout_drops)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    addiu $v0, $v0, -0x4C
    bgez $v0, .L801B0F70
     nop
    addiu $v1, $zero, -0x1
    ori $v0, $zero, 0x1D64
.L801B0F94:
    lui $at, %hi(water_spout_streaks)
    addiu $at, $at, %lo(water_spout_streaks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    addiu $v0, $v0, -0x4C
    bgez $v0, .L801B0F94
     addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $s0, %hi(water_spout_centre)
    addiu $s0, $s0, %lo(water_spout_centre)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    lui $a0, %hi(RunWaterSpout)
    addiu $a0, $a0, %lo(RunWaterSpout)
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_801C2F16)
    sh $zero, %lo(D_801C2F16)($at)
    lui $at, %hi(water_spout_brightness)
    sw $v0, %lo(water_spout_brightness)($at)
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

# @routine m_whirl 801B105C WaterSpoutPacketBufferTask
# WHAT IT DOES: Gives the attack the buffer it may fill with packets in this frame, while anything else of it runs.
# HOW: Changes between two buffers, as the other one is still being drawn. When it is the only task left the stage gets its light back and the
#      task ends.
# Entry: nothing. Exit: the packet pointer.
.section .text.WaterSpoutPacketBufferTask, "ax", @progbits
.globl WaterSpoutPacketBufferTask
WaterSpoutPacketBufferTask:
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
    lui $v1, %hi(water_spout_packet_buffers)
    addiu $v1, $v1, %lo(water_spout_packet_buffers)
    sll $v0, $v0, 16
    addu $v0, $v0, $v1
    lui $at, %hi(water_spout_packet_pointer)
    sw $v0, %lo(water_spout_packet_pointer)($at)
    lhu $v0, 0x2($s0)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B10CC
     sh $v0, 0x2($s0)
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B10CC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_whirl 801B10E0 WaterSpoutTargetsStart
# WHAT IT DOES: Starts the attack.
# HOW: Loads the textures, starts the task that gives the attack its packets, and lets it start on each target, 90 frames apart.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.WaterSpoutTargetsStart, "ax", @progbits
.globl WaterSpoutTargetsStart
WaterSpoutTargetsStart:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(water_spout_textures)
    addiu $a0, $a0, %lo(water_spout_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(WaterSpoutPacketBufferTask)
    addiu $a0, $a0, %lo(WaterSpoutPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartWaterSpoutAtTarget)
    addiu $a3, $a3, %lo(StartWaterSpoutAtTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x5A
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
