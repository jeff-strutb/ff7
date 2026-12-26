# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpsi 801B1274 DrawCidArcWeapon
# WHAT IT DOES: Moves and draws a spear of Cid that flies in a bow and stays in the target.
# HOW: For 10 frames the spear moves and its height follows half a sine wave, higher the more the target stands to the side of the thrower. It is
#      turned along the way it went since the last frame and drawn 420 units back along its own length. From frame 22 on it fades, and the task ends
#      on frame 30. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task is the weapon. Exit: the packet pointer moves on.
.section .text.DrawCidArcWeapon, "ax", @progbits
.globl DrawCidArcWeapon
DrawCidArcWeapon:
    addiu $sp, $sp, -0x90
    lui $a0, %hi(cid_throw_facing)
    addiu $a0, $a0, %lo(cid_throw_facing)
    lui $a1, %hi(cid_throw_direction)
    addiu $a1, $a1, %lo(cid_throw_direction)
    sw $s2, 0x80($sp)
    addiu $s2, $sp, 0x68
    addu $a2, $s2, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x8C($sp)
    sw $s4, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    jal AngleBetweenVectors
     addu $s4, $v0, $v1
    lui $v1, 0xAC76
    ori $v1, $v1, 0x9185
    mult $v0, $v1
    lh $a0, 0xA($s4)
    mfhi $s0
    addu $s0, $s0, $v0
    sra $s0, $s0, 7
    sra $v0, $v0, 31
    subu $s0, $s0, $v0
    jal rsin
     addiu $s0, $s0, 0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    mult $v0, $s0
    addiu $a0, $sp, 0x10
    addiu $s3, $sp, 0x18
    addu $a1, $s3, $zero
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    mflo $s1
    jal RotMatrix
     sh $zero, 0x14($sp)
    lh $a3, 0x4($s4)
    nop
    sw $a3, 0x2C($sp)
    lh $v0, 0x6($s4)
    addiu $s0, $sp, 0x58
    addu $v0, $v0, $s1
    lui $s1, %hi(cid_throw_last_place)
    addiu $s1, $s1, %lo(cid_throw_last_place)
    sw $v0, 0x30($sp)
    lh $a2, 0x0($s1)
    lh $v1, 0x8($s4)
    subu $a3, $a3, $a2
    lui $a2, %hi(D_801D2C46)
    lh $a2, %lo(D_801D2C46)($a2)
    addu $a0, $s0, $zero
    sw $a3, 0x58($sp)
    lui $a3, %hi(D_801D2C48)
    lh $a3, %lo(D_801D2C48)($a3)
    addu $a1, $s0, $zero
    sw $v1, 0x34($sp)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0x5C($sp)
    jal func_80039EC4
     sw $v1, 0x60($sp)
    lui $a0, %hi(cid_throw_model_axis)
    addiu $a0, $a0, %lo(cid_throw_model_axis)
    addu $a1, $s0, $zero
    jal AngleBetweenVectors
     addu $a2, $s2, $zero
    addu $a0, $v0, $zero
    addiu $s0, $sp, 0x38
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s2, $zero
    addu $a0, $s0, $zero
    jal MulMatrix2
     addu $a1, $s3, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1410
     addiu $s0, $sp, 0x18
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L801B1410
     nop
    lhu $v0, 0x2C($sp)
    lhu $v1, 0x30($sp)
    lhu $a0, 0x34($sp)
    sh $v0, 0x0($s1)
    lui $at, %hi(D_801D2C46)
    sh $v1, %lo(D_801D2C46)($at)
    lui $at, %hi(D_801D2C48)
    sh $a0, %lo(D_801D2C48)($at)
