# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpyu 801B037C StartCoinThrowEffect
# WHAT IT DOES: Starts the effect of the command Coin.
# HOW: Sets the coin's model and motion 3, which sprays coins over all targets, and starts the common part.
# Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
.section .text.StartCoinThrowEffect, "ax", @progbits
.globl StartCoinThrowEffect
StartCoinThrowEffect:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(coin_model)
    addiu $v0, $v0, %lo(coin_model)
    lui $at, %hi(yuffie_throw_model)
    sw $v0, %lo(yuffie_throw_model)($at)
    ori $v0, $zero, 0x3
    sw $ra, 0x10($sp)
    lui $at, %hi(yuffie_throw_motion)
    sw $v0, %lo(yuffie_throw_motion)($at)
    jal StartYuffieWeaponThrow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_wpyu 801B11F8 DrawThrownCoin
# WHAT IT DOES: Moves and draws one coin of the command Coin.
# HOW: The coin flies for 4 frames and stays where it is. It is shown at eight tenths of its size and turned to the way it flies. From frame 6 on it
#      fades, and the task ends on frame 10. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task is the coin. Exit: the packet pointer moves on.
.section .text.DrawThrownCoin, "ax", @progbits
.globl DrawThrownCoin
DrawThrownCoin:
    addiu $sp, $sp, -0xA0
    addiu $a0, $sp, 0x10
    sw $s2, 0x90($sp)
    addiu $s2, $sp, 0x18
    addu $a1, $s2, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    ori $v0, $zero, 0x400
    sh $v0, 0x14($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x9C($sp)
    sw $s4, 0x98($sp)
    sw $s3, 0x94($sp)
    sw $s1, 0x8C($sp)
    sw $s0, 0x88($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s4, $v1, $v0
    lh $v0, 0x4($s4)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s4)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s4)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0xC($s4)
    addiu $s3, $sp, 0x68
    sw $v0, 0x68($sp)
    lh $v0, 0xE($s4)
    addu $a0, $s3, $zero
    sw $v0, 0x6C($sp)
    lh $v0, 0x10($s4)
    addu $a1, $s3, $zero
    jal func_8003A08C
     sw $v0, 0x70($sp)
    lui $a0, %hi(yuffie_throw_model_axis)
    addiu $a0, $a0, %lo(yuffie_throw_model_axis)
    addu $a1, $s3, $zero
    addiu $s1, $sp, 0x78
    jal AngleBetweenVectors
     addu $a2, $s1, $zero
    addu $a0, $v0, $zero
    addiu $s0, $sp, 0x38
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    jal MulMatrix2
     addu $a1, $s2, $zero
    addu $a0, $s2, $zero
    addiu $a1, $sp, 0x58
    ori $v0, $zero, 0xCCC
    sw $v0, 0x60($sp)
    sw $v0, 0x5C($sp)
    jal ScaleMatrix
     sw $v0, 0x58($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s2, $zero
    jal CompMatrix
     addu $a2, $s2, $zero
    jal SetRotMatrix
     addu $a0, $s2, $zero
    addu $a0, $s2, $zero
    addu $a1, $s3, $zero
    addu $a2, $a1, $zero
    sw $zero, 0x68($sp)
    sw $zero, 0x6C($sp)
    jal ApplyMatrixLV
     sw $zero, 0x70($sp)
    addu $a0, $s2, $zero
    lw $v0, 0x2C($sp)
    lw $v1, 0x68($sp)
    lw $a1, 0x6C($sp)
    lw $a2, 0x70($sp)
    addu $v0, $v0, $v1
    sw $v0, 0x2C($sp)
    lw $v0, 0x30($sp)
    lw $v1, 0x34($sp)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sw $v0, 0x30($sp)
    jal SetTransMatrix
     sw $v1, 0x34($sp)
    lui $v1, %hi(yuffie_throw_model)
    lw $v1, %lo(yuffie_throw_model)($v1)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lui $at, %hi(D_1F800000)
    sw $v1, %lo(D_1F800000)($at)
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B13D0
     addu $a0, $zero, $zero
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x6
    sll $v0, $v0, 10
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B13D0:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(yuffie_packet_pointer)
    lw $a3, %lo(yuffie_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s4)
    lui $at, %hi(yuffie_packet_pointer)
    sw $v0, %lo(yuffie_packet_pointer)($at)
    slti $v1, $v1, 0xA
    bne $v1, $zero, .L801B1418
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B1418:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1480
     nop
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L801B1470
     nop
    lhu $v0, 0x4($s4)
    lhu $v1, 0xC($s4)
    lhu $a0, 0xE($s4)
    lhu $a1, 0x10($s4)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s4)
    lhu $v0, 0x6($s4)
    lhu $v1, 0x8($s4)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s4)
    sh $v1, 0x8($s4)
