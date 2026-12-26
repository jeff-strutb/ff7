# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut0 801B4C74 BlackenBahamutZeroViewTask
# WHAT IT DOES: Keeps the screen black behind the sky for 70 frames.
# HOW: A black rectangle, one for each of the two pictures.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.BlackenBahamutZeroViewTask, "ax", @progbits
.globl BlackenBahamutZeroViewTask
BlackenBahamutZeroViewTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a1, %hi(black_view_side)
    lw $a1, %lo(black_view_side)($a1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    sll $a1, $a1, 4
    lui $v0, %hi(black_view_packets)
    addiu $v0, $v0, %lo(black_view_packets)
    addiu $a0, $a0, 0x406C
    jal AddPrim
     addu $a1, $a1, $v0
    lui $v0, %hi(black_view_side)
    lw $v0, %lo(black_view_side)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    xori $v0, $v0, 0x1
    lui $at, %hi(black_view_side)
    sw $v0, %lo(black_view_side)($at)
    bne $v1, $zero, .L801B4D0C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x46
    bne $v0, $zero, .L801B4D0C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B4D0C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut0 801B4D20 DrawBahamutZeroSkyTask
# WHAT IT DOES: Draws the sky's two layers and lets them burst open.
# HOW: For 40 frames they slide slowly. In the next 15 they grow by three eighths, turn, each at its own speed, and their points go over to
#      another shape.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroSkyTask, "ax", @progbits
.globl DrawBahamutZeroSkyTask
DrawBahamutZeroSkyTask:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B4DC8
     nop
    lui $a1, %hi(D_801C1684)
    addiu $a1, $a1, %lo(D_801C1684)
    lw $v0, 0x0($a1)
    addiu $a1, $a1, -0x8
    lui $v1, %hi(D_801C1688)
    lw $v1, %lo(D_801C1688)($v1)
    lui $a0, %hi(D_801C1690)
    lw $a0, %lo(D_801C1690)($a0)
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sll $a0, $a0, 2
    lui $at, %hi(sky_layer_a_request)
    sw $v0, %lo(sky_layer_a_request)($at)
    lui $v0, %hi(D_801C1694)
    lw $v0, %lo(D_801C1694)($v0)
    addu $a0, $a0, $a1
    lui $at, %hi(sky_layer_b_request)
    sw $v1, %lo(sky_layer_b_request)($at)
    lui $at, %hi(sky_layer_ways)
    sw $a0, %lo(sky_layer_ways)($at)
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lui $at, %hi(D_801FD10C)
    sw $v0, %lo(D_801FD10C)($at)
.L801B4DC8:
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x28
    beq $v0, $zero, .L801B4E58
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $s1, $zero, $zero
    ori $v0, $zero, 0x1000
    sra $v1, $v1, 31
    lui $at, %hi(D_801FCF1C)
    sw $v0, %lo(D_801FCF1C)($at)
    lui $at, %hi(D_801FCF3C)
    sw $v0, %lo(D_801FCF3C)($at)
    mfhi $v0
    sra $v0, $v0, 4
    subu $s0, $v0, $v1
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    sra $v1, $v0, 12
    addiu $v1, $v1, -0x28
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x100
    lui $at, %hi(D_801FCF14)
    sw $v1, %lo(D_801FCF14)($at)
    lui $at, %hi(D_801FCF18)
    sw $v0, %lo(D_801FCF18)($at)
    lui $at, %hi(D_801FCF34)
    sw $v1, %lo(D_801FCF34)($at)
    lui $at, %hi(D_801FCF38)
    sw $v0, %lo(D_801FCF38)($at)
    j .L801B4F44
     ori $s2, $zero, 0x1000
.L801B4E58:
    addiu $v1, $v1, -0x28
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B4F38
     nop
    bne $v1, $zero, .L801B4EA8
     addiu $a1, $zero, -0x2F0
    addiu $v0, $zero, -0x128
    lui $at, %hi(D_801FCF38)
    sw $v0, %lo(D_801FCF38)($at)
    lui $at, %hi(D_801FCF18)
    sw $v0, %lo(D_801FCF18)($at)
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_801FCF34)
    sw $zero, %lo(D_801FCF34)($at)
    lui $at, %hi(D_801FCF14)
    sw $zero, %lo(D_801FCF14)($at)
    lui $at, %hi(D_801FCF3C)
    sw $v0, %lo(D_801FCF3C)($at)
    lui $at, %hi(D_801FCF1C)
    sw $v0, %lo(D_801FCF1C)($at)
