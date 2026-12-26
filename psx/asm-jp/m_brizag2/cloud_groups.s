# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag2 801B3D94 DrawIce3AllSinkingClouds
# WHAT IT DOES: Draws and moves a group of eight clouds that sink. Nothing is known to call it.
# HOW: The task has the number of its first cloud. The way down gets less by a sixteenth in each frame. All show the picture of the task's frame.
#      Ends at 7.
# Entry: nothing. Exit: the packet pointer moves on.
.section .text.DrawIce3AllSinkingClouds, "ax", @progbits
.globl DrawIce3AllSinkingClouds
DrawIce3AllSinkingClouds:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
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
    addu $s5, $v0, $v1
    lhu $v0, 0x2($s5)
    addu $s4, $zero, $zero
    lui $at, %hi(D_801D9200)
    sh $v0, %lo(D_801D9200)($at)
    lh $v1, 0x1A($s5)
    lui $v0, %hi(D_801EE88A)
    addiu $v0, $v0, %lo(D_801EE88A)
    sll $v1, $v1, 4
    addu $s0, $v1, $v0
    addiu $v0, $v0, -0xC
    addu $s2, $v1, $v0
    addu $s1, $v1, $zero
.L801B3DFC:
    lui $s3, %hi(ice3_all_clouds)
    addiu $s3, $s3, %lo(ice3_all_clouds)
    lui $at, %hi(D_801EE882)
    addiu $at, $at, %lo(D_801EE882)
    addu $at, $at, $s1
    lhu $a2, 0x0($at)
    addu $a0, $s1, $s3
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(ice3_all_sinking_cloud_request)
    addiu $a0, $a0, %lo(ice3_all_sinking_cloud_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ice3_all_next_packet)
    lw $a3, %lo(ice3_all_next_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ice3_all_next_packet)
    sw $v0, %lo(ice3_all_next_packet)($at)
    bne $v1, $zero, .L801B3E8C
     addiu $s1, $s1, 0x10
    lhu $v0, 0x0($s0)
    lhu $v1, 0x0($s2)
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    addu $v1, $v1, $a0
    sra $v0, $v0, 20
    subu $v0, $a0, $v0
    sh $v1, 0x0($s2)
    sh $v0, 0x0($s0)
.L801B3E8C:
    addiu $s0, $s0, 0x10
    addiu $s2, $s2, 0x10
    addiu $v0, $s3, 0xDEE
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B3EB0
     addiu $v1, $s3, 0xE
    addu $s0, $v1, $zero
    addiu $s2, $s3, 0x2
    addu $s1, $zero, $zero
.L801B3EB0:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x8
    bne $v0, $zero, .L801B3DFC
     nop
    lh $v0, 0x2($s5)
    nop
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B3ED8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B3ED8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3EFC
     nop
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B3EFC:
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

# @routine m_brizag2 801B4124 DrawIce3AllSpreadingClouds
# WHAT IT DOES: Draws and moves a group of twenty clouds that fly apart. Nothing is known to call it.
# HOW: As the other group, but a cloud moves along all three axes: faster by an eighth each frame along x and z, slower by a sixteenth up or down. A
#      picture stays for two frames. Ends at 13.
# Entry: nothing. Exit: the packet pointer moves on.
.section .text.DrawIce3AllSpreadingClouds, "ax", @progbits
.globl DrawIce3AllSpreadingClouds
DrawIce3AllSpreadingClouds:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $fp, 0x38($sp)
    addu $fp, $zero, $zero
    sw $ra, 0x3C($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lhu $v0, 0x2($v0)
    lw $t0, 0x10($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    lui $at, %hi(D_801D9218)
    sh $v0, %lo(D_801D9218)($at)
    lui $v0, %hi(D_801EE888)
    addiu $v0, $v0, %lo(D_801EE888)
    lh $v1, 0x1A($t0)
    addiu $a0, $v0, -0x2
    sll $v1, $v1, 4
    addu $s1, $v1, $v0
    addu $s5, $v1, $a0
    addiu $a0, $v0, -0x4
    addu $s3, $v1, $a0
    addiu $a0, $v0, -0x8
    addu $s7, $v1, $a0
    addiu $a0, $v0, -0xA
    addu $s6, $v1, $a0
    addiu $v0, $v0, -0xC
    addu $s4, $v1, $v0
    addu $s2, $v1, $zero
.L801B41C8:
    lui $s0, %hi(ice3_all_clouds)
    addiu $s0, $s0, %lo(ice3_all_clouds)
    lui $at, %hi(D_801EE882)
    addiu $at, $at, %lo(D_801EE882)
    addu $at, $at, $s2
    lhu $a2, 0x0($at)
    addu $a0, $s2, $s0
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 20
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(ice3_all_spreading_cloud_request)
    addiu $a0, $a0, %lo(ice3_all_spreading_cloud_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ice3_all_next_packet)
    lw $a3, %lo(ice3_all_next_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ice3_all_next_packet)
    sw $v0, %lo(ice3_all_next_packet)($at)
    bne $v1, $zero, .L801B42B8
     addiu $s2, $s2, 0x10
    lhu $v0, 0x0($s4)
    lhu $v1, 0x0($s3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s4)
    lhu $v0, 0x0($s6)
    lhu $v1, 0x0($s5)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s6)
    lhu $v0, 0x0($s7)
    lhu $v1, 0x0($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s7)
    lhu $v1, 0x0($s3)
    nop
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    addu $v1, $v1, $v0
    sh $v1, 0x0($s3)
    lhu $v1, 0x0($s5)
    nop
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    sh $v1, 0x0($s5)
    lhu $v1, 0x0($s1)
    nop
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    addu $v1, $v1, $v0
    sh $v1, 0x0($s1)
.L801B42B8:
    addiu $s1, $s1, 0x10
    addiu $s5, $s5, 0x10
    addiu $s3, $s3, 0x10
    addiu $s7, $s7, 0x10
    addiu $s6, $s6, 0x10
    addiu $s4, $s4, 0x10
    addiu $v0, $s0, 0xDEC
    slt $v0, $s1, $v0
    bne $v0, $zero, .L801B42FC
     addiu $v1, $s0, 0xC
    addu $s1, $v1, $zero
    addiu $s5, $s0, 0xA
    addiu $s3, $s0, 0x8
    addiu $s7, $s0, 0x4
    addiu $s6, $s0, 0x2
    addu $s4, $s0, $zero
    addu $s2, $zero, $zero
.L801B42FC:
    addiu $fp, $fp, 0x1
    slti $v0, $fp, 0x14
    bne $v0, $zero, .L801B41C8
     nop
    lw $t0, 0x10($sp)
    nop
    lh $v0, 0x2($t0)
    nop
    slti $v0, $v0, 0xD
    bne $v0, $zero, .L801B432C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($t0)
.L801B432C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4358
     nop
    lw $t0, 0x10($sp)
    nop
    lhu $v0, 0x2($t0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($t0)
.L801B4358:
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
