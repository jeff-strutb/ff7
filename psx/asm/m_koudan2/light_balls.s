# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_koudan2 801B00BC DrawKoudan2Piece
# WHAT IT DOES: Draws one piece that flies off and moves it.
# HOW: A sprite that faces the camera, always the same picture of its animation. It gets larger all the time, and its light comes and goes once in
#      its 16 frames.
# Entry: nothing; the running task has the place, the step, the size in valueD and the picture in stepD. Exit: the effect's packet pointer moves
#      on.
.section .text.DrawKoudan2Piece, "ax", @progbits
.globl DrawKoudan2Piece
DrawKoudan2Piece:
    addiu $sp, $sp, -0x20
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $a1, 0x18($s1)
    jal PlaceScaledBillboard
     addiu $a0, $s1, 0x4
    lhu $v0, 0x1A($s1)
    lui $s0, %hi(D_801CBA18)
    addiu $s0, $s0, %lo(D_801CBA18)
    sh $v0, 0x0($s0)
    lh $a0, 0x2($s1)
    jal rsin
     sll $a0, $a0, 7
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 8
    addiu $a0, $s0, -0x8
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(koudan2_packet_pointer)
    lw $a3, %lo(koudan2_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801CBA16)
    sb $v1, %lo(D_801CBA16)($at)
    lui $at, %hi(D_801CBA15)
    sb $v1, %lo(D_801CBA15)($at)
    lui $at, %hi(D_801CBA14)
    sb $v1, %lo(D_801CBA14)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(koudan2_packet_pointer)
    sw $v0, %lo(koudan2_packet_pointer)($at)
    bne $v1, $zero, .L801B01CC
     nop
    lhu $v0, 0x18($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addiu $v0, $v0, 0x180
    sh $v0, 0x18($s1)
    lhu $v0, 0x4($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x8($s1)
    addu $v0, $v0, $a0
    lhu $a0, 0x10($s1)
    sh $v0, 0x4($s1)
    lhu $v0, 0x2($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s1)
    ori $v1, $zero, 0x10
    bne $v0, $v1, .L801B01CC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B01CC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_koudan2 801B01E4 DrawKoudan2Spark
# WHAT IT DOES: Draws one spark at the target and moves it.
# HOW: A sprite that faces the camera, played once from its first picture to its last.
# Entry: nothing; the running task has the place, the step and, in stepD, which of three sprites it is. Exit: the effect's packet pointer moves
#      on.
.section .text.DrawKoudan2Spark, "ax", @progbits
.globl DrawKoudan2Spark
DrawKoudan2Spark:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801CBA24)
    addiu $v1, $v1, %lo(D_801CBA24)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x1A($s0)
    lui $a3, %hi(koudan2_packet_pointer)
    lw $a3, %lo(koudan2_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(koudan2_spark_animations)
    addiu $at, $at, %lo(koudan2_spark_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(koudan2_packet_pointer)
    sw $v0, %lo(koudan2_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(koudan2_spark_animations)
    addiu $s1, $s1, %lo(koudan2_spark_animations)
    bne $v0, $zero, .L801B02F0
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    lh $v1, 0x1A($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B02F0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B02F0:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_koudan2 801B0308 DrawKoudan2Ball
# WHAT IT DOES: Draws one ball of light with its tail and moves it on.
# HOW: Eleven sprites, each with an animation of its own. Number i stands at (6 - i) sixths of the way from the origin of the battle to the ball's
#      place, so the last ones lie on the other side of the origin. The second has two more sprites with it, and its own one changes its size
#      from frame to frame. There is code for a twelfth, but the loop ends before it. The ball ends after 15 frames.
# Entry: nothing; the running task has the place and the step. Exit: the effect's packet pointer moves on.
.section .text.DrawKoudan2Ball, "ax", @progbits
.globl DrawKoudan2Ball
DrawKoudan2Ball:
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x20($sp)
    lui $s2, 0x2AAA
    ori $s2, $s2, 0xAAAB
    sw $s0, 0x18($sp)
    lui $s0, %hi(koudan2_ball_request)
    addiu $s0, $s0, %lo(koudan2_ball_request)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    sll $v0, $s3, 16
.L801B0350:
    sra $a1, $v0, 16
    ori $a0, $zero, 0x6
    lh $v0, 0x4($s1)
    subu $a0, $a0, $a1
    mult $v0, $a0
    mflo $v1
    mult $v1, $s2
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lh $v0, 0x6($s1)
    nop
    mult $v0, $a0
    mflo $v1
    mult $v1, $s2
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lh $v0, 0x8($s1)
    nop
    mult $v0, $a0
    mflo $v1
    mult $v1, $s2
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x14($sp)
    sltiu $v0, $a1, 0xC
    beq $v0, $zero, .L801B05E4
     addiu $v0, $s3, 0x1
    sll $v0, $a1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B03F0:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan2_ball_head)
    addiu $v0, $v0, %lo(koudan2_ball_head)
    j .L801B05B0
     addu $a2, $zero, $zero
.L801B0408:
    lui $v0, %hi(koudan2_ball_swinging)
    addiu $v0, $v0, %lo(koudan2_ball_swinging)
    sw $v0, 0x0($s0)
    lh $a0, 0x2($s1)
    jal rsin
     sll $a0, $a0, 10
    addiu $a0, $sp, 0x10
    sll $v0, $v0, 11
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x2000
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(koudan2_packet_pointer)
    lw $a3, %lo(koudan2_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    addu $a2, $zero, $zero
    lui $at, %hi(koudan2_packet_pointer)
    sw $v0, %lo(koudan2_packet_pointer)($at)
    lui $v0, %hi(koudan2_ball_second_core)
    addiu $v0, $v0, %lo(koudan2_ball_second_core)
    jal PlaceScaledBillboard
     sw $v0, 0x0($s0)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(koudan2_packet_pointer)
    lw $a3, %lo(koudan2_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $at, %hi(koudan2_packet_pointer)
    sw $v0, %lo(koudan2_packet_pointer)($at)
    lui $v0, %hi(koudan2_ball_second_shell)
    addiu $v0, $v0, %lo(koudan2_ball_second_shell)
    j .L801B05B0
     addu $a2, $zero, $zero
.L801B04C4:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan2_ball_tail_first)
    addiu $v0, $v0, %lo(koudan2_ball_tail_first)
    j .L801B05B0
     addu $a2, $zero, $zero
.L801B04DC:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan2_ball_tail_second)
    addiu $v0, $v0, %lo(koudan2_ball_tail_second)
    j .L801B05B0
     addu $a2, $zero, $zero
.L801B04F4:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan2_ball_tail_third)
    addiu $v0, $v0, %lo(koudan2_ball_tail_third)
    j .L801B05B0
     addu $a2, $zero, $zero
.L801B050C:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan2_ball_tail_fourth)
    addiu $v0, $v0, %lo(koudan2_ball_tail_fourth)
    j .L801B05B0
     addu $a2, $zero, $zero
.L801B0524:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan2_ball_tail_fifth)
    addiu $v0, $v0, %lo(koudan2_ball_tail_fifth)
    j .L801B05B0
     addu $a2, $zero, $zero
.L801B053C:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan2_ball_tail_sixth)
    addiu $v0, $v0, %lo(koudan2_ball_tail_sixth)
    j .L801B05B0
     addu $a2, $zero, $zero