.L801B4EA8:
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $s0, $v0, $v1
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 9
    sra $v0, $v0, 12
    addiu $s2, $v0, 0x1000
    jal EaseBahamutZeroProgress
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v0, $v0, 11
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x400
    lui $at, %hi(sky_layer_a_turn)
    sh $v0, %lo(sky_layer_a_turn)($at)
    jal EaseBahamutZeroProgress
     addiu $a1, $zero, -0x2F0
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 9
    sra $v1, $v1, 12
    addiu $v1, $v1, 0x400
    lui $at, %hi(sky_layer_b_turn)
    sh $v1, %lo(sky_layer_b_turn)($at)
    jal EaseBahamutZeroProgress
     ori $a1, $zero, 0x3FF
    j .L801B4F44
     addu $s1, $v0, $zero
.L801B4F38:
    addiu $v0, $zero, -0x1
    j .L801B5074
     sh $v0, 0x0($s3)
.L801B4F44:
    lui $a0, %hi(sky_layer_a_turn)
    addiu $a0, $a0, %lo(sky_layer_a_turn)
    lui $s0, %hi(sky_layer_a_matrix)
    addiu $s0, $s0, %lo(sky_layer_a_matrix)
    lui $v0, %hi(sky_layer_scale)
    lw $v0, %lo(sky_layer_scale)($v0)
    addu $a1, $s0, $zero
    sw $s2, 0x8($v0)
    sw $s2, 0x4($v0)
    jal RotMatrixYXZ
     sw $s2, 0x0($v0)
    lui $a1, %hi(sky_layer_scale)
    lw $a1, %lo(sky_layer_scale)($a1)
    jal ScaleMatrix
     addu $a0, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(sky_layer_a_request)
    addiu $a0, $a0, %lo(sky_layer_a_request)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $v0, %hi(sky_layer_ways)
    lw $v0, %lo(sky_layer_ways)($v0)
    addu $a2, $zero, $zero
    sw $s1, 0x14($sp)
    addiu $a1, $a1, 0x406C
    jal DrawBahamutZeroMovingMesh
     sw $v0, 0x10($sp)
    lui $a0, %hi(sky_layer_b_turn)
    addiu $a0, $a0, %lo(sky_layer_b_turn)
    lui $s0, %hi(sky_layer_b_matrix)
    addiu $s0, $s0, %lo(sky_layer_b_matrix)
    lui $v1, %hi(sky_layer_scale)
    lw $v1, %lo(sky_layer_scale)($v1)
    addu $a1, $s0, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    sw $s2, 0x8($v1)
    sw $s2, 0x4($v1)
    jal RotMatrixYXZ
     sw $s2, 0x0($v1)
    lui $a1, %hi(sky_layer_scale)
    lw $a1, %lo(sky_layer_scale)($a1)
    jal ScaleMatrix
     addu $a0, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(sky_layer_b_request)
    addiu $a0, $a0, %lo(sky_layer_b_request)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $v0, %hi(D_801FD10C)
    lw $v0, %lo(D_801FD10C)($v0)
    addu $a2, $zero, $zero
    sw $s1, 0x14($sp)
    addiu $a1, $a1, 0x406C
    jal DrawBahamutZeroMovingMesh
     sw $v0, 0x10($sp)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B5074
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B5074:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_vahamut0 801B5094 DrawBahamutZeroSkyGlintTask
# WHAT IT DOES: Lets a glint flash in the sky.
# HOW: Waits for ten frames. Then a flat model that turns grows for five frames and gets smaller for five.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroSkyGlintTask, "ax", @progbits
.globl DrawBahamutZeroSkyGlintTask
DrawBahamutZeroSkyGlintTask:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B50E8
     nop
    lui $v1, %hi(D_801C168C)
    addiu $v1, $v1, %lo(D_801C168C)
    lw $v0, 0x0($v1)
    addiu $v1, $v1, -0x10
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lui $at, %hi(sky_glint_request)
    sw $v0, %lo(sky_glint_request)($at)
