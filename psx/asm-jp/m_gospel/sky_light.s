# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gospel 801B2418 DrawGreatGospelSkyLight
# WHAT IT DOES: Draws the light that opens in the sky.
# HOW: A model behind all else whose texture moves on by one step in every 2 or 3 of its 40 frames, 16 in all.
# Entry: nothing. Exit: the packet pointer moves on.
.section .text.DrawGreatGospelSkyLight, "ax", @progbits
.globl DrawGreatGospelSkyLight
DrawGreatGospelSkyLight:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x28
    beq $v0, $zero, .L801B2480
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 8
    lui $at, %hi(D_801E080C)
    sh $v0, %lo(D_801E080C)($at)
    j .L801B248C
     nop
.L801B2480:
    addiu $v0, $zero, -0x1
    j .L801B2518
     sh $v0, 0x0($s0)
.L801B248C:
    lui $a0, %hi(gospel_view_matrix)
    addiu $a0, $a0, %lo(gospel_view_matrix)
    lui $a2, %hi(gospel_sky_light_work)
    lw $a2, %lo(gospel_sky_light_work)($a2)
    lui $a1, %hi(gospel_sky_light_matrix)
    addiu $a1, $a1, %lo(gospel_sky_light_matrix)
    jal CompMatrix
     nop
    lui $a0, %hi(gospel_sky_light_work)
    lw $a0, %lo(gospel_sky_light_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(gospel_sky_light_work)
    lw $a0, %lo(gospel_sky_light_work)($a0)
    jal SetTransMatrix
     nop
    lui $a0, %hi(gospel_sky_light_request)
    addiu $a0, $a0, %lo(gospel_sky_light_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(gospel_packet_pointer)
    lw $a3, %lo(gospel_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x406C
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(gospel_packet_pointer)
    sw $v0, %lo(gospel_packet_pointer)($at)
    bne $v1, $zero, .L801B2518
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B2518:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_gospel 801B252C DrawGreatGospelTurningLight
# WHAT IT DOES: Draws the light in the sky while it turns slowly.
# HOW: A model behind all else that turns by 4 in each of its 30 frames.
# Entry: nothing. Exit: the packet pointer moves on.
.section .text.DrawGreatGospelTurningLight, "ax", @progbits
.globl DrawGreatGospelTurningLight
DrawGreatGospelTurningLight:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(gospel_view_matrix)
    addiu $a0, $a0, %lo(gospel_view_matrix)
    sw $s1, 0x14($sp)
    lui $s1, %hi(gospel_turning_light_matrix)
    addiu $s1, $s1, %lo(gospel_turning_light_matrix)
    addu $a1, $s1, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(gospel_turning_light_work)
    lw $a2, %lo(gospel_turning_light_work)($a2)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s0, $v0, $v1
    lui $a0, %hi(gospel_turning_light_work)
    lw $a0, %lo(gospel_turning_light_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(gospel_turning_light_work)
    lw $a0, %lo(gospel_turning_light_work)($a0)
    jal SetTransMatrix
     nop
    lui $a0, %hi(gospel_turning_light_request)
    addiu $a0, $a0, %lo(gospel_turning_light_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(gospel_packet_pointer)
    lw $a3, %lo(gospel_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x406C
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(gospel_packet_pointer)
    sw $v0, %lo(gospel_packet_pointer)($at)
    bne $v1, $zero, .L801B2608
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B2600
     addiu $a0, $zero, -0x4
    addiu $v0, $zero, -0x1
    j .L801B2608
     sh $v0, 0x0($s0)
.L801B2600:
    jal RotMatrixY
     addu $a1, $s1, $zero
.L801B2608:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_gospel 801B2620 DrawGreatGospelFigure
# WHAT IT DOES: Draws one of the figures that go round in the sky.
# HOW: Its model has ten shapes; the points of the one wanted are copied into the model, and the next frame takes the next shape. It goes round
#      the middle at the distance in place.vx and rises or sinks by place.vz, for 30 frames. A record of zeros on its stack is never used.
# Entry: nothing; the running task has the shape in state, the turn in step and in valueD how fast it goes round.
# Exit: the packet pointer moves on.
.section .text.DrawGreatGospelFigure, "ax", @progbits
.globl DrawGreatGospelFigure
DrawGreatGospelFigure:
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    lui $a1, %hi(D_801B0040)
    addiu $a1, $a1, %lo(D_801B0040)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x13($sp)
    swr $v0, 0x10($sp)
    swl $v1, 0x17($sp)
    swr $v1, 0x14($sp)
    lui $t0, %hi(gospel_figure_points)
    addiu $t0, $t0, %lo(gospel_figure_points)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x0($s0)
    addu $a3, $zero, $zero
    sll $v0, $v0, 2
    lui $at, %hi(gospel_figure_shapes)
    addiu $at, $at, %lo(gospel_figure_shapes)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
.L801B2690:
    nop
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    swl $v0, 0x3($t0)
    swr $v0, 0x0($t0)
    swl $v1, 0x7($t0)
    swr $v1, 0x4($t0)
    addiu $a2, $a2, 0x8
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x103
    bne $v0, $zero, .L801B2690
     addiu $t0, $t0, 0x8
    lui $a1, %hi(gospel_figure_work)
    lw $a1, %lo(gospel_figure_work)($a1)
    addiu $a0, $s0, 0xC
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lh $a0, 0xE($s0)
    jal rsin
     nop
    lh $v1, 0x4($s0)
    nop
    mult $v1, $v0
    lui $v1, %hi(gospel_figure_work)
    lw $v1, %lo(gospel_figure_work)($v1)
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x24($v1)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x28($v1)
    lh $a0, 0xE($s0)
    jal rcos
     nop
    lh $v1, 0x4($s0)
    nop
    mult $v1, $v0
    lui $a1, %hi(gospel_figure_work)
    lw $a1, %lo(gospel_figure_work)($a1)
    nop
    addiu $a0, $a1, 0x10
    ori $v0, $zero, 0x100
    sw $v0, 0x8($a1)
    sw $v0, 0x4($a1)
    sw $v0, 0x0($a1)
    mflo $v0
    sra $v0, $v0, 12
    jal ScaleMatrix
     sw $v0, 0x2C($a1)
    lui $a1, %hi(gospel_figure_work)
    lw $a1, %lo(gospel_figure_work)($a1)
    lui $a0, %hi(gospel_view_matrix)
    addiu $a0, $a0, %lo(gospel_view_matrix)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(gospel_figure_work)
    lw $a0, %lo(gospel_figure_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(gospel_figure_work)
    lw $a0, %lo(gospel_figure_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(gospel_figure_request)
    addiu $a0, $a0, %lo(gospel_figure_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(gospel_packet_pointer)
    lw $a3, %lo(gospel_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(gospel_packet_pointer)
    sw $v0, %lo(gospel_packet_pointer)($at)
    bne $v1, $zero, .L801B2858
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B2804
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B2858
     sh $v0, 0x0($s0)
.L801B2804:
    lh $a0, 0x0($s0)
    ori $v0, $v0, 0x6667
    addiu $a0, $a0, 0x1
    mult $a0, $v0
    lhu $a1, 0x8($s0)
    lhu $v1, 0xE($s0)
    lhu $a2, 0x18($s0)
    lhu $v0, 0x6($s0)
    addu $v1, $v1, $a2
    sh $v1, 0xE($s0)
    addu $v0, $v0, $a1
    sh $v0, 0x6($s0)
    sra $v0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a0, $a0, $v0
    sh $a0, 0x0($s0)
.L801B2858:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_gospel 801B286C DrawGreatGospelThinBeam
# WHAT IT DOES: Draws one thin beam.
# HOW: A model that grows to its width in 5 frames and goes to black in 5.
# Entry: nothing; the running task has the place and the turn in step. Exit: the packet pointer moves on.
.section .text.DrawGreatGospelThinBeam, "ax", @progbits
.globl DrawGreatGospelThinBeam
DrawGreatGospelThinBeam:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(gospel_thin_beam_work)
    lw $a0, %lo(gospel_thin_beam_work)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    sw $a1, 0x8($a0)
    sw $a1, 0x4($a0)
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B28F0
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sll $v0, $v0, 12
    sra $v0, $v0, 12
    sw $v0, 0x0($a0)
    lui $at, %hi(D_801E08B2)
    sh $zero, %lo(D_801E08B2)($at)
    j .L801B293C
     nop
.L801B28F0:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B2930
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    sw $a1, 0x0($a0)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801E08B2)
    sh $v0, %lo(D_801E08B2)($at)
    j .L801B293C
     nop
.L801B2930:
    addiu $v0, $zero, -0x1
    j .L801B2A18
     sh $v0, 0x0($s0)
.L801B293C:
    lui $a1, %hi(gospel_thin_beam_work)
    lw $a1, %lo(gospel_thin_beam_work)($a1)
    addiu $a0, $s0, 0xC
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $a1, %hi(gospel_thin_beam_work)
    lw $a1, %lo(gospel_thin_beam_work)($a1)
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x24($a1)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x28($a1)
    lh $v0, 0x8($s0)
    addiu $a0, $a1, 0x10
    jal ScaleMatrix
     sw $v0, 0x2C($a1)
    lui $a1, %hi(gospel_thin_beam_work)
    lw $a1, %lo(gospel_thin_beam_work)($a1)
    lui $a0, %hi(gospel_view_matrix)
    addiu $a0, $a0, %lo(gospel_view_matrix)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(gospel_thin_beam_work)
    lw $a0, %lo(gospel_thin_beam_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(gospel_thin_beam_work)
    lw $a0, %lo(gospel_thin_beam_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(gospel_thin_beam_request)
    addiu $a0, $a0, %lo(gospel_thin_beam_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(gospel_packet_pointer)
    lw $a3, %lo(gospel_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(gospel_packet_pointer)
    sw $v0, %lo(gospel_packet_pointer)($at)
    bne $v1, $zero, .L801B2A18
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B2A18:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_gospel 801B2A2C StartGreatGospelThinBeams
# WHAT IT DOES: Starts the thin beams.
# HOW: One in each of 20 frames, from a chance side of a circle high up, tilted outwards.
# Entry: nothing. Exit: nothing.
.section .text.StartGreatGospelThinBeams, "ax", @progbits
.globl StartGreatGospelThinBeams
StartGreatGospelThinBeams:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B2B18
     addu $s3, $v0, $v1
    addu $s2, $zero, $zero
.L801B2A6C:
    lui $a0, %hi(DrawGreatGospelThinBeam)
    addiu $a0, $a0, %lo(DrawGreatGospelThinBeam)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $s0, $v0
    andi $s1, $v0, 0xFFF
    jal rsin
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    addiu $v0, $zero, -0x2710
    sh $v1, 0x4($s0)
    jal rcos
     sh $v0, 0x6($s0)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    ori $v0, $zero, 0x200
    sh $v1, 0x8($s0)
    sh $v0, 0xC($s0)
    sh $s1, 0xE($s0)
    blez $s2, .L801B2A6C
     sh $zero, 0x10($s0)
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B2B18
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B2B18:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_gospel 801B2B38 DrawGreatGospelLensSpot
# WHAT IT DOES: Draws one spot of light in the camera's glass.
# HOW: A model that stands before the camera and is drawn behind all else. It goes along its way in 10 frames and then goes to black in 5.
# Entry: nothing; the running task has the place, the way in step and the size in valueC. Exit: the packet pointer moves on.
.section .text.DrawGreatGospelLensSpot, "ax", @progbits
.globl DrawGreatGospelLensSpot
DrawGreatGospelLensSpot:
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
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B2C08
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    lh $a0, 0xC($s1)
    mfhi $v0
    sra $v0, $v0, 2
    subu $a1, $v0, $v1
    mult $a0, $a1
    lh $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801E08E0)
    sw $v1, %lo(D_801E08E0)($at)
    lh $v0, 0xE($s1)
    nop
    mult $v0, $a1
    lh $v1, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801E08E4)
    sw $v1, %lo(D_801E08E4)($at)
    lh $v0, 0x10($s1)
    nop
    mult $v0, $a1
    lh $v1, 0x8($s1)
    lui $at, %hi(D_801E08C6)
    sh $zero, %lo(D_801E08C6)($at)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801E08E8)
    sw $v1, %lo(D_801E08E8)($at)
    j .L801B2C90
     nop
.L801B2C08:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B2C84
     lui $a1, 0x6666
    ori $a1, $a1, 0x6667
    sll $a0, $v1, 12
    lh $v0, 0x4($s1)
    lh $v1, 0xC($s1)
    mult $a0, $a1
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E08E0)
    sw $v0, %lo(D_801E08E0)($at)
    lh $v0, 0x6($s1)
    lh $v1, 0xE($s1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E08E4)
    sw $v0, %lo(D_801E08E4)($at)
    lh $v0, 0x8($s1)
    lh $v1, 0x10($s1)
    sra $a0, $a0, 31
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E08E8)
    sw $v0, %lo(D_801E08E8)($at)
    mfhi $v0
    sra $v0, $v0, 1
    subu $a1, $v0, $a0
    lui $at, %hi(D_801E08C6)
    sh $a1, %lo(D_801E08C6)($at)
    j .L801B2C90
     nop
.L801B2C84:
    addiu $v0, $zero, -0x1
    j .L801B2D1C
     sh $v0, 0x0($s1)
.L801B2C90:
    lui $s0, %hi(gospel_lens_spot_matrix)
    addiu $s0, $s0, %lo(gospel_lens_spot_matrix)
    lhu $v0, 0x14($s1)
    addu $a0, $s0, $zero
    lui $at, %hi(D_801E08DC)
    sh $v0, %lo(D_801E08DC)($at)
    lui $at, %hi(D_801E08D4)
    sh $v0, %lo(D_801E08D4)($at)
    jal SetRotMatrix
     sh $v0, 0x0($s0)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(gospel_lens_spot_request)
    addiu $a0, $a0, %lo(gospel_lens_spot_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(gospel_packet_pointer)
    lw $a3, %lo(gospel_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(gospel_packet_pointer)
    sw $v0, %lo(gospel_packet_pointer)($at)
    bne $v1, $zero, .L801B2D1C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B2D1C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_gospel 801B2D34 DrawGreatGospelThickBeam
# WHAT IT DOES: Draws one thick beam.
# HOW: As DrawGreatGospelThinBeam, two and three times as large, and it goes to black in 10 frames.
# Entry: nothing; the running task has the place and the turn in step. Exit: the packet pointer moves on.
.section .text.DrawGreatGospelThickBeam, "ax", @progbits
.globl DrawGreatGospelThickBeam
DrawGreatGospelThickBeam:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $a0, %hi(gospel_thick_beam_work)
    lw $a0, %lo(gospel_thick_beam_work)($a0)
    ori $v0, $zero, 0x2000
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v1, $v1, 5
    sw $v0, 0x8($a0)
    sw $v0, 0x4($a0)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $v1, $v0
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B2DC0
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v1, $v0, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    sra $v0, $v0, 12
    sw $v0, 0x0($a0)
    lui $at, %hi(D_801E08F6)
    sh $zero, %lo(D_801E08F6)($at)
    j .L801B2E10
     nop
.L801B2DC0:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B2E04
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $v0, $zero, 0x3000
    sra $v1, $v1, 31
    sw $v0, 0x0($a0)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    lui $at, %hi(D_801E08F6)
    sh $v1, %lo(D_801E08F6)($at)
    j .L801B2E10
     nop
.L801B2E04:
    addiu $v0, $zero, -0x1
    j .L801B2EEC
     sh $v0, 0x0($s0)
.L801B2E10:
    lui $a1, %hi(gospel_thick_beam_work)
    lw $a1, %lo(gospel_thick_beam_work)($a1)
    addiu $a0, $s0, 0xC
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $a1, %hi(gospel_thick_beam_work)
    lw $a1, %lo(gospel_thick_beam_work)($a1)
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x24($a1)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x28($a1)
    lh $v0, 0x8($s0)
    addiu $a0, $a1, 0x10
    jal ScaleMatrix
     sw $v0, 0x2C($a1)
    lui $a1, %hi(gospel_thick_beam_work)
    lw $a1, %lo(gospel_thick_beam_work)($a1)
    lui $a0, %hi(gospel_view_matrix)
    addiu $a0, $a0, %lo(gospel_view_matrix)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(gospel_thick_beam_work)
    lw $a0, %lo(gospel_thick_beam_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(gospel_thick_beam_work)
    lw $a0, %lo(gospel_thick_beam_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(gospel_thick_beam_request)
    addiu $a0, $a0, %lo(gospel_thick_beam_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(gospel_packet_pointer)
    lw $a3, %lo(gospel_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(gospel_packet_pointer)
    sw $v0, %lo(gospel_packet_pointer)($at)
    bne $v1, $zero, .L801B2EEC
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B2EEC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_gospel 801B2F00 StartGreatGospelThickBeams
# WHAT IT DOES: Starts the thick beams.
# HOW: One in each of 15 frames. Each comes from a side that lies 90 to 270 degrees further round than the last. The count of beams for a
#      frame could hold a part of one, but its rate is exactly one.
# Entry: nothing. Exit: nothing.
.section .text.StartGreatGospelThickBeams, "ax", @progbits
.globl StartGreatGospelThickBeams
StartGreatGospelThickBeams:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3018
     addu $s2, $v0, $v1
    ori $s1, $zero, 0x100
    beq $s1, $zero, .L801B2FF0
     nop
.L801B2F44:
    lui $a0, %hi(DrawGreatGospelThickBeam)
    addiu $a0, $a0, %lo(DrawGreatGospelThickBeam)
    jal StartEffectTask
     addiu $s1, $s1, -0x100
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $s0, $v0
    lui $a0, %hi(gospel_thick_beam_angle)
    lw $a0, %lo(gospel_thick_beam_angle)($a0)
    andi $v0, $v0, 0x7FF
    addiu $a0, $a0, 0x400
    addu $a0, $a0, $v0
    lui $at, %hi(gospel_thick_beam_angle)
    sw $a0, %lo(gospel_thick_beam_angle)($at)
    jal rsin
     nop
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    lui $a0, %hi(gospel_thick_beam_angle)
    lw $a0, %lo(gospel_thick_beam_angle)($a0)
    addiu $v0, $zero, -0x1D4C
    sh $v1, 0x4($s0)
    jal rcos
     sh $v0, 0x6($s0)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    sh $v1, 0x8($s0)
    lui $v1, %hi(gospel_thick_beam_angle)
    lhu $v1, %lo(gospel_thick_beam_angle)($v1)
    ori $v0, $zero, 0xC0
    sh $v0, 0xC($s0)
    slti $v0, $s1, 0x100
    sh $zero, 0x10($s0)
    beq $v0, $zero, .L801B2F44
     sh $v1, 0xE($s0)
.L801B2FF0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B3018
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B3018:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
