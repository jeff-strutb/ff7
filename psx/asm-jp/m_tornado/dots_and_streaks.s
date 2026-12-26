# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tornado 801B0020 NewTornadoDot
# WHAT IT DOES: Finds a free entry for a new dot.
# HOW: Takes the first one that is free and sets its state, its age and the place in its trail to 0.
# Entry: nothing. Exit: the entry, or 0 when all 100 are in use.
.section .text.NewTornadoDot, "ax", @progbits
.globl NewTornadoDot
NewTornadoDot:
    addu $a2, $zero, $zero
    addiu $a3, $zero, -0x1
    lui $a1, %hi(tornado_dots)
    addiu $a1, $a1, %lo(tornado_dots)
    addu $v1, $a1, $zero
    addu $a0, $zero, $zero
.L801B0038:
    lh $v0, 0x0($v1)
    nop
    bne $v0, $a3, .L801B0074
     addu $v0, $a1, $zero
    sh $zero, 0x0($v1)
    lui $at, %hi(D_801C2F36)
    addiu $at, $at, %lo(D_801C2F36)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_801C2F3E)
    addiu $at, $at, %lo(D_801C2F3E)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    j .L801B0090
     nop
.L801B0074:
    addiu $a1, $a1, 0x4C
    addiu $v1, $v1, 0x4C
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x64
    bne $v0, $zero, .L801B0038
     addiu $a0, $a0, 0x4C
    addu $v0, $zero, $zero
.L801B0090:
    jr $ra
     nop

# @routine m_tornado 801B0098 DrawTornadoDot
# WHAT IT DOES: Moves one dot round the tornado and draws it with its trail.
# HOW: Three steps are made in each frame. The nearer the dot is to the middle, the faster it turns and rises. It comes nearer by 100 less a
#      sixteenth of its height, and high up it goes slowly outwards again; it never comes nearer than 400. Its last eight places are kept in
#      a ring. Up to four of them are drawn as sprites that face the camera, the later ones brighter, all by the brightness of the spell. One that
#      lies behind the camera or beyond 30000 is left out. The entry is free again after 51 frames.
# Entry: the dot. Exit: the packet pointer moves on.
.section .text.DrawTornadoDot, "ax", @progbits
.globl DrawTornadoDot
DrawTornadoDot:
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
    lui $s5, %hi(tornado_centre)
    addiu $s5, $s5, %lo(tornado_centre)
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
    beq $v0, $zero, .L801B0348
     sll $a0, $s3, 3
    lui $s2, %hi(D_801C2EF8)
    addiu $s2, $s2, %lo(D_801C2EF8)
.L801B02A0:
    addiu $a0, $a0, 0xC
    addu $a0, $s0, $a0
    ori $a1, $zero, 0x1000
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lw $v0, 0x1C($v0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x752F
    beq $v0, $zero, .L801B0330
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $s1, 7
    mult $v1, $v0
    sra $v1, $v1, 31
    lui $a0, %hi(tornado_brightness)
    lw $a0, %lo(tornado_brightness)($a0)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    mult $v0, $a0
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tornado_packet)
    lw $a3, %lo(tornado_packet)($a3)
    addiu $a1, $a1, 0x70
    addiu $a0, $s2, -0x8
    mflo $v0
    srl $v0, $v0, 12
    sb $v0, 0x2($s2)
    sb $v0, 0x1($s2)
    jal DrawEffectSprite
     sb $v0, 0x0($s2)
    lui $at, %hi(tornado_packet)
    sw $v0, %lo(tornado_packet)($at)
.L801B0330:
    addiu $v0, $s3, 0x1
    andi $s3, $v0, 0x7
    addiu $s1, $s1, 0x1
    slt $v0, $s1, $s4
    bne $v0, $zero, .L801B02A0
     sll $a0, $s3, 3
.L801B0348:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0384
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x33
    bne $v0, $zero, .L801B0384
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0384:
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

