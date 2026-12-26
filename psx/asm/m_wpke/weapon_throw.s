# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpke 801B0744 DrawCaitSithThrownWeapon
# WHAT IT DOES: Moves and draws the thrown weapon of Cait Sith, which tumbles in a bow to the target and on past it.
# HOW: Its height follows a sine wave, higher the more the target stands to the side of the thrower. The wave starts again at frame 20, so the weapon
#      makes a second bow behind the target. From frame 26 on it fades. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task is the weapon, valueC and valueD are its turns about x and z. Exit: the packet pointer moves on.
.section .text.DrawCaitSithThrownWeapon, "ax", @progbits
.globl DrawCaitSithThrownWeapon
DrawCaitSithThrownWeapon:
    addiu $sp, $sp, -0x88
    lui $a0, %hi(cait_sith_throw_facing)
    addiu $a0, $a0, %lo(cait_sith_throw_facing)
    lui $a1, %hi(cait_sith_throw_direction)
    addiu $a1, $a1, %lo(cait_sith_throw_direction)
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
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $zero, $v1
    sra $v1, $v1, 12
    mult $v1, $s0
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
    sw $zero, 0x58($sp)
    sw $zero, 0x5C($sp)
    jal ApplyMatrixLV
     sw $zero, 0x60($sp)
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
    lui $v1, %hi(cait_sith_throw_model)
    lw $v1, %lo(cait_sith_throw_model)($v1)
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
    slti $v0, $v0, 0x1A
    bne $v0, $zero, .L801B0904
     addu $a0, $zero, $zero
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x1A
    sll $v0, $v0, 10
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0904:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(cait_sith_packet_pointer)
    lw $a3, %lo(cait_sith_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(cait_sith_packet_pointer)
    sw $v0, %lo(cait_sith_packet_pointer)($at)
    slti $v1, $v1, 0x1E
    bne $v1, $zero, .L801B094C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B094C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B09E0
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
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B09B4
     nop
    sh $zero, 0xA($s2)
.L801B09B4:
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
.L801B09E0:
    lw $ra, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_wpke 801B09FC RunCaitSithWeaponFlight
# WHAT IT DOES: Runs the throw of the weapon of Cait Sith.
# HOW: On the first frame it works out direction and speed and starts the weapon, which needs 20 frames to the target and gets a random spin about
#      two axes. The hit shows with its sound on frame 21. It halts while the battle is paused.
# Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
.section .text.RunCaitSithWeaponFlight, "ax", @progbits
.globl RunCaitSithWeaponFlight
RunCaitSithWeaponFlight:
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
    bne $v1, $zero, .L801B0C60
     addu $s4, $v0, $s5
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B0BF8
     nop
    lui $s2, %hi(cait_sith_throw_direction)
    addiu $s2, $s2, %lo(cait_sith_throw_direction)
    addu $a0, $s2, $zero
    lui $s3, %hi(cait_sith_throw_start_place)
    addiu $s3, $s3, %lo(cait_sith_throw_start_place)
    lui $v0, %hi(cait_sith_throw_target_place)
    lh $v0, %lo(cait_sith_throw_target_place)($v0)
    lh $v1, 0x0($s3)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($s2)
    lui $v0, %hi(D_801CCA12)
    lh $v0, %lo(D_801CCA12)($v0)
    lui $a2, %hi(D_801CCA1A)
    lh $a2, %lo(D_801CCA1A)($a2)
    lui $v1, %hi(D_801CCA14)
    lh $v1, %lo(D_801CCA14)($v1)
    lui $a3, %hi(D_801CCA1C)
    lh $a3, %lo(D_801CCA1C)($a3)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    lui $at, %hi(D_801CCA34)
    sw $v0, %lo(D_801CCA34)($at)
    lui $at, %hi(D_801CCA38)
    sw $v1, %lo(D_801CCA38)($at)
    jal func_8003A08C
     addu $a1, $s2, $zero
    jal SquareRoot0
     addu $a0, $v0, $zero
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    lui $a0, %hi(DrawCaitSithThrownWeapon)
    addiu $a0, $a0, %lo(DrawCaitSithThrownWeapon)
    sra $v0, $v0, 31
    mfhi $s0
    sra $s0, $s0, 3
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
    lui $v0, %hi(D_801CCA34)
    lw $v0, %lo(D_801CCA34)($v0)
    nop
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xE($s1)
    lui $v0, %hi(D_801CCA38)
    lw $v0, %lo(D_801CCA38)($v0)
    nop
    mult $s0, $v0
    ori $v0, $zero, 0x66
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
.L801B0BF8:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x15
    bne $v1, $v0, .L801B0C38
     nop
    lui $a0, %hi(cait_sith_throw_target)
    lw $a0, %lo(cait_sith_throw_target)($a0)
    jal ShowTargetHit
     nop
    lui $a0, %hi(cait_sith_throw_target_place)
    addiu $a0, $a0, %lo(cait_sith_throw_target_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xE1
.L801B0C38:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B0C50
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0C50:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B0C60:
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
