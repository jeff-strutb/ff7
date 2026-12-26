# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lamu 801B2FF0 FindRamuhStaffTip
# WHAT IT DOES: Finds the tip of the summon's staff.
# HOW: A place fixed to the part that holds the staff goes through that part's matrix, and from there back into the summon's own space.
# Entry: nothing. Exit: the place in ramuh_staff_tip.
.section .text.FindRamuhStaffTip, "ax", @progbits
.globl FindRamuhStaffTip
FindRamuhStaffTip:
    addiu $sp, $sp, -0x50
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(D_80154650)
    addiu $a1, $a1, %lo(D_80154650)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x20
    sw $ra, 0x4C($sp)
    jal MakeMatrixRelative
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(ramuh_staff_tip_offset)
    addiu $a0, $a0, %lo(ramuh_staff_tip_offset)
    addiu $a1, $sp, 0x10
    jal RotTrans
     addiu $a2, $sp, 0x40
    lui $v1, %hi(D_801E826C)
    addiu $v1, $v1, %lo(D_801E826C)
    addiu $a0, $v1, -0x14
    addu $a1, $s0, $zero
    lw $v0, 0x10($sp)
    lw $v1, 0x0($v1)
    lui $a2, %hi(D_801E8270)
    lw $a2, %lo(D_801E8270)($a2)
    lui $a3, %hi(D_801E8274)
    lw $a3, %lo(D_801E8274)($a3)
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lw $v0, 0x14($sp)
    lw $v1, 0x18($sp)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0x14($sp)
    jal TransposeMatrix
     sw $v1, 0x18($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal ApplyMatrixLV
     addu $a2, $a1, $zero
    lhu $v0, 0x10($sp)
    lhu $v1, 0x14($sp)
    lhu $a0, 0x18($sp)
    lui $at, %hi(ramuh_staff_tip)
    sh $v0, %lo(ramuh_staff_tip)($at)
    lui $at, %hi(D_801E7AE6)
    sh $v1, %lo(D_801E7AE6)($at)
    lui $at, %hi(D_801E7AE8)
    sh $a0, %lo(D_801E7AE8)($at)
    lw $ra, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_lamu 801B30D0 ShakeRamuhTargets
# WHAT IT DOES: A task that shakes the targets from side to side.
# HOW: They move one way in one frame and the other way in the next.
# Entry: nothing; the running task's state is how far they move, and -1 ends it. Exit: nothing.
.section .text.ShakeRamuhTargets, "ax", @progbits
.globl ShakeRamuhTargets
ShakeRamuhTargets:
    addu $a2, $zero, $zero
    lui $a0, %hi(D_80151A4C)
    addiu $a0, $a0, %lo(D_80151A4C)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a3, %hi(ramuh_targets)
    lw $a3, %lo(ramuh_targets)($a3)
    sll $v0, $v0, 5
    addu $a1, $v0, $v1
.L801B30FC:
    srav $v0, $a3, $a2
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B3144
     nop
    lhu $v0, 0x2($a1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B3130
     nop
    lhu $v0, 0x0($a0)
    lhu $v1, 0x0($a1)
    j .L801B3140
     addu $v0, $v0, $v1
.L801B3130:
    lhu $v0, 0x0($a0)
    lhu $v1, 0x0($a1)
    nop
    subu $v0, $v0, $v1
.L801B3140:
    sh $v0, 0x0($a0)
.L801B3144:
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0xA
    bne $v0, $zero, .L801B30FC
     addiu $a0, $a0, 0xB9C
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3178
     nop
    lhu $v0, 0x2($a1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a1)
.L801B3178:
    jr $ra
     nop

# @routine m_lamu 801B3180 SetRamuhTargetShake
# WHAT IT DOES: Sets how strongly the targets shake.
# HOW: Starts the task that shakes them when there is none yet. The task's state is the strength.
# Entry: the strength; 0 ends the shaking. Exit: the task in ramuh_target_shake, 0 when it has ended.
.section .text.SetRamuhTargetShake, "ax", @progbits
.globl SetRamuhTargetShake
SetRamuhTargetShake:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $s0, $zero, .L801B31E0
     sw $ra, 0x14($sp)
    lui $v0, %hi(ramuh_target_shake)
    lw $v0, %lo(ramuh_target_shake)($v0)
    nop
    bne $v0, $zero, .L801B31D8
     nop
    lui $a0, %hi(ShakeRamuhTargets)
    addiu $a0, $a0, %lo(ShakeRamuhTargets)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(ramuh_target_shake)
    sw $v0, %lo(ramuh_target_shake)($at)
    lui $v0, %hi(ramuh_target_shake)
    lw $v0, %lo(ramuh_target_shake)($v0)
.L801B31D8:
    j .L801B3200
     sh $s0, 0x0($v0)
.L801B31E0:
    lui $v1, %hi(ramuh_target_shake)
    lw $v1, %lo(ramuh_target_shake)($v1)
    nop
    beq $v1, $zero, .L801B3200
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($v1)
    lui $at, %hi(ramuh_target_shake)
    sw $zero, %lo(ramuh_target_shake)($at)
.L801B3200:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lamu 801B3214 RunRamuhScene
# WHAT IT DOES: The timetable of the summon: starts every part of it at its frame.
# HOW: The frames are counted in sections, each taking its length from the count. The stage goes dark and lightning strikes; the storm begins, and
#      the rock rises while the camera shakes less and less. Behind a white screen the summon comes. Its staff begins to shine, the judgment bolts
#      and the sparks come, the targets shake, and at last each of them is hit and stands where it stood before.
# Entry: nothing; the running task counts the frames. Exit: the tasks it starts.
.section .text.RunRamuhScene, "ax", @progbits
.globl RunRamuhScene
RunRamuhScene:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x40
    sw $s1, 0x24($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B38C0
     addu $s4, $v0, $s1
    lui $s3, 0x1F80
    ori $s3, $s3, 0x8
    lh $s0, 0x2($s4)
    nop
    slti $v0, $s0, 0x4
    beq $v0, $zero, .L801B32A4
     lui $s5, %hi(D_1F800000)
    bne $s0, $zero, .L801B38B0
     ori $a0, $zero, 0x800
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    j .L801B38B0
     nop
.L801B32A4:
    addiu $s0, $s0, -0x4
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B3438
     nop
    bne $s0, $zero, .L801B3314
     andi $v0, $s0, 0x3
    lui $a0, %hi(DrawRamuhStrike)
    addiu $a0, $a0, %lo(DrawRamuhStrike)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s2, $v0, $s1
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x13A
    ori $a3, $zero, 0x13B
    ori $v0, $zero, 0xF
    sh $v0, 0x2($s2)
    ori $v0, $zero, 0x13C
    sh $zero, 0x8($s2)
    sh $zero, 0x6($s2)
    sh $zero, 0x4($s2)
    sh $zero, 0x10($s2)
    sh $zero, 0xE($s2)
    sh $zero, 0xC($s2)
    jal PlayEffectSound
     sw $v0, 0x10($sp)
    andi $v0, $s0, 0x3
.L801B3314:
    bne $v0, $zero, .L801B38B0
     nop
    lui $a0, %hi(DrawRamuhGroundSpark)
    addiu $a0, $a0, %lo(DrawRamuhGroundSpark)
    jal StartEffectTask
     lui $s0, 0x51EB
    sll $v0, $v0, 5
    jal func_80042DA8
     addu $s2, $v0, $s1
    ori $s0, $s0, 0x851F
    mult $v0, $s0
    sra $v1, $v0, 31
    lui $a1, %hi(ramuh_strike_place)
    lw $a1, %lo(ramuh_strike_place)($a1)
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a0, 0x0($a1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x32
    sh $a0, %lo(D_1F800000)($s5)
    lhu $v0, 0x2($a1)
    nop
    lui $at, %hi(D_1F800002)
    sh $v0, %lo(D_1F800002)($at)
    jal func_80042DA8
     nop
    mult $v0, $s0
    lui $s0, %hi(ramuh_scene_matrix)
    addiu $s0, $s0, %lo(ramuh_scene_matrix)
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 5
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    lui $a1, %hi(ramuh_strike_place)
    lw $a1, %lo(ramuh_strike_place)($a1)
    sll $v1, $v1, 2
    lhu $a1, 0x4($a1)
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x32
    lui $at, %hi(D_1F800004)
    sh $a1, %lo(D_1F800004)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    lui $a1, 0x1F80
    ori $a1, $a1, 0x8
    jal RotTrans
     addiu $a2, $sp, 0x18
    lhu $v0, 0x0($s3)
    nop
    sh $v0, 0x4($s2)
    lui $v0, %hi(D_1F80000C)
    lhu $v0, %lo(D_1F80000C)($v0)
    nop
    sh $v0, 0x6($s2)
    lui $v0, %hi(D_1F800010)
    lhu $v0, %lo(D_1F800010)($v0)
    j .L801B38B0
     sh $v0, 0x8($s2)
.L801B3438:
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L801B38B0
     addiu $s0, $s0, -0x5
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B3490
     nop
    bne $s0, $zero, .L801B38B0
     nop
    lui $a0, %hi(RunRamuhStorm)
    addiu $a0, $a0, %lo(RunRamuhStorm)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x13F
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x13D
    jal PlayEffectSound
     ori $a3, $zero, 0x13E
    j .L801B38B0
     nop
.L801B3490:
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B34D4
     nop
    bne $s0, $zero, .L801B38B0
     nop
    lui $a0, %hi(RunRamuhRock)
    addiu $a0, $a0, %lo(RunRamuhRock)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s2, $v0, $s1
    sh $zero, 0x0($s2)
    jal SetRamuhCameraShake
     ori $a0, $zero, 0x32
    j .L801B38B0
     nop
.L801B34D4:
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0x2D
    beq $v0, $zero, .L801B34FC
     nop
    bne $s0, $zero, .L801B38B0
     nop
    jal SetRamuhCameraShake
     ori $a0, $zero, 0x1E
    j .L801B38B0
     nop
.L801B34FC:
    addiu $s0, $s0, -0x2D
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B3538
     nop
    bne $s0, $zero, .L801B3520
     ori $v0, $zero, 0xE
    jal SetRamuhCameraShake
     ori $a0, $zero, 0xA
    ori $v0, $zero, 0xE
.L801B3520:
    bne $s0, $v0, .L801B38B0
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
    j .L801B38B0
     nop
.L801B3538:
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0x32
    beq $v0, $zero, .L801B35E8
     nop
    bne $s0, $zero, .L801B35C0
     ori $v0, $zero, 0xA
    jal SetRamuhCameraShake
     addu $a0, $zero, $zero
    jal FadeScreenFromWhite
     ori $a0, $zero, 0xA
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    lui $v1, %hi(D_801E826C)
    lhu $v1, %lo(D_801E826C)($v1)
    lui $a1, %hi(ramuh_strike_place)
    lw $a1, %lo(ramuh_strike_place)($a1)
    ori $a0, $zero, 0x22
    sh $v1, 0x4($v0)
    lhu $v1, 0x2($a1)
    ori $a2, $zero, 0x140
    sh $v1, 0x6($v0)
    lui $v1, %hi(D_801E8274)
    lhu $v1, %lo(D_801E8274)($v1)
    ori $a3, $zero, 0x141
    sh $v1, 0x8($v0)
    lui $v1, %hi(D_801E7ADA)
    lhu $v1, %lo(D_801E7ADA)($v1)
    ori $a1, $zero, 0x40
    xori $v1, $v1, 0x800
    sh $v1, 0x10($v0)
    ori $v0, $zero, 0x142
    jal PlayEffectSound
     sw $v0, 0x10($sp)
    ori $v0, $zero, 0xA
.L801B35C0:
    bne $s0, $v0, .L801B38B0
     ori $v0, $zero, 0x145
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x143
    jal PlayEffectSound
     ori $a3, $zero, 0x144
    j .L801B38B0
     nop
.L801B35E8:
    addiu $s0, $s0, -0x32
    slti $v0, $s0, 0x1E
    beq $v0, $zero, .L801B3620
     nop
    bne $s0, $zero, .L801B3610
     nop
    lui $v0, %hi(ramuh_staff_tip)
    addiu $v0, $v0, %lo(ramuh_staff_tip)
    lui $at, %hi(ramuh_strike_place)
    sw $v0, %lo(ramuh_strike_place)($at)
.L801B3610:
    jal FindRamuhStaffTip
     nop
    j .L801B38B0
     nop
.L801B3620:
    addiu $s0, $s0, -0x1E
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B3730
     nop
    jal FindRamuhStaffTip
     nop
    bne $s0, $zero, .L801B38B0
     nop
    lui $a0, %hi(DrawRamuhStaffBurst)
    addiu $a0, $a0, %lo(DrawRamuhStaffBurst)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s2, $v0, $s1
    lui $s0, %hi(ramuh_scene_matrix)
    addiu $s0, $s0, %lo(ramuh_scene_matrix)
    lui $v0, %hi(ramuh_staff_tip)
    lhu $v0, %lo(ramuh_staff_tip)($v0)
    lui $v1, %hi(D_801E7AE6)
    lhu $v1, %lo(D_801E7AE6)($v1)
    lui $a1, %hi(D_801E7AE8)
    lhu $a1, %lo(D_801E7AE8)($a1)
    sh $v0, %lo(D_1F800000)($s5)
    lui $at, %hi(D_1F800002)
    sh $v1, %lo(D_1F800002)($at)
    lui $at, %hi(D_1F800004)
    sh $a1, %lo(D_1F800004)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    lui $a1, 0x1F80
    ori $a1, $a1, 0x8
    jal RotTrans
     addiu $a2, $sp, 0x18
    lhu $v0, 0x0($s3)
    nop
    sh $v0, 0x4($s2)
    lui $v0, %hi(D_1F80000C)
    lhu $v0, %lo(D_1F80000C)($v0)
    nop
    sh $v0, 0x6($s2)
    lui $v0, %hi(D_1F800010)
    lhu $v0, %lo(D_1F800010)($v0)
    lui $a0, %hi(RunRamuhStaffGlow)
    addiu $a0, $a0, %lo(RunRamuhStaffGlow)
    jal StartEffectTask
     sh $v0, 0x8($s2)
    sll $v0, $v0, 5
    addu $s2, $v0, $s1
    ori $a0, $zero, 0x22
    lhu $v0, 0x0($s3)
    ori $a1, $zero, 0x40
    sh $v0, 0x4($s2)
    lui $v0, %hi(D_1F80000C)
    lhu $v0, %lo(D_1F80000C)($v0)
    ori $a2, $zero, 0x146
    sh $v0, 0x6($s2)
    lui $v0, %hi(D_1F800010)
    lhu $v0, %lo(D_1F800010)($v0)
    ori $a3, $zero, 0x147
    sh $v0, 0x8($s2)
    ori $v0, $zero, 0x148
    jal PlayEffectSound
     sw $v0, 0x10($sp)
    j .L801B38B0
     nop
.L801B3730:
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B3770
     nop
    bne $s0, $zero, .L801B38B0
     nop
    lui $a0, %hi(StartRamuhJudgmentBolts)
    addiu $a0, $a0, %lo(StartRamuhJudgmentBolts)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartRamuhScreenSparks)
    addiu $a0, $a0, %lo(StartRamuhScreenSparks)
    jal StartEffectTask
     nop
    j .L801B38B0
     nop
.L801B3770:
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0x1E
    beq $v0, $zero, .L801B37A0
     nop
    bne $s0, $zero, .L801B38B0
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    jal SetRamuhTargetShake
     ori $a0, $zero, 0x32
    j .L801B38B0
     nop
.L801B37A0:
    addiu $s0, $s0, -0x1E
    slti $v0, $s0, 0x14
    beq $v0, $zero, .L801B3898
     addu $a0, $zero, $zero
    bne $s0, $zero, .L801B38B0
     nop
    jal SetRamuhTargetShake
     addu $a0, $zero, $zero
    addu $s0, $zero, $zero
    lui $s3, %hi(ramuh_actor_places)
    addiu $s3, $s3, %lo(ramuh_actor_places)
    addu $s1, $zero, $zero
.L801B37D0:
    lui $v0, %hi(ramuh_targets)
    lw $v0, %lo(ramuh_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B387C
     nop
    lui $a0, %hi(DrawRamuhTargetShock)
    addiu $a0, $a0, %lo(DrawRamuhTargetShock)
    jal StartEffectTask
     nop
    lui $s2, %hi(D_8016297C)
    addiu $s2, $s2, %lo(D_8016297C)
    addu $a0, $s0, $zero
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s1
    lbu $a1, 0x0($at)
    sll $v0, $v0, 5
    jal GetActorBonePosition
     addu $a2, $v0, $s2
    jal ShowTargetHit
     addu $a0, $s0, $zero
    lwl $v0, 0x3($s3)
    lwr $v0, 0x0($s3)
    lwl $v1, 0x7($s3)
    lwr $v1, 0x4($s3)
    lui $at, %hi(D_80151A4F)
    addiu $at, $at, %lo(D_80151A4F)
    addu $at, $at, $s1
    swl $v0, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s1
    swr $v0, 0x0($at)
    lui $at, %hi(D_80151A53)
    addiu $at, $at, %lo(D_80151A53)
    addu $at, $at, $s1
    swl $v1, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $s1
    swr $v1, 0x0($at)
.L801B387C:
    addiu $s3, $s3, 0x8
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B37D0
     addiu $s1, $s1, 0xB9C
    j .L801B38B0
     nop
.L801B3898:
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    addiu $v0, $zero, -0x1
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
    sh $v0, 0x0($s4)
.L801B38B0:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B38C0:
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_lamu 801B38E8 StartRamuhScene
# WHAT IT DOES: Starts the summon Ramuh.
# HOW: Its space lies 5000 from the middle of the targets, on the caster's side, and is turned by that side. The places of the targets are
#      kept, for they will shake. One of two camera scripts is taken by chance.
# Entry: the targets, one bit each, and the caster. Exit: the summon's space, the tasks of the timetable and of the camera.
.section .text.StartRamuhScene, "ax", @progbits
.globl StartRamuhScene
StartRamuhScene:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(ramuh_textures)
    addiu $a0, $a0, %lo(ramuh_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $at, %hi(D_801E8270)
    sw $zero, %lo(D_801E8270)($at)
    lui $at, %hi(D_801E826C)
    sw $zero, %lo(D_801E826C)($at)
    lui $at, %hi(ramuh_targets)
    sw $a0, %lo(ramuh_targets)($at)
    jal GetTargetsCentre
     lui $a1, 0x1F80
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $v1, %hi(D_1F800004)
    lh $v1, %lo(D_1F800004)($v1)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801B399C
     addiu $v0, $v1, 0x1388
    lui $at, %hi(D_801E8274)
    sw $v0, %lo(D_801E8274)($at)
    ori $v0, $zero, 0x800
    lui $at, %hi(D_801E7ADA)
    sh $v0, %lo(D_801E7ADA)($at)
    j .L801B39B0
     nop
.L801B399C:
    addiu $v0, $v1, -0x1388
    lui $at, %hi(D_801E8274)
    sw $v0, %lo(D_801E8274)($at)
    lui $at, %hi(D_801E7ADA)
    sh $zero, %lo(D_801E7ADA)($at)
.L801B39B0:
    lui $a0, %hi(ramuh_scene_turn)
    addiu $a0, $a0, %lo(ramuh_scene_turn)
    lui $a1, %hi(ramuh_scene_matrix)
    addiu $a1, $a1, %lo(ramuh_scene_matrix)
    jal RotMatrixYXZ
     nop
    addu $a2, $zero, $zero
    lui $t0, %hi(ramuh_actor_places)
    addiu $t0, $t0, %lo(ramuh_actor_places)
    lui $a3, %hi(D_80151A4C)
    addiu $a3, $a3, %lo(D_80151A4C)
.L801B39DC:
    lui $v0, %hi(ramuh_targets)
    lw $v0, %lo(ramuh_targets)($v0)
    nop
    srav $v0, $v0, $a2
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B3A18
     addiu $a2, $a2, 0x1
    lwl $v0, 0x3($a3)
    lwr $v0, 0x0($a3)
    lwl $v1, 0x7($a3)
    lwr $v1, 0x4($a3)
    swl $v0, 0x3($t0)
    swr $v0, 0x0($t0)
    swl $v1, 0x7($t0)
    swr $v1, 0x4($t0)
.L801B3A18:
    addiu $t0, $t0, 0x8
    slti $v0, $a2, 0xA
    bne $v0, $zero, .L801B39DC
     addiu $a3, $a3, 0xB9C
    lui $a0, %hi(RunRamuhScene)
    addiu $a0, $a0, %lo(RunRamuhScene)
    jal StartEffectTask
     nop
    jal func_80042DA8
     nop
    andi $v0, $v0, 0x100
    lui $a0, %hi(ramuh_camera_script_other)
    addiu $a0, $a0, %lo(ramuh_camera_script_other)
    beq $v0, $zero, .L801B3A5C
     nop
    lui $a0, %hi(ramuh_camera_script_one)
    addiu $a0, $a0, %lo(ramuh_camera_script_one)
.L801B3A5C:
    lui $a1, %hi(ramuh_scene_matrix)
    addiu $a1, $a1, %lo(ramuh_scene_matrix)
    jal CameraScriptStart
     addu $a2, $s1, $zero
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    ori $v0, $v0, 0x8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
