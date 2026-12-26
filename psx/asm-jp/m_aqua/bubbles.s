# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_aqua 801B0074 DrawAqualungBubbles
# WHAT IT DOES: Draws the two bubbles that were started in one frame, and lets them grow and shrink.
# HOW: They grow for six frames, have their full size in the seventh and shrink after it. All are sprites that face the camera.
# Entry: nothing; the running task holds the number of its first bubble. Exit: the packet pointer moves on.
.section .text.DrawAqualungBubbles, "ax", @progbits
.globl DrawAqualungBubbles
DrawAqualungBubbles:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x18($s2)
    lui $v1, %hi(D_801D89B2)
    addiu $v1, $v1, %lo(D_801D89B2)
    sll $v0, $v0, 4
    addu $s0, $v0, $v1
    addu $s1, $v0, $zero
.L801B00C0:
    lui $a0, %hi(aqualung_bubbles)
    addiu $a0, $a0, %lo(aqualung_bubbles)
    lhu $a2, 0x0($s0)
    addu $a0, $s1, $a0
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 18
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(aqualung_bubble_request)
    addiu $a0, $a0, %lo(aqualung_bubble_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(aqualung_packet)
    lw $a3, %lo(aqualung_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(aqualung_packet)
    sw $v0, %lo(aqualung_packet)($at)
    bne $v1, $zero, .L801B01C4
     nop
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L801B0170
     slti $v0, $v1, 0x7
    lhu $v0, 0x0($s0)
    lui $at, %hi(D_801D89B4)
    addiu $at, $at, %lo(D_801D89B4)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x7001
    bne $v0, $zero, .L801B01C4
     ori $v0, $zero, 0x7000
    j .L801B01C4
     sh $v0, 0x0($s0)
.L801B0170:
    bne $v0, $zero, .L801B01AC
     nop
    lhu $v0, 0x0($s0)
    lui $at, %hi(D_801D89B6)
    addiu $at, $at, %lo(D_801D89B6)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    sll $v0, $v0, 16
    bgez $v0, .L801B01C4
     nop
    j .L801B01C4
     sh $zero, 0x0($s0)
.L801B01AC:
    lui $at, %hi(D_801D89B0)
    addiu $at, $at, %lo(D_801D89B0)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x0($s0)
.L801B01C4:
    addiu $s0, $s0, 0x10
    lui $v1, %hi(D_801D89B2)
    addiu $v1, $v1, %lo(D_801D89B2)
    addiu $v0, $v1, 0xDE0
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B01E8
     addiu $s1, $s1, 0x10
    addu $s0, $v1, $zero
    addu $s1, $zero, $zero
.L801B01E8:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x2
    bne $v0, $zero, .L801B00C0
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xD
    bne $v0, $zero, .L801B0210
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0210:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0234
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0234:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_aqua 801B0254 RunAqualung
# WHAT IT DOES: Runs Aqualung: starts bubbles, colours the stage and hits the targets.
# HOW: From frame 2 to 32 two bubbles start in each frame, at random places round the targets. The stage goes to a dark blue in the first
#      eight frames and comes back from frame 40 on, the frame of the hit. Frame 48 ends it.
# Entry: nothing; the running task holds the size of the space. Exit: the stage's colour and fade are set.
.section .text.RunAqualung, "ax", @progbits
.globl RunAqualung
RunAqualung:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B05A0
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s3, $v0, $s0
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0x1F
    beq $v0, $zero, .L801B04A0
     nop
    lui $a0, %hi(DrawAqualungBubbles)
    addiu $a0, $a0, %lo(DrawAqualungBubbles)
    lui $s4, %hi(aqualung_next_bubble)
    lw $s4, %lo(aqualung_next_bubble)($s4)
    jal StartEffectTask
     addu $s2, $zero, $zero
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    sll $s1, $s4, 4
    sh $s4, 0x18($v0)
.L801B02D4:
    jal func_80042BE0
     nop
    bgez $v0, .L801B02E8
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B02E8:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    jal func_80042BE0
     addiu $s0, $s0, 0x800
    lh $v1, 0xE($s3)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0314
     nop
    break 7
.L801B0314:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B032C
     lui $at, 0x8000
    bne $v0, $at, .L801B032C
     nop
    break 6
.L801B032C:
    mfhi $a0
    lhu $v0, 0x4($s3)
    lhu $v1, 0xC($s3)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(aqualung_bubbles)
    addiu $at, $at, %lo(aqualung_bubbles)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042BE0
     addiu $s4, $s4, 0x1
    lh $v1, 0x12($s3)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0370
     nop
    break 7
.L801B0370:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0388
     lui $at, 0x8000
    bne $v0, $at, .L801B0388
     nop
    break 6
.L801B0388:
    mfhi $a0
    lhu $v0, 0x6($s3)
    lhu $v1, 0x10($s3)
    subu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lui $at, %hi(D_801D89AA)
    addiu $at, $at, %lo(D_801D89AA)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    lh $v1, 0xE($s3)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B03CC
     nop
    break 7
.L801B03CC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B03E4
     lui $at, 0x8000
    bne $v0, $at, .L801B03E4
     nop
    break 6
.L801B03E4:
    mfhi $a0
    lhu $v0, 0x8($s3)
    lhu $v1, 0xC($s3)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D89AC)
    addiu $at, $at, %lo(D_801D89AC)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lh $v0, 0x14($s3)
    nop
    mult $v0, $s0
    lui $a0, 0x2AAA
    mflo $v1
    ori $a0, $a0, 0xAAAB
    sra $v0, $v1, 12
    mult $v0, $a0
    lui $at, %hi(D_801D89B2)
    addiu $at, $at, %lo(D_801D89B2)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    sra $v1, $v1, 31
    lui $at, %hi(D_801D89B0)
    addiu $at, $at, %lo(D_801D89B0)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D89B4)
    addiu $at, $at, %lo(D_801D89B4)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801D89B6)
    addiu $at, $at, %lo(D_801D89B6)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    slti $v0, $s4, 0xDE
    bne $v0, $zero, .L801B0488
     addiu $s1, $s1, 0x10
    addu $s1, $zero, $zero
    addu $s4, $zero, $zero
