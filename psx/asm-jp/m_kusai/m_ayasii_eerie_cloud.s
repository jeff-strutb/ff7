# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kusai 801B0074 DrawBadBreathClouds
# WHAT IT DOES: Draws the four pictures that were started in one frame.
# HOW: All four are sprites that face the camera and show the picture of the task's frame. It ends after eleven frames.
# Entry: nothing; the running task holds the number of its first picture. Exit: the packet pointer moves on.
.section .text.DrawBadBreathClouds, "ax", @progbits
.globl DrawBadBreathClouds
DrawBadBreathClouds:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lhu $v0, 0x2($s2)
    nop
    lui $at, %hi(D_801B6988)
    sh $v0, %lo(D_801B6988)($at)
    lh $v0, 0x18($s2)
    addu $s1, $zero, $zero
    sll $s0, $v0, 4
.L801B00BC:
    lui $a0, %hi(bad_breath_clouds)
    addiu $a0, $a0, %lo(bad_breath_clouds)
    addu $a0, $s0, $a0
    lui $at, %hi(D_801CE9A4)
    addiu $at, $at, %lo(D_801CE9A4)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    addiu $s0, $s0, 0x10
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 18
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(bad_breath_cloud_request)
    addiu $a0, $a0, %lo(bad_breath_cloud_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bad_breath_packet_pointer)
    lw $a3, %lo(bad_breath_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(bad_breath_packet_pointer)
    sw $v0, %lo(bad_breath_packet_pointer)($at)
    slti $v0, $s0, 0xDE0
    bne $v0, $zero, .L801B012C
     addiu $s1, $s1, 0x1
    addu $s0, $zero, $zero
.L801B012C:
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L801B00BC
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xB
    bne $v0, $zero, .L801B0150
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0150:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0174
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0174:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kusai 801B0190 RunBadBreath
# WHAT IT DOES: Runs the cloud: starts its pictures and hits the targets.
# HOW: From frame 2 to 32 four pictures start in each frame, at random places round the targets and with random sizes. The hit comes in
#      frame 40 and the end in frame 48.
# Entry: nothing; the running task holds the size of the space. Exit: nothing.
.section .text.RunBadBreath, "ax", @progbits
.globl RunBadBreath
RunBadBreath:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B0404
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0x1F
    beq $v0, $zero, .L801B0394
     nop
    lui $a0, %hi(DrawBadBreathClouds)
    addiu $a0, $a0, %lo(DrawBadBreathClouds)
    lui $s4, %hi(bad_breath_next_cloud)
    lw $s4, %lo(bad_breath_next_cloud)($s4)
    jal StartEffectTask
     addu $s2, $zero, $zero
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    sll $s3, $s4, 4
    sh $s4, 0x18($v0)
.L801B0210:
    jal func_80042BE0
     nop
    bgez $v0, .L801B0224
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0224:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    jal func_80042BE0
     addiu $s0, $s0, 0x800
    lh $v1, 0xE($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0250
     nop
    break 7
.L801B0250:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0268
     lui $at, 0x8000
    bne $v0, $at, .L801B0268
     nop
    break 6
.L801B0268:
    mfhi $a0
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(bad_breath_clouds)
    addiu $at, $at, %lo(bad_breath_clouds)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    jal func_80042BE0
     addiu $s4, $s4, 0x1
    lh $v1, 0x12($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B02AC
     nop
    break 7
.L801B02AC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B02C4
     lui $at, 0x8000
    bne $v0, $at, .L801B02C4
     nop
    break 6
.L801B02C4:
    mfhi $a0
    lhu $v0, 0x6($s1)
    lhu $v1, 0x10($s1)
    subu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lui $at, %hi(D_801CE99E)
    addiu $at, $at, %lo(D_801CE99E)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    lh $v1, 0xE($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0308
     nop
    break 7
.L801B0308:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0320
     lui $at, 0x8000
    bne $v0, $at, .L801B0320
     nop
    break 6
.L801B0320:
    mfhi $a0
    lhu $v0, 0x8($s1)
    lhu $v1, 0xC($s1)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801CE9A0)
    addiu $at, $at, %lo(D_801CE9A0)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lh $v0, 0x14($s1)
    nop
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801CE9A4)
    addiu $at, $at, %lo(D_801CE9A4)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    slti $v0, $s4, 0xDE
    bne $v0, $zero, .L801B037C
     addiu $s3, $s3, 0x10
    addu $s3, $zero, $zero
    addu $s4, $zero, $zero
.L801B037C:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L801B0210
     nop
    lui $at, %hi(bad_breath_next_cloud)
    sw $s4, %lo(bad_breath_next_cloud)($at)
.L801B0394:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B03DC
     nop
    addu $s2, $zero, $zero
    ori $s0, $zero, 0x1
.L801B03AC:
    lui $v1, %hi(bad_breath_targets)
    lw $v1, %lo(bad_breath_targets)($v1)
    sllv $v0, $s0, $s2
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B03CC
     nop
    jal ShowTargetHit
     addu $a0, $s2, $zero
.L801B03CC:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0xA
    bne $v0, $zero, .L801B03AC
     nop
.L801B03DC:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x30
    bne $v0, $zero, .L801B03F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B03F4:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0404:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_kusai 801B0428 SetUpBadBreath
# WHAT IT DOES: Starts the cloud's task, one frame after the effect's start.
# HOW: Its place is the middle of the targets, at a fixed height. The space for the pictures follows from that height.
# Entry: nothing. Exit: the task that ran it ends.
.section .text.SetUpBadBreath, "ax", @progbits
.globl SetUpBadBreath
SetUpBadBreath:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(RunBadBreath)
    addiu $a0, $a0, %lo(RunBadBreath)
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
    lui $a0, %hi(bad_breath_targets)
    lw $a0, %lo(bad_breath_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    addiu $v0, $zero, -0x540
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0x8C0
    sh $v0, 0xC($s0)
    ori $v0, $zero, 0x1180
    sh $v0, 0xE($s0)
    lhu $v0, 0x6($s0)
    ori $v1, $zero, 0x27D2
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

# @routine m_kusai 801B04E4 BeginBadBreath
# WHAT IT DOES: Starts the enemy skill Bad Breath.
# HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, and plays the sound from the targets' side.
# Entry: the targets as bits. Exit: the targets are kept for the hit.
.section .text.BeginBadBreath, "ax", @progbits
.globl BeginBadBreath
BeginBadBreath:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(BadBreathPacketBufferTask)
    addiu $a0, $a0, %lo(BadBreathPacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a0, %hi(bad_breath_textures)
    addiu $a0, $a0, %lo(bad_breath_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(bad_breath_packet_task)
    sw $v0, %lo(bad_breath_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpBadBreath)
    addiu $a0, $a0, %lo(SetUpBadBreath)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    lui $at, %hi(bad_breath_targets)
    sw $a0, %lo(bad_breath_targets)($at)
    lui $at, %hi(bad_breath_next_cloud)
    sw $zero, %lo(bad_breath_next_cloud)($at)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xA2
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
