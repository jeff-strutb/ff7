# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag2 801B5258 RunIce3All
# WHAT IT DOES: Runs the spell: ribbons round the targets, ice over the ground, shards, the line of lights, the block, its smoke and its wave.
# HOW: A table gives 18 ribbons, started within the first four frames. The other parts start at their own frames in the middle of the targets. At 28
#      the pieces of the block and of the ice on the ground are made ready: they fly away from a point below them. The stage goes black in the first
#      ten frames and comes back from 60 on. The battle is told of every hit at 62. Ends at 70.
# Entry: nothing; the running task holds the middle of the targets and the size. Exit: the colour and the darkness of the stage.
.section .text.RunIce3All, "ax", @progbits
.globl RunIce3All
RunIce3All:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B57C8
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L801B5378
     nop
    lui $s1, %hi(D_801D8EB4)
    addiu $s1, $s1, %lo(D_801D8EB4)
    addiu $s4, $s1, 0x18
    addu $s3, $s1, $zero
    addu $s0, $zero, $zero
.L801B52C0:
    lh $v1, 0x2($s2)
    lui $at, %hi(ice3_all_ribbon_starts)
    addiu $at, $at, %lo(ice3_all_ribbon_starts)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801B5364
     nop
    lui $a0, %hi(RunIce3AllRibbon)
    addiu $a0, $a0, %lo(RunIce3AllRibbon)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lw $a0, 0x0($s3)
    addu $v1, $s1, $s0
    sw $a0, 0x4($v0)
    lw $v1, 0x4($v1)
    nop
    sw $v1, 0x8($v0)
    addu $v1, $s1, $s0
    lw $v1, 0x8($v1)
    nop
    sw $v1, 0xC($v0)
    addu $v1, $s1, $s0
    lw $v1, 0xC($v1)
    nop
    sw $v1, 0x10($v0)
    addu $v1, $s1, $s0
    lw $v1, 0x10($v1)
    nop
    sw $v1, 0x14($v0)
    addu $v1, $s1, $s0
    lw $v1, 0x14($v1)
    nop
    sw $v1, 0x18($v0)
    lw $v1, 0x0($s4)
    nop
    sw $v1, 0x1C($v0)
.L801B5364:
    addiu $s4, $s4, 0x20
    addiu $s0, $s0, 0x20
    slti $v0, $s0, 0x240
    bne $v0, $zero, .L801B52C0
     addiu $s3, $s3, 0x20
.L801B5378:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B53DC
     ori $v0, $zero, 0x12
    lui $a0, %hi(RunIce3AllShards)
    addiu $a0, $a0, %lo(RunIce3AllShards)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a2, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lhu $v0, 0x10($s2)
    sh $zero, 0x1A($a2)
    sh $v0, 0x10($a2)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x12
.L801B53DC:
    bne $v1, $v0, .L801B5470
     nop
    lui $a0, %hi(RunIce3AllGroundIce)
    addiu $a0, $a0, %lo(RunIce3AllGroundIce)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a2, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $v0, 0x34F5
    sh $zero, 0x6($a2)
    sh $zero, 0x10($a2)
    lh $v1, 0x10($s2)
    ori $v0, $v0, 0x58A5
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $a0, %hi(ice3_all_targets)
    lw $a0, %lo(ice3_all_targets)($a0)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 11
    subu $v0, $v0, $v1
    jal GetTargetsSoundPan
     sh $v0, 0x12($a2)
    ori $a0, $zero, 0x28
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1DF
.L801B5470:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1C
    bne $v1, $v0, .L801B556C
     ori $v0, $zero, 0x34
    lui $a0, %hi(RunIce3AllLightLine)
    addiu $a0, $a0, %lo(RunIce3AllLightLine)
    jal StartEffectTask
     lui $s0, %hi(D_1F800000)
    sll $v0, $v0, 5
    lwl $v1, 0x7($s2)
    lwr $v1, 0x4($s2)
    lwl $a0, 0xB($s2)
    lwr $a0, 0x8($s2)
    lui $at, %hi(D_80162D7B)
    addiu $at, $at, %lo(D_80162D7B)
    addu $at, $at, $v0
    swl $v1, 0x0($at)
    lui $at, %hi(D_80162D78)
    addiu $at, $at, %lo(D_80162D78)
    addu $at, $at, $v0
    swr $v1, 0x0($at)
    lui $at, %hi(D_80162D7F)
    addiu $at, $at, %lo(D_80162D7F)
    addu $at, $at, $v0
    swl $a0, 0x0($at)
    lui $at, %hi(D_80162D7C)
    addiu $at, $at, %lo(D_80162D7C)
    addu $at, $at, $v0
    swr $a0, 0x0($at)
    lui $v0, %hi(ice3_all_block_model)
    addiu $v0, $v0, %lo(ice3_all_block_model)
    sw $v0, %lo(D_1F800000)($s0)
    lui $v0, %hi(ice3_all_block_pieces)
    addiu $v0, $v0, %lo(ice3_all_block_pieces)
    lui $at, %hi(D_1F80002C)
    sw $v0, %lo(D_1F80002C)($at)
    ori $v0, $zero, 0x384
    lui $at, %hi(D_1F8000B4)
    sh $zero, %lo(D_1F8000B4)($at)
    lui $at, %hi(D_1F8000B6)
    sh $v0, %lo(D_1F8000B6)($at)
    lui $at, %hi(D_1F8000B8)
    sh $zero, %lo(D_1F8000B8)($at)
    jal SetUpIce3AllPieces
     lui $a0, 0x1F80
    lui $v0, %hi(ice3_all_ground_model)
    addiu $v0, $v0, %lo(ice3_all_ground_model)
    sw $v0, %lo(D_1F800000)($s0)
    lui $v0, %hi(ice3_all_ground_pieces)
    addiu $v0, $v0, %lo(ice3_all_ground_pieces)
    lui $at, %hi(D_1F80002C)
    sw $v0, %lo(D_1F80002C)($at)
    ori $v0, $zero, 0x12C
    lui $at, %hi(D_1F8000B4)
    sh $zero, %lo(D_1F8000B4)($at)
    lui $at, %hi(D_1F8000B6)
    sh $v0, %lo(D_1F8000B6)($at)
    lui $at, %hi(D_1F8000B8)
    sh $zero, %lo(D_1F8000B8)($at)
    jal SetUpIce3AllPieces
     lui $a0, 0x1F80
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x34
.L801B556C:
    bne $v1, $v0, .L801B55F8
     nop
    lui $a0, %hi(RunIce3AllBlock)
    addiu $a0, $a0, %lo(RunIce3AllBlock)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a2, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lhu $v0, 0x6($a2)
    lui $a0, 0x7728
    addiu $v0, $v0, -0x15E
    sh $v0, 0x6($a2)
    lh $v1, 0x10($s2)
    ori $a0, $a0, 0x773
    sll $v1, $v1, 12
    mult $v1, $a0
    addiu $v0, $zero, -0x1770
    sh $v0, 0x14($a2)
    ori $v0, $zero, 0xBB8
    sh $v0, 0x16($a2)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 9
    subu $v0, $v0, $v1
    sh $v0, 0x10($a2)