# @routine m_tornado 801B03AC DrawTornadoStreak
# WHAT IT DOES: Moves one streak round the tornado and draws it as a band.
# HOW: It moves in the same way as a dot. Up to seven faces join its last places, each 50 high. The band is black at its end, gets lighter along
#      its length and is black again at its head. The entry is free again after 51 frames.
# Entry: the streak. Exit: the packet pointer moves on.
.section .text.DrawTornadoStreak, "ax", @progbits
.globl DrawTornadoStreak
DrawTornadoStreak:
    addiu $sp, $sp, -0x60
    sw $s1, 0x3C($sp)
    addu $s1, $a0, $zero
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
    sw $s4, 0x48($sp)
    lui $s4, 0x3A00
    sw $s0, 0x38($sp)
    lui $s0, %hi(D_1F800004)
    sw $ra, 0x5C($sp)
    sw $s2, 0x40($sp)
    bne $v0, $zero, .L801B05AC
     sw $t0, 0x30($sp)
    addu $s2, $zero, $zero
    lui $a1, 0x2
.L801B042C:
    lh $v0, 0x4($s1)
    ori $a1, $a1, 0x5000
    div $zero, $a1, $v0
    bne $v0, $zero, .L801B0444
     nop
    break 7
.L801B0444:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B045C
     lui $at, 0x8000
    bne $a1, $at, .L801B045C
     nop
    break 6
.L801B045C:
    mflo $a1
    lh $v0, 0x4($s1)
    ori $a0, $zero, 0x3A98
    addiu $v0, $v0, -0x12C
    div $zero, $a0, $v0
    bne $v0, $zero, .L801B047C
     nop
    break 7
.L801B047C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0494
     lui $at, 0x8000
    bne $a0, $at, .L801B0494
     nop
    break 6
.L801B0494:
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
    bne $v0, $zero, .L801B04D4
     sra $v0, $a0, 20
    addiu $v1, $v1, -0x64
    j .L801B04D8
     subu $v0, $v1, $v0
.L801B04D4:
    addiu $v0, $v1, 0xA
.L801B04D8:
    sh $v0, 0x4($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x190
    beq $v0, $zero, .L801B04F8
     addu $a0, $s3, $zero
    ori $v0, $zero, 0x190
    sh $v0, 0x4($s1)
.L801B04F8:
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
    lui $a0, %hi(tornado_centre)
    lhu $a0, %lo(tornado_centre)($a0)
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
    lui $a0, %hi(D_801C2F2C)
    lhu $a0, %lo(D_801C2F2C)($a0)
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
    bne $v0, $zero, .L801B042C
     lui $a1, 0x2
.L801B05AC:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $s3, 0x2($s1)
    nop
    slti $v0, $s3, 0x9
    bne $v0, $zero, .L801B05DC
     ori $s2, $zero, 0x1
    ori $s3, $zero, 0x8
.L801B05DC:
    lh $v0, 0xA($s1)
    nop
    subu $v0, $v0, $s3
    andi $a0, $v0, 0x7
    slt $v0, $s2, $s3
    beq $v0, $zero, .L801B0770
     nop
.L801B05F8:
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
    lui $s0, %hi(tornado_packet)
    lw $s0, %lo(tornado_packet)($s0)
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
    bne $v0, $zero, .L801B0760
     lui $v0, 0x800
    sw $v0, 0x0($s0)
    addiu $v0, $s3, -0x1
    sw $s4, 0xC($s0)
    bne $s2, $v0, .L801B0704
     sw $s4, 0x4($s0)
    j .L801B072C
     lui $s4, 0x3A00
.L801B0704:
    lui $v0, %hi(tornado_brightness)
    lw $v0, %lo(tornado_brightness)($v0)
    nop
    sll $v0, $v0, 4
    sra $v0, $v0, 12
    sll $v1, $v0, 16
    sll $a0, $v0, 8
    or $v1, $v1, $a0
    or $v1, $v1, $v0
    addu $s4, $s4, $v1
.L801B072C:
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
    lui $at, %hi(tornado_packet)
    sw $v0, %lo(tornado_packet)($at)
.L801B0760:
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $s3
    bne $v0, $zero, .L801B05F8
     addu $a0, $s5, $zero
.L801B0770:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B07AC
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x33
    bne $v0, $zero, .L801B07AC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B07AC:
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

# @routine m_tornado 801B07E0 NewTornadoStreak
# WHAT IT DOES: Finds a free entry for a new streak.
# HOW: Takes the first one that is free and sets its state, its age and the place in its trail to 0.
# Entry: nothing. Exit: the entry, or 0 when all 100 are in use.
.section .text.NewTornadoStreak, "ax", @progbits
.globl NewTornadoStreak
NewTornadoStreak:
    addu $a2, $zero, $zero
    addiu $a3, $zero, -0x1
    lui $a1, %hi(tornado_streaks)
    addiu $a1, $a1, %lo(tornado_streaks)
    addu $v1, $a1, $zero
    addu $a0, $zero, $zero
.L801B07F8:
    lh $v0, 0x0($v1)
    nop
    bne $v0, $a3, .L801B0834
     addu $v0, $a1, $zero
    sh $zero, 0x0($v1)
    lui $at, %hi(D_801C4CE6)
    addiu $at, $at, %lo(D_801C4CE6)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_801C4CEE)
    addiu $at, $at, %lo(D_801C4CEE)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    j .L801B0850
     nop
