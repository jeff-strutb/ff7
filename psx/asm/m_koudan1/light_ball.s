# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_koudan1 801B00BC DrawKoudan1Spark
# WHAT IT DOES: Draws one spark at the target.
# HOW: A sprite that faces the camera, played once from its first picture to its last.
# Entry: nothing; the running task has the place and, in stepD, which of three sprites it is. Exit: the effect's packet pointer moves on.
.section .text.DrawKoudan1Spark, "ax", @progbits
.globl DrawKoudan1Spark
DrawKoudan1Spark:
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
    lui $v1, %hi(D_801CB388)
    addiu $v1, $v1, %lo(D_801CB388)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x1A($s0)
    lui $a3, %hi(koudan1_packet_pointer)
    lw $a3, %lo(koudan1_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(koudan1_spark_animations)
    addiu $at, $at, %lo(koudan1_spark_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(koudan1_packet_pointer)
    sw $v0, %lo(koudan1_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(koudan1_spark_animations)
    addiu $s1, $s1, %lo(koudan1_spark_animations)
    bne $v0, $zero, .L801B0198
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
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0198
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0198:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_koudan1 801B01B0 DrawKoudan1Ball
# WHAT IT DOES: Draws the ball of light with its tail and moves it on.
# HOW: Eleven sprites, each with an animation of its own. Number i stands at (6 - i) sixths of the way from the origin of the battle to the ball's
#      place, so the last ones lie on the other side of the origin. The second has two more sprites with it, and its own one changes its size
#      from frame to frame. There is code for a twelfth, but the loop ends before it. The ball ends after 20 frames.
# Entry: nothing; the running task has the place and the step. Exit: the effect's packet pointer moves on.
.section .text.DrawKoudan1Ball, "ax", @progbits
.globl DrawKoudan1Ball
DrawKoudan1Ball:
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x20($sp)
    lui $s2, 0x2AAA
    ori $s2, $s2, 0xAAAB
    sw $s0, 0x18($sp)
    lui $s0, %hi(koudan1_ball_request)
    addiu $s0, $s0, %lo(koudan1_ball_request)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    sll $v0, $s3, 16
.L801B01F8:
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
    beq $v0, $zero, .L801B048C
     addiu $v0, $s3, 0x1
    sll $v0, $a1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B0298:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan1_ball_head)
    addiu $v0, $v0, %lo(koudan1_ball_head)
    j .L801B0458
     addu $a2, $zero, $zero
.L801B02B0:
    lui $v0, %hi(koudan1_ball_swinging)
    addiu $v0, $v0, %lo(koudan1_ball_swinging)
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
    lui $a3, %hi(koudan1_packet_pointer)
    lw $a3, %lo(koudan1_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    addu $a2, $zero, $zero
    lui $at, %hi(koudan1_packet_pointer)
    sw $v0, %lo(koudan1_packet_pointer)($at)
    lui $v0, %hi(koudan1_ball_second_core)
    addiu $v0, $v0, %lo(koudan1_ball_second_core)
    jal PlaceScaledBillboard
     sw $v0, 0x0($s0)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(koudan1_packet_pointer)
    lw $a3, %lo(koudan1_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $at, %hi(koudan1_packet_pointer)
    sw $v0, %lo(koudan1_packet_pointer)($at)
    lui $v0, %hi(koudan1_ball_second_shell)
    addiu $v0, $v0, %lo(koudan1_ball_second_shell)
    j .L801B0458
     addu $a2, $zero, $zero
.L801B036C:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan1_ball_tail_first)
    addiu $v0, $v0, %lo(koudan1_ball_tail_first)
    j .L801B0458
     addu $a2, $zero, $zero
.L801B0384:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan1_ball_tail_second)
    addiu $v0, $v0, %lo(koudan1_ball_tail_second)
    j .L801B0458
     addu $a2, $zero, $zero
.L801B039C:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan1_ball_tail_third)
    addiu $v0, $v0, %lo(koudan1_ball_tail_third)
    j .L801B0458
     addu $a2, $zero, $zero
.L801B03B4:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan1_ball_tail_fourth)
    addiu $v0, $v0, %lo(koudan1_ball_tail_fourth)
    j .L801B0458
     addu $a2, $zero, $zero
.L801B03CC:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan1_ball_tail_fifth)
    addiu $v0, $v0, %lo(koudan1_ball_tail_fifth)
    j .L801B0458
     addu $a2, $zero, $zero
