# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpea 801B0910 DrawAerithStraightWeapon
# WHAT IT DOES: Moves and draws the thrown weapon of Aerith, which flies straight and point first and sticks in the target.
# HOW: The weapon is turned from its own long axis to the direction of the throw. It moves for 6 frames and then stands still. From frame 22 on it
#      fades. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task is the weapon. Exit: the packet pointer moves on.
.section .text.DrawAerithStraightWeapon, "ax", @progbits
.globl DrawAerithStraightWeapon
DrawAerithStraightWeapon:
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
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s3, $v1, $v0
    lui $a0, %hi(aerith_model_axis)
    addiu $a0, $a0, %lo(aerith_model_axis)
    lh $v0, 0x4($s3)
    lui $a1, %hi(aerith_throw_direction)
    addiu $a1, $a1, %lo(aerith_throw_direction)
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
    ori $v0, $zero, 0x17C
    sw $zero, 0x58($sp)
    sw $zero, 0x5C($sp)
    jal ApplyMatrixLV
     sw $v0, 0x60($sp)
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
    lui $v1, %hi(aerith_throw_model)
    lw $v1, %lo(aerith_throw_model)($v1)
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
    bne $v0, $zero, .L801B0A98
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
.L801B0A98:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(aerith_packet_pointer)
    lw $a3, %lo(aerith_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s3)
    lui $at, %hi(aerith_packet_pointer)
    sw $v0, %lo(aerith_packet_pointer)($at)
    slti $v1, $v1, 0x1E
    bne $v1, $zero, .L801B0AE0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0AE0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0B48
     nop
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x6
    beq $v0, $zero, .L801B0B38
     nop
    lhu $v0, 0x4($s3)
    lhu $v1, 0xC($s3)
    lhu $a0, 0xE($s3)
    lhu $a1, 0x10($s3)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s3)
    lhu $v0, 0x6($s3)
    lhu $v1, 0x8($s3)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s3)
    sh $v1, 0x8($s3)
.L801B0B38:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B0B48:
    lw $ra, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_wpea 801B0B68 DrawAerithSpinningWeapon
# WHAT IT DOES: Moves and draws the thrown weapon of Aerith, which spins on its way to the target and bounces off upwards.
# HOW: The weapon is tilted from its own long axis to the direction of the throw and spins about y. From frame 5 on it also rises, each frame half as
#      much again as the one before. From frame 6 on it fades. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task is the weapon, valueC is its spin. Exit: the packet pointer moves on.
.section .text.DrawAerithSpinningWeapon, "ax", @progbits
.globl DrawAerithSpinningWeapon
DrawAerithSpinningWeapon:
    addiu $sp, $sp, -0x90
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s1, 0x7C($sp)
    addiu $s1, $sp, 0x18
    sw $ra, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s0, 0x78($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s3, $v1, $v0
    lhu $v0, 0x14($s3)
    addu $a1, $s1, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lui $a0, %hi(aerith_model_axis)
    addiu $a0, $a0, %lo(aerith_model_axis)
    lh $v0, 0x4($s3)
    lui $a1, %hi(aerith_throw_direction)
    addiu $a1, $a1, %lo(aerith_throw_direction)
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
    lui $v1, %hi(aerith_throw_model)
    lw $v1, %lo(aerith_throw_model)($v1)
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
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B0D00
     addu $a0, $zero, $zero
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $v1, 0x2($s3)
    nop
    addiu $v1, $v1, -0x6
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0D00:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(aerith_packet_pointer)
    lw $a3, %lo(aerith_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s3)
    lui $at, %hi(aerith_packet_pointer)
    sw $v0, %lo(aerith_packet_pointer)($at)
    slti $v1, $v1, 0x1E
    bne $v1, $zero, .L801B0D48
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0D48:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0DD8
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
    lh $v1, 0x2($s3)
    addu $v0, $v0, $a0
    slti $v1, $v1, 0x5
    bne $v1, $zero, .L801B0DBC
     sh $v0, 0x8($s3)
    lhu $v0, 0x6($s3)
    lhu $a0, 0xA($s3)
    lhu $v1, 0xA($s3)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s3)
    sll $v0, $v1, 16
    sra $v0, $v0, 17
    addu $v1, $v1, $v0
    sh $v1, 0xA($s3)
.L801B0DBC:
    lhu $v0, 0x14($s3)
    lhu $v1, 0x2($s3)
    lhu $a0, 0x16($s3)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x14($s3)
    sh $v1, 0x2($s3)
.L801B0DD8:
    lw $ra, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_wpea 801B0DF8 RunAerithStraightFlight
