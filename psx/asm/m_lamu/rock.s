# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lamu 801B1C24 DrawRamuhStone
# WHAT IT DOES: A task that draws and moves one stone.
# HOW: Solid for eight frames, then half clear and fading for four. It flies straight and turns about all three axes.
# Entry: nothing; the running task has the place, the turn, the size and how the first two change. Exit: nothing.
.section .text.DrawRamuhStone, "ax", @progbits
.globl DrawRamuhStone
DrawRamuhStone:
    addiu $sp, $sp, -0x20
    lui $a0, 0x1F80
    ori $a0, $a0, 0x20
    sw $s2, 0x18($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B1C90
     lui $s1, %hi(D_1F80001C)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_801E7CCC)
    sw $v0, %lo(D_801E7CCC)($at)
    lui $at, %hi(D_801E7CD2)
    sh $zero, %lo(D_801E7CD2)($at)
    j .L801B1CC8
     nop
.L801B1C90:
    addiu $v1, $v1, -0x8
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B1CBC
     ori $v0, $zero, 0x88
    lui $at, %hi(D_801E7CCC)
    sw $v0, %lo(D_801E7CCC)($at)
    sll $v0, $v1, 10
    lui $at, %hi(D_801E7CD2)
    sh $v0, %lo(D_801E7CD2)($at)
    j .L801B1CC8
     nop
.L801B1CBC:
    addiu $v0, $zero, -0x1
    j .L801B1E10
     sh $v0, 0x0($s0)
