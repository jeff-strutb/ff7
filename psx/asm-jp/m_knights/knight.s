# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801B4B70 GetKnightsRelativeMatrix
# WHAT IT DOES: Works out one matrix as seen from another. Nothing in the summon calls it.
# HOW: Takes the difference of the places, turns it back by the first matrix, and turns the second matrix back as well.
# Entry: the matrix to look from, the matrix looked at, where the result goes. Exit: the result.
.section .text.GetKnightsRelativeMatrix, "ax", @progbits
.globl GetKnightsRelativeMatrix
GetKnightsRelativeMatrix:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x14($s1)
    lw $v1, 0x14($a0)
    addu $s0, $a2, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x14($s0)
    lw $v0, 0x18($s1)
    lw $v1, 0x18($a0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x18($s0)
    lw $v0, 0x1C($s1)
    lw $v1, 0x1C($a0)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal TransposeMatrix
     sw $v0, 0x1C($s0)
    addu $a0, $s0, $zero
    addiu $a1, $s0, 0x14
    jal ApplyMatrixLV
     addu $a2, $a1, $zero
    addu $a0, $s1, $zero
    jal MulMatrix2
     addu $a1, $s0, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B4BF8 RunKnightSparkle
# WHAT IT DOES: Runs a sparkle near a knight: a short line, bright in its middle.
# HOW: The line grows and shrinks once in eight frames, and turns by a random angle in each of them.
# Entry: nothing; the running task holds the sparkle. Exit: the packet pointer moves on.
.section .text.RunKnightSparkle, "ax", @progbits
.globl RunKnightSparkle
RunKnightSparkle:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    nop
    sll $v0, $v0, 12
    bgez $v0, .L801B4C40
     nop
    addiu $v0, $v0, 0x7
.L801B4C40:
    jal rsin
     sra $a0, $v0, 3
    addiu $a0, $s3, 0xC
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sra $v1, $v1, 12
    lui $a1, %hi(sparkle_work)
    lw $a1, %lo(sparkle_work)($a1)
    lui $s2, %hi(battle_packet_pointer)
    lw $s2, %lo(battle_packet_pointer)($s2)
    lui $s1, %hi(D_801EC8DA)
    addiu $s1, $s1, %lo(D_801EC8DA)
    lui $at, %hi(D_801EC8EA)
    sh $v1, %lo(D_801EC8EA)($at)
    subu $v1, $zero, $v1
    jal RotMatrixYXZ
     sh $v1, 0x0($s1)
    lui $s0, %hi(knights_view)
    addiu $s0, $s0, %lo(knights_view)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a2, %hi(sparkle_work)
    lw $a2, %lo(sparkle_work)($a2)
    addiu $a0, $s3, 0x4
    addiu $a1, $a2, 0x14
    jal RotTrans
     addiu $a2, $a2, 0x28
    lui $a0, %hi(sparkle_work)
    lw $a0, %lo(sparkle_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(sparkle_work)
    lw $a0, %lo(sparkle_work)($a0)
    jal SetTransMatrix
     nop
    addiu $a0, $s1, -0x2
    addiu $a1, $s1, 0x6
    addiu $a2, $s1, 0xE
    addiu $v0, $s2, 0x10
    sw $v0, 0x10($sp)
    addiu $v0, $s2, 0x18
    lui $v1, %hi(sparkle_work)
    lw $v1, %lo(sparkle_work)($v1)
    addiu $a3, $s2, 0x8
    sw $v0, 0x14($sp)
    addiu $v0, $v1, 0x24
    addiu $v1, $v1, 0x28
    sw $v0, 0x18($sp)
    jal RotTransPers3
     sw $v1, 0x1C($sp)
    lui $v1, %hi(sparkle_work)
    lw $v1, %lo(sparkle_work)($v1)
    nop
    sw $v0, 0x20($v1)
    lw $v0, 0x28($v1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B4DE4
     lui $a0, 0x5555
    ori $a0, $a0, 0x5555
    lui $v1, 0x80
    ori $v1, $v1, 0x8080
    ori $v0, $zero, 0x7
    sb $v0, 0x3($s2)
    ori $v0, $zero, 0x58
    sb $v0, 0x7($s2)
    lui $v0, 0x5A00
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    sw $v0, 0x4($s2)
    sw $v1, 0xC($s2)
    sw $zero, 0x14($s2)
    lui $a3, %hi(sparkle_work)
    lw $a3, %lo(sparkle_work)($a3)
    lui $a2, 0xFF00
    sw $a0, 0x1C($s2)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v0, 0x20($a3)
    lw $v1, 0x0($s2)
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lw $v0, 0x70($v0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    lw $v0, 0x20($a3)
    and $a1, $s2, $a1
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lw $v1, 0x70($v0)
    addiu $a0, $s2, 0x20
    lui $at, %hi(battle_packet_pointer)
    sw $a0, %lo(battle_packet_pointer)($at)
    and $v1, $v1, $a2
    or $v1, $v1, $a1
    sw $v1, 0x70($v0)
.L801B4DE4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4E58
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B4E24
     addiu $v0, $zero, -0x1
    j .L801B4E58
     sh $v0, 0x0($s3)
.L801B4E24:
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    lhu $v0, 0x10($s3)
    addu $a0, $v1, $zero
    bgez $v1, .L801B4E44
     addiu $a1, $v0, 0x200
    addiu $a0, $v1, 0x3FF
.L801B4E44:
    sra $v0, $a0, 10
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addu $v0, $a1, $v0
    sh $v0, 0x10($s3)
.L801B4E58:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_knights 801B4E78 RunKnightTrail
# WHAT IT DOES: Draws the trail a knight's weapon leaves behind.
# HOW: The two ends of the trail's edge are moved with the bone that holds the weapon. Between the last frame's edge and this one eight steps are
#      made. At each step the edge's middle is set by the lengths of the two parts, and both ends are put back to their
#      right distance from it, so the trail stays wide while the weapon turns. The older a step, the darker it is.
# Entry: nothing; the running task holds the trail. Exit: the packet pointer moves on.
.section .text.RunKnightTrail, "ax", @progbits
.globl RunKnightTrail
RunKnightTrail:
    addiu $sp, $sp, -0x90
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x8C($sp)
    sw $fp, 0x88($sp)
    sw $s7, 0x84($sp)
    sw $s6, 0x80($sp)
    sw $s5, 0x7C($sp)
    sw $s4, 0x78($sp)
    sw $s3, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lw $s0, 0x18($s2)
    nop
    lhu $v0, 0x0($s0)
    lw $s3, 0x14($s2)
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B4F28
     nop
    lh $v0, 0xBB0($s0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x40
    jal SetRotMatrix
     addu $a0, $s0, $a0
    lh $v0, 0xBB0($s0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x40
    j .L801B4F80
     addu $a0, $s0, $a0
.L801B4F28:
    lui $a0, %hi(knights_view)
    addiu $a0, $a0, %lo(knights_view)
    lh $v0, 0xBB0($s0)
    lui $a2, %hi(trail_work)
    lw $a2, %lo(trail_work)($a2)
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x40
    addu $a1, $s0, $a1
    jal MakeMatrixRelative
     addiu $a2, $a2, 0x64
    lui $a0, %hi(trail_work)
    lw $a0, %lo(trail_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x64
    lui $a0, %hi(trail_work)
    lw $a0, %lo(trail_work)($a0)
    nop
    addiu $a0, $a0, 0x64
.L801B4F80:
    jal SetTransMatrix
     nop
    lui $a2, %hi(trail_work)
    lw $a2, %lo(trail_work)($a2)
    addu $a0, $s3, $zero
    addiu $a1, $a2, 0x44
    jal RotTrans
     addiu $a2, $a2, 0x8
    lui $v0, %hi(trail_work)
    lw $v0, %lo(trail_work)($v0)
    addiu $a0, $s3, 0x8
    addiu $a1, $v0, 0x44
    lhu $v1, 0x44($v0)
    lhu $a3, 0x48($v0)
    lhu $t0, 0x4C($v0)
    addiu $a2, $v0, 0x8
    sh $v1, 0xC($v0)
    sh $a3, 0xE($v0)
    jal RotTrans
     sh $t0, 0x10($v0)
    lui $v0, %hi(trail_work)
    lw $v0, %lo(trail_work)($v0)
    nop
    lhu $v1, 0x44($v0)
    lhu $a0, 0x48($v0)
    lhu $a1, 0x4C($v0)
    sh $v1, 0x14($v0)
    sh $a0, 0x16($v0)
    sh $a1, 0x18($v0)
    lh $v0, 0x4($s3)
    lh $v1, 0xBA6($s0)
    bgez $v0, .L801B5008
     nop
    subu $v0, $zero, $v0
.L801B5008:
    mult $v0, $v1
    lh $v0, 0xC($s3)
    mflo $a0
    bgez $v0, .L801B5020
     nop
    subu $v0, $zero, $v0
.L801B5020:
    mult $v0, $v1
    sra $s6, $a0, 12
    mflo $v0
    sra $s5, $v0, 12
    addu $a0, $s6, $s5
    beq $a0, $zero, .L801B50B8
     sll $v1, $s6, 12
    div $zero, $v1, $a0
    bne $a0, $zero, .L801B504C
     nop
    break 7
.L801B504C:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B5064
     lui $at, 0x8000
    bne $v1, $at, .L801B5064
     nop
    break 6
.L801B5064:
    mflo $v1
    sll $v0, $s5, 12
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B507C
     nop
    break 7
.L801B507C:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B5094
     lui $at, 0x8000
    bne $v0, $at, .L801B5094
     nop
    break 6
.L801B5094:
    mflo $v0
    bgez $v1, .L801B50A4
     addu $s7, $v1, $zero
    subu $s7, $zero, $s7
.L801B50A4:
    bgez $v0, .L801B50B0
     addu $fp, $v0, $zero
    subu $fp, $zero, $fp
.L801B50B0:
    j .L801B50C4
     addu $a0, $zero, $zero
.L801B50B8:
    addu $fp, $zero, $zero
    addu $s7, $zero, $zero
    addu $a0, $zero, $zero
.L801B50C4:
    lui $v0, %hi(trail_work)
    lw $v0, %lo(trail_work)($v0)
    addu $a1, $zero, $zero
    lwl $v1, 0x7($s2)
    lwr $v1, 0x4($s2)
    lwl $a2, 0xB($s2)
    lwr $a2, 0x8($s2)
    swl $v1, 0x37($v0)
    swr $v1, 0x34($v0)
    swl $a2, 0x3B($v0)
    swr $a2, 0x38($v0)
    lui $v0, %hi(trail_work)
    lw $v0, %lo(trail_work)($v0)
    lwl $v1, 0xF($s2)
    lwr $v1, 0xC($s2)
    lwl $a3, 0x13($s2)
    lwr $a3, 0x10($s2)
    swl $v1, 0x3F($v0)
    swr $v1, 0x3C($v0)
    swl $a3, 0x43($v0)
    swr $a3, 0x40($v0)
    jal SetFarColor
     addu $a2, $zero, $zero
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B55A4
     sw $zero, 0x28($sp)
    lhu $v0, 0x0($s0)
    nop
    andi $v0, $v0, 0x1
    lui $s0, %hi(knights_view)
    addiu $s0, $s0, %lo(knights_view)
    beq $v0, $zero, .L801B5158
     ori $s4, $zero, 0x1
    lui $s0, %hi(knights_camera_space)
    addiu $s0, $s0, %lo(knights_camera_space)
.L801B5158:
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s1, %hi(battle_packet_pointer)
    lw $s1, %lo(battle_packet_pointer)($s1)
    addiu $s3, $s3, 0x10
    sw $s3, 0x60($sp)
    addiu $s3, $s1, 0x14
    sll $a1, $s4, 12
.L801B5180:
    bgez $a1, .L801B518C
     nop
    addiu $a1, $a1, 0x7
.L801B518C:
    lui $v1, %hi(trail_work)
    lw $v1, %lo(trail_work)($v1)
    lh $a0, 0x4($s2)
    lh $v0, 0xC($v1)
    sra $s0, $a1, 3
    subu $v0, $v0, $a0
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    lh $v0, 0xE($v1)
    sh $a0, 0x1C($v1)
    lh $a0, 0x6($s2)
    nop
    subu $v0, $v0, $a0
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    lh $v0, 0x10($v1)
    sh $a0, 0x1E($v1)
    lh $a0, 0x8($s2)
    nop
    subu $v0, $v0, $a0
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    lh $v0, 0x14($v1)
    sh $a0, 0x20($v1)
    lh $a0, 0xC($s2)
    nop
    subu $v0, $v0, $a0
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    lh $v0, 0x16($v1)
    sh $a0, 0x24($v1)
    lh $a0, 0xE($s2)
    nop
    subu $v0, $v0, $a0
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    lh $v0, 0x18($v1)
    sh $a0, 0x26($v1)
    lh $a2, 0x10($s2)
    nop
    subu $v0, $v0, $a2
    mult $v0, $s0
    mflo $a1
    lh $v0, 0x1C($v1)
    nop
    mult $v0, $fp
    mflo $a0
    lh $v0, 0x24($v1)
    nop
    mult $v0, $s7
    mflo $t0
    lh $v0, 0x1E($v1)
    nop
    mult $v0, $fp
    mflo $a3
    lh $v0, 0x26($v1)
    nop
    mult $v0, $s7
    mflo $t1
    lh $v0, 0x20($v1)
    nop
    mult $v0, $fp
    sra $a1, $a1, 12
    addu $a2, $a2, $a1
    sh $a2, 0x28($v1)
    mflo $a2
    lh $v0, 0x28($v1)
    addu $a0, $a0, $t0
    mult $v0, $s7
    sra $a0, $a0, 12
    sh $a0, 0x2C($v1)
    lh $a1, 0x2C($v1)
    addu $a3, $a3, $t1
    lh $v0, 0x1C($v1)
    sra $a3, $a3, 12
    sh $a3, 0x2E($v1)
    subu $v0, $v0, $a1
    lh $a1, 0x2E($v1)
    addiu $a0, $v1, 0x44
    sw $v0, 0x44($v1)
    mflo $v0
    addu $a2, $a2, $v0
    lh $v0, 0x1E($v1)
    sra $a2, $a2, 12
    sh $a2, 0x30($v1)
    subu $v0, $v0, $a1
    sw $v0, 0x48($v1)
    lh $v0, 0x20($v1)
    lh $a2, 0x30($v1)
    addu $a1, $a0, $zero
    subu $v0, $v0, $a2
    jal func_80039EC4
     sw $v0, 0x4C($v1)
    lui $a2, %hi(trail_work)
    lw $a2, %lo(trail_work)($a2)
    nop
    lw $v0, 0x44($a2)
    nop
    mult $s6, $v0
    mflo $t1
    lw $v0, 0x48($a2)
    nop
    mult $s6, $v0
    addiu $a0, $a2, 0x44
    addu $a1, $a0, $zero
    lh $v1, 0x26($a2)
    lh $t0, 0x2E($a2)
    lh $a3, 0x2C($a2)
    subu $v1, $v1, $t0
    sw $v1, 0x48($a2)
    lh $v0, 0x24($a2)
    lh $v1, 0x30($a2)
    subu $v0, $v0, $a3
    lw $a3, 0x4C($a2)
    mflo $t0
    sw $v0, 0x44($a2)
    lh $v0, 0x28($a2)
    mult $s6, $a3
    sra $t1, $t1, 12
    subu $v0, $v0, $v1
    sw $v0, 0x4C($a2)
    lhu $v0, 0x2C($a2)
    lhu $v1, 0x30($a2)
    addu $v0, $v0, $t1
    sh $v0, 0x1C($a2)
    lhu $v0, 0x2E($a2)
    sra $t0, $t0, 12
    addu $v0, $v0, $t0
    sh $v0, 0x1E($a2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80039EC4
     sh $v1, 0x20($a2)
    lui $a3, %hi(trail_work)
    lw $a3, %lo(trail_work)($a3)
    nop
    lw $v0, 0x44($a3)
    nop
    mult $s5, $v0
    mflo $v1
    lw $v0, 0x48($a3)
    nop
    mult $s5, $v0
    mflo $t0
    lw $v0, 0x4C($a3)
    addiu $a0, $a3, 0x34
    mult $s5, $v0
    addiu $a1, $a3, 0x3C
    addiu $a2, $a3, 0x1C
    sra $v1, $v1, 12
    lhu $v0, 0x2C($a3)
    sra $t0, $t0, 12
    addu $v0, $v0, $v1
    sh $v0, 0x24($a3)
    lhu $v0, 0x2E($a3)
    lhu $v1, 0x30($a3)
    addu $v0, $v0, $t0
    sh $v0, 0x26($a3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    addiu $v0, $s1, 0x8
    sh $v1, 0x28($a3)
    sw $v0, 0x10($sp)
    addiu $v0, $s1, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s1, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s1, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $a3, 0x4
    sw $v0, 0x20($sp)
    addiu $v0, $a3, 0x8
    addiu $a3, $a3, 0x24
    jal RotAverage4
     sw $v0, 0x24($sp)
    lui $a2, %hi(trail_work)
    lw $a2, %lo(trail_work)($a2)
    nop
    sw $v0, 0x0($a2)
    lw $v0, 0x8($a2)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B5538
     addiu $s4, $s4, 0x1
    ori $t3, $zero, 0x1000
    addiu $a2, $a2, 0x84
    lui $v0, 0x800
    lw $t2, 0x28($sp)
    lw $a0, 0x60($sp)
    subu $a1, $t3, $t2
    jal DpqColor
     sw $v0, 0x0($s1)
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    ori $t3, $zero, 0x1000
    subu $a1, $t3, $s0
    lui $a2, %hi(trail_work)
    lw $a2, %lo(trail_work)($a2)
    lw $a0, 0x60($sp)
    lw $v1, 0x84($a2)
    addiu $a2, $a2, 0x84
    and $v1, $v1, $v0
    lui $v0, 0x3A00
    or $v1, $v1, $v0
    sw $v1, -0x8($s3)
    jal DpqColor
     sw $v1, -0x10($s3)
    lui $v1, %hi(trail_work)
    lw $v1, %lo(trail_work)($v1)
    addu $a1, $s1, $zero
    lw $v0, 0x84($v1)
    addiu $s1, $s1, 0x24
    sw $v0, 0x8($s3)
    sw $v0, 0x0($s3)
    addiu $s3, $s3, 0x24
    lw $a0, 0x0($v1)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
.L801B5538:
    lui $v0, %hi(trail_work)
    lw $v0, %lo(trail_work)($v0)
    sw $s0, 0x28($sp)
    lwl $v1, 0x1F($v0)
    lwr $v1, 0x1C($v0)
    lwl $a0, 0x23($v0)
    lwr $a0, 0x20($v0)
    swl $v1, 0x37($v0)
    swr $v1, 0x34($v0)
    swl $a0, 0x3B($v0)
    swr $a0, 0x38($v0)
    lui $v0, %hi(trail_work)
    lw $v0, %lo(trail_work)($v0)
    nop
    lwl $v1, 0x27($v0)
    lwr $v1, 0x24($v0)
    lwl $a0, 0x2B($v0)
    lwr $a0, 0x28($v0)
    swl $v1, 0x3F($v0)
    swr $v1, 0x3C($v0)
    swl $a0, 0x43($v0)
    swr $a0, 0x40($v0)
    slti $v0, $s4, 0x9
    bne $v0, $zero, .L801B5180
     sll $a1, $s4, 12
    lui $at, %hi(battle_packet_pointer)
    sw $s1, %lo(battle_packet_pointer)($at)
.L801B55A4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B563C
     nop
    lhu $v0, 0x2($s2)
    lh $v1, 0x1C($s2)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $v1, $v1, -0x1
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B55E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B55E4:
    lui $v0, %hi(trail_work)
    lw $v0, %lo(trail_work)($v0)
    nop
    lwl $v1, 0xF($v0)
    lwr $v1, 0xC($v0)
    lwl $a0, 0x13($v0)
    lwr $a0, 0x10($v0)
    swl $v1, 0x7($s2)
    swr $v1, 0x4($s2)
    swl $a0, 0xB($s2)
    swr $a0, 0x8($s2)
    lui $v0, %hi(trail_work)
    lw $v0, %lo(trail_work)($v0)
    nop
    lwl $v1, 0x17($v0)
    lwr $v1, 0x14($v0)
    lwl $a0, 0x1B($v0)
    lwr $a0, 0x18($v0)
    swl $v1, 0xF($s2)
    swr $v1, 0xC($s2)
    swl $a0, 0x13($s2)
    swr $a0, 0x10($s2)
.L801B563C:
    lw $ra, 0x8C($sp)
    lw $fp, 0x88($sp)
    lw $s7, 0x84($sp)
    lw $s6, 0x80($sp)
    lw $s5, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_knights 801B5670 StartKnightTrail
# WHAT IT DOES: Starts the trail of a knight's weapon.
# HOW: Takes a free task and gives it the knight, how long the trail lasts, and its edges and colour.
# Entry: the knight, the frames, the trail. Exit: nothing.
.section .text.StartKnightTrail, "ax", @progbits
.globl StartKnightTrail
StartKnightTrail:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    lui $a0, %hi(RunKnightTrail)
    addiu $a0, $a0, %lo(RunKnightTrail)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     addu $s2, $a2, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sw $s0, 0x18($v0)
    sh $s1, 0x1C($v0)
    sw $s2, 0x14($v0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B56D4 DrawKnight
# WHAT IT DOES: Draws a knight, and lets it sparkle while it is not in its full colours.
# HOW: Works out its matrix from its turn, its tilt, its place and its size, then every bone's from its parent's, and draws the bone's
#      model. A fade goes to white. While there is one, two sparkles start at random places near the knight in each frame.
# Entry: the knight. Exit: the bones' matrices; the packet pointer moves on.
.section .text.DrawKnight, "ax", @progbits
.globl DrawKnight
DrawKnight:
    addiu $sp, $sp, -0x38
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s0, 0x18($sp)
    lh $v1, 0xBA8($s1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801B571C
     nop
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801B575C
     addiu $a0, $s1, 0x24
    j .L801B579C
     nop
.L801B571C:
    lhu $v0, 0x2C($s1)
    lhu $v1, 0x24($s1)
    lui $a0, %hi(knight_work)
    lw $a0, %lo(knight_work)($a0)
    subu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lhu $v0, 0x2E($s1)
    lhu $v1, 0x26($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($a0)
    lhu $v0, 0x30($s1)
    lhu $v1, 0x28($s1)
    addiu $a1, $a0, 0x18
    j .L801B578C
     subu $v0, $v0, $v1
.L801B575C:
    lhu $v0, 0x24($s1)
    lui $a0, %hi(knight_work)
    lw $a0, %lo(knight_work)($a0)
    subu $v0, $zero, $v0
    sh $v0, 0x0($a0)
    lhu $v0, 0x26($s1)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x2($a0)
    lhu $v0, 0x28($s1)
    addiu $a1, $a0, 0x18
    subu $v0, $zero, $v0
.L801B578C:
    jal BuildDirectionMatrix
     sh $v0, 0x4($a0)
    j .L801B57AC
     nop
.L801B579C:
    lui $a1, %hi(knight_work)
    lw $a1, %lo(knight_work)($a1)
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x18
.L801B57AC:
    lui $a1, %hi(knight_work)
    lw $a1, %lo(knight_work)($a1)
    addiu $a0, $s1, 0xA68
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x38
    lui $a1, %hi(knight_work)
    lw $a1, %lo(knight_work)($a1)
    nop
    addiu $a0, $a1, 0x18
    jal MulMatrix
     addiu $a1, $a1, 0x38
    lui $a2, %hi(knight_work)
    lw $a2, %lo(knight_work)($a2)
    lh $v0, 0x2C($s1)
    nop
    sw $v0, 0x2C($a2)
    lh $v0, 0x2E($s1)
    nop
    sw $v0, 0x30($a2)
    lh $v0, 0x30($s1)
    nop
    sw $v0, 0x34($a2)
    lhu $v0, 0x0($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B5860
     addu $s3, $zero, $zero
    addiu $a0, $s1, 0xBB4
    addiu $a1, $a2, 0x18
    jal MakeMatrixRelative
     addiu $a2, $a2, 0x38
    lui $a2, %hi(knight_work)
    lw $a2, %lo(knight_work)($a2)
    nop
    lhu $v0, 0x4C($a2)
    lui $a0, %hi(knights_view)
    addiu $a0, $a0, %lo(knights_view)
    sh $v0, 0x38($s1)
    lhu $v0, 0x50($a2)
    addiu $a1, $a2, 0x38
    sh $v0, 0x3A($s1)
    lhu $v0, 0x54($a2)
    addiu $a2, $a2, 0x18
    jal CompMatrix
     sh $v0, 0x3C($s1)
.L801B5860:
    lui $v0, %hi(knight_work)
    lw $v0, %lo(knight_work)($v0)
    lh $v1, 0xBA6($s1)
    addiu $a0, $v0, 0x18
    addiu $a1, $v0, 0x8
    sw $v1, 0x10($v0)
    sw $v1, 0xC($v0)
    jal ScaleMatrix
     sw $v1, 0x8($v0)
    ori $a0, $zero, 0xFF
    ori $a1, $zero, 0xFF
    jal SetFarColor
     ori $a2, $zero, 0xFF
    lhu $v0, 0xBAA($s1)
    lui $a0, %hi(D_801EC922)
    addiu $a0, $a0, %lo(D_801EC922)
    sh $v0, 0x0($a0)
    lh $v0, 0xBA4($s1)
    nop
    blez $v0, .L801B5994
     nop
    addiu $s5, $a0, -0xA
    ori $s4, $zero, 0x40
    addu $s2, $s1, $zero
.L801B58C0:
    addu $s0, $s1, $s4
    lui $a1, %hi(knight_work)
    lw $a1, %lo(knight_work)($a1)
    addiu $a0, $s0, 0x20
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x38
    lui $a1, %hi(knight_work)
    lw $a1, %lo(knight_work)($a1)
    lh $v0, 0x68($s2)
    nop
    sw $v0, 0x4C($a1)
    lh $v0, 0x6A($s2)
    nop
    sw $v0, 0x50($a1)
    lh $v0, 0x6C($s2)
    bne $s3, $zero, .L801B5914
     sw $v0, 0x54($a1)
    addiu $a0, $a1, 0x18
    addiu $a1, $a1, 0x38
    j .L801B5920
     addiu $a2, $s1, 0x40
.L801B5914:
    lw $a0, 0x70($s2)
    addiu $a1, $a1, 0x38
    addu $a2, $s0, $zero
.L801B5920:
    jal CompMatrix
     nop
    sll $v0, $s3, 2
    addu $v0, $v0, $s1
    lw $v0, 0xAD4($v0)
    nop
    beq $v0, $zero, .L801B597C
     sw $v0, 0x0($s5)
    addu $s0, $s1, $s4
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s5, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B597C:
    addiu $s4, $s4, 0x34
    lh $v0, 0xBA4($s1)
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $v0
    bne $v0, $zero, .L801B58C0
     addiu $s2, $s2, 0x34
.L801B5994:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5AFC
     nop
    lh $v0, 0xBAA($s1)
    nop
    beq $v0, $zero, .L801B5AFC
     addu $s3, $zero, $zero
    lui $a0, %hi(knights_view)
    addiu $a0, $a0, %lo(knights_view)
    lui $s1, 0x51EB
    lui $a1, %hi(knight_work)
    lw $a1, %lo(knight_work)($a1)
    ori $s1, $s1, 0x851F
    addiu $a1, $a1, 0x18
    jal MakeMatrixRelative
     addu $a2, $a1, $zero
.L801B59DC:
    lui $a0, %hi(RunKnightSparkle)
    addiu $a0, $a0, %lo(RunKnightSparkle)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $s0, $v0
    mult $v0, $s1
    lui $v1, %hi(knight_work)
    lw $v1, %lo(knight_work)($v1)
    nop
    lhu $a1, 0x2C($v1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xC8
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s0)
    mult $v0, $s1
    lui $v1, %hi(knight_work)
    lw $v1, %lo(knight_work)($v1)
    nop
    lhu $a1, 0x30($v1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xC8
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s0)
    mult $v0, $s1
    lui $v1, %hi(knight_work)
    lw $v1, %lo(knight_work)($v1)
    nop
    lhu $a1, 0x34($v1)
    sra $v1, $v0, 31
    sh $zero, 0xE($s0)
    sh $zero, 0xC($s0)
    addiu $a1, $a1, -0xC8
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x8($s0)
    sh $v0, 0x10($s0)
    slti $v0, $s3, 0x2
    bne $v0, $zero, .L801B59DC
     nop
.L801B5AFC:
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_knights 801B5B24 AdvanceKnight
# WHAT IT DOES: Moves a knight's bones on by one frame of its motion.
# HOW: The battle's routine sets the bones' turns and gives how far the motion is. When that is 0 the motion is over and is not read again.
# Entry: the knight. Exit: the bones' turns.
.section .text.AdvanceKnight, "ax", @progbits
.globl AdvanceKnight
AdvanceKnight:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lw $a1, 0xBA0($s0)
    addiu $s1, $zero, -0x1
    beq $a1, $s1, .L801B5B64
     nop
    lh $a2, 0xBA4($s0)
    lw $a3, 0xB9C($s0)
    jal ReadAnimationFrame
     addiu $a0, $s0, 0x40
    bne $v0, $zero, .L801B5B64
     sw $v0, 0xBA0($s0)
    sw $s1, 0xBA0($s0)
.L801B5B64:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B5B7C SetupKnightBones
# WHAT IT DOES: Gives a knight its bones.
# HOW: Every bone begins at the end of its parent, which lies the parent's length along z. The file names a bone's model by its distance
#      from the file's start; the highest bit does not count.
# Entry: the bones' part of the knight's file, the knight. Exit: the knight's bones, lengths and models.
.section .text.SetupKnightBones, "ax", @progbits
.globl SetupKnightBones
SetupKnightBones:
    addiu $sp, $sp, -0x8
    addiu $t1, $a0, 0x4
    lhu $v0, 0x0($a0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0xBA4($a1)
    sll $v0, $v0, 16
    sra $t4, $v0, 16
    blez $t4, .L801B5C50
     addu $t2, $zero, $zero
    lui $t5, 0x7FFF
    ori $t5, $t5, 0xFFFF
    addu $a3, $a1, $zero
    addu $a2, $a3, $zero
    addu $t3, $a2, $zero
    addiu $t0, $a0, 0x8
.L801B5BBC:
    lh $v1, 0x0($t1)
    sh $zero, 0x6A($a2)
    sh $zero, 0x68($a2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v0, $v0, 0x40
    addu $v0, $a1, $v0
    sw $v0, 0x70($a2)
    lh $v0, 0x0($t1)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $a1
    lhu $v0, 0xA70($v0)
    nop
    sh $v0, 0x6C($a2)
    lhu $v0, -0x2($t0)
    nop
    sh $v0, 0xA70($t3)
    lw $v0, 0x0($t0)
    nop
    and $v0, $v0, $t5
    beq $v0, $zero, .L801B5C2C
     addu $v0, $a0, $v0
    j .L801B5C30
     sw $v0, 0xAD4($a3)
.L801B5C2C:
    sw $zero, 0xAD4($a3)
.L801B5C30:
    addiu $t0, $t0, 0x8
    addiu $t1, $t1, 0x8
    addiu $a3, $a3, 0x4
    addiu $t3, $t3, 0x2
    addiu $t2, $t2, 0x1
    slt $v0, $t2, $t4
    bne $v0, $zero, .L801B5BBC
     addiu $a2, $a2, 0x34
.L801B5C50:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_knights 801B5C5C StartKnight
# WHAT IT DOES: Brings the next knight in.
# HOW: Starts the task that moves it, waits for its file to be in memory, and sets the knight up from it. The space
#      it moves in is that of a camera of its own, whose eye and aim are taken from a list and turned with the summon.
# Entry: the knight's file, which of the two records it gets, the routine that moves it. Exit: the count of knights goes up.
.section .text.StartKnight, "ax", @progbits
.globl StartKnight
StartKnight:
    addiu $sp, $sp, -0x58
    sw $s1, 0x44($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x40($sp)
    addu $s0, $a1, $zero
    addu $a0, $a2, $zero
    sw $ra, 0x50($sp)
    sw $s3, 0x4C($sp)
    jal StartEffectTask
     sw $s2, 0x48($sp)
    sll $s2, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal WaitForEffectLoad
     addu $s2, $s2, $v0
    lw $a0, 0x4($s1)
    addu $a1, $s0, $zero
    sll $a0, $a0, 2
    jal SetupKnightBones
     addu $a0, $s1, $a0
    lui $s3, %hi(knights_space)
    addiu $s3, $s3, %lo(knights_space)
    addu $a0, $s3, $zero
    ori $v0, $zero, 0x1000
    lw $v1, 0x8($s1)
    lui $a1, %hi(knight_count)
    lw $a1, %lo(knight_count)($a1)
    addiu $a2, $sp, 0x10
    sw $zero, 0xBA0($s0)
    sh $zero, 0x28($s0)
    sh $zero, 0x26($s0)
    sh $zero, 0x24($s0)
    sh $zero, 0xBA8($s0)
    sh $zero, 0xA6C($s0)
    sh $zero, 0xA6A($s0)
    sh $zero, 0xA68($s0)
    sh $v0, 0xBA6($s0)
    sll $v1, $v1, 2
    addu $s1, $s1, $v1
    sll $v0, $a1, 1
    sw $s1, 0xB9C($s0)
    lui $at, %hi(knight_weapon_bones)
    addiu $at, $at, %lo(knight_weapon_bones)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $s1, %hi(knight_views)
    addiu $s1, $s1, %lo(knight_views)
    sh $zero, 0xBAA($s0)
    sh $v0, 0xBB0($s0)
    sll $v0, $a1, 2
    sll $a1, $a1, 4
    lui $at, %hi(knight_table_colours)
    addiu $at, $at, %lo(knight_table_colours)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addu $a1, $a1, $s1
    sh $zero, 0x0($s0)
    sw $v0, 0xBAC($s0)
    jal ApplyMatrixSV
     sw $s0, 0x14($s2)
    addu $a0, $s3, $zero
    addiu $s2, $sp, 0x18
    addu $a2, $s2, $zero
    addiu $s1, $s1, 0x8
    lui $a1, %hi(knight_count)
    lw $a1, %lo(knight_count)($a1)
    lhu $v0, 0x10($sp)
    lui $v1, %hi(D_801EC348)
    lhu $v1, %lo(D_801EC348)($v1)
    lui $a3, %hi(D_801EC34C)
    lhu $a3, %lo(D_801EC34C)($a3)
    lui $t0, %hi(D_801EC350)
    lhu $t0, %lo(D_801EC350)($t0)
    sll $a1, $a1, 4
    addu $a1, $a1, $s1
    addu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x12($sp)
    lhu $v1, 0x14($sp)
    addu $v0, $v0, $a3
    addu $v1, $v1, $t0
    sh $v0, 0x12($sp)
    jal ApplyMatrixSV
     sh $v1, 0x14($sp)
    addiu $s1, $sp, 0x20
    addu $a0, $s1, $zero
    addu $a1, $s2, $zero
    addiu $a2, $sp, 0x10
    lhu $v0, 0x18($sp)
    lui $v1, %hi(D_801EC348)
    lhu $v1, %lo(D_801EC348)($v1)
    lui $a3, %hi(D_801EC34C)
    lhu $a3, %lo(D_801EC34C)($a3)
    lui $t0, %hi(D_801EC350)
    lhu $t0, %lo(D_801EC350)($t0)
    addu $v0, $v0, $v1
    sh $v0, 0x18($sp)
    lhu $v0, 0x1A($sp)
    lhu $v1, 0x1C($sp)
    addu $v0, $v0, $a3
    addu $v1, $v1, $t0
    lui $a3, %hi(cameraUpDirection)
    addiu $a3, $a3, %lo(cameraUpDirection)
    sh $v0, 0x1A($sp)
    jal BuildCameraMatrix
     sh $v1, 0x1C($sp)
    addu $a0, $s1, $zero
    addu $a1, $s3, $zero
    jal CompMatrix
     addiu $a2, $s0, 0xBB4
    lui $v0, %hi(knight_count)
    lw $v0, %lo(knight_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(knight_count)
    sw $v0, %lo(knight_count)($at)
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
