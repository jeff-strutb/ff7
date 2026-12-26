# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_timedmg 801B1504 RunTimeDamage
# WHAT IT DOES: Leads the attack.
# HOW: The stage goes dark at once. In frame 4 the disc, four rings of lights that stand at different angles, and the clock's hands
#      begin with their sound. In frame 39 the target is shown as hit.
# Entry: nothing; the running task holds the target and its place. Exit: nothing.
.section .text.RunTimeDamage, "ax", @progbits
.globl RunTimeDamage
RunTimeDamage:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B166C
     addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B156C
     ori $a0, $zero, 0x400
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
.L801B156C:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B1640
     ori $v0, $zero, 0x27
    lui $a0, %hi(RunTimeDamageDisc)
    addiu $a0, $a0, %lo(RunTimeDamageDisc)
    jal StartEffectTask
     addu $s0, $zero, $zero
    sll $v0, $v0, 5
    addu $a2, $v0, $s2
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
.L801B15B4:
    lui $a0, %hi(DrawTimeDamageLightRing)
    addiu $a0, $a0, %lo(DrawTimeDamageLightRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s2
    sll $v0, $s0, 9
    sh $zero, 0x0($a2)
    sh $zero, 0xE($a2)
    sh $zero, 0xC($a2)
    sh $v0, 0x10($a2)
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L801B15B4
     nop
    lui $a0, %hi(DrawTimeDamageClockHands)
    addiu $a0, $a0, %lo(DrawTimeDamageClockHands)
    jal StartEffectTask
     nop
    jal GetSoundPan
     addiu $a0, $s1, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x181
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x27
.L801B1640:
    bne $v1, $v0, .L801B165C
     nop
    lh $a0, 0x0($s1)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B165C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B166C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_timedmg 801B1688 FollowTimeDamageTarget
# WHAT IT DOES: Follows the target on the screen, and gives the effect its packets, while anything else of it runs.
# HOW: There is a buffer for each of the two pictures. When it is the only task left the stage gets its light back and the task ends.
# Entry: nothing; the running task holds the target's place and says whose turn it is. Exit: the disc's middle, the packet pointer.
.section .text.FollowTimeDamageTarget, "ax", @progbits
.globl FollowTimeDamageTarget
FollowTimeDamageTarget:
    addiu $sp, $sp, -0x18
    lui $a1, %hi(time_damage_centre)
    addiu $a1, $a1, %lo(time_damage_centre)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal ProjectTimeDamageCentre
     addiu $a0, $s0, 0x4
    lh $v0, 0x2($s0)
    lui $v1, %hi(time_damage_packets)
    addiu $v1, $v1, %lo(time_damage_packets)
    sll $v0, $v0, 16
    addu $v0, $v0, $v1
    lui $at, %hi(time_damage_packet)
    sw $v0, %lo(time_damage_packet)($at)
    lhu $v0, 0x2($s0)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B1708
     sh $v0, 0x2($s0)
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1708:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_timedmg 801B171C StartTimeDamageOnTarget
# WHAT IT DOES: Starts the attack on the first of its targets.
# HOW: Loads the textures, takes the place of the middle of the target's body, builds the disc and starts the two tasks that lead the rest.
# Entry: the targets as bits. Exit: nothing.
.section .text.StartTimeDamageOnTarget, "ax", @progbits
.globl StartTimeDamageOnTarget
StartTimeDamageOnTarget:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(time_damage_textures)
    addiu $a0, $a0, %lo(time_damage_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    sw $ra, 0x20($sp)
    jal EffectTexturesLoad
     sw $s1, 0x1C($sp)
    addu $s1, $zero, $zero
    addu $v1, $zero, $zero
    lui $at, %hi(time_damage_targets)
    sw $s0, %lo(time_damage_targets)($at)
.L801B1758:
    srav $v0, $s0, $s1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1788
     addu $a0, $s1, $zero
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    j .L801B1798
     nop
.L801B1788:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B1758
     addiu $v1, $v1, 0xB9C
.L801B1798:
    jal BuildTimeDamageDisc
     nop
    lui $a0, %hi(FollowTimeDamageTarget)
    addiu $a0, $a0, %lo(FollowTimeDamageTarget)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    addu $a2, $v0, $s0
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $a0, %hi(RunTimeDamage)
    addiu $a0, $a0, %lo(RunTimeDamage)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s0
    sh $s1, 0x0($a2)
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
