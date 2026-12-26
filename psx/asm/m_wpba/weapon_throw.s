# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpba 801B07D8 DrawBarretPointedWeapon
# WHAT IT DOES: Moves and draws an arm of Barret that flies point first in a bow and bounces off the target.
# HOW: For 12 frames its height follows half a sine wave, higher the more the target stands to the side of the thrower. After that it goes on past
#      the target and is driven upwards by 60 to 89 a frame. It is turned along the way it went since the last frame. From frame 24 on it fades.
#      While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task is the weapon. Exit: the packet pointer moves on, the weapon's place is kept.
.section .text.DrawBarretPointedWeapon, "ax", @progbits
.globl DrawBarretPointedWeapon
DrawBarretPointedWeapon:
    addiu $sp, $sp, -0x98
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x90($sp)
    sw $s5, 0x8C($sp)
    sw $s4, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xC
    beq $v0, $zero, .L801B0894
     addiu $a0, $sp, 0x10
    lui $a0, %hi(barret_throw_facing)
    addiu $a0, $a0, %lo(barret_throw_facing)
    lui $a1, %hi(barret_throw_direction)
    addiu $a1, $a1, %lo(barret_throw_direction)
    jal AngleBetweenVectors
     addiu $a2, $sp, 0x68
    lui $v1, 0xAC76
    ori $v1, $v1, 0x9185
    mult $v0, $v1
    lh $a0, 0xA($s2)
    mfhi $s0
    addu $s0, $s0, $v0
    sra $s0, $s0, 7
    sra $v0, $v0, 31
    subu $s0, $s0, $v0
    jal rsin
     addiu $s0, $s0, 0x1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $zero, $v1
    sra $v1, $v1, 12
    mult $v1, $s0
    mflo $s0
    j .L801B0898
     addiu $a0, $sp, 0x10
.L801B0894:
    lh $s0, 0xA($s2)
.L801B0898:
    addiu $s3, $sp, 0x18
    addu $a1, $s3, $zero
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    jal RotMatrix
     sh $zero, 0x14($sp)
    lh $a3, 0x4($s2)
    addiu $s4, $sp, 0x58
    sw $a3, 0x2C($sp)
    lh $v0, 0x6($s2)
    lui $s5, %hi(barret_throw_last_place)
    addiu $s5, $s5, %lo(barret_throw_last_place)
    addu $v0, $v0, $s0
    sw $v0, 0x30($sp)
    lh $a2, 0x0($s5)
    lh $v1, 0x8($s2)
    subu $a3, $a3, $a2
    lui $a2, %hi(D_801D3682)
    lh $a2, %lo(D_801D3682)($a2)
    addu $a0, $s4, $zero
    sw $a3, 0x58($sp)
    lui $a3, %hi(D_801D3684)
    lh $a3, %lo(D_801D3684)($a3)
    addu $a1, $s4, $zero
    sw $v1, 0x34($sp)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0x5C($sp)
    jal func_8003A08C
     sw $v1, 0x60($sp)
    lui $a0, %hi(barret_model_axis)
    addiu $a0, $a0, %lo(barret_model_axis)
    addu $a1, $s4, $zero
    addiu $s1, $sp, 0x68
    jal AngleBetweenVectors
     addu $a2, $s1, $zero
    addu $a0, $v0, $zero
    addiu $s0, $sp, 0x38
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    jal MulMatrix2
     addu $a1, $s3, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B097C
     addu $a1, $s3, $zero
    lhu $v0, 0x2C($sp)
    lhu $v1, 0x30($sp)
    lhu $a0, 0x34($sp)
    sh $v0, 0x0($s5)
    lui $at, %hi(D_801D3682)
    sh $v1, %lo(D_801D3682)($at)
    lui $at, %hi(D_801D3684)
    sh $a0, %lo(D_801D3684)($at)
