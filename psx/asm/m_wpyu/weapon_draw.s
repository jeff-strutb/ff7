# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpyu 801B07D0 DrawYuffieThroughWeapon
# WHAT IT DOES: Moves and draws a weapon of Yuffie that flies through the target and on.
# HOW: The weapon keeps its speed. It spins about its own axis, with the model laid flat by a quarter turn, and is turned from its own axis to the
#      direction of the throw. From frame 22 on it fades, and the task ends on frame 30. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task is the weapon, valueC is its spin. Exit: the packet pointer moves on.
.section .text.DrawYuffieThroughWeapon, "ax", @progbits
.globl DrawYuffieThroughWeapon
DrawYuffieThroughWeapon:
    addiu $sp, $sp, -0x90
    addiu $a0, $sp, 0x10
    sw $s1, 0x7C($sp)
    addiu $s1, $sp, 0x18
    addu $a1, $s1, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s0, 0x78($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s3, $v1, $v0
    lhu $v1, 0x14($s3)
    addiu $v0, $zero, -0x400
    sh $v0, 0x14($sp)
    jal RotMatrixYXZ
     sh $v1, 0x12($sp)
    lui $a0, %hi(yuffie_throw_model_axis)
    addiu $a0, $a0, %lo(yuffie_throw_model_axis)
    lh $v0, 0x4($s3)
    lui $a1, %hi(yuffie_throw_direction)
    addiu $a1, $a1, %lo(yuffie_throw_direction)
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s3)
    addiu $s2, $sp, 0x68
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s3)
    addu $a2, $s2, $zero
    jal AngleBetweenVectors
     sw $v0, 0x34($sp)
    addu $a0, $v0, $zero
    addiu $s0, $sp, 0x38
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s2, $zero
    addu $a0, $s0, $zero
    jal MulMatrix2
     addu $a1, $s1, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x58
    addu $a2, $a1, $zero
    sw $zero, 0x58($sp)
    sw $zero, 0x5C($sp)
    jal ApplyMatrixLV
     sw $zero, 0x60($sp)
    addu $a0, $s1, $zero
    lw $v0, 0x2C($sp)
    lw $v1, 0x58($sp)
    lw $a1, 0x5C($sp)
    lw $a2, 0x60($sp)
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
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x16
    bne $v0, $zero, .L801B095C
     addu $a0, $zero, $zero
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0x16
    sll $v0, $v0, 9
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B095C:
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
    lh $v1, 0x2($s3)
    lui $at, %hi(yuffie_packet_pointer)
    sw $v0, %lo(yuffie_packet_pointer)($at)
    slti $v1, $v1, 0x1E
    bne $v1, $zero, .L801B09A4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B09A4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0A04
     nop
    lhu $a2, 0x2($s3)
    lhu $v0, 0x4($s3)
    lhu $a0, 0xC($s3)
    lhu $v1, 0x6($s3)
    lhu $a1, 0xE($s3)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s3)
    lhu $v0, 0x8($s3)
    lhu $a0, 0x10($s3)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s3)
    lhu $v1, 0x14($s3)
    lhu $a1, 0x16($s3)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s3)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x8($s3)
    sh $v1, 0x14($s3)
.L801B0A04:
    lw $ra, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_wpyu 801B0A24 DrawYuffieReturnWeapon
# WHAT IT DOES: Moves and draws a weapon of Yuffie that flies out and back again.
# HOW: Flies out for 12 frames, far behind the target, and the same way back for 12. Then the task ends. It spins about its own axis, with the model
#      laid flat by a quarter turn. The sound of a hit is also played on frame 6. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task is the weapon, valueC is its spin. Exit: the packet pointer moves on.
.section .text.DrawYuffieReturnWeapon, "ax", @progbits
.globl DrawYuffieReturnWeapon
DrawYuffieReturnWeapon:
    addiu $sp, $sp, -0x90
    addiu $a0, $sp, 0x10
    sw $s1, 0x7C($sp)
    addiu $s1, $sp, 0x18
    addu $a1, $s1, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s0, 0x78($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s3, $v1, $v0
    lhu $v1, 0x14($s3)
    addiu $v0, $zero, -0x400
    sh $v0, 0x14($sp)
    jal RotMatrixYXZ
     sh $v1, 0x12($sp)
    lui $a0, %hi(yuffie_throw_model_axis)
    addiu $a0, $a0, %lo(yuffie_throw_model_axis)
    lh $v0, 0x4($s3)
    lui $a1, %hi(yuffie_throw_direction)
    addiu $a1, $a1, %lo(yuffie_throw_direction)
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s3)
    addiu $s2, $sp, 0x68
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s3)
    addu $a2, $s2, $zero
    jal AngleBetweenVectors
     sw $v0, 0x34($sp)
    addu $a0, $v0, $zero
    addiu $s0, $sp, 0x38
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s2, $zero
    addu $a0, $s0, $zero
    jal MulMatrix2
     addu $a1, $s1, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x58
    addu $a2, $a1, $zero
    sw $zero, 0x58($sp)
    sw $zero, 0x5C($sp)
    jal ApplyMatrixLV
     sw $zero, 0x60($sp)
    addu $a0, $s1, $zero
    lw $v0, 0x2C($sp)
    lw $v1, 0x58($sp)
    lw $a1, 0x5C($sp)
    lw $a2, 0x60($sp)
    addu $v0, $v0, $v1
    sw $v0, 0x2C($sp)
    lw $v0, 0x30($sp)
    lw $v1, 0x34($sp)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sw $v0, 0x30($sp)
    jal SetTransMatrix
     sw $v1, 0x34($sp)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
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
    lh $v1, 0x2($s3)
    lui $at, %hi(yuffie_packet_pointer)
    sw $v0, %lo(yuffie_packet_pointer)($at)
    slti $v1, $v1, 0x18
    bne $v1, $zero, .L801B0BC4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0BC4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0CB0
     nop
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0xC
    beq $v0, $zero, .L801B0C24
     nop
    lhu $v0, 0x4($s3)
    lhu $a0, 0xC($s3)
    lhu $v1, 0x6($s3)
    lhu $a1, 0xE($s3)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s3)
    lhu $v0, 0x8($s3)
    lhu $a0, 0x10($s3)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s3)
    lhu $v1, 0x14($s3)
    lhu $a1, 0x16($s3)
    j .L801B0C64
     addu $v0, $v0, $a0
