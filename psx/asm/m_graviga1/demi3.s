# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_graviga1 801B0000 DrawDemi3Trail
# WHAT IT DOES: Draws one ball of the trail that Demi3 leaves on its way.
# HOW: A sprite of five pictures, one for each frame. Behind it the texture page is changed, so that later packets add their light
#      again.
# Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
.section .text.DrawDemi3Trail, "ax", @progbits
.globl DrawDemi3Trail
DrawDemi3Trail:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1200
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x8
    lw $a0, 0x1C($v0)
    nop
    blez $a0, .L801B0098
     ori $a1, $zero, 0x20
    sra $a0, $a0, 4
    sll $a0, $a0, 2
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal ChangeTexturePage
     addu $a0, $a0, $v0
    lui $v1, %hi(D_801D1784)
    addiu $v1, $v1, %lo(D_801D1784)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(demi_3_packet_pointer)
    lw $a3, %lo(demi_3_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $at, %hi(demi_3_packet_pointer)
    sw $v0, %lo(demi_3_packet_pointer)($at)
.L801B0098:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B00D4
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B00D4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B00D4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_graviga1 801B01C0 DrawDemi3Ball
# WHAT IT DOES: Draws the ball on the target.
# HOW: It opens for 15 frames, stands for 20, and in the last 15 it grows further and gets dark.
# Entry: nothing; the running task has the place and how much nearer to the camera the ball is drawn. Exit: the packet pointer moves on.
.section .text.DrawDemi3Ball, "ax", @progbits
.globl DrawDemi3Ball
DrawDemi3Ball:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a2, 0x2($s0)
    nop
    slti $v0, $a2, 0xF
    beq $v0, $zero, .L801B0244
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $a2, 3
    addu $v1, $v1, $a2
    sll $v1, $v1, 10
    mult $v1, $v0
    ori $v0, $zero, 0x80
    lui $at, %hi(D_801D1792)
    sb $v0, %lo(D_801D1792)($at)
    lui $at, %hi(D_801D1791)
    sb $v0, %lo(D_801D1791)($at)
    lui $at, %hi(D_801D1790)
    sb $v0, %lo(D_801D1790)($at)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    j .L801B0304
     addiu $a1, $v0, 0x100
.L801B0244:
    addiu $a2, $a2, -0xF
    slti $v0, $a2, 0x14
    beq $v0, $zero, .L801B0274
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801D1792)
    sb $v0, %lo(D_801D1792)($at)
    lui $at, %hi(D_801D1791)
    sb $v0, %lo(D_801D1791)($at)
    lui $at, %hi(D_801D1790)
    sb $v0, %lo(D_801D1790)($at)
    j .L801B0304
     ori $a1, $zero, 0x2500
.L801B0274:
    addiu $a2, $a2, -0x14
    slti $v0, $a2, 0xF
    beq $v0, $zero, .L801B02F8
     lui $a1, 0x8888
    ori $a1, $a1, 0x8889
    sll $a0, $a2, 7
    subu $a0, $zero, $a0
    mult $a0, $a1
    sll $v1, $a2, 3
    subu $v1, $v1, $a2
    sll $v1, $v1, 2
    mfhi $v0
    subu $v1, $v1, $a2
    sll $v1, $v1, 8
    mult $v1, $a1
    addu $v0, $v0, $a0
    sra $v0, $v0, 3
    sra $a0, $a0, 31
    subu $v0, $v0, $a0
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801D1792)
    sb $v0, %lo(D_801D1792)($at)
    lui $at, %hi(D_801D1791)
    sb $v0, %lo(D_801D1791)($at)
    lui $at, %hi(D_801D1790)
    sb $v0, %lo(D_801D1790)($at)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    j .L801B0304
     addiu $a1, $v0, 0x2500
.L801B02F8:
    addiu $v0, $zero, -0x1
    j .L801B0394
     sh $v0, 0x0($s0)