.L801B097C:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    jal CompMatrix
     addu $a2, $s3, $zero
    jal SetRotMatrix
     addu $a0, $s3, $zero
    addu $a0, $s3, $zero
    addu $a1, $s4, $zero
    addu $a2, $a1, $zero
    ori $v0, $zero, 0x50
    sw $zero, 0x58($sp)
    sw $zero, 0x5C($sp)
    jal ApplyMatrixLV
     sw $v0, 0x60($sp)
    addu $a0, $s3, $zero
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
    lui $v1, %hi(barret_throw_model)
    lw $v1, %lo(barret_throw_model)($v1)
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
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x18
    bne $v0, $zero, .L801B0A78
     addu $a1, $zero, $zero
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $a0, 0x2($s2)
    nop
    addiu $a0, $a0, -0x18
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0A78:
    addu $a0, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(barret_packet_pointer)
    lw $a3, %lo(barret_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(barret_packet_pointer)
    sw $v0, %lo(barret_packet_pointer)($at)
    slti $v1, $v1, 0x1E
    bne $v1, $zero, .L801B0AC0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0AC0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0B78
     nop
    lhu $v0, 0x4($s2)
    lhu $a0, 0xC($s2)
    lhu $v1, 0x6($s2)
    lhu $a1, 0xE($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s2)
    lhu $v0, 0x8($s2)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s2)
    lhu $v1, 0xA($s2)
    lhu $a1, 0x12($s2)
    lhu $a0, 0x10($s2)
    addu $v1, $v1, $a1
    sh $v1, 0xA($s2)
    lh $v1, 0x2($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s2)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L801B0B68
     nop
    jal func_80042DA8
     sh $zero, 0xA($s2)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x3C
    subu $v0, $zero, $v0
    sh $v0, 0x12($s2)
.L801B0B68:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0B78:
    lw $ra, 0x90($sp)
    lw $s5, 0x8C($sp)
    lw $s4, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_wpba 801B0BA0 DrawBarretTumblingWeapon