.L801B1470:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B1480:
    lw $ra, 0x9C($sp)
    lw $s4, 0x98($sp)
    lw $s3, 0x94($sp)
    lw $s2, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop

# @routine m_wpyu 801B1D00 RunCoinThrow
# WHAT IT DOES: Runs the command Coin: sprays coins over all targets.
# HOW: On the first frame it notes the place and size of every target, the size being at most 1200, and shares 24 coins among them. Then up to two
#      coins fly in each frame to a random point of one target. The targets take turns in an order that is mixed anew for every round. When all coins
#      are thrown nothing more is started. All targets show the hit on frame 25, and the task ends on frame 30. It halts while the battle is paused.
# Entry: nothing; the running task counts the frames. Exit: the direction of the last coin.
.section .text.RunCoinThrow, "ax", @progbits
.globl RunCoinThrow
RunCoinThrow:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $fp, 0x58($sp)
    sw $s7, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B2394
     addu $s7, $v0, $v1
    lh $v0, 0x2($s7)
    nop
    bne $v0, $zero, .L801B1E6C
     addu $s1, $zero, $zero
    addu $s0, $zero, $zero
    addu $s3, $zero, $zero
    addu $s2, $zero, $zero
.L801B1D6C:
    ori $v0, $zero, 0x1
    lui $v1, %hi(yuffie_throw_target_mask)
    lw $v1, %lo(yuffie_throw_target_mask)($v1)
    sllv $v0, $v0, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B1E00
     addu $a0, $s0, $zero
    lui $a2, %hi(D_801D3C08)
    addiu $a2, $a2, %lo(D_801D3C08)
    lui $at, %hi(coin_throw_targets)
    addiu $at, $at, %lo(coin_throw_targets)
    addu $at, $at, $s2
    sw $s0, 0x0($at)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s3
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s2, $a2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s3
    lh $v1, 0x0($at)
    nop
    slti $v0, $v1, 0x4B1
    bne $v0, $zero, .L801B1DDC
     addiu $s1, $s1, 0x1
    ori $v1, $zero, 0x4B0
.L801B1DDC:
    lui $at, %hi(D_801D3C0E)
    addiu $at, $at, %lo(D_801D3C0E)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    lui $at, %hi(D_801D3C10)
    addiu $at, $at, %lo(D_801D3C10)
    addu $at, $at, $s2
    sw $zero, 0x0($at)
    addiu $s2, $s2, 0x14
.L801B1E00:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B1D6C
     addiu $s3, $s3, 0xB9C
    ori $v0, $zero, 0x18
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B1E24
     nop
    break 7
.L801B1E24:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1E3C
     lui $at, 0x8000
    bne $v0, $at, .L801B1E3C
     nop
    break 6
.L801B1E3C:
    mflo $v0
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    ori $v1, $zero, 0x1
    lui $at, %hi(coin_throw_target_count)
    sw $s1, %lo(coin_throw_target_count)($at)
    lui $at, %hi(coin_throw_step)
    sw $v1, %lo(coin_throw_step)($at)
    lui $at, %hi(coin_throw_share)
    sw $v0, %lo(coin_throw_share)($at)
    jal PlayEffectSound
     ori $a2, $zero, 0x2A0
.L801B1E6C:
    lui $a0, %hi(coin_throw_step)
    lw $a0, %lo(coin_throw_step)($a0)
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L801B1FE4
     nop
    lui $v1, %hi(coin_throw_target_count)
    lw $v1, %lo(coin_throw_target_count)($v1)
    nop
    beq $v1, $a0, .L801B1EC0
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B1EAC
     nop
    beq $v1, $zero, .L801B1FD4
     nop
    j .L801B1F0C
     nop
.L801B1EAC:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801B1ED0
     nop
    j .L801B1F0C
     nop
.L801B1EC0:
    lui $at, %hi(coin_throw_order)
    sw $zero, %lo(coin_throw_order)($at)
    j .L801B1FD4
     nop
.L801B1ED0:
    jal func_80042DA8
     nop
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $s0, $v1, 1
    sll $v1, $s0, 1
    subu $s0, $v0, $v1
    addiu $v0, $s0, 0x1
    andi $v0, $v0, 0x1
    lui $at, %hi(coin_throw_order)
    sw $s0, %lo(coin_throw_order)($at)
    lui $at, %hi(D_801D3C80)
    sw $v0, %lo(D_801D3C80)($at)
    j .L801B1FD4
     nop
