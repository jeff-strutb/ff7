# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_club2 801B0F9C DrawClubBeamBurst
# WHAT IT DOES: Draws the burst a stone makes where it comes down.
# HOW: It turns, slower all the time, gets wider and lower by an eighth each frame and fades. It ends in frame 10.
# Entry: nothing; the running task is the burst. Exit: the packet pointer moves on.
.section .text.DrawClubBeamBurst, "ax", @progbits
.globl DrawClubBeamBurst
DrawClubBeamBurst:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x14($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0x1C($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x40($sp)
    sw $v0, 0x38($sp)
    lh $v0, 0x1E($s1)
    addiu $a1, $sp, 0x38
    jal ScaleMatrix
     sw $v0, 0x3C($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $v0, %hi(club_beam_burst_model)
    addiu $v0, $v0, %lo(club_beam_burst_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x28
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lh $a3, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 2
    lui $a3, %hi(club_beam_packet_pointer)
    lw $a3, %lo(club_beam_packet_pointer)($a3)
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(club_beam_packet_pointer)
    sw $v0, %lo(club_beam_packet_pointer)($at)
    slti $v1, $v1, 0xA
    bne $v1, $zero, .L801B10E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B10E0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B114C
     nop
    lhu $a1, 0x2($s1)
    lhu $v0, 0x14($s1)
    lhu $a0, 0x16($s1)
    lhu $v1, 0x16($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x14($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    lhu $a0, 0x1C($s1)
    subu $v1, $v1, $v0
    sh $v1, 0x16($s1)
    lhu $v1, 0x1E($s1)
    addiu $a1, $a1, 0x1
    sh $a1, 0x2($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 19
    addu $a0, $a0, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
    sh $a0, 0x1C($s1)
    sh $v1, 0x1E($s1)
.L801B114C:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_club2 801B1164 DrawClubBeamStone
# WHAT IT DOES: Draws one stone on its way to the target and moves it on.
# HOW: One of six models. It turns, gets slower and larger. When it is near the ground, or four frames after it should be there, it ends and leaves
#      a burst in its place.
# Entry: nothing; the running task is the stone. Exit: the packet pointer moves on.
.section .text.DrawClubBeamStone, "ax", @progbits
.globl DrawClubBeamStone
DrawClubBeamStone:
    addiu $sp, $sp, -0x58
    sw $s2, 0x50($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x54($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    lhu $v0, 0x14($s1)
    addiu $s0, $sp, 0x18
    sh $zero, 0x12($sp)
    sh $v0, 0x10($sp)
    lhu $v0, 0x18($s1)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x1C($s1)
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
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lh $v0, 0x12($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(club_beam_packet_pointer)
    lw $a3, %lo(club_beam_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(club_beam_stone_models)
    addiu $at, $at, %lo(club_beam_stone_models)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800004)
    sw $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lui $at, %hi(D_1F800000)
    sw $v1, %lo(D_1F800000)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(club_beam_packet_pointer)
    sw $v0, %lo(club_beam_packet_pointer)($at)
    lh $v0, 0xA($s1)
    lh $v1, 0x2($s1)
    addiu $v0, $v0, 0x4
    slt $v1, $v1, $v0
    beq $v1, $zero, .L801B12B8
     nop
    lh $v0, 0x6($s1)
    nop
    slti $v0, $v0, -0x78
    bne $v0, $zero, .L801B137C
     nop
.L801B12B8:
    lui $a0, %hi(DrawClubBeamBurst)
    addiu $a0, $a0, %lo(DrawClubBeamBurst)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s2
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    sh $zero, 0x6($s0)
    lhu $v0, 0x14($s1)
    jal func_80042BE0
     sh $v0, 0x14($s0)
    lui $v1, 0x7878
    ori $v1, $v1, 0x7879
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x4E
    jal func_80042BE0
     sh $v0, 0x16($s0)
    addu $v1, $v0, $zero
    lhu $v0, 0x1C($s1)
    addu $a0, $v1, $zero
    bgez $v1, .L801B1350
     addiu $a1, $v0, 0x100
    addiu $a0, $v1, 0x1FF
.L801B1350:
    sra $v0, $a0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addu $v0, $a1, $v0
    sh $v0, 0x1C($s0)
    lhu $v0, 0x1C($s1)
    nop
    sll $v0, $v0, 1
    sh $v0, 0x1E($s0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B137C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B144C
     nop
    lhu $a2, 0x2($s1)
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    lhu $a0, 0x10($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0xC($s1)
    lhu $a1, 0x1A($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 22
    lhu $a0, 0xE($s1)
    subu $v1, $v1, $v0
    sh $v1, 0xC($s1)
    lhu $v1, 0x10($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 22
    subu $a0, $a0, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 22
    subu $v1, $v1, $v0
    lhu $v0, 0x14($s1)
    sh $a0, 0xE($s1)
    lhu $a0, 0x16($s1)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s1)
    sh $v1, 0x10($s1)
    lhu $v1, 0x18($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x14($s1)
    lhu $v0, 0x1C($s1)
    lhu $a0, 0x1E($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x18($s1)
    lhu $v1, 0x1E($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x1C($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 22
    addu $v1, $v1, $v0
    sh $v1, 0x1E($s1)
.L801B144C:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_club2 801B1468 DrawClubBeamRay
# WHAT IT DOES: Draws one broad ray from the source to the ground at the target.
# HOW: A flat picture that is turned towards the camera, then along the way, and drawn out to its length. The first twelve pictures come once, the
#      last four again and again. It gets darker from frame 36 on and ends in frame 48.
# Entry: nothing; the running task has both ends. Exit: the packet pointer moves on.
.section .text.DrawClubBeamRay, "ax", @progbits
.globl DrawClubBeamRay
DrawClubBeamRay:
    addiu $sp, $sp, -0xA8
    addiu $a0, $sp, 0x10
    sw $s4, 0xA0($sp)
    addiu $s4, $sp, 0x18
    addu $a1, $s4, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0xA4($sp)
    sw $s3, 0x9C($sp)
    sw $s2, 0x98($sp)
    sw $s1, 0x94($sp)
    sw $s0, 0x90($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s3, $v1, $v0
    lh $v0, 0x4($s3)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s3)
    lui $a0, %hi(club_beam_ray_matrix)
    addiu $a0, $a0, %lo(club_beam_ray_matrix)
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s3)
    addu $a1, $s4, $zero
    jal MulMatrix2
     sw $v0, 0x34($sp)
    lh $v0, 0xC($s3)
    lh $v1, 0x4($s3)
    addiu $s0, $sp, 0x68
    subu $v0, $v0, $v1
    sw $v0, 0x68($sp)
    lh $v0, 0xE($s3)
    lh $v1, 0x6($s3)
    addu $a0, $s0, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x6C($sp)
    lh $v0, 0x10($s3)
    lh $v1, 0x8($s3)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x70($sp)
    jal SquareRoot0
     addu $a0, $v0, $zero
    lui $a0, %hi(club_beam_ray_axis)
    addiu $a0, $a0, %lo(club_beam_ray_axis)
    addu $a1, $s0, $zero
    addiu $s2, $sp, 0x78
    addu $a2, $s2, $zero
    jal AngleBetweenVectors
     addu $s0, $v0, $zero
    addu $a0, $v0, $zero
    addiu $s1, $sp, 0x38
    addu $a1, $s1, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s2, $zero
    addu $a0, $s1, $zero
    jal MulMatrix2
     addu $a1, $s4, $zero
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $s0, $s0, 12
    mult $s0, $v0
    ori $v0, $zero, 0x2000
    ori $v1, $zero, 0x7FFF
    sw $v0, 0x60($sp)
    sw $v0, 0x58($sp)
    mfhi $v0
    addu $v0, $v0, $s0
    sra $v0, $v0, 10
    sra $s0, $s0, 31
    subu $v0, $v0, $s0
    sw $v0, 0x5C($sp)
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801B15B0
     addu $a0, $s4, $zero
    sw $v1, 0x5C($sp)
.L801B15B0:
    jal ScaleMatrix
     addiu $a1, $sp, 0x58
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s4, $zero
    jal CompMatrix
     addu $a2, $s4, $zero
    jal SetRotMatrix
     addu $a0, $s4, $zero
    jal SetTransMatrix
     addu $a0, $s4, $zero
    lh $a0, 0x2($s3)
    nop
    slti $v0, $a0, 0xC
    beq $v0, $zero, .L801B1600
     addu $v1, $a0, $zero
    lui $at, %hi(D_801D87F0)
    sh $v1, %lo(D_801D87F0)($at)
    j .L801B1628
     nop
.L801B1600:
    addiu $v1, $a0, -0xC
    bgez $v1, .L801B1610
     addu $v0, $v1, $zero
    addiu $v0, $a0, -0x9
.L801B1610:
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0xC
    lui $at, %hi(D_801D87F0)
    sh $v0, %lo(D_801D87F0)($at)
.L801B1628:
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x24
    bne $v0, $zero, .L801B1654
     addiu $v0, $v1, -0x24
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addiu $v0, $zero, -0x80
    j .L801B1658
     subu $v1, $v0, $v1
.L801B1654:
    ori $v1, $zero, 0x80
.L801B1658:
    lui $v0, %hi(D_801D87EC)
    addiu $v0, $v0, %lo(D_801D87EC)
    addiu $a0, $v0, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D87EE)
    sb $v1, %lo(D_801D87EE)($at)
    lui $at, %hi(D_801D87ED)
    sb $v1, %lo(D_801D87ED)($at)
    sb $v1, 0x0($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(club_beam_packet_pointer)
    lw $a3, %lo(club_beam_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s3)
    lui $at, %hi(club_beam_packet_pointer)
    sw $v0, %lo(club_beam_packet_pointer)($at)
    slti $v1, $v1, 0x30
    bne $v1, $zero, .L801B16B0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B16B0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B16D4
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B16D4:
    lw $ra, 0xA4($sp)
    lw $s4, 0xA0($sp)
    lw $s3, 0x9C($sp)
    lw $s2, 0x98($sp)
    lw $s1, 0x94($sp)
    lw $s0, 0x90($sp)
    addiu $sp, $sp, 0xA8
    jr $ra
     nop

# @routine m_club2 801B16F8 DrawClubBeamThinRay
# WHAT IT DOES: Draws one thin ray from the source to the ground at the target.
# HOW: Like the broad ray with another sprite, of which the first four pictures come once and the next four again and again.
# Entry: nothing; the running task has both ends. Exit: the packet pointer moves on.
.section .text.DrawClubBeamThinRay, "ax", @progbits
.globl DrawClubBeamThinRay
DrawClubBeamThinRay:
    addiu $sp, $sp, -0xA8
    addiu $a0, $sp, 0x10
    sw $s4, 0xA0($sp)
    addiu $s4, $sp, 0x18
    addu $a1, $s4, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0xA4($sp)
    sw $s3, 0x9C($sp)
    sw $s2, 0x98($sp)
    sw $s1, 0x94($sp)
    sw $s0, 0x90($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s3, $v1, $v0
    lh $v0, 0x4($s3)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s3)
    lui $a0, %hi(club_beam_ray_matrix)
    addiu $a0, $a0, %lo(club_beam_ray_matrix)
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s3)
    addu $a1, $s4, $zero
    jal MulMatrix2
     sw $v0, 0x34($sp)
    lh $v0, 0xC($s3)
    lh $v1, 0x4($s3)
    addiu $s0, $sp, 0x68
    subu $v0, $v0, $v1
    sw $v0, 0x68($sp)
    lh $v0, 0xE($s3)
    lh $v1, 0x6($s3)
    addu $a0, $s0, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x6C($sp)
    lh $v0, 0x10($s3)
    lh $v1, 0x8($s3)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x70($sp)
    jal SquareRoot0
     addu $a0, $v0, $zero
    lui $a0, %hi(club_beam_ray_axis)
    addiu $a0, $a0, %lo(club_beam_ray_axis)
    addu $a1, $s0, $zero
    addiu $s2, $sp, 0x78
    addu $a2, $s2, $zero
    jal AngleBetweenVectors
     addu $s0, $v0, $zero
    addu $a0, $v0, $zero
    addiu $s1, $sp, 0x38
    addu $a1, $s1, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s2, $zero
    addu $a0, $s1, $zero
    jal MulMatrix2
     addu $a1, $s4, $zero
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $s0, $s0, 12
    mult $s0, $v0
    ori $v0, $zero, 0x2000
    ori $v1, $zero, 0x7FFF
    sw $v0, 0x60($sp)
    sw $v0, 0x58($sp)
    mfhi $v0
    addu $v0, $v0, $s0
    sra $v0, $v0, 10
    sra $s0, $s0, 31
    subu $v0, $v0, $s0
    sw $v0, 0x5C($sp)
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801B1840
     addu $a0, $s4, $zero
    sw $v1, 0x5C($sp)
.L801B1840:
    jal ScaleMatrix
     addiu $a1, $sp, 0x58
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s4, $zero
    jal CompMatrix
     addu $a2, $s4, $zero
    jal SetRotMatrix
     addu $a0, $s4, $zero
    jal SetTransMatrix
     addu $a0, $s4, $zero
    lh $a0, 0x2($s3)
    nop
    slti $v0, $a0, 0x4
    beq $v0, $zero, .L801B1890
     addu $v1, $a0, $zero
    lui $at, %hi(D_801D87FC)
    sh $v1, %lo(D_801D87FC)($at)
    j .L801B18B8
     nop
.L801B1890:
    addiu $v1, $a0, -0x4
    bgez $v1, .L801B18A0
     addu $v0, $v1, $zero
    addiu $v0, $a0, -0x1
.L801B18A0:
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x4
    lui $at, %hi(D_801D87FC)
    sh $v0, %lo(D_801D87FC)($at)
.L801B18B8:
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x24
    bne $v0, $zero, .L801B18E4
     addiu $v0, $v1, -0x24
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addiu $v0, $zero, -0x80
    j .L801B18E8
     subu $v1, $v0, $v1
.L801B18E4:
    ori $v1, $zero, 0x80
.L801B18E8:
    lui $v0, %hi(D_801D87F8)
    addiu $v0, $v0, %lo(D_801D87F8)
    addiu $a0, $v0, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D87FA)
    sb $v1, %lo(D_801D87FA)($at)
    lui $at, %hi(D_801D87F9)
    sb $v1, %lo(D_801D87F9)($at)
    sb $v1, 0x0($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(club_beam_packet_pointer)
    lw $a3, %lo(club_beam_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s3)
    lui $at, %hi(club_beam_packet_pointer)
    sw $v0, %lo(club_beam_packet_pointer)($at)
    slti $v1, $v1, 0x30
    bne $v1, $zero, .L801B1940
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1940:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1964
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B1964:
    lw $ra, 0xA4($sp)
    lw $s4, 0xA0($sp)
    lw $s3, 0x9C($sp)
    lw $s2, 0x98($sp)
    lw $s1, 0x94($sp)
    lw $s0, 0x90($sp)
    addiu $sp, $sp, 0xA8
    jr $ra
     nop

# @routine m_club2 801B1988 DrawClubBeamExplosion
# WHAT IT DOES: Draws one small explosion at the target.
# HOW: It stays in its place, is drawn nearer to the camera by a sixteenth of its size and ends after four frames.
# Entry: nothing; the running task has the place and the size in target. Exit: the packet pointer moves on.
.section .text.DrawClubBeamExplosion, "ax", @progbits
.globl DrawClubBeamExplosion
DrawClubBeamExplosion:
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
    lui $s0, %hi(D_801D8808)
    addiu $s0, $s0, %lo(D_801D8808)
    sh $v0, 0x0($s0)
    lhu $a2, 0x1C($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 20
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(club_beam_packet_pointer)
    lw $a3, %lo(club_beam_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(club_beam_packet_pointer)
    sw $v0, %lo(club_beam_packet_pointer)($at)
    slti $v1, $v1, 0x3
    bne $v1, $zero, .L801B1A18
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1A18:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1A3C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1A3C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_club2 801B1A54 DrawClubBeamBall
# WHAT IT DOES: Draws the ball at the source of the beam.
# HOW: It turns about two axes, comes out of the black in eight frames and goes back into it from frame 46 on. It ends in frame 54.
# Entry: nothing; the running task is the ball. Exit: the packet pointer moves on.
.section .text.DrawClubBeamBall, "ax", @progbits
.globl DrawClubBeamBall
DrawClubBeamBall:
    addiu $sp, $sp, -0x58
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x14($s1)
    addiu $s0, $sp, 0x18
    sh $v0, 0x10($sp)
    lhu $v0, 0x18($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x1C($s1)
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
    lui $s0, %hi(D_1F800000)
    lui $v0, %hi(club_beam_ball_model)
    addiu $v0, $v0, %lo(club_beam_ball_model)
    sw $v0, %lo(D_1F800000)($s0)
    ori $v0, $zero, 0xA8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B1B60
     ori $v0, $zero, 0x1000
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    j .L801B1B8C
     addu $a0, $zero, $zero
.L801B1B60:
    slti $v0, $v1, 0x2E
    bne $v0, $zero, .L801B1B80
     addiu $v0, $v1, -0x2E
    sll $v0, $v0, 9
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    j .L801B1B8C
     addu $a0, $zero, $zero
.L801B1B80:
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    addu $a0, $zero, $zero
.L801B1B8C:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(club_beam_packet_pointer)
    lw $a3, %lo(club_beam_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(club_beam_packet_pointer)
    sw $v0, %lo(club_beam_packet_pointer)($at)
    slti $v1, $v1, 0x36
    bne $v1, $zero, .L801B1BD4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1BD4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1C14
     nop
    lhu $a0, 0x2($s1)
    lhu $v0, 0x14($s1)
    lhu $a1, 0x16($s1)
    lhu $v1, 0x18($s1)
    lhu $a2, 0x1A($s1)
    addiu $a0, $a0, 0x1
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x14($s1)
    sh $v1, 0x18($s1)
    sh $a0, 0x2($s1)
.L801B1C14:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_club2 801B1C2C DrawClubBeamGlow
# WHAT IT DOES: Draws the glow round the ball.
# HOW: Ten models follow each other. It turns about two axes, gets brighter for eight frames and darker from frame 46 on. It ends in frame 54.
# Entry: nothing; the running task is the glow. Exit: the packet pointer moves on.
.section .text.DrawClubBeamGlow, "ax", @progbits
.globl DrawClubBeamGlow
DrawClubBeamGlow:
    addiu $sp, $sp, -0x58
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x14($s1)
    addiu $s0, $sp, 0x18
    sh $zero, 0x12($sp)
    sh $v0, 0x10($sp)
    lhu $v0, 0x18($s1)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x1C($s1)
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
    lui $v1, 0x6666
    lhu $v0, 0x2($s1)
    ori $v1, $v1, 0x6667
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    sra $a0, $a0, 14
    lui $at, %hi(club_beam_glow_models)
    addiu $at, $at, %lo(club_beam_glow_models)
    addu $at, $at, $a0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x28
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $a0, %hi(D_1F800000)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    sw $v1, %lo(D_1F800000)($a0)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B1D78
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801B1DA0
     sll $v0, $v0, 3
.L801B1D78:
    slti $v0, $v1, 0x2E
    bne $v0, $zero, .L801B1D9C
     addiu $v0, $v1, -0x2E
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    ori $v0, $zero, 0xC0
    j .L801B1DA0
     subu $v0, $v0, $v1
.L801B1D9C:
    ori $v0, $zero, 0xC0
.L801B1DA0:
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(club_beam_packet_pointer)
    lw $a3, %lo(club_beam_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(club_beam_packet_pointer)
    sw $v0, %lo(club_beam_packet_pointer)($at)
    slti $v1, $v1, 0x36
    bne $v1, $zero, .L801B1DE0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1DE0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1E20
     nop
    lhu $a0, 0x2($s1)
    lhu $v0, 0x14($s1)
    lhu $a1, 0x16($s1)
    lhu $v1, 0x18($s1)
    lhu $a2, 0x1A($s1)
    addiu $a0, $a0, 0x1
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x14($s1)
    sh $v1, 0x18($s1)
    sh $a0, 0x2($s1)
.L801B1E20:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_club2 801B1E38 DrawClubBeamLightning
# WHAT IT DOES: Draws the lightning round the ball.
# HOW: It turns about two axes and gets brighter and darker within every six frames. It ends in frame 54.
# Entry: nothing; the running task is the lightning. Exit: the packet pointer moves on.
.section .text.DrawClubBeamLightning, "ax", @progbits
.globl DrawClubBeamLightning
DrawClubBeamLightning:
    addiu $sp, $sp, -0x58
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x14($s1)
    addiu $s0, $sp, 0x18
    sh $zero, 0x12($sp)
    sh $v0, 0x10($sp)
    lhu $v0, 0x18($s1)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x1C($s1)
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
    lui $v1, 0x2AAA
    lui $a1, %hi(D_1F800000)
    lui $v0, %hi(club_beam_lightning_model)
    addiu $v0, $v0, %lo(club_beam_lightning_model)
    sw $v0, %lo(D_1F800000)($a1)
    ori $v0, $zero, 0x28
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lhu $v0, 0x2($s1)
    ori $v1, $v1, 0xAAAB
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L801B1F84
     sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    j .L801B1FA4
     sll $v0, $v0, 1
.L801B1F84:
    addiu $v0, $a0, -0x3
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
.L801B1FA4:
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    addu $a0, $a1, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(club_beam_packet_pointer)
    lw $a3, %lo(club_beam_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(club_beam_packet_pointer)
    sw $v0, %lo(club_beam_packet_pointer)($at)
    slti $v1, $v1, 0x36
    bne $v1, $zero, .L801B1FE8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1FE8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2028
     nop
    lhu $a0, 0x2($s1)
    lhu $v0, 0x14($s1)
    lhu $a1, 0x16($s1)
    lhu $v1, 0x18($s1)
    lhu $a2, 0x1A($s1)
    addiu $a0, $a0, 0x1
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x14($s1)
    sh $v1, 0x18($s1)
    sh $a0, 0x2($s1)
.L801B2028:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