# WHAT IT DOES: Moves and draws a gun of Barret that tumbles in a bow to the target and on past it.
# HOW: Its height follows a sine wave, higher the more the target stands to the side of the thrower. The wave starts again at frame 18, so the weapon
#      makes a second bow behind the target. From frame 24 on it fades. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task is the weapon, valueC and valueD are its turns about x and z. Exit: the packet pointer moves on.
.section .text.DrawBarretTumblingWeapon, "ax", @progbits
.globl DrawBarretTumblingWeapon
DrawBarretTumblingWeapon:
    addiu $sp, $sp, -0x88
    lui $a0, %hi(barret_throw_facing)
    addiu $a0, $a0, %lo(barret_throw_facing)
    lui $a1, %hi(barret_throw_direction)
    addiu $a1, $a1, %lo(barret_throw_direction)
    addiu $a2, $sp, 0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    jal AngleBetweenVectors
     addu $s2, $v0, $v1
    lui $v1, 0xAC76
    ori $v1, $v1, 0x9185
    mult $v0, $v1
    lh $a0, 0xA($s2)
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
    sll $v0, $v0, 3
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    mult $v0, $s0
    addiu $a0, $sp, 0x10
    lhu $v0, 0x14($s2)
    addiu $s0, $sp, 0x18
    sh $zero, 0x12($sp)
    sh $v0, 0x10($sp)
    lhu $v0, 0x18($s2)
    addu $a1, $s0, $zero
    mflo $s1
    jal RotMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s2)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s2)
    addu $a1, $s0, $zero
    addu $v0, $v0, $s1
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x34($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x58
    addu $a2, $a1, $zero
    ori $v0, $zero, 0x50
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
    lui $v1, %hi(barret_throw_model)
    lw $v1, %lo(barret_throw_model)($v1)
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
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x18
    bne $v0, $zero, .L801B0D74
     addu $a1, $zero, $zero
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $a0, 0x2($s2)
    nop
    addiu $a0, $a0, -0x18
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0D74:
    addu $a0, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(barret_packet_pointer)
    lw $a3, %lo(barret_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(barret_packet_pointer)
    sw $v0, %lo(barret_packet_pointer)($at)
    slti $v1, $v1, 0x1E
    bne $v1, $zero, .L801B0DBC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0DBC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0E50
     nop
    lhu $v0, 0x4($s2)
    lhu $a0, 0xC($s2)
    lhu $v1, 0x6($s2)
    lhu $a1, 0xE($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s2)
    lhu $v0, 0x8($s2)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s2)
    lhu $v1, 0xA($s2)
    lhu $a1, 0x12($s2)
    lhu $a0, 0x10($s2)
    addu $v1, $v1, $a1
    sh $v1, 0xA($s2)
    lh $v1, 0x2($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s2)
    ori $v0, $zero, 0x12
    bne $v1, $v0, .L801B0E24
     nop
    sh $zero, 0xA($s2)
.L801B0E24:
    lhu $a0, 0x2($s2)
    lhu $v0, 0x14($s2)
    lhu $a1, 0x16($s2)
    lhu $v1, 0x18($s2)
    lhu $a2, 0x1A($s2)
    addiu $a0, $a0, 0x1
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x14($s2)
    sh $v1, 0x18($s2)
    sh $a0, 0x2($s2)
.L801B0E50:
    lw $ra, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_wpba 801B0E6C RunBarretPointedFlight
# WHAT IT DOES: Runs the throw of an arm of Barret that flies point first.
# HOW: On the first frame it works out direction and speed and starts the weapon, which needs 12 frames to the target. The hit shows with its sound
#      on frame 13. It halts while the battle is paused.
# Entry: nothing; the running task counts the frames. Exit: the direction of the throw, the weapon's place before the first frame.
.section .text.RunBarretPointedFlight, "ax", @progbits
.globl RunBarretPointedFlight
RunBarretPointedFlight:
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
    bne $v1, $zero, .L801B108C
     addu $s3, $v0, $s4
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B1024
     nop
    lui $s1, %hi(barret_throw_direction)
    addiu $s1, $s1, %lo(barret_throw_direction)
    addu $a0, $s1, $zero
    lui $s2, %hi(barret_throw_start_place)
    addiu $s2, $s2, %lo(barret_throw_start_place)
    lui $v0, %hi(barret_throw_target_place)
    lh $v0, %lo(barret_throw_target_place)($v0)
    lh $v1, 0x0($s2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($s1)
    lui $v0, %hi(D_801D364A)
    lh $v0, %lo(D_801D364A)($v0)
    lui $a2, %hi(D_801D3652)
    lh $a2, %lo(D_801D3652)($a2)
    lui $v1, %hi(D_801D364C)
    lh $v1, %lo(D_801D364C)($v1)
    lui $a3, %hi(D_801D3654)
    lh $a3, %lo(D_801D3654)($a3)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    lui $at, %hi(D_801D366C)
    sw $v0, %lo(D_801D366C)($at)
    lui $at, %hi(D_801D3670)
    sw $v1, %lo(D_801D3670)($at)
    jal func_8003A08C
     addu $a1, $s1, $zero
    jal SquareRoot0
     addu $a0, $v0, $zero
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    lui $a0, %hi(DrawBarretPointedWeapon)
    addiu $a0, $a0, %lo(DrawBarretPointedWeapon)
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
    lui $v1, %hi(D_801D366C)
    lw $v1, %lo(D_801D366C)($v1)
    nop
    mult $s0, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xE($v0)
    lui $v1, %hi(D_801D3670)
    lw $v1, %lo(D_801D3670)($v1)
    nop
    mult $s0, $v1
    lhu $a0, 0x4($v0)
    lhu $a1, 0xC($v0)
    nop
    subu $a0, $a0, $a1
    ori $v1, $zero, 0xAA
    sh $v1, 0x12($v0)
    sh $v1, 0xA($v0)
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0x10($v0)
    lui $at, %hi(barret_throw_last_place)
    sh $a0, %lo(barret_throw_last_place)($at)
    lhu $v1, 0x6($v0)
    lhu $a0, 0xE($v0)
    nop
    subu $v1, $v1, $a0
    lui $at, %hi(D_801D3682)
    sh $v1, %lo(D_801D3682)($at)
    lhu $v1, 0x8($v0)
    lhu $v0, 0x10($v0)
    nop
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D3684)
    sh $v1, %lo(D_801D3684)($at)
.L801B1024:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0xD
    bne $v1, $v0, .L801B1064
     nop
    lui $a0, %hi(barret_throw_target)
    lw $a0, %lo(barret_throw_target)($a0)
    jal ShowTargetHit
     nop
    lui $a0, %hi(barret_throw_target_place)
    addiu $a0, $a0, %lo(barret_throw_target_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1E4
.L801B1064:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B107C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B107C:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B108C:
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_wpba 801B10B0 RunBarretTumblingFlight
# WHAT IT DOES: Runs the throw of a gun of Barret that tumbles through the air.
# HOW: On the first frame it works out direction and speed and starts the weapon, which needs 18 frames to the target and gets a random spin about
#      two axes. The hit shows with its sound on frame 18. It halts while the battle is paused.
# Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
.section .text.RunBarretTumblingFlight, "ax", @progbits
.globl RunBarretTumblingFlight
RunBarretTumblingFlight:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x40
    sw $s5, 0x34($sp)
    lui $s5, %hi(effect_tasks)
    addiu $s5, $s5, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1314
     addu $s4, $v0, $s5
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B12AC
     nop
    lui $s2, %hi(barret_throw_direction)
    addiu $s2, $s2, %lo(barret_throw_direction)
    addu $a0, $s2, $zero
    lui $s3, %hi(barret_throw_start_place)
    addiu $s3, $s3, %lo(barret_throw_start_place)
    lui $v0, %hi(barret_throw_target_place)
    lh $v0, %lo(barret_throw_target_place)($v0)
    lh $v1, 0x0($s3)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($s2)
    lui $v0, %hi(D_801D364A)
    lh $v0, %lo(D_801D364A)($v0)
    lui $a2, %hi(D_801D3652)
    lh $a2, %lo(D_801D3652)($a2)
    lui $v1, %hi(D_801D364C)
    lh $v1, %lo(D_801D364C)($v1)
    lui $a3, %hi(D_801D3654)
    lh $a3, %lo(D_801D3654)($a3)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    lui $at, %hi(D_801D366C)
    sw $v0, %lo(D_801D366C)($at)
    lui $at, %hi(D_801D3670)
    sw $v1, %lo(D_801D3670)($at)
    jal func_8003A08C
     addu $a1, $s2, $zero
    jal SquareRoot0
     addu $a0, $v0, $zero
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    lui $a0, %hi(DrawBarretTumblingWeapon)
    addiu $a0, $a0, %lo(DrawBarretTumblingWeapon)
    sra $v0, $v0, 31
    mfhi $s0
    sra $s0, $s0, 2
    jal StartEffectTask
     subu $s0, $s0, $v0
    sll $s1, $v0, 5
    addu $s1, $s1, $s5
    lwl $v0, 0x3($s3)
    lwr $v0, 0x0($s3)
    lwl $v1, 0x7($s3)
    lwr $v1, 0x4($s3)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    lw $v0, 0x0($s2)
    nop
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xC($s1)
    lui $v0, %hi(D_801D366C)
    lw $v0, %lo(D_801D366C)($v0)
    nop
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xE($s1)
    lui $v0, %hi(D_801D3670)
    lw $v0, %lo(D_801D3670)($v0)
    nop
    mult $s0, $v0
    ori $v0, $zero, 0x71
    sh $v0, 0x12($s1)
    sh $v0, 0xA($s1)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x10($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xB4
    sh $v0, 0x16($s1)
    jal func_80042DA8
     sh $v0, 0x14($s1)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xA0
    sh $v0, 0x1A($s1)
    sh $v0, 0x18($s1)
.L801B12AC:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x12
    bne $v1, $v0, .L801B12EC
     nop
    lui $a0, %hi(barret_throw_target)
    lw $a0, %lo(barret_throw_target)($a0)
    jal ShowTargetHit
     nop
    lui $a0, %hi(barret_throw_target_place)
    addiu $a0, $a0, %lo(barret_throw_target_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1E4
.L801B12EC:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B1304
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B1304:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B1314:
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

# @routine m_wpba 801B133C BeginBarretWeaponFlight
# WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the task for the way the weapon flies.
# HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is kept beside its place and gives the direction it faces.
#      Motion 0 is the first way to fly, motion 1 the second. It runs once.
# Entry: nothing. Exit: the places, the direction the thrower faces.
.section .text.BeginBarretWeaponFlight, "ax", @progbits
.globl BeginBarretWeaponFlight
BeginBarretWeaponFlight:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(barret_throw_target)
    lw $a0, %lo(barret_throw_target)($a0)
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
    lui $a2, %hi(barret_throw_target_place)
    addiu $a2, $a2, %lo(barret_throw_target_place)
    jal GetActorBonePosition
     nop
    lui $a0, %hi(barret_throw_thrower)
    lw $a0, %lo(barret_throw_thrower)($a0)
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
    lui $a2, %hi(barret_throw_start_place)
    addiu $a2, $a2, %lo(barret_throw_start_place)
    jal GetActorBonePosition
     nop
    addiu $a0, $sp, 0x10
    lui $a1, %hi(barret_throw_thrower)
    lw $a1, %lo(barret_throw_thrower)($a1)
    addiu $s0, $sp, 0x18
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a1, $s0, $zero
    sh $zero, 0x10($sp)
    sh $zero, 0x14($sp)
    lui $at, %hi(D_801D3656)
    sh $v0, %lo(D_801D3656)($at)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lui $a1, %hi(barret_model_axis)
    addiu $a1, $a1, %lo(barret_model_axis)
    lui $a2, %hi(barret_throw_facing)
    addiu $a2, $a2, %lo(barret_throw_facing)
    jal ApplyMatrixLV
     addu $a0, $s0, $zero
    lui $v1, %hi(barret_throw_motion)
    lw $v1, %lo(barret_throw_motion)($v1)
    nop
    beq $v1, $zero, .L801B1490
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801B14A0
     nop
    j .L801B14BC
     sh $zero, 0x1C($s1)
.L801B1490:
    lui $a0, %hi(RunBarretPointedFlight)
    addiu $a0, $a0, %lo(RunBarretPointedFlight)
    j .L801B14A8
     nop
.L801B14A0:
    lui $a0, %hi(RunBarretTumblingFlight)
    addiu $a0, $a0, %lo(RunBarretTumblingFlight)
.L801B14A8:
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    sh $zero, 0x1C($s1)
.L801B14BC:
    lw $ra, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_wpba 801B14D8 StartBarretWeaponThrow
# WHAT IT DOES: Starts the throw of the weapon that is chosen.
# HOW: Starts the task that changes the buffers for drawing commands, takes the lowest actor of the mask as the target and starts the task that
#      begins the flight.
# Entry: the mask of the targets, the actor that throws. Exit: both are kept.
.section .text.StartBarretWeaponThrow, "ax", @progbits
.globl StartBarretWeaponThrow
StartBarretWeaponThrow:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(BarretThrowPacketBufferTask)
    addiu $a0, $a0, %lo(BarretThrowPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(barret_packet_task)
    sw $v0, %lo(barret_packet_task)($at)
    lui $at, %hi(barret_throw_target_mask)
    sw $s0, %lo(barret_throw_target_mask)($at)
    srav $v0, $s0, $a0
.L801B152C:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B154C
     nop
    addiu $a1, $a1, 0x1
    bne $a1, $a2, .L801B154C
     nop
    lui $at, %hi(barret_throw_target)
    sw $a0, %lo(barret_throw_target)($at)
.L801B154C:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L801B152C
     srav $v0, $s0, $a0
    lui $at, %hi(barret_throw_thrower)
    sw $s1, %lo(barret_throw_thrower)($at)
    lui $a0, %hi(BeginBarretWeaponFlight)
    addiu $a0, $a0, %lo(BeginBarretWeaponFlight)
    jal StartEffectTask
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
