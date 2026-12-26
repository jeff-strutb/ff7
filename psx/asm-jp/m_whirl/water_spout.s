# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_whirl 801B0098 RunWaterSpoutDrop
# WHAT IT DOES: Moves one drop around the target and draws it with its tail.
# HOW: Three steps are made each frame. In each step the angle grows faster the closer the drop is to the middle, it rises faster the closer it is,
#      and it comes 100 units closer less a sixteenth of its height; high up it goes slowly outward again. It never comes closer than 400 units. The
#      last eight points are kept in a ring. Up to four of them are drawn as squares that face the camera, the later ones brighter, all dimmed by the
#      brightness of the attack. The drop is freed after 50 frames.
# Entry: the drop. Exit: the packet pointer moves on. Uses the fast RAM.
.section .text.RunWaterSpoutDrop, "ax", @progbits
.globl RunWaterSpoutDrop
RunWaterSpoutDrop:
    addiu $sp, $sp, -0x30
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s3, 0x1C($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x8
    sw $s4, 0x20($sp)
    lui $s4, 0x1F80
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    ori $s4, $s4, 0x10
    sw $s2, 0x18($sp)
    lui $s2, %hi(D_1F800004)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    bne $v0, $zero, .L801B0264
     sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    lui $s5, %hi(water_spout_centre)
    addiu $s5, $s5, %lo(water_spout_centre)
    lui $a1, 0x2
.L801B00EC:
    lh $v0, 0x4($s0)
    ori $a1, $a1, 0x5000
    div $zero, $a1, $v0
    bne $v0, $zero, .L801B0104
     nop
    break 7
.L801B0104:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B011C
     lui $at, 0x8000
    bne $a1, $at, .L801B011C
     nop
    break 6
.L801B011C:
    mflo $a1
    lh $v0, 0x4($s0)
    ori $a0, $zero, 0x3A98
    addiu $v0, $v0, -0x12C
    div $zero, $a0, $v0
    bne $v0, $zero, .L801B013C
     nop
    break 7
.L801B013C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0154
     lui $at, 0x8000
    bne $a0, $at, .L801B0154
     nop
    break 6
.L801B0154:
    mflo $a0
    lhu $v0, 0x8($s0)
    lhu $v1, 0x6($s0)
    addu $v0, $v0, $a1
    sh $v0, 0x8($s0)
    subu $v1, $v1, $a0
    sll $a0, $v1, 16
    sra $v0, $a0, 19
    slti $v0, $v0, -0x6D
    sh $v1, 0x6($s0)
    lh $v1, 0x4($s0)
    bne $v0, $zero, .L801B0194
     sra $v0, $a0, 20
    addiu $v1, $v1, -0x64
    j .L801B0198
     subu $v0, $v1, $v0
.L801B0194:
    addiu $v0, $v1, 0xA
.L801B0198:
    sh $v0, 0x4($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x190
    beq $v0, $zero, .L801B01B8
     addu $a0, $s3, $zero
    ori $v0, $zero, 0x190
    sh $v0, 0x4($s0)
.L801B01B8:
    lhu $v0, 0x4($s0)
    nop
    sh $v0, %lo(D_1F800000)($s2)
    lhu $v0, 0x6($s0)
    sh $zero, %lo(D_1F800004)($s2)
    sh $zero, 0x0($s3)
    sh $zero, 0x4($s3)
    sh $v0, %lo(D_1F800002)($s2)
    lhu $v0, 0x8($s0)
    addu $a1, $s4, $zero
    jal RotMatrixYXZ
     sh $v0, 0x2($s3)
    addu $a0, $s4, $zero
    addu $a1, $s2, $zero
    jal ApplyMatrixSV
     addu $a2, $s2, $zero
    lh $v0, 0xA($s0)
    lhu $v1, %lo(D_1F800000)($s2)
    lhu $a0, 0x0($s5)
    sll $v0, $v0, 3
    addu $v0, $s0, $v0
    addu $v1, $v1, $a0
    sh $v1, 0xC($v0)
    lh $v0, 0xA($s0)
    lhu $v1, %lo(D_1F800002)($s2)
    sll $v0, $v0, 3
    addu $v0, $s0, $v0
    sh $v1, 0xE($v0)
    lh $v0, 0xA($s0)
    lhu $v1, %lo(D_1F800004)($s2)
    lhu $a0, 0x4($s5)
    sll $v0, $v0, 3
    addu $v0, $s0, $v0
    addu $v1, $v1, $a0
    sh $v1, 0x10($v0)
    lhu $v0, 0xA($s0)
    addiu $s1, $s1, 0x1
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x7
    sh $v0, 0xA($s0)
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801B00EC
     lui $a1, 0x2
.L801B0264:
    lh $s4, 0x2($s0)
    nop
    slti $v0, $s4, 0x6
    bne $v0, $zero, .L801B027C
     ori $s1, $zero, 0x1
    ori $s4, $zero, 0x5
.L801B027C:
    lh $v0, 0xA($s0)
    nop
    subu $v0, $v0, $s4
    andi $s3, $v0, 0x7
    slt $v0, $s1, $s4
    beq $v0, $zero, .L801B0334
     nop
    lui $s2, %hi(D_801C2EE4)
    addiu $s2, $s2, %lo(D_801C2EE4)
.L801B02A0:
    sll $a0, $s3, 3
    addiu $a0, $a0, 0xC
    addu $a0, $s0, $a0
    ori $a1, $zero, 0x1000
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $s1, 7
    mult $v1, $v0
    sra $v1, $v1, 31
    lui $a0, %hi(water_spout_brightness)
    lw $a0, %lo(water_spout_brightness)($a0)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    mult $v0, $a0
    ori $a2, $zero, 0xC
    addiu $s1, $s1, 0x1
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(water_spout_packet_pointer)
    lw $a3, %lo(water_spout_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    addiu $a0, $s2, -0x8
    mflo $v0
    srl $v0, $v0, 12
    sb $v0, 0x2($s2)
    sb $v0, 0x1($s2)
    jal DrawEffectSprite
     sb $v0, 0x0($s2)
    addiu $v1, $s3, 0x1
    lui $at, %hi(water_spout_packet_pointer)
    sw $v0, %lo(water_spout_packet_pointer)($at)
    slt $v0, $s1, $s4
    bne $v0, $zero, .L801B02A0
     andi $s3, $v1, 0x7
.L801B0334:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0370
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x33
    bne $v0, $zero, .L801B0370
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0370:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_whirl 801B0398 RunWaterSpoutStreak
# WHAT IT DOES: Moves one streak around the target and draws it as a band.
# HOW: It moves in the same way as a drop. Up to seven faces join its last points, each 50 units high. The band is black at its end, gets lighter
#      along its length and is black again at its head. The streak is freed after 50 frames.
# Entry: the streak. Exit: the packet pointer moves on. Uses the fast RAM.
.section .text.RunWaterSpoutStreak, "ax", @progbits
.globl RunWaterSpoutStreak
RunWaterSpoutStreak:
    addiu $sp, $sp, -0x60
    sw $s1, 0x3C($sp)
    addu $s1, $a0, $zero
    sw $s4, 0x48($sp)
    lui $s4, 0x3A00
    sw $s3, 0x44($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x8
    lui $t0, 0x1F80
    ori $t0, $t0, 0x10
    sw $fp, 0x58($sp)
    lui $fp, 0x1F80
    ori $fp, $fp, 0x18
    sw $s7, 0x54($sp)
    lui $s7, 0x1F80
    ori $s7, $s7, 0x20
    sw $s6, 0x50($sp)
    lui $s6, 0x1F80
    ori $s6, $s6, 0x28
    sw $s5, 0x4C($sp)
    lui $s5, 0x1F80
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    ori $s5, $s5, 0x30
    sw $s0, 0x38($sp)
    lui $s0, %hi(D_1F800004)
    sw $ra, 0x5C($sp)
    sw $s2, 0x40($sp)
    bne $v0, $zero, .L801B0598
     sw $t0, 0x30($sp)
    addu $s2, $zero, $zero
    lui $a1, 0x2
.L801B0418:
    lh $v0, 0x4($s1)
    ori $a1, $a1, 0x5000
    div $zero, $a1, $v0
    bne $v0, $zero, .L801B0430
     nop
    break 7
.L801B0430:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0448
     lui $at, 0x8000
    bne $a1, $at, .L801B0448
     nop
    break 6
.L801B0448:
    mflo $a1
    lh $v0, 0x4($s1)
    ori $a0, $zero, 0x3A98
    addiu $v0, $v0, -0x12C
    div $zero, $a0, $v0
    bne $v0, $zero, .L801B0468
     nop
    break 7
.L801B0468:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0480
     lui $at, 0x8000
    bne $a0, $at, .L801B0480
     nop
    break 6
.L801B0480:
    mflo $a0
    lhu $v0, 0x8($s1)
    lhu $v1, 0x6($s1)
    addu $v0, $v0, $a1
    sh $v0, 0x8($s1)
    subu $v1, $v1, $a0
    sll $a0, $v1, 16
    sra $v0, $a0, 19
    slti $v0, $v0, -0x6D
    sh $v1, 0x6($s1)
    lh $v1, 0x4($s1)
    bne $v0, $zero, .L801B04C0
     sra $v0, $a0, 20
    addiu $v1, $v1, -0x64
    j .L801B04C4
     subu $v0, $v1, $v0
.L801B04C0:
    addiu $v0, $v1, 0xA
.L801B04C4:
    sh $v0, 0x4($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x190
    beq $v0, $zero, .L801B04E4
     addu $a0, $s3, $zero
    ori $v0, $zero, 0x190
    sh $v0, 0x4($s1)
.L801B04E4:
    lhu $v0, 0x4($s1)
    nop
    sh $v0, %lo(D_1F800000)($s0)
    lhu $v0, 0x6($s1)
    sh $zero, %lo(D_1F800004)($s0)
    sh $zero, 0x0($s3)
    sh $zero, 0x4($s3)
    sh $v0, %lo(D_1F800002)($s0)
    lhu $v0, 0x8($s1)
    addu $a1, $s5, $zero
    jal RotMatrixYXZ
     sh $v0, 0x2($s3)
    addu $a0, $s5, $zero
    addu $a1, $s0, $zero
    jal ApplyMatrixSV
     addu $a2, $s0, $zero
    lh $v0, 0xA($s1)
    lhu $v1, %lo(D_1F800000)($s0)
    lui $a0, %hi(water_spout_centre)
    lhu $a0, %lo(water_spout_centre)($a0)
    sll $v0, $v0, 3
    addu $v0, $s1, $v0
    addu $v1, $v1, $a0
    sh $v1, 0xC($v0)
    lh $v0, 0xA($s1)
    lhu $v1, %lo(D_1F800002)($s0)
    sll $v0, $v0, 3
    addu $v0, $s1, $v0
    sh $v1, 0xE($v0)
    lh $v0, 0xA($s1)
    lhu $v1, %lo(D_1F800004)($s0)
    lui $a0, %hi(D_801C2F18)
    lhu $a0, %lo(D_801C2F18)($a0)
    sll $v0, $v0, 3
    addu $v0, $s1, $v0
    addu $v1, $v1, $a0
    sh $v1, 0x10($v0)
    lhu $v0, 0xA($s1)
    addiu $s2, $s2, 0x1
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x7
    sh $v0, 0xA($s1)
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801B0418
     lui $a1, 0x2
.L801B0598:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $s3, 0x2($s1)
    nop
    slti $v0, $s3, 0x9
    bne $v0, $zero, .L801B05C8
     ori $s2, $zero, 0x1
    ori $s3, $zero, 0x8
.L801B05C8:
    lh $v0, 0xA($s1)
    nop
    subu $v0, $v0, $s3
    andi $a0, $v0, 0x7
    slt $v0, $s2, $s3
    beq $v0, $zero, .L801B075C
     nop
.L801B05E4:
    sll $v1, $a0, 3
    addu $v1, $s1, $v1
    lhu $v0, 0xC($v1)
    nop
    sh $v0, 0x0($fp)
    lw $t0, 0x30($sp)
    nop
    sh $v0, 0x0($t0)
    lhu $v0, 0xE($v1)
    nop
    addiu $v0, $v0, -0x19
    sh $v0, 0x2($t0)
    lhu $v0, 0xE($v1)
    nop
    addiu $v0, $v0, 0x19
    sh $v0, 0x2($fp)
    lhu $v0, 0x10($v1)
    addu $a1, $fp, $zero
    sh $v0, 0x4($fp)
    sh $v0, 0x4($t0)
    addiu $v0, $a0, 0x1
    andi $s5, $v0, 0x7
    sll $v1, $s5, 3
    addu $v1, $s1, $v1
    lhu $v0, 0xC($v1)
    lw $a0, 0x30($sp)
    addu $a2, $s7, $zero
    sh $v0, 0x0($s6)
    sh $v0, 0x0($s7)
    lhu $v0, 0xE($v1)
    addu $a3, $s6, $zero
    addiu $v0, $v0, -0x19
    sh $v0, 0x2($s7)
    lhu $v0, 0xE($v1)
    lui $s0, %hi(water_spout_packet_pointer)
    lw $s0, %lo(water_spout_packet_pointer)($s0)
    addiu $v0, $v0, 0x19
    sh $v0, 0x2($s6)
    lhu $v1, 0x10($v1)
    addiu $v0, $s0, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s0, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $sp, 0x28
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x2C
    sw $v0, 0x24($sp)
    sh $v1, 0x4($s6)
    jal RotAverage4
     sh $v1, 0x4($s7)
    addu $a2, $v0, $zero
    lw $v0, 0x2C($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B074C
     lui $v0, 0x800
    sw $v0, 0x0($s0)
    addiu $v0, $s3, -0x1
    sw $s4, 0xC($s0)
    bne $s2, $v0, .L801B06F0
     sw $s4, 0x4($s0)
    j .L801B0718
     lui $s4, 0x3A00
.L801B06F0:
    lui $v0, %hi(water_spout_brightness)
    lw $v0, %lo(water_spout_brightness)($v0)
    nop
    sll $v0, $v0, 4
    sra $v0, $v0, 12
    sll $v1, $v0, 16
    sll $a0, $v0, 8
    or $v1, $v1, $a0
    or $v1, $v1, $v0
    addu $s4, $s4, $v1
.L801B0718:
    addu $a1, $s0, $zero
    sra $a0, $a2, 2
    sll $a0, $a0, 2
    sw $s4, 0x1C($s0)
    sw $s4, 0x14($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0x24
    lui $at, %hi(water_spout_packet_pointer)
    sw $v0, %lo(water_spout_packet_pointer)($at)
.L801B074C:
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $s3
    bne $v0, $zero, .L801B05E4
     addu $a0, $s5, $zero
.L801B075C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0798
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x33
    bne $v0, $zero, .L801B0798
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0798:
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
