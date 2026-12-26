# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_odin1 801B51AC MoveOdinLance
# WHAT IT DOES: Draws the lance and the trail behind it on its whole way.
# HOW: For 162 frames it lies in the summon's hand. Thrown, it flies up for 18 frames and gets three times as large; then it is seen high up for
#      35 frames, first fifteen times as large. After 45 frames in which it is not drawn it comes down in five frames and stays in the ground.
#      The trail is a quad between the two ends of an edge in this frame and in the last one; it is left out in the first frame of a part.
# Entry: nothing; the running task counts the frames and has the place and the way of the present part. Exit: the packet pointer moves on.
.section .text.MoveOdinLance, "ax", @progbits
.globl MoveOdinLance
MoveOdinLance:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $s2, 0x2($s1)
    lui $a1, %hi(D_80153ECC)
    addiu $a1, $a1, %lo(D_80153ECC)
    slti $v0, $s2, 0xA2
    beq $v0, $zero, .L801B51F8
     addu $v1, $s2, $zero
    j .L801B579C
     addu $s0, $a1, $zero
.L801B51F8:
    addiu $s2, $s2, -0xA2
    slti $v0, $s2, 0x12
    beq $v0, $zero, .L801B53F4
     nop
    bne $s2, $zero, .L801B52C4
     nop
    lui $a0, %hi(odin_lance_view_matrix)
    addiu $a0, $a0, %lo(odin_lance_view_matrix)
    lui $s0, %hi(odin_lance_matrix)
    addiu $s0, $s0, %lo(odin_lance_matrix)
    jal MakeMatrixRelative
     addu $a2, $s0, $zero
    lui $v0, %hi(D_801F2A9C)
    lhu $v0, %lo(D_801F2A9C)($v0)
    lui $a0, %hi(odin_lance_work)
    lw $a0, %lo(odin_lance_work)($a0)
    sh $v0, 0x4($s1)
    lui $v0, %hi(D_801F2AA0)
    lhu $v0, %lo(D_801F2AA0)($v0)
    nop
    sh $v0, 0x6($s1)
    lui $v0, %hi(D_801F2AA4)
    lhu $v0, %lo(D_801F2AA4)($v0)
    addu $a1, $s0, $zero
    sh $v0, 0x8($s1)
    ori $v0, $zero, 0x7CB
    sh $v0, 0x0($a0)
    sh $zero, 0x2($a0)
    jal RotMatrixYXZ
     sh $zero, 0x4($a0)
    ori $a0, $zero, 0x7CB
    jal rcos
     sh $zero, 0xC($s1)
    ori $a0, $zero, 0x7CB
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 8
    jal rsin
     sh $v0, 0xE($s1)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 8
    sh $v0, 0x10($s1)
.L801B52C4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5368
     lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    sll $v0, $s2, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x380
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    jal EaseOdinLanceMove
     subu $a0, $a0, $v0
    lh $v1, 0xC($s1)
    addu $a3, $v0, $zero
    mult $v1, $a3
    lh $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801F2A9C)
    sw $v1, %lo(D_801F2A9C)($at)
    lh $v0, 0xE($s1)
    nop
    mult $v0, $a3
    lh $v1, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801F2AA0)
    sw $v1, %lo(D_801F2AA0)($at)
    lh $v0, 0x10($s1)
    nop
    mult $v0, $a3
    lh $v1, 0x8($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801F2AA4)
    sw $v1, %lo(D_801F2AA4)($at)
.L801B5368:
    lui $a0, %hi(odin_lance_view_matrix)
    addiu $a0, $a0, %lo(odin_lance_view_matrix)
    lui $a2, %hi(odin_lance_work)
    lw $a2, %lo(odin_lance_work)($a2)
    lui $a1, %hi(odin_lance_matrix)
    addiu $a1, $a1, %lo(odin_lance_matrix)
    jal CompMatrix
     addiu $a2, $a2, 0x18
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    sll $v0, $s2, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x280
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    jal EaseOdinLanceMove
     subu $a0, $a0, $v0
    sll $v0, $v0, 13
    sra $v0, $v0, 12
    lui $v1, %hi(odin_lance_work)
    lw $v1, %lo(odin_lance_work)($v1)
    addiu $v0, $v0, 0x1000
    addiu $a0, $v1, 0x18
    addiu $a1, $v1, 0x8
    sw $v0, 0x10($v1)
    sw $v0, 0xC($v1)
    jal ScaleMatrix
     sw $v0, 0x8($v1)
    lui $v0, %hi(odin_lance_work)
    lw $v0, %lo(odin_lance_work)($v0)
    lui $at, %hi(odin_lance_trail_begun)
    sw $zero, %lo(odin_lance_trail_begun)($at)
    j .L801B579C
     addiu $s0, $v0, 0x18