.L801B03E4:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan1_ball_tail_sixth)
    addiu $v0, $v0, %lo(koudan1_ball_tail_sixth)
    j .L801B0458
     addu $a2, $zero, $zero
.L801B03FC:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan1_ball_tail_seventh)
    addiu $v0, $v0, %lo(koudan1_ball_tail_seventh)
    j .L801B0458
     addu $a2, $zero, $zero
.L801B0414:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan1_ball_tail_eighth)
    addiu $v0, $v0, %lo(koudan1_ball_tail_eighth)
    j .L801B0458
     addu $a2, $zero, $zero
.L801B042C:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    lui $v0, %hi(koudan1_ball_tail_ninth)
    addiu $v0, $v0, %lo(koudan1_ball_tail_ninth)
    j .L801B0458
     addu $a2, $zero, $zero
.L801B0444:
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    addu $a2, $zero, $zero
    lui $v0, %hi(koudan1_ball_tail_unused)
    addiu $v0, $v0, %lo(koudan1_ball_tail_unused)
.L801B0458:
    jal PlaceScaledBillboard
     sw $v0, 0x0($s0)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(koudan1_packet_pointer)
    lw $a3, %lo(koudan1_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(koudan1_packet_pointer)
    sw $v0, %lo(koudan1_packet_pointer)($at)
    addiu $v0, $s3, 0x1
.L801B048C:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xB
    bne $v0, $zero, .L801B01F8
     sll $v0, $s3, 16
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B050C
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
    ori $v1, $zero, 0x14
    bne $v0, $v1, .L801B050C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B050C:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @table m_koudan1 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B0298
    .word .L801B02B0
    .word .L801B036C
    .word .L801B0384
    .word .L801B039C
    .word .L801B03B4
    .word .L801B03CC
    .word .L801B03E4
    .word .L801B03FC
    .word .L801B0414
    .word .L801B042C
    .word .L801B0444

# @routine m_koudan1 801B052C DrawKoudan1Flash
# WHAT IT DOES: Draws the flash where the ball bursts.
# HOW: The model always faces the camera: its place goes through the camera's matrix, and only its size and a fixed turn are left of the matrix
#      it is drawn with. It grows and goes to black, and ends after 15 frames.
# Entry: nothing; the running task has the place. Exit: the effect's packet pointer moves on.
.section .text.DrawKoudan1Flash, "ax", @progbits
.globl DrawKoudan1Flash
DrawKoudan1Flash:
    addiu $sp, $sp, -0x68
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B055C:
    sll $v0, $a0, 16
    addiu $v1, $a0, 0x1
    addu $a0, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0xC($v0)
    sh $zero, 0x6($v0)
    bne $v1, $zero, .L801B055C
     sh $zero, 0x0($v0)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x24
    jal RotTrans
     addiu $a2, $sp, 0x50
    lui $a0, %hi(koudan1_flash_turn)
    addiu $a0, $a0, %lo(koudan1_flash_turn)
    addiu $s0, $sp, 0x30
    lh $v1, 0x2($s1)
    addu $a1, $s0, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addiu $v0, $v0, 0x1000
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
    lui $v1, %hi(D_801CB3AE)
    addiu $v1, $v1, %lo(D_801CB3AE)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(koudan1_packet_pointer)
    lw $a3, %lo(koudan1_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 8
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(koudan1_packet_pointer)
    sw $v0, %lo(koudan1_packet_pointer)($at)
    bne $v1, $zero, .L801B068C
     ori $v1, $zero, 0xF
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B068C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B068C:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_koudan1 801B06A4 RunKoudan1
# WHAT IT DOES: Runs the attack against one target.
# HOW: Frame 0 starts the ball, which reaches the target in 20 frames. Frame 20 shows the hit and starts the flash with its sound. The frames 19 to
#      27 start three sparks each, one of each kind, up to 800 away from the target's middle on every axis. Frame 40 is the end, and the last
#      target's end lets the stage get light again.
# Entry: nothing; the running task has the start in place, the target's middle in step and the target's number. Exit: nothing.
.section .text.RunKoudan1, "ax", @progbits
.globl RunKoudan1
RunKoudan1:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x60
    sw $s2, 0x50($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B09D0
     addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B07A0
     nop
    lui $a0, %hi(DrawKoudan1Ball)
    addiu $a0, $a0, %lo(DrawKoudan1Ball)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s0, $v0, $s2
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    lui $a0, 0x6666
    sh $v0, 0x8($s0)
    lh $v1, 0xC($s1)
    lh $v0, 0x4($s1)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lh $v1, 0xE($s1)
    lh $v0, 0x6($s1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    lh $v1, 0x10($s1)
    lh $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
.L801B07A0:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B081C
     nop
    lh $a0, 0x1C($s1)
    jal ShowTargetHit
     nop
    lui $a0, %hi(DrawKoudan1Flash)
    addiu $a0, $a0, %lo(DrawKoudan1Flash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lh $a0, 0x1C($s1)
    addu $s0, $v0, $s2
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
     addiu $a2, $s0, 0x4
    ori $a0, $zero, 0x189
    lh $a1, 0x1C($s1)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B081C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x13
    sltiu $v0, $v0, 0x9
    beq $v0, $zero, .L801B0978
     nop
    addu $s2, $zero, $zero
    lui $s3, 0x51EB
    ori $s3, $s3, 0x851F
.L801B0840:
    lui $a0, %hi(DrawKoudan1Spark)
    addiu $a0, $a0, %lo(DrawKoudan1Spark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x1C($s1)
    addu $s0, $v0, $v1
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
     addiu $a2, $s0, 0x4
    jal func_80042DA8
     nop
    mult $v0, $s3
    lhu $a1, 0x4($s0)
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
     sh $a1, 0x4($s0)
    mult $v0, $s3
    lhu $a1, 0x6($s0)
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
     sh $a1, 0x6($s0)
    mult $v0, $s3
    addiu $a1, $s2, 0x1
    sh $s2, 0x1A($s0)
    addu $s2, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lhu $a2, 0x8($s0)
    slti $a1, $a1, 0x3
    addiu $a2, $a2, -0x320
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    bne $a1, $zero, .L801B0840
     sh $a2, 0x8($s0)
.L801B0978:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B09D0
     nop
    lui $v0, %hi(koudan1_running_targets)
    lhu $v0, %lo(koudan1_running_targets)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(koudan1_running_targets)
    sh $v0, %lo(koudan1_running_targets)($at)
    sll $v0, $v0, 16
    bne $v0, $zero, .L801B09CC
     addiu $v0, $zero, -0x1
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
.L801B09CC:
    sh $v0, 0x0($s1)
.L801B09D0:
    lw $ra, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_koudan1 801B09F0 StartKoudan1OnTarget
# WHAT IT DOES: Starts the attack on one target.
# HOW: The ball leaves from the attacker's part for attacks and goes to the target's middle. The target is counted, so that the last one can
#      give the stage its light back.
# Entry: the target's number, the attacker's number. Exit: the count is one higher.
.section .text.StartKoudan1OnTarget, "ax", @progbits
.globl StartKoudan1OnTarget
StartKoudan1OnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunKoudan1)
    addiu $a0, $a0, %lo(RunKoudan1)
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
    lui $v0, %hi(koudan1_running_targets)
    lhu $v0, %lo(koudan1_running_targets)($v0)
    sh $s1, 0x1C($s0)
    addiu $v0, $v0, 0x1
    lui $at, %hi(koudan1_running_targets)
    sh $v0, %lo(koudan1_running_targets)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_koudan1 801B0AC4 StartKoudan1Targets
# WHAT IT DOES: Starts the attack with the ball of light.
# HOW: Starts the task for the packet buffers, sends the pictures to the texture memory, starts the attack on each target, 4 frames apart, plays
#      the sound and fades the stage three quarters of the way to black.
# Entry: the targets as bits, the attacker's number. Exit: the count of running targets is 0.
.section .text.StartKoudan1Targets, "ax", @progbits
.globl StartKoudan1Targets
StartKoudan1Targets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(Koudan1PacketBufferTask)
    addiu $a0, $a0, %lo(Koudan1PacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(koudan1_textures)
    addiu $a0, $a0, %lo(koudan1_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartKoudan1OnTarget)
    addiu $a3, $a3, %lo(StartKoudan1OnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x188
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    ori $a0, $zero, 0xC00
    lui $at, %hi(koudan1_running_targets)
    sh $zero, %lo(koudan1_running_targets)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
