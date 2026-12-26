# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801B33E0 BuildKnightsCrater
# WHAT IT DOES: Builds the crater, still flat.
# HOW: Sixteen rings of 32 quads share their corners. Each quad has two packets, whose texture places are taken from a round picture: every
#      ring is six dots wide and the last one ends at 95. The outermost ring is dark. The corners then get their places on
#      circles that lie 288 apart.
# Entry: nothing. Exit: the crater's pieces, corners and colours.
.section .text.BuildKnightsCrater, "ax", @progbits
.globl BuildKnightsCrater
BuildKnightsCrater:
    addiu $sp, $sp, -0x68
    sw $s6, 0x58($sp)
    addu $s6, $zero, $zero
    sw $fp, 0x60($sp)
    lui $fp, 0x3C80
    ori $fp, $fp, 0x8080
    sw $s7, 0x5C($sp)
    lui $s7, 0x3C20
    ori $s7, $s7, 0x2020
    ori $t1, $zero, 0x1100
    sw $t1, 0x28($sp)
    ori $t1, $zero, 0x100
    sw $ra, 0x64($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sw $t1, 0x30($sp)
    sw $zero, 0x38($sp)
.L801B3434:
    lw $s4, 0x38($sp)
    nop
    addiu $s5, $s4, 0x6
    slti $v0, $s5, 0x60
    bne $v0, $zero, .L801B3450
     addu $s1, $zero, $zero
    ori $s5, $zero, 0x5F
.L801B3450:
    sll $t1, $s6, 8
    sw $t1, 0x18($sp)
    lw $t1, 0x30($sp)
    nop
    sw $t1, 0x20($sp)
    addiu $a1, $s1, 0x1
.L801B3468:
    addu $a3, $a1, $zero
    sll $v1, $s1, 4
    subu $v1, $v1, $s1
    sll $v1, $v1, 3
    lui $t0, %hi(crater)
    lw $t0, %lo(crater)($t0)
    lw $t1, 0x28($sp)
    sll $a2, $s1, 3
    addu $v0, $t1, $t0
    lw $t1, 0x18($sp)
    addu $a0, $v0, $v1
    addu $v1, $t1, $t0
    addu $v0, $v1, $a2
    bgez $a1, .L801B34A8
     sw $v0, 0x0($a0)
    addiu $a3, $s1, 0x20
.L801B34A8:
    sll $s2, $s1, 7
    addu $s0, $a0, $zero
    sra $v0, $a3, 5
    sll $v0, $v0, 5
    subu $v0, $a1, $v0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    sw $zero, 0x10($sp)
    sw $v1, 0x4($s0)
    lw $t1, 0x20($sp)
    sll $s3, $a1, 7
    addu $a0, $t1, $t0
    addu $v1, $a0, $a2
    addu $a0, $a0, $v0
    sw $v1, 0x8($s0)
    sw $a0, 0xC($s0)
.L801B34E8:
    addu $a0, $s2, $zero
    lui $v0, 0xC00
    jal rsin
     sw $v0, 0x10($s0)
    mult $s4, $v0
    addu $a0, $s2, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x60
    jal rcos
     sb $v0, 0x1C($s0)
    mult $s4, $v0
    addu $a0, $s3, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x60
    jal rsin
     sb $v0, 0x1D($s0)
    mult $s4, $v0
    addu $a0, $s3, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x60
    jal rcos
     sb $v0, 0x28($s0)
    mult $s4, $v0
    addu $a0, $s2, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x60
    jal rsin
     sb $v0, 0x29($s0)
    mult $s5, $v0
    addu $a0, $s2, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x60
    jal rcos
     sb $v0, 0x34($s0)
    mult $s5, $v0
    addu $a0, $s3, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x60
    jal rsin
     sb $v0, 0x35($s0)
    mult $s5, $v0
    addu $a0, $s3, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x60
    jal rcos
     sb $v0, 0x40($s0)
    mult $s5, $v0
    ori $v0, $zero, 0x14D
    sh $v0, 0x2A($s0)
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x60
    sb $v0, 0x41($s0)
    slti $v0, $s6, 0xF
    beq $v0, $zero, .L801B35F8
     nop
    sw $fp, 0x14($s0)
    sw $fp, 0x20($s0)
    sw $fp, 0x2C($s0)
    j .L801B3608
     sw $fp, 0x38($s0)
.L801B35F8:
    sw $s7, 0x14($s0)
    sw $s7, 0x20($s0)
    sw $s7, 0x2C($s0)
    sw $s7, 0x38($s0)
.L801B3608:
    lw $t1, 0x10($sp)
    addiu $s0, $s0, 0x34
    addiu $t1, $t1, 0x1
    slti $v0, $t1, 0x2
    bne $v0, $zero, .L801B34E8
     sw $t1, 0x10($sp)
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x20
    bne $v0, $zero, .L801B3468
     addiu $a1, $s1, 0x1
    lw $t1, 0x28($sp)
    nop
    addiu $t1, $t1, 0xF00
    sw $t1, 0x28($sp)
    lw $t1, 0x30($sp)
    addiu $s6, $s6, 0x1
    addiu $t1, $t1, 0x100
    sw $t1, 0x30($sp)
    lw $t1, 0x38($sp)
    slti $v0, $s6, 0x10
    addiu $t1, $t1, 0x6
    bne $v0, $zero, .L801B3434
     sw $t1, 0x38($sp)
    addu $s6, $zero, $zero
    addu $s3, $zero, $zero
.L801B366C:
    slti $v0, $s6, 0x10
    beq $v0, $zero, .L801B367C
     ori $s4, $zero, 0x11D0
    sll $s4, $s3, 5
.L801B367C:
    addu $s1, $zero, $zero
    sll $s0, $s6, 8
.L801B3684:
    sll $s2, $s1, 7
    jal rsin
     addu $a0, $s2, $zero
    mult $s4, $v0
    lui $v1, %hi(crater)
    lw $v1, %lo(crater)($v1)
    addu $a0, $s2, $zero
    addu $v1, $v1, $s0
    sh $zero, 0x2($v1)
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0x0($v1)
    subu $v1, $zero, $s4
    mult $v1, $v0
    lui $a0, %hi(crater)
    lw $a0, %lo(crater)($a0)
    addiu $s1, $s1, 0x1
    addu $v1, $a0, $s0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x4($v1)
    slti $v0, $s1, 0x20
    bne $v0, $zero, .L801B3684
     addiu $s0, $s0, 0x8
    lui $v0, 0x3C80
    ori $v0, $v0, 0x8080
    sll $v1, $s6, 2
    addu $v1, $v1, $a0
    lui $at, 0x1
    addu $at, $v1, $at
    sw $v0, 0x100($at)
    addiu $s6, $s6, 0x1
    slti $v0, $s6, 0x11
    bne $v0, $zero, .L801B366C
     addiu $s3, $s3, 0x9
    lw $ra, 0x64($sp)
    lw $fp, 0x60($sp)
    lw $s7, 0x5C($sp)
    lw $s6, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_knights 801B3748 SetKnightsCrater
# WHAT IT DOES: Gives the crater its depth and its shades.
# HOW: The middle lies deepest and the walls rise along a curve to the rim, which stays as it is. The shade goes from the one for the
#      middle to the one for the rim, but the less so the flatter the crater still is; 2500 deep it goes all the way.
# Entry: the depth, the grey for the middle, the grey for the rim. Exit: the heights and colours of the first sixteen rings.
.section .text.SetKnightsCrater, "ax", @progbits
.globl SetKnightsCrater
SetKnightsCrater:
    addiu $sp, $sp, -0x30
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $v0, 0x68DB
    ori $v0, $v0, 0x8BAD
    sll $v1, $s2, 12
    mult $v1, $v0
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a2, $zero
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s5, 0x24($sp)
    ori $s5, $zero, 0x1000
    sra $v1, $v1, 31
    sw $ra, 0x28($sp)
    sw $s3, 0x1C($sp)
    mfhi $v0
    sra $v0, $v0, 10
    subu $s3, $v0, $v1
    lui $v1, 0x8888
.L801B37A0:
    ori $v1, $v1, 0x8889
    sll $v0, $s0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x3FF
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 3
    sra $v0, $v0, 31
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addu $a1, $v0, $zero
    subu $v0, $s5, $a1
    mult $s2, $v0
    addu $a0, $zero, $zero
    lui $a3, %hi(crater)
    lw $a3, %lo(crater)($a3)
    sll $v1, $s0, 8
    mflo $v0
    sra $a2, $v0, 12
.L801B37EC:
    addu $v0, $a3, $v1
    sh $a2, 0x2($v0)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x20
    bne $v0, $zero, .L801B37EC
     addiu $v1, $v1, 0x8
    mult $s3, $a1
    mflo $v0
    subu $v1, $s4, $s1
    sra $v0, $v0, 12
    mult $v1, $v0
    sll $a1, $s0, 2
    addiu $s0, $s0, 0x1
    lui $v0, %hi(crater)
    lw $v0, %lo(crater)($v0)
    lui $a0, 0x3C00
    addu $a1, $a1, $v0
    mflo $v1
    sra $v1, $v1, 12
    addu $v1, $s1, $v1
    sll $v0, $v1, 8
    or $v0, $v0, $a0
    or $v0, $v1, $v0
    sll $v1, $v1, 16
    or $v0, $v0, $v1
    lui $at, 0x1
    addu $at, $a1, $at
    sw $v0, 0x100($at)
    slti $v0, $s0, 0x10
    bne $v0, $zero, .L801B37A0
     lui $v1, 0x8888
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

# @routine m_knights 801B3890 RunKnightsCrater
# WHAT IT DOES: Runs the crater: it opens, grows deeper and dark, and ends as a black pit.
# HOW: The first frame takes the picture of the ground and builds the crater. It sinks to 1000 in ten frames and to 1500 in the
#      next thirty, and is drawn in that time. A fan of 32 black triangles takes its place for thirty frames. The task then waits for
#      forty frames without drawing.
# Entry: nothing; the running task counts the frames. Exit: the packets are in the order list for what lies under the ground.
.section .text.RunKnightsCrater, "ax", @progbits
.globl RunKnightsCrater
RunKnightsCrater:
    addiu $sp, $sp, -0x48
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s6, $v0, $v1
    lh $v1, 0x2($s6)
    nop
    bne $v1, $zero, .L801B38F4
     addu $a0, $v1, $zero
    jal PhotographKnightsGround
     nop
    jal BuildKnightsCrater
     nop
    j .L801B3D74
     nop
.L801B38F4:
    slti $v0, $a0, 0x28
    beq $v0, $zero, .L801B3B88
     slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B397C
     sll $v1, $a0, 12
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $v1, $v0
    sra $v1, $v1, 31
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    mfhi $v0
    sra $v0, $v0, 2
    bne $a0, $zero, .L801B3A04
     subu $v0, $v0, $v1
    addu $a0, $v0, $zero
    jal EaseKnightsShare
     ori $a1, $zero, 0x2FF
    sll $a1, $v0, 5
    subu $a0, $a1, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    sra $a0, $a0, 12
    subu $a1, $zero, $a1
    sra $a1, $a1, 12
    addiu $a1, $a1, 0x80
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 5
    subu $a2, $zero, $a2
    sra $a2, $a2, 12
    j .L801B39FC
     addiu $a2, $a2, 0x80
.L801B397C:
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    addiu $v0, $a0, -0xA
    sll $v0, $v0, 12
    mult $v0, $v1
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    sra $v0, $v0, 31
    bne $a0, $zero, .L801B3A04
     subu $v0, $v1, $v0
    addu $a0, $v0, $zero
    jal EaseKnightsShare
     addu $a1, $zero, $zero
    sll $a2, $v0, 5
    subu $a0, $a2, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    sra $a0, $a0, 12
    addiu $a0, $a0, 0x3E8
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 5
    subu $a1, $zero, $a1
    sra $a1, $a1, 12
    addiu $a1, $a1, 0x60
    subu $a2, $zero, $a2
    sra $a2, $a2, 12
    addiu $a2, $a2, 0x20
.L801B39FC:
    jal SetKnightsCrater
     nop
.L801B3A04:
    lui $s0, %hi(knights_view)
    addiu $s0, $s0, %lo(knights_view)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $s1, $zero, $zero
    ori $s4, $zero, 0x1100
.L801B3A24:
    addu $s3, $zero, $zero
    addu $s5, $s4, $zero
    addu $s2, $zero, $zero
.L801B3A30:
    lui $v0, %hi(crater)
    lw $v0, %lo(crater)($v0)
    lui $v1, %hi(crater_side)
    lw $v1, %lo(crater_side)($v1)
    addu $v0, $s5, $v0
    addu $s0, $v0, $s2
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v0, $v0, 0x10
    addu $v0, $s0, $v0
    addiu $v1, $v0, 0x8
    sw $v1, 0x10($sp)
    addiu $v1, $v0, 0x14
    sw $v1, 0x14($sp)
    addiu $v1, $v0, 0x20
    sw $v1, 0x18($sp)
    lui $v1, %hi(crater_work)
    lw $v1, %lo(crater_work)($v1)
    addiu $v0, $v0, 0x2C
    sw $v0, 0x1C($sp)
    addiu $v0, $v1, 0x1C
    addiu $v1, $v1, 0x20
    sw $v0, 0x20($sp)
    sw $v1, 0x24($sp)
    lw $a0, 0x0($s0)
    lw $a1, 0x4($s0)
    lw $a2, 0x8($s0)
    lw $a3, 0xC($s0)
    jal RotAverage4
     nop
    lui $v1, %hi(crater_work)
    lw $v1, %lo(crater_work)($v1)
    nop
    sw $v0, 0x18($v1)
    lw $v0, 0x20($v1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B3B48
     addiu $s2, $s2, 0x78
    lui $v0, %hi(crater_side)
    lw $v0, %lo(crater_side)($v0)
    sll $a0, $s1, 2
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v0
    lui $v0, %hi(crater)
    lw $v0, %lo(crater)($v0)
    sll $a1, $a1, 2
    addu $a0, $a0, $v0
    lui $at, 0x1
    addu $at, $a0, $at
    lw $v0, 0x100($at)
    addu $v1, $a1, $s0
    sw $v0, 0x20($v1)
    sw $v0, 0x14($v1)
    lui $at, 0x1
    addu $at, $a0, $at
    lw $v0, 0x104($at)
    addiu $a1, $a1, 0x10
    sw $v0, 0x38($v1)
    sw $v0, 0x2C($v1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $a1
    jal AddPrim
     addiu $a0, $a0, 0x4078
.L801B3B48:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x20
    bne $v0, $zero, .L801B3A30
     nop
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B3A24
     addiu $s4, $s4, 0xF00
    lui $v0, %hi(crater_side)
    lw $v0, %lo(crater_side)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(crater_side)
    sw $v0, %lo(crater_side)($at)
    j .L801B3D60
     nop
.L801B3B88:
    addiu $a0, $a0, -0x28
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801B3D3C
     addu $s1, $zero, $zero
    lui $s0, %hi(knights_view)
    addiu $s0, $s0, %lo(knights_view)
    addu $a0, $s0, $zero
    lui $s2, %hi(battle_packet_pointer)
    lw $s2, %lo(battle_packet_pointer)($s2)
    lui $v0, %hi(crater_work)
    lw $v0, %lo(crater_work)($v0)
    nop
    sh $zero, 0x12($v0)
    sh $zero, 0xA($v0)
    sh $zero, 0x4($v0)
    sh $zero, 0x2($v0)
    jal SetRotMatrix
     sh $zero, 0x0($v0)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $s3, $s2, 0x10
    sll $s0, $s1, 7
.L801B3BE0:
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(crater_work)
    lw $v0, %lo(crater_work)($v0)
    srl $v1, $v1, 8
    jal rcos
     sh $v1, 0x8($v0)
    addiu $s1, $s1, 0x1
    sll $s0, $s1, 7
    addu $a0, $s0, $zero
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(crater_work)
    lw $v0, %lo(crater_work)($v0)
    srl $v1, $v1, 8
    jal rsin
     sh $v1, 0xC($v0)
    addu $a0, $s0, $zero
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(crater_work)
    lw $v0, %lo(crater_work)($v0)
    srl $v1, $v1, 8
    jal rcos
     sh $v1, 0x10($v0)
    addiu $a3, $s2, 0x8
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 8
    lui $a0, %hi(crater_work)
    lw $a0, %lo(crater_work)($a0)
    addiu $v0, $s2, 0xC
    addiu $a1, $a0, 0x8
    addiu $a2, $a0, 0x10
    sh $v1, 0x14($a0)
    sw $v0, 0x10($sp)
    addiu $v0, $a0, 0x1C
    sw $v0, 0x18($sp)
    addiu $v0, $a0, 0x20
    sw $s3, 0x14($sp)
    jal RotTransPers3
     sw $v0, 0x1C($sp)
    lui $v0, %hi(crater_work)
    lw $v0, %lo(crater_work)($v0)
    nop
    lw $v0, 0x20($v0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B3D24
     slti $v0, $s1, 0x20
    addu $a1, $s2, $zero
    lui $v0, 0x400
    sw $v0, 0x0($s2)
    lui $v0, 0x2000
    sw $v0, -0xC($s3)
    addiu $s3, $s3, 0x14
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addiu $s2, $s2, 0x14
    jal AddPrim
     addiu $a0, $a0, 0x4078
    slti $v0, $s1, 0x20
.L801B3D24:
    bne $v0, $zero, .L801B3BE0
     sll $s0, $s1, 7
    lui $at, %hi(battle_packet_pointer)
    sw $s2, %lo(battle_packet_pointer)($at)
    j .L801B3D60
     nop
.L801B3D3C:
    addiu $a0, $v1, -0x32
    slti $v0, $a0, 0x1E
    bne $v0, $zero, .L801B3D60
     addiu $a0, $v1, -0x50
    slti $v0, $a0, 0x1E
    bne $v0, $zero, .L801B3D60
     addiu $v0, $zero, -0x1
    j .L801B3D84
     sh $v0, 0x0($s6)
.L801B3D60:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3D84
     nop
.L801B3D74:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
.L801B3D84:
    lw $ra, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_knights 801B3DB0 RunKnightsTube
# WHAT IT DOES: Runs the tube of light over the crater.
# HOW: It turns all the time. For thirty frames it grows to its height. Then three tubes, one above the other and every second one with its
#      texture turned over, move down through the ground by 500 in each frame, and fade away in the last ten of 28 frames.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunKnightsTube, "ax", @progbits
.globl RunKnightsTube
RunKnightsTube:
    addiu $sp, $sp, -0x30
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    jal SetFarColor
     addu $s3, $v0, $v1
    lh $s0, 0x2($s3)
    nop
    slti $v0, $s0, 0x1E
    beq $v0, $zero, .L801B3EFC
     nop
    lui $a0, %hi(tube_work)
    lw $a0, %lo(tube_work)($a0)
    nop
    sh $zero, 0x4($a0)
    sh $zero, 0x0($a0)
    lh $v0, 0x2($s3)
    addiu $a1, $a0, 0x28
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     sh $v0, 0x2($a0)
    lui $v0, %hi(tube_work)
    lw $v0, %lo(tube_work)($v0)
    lui $a0, %hi(knights_view)
    addiu $a0, $a0, %lo(knights_view)
    addiu $a1, $v0, 0x28
    addu $a2, $a1, $zero
    sw $zero, 0x44($v0)
    sw $zero, 0x40($v0)
    jal CompMatrix
     sw $zero, 0x3C($v0)
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $s0, 12
    mult $v1, $v0
    lui $a3, %hi(D_801EC8A0)
    addiu $a3, $a3, %lo(D_801EC8A0)
    lui $a2, %hi(tube_work)
    lw $a2, %lo(tube_work)($a2)
    addiu $a1, $a3, -0x8
    addiu $a0, $a2, 0x28
    addiu $a2, $a2, 0x8
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sll $v0, $v0, 13
    sra $v0, $v0, 12
    jal CompMatrix
     sh $v0, 0x0($a3)
    lui $a0, %hi(tube_work)
    lw $a0, %lo(tube_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x8
    lui $a0, %hi(tube_work)
    lw $a0, %lo(tube_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x8
    lui $a0, %hi(tube_request)
    addiu $a0, $a0, %lo(tube_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    j .L801B40AC
     nop
.L801B3EFC:
    addiu $s0, $s0, -0x1E
    slti $v0, $s0, 0x1C
    beq $v0, $zero, .L801B40A4
     addiu $v0, $zero, -0x1
    lui $a0, %hi(tube_work)
    lw $a0, %lo(tube_work)($a0)
    nop
    sh $zero, 0x4($a0)
    sh $zero, 0x0($a0)
    lh $v0, 0x2($s3)
    addiu $a1, $a0, 0x28
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     sh $v0, 0x2($a0)
    lui $v0, %hi(tube_work)
    lw $v0, %lo(tube_work)($v0)
    lui $a0, %hi(knights_view)
    addiu $a0, $a0, %lo(knights_view)
    addiu $a1, $v0, 0x28
    addu $a2, $a1, $zero
    sw $zero, 0x44($v0)
    sw $zero, 0x40($v0)
    jal CompMatrix
     sw $zero, 0x3C($v0)
    slti $v0, $s0, 0x12
    bne $v0, $zero, .L801B3FA8
     lui $v1, 0x1062
    addiu $s0, $s0, -0x12
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $s0, 12
    mult $v1, $v0
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EC892)
    sh $v0, %lo(D_801EC892)($at)
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, 0x1062
.L801B3FA8:
    lh $v0, 0x2($s3)
    ori $v1, $v1, 0x4DD3
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    mult $a0, $v1
    sra $v0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 10
    subu $v1, $v1, $v0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 7
    subu $a0, $a0, $v0
    ori $v0, $zero, 0x3E80
    subu $s0, $v0, $a0
    slti $v0, $s0, 0x1F40
    bne $v0, $zero, .L801B400C
     addu $s2, $zero, $zero
    addiu $s0, $s0, -0x1F40
    ori $s2, $zero, 0x1
.L801B400C:
    lui $v1, %hi(D_801EC8A0)
    addiu $v1, $v1, %lo(D_801EC8A0)
    addiu $a1, $v1, -0x8
    lui $a2, %hi(tube_work)
    lw $a2, %lo(tube_work)($a2)
    ori $v0, $zero, 0x1000
    sh $v0, 0x0($v1)
    addiu $a0, $a2, 0x28
    jal CompMatrix
     addiu $a2, $a2, 0x8
    lui $a0, %hi(tube_work)
    lw $a0, %lo(tube_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x8
    lui $a0, %hi(tube_work)
    lw $a0, %lo(tube_work)($a0)
    addu $s1, $zero, $zero
    jal SetTransMatrix
     addiu $a0, $a0, 0x8
.L801B4058:
    lui $a0, %hi(tube_request)
    addiu $a0, $a0, %lo(tube_request)
    addu $a1, $s4, $zero
    addu $a2, $zero, $zero
    sw $s0, 0x10($sp)
    addiu $s0, $s0, -0x1F40
    sw $s2, 0x14($sp)
    xori $s2, $s2, 0x1
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawKnightsTube
     addiu $s1, $s1, 0x1
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    slti $v0, $s1, 0x3
    beq $v0, $zero, .L801B40AC
     nop
    j .L801B4058
     nop
.L801B40A4:
    j .L801B40D0
     sh $v0, 0x0($s3)
.L801B40AC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B40D0
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B40D0:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_knights 801B40F4 GetKnightsCraterDepth
# WHAT IT DOES: Gives how deep the crater is at a distance from its middle.
# HOW: Finds the ring and goes straight from its inner to its outer height. Beyond the last ring it is 0.
# Entry: the distance. Exit: the height, which grows downwards.
.section .text.GetKnightsCraterDepth, "ax", @progbits
.globl GetKnightsCraterDepth
GetKnightsCraterDepth:
    lui $a1, 0x2AAA
    ori $a1, $a1, 0xAAAB
    mult $a0, $a1
    sra $v1, $a0, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    mult $v0, $a1
    addu $a0, $v0, $zero
    sra $v1, $a0, 31
    mfhi $v0
    subu $a2, $v0, $v1
    slti $v0, $a2, 0x10
    bne $v0, $zero, .L801B4138
     sll $v1, $a2, 1
    j .L801B4190
     addu $v0, $zero, $zero
.L801B4138:
    addu $v1, $v1, $a2
    sll $v1, $v1, 1
    subu $v1, $a0, $v1
    sll $v1, $v1, 12
    mult $v1, $a1
    sll $a0, $a2, 8
    addiu $v0, $a2, 0x1
    sll $v0, $v0, 8
    lui $a1, %hi(crater)
    lw $a1, %lo(crater)($a1)
    sra $v1, $v1, 31
    addu $a0, $a1, $a0
    addu $a1, $a1, $v0
    lh $a2, 0x2($a0)
    lh $a0, 0x2($a1)
    mfhi $v0
    subu $a0, $a0, $a2
    subu $v0, $v0, $v1
    mult $a0, $v0
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $a2, $v0
.L801B4190:
    jr $ra
     nop

# @routine m_knights 801B4198 RunKnightsGroundBit
# WHAT IT DOES: Runs a bit of ground that flies up out of the crater.
# HOW: A square of one or two dots with the same dots of the ground's picture on it. It is solid for five frames and fades for
#      five more. Its step shrinks to 13 sixteenths in each frame.
# Entry: nothing; the running task holds the bit. Exit: the packet pointer moves on.
.section .text.RunKnightsGroundBit, "ax", @progbits
.globl RunKnightsGroundBit
RunKnightsGroundBit:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $a0, 0x2($s2)
    lui $s1, %hi(battle_packet_pointer)
    lw $s1, %lo(battle_packet_pointer)($s1)
    slti $v0, $a0, 0x5
    beq $v0, $zero, .L801B41E8
     lui $v0, 0x2C80
    ori $v0, $v0, 0x8080
    j .L801B4250
     sw $v0, 0x4($s1)
.L801B41E8:
    addiu $a0, $a0, -0x5
    slti $v0, $a0, 0x5
    beq $v0, $zero, .L801B4244
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    lui $a0, 0x2E00
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    sll $v0, $v0, 7
    sra $v0, $v0, 12
    sll $v1, $v0, 8
    or $v1, $v1, $a0
    or $v1, $v0, $v1
    sll $v0, $v0, 16
    or $v1, $v1, $v0
    j .L801B4250
     sw $v1, 0x4($s1)
.L801B4244:
    addiu $v0, $zero, -0x1
    j .L801B43F0
     sh $v0, 0x0($s2)
.L801B4250:
    lui $s0, %hi(knights_view)
    addiu $s0, $s0, %lo(knights_view)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s2, 0x4
    lui $a3, %hi(ground_bit_work)
    lw $a3, %lo(ground_bit_work)($a3)
    addiu $a1, $s1, 0x8
    addiu $a2, $a3, 0x4
    jal RotTransPers
     addiu $a3, $a3, 0x8
    lui $v1, %hi(ground_bit_work)
    lw $v1, %lo(ground_bit_work)($v1)
    nop
    sw $v0, 0x0($v1)
    lw $v0, 0x8($v1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B434C
     lui $v0, 0x900
    lh $v1, 0x0($s2)
    sw $v0, 0x0($s1)
    lhu $v0, 0x8($s1)
    lhu $a1, 0xA($s1)
    addu $a0, $v0, $v1
    addu $a2, $a1, $v1
    sh $v0, 0x18($s1)
    sh $a0, 0x20($s1)
    sh $a0, 0x10($s1)
    sh $a1, 0x12($s1)
    sh $a2, 0x22($s1)
    sh $a2, 0x1A($s1)
    lbu $v0, 0x1E($s2)
    nop
    addu $a0, $v0, $v1
    sb $v0, 0x1C($s1)
    sb $v0, 0xC($s1)
    sb $a0, 0x24($s1)
    sb $a0, 0x14($s1)
    lbu $v0, 0x1F($s2)
    addu $a1, $s1, $zero
    addu $v1, $v0, $v1
    sb $v0, 0x15($s1)
    sb $v0, 0xD($s1)
    sb $v1, 0x25($s1)
    sb $v1, 0x1D($s1)
    lui $v1, %hi(ground_bit_work)
    lw $v1, %lo(ground_bit_work)($v1)
    ori $v0, $zero, 0x12D
    sh $v0, 0x16($s1)
    lw $a0, 0x0($v1)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s1, 0x28
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B434C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B43F0
     nop
    lhu $v0, 0x2($s2)
    lhu $a0, 0xC($s2)
    lhu $v1, 0x6($s2)
    lhu $a1, 0xE($s2)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    lhu $v0, 0x4($s2)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s2)
    lhu $v0, 0x8($s2)
    lhu $a0, 0x10($s2)
    lh $v1, 0xC($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lh $v1, 0xE($s2)
    sra $v0, $v0, 4
    sh $v0, 0xC($s2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lh $v1, 0x10($s2)
    sra $v0, $v0, 4
    sh $v0, 0xE($s2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sh $v0, 0x10($s2)
.L801B43F0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B440C StartKnightsGroundBits
# WHAT IT DOES: Sends bits of ground up out of the crater.
# HOW: Seven in each of the first ten frames, then fewer and fewer over thirty. A bit starts between 2304 and 4608 from the middle, on the
#      crater's wall, and moves outwards and up. The place on the picture is worked out from this task's own place, not from
#      the bit's, so all bits show the same dots.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartKnightsGroundBits, "ax", @progbits
.globl StartKnightsGroundBits
StartKnightsGroundBits:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B466C
     addu $s4, $v0, $v1
    lh $v1, 0x2($s4)
    nop
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B44B8
     ori $s3, $zero, 0x700
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x1E
    bne $v0, $zero, .L801B4480
     lui $v0, 0x8888
    addiu $v0, $zero, -0x1
    j .L801B466C
     sh $v0, 0x0($s4)
.L801B4480:
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 8
    sra $s3, $v0, 12
.L801B44B8:
    lui $v0, %hi(ground_bits_sum)
    lw $v0, %lo(ground_bits_sum)($v0)
    nop
    addu $v0, $s3, $v0
    lui $at, %hi(ground_bits_sum)
    sw $v0, %lo(ground_bits_sum)($at)
    slti $v0, $s3, 0x100
    bne $v0, $zero, .L801B465C
     nop
    lui $s5, 0x38E3
    ori $s5, $s5, 0x8E39
.L801B44E4:
    lui $a0, %hi(RunKnightsGroundBit)
    addiu $a0, $a0, %lo(RunKnightsGroundBit)
    jal StartEffectTask
     addiu $s3, $s3, -0x100
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $s0, $v0
    andi $v0, $v0, 0x1
    addiu $v0, $v0, 0x1
    jal func_80042BE0
     sh $v0, 0x0($s0)
    jal func_80042BE0
     andi $s1, $v0, 0x7FF
    andi $a0, $v0, 0xFFF
    jal EaseKnightsShare
     ori $a1, $zero, 0x1FF
    sll $v0, $v0, 11
    sra $v0, $v0, 12
    addiu $s2, $v0, 0x800
    sll $v0, $s2, 3
    addu $v0, $v0, $s2
    sll $v0, $v0, 9
    sra $s2, $v0, 12
    jal rsin
     addu $a0, $s1, $zero
    mult $v0, $s2
    addu $a0, $s2, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal GetKnightsCraterDepth
     sh $v0, 0x4($s0)
    addu $a0, $s1, $zero
    jal rcos
     sh $v0, 0x6($s0)
    mult $v0, $s2
    lh $v0, 0x4($s0)
    nop
    sra $v0, $v0, 6
    sh $v0, 0xC($s0)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0x8($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    lh $v1, 0x8($s0)
    nop
    sra $v1, $v1, 6
    sh $v1, 0x10($s0)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC8
    subu $v0, $zero, $v0
    sh $v0, 0xE($s0)
    lh $v0, 0x4($s4)
    nop
    addiu $v0, $v0, 0x1200
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $a0, $v1, 6
    subu $a0, $a0, $v1
    mult $a0, $s5
    sra $a0, $a0, 31
    mfhi $v0
    sra $v0, $v0, 11
    subu $v0, $v0, $a0
    sb $v0, 0x1E($s0)
    lh $v0, 0x8($s4)
    nop
    addiu $v0, $v0, 0x1200
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $a0, $v1, 6
    subu $a0, $a0, $v1
    mult $a0, $s5
    sra $a0, $a0, 31
    mfhi $v0
    sra $v0, $v0, 11
    subu $v0, $v0, $a0
    sb $v0, 0x1F($s0)
    slti $v0, $s3, 0x100
    beq $v0, $zero, .L801B44E4
     nop
.L801B465C:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B466C:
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
