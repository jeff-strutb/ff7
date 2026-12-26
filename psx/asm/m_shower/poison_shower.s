# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_shower 801B008C DrawPoisonShowerSplash
# WHAT IT DOES: Draws a splash on the target.
# HOW: One of two animations, each with a size of its own, one picture for each frame. The task ends with the last picture.
# Entry: the running task: the place, and in stepD which animation. Exit: nothing.
.section .text.DrawPoisonShowerSplash, "ax", @progbits
.globl DrawPoisonShowerSplash
DrawPoisonShowerSplash:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x3000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x1A($s0)
    nop
    bne $v0, $zero, .L801B00CC
     addiu $a0, $s0, 0x4
    ori $a1, $zero, 0x2000
.L801B00CC:
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801C33F8)
    addiu $v1, $v1, %lo(D_801C33F8)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x1A($s0)
    lui $a3, %hi(poison_shower_packets)
    lw $a3, %lo(poison_shower_packets)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(poison_shower_splash_animations)
    addiu $at, $at, %lo(poison_shower_splash_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(poison_shower_packets)
    sw $v0, %lo(poison_shower_packets)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(poison_shower_splash_animations)
    addiu $s1, $s1, %lo(poison_shower_splash_animations)
    bne $v0, $zero, .L801B0174
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x1A($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0174
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0174:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_shower 801B018C DrawPoisonShowerDrop
# WHAT IT DOES: Draws one drop that springs from the light and falls.
# HOW: A sprite that fades from frame 22 on. The task ends after 30 frames.
# Entry: the running task: the place, the way and the size. Exit: nothing.
.section .text.DrawPoisonShowerDrop, "ax", @progbits
.globl DrawPoisonShowerDrop
DrawPoisonShowerDrop:
    addiu $sp, $sp, -0x18
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x18($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $a1, %hi(D_801C3408)
    addiu $a1, $a1, %lo(D_801C3408)
    addiu $t0, $a1, 0x1
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x16
    bne $v0, $zero, .L801B01F4
     addiu $a3, $a1, 0x2
    lbu $v1, 0x2($s0)
    ori $v0, $zero, 0x1E
    subu $v0, $v0, $v1
    j .L801B01F8
     sll $v0, $v0, 4
.L801B01F4:
    ori $v0, $zero, 0x80
.L801B01F8:
    lui $a0, %hi(poison_shower_drop_request)
    addiu $a0, $a0, %lo(poison_shower_drop_request)
    ori $a2, $zero, 0xC
    sb $v0, 0x0($a3)
    sb $v0, 0x0($t0)
    sb $v0, 0x0($a1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(poison_shower_packets)
    lw $a3, %lo(poison_shower_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(poison_shower_packets)
    sw $v0, %lo(poison_shower_packets)($at)
    bne $v1, $zero, .L801B02A0
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    lhu $v1, 0x8($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    lhu $v1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, 0xA
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0xE($s0)
    ori $v1, $zero, 0x1E
    bne $v0, $v1, .L801B02A0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B02A0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_shower 801B02B4 DrawPoisonShowerLight
# WHAT IT DOES: Draws the light at the target and lets drops spring from it.
# HOW: A model that always faces the viewer, grows and fades. Two drops start in each of the first 35 frames, in ways of their own.
#      The task ends after 60 frames.
# Entry: the running task: the place. Exit: nothing.
.section .text.DrawPoisonShowerLight, "ax", @progbits
.globl DrawPoisonShowerLight
DrawPoisonShowerLight:
    addiu $sp, $sp, -0x70
    sw $s2, 0x60($sp)
    addu $s2, $zero, $zero
    addiu $a0, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
.L801B02EC:
    sll $v0, $s2, 16
    addiu $v1, $s2, 0x1
    addu $s2, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0xC($v0)
    sh $zero, 0x6($v0)
    bne $v1, $zero, .L801B02EC
     sh $zero, 0x0($v0)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s3, 0x4
    addiu $a1, $sp, 0x24
    jal RotTrans
     addiu $a2, $sp, 0x50
    lui $a0, %hi(poison_shower_light_turn)
    addiu $a0, $a0, %lo(poison_shower_light_turn)
    addiu $s0, $sp, 0x30
    lh $v1, 0x2($s3)
    addu $a1, $s0, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x800
    sh $v0, 0x20($sp)
    sh $v0, 0x18($sp)
    jal RotMatrixYXZ
     sh $v0, 0x10($sp)
    addiu $a0, $sp, 0x10
    jal MulMatrix
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801C341A)
    addiu $v1, $v1, %lo(D_801C341A)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s3)
    lui $a3, %hi(poison_shower_packets)
    lw $a3, %lo(poison_shower_packets)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 6
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(poison_shower_packets)
    sw $v0, %lo(poison_shower_packets)($at)
    bne $v1, $zero, .L801B054C
     nop
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x23
    beq $v0, $zero, .L801B0528
     nop
    addu $s2, $zero, $zero
.L801B0410:
    lui $a0, %hi(DrawPoisonShowerDrop)
    addiu $a0, $a0, %lo(DrawPoisonShowerDrop)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s3)
    addu $s1, $v0, $v1
    sh $zero, 0x6($s1)
    sh $a0, 0x4($s1)
    lhu $v0, 0x8($s3)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    bgez $v0, .L801B0454
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0454:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rcos
     sh $v1, 0xC($s1)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal func_80042DA8
     sh $v1, 0x10($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v1, $zero, -0x96
    subu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0xE($s1)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    addiu $a1, $s2, 0x1
    addu $s2, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sll $v0, $v0, 8
    addiu $v0, $v0, 0x600
    bne $a1, $zero, .L801B0410
     sh $v0, 0x18($s1)
.L801B0528:
    lhu $v0, 0x2($s3)
    ori $v1, $zero, 0x3C
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B054C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B054C:
    lw $ra, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_shower 801B056C DrawPoisonShowerBubble
# WHAT IT DOES: Draws one bubble of the stream, and a second one that goes round it.
# HOW: The first shows the picture it was given, the second always the same one. The task ends as the first animation would, at two frames for
#      each picture.
# Entry: the running task: the place and the way, the angle, how far the second one is, its size, the first one's picture. Exit: nothing.
.section .text.DrawPoisonShowerBubble, "ax", @progbits
.globl DrawPoisonShowerBubble
DrawPoisonShowerBubble:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801C3430)
    addiu $v1, $v1, %lo(D_801C3430)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lui $a3, %hi(poison_shower_packets)
    lw $a3, %lo(poison_shower_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x1A($s0)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lh $a0, 0x14($s0)
    lui $at, %hi(poison_shower_packets)
    sw $v0, %lo(poison_shower_packets)($at)
    jal rcos
     nop
    lh $v1, 0x16($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x10($sp)
    lh $a0, 0x14($s0)
    jal rsin
     nop
    lh $v1, 0x16($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x6($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x12($sp)
    lhu $v0, 0x8($s0)
    addiu $a0, $sp, 0x10
    sh $v0, 0x14($sp)
    lh $a1, 0x18($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(poison_shower_second_bubble_request)
    addiu $a0, $a0, %lo(poison_shower_second_bubble_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(poison_shower_packets)
    lw $a3, %lo(poison_shower_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(poison_shower_packets)
    sw $v0, %lo(poison_shower_packets)($at)
    bne $v1, $zero, .L801B06E8
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    lhu $v1, 0x8($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    lhu $v1, 0x14($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, 0x100
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sh $v1, 0x14($s0)
    lui $v1, %hi(poison_shower_bubble_frames)
    lw $v1, %lo(poison_shower_bubble_frames)($v1)
    sra $v0, $v0, 17
    bne $v0, $v1, .L801B06E8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B06E8:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_shower 801B06FC RunPoisonShowerStream
# WHAT IT DOES: Sends out the bubbles of the stream, one in each of 32 frames.
# HOW: Each flies to the target's side, a little higher or lower than the last one. The second bubble's distance swings with the frame.
# Entry: the running task: the place, the angle to the target, the way for each frame. Exit: nothing.
.section .text.RunPoisonShowerStream, "ax", @progbits
.globl RunPoisonShowerStream
RunPoisonShowerStream:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x58
    sw $s1, 0x4C($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0884
     addu $s2, $v0, $s1
    lh $a0, 0x2($s2)
    jal rsin
     sll $a0, $a0, 6
    lui $a0, %hi(DrawPoisonShowerBubble)
    addiu $a0, $a0, %lo(DrawPoisonShowerBubble)
    sll $s0, $v0, 2
    addu $s0, $s0, $v0
    sll $s0, $s0, 6
    sra $s0, $s0, 12
    jal StartEffectTask
     addiu $s0, $s0, 0x140
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s1
    sh $v1, 0x4($s1)
    sll $v1, $s0, 16
    lhu $v0, 0x6($s2)
    sra $v1, $v1, 16
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    sll $v0, $v1, 2
    lhu $a0, 0x2($s2)
    addu $v0, $v0, $v1
    sh $v0, 0x18($s1)
    sh $s0, 0x16($s1)
    sll $a0, $a0, 16
    sra $a0, $a0, 17
    jal func_80042DA8
     sh $a0, 0x1A($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B07C4
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B07C4:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x14($s1)
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    lhu $v0, 0x18($s2)
    sh $zero, 0x10($sp)
    sh $v0, 0x1C($sp)
    lh $v0, 0x2($s2)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 3
    subu $v0, $zero, $v0
    bgez $v0, .L801B080C
     addiu $a0, $sp, 0x10
    addiu $v0, $v0, 0xF
.L801B080C:
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    sra $v0, $v0, 4
    sh $v0, 0x12($sp)
    ori $v0, $zero, 0x200
    jal RotMatrixZYX
     sh $v0, 0x14($sp)
    lh $a0, 0x14($s2)
    jal RotMatrixY
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    jal SetRotMatrix
     sw $zero, 0x34($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x18
    addiu $a1, $s1, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x40
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x20
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0884
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0884:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_shower 801B08A0 RunPoisonShower
# WHAT IT DOES: Runs the poison shower from the stream to the hit.
# HOW: A timetable. The stream starts at once and takes 24 frames to the target. Splashes come in frames 41 to 47, one on a circle and one at
#      random, the light in frame 48, the hit in frame 90. The task ends after 100 frames.
# Entry: the running task: in place where the stream starts, in step the target's place, the target. Exit: nothing.
.section .text.RunPoisonShower, "ax", @progbits
.globl RunPoisonShower
RunPoisonShower:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x60
    sw $s5, 0x54($sp)
    lui $s5, %hi(effect_tasks)
    addiu $s5, $s5, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0C58
     addu $s4, $v0, $s5
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B09C0
     nop
    lui $a0, %hi(RunPoisonShowerStream)
    addiu $a0, $a0, %lo(RunPoisonShowerStream)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s3, $v0, $s5
    lh $v1, 0xC($s4)
    lh $a0, 0x4($s4)
    lh $v0, 0x10($s4)
    lh $a1, 0x8($s4)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    sh $v0, 0x14($s3)
    lhu $v0, 0x4($s4)
    nop
    sh $v0, 0x4($s3)
    lhu $v0, 0x6($s4)
    nop
    sh $v0, 0x6($s3)
    lhu $v0, 0x8($s4)
    nop
    sh $v0, 0x8($s3)
    lhu $v1, 0xC($s4)
    lhu $v0, 0x4($s3)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x18($sp)
    lhu $v1, 0x10($s4)
    lhu $v0, 0x8($s3)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x1C($sp)
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    sh $v1, 0x18($s3)
.L801B09C0:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x20
    bne $v1, $v0, .L801B09E8
     ori $v0, $zero, 0x30
    ori $a0, $zero, 0x10B
    lh $a1, 0x1C($s4)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x30
.L801B09E8:
    bne $v1, $v0, .L801B0A28
     nop
    lui $a0, %hi(DrawPoisonShowerLight)
    addiu $a0, $a0, %lo(DrawPoisonShowerLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0xC($s4)
    addu $s3, $v0, $s5
    sh $v1, 0x4($s3)
    lhu $v0, 0xE($s4)
    nop
    sh $v0, 0x6($s3)
    lhu $v0, 0x10($s4)
    nop
    sh $v0, 0x8($s3)
.L801B0A28:
    lhu $s0, 0x2($s4)
    nop
    addiu $v0, $s0, -0x29
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B0C18
     sll $s0, $s0, 16
    lui $s2, %hi(DrawPoisonShowerSplash)
    addiu $s2, $s2, %lo(DrawPoisonShowerSplash)
    addu $a0, $s2, $zero
    sra $s0, $s0, 7
    jal StartEffectTask
     addiu $s0, $s0, -0x5400
    sll $v0, $v0, 5
    addu $s3, $v0, $s5
    addiu $a2, $s3, 0x4
    lh $a0, 0x1C($s4)
    lui $s1, 0x1B4E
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
     ori $s1, $s1, 0x81B5
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 5
    lhu $v0, 0x4($s3)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal rsin
     sh $v0, 0x4($s3)
    addu $a0, $s2, $zero
    ori $v1, $zero, 0x1
    sh $v1, 0x1A($s3)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 5
    lhu $v0, 0x6($s3)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x6($s3)
    sll $v0, $v0, 5
    lh $a0, 0x1C($s4)
    addu $s3, $v0, $s5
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
     addiu $a2, $s3, 0x4
    jal func_80042DA8
     nop
    mult $v0, $s1
    lhu $a1, 0x4($s3)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s3)
    mult $v0, $s1
    lhu $a1, 0x6($s3)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s3)
    mult $v0, $s1
    lhu $a1, 0x8($s3)
    sra $a0, $v0, 31
    sh $zero, 0x1A($s3)
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x8($s3)
.L801B0C18:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x5A
    bne $v1, $v0, .L801B0C34
     nop
    lh $a0, 0x1C($s4)
    jal ShowTargetHit
     nop
.L801B0C34:
    lhu $v0, 0x2($s4)
    ori $v1, $zero, 0x64
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0C58
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0C58:
    lw $ra, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_shower 801B0C80 StartPoisonShowerOnTarget
# WHAT IT DOES: Starts the poison shower on one target.
# HOW: The timetable's task is given the attacker's mouth and the target's middle.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartPoisonShowerOnTarget, "ax", @progbits
.globl StartPoisonShowerOnTarget
StartPoisonShowerOnTarget:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(RunPoisonShower)
    addiu $a0, $a0, %lo(RunPoisonShower)
    sw $ra, 0x1C($sp)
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
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151918)
    addiu $at, $at, %lo(D_80151918)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s2, $zero
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    ori $a0, $zero, 0x11F
    addu $a1, $s1, $zero
    addu $a2, $zero, $zero
    jal PlayBattleSoundAtActor
     sh $s2, 0x1C($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
