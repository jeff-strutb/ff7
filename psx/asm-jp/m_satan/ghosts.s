# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_satan 801B4350 ClearSatanSlamTrails
# WHAT IT DOES: Empties the trails of all ghosts.
# HOW: Sets their counts and every place to 0.
# Entry: nothing. Exit: nothing.
.section .text.ClearSatanSlamTrails, "ax", @progbits
.globl ClearSatanSlamTrails
ClearSatanSlamTrails:
    lui $v0, %hi(satan_ghost_trails)
    addiu $v0, $v0, %lo(satan_ghost_trails)
    addiu $a2, $v0, 0xC
    addu $a1, $zero, $zero
    addu $a0, $v0, $zero
.L801B4364:
    ori $v1, $zero, 0x7
    addiu $v0, $a2, 0x1C
    sw $zero, 0x8($a0)
    sw $zero, 0x4($a0)
    lui $at, %hi(satan_ghost_trails)
    addiu $at, $at, %lo(satan_ghost_trails)
    addu $at, $at, $a1
    sw $zero, 0x0($at)
.L801B4384:
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B4384
     addiu $v0, $v0, -0x4
    addiu $a2, $a2, 0x2C
    addiu $a1, $a1, 0x2C
    slti $v0, $a1, 0x160
    bne $v0, $zero, .L801B4364
     addiu $a0, $a0, 0x2C
    jr $ra
     nop

# @routine m_satan 801B43B0 AddSatanSlamTrailPlace
# WHAT IT DOES: Adds a place to a ghost's trail.
# HOW: The places go round in a list. When it is full the oldest one drops out.
# Entry: the trail, the place. Exit: nothing.
.section .text.AddSatanSlamTrailPlace, "ax", @progbits
.globl AddSatanSlamTrailPlace
AddSatanSlamTrailPlace:
    lw $a2, 0x0($a0)
    lw $a3, 0x4($a0)
    lw $v1, 0x8($a0)
    sll $v0, $a2, 2
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sw $a1, 0xC($v0)
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801B43DC
     addiu $a2, $a2, 0x1
    ori $v1, $zero, 0x8
.L801B43DC:
    slti $v0, $a2, 0x8
    bne $v0, $zero, .L801B43EC
     nop
    addu $a2, $zero, $zero
.L801B43EC:
    bne $a2, $a3, .L801B4414
     nop
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B4404
     addiu $a3, $a3, 0x1
    addu $v1, $zero, $zero
.L801B4404:
    slti $v0, $a3, 0x8
    bne $v0, $zero, .L801B4414
     nop
    addu $a3, $zero, $zero
.L801B4414:
    sw $a2, 0x0($a0)
    sw $a3, 0x4($a0)
    jr $ra
     sw $v1, 0x8($a0)

# @routine m_satan 801B4424 ClearSatanSlamGhosts
# WHAT IT DOES: Takes all ghosts away.
# HOW: Sets their number and their flags to 0.
# Entry: nothing. Exit: nothing.
.section .text.ClearSatanSlamGhosts, "ax", @progbits
.globl ClearSatanSlamGhosts
ClearSatanSlamGhosts:
    lui $at, %hi(satan_ghost_count)
    sw $zero, %lo(satan_ghost_count)($at)
    ori $v0, $zero, 0x428
.L801B4430:
    lui $at, %hi(satan_ghosts)
    addiu $at, $at, %lo(satan_ghosts)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    addiu $v0, $v0, -0x98
    bgez $v0, .L801B4430
     nop
    jr $ra
     nop