.L801B1410:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x58
    addu $a2, $a1, $zero
    ori $v0, $zero, 0x1A4
    sw $zero, 0x58($sp)
    sw $zero, 0x5C($sp)
    jal ApplyMatrixLV
     sw $v0, 0x60($sp)
    addu $a0, $s0, $zero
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
    lui $v1, %hi(cid_throw_model)
    lw $v1, %lo(cid_throw_model)($v1)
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
    slti $v0, $v0, 0x16
    bne $v0, $zero, .L801B14F8
     addu $a0, $zero, $zero
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x16
    sll $v0, $v0, 9
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B14F8:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(cid_packet_pointer)
    lw $a3, %lo(cid_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s4)
    lui $at, %hi(cid_packet_pointer)
    sw $v0, %lo(cid_packet_pointer)($at)
    slti $v1, $v1, 0x1E
    bne $v1, $zero, .L801B1540
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B1540:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B15B8
     nop
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L801B15A8
     nop
    lhu $v0, 0x4($s4)
    lhu $a0, 0xC($s4)
    lhu $v1, 0x6($s4)
    lhu $a1, 0xE($s4)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s4)
    lhu $v0, 0x8($s4)
    lhu $a0, 0x10($s4)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s4)
    lhu $v1, 0xA($s4)
    lhu $a1, 0x12($s4)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x8($s4)
    sh $v1, 0xA($s4)
.L801B15A8:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B15B8:
    lw $ra, 0x8C($sp)
    lw $s4, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_wpsi 801B15DC DrawCidStraightWeapon
# WHAT IT DOES: Moves and draws a weapon of Cid that flies straight to the target and stays there.
# HOW: Moves for 5 frames only. The model is turned from its own long axis to the direction of the throw and drawn 420 units back along its own
#      length. From frame 22 on it fades, and the task ends on frame 30. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task is the weapon. Exit: the packet pointer moves on.
.section .text.DrawCidStraightWeapon, "ax", @progbits
.globl DrawCidStraightWeapon
DrawCidStraightWeapon:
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
    lui $a0, %hi(cid_throw_model_axis)
    addiu $a0, $a0, %lo(cid_throw_model_axis)
    lh $v0, 0x4($s3)
    lui $a1, %hi(cid_throw_direction)
    addiu $a1, $a1, %lo(cid_throw_direction)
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
    ori $v0, $zero, 0x1A4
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
    lui $v1, %hi(cid_throw_model)
    lw $v1, %lo(cid_throw_model)($v1)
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
    bne $v0, $zero, .L801B1764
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
.L801B1764:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(cid_packet_pointer)
    lw $a3, %lo(cid_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s3)
    lui $at, %hi(cid_packet_pointer)
    sw $v0, %lo(cid_packet_pointer)($at)
    slti $v1, $v1, 0x1E
    bne $v1, $zero, .L801B17AC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B17AC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1814
     nop
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x5
    beq $v0, $zero, .L801B1804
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
.L801B1804:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B1814:
    lw $ra, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_wpsi 801B1834 DrawSpiritLance
