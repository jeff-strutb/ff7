# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sdust 801B2D3C DrawStardustRayShadedSky
# WHAT IT DOES: Paints the sky with bands that get brighter towards the ground. Nothing known reaches it.
# HOW: Up to 70 bands of the same height, each as bright at its top as the one before at its bottom. A band that would end below row 170 is left out.
# Entry: what the colour grows by from band to band, the row of the first band, the height of a band. Exit: the packet pointer moves on.
.section .text.DrawStardustRayShadedSky, "ax", @progbits
.globl DrawStardustRayShadedSky
DrawStardustRayShadedSky:
    addu $t5, $a0, $zero
    lui $t1, %hi(stardust_ray_packet_pointer)
    lw $t1, %lo(stardust_ray_packet_pointer)($t1)
    addu $t0, $zero, $zero
    sll $a1, $a1, 16
    addiu $t2, $a1, 0x13F
    sll $a2, $a2, 16
    addu $t4, $zero, $zero
    lui $t9, 0xFFFF
    lui $t8, 0xAA
    lui $t7, 0xE0
    ori $t7, $t7, 0xE0E0
    lui $t3, 0xFF
    ori $t3, $t3, 0xFFFF
    lui $t6, 0xFF00
    addiu $a3, $t1, 0x7
.L801B2D7C:
    sw $a1, 0x1($a3)
    addu $a1, $a1, $a2
    sw $t2, 0x9($a3)
    and $v0, $a1, $t9
    sltu $v0, $t8, $v0
    beq $v0, $zero, .L801B2DA0
     addu $t2, $t2, $a2
    j .L801B2E18
     addu $t0, $t0, $t5
.L801B2DA0:
    sw $t0, 0x5($a3)
    sw $t0, -0x3($a3)
    addu $t0, $t0, $t5
    slt $v0, $t7, $t0
    sw $a1, 0x11($a3)
    beq $v0, $zero, .L801B2DC4
     sw $t2, 0x19($a3)
    lui $t0, 0xE0
    ori $t0, $t0, 0xE0E0
.L801B2DC4:
    ori $v0, $zero, 0x8
    sb $v0, -0x4($a3)
    ori $v0, $zero, 0x38
    sw $t0, 0x15($a3)
    sw $t0, 0xD($a3)
    sb $v0, 0x0($a3)
    addiu $a3, $a3, 0x24
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($t1)
    lw $v0, 0x406C($a0)
    and $v1, $v1, $t6
    and $v0, $v0, $t3
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    and $v1, $t1, $t3
    lw $v0, 0x406C($a0)
    addiu $t1, $t1, 0x24
    and $v0, $v0, $t6
    or $v0, $v0, $v1
    sw $v0, 0x406C($a0)
.L801B2E18:
    addiu $t4, $t4, 0x1
    slti $v0, $t4, 0x46
    bne $v0, $zero, .L801B2D7C
     nop
    lui $at, %hi(stardust_ray_packet_pointer)
    sw $t1, %lo(stardust_ray_packet_pointer)($at)
    jr $ra
     nop

# @routine m_sdust 801B2E38 DrawStardustRayPlainSky
# WHAT IT DOES: Paints the sky in one shade of grey. Nothing known reaches it.
# HOW: 42 bands of four rows from the top of the screen down.
# Entry: the brightness. Exit: the packet pointer moves on.
.section .text.DrawStardustRayPlainSky, "ax", @progbits
.globl DrawStardustRayPlainSky
DrawStardustRayPlainSky:
    lui $a2, %hi(stardust_ray_packet_pointer)
    lw $a2, %lo(stardust_ray_packet_pointer)($a2)
    addu $t1, $zero, $zero
    ori $t0, $zero, 0x13F
    lui $t5, 0x4
    sll $v0, $a0, 16
    sll $v1, $a0, 8
    or $v0, $v0, $v1
    or $a3, $v0, $a0
    addu $t3, $zero, $zero
    ori $t7, $zero, 0x8
    ori $t6, $zero, 0x38
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $t4, 0xFF00
    addiu $a1, $a2, 0x7
.L801B2E78:
    sw $t1, 0x1($a1)
    addu $t1, $t1, $t5
    sw $t0, 0x9($a1)
    addu $t0, $t0, $t5
    sw $t1, 0x11($a1)
    sw $t0, 0x19($a1)
    sw $a3, 0x15($a1)
    sw $a3, 0xD($a1)
    sw $a3, 0x5($a1)
    sw $a3, -0x3($a1)
    sb $t7, -0x4($a1)
    sb $t6, 0x0($a1)
    addiu $a1, $a1, 0x24
    addiu $t3, $t3, 0x1
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($a2)
    lw $v0, 0x406C($a0)
    and $v1, $v1, $t4
    and $v0, $v0, $t2
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
    and $v1, $a2, $t2
    lw $v0, 0x406C($a0)
    nop
    and $v0, $v0, $t4
    or $v0, $v0, $v1
    sw $v0, 0x406C($a0)
    slti $v0, $t3, 0x2A
    bne $v0, $zero, .L801B2E78
     addiu $a2, $a2, 0x24
    lui $at, %hi(stardust_ray_packet_pointer)
    sw $a2, %lo(stardust_ray_packet_pointer)($at)
    jr $ra
     nop

