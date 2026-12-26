# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_barrier 801B0020 RunBarrierSpellShapeA
# WHAT IT DOES: Draws one half of the outer shape.
# HOW: The half is turned as the target is and moved along the turned axes. From the frame on in which the spell fades, it grows to twice its size
#      and goes to black within 8 frames, drawn half clear. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task is the half. Exit: the packet pointer moves on.
.section .text.RunBarrierSpellShapeA, "ax", @progbits
.globl RunBarrierSpellShapeA
RunBarrierSpellShapeA:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    lh $v1, 0x0($s0)
    nop
    addu $v0, $v0, $v1
    addiu $a0, $v0, -0x11
    bgez $a0, .L801B00B4
     lui $s1, %hi(D_1F80001C)
    lui $v1, %hi(barrier_size)
    lw $v1, %lo(barrier_size)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 10
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    sw $v0, 0x0($s2)
    lhu $s3, 0x18($s0)
    j .L801B010C
     addu $s4, $zero, $zero
.L801B00B4:
    slti $v0, $a0, 0x8
    bne $v0, $zero, .L801B00CC
     sll $v0, $a0, 1
    addiu $v0, $zero, -0x1
    j .L801B01FC
     sh $v0, 0x0($s0)
.L801B00CC:
    addu $v0, $v0, $a0
    sll $v0, $v0, 7
    lui $v1, %hi(barrier_size)
    lw $v1, %lo(barrier_size)($v1)
    addiu $v0, $v0, 0xC00
    mult $v0, $v1
    lhu $v0, 0x18($s0)
    sll $s4, $a0, 9
    ori $s3, $v0, 0x8
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    sw $v0, 0x0($s2)
.L801B010C:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addiu $a0, $s0, 0x10
    jal RotMatrixYXZ
     addu $a1, $s1, $zero
    addu $a0, $s1, $zero
    jal ScaleMatrix
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    lui $a1, %hi(barrier_shape_a_offset)
    addiu $a1, $a1, %lo(barrier_shape_a_offset)
    jal ApplyMatrix
     ori $a2, $s1, 0x14
    lh $v0, 0x8($s0)
    lw $v1, %lo(D_1F800014)($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F800014)($s1)
    lh $v0, 0xA($s0)
    lw $v1, %lo(D_1F800018)($s1)
    addu $a1, $s1, $zero
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F800018)($s1)
    lh $v0, 0xC($s0)
    lw $v1, %lo(D_1F80001C)($s1)
    addu $a2, $s1, $zero
    addu $v0, $v0, $v1
    jal CompMatrix
     sw $v0, %lo(D_1F80001C)($s1)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $v1, %hi(D_801B0C9C)
    addiu $v1, $v1, %lo(D_801B0C9C)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(barrier_packet_pointer)
    lw $a3, %lo(barrier_packet_pointer)($a3)
    ori $v0, $s3, 0x80
    sw $v0, 0x0($v1)
    lui $at, %hi(D_801B0CA2)
    sh $s4, %lo(D_801B0CA2)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(barrier_packet_pointer)
    sw $v0, %lo(barrier_packet_pointer)($at)
    bne $v1, $zero, .L801B01FC
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B01FC:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_barrier 801B0220 RunBarrierSpellShapeB
# WHAT IT DOES: Draws one half of the inner shape.
# HOW: As the outer one, but it grows from nothing in its first 6 frames. Its place always lies as far out as at full size, so a second matrix is
#      made for it. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task is the half. Exit: the packet pointer moves on.
.section .text.RunBarrierSpellShapeB, "ax", @progbits
.globl RunBarrierSpellShapeB
RunBarrierSpellShapeB:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x20
    sw $s3, 0x1C($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x40
    sw $s2, 0x18($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    lh $v0, 0x0($s0)
    nop
    addu $v0, $v1, $v0
    addiu $a0, $v0, -0x11
    bgez $a0, .L801B0320
     lui $s1, %hi(D_1F80001C)
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L801B02BC
     nop
    lui $v0, %hi(barrier_size)
    lw $v0, %lo(barrier_size)($v0)
    nop
    sll $v0, $v0, 9
    mult $v1, $v0
    mflo $v0
    j .L801B02D8
     sra $v0, $v0, 12
.L801B02BC:
    lui $v1, %hi(barrier_size)
    lw $v1, %lo(barrier_size)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 10
    sra $v0, $v0, 12
.L801B02D8:
    lui $at, %hi(D_1F800048)
    sw $v0, %lo(D_1F800048)($at)
    lui $at, %hi(D_1F800044)
    sw $v0, %lo(D_1F800044)($at)
    sw $v0, 0x0($s3)
    lui $v1, %hi(barrier_size)
    lw $v1, %lo(barrier_size)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 10
    sra $v0, $v0, 12
    sw $v0, 0x8($s2)
    sw $v0, 0x4($s2)
    sw $v0, 0x0($s2)
    lhu $s5, 0x18($s0)
    j .L801B038C
     addu $s6, $zero, $zero
.L801B0320:
    slti $v0, $a0, 0x8
    bne $v0, $zero, .L801B0338
     sll $v0, $a0, 1
    addiu $v0, $zero, -0x1
    j .L801B04C8
     sh $v0, 0x0($s0)
.L801B0338:
    addu $v0, $v0, $a0
    sll $v0, $v0, 7
    lui $v1, %hi(barrier_size)
    lw $v1, %lo(barrier_size)($v1)
    addiu $v0, $v0, 0xC00
    mult $v0, $v1
    lhu $v0, 0x18($s0)
    sll $s6, $a0, 9
    ori $s5, $v0, 0x8
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800058)
    sw $v0, %lo(D_1F800058)($at)
    lui $at, %hi(D_1F800054)
    sw $v0, %lo(D_1F800054)($at)
    sw $v0, 0x0($s2)
    lui $at, %hi(D_1F800048)
    sw $v0, %lo(D_1F800048)($at)
    lui $at, %hi(D_1F800044)
    sw $v0, %lo(D_1F800044)($at)
    sw $v0, 0x0($s3)
.L801B038C:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addiu $a0, $s0, 0x10
    jal RotMatrixYXZ
     addu $a1, $s1, $zero
    lw $v0, %lo(D_1F800000)($s1)
    lw $v1, %lo(D_1F800004)($s1)
    lw $a0, %lo(D_1F800008)($s1)
    lw $a1, %lo(D_1F80000C)($s1)
    sw $v0, 0x0($s4)
    sw $v1, 0x4($s4)
    sw $a0, 0x8($s4)
    sw $a1, 0xC($s4)
    lw $v0, %lo(D_1F800010)($s1)
    lw $v1, %lo(D_1F800014)($s1)
    lw $a0, %lo(D_1F800018)($s1)
    lw $a1, %lo(D_1F80001C)($s1)
    sw $v0, 0x10($s4)
    sw $v1, 0x14($s4)
    sw $a0, 0x18($s4)
    sw $a1, 0x1C($s4)
    addu $a0, $s1, $zero
    jal ScaleMatrix
     addu $a1, $s3, $zero
    addu $a0, $s4, $zero
    jal ScaleMatrix
     addu $a1, $s2, $zero
    addu $a0, $s4, $zero
    lui $a1, %hi(barrier_shape_b_offset)
    addiu $a1, $a1, %lo(barrier_shape_b_offset)
    jal ApplyMatrix
     ori $a2, $s1, 0x14
    lh $v0, 0x8($s0)
    lw $v1, %lo(D_1F800014)($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F800014)($s1)
    lh $v0, 0xA($s0)
    lw $v1, %lo(D_1F800018)($s1)
    addu $a1, $s1, $zero
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F800018)($s1)
    lh $v0, 0xC($s0)
    lw $v1, %lo(D_1F80001C)($s1)
    addu $a2, $s1, $zero
    addu $v0, $v0, $v1
    jal CompMatrix
     sw $v0, %lo(D_1F80001C)($s1)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $v1, %hi(D_801B0CB4)
    addiu $v1, $v1, %lo(D_801B0CB4)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(barrier_packet_pointer)
    lw $a3, %lo(barrier_packet_pointer)($a3)
    ori $v0, $s5, 0x80
    sw $v0, 0x0($v1)
    lui $at, %hi(D_801B0CBA)
    sh $s6, %lo(D_801B0CBA)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(barrier_packet_pointer)
    sw $v0, %lo(barrier_packet_pointer)($at)
    bne $v1, $zero, .L801B04C8
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B04C8:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_barrier 801B04F4 RunBarrierSpell
# WHAT IT DOES: Runs Barrier on one target frame by frame.
# HOW: In the frames 0 to 7 a half is started in each, the outer shape in the even ones and the inner shape in the odd ones; each goes round through
#      the four ways to mirror it. Frame 17 tells the battle of the hit and ends the task. Nothing happens while the battle is paused.
# Entry: nothing; the running task holds the target, the place and the turn. Exit: nothing.
.section .text.RunBarrierSpell, "ax", @progbits
.globl RunBarrierSpell
RunBarrierSpell:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0914
     addu $s0, $v0, $s1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B059C
     nop
    lui $a0, %hi(RunBarrierSpellShapeA)
    addiu $a0, $a0, %lo(RunBarrierSpellShapeA)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x2($s0)
    addu $a2, $v0, $s1
    sh $zero, 0x18($a2)
    sh $v1, 0x0($a2)
    lwl $v0, 0x13($s0)
    lwr $v0, 0x10($s0)
    lwl $v1, 0x17($s0)
    lwr $v1, 0x14($s0)
    swl $v0, 0x13($a2)
    swr $v0, 0x10($a2)
    swl $v1, 0x17($a2)
    swr $v1, 0x14($a2)
    lwl $v0, 0xB($s0)
    lwr $v0, 0x8($s0)
    lwl $v1, 0xF($s0)
    lwr $v1, 0xC($s0)
    swl $v0, 0xB($a2)
    swr $v0, 0x8($a2)
    swl $v1, 0xF($a2)
    swr $v1, 0xC($a2)