.L801B53F4:
    addiu $s2, $s2, -0x12
    slti $v0, $s2, 0x23
    beq $v0, $zero, .L801B5698
     nop
    bne $s2, $zero, .L801B5510
     ori $v0, $zero, 0x540
    lui $a1, %hi(odin_lance_matrix)
    addiu $a1, $a1, %lo(odin_lance_matrix)
    lui $a0, %hi(odin_lance_work)
    lw $a0, %lo(odin_lance_work)($a0)
    nop
    sh $v0, 0x0($a0)
    sh $zero, 0x2($a0)
    jal RotMatrixYXZ
     sh $zero, 0x4($a0)
    ori $a0, $zero, 0x540
    jal rcos
     sh $zero, 0xC($s1)
    ori $a0, $zero, 0x540
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    srl $v0, $v0, 9
    jal rsin
     sh $v0, 0xE($s1)
    lui $a2, 0x6666
    lh $v1, 0xE($s1)
    ori $a2, $a2, 0x6667
    sh $zero, 0x4($s1)
    sh $zero, 0xC($s1)
    lui $at, %hi(odin_lance_trail_begun)
    sw $zero, %lo(odin_lance_trail_begun)($at)
    sll $a1, $v1, 3
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    subu $a1, $a1, $v1
    sll $v1, $v0, 5
    mult $a1, $a2
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    srl $v0, $v0, 9
    sh $v0, 0x10($s1)
    lh $v0, 0x10($s1)
    sra $a1, $a1, 31
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    mfhi $a3
    sll $a0, $a0, 2
    subu $a0, $a0, $v0
    mult $a0, $a2
    lhu $v1, 0x10($s1)
    addiu $v0, $zero, -0x4E20
    subu $v1, $zero, $v1
    sh $v1, 0x8($s1)
    sra $a3, $a3, 3
    subu $a3, $a3, $a1
    lhu $a2, 0xE($s1)
    sra $a0, $a0, 31
    sh $a3, 0xE($s1)
    subu $v0, $v0, $a2
    sh $v0, 0x6($s1)
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $a0
    sh $v0, 0x10($s1)
.L801B5510:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B55B8
     lui $v1, 0xEA0E
    ori $v1, $v1, 0xA0EB
    sll $v0, $s2, 12
    mult $v0, $v1
    ori $a1, $zero, 0x1FF
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 5
    sra $v0, $v0, 31
    jal EaseOdinLanceMove
     subu $a0, $a0, $v0
    lh $v1, 0xC($s1)
    addu $a3, $v0, $zero
    mult $v1, $a3
    lh $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801F2A9C)
    sw $v1, %lo(D_801F2A9C)($at)
    lh $v0, 0xE($s1)
    nop
    mult $v0, $a3
    lh $v1, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801F2AA0)
    sw $v1, %lo(D_801F2AA0)($at)
    lh $v0, 0x10($s1)
    nop
    mult $v0, $a3
    lh $v1, 0x8($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801F2AA4)
    sw $v1, %lo(D_801F2AA4)($at)
.L801B55B8:
    lui $a0, %hi(odin_lance_view_matrix)
    addiu $a0, $a0, %lo(odin_lance_view_matrix)
    lui $a2, %hi(odin_lance_work)
    lw $a2, %lo(odin_lance_work)($a2)
    lui $a1, %hi(odin_lance_matrix)
    addiu $a1, $a1, %lo(odin_lance_matrix)
    jal CompMatrix
     addiu $a2, $a2, 0x18
    lui $v1, 0xEA0E
    ori $v1, $v1, 0xA0EB
    sll $v0, $s2, 12
    mult $v0, $v1
    ori $a1, $zero, 0x4FF
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 5
    sra $v0, $v0, 31
    jal EaseOdinLanceMove
     subu $a0, $a0, $v0
    addu $a3, $v0, $zero
    sll $v0, $a3, 4
    subu $v0, $v0, $a3
    sll $v0, $v0, 3
    subu $v0, $v0, $a3
    sll $v0, $v0, 9
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    ori $v1, $zero, 0xF000
    lui $a2, %hi(odin_lance_work)
    lw $a2, %lo(odin_lance_work)($a2)
    addu $v0, $v0, $v1
    addiu $a0, $a2, 0x18
    addiu $a1, $a2, 0x8
    sw $v0, 0x10($a2)
    sw $v0, 0xC($a2)
    jal ScaleMatrix
     sw $v0, 0x8($a2)
    lui $a3, %hi(D_801F2AC0)
    addiu $a3, $a3, %lo(D_801F2AC0)
    lui $v0, %hi(odin_lance_work)
    lw $v0, %lo(odin_lance_work)($v0)
    addiu $a1, $a3, -0x18
    addiu $a0, $v0, 0x18
    lw $v1, 0xC($v0)
    addu $a2, $a0, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 7
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sra $v1, $v1, 12
    ori $v0, $zero, 0xA79
    subu $v0, $v0, $v1
    j .L801B5778
     sw $v0, 0x0($a3)