# @routine m_sdust 801B2F04 DirectStardustRayTask
# WHAT IT DOES: Runs the attack frame by frame.
# HOW: The stage goes dark in 8 frames and is hidden until frame 72. The stars of the sky come in frame 8, the three showers in 31, the shooting star
#      in 54. A ring spreads at a random place every second frame from 41 to 59. From frame 40 on the next target of the list is hit every fourth
#      frame. Frame 80 ends it.
# Entry: nothing; the running task holds the middle of the targets and, in stepZ, how far from it rings may lie. Exit: nothing.
.section .text.DirectStardustRayTask, "ax", @progbits
.globl DirectStardustRayTask
DirectStardustRayTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s4, 0x20($sp)
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B33F4
     addu $s2, $v0, $s4
    lh $s3, 0x2($s2)
    ori $v0, $zero, 0x1F
    bne $s3, $v0, .L801B3034
     nop
    lui $a0, %hi(StardustRayFlakesTask)
    addiu $a0, $a0, %lo(StardustRayFlakesTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s4
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    jal GetSoundPan
     addiu $a0, $s2, 0x4
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x265
    lh $s0, 0x2($s2)
    nop
    bne $s0, $s3, .L801B3034
     nop
    lui $a0, %hi(StardustRaySpinningStarsTask)
    addiu $a0, $a0, %lo(StardustRaySpinningStarsTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s4
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    lh $v0, 0x2($s2)
    nop
    bne $v0, $s0, .L801B3034
     nop
    lui $a0, %hi(StardustRayPlainStarsTask)
    addiu $a0, $a0, %lo(StardustRayPlainStarsTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s4
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
.L801B3034:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B30B0
     ori $v0, $zero, 0x36
    lui $a0, %hi(StardustRaySkyTask)
    addiu $a0, $a0, %lo(StardustRaySkyTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lwl $v1, 0x7($s2)
    lwr $v1, 0x4($s2)
    lwl $a0, 0xB($s2)
    lwr $a0, 0x8($s2)
    lui $at, %hi(D_8016297F)
    addiu $at, $at, %lo(D_8016297F)
    addu $at, $at, $v0
    swl $v1, 0x0($at)
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v0
    swr $v1, 0x0($at)
    lui $at, %hi(D_80162983)
    addiu $at, $at, %lo(D_80162983)
    addu $at, $at, $v0
    swl $a0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v0
    swr $a0, 0x0($at)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x36
.L801B30B0:
    bne $v1, $v0, .L801B3100
     nop
    lui $a0, %hi(DrawStardustRayShootingStarTask)
    addiu $a0, $a0, %lo(DrawStardustRayShootingStarTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    ori $v0, $zero, 0xAA
    sh $v0, 0x4($s1)
    addiu $v0, $zero, -0x50
    sh $v0, 0x6($s1)
    addiu $v0, $zero, -0x4D2
    sh $v0, 0xC($s1)
    ori $v0, $zero, 0x28F
    sh $v0, 0x10($s1)
    ori $v0, $zero, 0x10
    sh $v0, 0x12($s1)
.L801B3100:
    lhu $v1, 0x2($s2)
    nop
    addiu $v0, $v1, -0x28
    sltiu $v0, $v0, 0x15
    beq $v0, $zero, .L801B3230
     andi $v0, $v1, 0x1
    beq $v0, $zero, .L801B3230
     nop
    lui $a0, %hi(DrawStardustRayRingTask)
    addiu $a0, $a0, %lo(DrawStardustRayRingTask)
    lh $s3, 0x10($s2)
    jal StartEffectTask
     sll $s0, $s3, 1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $v0, $v1
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B3158
     nop
    break 7
.L801B3158:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B3170
     lui $at, 0x8000
    bne $v0, $at, .L801B3170
     nop
    break 6
.L801B3170:
    mfhi $v1
    lhu $v0, 0x4($s2)
    sh $zero, 0x6($s1)
    addu $v0, $v0, $v1
    subu $v0, $v0, $s3
    jal func_80042DA8
     sh $v0, 0x4($s1)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B319C
     nop
    break 7
.L801B319C:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B31B4
     lui $at, 0x8000
    bne $v0, $at, .L801B31B4
     nop
    break 6
.L801B31B4:
    mfhi $v1
    lhu $v0, 0x8($s2)
    nop
    addu $v0, $v0, $v1
    subu $v0, $v0, $s3
    jal func_80042DA8
     sh $v0, 0x8($s1)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    ori $s3, $zero, 0x1174
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $s0, $v0, 0x800
    mult $s0, $s3
    lui $a0, 0x2AAA
    mflo $v1
    ori $a0, $a0, 0xAAAB
    sra $v0, $v1, 12
    mult $v0, $a0
    sh $zero, 0x10($s1)
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x12($s1)
.L801B3230:
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B3268
     slti $v0, $v1, 0x48
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lh $v0, 0x2($s2)
    j .L801B32B8
     sll $s3, $v0, 9
.L801B3268:
    bne $v0, $zero, .L801B329C
     ori $s3, $zero, 0x1000
    ori $a0, $zero, 0x1000
    lh $v0, 0x2($s2)
    lui $v1, %hi(stage_hide_flags)
    lbu $v1, %lo(stage_hide_flags)($v1)
    addiu $v0, $v0, -0x48
    sll $v0, $v0, 9
    andi $v1, $v1, 0xF8
    lui $at, %hi(stage_hide_flags)
    sb $v1, %lo(stage_hide_flags)($at)
    j .L801B32B4
     subu $s3, $a0, $v0
.L801B329C:
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    ori $v0, $v0, 0x7
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
.L801B32B4:
    lh $v0, 0x2($s2)
.L801B32B8:
    nop
    slti $v0, $v0, 0x26
    bne $v0, $zero, .L801B3390
     nop
    lhu $v0, 0x2($s2)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L801B3390
     nop
    lh $v0, 0x1A($s2)
    nop
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $v0
    lbu $s0, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $s0, $v0, .L801B3390
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0xA
    sh $s0, 0x0($v0)
    lhu $v1, 0x1A($s2)
    nop
    sh $v1, 0x10($v0)
    lhu $v0, 0x1A($s2)
    lui $a0, %hi(StardustRayHitTask)
    addiu $a0, $a0, %lo(StardustRayHitTask)
    addiu $v0, $v0, 0x1
    jal StartEffectTask
     sh $v0, 0x1A($s2)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addu $a0, $s0, $zero
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x10($s1)
.L801B3390:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x50
    bne $v0, $zero, .L801B33DC
     addiu $a0, $s2, 0x4
    addu $s3, $zero, $zero
    addiu $v0, $zero, -0x1
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal GetSoundPan
     sh $v0, 0x0($s2)
    ori $a0, $zero, 0x28
    addu $a1, $v0, $zero
    jal PlayEffectSound
     addu $a2, $zero, $zero
.L801B33DC:
    lui $at, %hi(stage_fade_level)
    sh $s3, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B33F4:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_sdust 801B3418 SetUpStardustRayTask
# WHAT IT DOES: Sets the attack up.
# HOW: Ends the task it runs in and starts the timetable over the middle of the targets. All entries for stars become free.
# Entry: nothing; the targets are in a global. Exit: nothing.
.section .text.SetUpStardustRayTask, "ax", @progbits
.globl SetUpStardustRayTask
SetUpStardustRayTask:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(DirectStardustRayTask)
    addiu $a0, $a0, %lo(DirectStardustRayTask)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lui $a0, %hi(stardust_ray_targets)
    lw $a0, %lo(stardust_ray_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    ori $v1, $zero, 0x10C8
    addiu $v0, $zero, -0x10E0
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0x900
    sh $v0, 0x10($s0)
    sh $zero, 0x1A($s0)
.L801B348C:
    lui $at, %hi(stardust_ray_flakes)
    addiu $at, $at, %lo(stardust_ray_flakes)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    addiu $v1, $v1, -0x18
    bgez $v1, .L801B348C
     ori $v0, $zero, 0xB28
.L801B34A8:
    lui $at, %hi(stardust_ray_spinning_stars)
    addiu $at, $at, %lo(stardust_ray_spinning_stars)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $v0, -0x18
    bgez $v0, .L801B34A8
     nop
    ori $v0, $zero, 0xB28
.L801B34C8:
    lui $at, %hi(stardust_ray_plain_stars)
    addiu $at, $at, %lo(stardust_ray_plain_stars)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $v0, -0x18
    bgez $v0, .L801B34C8
     nop
    ori $v0, $zero, 0x2B8
.L801B34E8:
    lui $at, %hi(stardust_ray_sky_stars)
    addiu $at, $at, %lo(stardust_ray_sky_stars)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $v0, -0x18
    bgez $v0, .L801B34E8
     nop
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B3520
     sra $v0, $v0, 8
    addiu $v0, $v1, 0xFF
    sra $v0, $v0, 8
.L801B3520:
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    lui $at, %hi(stardust_ray_random_index)
    sw $v0, %lo(stardust_ray_random_index)($at)
    jal GetSoundPan
     addiu $a0, $s0, 0x4
    ori $a0, $zero, 0x28
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x128
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
