# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lv5deth 801B0074 DrawLevel5DeathLight
# WHAT IT DOES: Draws the light behind the picture.
# HOW: It comes up from black to half its light over 8 frames, and goes back to black from frame 37 on. It ends after frame 45. While the battle is
#      paused it is drawn but does not go on.
# Entry: nothing; the running task holds the place and the size in step.vx. Exit: the packet pointer moves on.
.section .text.DrawLevel5DeathLight, "ax", @progbits
.globl DrawLevel5DeathLight
DrawLevel5DeathLight:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $a2, 0xC($s0)
    addiu $a0, $s0, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $s1, %hi(D_1F800000)
    lui $v0, %hi(level5_death_light_model)
    addiu $v0, $v0, %lo(level5_death_light_model)
    sw $v0, %lo(D_1F800000)($s1)
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x800
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0118
     ori $v0, $zero, 0x1000
    sll $v1, $v1, 8
    j .L801B012C
     subu $v0, $v0, $v1
.L801B0118:
    slti $v0, $v1, 0x25
    bne $v0, $zero, .L801B0138
     addu $a0, $zero, $zero
    sll $v0, $v1, 8
    addiu $v0, $v0, -0x1D00
.L801B012C:
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    addu $a0, $zero, $zero
.L801B0138:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(level5_death_packet_pointer)
    lw $a3, %lo(level5_death_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s0)
    lui $at, %hi(level5_death_packet_pointer)
    sw $v0, %lo(level5_death_packet_pointer)($at)
    slti $v1, $v1, 0x2D
    bne $v1, $zero, .L801B0180
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0180:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B01A4
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B01A4:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_lv5deth 801B01BC DrawLevel5DeathPicture
# WHAT IT DOES: Draws the picture on one target and hits the target.
# HOW: Eight pictures follow each other again and again. They come up over 8 frames and go to black from frame 37 on. Frame 35 hits the target. After
#      frame 45 the task ends and counts itself off. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task holds the place, the size in step.vx and the target in step.vy. Exit: the packet pointer moves on.
.section .text.DrawLevel5DeathPicture, "ax", @progbits
.globl DrawLevel5DeathPicture
DrawLevel5DeathPicture:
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
    nop
    andi $v0, $v0, 0x7
    lui $at, %hi(D_801C0E4C)
    sh $v0, %lo(D_801C0E4C)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0214
     slti $v0, $v1, 0x25
    j .L801B0230
     sll $v1, $v1, 4
.L801B0214:
    bne $v0, $zero, .L801B022C
     addiu $v0, $v1, -0x25
    sll $v0, $v0, 4
    addiu $v1, $zero, -0x80
    j .L801B0230
     subu $v1, $v1, $v0
.L801B022C:
    ori $v1, $zero, 0x80
.L801B0230:
    lui $s0, %hi(D_801C0E48)
    addiu $s0, $s0, %lo(D_801C0E48)
    lui $at, %hi(D_801C0E4A)
    sb $v1, %lo(D_801C0E4A)($at)
    lui $at, %hi(D_801C0E49)
    sb $v1, %lo(D_801C0E49)($at)
    sb $v1, 0x0($s0)
    lhu $a2, 0xC($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 18
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(level5_death_packet_pointer)
    lw $a3, %lo(level5_death_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(level5_death_packet_pointer)
    sw $v0, %lo(level5_death_packet_pointer)($at)
    slti $v1, $v1, 0x2D
    bne $v1, $zero, .L801B02B8
     addiu $v1, $zero, -0x1
    lui $v0, %hi(level5_death_targets_left)
    lw $v0, %lo(level5_death_targets_left)($v0)
    sh $v1, 0x0($s1)
    addiu $v0, $v0, -0x1
    lui $at, %hi(level5_death_targets_left)
    sw $v0, %lo(level5_death_targets_left)($at)
.L801B02B8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B02F8
     ori $v0, $zero, 0x23
    lh $v1, 0x2($s1)
    nop
    bne $v1, $v0, .L801B02E8
     nop
    lh $a0, 0xE($s1)
    jal ShowTargetHit
     nop
.L801B02E8:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B02F8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_lv5deth 801B0310 FadeStageForLevel5Death
# WHAT IT DOES: Makes the stage dark and bright again.
# HOW: It gets dark over 8 frames and stays so until no picture is left. Then it comes back at the same speed. After frame 53 it is as before in any
#      case, and the task ends.
# Entry: nothing; the running task keeps in step.vy the frame in which the stage began to come back. Exit: the stage's colour and how much of it is
#        mixed in.
.section .text.FadeStageForLevel5Death, "ax", @progbits
.globl FadeStageForLevel5Death
FadeStageForLevel5Death:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a0, $v0, $v1
    lh $v0, 0x2($a0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B0370
     addiu $sp, $sp, -0x8
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lh $v1, 0x2($a0)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    j .L801B03C4
     sll $v1, $v0, 6
.L801B0370:
    lui $v0, %hi(level5_death_targets_left)
    lw $v0, %lo(level5_death_targets_left)($v0)
    nop
    bgtz $v0, .L801B03C0
     nop
    lh $v0, 0xE($a0)
    nop
    bne $v0, $zero, .L801B0398
     nop
    sh $v1, 0xE($a0)
.L801B0398:
    lh $v1, 0x2($a0)
    lh $v0, 0xE($a0)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    ori $v1, $zero, 0xA00
    j .L801B03C4
     subu $v1, $v1, $v0
.L801B03C0:
    ori $v1, $zero, 0xA00
.L801B03C4:
    lh $v0, 0x2($a0)
    nop
    slti $v0, $v0, 0x35
    bne $v0, $zero, .L801B03E0
     addiu $v0, $zero, -0x1
    addu $v1, $zero, $zero
    sh $v0, 0x0($a0)
.L801B03E0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $at, %hi(stage_fade_level)
    sh $v1, %lo(stage_fade_level)($at)
    bne $v0, $zero, .L801B0408
     nop
    lhu $v0, 0x2($a0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a0)
.L801B0408:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_lv5deth 801B0414 StartLevel5DeathOnTarget
# WHAT IT DOES: Starts the effect on one target.
# HOW: The picture and the light stand at the target's middle and get the sizes that make both 900 wide. The sound plays.
# Entry: the target. Exit: nothing.
.section .text.StartLevel5DeathOnTarget, "ax", @progbits
.globl StartLevel5DeathOnTarget
StartLevel5DeathOnTarget:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    lui $a0, %hi(DrawLevel5DeathPicture)
    addiu $a0, $a0, %lo(DrawLevel5DeathPicture)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    sll $a1, $s1, 1
    addu $a1, $a1, $s1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s1
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    addu $s0, $s0, $s2
    addiu $s3, $s0, 0x4
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s3, $zero
    lui $a0, %hi(DrawLevel5DeathLight)
    addiu $a0, $a0, %lo(DrawLevel5DeathLight)
    ori $v0, $zero, 0x1CCC
    sh $v0, 0xC($s0)
    jal StartEffectTask
     sh $s1, 0xE($s0)
    sll $v0, $v0, 5
    addu $v0, $v0, $s2
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    addu $a0, $s3, $zero
    ori $v1, $zero, 0x13DC
    jal GetSoundPan
     sh $v1, 0xC($v0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xAA
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_lv5deth 801B0508 BeginLevel5Death
# WHAT IT DOES: Begins the enemy skill Level 5 Death.
# HOW: Starts the task that changes the packet buffer, loads the textures, starts the stage's fading and, two frames apart, the effect on every
#      target. The targets are counted.
# Entry: the targets as bits, the attacker. Exit: how many targets there are, in a global.
.section .text.BeginLevel5Death, "ax", @progbits
.globl BeginLevel5Death
BeginLevel5Death:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(Level5DeathPacketBufferTask)
    addiu $a0, $a0, %lo(Level5DeathPacketBufferTask)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    lui $a0, %hi(level5_death_textures)
    addiu $a0, $a0, %lo(level5_death_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    addu $v0, $v0, $s0
    lui $at, %hi(level5_death_packet_task)
    sw $v0, %lo(level5_death_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(FadeStageForLevel5Death)
    addiu $a0, $a0, %lo(FadeStageForLevel5Death)
    jal StartEffectTask
     nop
    addu $a0, $s2, $zero
    addu $a1, $s1, $zero
    ori $a2, $zero, 0x2
    lui $a3, %hi(StartLevel5DeathOnTarget)
    addiu $a3, $a3, %lo(StartLevel5DeathOnTarget)
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    jal ForEachTarget
     sh $zero, 0xE($v0)
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
.L801B059C:
    srav $v0, $s2, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B05B0
     addiu $v1, $v1, 0x1
    addiu $a0, $a0, 0x1
.L801B05B0:
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B059C
     nop
    lui $at, %hi(level5_death_targets_left)
    sw $a0, %lo(level5_death_targets_left)($at)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
