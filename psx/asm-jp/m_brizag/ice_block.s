# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag 801B16B0 RunIce3Melt
# WHAT IT DOES: Draws the block of ice over a single target and strikes it.
# HOW: Clearer and clearer for eight frames and solid until frame 10, then its pieces are drawn in place of the model. The hit comes at frame 15.
#      From frame 23 on the stage gets light again. Ends at 33.
# Entry: nothing; the running task holds place and size. Exit: the packet pointer and the darkness of the stage.
.section .text.RunIce3Melt, "ax", @progbits
.globl RunIce3Melt
RunIce3Melt:
    addiu $sp, $sp, -0x58
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    jal SetFarColor
     addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xB
    beq $v0, $zero, .L801B1810
     addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    jal RotMatrix
     sh $zero, 0x14($sp)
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
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B17A4
     sll $v1, $v1, 9
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L801B17AC
     lui $a0, 0x1F80
.L801B17A4:
    addu $a1, $zero, $zero
    lui $a0, 0x1F80
.L801B17AC:
    ori $a2, $zero, 0xC
    lui $at, %hi(D_1F80000A)
    sh $a1, %lo(D_1F80000A)($at)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ice3_next_packet)
    lw $a3, %lo(ice3_next_packet)($a3)
    lui $v0, %hi(ice3_block_model)
    addiu $v0, $v0, %lo(ice3_block_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    j .L801B1904
     nop
.L801B1810:
    lui $v0, %hi(ice3_block_model)
    addiu $v0, $v0, %lo(ice3_block_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(ice3_next_packet)
    lw $v1, %lo(ice3_next_packet)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    lui $a1, %hi(battle_camera_matrix)
    addiu $a1, $a1, %lo(battle_camera_matrix)
    lui $a0, 0x1F80
    ori $a0, $a0, 0x2C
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
    lh $v0, 0x10($s1)
    nop
    lui $at, %hi(D_1F800074)
    sw $v0, %lo(D_1F800074)($at)
    lui $at, %hi(D_1F800070)
    sw $v0, %lo(D_1F800070)($at)
    lui $at, %hi(D_1F80006C)
    sw $v0, %lo(D_1F80006C)($at)
    lui $a1, 0x1F80
    ori $a1, $a1, 0xAC
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lh $a1, 0x2($s1)
    lui $a0, 0x1F80
    jal DrawIce3MeltBlock
     addiu $a1, $a1, -0x5
.L801B1904:
    lui $at, %hi(ice3_next_packet)
    sw $v0, %lo(ice3_next_packet)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x17
    bne $v0, $zero, .L801B1954
     ori $a1, $zero, 0x800
    addiu $v1, $v1, -0x17
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $v1, $zero, 0x800
    subu $v1, $v1, $v0
    addu $a1, $v1, $zero
    sll $v1, $v1, 16
    bgez $v1, .L801B1954
     nop
    addu $a1, $zero, $zero
.L801B1954:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x21
    bne $v0, $zero, .L801B1970
     addiu $v0, $zero, -0x1
    addu $a1, $zero, $zero
    sh $v0, 0x0($s1)
.L801B1970:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $at, %hi(stage_fade_level)
    sh $a1, %lo(stage_fade_level)($at)
    bne $v0, $zero, .L801B19E0
     ori $v0, $zero, 0xF
    lh $v1, 0x2($s1)
    nop
    bne $v1, $v0, .L801B19D0
     nop
    addu $s0, $zero, $zero
    ori $s2, $zero, 0x1
.L801B19A0:
    lui $v1, %hi(ice3_targets)
    lw $v1, %lo(ice3_targets)($v1)
    sllv $v0, $s2, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B19C0
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B19C0:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B19A0
     nop
.L801B19D0:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B19E0:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_brizag 801B19FC RunIce3Burst
# WHAT IT DOES: Draws the block of ice over several targets and strikes them.
# HOW: It comes in within two frames and bursts at once. The hit comes at frame 8. From frame 23 on the stage gets light again. Ends at 34.
# Entry: nothing; the running task holds place and size. Exit: the packet pointer and the darkness of the stage.
.section .text.RunIce3Burst, "ax", @progbits
.globl RunIce3Burst
RunIce3Burst:
    addiu $sp, $sp, -0x58
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    jal SetFarColor
     addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B1B5C
     addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    jal RotMatrix
     sh $zero, 0x14($sp)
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
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B1AF0
     sll $v1, $v1, 11
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L801B1AF8
     lui $a0, 0x1F80
.L801B1AF0:
    addu $a1, $zero, $zero
    lui $a0, 0x1F80
.L801B1AF8:
    ori $a2, $zero, 0xC
    lui $at, %hi(D_1F80000A)
    sh $a1, %lo(D_1F80000A)($at)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ice3_next_packet)
    lw $a3, %lo(ice3_next_packet)($a3)
    lui $v0, %hi(ice3_block_model)
    addiu $v0, $v0, %lo(ice3_block_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    j .L801B1C44
     nop
.L801B1B5C:
    lui $v0, %hi(ice3_block_model)
    addiu $v0, $v0, %lo(ice3_block_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(ice3_next_packet)
    lw $v1, %lo(ice3_next_packet)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    lui $a1, %hi(battle_camera_matrix)
    addiu $a1, $a1, %lo(battle_camera_matrix)
    lui $a0, 0x1F80
    ori $a0, $a0, 0x2C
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
    lh $v0, 0x10($s1)
    nop
    lui $at, %hi(D_1F800074)
    sw $v0, %lo(D_1F800074)($at)
    lui $at, %hi(D_1F800070)
    sw $v0, %lo(D_1F800070)($at)
    lui $at, %hi(D_1F80006C)
    sw $v0, %lo(D_1F80006C)($at)
    lui $a1, 0x1F80
    ori $a1, $a1, 0xAC
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lh $a1, 0x2($s1)
    lui $a0, 0x1F80
    jal DrawIce3BurstBlock
     addiu $a1, $a1, -0x2
.L801B1C44:
    lui $at, %hi(ice3_next_packet)
    sw $v0, %lo(ice3_next_packet)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x17
    bne $v0, $zero, .L801B1C94
     ori $a1, $zero, 0x800
    addiu $v1, $v1, -0x17
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $v1, $zero, 0x800
    subu $v1, $v1, $v0
    addu $a1, $v1, $zero
    sll $v1, $v1, 16
    bgez $v1, .L801B1C94
     nop
    addu $a1, $zero, $zero
.L801B1C94:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x22
    bne $v0, $zero, .L801B1CB0
     addiu $v0, $zero, -0x1
    addu $a1, $zero, $zero
    sh $v0, 0x0($s1)
.L801B1CB0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $at, %hi(stage_fade_level)
    sh $a1, %lo(stage_fade_level)($at)
    bne $v0, $zero, .L801B1D20
     ori $v0, $zero, 0x8
    lh $v1, 0x2($s1)
    nop
    bne $v1, $v0, .L801B1D10
     nop
    addu $s0, $zero, $zero
    ori $s2, $zero, 0x1
.L801B1CE0:
    lui $v1, %hi(ice3_targets)
    lw $v1, %lo(ice3_targets)($v1)
    sllv $v0, $s2, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B1D00
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B1D00:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B1CE0
     nop
.L801B1D10:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1D20:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
