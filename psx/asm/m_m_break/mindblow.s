# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_m_break 801B0028 DrawMindblowBall
# WHAT IT DOES: Draws the ball of energy at the gun.
# HOW: Two models, one in the other, that turn opposite ways; the outer one is half clear and lies a little nearer. They grow for 22 frames, then the
#      screen goes white for one frame and the task ends.
# Entry: nothing; the running task holds the attacker. Exit: the packet pointer moves on.
.section .text.DrawMindblowBall, "ax", @progbits
.globl DrawMindblowBall
DrawMindblowBall:
    addiu $sp, $sp, -0x78
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x74($sp)
    sw $s6, 0x70($sp)
    sw $s5, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
    lh $s6, 0x2($s5)
    nop
    slti $v0, $s6, 0x16
    beq $v0, $zero, .L801B0200
     lui $v1, 0x2E8B
    ori $v1, $v1, 0xA2E9
    sll $v0, $s6, 3
    subu $v0, $v0, $s6
    sll $v0, $v0, 6
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $v1, $v1, 0x40
    sw $v1, 0x18($sp)
    sw $v1, 0x14($sp)
    bne $v0, $zero, .L801B00E0
     sw $v1, 0x10($sp)
    lui $a0, %hi(D_801B5948)
    addiu $a0, $a0, %lo(D_801B5948)
    lui $a1, %hi(D_801B5950)
    addiu $a1, $a1, %lo(D_801B5950)
    lhu $v0, 0x0($a0)
    lhu $v1, 0x0($a1)
    addiu $v0, $v0, 0x280
    addiu $v1, $v1, -0x1C0
    sh $v0, 0x0($a0)
    sh $v1, 0x0($a1)
