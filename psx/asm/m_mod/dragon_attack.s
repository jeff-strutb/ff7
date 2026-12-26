# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mod 801B0094 DrawDragonLimitPuffTask
# WHAT IT DOES: Draws one puff of light and moves it on.
# HOW: One of three animated sprites, three times as large as life, one picture for each frame. The puffs of the dragon rise by 100 in each frame. It
#      ends with its last picture.
# Entry: nothing; the running task holds the place and, in stepC, which sprite. Exit: the packet pointer moves on.
.section .text.DrawDragonLimitPuffTask, "ax", @progbits
.globl DrawDragonLimitPuffTask
DrawDragonLimitPuffTask:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x3000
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
    lui $v1, %hi(D_801BA268)
    addiu $v1, $v1, %lo(D_801BA268)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x16($s0)
    lui $a3, %hi(dragon_limit_packet_pointer)
    lw $a3, %lo(dragon_limit_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(dragon_limit_puff_animations)
    addiu $at, $at, %lo(dragon_limit_puff_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(dragon_limit_packet_pointer)
    sw $v0, %lo(dragon_limit_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(dragon_limit_puff_animations)
    addiu $s1, $s1, %lo(dragon_limit_puff_animations)
    bne $v0, $zero, .L801B018C
     ori $v0, $zero, 0x2
    lh $v1, 0x16($s0)
    nop
    bne $v1, $v0, .L801B0158
     nop
    lhu $v0, 0x6($s0)
    nop
    addiu $v0, $v0, -0x64
    sh $v0, 0x6($s0)
.L801B0158:
    lhu $v0, 0x2($s0)
    lh $v1, 0x16($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B018C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B018C:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_mod 801B01A4 DrawDragonLimitDragonTask
# WHAT IT DOES: Draws the dragon and moves it on.
# HOW: The last 16 places of its head are kept in a ring. From frame 15 on, 14 pieces stand between them, each turned to the place behind it and with
#      a size of its own; the first one is the head, four models and a fifth that changes with the frames. It flies on until the frame in stepD and
#      then rises in circles, up to 800 wide; a little later it also starts one puff in each frame. It gets light in frames 24 to 39 and dark again
#      from 50 frames after its arrival; with no light left it ends.
# Entry: nothing; the running task holds place and step, the circle's width in valueD and the frame of arrival in stepD. Exit: the packet pointer
#        moves on; the ring and the light change.
.section .text.DrawDragonLimitDragonTask, "ax", @progbits
.globl DrawDragonLimitDragonTask
DrawDragonLimitDragonTask:
    addiu $sp, $sp, -0xA8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0xA4($sp)
    sw $s6, 0xA0($sp)
    sw $s5, 0x9C($sp)
    sw $s4, 0x98($sp)
    sw $s3, 0x94($sp)
    sw $s2, 0x90($sp)
    sw $s1, 0x8C($sp)
    sw $s0, 0x88($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B0468
     nop
    addu $s5, $zero, $zero
    lui $s6, %hi(dragon_limit_trail)
    addiu $s6, $s6, %lo(dragon_limit_trail)
    lui $s4, %hi(D_801BA28A)
    addiu $s4, $s4, %lo(D_801BA28A)
    addiu $s3, $s4, -0xA
    sll $v0, $s5, 16
.L801B0210:
    sra $s1, $v0, 16
    lui $v1, %hi(dragon_limit_trail_head)
    lh $v1, %lo(dragon_limit_trail_head)($v1)
    addiu $a0, $sp, 0x60
    addu $v1, $v1, $s1
    addiu $v0, $v1, 0x1
    andi $v0, $v0, 0xF
    sll $v0, $v0, 3
    addu $v0, $v0, $s6
    addiu $v1, $v1, 0x2
    lhu $a3, 0x0($v0)
    andi $v1, $v1, 0xF
    sh $a3, 0x50($sp)
    lhu $t0, 0x2($v0)
    sll $v1, $v1, 3
    sh $t0, 0x52($sp)
    lhu $t1, 0x4($v0)
    addu $v1, $v1, $s6
    sh $t1, 0x54($sp)
    lhu $a2, 0x0($v1)
    addiu $a1, $sp, 0x10
    sh $a2, 0x58($sp)
    lhu $v0, 0x2($v1)
    subu $a2, $a2, $a3
    sh $v0, 0x5A($sp)
    lhu $v1, 0x4($v1)
    subu $v0, $v0, $t0
    sh $a2, 0x60($sp)
    sh $v0, 0x62($sp)
    sh $v1, 0x5C($sp)
    subu $v1, $v1, $t1
    jal BuildDirectionMatrix
     sh $v1, 0x64($sp)
    addiu $a0, $sp, 0x10
    sll $v0, $s1, 1
    lui $at, %hi(dragon_limit_body_scales)
    addiu $at, $at, %lo(dragon_limit_body_scales)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $a1, $sp, 0x68
    sw $v0, 0x70($sp)
    sw $v0, 0x6C($sp)
    jal ScaleMatrix
     sw $v0, 0x68($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $a1, $sp, 0x10
    addiu $s0, $sp, 0x30
    lh $v0, 0x50($sp)
    lh $v1, 0x52($sp)
    lh $a3, 0x54($sp)
    addu $a2, $s0, $zero
    sw $v0, 0x24($sp)
    sw $v1, 0x28($sp)
    jal CompMatrix
     sw $a3, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(dragon_limit_dragon_light)
    lh $a0, %lo(dragon_limit_dragon_light)($a0)
    ori $v0, $zero, 0x1000
    sll $v1, $a0, 8
    subu $v0, $v0, $v1
    sh $v0, 0x0($s4)
    ori $v0, $zero, 0x10
    beq $a0, $v0, .L801B0338
     ori $a1, $zero, 0x80
    ori $a1, $zero, 0x88
.L801B0338:
    bne $s1, $zero, .L801B0408
     sw $a1, -0x6($s4)
    addu $s0, $zero, $zero
    lui $s1, %hi(dragon_limit_head_models)
    addiu $s1, $s1, %lo(dragon_limit_head_models)
    addu $a0, $s3, $zero
.L801B0350:
    ori $a2, $zero, 0xC
    sll $v0, $s0, 16
    sra $v0, $v0, 14
    addu $v0, $v0, $s1
    lui $a3, %hi(dragon_limit_packet_pointer)
    lw $a3, %lo(dragon_limit_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $v0, 0x0($v0)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, 0x0($s3)
    addiu $v1, $s0, 0x1
    addu $s0, $v1, $zero
    addu $a3, $v0, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x4
    lui $at, %hi(dragon_limit_packet_pointer)
    sw $a3, %lo(dragon_limit_packet_pointer)($at)
    bne $v1, $zero, .L801B0350
     addu $a0, $s3, $zero
    lui $v1, 0x5555
    lhu $v0, 0x2($s2)
    ori $v1, $v1, 0x5556
    sll $v0, $v0, 16
    sra $t0, $v0, 16
    mult $t0, $v1
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $t0, $t0, $v0
    sll $t0, $t0, 16
    sra $t0, $t0, 14
    lui $at, %hi(dragon_limit_moving_head_models)
    addiu $at, $at, %lo(dragon_limit_moving_head_models)
    addu $at, $at, $t0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    j .L801B043C
     sw $v0, 0x0($s3)
.L801B0408:
    addiu $a0, $s4, -0xA
    ori $a2, $zero, 0xC
    sll $v0, $s1, 2
    lui $a3, %hi(dragon_limit_packet_pointer)
    lw $a3, %lo(dragon_limit_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $at, %hi(dragon_limit_body_models)
    addiu $at, $at, %lo(dragon_limit_body_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    sw $v0, -0xA($s4)
.L801B043C:
    jal DrawEffectModel
     nop
    lui $at, %hi(dragon_limit_packet_pointer)
    sw $v0, %lo(dragon_limit_packet_pointer)($at)
    addiu $v0, $s5, 0x1
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xE
    bne $v0, $zero, .L801B0210
     sll $v0, $s5, 16
.L801B0468:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B07F0
     nop
    lh $v0, 0x2($s2)
    lh $v1, 0x1A($s2)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B04F0
     ori $v0, $zero, 0x320
    lh $v0, 0x2($s2)
    lhu $a1, 0xC($s2)
    lhu $v1, 0x8($s2)
    lhu $a2, 0x10($s2)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 4
    lhu $v0, 0x4($s2)
    addu $v1, $v1, $a2
    sh $v1, 0x8($s2)
    addu $v0, $v0, $a1
    jal rsin
     sh $v0, 0x4($s2)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    lhu $v0, 0x6($s2)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    j .L801B053C
     sh $v0, 0x6($s2)
.L801B04F0:
    lh $v1, 0x18($s2)
    nop
    beq $v1, $v0, .L801B0508
     addu $a0, $v1, $zero
    addiu $v0, $a0, 0x50
    sh $v0, 0x18($s2)
.L801B0508:
    lh $a0, 0x2($s2)
    jal rsin
     sll $a0, $a0, 9
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lhu $a0, 0x6($s2)
    sra $v1, $v1, 12
    addiu $a0, $a0, -0x64
    addu $a0, $a0, $v1
    sh $a0, 0x6($s2)
.L801B053C:
    lh $v0, 0x1A($s2)
    lh $v1, 0x2($s2)
    addiu $v0, $v0, 0x5
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B06C0
     nop
    jal func_80042DA8
     nop
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    addu $s0, $v0, $zero
    mult $v0, $v1
    lui $a0, %hi(DrawDragonLimitPuffTask)
    addiu $a0, $a0, %lo(DrawDragonLimitPuffTask)
    sra $v1, $s0, 31
    mfhi $v0
    addu $v0, $v0, $s0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 1
    subu $s0, $s0, $v1
    jal StartEffectTask
     addiu $s0, $s0, 0x1
    sll $s1, $v0, 5
    lui $a0, %hi(effect_tasks)
    addiu $a0, $a0, %lo(effect_tasks)
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    lui $v0, %hi(dragon_limit_trail_head)
    lh $v0, %lo(dragon_limit_trail_head)($v0)
    lui $v1, %hi(dragon_limit_trail)
    addiu $v1, $v1, %lo(dragon_limit_trail)
    addu $v0, $v0, $s0
    andi $v0, $v0, 0xF
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    addu $s1, $s1, $a0
    sh $v1, 0x4($s1)
    lhu $v1, 0x2($v0)
    lui $s0, 0x1062
    sh $v1, 0x6($s1)
    lhu $v0, 0x4($v0)
    ori $s0, $s0, 0x4DD3
    jal func_80042DA8
     sh $v0, 0x8($s1)
    mult $v0, $s0
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s1)
    mult $v0, $s0
    lhu $a1, 0x8($s1)
    ori $v1, $zero, 0x2
    sh $v1, 0x16($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x8($s1)
.L801B06C0:
    lh $a0, 0x2($s2)
    jal rsin
     sll $a0, $a0, 8
    lh $v1, 0x18($s2)
    nop
    mult $v0, $v1
    lui $a0, %hi(dragon_limit_trail_head)
    lh $a0, %lo(dragon_limit_trail_head)($a0)
    nop
    sll $a0, $a0, 3
    lhu $v1, 0x4($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(dragon_limit_trail)
    addiu $at, $at, %lo(dragon_limit_trail)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lh $a0, 0x2($s2)
    jal rcos
     sll $a0, $a0, 8
    lh $v1, 0x18($s2)
    nop
    mult $v0, $v1
    lui $a0, %hi(dragon_limit_trail_head)
    lh $a0, %lo(dragon_limit_trail_head)($a0)
    nop
    sll $a1, $a0, 3
    lhu $v1, 0x8($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801BA334)
    addiu $at, $at, %lo(D_801BA334)
    addu $at, $at, $a1
    sh $v1, 0x0($at)
    lhu $v0, 0x6($s2)
    addiu $a0, $a0, -0x1
    lui $at, %hi(D_801BA332)
    addiu $at, $at, %lo(D_801BA332)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lhu $v0, 0x2($s2)
    andi $a0, $a0, 0xF
    lui $at, %hi(dragon_limit_trail_head)
    sh $a0, %lo(dragon_limit_trail_head)($at)
    addiu $v0, $v0, -0x18
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L801B07A0
     nop
    lui $v0, %hi(dragon_limit_dragon_light)
    lhu $v0, %lo(dragon_limit_dragon_light)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(dragon_limit_dragon_light)
    sh $v0, %lo(dragon_limit_dragon_light)($at)
.L801B07A0:
    lh $v0, 0x1A($s2)
    lh $v1, 0x2($s2)
    addiu $v0, $v0, 0x32
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B07E0
     nop
    lui $v0, %hi(dragon_limit_dragon_light)
    lhu $v0, %lo(dragon_limit_dragon_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(dragon_limit_dragon_light)
    sh $v0, %lo(dragon_limit_dragon_light)($at)
    sll $v0, $v0, 16
    bne $v0, $zero, .L801B07E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B07E0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B07F0:
    lw $ra, 0xA4($sp)
    lw $s6, 0xA0($sp)
    lw $s5, 0x9C($sp)
    lw $s4, 0x98($sp)
    lw $s3, 0x94($sp)
    lw $s2, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0xA8
    jr $ra
     nop

# @routine m_mod 801B081C DrawDragonLimitGlowTask
# WHAT IT DOES: Draws the glow round the target.
# HOW: A model that grows for 16 frames and gets smaller again from frame 45 on. It ends after 60 frames.
# Entry: nothing; the running task holds the place and the size in valueD. Exit: the packet pointer moves on.
.section .text.DrawDragonLimitGlowTask, "ax", @progbits
.globl DrawDragonLimitGlowTask
DrawDragonLimitGlowTask:
    addiu $sp, $sp, -0x90
    lui $a0, %hi(dragon_limit_glow_turn)
    addiu $a0, $a0, %lo(dragon_limit_glow_turn)
    sw $s0, 0x80($sp)
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x88($sp)
    sw $s1, 0x84($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     addu $s1, $v0, $v1
    addu $a0, $s0, $zero
    lh $v1, 0x18($s1)
    addiu $a1, $sp, 0x10
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    sw $v0, 0x18($sp)
    sw $v0, 0x14($sp)
    jal ScaleMatrix
     sw $v0, 0x10($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x60
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x3C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(dragon_limit_glow_request)
    addiu $a0, $a0, %lo(dragon_limit_glow_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(dragon_limit_packet_pointer)
    lw $a3, %lo(dragon_limit_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(dragon_limit_packet_pointer)
    sw $v0, %lo(dragon_limit_packet_pointer)($at)
    bne $v1, $zero, .L801B097C
     nop
    lhu $v0, 0x1A($s1)
    lh $v1, 0x2($s1)
    addiu $v0, $v0, 0x1
    slti $v1, $v1, 0x10
    beq $v1, $zero, .L801B0934
     sh $v0, 0x1A($s1)
    lhu $v0, 0x18($s1)
    nop
    addiu $v0, $v0, 0x8
    sh $v0, 0x18($s1)
.L801B0934:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x2D
    bne $v0, $zero, .L801B0958
     ori $v1, $zero, 0x3C
    lhu $v0, 0x18($s1)
    nop
    addiu $v0, $v0, -0x8
    sh $v0, 0x18($s1)
.L801B0958:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B097C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B097C:
    lw $ra, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_mod 801B0994 DrawDragonLimitOrbTask
# WHAT IT DOES: Draws one of the orbs round the target.
# HOW: A sprite on the ground, on a circle that gets wider for 16 frames and narrower from frame 45 on; the orb is the lighter the wider the
#      circle is. Four pictures follow each other. It ends after 60 frames.
# Entry: nothing; the running task holds the middle, the angle in valueC, which sprite in stepC, the circle in valueD and the picture in stepD.
# Exit: the packet pointer moves on.
.section .text.DrawDragonLimitOrbTask, "ax", @progbits
.globl DrawDragonLimitOrbTask
DrawDragonLimitOrbTask:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x14($s0)
    jal rsin
     nop
    lh $v1, 0x18($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x4($s0)
    mflo $v0
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x10($sp)
    lh $a0, 0x14($s0)
    jal rcos
     nop
    lh $v1, 0x18($s0)
    nop
    mult $v0, $v1
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x3000
    lhu $v1, 0x8($s0)
    addu $a2, $zero, $zero
    sh $zero, 0x12($sp)
    mflo $v0
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal PlaceScaledBillboard
     sh $v1, 0x14($sp)
    lh $v1, 0x1A($s0)
    lui $a1, %hi(D_801BA324)
    addiu $a1, $a1, %lo(D_801BA324)
    bgez $v1, .L801B0A44
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L801B0A44:
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    addiu $a0, $a1, -0x8
    sh $v0, 0x0($a1)
    lh $v0, 0x16($s0)
    lui $a3, %hi(dragon_limit_packet_pointer)
    lw $a3, %lo(dragon_limit_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(dragon_limit_orb_animations)
    addiu $at, $at, %lo(dragon_limit_orb_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $a2, $zero, 0xC
    sw $v0, -0x8($a1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lbu $v0, 0x18($s0)
    nop
    lui $at, %hi(D_801BA322)
    sb $v0, %lo(D_801BA322)($at)
    lui $at, %hi(D_801BA321)
    sb $v0, %lo(D_801BA321)($at)
    lui $at, %hi(D_801BA320)
    sb $v0, %lo(D_801BA320)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(dragon_limit_packet_pointer)
    sw $v0, %lo(dragon_limit_packet_pointer)($at)
    bne $v1, $zero, .L801B0B38
     nop
    lhu $v0, 0x1A($s0)
    lh $v1, 0x2($s0)
    addiu $v0, $v0, 0x1
    slti $v1, $v1, 0x10
    beq $v1, $zero, .L801B0AF0
     sh $v0, 0x1A($s0)
    lhu $v0, 0x18($s0)
    nop
    addiu $v0, $v0, 0x8
    sh $v0, 0x18($s0)
.L801B0AF0:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x2D
    bne $v0, $zero, .L801B0B14
     ori $v1, $zero, 0x3C
    lhu $v0, 0x18($s0)
    nop
    addiu $v0, $v0, -0x8
    sh $v0, 0x18($s0)
.L801B0B14:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0B38
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0B38:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_mod 801B0B4C StartDragonLimitHealTask
# WHAT IT DOES: Starts the light that comes down round the attacker.
# HOW: Two puffs in each of 30 frames, at random places on a circle, 30 lower with each frame.
# Entry: nothing; the running task holds the place and, in stepC, which puffs. Exit: nothing.
.section .text.StartDragonLimitHealTask, "ax", @progbits
.globl StartDragonLimitHealTask
StartDragonLimitHealTask:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0CC8
     addu $s2, $v0, $v1
    addu $s3, $zero, $zero
.L801B0B8C:
    jal func_80042DA8
     nop
    bgez $v0, .L801B0BA0
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0BA0:
    lui $a0, %hi(DrawDragonLimitPuffTask)
    addiu $a0, $a0, %lo(DrawDragonLimitPuffTask)
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    jal StartEffectTask
     subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal rsin
     addu $s1, $s1, $v0
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    lhu $v0, 0x4($s2)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s1)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    addu $a0, $s0, $zero
    lh $a1, 0x2($s2)
    lhu $a2, 0x6($s2)
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 1
    addu $a2, $a2, $v1
    sra $a1, $v0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a1
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $v0, $v0, $a2
    addiu $v0, $v0, -0x320
    jal rcos
     sh $v0, 0x6($s1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    lhu $v0, 0x8($s2)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lhu $v1, 0x16($s2)
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0B8C
     sh $v1, 0x16($s1)
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0CC8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0CC8:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_mod 801B0CE8 DirectDragonLimitTask
# WHAT IT DOES: Runs the limit break at one target.
# HOW: Frame 10 starts the dragon 4800 behind the attacker's place, 1200 high, with a step of 200 towards the target. Frame 34 plays its sound. When
#      it arrives, the glow and 32 orbs start and the stage gets dark. 20 frames later the target is hit; 40 and 60 frames later the
#      two lights come down round the attacker, each with a sound. At 90 frames the task ends and the stage gets light again.
# Entry: nothing; the running task holds the attacker's place, the target's place (step) and both numbers. Exit: nothing.
.section .text.DirectDragonLimitTask, "ax", @progbits
.globl DirectDragonLimitTask
DirectDragonLimitTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1248
     addu $s3, $v0, $s2
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B0F30
     ori $v0, $zero, 0x22
    addu $s1, $zero, $zero
    lh $v1, 0xC($s3)
    lh $a0, 0x4($s3)
    lh $v0, 0x10($s3)
    lh $a1, 0x8($s3)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    addu $s0, $v0, $zero
    lui $a0, %hi(DrawDragonLimitDragonTask)
    addiu $a0, $a0, %lo(DrawDragonLimitDragonTask)
    jal StartEffectTask
     addu $s4, $s0, $zero
    sll $v0, $v0, 5
    addu $s2, $v0, $s2
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 6
    lhu $v1, 0x4($s3)
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s2)
    lui $a1, %hi(dragon_limit_trail)
    addiu $a1, $a1, %lo(dragon_limit_trail)
    lhu $a0, 0x8($s3)
    addiu $v1, $zero, -0x4B0
    sh $v1, 0x6($s2)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 6
    sra $v0, $v0, 12
    subu $a0, $a0, $v0
    sh $a0, 0x8($s2)
.L801B0DE4:
    sll $v1, $s1, 16
    sra $v1, $v1, 13
    lhu $v0, 0x4($s2)
    addu $v1, $v1, $a1
    sh $v0, 0x0($v1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x2($v1)
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lhu $a0, 0x8($s2)
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B0DE4
     sh $a0, 0x4($v1)
    lhu $v1, 0xC($s3)
    lhu $v0, 0x4($s2)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x10($sp)
    lhu $v1, 0x10($s3)
    lhu $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x14($sp)
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    sll $v0, $v0, 16
    sra $s1, $v0, 16
    mult $s1, $v1
    sll $s0, $s4, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    sra $v0, $v0, 31
    sh $zero, 0x18($s2)
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x1A($s2)
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    jal rcos
     sh $v1, 0xC($s2)
    ori $a0, $zero, 0x3E8
    div $zero, $a0, $s1
    bne $s1, $zero, .L801B0EE4
     nop
    break 7
.L801B0EE4:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B0EFC
     lui $at, 0x8000
    bne $a0, $at, .L801B0EFC
     nop
    break 6
.L801B0EFC:
    mflo $a0
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    lhu $v0, 0x1A($s2)
    srl $v1, $v1, 9
    sh $v1, 0x10($s2)
    addiu $v0, $v0, 0xA
    sh $a0, 0xE($s2)
    sh $v0, 0x1A($s3)
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x22
.L801B0F30:
    bne $v1, $v0, .L801B0F64
     ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal GetSoundPan
     addiu $a0, $s3, 0x4
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x69
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B0F64:
    lh $v1, 0x2($s3)
    lh $v0, 0x1A($s3)
    nop
    bne $v1, $v0, .L801B10BC
     addiu $v0, $v0, 0x14
    lui $a0, %hi(DrawDragonLimitGlowTask)
    addiu $a0, $a0, %lo(DrawDragonLimitGlowTask)
    jal StartEffectTask
     addu $s1, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0xC($s3)
    addu $s2, $v0, $v1
    sh $a0, 0x4($s2)
    lhu $v0, 0xE($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x10($s3)
    sh $zero, 0x18($s2)
    sh $v0, 0x8($s2)
.L801B0FB8:
    lui $a0, %hi(DrawDragonLimitOrbTask)
    addiu $a0, $a0, %lo(DrawDragonLimitOrbTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0xC($s3)
    addu $s2, $v0, $v1
    sh $a0, 0x4($s2)
    lhu $v0, 0xE($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x10($s3)
    jal func_80042DA8
     sh $v0, 0x8($s2)
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x16($s2)
    addu $a1, $v0, $zero
    bgez $a1, .L801B1024
     sll $a0, $s1, 16
    addiu $v0, $a1, 0x3
.L801B1024:
    addiu $v1, $s1, 0x1
    addu $s1, $v1, $zero
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $a1, $v0
    sra $a0, $a0, 9
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x20
    sh $v0, 0x1A($s2)
    sh $zero, 0x18($s2)
    bne $v1, $zero, .L801B0FB8
     sh $a0, 0x14($s2)
    ori $a0, $zero, 0x1000
    ori $v0, $zero, 0x10
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    ori $v0, $zero, 0x29
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal GetSoundPan
     addiu $a0, $s3, 0xC
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x241
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lh $v0, 0x1A($s3)
    lh $v1, 0x2($s3)
    addiu $v0, $v0, 0x14
.L801B10BC:
    bne $v1, $v0, .L801B10D0
     nop
    lh $a0, 0x1C($s3)
    jal ShowTargetHit
     nop
.L801B10D0:
    lh $v0, 0x1A($s3)
    lh $v1, 0x2($s3)
    addiu $v0, $v0, 0x28
    bne $v1, $v0, .L801B1170
     nop
    lui $a0, %hi(StartDragonLimitHealTask)
    addiu $a0, $a0, %lo(StartDragonLimitHealTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x1E($s3)
    addu $s2, $v0, $v1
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
     addiu $a2, $s2, 0x4
    ori $v0, $zero, 0x28
    sh $zero, 0x16($s2)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal GetSoundPan
     addiu $a0, $s3, 0x4
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x1F
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B1170:
    lh $v0, 0x1A($s3)
    lh $v1, 0x2($s3)
    addiu $v0, $v0, 0x3C
    bne $v1, $v0, .L801B1214
     nop
    lui $a0, %hi(StartDragonLimitHealTask)
    addiu $a0, $a0, %lo(StartDragonLimitHealTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x1E($s3)
    addu $s2, $v0, $v1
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
     addiu $a2, $s2, 0x4
    ori $v0, $zero, 0x1
    sh $v0, 0x16($s2)
    ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal GetSoundPan
     addiu $a0, $s3, 0x4
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B1214:
    lhu $v0, 0x2($s3)
    lh $v1, 0x1A($s3)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $v1, $v1, 0x5A
    bne $v0, $v1, .L801B1248
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1248:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_mod 801B126C StartDragonLimitOnTarget
# WHAT IT DOES: Starts the limit break at one target.
# HOW: The task gets both actors' places and numbers. The frame of arrival stands at 300 until the dragon is started.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartDragonLimitOnTarget, "ax", @progbits
.globl StartDragonLimitOnTarget
StartDragonLimitOnTarget:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(DirectDragonLimitTask)
    addiu $a0, $a0, %lo(DirectDragonLimitTask)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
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
     addiu $a2, $s0, 0x4
    lui $a0, %hi(D_80151A4C)
    addiu $a0, $a0, %lo(D_80151A4C)
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s2
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lhu $v1, 0x0($v0)
    nop
    sh $v1, 0xC($s0)
    lhu $v1, 0x2($v0)
    nop
    sh $v1, 0xE($s0)
    lhu $v1, 0x4($v0)
    ori $v0, $zero, 0x12C
    sh $s1, 0x1E($s0)
    sh $s2, 0x1C($s0)
    sh $v0, 0x1A($s0)
    sh $v1, 0x10($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