.L801B1CC8:
    lbu $v0, 0x14($s0)
    nop
    sll $v0, $v0, 4
    sh $v0, 0x0($a0)
    lbu $v0, 0x15($s0)
    nop
    sll $v0, $v0, 4
    sh $v0, 0x2($a0)
    lbu $v0, 0x16($s0)
    addu $a1, $s1, $zero
    sll $v0, $v0, 4
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    addu $a0, $s1, $zero
    lh $v0, 0x1C($s0)
    addu $a1, $s2, $zero
    sw $v0, 0x8($a1)
    sw $v0, 0x4($a1)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lh $v0, 0x4($s0)
    lui $a0, %hi(ramuh_scene_matrix)
    addiu $a0, $a0, %lo(ramuh_scene_matrix)
    sw $v0, %lo(D_1F800014)($s1)
    lh $v0, 0x6($s0)
    addu $a1, $s1, $zero
    sw $v0, %lo(D_1F800018)($s1)
    lh $v0, 0x8($s0)
    addu $a2, $s1, $zero
    jal CompMatrix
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
    lui $a0, %hi(ramuh_stone_request)
    addiu $a0, $a0, %lo(ramuh_stone_request)
    ori $a2, $zero, 0xC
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
    bne $v1, $zero, .L801B1E10
     nop
    lhu $v0, 0x2($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    lhu $v0, 0x4($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lbu $v1, 0x14($s0)
    lbu $a1, 0x18($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    lhu $a0, 0x10($s0)
    addu $v1, $v1, $a1
    sb $v1, 0x14($s0)
    lbu $v1, 0x16($s0)
    lbu $a1, 0x1A($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s0)
    lbu $v0, 0x15($s0)
    lbu $a0, 0x19($s0)
    addu $v1, $v1, $a1
    sb $v1, 0x16($s0)
    addu $v0, $v0, $a0
    sb $v0, 0x15($s0)
.L801B1E10:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_lamu 801B1E2C DrawRamuhDust
# WHAT IT DOES: A task that draws one puff of the dust around the rock.
# HOW: One picture of its animation in each frame.
# Entry: nothing; the running task has the place and the size. Exit: nothing.
.section .text.DrawRamuhDust, "ax", @progbits
.globl DrawRamuhDust
DrawRamuhDust:
    addiu $sp, $sp, -0x18
    addiu $a2, $zero, -0x3E8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x1C($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801E7CE0)
    addiu $v1, $v1, %lo(D_801E7CE0)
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
    bne $v1, $zero, .L801B1ED8
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801D3E80)
    lbu $v1, %lo(D_801D3E80)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B1ED8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1ED8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lamu 801B1EEC PrepareRamuhRockSteps
# WHAT IT DOES: Works out how the points of the rock move from one shape to the next.
# HOW: The way of each point divided by the number of frames.
# Entry: the points as they are, the shape they shall have, where the steps go, the number of frames. Exit: the steps.
.section .text.PrepareRamuhRockSteps, "ax", @progbits
.globl PrepareRamuhRockSteps
PrepareRamuhRockSteps:
    addu $t3, $zero, $zero
    addiu $t2, $a2, 0x4
    addiu $t1, $a1, 0x4
    addiu $t0, $a0, 0x4
.L801B1EFC:
    lh $v0, 0x0($a1)
    lh $v1, 0x0($a0)
    nop
    subu $v0, $v0, $v1
    div $zero, $v0, $a3
    bne $a3, $zero, .L801B1F1C
     nop
    break 7
.L801B1F1C:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L801B1F34
     lui $at, 0x8000
    bne $v0, $at, .L801B1F34
     nop
    break 6
.L801B1F34:
    mflo $v0
    nop
    sh $v0, 0x0($a2)
    lh $v0, -0x2($t1)
    lh $v1, -0x2($t0)
    nop
    subu $v0, $v0, $v1
    div $zero, $v0, $a3
    bne $a3, $zero, .L801B1F60
     nop
    break 7
.L801B1F60:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L801B1F78
     lui $at, 0x8000
    bne $v0, $at, .L801B1F78
     nop
    break 6
.L801B1F78:
    mflo $v0
    nop
    sh $v0, -0x2($t2)
    lh $v1, 0x0($t1)
    lh $v0, 0x0($t0)
    nop
    subu $v1, $v1, $v0
    div $zero, $v1, $a3
    bne $a3, $zero, .L801B1FA4
     nop
    break 7
.L801B1FA4:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L801B1FBC
     lui $at, 0x8000
    bne $v1, $at, .L801B1FBC
     nop
    break 6
.L801B1FBC:
    mflo $v1
    addiu $a0, $a0, 0x8
    addiu $a1, $a1, 0x8
    addiu $t3, $t3, 0x1
    addiu $a2, $a2, 0x8
    addiu $t0, $t0, 0x8
    addiu $t1, $t1, 0x8
    slti $v0, $t3, 0x88
    sh $v1, 0x0($t2)
    bne $v0, $zero, .L801B1EFC
     addiu $t2, $t2, 0x8
    jr $ra
     nop

# @routine m_lamu 801B1FF0 MoveRamuhRockPoints
# WHAT IT DOES: Moves every point of the rock one step.
# HOW: Adds the steps to the points.
# Entry: the points, the steps. Exit: the points.
.section .text.MoveRamuhRockPoints, "ax", @progbits
.globl MoveRamuhRockPoints
MoveRamuhRockPoints:
    addu $t0, $zero, $zero
    addiu $a3, $a1, 0x4
    addiu $a2, $a0, 0x4
.L801B1FFC:
    lhu $v1, 0x0($a1)
    addiu $a1, $a1, 0x8
    lhu $v0, 0x0($a0)
    addiu $t0, $t0, 0x1
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lhu $v0, -0x2($a2)
    lhu $v1, -0x2($a3)
    addiu $a0, $a0, 0x8
    addu $v0, $v0, $v1
    sh $v0, -0x2($a2)
    lhu $v0, 0x0($a2)
    lhu $v1, 0x0($a3)
    addiu $a3, $a3, 0x8
    addu $v0, $v0, $v1
    sh $v0, 0x0($a2)
    slti $v0, $t0, 0x88
    bne $v0, $zero, .L801B1FFC
     addiu $a2, $a2, 0x8
    jr $ra
     nop

# @routine m_lamu 801B2050 RunRamuhRock
# WHAT IT DOES: A task that draws the rock, changes its shape and throws up stones and dust around it.
# HOW: The state counts stages, each with a number of frames in a table. At an even one the steps to the next shape are worked out, in the odd one
#      after it the points move. As long as there are stages left, three stones fly from points of the rock in every frame, and three puffs of
#      dust rise on a circle around it.
# Entry: nothing; the running task has the stage. Exit: the tasks it starts.
.section .text.RunRamuhRock, "ax", @progbits
.globl RunRamuhRock
RunRamuhRock:
    addiu $sp, $sp, -0x38
    sw $s5, 0x2C($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x20
    sw $s4, 0x28($sp)
    lui $s4, 0x1F80
    lui $a0, %hi(ramuh_scene_matrix)
    addiu $a0, $a0, %lo(ramuh_scene_matrix)
    lui $a1, %hi(ramuh_rock_matrix)
    addiu $a1, $a1, %lo(ramuh_rock_matrix)
    lui $a2, 0x1F80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s0, $v0, $v1
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, 0x1F80
    jal CompMatrix
     lui $a2, 0x1F80
    jal SetRotMatrix
     lui $a0, 0x1F80
    jal SetTransMatrix
     lui $a0, 0x1F80
    lui $a0, %hi(ramuh_rock_request)
    addiu $a0, $a0, %lo(ramuh_rock_request)
    ori $a2, $zero, 0xC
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
    bne $v1, $zero, .L801B2480
     ori $s4, $s4, 0x28
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B21B8
     nop
    lui $s1, %hi(ramuh_rock_stage_frames)
    addiu $s1, $s1, %lo(ramuh_rock_stage_frames)
.L801B2124:
    lh $v1, 0x0($s0)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B2140
     sll $v0, $v1, 1
    addiu $v0, $zero, -0x1
    j .L801B2480
     sh $v0, 0x0($s0)
.L801B2140:
    addu $v0, $v0, $s1
    lhu $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L801B21A4
     sh $v0, 0x2($s0)
    lhu $v1, 0x0($s0)
    nop
    andi $v0, $v1, 0x1
    bne $v0, $zero, .L801B21A4
     sll $v1, $v1, 16
    lui $a0, %hi(ramuh_rock_points)
    addiu $a0, $a0, %lo(ramuh_rock_points)
    sra $v0, $v1, 17
    sll $v0, $v0, 2
    sra $v1, $v1, 15
    addu $v1, $v1, $s1
    lui $at, %hi(ramuh_rock_shapes)
    addiu $at, $at, %lo(ramuh_rock_shapes)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    lh $a3, 0x0($v1)
    lui $a2, %hi(ramuh_rock_steps)
    addiu $a2, $a2, %lo(ramuh_rock_steps)
    jal PrepareRamuhRockSteps
     nop
.L801B21A4:
    lhu $v0, 0x0($s0)
    lh $v1, 0x2($s0)
    addiu $v0, $v0, 0x1
    beq $v1, $zero, .L801B2124
     sh $v0, 0x0($s0)
.L801B21B8:
    lhu $v0, 0x0($s0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B21E4
     nop
    lui $a0, %hi(ramuh_rock_points)
    addiu $a0, $a0, %lo(ramuh_rock_points)
    lui $a1, %hi(ramuh_rock_steps)
    addiu $a1, $a1, %lo(ramuh_rock_steps)
    jal MoveRamuhRockPoints
     nop
.L801B21E4:
    lhu $v0, 0x2($s0)
    lh $v1, 0x0($s0)
    addiu $v0, $v0, -0x1
    slti $v1, $v1, 0x8
    beq $v1, $zero, .L801B2480
     sh $v0, 0x2($s0)
    addu $s3, $zero, $zero
.L801B2200:
    jal func_80042DA8
     nop
    lui $v1, 0x7878
    ori $v1, $v1, 0x7879
    mult $v0, $v1
    lui $a0, %hi(DrawRamuhStone)
    addiu $a0, $a0, %lo(DrawRamuhStone)
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 6
    subu $a1, $a1, $v1
    sll $v1, $a1, 4
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(ramuh_rock_points)
    addiu $v1, $v1, %lo(ramuh_rock_points)
    jal StartEffectTask
     addu $s2, $v0, $v1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x0($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0x2($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x4($s2)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    addu $a1, $v0, $zero
    bgez $a1, .L801B2294
     sra $s0, $v0, 8
    addiu $v0, $a1, 0xFF
    sra $s0, $v0, 8
.L801B2294:
    sll $v0, $s0, 8
    lh $v1, 0x0($s2)
    subu $s0, $a1, $v0
    mult $v1, $s0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0xC($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC8
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
    lh $v0, 0x4($s2)
    nop
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x10($s1)
    andi $v0, $v0, 0xF
    addiu $v0, $v0, -0x8
    jal func_80042DA8
     sb $v0, 0x18($s1)
    andi $v0, $v0, 0xF
    addiu $v0, $v0, -0x8
    jal func_80042DA8
     sb $v0, 0x19($s1)
    andi $v0, $v0, 0xF
    addiu $v0, $v0, -0x8
    jal func_80042DA8
     sb $v0, 0x1A($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B2350
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0xFFF
.L801B2350:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    sh $v0, 0x1C($s1)
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801B2200
     nop
    lui $s0, %hi(ramuh_scene_matrix)
    addiu $s0, $s0, %lo(ramuh_scene_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $s3, $zero, $zero
.L801B238C:
    lui $a0, %hi(DrawRamuhDust)
    addiu $a0, $a0, %lo(DrawRamuhDust)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $v0, $v1
    andi $s0, $v0, 0xFFF
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 4
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    sh $v1, 0x0($s5)
    jal rcos
     sh $zero, 0x2($s5)
    addu $a0, $s5, $zero
    addu $a1, $s4, $zero
    addiu $a2, $sp, 0x10
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sra $v1, $v1, 12
    jal RotTrans
     sh $v1, 0x4($s5)
    lhu $v0, 0x0($s4)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x4($s4)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s4)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 12
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
    sh $v0, 0x1C($s1)
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801B238C
     nop
.L801B2480:
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
