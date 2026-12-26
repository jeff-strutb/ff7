# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tifa 801B2F08 TifaSparkBurstTask
# WHAT IT DOES: Draws all sparks there are and sends out new ones from a hit.
# HOW: A spark is a disc of light. It flies straight on, gets smaller, faster and faster, and ends at the age in stepD. In its first
#      frames, step.vz of them, the task sends out step.pad sparks in each, into random ways. A spark has step.vy to one and a half times
#      that as speed; its size and its shade are random too. Without a free place no more are sent.
# Entry: nothing; the running task has the place, the size in step.vx, and its own last frame in valueD. Exit: the packet
#        pointer moves on.
.section .text.TifaSparkBurstTask, "ax", @progbits
.globl TifaSparkBurstTask
TifaSparkBurstTask:
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    lui $s3, %hi(D_1F800124)
    lui $a0, 0x52
    ori $a0, $a0, 0x3020
    lui $v0, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    ori $v0, $v0, 0x402
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    sw $s0, 0x18($sp)
    addu $s0, $zero, $zero
    lui $at, %hi(D_1F8000C8)
    sw $v0, %lo(D_1F8000C8)($at)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s1, 0x1C($sp)
    lui $at, %hi(D_1F8000C4)
    sw $a0, %lo(D_1F8000C4)($at)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
.L801B2F68:
    lui $v0, %hi(hit_sparks)
    lw $v0, %lo(hit_sparks)($v0)
    nop
    addu $a0, $s0, $v0
    lh $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B3080
     nop
    lhu $a2, 0x16($a0)
    addiu $a0, $a0, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $v1, %hi(hit_sparks)
    lw $v1, %lo(hit_sparks)($v1)
    nop
    addu $v1, $s0, $v1
    lh $a0, 0x14($v1)
    lw $v1, %lo(D_1F8000C4)($s3)
    lw $v0, 0x1C($v0)
    nop
    blez $v0, .L801B2FDC
     addu $a2, $a0, $v1
    addu $a0, $s3, $zero
    lw $a3, %lo(D_1F8000C8)($s3)
    jal DrawTifaDisc
     ori $a1, $zero, 0x8