# WHAT IT DOES: Runs the throw of the weapon of Aerith.
# HOW: On the first frame it works out direction and speed and starts the weapon, which needs 6 frames to the target. The hit shows with its sound on
#      frame 6. It halts while the battle is paused.
# Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
.section .text.RunAerithStraightFlight, "ax", @progbits
.globl RunAerithStraightFlight
RunAerithStraightFlight:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x38
    sw $s4, 0x30($sp)
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0FC0
     addu $s3, $v0, $s4
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B0F58
     nop
    lui $s1, %hi(aerith_throw_direction)
    addiu $s1, $s1, %lo(aerith_throw_direction)
    addu $a0, $s1, $zero
    lui $s2, %hi(aerith_throw_start_place)
    addiu $s2, $s2, %lo(aerith_throw_start_place)
    lui $v0, %hi(aerith_throw_target_place)
    lh $v0, %lo(aerith_throw_target_place)($v0)
    lh $v1, 0x0($s2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($s1)
    lui $v0, %hi(D_801CF8E6)
    lh $v0, %lo(D_801CF8E6)($v0)
    lui $a2, %hi(D_801CF8EE)
    lh $a2, %lo(D_801CF8EE)($a2)
    lui $v1, %hi(D_801CF8E8)
    lh $v1, %lo(D_801CF8E8)($v1)
    lui $a3, %hi(D_801CF8F0)
    lh $a3, %lo(D_801CF8F0)($a3)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    lui $at, %hi(D_801CF908)
    sw $v0, %lo(D_801CF908)($at)
    lui $at, %hi(D_801CF90C)
    sw $v1, %lo(D_801CF90C)($at)
    jal func_80039EC4
     addu $a1, $s1, $zero
    jal SquareRoot0
     addu $a0, $v0, $zero
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    lui $a0, %hi(DrawAerithStraightWeapon)
    addiu $a0, $a0, %lo(DrawAerithStraightWeapon)
    sra $v0, $v0, 31
    mfhi $s0
    jal StartEffectTask
     subu $s0, $s0, $v0
    sll $v0, $v0, 5
    addu $v0, $v0, $s4
    lwl $v1, 0x3($s2)
    lwr $v1, 0x0($s2)
    lwl $a0, 0x7($s2)
    lwr $a0, 0x4($s2)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lw $v1, 0x0($s1)
    nop
    mult $s0, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xC($v0)
    lui $v1, %hi(D_801CF908)
    lw $v1, %lo(D_801CF908)($v1)
    nop
    mult $s0, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xE($v0)
    lui $v1, %hi(D_801CF90C)
    lw $v1, %lo(D_801CF90C)($v1)
    nop
    mult $s0, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0x10($v0)
.L801B0F58:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L801B0F98
     nop
    lui $a0, %hi(aerith_throw_target)
    lw $a0, %lo(aerith_throw_target)($a0)
    jal ShowTargetHit
     nop
    lui $a0, %hi(aerith_throw_target_place)
    addiu $a0, $a0, %lo(aerith_throw_target_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x32
.L801B0F98:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B0FB0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0FB0:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B0FC0:
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_wpea 801B0FE4 RunAerithSpinningFlight
# WHAT IT DOES: Runs the throw of the weapon of Aerith.
# HOW: On the first frame it works out direction and speed and starts the weapon, which needs 5 frames to the target and spins. The hit shows with
#      its sound on frame 5. It halts while the battle is paused.
# Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
.section .text.RunAerithSpinningFlight, "ax", @progbits
.globl RunAerithSpinningFlight
RunAerithSpinningFlight:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x38
    sw $s4, 0x30($sp)
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B11C4
     addu $s3, $v0, $s4
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B115C
     nop
    lui $s1, %hi(aerith_throw_direction)
    addiu $s1, $s1, %lo(aerith_throw_direction)
    addu $a0, $s1, $zero
    lui $s2, %hi(aerith_throw_start_place)
    addiu $s2, $s2, %lo(aerith_throw_start_place)
    lui $v0, %hi(aerith_throw_target_place)
    lh $v0, %lo(aerith_throw_target_place)($v0)
    lh $v1, 0x0($s2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($s1)
    lui $v0, %hi(D_801CF8E6)
    lh $v0, %lo(D_801CF8E6)($v0)
    lui $a2, %hi(D_801CF8EE)
    lh $a2, %lo(D_801CF8EE)($a2)
    lui $v1, %hi(D_801CF8E8)
    lh $v1, %lo(D_801CF8E8)($v1)
    lui $a3, %hi(D_801CF8F0)
    lh $a3, %lo(D_801CF8F0)($a3)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    lui $at, %hi(D_801CF908)
    sw $v0, %lo(D_801CF908)($at)
    lui $at, %hi(D_801CF90C)
    sw $v1, %lo(D_801CF90C)($at)
    jal func_80039EC4
     addu $a1, $s1, $zero
    jal SquareRoot0
     addu $a0, $v0, $zero
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    lui $a0, %hi(DrawAerithSpinningWeapon)
    addiu $a0, $a0, %lo(DrawAerithSpinningWeapon)
    sra $v0, $v0, 31
    mfhi $s0
    sra $s0, $s0, 1
    jal StartEffectTask
     subu $s0, $s0, $v0
    sll $v0, $v0, 5
    addu $v0, $v0, $s4
    lwl $v1, 0x3($s2)
    lwr $v1, 0x0($s2)
    lwl $a0, 0x7($s2)
    lwr $a0, 0x4($s2)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    addiu $v1, $zero, -0xC
    sh $v1, 0xA($v0)
    lw $v1, 0x0($s1)
    nop
    mult $s0, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xC($v0)
    lui $v1, %hi(D_801CF908)
    lw $v1, %lo(D_801CF908)($v1)
    nop
    mult $s0, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xE($v0)
    lui $v1, %hi(D_801CF90C)
    lw $v1, %lo(D_801CF90C)($v1)
    nop
    mult $s0, $v1
    sh $zero, 0x14($v0)
    ori $v1, $zero, 0x320
    sh $v1, 0x16($v0)
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0x10($v0)
.L801B115C:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L801B119C
     nop
    lui $a0, %hi(aerith_throw_target)
    lw $a0, %lo(aerith_throw_target)($a0)
    jal ShowTargetHit
     nop
    lui $a0, %hi(aerith_throw_target_place)
    addiu $a0, $a0, %lo(aerith_throw_target_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x32
.L801B119C:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B11B4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B11B4:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B11C4:
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