.L801B5698:
    addiu $s2, $s2, -0x23
    slti $v0, $s2, 0x2D
    beq $v0, $zero, .L801B56C4
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5A58
     addiu $v0, $v1, 0x1
    j .L801B5A58
     sh $v0, 0x2($s1)
.L801B56C4:
    addiu $s2, $s2, -0x2D
    slti $v0, $s2, 0x23
    beq $v0, $zero, .L801B5790
     nop
    bne $s2, $zero, .L801B5728
     slti $v0, $s2, 0x5
    lui $v0, %hi(D_801F2A9C)
    addiu $v0, $v0, %lo(D_801F2A9C)
    lui $a0, %hi(odin_lance_work)
    lw $a0, %lo(odin_lance_work)($a0)
    addiu $a1, $v0, -0x14
    sw $zero, 0x0($v0)
    addiu $v0, $zero, -0x4524
    lui $at, %hi(D_801F2AA0)
    sw $v0, %lo(D_801F2AA0)($at)
    ori $v0, $zero, 0xD48
    lui $at, %hi(D_801F2AA4)
    sw $v0, %lo(D_801F2AA4)($at)
    sh $zero, 0x0($a0)
    sh $zero, 0x2($a0)
    jal RotMatrixYXZ
     sh $zero, 0x4($a0)
    lui $at, %hi(odin_lance_trail_begun)
    sw $zero, %lo(odin_lance_trail_begun)($at)
    slti $v0, $s2, 0x5
.L801B5728:
    beq $v0, $zero, .L801B575C
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B575C
     nop
    lui $v1, %hi(D_801F2AA0)
    addiu $v1, $v1, %lo(D_801F2AA0)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0xBB8
    sw $v0, 0x0($v1)
.L801B575C:
    lui $a0, %hi(odin_lance_view_matrix)
    addiu $a0, $a0, %lo(odin_lance_view_matrix)
    lui $a2, %hi(odin_lance_work)
    lw $a2, %lo(odin_lance_work)($a2)
    lui $a1, %hi(odin_lance_matrix)
    addiu $a1, $a1, %lo(odin_lance_matrix)
    addiu $a2, $a2, 0x18
.L801B5778:
    jal CompMatrix
     nop
    lui $v0, %hi(odin_lance_work)
    lw $v0, %lo(odin_lance_work)($v0)
    j .L801B579C
     addiu $s0, $v0, 0x18
.L801B5790:
    addiu $v0, $zero, -0x1
    j .L801B5A58
     sh $v0, 0x0($s1)