.L801B0834:
    addiu $a1, $a1, 0x4C
    addiu $v1, $v1, 0x4C
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x64
    bne $v0, $zero, .L801B07F8
     addiu $a0, $a0, 0x4C
    addu $v0, $zero, $zero
.L801B0850:
    jr $ra
     nop

# @routine m_tornado 801B0858 RunTornadoDots
# WHAT IT DOES: Runs all the dots.
# HOW: Moves and draws each one in use. With 1 in its state the task ends when no dot is left.
# Entry: nothing. Exit: nothing.
.section .text.RunTornadoDots, "ax", @progbits
.globl RunTornadoDots
RunTornadoDots:
    addiu $sp, $sp, -0x30
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s5, 0x24($sp)
    addiu $s5, $zero, -0x1
    sw $s1, 0x14($sp)
    lui $s1, %hi(tornado_dots)
    addiu $s1, $s1, %lo(tornado_dots)
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s4, 0x20($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
.L801B08A8:
    lui $at, %hi(tornado_dots)
    addiu $at, $at, %lo(tornado_dots)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $s5, .L801B08D0
     addiu $s0, $s0, 0x4C
    jal DrawTornadoDot
     addu $a0, $s1, $zero
    addiu $s3, $s3, 0x1
.L801B08D0:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x64
    bne $v0, $zero, .L801B08A8
     addiu $s1, $s1, 0x4C
    lh $v1, 0x0($s4)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B08FC
     nop
    bne $s3, $zero, .L801B08FC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B08FC:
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

# @routine m_tornado 801B0924 RunTornadoStreaks
# WHAT IT DOES: Runs all the streaks, and counts the frames.
# HOW: Moves and draws each one in use. With 1 in its state the task ends when no streak is left.
# Entry: nothing. Exit: the count goes on; nothing is known to read it.
.section .text.RunTornadoStreaks, "ax", @progbits
.globl RunTornadoStreaks
RunTornadoStreaks:
    addiu $sp, $sp, -0x30
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s5, 0x24($sp)
    addiu $s5, $zero, -0x1
    sw $s1, 0x14($sp)
    lui $s1, %hi(tornado_streaks)
    addiu $s1, $s1, %lo(tornado_streaks)
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s4, 0x20($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
.L801B0974:
    lui $at, %hi(tornado_streaks)
    addiu $at, $at, %lo(tornado_streaks)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $s5, .L801B099C
     addiu $s0, $s0, 0x4C
    jal DrawTornadoStreak
     addu $a0, $s1, $zero
    addiu $s3, $s3, 0x1
.L801B099C:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x64
    bne $v0, $zero, .L801B0974
     addiu $s1, $s1, 0x4C
    lh $v1, 0x0($s4)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B09C8
     nop
    bne $s3, $zero, .L801B09C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B09C8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B09F4
     nop
    lui $v0, %hi(tornado_streak_frames)
    lw $v0, %lo(tornado_streak_frames)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(tornado_streak_frames)
    sw $v0, %lo(tornado_streak_frames)($at)
.L801B09F4:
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