.L801B55F8:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x36
    bne $v1, $v0, .L801B5684
     ori $v0, $zero, 0x35
    lui $a0, %hi(RunIce3AllWave)
    addiu $a0, $a0, %lo(RunIce3AllWave)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a2, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $v0, 0x91A2
    sh $zero, 0x6($a2)
    sh $zero, 0x10($a2)
    lh $v1, 0x10($s2)
    ori $v0, $v0, 0xB3C5
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 11
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0x12($a2)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x35
.L801B5684:
    bne $v1, $v0, .L801B56D8
     nop
    lui $a0, %hi(RunIce3AllSmoke)
    addiu $a0, $a0, %lo(RunIce3AllSmoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a2, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lhu $v0, 0x10($s2)
    nop
    sh $v0, 0x10($a2)
.L801B56D8:
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B5724
     slti $v0, $v1, 0x3C
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lh $v0, 0x2($s2)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    addu $v1, $v1, $v0
    j .L801B574C
     sll $s1, $v1, 2
.L801B5724:
    bne $v0, $zero, .L801B574C
     ori $s1, $zero, 0x800
    addiu $v1, $v1, -0x3C
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $v1, $zero, 0x800
    subu $s1, $v1, $v0
.L801B574C:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x3E
    bne $v1, $v0, .L801B5794
     nop
    addu $s0, $zero, $zero
    ori $s3, $zero, 0x1
.L801B5764:
    lui $v1, %hi(ice3_all_targets)
    lw $v1, %lo(ice3_all_targets)($v1)
    sllv $v0, $s3, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B5784
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B5784:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B5764
     nop
.L801B5794:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x46
    bne $v0, $zero, .L801B57B0
     addiu $v0, $zero, -0x1
    addu $s1, $zero, $zero
    sh $v0, 0x0($s2)
.L801B57B0:
    lui $at, %hi(stage_fade_level)
    sh $s1, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B57C8:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_brizag2 801B57EC SetUpIce3All
# WHAT IT DOES: Finds the middle of the targets and starts the course.
# HOW: It runs for one frame. The height and the size are always the same. The sound comes from the targets' side of the picture.
# Entry: nothing. Exit: the middle of the targets in the effect's globals.
.section .text.SetUpIce3All, "ax", @progbits
.globl SetUpIce3All
SetUpIce3All:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(RunIce3All)
    addiu $a0, $a0, %lo(RunIce3All)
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
    sll $s0, $v0, 5
    addu $s0, $s0, $v1
    lui $a0, %hi(ice3_all_targets)
    lw $a0, %lo(ice3_all_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    lui $a0, %hi(ice3_all_targets)
    lw $a0, %lo(ice3_all_targets)($a0)
    addiu $v0, $zero, -0x600
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0x900
    sh $v0, 0x10($s0)
    lui $a2, %hi(ice3_all_targets_middle)
    addiu $a2, $a2, %lo(ice3_all_targets_middle)
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x3($a2)
    swr $v0, 0x0($a2)
    swl $v1, 0x7($a2)
    swr $v1, 0x4($a2)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xA3
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_brizag2 801B58B4 StartIce3AllTasks
# WHAT IT DOES: Starts the spell.
# HOW: Starts the task that gives out the packet buffers, loads the textures and starts the task that finds the middle of the targets.
# Entry: the targets as bits. Exit: the targets, and the task of the packet buffers, in the effect's globals.
.section .text.StartIce3AllTasks, "ax", @progbits
.globl StartIce3AllTasks
StartIce3AllTasks:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(SwitchIce3AllPacketBuffer)
    addiu $a0, $a0, %lo(SwitchIce3AllPacketBuffer)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a0, %hi(ice3_all_textures)
    addiu $a0, $a0, %lo(ice3_all_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(ice3_all_packet_task)
    sw $v0, %lo(ice3_all_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpIce3All)
    addiu $a0, $a0, %lo(SetUpIce3All)
    jal StartEffectTask
     nop
    lui $at, %hi(ice3_all_targets)
    sw $s0, %lo(ice3_all_targets)($at)
    lui $at, %hi(ice3_all_cleared_at_start)
    sw $zero, %lo(ice3_all_cleared_at_start)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