.L801B059C:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B061C
     ori $v0, $zero, 0x4
    lui $a0, %hi(RunBarrierSpellShapeA)
    addiu $a0, $a0, %lo(RunBarrierSpellShapeA)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lhu $v1, 0x2($s0)
    ori $v0, $zero, 0x1
    sh $v0, 0x18($a2)
    sh $v1, 0x0($a2)
    lwl $v0, 0x13($s0)
    lwr $v0, 0x10($s0)
    lwl $v1, 0x17($s0)
    lwr $v1, 0x14($s0)
    swl $v0, 0x13($a2)
    swr $v0, 0x10($a2)
    swl $v1, 0x17($a2)
    swr $v1, 0x14($a2)
    lwl $v0, 0xB($s0)
    lwr $v0, 0x8($s0)
    lwl $v1, 0xF($s0)
    lwr $v1, 0xC($s0)
    swl $v0, 0xB($a2)
    swr $v0, 0x8($a2)
    swl $v1, 0xF($a2)
    swr $v1, 0xC($a2)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x4
.L801B061C:
    bne $v1, $v0, .L801B068C
     nop
    lui $a0, %hi(RunBarrierSpellShapeA)
    addiu $a0, $a0, %lo(RunBarrierSpellShapeA)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lhu $v1, 0x2($s0)
    ori $v0, $zero, 0x3
    sh $v0, 0x18($a2)
    sh $v1, 0x0($a2)
    lwl $v0, 0x13($s0)
    lwr $v0, 0x10($s0)
    lwl $v1, 0x17($s0)
    lwr $v1, 0x14($s0)
    swl $v0, 0x13($a2)
    swr $v0, 0x10($a2)
    swl $v1, 0x17($a2)
    swr $v1, 0x14($a2)
    lwl $v0, 0xB($s0)
    lwr $v0, 0x8($s0)
    lwl $v1, 0xF($s0)
    lwr $v1, 0xC($s0)
    swl $v0, 0xB($a2)
    swr $v0, 0x8($a2)
    swl $v1, 0xF($a2)
    swr $v1, 0xC($a2)
