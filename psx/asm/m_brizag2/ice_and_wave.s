# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag2 801B3844 RunIce3AllGroundIce
# WHAT IT DOES: Grows the ice over the ground and lets it break.
# HOW: It grows for 18 frames and stands until frame 36, then its pieces are drawn in place of the model. Ends at 50.
# Entry: nothing; the running task holds place, size and growth. Exit: the packet pointer moves on.
.section .text.RunIce3AllGroundIce, "ax", @progbits
.globl RunIce3AllGroundIce
RunIce3AllGroundIce:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s1, 0x4C($sp)
    addiu $s1, $sp, 0x18
    addu $a1, $s1, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s0, 0x48($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s0, $v1, $v0
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s0)
    addu $a0, $s1, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x10($s0)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    lui $v0, %hi(ice3_all_ground_model)
    addiu $v0, $v0, %lo(ice3_all_ground_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(ice3_all_next_packet)
    lw $v1, %lo(ice3_all_next_packet)($v1)
    lui $at, %hi(D_1F800010)
    sw $zero, %lo(D_1F800010)($at)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    jal SetFarColor
     addu $a2, $zero, $zero
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x24
    beq $v0, $zero, .L801B3968
     lui $a2, 0x1F80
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
    jal DrawIce3AllMesh
     addu $a1, $zero, $zero
    j .L801B3998
     nop
.L801B3968:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     ori $a2, $a2, 0x34
    lui $a0, 0x1F80
    lui $v0, %hi(ice3_all_ground_pieces)
    addiu $v0, $v0, %lo(ice3_all_ground_pieces)
    lui $at, %hi(D_1F80002C)
    sw $v0, %lo(D_1F80002C)($at)
    jal DrawIce3AllPieces
     addu $a1, $zero, $zero
.L801B3998:
    lui $at, %hi(ice3_all_next_packet)
    sw $v0, %lo(ice3_all_next_packet)($at)
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x32
    bne $v0, $zero, .L801B39B8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B39B8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3A04
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x12
    beq $v0, $zero, .L801B39F4
     nop
    lhu $v0, 0x10($s0)
    lhu $v1, 0x12($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($s0)
.L801B39F4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B3A04:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_brizag2 801B3A1C RunIce3AllBlock
# WHAT IT DOES: Lets the block of ice fall on the targets and break.
# HOW: It falls for two frames, then its pieces are drawn in place of the model. Ends at 16.
# Entry: nothing; the running task holds place, size, how far off its place the block is, and its speed. Exit: the packet pointer moves on.
.section .text.RunIce3AllBlock, "ax", @progbits
.globl RunIce3AllBlock
RunIce3AllBlock:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s1, 0x4C($sp)
    addiu $s1, $sp, 0x18
    addu $a1, $s1, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s0, 0x48($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s0, $v1, $v0
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s0)
    lh $v1, 0x14($s0)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s0)
    addu $a0, $s1, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x10($s0)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    lui $v0, %hi(ice3_all_block_model)
    addiu $v0, $v0, %lo(ice3_all_block_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(ice3_all_next_packet)
    lw $v1, %lo(ice3_all_next_packet)($v1)
    lui $at, %hi(D_1F800010)
    sw $zero, %lo(D_1F800010)($at)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    jal SetFarColor
     addu $a2, $zero, $zero
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B3B48
     lui $a2, 0x1F80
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
    jal DrawIce3AllMesh
     addu $a1, $zero, $zero
    j .L801B3B78
     nop
.L801B3B48:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     ori $a2, $a2, 0x34
    lui $a0, 0x1F80
    lui $v0, %hi(ice3_all_block_pieces)
    addiu $v0, $v0, %lo(ice3_all_block_pieces)
    lui $at, %hi(D_1F80002C)
    sw $v0, %lo(D_1F80002C)($at)
    jal DrawIce3AllPieces
     addu $a1, $zero, $zero
.L801B3B78:
    lui $at, %hi(ice3_all_next_packet)
    sw $v0, %lo(ice3_all_next_packet)($at)
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B3B98
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B3B98:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3BE4
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B3BD4
     nop
    lhu $v0, 0x14($s0)
    lhu $v1, 0x16($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s0)
.L801B3BD4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B3BE4:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_brizag2 801B3BFC RunIce3AllWave
# WHAT IT DOES: Draws the wave that runs out over the ground where the block broke.
# HOW: The model lies flat and grows with each frame. From frame 4 on it goes to black. Ends at 12.
# Entry: nothing; the running task holds place, size and growth. Exit: the packet pointer moves on.
.section .text.RunIce3AllWave, "ax", @progbits
.globl RunIce3AllWave
RunIce3AllWave:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    addiu $v0, $zero, -0x400
    sh $v0, 0x10($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrixYXZ
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x10($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(ice3_all_wave_model)
    addiu $v0, $v0, %lo(ice3_all_wave_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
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
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L801B3D04
     addu $a0, $zero, $zero
    addiu $v0, $v1, -0x4
    sll $v0, $v0, 9
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B3D04:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ice3_all_next_packet)
    lw $a3, %lo(ice3_all_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(ice3_all_next_packet)
    sw $v0, %lo(ice3_all_next_packet)($at)
    slti $v1, $v1, 0xC
    bne $v1, $zero, .L801B3D4C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B3D4C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3D7C
     nop
    lhu $v0, 0x10($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0x12($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x10($s1)
    sh $v1, 0x2($s1)
.L801B3D7C:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