# WHAT IT DOES: Moves and draws the Spirit Lance and notes its way for the two trails.
# HOW: The lance keeps its speed. The model is turned from its own long axis to the direction of the throw and drawn 420 units back along its own
#      length. From frame 12 on it fades slowly, and the task ends on frame 30. In each frame the present place becomes the last one before the
#      new place is stored. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task is the weapon. Exit: the packet pointer moves on, the places of the lance are kept.
.section .text.DrawSpiritLance, "ax", @progbits
.globl DrawSpiritLance
DrawSpiritLance:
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
    lui $a0, %hi(cid_throw_model_axis)
    addiu $a0, $a0, %lo(cid_throw_model_axis)
    lh $v0, 0x4($s3)
    lui $a1, %hi(cid_throw_direction)
    addiu $a1, $a1, %lo(cid_throw_direction)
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
    ori $v0, $zero, 0x1A4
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
    lui $v1, %hi(cid_throw_model)
    lw $v1, %lo(cid_throw_model)($v1)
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
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B19D0
     addu $a0, $zero, $zero
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $v1, 0x2($s3)
    nop
    addiu $v1, $v1, -0xC
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B19D0:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(cid_packet_pointer)
    lw $a3, %lo(cid_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s3)
    lui $at, %hi(cid_packet_pointer)
    sw $v0, %lo(cid_packet_pointer)($at)
    slti $v1, $v1, 0x1E
    bne $v1, $zero, .L801B1A18
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1A18:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1ABC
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
    lui $v0, %hi(spirit_lance_place)
    addiu $v0, $v0, %lo(spirit_lance_place)
    sh $v1, 0x8($s3)
    lui $a2, %hi(cid_throw_last_place)
    addiu $a2, $a2, %lo(cid_throw_last_place)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3($a2)
    swr $v1, 0x0($a2)
    swl $a0, 0x7($a2)
    swr $a0, 0x4($a2)
    lwl $v1, 0x7($s3)
    lwr $v1, 0x4($s3)
    lwl $a0, 0xB($s3)
    lwr $a0, 0x8($s3)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B1ABC:
    lw $ra, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_wpsi 801B1ADC RunCidArcFlight
# WHAT IT DOES: Runs the throw of a spear of Cid that flies in a bow and stays in the target.
# HOW: On the first frame it works out direction and speed and starts the weapon, which needs 10 frames to the target. The hit shows with its sound
#      on frame 11, and the task ends on frame 30. It halts while the battle is paused.
# Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
.section .text.RunCidArcFlight, "ax", @progbits
.globl RunCidArcFlight
RunCidArcFlight:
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
    bne $v1, $zero, .L801B1CFC
     addu $s3, $v0, $s4
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B1C94
     nop
    lui $s1, %hi(cid_throw_direction)
    addiu $s1, $s1, %lo(cid_throw_direction)
    addu $a0, $s1, $zero
    lui $s2, %hi(cid_throw_start_place)
    addiu $s2, $s2, %lo(cid_throw_start_place)
    lui $v0, %hi(cid_throw_target_place)
    lh $v0, %lo(cid_throw_target_place)($v0)
    lh $v1, 0x0($s2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($s1)
    lui $v0, %hi(D_801D2C06)
    lh $v0, %lo(D_801D2C06)($v0)
    lui $a2, %hi(D_801D2C0E)
    lh $a2, %lo(D_801D2C0E)($a2)
    lui $v1, %hi(D_801D2C08)
    lh $v1, %lo(D_801D2C08)($v1)
    lui $a3, %hi(D_801D2C10)
    lh $a3, %lo(D_801D2C10)($a3)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    lui $at, %hi(D_801D2C28)
    sw $v0, %lo(D_801D2C28)($at)
    lui $at, %hi(D_801D2C2C)
    sw $v1, %lo(D_801D2C2C)($at)
    jal func_80039EC4
     addu $a1, $s1, $zero
    jal SquareRoot0
     addu $a0, $v0, $zero
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    lui $a0, %hi(DrawCidArcWeapon)
    addiu $a0, $a0, %lo(DrawCidArcWeapon)
    sra $v0, $v0, 31
    mfhi $s0
    sra $s0, $s0, 2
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
    lui $v1, %hi(D_801D2C28)
    lw $v1, %lo(D_801D2C28)($v1)
    nop
    mult $s0, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xE($v0)
    lui $v1, %hi(D_801D2C2C)
    lw $v1, %lo(D_801D2C2C)($v1)
    nop
    mult $s0, $v1
    lhu $a0, 0x4($v0)
    lhu $a1, 0xC($v0)
    nop
    subu $a0, $a0, $a1
    ori $v1, $zero, 0xCC
    sh $v1, 0x12($v0)
    sh $v1, 0xA($v0)
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0x10($v0)
    lui $at, %hi(cid_throw_last_place)
    sh $a0, %lo(cid_throw_last_place)($at)
    lhu $v1, 0x6($v0)
    lhu $a0, 0xE($v0)
    nop
    subu $v1, $v1, $a0
    lui $at, %hi(D_801D2C46)
    sh $v1, %lo(D_801D2C46)($at)
    lhu $v1, 0x8($v0)
    lhu $v0, 0x10($v0)
    nop
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D2C48)
    sh $v1, %lo(D_801D2C48)($at)