# @routine m_satan 801B4454 MoveSatanSlamGhost
# WHAT IT DOES: Moves a ghost one frame on towards its target and turns its model that way.
# HOW: Its way is turned towards the target, by no more than its limit when it has one. It has arrived when the target is near enough,
#      unless that is its second one. A step cut short at the target is worked out and then replaced by the full one. The model is
#      turned from its own front to the way it flies, in one turn or first level and then up or down.
# Entry: the ghost. Exit: its place, way, matrix and measurements.
.section .text.MoveSatanSlamGhost, "ax", @progbits
.globl MoveSatanSlamGhost
MoveSatanSlamGhost:
    addiu $sp, $sp, -0x88
    sw $s2, 0x78($sp)
    addu $s2, $a0, $zero
    addiu $a0, $s2, 0x3C
    addu $a1, $a0, $zero
    sw $ra, 0x84($sp)
    sw $s4, 0x80($sp)
    sw $s3, 0x7C($sp)
    sw $s1, 0x74($sp)
    sw $s0, 0x70($sp)
    lh $v0, 0x34($s2)
    lh $v1, 0x4($s2)
    lh $a2, 0x6($s2)
    lh $a3, 0x8($s2)
    subu $v0, $v0, $v1
    sw $v0, 0x3C($s2)
    lh $v0, 0x36($s2)
    lh $v1, 0x38($s2)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0x40($s2)
    jal func_80039EC4
     sw $v1, 0x44($s2)
    jal SquareRoot0
     addu $a0, $v0, $zero
    lw $v1, 0x64($s2)
    addu $s0, $v0, $zero
    slt $v1, $v1, $s0
    bne $v1, $zero, .L801B44E8
     lui $v1, 0x3FFF
    lw $v1, 0x0($s2)
    lui $v0, 0x4000
    and $v0, $v1, $v0
    bne $v0, $zero, .L801B44F8
     lui $v0, 0x8000
    j .L801B44F4
     or $v0, $v1, $v0
.L801B44E8:
    lw $v0, 0x0($s2)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
.L801B44F4:
    sw $v0, 0x0($s2)
.L801B44F8:
    sw $s0, 0x60($s2)
    addiu $a0, $s2, 0x14
    addiu $a1, $s2, 0x3C
    lw $s0, 0x58($s2)
    addiu $a2, $sp, 0x10
    jal AngleBetweenVectors
     sw $s0, 0x5C($s2)
    addu $a0, $v0, $zero
    lw $v0, 0x0($s2)
    lui $v1, 0x400
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B4544
     sw $a0, 0x54($s2)
    lw $v1, 0x4C($s2)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L801B4548
     addiu $s4, $sp, 0x30
    addu $a0, $v1, $zero
.L801B4544:
    addiu $s4, $sp, 0x30
