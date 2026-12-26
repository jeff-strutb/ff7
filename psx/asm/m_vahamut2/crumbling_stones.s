# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut2 801B3904 RunNeoBahamutCrumblingStone
# WHAT IT DOES: Draws one stone that falls from the piece of ground.
# HOW: It tumbles and falls faster and faster for 20 frames and fades out in five more. When it reaches the ground it is gone. A stone that comes
#      from high up is darker from the beginning.
# Entry: nothing; the running task holds place, step, turn, size and shade. Exit: the packet pointer moves on.
.section .text.RunNeoBahamutCrumblingStone, "ax", @progbits
.globl RunNeoBahamutCrumblingStone
RunNeoBahamutCrumblingStone:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B3954
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801EF1B0)
    sw $v0, %lo(D_801EF1B0)($at)
    lui $at, %hi(D_801EF1B6)
    sh $zero, %lo(D_801EF1B6)($at)
    j .L801B3994
     nop
.L801B3954:
    addiu $v1, $v1, -0x14
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B3B20
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $v0, $zero, 0x88
    sra $v1, $v1, 31
    lui $at, %hi(D_801EF1B0)
    sw $v0, %lo(D_801EF1B0)($at)
    mfhi $v0
    sra $v0, $v0, 1
    subu $a1, $v0, $v1
    lui $at, %hi(D_801EF1B6)
    sh $a1, %lo(D_801EF1B6)($at)