.L801B00E0:
    lui $a0, %hi(mindblow_inner_ball_turn)
    addiu $a0, $a0, %lo(mindblow_inner_ball_turn)
    lui $s0, %hi(mindblow_ball_matrix)
    addiu $s0, $s0, %lo(mindblow_ball_matrix)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    jal ScaleMatrix
     addiu $a1, $sp, 0x10
    addu $a1, $s0, $zero
    addiu $s1, $sp, 0x20
    addu $a2, $s1, $zero
    lh $a0, 0x6($s5)
    lui $s4, %hi(actorWeapons)
    addiu $s4, $s4, %lo(actorWeapons)
    sll $a0, $a0, 6
    jal CompMatrix
     addu $a0, $a0, $s4
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $s2, %hi(D_801B5938)
    addiu $s2, $s2, %lo(D_801B5938)
    addiu $s3, $s2, -0x4
    addu $a0, $s3, $zero
    lui $a3, %hi(mindblow_packet_pointer)
    lw $a3, %lo(mindblow_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sw $zero, 0x0($s2)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a0, %hi(mindblow_outer_ball_turn)
    addiu $a0, $a0, %lo(mindblow_outer_ball_turn)
    lui $at, %hi(mindblow_packet_pointer)
    sw $v0, %lo(mindblow_packet_pointer)($at)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    jal ScaleMatrix
     addiu $a1, $sp, 0x10
    addu $a1, $s0, $zero
    lh $a0, 0x6($s5)
    addu $a2, $s1, $zero
    sll $a0, $a0, 6
    jal CompMatrix
     addu $a0, $a0, $s4
    lui $a1, %hi(mindblow_outer_ball_scale)
    addiu $a1, $a1, %lo(mindblow_outer_ball_scale)
    jal ScaleMatrix
     addu $a0, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    addu $a0, $s3, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(mindblow_packet_pointer)
    lw $a3, %lo(mindblow_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $v0, $zero, 0x8
    sw $v0, 0x0($s2)
    jal DrawEffectModel
     addiu $a1, $a1, 0x60
    lui $at, %hi(mindblow_packet_pointer)
    sw $v0, %lo(mindblow_packet_pointer)($at)
    ori $v0, $zero, 0x15
    bne $s6, $v0, .L801B0208
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
.L801B0200:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B0208:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B022C
     nop
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B022C:
    lw $ra, 0x74($sp)
    lw $s6, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_m_break 801B0258 DrawMindblowChargeSpark
# WHAT IT DOES: Draws one spark that flies into the ball and moves it on.
# HOW: The sprite gets lighter in four frames and ends after eight, when it has reached the ball.
# Entry: nothing; the running task holds place, step, size and picture. Exit: the packet pointer moves on.
.section .text.DrawMindblowChargeSpark, "ax", @progbits
.globl DrawMindblowChargeSpark
DrawMindblowChargeSpark:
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
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L801B02A0
     sll $v0, $v1, 5
    addiu $v1, $v1, -0x4
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B02C0
     ori $v0, $zero, 0x80
.L801B02A0:
    lui $at, %hi(D_801B596E)
    sb $v0, %lo(D_801B596E)($at)
    lui $at, %hi(D_801B596D)
    sb $v0, %lo(D_801B596D)($at)
    lui $at, %hi(D_801B596C)
    sb $v0, %lo(D_801B596C)($at)
    j .L801B02CC
     addiu $a0, $s0, 0x8
.L801B02C0:
    addiu $v0, $zero, -0x1
    j .L801B035C
     sh $v0, 0x0($s0)
.L801B02CC:
    lh $a1, 0x18($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801B5970)
    addiu $v1, $v1, %lo(D_801B5970)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x0($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(mindblow_packet_pointer)
    lw $a3, %lo(mindblow_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(mindblow_packet_pointer)
    sw $v0, %lo(mindblow_packet_pointer)($at)
    bne $v1, $zero, .L801B035C
     nop
    lhu $v0, 0x2($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x10($s0)
    lhu $a1, 0x14($s0)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s0)
    lhu $v0, 0xA($s0)
    lhu $a0, 0x12($s0)
    sh $v1, 0x8($s0)
    lhu $v1, 0xC($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0xA($s0)
    sh $v1, 0xC($s0)
.L801B035C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_m_break 801B0370 DrawMindblowBurstSpark
# WHAT IT DOES: Draws one spark that bursts from the target and moves it on.
# HOW: The sprite gets darker over ten frames from frame 5 on. Its step gets a sixteenth shorter in each frame. It ends after 15 frames or
#      when it goes below the ground.
# Entry: nothing; the running task holds place, step, size and picture. Exit: the packet pointer moves on.
.section .text.DrawMindblowBurstSpark, "ax", @progbits
.globl DrawMindblowBurstSpark
DrawMindblowBurstSpark:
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
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L801B03DC
     ori $v0, $zero, 0x80
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B04CC
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
.L801B03DC:
    lui $at, %hi(D_801B597A)
    sb $v0, %lo(D_801B597A)($at)
    lui $at, %hi(D_801B5979)
    sb $v0, %lo(D_801B5979)($at)
    lui $at, %hi(D_801B5978)
    sb $v0, %lo(D_801B5978)($at)
    addiu $a0, $s0, 0x8
    lh $a1, 0x18($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801B597C)
    addiu $v1, $v1, %lo(D_801B597C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x0($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(mindblow_packet_pointer)
    lw $a3, %lo(mindblow_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(mindblow_packet_pointer)
    sw $v0, %lo(mindblow_packet_pointer)($at)
    bne $v1, $zero, .L801B04D4
     nop
    lhu $v0, 0x2($s0)
    lhu $a0, 0x10($s0)
    lhu $v1, 0xA($s0)
    lhu $a1, 0x12($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    lhu $v0, 0x8($s0)
    addu $v1, $v1, $a1
    sh $v1, 0xA($s0)
    lhu $v1, 0x14($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s0)
    lhu $v0, 0xC($s0)
    lh $a0, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    lh $v1, 0x12($s0)
    sra $v0, $v0, 4
    sh $v0, 0x10($s0)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    lh $v1, 0x14($s0)
    sra $v0, $v0, 4
    sh $v0, 0x12($s0)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    lh $v1, 0xA($s0)
    sra $v0, $v0, 4
    blez $v1, .L801B04D4
     sh $v0, 0x14($s0)
.L801B04CC:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B04D4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_m_break 801B04E8 RunMindblow
# WHAT IT DOES: Runs Mindblow at one target.
# HOW: Frame 0 starts the ball with its sound. Frames 0 to 13 start two sparks each at random places round the gun; they reach the ball in eight
#      frames. In frame 22 the screen comes back from white and the target is hit, and frames 22 to 24 start 20 sparks each that burst from
#      it to the attacker's side. The task ends 15 frames after the burst.
# Entry: nothing; the running task holds target and attacker. Exit: nothing.
.section .text.RunMindblow, "ax", @progbits
.globl RunMindblow
RunMindblow:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x90
    sw $s1, 0x7C($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0980
     addu $s3, $v0, $s1
    lh $s0, 0x2($s3)
    nop
    bltz $s0, .L801B0970
     slti $v0, $s0, 0x16
    beq $v0, $zero, .L801B079C
     nop
    bne $s0, $zero, .L801B05B8
     slti $v0, $s0, 0xE
    lui $a0, %hi(DrawMindblowBall)
    addiu $a0, $a0, %lo(DrawMindblowBall)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s3)
    addu $s1, $v0, $s1
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s1)
    lh $v1, 0x6($s3)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151A4C)
    addiu $v0, $v0, %lo(D_80151A4C)
    jal GetSoundPan
     addu $a0, $a0, $v0
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x28
    slti $v0, $s0, 0xE
.L801B05B8:
    beq $v0, $zero, .L801B0970
     addiu $a2, $sp, 0x40
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $s2, $zero, $zero
    lh $a1, 0x6($s3)
    addiu $s0, $sp, 0x20
    lui $v0, %hi(actorWeapons)
    addiu $v0, $v0, %lo(actorWeapons)
    sll $a1, $a1, 6
    jal MakeMatrixRelative
     addu $a1, $a1, $v0
.L801B05E8:
    lui $a0, %hi(DrawMindblowChargeSpark)
    addiu $a0, $a0, %lo(DrawMindblowChargeSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    sh $zero, 0x1A($sp)
    jal func_80042DA8
     sh $zero, 0x18($sp)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3E8
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x1C($sp)
    andi $v0, $v0, 0x3FF
    addiu $v0, $v0, -0x200
    jal func_80042DA8
     sh $v0, 0x10($sp)
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    andi $v0, $v0, 0x3FF
    addiu $v0, $v0, -0x200
    sh $v0, 0x12($sp)
    jal RotMatrixYXZ
     sh $zero, 0x14($sp)
    addiu $a0, $sp, 0x40
    addu $a1, $s0, $zero
    addu $a2, $s0, $zero
    addiu $v0, $zero, -0xB4
    sw $v0, 0x3C($sp)
    sw $v0, 0x38($sp)
    jal CompMatrix
     sw $v0, 0x34($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x18
    addiu $a1, $sp, 0x60
    jal RotTrans
     addiu $a2, $sp, 0x70
    lhu $v0, 0x60($sp)
    nop
    sh $v0, 0x8($s1)
    lhu $v0, 0x64($sp)
    nop
    sh $v0, 0xA($s1)
    lhu $v0, 0x68($sp)
    nop
    sh $v0, 0xC($s1)
    lw $v1, 0x34($sp)
    lw $v0, 0x60($sp)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0704
     nop
    addiu $v0, $v0, 0x7
.L801B0704:
    sra $v0, $v0, 3
    sh $v0, 0x10($s1)
    lw $v1, 0x38($sp)
    lw $v0, 0x64($sp)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0728
     nop
    addiu $v0, $v0, 0x7
.L801B0728:
    sra $v0, $v0, 3
    sh $v0, 0x12($s1)
    lw $v1, 0x3C($sp)
    lw $v0, 0x68($sp)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B074C
     addiu $s2, $s2, 0x1
    addiu $v0, $v0, 0x7
.L801B074C:
    sra $v0, $v0, 3
    jal func_80042DA8
     sh $v0, 0x14($s1)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    ori $v1, $zero, 0x1000
    sh $v1, 0x18($s1)
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    slti $v0, $s2, 0x2
    beq $v0, $zero, .L801B0970
     nop
    j .L801B05E8
     nop
.L801B079C:
    addiu $s0, $s0, -0x16
    slti $v0, $s0, 0x7
    beq $v0, $zero, .L801B095C
     nop
    bne $s0, $zero, .L801B07CC
     slti $v0, $s0, 0x3
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x2
    lh $a0, 0x4($s3)
    jal ShowTargetHit
     nop
    slti $v0, $s0, 0x3
.L801B07CC:
    beq $v0, $zero, .L801B0970
     addu $s2, $zero, $zero
    addiu $s0, $sp, 0x20
.L801B07D8:
    lui $a0, %hi(DrawMindblowBurstSpark)
    addiu $a0, $a0, %lo(DrawMindblowBurstSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x4($s3)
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
     addiu $a2, $s1, 0x8
    sh $zero, 0x1A($sp)
    jal func_80042DA8
     sh $zero, 0x18($sp)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v1, $zero, -0x12C
    subu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x1C($sp)
    andi $v0, $v0, 0x3FF
    addiu $v0, $v0, -0x200
    jal func_80042DA8
     sh $v0, 0x10($sp)
    addiu $a0, $sp, 0x10
    lh $a2, 0x6($s3)
    andi $v0, $v0, 0x3FF
    sll $a1, $a2, 1
    addu $a1, $a1, $a2
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a2
    sll $v1, $v1, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x200
    jal RotMatrixYXZ
     sh $v1, 0x12($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x18
    jal ApplyMatrixSV
     addiu $a2, $s1, 0x10
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B0908
     addiu $s2, $s2, 0x1
    addiu $v0, $v1, 0x7FF
.L801B0908:
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x800
    jal func_80042DA8
     sh $v0, 0x18($s1)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    slti $v0, $s2, 0x14
    beq $v0, $zero, .L801B0970
     nop
    j .L801B07D8
     nop
.L801B095C:
    addiu $s0, $s0, -0x7
    slti $v0, $s0, 0xF
    bne $v0, $zero, .L801B0970
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0970:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B0980:
    lw $ra, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop
