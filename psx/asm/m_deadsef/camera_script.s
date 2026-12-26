# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_deadsef 801B0F18 GetDeadSephirothScenePlace
# WHAT IT DOES: Gives the place of an actor or of one of its parts, as a matrix sees it.
# HOW: Takes the matrix's own place off and turns the rest back.
# Entry: the actor, its part or -1 for the actor itself, the matrix, where the place goes. Exit: the place.
.section .text.GetDeadSephirothScenePlace, "ax", @progbits
.globl GetDeadSephirothScenePlace
GetDeadSephirothScenePlace:
    addiu $sp, $sp, -0x40
    sw $s1, 0x34($sp)
    addu $s1, $a2, $zero
    sw $s0, 0x30($sp)
    addu $s0, $a3, $zero
    addiu $v0, $zero, -0x1
    beq $a1, $v0, .L801B0F48
     sw $ra, 0x38($sp)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    j .L801B0FAC
     nop
.L801B0F48:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x0($s0)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x2($s0)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x4($s0)
.L801B0FAC:
    lhu $v0, 0x0($s0)
    lhu $v1, 0x14($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lhu $v0, 0x2($s0)
    lhu $v1, 0x18($s1)
    addu $a0, $s1, $zero
    subu $v0, $v0, $v1
    sh $v0, 0x2($s0)
    lhu $v0, 0x4($s0)
    lhu $v1, 0x1C($a0)
    addiu $a1, $sp, 0x10
    subu $v0, $v0, $v1
    jal TransposeMatrix
     sh $v0, 0x4($s0)
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lw $ra, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_deadsef 801B1014 RunDeadSephirothCameraScript
# WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
# HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
#      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
#      with a growing speed, along a curve the script names, or at a changing distance from the other point. A point that is tied
#      to an actor stays where it is: the actor's place is taken off it, and added again when the tie ends. One command sets the
#      distance from the eye to the screen. The places go out through the parent matrix; without one they go out as they are. An
#      unknown command ends the task at once. 256 bytes of its stack are never used.
# Entry: nothing; the running task holds the script. Exit: the camera's two places.
.section .text.RunDeadSephirothCameraScript, "ax", @progbits
.globl RunDeadSephirothCameraScript
RunDeadSephirothCameraScript:
    addiu $sp, $sp, -0x130
    sw $s2, 0x120($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x8
    sw $s3, 0x124($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s1, 0x11C($sp)
    sw $s0, 0x118($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(D_1F800004)
    bne $v0, $zero, .L801B1CF0
     sw $ra, 0x128($sp)
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B1A04
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801B43EC)
    sh $v0, %lo(D_801B43EC)($at)
    lui $at, %hi(D_801B4418)
    sh $v0, %lo(D_801B4418)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801B43E2)
    sh $zero, %lo(D_801B43E2)($at)
    lui $at, %hi(D_801B440E)
    sh $zero, %lo(D_801B440E)($at)
    j .L801B1A04
     sh $v0, 0x2($s0)
.L801B10A0:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v1, 0x0($v0)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801B10E4
     nop
    lui $v0, %hi(dead_sephiroth_camera_eye)
    addiu $v0, $v0, %lo(dead_sephiroth_camera_eye)
    lui $at, %hi(dead_sephiroth_camera_point)
    sw $v0, %lo(dead_sephiroth_camera_point)($at)
    lui $v0, %hi(dead_sephiroth_camera_target)
    addiu $v0, $v0, %lo(dead_sephiroth_camera_target)
    j .L801B10FC
     nop
.L801B10E4:
    lui $v0, %hi(dead_sephiroth_camera_target)
    addiu $v0, $v0, %lo(dead_sephiroth_camera_target)
    lui $at, %hi(dead_sephiroth_camera_point)
    sw $v0, %lo(dead_sephiroth_camera_point)($at)
    lui $v0, %hi(dead_sephiroth_camera_eye)
    addiu $v0, $v0, %lo(dead_sephiroth_camera_eye)
.L801B10FC:
    lui $at, %hi(dead_sephiroth_camera_other)
    sw $v0, %lo(dead_sephiroth_camera_other)($at)
    lui $v0, %hi(dead_sephiroth_camera_point)
    lw $v0, %lo(dead_sephiroth_camera_point)($v0)
    andi $v1, $v1, 0xFF3F
    sh $v1, 0x0($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sltiu $v0, $v1, 0xA
    beq $v0, $zero, .L801B19F8
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B1144:
    lw $v1, 0xC($s0)
    lui $a0, %hi(dead_sephiroth_camera_point)
    lw $a0, %lo(dead_sephiroth_camera_point)($a0)
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x10($a0)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x12($a0)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    j .L801B1A04
     sh $v0, 0x14($a0)
.L801B119C:
    jal ReadDeadSephirothCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(dead_sephiroth_camera_point)
    lw $a1, %lo(dead_sephiroth_camera_point)($a1)
    nop
    sh $v0, 0x2($a1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lh $v0, 0x0($v1)
    lh $a0, 0x10($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B11E4
     nop
    break 7
.L801B11E4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B11FC
     lui $at, 0x8000
    bne $v0, $at, .L801B11FC
     nop
    break 6
.L801B11FC:
    mflo $v0
    nop
    sh $v0, 0x20($a1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lh $v0, 0x0($v1)
    lh $a0, 0x12($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1238
     nop
    break 7
.L801B1238:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1250
     lui $at, 0x8000
    bne $v0, $at, .L801B1250
     nop
    break 6
.L801B1250:
    mflo $v0
    nop
    sh $v0, 0x22($a1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lh $v0, 0x0($v1)
    lh $a0, 0x14($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B128C
     nop
    break 7
.L801B128C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B12A4
     lui $at, 0x8000
    bne $v0, $at, .L801B12A4
     nop
    break 6
.L801B12A4:
    mflo $v0
    j .L801B1A04
     sh $v0, 0x24($a1)
.L801B12B0:
    lui $a0, %hi(dead_sephiroth_camera_other)
    lw $a0, %lo(dead_sephiroth_camera_other)($a0)
    lui $a2, %hi(dead_sephiroth_camera_point)
    lw $a2, %lo(dead_sephiroth_camera_point)($a2)
    lhu $v0, 0x10($a0)
    lhu $v1, 0x10($a2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    lh $v0, 0x0($s1)
    nop
    mult $v0, $v0
    lhu $v1, 0x12($a2)
    lhu $v0, 0x12($a0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($s1)
    lhu $v0, 0x2($s1)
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
    sh $v1, 0x4($s1)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $v1, %hi(dead_sephiroth_camera_point)
    lw $v1, %lo(dead_sephiroth_camera_point)($v1)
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
    jal ReadDeadSephirothCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(dead_sephiroth_camera_point)
    lw $a1, %lo(dead_sephiroth_camera_point)($a1)
    nop
    sh $v0, 0x2($a1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x0($s1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x2($s1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x4($s1)
    lh $v0, 0x0($s1)
    lh $a0, 0x10($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B13F8
     nop
    break 7
.L801B13F8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1410
     lui $at, 0x8000
    bne $v0, $at, .L801B1410
     nop
    break 6
.L801B1410:
    mflo $v0
    lh $a0, 0x12($a1)
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1440
     nop
    break 7
.L801B1440:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1458
     lui $at, 0x8000
    bne $v0, $at, .L801B1458
     nop
    break 6
.L801B1458:
    mflo $v0
    lh $a0, 0x14($a1)
    sh $v0, 0x22($a1)
    lhu $v0, 0x4($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1488
     nop
    break 7
.L801B1488:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B14A0
     lui $at, 0x8000
    bne $v0, $at, .L801B14A0
     nop
    break 6
.L801B14A0:
    mflo $v0
    lui $a0, %hi(dead_sephiroth_camera_other)
    lw $a0, %lo(dead_sephiroth_camera_other)($a0)
    sh $v0, 0x24($a1)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B1520
     nop
    lhu $v1, 0x20($a0)
    lhu $v0, 0x2($a1)
    nop
    mult $v1, $v0
    lhu $v0, 0x10($a0)
    mflo $v1
    addu $v0, $v0, $v1
    sh $v0, 0x0($s2)
    lhu $v1, 0x22($a0)
    lhu $v0, 0x2($a1)
    nop
    mult $v1, $v0
    lhu $v0, 0x12($a0)
    mflo $v1
    addu $v0, $v0, $v1
    sh $v0, 0x2($s2)
    lhu $v1, 0x24($a0)
    lhu $v0, 0x2($a1)
    nop
    mult $v1, $v0
    lhu $v0, 0x14($a0)
    mflo $v1
    j .L801B153C
     addu $v0, $v0, $v1
.L801B1520:
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x0($s2)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x2($s2)
    lhu $v0, 0x14($a0)
.L801B153C:
    nop
    sh $v0, 0x4($s2)
    lhu $v0, 0x0($s1)
    lhu $v1, 0x0($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    lh $v0, 0x0($s1)
    nop
    mult $v0, $v0
    lhu $v1, 0x2($s2)
    lhu $v0, 0x2($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($s1)
    lhu $v0, 0x2($s1)
    mflo $a1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    lhu $v1, 0x4($s1)
    lhu $v0, 0x4($s2)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x4($s1)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $a0, %hi(dead_sephiroth_camera_point)
    lw $a0, %lo(dead_sephiroth_camera_point)($a0)
    nop
    lw $a1, 0x4($a0)
    lh $v1, 0x2($a0)
    subu $v0, $v0, $a1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B15E8
     nop
    break 7
.L801B15E8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1600
     lui $at, 0x8000
    bne $v0, $at, .L801B1600
     nop
    break 6
.L801B1600:
    mflo $v0
    j .L801B1A04
     sw $v0, 0x8($a0)
.L801B160C:
    jal ReadDeadSephirothCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(dead_sephiroth_camera_point)
    lw $a1, %lo(dead_sephiroth_camera_point)($a1)
    nop
    sh $v0, 0x2($a1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x10($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x12($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($s1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x14($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lh $v1, 0x20($a1)
    lh $v0, 0x2($a1)
    nop
    mult $v1, $v0
    mflo $a0
    mult $v0, $v0
    lh $v1, 0x0($s1)
    mflo $v0
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B16C8
     nop
    break 7
.L801B16C8:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B16E0
     lui $at, 0x8000
    bne $v1, $at, .L801B16E0
     nop
    break 6
.L801B16E0:
    mflo $v1
    lh $a0, 0x22($a1)
    lh $v0, 0x2($a1)
    nop
    mult $a0, $v0
    mflo $a0
    mult $v0, $v0
    sh $v1, 0x18($a1)
    lhu $v0, 0x2($s1)
    mflo $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1728
     nop
    break 7
.L801B1728:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1740
     lui $at, 0x8000
    bne $v0, $at, .L801B1740
     nop
    break 6
.L801B1740:
    mflo $v0
    lh $a0, 0x24($a1)
    lh $v1, 0x2($a1)
    nop
    mult $a0, $v1
    mflo $a0
    mult $v1, $v1
    sh $v0, 0x1A($a1)
    lhu $v0, 0x4($s1)
    mflo $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1788
     nop
    break 7
.L801B1788:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B17A0
     lui $at, 0x8000
    bne $v0, $at, .L801B17A0
     nop
    break 6
.L801B17A0:
    mflo $v0
    j .L801B1A04
     sh $v0, 0x1C($a1)
.L801B17AC:
    jal ReadDeadSephirothCameraFrames
     addiu $a0, $s0, 0xC
    lui $a0, %hi(dead_sephiroth_camera_point)
    lw $a0, %lo(dead_sephiroth_camera_point)($a0)
    nop
    sh $v0, 0x2($a0)
    lw $a1, 0xC($s0)
    nop
    addiu $v0, $a1, 0x2
    sw $v0, 0xC($s0)
    lh $v0, 0x2($a0)
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B17EC
     nop
    break 7
.L801B17EC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B1804
     lui $at, 0x8000
    bne $v1, $at, .L801B1804
     nop
    break 6
.L801B1804:
    mflo $v1
    lhu $a2, 0x12($a0)
    lhu $a3, 0x14($a0)
    lhu $v0, 0x0($a1)
    lhu $a1, 0x10($a0)
    sw $zero, 0x4($a0)
    sh $a2, 0x1A($a0)
    sh $a3, 0x1C($a0)
    sh $v0, 0x28($a0)
    sh $a1, 0x18($a0)
    sw $v1, 0x8($a0)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x10($a0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x20($a0)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x12($a0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x22($a0)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x14($a0)
    nop
    subu $v0, $v0, $v1
    j .L801B1A04
     sh $v0, 0x24($a0)
.L801B18A0:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lui $v1, %hi(dead_sephiroth_camera_point)
    lw $v1, %lo(dead_sephiroth_camera_point)($v1)
    lhu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L801B18D4
     sh $v0, 0xC($v1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0xC($v1)
.L801B18D4:
    lw $v1, 0xC($s0)
    lui $a2, %hi(dead_sephiroth_camera_point)
    lw $a2, %lo(dead_sephiroth_camera_point)($a2)
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lh $a0, 0xC($a2)
    lhu $a1, 0x0($v1)
    addu $a3, $s1, $zero
    sh $a1, 0xE($a2)
    sll $a1, $a1, 16
    lw $a2, 0x10($s0)
    jal GetDeadSephirothScenePlace
     sra $a1, $a1, 16
    lui $a0, %hi(dead_sephiroth_camera_point)
    lw $a0, %lo(dead_sephiroth_camera_point)($a0)
    lhu $v1, 0x0($s1)
    lhu $v0, 0x10($a0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lhu $v0, 0x12($a0)
    lhu $v1, 0x2($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x12($a0)
    lhu $v0, 0x14($a0)
    lhu $v1, 0x4($s1)
    nop
    subu $v0, $v0, $v1
    j .L801B1A04
     sh $v0, 0x14($a0)
.L801B1950:
    lui $v0, %hi(dead_sephiroth_camera_point)
    lw $v0, %lo(dead_sephiroth_camera_point)($v0)
    lw $a2, 0x10($s0)
    lh $a0, 0xC($v0)
    lh $a1, 0xE($v0)
    jal GetDeadSephirothScenePlace
     addu $a3, $s1, $zero
    lui $a0, %hi(dead_sephiroth_camera_point)
    lw $a0, %lo(dead_sephiroth_camera_point)($a0)
    lhu $v1, 0x0($s1)
    lhu $v0, 0x10($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lhu $v0, 0x12($a0)
    lhu $v1, 0x2($s1)
    nop
    addu $v0, $v0, $v1
    lhu $v1, 0x14($a0)
    sh $v0, 0x12($a0)
    lhu $a1, 0x4($s1)
    addiu $v0, $zero, -0x1
    sh $v0, 0xC($a0)
    addu $v1, $v1, $a1
    j .L801B1A04
     sh $v1, 0x14($a0)
.L801B19B8:
    jal ReadDeadSephirothCameraFrames
     addiu $a0, $s0, 0xC
    lui $v1, %hi(dead_sephiroth_camera_point)
    lw $v1, %lo(dead_sephiroth_camera_point)($v1)
    j .L801B1A04
     sh $v0, 0x2($v1)
.L801B19D0:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v0, 0x0($v0)
    nop
    lui $at, %hi(battleViewDistance)
    sh $v0, %lo(battleViewDistance)($at)
    j .L801B1A04
     nop
.L801B19F8:
    addiu $v0, $zero, -0x1
    j .L801B1F4C
     sh $v0, 0x0($s0)
.L801B1A04:
    lui $v0, %hi(D_801B43E2)
    lh $v0, %lo(D_801B43E2)($v0)
    nop
    beq $v0, $zero, .L801B10A0
     nop
    lui $v0, %hi(D_801B440E)
    lh $v0, %lo(D_801B440E)($v0)
    nop
    beq $v0, $zero, .L801B10A0
     nop
    addu $s2, $zero, $zero
    lui $v0, %hi(dead_sephiroth_camera_eye)
    addiu $v0, $v0, %lo(dead_sephiroth_camera_eye)
    lui $at, %hi(dead_sephiroth_camera_point)
    sw $v0, %lo(dead_sephiroth_camera_point)($at)
    lui $v0, %hi(dead_sephiroth_camera_target)
    addiu $v0, $v0, %lo(dead_sephiroth_camera_target)
    lui $at, %hi(dead_sephiroth_camera_other)
    sw $v0, %lo(dead_sephiroth_camera_other)($at)
.L801B1A50:
    lui $v0, %hi(dead_sephiroth_camera_point)
    lw $v0, %lo(dead_sephiroth_camera_point)($v0)
    nop
    lh $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801B1CB0
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0028)
    addiu $at, $at, %lo(D_801B0028)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B1A8C:
    lui $a0, %hi(dead_sephiroth_camera_point)
    lw $a0, %lo(dead_sephiroth_camera_point)($a0)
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
.L801B1AC8:
    lui $a0, %hi(dead_sephiroth_camera_point)
    lw $a0, %lo(dead_sephiroth_camera_point)($a0)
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
    j .L801B1CAC
     sh $v0, 0x12($a0)
.L801B1B04:
    lui $a1, %hi(dead_sephiroth_camera_point)
    lw $a1, %lo(dead_sephiroth_camera_point)($a1)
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
    lui $a2, %hi(dead_sephiroth_camera_other)
    lw $a2, %lo(dead_sephiroth_camera_other)($a2)
    addu $v0, $v0, $v1
    sw $v0, 0x4($a1)
    lh $v0, 0x10($a2)
    lh $v1, 0x18($a1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($s3)
    lh $v0, 0x12($a2)
    lh $v1, 0x1A($a1)
    addu $a0, $s3, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x4($s3)
    lh $v0, 0x14($a2)
    lh $v1, 0x1C($a1)
    addu $a1, $s1, $zero
    subu $v0, $v0, $v1
    jal VectorNormalS
     sw $v0, 0x8($s3)
    lui $a0, %hi(dead_sephiroth_camera_point)
    lw $a0, %lo(dead_sephiroth_camera_point)($a0)
    lh $v1, 0x0($s1)
    lw $v0, 0x4($a0)
    nop
    mult $v1, $v0
    lui $a1, %hi(dead_sephiroth_camera_other)
    lw $a1, %lo(dead_sephiroth_camera_other)($a1)
    nop
    lhu $v1, 0x10($a1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x10($a0)
    lhu $v0, 0x2($s1)
    lw $v1, 0x4($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v1
    lhu $v1, 0x12($a1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x12($a0)
    lhu $v0, 0x4($s1)
    lw $v1, 0x4($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v1
    lhu $v1, 0x14($a1)
    mflo $v0
    sra $v0, $v0, 12
    j .L801B1CAC
     subu $v1, $v1, $v0
.L801B1C20:
    lui $v0, %hi(dead_sephiroth_camera_point)
    lw $v0, %lo(dead_sephiroth_camera_point)($v0)
    nop
    lw $a0, 0x4($v0)
    lw $v1, 0x8($v0)
    lh $a1, 0x28($v0)
    addu $a0, $a0, $v1
    jal EaseDeadSephirothProgress
     sw $a0, 0x4($v0)
    lui $a0, %hi(dead_sephiroth_camera_point)
    lw $a0, %lo(dead_sephiroth_camera_point)($a0)
    nop
    lh $v1, 0x20($a0)
    nop
    mult $v1, $v0
    mflo $a1
    lh $v1, 0x22($a0)
    nop
    mult $v1, $v0
    mflo $a2
    lh $v1, 0x24($a0)
    nop
    mult $v1, $v0
    sra $a1, $a1, 12
    lhu $v0, 0x18($a0)
    sra $a2, $a2, 12
    addu $v0, $v0, $a1
    sh $v0, 0x10($a0)
    lhu $v0, 0x1A($a0)
    lhu $v1, 0x1C($a0)
    addu $v0, $v0, $a2
    sh $v0, 0x12($a0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
.L801B1CAC:
    sh $v1, 0x14($a0)
.L801B1CB0:
    addiu $s2, $s2, 0x1
    lui $a0, %hi(dead_sephiroth_camera_point)
    lw $a0, %lo(dead_sephiroth_camera_point)($a0)
    lui $v0, %hi(dead_sephiroth_camera_target)
    addiu $v0, $v0, %lo(dead_sephiroth_camera_target)
    lui $at, %hi(dead_sephiroth_camera_point)
    sw $v0, %lo(dead_sephiroth_camera_point)($at)
    lui $v0, %hi(dead_sephiroth_camera_eye)
    addiu $v0, $v0, %lo(dead_sephiroth_camera_eye)
    lui $at, %hi(dead_sephiroth_camera_other)
    sw $v0, %lo(dead_sephiroth_camera_other)($at)
    lhu $v1, 0x2($a0)
    slti $v0, $s2, 0x2
    addiu $v1, $v1, -0x1
    bne $v0, $zero, .L801B1A50
     sh $v1, 0x2($a0)
.L801B1CF0:
    lw $a0, 0x10($s0)
    nop
    beq $a0, $zero, .L801B1EC4
     ori $v0, $zero, 0x9
    lui $s2, %hi(dead_sephiroth_camera_eye)
    addiu $s2, $s2, %lo(dead_sephiroth_camera_eye)
    lh $v1, 0x0($s2)
    nop
    beq $v1, $v0, .L801B1DE8
     nop
    jal SetRotMatrix
     nop
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
    lui $a0, %hi(D_801B43EC)
    lh $a0, %lo(D_801B43EC)($a0)
    addiu $v0, $zero, -0x1
    bne $a0, $v0, .L801B1D48
     nop
    j .L801B1DB8
     addiu $a0, $s2, 0x10
.L801B1D48:
    lui $a1, %hi(D_801B43EE)
    lh $a1, %lo(D_801B43EE)($a1)
    lw $a2, 0x10($s0)
    jal GetDeadSephirothScenePlace
     addu $a3, $s1, $zero
    lhu $v0, %lo(D_1F800000)($s1)
    lui $v1, %hi(D_801B43F0)
    lhu $v1, %lo(D_801B43F0)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800000)($s1)
    lhu $v0, %lo(D_1F800002)($s1)
    lui $a0, %hi(D_801B43F2)
    lhu $a0, %lo(D_801B43F2)($a0)
    lhu $v1, %lo(D_1F800004)($s1)
    lui $a1, %hi(D_801B43F4)
    lhu $a1, %lo(D_801B43F4)($a1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, %lo(D_1F800002)($s1)
    sh $v1, %lo(D_1F800004)($s1)
    lw $a0, 0x10($s0)
    jal SetRotMatrix
     nop
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
    addu $a0, $s1, $zero
.L801B1DB8:
    addu $a1, $s3, $zero
    jal RotTrans
     addiu $a2, $sp, 0x110
    lhu $v0, 0x0($s3)
    lhu $v1, 0x4($s3)
    lhu $a0, 0x8($s3)
    lui $at, %hi(camera_eye)
    sh $v0, %lo(camera_eye)($at)
    lui $at, %hi(D_80158D02)
    sh $v1, %lo(D_80158D02)($at)
    lui $at, %hi(D_80158D04)
    sh $a0, %lo(D_80158D04)($at)
.L801B1DE8:
    lui $a1, %hi(dead_sephiroth_camera_target)
    addiu $a1, $a1, %lo(dead_sephiroth_camera_target)
    lh $v1, 0x0($a1)
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L801B1F4C
     addiu $v0, $zero, -0x1
    lui $a0, %hi(D_801B4418)
    lh $a0, %lo(D_801B4418)($a0)
    nop
    bne $a0, $v0, .L801B1E1C
     nop
    j .L801B1E8C
     addiu $a0, $a1, 0x10
.L801B1E1C:
    lui $a1, %hi(D_801B441A)
    lh $a1, %lo(D_801B441A)($a1)
    lw $a2, 0x10($s0)
    jal GetDeadSephirothScenePlace
     addu $a3, $s1, $zero
    lhu $v0, %lo(D_1F800000)($s1)
    lui $v1, %hi(D_801B441C)
    lhu $v1, %lo(D_801B441C)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800000)($s1)
    lhu $v0, %lo(D_1F800002)($s1)
    lui $a0, %hi(D_801B441E)
    lhu $a0, %lo(D_801B441E)($a0)
    lhu $v1, %lo(D_1F800004)($s1)
    lui $a1, %hi(D_801B4420)
    lhu $a1, %lo(D_801B4420)($a1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, %lo(D_1F800002)($s1)
    sh $v1, %lo(D_1F800004)($s1)
    lw $a0, 0x10($s0)
    jal SetRotMatrix
     nop
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
    addu $a0, $s1, $zero
.L801B1E8C:
    addu $a1, $s3, $zero
    jal RotTrans
     addiu $a2, $sp, 0x110
    lhu $v0, 0x0($s3)
    lhu $v1, 0x4($s3)
    lhu $a0, 0x8($s3)
    lui $at, %hi(camera_target)
    sh $v0, %lo(camera_target)($at)
    lui $at, %hi(D_801031EA)
    sh $v1, %lo(D_801031EA)($at)
    lui $at, %hi(D_801031EC)
    sh $a0, %lo(D_801031EC)($at)
    j .L801B1F4C
     nop
.L801B1EC4:
    lui $v0, %hi(dead_sephiroth_camera_eye)
    lh $v0, %lo(dead_sephiroth_camera_eye)($v0)
    ori $a2, $zero, 0x9
    beq $v0, $a2, .L801B1F08
     nop
    lui $a1, %hi(D_801B43F0)
    addiu $a1, $a1, %lo(D_801B43F0)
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
.L801B1F08:
    lui $v0, %hi(dead_sephiroth_camera_target)
    lh $v0, %lo(dead_sephiroth_camera_target)($v0)
    nop
    beq $v0, $a2, .L801B1F4C
     nop
    lui $a1, %hi(D_801B441C)
    addiu $a1, $a1, %lo(D_801B441C)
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
.L801B1F4C:
    lw $ra, 0x128($sp)
    lw $s3, 0x124($sp)
    lw $s2, 0x120($sp)
    lw $s1, 0x11C($sp)
    lw $s0, 0x118($sp)
    addiu $sp, $sp, 0x130
    jr $ra
     nop

# @table m_deadsef 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B19B8
    .word .L801B1144
    .word .L801B119C
    .word .L801B12B0
    .word .L801B160C
    .word .L801B17AC
    .word .L801B18A0
    .word .L801B1950
    .word .L801B19D0
    .word .L801B19B8

# @table m_deadsef 801B0028 D_801B0028
.section .rodata.D_801B0028, "a", @progbits
.globl D_801B0028
D_801B0028:
    .word .L801B1CB0
    .word .L801B1CB0
    .word .L801B1AC8
    .word .L801B1B04
    .word .L801B1A8C
    .word .L801B1C20
