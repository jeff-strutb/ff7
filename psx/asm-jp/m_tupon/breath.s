# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tupon 801B2F4C DrawTyphonEyes
# WHAT IT DOES: Lets Typhon's two eyes light up.
# HOW: Draws one model at two places. It grows to half its size in three frames, then shrinks and fades in twelve.
# Entry: nothing; the running task has the two places in its place and its step. Exit: the packet pointer moves on.
.section .text.DrawTyphonEyes, "ax", @progbits
.globl DrawTyphonEyes
DrawTyphonEyes:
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
    nop
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L801B2FB8
     lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    sll $v0, $a0, 12
    mult $v0, $v1
    lui $at, %hi(D_801EDAFE)
    sh $zero, %lo(D_801EDAFE)($at)
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 11
    j .L801B300C
     sra $s0, $v0, 12
.L801B2FB8:
    addiu $a0, $a0, -0x3
    slti $v0, $a0, 0xC
    beq $v0, $zero, .L801B3000
     lui $v0, 0x2AAA
    ori $v0, $v0, 0xAAAB
    sll $v1, $a0, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v1, $v0, $v1
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    sll $v0, $v0, 11
    lui $at, %hi(D_801EDAFE)
    sh $v1, %lo(D_801EDAFE)($at)
    j .L801B300C
     sra $s0, $v0, 12
.L801B3000:
    addiu $v0, $zero, -0x1
    j .L801B30BC
     sh $v0, 0x0($s2)
.L801B300C:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addiu $a0, $s2, 0x4
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a1, $s0, $zero
    jal PlaceTyphonBillboard
     addu $a2, $zero, $zero
    lui $s1, %hi(typhon_eyes_request)
    addiu $s1, $s1, %lo(typhon_eyes_request)
    addu $a0, $s1, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    addiu $a0, $s2, 0xC
    addu $a1, $s0, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal PlaceTyphonBillboard
     addu $a2, $zero, $zero
    addu $a0, $s1, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B30BC
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B30BC:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tupon 801B30D8 DrawTyphonBreath
# WHAT IT DOES: Draws one puff of Typhon's breath on its way.
# HOW: It goes the whole way in 16 frames, on an arc that leaves the straight line and comes back to it, and has another
#      picture in each frame.
# Entry: nothing; the running task has the start, the way and the size. Exit: the packet pointer moves on.
.section .text.DrawTyphonBreath, "ax", @progbits
.globl DrawTyphonBreath
DrawTyphonBreath:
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
    lh $s0, 0x2($s2)
    nop
    slti $v0, $s0, 0x10
    beq $v0, $zero, .L801B3218
     sll $s0, $s0, 12
    bgez $s0, .L801B3124
     nop
    addiu $s0, $s0, 0xF
.L801B3124:
    lh $v0, 0xC($s2)
    sra $s1, $s0, 4
    mult $v0, $s1
    lui $a1, %hi(typhon_breath_place)
    lw $a1, %lo(typhon_breath_place)($a1)
    lhu $v0, 0x4($s2)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    lh $v0, 0xE($s2)
    nop
    mult $v0, $s1
    lhu $v1, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x2($a1)
    lh $v0, 0x10($s2)
    nop
    mult $v0, $s1
    srl $s0, $s0, 31
    addu $s0, $s1, $s0
    sra $s0, $s0, 1
    addu $a0, $s0, $zero
    lhu $v1, 0x8($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x4($a1)
    lh $v1, 0x10($s2)
    nop
    mult $v1, $v0
    addu $a0, $s0, $zero
    lui $a1, %hi(typhon_breath_place)
    lw $a1, %lo(typhon_breath_place)($a1)
    mflo $v0
    sra $v0, $v0, 12
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lhu $v0, 0x2($a1)
    sra $v1, $v1, 5
    addu $v0, $v0, $v1
    jal rsin
     sh $v0, 0x2($a1)
    lh $v1, 0xE($s2)
    nop
    mult $v1, $v0
    sra $s1, $s1, 8
    lui $a0, %hi(typhon_breath_place)
    lw $a0, %lo(typhon_breath_place)($a0)
    mflo $v0
    sra $v0, $v0, 12
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lhu $v0, 0x4($a0)
    sra $v1, $v1, 5
    subu $v0, $v0, $v1
    j .L801B3224
     sh $v0, 0x4($a0)
.L801B3218:
    addiu $v0, $zero, -0x1
    j .L801B329C
     sh $v0, 0x0($s2)
.L801B3224:
    lui $a0, %hi(typhon_breath_place)
    lw $a0, %lo(typhon_breath_place)($a0)
    lh $a1, 0x18($s2)
    jal PlaceTyphonBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(typhon_breath_request)
    addiu $a0, $a0, %lo(typhon_breath_request)
    ori $a2, $zero, 0xC
    sll $v0, $s1, 2
    lui $at, %hi(typhon_breath_animations)
    addiu $at, $at, %lo(typhon_breath_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B329C
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B329C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tupon 801B32B8 StartTyphonBreath
# WHAT IT DOES: Lets Typhon blow for 40 frames.
# HOW: Two puffs go out from his mouth in each frame. Each has a point of its own on the ground, up to 2000 away from the middle of the targets.
# Entry: nothing; the running task counts the frames. Exit: the puffs run as tasks.
.section .text.StartTyphonBreath, "ax", @progbits
.globl StartTyphonBreath
StartTyphonBreath:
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
    bne $a0, $zero, .L801B343C
     addu $s5, $v0, $v1
    addu $s3, $zero, $zero
    lui $s4, %hi(typhon_breath_start)
    addiu $s4, $s4, %lo(typhon_breath_start)
.L801B3308:
    lui $a0, %hi(DrawTyphonBreath)
    addiu $a0, $a0, %lo(DrawTyphonBreath)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    lwl $v0, 0x3($s4)
    lwr $v0, 0x0($s4)
    lwl $v1, 0x7($s4)
    lwr $v1, 0x4($s4)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    jal func_80042BE0
     nop
    jal func_80042BE0
     andi $s0, $v0, 0xFFF
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    addu $a0, $s0, $zero
    sra $a1, $v0, 31
    mfhi $v1
    sra $v1, $v1, 7
    subu $s1, $v1, $a1
    sll $v1, $s1, 5
    subu $v1, $v1, $s1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sll $v1, $v1, 4
    jal rsin
     subu $s1, $v0, $v1
    mult $s1, $v0
    lhu $v1, 0x0($s4)
    mflo $v0
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0xC($s2)
    lhu $v0, 0x2($s4)
    addu $a0, $s0, $zero
    subu $v0, $zero, $v0
    jal rcos
     sh $v0, 0xE($s2)
    mult $s1, $v0
    lhu $v1, 0x4($s4)
    nop
    addiu $v1, $v1, -0x1B58
    mflo $v0
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x10($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B33F4
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0xFFF
.L801B33F4:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x2000
    sh $v0, 0x18($s2)
    slti $v0, $s3, 0x2
    bne $v0, $zero, .L801B3308
     nop
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B343C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B343C:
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