.L801B1F0C:
    lui $a0, %hi(coin_throw_target_count)
    lw $a0, %lo(coin_throw_target_count)($a0)
    nop
    blez $a0, .L801B1F44
     addu $s0, $zero, $zero
    lui $v1, %hi(coin_throw_order)
    addiu $v1, $v1, %lo(coin_throw_order)
.L801B1F28:
    sw $s0, 0x0($v1)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $a0
    bne $v0, $zero, .L801B1F28
     addiu $v1, $v1, 0x4
    lui $a0, %hi(coin_throw_target_count)
    lw $a0, %lo(coin_throw_target_count)($a0)
.L801B1F44:
    nop
    blez $a0, .L801B1FD4
     addu $s0, $zero, $zero
    lui $s2, %hi(coin_throw_order)
    addiu $s2, $s2, %lo(coin_throw_order)
    addu $s3, $s2, $zero
.L801B1F5C:
    subu $s1, $a0, $s0
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801B1FD4
     nop
    jal func_80042DA8
     nop
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B1F84
     nop
    break 7
.L801B1F84:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1F9C
     lui $at, 0x8000
    bne $v0, $at, .L801B1F9C
     nop
    break 6
.L801B1F9C:
    mfhi $v1
    lw $s1, 0x0($s2)
    lui $a0, %hi(coin_throw_target_count)
    lw $a0, %lo(coin_throw_target_count)($a0)
    addu $v1, $v1, $s0
    sll $v0, $v1, 2
    addu $v0, $v0, $s3
    lw $v1, 0x0($v0)
    addiu $s0, $s0, 0x1
    sw $v1, 0x0($s2)
    sw $s1, 0x0($v0)
    slt $v0, $s0, $a0
    bne $v0, $zero, .L801B1F5C
     addiu $s2, $s2, 0x4
.L801B1FD4:
    lui $at, %hi(coin_throw_step)
    sw $zero, %lo(coin_throw_step)($at)
    lui $at, %hi(coin_throw_turn)
    sw $zero, %lo(coin_throw_turn)($at)
.L801B1FE4:
    lui $v0, %hi(coin_throw_step)
    lw $v0, %lo(coin_throw_step)($v0)
    nop
    bne $v0, $zero, .L801B2324
     addu $s0, $zero, $zero
    lui $v0, %hi(coin_throw_turn)
    lw $v0, %lo(coin_throw_turn)($v0)
    lui $s3, %hi(yuffie_throw_direction)
    addiu $s3, $s3, %lo(yuffie_throw_direction)
    sll $v0, $v0, 2
    lui $at, %hi(coin_throw_order)
    addiu $at, $at, %lo(coin_throw_order)
    addu $at, $at, $v0
    lw $s1, 0x0($at)
    lui $fp, %hi(coin_throw_targets)
    addiu $fp, $fp, %lo(coin_throw_targets)
    sll $v0, $s1, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $s4, $v0, $zero
    addiu $v0, $fp, 0x4
    lui $at, %hi(D_801D3C0E)
    addiu $at, $at, %lo(D_801D3C0E)
    addu $at, $at, $s4
    lh $s5, 0x0($at)
    addu $v0, $s4, $v0
    sw $v0, 0x18($sp)
    sll $s2, $s5, 1
.L801B2054:
    lui $at, %hi(D_801D3C10)
    addiu $at, $at, %lo(D_801D3C10)
    addu $at, $at, $s4
    lw $v0, 0x0($at)
    addu $v1, $s4, $fp
    addiu $v0, $v0, 0x1
    sw $v0, 0xC($v1)
    lui $at, %hi(D_801D3C10)
    addiu $at, $at, %lo(D_801D3C10)
    addu $at, $at, $s4
    lw $v1, 0x0($at)
    lui $v0, %hi(coin_throw_share)
    lw $v0, %lo(coin_throw_share)($v0)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B228C
     nop
    lw $t1, 0x18($sp)
    nop
    lwl $v0, 0x3($t1)
    lwr $v0, 0x0($t1)
    lwl $v1, 0x7($t1)
    lwr $v1, 0x4($t1)
    swl $v0, 0x13($sp)
    swr $v0, 0x10($sp)
    swl $v1, 0x17($sp)
    swr $v1, 0x14($sp)
    jal func_80042DA8
     nop
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B20D8
     nop
    break 7
.L801B20D8:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B20F0
     lui $at, 0x8000
    bne $v0, $at, .L801B20F0
     nop
    break 6