.L801B0488:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801B02D4
     nop
    lui $at, %hi(aqualung_next_bubble)
    sw $s4, %lo(aqualung_next_bubble)($at)
.L801B04A0:
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B04E4
     ori $v0, $zero, 0x30
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
    lh $v1, 0x2($s3)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801B0520
     sll $s0, $v0, 7
.L801B04E4:
    slti $v0, $v1, 0x28
    bne $v0, $zero, .L801B051C
     ori $s0, $zero, 0xC00
    addiu $v0, $v1, -0x28
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 7
    ori $v0, $zero, 0xC00
    subu $v0, $v0, $v1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L801B051C
     nop
    addu $s0, $zero, $zero
.L801B051C:
    lh $v1, 0x2($s3)
.L801B0520:
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B0564
     nop
    addu $s2, $zero, $zero
    ori $s1, $zero, 0x1
.L801B0534:
    lui $v1, %hi(aqualung_targets)
    lw $v1, %lo(aqualung_targets)($v1)
    sllv $v0, $s1, $s2
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B0554
     nop
    jal ShowTargetHit
     addu $a0, $s2, $zero
.L801B0554:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0xA
    bne $v0, $zero, .L801B0534
     nop
.L801B0564:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x30
    bne $v0, $zero, .L801B0588
     addiu $v0, $zero, -0x1
    addu $s0, $zero, $zero
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    sh $v0, 0x0($s3)
.L801B0588:
    lui $at, %hi(stage_fade_level)
    sh $s0, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B05A0:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_aqua 801B05C4 SetUpAqualung
# WHAT IT DOES: Starts the task that starts the bubbles, one frame after the skill's start.
# HOW: Its place is the middle of the targets, at a fixed height. The space for the bubbles follows from that height.
# Entry: nothing. Exit: the task that ran it ends.
.section .text.SetUpAqualung, "ax", @progbits
.globl SetUpAqualung
SetUpAqualung:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(RunAqualung)
    addiu $a0, $a0, %lo(RunAqualung)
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
    lui $a0, %hi(aqualung_targets)
    lw $a0, %lo(aqualung_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    addiu $v0, $zero, -0x600
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0xA00
    sh $v0, 0xC($s0)
    ori $v0, $zero, 0x1400
    sh $v0, 0xE($s0)
    lhu $v0, 0x6($s0)
    ori $v1, $zero, 0xBB3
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

# @routine m_aqua 801B0680 BeginAqualung
# WHAT IT DOES: Starts the enemy skill Aqualung.
# HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, and plays the sound from the targets' side.
# Entry: the targets as bits. Exit: the targets are kept for the hit.
.section .text.BeginAqualung, "ax", @progbits
.globl BeginAqualung
BeginAqualung:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(AqualungPacketBufferTask)
    addiu $a0, $a0, %lo(AqualungPacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a0, %hi(aqualung_textures)
    addiu $a0, $a0, %lo(aqualung_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(aqualung_buffer_task)
    sw $v0, %lo(aqualung_buffer_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpAqualung)
    addiu $a0, $a0, %lo(SetUpAqualung)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    lui $at, %hi(aqualung_targets)
    sw $a0, %lo(aqualung_targets)($at)
    lui $at, %hi(aqualung_next_bubble)
    sw $zero, %lo(aqualung_next_bubble)($at)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x9D
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