.L801B579C:
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(odin_lance_first_request)
    addiu $a0, $a0, %lo(odin_lance_first_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a0, %hi(odin_lance_second_request)
    addiu $a0, $a0, %lo(odin_lance_second_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $v0, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $a3, %lo(battle_packet_pointer)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x30
    lui $s2, %hi(odin_lance_view_matrix)
    addiu $s2, $s2, %lo(odin_lance_view_matrix)
    addu $a0, $s2, $zero
    lui $a2, %hi(odin_lance_work)
    lw $a2, %lo(odin_lance_work)($a2)
    addu $a1, $s0, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal MakeMatrixRelative
     addiu $a2, $a2, 0x18
    lui $a0, %hi(odin_lance_work)
    lw $a0, %lo(odin_lance_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(odin_lance_work)
    lw $a0, %lo(odin_lance_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $s0, %hi(odin_lance_trail_ends)
    addiu $s0, $s0, %lo(odin_lance_trail_ends)
    lui $a2, %hi(odin_lance_work)
    lw $a2, %lo(odin_lance_work)($a2)
    addu $a0, $s0, $zero
    addiu $a1, $a2, 0x8
    jal RotTrans
     addiu $a2, $a2, 0x40
    addiu $a0, $s0, 0x8
    lui $a2, %hi(odin_lance_work)
    lw $a2, %lo(odin_lance_work)($a2)
    lui $v0, %hi(odin_lance_trail_side)
    lw $v0, %lo(odin_lance_trail_side)($v0)
    lhu $v1, 0x8($a2)
    sll $v0, $v0, 4
    lui $at, %hi(odin_lance_trail_edges)
    addiu $at, $at, %lo(odin_lance_trail_edges)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v1, 0xC($a2)
    addiu $a1, $a2, 0x8
    lui $at, %hi(D_801F3536)
    addiu $at, $at, %lo(D_801F3536)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v1, 0x10($a2)
    nop
    lui $at, %hi(D_801F3538)
    addiu $at, $at, %lo(D_801F3538)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal RotTrans
     addiu $a2, $a2, 0x40
    lui $v1, %hi(odin_lance_work)
    lw $v1, %lo(odin_lance_work)($v1)
    lui $a0, %hi(odin_lance_trail_side)
    lw $a0, %lo(odin_lance_trail_side)($a0)
    lhu $v0, 0x8($v1)
    sll $a1, $a0, 4
    lui $at, %hi(D_801F353C)
    addiu $at, $at, %lo(D_801F353C)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lhu $v0, 0xC($v1)
    nop
    lui $at, %hi(D_801F353E)
    addiu $at, $at, %lo(D_801F353E)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lhu $v0, 0x10($v1)
    lui $v1, %hi(odin_lance_trail_begun)
    lw $v1, %lo(odin_lance_trail_begun)($v1)
    xori $a0, $a0, 0x1
    lui $at, %hi(odin_lance_trail_side)
    sw $a0, %lo(odin_lance_trail_side)($at)
    lui $at, %hi(D_801F3540)
    addiu $at, $at, %lo(D_801F3540)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    beq $v1, $zero, .L801B5A2C
     nop
    jal SetRotMatrix
     addu $a0, $s2, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    lui $a2, %hi(odin_lance_trail_edges)
    addiu $a2, $a2, %lo(odin_lance_trail_edges)
    addiu $v0, $a2, 0x8
    lui $a3, %hi(odin_lance_trail_side)
    lw $a3, %lo(odin_lance_trail_side)($a3)
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    lui $v1, %hi(odin_lance_work)
    lw $v1, %lo(odin_lance_work)($v1)
    sll $a1, $a3, 4
    addu $a0, $a1, $a2
    addu $a1, $a1, $v0
    xori $a3, $a3, 0x1
    sll $a3, $a3, 4
    addu $a2, $a3, $a2
    addu $a3, $a3, $v0
    addiu $v0, $s0, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s0, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $v1, 0x3C
    addiu $v1, $v1, 0x40
    sw $v0, 0x20($sp)
    jal RotAverage4
     sw $v1, 0x24($sp)
    lui $a0, %hi(odin_lance_work)
    lw $a0, %lo(odin_lance_work)($a0)
    nop
    sw $v0, 0x38($a0)
    lw $v0, 0x40($a0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B5A2C
     lui $v1, 0x3A40
    ori $v1, $v1, 0x80
    lui $v0, 0x800
    sw $v0, 0x0($s0)
    lui $v0, 0x3A00
    addu $a1, $s0, $zero
    sw $v0, 0xC($s0)
    sw $v0, 0x4($s0)
    sw $v1, 0x1C($s0)
    sw $v1, 0x14($s0)
    lw $a0, 0x38($a0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0x24
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B5A2C:
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(odin_lance_trail_begun)
    sw $v0, %lo(odin_lance_trail_begun)($at)
    bne $v1, $zero, .L801B5A58
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B5A58:
    lw $ra, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_odin1 801B5A74 MoveOdinLanceRider
# WHAT IT DOES: Brings Odin on his horse in, for 239 frames.
# HOW: The battle is told where he comes and how he stands. He rides down and forward and gets visible in 30 frames. After 150 more he stands still
#      for 35, and in the end the battle is told that he goes.
# Entry: nothing; the running task counts the frames. Exit: the summon's place and how clear it is.
.section .text.MoveOdinLanceRider, "ax", @progbits
.globl MoveOdinLanceRider
MoveOdinLanceRider:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s3, %hi(D_80153BB8)
    addiu $s3, $s3, %lo(D_80153BB8)
    sw $ra, 0x20($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B5CF4
     sw $s0, 0x10($sp)
    lh $s1, 0x2($s2)
    nop
    bne $s1, $zero, .L801B5B70
     slti $v0, $s1, 0x1E
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    lui $a0, %hi(odin_lance_summon_matrix)
    addiu $a0, $a0, %lo(odin_lance_summon_matrix)
    lui $a1, %hi(odin_lance_rider_place)
    addiu $a1, $a1, %lo(odin_lance_rider_place)
    lui $a2, %hi(odin_lance_rider_work)
    lw $a2, %lo(odin_lance_rider_work)($a2)
    jal ApplyMatrixSV
     addu $s0, $v0, $zero
    lui $a0, %hi(odin_lance_rider_work)
    lw $a0, %lo(odin_lance_rider_work)($a0)
    lui $v0, %hi(D_801DD634)
    lhu $v0, %lo(D_801DD634)($v0)
    lhu $v1, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lui $v0, %hi(D_801DD638)
    lhu $v0, %lo(D_801DD638)($v0)
    lhu $v1, 0x2($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lui $v0, %hi(D_801DD63C)
    lhu $v0, %lo(D_801DD63C)($v0)
    lhu $v1, 0x4($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lui $v0, %hi(D_801DD61A)
    lhu $v0, %lo(D_801DD61A)($v0)
    nop
    addiu $v0, $v0, 0x800
    sh $v0, 0x10($s0)
    lui $at, %hi(D_80153BE2)
    sb $zero, %lo(D_80153BE2)($at)
    lui $at, %hi(D_80153BE1)
    sb $zero, %lo(D_80153BE1)($at)
    lui $at, %hi(D_80153BE0)
    sb $zero, %lo(D_80153BE0)($at)
    slti $v0, $s1, 0x1E
.L801B5B70:
    beq $v0, $zero, .L801B5BE4
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    addiu $a0, $s1, 0x1
    sll $a0, $a0, 12
    mult $a0, $v0
    lui $a1, %hi(D_801F2AE6)
    addiu $a1, $a1, %lo(D_801F2AE6)
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_801F2AE8)
    lhu $v1, %lo(D_801F2AE8)($v1)
    addiu $v0, $v0, 0x21
    addiu $v1, $v1, 0x64
    sh $v0, 0x0($a1)
    lui $at, %hi(D_801F2AE8)
    sh $v1, %lo(D_801F2AE8)($at)
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 4
    sra $a0, $a0, 31
    subu $v0, $v0, $a0
    sll $v0, $v0, 12
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    lui $at, %hi(D_80153BCC)
    sh $v0, %lo(D_80153BCC)($at)
    j .L801B5C74
     nop
.L801B5BE4:
    addiu $s1, $s1, -0x1E
    slti $v0, $s1, 0x96
    bne $v0, $zero, .L801B5C74
     addiu $s1, $s1, -0x96
    slti $v0, $s1, 0x23
    beq $v0, $zero, .L801B5C28
     nop
    bne $s1, $zero, .L801B5C74
     nop
    lui $v0, %hi(D_80153BDD)
    lbu $v0, %lo(D_80153BDD)($v0)
    nop
    ori $v0, $v0, 0x2
    lui $at, %hi(D_80153BDD)
    sb $v0, %lo(D_80153BDD)($at)
    j .L801B5C74
     nop
.L801B5C28:
    addiu $s1, $s1, -0x23
    slti $v0, $s1, 0x28
    beq $v0, $zero, .L801B5C74
     nop
    bne $s1, $zero, .L801B5C5C
     ori $v0, $zero, 0x18
    lui $v0, %hi(D_80153BDD)
    lbu $v0, %lo(D_80153BDD)($v0)
    nop
    andi $v0, $v0, 0xFD
    lui $at, %hi(D_80153BDD)
    sb $v0, %lo(D_80153BDD)($at)
    ori $v0, $zero, 0x18
.L801B5C5C:
    bne $s1, $v0, .L801B5C74
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B5C74:
    lui $a0, %hi(odin_lance_summon_matrix)
    addiu $a0, $a0, %lo(odin_lance_summon_matrix)
    lui $a2, %hi(odin_lance_rider_work)
    lw $a2, %lo(odin_lance_rider_work)($a2)
    lui $a1, %hi(odin_lance_rider_place)
    addiu $a1, $a1, %lo(odin_lance_rider_place)
    jal ApplyMatrixSV
     nop
    lui $a0, %hi(odin_lance_rider_work)
    lw $a0, %lo(odin_lance_rider_work)($a0)
    lui $v0, %hi(D_801DD634)
    lhu $v0, %lo(D_801DD634)($v0)
    lhu $v1, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x168($s3)
    lui $v0, %hi(D_801DD638)
    lhu $v0, %lo(D_801DD638)($v0)
    lhu $v1, 0x2($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x16A($s3)
    lui $v0, %hi(D_801DD63C)
    lhu $v0, %lo(D_801DD63C)($v0)
    lhu $v1, 0x4($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x16C($s3)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B5CF4:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