.L801B0304:
    addiu $a0, $s0, 0x8
    sll $a1, $a1, 16
    lh $a2, 0x18($s0)
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    lw $a0, 0x1C($v0)
    nop
    blez $a0, .L801B0370
     sra $a0, $a0, 4
    ori $a1, $zero, 0x20
    sll $a0, $a0, 2
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal ChangeTexturePage
     addu $a0, $a0, $v0
    lui $a0, %hi(demi_3_ball_request)
    addiu $a0, $a0, %lo(demi_3_ball_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(demi_3_packet_pointer)
    lw $a3, %lo(demi_3_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $at, %hi(demi_3_packet_pointer)
    sw $v0, %lo(demi_3_packet_pointer)($at)
.L801B0370:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0394
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0394:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_graviga1 801B03A8 DrawDemi3Ring
# WHAT IT DOES: Draws one of the two rings of lights that turn round the target.
# HOW: Sixteen lights on a closed line that is a circle in its height and crosses itself in the middle. They run along it while the whole line
#      turns about all three axes, and its size swings with a sine of 30 frames. They come up in 5 frames and go in the last 5 of 40.
# Entry: nothing; the running task has the place, the turn in step, the radius in nearer and in state where the swing begins.
# Exit: the packet pointer moves on.
.section .text.DrawDemi3Ring, "ax", @progbits
.globl DrawDemi3Ring
DrawDemi3Ring:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0414
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B0464
     subu $v0, $v0, $v1
.L801B0414:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x1E
    bne $v0, $zero, .L801B0464
     ori $v0, $zero, 0x80
    addiu $v1, $v1, -0x1E
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L801B0440
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B060C
     sh $v0, 0x0($s2)
.L801B0440:
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
.L801B0464:
    lui $at, %hi(D_801D17A2)
    sb $v0, %lo(D_801D17A2)($at)
    lui $at, %hi(D_801D17A1)
    sb $v0, %lo(D_801D17A1)($at)
    lui $at, %hi(D_801D17A0)
    sb $v0, %lo(D_801D17A0)($at)
    lui $a0, 0x8888
    lh $v0, 0x0($s2)
    lh $v1, 0x2($s2)
    ori $a0, $a0, 0x8889
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    mult $v0, $a0
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 4
    sra $v0, $v0, 31
    jal rsin
     subu $a0, $a0, $v0
    sll $v0, $v0, 10
    sra $v0, $v0, 12
    lh $v1, 0x18($s2)
    addiu $v0, $v0, 0xC00
    mult $v1, $v0
    addu $s3, $zero, $zero
    addiu $s5, $sp, 0x20
    mflo $v0
    sra $s4, $v0, 12
.L801B04D4:
    lh $s0, 0x2($s2)
    sll $v0, $s3, 8
    sll $s0, $s0, 6
    addu $s0, $s0, $v0
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal rcos
     addu $s1, $v0, $zero
    mult $s1, $v0
    mflo $v0
    sra $v0, $v0, 12
    mult $v0, $s4
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0x10($sp)
    mult $v0, $s4
    addiu $s3, $s3, 0x1
    addiu $a0, $s2, 0x10
    addu $a1, $s5, $zero
    sh $zero, 0x14($sp)
    mflo $v0
    sra $v0, $v0, 12
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    addu $a0, $s5, $zero
    addiu $a1, $sp, 0x10
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lhu $v0, 0x10($sp)
    lhu $v1, 0x8($s2)
    addiu $a0, $sp, 0x10
    addu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x12($sp)
    lhu $v1, 0xA($s2)
    ori $a1, $zero, 0x900
    addu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lhu $v0, 0x14($sp)
    lhu $v1, 0xC($s2)
    addu $a2, $zero, $zero
    addu $v0, $v0, $v1
    jal PlaceScaledBillboard
     sh $v0, 0x14($sp)
    lui $a0, %hi(demi_3_ring_request)
    addiu $a0, $a0, %lo(demi_3_ring_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(demi_3_packet_pointer)
    lw $a3, %lo(demi_3_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $at, %hi(demi_3_packet_pointer)
    sw $v0, %lo(demi_3_packet_pointer)($at)
    slti $v0, $s3, 0x10
    bne $v0, $zero, .L801B04D4
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B060C
     nop
    lhu $a0, 0x2($s2)
    lhu $v0, 0x10($s2)
    lhu $v1, 0x14($s2)
    addiu $a0, $a0, 0x1
    addiu $v0, $v0, 0x50
    sh $v0, 0x10($s2)
    lhu $v0, 0x12($s2)
    addiu $v1, $v1, 0x50
    sh $v1, 0x14($s2)
    sh $a0, 0x2($s2)
    addiu $v0, $v0, 0x40
    sh $v0, 0x12($s2)
.L801B060C:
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

# @routine m_graviga1 801B0634 DrawDemi3Electricity
# WHAT IT DOES: Draws one of the three flashes of electricity round the ball.
# HOW: A sprite of 12 pictures that is seen beside the target's middle by a distance on the screen. It comes up in 5 frames and goes in the last
#      5 of 50.
# Entry: nothing; the running task has the place, that distance in step, the size, how much nearer it is drawn, and in state the first picture.
# Exit: the packet pointer moves on.
.section .text.DrawDemi3Electricity, "ax", @progbits
.globl DrawDemi3Electricity
DrawDemi3Electricity:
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
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0690
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B06D4
     subu $v0, $v0, $v1
.L801B0690:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x28
    bne $v0, $zero, .L801B06D4
     ori $v0, $zero, 0x80
    addiu $v1, $v1, -0x28
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B06F4
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
.L801B06D4:
    lui $at, %hi(D_801D17AE)
    sb $v0, %lo(D_801D17AE)($at)
    lui $at, %hi(D_801D17AD)
    sb $v0, %lo(D_801D17AD)($at)
    lui $at, %hi(D_801D17AC)
    sb $v0, %lo(D_801D17AC)($at)
    j .L801B0700
     lui $v1, 0x2AAA
.L801B06F4:
    addiu $v0, $zero, -0x1
    j .L801B07C0
     sh $v0, 0x0($s1)
.L801B0700:
    lh $a0, 0x2($s1)
    lh $v0, 0x0($s1)
    ori $v1, $v1, 0xAAAB
    addu $a0, $a0, $v0
    mult $a0, $v1
    lui $s0, %hi(D_801D17B0)
    addiu $s0, $s0, %lo(D_801D17B0)
    sra $v0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $a0, $a0, $v0
    sh $a0, 0x0($s0)
    lh $a1, 0x1A($s1)
    lh $a2, 0x18($s1)
    jal PlaceScaledBillboard
     addiu $a0, $s1, 0x8
    lh $v1, 0x10($s1)
    lw $a0, 0x14($v0)
    lw $a1, 0x18($v0)
    addu $v1, $v1, $a0
    sw $v1, 0x14($v0)
    lh $v1, 0x12($s1)
    addu $a0, $v0, $zero
    addu $v1, $v1, $a1
    jal SetTransMatrix
     sw $v1, 0x18($a0)
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(demi_3_packet_pointer)
    lw $a3, %lo(demi_3_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(demi_3_packet_pointer)
    sw $v0, %lo(demi_3_packet_pointer)($at)
    bne $v1, $zero, .L801B07C0
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B07C0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_graviga1 801B0E54 RunDemi3
# WHAT IT DOES: Runs Demi3 at one target frame by frame.
# HOW: Frame 0 darkens the stage, frame 4 sends the ball off with its sound; it needs 8 frames. Frame 12 opens the ball on the target with the
#      three flashes, the bolts and a sound, frame 16 the two rings. Frame 19 tells the battle of the hit and ends the task.
# Entry: nothing; the running task has the target, the caster and the target's middle. Exit: nothing.
.section .text.RunDemi3, "ax", @progbits
.globl RunDemi3
RunDemi3:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x40
    sw $s0, 0x20($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1320
     addu $s4, $v0, $s0
    lh $s5, 0x2($s4)
    nop
    bne $s5, $zero, .L801B0ECC
     ori $a0, $zero, 0x400
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    ori $v0, $zero, 0xFF
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
.L801B0ECC:
    addiu $s5, $s5, -0x4
    bne $s5, $zero, .L801B0FD4
     ori $v0, $zero, 0xC
    lui $a0, %hi(MoveDemi3Flight)
    addiu $a0, $a0, %lo(MoveDemi3Flight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s3, $v0, $s0
    lh $a0, 0x6($s4)
    addiu $s0, $s3, 0x8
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
     addu $a2, $s0, $zero
    lwl $v0, 0xB($s4)
    lwr $v0, 0x8($s4)
    lwl $v1, 0xF($s4)
    lwr $v1, 0xC($s4)
    swl $v0, 0x13($sp)
    swr $v0, 0x10($sp)
    swl $v1, 0x17($sp)
    swr $v1, 0x14($sp)
    lh $v1, 0x10($sp)
    lh $v0, 0x8($s3)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0F68
     nop
    addiu $v0, $v0, 0x7
.L801B0F68:
    sra $v0, $v0, 3
    sh $v0, 0x10($s3)
    lh $v1, 0x12($sp)
    lh $v0, 0xA($s3)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0F8C
     nop
    addiu $v0, $v0, 0x7
.L801B0F8C:
    sra $v0, $v0, 3
    sh $v0, 0x12($s3)
    lh $v1, 0x14($sp)
    lh $v0, 0xC($s3)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0FB0
     nop
    addiu $v0, $v0, 0x7
.L801B0FB0:
    sra $v0, $v0, 3
    sh $v0, 0x14($s3)
    jal GetSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x50
    ori $v0, $zero, 0xC
.L801B0FD4:
    bne $s5, $v0, .L801B1084
     ori $v0, $zero, 0x8
    lui $s0, %hi(DrawDemi3Ring)
    addiu $s0, $s0, %lo(DrawDemi3Ring)
    jal StartEffectTask
     addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    addu $s3, $v0, $s1
    sh $zero, 0x0($s3)
    lwl $v0, 0xB($s4)
    lwr $v0, 0x8($s4)
    lwl $v1, 0xF($s4)
    lwr $v1, 0xC($s4)
    swl $v0, 0xB($s3)
    swr $v0, 0x8($s3)
    swl $v1, 0xF($s3)
    swr $v1, 0xC($s3)
    addu $a0, $s0, $zero
    ori $s0, $zero, 0x3E8
    sh $s0, 0x18($s3)
    sh $zero, 0x14($s3)
    sh $zero, 0x12($s3)
    jal StartEffectTask
     sh $zero, 0x10($s3)
    sll $v0, $v0, 5
    addu $s3, $v0, $s1
    ori $v0, $zero, 0xF
    sh $v0, 0x0($s3)
    lwl $v0, 0xB($s4)
    lwr $v0, 0x8($s4)
    lwl $v1, 0xF($s4)
    lwr $v1, 0xC($s4)
    swl $v0, 0xB($s3)
    swr $v0, 0x8($s3)
    swl $v1, 0xF($s3)
    swr $v1, 0xC($s3)
    ori $v0, $zero, 0x400
    sh $s0, 0x18($s3)
    sh $zero, 0x10($s3)
    sh $v0, 0x12($s3)
    sh $zero, 0x14($s3)
    ori $v0, $zero, 0x8
.L801B1084:
    bne $s5, $v0, .L801B12EC
     ori $v0, $zero, 0xF
    lui $s0, %hi(DrawDemi3Electricity)
    addiu $s0, $s0, %lo(DrawDemi3Electricity)
    jal StartEffectTask
     addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    addu $s3, $v0, $s2
    sh $zero, 0x0($s3)
    lwl $v0, 0xB($s4)
    lwr $v0, 0x8($s4)
    lwl $v1, 0xF($s4)
    lwr $v1, 0xC($s4)
    swl $v0, 0xB($s3)
    swr $v0, 0x8($s3)
    swl $v1, 0xF($s3)
    swr $v1, 0xC($s3)
    addiu $v0, $zero, -0x1F4
    sh $zero, 0x10($s3)
    sh $v0, 0x12($s3)
    lh $a1, 0x4($s4)
    addu $a0, $s0, $zero
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    ori $s1, $zero, 0x2000
    sh $s1, 0x1A($s3)
    subu $v0, $zero, $v0
    jal StartEffectTask
     sh $v0, 0x18($s3)
    sll $v0, $v0, 5
    addu $s3, $v0, $s2
    ori $v0, $zero, 0x2
    sh $v0, 0x0($s3)
    lwl $v0, 0xB($s4)
    lwr $v0, 0x8($s4)
    lwl $v1, 0xF($s4)
    lwr $v1, 0xC($s4)
    swl $v0, 0xB($s3)
    swr $v0, 0x8($s3)
    swl $v1, 0xF($s3)
    swr $v1, 0xC($s3)
    addiu $v0, $zero, -0x12C
    sh $v0, 0x10($s3)
    sh $zero, 0x12($s3)
    lh $a0, 0x4($s4)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a0, $s0, $zero
    sh $s1, 0x1A($s3)
    subu $v0, $zero, $v0
    jal StartEffectTask
     sh $v0, 0x18($s3)
    sll $v0, $v0, 5
    addu $s3, $v0, $s2
    ori $v0, $zero, 0x4
    sh $v0, 0x0($s3)
    lwl $v0, 0xB($s4)
    lwr $v0, 0x8($s4)
    lwl $v1, 0xF($s4)
    lwr $v1, 0xC($s4)
    swl $v0, 0xB($s3)
    swr $v0, 0x8($s3)
    swl $v1, 0xF($s3)
    swr $v1, 0xC($s3)
    ori $v0, $zero, 0x12C
    sh $v0, 0x10($s3)
    ori $v0, $zero, 0xC8
    sh $v0, 0x12($s3)
    lh $a0, 0x4($s4)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $a0, %hi(DrawDemi3Ball)
    addiu $a0, $a0, %lo(DrawDemi3Ball)
    sh $s1, 0x1A($s3)
    subu $v0, $zero, $v0
    jal StartEffectTask
     sh $v0, 0x18($s3)
    sll $v0, $v0, 5
    addu $s3, $v0, $s2
    lwl $v0, 0xB($s4)
    lwr $v0, 0x8($s4)
    lwl $v1, 0xF($s4)
    lwr $v1, 0xC($s4)
    swl $v0, 0xB($s3)
    swr $v0, 0x8($s3)
    swl $v1, 0xF($s3)
    swr $v1, 0xC($s3)
    lh $a0, 0x4($s4)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addiu $a0, $s3, 0x8
    subu $v0, $zero, $v0
    jal GetSoundPan
     sh $v0, 0x18($s3)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x4A
    lui $a0, %hi(RunDemi3Bolts)
    addiu $a0, $a0, %lo(RunDemi3Bolts)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s3, $v0, $s2
    lwl $v0, 0xB($s4)
    lwr $v0, 0x8($s4)
    lwl $v1, 0xF($s4)
    lwr $v1, 0xC($s4)
    swl $v0, 0xB($s3)
    swr $v0, 0x8($s3)
    swl $v1, 0xF($s3)
    swr $v1, 0xC($s3)
    ori $v0, $zero, 0xF
.L801B12EC:
    bne $s5, $v0, .L801B1304
     slti $v0, $s5, 0xF
    lh $a0, 0x4($s4)
    jal ShowTargetHit
     nop
    slti $v0, $s5, 0xF
.L801B1304:
    bne $v0, $zero, .L801B1310
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B1310:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B1320:
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_graviga1 801B13D4 EndDemi3Task
# WHAT IT DOES: Gives Demi3 its buffer for packets, one of two by turns, and ends the spell.
# HOW: When no other effect task runs any more it brings the stage's light back and ends.
# Entry: nothing. Exit: the packet pointer stands at the start of a buffer.
.section .text.EndDemi3Task, "ax", @progbits
.globl EndDemi3Task
EndDemi3Task:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $v1, %hi(demi_3_packet_buffers)
    addiu $v1, $v1, %lo(demi_3_packet_buffers)
    addu $v0, $v0, $v1
    lui $at, %hi(demi_3_packet_pointer)
    sw $v0, %lo(demi_3_packet_pointer)($at)
    lhu $v0, 0x2($s0)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B1450
     sh $v0, 0x2($s0)
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1450:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_graviga1 801B1464 StartDemi3
# WHAT IT DOES: Starts the spell Demi3 when it goes at single targets.
# HOW: Brings its textures to the video memory, starts the task that hands out the packet buffers, frees the places of the bolts, and starts the
#      spell at each target with a pause of 8 frames between them.
# Entry: the targets as bits, the caster. Exit: nothing.
.section .text.StartDemi3, "ax", @progbits
.globl StartDemi3
StartDemi3:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(demi_3_textures)
    addiu $a0, $a0, %lo(demi_3_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(EndDemi3Task)
    addiu $a0, $a0, %lo(EndDemi3Task)
    jal StartEffectTask
     nop
    addiu $v1, $zero, -0x1
    ori $v0, $zero, 0x2AC
.L801B14AC:
    lui $at, %hi(demi_3_bolts)
    addiu $at, $at, %lo(demi_3_bolts)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    addiu $v0, $v0, -0x24
    bgez $v0, .L801B14AC
     addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartDemi3OnTarget)
    addiu $a3, $a3, %lo(StartDemi3OnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x8
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