.L801B068C:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L801B070C
     ori $v0, $zero, 0x1
    lui $a0, %hi(RunBarrierSpellShapeA)
    addiu $a0, $a0, %lo(RunBarrierSpellShapeA)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lhu $v1, 0x2($s0)
    ori $v0, $zero, 0x2
    sh $v0, 0x18($a2)
    sh $v1, 0x0($a2)
    lwl $v0, 0x13($s0)
    lwr $v0, 0x10($s0)
    lwl $v1, 0x17($s0)
    lwr $v1, 0x14($s0)
    swl $v0, 0x13($a2)
    swr $v0, 0x10($a2)
    swl $v1, 0x17($a2)
    swr $v1, 0x14($a2)
    lwl $v0, 0xB($s0)
    lwr $v0, 0x8($s0)
    lwl $v1, 0xF($s0)
    lwr $v1, 0xC($s0)
    swl $v0, 0xB($a2)
    swr $v0, 0x8($a2)
    swl $v1, 0xF($a2)
    swr $v1, 0xC($a2)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x1
.L801B070C:
    bne $v1, $v0, .L801B0778
     nop
    lui $a0, %hi(RunBarrierSpellShapeB)
    addiu $a0, $a0, %lo(RunBarrierSpellShapeB)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x2($s0)
    addu $a2, $v0, $s1
    sh $zero, 0x18($a2)
    sh $v1, 0x0($a2)
    lwl $v0, 0x13($s0)
    lwr $v0, 0x10($s0)
    lwl $v1, 0x17($s0)
    lwr $v1, 0x14($s0)
    swl $v0, 0x13($a2)
    swr $v0, 0x10($a2)
    swl $v1, 0x17($a2)
    swr $v1, 0x14($a2)
    lwl $v0, 0xB($s0)
    lwr $v0, 0x8($s0)
    lwl $v1, 0xF($s0)
    lwr $v1, 0xC($s0)
    swl $v0, 0xB($a2)
    swr $v0, 0x8($a2)
    swl $v1, 0xF($a2)
    swr $v1, 0xC($a2)
