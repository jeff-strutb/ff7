# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_heist 801B048C DrawHasteClock
# WHAT IT DOES: Moves and draws one of the clocks.
# HOW: A clock circles the middle of the target on an arm. After 20 frames each waits until it comes past one of four sides as the
#      camera sees them: before, behind, left or right. From there it flies to a corner of the picture near the camera. Two models are
#      drawn, the second a little further out; both grow for 20 frames.
# Entry: nothing; the running task has the middle in its place, the turns in stepX, stepY and valueB, where on the circle the clock is in
#        stepZ, the length of the arm in stepC, the size in valueD, its growth in stepD and the side in valueE. Exit: nothing.
.section .text.DrawHasteClock, "ax", @progbits
.globl DrawHasteClock
DrawHasteClock:
    addiu $sp, $sp, -0xE8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0xE0($sp)
    sw $s5, 0xDC($sp)
    sw $s4, 0xD8($sp)
    sw $s3, 0xD4($sp)
    sw $s2, 0xD0($sp)
    sw $s1, 0xCC($sp)
    sw $s0, 0xC8($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lhu $v0, 0x14($s4)
    addiu $a0, $sp, 0x10
    sh $v0, 0x10($sp)
    lhu $v0, 0x10($s4)
    lhu $v1, 0xC($s4)
    addiu $a1, $sp, 0x28
    sh $zero, 0x14($sp)
    addiu $v0, $v0, -0x400
    addu $v1, $v1, $v0
    jal RotMatrix
     sh $v1, 0x12($sp)
    addiu $a0, $sp, 0x10
    lhu $v0, 0x12($s4)
    addiu $a1, $sp, 0x68
    jal RotMatrix
     sh $v0, 0x14($sp)
    addiu $a0, $sp, 0x18
    addiu $s0, $sp, 0x48
    sh $zero, 0x18($sp)
    lhu $v0, 0xE($s4)
    lhu $v1, 0x10($s4)
    addu $a1, $s0, $zero
    sh $zero, 0x1C($sp)
    addu $v0, $v0, $v1
    jal RotMatrix
     sh $v0, 0x1A($sp)
    addu $a0, $s0, $zero
    addiu $s1, $sp, 0x20
    addu $a1, $s1, $zero
    lhu $v0, 0x16($s4)
    addiu $a2, $sp, 0x3C
    sh $zero, 0x22($sp)
    sh $zero, 0x24($sp)
    jal ApplyMatrix
     sh $v0, 0x20($sp)
    lh $v1, 0x2($s4)
    nop
    sll $v0, $v1, 1
    addu $t7, $v0, $v1
    addu $v1, $t7, $zero
    slti $v0, $v1, 0x3D
    bne $v0, $zero, .L801B0574
     addu $a0, $s0, $zero
    ori $v1, $zero, 0x3C
.L801B0574:
    addu $a1, $s1, $zero
    lhu $v0, 0x20($sp)
    addiu $a2, $sp, 0x7C
    addu $v0, $v0, $v1
    jal ApplyMatrix
     sh $v0, 0x20($sp)
    lh $v1, 0x4($s4)
    lw $v0, 0x3C($sp)
    nop
    addu $a2, $v1, $v0
    sw $a2, 0x3C($sp)
    lh $v0, 0x6($s4)
    lw $v1, 0x40($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x40($sp)
    lh $v1, 0x8($s4)
    lw $v0, 0x44($sp)
    nop
    addu $t1, $v1, $v0
    sw $t1, 0x44($sp)
    lh $v0, 0x4($s4)
    lw $v1, 0x7C($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x7C($sp)
    lh $v0, 0x6($s4)
    lw $v1, 0x80($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x80($sp)
    lh $v0, 0x8($s4)
    lw $v1, 0x84($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x84($sp)
    lh $v0, 0x1C($s4)
    nop
    bne $v0, $zero, .L801B0704
     nop
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B06F4
     addiu $s1, $sp, 0x98
    addu $a0, $s1, $zero
    lh $v0, 0x4($s4)
    lui $a3, %hi(camera_eye)
    lh $a3, %lo(camera_eye)($a3)
    lui $v1, %hi(D_801031EC)
    lh $v1, %lo(D_801031EC)($v1)
    lui $t0, %hi(D_80158D04)
    lh $t0, %lo(D_80158D04)($t0)
    addu $a1, $s1, $zero
    sw $zero, 0x9C($sp)
    subu $v0, $v0, $a2
    sw $v0, 0x98($sp)
    lh $a2, 0x8($s4)
    lui $v0, %hi(camera_target)
    lh $v0, %lo(camera_target)($v0)
    subu $v1, $v1, $t0
    sw $zero, 0xAC($sp)
    sw $v1, 0xB0($sp)
    subu $v0, $v0, $a3
    subu $a2, $a2, $t1
    sw $v0, 0xA8($sp)
    jal func_8003A08C
     sw $a2, 0xA0($sp)
    addiu $s0, $sp, 0xA8
    addu $a0, $s0, $zero
    jal func_8003A08C
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal AngleBetweenVectors
     addiu $a2, $sp, 0xB8
    addu $t7, $v0, $zero
    slti $v0, $t7, 0x81
    beq $v0, $zero, .L801B06B8
     ori $v0, $zero, 0x4
    sh $v0, 0x1C($s4)
.L801B06B8:
    addiu $v0, $t7, -0x780
    sltiu $v0, $v0, 0x101
    beq $v0, $zero, .L801B06CC
     ori $v0, $zero, 0x2
    sh $v0, 0x1C($s4)
.L801B06CC:
    addiu $v0, $t7, -0x380
    sltiu $v0, $v0, 0x101
    beq $v0, $zero, .L801B06F4
     nop
    lw $v0, 0xBC($sp)
    nop
    bgtz $v0, .L801B06F0
     ori $v0, $zero, 0x3
    ori $v0, $zero, 0x1
.L801B06F0:
    sh $v0, 0x1C($s4)
.L801B06F4:
    lh $v0, 0x1C($s4)
    nop
    beq $v0, $zero, .L801B0A40
     nop
.L801B0704:
    lh $v1, 0x1C($s4)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801B0750
     ori $v0, $zero, 0x40
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L801B0730
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801B0780
     addiu $v0, $zero, -0x50
    j .L801B0798
     addiu $a0, $sp, 0x18
.L801B0730:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L801B0760
     ori $v0, $zero, 0x20
    ori $v0, $zero, 0x4
    beq $v1, $v0, .L801B0770
     addiu $v0, $zero, -0x40
    j .L801B0798
     addiu $a0, $sp, 0x18
.L801B0750:
    ori $s5, $zero, 0x10
    sh $v0, 0x18($sp)
    j .L801B078C
     addiu $v0, $zero, -0x50
.L801B0760:
    ori $s5, $zero, 0xC
    sh $v0, 0x18($sp)
    j .L801B078C
     ori $v0, $zero, 0x40
.L801B0770:
    ori $s5, $zero, 0xA
    sh $v0, 0x18($sp)
    j .L801B078C
     addiu $v0, $zero, -0x60
.L801B0780:
    ori $s5, $zero, 0x15
    sh $v0, 0x18($sp)
    ori $v0, $zero, 0x60
.L801B078C:
    sh $v0, 0x1A($sp)
    sh $zero, 0x1C($sp)
    addiu $a0, $sp, 0x18
.L801B0798:
    addiu $s1, $sp, 0x48
    jal RotMatrix
     addu $a1, $s1, $zero
    lui $s2, %hi(battle_camera_matrix)
    addiu $s2, $s2, %lo(battle_camera_matrix)
    addu $a0, $s2, $zero
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    lui $s3, %hi(camera_target)
    addiu $s3, $s3, %lo(camera_target)
    addu $a2, $s0, $zero
    lui $v0, %hi(camera_eye)
    lhu $v0, %lo(camera_eye)($v0)
    lhu $v1, 0x0($s3)
    lui $a3, %hi(D_801031EA)
    lhu $a3, %lo(D_801031EA)($a3)
    lui $t0, %hi(D_801031EC)
    lhu $t0, %lo(D_801031EC)($t0)
    subu $v0, $v0, $v1
    sh $v0, 0x20($sp)
    lui $v0, %hi(D_80158D02)
    lhu $v0, %lo(D_80158D02)($v0)
    lui $v1, %hi(D_80158D04)
    lhu $v1, %lo(D_80158D04)($v1)
    subu $v0, $v0, $a3
    subu $v1, $v1, $t0
    sh $v0, 0x22($sp)
    jal ApplyMatrixSV
     sh $v1, 0x24($sp)
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal ApplyMatrixSV
     addu $a2, $s0, $zero
    addu $a0, $s2, $zero
    jal TransposeMatrix
     addu $a1, $s1, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lhu $v1, 0x20($sp)
    lhu $v0, 0x0($s3)
    lw $t5, 0x3C($sp)
    addu $v1, $v1, $v0
    sll $a1, $v1, 16
    sra $a1, $a1, 16
    subu $a2, $a1, $t5
    div $zero, $a2, $s5
    bne $s5, $zero, .L801B0864
     nop
    break 7
.L801B0864:
    addiu $at, $zero, -0x1
    bne $s5, $at, .L801B087C
     lui $at, 0x8000
    bne $a2, $at, .L801B087C
     nop
    break 6
.L801B087C:
    mflo $a2
    lhu $a0, 0x24($sp)
    lui $a3, %hi(D_801031EC)
    lhu $a3, %lo(D_801031EC)($a3)
    sh $v1, 0x20($sp)
    lhu $v1, 0x22($sp)
    lui $v0, %hi(D_801031EA)
    lhu $v0, %lo(D_801031EA)($v0)
    addu $a0, $a0, $a3
    sh $a0, 0x24($sp)
    addu $v1, $v1, $v0
    sh $v1, 0x22($sp)
    lh $v0, 0x2($s4)
    nop
    addiu $t7, $v0, -0x14
    mult $a2, $t7
    lw $t4, 0x40($sp)
    sll $v1, $v1, 16
    mflo $t0
    sra $v1, $v1, 16
    subu $v0, $v1, $t4
    div $zero, $v0, $s5
    bne $s5, $zero, .L801B08E0
     nop
    break 7
.L801B08E0:
    addiu $at, $zero, -0x1
    bne $s5, $at, .L801B08F8
     lui $at, 0x8000
    bne $v0, $at, .L801B08F8
     nop
    break 6
.L801B08F8:
    mflo $v0
    nop
    mult $v0, $t7
    lw $t3, 0x44($sp)
    sll $a0, $a0, 16
    mflo $a3
    sra $a0, $a0, 16
    subu $v0, $a0, $t3
    div $zero, $v0, $s5
    bne $s5, $zero, .L801B0928
     nop
    break 7
.L801B0928:
    addiu $at, $zero, -0x1
    bne $s5, $at, .L801B0940
     lui $at, 0x8000
    bne $v0, $at, .L801B0940
     nop
    break 6
.L801B0940:
    mflo $v0
    nop
    mult $v0, $t7
    lw $t2, 0x7C($sp)
    mflo $a2
    subu $a1, $a1, $t2
    div $zero, $a1, $s5
    bne $s5, $zero, .L801B0968
     nop
    break 7
.L801B0968:
    addiu $at, $zero, -0x1
    bne $s5, $at, .L801B0980
     lui $at, 0x8000
    bne $a1, $at, .L801B0980
     nop
    break 6
.L801B0980:
    mflo $a1
    nop
    mult $a1, $t7
    lw $t1, 0x80($sp)
    mflo $a1
    subu $v1, $v1, $t1
    div $zero, $v1, $s5
    bne $s5, $zero, .L801B09A8
     nop
    break 7
.L801B09A8:
    addiu $at, $zero, -0x1
    bne $s5, $at, .L801B09C0
     lui $at, 0x8000
    bne $v1, $at, .L801B09C0
     nop
    break 6
.L801B09C0:
    mflo $v1
    nop
    mult $v1, $t7
    lw $v1, 0x84($sp)
    mflo $v0
    subu $a0, $a0, $v1
    div $zero, $a0, $s5
    bne $s5, $zero, .L801B09E8
     nop
    break 7
.L801B09E8:
    addiu $at, $zero, -0x1
    bne $s5, $at, .L801B0A00
     lui $at, 0x8000
    bne $a0, $at, .L801B0A00
     nop
    break 6
.L801B0A00:
    mflo $a0
    nop
    mult $a0, $t7
    addu $t0, $t0, $t5
    sw $t0, 0x3C($sp)
    addu $a3, $a3, $t4
    sw $a3, 0x40($sp)
    addu $a2, $a2, $t3
    sw $a2, 0x44($sp)
    addu $a1, $a1, $t2
    sw $a1, 0x7C($sp)
    addu $v0, $v0, $t1
    sw $v0, 0x80($sp)
    mflo $v0
    addu $v0, $v0, $v1
    sw $v0, 0x84($sp)
.L801B0A40:
    lui $s2, %hi(battle_camera_matrix)
    addiu $s2, $s2, %lo(battle_camera_matrix)
    addu $a0, $s2, $zero
    addiu $a1, $sp, 0x28
    addiu $s0, $sp, 0x48
    lh $v0, 0x18($s4)
    addu $a2, $s0, $zero
    sw $v0, 0x90($sp)
    sw $v0, 0x8C($sp)
    jal CompMatrix
     sw $v0, 0x88($sp)
    addu $a0, $s0, $zero
    addiu $s1, $sp, 0x88
    jal ScaleMatrix
     addu $a1, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $s3, %hi(D_1F800000)
    lui $a3, %hi(haste_packet_pointer)
    lw $a3, %lo(haste_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(haste_clock_mesh)
    addiu $v0, $v0, %lo(haste_clock_mesh)
    sw $v0, %lo(D_1F800000)($s3)
    ori $v0, $zero, 0x80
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
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s2, $zero
    addiu $a1, $sp, 0x68
    lui $at, %hi(haste_packet_pointer)
    sw $v0, %lo(haste_packet_pointer)($at)
    jal CompMatrix
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lh $v0, 0x2($s4)
    lw $v1, 0x64($sp)
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    jal ScaleMatrix
     sw $v1, 0x64($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a3, %hi(haste_packet_pointer)
    lw $a3, %lo(haste_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(haste_second_model)
    addiu $v0, $v0, %lo(haste_second_model)
    sw $v0, %lo(D_1F800000)($s3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s4)
    lui $at, %hi(haste_packet_pointer)
    sw $v0, %lo(haste_packet_pointer)($at)
    slti $v1, $v1, 0x29
    bne $v1, $zero, .L801B0B78
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0B78:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0C34
     nop
    lhu $v0, 0xC($s4)
    nop
    addiu $v0, $v0, -0x100
    sh $v0, 0xC($s4)
    lhu $v0, 0x12($s4)
    lh $v1, 0x1C($s4)
    addiu $v0, $v0, 0x180
    beq $v1, $zero, .L801B0BD4
     sh $v0, 0x12($s4)
    lhu $v0, 0xC($s4)
    nop
    addiu $v0, $v0, 0x180
    sh $v0, 0xC($s4)
    lhu $v0, 0x14($s4)
    lh $v1, 0x1C($s4)
    addiu $v0, $v0, 0x40
    bne $v1, $zero, .L801B0BE4
     sh $v0, 0x14($s4)
.L801B0BD4:
    lhu $v0, 0xE($s4)
    nop
    addiu $v0, $v0, -0x100
    sh $v0, 0xE($s4)
.L801B0BE4:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B0C14
     nop
    lhu $v0, 0x18($s4)
    lhu $a0, 0x1A($s4)
    lh $v1, 0x2($s4)
    addu $v0, $v0, $a0
    slti $v1, $v1, 0x14
    bne $v1, $zero, .L801B0C24
     sh $v0, 0x18($s4)
.L801B0C14:
    lh $v0, 0x1C($s4)
    nop
    beq $v0, $zero, .L801B0C34
     nop
.L801B0C24:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B0C34:
    lw $ra, 0xE0($sp)
    lw $s5, 0xDC($sp)
    lw $s4, 0xD8($sp)
    lw $s3, 0xD4($sp)
    lw $s2, 0xD0($sp)
    lw $s1, 0xCC($sp)
    lw $s0, 0xC8($sp)
    addiu $sp, $sp, 0xE8
    jr $ra
     nop

# @routine m_heist 801B0C5C SetHasteClockShape
# WHAT IT DOES: Gives the mesh of the clocks a shape.
# HOW: Copies its 130 points.
# Entry: shape: the points. Exit: nothing.
.section .text.SetHasteClockShape, "ax", @progbits
.globl SetHasteClockShape
SetHasteClockShape:
    addu $t0, $zero, $zero
    lui $a3, %hi(D_801B92D8)
    addiu $a3, $a3, %lo(D_801B92D8)
    addu $a2, $a0, $zero
.L801B0C6C:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    swl $v1, 0x7($a3)
    swr $v1, 0x4($a3)
    addiu $a3, $a3, 0x8
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x82
    bne $v0, $zero, .L801B0C6C
     addiu $a2, $a2, 0x8
    jr $ra
     nop

# @routine m_heist 801B0CA8 MakeHasteShapeSteps
# WHAT IT DOES: Works out how far each point of the mesh goes from one shape to another.
# HOW: Subtracts the points one by one.
# Entry: from, to: the two shapes. steps: takes the ways. Exit: nothing.
.section .text.MakeHasteShapeSteps, "ax", @progbits
.globl MakeHasteShapeSteps
MakeHasteShapeSteps:
    addu $a3, $zero, $zero
.L801B0CAC:
    lhu $v0, 0x0($a1)
    lhu $v1, 0x0($a0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($a2)
    lhu $v0, 0x2($a1)
    lhu $v1, 0x2($a0)
    addiu $a3, $a3, 0x1
    subu $v0, $v0, $v1
    sh $v0, 0x2($a2)
    lhu $v1, 0x4($a0)
    addiu $a0, $a0, 0x8
    lhu $v0, 0x4($a1)
    addiu $a1, $a1, 0x8
    subu $v0, $v0, $v1
    sh $v0, 0x4($a2)
    slti $v0, $a3, 0x82
    bne $v0, $zero, .L801B0CAC
     addiu $a2, $a2, 0x8
    jr $ra
     nop

# @routine m_heist 801B0D00 RunHasteShapes
# WHAT IT DOES: Changes the shape of the clocks' mesh, and tells the battle of the hits.
# HOW: Goes from the first shape to the second in frames 1 to 6 and on to the third from frame 7. The library adds a part of the way to
#      each point. Frame 20 reports the hits and ends the task.
# Entry: nothing; the running task has how far the change is in valueD and its speed in stepD. Exit: nothing.
.section .text.RunHasteShapes, "ax", @progbits
.globl RunHasteShapes
RunHasteShapes:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B0E6C
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x7
    beq $v0, $zero, .L801B0D88
     ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B0D78
     ori $v0, $zero, 0x2AA
    lui $a0, %hi(haste_shape_1)
    addiu $a0, $a0, %lo(haste_shape_1)
    lui $a1, %hi(haste_shape_2)
    addiu $a1, $a1, %lo(haste_shape_2)
    lui $a2, %hi(haste_shape_steps)
    addiu $a2, $a2, %lo(haste_shape_steps)
    sh $zero, 0x18($s1)
    jal MakeHasteShapeSteps
     sh $v0, 0x1A($s1)
.L801B0D78:
    lui $a0, %hi(haste_shape_1)
    addiu $a0, $a0, %lo(haste_shape_1)
    j .L801B0DC0
     nop
.L801B0D88:
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L801B0DB8
     ori $v0, $zero, 0x333
    lui $a0, %hi(haste_shape_2)
    addiu $a0, $a0, %lo(haste_shape_2)
    lui $a1, %hi(haste_shape_3)
    addiu $a1, $a1, %lo(haste_shape_3)
    lui $a2, %hi(haste_shape_steps)
    addiu $a2, $a2, %lo(haste_shape_steps)
    sh $zero, 0x18($s1)
    jal MakeHasteShapeSteps
     sh $v0, 0x1A($s1)
.L801B0DB8:
    lui $a0, %hi(haste_shape_2)
    addiu $a0, $a0, %lo(haste_shape_2)
.L801B0DC0:
    jal SetHasteClockShape
     nop
    lui $a0, %hi(D_801B92D8)
    addiu $a0, $a0, %lo(D_801B92D8)
    lui $a1, %hi(haste_shape_steps)
    addiu $a1, $a1, %lo(haste_shape_steps)
    lh $a3, 0x18($s1)
    jal gteMIMefunc
     ori $a2, $zero, 0x82
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B0E30
     nop
    addu $s0, $zero, $zero
    ori $s2, $zero, 0x1
.L801B0DFC:
    lui $v1, %hi(haste_targets)
    lw $v1, %lo(haste_targets)($v1)
    sllv $v0, $s2, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B0E1C
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B0E1C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B0DFC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0E30:
    lhu $v0, 0x18($s1)
    lhu $v1, 0x1A($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1001
    bne $v0, $zero, .L801B0E5C
     ori $v0, $zero, 0x1000
    sh $v0, 0x18($s1)
.L801B0E5C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0E6C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_heist 801B0E88 SetUpHaste
# WHAT IT DOES: Starts the four clocks and the change of their shape.
# HOW: Around a single target the circle fits its body, but is never wider than 1900. Around several it has a fixed size and height. The
#      other three clocks are copies of the first, each a quarter of the circle further.
# Entry: nothing; the targets are in the global. Exit: nothing; the task ends at once.
.section .text.SetUpHaste, "ax", @progbits
.globl SetUpHaste
SetUpHaste:
    addiu $sp, $sp, -0x28
    addu $v1, $zero, $zero
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $a1, %hi(haste_targets)
    lw $a1, %lo(haste_targets)($a1)
    ori $a0, $zero, 0x1
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sllv $v0, $a0, $v1
.L801B0EB8:
    and $v0, $v0, $a1
    beq $v0, $zero, .L801B0ED4
     nop
    addiu $s0, $s0, 0x1
    bne $s0, $a0, .L801B0ED4
     nop
    addu $s1, $v1, $zero
.L801B0ED4:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0EB8
     sllv $v0, $a0, $v1
    lui $a0, %hi(RunHasteShapes)
    addiu $a0, $a0, %lo(RunHasteShapes)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawHasteClock)
    addiu $a0, $a0, %lo(DrawHasteClock)
    jal StartEffectTask
     nop
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    ori $v0, $zero, 0x1
    bne $s0, $v0, .L801B0FAC
     addu $a0, $s1, $zero
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s3, 0x4
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0xE0
    sh $v0, 0x16($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x76D
    bne $v0, $zero, .L801B0FCC
     ori $v0, $zero, 0x76C
    j .L801B0FCC
     sh $v0, 0x16($s3)
.L801B0FAC:
    lui $a0, %hi(haste_targets)
    lw $a0, %lo(haste_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s3, 0x4
    addiu $v0, $zero, -0x380
    sh $v0, 0x6($s3)
    ori $v0, $zero, 0x540
    sh $v0, 0x16($s3)
.L801B0FCC:
    lui $s2, %hi(DrawHasteClock)
    addiu $s2, $s2, %lo(DrawHasteClock)
    addu $a0, $s2, $zero
    ori $s1, $zero, 0x400
    ori $v0, $zero, 0x100
    sh $zero, 0x14($s3)
    sh $zero, 0x12($s3)
    sh $zero, 0xE($s3)
    sh $zero, 0xC($s3)
    sh $zero, 0x10($s3)
    sh $s1, 0x18($s3)
    sh $v0, 0x1A($s3)
    jal StartEffectTask
     sh $zero, 0x1C($s3)
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    addu $a2, $v0, $s0
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    sh $zero, 0x14($a2)
    sh $zero, 0x12($a2)
    sh $zero, 0xE($a2)
    sh $zero, 0xC($a2)
    sh $s1, 0x10($a2)
    lhu $v0, 0x16($s3)
    nop
    sh $v0, 0x16($a2)
    lhu $v0, 0x18($s3)
    nop
    sh $v0, 0x18($a2)
    lhu $v0, 0x1A($s3)
    addu $a0, $s2, $zero
    sh $zero, 0x1C($a2)
    jal StartEffectTask
     sh $v0, 0x1A($a2)
    sll $v0, $v0, 5
    addu $a2, $v0, $s0
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    ori $v0, $zero, 0x800
    sh $zero, 0x14($a2)
    sh $zero, 0x12($a2)
    sh $zero, 0xE($a2)
    sh $zero, 0xC($a2)
    sh $v0, 0x10($a2)
    lhu $v0, 0x16($s3)
    nop
    sh $v0, 0x16($a2)
    lhu $v0, 0x18($s3)
    nop
    sh $v0, 0x18($a2)
    lhu $v0, 0x1A($s3)
    addu $a0, $s2, $zero
    sh $zero, 0x1C($a2)
    jal StartEffectTask
     sh $v0, 0x1A($a2)
    sll $v0, $v0, 5
    addu $a2, $v0, $s0
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    ori $v0, $zero, 0xC00
    sh $zero, 0x14($a2)
    sh $zero, 0x12($a2)
    sh $zero, 0xE($a2)
    sh $zero, 0xC($a2)
    sh $v0, 0x10($a2)
    lhu $v0, 0x16($s3)
    nop
    sh $v0, 0x16($a2)
    lhu $v0, 0x18($s3)
    nop
    sh $v0, 0x18($a2)
    lhu $v0, 0x1A($s3)
    lui $a0, %hi(haste_shape_1)
    addiu $a0, $a0, %lo(haste_shape_1)
    sh $zero, 0x1C($a2)
    jal SetHasteClockShape
     sh $v0, 0x1A($a2)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_heist 801B1170 StartHasteTasks
# WHAT IT DOES: Loads the texture and starts Haste with its sound.
# HOW: The task that changes the packet buffer comes first, then the one that sets up the clocks.
# Entry: targets: the mask of the targets. Exit: nothing.
.section .text.StartHasteTasks, "ax", @progbits
.globl StartHasteTasks
StartHasteTasks:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(HastePacketBufferTask)
    addiu $a0, $a0, %lo(HastePacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a0, %hi(haste_textures)
    addiu $a0, $a0, %lo(haste_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(haste_packet_task)
    sw $v0, %lo(haste_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpHaste)
    addiu $a0, $a0, %lo(SetUpHaste)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    lui $at, %hi(haste_targets)
    sw $a0, %lo(haste_targets)($at)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x53
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
