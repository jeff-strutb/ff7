# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_chi 801B0140 RunBloodfest
# WHAT IT DOES: Runs the ten blows.
# HOW: When a blow begins, by a table of frames, the attacker is put on a circle round the next target of the list, at a random angle and
#      turned to it, and its weapon part starts a trail that lasts until the next blow. A second table gives the frame of
#      the hit: then the battle is told, the picture of the hit starts at the target's middle and the sound is played.
#      Frame 130 gives the stage its light back.
# Entry: nothing; the running task holds the attacker. Exit: nothing.
.section .text.RunBloodfest, "ax", @progbits
.globl RunBloodfest
RunBloodfest:
    addiu $sp, $sp, -0x48
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B05F0
     addu $s3, $v0, $v1
    lui $a0, %hi(bloodfest_blow)
    lh $a0, %lo(bloodfest_blow)($a0)
    nop
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B04C0
     sll $v0, $a0, 1
    lh $v1, 0x2($s3)
    lui $at, %hi(bloodfest_blow_frames)
    addiu $at, $at, %lo(bloodfest_blow_frames)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    lui $s5, %hi(bloodfest_blow_frames)
    addiu $s5, $s5, %lo(bloodfest_blow_frames)
    bne $v1, $v0, .L801B04C0
     nop
    lhu $v0, 0x1E($s3)
    nop
    lui $at, %hi(bloodfest_attacker)
    sh $v0, %lo(bloodfest_attacker)($at)
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $a0
    lbu $a1, 0x0($at)
    lui $s6, %hi(D_80151E48)
    addiu $s6, $s6, %lo(D_80151E48)
    addu $a0, $a1, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $s6
    lhu $v1, 0x0($v0)
    lui $s4, %hi(bloodfest_work_place)
    addiu $s4, $s4, %lo(bloodfest_work_place)
    sh $v1, 0x0($s4)
    lhu $v1, 0x2($v0)
    nop
    lui $at, %hi(D_801B806A)
    sh $v1, %lo(D_801B806A)($at)
    lhu $v0, 0x4($v0)
    lui $at, %hi(bloodfest_target)
    sh $a1, %lo(bloodfest_target)($at)
    jal func_80042BE0
     sh $v0, 0x4($s4)
    bgez $v0, .L801B0250
     addu $s2, $v0, $zero
    addiu $s2, $v0, 0xFFF