.L801B50E8:
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B5118
     addu $a0, $v1, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B528C
     addiu $v0, $a0, 0x1
    j .L801B528C
     sh $v0, 0x2($s0)
.L801B5118:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B514C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v1, $v0, $v1
    j .L801B5190
     sll $v0, $v1, 10
.L801B514C:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L801B5168
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B528C
     sh $v0, 0x0($s0)
.L801B5168:
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v1, $v0, $v1
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    sll $v0, $v0, 10
.L801B5190:
    lui $v1, %hi(sky_glint_work)
    lw $v1, %lo(sky_glint_work)($v1)
    sra $v0, $v0, 12
    sw $v0, 0x10($v1)
    sw $v0, 0xC($v1)
    sw $v0, 0x8($v1)
    lui $v0, 0x6666
    lh $v1, 0x2($s0)
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $a0, %hi(sky_glint_work)
    lw $a0, %lo(sky_glint_work)($a0)
    nop
    addiu $a1, $a0, 0x18
    sra $v1, $v1, 31
    sh $zero, 0x0($a0)
    sh $zero, 0x2($a0)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v0, $v0, 3
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lui $v1, %hi(sky_glint_work)
    lw $v1, %lo(sky_glint_work)($v1)
    addiu $v0, $zero, -0x128
    addiu $a0, $v1, 0x18
    addiu $a1, $v1, 0x8
    sw $v0, 0x30($v1)
    ori $v0, $zero, 0x1000
    sw $zero, 0x2C($v1)
    jal ScaleMatrix
     sw $v0, 0x34($v1)
    lui $a0, %hi(sky_glint_work)
    lw $a0, %lo(sky_glint_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(sky_glint_work)
    lw $a0, %lo(sky_glint_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(sky_glint_request)
    addiu $a0, $a0, %lo(sky_glint_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4068
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B528C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B528C:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_vahamut0 801B52A0 DrawBahamutZeroSkyGlowTask
# WHAT IT DOES: Draws the light in the middle of the sky that comes nearer.
# HOW: A flat model that grows for 45 frames, slowly at first.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroSkyGlowTask, "ax", @progbits
.globl DrawBahamutZeroSkyGlowTask
DrawBahamutZeroSkyGlowTask:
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
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x2D
    beq $v0, $zero, .L801B5338
     lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    sll $v0, $a0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x2F0
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 5
    sra $v0, $v0, 31
    jal EaseBahamutZeroProgress
     subu $a0, $a0, $v0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 5
    sra $v1, $v1, 12
    addiu $v1, $v1, 0x10
    lui $at, %hi(D_801FCF78)
    sh $v1, %lo(D_801FCF78)($at)
    lui $at, %hi(D_801FCF70)
    sh $v1, %lo(D_801FCF70)($at)
    lui $at, %hi(sky_glow_matrix)
    sh $v1, %lo(sky_glow_matrix)($at)
    j .L801B5344
     nop
.L801B5338:
    addiu $v0, $zero, -0x1
    j .L801B53A8
     sh $v0, 0x0($s1)
.L801B5344:
    lui $s0, %hi(sky_glow_matrix)
    addiu $s0, $s0, %lo(sky_glow_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(sky_glow_request)
    addiu $a0, $a0, %lo(sky_glow_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4068
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B53A8
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B53A8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
