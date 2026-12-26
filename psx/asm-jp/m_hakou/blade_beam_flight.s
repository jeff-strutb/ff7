# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hakou 801B11D0 RunBladeBeam
# WHAT IT DOES: Runs the flight of the first beam and its burst on the target.
# HOW: Frame 0 starts the beam at the actor with an eighth of the way to the target as its step. In frame 8 it is there: flashes of light are
#      started and either 50 puffs that spread and stop, or, when the beam is to split, 100 short lines that fly on evenly. A flag of the
#      battle makes the choice. In both cases the pieces fly in random directions, mostly upwards, at 200 to 799 units a frame. The battle is
#      told of the hit in the same frame, and the task ends after frame 20.
# Entry: nothing; the running draw task knows the two actors. Exit: the place of the target is kept for the smaller beams.
.section .text.RunBladeBeam, "ax", @progbits
.globl RunBladeBeam
RunBladeBeam:
    addiu $sp, $sp, -0x40
    sw $s2, 0x28($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x8
    sw $s6, 0x38($sp)
    lui $s6, 0x1F80
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    ori $s6, $s6, 0x10
    sw $s0, 0x20($sp)
    lui $s0, %hi(drawTasks)
    addiu $s0, $s0, %lo(drawTasks)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $s0
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s4, %hi(D_1F800004)
    sw $ra, 0x3C($sp)
    sw $s3, 0x2C($sp)
    bne $v0, $zero, .L801B17AC
     sw $s1, 0x24($sp)
    lh $v0, 0x2($s5)
    nop
    bne $v0, $zero, .L801B13B8
     nop
    lui $a0, %hi(DrawBladeBeam)
    addiu $a0, $a0, %lo(DrawBladeBeam)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lbu $a0, 0x5($s5)
    addu $s1, $v0, $s0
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
     addiu $a2, $s1, 0x8
    lbu $a0, 0x4($s5)
    lui $s0, %hi(blade_beam_hit_place)
    addiu $s0, $s0, %lo(blade_beam_hit_place)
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
     addu $a2, $s0, $zero
    lui $a1, %hi(blade_beam_split_start)
    addiu $a1, $a1, %lo(blade_beam_split_start)
    lwl $v0, 0x3($s0)
    lwr $v0, 0x0($s0)
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lh $v1, 0x0($s0)
    lh $v0, 0x8($s1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B1310
     nop
    addiu $v0, $v0, 0x7
.L801B1310:
    sra $v0, $v0, 3
    sh $v0, 0x10($s1)
    lui $v1, %hi(D_801B5E8E)
    lh $v1, %lo(D_801B5E8E)($v1)
    lh $v0, 0xA($s1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B1338
     nop
    addiu $v0, $v0, 0x7
.L801B1338:
    sra $v0, $v0, 3
    sh $v0, 0x12($s1)
    lui $v1, %hi(D_801B5E90)
    lh $v1, %lo(D_801B5E90)($v1)
    lh $v0, 0xC($s1)
    nop
    subu $v1, $v1, $v0
    bgez $v1, .L801B1360
     addiu $a0, $sp, 0x18
    addiu $v1, $v1, 0x7
.L801B1360:
    lhu $v0, 0x10($s1)
    sra $v1, $v1, 3
    sh $v1, 0x14($s1)
    subu $v0, $zero, $v0
    sh $v0, 0x18($sp)
    lhu $v0, 0x12($s1)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x1A($sp)
    lhu $v0, 0x14($s1)
    lui $a1, %hi(blade_beam_next_matrix)
    lw $a1, %lo(blade_beam_next_matrix)($a1)
    subu $v0, $zero, $v0
    jal BuildDirectionMatrix
     sh $v0, 0x1C($sp)
    lui $v1, %hi(blade_beam_next_matrix)
    lw $v1, %lo(blade_beam_next_matrix)($v1)
    nop
    addiu $v0, $v1, 0x20
    lui $at, %hi(blade_beam_next_matrix)
    sw $v0, %lo(blade_beam_next_matrix)($at)
    sw $v1, 0x18($s1)
.L801B13B8:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B1790
     ori $v0, $zero, 0x14
    lui $v0, %hi(hakou_actor_not_third_target)
    lbu $v0, %lo(hakou_actor_not_third_target)($v0)
    nop
    bne $v0, $zero, .L801B1578
     addu $s1, $zero, $zero
    addu $s3, $zero, $zero
.L801B13E0:
    lui $v0, %hi(blade_beam_pieces)
    addiu $v0, $v0, %lo(blade_beam_pieces)
    jal func_80042BE0
     addu $s0, $s3, $v0
    andi $v0, $v0, 0x1
    addiu $v0, $v0, 0x1
    jal func_80042BE0
     sh $v0, 0x0($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1410
     addiu $s3, $s3, 0x14
    addiu $v0, $v1, 0xFFF
.L801B1410:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x2000
    sh $v0, 0x2($s0)
    lui $a1, %hi(blade_beam_hit_place)
    addiu $a1, $a1, %lo(blade_beam_hit_place)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    sh $zero, %lo(D_1F800000)($s4)
    jal func_80042BE0
     sh $zero, %lo(D_1F800002)($s4)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC8
    jal func_80042BE0
     sh $v0, %lo(D_1F800004)($s4)
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    addiu $s1, $s1, 0x1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
    jal func_80042BE0
     sh $v0, 0x0($s2)
    addu $a0, $s2, $zero
    addu $a1, $s6, $zero
    andi $v0, $v0, 0xFFF
    sh $v0, 0x2($s2)
    jal RotMatrixYXZ
     sh $zero, 0x4($s2)
    addu $a0, $s6, $zero
    addu $a1, $s4, $zero
    jal ApplyMatrixSV
     addiu $a2, $s0, 0xC
    slti $v0, $s1, 0x32
    bne $v0, $zero, .L801B13E0
     nop
    lui $a0, %hi(DrawBladeBeamPuffs)
    addiu $a0, $a0, %lo(DrawBladeBeamPuffs)
    jal StartDrawTask
     nop
    lui $a0, %hi(StartBladeBeamFlashes)
    addiu $a0, $a0, %lo(StartBladeBeamFlashes)
    jal StartDrawTask
     nop
    lui $s1, %hi(D_801625F4)
    addiu $s1, $s1, %lo(D_801625F4)
    sll $v0, $v0, 5
    lbu $a0, 0x4($s5)
    addu $a2, $v0, $s1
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
     nop
    j .L801B1728
     nop
.L801B1578:
    addu $s3, $zero, $zero
.L801B157C:
    lui $v0, %hi(blade_beam_pieces)
    addiu $v0, $v0, %lo(blade_beam_pieces)
    addu $s0, $s3, $v0
    lui $a1, %hi(blade_beam_hit_place)
    addiu $a1, $a1, %lo(blade_beam_hit_place)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    sh $zero, 0x0($s0)
    sh $zero, 0x2($s0)
    sh $zero, %lo(D_1F800000)($s4)
    jal func_80042BE0
     sh $zero, %lo(D_1F800002)($s4)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC8
    jal func_80042BE0
     sh $v0, %lo(D_1F800004)($s4)
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    addiu $s3, $s3, 0x14
    addiu $s1, $s1, 0x1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
    jal func_80042BE0
     sh $v0, 0x0($s2)
    addu $a0, $s2, $zero
    addu $a1, $s6, $zero
    andi $v0, $v0, 0xFFF
    sh $v0, 0x2($s2)
    jal RotMatrixYXZ
     sh $zero, 0x4($s2)
    addu $a0, $s6, $zero
    addu $a1, $s4, $zero
    jal ApplyMatrixSV
     addiu $a2, $s0, 0xC
    slti $v0, $s1, 0x64
    bne $v0, $zero, .L801B157C
     nop
    lui $a0, %hi(DrawBladeBeamSparks)
    addiu $a0, $a0, %lo(DrawBladeBeamSparks)
    jal StartDrawTask
     nop
    lbu $a0, 0x4($s5)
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
     addu $a2, $s4, $zero
    lui $a0, %hi(StartBladeBeamFlashes)
    addiu $a0, $a0, %lo(StartBladeBeamFlashes)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lwl $v1, %lo(D_1F800003)($s4)
    lwr $v1, %lo(D_1F800000)($s4)
    lwl $a0, %lo(D_1F800007)($s4)
    lwr $a0, %lo(D_1F800004)($s4)
    lui $at, %hi(D_801625F7)
    addiu $at, $at, %lo(D_801625F7)
    addu $at, $at, $v0
    swl $v1, 0x0($at)
    lui $at, %hi(D_801625F4)
    addiu $at, $at, %lo(D_801625F4)
    addu $at, $at, $v0
    swr $v1, 0x0($at)
    lui $at, %hi(D_801625FB)
    addiu $at, $at, %lo(D_801625FB)
    addu $at, $at, $v0
    swl $a0, 0x0($at)
    lui $at, %hi(D_801625F8)
    addiu $at, $at, %lo(D_801625F8)
    addu $at, $at, $v0
    swr $a0, 0x0($at)
.L801B1728:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B1790
     ori $v0, $zero, 0x14
    lbu $a0, 0x4($s5)
    jal ShowTargetHit
     nop
    lbu $v1, 0x4($s5)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    jal GetSoundPan
     addu $a0, $a0, $v0
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1B
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x14
.L801B1790:
    bne $v1, $v0, .L801B179C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B179C:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B17AC:
    lw $ra, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_hakou 801B17D8 RunBladeBeamSplit
# WHAT IT DOES: Runs the flight of one smaller beam and tells the battle of its hit.
# HOW: Frame 0 starts the beam where the first one ended, with an eighth of the way to its target as its step. Frame 8 is the hit; after frame
#      20 the effect counts as over.
# Entry: nothing; the running draw task knows the target. Exit: the flag that the effect is over.
.section .text.RunBladeBeamSplit, "ax", @progbits
.globl RunBladeBeamSplit
RunBladeBeamSplit:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x30
    sw $s0, 0x20($sp)
    lui $s0, %hi(drawTasks)
    addiu $s0, $s0, %lo(drawTasks)
    sw $ra, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B19B0
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B1964
     nop
    lui $a0, %hi(DrawBladeBeam)
    addiu $a0, $a0, %lo(DrawBladeBeam)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lui $a1, %hi(blade_beam_split_start)
    addiu $a1, $a1, %lo(blade_beam_split_start)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0xB($s1)
    swr $v0, 0x8($s1)
    swl $v1, 0xF($s1)
    swr $v1, 0xC($s1)
    lbu $a0, 0x4($s2)
    lui $s0, %hi(blade_beam_split_hit_place)
    addiu $s0, $s0, %lo(blade_beam_split_hit_place)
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
     addu $a2, $s0, $zero
    lh $v1, 0x0($s0)
    lh $v0, 0x8($s1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B18BC
     nop
    addiu $v0, $v0, 0x7
.L801B18BC:
    sra $v0, $v0, 3
    sh $v0, 0x10($s1)
    lui $v1, %hi(D_801B5E96)
    lh $v1, %lo(D_801B5E96)($v1)
    lh $v0, 0xA($s1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B18E4
     nop
    addiu $v0, $v0, 0x7
.L801B18E4:
    sra $v0, $v0, 3
    sh $v0, 0x12($s1)
    lui $v1, %hi(D_801B5E98)
    lh $v1, %lo(D_801B5E98)($v1)
    lh $v0, 0xC($s1)
    nop
    subu $v1, $v1, $v0
    bgez $v1, .L801B190C
     addiu $a0, $sp, 0x18
    addiu $v1, $v1, 0x7
.L801B190C:
    lhu $v0, 0x10($s1)
    sra $v1, $v1, 3
    sh $v1, 0x14($s1)
    subu $v0, $zero, $v0
    sh $v0, 0x18($sp)
    lhu $v0, 0x12($s1)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x1A($sp)
    lhu $v0, 0x14($s1)
    lui $a1, %hi(blade_beam_next_matrix)
    lw $a1, %lo(blade_beam_next_matrix)($a1)
    subu $v0, $zero, $v0
    jal BuildDirectionMatrix
     sh $v0, 0x1C($sp)
    lui $v1, %hi(blade_beam_next_matrix)
    lw $v1, %lo(blade_beam_next_matrix)($v1)
    nop
    addiu $v0, $v1, 0x20
    lui $at, %hi(blade_beam_next_matrix)
    sw $v0, %lo(blade_beam_next_matrix)($at)
    sw $v1, 0x18($s1)
.L801B1964:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B1988
     ori $v0, $zero, 0x14
    lbu $a0, 0x4($s2)
    jal ShowTargetHit
     nop
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x14
.L801B1988:
    bne $v1, $v0, .L801B19A0
     ori $v0, $zero, 0x1
    lui $at, %hi(blade_beam_over)
    sw $v0, %lo(blade_beam_over)($at)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B19A0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B19B0:
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_hakou 801B19CC WaitForBladeBeam
# WHAT IT DOES: Waits 30 frames and then sends the beam off.
# HOW: In the 30th frame the task of the flight is started for the same two actors, this task ends and the sound is played.
# Entry: nothing; the running draw task knows the two actors. Exit: nothing.
.section .text.WaitForBladeBeam, "ax", @progbits
.globl WaitForBladeBeam
WaitForBladeBeam:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(drawTasks)
    addiu $s1, $s1, %lo(drawTasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1A94
     addu $s0, $v0, $s1
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1A94
     nop
    lui $a0, %hi(RunBladeBeam)
    addiu $a0, $a0, %lo(RunBladeBeam)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lbu $v1, 0x4($s0)
    addu $v0, $v0, $s1
    sb $v1, 0x4($v0)
    lbu $v1, 0x5($s0)
    nop
    sb $v1, 0x5($v0)
    lbu $v1, 0x5($s0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    jal GetSoundPan
     addu $a0, $a0, $v0
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x173
.L801B1A94:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hakou 801B1AAC StartBladeBeamSplitOnTarget
# WHAT IT DOES: Starts the task of one smaller beam.
# HOW: The first target takes the place of the attacker.
# Entry: the target. Exit: nothing.
.section .text.StartBladeBeamSplitOnTarget, "ax", @progbits
.globl StartBladeBeamSplitOnTarget
StartBladeBeamSplitOnTarget:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunBladeBeamSplit)
    addiu $a0, $a0, %lo(RunBladeBeamSplit)
    sw $ra, 0x14($sp)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $v0, $v0, $v1
    sb $s0, 0x4($v0)
    lui $v1, %hi(blade_beam_first_target)
    lbu $v1, %lo(blade_beam_first_target)($v1)
    nop
    sb $v1, 0x5($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hakou 801B1B04 BladeBeamPacketTask
# WHAT IT DOES: Gives Blade Beam a fresh buffer for its drawing packets each frame.
# HOW: Two buffers in turn, one for each picture that is built. Goes on until the effect counts as over and no effect task runs any more.
# Entry: nothing; the frame of the running draw task says which buffer. Exit: the packet pointer.
.section .text.BladeBeamPacketTask, "ax", @progbits
.globl BladeBeamPacketTask
BladeBeamPacketTask:
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $a0, %hi(blade_beam_packet_buffers)
    addiu $a0, $a0, %lo(blade_beam_packet_buffers)
    sll $v0, $v0, 5
    addu $a1, $v0, $v1
    lh $v0, 0x2($a1)
    lhu $v1, 0x2($a1)
    sll $v0, $v0, 16
    xori $v1, $v1, 0x1
    sh $v1, 0x2($a1)
    lui $v1, %hi(blade_beam_over)
    lw $v1, %lo(blade_beam_over)($v1)
    addu $v0, $v0, $a0
    lui $at, %hi(blade_beam_packet_pointer)
    sw $v0, %lo(blade_beam_packet_pointer)($at)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B1B70
     nop
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    bne $v0, $zero, .L801B1B70
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($a1)
.L801B1B70:
    jr $ra
     nop

# @routine m_hakou 801B1B78 StartBladeBeam
# WHAT IT DOES: Starts the first beam of Blade Beam.
# HOW: Loads the textures and starts the task of the packet buffers. Only the first actor of the mask is taken as the target, and it is
#      remembered as the place the smaller beams start from. The list of matrices is set back to its beginning.
# Entry: the mask of the targets, the attacker. Exit: the first target, the task of the buffers, the flags.
.section .text.StartBladeBeam, "ax", @progbits
.globl StartBladeBeam
StartBladeBeam:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(blade_beam_textures)
    addiu $a0, $a0, %lo(blade_beam_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    sw $ra, 0x1C($sp)
    jal EffectTexturesLoad
     sw $s0, 0x10($sp)
    lui $a0, %hi(BladeBeamPacketTask)
    addiu $a0, $a0, %lo(BladeBeamPacketTask)
    jal StartDrawTask
     addu $s0, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $v0, $v0, $v1
    lui $at, %hi(blade_beam_packet_task)
    sw $v0, %lo(blade_beam_packet_task)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(blade_beam_over)
    sw $zero, %lo(blade_beam_over)($at)
    lui $at, %hi(blade_beam_is_first)
    sw $v0, %lo(blade_beam_is_first)($at)
    srav $v0, $s1, $s0
.L801B1BEC:
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B1C08
     nop
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B1BEC
     srav $v0, $s1, $s0
.L801B1C08:
    lui $a0, %hi(WaitForBladeBeam)
    addiu $a0, $a0, %lo(WaitForBladeBeam)
    lui $at, %hi(blade_beam_first_target)
    sw $s0, %lo(blade_beam_first_target)($at)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $v0, $v0, $v1
    sb $s0, 0x4($v0)
    sb $s2, 0x5($v0)
    lui $v0, %hi(blade_beam_matrices)
    addiu $v0, $v0, %lo(blade_beam_matrices)
    lui $at, %hi(blade_beam_next_matrix)
    sw $v0, %lo(blade_beam_next_matrix)($at)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hakou 801B1C64 StartBladeBeamSplit
# WHAT IT DOES: Starts a smaller beam from the first target to every other target.
# HOW: When the attacker is among the targets nothing is shown and the effect counts as over. The first target is given as the actor the
#      beams come from.
# Entry: the mask of the targets, the attacker. Exit: the flags, the mask.
.section .text.StartBladeBeamSplit, "ax", @progbits
.globl StartBladeBeamSplit
StartBladeBeamSplit:
    addiu $sp, $sp, -0x18
    srav $a1, $a0, $a1
    andi $a1, $a1, 0x1
    beq $a1, $zero, .L801B1C8C
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x1
    lui $at, %hi(blade_beam_over)
    sw $v0, %lo(blade_beam_over)($at)
    j .L801B1D14
     nop
.L801B1C8C:
    lui $v0, %hi(blade_beam_matrices)
    addiu $v0, $v0, %lo(blade_beam_matrices)
    lui $a1, %hi(blade_beam_first_target)
    lw $a1, %lo(blade_beam_first_target)($a1)
    lui $a3, %hi(StartBladeBeamSplitOnTarget)
    addiu $a3, $a3, %lo(StartBladeBeamSplitOnTarget)
    lui $at, %hi(blade_beam_is_first)
    sw $zero, %lo(blade_beam_is_first)($at)
    lui $at, %hi(blade_beam_next_matrix)
    sw $v0, %lo(blade_beam_next_matrix)($at)
    lui $at, %hi(blade_beam_split_targets)
    sw $a0, %lo(blade_beam_split_targets)($at)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lui $v1, %hi(blade_beam_first_target)
    lw $v1, %lo(blade_beam_first_target)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    jal GetSoundPan
     addu $a0, $a0, $v0
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A3
    jal MagicNothing
     nop
.L801B1D14:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