.L801B1C94:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0xB
    bne $v1, $v0, .L801B1CD4
     nop
    lui $a0, %hi(cid_throw_target)
    lw $a0, %lo(cid_throw_target)($a0)
    jal ShowTargetHit
     nop
    lui $a0, %hi(cid_throw_target_place)
    addiu $a0, $a0, %lo(cid_throw_target_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x156
.L801B1CD4:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B1CEC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1CEC:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B1CFC:
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_wpsi 801B1D20 RunCidStraightFlight
# WHAT IT DOES: Runs the throw of a weapon of Cid that flies straight and stays in the target.
# HOW: On the first frame it works out direction and speed and starts the weapon, which needs 5 frames to the target. The hit shows with its sound
#      on frame 5, and the task ends on frame 30. It halts while the battle is paused.
# Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
.section .text.RunCidStraightFlight, "ax", @progbits
.globl RunCidStraightFlight
RunCidStraightFlight:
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
    bne $v1, $zero, .L801B1EEC
     addu $s3, $v0, $s4
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B1E84
     nop
    lui $s1, %hi(cid_throw_direction)
    addiu $s1, $s1, %lo(cid_throw_direction)
    addu $a0, $s1, $zero
    lui $s2, %hi(cid_throw_start_place)
    addiu $s2, $s2, %lo(cid_throw_start_place)
    lui $v0, %hi(cid_throw_target_place)
    lh $v0, %lo(cid_throw_target_place)($v0)
    lh $v1, 0x0($s2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($s1)
    lui $v0, %hi(D_801D2C06)
    lh $v0, %lo(D_801D2C06)($v0)
    lui $a2, %hi(D_801D2C0E)
    lh $a2, %lo(D_801D2C0E)($a2)
    lui $v1, %hi(D_801D2C08)
    lh $v1, %lo(D_801D2C08)($v1)
    lui $a3, %hi(D_801D2C10)
    lh $a3, %lo(D_801D2C10)($a3)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    lui $at, %hi(D_801D2C28)
    sw $v0, %lo(D_801D2C28)($at)
    lui $at, %hi(D_801D2C2C)
    sw $v1, %lo(D_801D2C2C)($at)
    jal func_80039EC4
     addu $a1, $s1, $zero
    jal SquareRoot0
     addu $a0, $v0, $zero
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    lui $a0, %hi(DrawCidStraightWeapon)
    addiu $a0, $a0, %lo(DrawCidStraightWeapon)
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
    lw $v1, 0x0($s1)
    nop
    mult $s0, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xC($v0)
    lui $v1, %hi(D_801D2C28)
    lw $v1, %lo(D_801D2C28)($v1)
    nop
    mult $s0, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xE($v0)
    lui $v1, %hi(D_801D2C2C)
    lw $v1, %lo(D_801D2C2C)($v1)
    nop
    mult $s0, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0x10($v0)
.L801B1E84:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L801B1EC4
     nop
    lui $a0, %hi(cid_throw_target)
    lw $a0, %lo(cid_throw_target)($a0)
    jal ShowTargetHit
     nop
    lui $a0, %hi(cid_throw_target_place)
    addiu $a0, $a0, %lo(cid_throw_target_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x156
.L801B1EC4:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B1EDC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1EDC:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B1EEC:
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_wpsi 801B1F10 RunSpiritLanceFlight
# WHAT IT DOES: Runs the throw of the Spirit Lance, which goes through the target with two bands of light behind it.
# HOW: On the first frame it works out direction and speed and starts the weapon. The lance covers three sevenths of the way in a frame and does not
#      stop. Starts two trails that lie on opposite sides of the lance, half a circle apart, and sets their colours, turn and width. The hit shows
#      with its sound on frame 6, and the task ends on frame 30. It halts while the battle is paused.
# Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
.section .text.RunSpiritLanceFlight, "ax", @progbits
.globl RunSpiritLanceFlight
RunSpiritLanceFlight:
    addiu $sp, $sp, -0x48
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $t0, %hi(effect_tasks)
    addiu $t0, $t0, %lo(effect_tasks)
    sw $ra, 0x44($sp)
    sw $fp, 0x40($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B22B0
     addu $fp, $v0, $t0
    lh $v0, 0x2($fp)
    nop
    bne $v0, $zero, .L801B2248
     nop
    lui $s0, %hi(cid_throw_direction)
    addiu $s0, $s0, %lo(cid_throw_direction)
    addu $a0, $s0, $zero
    lui $s1, %hi(cid_throw_start_place)
    addiu $s1, $s1, %lo(cid_throw_start_place)
    lui $v0, %hi(cid_throw_target_place)
    lh $v0, %lo(cid_throw_target_place)($v0)
    lh $v1, 0x0($s1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($s0)
    lui $v0, %hi(D_801D2C06)
    lh $v0, %lo(D_801D2C06)($v0)
    lui $a2, %hi(D_801D2C0E)
    lh $a2, %lo(D_801D2C0E)($a2)
    lui $v1, %hi(D_801D2C08)
    lh $v1, %lo(D_801D2C08)($v1)
    lui $a3, %hi(D_801D2C10)
    lh $a3, %lo(D_801D2C10)($a3)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    lui $at, %hi(D_801D2C28)
    sw $v0, %lo(D_801D2C28)($at)
    lui $at, %hi(D_801D2C2C)
    sw $v1, %lo(D_801D2C2C)($at)
    jal func_80039EC4
     addu $a1, $s0, $zero
    jal SquareRoot0
     addu $a0, $v0, $zero
    lui $a0, 0x9249
    ori $a0, $a0, 0x2493
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    mult $v1, $a0
    lui $a0, %hi(DrawSpiritLance)
    addiu $a0, $a0, %lo(DrawSpiritLance)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 2
    sra $v1, $v1, 31
    jal StartEffectTask
     subu $s7, $v0, $v1
    sll $v0, $v0, 5
    lui $t0, %hi(effect_tasks)
    addiu $t0, $t0, %lo(effect_tasks)
    addu $a2, $v0, $t0
    lwl $v0, 0x3($s1)
    lwr $v0, 0x0($s1)
    lwl $v1, 0x7($s1)
    lwr $v1, 0x4($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lw $v0, 0x0($s0)
    nop
    mult $s7, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xC($a2)
    lui $v0, %hi(D_801D2C28)
    lw $v0, %lo(D_801D2C28)($v0)
    nop
    mult $s7, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xE($a2)
    lui $v0, %hi(D_801D2C2C)
    lw $v0, %lo(D_801D2C2C)($v0)
    nop
    mult $s7, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x10($a2)
    lui $a1, %hi(spirit_lance_place)
    addiu $a1, $a1, %lo(spirit_lance_place)
    lwl $v0, 0x7($a2)
    lwr $v0, 0x4($a2)
    lwl $v1, 0xB($a2)
    lwr $v1, 0x8($a2)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lhu $v0, 0x4($a2)
    lhu $v1, 0xC($a2)
    lui $s0, %hi(DrawSpiritLanceTrail)
    addiu $s0, $s0, %lo(DrawSpiritLanceTrail)
    subu $v0, $v0, $v1
    lui $at, %hi(cid_throw_last_place)
    sh $v0, %lo(cid_throw_last_place)($at)
    lhu $v0, 0x6($a2)
    lhu $v1, 0xE($a2)
    ori $s7, $zero, 0x1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D2C46)
    sh $v0, %lo(D_801D2C46)($at)
    lhu $v0, 0x8($a2)
    lhu $v1, 0x10($a2)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D2C48)
    sh $v0, %lo(D_801D2C48)($at)
    jal StartEffectTask
     addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $t0, %hi(effect_tasks)
    addiu $t0, $t0, %lo(effect_tasks)
    addu $a2, $v0, $t0
    addu $a0, $s0, $zero
    ori $s1, $zero, 0x80
    ori $s0, $zero, 0x4
    addiu $s6, $zero, -0x12C
    ori $s5, $zero, 0x60
    addiu $s4, $zero, -0x20
    ori $s2, $zero, 0x8
    addiu $s3, $zero, -0x190
    sh $zero, 0x1C($a2)
    lui $at, %hi(spirit_lance_trail_looks)
    sb $s1, %lo(spirit_lance_trail_looks)($at)
    lui $at, %hi(D_801D2EA5)
    sb $s1, %lo(D_801D2EA5)($at)
    lui $at, %hi(D_801D2EA6)
    sb $s1, %lo(D_801D2EA6)($at)
    lui $at, %hi(D_801D2EA8)
    sb $s0, %lo(D_801D2EA8)($at)
    lui $at, %hi(D_801D2EA9)
    sb $s0, %lo(D_801D2EA9)($at)
    lui $at, %hi(D_801D2EAA)
    sb $s0, %lo(D_801D2EAA)($at)
    lui $at, %hi(D_801D2EAC)
    sw $zero, %lo(D_801D2EAC)($at)
    lui $at, %hi(D_801D2EB0)
    sw $s6, %lo(D_801D2EB0)($at)
    lui $at, %hi(D_801D2EB4)
    sw $s5, %lo(D_801D2EB4)($at)
    lui $at, %hi(D_801D2EBC)
    sw $zero, %lo(D_801D2EBC)($at)
    lui $at, %hi(D_801D2EC0)
    sw $s4, %lo(D_801D2EC0)($at)
    lui $at, %hi(D_801D2EC8)
    sw $s2, %lo(D_801D2EC8)($at)
    lui $at, %hi(D_801D2ECC)
    sw $s2, %lo(D_801D2ECC)($at)
    lui $at, %hi(D_801D2ED4)
    sw $s3, %lo(D_801D2ED4)($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $t0, %hi(effect_tasks)
    addiu $t0, $t0, %lo(effect_tasks)
    addu $a2, $v0, $t0
    ori $v0, $zero, 0x800
    sh $s7, 0x1C($a2)
    lui $at, %hi(D_801D2ED8)
    sb $s1, %lo(D_801D2ED8)($at)
    lui $at, %hi(D_801D2ED9)
    sb $s1, %lo(D_801D2ED9)($at)
    lui $at, %hi(D_801D2EDA)
    sb $s1, %lo(D_801D2EDA)($at)
    lui $at, %hi(D_801D2EDC)
    sb $s0, %lo(D_801D2EDC)($at)
    lui $at, %hi(D_801D2EDD)
    sb $s0, %lo(D_801D2EDD)($at)
    lui $at, %hi(D_801D2EDE)
    sb $s0, %lo(D_801D2EDE)($at)
    lui $at, %hi(D_801D2EE0)
    sw $v0, %lo(D_801D2EE0)($at)
    lui $at, %hi(D_801D2EE4)
    sw $s6, %lo(D_801D2EE4)($at)
    lui $at, %hi(D_801D2EE8)
    sw $s5, %lo(D_801D2EE8)($at)
    lui $at, %hi(D_801D2EF0)
    sw $zero, %lo(D_801D2EF0)($at)
    lui $at, %hi(D_801D2EF4)
    sw $s4, %lo(D_801D2EF4)($at)
    lui $at, %hi(D_801D2EFC)
    sw $s2, %lo(D_801D2EFC)($at)
    lui $at, %hi(D_801D2F00)
    sw $s2, %lo(D_801D2F00)($at)
    lui $at, %hi(D_801D2F08)
    sw $s3, %lo(D_801D2F08)($at)
.L801B2248:
    lh $v1, 0x2($fp)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L801B2288
     nop
    lui $a0, %hi(cid_throw_target)
    lw $a0, %lo(cid_throw_target)($a0)
    jal ShowTargetHit
     nop
    lui $a0, %hi(cid_throw_target_place)
    addiu $a0, $a0, %lo(cid_throw_target_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x156
.L801B2288:
    lh $v0, 0x2($fp)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B22A0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($fp)
.L801B22A0:
    lhu $v0, 0x2($fp)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($fp)
.L801B22B0:
    lw $ra, 0x44($sp)
    lw $fp, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_wpsi 801B22E4 BeginCidWeaponFlight
# WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the task for the way the weapon flies.
# HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is kept beside its place and gives the direction it faces.
#      Motion 0 is the flight in a bow, motion 1 the straight one, motion 2 the one with two trails. The trails are emptied at the end. It runs once.
# Entry: nothing. Exit: the places, the direction the thrower faces.
.section .text.BeginCidWeaponFlight, "ax", @progbits
.globl BeginCidWeaponFlight
BeginCidWeaponFlight:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(cid_throw_target)
    lw $a0, %lo(cid_throw_target)($a0)
    addiu $sp, $sp, -0x48
    sw $s2, 0x40($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x44($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    addiu $v0, $zero, -0x1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, 0x0($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $a2, %hi(cid_throw_target_place)
    addiu $a2, $a2, %lo(cid_throw_target_place)
    jal GetActorBonePosition
     nop
    lui $a0, %hi(cid_throw_thrower)
    lw $a0, %lo(cid_throw_thrower)($a0)
    nop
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
    lui $a2, %hi(cid_throw_start_place)
    addiu $a2, $a2, %lo(cid_throw_start_place)
    jal GetActorBonePosition
     nop
    addiu $a0, $sp, 0x10
    lui $a1, %hi(cid_throw_thrower)
    lw $a1, %lo(cid_throw_thrower)($a1)
    addiu $s0, $sp, 0x18
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a1, $s0, $zero
    sh $zero, 0x10($sp)
    sh $zero, 0x14($sp)
    lui $at, %hi(D_801D2C12)
    sh $v0, %lo(D_801D2C12)($at)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lui $a1, %hi(cid_throw_model_axis)
    addiu $a1, $a1, %lo(cid_throw_model_axis)
    lui $a2, %hi(cid_throw_facing)
    addiu $a2, $a2, %lo(cid_throw_facing)
    jal ApplyMatrixLV
     addu $a0, $s0, $zero
    lui $v1, %hi(cid_throw_motion)
    lw $v1, %lo(cid_throw_motion)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801B2464
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B2440
     nop
    beq $v1, $zero, .L801B2454
     nop
    j .L801B248C
     nop
.L801B2440:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801B2474
     nop
    j .L801B248C
     nop
.L801B2454:
    lui $a0, %hi(RunCidArcFlight)
    addiu $a0, $a0, %lo(RunCidArcFlight)
    j .L801B247C
     nop
.L801B2464:
    lui $a0, %hi(RunCidStraightFlight)
    addiu $a0, $a0, %lo(RunCidStraightFlight)
    j .L801B247C
     nop
.L801B2474:
    lui $a0, %hi(RunSpiritLanceFlight)
    addiu $a0, $a0, %lo(RunSpiritLanceFlight)
.L801B247C:
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
.L801B248C:
    jal ClearSpiritLanceTrails
     sh $zero, 0x1C($s1)
    lw $ra, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
