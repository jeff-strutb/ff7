# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_queir 801B19EC DrawQuake2BreakingGround
# WHAT IT DOES: Runs the ground that rises under several targets and then breaks.
# HOW: The model grows for 24 frames and throws up four stones in each. At frame 32 the targets are hit, and from then on the pieces are drawn in
#      place of the model. It ends at frame 74.
# Entry: nothing; the running task holds place, radius and growth. Exit: the packet pointer moves on.
.section .text.DrawQuake2BreakingGround, "ax", @progbits
.globl DrawQuake2BreakingGround
DrawQuake2BreakingGround:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x20
    beq $v0, $zero, .L801B1B90
     addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x18
    sh $zero, 0x14($sp)
    sh $zero, 0x12($sp)
    jal RotMatrix
     sh $zero, 0x10($sp)
    lh $v0, 0x4($s3)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s3)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s3)
    lui $a0, 0x44FC
    sw $v0, 0x34($sp)
    lh $v1, 0x12($s3)
    ori $a0, $a0, 0x3A35
    sll $v1, $v1, 12
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 9
    subu $s1, $v0, $v1
    bltz $s1, .L801B1AAC
     addu $a0, $s1, $zero
    slti $v0, $a0, 0x1001
    bne $v0, $zero, .L801B1AB0
     nop
    j .L801B1AB0
     ori $a0, $zero, 0x1000
.L801B1AAC:
    addu $a0, $zero, $zero
