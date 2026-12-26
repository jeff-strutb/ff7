# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_club2 801B2040 RunClubBeamStorm
# WHAT IT DOES: Runs the beam frame by frame.
# HOW: In each frame it works out the matrix that turns the rays towards the camera, seen from the middle between source and target. Frame 0 starts
#      ball, glow and lightning at the source, frame 6 five rays of each kind to random places round the target. Frames 10 to 49 start an explosion
#      each, and every odd frame from 15 to 39 a stone. Frame 55 tells the battle of the hit; the task ends in frame 60.
# Entry: nothing; the running task has the target's place, and in target how far round it things happen. Exit: the tasks it starts.
.section .text.RunClubBeamStorm, "ax", @progbits
.globl RunClubBeamStorm
RunClubBeamStorm:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x50
    sw $s3, 0x3C($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $s2, 0x38($sp)
    lui $s2, %hi(club_beam_source)
    addiu $s2, $s2, %lo(club_beam_source)
    sw $ra, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    lh $v1, 0x0($s2)
    sll $v0, $v0, 5
    addu $s4, $v0, $s3
    lh $v0, 0x4($s4)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(camera_eye)
    lh $v0, %lo(camera_eye)($v0)
    sra $v1, $v1, 1
    subu $v0, $v0, $v1
    lui $v1, %hi(D_801F0824)
    lh $v1, %lo(D_801F0824)($v1)
    addiu $a0, $sp, 0x10
    sw $zero, 0x14($sp)
    sw $v0, 0x10($sp)
    lh $v0, 0x8($s4)
    addu $a1, $a0, $zero
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80159100)
    lh $v0, %lo(D_80159100)($v0)
    sra $v1, $v1, 1
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x18($sp)
    lui $a0, %hi(club_beam_facing_axis)
    addiu $a0, $a0, %lo(club_beam_facing_axis)
    addiu $a1, $sp, 0x10
    addiu $s0, $sp, 0x20
    jal AngleBetweenVectors
     addu $a2, $s0, $zero
    addu $a0, $v0, $zero
    lui $a1, %hi(club_beam_ray_matrix)
    addiu $a1, $a1, %lo(club_beam_ray_matrix)
    jal BuildAxisAngleMatrix
     addu $a2, $s0, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2A80
     nop
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B237C
     nop
    lui $a0, %hi(DrawClubBeamLightning)
    addiu $a0, $a0, %lo(DrawClubBeamLightning)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s3
    lwl $v0, 0x3($s2)
    lwr $v0, 0x0($s2)
    lwl $v1, 0x7($s2)
    lwr $v1, 0x4($s2)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    jal func_80042BE0
     sh $zero, 0x14($s1)
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    sra $v1, $v0, 31
    sh $zero, 0x18($s1)
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x40
    jal func_80042BE0
     sh $v0, 0x16($s1)
    lui $v1, 0x8D3D
    ori $v1, $v1, 0xCB09
    mult $v0, $v1
    ori $v1, $zero, 0x5B6
    sh $v1, 0x1C($s1)
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x2C
    sh $v0, 0x1A($s1)
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B237C
     nop
    lui $a0, %hi(DrawClubBeamGlow)
    addiu $a0, $a0, %lo(DrawClubBeamGlow)
    jal StartEffectTask
     lui $s0, 0x6666
    sll $v0, $v0, 5
    addu $s1, $v0, $s3
    lwl $v0, 0x3($s2)
    lwr $v0, 0x0($s2)
    lwl $v1, 0x7($s2)
    lwr $v1, 0x4($s2)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    ori $v0, $zero, 0xE0
    jal func_80042BE0
     sh $v0, 0x14($s1)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    ori $s0, $s0, 0x6667
    addiu $v1, $zero, -0x64
    sra $a0, $v0, 31
    sh $v1, 0x18($s1)
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x18
    subu $v0, $zero, $v0
    jal func_80042BE0
     sh $v0, 0x16($s1)
    mult $v0, $s0
    ori $v1, $zero, 0x560
    sh $v1, 0x1C($s1)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC
    sh $v0, 0x1A($s1)
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B237C
     nop
    lui $a0, %hi(DrawClubBeamBall)
    addiu $a0, $a0, %lo(DrawClubBeamBall)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s3
    lwl $v0, 0x3($s2)
    lwr $v0, 0x0($s2)
    lwl $v1, 0x7($s2)
    lwr $v1, 0x4($s2)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    ori $v0, $zero, 0x12
    jal func_80042BE0
     sh $v0, 0x14($s1)
    mult $v0, $s0
    ori $v1, $zero, 0x24
    sh $v1, 0x18($s1)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x24
    subu $v0, $zero, $v0
    jal func_80042BE0
     sh $v0, 0x16($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B2364
     sra $v0, $v0, 5
    addiu $v0, $v1, 0x1F
    sra $v0, $v0, 5
.L801B2364:
    sll $v0, $v0, 5
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x16
    sh $v0, 0x1A($s1)
    ori $v0, $zero, 0x53B
    sh $v0, 0x1C($s1)
.L801B237C:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L801B2594
     nop
    lh $s3, 0x1C($s4)
    addu $s2, $zero, $zero
    sll $s0, $s3, 1
.L801B2398:
    lui $a0, %hi(DrawClubBeamRay)
    addiu $a0, $a0, %lo(DrawClubBeamRay)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lui $a1, %hi(club_beam_source)
    addiu $a1, $a1, %lo(club_beam_source)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    lwl $v0, 0x7($s4)
    lwr $v0, 0x4($s4)
    lwl $v1, 0xB($s4)
    lwr $v1, 0x8($s4)
    swl $v0, 0xF($s1)
    swr $v0, 0xC($s1)
    swl $v1, 0x13($s1)
    swr $v1, 0x10($s1)
    jal func_80042BE0
     nop
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B2418
     nop
    break 7
.L801B2418:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B2430
     lui $at, 0x8000
    bne $v0, $at, .L801B2430
     nop
    break 6
.L801B2430:
    mfhi $v1
    lhu $v0, 0xC($s1)
    sh $zero, 0xE($s1)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0xC($s1)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B245C
     nop
    break 7
.L801B245C:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B2474
     lui $at, 0x8000
    bne $v0, $at, .L801B2474
     nop
    break 6
.L801B2474:
    mfhi $v1
    lhu $v0, 0x10($s1)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    sh $v0, 0x10($s1)
    slti $v0, $s2, 0x5
    bne $v0, $zero, .L801B2398
     nop
    addu $s2, $zero, $zero
.L801B2498:
    lui $a0, %hi(DrawClubBeamThinRay)
    addiu $a0, $a0, %lo(DrawClubBeamThinRay)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lui $a1, %hi(club_beam_source)
    addiu $a1, $a1, %lo(club_beam_source)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    lwl $v0, 0x7($s4)
    lwr $v0, 0x4($s4)
    lwl $v1, 0xB($s4)
    lwr $v1, 0x8($s4)
    swl $v0, 0xF($s1)
    swr $v0, 0xC($s1)
    swl $v1, 0x13($s1)
    swr $v1, 0x10($s1)
    jal func_80042BE0
     nop
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B2518
     nop
    break 7
.L801B2518:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B2530
     lui $at, 0x8000
    bne $v0, $at, .L801B2530
     nop
    break 6
.L801B2530:
    mfhi $v1
    lhu $v0, 0xC($s1)
    sh $zero, 0xE($s1)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0xC($s1)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B255C
     nop
    break 7
.L801B255C:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B2574
     lui $at, 0x8000
    bne $v0, $at, .L801B2574
     nop
    break 6
.L801B2574:
    mfhi $v1
    lhu $v0, 0x10($s1)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    sh $v0, 0x10($s1)
    slti $v0, $s2, 0x5
    bne $v0, $zero, .L801B2498
     nop
.L801B2594:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0xA
    sltiu $v0, $v0, 0x28
    beq $v0, $zero, .L801B2714
     nop
    ori $s5, $zero, 0xC80
    lhu $v0, 0x1C($s4)
    addu $s2, $zero, $zero
    sll $v0, $v0, 16
    sra $s0, $v0, 16
    sra $s3, $v0, 17
.L801B25C4:
    lui $a0, %hi(DrawClubBeamExplosion)
    addiu $a0, $a0, %lo(DrawClubBeamExplosion)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lwl $v0, 0x7($s4)
    lwr $v0, 0x4($s4)
    lwl $v1, 0xB($s4)
    lwr $v1, 0x8($s4)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    jal func_80042BE0
     nop
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B261C
     nop
    break 7
.L801B261C:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B2634
     lui $at, 0x8000
    bne $v0, $at, .L801B2634
     nop
    break 6
.L801B2634:
    mfhi $v1
    lhu $v0, 0x4($s1)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x4($s1)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B265C
     nop
    break 7
.L801B265C:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B2674
     lui $at, 0x8000
    bne $v0, $at, .L801B2674
     nop
    break 6
.L801B2674:
    mfhi $v1
    lhu $v0, 0x6($s1)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x6($s1)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B269C
     nop
    break 7
.L801B269C:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B26B4
     lui $at, 0x8000
    bne $v0, $at, .L801B26B4
     nop
    break 6
.L801B26B4:
    mfhi $v1
    lhu $v0, 0x8($s1)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x8($s1)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 11
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 9
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0xA00
    mult $s5, $v0
    mflo $v0
    sra $v0, $v0, 12
    blez $s2, .L801B25C4
     sh $v0, 0x1C($s1)
.L801B2714:
    lhu $v1, 0x2($s4)
    nop
    addiu $v0, $v1, -0xE
    sltiu $v0, $v0, 0x1A
    beq $v0, $zero, .L801B2A38
     andi $v0, $v1, 0x1
    beq $v0, $zero, .L801B2A38
     nop
    jal func_80042BE0
     nop
    addu $a1, $v0, $zero
    bgez $a1, .L801B274C
     addu $a2, $a1, $zero
    addiu $a2, $a1, 0x3
.L801B274C:
    lui $a0, 0x5555
    lhu $v1, 0x1C($s4)
    ori $a0, $a0, 0x5556
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    sra $v0, $a2, 2
    sll $v0, $v0, 2
    subu $v0, $a1, $v0
    addiu $s2, $v0, 0xC
    lui $a0, %hi(DrawClubBeamStone)
    addiu $a0, $a0, %lo(DrawClubBeamStone)
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $s3, $v0, 1
    jal StartEffectTask
     sll $s0, $v0, 2
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lui $a1, %hi(club_beam_source)
    addiu $a1, $a1, %lo(club_beam_source)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    sh $s2, 0xA($s1)
    lwl $v0, 0x7($s4)
    lwr $v0, 0x4($s4)
    lwl $v1, 0xB($s4)
    lwr $v1, 0x8($s4)
    swl $v0, 0xF($s1)
    swr $v0, 0xC($s1)
    swl $v1, 0x13($s1)
    swr $v1, 0x10($s1)
    jal func_80042BE0
     nop
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B2810
     nop
    break 7
.L801B2810:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B2828
     lui $at, 0x8000
    bne $v0, $at, .L801B2828
     nop
    break 6
.L801B2828:
    mfhi $v1
    lhu $v0, 0xC($s1)
    sh $zero, 0xE($s1)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0xC($s1)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B2854
     nop
    break 7
.L801B2854:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B286C
     lui $at, 0x8000
    bne $v0, $at, .L801B286C
     nop
    break 6
.L801B286C:
    mfhi $v1
    lh $a1, 0xC($s1)
    lh $v0, 0x4($s1)
    nop
    subu $a1, $a1, $v0
    div $zero, $a1, $s2
    bne $s2, $zero, .L801B2890
     nop
    break 7
.L801B2890:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B28A8
     lui $at, 0x8000
    bne $a1, $at, .L801B28A8
     nop
    break 6
.L801B28A8:
    mflo $a1
    lh $a0, 0xE($s1)
    lh $v0, 0x6($s1)
    nop
    subu $a0, $a0, $v0
    div $zero, $a0, $s2
    bne $s2, $zero, .L801B28CC
     nop
    break 7
.L801B28CC:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B28E4
     lui $at, 0x8000
    bne $a0, $at, .L801B28E4
     nop
    break 6
.L801B28E4:
    mflo $a0
    lhu $v0, 0x10($s1)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    sh $v0, 0x10($s1)
    lh $v1, 0x10($s1)
    lh $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    div $zero, $v1, $s2
    bne $s2, $zero, .L801B2918
     nop
    break 7
.L801B2918:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B2930
     lui $at, 0x8000
    bne $v1, $at, .L801B2930
     nop
    break 6
.L801B2930:
    mflo $v1
    lui $s0, 0x2AAA
    ori $s0, $s0, 0xAAAB
    sh $a1, 0xC($s1)
    sh $a0, 0xE($s1)
    jal func_80042BE0
     sh $v1, 0x10($s1)
    mult $v0, $s0
    sra $v1, $v0, 31
    sh $zero, 0x18($s1)
    sh $zero, 0x14($s1)
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x12($s1)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x30
    sh $v0, 0x16($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    jal func_80042BE0
     sh $v0, 0x1A($s1)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 11
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 9
    subu $v0, $v0, $a0
    addiu $s5, $v0, 0xA00
    sll $v1, $s5, 3
    subu $v1, $v1, $s5
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    sra $v0, $v0, 13
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B2A14
     nop
    break 7
.L801B2A14:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B2A2C
     lui $at, 0x8000
    bne $v0, $at, .L801B2A2C
     nop
    break 6
.L801B2A2C:
    mflo $v1
    sh $v0, 0x1C($s1)
    sh $v1, 0x1E($s1)
.L801B2A38:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x37
    bne $v1, $v0, .L801B2A58
     nop
    lui $a0, %hi(club_beam_target)
    lw $a0, %lo(club_beam_target)($a0)
    jal ShowTargetHit
     nop
.L801B2A58:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B2A70
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B2A70:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B2A80:
    lw $ra, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_club2 801B2AA8 StartClubBeamStorm
# WHAT IT DOES: Starts the beam at one target.
# HOW: Its reach is 672 more than the target's body, but at most 1900. Its source lies 504 above a part of the attacker.
# Entry: the target's number, the attacker's. Exit: the source is noted.
.section .text.StartClubBeamStorm, "ax", @progbits
.globl StartClubBeamStorm
StartClubBeamStorm:
    addiu $sp, $sp, -0x30
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s3, 0x24($sp)
    addu $s3, $a1, $zero
    lui $a0, %hi(RunClubBeamStorm)
    addiu $a0, $a0, %lo(RunClubBeamStorm)
    sw $ra, 0x28($sp)
    sw $s2, 0x20($sp)
    jal StartEffectTask
     sw $s1, 0x1C($sp)
    addu $a0, $s0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $s0, $v1, 5
    subu $s0, $s0, $v1
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addiu $s2, $s1, 0x4
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s2, $zero
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addiu $v1, $v0, 0x2A0
    slti $v0, $v1, 0x76D
    bne $v0, $zero, .L801B2B48
     addu $a0, $s3, $zero
    ori $v1, $zero, 0x76C
.L801B2B48:
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sh $v1, 0x1C($s1)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151D15)
    addiu $at, $at, %lo(D_80151D15)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    lui $a2, %hi(club_beam_source)
    addiu $a2, $a2, %lo(club_beam_source)
    jal GetActorBonePosition
     nop
    lui $v0, %hi(D_801F0822)
    lhu $v0, %lo(D_801F0822)($v0)
    nop
    addiu $v0, $v0, -0x1F8
    lui $at, %hi(D_801F0822)
    sh $v0, %lo(D_801F0822)($at)
    jal GetSoundPan
     addu $a0, $s2, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1D9
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_club2 801B2BD8 RunClubBeamStage
# WHAT IT DOES: A task that starts the beam when the card has reached the target, and darkens the stage for it.
# HOW: The stage goes to black from frame 78 to 90, stays black and comes back from frame 142 on. The beam starts in frame 90, the task ends in
#      frame 150.
# Entry: nothing; the running task counts the frames. Exit: the level of the stage's fade is set.
.section .text.RunClubBeamStage, "ax", @progbits
.globl RunClubBeamStage
RunClubBeamStage:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B2CE4
     addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x5A
    bne $v1, $v0, .L801B2C3C
     slti $v0, $v1, 0x4E
    lui $a0, %hi(club_beam_target)
    lw $a0, %lo(club_beam_target)($a0)
    lui $a1, %hi(club_beam_attacker)
    lw $a1, %lo(club_beam_attacker)($a1)
    jal StartClubBeamStorm
     nop
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x4E
.L801B2C3C:
    beq $v0, $zero, .L801B2C4C
     slti $v0, $v1, 0x5A
    j .L801B2CB0
     addu $v1, $zero, $zero
.L801B2C4C:
    beq $v0, $zero, .L801B2C94
     slti $v0, $v1, 0x8E
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lh $v0, 0x2($s0)
    nop
    addiu $v0, $v0, -0x4E
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $a0, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    j .L801B2CB0
     addu $v1, $v1, $v0
.L801B2C94:
    bne $v0, $zero, .L801B2CAC
     addiu $v0, $v1, -0x8E
    sll $v0, $v0, 9
    ori $v1, $zero, 0x1000
    j .L801B2CB0
     subu $v1, $v1, $v0
.L801B2CAC:
    ori $v1, $zero, 0x1000
.L801B2CB0:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x96
    bne $v0, $zero, .L801B2CCC
     addiu $v0, $zero, -0x1
    addu $v1, $zero, $zero
    sh $v0, 0x0($s0)
.L801B2CCC:
    lui $at, %hi(stage_fade_level)
    sh $v1, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B2CE4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
