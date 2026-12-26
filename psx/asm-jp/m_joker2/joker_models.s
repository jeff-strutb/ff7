# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_joker2 801B0F9C DrawJoker2Core
# WHAT IT DOES: Draws the core.
# HOW: It grows for four frames. The hit comes in frame 25; from there on it turns and gets smaller, until it ends in frame 35.
# Entry: nothing; the running task is the core. Exit: the packet pointer moves on.
.section .text.DrawJoker2Core, "ax", @progbits
.globl DrawJoker2Core
DrawJoker2Core:
    addiu $sp, $sp, -0x88
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sh $zero, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lhu $v0, 0xE($s2)
    addiu $s1, $sp, 0x28
    sh $v0, 0x12($sp)
    lhu $v0, 0xC($s2)
    addu $a1, $s1, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    addiu $a0, $sp, 0x18
    addiu $s0, $sp, 0x48
    sh $zero, 0x18($sp)
    lhu $v0, 0xE($s2)
    addu $a1, $s0, $zero
    sh $zero, 0x1C($sp)
    jal RotMatrix
     sh $v0, 0x1A($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x20
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    lhu $v0, 0x10($s2)
    addiu $a2, $sp, 0x3C
    subu $v0, $zero, $v0
    jal ApplyMatrix
     sh $v0, 0x24($sp)
    lh $v0, 0x4($s2)
    lw $v1, 0x3C($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x3C($sp)
    lh $v0, 0x6($s2)
    lw $v1, 0x40($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x40($sp)
    lh $v0, 0x8($s2)
    lw $v1, 0x44($sp)
    addu $a0, $s1, $zero
    addu $v0, $v0, $v1
    sw $v0, 0x44($sp)
    lh $v0, 0x14($s2)
    addiu $a1, $sp, 0x68
    sw $v0, 0x70($sp)
    sw $v0, 0x6C($sp)
    jal ScaleMatrix
     sw $v0, 0x68($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(joker2_packet_pointer)
    lw $a3, %lo(joker2_packet_pointer)($a3)
    lui $v0, %hi(joker2_core_model)
    addiu $v0, $v0, %lo(joker2_core_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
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
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(joker2_packet_pointer)
    sw $v0, %lo(joker2_packet_pointer)($at)
    slti $v1, $v1, 0x23
    bne $v1, $zero, .L801B1120
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1120:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B11B8
     ori $v0, $zero, 0x19
    lh $v1, 0x2($s2)
    nop
    bne $v1, $v0, .L801B1150
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
.L801B1150:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L801B1178
     nop
    lhu $v0, 0x14($s2)
    lhu $v1, 0x16($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s2)
.L801B1178:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x19
    bne $v0, $zero, .L801B11A8
     nop
    lhu $v0, 0xC($s2)
    lhu $v1, 0x14($s2)
    lhu $a0, 0x1A($s2)
    addiu $v0, $v0, 0x80
    subu $v1, $v1, $a0
    sh $v0, 0xC($s2)
    sh $v1, 0x14($s2)
.L801B11A8:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B11B8:
    lw $ra, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_joker2 801B11D4 DrawJoker2Rim
# WHAT IT DOES: Draws one rim.
# HOW: Nothing is seen for three frames, then it grows for eight. From frame 25 on it turns, moves towards the target's middle and gets smaller,
#      until it ends in frame 35.
# Entry: nothing; the running task is the rim. Exit: the packet pointer moves on.
.section .text.DrawJoker2Rim, "ax", @progbits
.globl DrawJoker2Rim
DrawJoker2Rim:
    addiu $sp, $sp, -0x90
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x8C($sp)
    sw $s2, 0x88($sp)
    sw $s1, 0x84($sp)
    sw $s0, 0x80($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L801B1234
     addiu $a0, $sp, 0x10
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B141C
     addiu $v0, $v1, 0x1
    j .L801B141C
     sh $v0, 0x2($s2)
.L801B1234:
    sh $zero, 0x10($sp)
    lhu $v0, 0xE($s2)
    addiu $s1, $sp, 0x28
    sh $v0, 0x12($sp)
    lhu $v0, 0xC($s2)
    addu $a1, $s1, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    addiu $a0, $sp, 0x18
    addiu $s0, $sp, 0x48
    sh $zero, 0x18($sp)
    lhu $v0, 0xE($s2)
    addu $a1, $s0, $zero
    sh $zero, 0x1C($sp)
    jal RotMatrix
     sh $v0, 0x1A($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x20
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    lhu $v0, 0x10($s2)
    addiu $a2, $sp, 0x3C
    subu $v0, $zero, $v0
    jal ApplyMatrix
     sh $v0, 0x24($sp)
    lh $v0, 0x4($s2)
    lw $v1, 0x3C($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x3C($sp)
    lh $v0, 0x6($s2)
    lw $v1, 0x40($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x40($sp)
    lh $v0, 0x8($s2)
    lw $v1, 0x44($sp)
    addu $a0, $s1, $zero
    addu $v0, $v0, $v1
    sw $v0, 0x44($sp)
    lh $v0, 0x14($s2)
    addiu $a1, $sp, 0x68
    sw $v0, 0x70($sp)
    sw $v0, 0x6C($sp)
    jal ScaleMatrix
     sw $v0, 0x68($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(joker2_packet_pointer)
    lw $a3, %lo(joker2_packet_pointer)($a3)
    lui $v0, %hi(joker2_rim_model)
    addiu $v0, $v0, %lo(joker2_rim_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x28
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(joker2_packet_pointer)
    sw $v0, %lo(joker2_packet_pointer)($at)
    slti $v1, $v1, 0x23
    bne $v1, $zero, .L801B1390
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1390:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B141C
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xB
    beq $v0, $zero, .L801B13CC
     nop
    lhu $v0, 0x14($s2)
    lhu $v1, 0x16($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s2)
.L801B13CC:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x19
    bne $v0, $zero, .L801B140C
     nop
    lhu $v0, 0xC($s2)
    lhu $a0, 0x1A($s2)
    lhu $v1, 0x10($s2)
    lhu $a1, 0x12($s2)
    addiu $v0, $v0, 0x80
    sh $v0, 0xC($s2)
    lhu $v0, 0x14($s2)
    subu $v1, $v1, $a1
    sh $v1, 0x10($s2)
    subu $v0, $v0, $a0
    sh $v0, 0x14($s2)
.L801B140C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B141C:
    lw $ra, 0x8C($sp)
    lw $s2, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_joker2 801B1438 DrawJoker2Ring
# WHAT IT DOES: Draws one ring.
# HOW: Nothing is seen for 15 frames. Then it turns and gets smaller for eight. With it go up to four fainter, half clear copies of it:
#      they are one step larger and lie at angles behind it, and only those between 0x800 and 0x1000 are drawn. From frame 25 on the ring turns on,
#      moves towards the target's middle and gets smaller, until it ends in frame 35.
# Entry: nothing; the running task is the ring. Exit: the packet pointer moves on.
.section .text.DrawJoker2Ring, "ax", @progbits
.globl DrawJoker2Ring
DrawJoker2Ring:
    addiu $sp, $sp, -0xA0
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x98($sp)
    sw $s5, 0x94($sp)
    sw $s4, 0x90($sp)
    sw $s3, 0x8C($sp)
    sw $s2, 0x88($sp)
    sw $s1, 0x84($sp)
    sw $s0, 0x80($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xF
    beq $v0, $zero, .L801B14A4
     addiu $a0, $sp, 0x10
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1790
     addiu $v0, $v1, 0x1
    j .L801B1790
     sh $v0, 0x2($s2)
.L801B14A4:
    sh $zero, 0x10($sp)
    lhu $v0, 0xE($s2)
    addiu $s1, $sp, 0x28
    sh $v0, 0x12($sp)
    lhu $v0, 0xC($s2)
    addu $a1, $s1, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    addiu $a0, $sp, 0x18
    addiu $s0, $sp, 0x48
    sh $zero, 0x18($sp)
    lhu $v0, 0xE($s2)
    addu $a1, $s0, $zero
    sh $zero, 0x1C($sp)
    jal RotMatrix
     sh $v0, 0x1A($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x20
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    lhu $v0, 0x10($s2)
    addiu $a2, $sp, 0x3C
    subu $v0, $zero, $v0
    jal ApplyMatrix
     sh $v0, 0x24($sp)
    lh $v0, 0x4($s2)
    lw $v1, 0x3C($sp)
    addu $s4, $zero, $zero
    addu $v0, $v0, $v1
    sw $v0, 0x3C($sp)
    lh $v0, 0x6($s2)
    lw $v1, 0x40($sp)
    addu $s3, $s1, $zero
    addu $v0, $v0, $v1
    sw $v0, 0x40($sp)
    lh $v0, 0x8($s2)
    lw $v1, 0x44($sp)
    addu $a0, $s3, $zero
    addu $v0, $v0, $v1
    sw $v0, 0x44($sp)
    lh $v0, 0x14($s2)
    addiu $a1, $sp, 0x68
    sw $v0, 0x70($sp)
    sw $v0, 0x6C($sp)
    jal ScaleMatrix
     sw $v0, 0x68($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s3, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $s5, %hi(D_1F80000A)
    lui $a3, %hi(joker2_packet_pointer)
    lw $a3, %lo(joker2_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(joker2_ring_model)
    addiu $v0, $v0, %lo(joker2_ring_model)
    sw $v0, %lo(D_1F800000)($s5)
    ori $v0, $zero, 0xA0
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
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(joker2_packet_pointer)
    sw $v0, %lo(joker2_packet_pointer)($at)
    ori $v0, $zero, 0xA8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    sll $s1, $s4, 1
.L801B15F4:
    lh $v0, 0x2($s2)
    lui $at, %hi(joker2_ring_copy_angles)
    addiu $at, $at, %lo(joker2_ring_copy_angles)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    addiu $v0, $v0, -0xF
    sll $v0, $v0, 8
    addu $v1, $v1, $v0
    addiu $v0, $v1, -0x800
    sltiu $v0, $v0, 0x800
    beq $v0, $zero, .L801B16D4
     addiu $a0, $sp, 0x10
    addu $a1, $s3, $zero
    jal RotMatrix
     sh $v1, 0x14($sp)
    lh $v1, 0x16($s2)
    lw $v0, 0x68($sp)
    lh $a0, 0x18($s2)
    addu $v1, $v1, $v0
    slt $v0, $a0, $v1
    beq $v0, $zero, .L801B1650
     addiu $a1, $sp, 0x68
    addu $v1, $a0, $zero
.L801B1650:
    addu $a0, $s3, $zero
    sw $v1, 0x70($sp)
    sw $v1, 0x6C($sp)
    jal ScaleMatrix
     sw $v1, 0x68($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s3, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s5, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(joker2_packet_pointer)
    lw $a3, %lo(joker2_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $at, %hi(joker2_ring_copy_fades)
    addiu $at, $at, %lo(joker2_ring_copy_fades)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sh $v0, %lo(D_1F80000A)($s5)
    lui $at, %hi(joker2_packet_pointer)
    sw $v0, %lo(joker2_packet_pointer)($at)
.L801B16D4:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x4
    bne $v0, $zero, .L801B15F4
     sll $s1, $s4, 1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x23
    bne $v0, $zero, .L801B16FC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B16FC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1790
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x17
    beq $v0, $zero, .L801B1740
     nop
    lhu $v0, 0xC($s2)
    lhu $v1, 0x14($s2)
    lhu $a0, 0x16($s2)
    addiu $v0, $v0, 0x100
    subu $v1, $v1, $a0
    sh $v0, 0xC($s2)
    sh $v1, 0x14($s2)
.L801B1740:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x19
    bne $v0, $zero, .L801B1780
     nop
    lhu $v0, 0xC($s2)
    lhu $a0, 0x1A($s2)
    lhu $v1, 0x10($s2)
    lhu $a1, 0x12($s2)
    addiu $v0, $v0, 0x80
    sh $v0, 0xC($s2)
    lhu $v0, 0x14($s2)
    subu $v1, $v1, $a1
    sh $v1, 0x10($s2)
    subu $v0, $v0, $a0
    sh $v0, 0x14($s2)
.L801B1780:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B1790:
    lw $ra, 0x98($sp)
    lw $s5, 0x94($sp)
    lw $s4, 0x90($sp)
    lw $s3, 0x8C($sp)
    lw $s2, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop

# @routine m_joker2 801B17B8 PlaceJoker2Models
# WHAT IT DOES: Starts the five models at the target.
# HOW: The core stands 256 outside the target's body, but at most 1900 from its middle. The sizes follow that distance, which counts as at most
#      1266 for them. The rims lie a fifth of it before and behind the core, the rings about a quarter. The rims grow, the rings start twice as
#      large as they end.
# Entry: the target's number. Exit: nothing.
.section .text.PlaceJoker2Models, "ax", @progbits
.globl PlaceJoker2Models
PlaceJoker2Models:
    addiu $sp, $sp, -0x58
    sw $s2, 0x38($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(DrawJoker2Core)
    addiu $a0, $a0, %lo(DrawJoker2Core)
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s1, 0x34($sp)
    jal StartEffectTask
     sw $s0, 0x30($sp)
    addu $a0, $s2, $zero
    sll $v0, $v0, 5
    lui $t0, %hi(effect_tasks)
    addiu $t0, $t0, %lo(effect_tasks)
    addu $s1, $v0, $t0
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    sh $zero, 0xC($s1)
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xE($s1)
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addiu $s0, $v0, 0x100
    slti $v0, $s0, 0x76D
    bne $v0, $zero, .L801B1884
     slti $v0, $s0, 0x4F3
    ori $s0, $zero, 0x76C
    slti $v0, $s0, 0x4F3
.L801B1884:
    bne $v0, $zero, .L801B1890
     sh $s0, 0x10($s1)
    ori $s0, $zero, 0x4F2
.L801B1890:
    lui $t0, 0x1062
    ori $t0, $t0, 0x4DD3
    sll $s4, $s0, 12
    mult $s4, $t0
    sra $fp, $s4, 31
    sw $t0, 0x10($sp)
    sh $zero, 0x14($s1)
    mfhi $v0
    sra $v0, $v0, 6
    subu $v0, $v0, $fp
    sll $v1, $v0, 16
    sra $s5, $v1, 16
    addu $a1, $s5, $zero
    addu $s7, $v0, $zero
    sh $s7, 0x1A($s1)
    bgez $s5, .L801B18D8
     sh $s7, 0x16($s1)
    addiu $a1, $s5, 0x3
.L801B18D8:
    lui $s3, 0x6666
    lhu $v1, 0x1A($s1)
    ori $s3, $s3, 0x6667
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $s3
    lui $a0, %hi(DrawJoker2Rim)
    addiu $a0, $a0, %lo(DrawJoker2Rim)
    sh $s2, 0x1C($s1)
    sra $v0, $a1, 2
    sra $v1, $v1, 31
    sh $v0, 0x16($s1)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x1A($s1)
    mult $s0, $s3
    sll $v0, $v0, 5
    lui $t0, %hi(effect_tasks)
    addiu $t0, $t0, %lo(effect_tasks)
    addu $a3, $v0, $t0
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a3)
    swr $v0, 0x4($a3)
    swl $v1, 0xB($a3)
    swr $v1, 0x8($a3)
    sra $v1, $s0, 31
    sh $zero, 0xC($a3)
    lhu $a1, 0xE($s1)
    mfhi $v0
    sra $v0, $v0, 1
    subu $s6, $v0, $v1
    sh $s6, 0x12($a3)
    lhu $a0, 0x12($a3)
    nop
    sll $a0, $a0, 16
    sra $v0, $a0, 16
    mult $v0, $s3
    mfhi $v1
    lui $v0, 0xEA0E
    ori $v0, $v0, 0xA0EB
    mult $s4, $v0
    sh $a1, 0xE($a3)
    sra $a0, $a0, 31
    sra $v1, $v1, 2
    lhu $v0, 0x10($s1)
    subu $v1, $v1, $a0
    sh $zero, 0x14($a3)
    sh $v1, 0x12($a3)
    addu $v0, $v0, $s6
    sh $v0, 0x10($a3)
    mfhi $v0
    addu $v0, $v0, $s4
    sra $v0, $v0, 10
    subu $v0, $v0, $fp
    sll $v1, $v0, 16
    sra $s4, $v1, 16
    addu $a1, $s4, $zero
    addu $s2, $v0, $zero
    sh $s2, 0x1A($a3)
    sh $s2, 0x16($a3)
    bgez $s4, .L801B19E8
     sh $s6, 0x18($sp)
    addiu $a1, $s4, 0x7
.L801B19E8:
    lhu $v1, 0x1A($a3)
    nop
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $s3
    lui $a0, %hi(DrawJoker2Ring)
    addiu $a0, $a0, %lo(DrawJoker2Ring)
    sra $a1, $a1, 3
    sw $a1, 0x20($sp)
    lhu $t0, 0x20($sp)
    sra $v1, $v1, 31
    sh $t0, 0x16($a3)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x1A($a3)
    sll $v1, $s0, 5
    addu $v1, $v1, $s0
    lw $t0, 0x10($sp)
    sll $v1, $v1, 3
    mult $v1, $t0
    sll $v0, $v0, 5
    lui $t0, %hi(effect_tasks)
    addiu $t0, $t0, %lo(effect_tasks)
    addu $a3, $v0, $t0
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $a0, 0xB($s1)
    lwr $a0, 0x8($s1)
    swl $v0, 0x7($a3)
    swr $v0, 0x4($a3)
    swl $a0, 0xB($a3)
    swr $a0, 0x8($a3)
    ori $t0, $zero, 0x800
    sra $v1, $v1, 31
    sh $t0, 0xC($a3)
    lhu $a0, 0xE($s1)
    mfhi $v0
    sra $v0, $v0, 6
    subu $s0, $v0, $v1
    sh $s0, 0x12($a3)
    lhu $v1, 0x12($a3)
    nop
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $s3
    addu $a1, $s5, $zero
    sh $a0, 0xE($a3)
    lhu $v0, 0x10($s1)
    sra $v1, $v1, 31
    sh $s7, 0x1A($a3)
    sh $s7, 0x14($a3)
    addu $v0, $v0, $s0
    sh $v0, 0x10($a3)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x12($a3)
    bgez $s5, .L801B1AE0
     sh $s0, 0x28($sp)
    addiu $a1, $s5, 0x7
.L801B1AE0:
    lhu $v1, 0x1A($a3)
    nop
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $s3
    lui $a0, %hi(DrawJoker2Rim)
    addiu $a0, $a0, %lo(DrawJoker2Rim)
    sra $fp, $a1, 3
    sh $fp, 0x16($a3)
    lhu $v0, 0x14($a3)
    sra $v1, $v1, 31
    sll $v0, $v0, 1
    sh $v0, 0x14($a3)
    sh $v0, 0x18($a3)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x1A($a3)
    sll $v0, $v0, 5
    lui $t0, %hi(effect_tasks)
    addiu $t0, $t0, %lo(effect_tasks)
    addu $a3, $v0, $t0
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a3)
    swr $v0, 0x4($a3)
    swl $v1, 0xB($a3)
    swr $v1, 0x8($a3)
    sh $zero, 0xC($a3)
    lhu $t0, 0x18($sp)
    lhu $a0, 0xE($s1)
    sh $t0, 0x12($a3)
    lhu $v1, 0x12($a3)
    nop
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $s3
    sh $a0, 0xE($a3)
    lhu $v0, 0x10($s1)
    sra $v1, $v1, 31
    sh $zero, 0x14($a3)
    sh $s2, 0x1A($a3)
    sh $s2, 0x16($a3)
    subu $v0, $v0, $s6
    sh $v0, 0x10($a3)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x12($a3)
    lhu $v1, 0x1A($a3)
    nop
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $s3
    lui $a0, %hi(DrawJoker2Ring)
    addiu $a0, $a0, %lo(DrawJoker2Ring)
    lhu $t0, 0x20($sp)
    sra $v1, $v1, 31
    sh $t0, 0x16($a3)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x1A($a3)
    sll $v0, $v0, 5
    lui $t0, %hi(effect_tasks)
    addiu $t0, $t0, %lo(effect_tasks)
    addu $a3, $v0, $t0
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a3)
    swr $v0, 0x4($a3)
    swl $v1, 0xB($a3)
    swr $v1, 0x8($a3)
    ori $t0, $zero, 0x800
    sh $t0, 0xC($a3)
    lhu $t0, 0x28($sp)
    lhu $a0, 0xE($s1)
    sh $t0, 0x12($a3)
    lhu $v1, 0x12($a3)
    nop
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $s3
    sh $a0, 0xE($a3)
    lhu $v0, 0x10($s1)
    sra $v1, $v1, 31
    sh $s7, 0x1A($a3)
    sh $s7, 0x14($a3)
    subu $v0, $v0, $s0
    sh $v0, 0x10($a3)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x12($a3)
    lhu $v1, 0x1A($a3)
    nop
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $s3
    sh $fp, 0x16($a3)
    lhu $v0, 0x14($a3)
    sra $v1, $v1, 31
    sll $v0, $v0, 1
    sh $v0, 0x14($a3)
    sh $v0, 0x18($a3)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x1A($a3)
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_joker2 801B1CE0 StartJoker2Models
# WHAT IT DOES: Starts the models and their sound.
# HOW: The sound comes from the side where the targets stand.
# Entry: the target's number. Exit: nothing.
.section .text.StartJoker2Models, "ax", @progbits
.globl StartJoker2Models
StartJoker2Models:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal PlaceJoker2Models
     nop
    lui $a0, %hi(joker2_targets)
    lw $a0, %lo(joker2_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x57
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