.L801B2FDC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3080
     nop
    lui $v0, %hi(hit_sparks)
    lw $v0, %lo(hit_sparks)($v0)
    nop
    addu $a2, $s0, $v0
    lhu $v0, 0x4($a2)
    lhu $v1, 0xC($a2)
    lhu $a0, 0xE($a2)
    lhu $a1, 0x10($a2)
    addu $v0, $v0, $v1
    sh $v0, 0x4($a2)
    lhu $v0, 0x6($a2)
    lhu $v1, 0x8($a2)
    addu $v0, $v0, $a0
    sh $v0, 0x6($a2)
    lhu $v0, 0x2($a2)
    addu $v1, $v1, $a1
    sh $v1, 0x8($a2)
    lhu $v1, 0x16($a2)
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    lh $v0, 0x2($a2)
    sh $v1, 0x16($a2)
    lh $v1, 0x1A($s1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B3060
     nop
    sh $zero, 0x0($a2)
.L801B3060:
    lui $v1, %hi(hit_sparks)
    lw $v1, %lo(hit_sparks)($v1)
    nop
    addu $v1, $s0, $v1
    lhu $v0, 0x2($v1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($v1)
.L801B3080:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x64
    bne $v0, $zero, .L801B2F68
     addiu $s0, $s0, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3330
     nop
    lh $v0, 0x2($s1)
    lh $v1, 0x18($s1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B30C0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B30C0:
    lh $v0, 0x2($s1)
    lh $v1, 0x10($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B3320
     nop
    addu $s2, $zero, $zero
    lh $v0, 0xC($s1)
    lh $v1, 0x12($s1)
    nop
    blez $v1, .L801B3320
     sll $s4, $v0, 4
.L801B30F0:
    lui $a1, %hi(hit_sparks)
    lw $a1, %lo(hit_sparks)($a1)
    addu $v1, $zero, $zero
    addu $a0, $a1, $zero
.L801B3100:
    lh $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B3124
     slti $v0, $v1, 0x64
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x64
    bne $v0, $zero, .L801B3100
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x64
.L801B3124:
    beq $v0, $zero, .L801B3320
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s0, $v0, 3
    addu $v1, $s0, $a1
    ori $v0, $zero, 0x1
    sh $v0, 0x0($v1)
    sh $zero, 0x2($v1)
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $a0, 0xB($s1)
    lwr $a0, 0x8($s1)
    swl $v0, 0x7($v1)
    swr $v0, 0x4($v1)
    swl $a0, 0xB($v1)
    swr $a0, 0x8($v1)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B3180
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B3180:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042BE0
     sw $v0, %lo(D_1F80011C)($s3)
    addu $v1, $v0, $zero
    bgez $v1, .L801B31A8
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B31A8:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042BE0
     sw $v0, %lo(D_1F800120)($s3)
    addu $v1, $v0, $zero
    bgez $v1, .L801B31CC
     addiu $a0, $s3, %lo(D_1F80011C)
    addiu $v0, $v1, 0xFFF
.L801B31CC:
    addu $a1, $a0, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80039EC4
     sw $v0, %lo(D_1F800124)($s3)
    jal func_80042BE0
     nop
    lhu $a0, 0xE($s1)
    nop
    sll $a0, $a0, 16
    sra $v1, $a0, 17
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B3210
     nop
    break 7
.L801B3210:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B3228
     lui $at, 0x8000
    bne $v0, $at, .L801B3228
     nop
    break 6
.L801B3228:
    mfhi $v1
    sra $a0, $a0, 16
    lw $v0, %lo(D_1F80011C)($s3)
    addu $a2, $a0, $v1
    mult $a2, $v0
    lui $v1, %hi(hit_sparks)
    lw $v1, %lo(hit_sparks)($v1)
    nop
    addu $v1, $s0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xC($v1)
    lw $v0, %lo(D_1F800120)($s3)
    nop
    mult $a2, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xE($v1)
    lw $v0, %lo(D_1F800124)($s3)
    nop
    mult $a2, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0x10($v1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    lui $a1, %hi(hit_sparks)
    lw $a1, %lo(hit_sparks)($a1)
    sra $v1, $v0, 31
    addu $a1, $s0, $a1
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x14($a1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B32DC
     addiu $s2, $s2, 0x1
    addiu $v0, $v1, 0x7FF
.L801B32DC:
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $a2, $v0, 0xA00
    mult $s4, $a2
    lui $v1, %hi(hit_sparks)
    lw $v1, %lo(hit_sparks)($v1)
    nop
    addu $v1, $s0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x16($v1)
    lh $v0, 0x12($s1)
    nop
    slt $v0, $s2, $v0
    bne $v0, $zero, .L801B30F0
     nop
.L801B3320:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B3330:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_tifa 801B3354 DrawTifaRayTask
# WHAT IT DOES: Draws one ray of light and turns it on.
# HOW: A half clear triangle that begins at the middle of the rays: its point is valueD away from there along the task's place,
#      its width valueC along the task's step. The width grows in the first half of its life and shrinks in the second, the length
#      always grows. In each frame the width turns round the ray by a random angle, and with otherActor set the ray itself
#      also bends that way, by place.pad.
# Entry: nothing; the running task is the ray, its last frame is in target. Exit: the packet pointer moves on.
.section .text.DrawTifaRayTask, "ax", @progbits
.globl DrawTifaRayTask
DrawTifaRayTask:
    addiu $sp, $sp, -0x78
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $a3, 0x18($s2)
    lh $v0, 0x4($s2)
    nop
    mult $a3, $v0
    lui $s1, %hi(rays_middle)
    addiu $s1, $s1, %lo(rays_middle)
    lhu $a0, 0x0($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    sh $a0, 0x20($sp)
    lh $v0, 0x6($s2)
    nop
    mult $a3, $v0
    lui $v1, %hi(D_801F3D62)
    lhu $v1, %lo(D_801F3D62)($v1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x22($sp)
    lh $v0, 0x8($s2)
    nop
    mult $a3, $v0
    lui $a1, %hi(D_801F3D64)
    lhu $a1, %lo(D_801F3D64)($a1)
    mflo $v0
    sra $v0, $v0, 12
    addu $a1, $a1, $v0
    sh $a1, 0x24($sp)
    lh $a3, 0x14($s2)
    lh $v0, 0xC($s2)
    nop
    mult $a3, $v0
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    sh $a0, 0x28($sp)
    lh $v0, 0xE($s2)
    nop
    mult $a3, $v0
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x2A($sp)
    lh $v0, 0x10($s2)
    nop
    mult $a3, $v0
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    addu $a1, $a1, $v0
    jal SetRotMatrix
     sh $a1, 0x2C($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x20
    addiu $a2, $sp, 0x28
    lui $s0, %hi(tifa_next_packet)
    lw $s0, %lo(tifa_next_packet)($s0)
    addiu $v0, $sp, 0x60
    sw $v0, 0x18($sp)
    addiu $v0, $sp, 0x64
    sw $v0, 0x1C($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x18
    addiu $a3, $s0, 0x8
    jal RotAverage3
     sw $v0, 0x14($sp)
    addu $a0, $v0, $zero
    blez $a0, .L801B3524
     lui $v1, 0xA0
    ori $v1, $v1, 0x8080
    lui $v0, 0x4
    ori $v0, $v0, 0x404
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    sw $v0, 0xC($s0)
    sw $v0, 0x14($s0)
    ori $v0, $zero, 0x6
    sb $v0, 0x3($s0)
    ori $v0, $zero, 0x32
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    lui $a2, 0xFF00
    sw $v1, 0x4($s0)
    sb $v0, 0x7($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($s0)
    addu $a0, $a0, $v0
    lw $v0, 0x70($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    and $a1, $s0, $a1
    sw $v1, 0x0($s0)
    lw $v0, 0x70($a0)
    addiu $s0, $s0, 0x1C
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0x70($a0)
.L801B3524:
    lh $v0, 0x2($s2)
    lh $v1, 0x1C($s2)
    lui $at, %hi(tifa_next_packet)
    sw $s0, %lo(tifa_next_packet)($at)
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B3544
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B3544:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B36D8
     nop
    lhu $v0, 0x1C($s2)
    lh $v1, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    slt $v1, $v1, $v0
    beq $v1, $zero, .L801B3584
     nop
    lhu $v0, 0x14($s2)
    lhu $v1, 0x16($s2)
    j .L801B3594
     addu $v0, $v0, $v1
.L801B3584:
    lhu $v0, 0x14($s2)
    lhu $v1, 0x16($s2)
    nop
    subu $v0, $v0, $v1
.L801B3594:
    sh $v0, 0x14($s2)
    lhu $v0, 0x18($s2)
    lhu $v1, 0x1A($s2)
    lh $a0, 0x4($s2)
    addu $v0, $v0, $v1
    sh $v0, 0x18($s2)
    sw $a0, 0x30($sp)
    lh $v0, 0x6($s2)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0x8($s2)
    jal func_80042BE0
     sw $v0, 0x38($sp)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    addiu $s0, $sp, 0x40
    addu $a1, $s0, $zero
    addiu $a2, $sp, 0x30
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $v0, $v0, $a0
    jal BuildAxisAngleMatrix
     addiu $a0, $v0, 0x1E
    addu $a0, $s0, $zero
    addiu $a1, $s2, 0xC
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lh $v0, 0x1E($s2)
    nop
    beq $v0, $zero, .L801B36C8
     addiu $a0, $sp, 0x20
    lh $a3, 0xA($s2)
    lh $v0, 0xC($s2)
    nop
    mult $a3, $v0
    lhu $a2, 0x20($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $a2, $a2, $v0
    sh $a2, 0x20($sp)
    lh $v0, 0xE($s2)
    nop
    mult $a3, $v0
    lhu $v1, 0x22($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x22($sp)
    lh $v0, 0x10($s2)
    nop
    mult $a3, $v0
    lui $v0, %hi(rays_middle)
    lhu $v0, %lo(rays_middle)($v0)
    lui $a3, %hi(D_801F3D62)
    lhu $a3, %lo(D_801F3D62)($a3)
    subu $a2, $a2, $v0
    lhu $v0, 0x24($sp)
    addiu $a1, $s2, 0x4
    sh $a2, 0x20($sp)
    lui $a2, %hi(D_801F3D64)
    lhu $a2, %lo(D_801F3D64)($a2)
    subu $v1, $v1, $a3
    sh $v1, 0x22($sp)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x24($sp)
    subu $v0, $v0, $a2
    jal func_80039EF0
     sh $v0, 0x24($sp)
.L801B36C8:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B36D8:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop
