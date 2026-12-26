# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_magikal 801B0214 RunMagicBreath
# WHAT IT DOES: Starts the balls, changes the stage's light and hits the targets.
# HOW: One ball starts in each of the frames 2 to 32. It goes to a random place over the targets and gets there in 17 frames, but falls in 9; its
#      size is random. The stage goes dark over 8 frames and comes back from frame 47 on. Frame 45 hits the targets, and the task ends after frame
#      55. Nothing happens while the battle is paused.
# Entry: nothing; the running task holds the middle of the targets, half the width of the balls' goals in step.vx and the whole in step.vy, how high
#        they lie in step.vz and step.pad, and the balls' size in valueC. Exit: the stage's colour and how much of it is mixed in.
.section .text.RunMagicBreath, "ax", @progbits
.globl RunMagicBreath
RunMagicBreath:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v0, $zero, .L801B0560
     sw $s0, 0x18($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0x1F
    beq $v0, $zero, .L801B0480
     nop
    addu $s4, $zero, $zero
    lui $s5, %hi(magic_breath_mouth)
    addiu $s5, $s5, %lo(magic_breath_mouth)
    lui $s6, 0x7878
    ori $s6, $s6, 0x7879
.L801B0288:
    lui $a0, %hi(DrawMagicBreathCloud)
    addiu $a0, $a0, %lo(DrawMagicBreathCloud)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    lwl $v0, 0x3($s5)
    lwr $v0, 0x0($s5)
    lwl $v1, 0x7($s5)
    lwr $v1, 0x4($s5)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    jal func_80042BE0
     nop
    lh $v1, 0xE($s3)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B02E8
     nop
    break 7
.L801B02E8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0300
     lui $at, 0x8000
    bne $v0, $at, .L801B0300
     nop
    break 6
.L801B0300:
    mfhi $v1
    lh $s0, 0x4($s3)
    lh $v0, 0xC($s3)
    addu $s0, $s0, $v1
    jal func_80042BE0
     subu $s0, $s0, $v0
    lh $v1, 0x12($s3)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0330
     nop
    break 7
.L801B0330:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0348
     lui $at, 0x8000
    bne $v0, $at, .L801B0348
     nop
    break 6
.L801B0348:
    mfhi $v1
    lh $s1, 0x6($s3)
    lh $v0, 0x10($s3)
    subu $s1, $s1, $v1
    jal func_80042BE0
     addu $s1, $s1, $v0
    lh $v1, 0xE($s3)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0378
     nop
    break 7
.L801B0378:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0390
     lui $at, 0x8000
    bne $v0, $at, .L801B0390
     nop
    break 6
.L801B0390:
    mfhi $a2
    lh $v0, 0x0($s5)
    nop
    subu $s0, $s0, $v0
    mult $s0, $s6
    lui $a0, 0x38E3
    lh $a1, 0xC($s3)
    lh $v1, 0x8($s3)
    sra $s0, $s0, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $s0
    sh $v0, 0xC($s2)
    lh $v0, 0x2($s5)
    ori $a0, $a0, 0x8E39
    subu $s1, $s1, $v0
    mult $s1, $a0
    sra $s1, $s1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $s1
    sh $v0, 0xE($s2)
    lh $v0, 0x4($s5)
    addu $v1, $v1, $a2
    subu $v1, $v1, $a1
    subu $v1, $v1, $v0
    mult $v1, $s6
    lh $a0, 0xE($s2)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0x10($s2)
    blez $a0, .L801B0424
     addu $v0, $a0, $zero
    subu $v0, $zero, $v0
    sh $v0, 0xE($s2)
.L801B0424:
    jal func_80042BE0
     sh $zero, 0x14($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B043C
     lui $a0, 0x2E8B
    addiu $v0, $v1, 0xFFF
.L801B043C:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    lh $v1, 0x14($s3)
    addiu $v0, $v0, 0x800
    mult $v1, $v0
    mflo $v1
    ori $a0, $a0, 0xA2E9
    sra $v0, $v1, 12
    mult $v0, $a0
    addiu $s4, $s4, 0x1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    blez $s4, .L801B0288
     sh $v0, 0x16($s2)
.L801B0480:
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B04B8
     slti $v0, $v1, 0x2F
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lh $v0, 0x2($s3)
    j .L801B04E4
     sll $s0, $v0, 8
.L801B04B8:
    bne $v0, $zero, .L801B04E4
     ori $s0, $zero, 0x800
    addiu $v1, $v1, -0x2F
    sll $v1, $v1, 8
    ori $v0, $zero, 0x800
    subu $v0, $v0, $v1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L801B04E4
     nop
    addu $s0, $zero, $zero
.L801B04E4:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x2D
    bne $v1, $v0, .L801B052C
     nop
    addu $s4, $zero, $zero
    ori $s1, $zero, 0x1
.L801B04FC:
    lui $v1, %hi(magic_breath_targets)
    lw $v1, %lo(magic_breath_targets)($v1)
    sllv $v0, $s1, $s4
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B051C
     nop
    jal ShowTargetHit
     addu $a0, $s4, $zero
.L801B051C:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0xA
    bne $v0, $zero, .L801B04FC
     nop
.L801B052C:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x37
    bne $v0, $zero, .L801B0548
     addiu $v0, $zero, -0x1
    addu $s0, $zero, $zero
    sh $v0, 0x0($s3)
.L801B0548:
    lui $at, %hi(stage_fade_level)
    sh $s0, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B0560:
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_magikal 801B068C BeginMagicBreath
# WHAT IT DOES: Begins the enemy skill Magic Breath.
# HOW: Starts the task that changes the packet buffer, loads the textures, starts the task that sets the effect up and plays the sound.
# Entry: the targets as bits, the attacker. Exit: both in globals.
.section .text.BeginMagicBreath, "ax", @progbits
.globl BeginMagicBreath
BeginMagicBreath:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(MagicBreathPacketBufferTask)
    addiu $a0, $a0, %lo(MagicBreathPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(magic_breath_textures)
    addiu $a0, $a0, %lo(magic_breath_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(magic_breath_packet_task)
    sw $v0, %lo(magic_breath_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpMagicBreath)
    addiu $a0, $a0, %lo(SetUpMagicBreath)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    lui $at, %hi(magic_breath_targets)
    sw $a0, %lo(magic_breath_targets)($at)
    lui $at, %hi(magic_breath_attacker)
    sw $s1, %lo(magic_breath_attacker)($at)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x9C
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