.L801B1AB0:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x18
    beq $v0, $zero, .L801B1AEC
     addu $s1, $a0, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1AF0
     addiu $s0, $sp, 0x18
    lhu $v0, 0x12($s3)
    lhu $v1, 0x14($s3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x12($s3)
.L801B1AEC:
    addiu $s0, $sp, 0x18
.L801B1AF0:
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x38
    sw $s1, 0x40($sp)
    sw $s1, 0x3C($sp)
    jal ScaleMatrix
     sw $s1, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(quake2_packet)
    lw $a3, %lo(quake2_packet)($a3)
    lui $v0, %hi(quake2_ground_model)
    addiu $v0, $v0, %lo(quake2_ground_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    j .L801B1C58
     nop
.L801B1B90:
    lui $v0, %hi(quake2_ground_model)
    addiu $v0, $v0, %lo(quake2_ground_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(quake2_packet)
    lw $v1, %lo(quake2_packet)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    lui $a1, %hi(battle_camera_matrix)
    addiu $a1, $a1, %lo(battle_camera_matrix)
    lui $a0, 0x1F80
    ori $a0, $a0, 0x28
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    sw $v0, 0x0($a0)
    sw $v1, 0x4($a0)
    lw $v0, 0x8($a1)
    lw $v1, 0xC($a1)
    sw $v0, 0x8($a0)
    sw $v1, 0xC($a0)
    lw $v0, 0x10($a1)
    lw $v1, 0x14($a1)
    sw $v0, 0x10($a0)
    sw $v1, 0x14($a0)
    lw $v0, 0x18($a1)
    lw $v1, 0x1C($a1)
    sw $v0, 0x18($a0)
    sw $v1, 0x1C($a0)
    lui $a1, 0x1F80
    ori $a1, $a1, 0x88
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lh $a1, 0x2($s3)
    lui $a0, 0x1F80
    jal DrawQuake2Pieces
     addiu $a1, $a1, -0x1C
.L801B1C58:
    lui $at, %hi(quake2_packet)
    sw $v0, %lo(quake2_packet)($at)
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x4A
    bne $v0, $zero, .L801B1C78
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1C78:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1ED8
     ori $v0, $zero, 0x20
    lh $v1, 0x2($s3)
    nop
    bne $v1, $v0, .L801B1CD4
     nop
    addu $s1, $zero, $zero
    ori $s0, $zero, 0x1
.L801B1CA4:
    lui $v1, %hi(quake2_targets)
    lw $v1, %lo(quake2_targets)($v1)
    sllv $v0, $s0, $s1
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B1CC4
     nop
    jal ShowTargetHit
     addu $a0, $s1, $zero
.L801B1CC4:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B1CA4
     nop
.L801B1CD4:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x18
    beq $v0, $zero, .L801B1ED8
     nop
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B1D10
     addu $s4, $zero, $zero
    addiu $v0, $v1, 0x3
.L801B1D10:
    sra $s5, $v0, 2
    sll $v0, $s5, 2
    subu $s5, $v1, $v0
.L801B1D1C:
    lui $a0, %hi(DrawQuake2Stone)
    addiu $a0, $a0, %lo(DrawQuake2Stone)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $s1, 0x12($s3)
    jal func_80042DA8
     addu $s2, $v0, $v1
    sll $s0, $s1, 1
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B1D58
     nop
    break 7
.L801B1D58:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B1D70
     lui $at, 0x8000
    bne $v0, $at, .L801B1D70
     nop
    break 6
.L801B1D70:
    mfhi $v1
    lhu $v0, 0x4($s3)
    nop
    addu $v0, $v0, $v1
    subu $v0, $v0, $s1
    jal func_80042DA8
     sh $v0, 0x4($s2)
    lhu $v1, 0x12($s3)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 19
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1DAC
     nop
    break 7
.L801B1DAC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1DC4
     lui $at, 0x8000
    bne $v0, $at, .L801B1DC4
     nop
    break 6
.L801B1DC4:
    mfhi $v1
    lhu $v0, 0x6($s3)
    nop
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x6($s2)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B1DEC
     nop
    break 7
.L801B1DEC:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B1E04
     lui $at, 0x8000
    bne $v0, $at, .L801B1E04
     nop
    break 6
.L801B1E04:
    mfhi $a0
    addu $v0, $s5, $s4
    andi $v0, $v0, 0x3
    lhu $v1, 0x8($s3)
    sll $v0, $v0, 5
    sh $v0, 0x12($s2)
    addu $v1, $v1, $a0
    subu $v1, $v1, $s1
    jal func_80042DA8
     sh $v1, 0x8($s2)
    bgez $v0, .L801B1E38
     addu $v1, $v0, $zero
    addiu $v1, $v0, 0x3
.L801B1E38:
    sra $v1, $v1, 2
    sll $v1, $v1, 2
    subu $v1, $v0, $v1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 6
    addu $v0, $v0, $v1
    addiu $v0, $v0, 0x800
    sh $v0, 0x14($s2)
    lhu $v0, 0x2($s3)
    lhu $v1, 0x12($s2)
    sll $v0, $v0, 1
    addiu $v0, $v0, -0x180
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x16($s2)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    addiu $s4, $s4, 0x1
    lhu $v1, 0x12($s2)
    lhu $a1, 0x2($s3)
    addiu $v1, $v1, 0x80
    sh $v1, 0x12($s2)
    sra $v1, $v0, 31
    addiu $a1, $a1, 0xC
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $v0, $v0, $a1
    sh $v0, 0x18($s2)
    slti $v0, $s4, 0x4
    bne $v0, $zero, .L801B1D1C
     nop
.L801B1ED8:
    lw $ra, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_queir 801B1F00 DrawQuake2RisingGround
# WHAT IT DOES: Runs the ground that rises under a single target and sinks again.
# HOW: The model grows for six frames, stays for twelve and gets smaller for six. The target is hit as it begins to sink.
# Entry: nothing; the running task holds place, radius and growth. Exit: the packet pointer moves on.
.section .text.DrawQuake2RisingGround, "ax", @progbits
.globl DrawQuake2RisingGround
DrawQuake2RisingGround:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x18
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    lui $a0, 0x44FC
    sw $v0, 0x34($sp)
    lh $v1, 0x12($s1)
    ori $a0, $a0, 0x3A35
    sll $v1, $v1, 12
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 9
    subu $s0, $v0, $v1
    bltz $s0, .L801B1FA4
     addu $a0, $s0, $zero
    slti $v0, $a0, 0x1001
    bne $v0, $zero, .L801B1FAC
     addu $s0, $a0, $zero
    j .L801B1FA8
     ori $a0, $zero, 0x1000
.L801B1FA4:
    addu $a0, $zero, $zero
.L801B1FA8:
    addu $s0, $a0, $zero
.L801B1FAC:
    addiu $a0, $sp, 0x18
    addiu $a1, $sp, 0x38
    sw $s0, 0x40($sp)
    sw $s0, 0x3C($sp)
    jal ScaleMatrix
     sw $s0, 0x38($sp)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B201C
     nop
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L801B1FFC
     nop
    lhu $v0, 0x12($s1)
    lhu $v1, 0x14($s1)
    j .L801B2018
     addu $v0, $v0, $v1
.L801B1FFC:
    slti $v0, $v1, 0x12
    bne $v0, $zero, .L801B201C
     nop
    lhu $v0, 0x12($s1)
    lhu $v1, 0x14($s1)
    nop
    subu $v0, $v0, $v1
.L801B2018:
    sh $v0, 0x12($s1)
.L801B201C:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(quake2_packet)
    lw $a3, %lo(quake2_packet)($a3)
    lui $v0, %hi(quake2_ground_model)
    addiu $v0, $v0, %lo(quake2_ground_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(quake2_packet)
    sw $v0, %lo(quake2_packet)($at)
    slti $v1, $v1, 0x18
    bne $v1, $zero, .L801B20BC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B20BC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2128
     ori $v0, $zero, 0x12
    lh $v1, 0x2($s1)
    nop
    bne $v1, $v0, .L801B2118
     nop
    addu $s0, $zero, $zero
    ori $s2, $zero, 0x1
.L801B20E8:
    lui $v1, %hi(quake2_targets)
    lw $v1, %lo(quake2_targets)($v1)
    sllv $v0, $s2, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B2108
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B2108:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B20E8
     nop
.L801B2118:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B2128:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