.L801B0778:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L801B07F8
     ori $v0, $zero, 0x5
    lui $a0, %hi(RunBarrierSpellShapeB)
    addiu $a0, $a0, %lo(RunBarrierSpellShapeB)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lhu $v1, 0x2($s0)
    ori $v0, $zero, 0x1
    sh $v0, 0x18($a2)
    sh $v1, 0x0($a2)
    lwl $v0, 0x13($s0)
    lwr $v0, 0x10($s0)
    lwl $v1, 0x17($s0)
    lwr $v1, 0x14($s0)
    swl $v0, 0x13($a2)
    swr $v0, 0x10($a2)
    swl $v1, 0x17($a2)
    swr $v1, 0x14($a2)
    lwl $v0, 0xB($s0)
    lwr $v0, 0x8($s0)
    lwl $v1, 0xF($s0)
    lwr $v1, 0xC($s0)
    swl $v0, 0xB($a2)
    swr $v0, 0x8($a2)
    swl $v1, 0xF($a2)
    swr $v1, 0xC($a2)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x5
.L801B07F8:
    bne $v1, $v0, .L801B0868
     nop
    lui $a0, %hi(RunBarrierSpellShapeB)
    addiu $a0, $a0, %lo(RunBarrierSpellShapeB)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lhu $v1, 0x2($s0)
    ori $v0, $zero, 0x3
    sh $v0, 0x18($a2)
    sh $v1, 0x0($a2)
    lwl $v0, 0x13($s0)
    lwr $v0, 0x10($s0)
    lwl $v1, 0x17($s0)
    lwr $v1, 0x14($s0)
    swl $v0, 0x13($a2)
    swr $v0, 0x10($a2)
    swl $v1, 0x17($a2)
    swr $v1, 0x14($a2)
    lwl $v0, 0xB($s0)
    lwr $v0, 0x8($s0)
    lwl $v1, 0xF($s0)
    lwr $v1, 0xC($s0)
    swl $v0, 0xB($a2)
    swr $v0, 0x8($a2)
    swl $v1, 0xF($a2)
    swr $v1, 0xC($a2)
