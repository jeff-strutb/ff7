# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801B1F74 GetKnightsCameraAnchor
# WHAT IT DOES: Gives the place of a knight for the camera.
# HOW: With a bone it is the end of that bone; without one it is the knight's own place. The matrix is not used.
# Entry: which of the two knights, the bone or -1, a matrix, where the place goes. Exit: the place.
.section .text.GetKnightsCameraAnchor, "ax", @progbits
.globl GetKnightsCameraAnchor
GetKnightsCameraAnchor:
    addiu $sp, $sp, -0x38
    addiu $v0, $zero, -0x1
    beq $a1, $v0, .L801B1FD4
     sw $ra, 0x30($sp)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 6
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $v0, %hi(D_801ED244)
    addiu $v0, $v0, %lo(D_801ED244)
    addu $v1, $v1, $v0
    sll $a0, $a1, 1
    addu $a0, $a0, $a1
    sll $a0, $a0, 2
    addu $a0, $a0, $a1
    sll $a0, $a0, 2
    addu $a0, $v1, $a0
    jal GetKnightPartPlace
     addu $a1, $a3, $zero
    j .L801B2038
     nop
.L801B1FD4:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801ED23C)
    addiu $at, $at, %lo(D_801ED23C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x0($a3)
    lui $at, %hi(D_801ED23E)
    addiu $at, $at, %lo(D_801ED23E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x2($a3)
    lui $at, %hi(D_801ED240)
    addiu $at, $at, %lo(D_801ED240)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x4($a3)
.L801B2038:
    lw $ra, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_knights 801B2048 RunKnightsCamera
# WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
# HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
#      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
#      with a growing speed, along a curve, along a curve with a swing to the side, or at a changing distance from the
#      other point. A place can be measured from a knight; taking or leaving a knight changes the numbers, not the place. The places
#      go out through the parent matrix. Without one they go out as they are. An unknown command ends the task at once.
#      256 bytes of its stack are never used.
# Entry: nothing; the running task holds the script. Exit: the camera's two places.
.section .text.RunKnightsCamera, "ax", @progbits
.globl RunKnightsCamera
RunKnightsCamera:
    addiu $sp, $sp, -0x138
    sw $s0, 0x118($sp)
    lui $s0, 0x1F80
    ori $s0, $s0, 0x8
    sw $s4, 0x128($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s3, 0x124($sp)
    sw $s2, 0x120($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s3, %hi(D_1F800004)
    sw $ra, 0x130($sp)
    sw $s5, 0x12C($sp)
    bne $v0, $zero, .L801B2ED0
     sw $s1, 0x11C($sp)
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B2AC4
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801ED190)
    sh $v0, %lo(D_801ED190)($at)
    lui $at, %hi(D_801ED1BC)
    sh $v0, %lo(D_801ED1BC)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801ED186)
    sh $zero, %lo(D_801ED186)($at)
    lui $at, %hi(D_801ED1B2)
    sh $zero, %lo(D_801ED1B2)($at)
    j .L801B2AC4
     sh $v0, 0x2($s2)
.L801B20DC:
    lw $v0, 0xC($s2)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s2)
    lhu $v1, 0x0($v0)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801B2120
     nop
    lui $v0, %hi(knights_eye)
    addiu $v0, $v0, %lo(knights_eye)
    lui $at, %hi(knights_point)
    sw $v0, %lo(knights_point)($at)
    lui $v0, %hi(knights_aim)
    addiu $v0, $v0, %lo(knights_aim)
    j .L801B2138
     nop
.L801B2120:
    lui $v0, %hi(knights_aim)
    addiu $v0, $v0, %lo(knights_aim)
    lui $at, %hi(knights_point)
    sw $v0, %lo(knights_point)($at)
    lui $v0, %hi(knights_eye)
    addiu $v0, $v0, %lo(knights_eye)
.L801B2138:
    lui $at, %hi(knights_other_point)
    sw $v0, %lo(knights_other_point)($at)
    lui $v0, %hi(knights_point)
    lw $v0, %lo(knights_point)($v0)
    andi $v1, $v1, 0xFF3F
    sh $v1, 0x0($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sltiu $v0, $v1, 0xC
    beq $v0, $zero, .L801B2AB8
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B2180:
    lw $v1, 0xC($s2)
    lui $a0, %hi(knights_point)
    lw $a0, %lo(knights_point)($a0)
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x10($a0)
    lw $v1, 0xC($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x12($a0)
    lw $v1, 0xC($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lhu $v0, 0x0($v1)
    j .L801B2AC4
     sh $v0, 0x14($a0)
.L801B21D8:
    jal ReadKnightsCameraFrames
     addiu $a0, $s2, 0xC
    lui $a1, %hi(knights_point)
    lw $a1, %lo(knights_point)($a1)
    nop
    sh $v0, 0x2($a1)
    lw $v1, 0xC($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lh $v0, 0x0($v1)
    lh $a0, 0x10($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B2220
     nop
    break 7
.L801B2220:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2238
     lui $at, 0x8000
    bne $v0, $at, .L801B2238
     nop
    break 6
.L801B2238:
    mflo $v0
    nop
    sh $v0, 0x20($a1)
    lw $v1, 0xC($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lh $v0, 0x0($v1)
    lh $a0, 0x12($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B2274
     nop
    break 7
.L801B2274:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B228C
     lui $at, 0x8000
    bne $v0, $at, .L801B228C
     nop
    break 6
.L801B228C:
    mflo $v0
    nop
    sh $v0, 0x22($a1)
    lw $v1, 0xC($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lh $v0, 0x0($v1)
    lh $a0, 0x14($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B22C8
     nop
    break 7
.L801B22C8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B22E0
     lui $at, 0x8000
    bne $v0, $at, .L801B22E0
     nop
    break 6
.L801B22E0:
    mflo $v0
    j .L801B2AC4
     sh $v0, 0x24($a1)
.L801B22EC:
    lui $a0, %hi(knights_other_point)
    lw $a0, %lo(knights_other_point)($a0)
    lui $a2, %hi(knights_point)
    lw $a2, %lo(knights_point)($a2)
    lhu $v0, 0x10($a0)
    lhu $v1, 0x10($a2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s3)
    lh $v0, 0x0($s3)
    nop
    mult $v0, $v0
    lhu $v1, 0x12($a2)
    lhu $v0, 0x12($a0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($s3)
    lhu $v0, 0x2($s3)
    mflo $a1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    lhu $v1, 0x14($a0)
    lhu $v0, 0x14($a2)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x4($s3)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $v1, %hi(knights_point)
    lw $v1, %lo(knights_point)($v1)
    nop
    sw $v0, 0x4($v1)
    lwl $v0, 0x13($v1)
    lwr $v0, 0x10($v1)
    lwl $a1, 0x17($v1)
    lwr $a1, 0x14($v1)
    swl $v0, 0x1B($v1)
    swr $v0, 0x18($v1)
    swl $a1, 0x1F($v1)
    swr $a1, 0x1C($v1)
    jal ReadKnightsCameraFrames
     addiu $a0, $s2, 0xC
    lui $a1, %hi(knights_point)
    lw $a1, %lo(knights_point)($a1)
    nop
    sh $v0, 0x2($a1)
    lw $v1, 0xC($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x0($s3)
    lw $v1, 0xC($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x2($s3)
    lw $v1, 0xC($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x4($s3)
    lh $v0, 0x0($s3)
    lh $a0, 0x10($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B2434
     nop
    break 7
.L801B2434:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B244C
     lui $at, 0x8000
    bne $v0, $at, .L801B244C
     nop
    break 6
.L801B244C:
    mflo $v0
    lh $a0, 0x12($a1)
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s3)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B247C
     nop
    break 7
.L801B247C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2494
     lui $at, 0x8000
    bne $v0, $at, .L801B2494
     nop
    break 6
.L801B2494:
    mflo $v0
    lh $a0, 0x14($a1)
    sh $v0, 0x22($a1)
    lhu $v0, 0x4($s3)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B24C4
     nop
    break 7
.L801B24C4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B24DC
     lui $at, 0x8000
    bne $v0, $at, .L801B24DC
     nop
    break 6
.L801B24DC:
    mflo $v0
    lui $a0, %hi(knights_other_point)
    lw $a0, %lo(knights_other_point)($a0)
    sh $v0, 0x24($a1)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B255C
     nop
    lhu $v1, 0x20($a0)
    lhu $v0, 0x2($a1)
    nop
    mult $v1, $v0
    lhu $v0, 0x10($a0)
    mflo $v1
    addu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lhu $v1, 0x22($a0)
    lhu $v0, 0x2($a1)
    nop
    mult $v1, $v0
    lhu $v0, 0x12($a0)
    mflo $v1
    addu $v0, $v0, $v1
    sh $v0, 0x2($s0)
    lhu $v1, 0x24($a0)
    lhu $v0, 0x2($a1)
    nop
    mult $v1, $v0
    lhu $v0, 0x14($a0)
    mflo $v1
    j .L801B2578
     addu $v0, $v0, $v1
.L801B255C:
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x0($s0)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x2($s0)
    lhu $v0, 0x14($a0)
.L801B2578:
    nop
    sh $v0, 0x4($s0)
    lhu $v0, 0x0($s3)
    lhu $v1, 0x0($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s3)
    lh $v0, 0x0($s3)
    nop
    mult $v0, $v0
    lhu $v1, 0x2($s0)
    lhu $v0, 0x2($s3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($s3)
    lhu $v0, 0x2($s3)
    mflo $a1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    lhu $v1, 0x4($s3)
    lhu $v0, 0x4($s0)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x4($s3)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $a0, %hi(knights_point)
    lw $a0, %lo(knights_point)($a0)
    nop
    lw $a1, 0x4($a0)
    lh $v1, 0x2($a0)
    subu $v0, $v0, $a1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B2624
     nop
    break 7
.L801B2624:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B263C
     lui $at, 0x8000
    bne $v0, $at, .L801B263C
     nop
    break 6
.L801B263C:
    mflo $v0
    j .L801B2AC4
     sw $v0, 0x8($a0)
.L801B2648:
    jal ReadKnightsCameraFrames
     addiu $a0, $s2, 0xC
    lui $a1, %hi(knights_point)
    lw $a1, %lo(knights_point)($a1)
    nop
    sh $v0, 0x2($a1)
    lw $v1, 0xC($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x10($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s3)
    lw $v1, 0xC($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x12($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($s3)
    lw $v1, 0xC($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x14($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x4($s3)
    lh $v1, 0x20($a1)
    lh $v0, 0x2($a1)
    nop
    mult $v1, $v0
    mflo $a0
    mult $v0, $v0
    lh $v1, 0x0($s3)
    mflo $v0
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B2704
     nop
    break 7
.L801B2704:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B271C
     lui $at, 0x8000
    bne $v1, $at, .L801B271C
     nop
    break 6
.L801B271C:
    mflo $v1
    lh $a0, 0x22($a1)
    lh $v0, 0x2($a1)
    nop
    mult $a0, $v0
    mflo $a0
    mult $v0, $v0
    sh $v1, 0x18($a1)
    lhu $v0, 0x2($s3)
    mflo $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B2764
     nop
    break 7
.L801B2764:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B277C
     lui $at, 0x8000
    bne $v0, $at, .L801B277C
     nop
    break 6
.L801B277C:
    mflo $v0
    lh $a0, 0x24($a1)
    lh $v1, 0x2($a1)
    nop
    mult $a0, $v1
    mflo $a0
    mult $v1, $v1
    sh $v0, 0x1A($a1)
    lhu $v0, 0x4($s3)
    mflo $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B27C4
     nop
    break 7
.L801B27C4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B27DC
     lui $at, 0x8000
    bne $v0, $at, .L801B27DC
     nop
    break 6
.L801B27DC:
    mflo $v0
    j .L801B2AC4
     sh $v0, 0x1C($a1)
.L801B27E8:
    jal ReadKnightsCameraFrames
     addiu $a0, $s2, 0xC
    lui $a0, %hi(knights_point)
    lw $a0, %lo(knights_point)($a0)
    nop
    sh $v0, 0x2($a0)
    lw $a1, 0xC($s2)
    nop
    addiu $v0, $a1, 0x2
    sw $v0, 0xC($s2)
    lh $v0, 0x2($a0)
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B2828
     nop
    break 7
.L801B2828:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B2840
     lui $at, 0x8000
    bne $v1, $at, .L801B2840
     nop
    break 6
.L801B2840:
    mflo $v1
    lhu $a2, 0x12($a0)
    lhu $a3, 0x14($a0)
    lhu $v0, 0x0($a1)
    lhu $a1, 0x10($a0)
    sw $zero, 0x4($a0)
    sh $a2, 0x1A($a0)
    sh $a3, 0x1C($a0)
    j .L801B2900
     sh $v0, 0x28($a0)
.L801B2868:
    jal ReadKnightsCameraFrames
     addiu $a0, $s2, 0xC
    lui $a0, %hi(knights_point)
    lw $a0, %lo(knights_point)($a0)
    nop
    sh $v0, 0x2($a0)
    lw $v1, 0xC($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x28($a0)
    lw $a1, 0xC($s2)
    nop
    addiu $v0, $a1, 0x2
    sw $v0, 0xC($s2)
    lh $v0, 0x2($a0)
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B28C4
     nop
    break 7
.L801B28C4:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B28DC
     lui $at, 0x8000
    bne $v1, $at, .L801B28DC
     nop
    break 6
.L801B28DC:
    mflo $v1
    lhu $a2, 0x12($a0)
    lhu $a3, 0x14($a0)
    lhu $v0, 0x0($a1)
    lhu $a1, 0x10($a0)
    sw $zero, 0x4($a0)
    sh $a2, 0x1A($a0)
    sh $a3, 0x1C($a0)
    sh $v0, 0x2A($a0)
.L801B2900:
    sh $a1, 0x18($a0)
    sw $v1, 0x8($a0)
    lw $v1, 0xC($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x10($a0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x20($a0)
    lw $v1, 0xC($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x12($a0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x22($a0)
    lw $v1, 0xC($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x14($a0)
    nop
    subu $v0, $v0, $v1
    j .L801B2AC4
     sh $v0, 0x24($a0)
.L801B2978:
    lw $v1, 0xC($s2)
    lui $a2, %hi(knights_point)
    lw $a2, %lo(knights_point)($a2)
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0xC($a2)
    lw $v1, 0xC($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s2)
    lh $a0, 0xC($a2)
    lhu $a1, 0x0($v1)
    addu $a3, $s3, $zero
    sh $a1, 0xE($a2)
    sll $a1, $a1, 16
    lw $a2, 0x10($s2)
    jal GetKnightsCameraAnchor
     sra $a1, $a1, 16
    lui $a0, %hi(knights_point)
    lw $a0, %lo(knights_point)($a0)
    lhu $v1, 0x0($s3)
    lhu $v0, 0x10($a0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lhu $v0, 0x12($a0)
    lhu $v1, 0x2($s3)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x12($a0)
    lhu $v0, 0x14($a0)
    lhu $v1, 0x4($s3)
    nop
    subu $v0, $v0, $v1
    j .L801B2AC4
     sh $v0, 0x14($a0)
.L801B2A10:
    lui $v0, %hi(knights_point)
    lw $v0, %lo(knights_point)($v0)
    lw $a2, 0x10($s2)
    lh $a0, 0xC($v0)
    lh $a1, 0xE($v0)
    jal GetKnightsCameraAnchor
     addu $a3, $s3, $zero
    lui $a0, %hi(knights_point)
    lw $a0, %lo(knights_point)($a0)
    lhu $v1, 0x0($s3)
    lhu $v0, 0x10($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lhu $v0, 0x12($a0)
    lhu $v1, 0x2($s3)
    nop
    addu $v0, $v0, $v1
    lhu $v1, 0x14($a0)
    sh $v0, 0x12($a0)
    lhu $a1, 0x4($s3)
    addiu $v0, $zero, -0x1
    sh $v0, 0xC($a0)
    addu $v1, $v1, $a1
    j .L801B2AC4
     sh $v1, 0x14($a0)
.L801B2A78:
    jal ReadKnightsCameraFrames
     addiu $a0, $s2, 0xC
    lui $v1, %hi(knights_point)
    lw $v1, %lo(knights_point)($v1)
    j .L801B2AC4
     sh $v0, 0x2($v1)
.L801B2A90:
    lw $v0, 0xC($s2)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s2)
    lhu $v0, 0x0($v0)
    nop
    lui $at, %hi(battleViewDistance)
    sh $v0, %lo(battleViewDistance)($at)
    j .L801B2AC4
     nop
.L801B2AB8:
    addiu $v0, $zero, -0x1
    j .L801B312C
     sh $v0, 0x0($s2)
.L801B2AC4:
    lui $v0, %hi(D_801ED186)
    lh $v0, %lo(D_801ED186)($v0)
    nop
    beq $v0, $zero, .L801B20DC
     nop
    lui $v0, %hi(D_801ED1B2)
    lh $v0, %lo(D_801ED1B2)($v0)
    nop
    beq $v0, $zero, .L801B20DC
     addu $s5, $zero, $zero
    lui $v0, %hi(knights_eye)
    addiu $v0, $v0, %lo(knights_eye)
    lui $at, %hi(knights_point)
    sw $v0, %lo(knights_point)($at)
    lui $v0, %hi(knights_aim)
    addiu $v0, $v0, %lo(knights_aim)
    lui $at, %hi(knights_other_point)
    sw $v0, %lo(knights_other_point)($at)
.L801B2B0C:
    lui $v0, %hi(knights_point)
    lw $v0, %lo(knights_point)($v0)
    nop
    lh $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L801B2E90
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0030)
    addiu $at, $at, %lo(D_801B0030)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B2B48:
    lui $a0, %hi(knights_point)
    lw $a0, %lo(knights_point)($a0)
    nop
    lhu $v0, 0x20($a0)
    lhu $v1, 0x18($a0)
    lhu $a1, 0x1A($a0)
    lhu $a2, 0x1C($a0)
    addu $v0, $v0, $v1
    sh $v0, 0x20($a0)
    lhu $v0, 0x22($a0)
    lhu $v1, 0x24($a0)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x22($a0)
    sh $v1, 0x24($a0)
.L801B2B84:
    lui $a0, %hi(knights_point)
    lw $a0, %lo(knights_point)($a0)
    nop
    lhu $v0, 0x10($a0)
    lhu $v1, 0x20($a0)
    lhu $a1, 0x22($a0)
    lhu $a2, 0x24($a0)
    addu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lhu $v0, 0x12($a0)
    lhu $v1, 0x14($a0)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    j .L801B2E8C
     sh $v0, 0x12($a0)
.L801B2BC0:
    lui $a1, %hi(knights_point)
    lw $a1, %lo(knights_point)($a1)
    nop
    lhu $v0, 0x18($a1)
    lhu $v1, 0x20($a1)
    lhu $a0, 0x22($a1)
    lhu $a2, 0x24($a1)
    addu $v0, $v0, $v1
    sh $v0, 0x18($a1)
    lhu $v0, 0x1A($a1)
    lhu $v1, 0x1C($a1)
    addu $v0, $v0, $a0
    sh $v0, 0x1A($a1)
    lw $v0, 0x4($a1)
    addu $v1, $v1, $a2
    sh $v1, 0x1C($a1)
    lw $v1, 0x8($a1)
    lui $a2, %hi(knights_other_point)
    lw $a2, %lo(knights_other_point)($a2)
    addu $v0, $v0, $v1
    sw $v0, 0x4($a1)
    lh $v0, 0x10($a2)
    lh $v1, 0x18($a1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($s4)
    lh $v0, 0x12($a2)
    lh $v1, 0x1A($a1)
    addu $a0, $s4, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x4($s4)
    lh $v0, 0x14($a2)
    lh $v1, 0x1C($a1)
    addu $a1, $s3, $zero
    subu $v0, $v0, $v1
    jal VectorNormalS
     sw $v0, 0x8($s4)
    lui $a0, %hi(knights_point)
    lw $a0, %lo(knights_point)($a0)
    lh $v1, 0x0($s3)
    lw $v0, 0x4($a0)
    nop
    mult $v1, $v0
    lui $a1, %hi(knights_other_point)
    lw $a1, %lo(knights_other_point)($a1)
    nop
    lhu $v1, 0x10($a1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x10($a0)
    lhu $v0, 0x2($s3)
    lw $v1, 0x4($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v1
    lhu $v1, 0x12($a1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x12($a0)
    lhu $v0, 0x4($s3)
    lw $v1, 0x4($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v1
    lhu $v1, 0x14($a1)
    mflo $v0
    sra $v0, $v0, 12
    j .L801B2E8C
     subu $v1, $v1, $v0
.L801B2CDC:
    lui $v0, %hi(knights_point)
    lw $v0, %lo(knights_point)($v0)
    nop
    lw $a0, 0x4($v0)
    lw $v1, 0x8($v0)
    lh $a1, 0x28($v0)
    addu $a0, $a0, $v1
    jal EaseKnightsShare
     sw $a0, 0x4($v0)
    lui $a0, %hi(knights_point)
    lw $a0, %lo(knights_point)($a0)
    nop
    lh $v1, 0x20($a0)
    addu $s0, $v0, $zero
    mult $v1, $s0
    mflo $v1
    lh $v0, 0x22($a0)
    nop
    mult $v0, $s0
    mflo $a1
    lh $v0, 0x24($a0)
    nop
    mult $v0, $s0
    sra $v1, $v1, 12
    lhu $v0, 0x18($a0)
    sra $a1, $a1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lhu $v0, 0x1A($a0)
    lhu $v1, 0x1C($a0)
    j .L801B2E7C
     addu $v0, $v0, $a1
.L801B2D5C:
    lui $v1, %hi(knights_point)
    lw $v1, %lo(knights_point)($v1)
    nop
    lw $v0, 0x4($v1)
    lw $a0, 0x8($v1)
    lh $a1, 0x28($v1)
    addu $v0, $v0, $a0
    addu $s0, $v0, $zero
    addu $a0, $s0, $zero
    j .L801B2DB4
     sw $s0, 0x4($v1)
.L801B2D88:
    lui $a2, %hi(knights_point)
    lw $a2, %lo(knights_point)($a2)
    nop
    lw $v0, 0x4($a2)
    lw $v1, 0x8($a2)
    lh $a1, 0x28($a2)
    addu $v0, $v0, $v1
    addu $s0, $v0, $zero
    addu $a0, $s0, $zero
    subu $a1, $zero, $a1
    sw $s0, 0x4($a2)
.L801B2DB4:
    jal EaseKnightsShare
     nop
    srl $a0, $v0, 31
    addu $a0, $a0, $v0
    jal rsin
     sra $a0, $a0, 1
    lui $a1, %hi(knights_point)
    lw $a1, %lo(knights_point)($a1)
    nop
    lh $v1, 0x2A($a1)
    nop
    mult $v0, $v1
    addu $a0, $s0, $zero
    lh $a1, 0x28($a1)
    mflo $v0
    jal EaseKnightsShare
     sra $s1, $v0, 12
    lui $a0, %hi(knights_point)
    lw $a0, %lo(knights_point)($a0)
    nop
    lh $v1, 0x20($a0)
    addu $s0, $v0, $zero
    mult $v1, $s0
    mflo $a1
    lh $v0, 0x24($a0)
    nop
    mult $v0, $s1
    mflo $v1
    lh $v0, 0x22($a0)
    nop
    mult $v0, $s0
    mflo $a2
    lh $v0, 0x24($a0)
    nop
    mult $v0, $s0
    sra $a1, $a1, 12
    mflo $a3
    lh $v0, 0x20($a0)
    sra $v1, $v1, 12
    mult $v0, $s1
    sra $a2, $a2, 12
    lhu $v0, 0x18($a0)
    sra $a3, $a3, 12
    addu $v0, $v0, $a1
    subu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lhu $v0, 0x1A($a0)
    lhu $v1, 0x1C($a0)
    addu $v0, $v0, $a2
    addu $v1, $v1, $a3
.L801B2E7C:
    sh $v0, 0x12($a0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
.L801B2E8C:
    sh $v1, 0x14($a0)
.L801B2E90:
    addiu $s5, $s5, 0x1
    lui $a0, %hi(knights_point)
    lw $a0, %lo(knights_point)($a0)
    lui $v0, %hi(knights_aim)
    addiu $v0, $v0, %lo(knights_aim)
    lui $at, %hi(knights_point)
    sw $v0, %lo(knights_point)($at)
    lui $v0, %hi(knights_eye)
    addiu $v0, $v0, %lo(knights_eye)
    lui $at, %hi(knights_other_point)
    sw $v0, %lo(knights_other_point)($at)
    lhu $v1, 0x2($a0)
    slti $v0, $s5, 0x2
    addiu $v1, $v1, -0x1
    bne $v0, $zero, .L801B2B0C
     sh $v1, 0x2($a0)
.L801B2ED0:
    lw $a0, 0x10($s2)
    nop
    beq $a0, $zero, .L801B30A4
     ori $v0, $zero, 0xB
    lui $s0, %hi(knights_eye)
    addiu $s0, $s0, %lo(knights_eye)
    lh $v1, 0x0($s0)
    nop
    beq $v1, $v0, .L801B2FC8
     nop
    jal SetRotMatrix
     nop
    lw $a0, 0x10($s2)
    jal SetTransMatrix
     nop
    lui $a0, %hi(D_801ED190)
    lh $a0, %lo(D_801ED190)($a0)
    addiu $v0, $zero, -0x1
    bne $a0, $v0, .L801B2F28
     nop
    j .L801B2F98
     addiu $a0, $s0, 0x10
.L801B2F28:
    lui $a1, %hi(D_801ED192)
    lh $a1, %lo(D_801ED192)($a1)
    lw $a2, 0x10($s2)
    jal GetKnightsCameraAnchor
     addu $a3, $s3, $zero
    lhu $v0, %lo(D_1F800000)($s3)
    lui $v1, %hi(D_801ED194)
    lhu $v1, %lo(D_801ED194)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800000)($s3)
    lhu $v0, %lo(D_1F800002)($s3)
    lui $a0, %hi(D_801ED196)
    lhu $a0, %lo(D_801ED196)($a0)
    lhu $v1, %lo(D_1F800004)($s3)
    lui $a1, %hi(D_801ED198)
    lhu $a1, %lo(D_801ED198)($a1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, %lo(D_1F800002)($s3)
    sh $v1, %lo(D_1F800004)($s3)
    lw $a0, 0x10($s2)
    jal SetRotMatrix
     nop
    lw $a0, 0x10($s2)
    jal SetTransMatrix
     nop
    addu $a0, $s3, $zero
.L801B2F98:
    addu $a1, $s4, $zero
    jal RotTrans
     addiu $a2, $sp, 0x110
    lhu $v0, 0x0($s4)
    lhu $v1, 0x4($s4)
    lhu $a0, 0x8($s4)
    lui $at, %hi(camera_eye)
    sh $v0, %lo(camera_eye)($at)
    lui $at, %hi(D_80158D02)
    sh $v1, %lo(D_80158D02)($at)
    lui $at, %hi(D_80158D04)
    sh $a0, %lo(D_80158D04)($at)
.L801B2FC8:
    lui $a1, %hi(knights_aim)
    addiu $a1, $a1, %lo(knights_aim)
    lh $v1, 0x0($a1)
    ori $v0, $zero, 0xB
    beq $v1, $v0, .L801B312C
     addiu $v0, $zero, -0x1
    lui $a0, %hi(D_801ED1BC)
    lh $a0, %lo(D_801ED1BC)($a0)
    nop
    bne $a0, $v0, .L801B2FFC
     nop
    j .L801B306C
     addiu $a0, $a1, 0x10
.L801B2FFC:
    lui $a1, %hi(D_801ED1BE)
    lh $a1, %lo(D_801ED1BE)($a1)
    lw $a2, 0x10($s2)
    jal GetKnightsCameraAnchor
     addu $a3, $s3, $zero
    lhu $v0, %lo(D_1F800000)($s3)
    lui $v1, %hi(D_801ED1C0)
    lhu $v1, %lo(D_801ED1C0)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800000)($s3)
    lhu $v0, %lo(D_1F800002)($s3)
    lui $a0, %hi(D_801ED1C2)
    lhu $a0, %lo(D_801ED1C2)($a0)
    lhu $v1, %lo(D_1F800004)($s3)
    lui $a1, %hi(D_801ED1C4)
    lhu $a1, %lo(D_801ED1C4)($a1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, %lo(D_1F800002)($s3)
    sh $v1, %lo(D_1F800004)($s3)
    lw $a0, 0x10($s2)
    jal SetRotMatrix
     nop
    lw $a0, 0x10($s2)
    jal SetTransMatrix
     nop
    addu $a0, $s3, $zero
.L801B306C:
    addu $a1, $s4, $zero
    jal RotTrans
     addiu $a2, $sp, 0x110
    lhu $v0, 0x0($s4)
    lhu $v1, 0x4($s4)
    lhu $a0, 0x8($s4)
    lui $at, %hi(camera_target)
    sh $v0, %lo(camera_target)($at)
    lui $at, %hi(D_801031EA)
    sh $v1, %lo(D_801031EA)($at)
    lui $at, %hi(D_801031EC)
    sh $a0, %lo(D_801031EC)($at)
    j .L801B312C
     nop
.L801B30A4:
    lui $v0, %hi(knights_eye)
    lh $v0, %lo(knights_eye)($v0)
    ori $a2, $zero, 0xB
    beq $v0, $a2, .L801B30E8
     nop
    lui $a1, %hi(D_801ED194)
    addiu $a1, $a1, %lo(D_801ED194)
    lui $a0, %hi(camera_eye)
    addiu $a0, $a0, %lo(camera_eye)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
.L801B30E8:
    lui $v0, %hi(knights_aim)
    lh $v0, %lo(knights_aim)($v0)
    nop
    beq $v0, $a2, .L801B312C
     nop
    lui $a1, %hi(D_801ED1C0)
    addiu $a1, $a1, %lo(D_801ED1C0)
    lui $a0, %hi(camera_target)
    addiu $a0, $a0, %lo(camera_target)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
.L801B312C:
    lw $ra, 0x130($sp)
    lw $s5, 0x12C($sp)
    lw $s4, 0x128($sp)
    lw $s3, 0x124($sp)
    lw $s2, 0x120($sp)
    lw $s1, 0x11C($sp)
    lw $s0, 0x118($sp)
    addiu $sp, $sp, 0x138
    jr $ra
     nop

# @table m_knights 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B2A78
    .word .L801B2180
    .word .L801B21D8
    .word .L801B22EC
    .word .L801B2648
    .word .L801B27E8
    .word .L801B2868
    .word .L801B2868
    .word .L801B2978
    .word .L801B2A10
    .word .L801B2A90
    .word .L801B2A78

# @table m_knights 801B0030 D_801B0030
.section .rodata.D_801B0030, "a", @progbits
.globl D_801B0030
D_801B0030:
    .word .L801B2E90
    .word .L801B2E90
    .word .L801B2B84
    .word .L801B2BC0
    .word .L801B2B48
    .word .L801B2CDC
    .word .L801B2D5C
    .word .L801B2D88

# @routine m_knights 801B3154 StartKnightsCamera
# WHAT IT DOES: Starts the task that runs the camera script.
# HOW: Takes the last place among the effect tasks, whether it is free or not, and gives it what the script needs.
# Entry: the script, the matrix its places are measured in, a number that is kept but not read. Exit: nothing.
.section .text.StartKnightsCamera, "ax", @progbits
.globl StartKnightsCamera
StartKnightsCamera:
    lui $v1, %hi(effect_task_count)
    lhu $v1, %lo(effect_task_count)($v1)
    lui $v0, %hi(RunKnightsCamera)
    addiu $v0, $v0, %lo(RunKnightsCamera)
    lui $at, %hi(last_effect_task_routine)
    sw $v0, %lo(last_effect_task_routine)($at)
    lui $at, %hi(last_effect_task_state)
    sh $zero, %lo(last_effect_task_state)($at)
    lui $at, %hi(last_effect_task_script)
    sw $a0, %lo(last_effect_task_script)($at)
    lui $at, %hi(last_effect_task_matrix)
    sw $a1, %lo(last_effect_task_matrix)($at)
    lui $at, %hi(last_effect_task_variant)
    sh $a2, %lo(last_effect_task_variant)($at)
    addiu $v1, $v1, 0x1
    lui $at, %hi(effect_task_count)
    sh $v1, %lo(effect_task_count)($at)
    jr $ra
     nop