.L801B0554:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan2_ball_tail_seventh)
    addiu $v0, $v0, %lo(koudan2_ball_tail_seventh)
    j .L801B05B0
     addu $a2, $zero, $zero
.L801B056C:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan2_ball_tail_eighth)
    addiu $v0, $v0, %lo(koudan2_ball_tail_eighth)
    j .L801B05B0
     addu $a2, $zero, $zero
.L801B0584:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan2_ball_tail_ninth)
    addiu $v0, $v0, %lo(koudan2_ball_tail_ninth)
    j .L801B05B0
     addu $a2, $zero, $zero
.L801B059C:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    addu $a2, $zero, $zero
    lui $v0, %hi(koudan2_ball_tail_unused)
    addiu $v0, $v0, %lo(koudan2_ball_tail_unused)
.L801B05B0:
    jal PlaceScaledBillboard
     sw $v0, 0x0($s0)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(koudan2_packet_pointer)
    lw $a3, %lo(koudan2_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(koudan2_packet_pointer)
    sw $v0, %lo(koudan2_packet_pointer)($at)
    addiu $v0, $s3, 0x1
.L801B05E4:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xB
    bne $v0, $zero, .L801B0350
     sll $v0, $s3, 16
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0664
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x8($s1)
    lhu $a0, 0x10($s1)
    sh $v0, 0x4($s1)
    lhu $v0, 0x2($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s1)
    ori $v1, $zero, 0xF
    bne $v0, $v1, .L801B0664
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0664:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @table m_koudan2 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B03F0
    .word .L801B0408
    .word .L801B04C4
    .word .L801B04DC
    .word .L801B04F4
    .word .L801B050C
    .word .L801B0524
    .word .L801B053C
    .word .L801B0554
    .word .L801B056C
    .word .L801B0584
    .word .L801B059C

# @routine m_koudan2 801B07FC RunKoudan2
# WHAT IT DOES: Runs the attack against one target.
# HOW: Frame 0 starts to fade the stage to black. The frames 0, 3 and 6 start a ball each, which reaches the target in 15 frames. Frame 20 shows the
#      hit, frame 25 starts the flash with its sound. The frames 19 to 37 start three sparks each and the frames 19 to 27 three pieces each, up to
#      800 away from the target's middle on every axis; a spark flies off with 120 a frame and a piece with 60, in any direction. Frame 40 starts to
#      light the stage again, and frame 50 is the end.
# Entry: nothing; the running task has the start in place, the target's middle in step and the target's number. Exit: nothing.
.section .text.RunKoudan2, "ax", @progbits
.globl RunKoudan2
RunKoudan2:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x70
    sw $s0, 0x50($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0F08
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0870
     ori $a0, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
.L801B0870:
    lhu $v0, 0x2($s2)
    nop
    sll $v1, $v0, 16
    sra $a0, $v1, 16
    slti $v0, $a0, 0x9
    beq $v0, $zero, .L801B0974
     lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    mult $a0, $v0
    sra $v0, $v1, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $v0, $a0, $v0
    sll $v0, $v0, 16
    bne $v0, $zero, .L801B0974
     nop
    lui $a0, %hi(DrawKoudan2Ball)
    addiu $a0, $a0, %lo(DrawKoudan2Ball)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    lui $a0, 0x8888
    sh $v0, 0x8($s1)
    lh $v1, 0xC($s2)
    lh $v0, 0x4($s2)
    ori $a0, $a0, 0x8889
    subu $v1, $v1, $v0
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    lh $v1, 0xE($s2)
    lh $v0, 0x6($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0x10($s1)
.L801B0974:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B0998
     ori $v0, $zero, 0x19
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x19
.L801B0998:
    bne $v1, $v0, .L801B0A08
     nop
    lui $a0, %hi(DrawKoudan2Flash)
    addiu $a0, $a0, %lo(DrawKoudan2Flash)
    jal StartEffectTask
     nop
    lui $s1, %hi(D_8016297C)
    addiu $s1, $s1, %lo(D_8016297C)
    sll $v0, $v0, 5
    lh $a0, 0x1C($s2)
    addu $a2, $v0, $s1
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
     nop
    ori $a0, $zero, 0x189
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B0A08:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x13
    sltiu $v0, $v0, 0x13
    beq $v0, $zero, .L801B0C4C
     nop
    addu $s4, $zero, $zero
    lui $s5, 0x51EB
    ori $s5, $s5, 0x851F
    addiu $s3, $sp, 0x28
.L801B0A30:
    lui $a0, %hi(DrawKoudan2Spark)
    addiu $a0, $a0, %lo(DrawKoudan2Spark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x1C($s2)
    addu $s1, $v0, $v1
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
     addiu $a2, $s1, 0x4
    jal func_80042DA8
     nop
    mult $v0, $s5
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x320
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s1)
    mult $v0, $s5
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x320
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s1)
    mult $v0, $s5
    lhu $a1, 0x8($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x320
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x8($s1)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x1A($s1)
    bgez $v0, .L801B0B88
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0B88:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 9
    jal rsin
     sh $v1, 0x20($sp)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 9
    sh $v1, 0x22($sp)
    sh $zero, 0x24($sp)
    sh $zero, 0x14($sp)
    jal func_80042DA8
     sh $zero, 0x10($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0BEC
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0xFFF
.L801B0BEC:
    addu $a1, $s3, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    addu $a0, $s3, $zero
    sw $zero, 0x44($sp)
    sw $zero, 0x40($sp)
    jal SetRotMatrix
     sw $zero, 0x3C($sp)
    jal SetTransMatrix
     addu $a0, $s3, $zero
    addiu $a0, $sp, 0x20
    addiu $a1, $s1, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x48
    addiu $v0, $s4, 0x1
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B0A30
     nop
.L801B0C4C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x13
    sltiu $v0, $v0, 0x9
    beq $v0, $zero, .L801B0ECC
     nop
    addu $s4, $zero, $zero
    lui $s5, 0x51EB
    ori $s5, $s5, 0x851F
    addiu $s3, $sp, 0x28
.L801B0C74:
    lui $a0, %hi(DrawKoudan2Piece)
    addiu $a0, $a0, %lo(DrawKoudan2Piece)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x1C($s2)
    addu $s1, $v0, $v1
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
     addiu $a2, $s1, 0x4
    jal func_80042DA8
     nop
    mult $v0, $s5
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x320
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s1)
    mult $v0, $s5
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x320
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s1)
    mult $v0, $s5
    lhu $a1, 0x8($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x320
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x8($s1)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    jal func_80042DA8
     sh $v0, 0x1A($s1)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sll $v0, $v0, 11
    addiu $v0, $v0, 0x1000
    jal func_80042DA8
     sh $v0, 0x18($s1)
    bgez $v0, .L801B0E08
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0E08:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rsin
     sh $v1, 0x20($sp)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    sh $v1, 0x22($sp)
    sh $zero, 0x24($sp)
    sh $zero, 0x14($sp)
    jal func_80042DA8
     sh $zero, 0x10($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0E6C
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0xFFF
.L801B0E6C:
    addu $a1, $s3, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    addu $a0, $s3, $zero
    sw $zero, 0x44($sp)
    sw $zero, 0x40($sp)
    jal SetRotMatrix
     sw $zero, 0x3C($sp)
    jal SetTransMatrix
     addu $a0, $s3, $zero
    addiu $a0, $sp, 0x20
    addiu $a1, $s1, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x48
    addiu $v0, $s4, 0x1
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B0C74
     nop
.L801B0ECC:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B0EE4
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
.L801B0EE4:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x32
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0F08
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0F08:
    lw $ra, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_koudan2 801B0F30 StartKoudan2OnTarget
# WHAT IT DOES: Starts the balls of light at one target.
# HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartKoudan2OnTarget, "ax", @progbits
.globl StartKoudan2OnTarget
StartKoudan2OnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunKoudan2)
    addiu $a0, $a0, %lo(RunKoudan2)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151917)
    addiu $at, $at, %lo(D_80151917)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    sh $s1, 0x1C($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_koudan2 801B0FF0 StartKoudan2Targets
# WHAT IT DOES: Starts the attack with the three balls of light.
# HOW: Starts the task for the packet buffers, sends the pictures to the texture memory, starts the attack on each target, 4 frames apart, and
#      plays the sound.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartKoudan2Targets, "ax", @progbits
.globl StartKoudan2Targets
StartKoudan2Targets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(Koudan2PacketBufferTask)
    addiu $a0, $a0, %lo(Koudan2PacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(koudan2_textures)
    addiu $a0, $a0, %lo(koudan2_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartKoudan2OnTarget)
    addiu $a3, $a3, %lo(StartKoudan2OnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x188
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