.L801B0C24:
    slti $v0, $v1, 0x18
    beq $v0, $zero, .L801B0C70
     nop
    lhu $v0, 0x4($s3)
    lhu $a0, 0xC($s3)
    lhu $v1, 0x6($s3)
    lhu $a1, 0xE($s3)
    subu $v0, $v0, $a0
    sh $v0, 0x4($s3)
    lhu $v0, 0x8($s3)
    lhu $a0, 0x10($s3)
    subu $v1, $v1, $a1
    sh $v1, 0x6($s3)
    lhu $v1, 0x14($s3)
    lhu $a1, 0x16($s3)
    subu $v0, $v0, $a0
.L801B0C64:
    addu $v1, $v1, $a1
    sh $v0, 0x8($s3)
    sh $v1, 0x14($s3)
.L801B0C70:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L801B0CA0
     nop
    lui $a0, %hi(yuffie_throw_target_place)
    addiu $a0, $a0, %lo(yuffie_throw_target_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x159
.L801B0CA0:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B0CB0:
    lw $ra, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_wpyu 801B0CD0 DrawYuffieSwarmWeapon
# WHAT IT DOES: Moves and draws the weapon of Yuffie that vanishes after the throw.
# HOW: The weapon spins about its own axis and keeps its speed. It is turned from its own axis to the direction of the throw. From frame 2 on it
#      fades, and the task ends on frame 4. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task is the weapon, valueC is its spin. Exit: the packet pointer moves on.
.section .text.DrawYuffieSwarmWeapon, "ax", @progbits
.globl DrawYuffieSwarmWeapon
DrawYuffieSwarmWeapon:
    addiu $sp, $sp, -0x90
    addiu $a0, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s1, 0x7C($sp)
    addiu $s1, $sp, 0x18
    sw $ra, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lhu $v0, 0x14($s3)
    addu $a1, $s1, $zero
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    jal RotMatrixYXZ
     sh $v0, 0x10($sp)
    lui $a0, %hi(yuffie_throw_model_axis)
    addiu $a0, $a0, %lo(yuffie_throw_model_axis)
    lh $v0, 0x4($s3)
    lui $a1, %hi(yuffie_throw_direction)
    addiu $a1, $a1, %lo(yuffie_throw_direction)
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s3)
    addiu $s2, $sp, 0x68
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s3)
    addu $a2, $s2, $zero
    jal AngleBetweenVectors
     sw $v0, 0x34($sp)
    addu $a0, $v0, $zero
    addiu $s0, $sp, 0x38
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s2, $zero
    addu $a0, $s0, $zero
    jal MulMatrix2
     addu $a1, $s1, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x58
    addu $a2, $a1, $zero
    sw $zero, 0x58($sp)
    sw $zero, 0x5C($sp)
    jal ApplyMatrixLV
     sw $zero, 0x60($sp)
    addu $a0, $s1, $zero
    lw $v0, 0x2C($sp)
    lw $v1, 0x58($sp)
    lw $a1, 0x5C($sp)
    lw $a2, 0x60($sp)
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
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0E58
     addu $a0, $zero, $zero
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0x2
    sll $v0, $v0, 9
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0E58:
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
    lh $v1, 0x2($s3)
    lui $at, %hi(yuffie_packet_pointer)
    sw $v0, %lo(yuffie_packet_pointer)($at)
    slti $v1, $v1, 0x4
    bne $v1, $zero, .L801B0EA0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0EA0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0F00
     nop
    lhu $a2, 0x2($s3)
    lhu $v0, 0x4($s3)
    lhu $a0, 0xC($s3)
    lhu $v1, 0x6($s3)
    lhu $a1, 0xE($s3)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s3)
    lhu $v0, 0x8($s3)
    lhu $a0, 0x10($s3)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s3)
    lhu $v1, 0x14($s3)
    lhu $a1, 0x16($s3)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s3)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x8($s3)
    sh $v1, 0x14($s3)
