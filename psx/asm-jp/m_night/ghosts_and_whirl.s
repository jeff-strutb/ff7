# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_night 801B0F4C UpdateNightmareGhost
# WHAT IT DOES: Flies one of the four ghosts round the target and draws it with its trail.
# HOW: It waits for its delay first. Its place goes round the middle and up, faster and faster, and is kept in a ring of eight. The ghost looks
#      along the way between the last two places: it is turned flat first, then up. It comes out of black in 4 frames and goes back from frame 20
#      on. The trail is a picture for each place in the ring. It ends after 28 frames.
# Entry: nothing; the running task holds the middle, the delay in the fourth value of its place, the angle with its step in stepX and stepY, the
#        distance in stepZ, the size in valueD, the step up in stepD and the ghost's number in valueE. Exit: the packet pointer moves on.
.section .text.UpdateNightmareGhost, "ax", @progbits
.globl UpdateNightmareGhost
UpdateNightmareGhost:
    addiu $sp, $sp, -0xC8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0xC4($sp)
    sw $s6, 0xC0($sp)
    sw $s5, 0xBC($sp)
    sw $s4, 0xB8($sp)
    sw $s3, 0xB4($sp)
    sw $s2, 0xB0($sp)
    sw $s1, 0xAC($sp)
    sw $s0, 0xA8($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $a0, 0x1C($s4)
    lui $v1, %hi(nightmare_ghost_trails)
    addiu $v1, $v1, %lo(nightmare_ghost_trails)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $s6, $v0, $v1
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 5
    lui $v1, %hi(nightmare_ghost_places)
    addiu $v1, $v1, %lo(nightmare_ghost_places)
    addu $s0, $v0, $v1
    lh $v0, 0x1E($s4)
    lh $v1, 0xA($s4)
    addu $a0, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B0FF8
     addiu $s5, $sp, 0x20
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B149C
     addiu $v0, $a0, 0x1
    j .L801B149C
     sh $v0, 0x1E($s4)
.L801B0FF8:
    addiu $a0, $sp, 0x10
    sh $zero, 0x10($sp)
    lhu $v0, 0xC($s4)
    addu $a1, $s5, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s5, $zero
    addiu $a1, $sp, 0x18
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    lhu $v0, 0x10($s4)
    addu $a2, $a1, $zero
    subu $v0, $zero, $v0
    jal ApplyMatrixSV
     sh $v0, 0x1C($sp)
    lhu $v0, 0x18($sp)
    lhu $v1, 0x4($s4)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($sp)
    lhu $v0, 0x1A($sp)
    lhu $v1, 0x6($s4)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1A($sp)
    lhu $v0, 0x1C($sp)
    lhu $v1, 0x8($s4)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    addu $v0, $v0, $v1
    bne $a0, $zero, .L801B10C0
     sh $v0, 0x1C($sp)
    lw $v0, 0x0($s6)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $s0
    lwl $v1, 0x1B($sp)
    lwr $v1, 0x18($sp)
    lwl $a0, 0x1F($sp)
    lwr $a0, 0x1C($sp)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lw $a1, 0x0($s6)
    addu $a0, $s6, $zero
    sll $a1, $a1, 3
    jal AddNightmareTrailPlace
     addu $a1, $s0, $a1
.L801B10C0:
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B10FC
     addu $v1, $v0, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B149C
     addiu $v1, $v1, 0x1
    lhu $v0, 0xC($s4)
    lhu $a0, 0xE($s4)
    sh $v1, 0x2($s4)
    addu $v0, $v0, $a0
    j .L801B149C
     sh $v0, 0xC($s4)
.L801B10FC:
    addiu $s3, $sp, 0x70
    lw $s2, 0x10($s6)
    lw $s1, 0x14($s6)
    sll $s2, $s2, 3
    addu $s2, $s2, $s0
    sll $s1, $s1, 3
    addu $s1, $s1, $s0
    lh $v0, 0x0($s2)
    lh $v1, 0x0($s1)
    addu $a0, $s3, $zero
    sw $zero, 0x74($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x70($sp)
    lh $v0, 0x4($s2)
    lh $v1, 0x4($s1)
    addu $a1, $s3, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x78($sp)
    lui $a0, %hi(nightmare_ghost_front)
    addiu $a0, $a0, %lo(nightmare_ghost_front)
    addu $a1, $s3, $zero
    addiu $s0, $sp, 0x80
    jal AngleBetweenVectors
     addu $a2, $s0, $zero
    addu $a0, $v0, $zero
    addu $a1, $s5, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s0, $zero
    lh $v0, 0x0($s2)
    lh $v1, 0x0($s1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x80($sp)
    lh $v0, 0x2($s2)
    lh $v1, 0x2($s1)
    addu $a0, $s0, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x84($sp)
    lh $v0, 0x4($s2)
    lh $v1, 0x4($s1)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x88($sp)
    addu $a0, $s3, $zero
    addu $a1, $s0, $zero
    jal AngleBetweenVectors
     addu $a2, $s0, $zero
    addu $a0, $v0, $zero
    addiu $s1, $sp, 0x40
    addu $a1, $s1, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s0, $zero
    addu $a0, $s1, $zero
    jal MulMatrix2
     addu $a1, $s5, $zero
    lh $v0, 0x0($s2)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0x2($s2)
    nop
    sw $v0, 0x38($sp)
    lh $v0, 0x4($s2)
    addu $a0, $s5, $zero
    sw $v0, 0x3C($sp)
    lh $v0, 0x18($s4)
    addiu $a1, $sp, 0x60
    sw $v0, 0x68($sp)
    sw $v0, 0x64($sp)
    jal ScaleMatrix
     sw $v0, 0x60($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s5, $zero
    jal CompMatrix
     addu $a2, $s5, $zero
    jal SetRotMatrix
     addu $a0, $s5, $zero
    jal SetTransMatrix
     addu $a0, $s5, $zero
    lui $s1, %hi(D_1F800000)
    lui $v0, %hi(nightmare_ghost_model)
    addiu $v0, $v0, %lo(nightmare_ghost_model)
    sw $v0, %lo(D_1F800000)($s1)
    ori $v0, $zero, 0x88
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
    lh $v1, 0x2($s4)
    nop
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B12B8
     ori $v0, $zero, 0x1000
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    lh $v1, 0x2($s4)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    j .L801B12F4
     sll $s0, $v0, 1
.L801B12B8:
    slti $v0, $v1, 0x14
    bne $v0, $zero, .L801B12E8
     addiu $s2, $v1, -0x14
    sll $v0, $s2, 9
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    sll $v0, $s2, 3
    subu $v0, $v0, $s2
    sll $v0, $v0, 1
    ori $v1, $zero, 0x70
    j .L801B12F4
     subu $s0, $v1, $v0
.L801B12E8:
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    ori $s0, $zero, 0x70
.L801B12F4:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    ori $s1, $zero, 0x1C20
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(nightmare_packet_pointer)
    lw $a3, %lo(nightmare_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a0, %hi(D_801C3ECC)
    addiu $a0, $a0, %lo(D_801C3ECC)
    lui $at, %hi(D_801C3ECE)
    sb $s0, %lo(D_801C3ECE)($at)
    lui $at, %hi(D_801C3ECD)
    sb $s0, %lo(D_801C3ECD)($at)
    sb $s0, 0x0($a0)
    lw $s2, 0x4($s6)
    lw $v1, 0x8($s6)
    lui $at, %hi(nightmare_packet_pointer)
    sw $v0, %lo(nightmare_packet_pointer)($at)
    blez $v1, .L801B13D4
     addu $s0, $zero, $zero
    addiu $s3, $a0, 0x4
    slti $v0, $s2, 0x8
.L801B1364:
    bne $v0, $zero, .L801B1370
     sll $a1, $s1, 16
    addu $s2, $zero, $zero
.L801B1370:
    sra $a1, $a1, 16
    sra $a2, $s1, 4
    subu $a2, $zero, $a2
    sll $v0, $s0, 1
    sh $v0, 0x0($s3)
    sll $v0, $s2, 2
    addu $v0, $v0, $s6
    lw $a0, 0x18($v0)
    jal PlaceScaledBillboard
     addiu $s2, $s2, 0x1
    addiu $a0, $s3, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(nightmare_packet_pointer)
    lw $a3, %lo(nightmare_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lw $v1, 0x8($s6)
    addiu $s0, $s0, 0x1
    lui $at, %hi(nightmare_packet_pointer)
    sw $v0, %lo(nightmare_packet_pointer)($at)
    slt $v1, $s0, $v1
    bne $v1, $zero, .L801B1364
     slti $v0, $s2, 0x8
.L801B13D4:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x1C
    bne $v0, $zero, .L801B13EC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B13EC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B149C
     nop
    lhu $v0, 0xC($s4)
    lhu $a0, 0xE($s4)
    lhu $v1, 0xE($s4)
    addu $v0, $v0, $a0
    sh $v0, 0xC($s4)
    sll $v0, $v1, 16
    sra $v0, $v0, 22
    addu $v1, $v1, $v0
    lhu $v0, 0x6($s4)
    lhu $a0, 0x1A($s4)
    sh $v1, 0xE($s4)
    lh $v1, 0x2($s4)
    addu $v0, $v0, $a0
    slti $v1, $v1, 0xC
    beq $v1, $zero, .L801B145C
     sh $v0, 0x6($s4)
    lhu $v1, 0x1A($s4)
    nop
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    j .L801B148C
     sh $v1, 0x1A($s4)
.L801B145C:
    lui $a1, 0x2AAA
    lhu $a0, 0x1A($s4)
    ori $a1, $a1, 0xAAAB
    sll $v1, $a0, 16
    sra $v0, $v1, 16
    mult $v0, $a1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    sh $a0, 0x1A($s4)
.L801B148C:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B149C:
    lw $ra, 0xC4($sp)
    lw $s6, 0xC0($sp)
    lw $s5, 0xBC($sp)
    lw $s4, 0xB8($sp)
    lw $s3, 0xB4($sp)
    lw $s2, 0xB0($sp)
    lw $s1, 0xAC($sp)
    lw $s0, 0xA8($sp)
    addiu $sp, $sp, 0xC8
    jr $ra
     nop

# @routine m_night 801B14C8 UpdateNightmareStreak
# WHAT IT DOES: Draws one of the streaks that go round the target, and lets it grow.
# HOW: The first third of its time takes it from red to violet and the second one to blue; from the ninth frame on it gets dark. It turns about
#      the upright axis and grows faster and faster.
# Entry: nothing; the running task holds the place, the angle with its step in stepX and stepY, two more angles in stepZ and valueC, the size with
#        its step in valueD and stepD, and how long it lasts in valueE. Exit: the packet pointer moves on.
.section .text.UpdateNightmareStreak, "ax", @progbits
.globl UpdateNightmareStreak
UpdateNightmareStreak:
    addiu $sp, $sp, -0x78
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x68($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s2, $v1, $v0
    lhu $v0, 0xC($s2)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s2)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s2)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s2)
    addiu $a0, $sp, 0x10
    sw $v0, 0x34($sp)
    lhu $v0, 0x10($s2)
    addiu $s1, $sp, 0x38
    sh $zero, 0x12($sp)
    sh $v0, 0x10($sp)
    lhu $v0, 0x14($s2)
    addu $a1, $s1, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    addu $a0, $s1, $zero
    jal MulMatrix2
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    lh $v0, 0x18($s2)
    addiu $a1, $sp, 0x58
    sw $v0, 0x60($sp)
    sw $v0, 0x5C($sp)
    jal ScaleMatrix
     sw $v0, 0x58($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x5555
    lui $a3, %hi(D_1F800000)
    lui $v0, %hi(nightmare_streak_model)
    addiu $v0, $v0, %lo(nightmare_streak_model)
    sw $v0, %lo(D_1F800000)($a3)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(nightmare_packet_pointer)
    lw $v1, %lo(nightmare_packet_pointer)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    lhu $v1, 0x1C($s2)
    ori $a0, $a0, 0x5556
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    lh $v1, 0x2($s2)
    sra $a2, $v0, 16
    slt $v0, $v1, $a2
    beq $v0, $zero, .L801B1698
     ori $a1, $zero, 0x80
    ori $v1, $zero, 0x1000
    div $zero, $v1, $a2
    bne $a2, $zero, .L801B1634
     nop
    break 7
.L801B1634:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B164C
     lui $at, 0x8000
    bne $v1, $at, .L801B164C
     nop
    break 6
.L801B164C:
    mflo $v1
    ori $a0, $zero, 0x8
    ori $v0, $zero, 0x10
    lui $at, %hi(D_1F8000DE)
    sb $v0, %lo(D_1F8000DE)($at)
    ori $v0, $zero, 0x60
    lui $at, %hi(D_1F8000DC)
    sb $a1, %lo(D_1F8000DC)($at)
    lui $at, %hi(D_1F8000DD)
    sb $a0, %lo(D_1F8000DD)($at)
    lui $at, %hi(D_1F8000E0)
    sb $v0, %lo(D_1F8000E0)($at)
    lui $at, %hi(D_1F8000E1)
    sb $a0, %lo(D_1F8000E1)($at)
    lui $at, %hi(D_1F8000E2)
    sb $a1, %lo(D_1F8000E2)($at)
    lh $v0, 0x2($s2)
    j .L801B1724
     mult $v1, $v0
.L801B1698:
    sll $v0, $a2, 1
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801B1730
     ori $a1, $zero, 0x8
    ori $v1, $zero, 0x1000
    div $zero, $v1, $a2
    bne $a2, $zero, .L801B16BC
     nop
    break 7
.L801B16BC:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B16D4
     lui $at, 0x8000
    bne $v1, $at, .L801B16D4
     nop
    break 6
.L801B16D4:
    mflo $v1
    ori $v0, $zero, 0x60
    ori $a0, $zero, 0x80
    lui $at, %hi(D_1F8000DC)
    sb $v0, %lo(D_1F8000DC)($at)
    ori $v0, $zero, 0x10
    lui $at, %hi(D_1F8000DD)
    sb $a1, %lo(D_1F8000DD)($at)
    lui $at, %hi(D_1F8000DE)
    sb $a0, %lo(D_1F8000DE)($at)
    lui $at, %hi(D_1F8000E0)
    sb $v0, %lo(D_1F8000E0)($at)
    lui $at, %hi(D_1F8000E1)
    sb $a1, %lo(D_1F8000E1)($at)
    lui $at, %hi(D_1F8000E2)
    sb $a0, %lo(D_1F8000E2)($at)
    lh $v0, 0x2($s2)
    nop
    subu $v0, $v0, $a2
    mult $v1, $v0
.L801B1724:
    mflo $a1
    j .L801B17C8
     nop
.L801B1730:
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L801B177C
     ori $a0, $zero, 0x10
    ori $v1, $zero, 0x8
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F8000DC)
    sb $a0, %lo(D_1F8000DC)($at)
    lui $at, %hi(D_1F8000DD)
    sb $v1, %lo(D_1F8000DD)($at)
    lui $at, %hi(D_1F8000DE)
    sb $v0, %lo(D_1F8000DE)($at)
    lui $at, %hi(D_1F8000E0)
    sb $a0, %lo(D_1F8000E0)($at)
    lui $at, %hi(D_1F8000E1)
    sb $v1, %lo(D_1F8000E1)($at)
    lui $at, %hi(D_1F8000E2)
    sb $v0, %lo(D_1F8000E2)($at)
    j .L801B17C8
     addu $a1, $zero, $zero
.L801B177C:
    ori $v0, $zero, 0x10
    lui $at, %hi(D_1F8000DC)
    sb $v0, %lo(D_1F8000DC)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F8000DD)
    sb $v0, %lo(D_1F8000DD)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F8000DE)
    sb $v0, %lo(D_1F8000DE)($at)
    lui $at, %hi(D_1F8000E0)
    sb $zero, %lo(D_1F8000E0)($at)
    lui $at, %hi(D_1F8000E1)
    sb $zero, %lo(D_1F8000E1)($at)
    lui $at, %hi(D_1F8000E2)
    sb $zero, %lo(D_1F8000E2)($at)
    lh $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x9
    sll $a1, $v0, 9
.L801B17C8:
    jal DrawNightmareStreak
     addu $a0, $a3, $zero
    lh $v1, 0x2($s2)
    lh $a0, 0x1C($s2)
    lui $at, %hi(nightmare_packet_pointer)
    sw $v0, %lo(nightmare_packet_pointer)($at)
    slt $v1, $v1, $a0
    bne $v1, $zero, .L801B17F0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B17F0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1844
     nop
    lhu $v0, 0xC($s2)
    lhu $a1, 0x2($s2)
    lhu $v1, 0xE($s2)
    lhu $a0, 0x1A($s2)
    addu $v0, $v0, $v1
    sh $v0, 0xC($s2)
    lhu $v0, 0x18($s2)
    lhu $v1, 0x1A($s2)
    addiu $a1, $a1, 0x1
    sh $a1, 0x2($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x18($s2)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sh $v1, 0x1A($s2)
.L801B1844:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_night 801B1860 UpdateNightmareSpark
# WHAT IT DOES: Draws one of the sparks about the target.
# HOW: An animated picture that faces the camera. It ends after 8 frames.
# Entry: nothing; the running task holds the place, the size in valueD and the palette in stepD. Exit: the packet pointer moves on.
.section .text.UpdateNightmareSpark, "ax", @progbits
.globl UpdateNightmareSpark
UpdateNightmareSpark:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    lui $s0, %hi(D_801C3EDC)
    addiu $s0, $s0, %lo(D_801C3EDC)
    ori $v0, $v0, 0x8000
    sh $v0, 0x0($s0)
    lhu $v0, 0x1A($s1)
    nop
    lui $at, %hi(D_801C3EDE)
    sh $v0, %lo(D_801C3EDE)($at)
    lhu $a2, 0x18($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 20
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(nightmare_packet_pointer)
    lw $a3, %lo(nightmare_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(nightmare_packet_pointer)
    sw $v0, %lo(nightmare_packet_pointer)($at)
    slti $v1, $v1, 0x8
    bne $v1, $zero, .L801B1904
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1904:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1928
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1928:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_night 801B1940 UpdateNightmareWhirl
# WHAT IT DOES: Draws the whirl round the target.
# HOW: It turns, slower and slower, gets wider all the time and higher for 22 frames. It gets darker from frame 24 on and ends after 36. A sound
#      plays with its first frame.
# Entry: nothing; the running task holds the place, the angle with its step in stepX and stepY, the width with its step in stepZ and valueB, the
#        height with its step in valueC and stepC. Exit: the packet pointer moves on.
.section .text.UpdateNightmareWhirl, "ax", @progbits
.globl UpdateNightmareWhirl
UpdateNightmareWhirl:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0x10($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x40($sp)
    sw $v0, 0x38($sp)
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x38
    jal ScaleMatrix
     sw $v0, 0x3C($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(nightmare_whirl_model)
    addiu $v0, $v0, %lo(nightmare_whirl_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x28
    ori $a0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x18
    bne $v0, $zero, .L801B1A64
     ori $a2, $zero, 0xC
    addiu $v1, $v1, -0x18
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $v0, $a0, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B1A64:
    lui $a0, 0x1F80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(nightmare_packet_pointer)
    lw $a3, %lo(nightmare_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(nightmare_packet_pointer)
    sw $v0, %lo(nightmare_packet_pointer)($at)
    slti $v1, $v1, 0x24
    bne $v1, $zero, .L801B1A9C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1A9C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1B3C
     nop
    lhu $v0, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $v1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 22
    subu $v1, $v1, $v0
    lhu $v0, 0x10($s1)
    lhu $a0, 0x12($s1)
    sh $v1, 0xE($s1)
    lh $v1, 0x2($s1)
    addu $v0, $v0, $a0
    slti $v1, $v1, 0x16
    beq $v1, $zero, .L801B1B04
     sh $v0, 0x10($s1)
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
.L801B1B04:
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B1B2C
     nop
    jal GetSoundPan
     addiu $a0, $s1, 0x4
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x21B
.L801B1B2C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1B3C:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