.L801B3994:
    lh $a2, 0x1A($s0)
    nop
    beq $a2, $zero, .L801B39D0
     ori $v1, $zero, 0x1000
    lui $a0, %hi(D_801EF1B6)
    addiu $a0, $a0, %lo(D_801EF1B6)
    lh $v0, 0x0($a0)
    nop
    subu $a1, $v1, $v0
    subu $v0, $v1, $a2
    mult $a1, $v0
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x0($a0)
.L801B39D0:
    lui $a0, %hi(crumbling_stone_work)
    lw $a0, %lo(crumbling_stone_work)($a0)
    lbu $v0, 0x14($s0)
    nop
    sh $v0, 0x0($a0)
    lbu $v0, 0x15($s0)
    nop
    sh $v0, 0x2($a0)
    lbu $v0, 0x16($s0)
    addiu $a1, $a0, 0x18
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lui $v0, %hi(crumbling_stone_work)
    lw $v0, %lo(crumbling_stone_work)($v0)
    lh $v1, 0x4($s0)
    nop
    sw $v1, 0x2C($v0)
    lh $v1, 0x6($s0)
    nop
    sw $v1, 0x30($v0)
    lh $v1, 0x8($s0)
    addiu $a0, $v0, 0x18
    sw $v1, 0x34($v0)
    lh $v1, 0x18($s0)
    addiu $a1, $v0, 0x8
    sw $v1, 0x10($v0)
    sw $v1, 0xC($v0)
    jal ScaleMatrix
     sw $v1, 0x8($v0)
    lui $a1, %hi(crumbling_stone_work)
    lw $a1, %lo(crumbling_stone_work)($a1)
    lui $a0, %hi(neo_bahamut_view)
    addiu $a0, $a0, %lo(neo_bahamut_view)
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(crumbling_stone_work)
    lw $a0, %lo(crumbling_stone_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(crumbling_stone_work)
    lw $a0, %lo(crumbling_stone_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(crumbling_stone_request)
    addiu $a0, $a0, %lo(crumbling_stone_request)
    ori $a2, $zero, 0xC
    lh $v0, 0x0($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(stone_models)
    addiu $at, $at, %lo(stone_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B3B70
     nop
    lhu $v0, 0x2($s0)
    lhu $v1, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $a1, 0xE($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    lhu $v0, 0x6($s0)
    addu $v1, $v1, $a0
    sh $v1, 0x4($s0)
    addu $v0, $v0, $a1
    sh $v0, 0x6($s0)
    sll $v0, $v0, 16
    blez $v0, .L801B3B2C
     nop
.L801B3B20:
    addiu $v0, $zero, -0x1
    j .L801B3B70
     sh $v0, 0x0($s0)
.L801B3B2C:
    lhu $v0, 0x8($s0)
    lhu $v1, 0x10($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lhu $v0, 0xE($s0)
    lbu $v1, 0x14($s0)
    addiu $v0, $v0, 0x32
    sh $v0, 0xE($s0)
    lbu $v0, 0x15($s0)
    addiu $v1, $v1, 0x8
    sb $v1, 0x14($s0)
    lbu $v1, 0x16($s0)
    addiu $v0, $v0, 0x20
    addiu $v1, $v1, 0x30
    sb $v0, 0x15($s0)
    sb $v1, 0x16($s0)
.L801B3B70:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut2 801B3B84 StartNeoBahamutCrumblingStones
# WHAT IT DOES: Lets stones crumble from the piece of ground while it rises.
# HOW: Five in each frame for the first 25 frames, none for 20, then one in each frame for 75 while it climbs. They start on a cone that goes
#      up from the middle to the rim, at the height the piece of ground has reached.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartNeoBahamutCrumblingStones, "ax", @progbits
.globl StartNeoBahamutCrumblingStones
StartNeoBahamutCrumblingStones:
    addiu $sp, $sp, -0x48
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x40($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3E20
     addu $s6, $v0, $v1
    lh $v1, 0x2($s6)
    nop
    slti $v0, $v1, 0x19
    beq $v0, $zero, .L801B3C00
     addu $a0, $v1, $zero
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $s4, $v1, $v0
    ori $s5, $zero, 0x5
    j .L801B3C48
     addu $s7, $zero, $zero
.L801B3C00:
    addiu $v1, $v1, -0x19
    slti $v0, $v1, 0x14
    bne $v0, $zero, .L801B3E1C
     addiu $v0, $a0, 0x1
    addiu $v1, $v1, -0x14
    slti $v0, $v1, 0x4B
    bne $v0, $zero, .L801B3C2C
     sll $v0, $v1, 1
    addiu $v0, $zero, -0x1
    j .L801B3E20
     sh $v0, 0x0($s6)
.L801B3C2C:
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $s4, $zero, $v0
    ori $s5, $zero, 0x1
    ori $s7, $zero, 0x200
.L801B3C48:
    beq $s5, $zero, .L801B3E10
     addu $s3, $zero, $zero
.L801B3C50:
    lui $a0, %hi(RunNeoBahamutCrumblingStone)
    addiu $a0, $a0, %lo(RunNeoBahamutCrumblingStone)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s2, $v0, $v1
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x0($s2)
    andi $s1, $v0, 0xFFF
    jal rsin
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(crumbling_stone_place)
    lw $v0, %lo(crumbling_stone_place)($v0)
    srl $v1, $v1, 7
    jal rcos
     sh $v1, 0x0($v0)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(crumbling_stone_place)
    lw $v0, %lo(crumbling_stone_place)($v0)
    srl $v1, $v1, 7
    jal func_80042DA8
     sh $v1, 0x4($v0)
    lui $a0, %hi(crumbling_stone_place)
    lw $a0, %lo(crumbling_stone_place)($a0)
    nop
    lh $v1, 0x0($a0)
    andi $s1, $v0, 0xFFF
    mult $v1, $s1
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    sra $v0, $v0, 12
    addu $v0, $s4, $v0
    sh $v0, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x4($s2)
    lh $v0, 0x4($a0)
    nop
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x8($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $a1, $v0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $s0, $v1, $a1
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v1, $v1, 3
    addu $v1, $v1, $s0
    sll $v1, $v1, 2
    jal rsin
     subu $s0, $v0, $v1
    mult $s0, $v0
    addu $a0, $s1, $zero
    sh $zero, 0xE($s2)
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0xC($s2)
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x10($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B3DDC
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0xFF
.L801B3DDC:
    sra $v0, $v0, 8
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x100
    jal func_80042DA8
     sh $v0, 0x18($s2)
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    sw $v0, 0x14($s2)
    slt $v0, $s3, $s5
    bne $v0, $zero, .L801B3C50
     sh $s7, 0x1A($s2)
.L801B3E10:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
.L801B3E1C:
    sh $v0, 0x2($s6)
.L801B3E20:
    lw $ra, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