.L801B20F0:
    mfhi $v1
    lhu $v0, 0x10($sp)
    subu $v1, $v1, $s5
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x10($sp)
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B2118
     nop
    break 7
.L801B2118:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B2130
     lui $at, 0x8000
    bne $v0, $at, .L801B2130
     nop
    break 6
.L801B2130:
    mfhi $v1
    lhu $v0, 0x12($sp)
    subu $v1, $v1, $s5
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x12($sp)
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B2158
     nop
    break 7
.L801B2158:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B2170
     lui $at, 0x8000
    bne $v0, $at, .L801B2170
     nop
    break 6
.L801B2170:
    mfhi $t0
    addu $a0, $s3, $zero
    addu $a1, $s3, $zero
    lui $s6, %hi(yuffie_throw_start_place)
    addiu $s6, $s6, %lo(yuffie_throw_start_place)
    lh $v0, 0x10($sp)
    lh $a2, 0x0($s6)
    lh $v1, 0x12($sp)
    lui $a3, %hi(D_801D3BD6)
    lh $a3, %lo(D_801D3BD6)($a3)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0x0($s3)
    sw $v1, 0x4($s3)
    lhu $v0, 0x14($sp)
    lui $v1, %hi(D_801D3BD8)
    lh $v1, %lo(D_801D3BD8)($v1)
    subu $t0, $t0, $s5
    addu $v0, $v0, $t0
    sh $v0, 0x14($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x8($s3)
    jal SquareRoot0
     addu $a0, $v0, $zero
    bgez $v0, .L801B21E8
     addiu $s0, $s0, 0x1
    addiu $v0, $v0, 0x3
.L801B21E8:
    lui $a0, %hi(DrawThrownCoin)
    addiu $a0, $a0, %lo(DrawThrownCoin)
    jal StartEffectTask
     sra $s1, $v0, 2
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lwl $v1, 0x3($s6)
    lwr $v1, 0x0($s6)
    lwl $a0, 0x7($s6)
    lwr $a0, 0x4($s6)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lw $v1, 0x0($s3)
    nop
    mult $s1, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xC($v0)
    lw $v1, 0x4($s3)
    nop
    mult $s1, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xE($v0)
    lw $v1, 0x8($s3)
    nop
    mult $s1, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0x10($v0)
    lhu $a0, 0x2($s7)
    ori $v1, $zero, 0x1E
    subu $v1, $v1, $a0
    sh $v1, 0x1C($v0)
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L801B2054
     nop
.L801B228C:
    lui $v0, %hi(coin_throw_turn)
    lw $v0, %lo(coin_throw_turn)($v0)
    lui $v1, %hi(coin_throw_target_count)
    lw $v1, %lo(coin_throw_target_count)($v1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(coin_throw_turn)
    sw $v0, %lo(coin_throw_turn)($at)
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B2324
     addu $s1, $zero, $zero
    blez $v1, .L801B2300
     addu $s0, $zero, $zero
    lui $a1, %hi(coin_throw_share)
    lw $a1, %lo(coin_throw_share)($a1)
    addu $a0, $v1, $zero
    addu $v1, $zero, $zero
.L801B22CC:
    lui $at, %hi(D_801D3C10)
    addiu $at, $at, %lo(D_801D3C10)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    slt $v0, $v0, $a1
    bne $v0, $zero, .L801B22F0
     addiu $v1, $v1, 0x14
    addiu $s1, $s1, 0x1
.L801B22F0:
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $a0
    bne $v0, $zero, .L801B22CC
     nop
.L801B2300:
    lui $v0, %hi(coin_throw_target_count)
    lw $v0, %lo(coin_throw_target_count)($v0)
    nop
    slt $v0, $s1, $v0
    bne $v0, $zero, .L801B231C
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0x2
.L801B231C:
    lui $at, %hi(coin_throw_step)
    sw $v0, %lo(coin_throw_step)($at)
.L801B2324:
    lh $v1, 0x2($s7)
    ori $v0, $zero, 0x19
    bne $v1, $v0, .L801B236C
     nop
    addu $s0, $zero, $zero
    ori $s1, $zero, 0x1
.L801B233C:
    lui $v1, %hi(yuffie_throw_target_mask)
    lw $v1, %lo(yuffie_throw_target_mask)($v1)
    sllv $v0, $s1, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B235C
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B235C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B233C
     nop
.L801B236C:
    lh $v0, 0x2($s7)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B2384
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s7)
.L801B2384:
    lhu $v0, 0x2($s7)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s7)
.L801B2394:
    lw $ra, 0x5C($sp)
    lw $fp, 0x58($sp)
    lw $s7, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
