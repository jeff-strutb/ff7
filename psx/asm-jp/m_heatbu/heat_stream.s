# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_heatbu 801B0074 DrawHeatbuPuff
# WHAT IT DOES: Moves and draws one puff of the stream.
# HOW: The puff drifts sideways for 17 frames. It falls from frame 7 on, and from frame 16 on half as fast with each frame. It grows
#      for 11 frames and gets darker from frame 10 on.
# Entry: nothing; the running task has the place, the step, the size in valueC and its growth in stepC. Exit: nothing.
.section .text.DrawHeatbuPuff, "ax", @progbits
.globl DrawHeatbuPuff
DrawHeatbuPuff:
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
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B00C0
     addiu $v0, $v1, -0xA
    sll $v0, $v0, 4
    addiu $v1, $zero, -0x80
    j .L801B00C4
     subu $v1, $v1, $v0
.L801B00C0:
    ori $v1, $zero, 0x80
.L801B00C4:
    lui $s0, %hi(D_801C09E4)
    addiu $s0, $s0, %lo(D_801C09E4)
    lui $at, %hi(D_801C09E6)
    sb $v1, %lo(D_801C09E6)($at)
    lui $at, %hi(D_801C09E5)
    sb $v1, %lo(D_801C09E5)($at)
    sb $v1, 0x0($s0)
    lhu $a2, 0x14($s1)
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
    lui $a3, %hi(heatbu_packet_pointer)
    lw $a3, %lo(heatbu_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(heatbu_packet_pointer)
    sw $v0, %lo(heatbu_packet_pointer)($at)
    slti $v1, $v1, 0x12
    bne $v1, $zero, .L801B0138
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0138:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B01FC
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x11
    beq $v0, $zero, .L801B0180
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x8($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x4($s1)
    sh $v1, 0x8($s1)
.L801B0180:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B01C4
     nop
    lhu $v0, 0x6($s1)
    lhu $a0, 0xE($s1)
    lh $v1, 0x2($s1)
    addu $v0, $v0, $a0
    slti $v1, $v1, 0x10
    bne $v1, $zero, .L801B01C4
     sh $v0, 0x6($s1)
    lhu $v0, 0xE($s1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    sh $v0, 0xE($s1)
.L801B01C4:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xB
    beq $v0, $zero, .L801B01EC
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
.L801B01EC:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B01FC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_heatbu 801B0214 RunHeatbu
# WHAT IT DOES: Runs the attack frame by frame.
# HOW: Frames 2 to 32 send off one puff each, from the attacker's mouth to a random place in a box around the targets. The stage turns
#      red over 8 frames and back from frame 47 on. Frame 45 tells the battle of the hits, frame 55 ends the task and the sound.
# Entry: nothing; the running task has the middle of the box in its place, half its width in stepX, its width in stepY, how far it
#        lies above that middle in stepZ, its height in valueB, and the puffs' last size in valueC. Exit: nothing.
.section .text.RunHeatbu, "ax", @progbits
.globl RunHeatbu
RunHeatbu:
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
    bne $v0, $zero, .L801B05A0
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
    lui $s5, %hi(heatbu_mouth)
    addiu $s5, $s5, %lo(heatbu_mouth)
    lui $s6, 0x7878
    ori $s6, $s6, 0x7879
.L801B0288:
    lui $a0, %hi(DrawHeatbuPuff)
    addiu $a0, $a0, %lo(DrawHeatbuPuff)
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
    beq $v0, $zero, .L801B04C4
     ori $v0, $zero, 0x20
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lh $v1, 0x2($s3)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    j .L801B0500
     sll $s0, $v0, 6
.L801B04C4:
    slti $v0, $v1, 0x2F
    bne $v0, $zero, .L801B04FC
     ori $s0, $zero, 0xA00
    addiu $v0, $v1, -0x2F
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    ori $v0, $zero, 0xA00
    subu $v0, $v0, $v1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L801B04FC
     nop
    addu $s0, $zero, $zero
.L801B04FC:
    lh $v1, 0x2($s3)
.L801B0500:
    ori $v0, $zero, 0x2D
    bne $v1, $v0, .L801B0544
     nop
    addu $s4, $zero, $zero
    ori $s1, $zero, 0x1
.L801B0514:
    lui $v1, %hi(heatbu_targets)
    lw $v1, %lo(heatbu_targets)($v1)
    sllv $v0, $s1, $s4
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B0534
     nop
    jal ShowTargetHit
     addu $a0, $s4, $zero
.L801B0534:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0xA
    bne $v0, $zero, .L801B0514
     nop
.L801B0544:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x37
    bne $v0, $zero, .L801B0588
     nop
    lui $a0, %hi(heatbu_targets)
    lw $a0, %lo(heatbu_targets)($a0)
    jal GetTargetsSoundPan
     addu $s0, $zero, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     addu $a2, $zero, $zero
    addiu $v0, $zero, -0x1
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    sh $v0, 0x0($s3)
.L801B0588:
    lui $at, %hi(stage_fade_level)
    sh $s0, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B05A0:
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

# @routine m_heatbu 801B05CC PlaceHeatbuStream
# WHAT IT DOES: Finds where the stream comes from and goes to, and starts it.
# HOW: The stream leaves from the attacker's body part 8. The box it goes to is 0x1000 wide and lies over the middle of the targets.
# Entry: nothing; the targets and the attacker are in the globals. Exit: nothing; the task ends at once.
.section .text.PlaceHeatbuStream, "ax", @progbits
.globl PlaceHeatbuStream
PlaceHeatbuStream:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(heatbu_attacker)
    lw $a0, %lo(heatbu_attacker)($a0)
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
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D13)
    addiu $at, $at, %lo(D_80151D13)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $a2, %hi(heatbu_mouth)
    addiu $a2, $a2, %lo(heatbu_mouth)
    jal GetActorBonePosition
     nop
    lui $a0, %hi(RunHeatbu)
    addiu $a0, $a0, %lo(RunHeatbu)
    jal StartEffectTask
     nop
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $s0, $v0, 5
    addu $s0, $s0, $v1
    lui $a0, %hi(heatbu_targets)
    lw $a0, %lo(heatbu_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    addiu $v0, $zero, -0x600
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0x800
    sh $v0, 0xC($s0)
    ori $v0, $zero, 0x1000
    sh $v0, 0xE($s0)
    lhu $v0, 0x6($s0)
    ori $v1, $zero, 0xA3D
    sh $v1, 0x14($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $zero, $v0
    sll $v1, $v0, 1
    sh $v0, 0x10($s0)
    lhu $a0, 0x10($s0)
    addu $v1, $v1, $v0
    sh $v1, 0x12($s0)
    sll $a0, $a0, 1
    sh $a0, 0x10($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_heatbu 801B06CC StartHeatbuTasks
# WHAT IT DOES: Loads the texture and starts the attack with its sound.
# HOW: The task that changes the packet buffer comes first, then the one that places the stream.
# Entry: targets: the mask of the actors that are hit. attacker: the actor who attacks. Exit: nothing.
.section .text.StartHeatbuTasks, "ax", @progbits
.globl StartHeatbuTasks
StartHeatbuTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(HeatbuPacketBufferTask)
    addiu $a0, $a0, %lo(HeatbuPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(heatbu_textures)
    addiu $a0, $a0, %lo(heatbu_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(heatbu_packet_task)
    sw $v0, %lo(heatbu_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(PlaceHeatbuStream)
    addiu $a0, $a0, %lo(PlaceHeatbuStream)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    lui $at, %hi(heatbu_targets)
    sw $a0, %lo(heatbu_targets)($at)
    lui $at, %hi(heatbu_attacker)
    sw $s1, %lo(heatbu_attacker)($at)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x165
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