.L801B4548:
    addu $a1, $s4, $zero
    addiu $a2, $sp, 0x10
    jal BuildAxisAngleMatrix
     sw $a0, 0x50($s2)
    addu $a0, $s4, $zero
    addiu $s3, $s2, 0x14
    addu $a1, $s3, $zero
    jal ApplyMatrixLV
     addu $a2, $s3, $zero
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0xF($s2)
    swr $v0, 0xC($s2)
    swl $v1, 0x13($s2)
    swr $v1, 0x10($s2)
    lw $v0, 0x14($s2)
    nop
    mult $s0, $v0
    mflo $v1
    lw $v0, 0x18($s2)
    nop
    mult $s0, $v0
    mflo $a0
    lw $v0, 0x1C($s2)
    nop
    mult $s0, $v0
    sra $v1, $v1, 12
    lhu $v0, 0x4($s2)
    sra $a0, $a0, 12
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s2)
    lhu $v1, 0x8($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lw $v0, 0x0($s2)
    sh $v1, 0x8($s2)
    lui $v1, 0x1000
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B4624
     addiu $a0, $s2, 0x68
    addu $a1, $s3, $zero
    jal AngleBetweenVectors
     addiu $a2, $sp, 0x10
    addu $a0, $v0, $zero
    addiu $a1, $s2, 0x78
    jal BuildAxisAngleMatrix
     addiu $a2, $sp, 0x10
    j .L801B469C
     nop
.L801B4624:
    lw $v0, 0x14($s2)
    addiu $a0, $sp, 0x10
    sw $zero, 0x14($sp)
    sw $v0, 0x10($sp)
    lw $v0, 0x1C($s2)
    addu $a1, $a0, $zero
    jal func_80039EC4
     sw $v0, 0x18($sp)
    addiu $a0, $s2, 0x68
    addiu $a1, $sp, 0x10
    addiu $s1, $sp, 0x20
    jal AngleBetweenVectors
     addu $a2, $s1, $zero
    addu $a0, $v0, $zero
    addu $a1, $s4, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s1, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $s3, $zero
    jal AngleBetweenVectors
     addu $a2, $s1, $zero
    addu $a0, $v0, $zero
    addiu $s0, $sp, 0x50
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s4, $zero
    jal MulMatrix0
     addiu $a2, $s2, 0x78
.L801B469C:
    lw $ra, 0x84($sp)
    lw $s4, 0x80($sp)
    lw $s3, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_satan 801B46C0 UpdateSatanSlamGhost
# WHAT IT DOES: Shows one ghost with its trail.
# HOW: Moves it and adds its new place to the trail. When it has arrived it goes on level towards its second target, which then rises a
#      little in every frame. The model fades out from frame 43 and the trail grows darker with it. The trail is a row of sprites, each
#      further on in its animation. Two records on its stack are never used.
# Entry: nothing; the running task holds the size, the number of the plan and the number of the ghost. Exit: the packet pointer moves
#        on.
.section .text.UpdateSatanSlamGhost, "ax", @progbits
.globl UpdateSatanSlamGhost
UpdateSatanSlamGhost:
    addiu $sp, $sp, -0x98
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x90($sp)
    sw $s5, 0x8C($sp)
    sw $s4, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $a0, 0x16($s3)
    lui $v1, %hi(satan_ghosts)
    addiu $v1, $v1, %lo(satan_ghosts)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $s2, $v0, $v1
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(satan_ghost_trails)
    addiu $v1, $v1, %lo(satan_ghost_trails)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    nop
    bne $a0, $zero, .L801B47B4
     addu $s5, $v0, $v1
    jal MoveSatanSlamGhost
     addu $a0, $s2, $zero
    addu $a0, $s5, $zero
    lui $a2, %hi(satan_trail_places)
    addiu $a2, $a2, %lo(satan_trail_places)
    lh $v1, 0x16($s3)
    lw $v0, 0x0($s5)
    sll $v1, $v1, 6
    addu $v1, $v1, $a2
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lwl $v1, 0x7($s2)
    lwr $v1, 0x4($s2)
    lwl $a1, 0xB($s2)
    lwr $a1, 0x8($s2)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a1, 0x7($v0)
    swr $a1, 0x4($v0)
    lh $v0, 0x16($s3)
    lw $a1, 0x0($s5)
    sll $v0, $v0, 6
    sll $a1, $a1, 3
    addu $a1, $a1, $a2
    jal AddSatanSlamTrailPlace
     addu $a1, $v0, $a1
.L801B47B4:
    lh $v1, 0x14($s3)
    nop
    beq $v1, $zero, .L801B47D4
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801B4910
     nop
    j .L801B4920
     nop
.L801B47D4:
    lw $v0, 0x0($s2)
    nop
    bgez $v0, .L801B4920
     addiu $a2, $sp, 0x68
    lui $a0, %hi(satan_ground_space)
    addiu $a0, $a0, %lo(satan_ground_space)
    lh $v0, 0xE($s3)
    nop
    sll $a1, $v0, 3
    subu $a1, $a1, $v0
    sll $a1, $a1, 3
    lui $v0, %hi(D_801C8468)
    addiu $v0, $v0, %lo(D_801C8468)
    jal ApplyMatrixSV
     addu $a1, $a1, $v0
    addiu $a0, $sp, 0x48
    lhu $v1, 0x68($sp)
    lui $v0, %hi(D_801E0838)
    lhu $v0, %lo(D_801E0838)($v0)
    lhu $a1, 0x6A($sp)
    lui $a2, %hi(D_801E083C)
    lhu $a2, %lo(D_801E083C)($a2)
    lui $a3, %hi(D_801E0840)
    lhu $a3, %lo(D_801E0840)($a3)
    addu $v1, $v1, $v0
    addu $a1, $a1, $a2
    sh $a1, 0x6A($sp)
    addu $a1, $a0, $zero
    sh $v1, 0x68($sp)
    sll $v1, $v1, 16
    lhu $v0, 0x6C($sp)
    sra $v1, $v1, 16
    addu $v0, $v0, $a3
    sh $v0, 0x6C($sp)
    lh $a2, 0x4($s2)
    sll $v0, $v0, 16
    sw $zero, 0x4C($sp)
    subu $v1, $v1, $a2
    sw $v1, 0x48($sp)
    lh $v1, 0x8($s2)
    sra $v0, $v0, 16
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x50($sp)
    lw $v0, 0x48($sp)
    ori $s1, $zero, 0x4B0
    mult $v0, $s1
    lhu $v1, 0x4($s2)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x36($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x34($s2)
    lw $v0, 0x50($sp)
    nop
    mult $v0, $s1
    lhu $v1, 0x8($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x38($s2)
    lh $v0, 0xE($s3)
    lui $a0, 0x4000
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    lw $v0, 0x0($s2)
    lui $at, %hi(D_801C8488)
    addiu $at, $at, %lo(D_801C8488)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    or $v0, $v0, $a0
    sw $v0, 0x0($s2)
    ori $v0, $zero, 0x1
    sw $v1, 0x4C($s2)
    j .L801B4920
     sh $v0, 0x14($s3)
.L801B4910:
    lhu $v0, 0x36($s2)
    nop
    addiu $v0, $v0, -0x5
    sh $v0, 0x36($s2)
.L801B4920:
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
    addiu $a0, $s2, 0x78
    addiu $s0, $sp, 0x18
    jal MulMatrix2
     addu $a1, $s0, $zero
    lh $v0, 0x4($s2)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s2)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s2)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0xC($s3)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s1, %hi(D_1F800000)
    lui $v0, %hi(satan_ghost_model)
    addiu $v0, $v0, %lo(satan_ghost_model)
    sw $v0, %lo(D_1F800000)($s1)
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x2B
    bne $v0, $zero, .L801B4A4C
     addiu $s0, $v1, -0x2B
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v1, $v0, 4
    addu $v1, $v0, $v1
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
    ori $v1, $zero, 0x40
    j .L801B4A58
     subu $s0, $v1, $v0
.L801B4A4C:
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    ori $s0, $zero, 0x40
.L801B4A58:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(satan_packet_pointer)
    lw $a3, %lo(satan_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a0, %hi(D_801C8694)
    addiu $a0, $a0, %lo(D_801C8694)
    addu $s1, $zero, $zero
    lui $at, %hi(D_801C8696)
    sb $s0, %lo(D_801C8696)($at)
    lui $at, %hi(D_801C8695)
    sb $s0, %lo(D_801C8695)($at)
    sb $s0, 0x0($a0)
    lui $at, %hi(satan_packet_pointer)
    sw $v0, %lo(satan_packet_pointer)($at)
    lw $v0, 0x8($s5)
    lw $s0, 0x4($s5)
    blez $v0, .L801B4B34
     ori $s4, $zero, 0x1F40
    addiu $s2, $a0, 0x4
    slti $v0, $s0, 0x8
.L801B4AC8:
    bne $v0, $zero, .L801B4AD4
     addu $a1, $s4, $zero
    addu $s0, $zero, $zero
.L801B4AD4:
    sra $a2, $s4, 4
    subu $a2, $zero, $a2
    sll $v0, $s1, 1
    sh $v0, 0x0($s2)
    sll $v0, $s0, 2
    addu $v0, $v0, $s5
    lw $a0, 0xC($v0)
    jal PlaceScaledBillboard
     addiu $s0, $s0, 0x1
    addiu $a0, $s2, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(satan_packet_pointer)
    lw $a3, %lo(satan_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lw $v1, 0x8($s5)
    addiu $s1, $s1, 0x1
    lui $at, %hi(satan_packet_pointer)
    sw $v0, %lo(satan_packet_pointer)($at)
    slt $v1, $s1, $v1
    bne $v1, $zero, .L801B4AC8
     slti $v0, $s0, 0x8
.L801B4B34:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x37
    bne $v0, $zero, .L801B4B4C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B4B4C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4B70
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B4B70:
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

# @routine m_satan 801B4B98 StartSatanSlamGhosts
# WHAT IT DOES: Lets the ghosts out of the ground, each at its frame.
# HOW: A table holds their frames, places, targets and speeds, all measured from the ground's middle. A ghost that comes out gets a
#      task of its own and the first place of its trail.
# Entry: nothing. Exit: nothing.
.section .text.StartSatanSlamGhosts, "ax", @progbits
.globl StartSatanSlamGhosts
StartSatanSlamGhosts:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x70
    sw $ra, 0x6C($sp)
    sw $fp, 0x68($sp)
    sw $s7, 0x64($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    bne $v0, $zero, .L801B4F34
     sw $s0, 0x48($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s7, $v0, $v1
    lhu $v0, 0x2($s7)
    nop
    sltiu $v0, $v0, 0xA
    beq $v0, $zero, .L801B4F0C
     nop
    addu $s5, $zero, $zero
    addiu $a3, $sp, 0x18
    sw $a3, 0x28($sp)
    lui $a3, %hi(D_801C8458)
    addiu $a3, $a3, %lo(D_801C8458)
    addiu $a3, $a3, 0x18
    lui $s6, %hi(D_801C8458)
    addiu $s6, $s6, %lo(D_801C8458)
    addiu $s4, $s6, -0x4
    addu $s2, $zero, $zero
    sw $a3, 0x30($sp)
    lui $a3, %hi(D_801E1204)
    addiu $a3, $a3, %lo(D_801E1204)
    lui $s1, %hi(satan_ghost_count)
    lw $s1, %lo(satan_ghost_count)($s1)
    addiu $v1, $a3, -0x10
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    sw $v0, 0x38($sp)
    sll $v0, $s1, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    subu $v0, $v0, $s1
    sll $v0, $v0, 3
    addu $v1, $v0, $v1
    addu $fp, $v0, $a3
    sw $v1, 0x40($sp)
    addiu $v1, $a3, -0x14
    addu $s3, $v0, $v1
    addu $s0, $v0, $zero
.L801B4C80:
    lh $v1, 0x2($s7)
    lw $v0, 0x0($s4)
    nop
    bne $v0, $v1, .L801B4EE0
     addiu $v0, $zero, -0x1
    lui $a0, %hi(UpdateSatanSlamGhost)
    addiu $a0, $a0, %lo(UpdateSatanSlamGhost)
    jal StartEffectTask
     sw $v0, 0x0($s4)
    lui $a0, %hi(satan_ground_space)
    addiu $a0, $a0, %lo(satan_ground_space)
    addu $a1, $s6, $zero
    addiu $a2, $sp, 0x10
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x1B85
    sh $v1, 0xC($v0)
    sh $s5, 0xE($v0)
    sh $zero, 0x14($v0)
    sh $s1, 0x16($v0)
    lw $v0, 0x0($s3)
    lui $v1, 0x400
    or $v0, $v0, $v1
    jal ApplyMatrixSV
     sw $v0, 0x0($s3)
    lui $a0, %hi(satan_ground_space)
    addiu $a0, $a0, %lo(satan_ground_space)
    lui $a3, %hi(D_801C8458)
    addiu $a3, $a3, %lo(D_801C8458)
    lhu $v0, 0x10($sp)
    lui $v1, %hi(D_801E0838)
    lhu $v1, %lo(D_801E0838)($v1)
    addiu $a1, $a3, 0x8
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E11F4)
    addiu $at, $at, %lo(D_801E11F4)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lhu $v0, 0x12($sp)
    lui $v1, %hi(D_801E083C)
    lhu $v1, %lo(D_801E083C)($v1)
    addu $a1, $s2, $a1
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E11F6)
    addiu $at, $at, %lo(D_801E11F6)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lhu $v0, 0x14($sp)
    lui $v1, %hi(D_801E0840)
    lhu $v1, %lo(D_801E0840)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E11F8)
    addiu $at, $at, %lo(D_801E11F8)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal ApplyMatrixSV
     addiu $a2, $sp, 0x10
    lhu $v0, 0x10($sp)
    lui $v1, %hi(D_801E0838)
    lhu $v1, %lo(D_801E0838)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E1224)
    addiu $at, $at, %lo(D_801E1224)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lhu $v0, 0x12($sp)
    lui $v1, %hi(D_801E083C)
    lhu $v1, %lo(D_801E083C)($v1)
    lw $a0, 0x30($sp)
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E1226)
    addiu $at, $at, %lo(D_801E1226)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lhu $v0, 0x14($sp)
    lui $v1, %hi(D_801E0840)
    lhu $v1, %lo(D_801E0840)($v1)
    lw $a1, 0x28($sp)
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E1228)
    addiu $at, $at, %lo(D_801E1228)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80039EC4
     addiu $s3, $s3, 0x98
    lui $a0, %hi(satan_ground_space)
    addiu $a0, $a0, %lo(satan_ground_space)
    lw $a1, 0x28($sp)
    jal ApplyMatrixLV
     addu $a2, $fp, $zero
    lui $a0, %hi(satan_ground_space)
    addiu $a0, $a0, %lo(satan_ground_space)
    lui $a1, %hi(satan_ghost_front)
    addiu $a1, $a1, %lo(satan_ghost_front)
    lui $a3, %hi(D_801E1204)
    addiu $a3, $a3, %lo(D_801E1204)
    addiu $a2, $a3, 0x54
    addu $a2, $s0, $a2
    lui $at, %hi(D_801C8480)
    addiu $at, $at, %lo(D_801C8480)
    addu $at, $at, $s2
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_801E123C)
    addiu $at, $at, %lo(D_801E123C)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    lui $at, %hi(D_801C8484)
    addiu $at, $at, %lo(D_801C8484)
    addu $at, $at, $s2
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x4B0
    lui $at, %hi(D_801E1254)
    addiu $at, $at, %lo(D_801E1254)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    lui $at, %hi(D_801E1248)
    addiu $at, $at, %lo(D_801E1248)
    addu $at, $at, $s0
    sw $v1, 0x0($at)
    jal ApplyMatrixLV
     addiu $fp, $fp, 0x98
    sll $a1, $s1, 6
    lui $v0, %hi(satan_trail_places)
    addiu $v0, $v0, %lo(satan_trail_places)
    lw $a3, 0x40($sp)
    addu $a1, $a1, $v0
    lwl $v0, 0x3($a3)
    lwr $v0, 0x0($a3)
    lwl $v1, 0x7($a3)
    lwr $v1, 0x4($a3)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lw $a3, 0x38($sp)
    lui $a0, %hi(satan_ghost_trails)
    addiu $a0, $a0, %lo(satan_ghost_trails)
    jal AddSatanSlamTrailPlace
     addu $a0, $a3, $a0
    lw $a3, 0x38($sp)
    addiu $s0, $s0, 0x98
    addiu $a3, $a3, 0x2C
    sw $a3, 0x38($sp)
    lw $a3, 0x40($sp)
    addiu $s1, $s1, 0x1
    addiu $a3, $a3, 0x98
    sw $a3, 0x40($sp)
.L801B4EE0:
    addiu $s6, $s6, 0x38
    addiu $s4, $s4, 0x38
    addiu $s2, $s2, 0x38
    addiu $s5, $s5, 0x1
    lw $a3, 0x30($sp)
    slti $v0, $s5, 0x8
    addiu $a3, $a3, 0x38
    bne $v0, $zero, .L801B4C80
     sw $a3, 0x30($sp)
    lui $at, %hi(satan_ghost_count)
    sw $s1, %lo(satan_ghost_count)($at)
.L801B4F0C:
    lh $v0, 0x2($s7)
    nop
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B4F24
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s7)
.L801B4F24:
    lhu $v0, 0x2($s7)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s7)
.L801B4F34:
    lw $ra, 0x6C($sp)
    lw $fp, 0x68($sp)
    lw $s7, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop
