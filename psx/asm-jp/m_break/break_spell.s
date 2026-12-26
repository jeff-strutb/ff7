# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_break 801B0000 RunBreakWhirl
# WHAT IT DOES: Draws the whirl that rises round the target.
# HOW: A model that turns, gets wider and grows upwards with each frame. It is bright for 15 frames and fades over ten more.
# Entry: nothing; the running task holds place and size. Exit: the packet pointer moves on.
.section .text.RunBreakWhirl, "ax", @progbits
.globl RunBreakWhirl
RunBreakWhirl:
    addiu $sp, $sp, -0x20
    lui $a1, 0x51EB
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $a1, $a1, 0x851F
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    mult $v0, $a1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 3
    subu $v1, $v1, $v0
    lh $v0, 0xC($s0)
    addiu $v1, $v1, 0x100
    mult $v1, $v0
    lui $s2, 0x1F80
    ori $s2, $s2, 0x20
    mflo $a0
    sra $a0, $a0, 12
    lui $at, %hi(D_1F800028)
    sw $a0, %lo(D_1F800028)($at)
    sw $a0, 0x0($s2)
    lh $v1, 0x2($s0)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 7
    mult $v0, $a1
    sra $v0, $v0, 31
    lh $a1, 0xC($s0)
    mfhi $v1
    sra $v1, $v1, 3
    subu $v1, $v1, $v0
    mult $v1, $a1
    ori $v1, $zero, 0x7FFF
    slt $a0, $v1, $a0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    beq $a0, $zero, .L801B00E8
     lui $s1, %hi(D_1F80001C)
    lui $at, %hi(D_1F800028)
    sw $v1, %lo(D_1F800028)($at)
.L801B00E8:
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801B00FC
     nop
    lui $at, %hi(D_1F800024)
    sw $v1, %lo(D_1F800024)($at)
.L801B00FC:
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B0120
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801CD2C2)
    sh $v0, %lo(D_801CD2C2)($at)
    j .L801B0170
     nop
.L801B0120:
    addiu $v1, $v1, -0xF
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B0164
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x80
    lui $at, %hi(D_801CD2C2)
    sh $v0, %lo(D_801CD2C2)($at)
    j .L801B0170
     nop
.L801B0164:
    addiu $v0, $zero, -0x1
    j .L801B0230
     sh $v0, 0x0($s0)
.L801B0170:
    lui $a0, %hi(break_whirl_turn)
    addiu $a0, $a0, %lo(break_whirl_turn)
    jal RotMatrixYXZ
     addu $a1, $s1, $zero
    lh $v0, 0x4($s0)
    nop
    sw $v0, %lo(D_1F800014)($s1)
    lh $v0, 0x6($s0)
    addu $a0, $s1, $zero
    sw $v0, %lo(D_1F800018)($s1)
    lh $v0, 0x8($s0)
    addu $a1, $s2, $zero
    jal ScaleMatrix
     sw $v0, %lo(D_1F80001C)($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(break_whirl_request)
    addiu $a0, $a0, %lo(break_whirl_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(break_next_packet)
    lw $a3, %lo(break_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(break_next_packet)
    sw $v0, %lo(break_next_packet)($at)
    bne $v1, $zero, .L801B0230
     nop
    lui $v0, %hi(D_801CD2B2)
    lhu $v0, %lo(D_801CD2B2)($v0)
    nop
    addiu $v0, $v0, -0xC0
    lui $at, %hi(D_801CD2B2)
    sh $v0, %lo(D_801CD2B2)($at)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0230:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_break 801B024C RunBreakStone
# WHAT IT DOES: Draws the stone round the target.
# HOW: It comes in over five frames, stands solid for 15, and goes over ten.
# Entry: nothing; the running task holds place and size. Exit: the packet pointer moves on.
.section .text.RunBreakStone, "ax", @progbits
.globl RunBreakStone
RunBreakStone:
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
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B02D8
     lui $s2, 0x1F80
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    subu $v1, $zero, $v1
    mult $v1, $v0
    ori $v0, $zero, 0x88
    sra $v1, $v1, 31
    lui $at, %hi(D_801CD2CC)
    sw $v0, %lo(D_801CD2CC)($at)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
    lui $at, %hi(D_801CD2D2)
    sh $v0, %lo(D_801CD2D2)($at)
    j .L801B0354
     nop
.L801B02D8:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B0300
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801CD2CC)
    sw $v0, %lo(D_801CD2CC)($at)
    lui $at, %hi(D_801CD2D2)
    sh $zero, %lo(D_801CD2D2)($at)
    j .L801B0354
     nop
.L801B0300:
    addiu $v1, $v1, -0xF
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B0348
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $v0, $zero, 0x88
    sra $v1, $v1, 31
    lui $at, %hi(D_801CD2CC)
    sw $v0, %lo(D_801CD2CC)($at)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801CD2D2)
    sh $v0, %lo(D_801CD2D2)($at)
    j .L801B0354
     nop
.L801B0348:
    addiu $v0, $zero, -0x1
    j .L801B0424
     sh $v0, 0x0($s0)
.L801B0354:
    lh $v0, 0xC($s0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B037C
     nop
    ori $v1, $zero, 0x7FFF
.L801B037C:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $v0, %hi(D_801CD2EC)
    addiu $v0, $v0, %lo(D_801CD2EC)
    sw $v1, 0x8($s1)
    sw $v1, 0x4($s1)
    sw $v1, 0x0($s1)
    lh $v1, 0x4($s0)
    addiu $a1, $v0, -0x14
    sw $v1, 0x0($v0)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_801CD2F4)
    sw $v0, %lo(D_801CD2F4)($at)
    jal CompMatrix
     addu $a2, $s2, $zero
    addu $a0, $s2, $zero
    jal ScaleMatrix
     addu $a1, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s2, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    lui $a0, %hi(break_stone_request)
    addiu $a0, $a0, %lo(break_stone_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(break_next_packet)
    lw $a3, %lo(break_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(break_next_packet)
    sw $v0, %lo(break_next_packet)($at)
    bne $v1, $zero, .L801B0424
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0424:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_break 801B0440 RunBreakGust
# WHAT IT DOES: Draws the gust that spreads from the stone.
# HOW: A model that gets wider with each frame and fades over 20.
# Entry: nothing; the running task holds place and size. Exit: the packet pointer moves on.
.section .text.RunBreakGust, "ax", @progbits
.globl RunBreakGust
RunBreakGust:
    addiu $sp, $sp, -0x20
    lui $a0, 0x6666
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    ori $a0, $a0, 0x6667
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 8
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    lh $v1, 0xC($s0)
    addiu $v0, $v0, 0x400
    mult $v0, $v1
    mflo $v0
    sra $v1, $v0, 12
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B04BC
     lui $s1, 0x1F80
    ori $v1, $zero, 0x7FFF
.L801B04BC:
    addu $v0, $v1, $zero
    lui $at, %hi(D_801CD308)
    sh $v0, %lo(D_801CD308)($at)
    lui $at, %hi(break_gust_matrix)
    sh $v0, %lo(break_gust_matrix)($at)
    lh $v0, 0x4($s0)
    nop
    lui $at, %hi(D_801CD30C)
    sw $v0, %lo(D_801CD30C)($at)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_801CD314)
    sw $v0, %lo(D_801CD314)($at)
    lh $v1, 0x2($s0)
    nop
    bgez $v1, .L801B0510
     slti $v0, $v1, 0x14
    lui $at, %hi(D_801CD322)
    sh $zero, %lo(D_801CD322)($at)
    j .L801B0548
     addu $a0, $zero, $zero
.L801B0510:
    beq $v0, $zero, .L801B053C
     sll $v1, $v1, 12
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    lui $at, %hi(D_801CD322)
    sh $v0, %lo(D_801CD322)($at)
    j .L801B0548
     addu $a0, $zero, $zero
.L801B053C:
    addiu $v0, $zero, -0x1
    j .L801B05C8
     sh $v0, 0x0($s0)
.L801B0548:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(break_gust_matrix)
    addiu $a1, $a1, %lo(break_gust_matrix)
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(break_gust_request)
    addiu $a0, $a0, %lo(break_gust_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(break_next_packet)
    lw $a3, %lo(break_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(break_next_packet)
    sw $v0, %lo(break_next_packet)($at)
    bne $v1, $zero, .L801B05C8
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B05C8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_break 801B05E0 RunBreakEffect
# WHAT IT DOES: Runs the spell at one target.
# HOW: The whirl starts at once, the stone at frame 15, the gust at 20. The battle is told of the hit at 20, where the task ends.
# Entry: nothing; the running task holds the target in state, its place and size. Exit: nothing.
.section .text.RunBreakEffect, "ax", @progbits
.globl RunBreakEffect
RunBreakEffect:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B073C
     addu $s0, $v0, $s1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B0664
     nop
    lui $a0, %hi(RunBreakWhirl)
    addiu $a0, $a0, %lo(RunBreakWhirl)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s0)
    addu $a0, $v0, $s1
    sh $zero, 0x6($a0)
    sh $v1, 0x4($a0)
    lhu $v0, 0x8($s0)
    nop
    sh $v0, 0x8($a0)
    lhu $v0, 0xC($s0)
    nop
    sh $v0, 0xC($a0)
.L801B0664:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B06B0
     nop
    lui $a0, %hi(RunBreakStone)
    addiu $a0, $a0, %lo(RunBreakStone)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s0)
    addu $a0, $v0, $s1
    sh $zero, 0x6($a0)
    sh $v1, 0x4($a0)
    lhu $v0, 0x8($s0)
    nop
    sh $v0, 0x8($a0)
    lhu $v0, 0xC($s0)
    nop
    sh $v0, 0xC($a0)
.L801B06B0:
    lh $s2, 0x2($s0)
    ori $v0, $zero, 0x14
    bne $s2, $v0, .L801B072C
     nop
    lui $a0, %hi(RunBreakGust)
    addiu $a0, $a0, %lo(RunBreakGust)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s0)
    addu $a0, $v0, $s1
    sh $zero, 0x6($a0)
    sh $v1, 0x4($a0)
    lhu $v0, 0x8($s0)
    nop
    sh $v0, 0x8($a0)
    lhu $v0, 0xC($s0)
    nop
    sh $v0, 0xC($a0)
    lh $s1, 0x2($s0)
    nop
    bne $s1, $s2, .L801B072C
     nop
    lh $a0, 0x0($s0)
    jal ShowTargetHit
     nop
    lh $v0, 0x2($s0)
    nop
    bne $v0, $s1, .L801B072C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B072C:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B073C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_break 801B0758 StartBreakOnTarget
# WHAT IT DOES: Starts the spell at one target.
# HOW: The task gets the target in state, half its radius as the size, and the middle of its body.
# Entry: the target's number. Exit: nothing.
.section .text.StartBreakOnTarget, "ax", @progbits
.globl StartBreakOnTarget
StartBreakOnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunBreakEffect)
    addiu $a0, $a0, %lo(RunBreakEffect)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     sw $s1, 0x14($sp)
    addu $a0, $s0, $zero
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    jal GetActorScaledRadius
     sh $s0, 0x0($s1)
    addu $a0, $s0, $zero
    srl $v1, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    sh $v1, 0xC($s1)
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
     addiu $a2, $s1, 0x4
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_break 801B0854 StartBreakEffect
# WHAT IT DOES: Starts the spell.
# HOW: Loads the textures, starts the task that gives out the packet buffers, has the battle start the spell at every target, and plays its sound
#      from the targets' side of the picture.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartBreakEffect, "ax", @progbits
.globl StartBreakEffect
StartBreakEffect:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $a0, %hi(break_textures)
    addiu $a0, $a0, %lo(break_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(BreakPacketBufferTask)
    addiu $a0, $a0, %lo(BreakPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $a3, %hi(StartBreakOnTarget)
    addiu $a3, $a3, %lo(StartBreakOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    jal GetTargetsSoundPan
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x55
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