.L801B0868:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L801B08E8
     ori $v0, $zero, 0x11
    lui $a0, %hi(RunBarrierSpellShapeB)
    addiu $a0, $a0, %lo(RunBarrierSpellShapeB)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lhu $v1, 0x2($s0)
    ori $v0, $zero, 0x2
    sh $v0, 0x18($a2)
    sh $v1, 0x0($a2)
    lwl $v0, 0x13($s0)
    lwr $v0, 0x10($s0)
    lwl $v1, 0x17($s0)
    lwr $v1, 0x14($s0)
    swl $v0, 0x13($a2)
    swr $v0, 0x10($a2)
    swl $v1, 0x17($a2)
    swr $v1, 0x14($a2)
    lwl $v0, 0xB($s0)
    lwr $v0, 0x8($s0)
    lwl $v1, 0xF($s0)
    lwr $v1, 0xC($s0)
    swl $v0, 0xB($a2)
    swr $v0, 0x8($a2)
    swl $v1, 0xF($a2)
    swr $v1, 0xC($a2)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x11
.L801B08E8:
    bne $v1, $v0, .L801B0904
     nop
    lh $a0, 0x4($s0)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0904:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0914:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_barrier 801B092C StartBarrierSpellOnTarget
# WHAT IT DOES: Starts Barrier on one target.
# HOW: The shape stands at the height of the target's middle, as far in front of it as its body reaches, and is turned as the target is.
# Entry: the target. Exit: nothing.
.section .text.StartBarrierSpellOnTarget, "ax", @progbits
.globl StartBarrierSpellOnTarget
StartBarrierSpellOnTarget:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(RunBarrierSpell)
    addiu $a0, $a0, %lo(RunBarrierSpell)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x8
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    jal rsin
     nop
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    nop
    mult $v0, $v1
    lhu $v1, 0x8($s1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x8($s1)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    jal rcos
     nop
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    nop
    mult $v0, $v1
    lhu $v1, 0xC($s1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0xC($s1)
    lui $at, %hi(D_80151A47)
    addiu $at, $at, %lo(D_80151A47)
    addu $at, $at, $s0
    lwl $v0, 0x0($at)
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $s0
    lwr $v0, 0x0($at)
    lui $at, %hi(D_80151A4B)
    addiu $at, $at, %lo(D_80151A4B)
    addu $at, $at, $s0
    lwl $v1, 0x0($at)
    lui $at, %hi(D_80151A48)
    addiu $at, $at, %lo(D_80151A48)
    addu $at, $at, $s0
    lwr $v1, 0x0($at)
    swl $v0, 0x13($s1)
    swr $v0, 0x10($s1)
    swl $v1, 0x17($s1)
    swr $v1, 0x14($s1)
    sh $s2, 0x4($s1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_barrier 801B0AF0 StartBarrierSpellOnTargets
# WHAT IT DOES: Starts Barrier.
# HOW: Sets the size, starts the task for the drawing memory, starts the spell on each target four frames apart and plays its sound from the middle
#      of the targets.
# Entry: the targets as bits, the actor who casts it. Exit: nothing.
.section .text.StartBarrierSpellOnTargets, "ax", @progbits
.globl StartBarrierSpellOnTargets
StartBarrierSpellOnTargets:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    ori $v0, $zero, 0x3000
    lui $a0, %hi(BarrierSpellPacketBufferTask)
    addiu $a0, $a0, %lo(BarrierSpellPacketBufferTask)
    sw $ra, 0x18($sp)
    lui $at, %hi(barrier_size)
    sw $v0, %lo(barrier_size)($at)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $a3, %hi(StartBarrierSpellOnTarget)
    addiu $a3, $a3, %lo(StartBarrierSpellOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    jal GetTargetsSoundPan
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x5E
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