.L801B0250:
    sra $s2, $s2, 12
    sll $s2, $s2, 12
    subu $s2, $v0, $s2
    sll $s1, $s2, 16
    sra $s1, $s1, 16
    lui $a1, %hi(bloodfest_target)
    lh $a1, %lo(bloodfest_target)($a1)
    addu $a0, $s1, $zero
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $s0, 0x0($at)
    jal rsin
     addiu $s0, $s0, 0x5DC
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    mult $v0, $s0
    addu $a0, $s1, $zero
    lui $s1, %hi(bloodfest_strike_place)
    addiu $s1, $s1, %lo(bloodfest_strike_place)
    lui $at, %hi(D_801B8072)
    sh $zero, %lo(D_801B8072)($at)
    lhu $v1, 0x0($s4)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($s4)
    jal rcos
     sh $v1, 0x0($s1)
    mult $v0, $s0
    lhu $v1, 0x4($s4)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s4)
    lui $at, %hi(D_801B8074)
    sh $v1, %lo(D_801B8074)($at)
    lh $a0, 0x1E($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lhu $v1, 0x0($s1)
    addu $v0, $v0, $s6
    sh $v1, 0x0($v0)
    lh $a0, 0x1E($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(D_801B8072)
    lhu $v1, %lo(D_801B8072)($v1)
    addu $v0, $v0, $s6
    sh $v1, 0x2($v0)
    lh $a0, 0x1E($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(D_801B8074)
    lhu $v1, %lo(D_801B8074)($v1)
    addu $v0, $v0, $s6
    sh $v1, 0x4($v0)
    lh $a0, 0x1E($s3)
    addiu $a3, $s6, -0x8
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    sh $zero, 0x0($v0)
    lh $a0, 0x1E($s3)
    ori $a1, $zero, 0xC8
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    sh $s2, 0x2($v0)
    lh $a0, 0x1E($s3)
    lui $a2, 0x20
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lui $a0, %hi(bloodfest_blow)
    lh $a0, %lo(bloodfest_blow)($a0)
    lui $a3, %hi(bloodfest_attacker)
    lh $a3, %lo(bloodfest_attacker)($a3)
    ori $a2, $a2, 0x8020
    sh $zero, 0x4($v0)
    sll $a0, $a0, 1
    addu $t0, $a0, $s5
    lui $at, %hi(bloodfest_hit_frames)
    addiu $at, $at, %lo(bloodfest_hit_frames)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lhu $v1, 0x0($t0)
    addu $a0, $s5, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(bloodfest_hit_countdown)
    sh $v0, %lo(bloodfest_hit_countdown)($at)
    sll $v0, $a3, 1
    addu $v0, $v0, $a3
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a3
    sll $v1, $v1, 2
    lh $v0, 0x2($a0)
    lh $a0, 0x0($t0)
    lui $at, %hi(D_80151D11)
    addiu $at, $at, %lo(D_80151D11)
    addu $at, $at, $v1
    lbu $a3, 0x0($at)
    subu $v0, $v0, $a0
    sw $v0, 0x10($sp)
    addiu $v0, $s6, 0xC
    addu $v1, $v1, $v0
    sll $a0, $a3, 1
    addu $a0, $a0, $a3
    sll $a0, $a0, 2
    addu $a0, $a0, $a3
    sll $a0, $a0, 2
    addu $a0, $v1, $a0
    jal StartWeaponTrail
     ori $a3, $zero, 0x4
.L801B04C0:
    lui $v0, %hi(bloodfest_hit_countdown)
    lh $v0, %lo(bloodfest_hit_countdown)($v0)
    nop
    blez $v0, .L801B05C0
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
    lui $at, %hi(bloodfest_hit_countdown)
    sh $v0, %lo(bloodfest_hit_countdown)($at)
    sll $v0, $v0, 16
    bne $v0, $zero, .L801B05C0
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0xA
    lui $v1, %hi(bloodfest_target)
    lhu $v1, %lo(bloodfest_target)($v1)
    lui $a1, %hi(bloodfest_blow)
    lhu $a1, %lo(bloodfest_blow)($a1)
    lui $a0, %hi(UpdateBloodfestBurst)
    addiu $a0, $a0, %lo(UpdateBloodfestBurst)
    sh $v1, 0x0($v0)
    jal StartEffectTask
     sh $a1, 0x10($v0)
    sll $v0, $v0, 5
    lui $a2, %hi(D_80162D78)
    addiu $a2, $a2, %lo(D_80162D78)
    lui $a0, %hi(bloodfest_target)
    lh $a0, %lo(bloodfest_target)($a0)
    addu $a2, $v0, $a2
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
    lui $a0, %hi(bloodfest_strike_place)
    addiu $a0, $a0, %lo(bloodfest_strike_place)
    ori $v0, $zero, 0x21
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal GetSoundPan
     nop
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x159
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    ori $v0, $zero, 0x142
    lui $at, %hi(sound_third_value)
    sw $v0, %lo(sound_third_value)($at)
    jal RunSoundCommand
     nop
    lui $v0, %hi(bloodfest_blow)
    lhu $v0, %lo(bloodfest_blow)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(bloodfest_blow)
    sh $v0, %lo(bloodfest_blow)($at)
.L801B05C0:
    lhu $v0, 0x2($s3)
    ori $v1, $zero, 0x82
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B05F0
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B05F0:
    lw $ra, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_chi 801B061C StartBloodfestTask
# WHAT IT DOES: Starts Bloodfest.
# HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, finds the middle of the targets, starts the blows
#      and turns the stage dark red.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartBloodfestTask, "ax", @progbits
.globl StartBloodfestTask
StartBloodfestTask:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(BloodfestPacketBufferTask)
    addiu $a0, $a0, %lo(BloodfestPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(bloodfest_textures)
    addiu $a0, $a0, %lo(bloodfest_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $a1, %hi(bloodfest_centre)
    addiu $a1, $a1, %lo(bloodfest_centre)
    lui $at, %hi(bloodfest_targets)
    sh $a0, %lo(bloodfest_targets)($at)
    jal GetTargetsCentre
     nop
    lui $a0, %hi(RunBloodfest)
    addiu $a0, $a0, %lo(RunBloodfest)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x1000
    sll $v0, $v0, 5
    lui $at, %hi(D_80162D92)
    addiu $at, $at, %lo(D_80162D92)
    addu $at, $at, $v0
    sh $s1, 0x0($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
