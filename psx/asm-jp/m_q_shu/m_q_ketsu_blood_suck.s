# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_q_shu 801B0138 DrawAbsorbingDrop
# WHAT IT DOES: Draws one drop that falls from a ball of light.
# HOW: One of two animated sprites, played over and over. It sinks by 100 a frame for ten frames.
# Entry: nothing; the running task holds the place, and in valueC which sprite it is. Exit: the packet pointer moves on.
.section .text.DrawAbsorbingDrop, "ax", @progbits
.globl DrawAbsorbingDrop
DrawAbsorbingDrop:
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
    lh $v0, 0x14($s0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(absorbing_drop_animations)
    addiu $at, $at, %lo(absorbing_drop_animations)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lh $v0, 0x2($s0)
    lw $v1, 0x4($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B01A4
     nop
    break 7
.L801B01A4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B01BC
     lui $at, 0x8000
    bne $v0, $at, .L801B01BC
     nop
    break 6
.L801B01BC:
    mfhi $a1
    ori $a2, $zero, 0xC
    lui $a3, %hi(absorbing_packet_pointer)
    lw $a3, %lo(absorbing_packet_pointer)($a3)
    lui $v1, %hi(D_801BDAA4)
    addiu $v1, $v1, %lo(D_801BDAA4)
    addiu $a0, $v1, -0x8
    sh $a1, 0x0($v1)
    lh $v0, 0x14($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v0, 2
    lui $at, %hi(absorbing_drop_animations)
    addiu $at, $at, %lo(absorbing_drop_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(absorbing_packet_pointer)
    sw $v0, %lo(absorbing_packet_pointer)($at)
    bne $v1, $zero, .L801B0250
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0x2($s0)
    addiu $v0, $v0, 0x64
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B0250
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0250:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_q_shu 801B0264 DrawAbsorbingWhirl
# WHAT IT DOES: Draws one light of the whirl round the target.
# HOW: It runs round the place on a circle that gets a tenth narrower in each of its 20 frames, and rises by 50.
# Entry: nothing; the running task holds the place, the angle in valueC, the circle's radius in valueD and the height in stepD. Exit: the packet
#      pointer moves on.
.section .text.DrawAbsorbingWhirl, "ax", @progbits
.globl DrawAbsorbingWhirl
DrawAbsorbingWhirl:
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
    ori $a1, $zero, 0x2000
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x14($sp)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x1A($s0)
    addu $a2, $zero, $zero
    addu $v0, $v0, $v1
    jal PlaceScaledBillboard
     sh $v0, 0x12($sp)
    lh $v0, 0x2($s0)
    lui $v1, %hi(absorbing_whirl_pictures)
    lw $v1, %lo(absorbing_whirl_pictures)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0320
     nop
    break 7
.L801B0320:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0338
     lui $at, 0x8000
    bne $v0, $at, .L801B0338
     nop
    break 6
.L801B0338:
    mfhi $v1
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(absorbing_packet_pointer)
    lw $a3, %lo(absorbing_packet_pointer)($a3)
    lui $v0, %hi(D_801BDAB8)
    addiu $v0, $v0, %lo(D_801BDAB8)
    addiu $a0, $v0, -0x8
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(absorbing_packet_pointer)
    sw $v0, %lo(absorbing_packet_pointer)($at)
    bne $v1, $zero, .L801B03E8
     lui $v1, 0x6666
    lhu $a1, 0x18($s0)
    ori $v1, $v1, 0x6667
    sll $a0, $a1, 16
    sra $v0, $a0, 16
    sra $a0, $a0, 31
    mult $v0, $v1
    lhu $v0, 0x1A($s0)
    lhu $v1, 0x2($s0)
    addiu $v0, $v0, -0x32
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    sh $v0, 0x1A($s0)
    lhu $v0, 0x14($s0)
    sra $v1, $v1, 16
    addiu $v0, $v0, 0x80
    sh $v0, 0x14($s0)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $a0
    subu $a1, $a1, $v0
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B03E8
     sh $a1, 0x18($s0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B03E8:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_q_shu 801B04B4 DrawAbsorbingBall
# WHAT IT DOES: Draws one ball of light that flies back to the attacker.
# HOW: It grows for 30 frames at the target. For ten frames it flies, on a circle round its path that opens and closes, and leaves a spark behind
#      in each. Then it gets smaller again and lets drops fall. It ends at frame 60.
# Entry: nothing; the running task holds place and step, the size in stepC and what the size is divided by in target; the circle is in valueC and
#      valueD, and stepD opens it. Exit: the packet pointer moves on.
.section .text.DrawAbsorbingBall, "ax", @progbits
.globl DrawAbsorbingBall
DrawAbsorbingBall:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $s3
    lh $a0, 0x14($s1)
    jal rsin
     nop
    lh $v1, 0x18($s1)
    nop
    mult $v0, $v1
    lhu $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x10($sp)
    lh $a0, 0x14($s1)
    jal rcos
     nop
    lh $v1, 0x18($s1)
    nop
    mult $v0, $v1
    lhu $v1, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x12($sp)
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x14($sp)
    lh $v1, 0x16($s1)
    lh $v0, 0x1C($s1)
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    div $zero, $a1, $v0
    bne $v0, $zero, .L801B0568
     nop
    break 7
.L801B0568:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0580
     lui $at, 0x8000
    bne $a1, $at, .L801B0580
     nop
    break 6
.L801B0580:
    mflo $a1
    addiu $a0, $sp, 0x10
    addu $a2, $zero, $zero
    sll $a1, $a1, 16
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    lh $v0, 0x2($s1)
    lui $v1, %hi(absorbing_ball_pictures)
    lw $v1, %lo(absorbing_ball_pictures)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B05B8
     nop
    break 7
.L801B05B8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B05D0
     lui $at, 0x8000
    bne $v0, $at, .L801B05D0
     nop
    break 6
.L801B05D0:
    mfhi $v1
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(absorbing_packet_pointer)
    lw $a3, %lo(absorbing_packet_pointer)($a3)
    lui $v0, %hi(D_801BDAD0)
    addiu $v0, $v0, %lo(D_801BDAD0)
    addiu $a0, $v0, -0x8
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(absorbing_packet_pointer)
    sw $v0, %lo(absorbing_packet_pointer)($at)
    bne $v1, $zero, .L801B08C0
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x1E
    beq $v0, $zero, .L801B063C
     nop
    lhu $v0, 0x16($s1)
    nop
    addiu $v0, $v0, 0xC0
    sh $v0, 0x16($s1)
.L801B063C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x1E
    sltiu $v0, $v0, 0xA
    beq $v0, $zero, .L801B0798
     lui $s0, 0x51EB
    ori $s0, $s0, 0x851F
    lhu $a3, 0x1A($s1)
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lhu $a1, 0xE($s1)
    lhu $a2, 0x10($s1)
    addiu $a3, $a3, 0xCC
    sll $a0, $a3, 16
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    sra $a0, $a0, 16
    sh $a3, 0x1A($s1)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x6($s1)
    jal rsin
     sh $v1, 0x8($s1)
    lui $a0, %hi(DrawAbsorbingBallSpark)
    addiu $a0, $a0, %lo(DrawAbsorbingBallSpark)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    lhu $v0, 0x14($s1)
    srl $v1, $v1, 8
    sh $v1, 0x18($s1)
    addiu $v0, $v0, 0x200
    jal StartEffectTask
     sh $v0, 0x14($s1)
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s2, $v0, $s3
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x4($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042BE0
     sh $a0, 0x4($s2)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x6($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042BE0
     sh $a0, 0x6($s2)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x8($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    sh $a0, 0x8($s2)
.L801B0798:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x29
    bne $v0, $zero, .L801B089C
     lui $s0, 0x1B4E
    lui $a0, %hi(DrawAbsorbingDrop)
    addiu $a0, $a0, %lo(DrawAbsorbingDrop)
    lhu $v0, 0x16($s1)
    ori $s0, $s0, 0x81B5
    addiu $v0, $v0, -0x100
    jal StartEffectTask
     sh $v0, 0x16($s1)
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s2, $v0, $s3
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    lhu $v1, 0x4($s1)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x12C
    jal func_80042BE0
     sh $v1, 0x4($s2)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    lhu $v1, 0x6($s1)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x12C
    jal func_80042BE0
     sh $v1, 0x6($s2)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    lhu $v1, 0x8($s1)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x12C
    jal func_80042BE0
     sh $v1, 0x8($s2)
    andi $v0, $v0, 0x1
    sh $v0, 0x14($s2)
.L801B089C:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x3C
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B08C0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B08C0:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_q_shu 801B08E0 DrawAbsorbingModel
# WHAT IT DOES: Draws the thing that flies to the target and sucks there.
# HOW: A half clear model that turns, with five textures in turn, three times its size. It comes in and gets brighter for 20 frames. For 30 more it
#      stays and is surrounded by the lights of a whirl; three balls of light leave it between frames 38 and 43. Then it fades and ends.
# Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
.section .text.DrawAbsorbingModel, "ax", @progbits
.globl DrawAbsorbingModel
DrawAbsorbingModel:
    addiu $sp, $sp, -0x80
    sw $ra, 0x7C($sp)
    sw $s4, 0x78($sp)
    sw $s3, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    lui $a1, %hi(D_801B0000)
    addiu $a1, $a1, %lo(D_801B0000)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x50($sp)
    sw $v1, 0x54($sp)
    sw $a0, 0x58($sp)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x5C($sp)
    addiu $a0, $sp, 0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sh $zero, 0x64($sp)
    sh $zero, 0x60($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $s3
    lhu $v0, 0x2($s1)
    addiu $a1, $sp, 0x10
    sll $v0, $v0, 7
    jal RotMatrixYXZ
     sh $v0, 0x62($sp)
    lui $a1, %hi(absorbing_model_scale)
    addiu $a1, $a1, %lo(absorbing_model_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(absorbing_brightness)
    lhu $v0, %lo(absorbing_brightness)($v0)
    lui $v1, 0x6666
    sh $v0, 0x5A($sp)
    lhu $v0, 0x2($s1)
    ori $v1, $v1, 0x6667
    sll $v0, $v0, 16
    sra $a3, $v0, 16
    mult $a3, $v1
    addiu $a0, $sp, 0x50
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    addiu $a1, $a1, 0x70
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $a3, $a3, $v0
    sll $a3, $a3, 16
    sra $a3, $a3, 16
    sll $v0, $a3, 1
    addu $v0, $v0, $a3
    lui $a3, %hi(absorbing_packet_pointer)
    lw $a3, %lo(absorbing_packet_pointer)($a3)
    sll $v0, $v0, 6
    jal DrawEffectModel
     sh $v0, 0x5E($sp)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(absorbing_packet_pointer)
    sw $v0, %lo(absorbing_packet_pointer)($at)
    bne $v1, $zero, .L801B0C38
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B0A98
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    lhu $a0, 0x10($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lui $v1, %hi(absorbing_brightness)
    lhu $v1, %lo(absorbing_brightness)($v1)
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0x6
    sh $v0, 0x8($s1)
    lui $at, %hi(absorbing_brightness)
    sh $v1, %lo(absorbing_brightness)($at)
.L801B0A98:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x14
    sltiu $v0, $v0, 0x1E
    beq $v0, $zero, .L801B0B14
     nop
    addu $s2, $zero, $zero
    addu $s4, $s3, $zero
    ori $s3, $zero, 0x3E8
.L801B0ABC:
    lui $a0, %hi(DrawAbsorbingWhirl)
    addiu $a0, $a0, %lo(DrawAbsorbingWhirl)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s0, $v0, $s4
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    jal func_80042BE0
     sh $v0, 0x8($s0)
    addiu $v1, $s2, 0x1
    addu $s2, $v1, $zero
    andi $v0, $v0, 0xFFF
    sll $v1, $v1, 16
    sh $v0, 0x14($s0)
    sh $s3, 0x18($s0)
    blez $v1, .L801B0ABC
     sh $s3, 0x1A($s0)
.L801B0B14:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x26
    sltiu $v0, $v0, 0x6
    beq $v0, $zero, .L801B0BEC
     nop
    lhu $v0, 0x2($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B0BEC
     nop
    lui $a0, %hi(DrawAbsorbingBall)
    addiu $a0, $a0, %lo(DrawAbsorbingBall)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s1)
    addu $s0, $v0, $v1
    sh $a0, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    addiu $v0, $v0, -0x1F4
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x8($s0)
    lhu $v0, 0xC($s1)
    nop
    subu $v0, $zero, $v0
    sll $v0, $v0, 1
    sh $v0, 0xC($s0)
    lhu $v0, 0xE($s1)
    nop
    subu $v0, $zero, $v0
    sll $v0, $v0, 1
    sh $v0, 0xE($s0)
    lhu $v1, 0x10($s1)
    ori $v0, $zero, 0x100
    sh $v0, 0x16($s0)
    sh $zero, 0x1A($s0)
    sh $zero, 0x18($s0)
    subu $v1, $zero, $v1
    sll $v1, $v1, 1
    sh $v1, 0x10($s0)
    lh $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x26
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    addiu $v0, $v0, 0x5
    sh $v0, 0x1C($s0)
.L801B0BEC:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x33
    bne $v0, $zero, .L801B0C28
     nop
    lui $v0, %hi(absorbing_brightness)
    lhu $v0, %lo(absorbing_brightness)($v0)
    nop
    addiu $v0, $v0, -0x6
    lui $at, %hi(absorbing_brightness)
    sh $v0, %lo(absorbing_brightness)($at)
    sll $v0, $v0, 16
    bne $v0, $zero, .L801B0C28
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0C28:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0C38:
    lw $ra, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_q_shu 801B1028 StartAbsorbing
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task that changes the packet buffers, sends the textures to video RAM, starts a run for each target, four frames apart, and plays
#      the attacker's sound.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartAbsorbing, "ax", @progbits
.globl StartAbsorbing
StartAbsorbing:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(AbsorbingPacketBufferTask)
    addiu $a0, $a0, %lo(AbsorbingPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(absorbing_textures)
    addiu $a0, $a0, %lo(absorbing_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartAbsorbingOnTarget)
    addiu $a3, $a3, %lo(StartAbsorbingOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x7E
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
