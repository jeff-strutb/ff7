# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_catastro 801B1E94 AimCatastropheBeam
# WHAT IT DOES: Makes a matrix that stands at one place and points its second axis at another.
# HOW: The way between the two is one axis; a second one lies across it, with no part along z; the third comes from the two.
# Entry: the two places, room for the matrix. Exit: the distance between the places.
.section .text.AimCatastropheBeam, "ax", @progbits
.globl AimCatastropheBeam
AimCatastropheBeam:
    addiu $sp, $sp, -0x58
    sw $s2, 0x48($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x44($sp)
    addu $s1, $a2, $zero
    sw $ra, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s0, 0x40($sp)
    lui $a2, %hi(D_801B0040)
    addiu $a2, $a2, %lo(D_801B0040)
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    sw $v0, 0x20($sp)
    sw $v1, 0x24($sp)
    sw $a0, 0x28($sp)
    lw $v0, 0xC($a2)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x0($a1)
    lh $v1, 0x0($s2)
    addiu $s0, $sp, 0x20
    subu $v0, $v0, $v1
    sw $v0, 0x20($sp)
    lh $v0, 0x2($a1)
    lh $v1, 0x2($s2)
    addu $a0, $s0, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x24($sp)
    lh $v0, 0x4($a1)
    lh $v1, 0x4($s2)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x28($sp)
    jal SquareRoot0
     addu $a0, $v0, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $a0, $zero
    lw $a2, 0x24($sp)
    lw $v1, 0x20($sp)
    addu $s3, $v0, $zero
    sw $zero, 0x18($sp)
    subu $v1, $zero, $v1
    sw $a2, 0x10($sp)
    jal func_8003A08C
     sw $v1, 0x14($sp)
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    addiu $s0, $sp, 0x30
    jal OuterProduct12
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    jal func_8003A08C
     addu $a1, $a0, $zero
    lhu $v0, 0x10($sp)
    nop
    sh $v0, 0x0($s1)
    lhu $v0, 0x14($sp)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x18($sp)
    nop
    sh $v0, 0xC($s1)
    lhu $v0, 0x20($sp)
    nop
    sh $v0, 0x2($s1)
    lhu $v0, 0x24($sp)
    nop
    sh $v0, 0x8($s1)
    lhu $v0, 0x28($sp)
    nop
    sh $v0, 0xE($s1)
    lhu $v0, 0x30($sp)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x34($sp)
    nop
    sh $v0, 0xA($s1)
    lhu $v0, 0x38($sp)
    nop
    sh $v0, 0x10($s1)
    lh $v0, 0x0($s2)
    nop
    sw $v0, 0x14($s1)
    lh $v0, 0x2($s2)
    nop
    sw $v0, 0x18($s1)
    lh $v1, 0x4($s2)
    addu $v0, $s3, $zero
    sw $v1, 0x1C($s1)
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_catastro 801B2D74 DrawCatastropheRing
# WHAT IT DOES: Draws one ring before the gun while the beam gathers.
# HOW: It grows to three times its size and fades to black in ten frames.
# Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
.section .text.DrawCatastropheRing, "ax", @progbits
.globl DrawCatastropheRing
DrawCatastropheRing:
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
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    ori $a0, $a0, 0x6667
    sll $v0, $v0, 12
    mult $v0, $a0
    lui $a1, %hi(catastrophe_ring_matrix)
    addiu $a1, $a1, %lo(catastrophe_ring_matrix)
    lui $s0, %hi(D_801C8676)
    addiu $s0, $s0, %lo(D_801C8676)
    lui $a2, %hi(catastrophe_ring_work)
    lw $a2, %lo(catastrophe_ring_work)($a2)
    lui $v1, %hi(actorWeapons)
    addiu $v1, $v1, %lo(actorWeapons)
    lui $a0, %hi(catastrophe_actor)
    lw $a0, %lo(catastrophe_actor)($a0)
    sra $v0, $v0, 31
    sll $a0, $a0, 6
    addu $a0, $a0, $v1
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    sra $v0, $v0, 12
    sw $v0, 0x28($a2)
    sw $v0, 0x24($a2)
    sw $v0, 0x20($a2)
    jal CompMatrix
     sh $v1, 0x0($s0)
    lui $a0, %hi(catastrophe_ring_work)
    lw $a0, %lo(catastrophe_ring_work)($a0)
    jal ScaleMatrix
     addiu $a1, $a0, 0x20
    lui $a0, %hi(catastrophe_ring_work)
    lw $a0, %lo(catastrophe_ring_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(catastrophe_ring_work)
    lw $a0, %lo(catastrophe_ring_work)($a0)
    jal SetTransMatrix
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addiu $a0, $s0, -0xA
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
    bne $v1, $zero, .L801B2EB4
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B2EB4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B2EB4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_catastro 801B2ECC DrawCatastropheStreak
# WHAT IT DOES: Draws one streak that runs along the beam.
# HOW: A line in the beam's own space. For three frames its far end moves out from the start, then the near end follows for three frames.
# Entry: nothing; the running task holds the start in place and the end in step. Exit: the packet pointer moves on.
.section .text.DrawCatastropheStreak, "ax", @progbits
.globl DrawCatastropheStreak
DrawCatastropheStreak:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $a1, 0x2($s1)
    nop
    slti $v0, $a1, 0x3
    beq $v0, $zero, .L801B2FB8
     lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    sll $a1, $a1, 12
    lui $a2, %hi(beam_streak_work)
    lw $a2, %lo(beam_streak_work)($a2)
    mult $a1, $v0
    lhu $v0, 0x4($s1)
    nop
    sh $v0, 0x0($a2)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x2($a2)
    lhu $v0, 0x8($s1)
    sra $a1, $a1, 31
    sh $v0, 0x4($a2)
    lh $v1, 0xC($s1)
    lh $a0, 0x4($s1)
    mfhi $v0
    subu $v1, $v1, $a0
    subu $a3, $v0, $a1
    mult $v1, $a3
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    sh $a0, 0x8($a2)
    lh $v0, 0xE($s1)
    lh $v1, 0x6($s1)
    nop
    subu $v0, $v0, $v1
    mult $v0, $a3
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0xA($a2)
    lh $v0, 0x10($s1)
    lh $v1, 0x8($s1)
    nop
    subu $v0, $v0, $v1
    mult $v0, $a3
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    j .L801B3088
     sh $v1, 0xC($a2)
.L801B2FB8:
    addiu $a1, $a1, -0x3
    slti $v0, $a1, 0x3
    beq $v0, $zero, .L801B307C
     lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    sll $v0, $a1, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    ori $a1, $zero, 0x1000
    lh $a0, 0x4($s1)
    mfhi $v1
    subu $v1, $v1, $v0
    lh $v0, 0xC($s1)
    subu $a3, $a1, $v1
    subu $v0, $v0, $a0
    mult $v0, $a3
    lui $a1, %hi(beam_streak_work)
    lw $a1, %lo(beam_streak_work)($a1)
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    sh $a0, 0x0($a1)
    lh $v0, 0xE($s1)
    lh $v1, 0x6($s1)
    nop
    subu $v0, $v0, $v1
    mult $v0, $a3
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x2($a1)
    lh $v0, 0x10($s1)
    lh $v1, 0x8($s1)
    nop
    subu $v0, $v0, $v1
    mult $v0, $a3
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($a1)
    lhu $v0, 0xC($s1)
    nop
    sh $v0, 0x8($a1)
    lhu $v0, 0xE($s1)
    nop
    sh $v0, 0xA($a1)
    lhu $v0, 0x10($s1)
    j .L801B3088
     sh $v0, 0xC($a1)
.L801B307C:
    addiu $v0, $zero, -0x1
    j .L801B3168
     sh $v0, 0x0($s1)
.L801B3088:
    lui $s0, %hi(catastrophe_beam_screen)
    addiu $s0, $s0, %lo(catastrophe_beam_screen)
    lui $s2, %hi(battle_packet_pointer)
    lw $s2, %lo(battle_packet_pointer)($s2)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(beam_streak_work)
    lw $a0, %lo(beam_streak_work)($a0)
    nop
    addiu $a1, $a0, 0x8
    addiu $v0, $s2, 0xC
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    addiu $v0, $a0, 0x34
    sw $v0, 0x18($sp)
    addiu $v0, $a0, 0x38
    addu $a2, $a1, $zero
    addiu $a3, $s2, 0x8
    jal RotTransPers3
     sw $v0, 0x1C($sp)
    lui $a0, %hi(beam_streak_work)
    lw $a0, %lo(beam_streak_work)($a0)
    nop
    sw $v0, 0x30($a0)
    lw $v0, 0x38($a0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B3144
     lui $v1, 0x40FF
    ori $v1, $v1, 0xFFFF
    lui $v0, 0x300
    addu $a1, $s2, $zero
    sw $v0, 0x0($s2)
    sw $v1, 0x4($s2)
    lw $a0, 0x30($a0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s2, 0x10
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B3144:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3168
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B3168:
    lw $ra, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_catastro 801B3184 SweepCatastropheBeam
# WHAT IT DOES: Moves the end of the beam from target to target.
# HOW: It begins at a random place near the first target. Each target gets the same number of frames. In the first part of them the end
#      goes straight on to the target's middle; in the second part its way and speed are mixed with those to the next
#      target. After the last target it goes straight on for good.
# Entry: the end of the beam. Exit: 0; the end has moved on.
.section .text.SweepCatastropheBeam, "ax", @progbits
.globl SweepCatastropheBeam
SweepCatastropheBeam:
    lui $v0, %hi(beam_sweep_begun)
    lw $v0, %lo(beam_sweep_begun)($v0)
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x20($sp)
    bne $v0, $zero, .L801B32C0
     sw $s0, 0x18($sp)
    lui $v1, %hi(beam_next_target)
    lw $v1, %lo(beam_next_target)($v1)
    lui $a0, %hi(catastrophe_targets)
    lw $a0, %lo(catastrophe_targets)($a0)
    j .L801B31CC
     srav $v0, $a0, $v1
.L801B31BC:
    lui $at, %hi(beam_next_target)
    sw $v0, %lo(beam_next_target)($at)
    addu $v1, $v0, $zero
    srav $v0, $a0, $v1
.L801B31CC:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B31BC
     addiu $v0, $v1, 0x1
    addiu $a2, $sp, 0x10
    lui $a0, %hi(beam_next_target)
    lw $a0, %lo(beam_next_target)($a0)
    lui $s0, 0x1062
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
     ori $s0, $s0, 0x4DD3
    jal func_80042DA8
     nop
    mult $v0, $s0
    lhu $a1, 0x10($sp)
    sra $v1, $v0, 31
    sh $zero, 0x2($s1)
    addiu $a1, $a1, -0x3E8
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x0($s1)
    mult $v0, $s0
    lui $v1, %hi(beam_sweep_begun)
    lw $v1, %lo(beam_sweep_begun)($v1)
    lhu $a1, 0x14($sp)
    lui $at, %hi(beam_sweep_frames)
    sw $zero, %lo(beam_sweep_frames)($at)
    addiu $v1, $v1, 0x1
    addiu $a1, $a1, -0x3E8
    lui $at, %hi(beam_sweep_begun)
    sw $v1, %lo(beam_sweep_begun)($at)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x4($s1)
.L801B32C0:
    lui $v0, %hi(beam_sweep_frames)
    lw $v0, %lo(beam_sweep_frames)($v0)
    nop
    bne $v0, $zero, .L801B3430
     nop
    lui $v0, %hi(beam_next_target)
    lw $v0, %lo(beam_next_target)($v0)
    lui $v1, %hi(catastrophe_targets)
    lw $v1, %lo(catastrophe_targets)($v1)
    addiu $a0, $v0, 0x1
    lui $at, %hi(beam_target)
    sw $v0, %lo(beam_target)($at)
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $a0
    slt $v0, $v1, $v0
    lui $at, %hi(beam_next_target)
    sw $a0, %lo(beam_next_target)($at)
    beq $v0, $zero, .L801B331C
     addiu $v0, $zero, -0x1
    lui $at, %hi(beam_next_target)
    sw $v0, %lo(beam_next_target)($at)
    j .L801B3354
     nop
.L801B331C:
    srav $v0, $v1, $a0
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B3354
     nop
.L801B332C:
    lui $v0, %hi(beam_next_target)
    lw $v0, %lo(beam_next_target)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(beam_next_target)
    sw $v0, %lo(beam_next_target)($at)
    srav $v0, $v1, $v0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B332C
     nop
.L801B3354:
    lui $a0, %hi(beam_target)
    lw $a0, %lo(beam_target)($a0)
    nop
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
     addiu $a2, $sp, 0x10
    lh $v0, 0x10($sp)
    lh $v1, 0x0($s1)
    lui $a0, %hi(beam_sweep_way)
    addiu $a0, $a0, %lo(beam_sweep_way)
    lui $at, %hi(D_801C87F8)
    sw $zero, %lo(D_801C87F8)($at)
    subu $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lh $v0, 0x14($sp)
    lh $v1, 0x4($s1)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_801C87FC)
    sw $v0, %lo(D_801C87FC)($at)
    jal func_8003A08C
     addu $a1, $a0, $zero
    jal SquareRoot0
     addu $a0, $v0, $zero
    lui $v1, %hi(catastrophe_first_frames)
    lw $v1, %lo(catastrophe_first_frames)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B33F8
     nop
    break 7
.L801B33F8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B3410
     lui $at, 0x8000
    bne $v0, $at, .L801B3410
     nop
    break 6
.L801B3410:
    mflo $v0
    lui $v1, %hi(catastrophe_target_frames)
    lw $v1, %lo(catastrophe_target_frames)($v1)
    nop
    lui $at, %hi(beam_sweep_frames)
    sw $v1, %lo(beam_sweep_frames)($at)
    lui $at, %hi(beam_sweep_speed)
    sw $v0, %lo(beam_sweep_speed)($at)
.L801B3430:
    lui $a1, %hi(beam_sweep_frames)
    lw $a1, %lo(beam_sweep_frames)($a1)
    lui $v0, %hi(catastrophe_second_frames)
    lw $v0, %lo(catastrophe_second_frames)($v0)
    nop
    slt $v0, $v0, $a1
    beq $v0, $zero, .L801B3490
     addiu $v0, $zero, -0x1
    lui $v0, %hi(beam_sweep_way)
    lw $v0, %lo(beam_sweep_way)($v0)
    lui $a0, %hi(beam_sweep_speed)
    lw $a0, %lo(beam_sweep_speed)($a0)
    nop
    mult $v0, $a0
    lhu $v1, 0x0($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($s1)
    lui $v0, %hi(D_801C87FC)
    lw $v0, %lo(D_801C87FC)($v0)
    lhu $v1, 0x4($s1)
    j .L801B36A4
     mult $v0, $a0
.L801B3490:
    lui $a0, %hi(beam_next_target)
    lw $a0, %lo(beam_next_target)($a0)
    nop
    beq $a0, $v0, .L801B3658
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
     addiu $a2, $sp, 0x10
    lui $s0, %hi(beam_sweep_next_way)
    addiu $s0, $s0, %lo(beam_sweep_next_way)
    lh $v0, 0x10($sp)
    lh $v1, 0x0($s1)
    addu $a0, $s0, $zero
    lui $at, %hi(D_801C8808)
    sw $zero, %lo(D_801C8808)($at)
    subu $v0, $v0, $v1
    sw $v0, 0x0($s0)
    lh $v0, 0x14($sp)
    lh $v1, 0x4($s1)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_801C880C)
    sw $v0, %lo(D_801C880C)($at)
    jal func_8003A08C
     addu $a1, $s0, $zero
    jal SquareRoot0
     addu $a0, $v0, $zero
    lui $v1, %hi(catastrophe_second_frames)
    lw $v1, %lo(catastrophe_second_frames)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B353C
     nop
    break 7
.L801B353C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B3554
     lui $at, 0x8000
    bne $v0, $at, .L801B3554
     nop
    break 6
.L801B3554:
    mflo $v0
    lui $a0, %hi(beam_sweep_frames)
    lw $a0, %lo(beam_sweep_frames)($a0)
    nop
    sll $a0, $a0, 12
    div $zero, $a0, $v1
    bne $v1, $zero, .L801B3578
     nop
    break 7
.L801B3578:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B3590
     lui $at, 0x8000
    bne $a0, $at, .L801B3590
     nop
    break 6
.L801B3590:
    mflo $a0
    lui $at, %hi(beam_sweep_next_speed)
    sw $v0, %lo(beam_sweep_next_speed)($at)
    jal EaseCatastropheMove
     ori $a1, $zero, 0x130
    lui $v1, %hi(beam_sweep_way)
    lw $v1, %lo(beam_sweep_way)($v1)
    nop
    mult $v0, $v1
    ori $a2, $zero, 0x1000
    mflo $a0
    lw $v1, 0x0($s0)
    subu $a2, $a2, $v0
    mult $a2, $v1
    mflo $a3
    lui $v1, %hi(beam_sweep_speed)
    lw $v1, %lo(beam_sweep_speed)($v1)
    nop
    mult $v0, $v1
    mflo $a1
    lui $v1, %hi(beam_sweep_next_speed)
    lw $v1, %lo(beam_sweep_next_speed)($v1)
    nop
    mult $a2, $v1
    addu $a0, $a0, $a3
    sra $a0, $a0, 12
    mflo $v1
    addu $a1, $a1, $v1
    sra $a1, $a1, 12
    mult $a0, $a1
    lhu $a0, 0x0($s1)
    mflo $v1
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    sh $a0, 0x0($s1)
    lui $v1, %hi(D_801C87FC)
    lw $v1, %lo(D_801C87FC)($v1)
    nop
    mult $v0, $v1
    mflo $v0
    lui $v1, %hi(D_801C880C)
    lw $v1, %lo(D_801C880C)($v1)
    nop
    mult $a2, $v1
    mflo $v1
    addu $v0, $v0, $v1
    sra $v0, $v0, 12
    lhu $v1, 0x4($s1)
    j .L801B36A4
     mult $v0, $a1
.L801B3658:
    lui $v0, %hi(beam_sweep_way)
    lw $v0, %lo(beam_sweep_way)($v0)
    lui $a0, %hi(beam_sweep_speed)
    lw $a0, %lo(beam_sweep_speed)($a0)
    nop
    mult $v0, $a0
    lhu $v1, 0x0($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($s1)
    lui $v0, %hi(D_801C87FC)
    lw $v0, %lo(D_801C87FC)($v0)
    nop
    mult $v0, $a0
    lhu $v1, 0x4($s1)
    addiu $v0, $a1, 0x1
    lui $at, %hi(beam_sweep_frames)
    sw $v0, %lo(beam_sweep_frames)($at)
.L801B36A4:
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s1)
    lui $v1, %hi(beam_sweep_frames)
    lw $v1, %lo(beam_sweep_frames)($v1)
    addu $v0, $zero, $zero
    addiu $v1, $v1, -0x1
    lui $at, %hi(beam_sweep_frames)
    sw $v1, %lo(beam_sweep_frames)($at)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_catastro 801B36E4 DrawCatastropheBeam
# WHAT IT DOES: Draws the beam and starts what goes with it.
# HOW: For fifteen frames the beam grows wide before the gun, with a ring every five frames. For a hundred frames it then reaches from the
#      gun to its end on the ground, which goes from target to target; each frame burns the ground there and starts three
#      explosions and two flames round it. Five streaks start in each frame but the last ones.
# Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
.section .text.DrawCatastropheBeam, "ax", @progbits
.globl DrawCatastropheBeam
DrawCatastropheBeam:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
    lhu $v0, 0x2($s5)
    nop
    sll $a0, $v0, 16
    sra $s1, $a0, 16
    slti $v0, $s1, 0xF
    beq $v0, $zero, .L801B3814
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B378C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $s1, $v0
    sra $v0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $v0, $s1, $v0
    sll $v0, $v0, 16
    bne $v0, $zero, .L801B378C
     nop
    lui $a0, %hi(DrawCatastropheRing)
    addiu $a0, $a0, %lo(DrawCatastropheRing)
    jal StartEffectTask
     nop
.L801B378C:
    lui $a1, %hi(catastrophe_beam_matrix)
    addiu $a1, $a1, %lo(catastrophe_beam_matrix)
    lui $s0, %hi(catastrophe_beam_screen)
    addiu $s0, $s0, %lo(catastrophe_beam_screen)
    addu $a2, $s0, $zero
    lui $a0, %hi(catastrophe_actor)
    lw $a0, %lo(catastrophe_actor)($a0)
    lui $v0, %hi(actorWeapons)
    addiu $v0, $v0, %lo(actorWeapons)
    sll $a0, $a0, 6
    jal CompMatrix
     addu $a0, $a0, $v0
    jal OrthonormalizeFromSecondColumn
     addu $a0, $s0, $zero
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sll $v1, $v1, 8
    mult $v1, $v0
    addu $a0, $s0, $zero
    lui $a1, %hi(catastrophe_beam_scale)
    addiu $a1, $a1, %lo(catastrophe_beam_scale)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    j .L801B3B28
     nop
.L801B3814:
    addiu $s1, $s1, -0xF
    slti $v0, $s1, 0x64
    beq $v0, $zero, .L801B3B20
     addiu $v0, $zero, -0x1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3A90
     nop
    lui $s0, %hi(beam_end)
    addiu $s0, $s0, %lo(beam_end)
    jal SweepCatastropheBeam
     addu $a0, $s0, $zero
    jal BurnCatastropheGround
     addu $a0, $s0, $zero
    addu $s3, $zero, $zero
.L801B3854:
    lui $a0, %hi(DrawCatastropheExplosion)
    addiu $a0, $a0, %lo(DrawCatastropheExplosion)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s2, $v0, $v1
    lui $a0, 0x5555
    ori $a0, $a0, 0x5556
    sll $v1, $s3, 12
    mult $v1, $a0
    mfhi $a1
    lui $a0, 0xC00C
    ori $a0, $a0, 0xC1
    mult $v0, $a0
    addiu $s3, $s3, 0x1
    sra $v1, $v1, 31
    subu $a1, $a1, $v1
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 6
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addu $s1, $a1, $v0
    jal rsin
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lhu $a1, 0x0($s0)
    sra $v1, $v1, 12
    sh $zero, 0x6($s2)
    addu $a1, $a1, $v1
    jal rcos
     sh $a1, 0x4($s2)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lhu $v0, 0x4($s0)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x8($s2)
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801B3854
     nop
    addu $s3, $zero, $zero
    lui $s4, %hi(beam_end)
    addiu $s4, $s4, %lo(beam_end)
.L801B394C:
    lui $a0, %hi(DrawCatastropheFlame)
    addiu $a0, $a0, %lo(DrawCatastropheFlame)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s2, $v0, $v1
    addu $v1, $v0, $zero
    bgez $v1, .L801B3980
     sll $a0, $s3, 11
    addiu $v0, $v1, 0x7FF
.L801B3980:
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    jal func_80042DA8
     addu $s1, $a0, $v0
    lui $v1, 0x5D9F
    ori $v1, $v1, 0x7391
    addu $s0, $v0, $zero
    mult $s0, $v1
    addu $a0, $s1, $zero
    sra $v0, $s0, 31
    mfhi $v1
    sra $v1, $v1, 8
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $s0, $s0, $v0
    jal rsin
     addiu $s0, $s0, 0x1F4
    mult $v0, $s0
    lhu $v1, 0x0($s4)
    addu $a0, $s1, $zero
    sh $zero, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s2)
    mult $v0, $s0
    lhu $v1, 0x4($s4)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x8($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B3A30
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0x1FFF
.L801B3A30:
    sra $v0, $v0, 13
    sll $v0, $v0, 13
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x4000
    jal func_80042DA8
     sh $v0, 0x14($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x32
    sh $v0, 0xE($s2)
    slti $v0, $s3, 0x2
    bne $v0, $zero, .L801B394C
     nop
.L801B3A90:
    lui $a0, %hi(catastrophe_muzzle)
    addiu $a0, $a0, %lo(catastrophe_muzzle)
    lui $a1, %hi(beam_end)
    addiu $a1, $a1, %lo(beam_end)
    lui $s0, %hi(catastrophe_beam_world)
    addiu $s0, $s0, %lo(catastrophe_beam_world)
    jal AimCatastropheBeam
     addu $a2, $s0, $zero
    lui $v1, 0x14F8
    ori $v1, $v1, 0xB589
    sll $v0, $v0, 12
    mult $v0, $v1
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    lui $s0, %hi(catastrophe_beam_screen)
    addiu $s0, $s0, %lo(catastrophe_beam_screen)
    lui $s1, %hi(catastrophe_beam_scale)
    addiu $s1, $s1, %lo(catastrophe_beam_scale)
    ori $v1, $zero, 0xD00
    sra $v0, $v0, 31
    sw $v1, 0x0($s1)
    mfhi $v1
    sra $v1, $v1, 10
    subu $v1, $v1, $v0
    lui $at, %hi(D_801C86E4)
    sw $v1, %lo(D_801C86E4)($at)
    jal CompMatrix
     addu $a2, $s0, $zero
    jal OrthonormalizeFromSecondColumn
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal ScaleMatrix
     addu $a1, $s1, $zero
    j .L801B3B28
     nop
.L801B3B20:
    j .L801B3CC8
     sh $v0, 0x0($s5)
.L801B3B28:
    lui $s0, %hi(catastrophe_beam_screen)
    addiu $s0, $s0, %lo(catastrophe_beam_screen)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(catastrophe_beam_request)
    addiu $a0, $a0, %lo(catastrophe_beam_request)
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
    bne $v1, $zero, .L801B3CC8
     nop
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6D
    beq $v0, $zero, .L801B3CC8
     addu $s3, $zero, $zero
    lui $s0, 0x576
    ori $s0, $s0, 0x19F1
.L801B3BA8:
    lui $a0, %hi(DrawCatastropheStreak)
    addiu $a0, $a0, %lo(DrawCatastropheStreak)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s2, $v0, $v1
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x5DC
    sh $v0, 0xC($s2)
    jal func_80042DA8
     sh $v0, 0x4($s2)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $s1, $v0, 0x1F4
    ori $v0, $zero, 0x30D4
    subu $v1, $v0, $s1
    ori $v0, $zero, 0x3E8
    beq $v1, $v0, .L801B3CA0
     addiu $s3, $s3, 0x1
    jal func_80042DA8
     nop
    ori $v1, $zero, 0x2CEC
    subu $v1, $v1, $s1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B3C7C
     nop
    break 7
.L801B3C7C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B3C94
     lui $at, 0x8000
    bne $v0, $at, .L801B3C94
     nop
    break 6
.L801B3C94:
    mfhi $v1
    nop
    addiu $v1, $v1, 0x3E8
.L801B3CA0:
    sh $v1, 0x6($s2)
    lhu $v0, 0x6($s2)
    sh $zero, 0x10($s2)
    sh $zero, 0x8($s2)
    sh $v0, 0x6($s2)
    addu $v0, $v0, $s1
    sh $v0, 0xE($s2)
    slti $v0, $s3, 0x5
    bne $v0, $zero, .L801B3BA8
     nop
.L801B3CC8:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