.L801B0F00:
    lw $ra, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_wpyu 801B0F20 DrawYuffieSwarmBlade
# WHAT IT DOES: Moves and draws one of the seven blades that strike the target.
# HOW: The blade fades in while it flies for 4 frames, then sticks where it is. It fades out in the last 4 frames of its life. It is turned from its
#      own axis to the direction of the throw. A sound is played on frame 4. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task is the blade, valueC is its spin and target the frame it ends in. Exit: the packet pointer moves on.
.section .text.DrawYuffieSwarmBlade, "ax", @progbits
.globl DrawYuffieSwarmBlade
DrawYuffieSwarmBlade:
    addiu $sp, $sp, -0x90
    addiu $a0, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s1, 0x7C($sp)
    addiu $s1, $sp, 0x18
    sw $ra, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lhu $v0, 0x14($s3)
    addu $a1, $s1, $zero
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    jal RotMatrixYXZ
     sh $v0, 0x10($sp)
    lui $a0, %hi(yuffie_throw_model_axis)
    addiu $a0, $a0, %lo(yuffie_throw_model_axis)
    lh $v0, 0x4($s3)
    lui $a1, %hi(yuffie_throw_direction)
    addiu $a1, $a1, %lo(yuffie_throw_direction)
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s3)
    addiu $s2, $sp, 0x68
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s3)
    addu $a2, $s2, $zero
    jal AngleBetweenVectors
     sw $v0, 0x34($sp)
    addu $a0, $v0, $zero
    addiu $s0, $sp, 0x38
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s2, $zero
    addu $a0, $s0, $zero
    jal MulMatrix2
     addu $a1, $s1, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x58
    addu $a2, $a1, $zero
    sw $zero, 0x58($sp)
    sw $zero, 0x5C($sp)
    jal ApplyMatrixLV
     sw $zero, 0x60($sp)
    addu $a0, $s1, $zero
    lw $v0, 0x2C($sp)
    lw $v1, 0x58($sp)
    lw $a1, 0x5C($sp)
    lw $a2, 0x60($sp)
    addu $v0, $v0, $v1
    sw $v0, 0x2C($sp)
    lw $v0, 0x30($sp)
    lw $v1, 0x34($sp)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sw $v0, 0x30($sp)
    jal SetTransMatrix
     sw $v1, 0x34($sp)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $v0, %hi(yuffie_throw_model)
    lw $v0, %lo(yuffie_throw_model)($v0)
    lui $s0, %hi(D_1F800000)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    sw $v0, %lo(D_1F800000)($s0)
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B10A0
     ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x1000
    sll $v1, $v1, 10
    j .L801B10D8
     subu $v0, $v0, $v1
.L801B10A0:
    lh $v0, 0x1C($s3)
    nop
    addiu $v0, $v0, -0x4
    slt $v0, $v1, $v0
    bne $v0, $zero, .L801B10E4
     addu $a0, $zero, $zero
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $v0, 0x2($s3)
    lh $v1, 0x1C($s3)
    addiu $v0, $v0, 0x4
    subu $v0, $v0, $v1
    sll $v0, $v0, 10
.L801B10D8:
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    addu $a0, $zero, $zero
.L801B10E4:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(yuffie_packet_pointer)
    lw $a3, %lo(yuffie_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s3)
    lh $a0, 0x1C($s3)
    lui $at, %hi(yuffie_packet_pointer)
    sw $v0, %lo(yuffie_packet_pointer)($at)
    slt $v1, $v1, $a0
    bne $v1, $zero, .L801B1130
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1130:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B11D8
     nop
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L801B1198
     nop
    lhu $v0, 0x4($s3)
    lhu $a0, 0xC($s3)
    lhu $v1, 0x6($s3)
    lhu $a1, 0xE($s3)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s3)
    lhu $v0, 0x8($s3)
    lhu $a0, 0x10($s3)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s3)
    lhu $v1, 0x14($s3)
    lhu $a1, 0x16($s3)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x8($s3)
    sh $v1, 0x14($s3)
.L801B1198:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B11C8
     nop
    lui $a0, %hi(yuffie_throw_target_place)
    addiu $a0, $a0, %lo(yuffie_throw_target_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x159
.L801B11C8:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B11D8:
    lw $ra, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop
