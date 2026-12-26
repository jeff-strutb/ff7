# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_antlion 801B0D60 EaseWhirlsandShare
# WHAT IT DOES: Bends an even move so that it ends softly, or begins softly when the amount is below zero.
# HOW: The upper bits of the amount tell how often the part goes through a sine. Its low eight bits then mix the result with the part as it came.
# Entry: the part done, 0x1000 for all; the amount. Exit: the part to use.
.section .text.EaseWhirlsandShare, "ax", @progbits
.globl EaseWhirlsandShare
EaseWhirlsandShare:
    addiu $sp, $sp, -0x38
    sw $s2, 0x28($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x2C($sp)
    addu $s3, $a0, $zero
    sw $ra, 0x30($sp)
    sw $s1, 0x24($sp)
    blez $s2, .L801B0DC0
     sw $s0, 0x20($sp)
    sra $s1, $s2, 8
    blez $s1, .L801B0E10
     addu $s0, $zero, $zero
.L801B0D90:
    bgez $a0, .L801B0D9C
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B0D9C:
    jal rsin
     sra $a0, $v0, 2
    addu $a0, $v0, $zero
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s1
    bne $v0, $zero, .L801B0D90
     nop
    j .L801B0E14
     andi $v0, $s2, 0xFF
.L801B0DC0:
    bgez $s2, .L801B0E38
     addu $v0, $a0, $zero
    subu $s2, $zero, $s2
    sra $s1, $s2, 8
    ori $v0, $zero, 0x1000
    subu $a0, $v0, $a0
    blez $s1, .L801B0E0C
     addu $s0, $zero, $zero
.L801B0DE0:
    bgez $a0, .L801B0DEC
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B0DEC:
    jal rsin
     sra $a0, $v0, 2
    addu $a0, $v0, $zero
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s1
    bne $v0, $zero, .L801B0DE0
     nop
    ori $v0, $zero, 0x1000
.L801B0E0C:
    subu $a0, $v0, $a0
.L801B0E10:
    andi $v0, $s2, 0xFF
.L801B0E14:
    addiu $s1, $v0, 0x1
    mult $a0, $s1
    mflo $v0
    ori $v1, $zero, 0x100
    subu $v1, $v1, $s1
    mult $s3, $v1
    mflo $v1
    addu $v0, $v0, $v1
    sra $v0, $v0, 8
.L801B0E38:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_antlion 801B0E58 GetWhirlsandActorPlace
# WHAT IT DOES: Tells where an actor or one of its bones is, as seen from a matrix.
# HOW: Takes the matrix's place away and turns the rest by the opposite of its turn.
# Entry: the actor, the bone or -1 for the actor's own place, the matrix, room for the place. Exit: the place.
.section .text.GetWhirlsandActorPlace, "ax", @progbits
.globl GetWhirlsandActorPlace
GetWhirlsandActorPlace:
    addiu $sp, $sp, -0x40
    sw $s1, 0x34($sp)
    addu $s1, $a2, $zero
    sw $s0, 0x30($sp)
    addu $s0, $a3, $zero
    addiu $v0, $zero, -0x1
    beq $a1, $v0, .L801B0E88
     sw $ra, 0x38($sp)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    j .L801B0EE0
     nop
.L801B0E88:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E48)
    addu $at, $at, $v0
    lhu $v1, %lo(D_80151E48)($at)
    nop
    sh $v1, 0x0($s0)
    lui $at, %hi(D_80151E4A)
    addu $at, $at, $v0
    lhu $v1, %lo(D_80151E4A)($at)
    nop
    sh $v1, 0x2($s0)
    lui $at, %hi(D_80151E4C)
    addu $at, $at, $v0
    lhu $v0, %lo(D_80151E4C)($at)
    nop
    sh $v0, 0x4($s0)
.L801B0EE0:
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

# @routine m_antlion 801B0F48 RunWhirlsandCamera
# WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at, and sets how wide it sees.
# HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
#      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
#      with a growing speed, softly along a sine by a given amount, or at a changing distance from the other point. A point that is tied to an actor
#      keeps its place relative to that actor, so its place is changed over when the tie begins and ends. The places go out through the parent
#      matrix; without one they go out as they are. An unknown command ends the task at once. 256 bytes of its stack are never used.
# Entry: nothing; the running task holds the script. Exit: the camera's two places.
.section .text.RunWhirlsandCamera, "ax", @progbits
.globl RunWhirlsandCamera
RunWhirlsandCamera:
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
    bne $v0, $zero, .L801B1C30
     sw $ra, 0x128($sp)
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B1948
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801E40EC)
    sh $v0, %lo(D_801E40EC)($at)
    lui $at, %hi(D_801E4118)
    sh $v0, %lo(D_801E4118)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801E40E2)
    sh $zero, %lo(D_801E40E2)($at)
    lui $at, %hi(D_801E410E)
    sh $zero, %lo(D_801E410E)($at)
    j .L801B1948
     sh $v0, 0x2($s0)
.L801B0FD4:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v1, 0x0($v0)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801B1018
     nop
    lui $v0, %hi(whirlsand_eye)
    addiu $v0, $v0, %lo(whirlsand_eye)
    lui $at, %hi(whirlsand_point)
    sw $v0, %lo(whirlsand_point)($at)
    lui $v0, %hi(whirlsand_aim)
    addiu $v0, $v0, %lo(whirlsand_aim)
    j .L801B1030
     nop
.L801B1018:
    lui $v0, %hi(whirlsand_aim)
    addiu $v0, $v0, %lo(whirlsand_aim)
    lui $at, %hi(whirlsand_point)
    sw $v0, %lo(whirlsand_point)($at)
    lui $v0, %hi(whirlsand_eye)
    addiu $v0, $v0, %lo(whirlsand_eye)
.L801B1030:
    lui $at, %hi(whirlsand_other_point)
    sw $v0, %lo(whirlsand_other_point)($at)
    lui $v0, %hi(whirlsand_point)
    lw $v0, %lo(whirlsand_point)($v0)
    andi $v1, $v1, 0xFF3F
    sh $v1, 0x0($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sltiu $v0, $v1, 0xA
    beq $v0, $zero, .L801B193C
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addu $at, $at, $v0
    lw $v0, %lo(D_801B0000)($at)
    nop
    jr $v0
     nop
.L801B1074:
    lw $v1, 0xC($s0)
    lui $a0, %hi(whirlsand_point)
    lw $a0, %lo(whirlsand_point)($a0)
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
    j .L801B1948
     sh $v0, 0x14($a0)
.L801B10CC:
    jal ReadWhirlsandCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(whirlsand_point)
    lw $a1, %lo(whirlsand_point)($a1)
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
    bne $v1, $zero, .L801B1114
     nop
    break 7
.L801B1114:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B112C
     lui $at, 0x8000
    bne $v0, $at, .L801B112C
     nop
    break 6
.L801B112C:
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
    bne $v1, $zero, .L801B1168
     nop
    break 7
.L801B1168:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1180
     lui $at, 0x8000
    bne $v0, $at, .L801B1180
     nop
    break 6
.L801B1180:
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
    bne $v1, $zero, .L801B11BC
     nop
    break 7
.L801B11BC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B11D4
     lui $at, 0x8000
    bne $v0, $at, .L801B11D4
     nop
    break 6
.L801B11D4:
    mflo $v0
    j .L801B1948
     sh $v0, 0x24($a1)
.L801B11E0:
    lui $a0, %hi(whirlsand_other_point)
    lw $a0, %lo(whirlsand_other_point)($a0)
    lui $a2, %hi(whirlsand_point)
    lw $a2, %lo(whirlsand_point)($a2)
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
    lui $v1, %hi(whirlsand_point)
    lw $v1, %lo(whirlsand_point)($v1)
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
    jal ReadWhirlsandCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(whirlsand_point)
    lw $a1, %lo(whirlsand_point)($a1)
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
    bne $v1, $zero, .L801B1328
     nop
    break 7
.L801B1328:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1340
     lui $at, 0x8000
    bne $v0, $at, .L801B1340
     nop
    break 6
.L801B1340:
    mflo $v0
    lh $a0, 0x12($a1)
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1370
     nop
    break 7
.L801B1370:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1388
     lui $at, 0x8000
    bne $v0, $at, .L801B1388
     nop
    break 6
.L801B1388:
    mflo $v0
    lh $a0, 0x14($a1)
    sh $v0, 0x22($a1)
    lhu $v0, 0x4($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B13B8
     nop
    break 7
.L801B13B8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B13D0
     lui $at, 0x8000
    bne $v0, $at, .L801B13D0
     nop
    break 6
.L801B13D0:
    mflo $v0
    lui $a0, %hi(whirlsand_other_point)
    lw $a0, %lo(whirlsand_other_point)($a0)
    sh $v0, 0x24($a1)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B1450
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
    j .L801B146C
     addu $v0, $v0, $v1
.L801B1450:
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x0($s2)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x2($s2)
    lhu $v0, 0x14($a0)
.L801B146C:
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
    lui $a0, %hi(whirlsand_point)
    lw $a0, %lo(whirlsand_point)($a0)
    nop
    lw $a1, 0x4($a0)
    lh $v1, 0x2($a0)
    subu $v0, $v0, $a1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1518
     nop
    break 7
.L801B1518:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1530
     lui $at, 0x8000
    bne $v0, $at, .L801B1530
     nop
    break 6
.L801B1530:
    mflo $v0
    j .L801B1948
     sw $v0, 0x8($a0)
.L801B153C:
    jal ReadWhirlsandCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(whirlsand_point)
    lw $a1, %lo(whirlsand_point)($a1)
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
    nop
    nop
    mult $v0, $v0
    lh $v1, 0x0($s1)
    mflo $v0
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B1600
     nop
    break 7
.L801B1600:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B1618
     lui $at, 0x8000
    bne $v1, $at, .L801B1618
     nop
    break 6
.L801B1618:
    mflo $v1
    lh $a0, 0x22($a1)
    lh $v0, 0x2($a1)
    nop
    mult $a0, $v0
    mflo $a0
    nop
    nop
    mult $v0, $v0
    sh $v1, 0x18($a1)
    lhu $v0, 0x2($s1)
    mflo $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1668
     nop
    break 7
.L801B1668:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1680
     lui $at, 0x8000
    bne $v0, $at, .L801B1680
     nop
    break 6
.L801B1680:
    mflo $v0
    lh $a0, 0x24($a1)
    lh $v1, 0x2($a1)
    nop
    mult $a0, $v1
    mflo $a0
    nop
    nop
    mult $v1, $v1
    sh $v0, 0x1A($a1)
    lhu $v0, 0x4($s1)
    mflo $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B16D0
     nop
    break 7
.L801B16D0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B16E8
     lui $at, 0x8000
    bne $v0, $at, .L801B16E8
     nop
    break 6
.L801B16E8:
    mflo $v0
    j .L801B1948
     sh $v0, 0x1C($a1)
.L801B16F4:
    jal ReadWhirlsandCameraFrames
     addiu $a0, $s0, 0xC
    lui $a0, %hi(whirlsand_point)
    lw $a0, %lo(whirlsand_point)($a0)
    nop
    sh $v0, 0x2($a0)
    lw $a1, 0xC($s0)
    nop
    addiu $v0, $a1, 0x2
    sw $v0, 0xC($s0)
    lh $v0, 0x2($a0)
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B1734
     nop
    break 7
.L801B1734:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B174C
     lui $at, 0x8000
    bne $v1, $at, .L801B174C
     nop
    break 6
.L801B174C:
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
    j .L801B1948
     sh $v0, 0x24($a0)
.L801B17E8:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lui $v1, %hi(whirlsand_point)
    lw $v1, %lo(whirlsand_point)($v1)
    lhu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L801B181C
     sh $v0, 0xC($v1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0xC($v1)
.L801B181C:
    lw $v1, 0xC($s0)
    lui $a2, %hi(whirlsand_point)
    lw $a2, %lo(whirlsand_point)($a2)
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lh $a0, 0xC($a2)
    lhu $a1, 0x0($v1)
    addu $a3, $s1, $zero
    sh $a1, 0xE($a2)
    sll $a1, $a1, 16
    lw $a2, 0x10($s0)
    jal GetWhirlsandActorPlace
     sra $a1, $a1, 16
    lui $a0, %hi(whirlsand_point)
    lw $a0, %lo(whirlsand_point)($a0)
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
    j .L801B1948
     sh $v0, 0x14($a0)
.L801B1898:
    lui $v0, %hi(whirlsand_point)
    lw $v0, %lo(whirlsand_point)($v0)
    lw $a2, 0x10($s0)
    lh $a0, 0xC($v0)
    lh $a1, 0xE($v0)
    jal GetWhirlsandActorPlace
     addu $a3, $s1, $zero
    lui $a0, %hi(whirlsand_point)
    lw $a0, %lo(whirlsand_point)($a0)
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
    j .L801B1948
     sh $v1, 0x14($a0)
.L801B1900:
    jal ReadWhirlsandCameraFrames
     addiu $a0, $s0, 0xC
    lui $v1, %hi(whirlsand_point)
    lw $v1, %lo(whirlsand_point)($v1)
    j .L801B1948
     sh $v0, 0x2($v1)
.L801B1918:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v0, 0x0($v0)
    lui $at, %hi(battleViewDistance)
    sh $v0, %lo(battleViewDistance)($at)
    j .L801B1948
     nop
.L801B193C:
    addiu $v0, $zero, -0x1
    j .L801B1E8C
     sh $v0, 0x0($s0)
.L801B1948:
    lui $v0, %hi(D_801E40E2)
    lh $v0, %lo(D_801E40E2)($v0)
    nop
    beq $v0, $zero, .L801B0FD4
     nop
    lui $v0, %hi(D_801E410E)
    lh $v0, %lo(D_801E410E)($v0)
    nop
    beq $v0, $zero, .L801B0FD4
     nop
    addu $s2, $zero, $zero
    lui $v0, %hi(whirlsand_eye)
    addiu $v0, $v0, %lo(whirlsand_eye)
    lui $at, %hi(whirlsand_point)
    sw $v0, %lo(whirlsand_point)($at)
    lui $v0, %hi(whirlsand_aim)
    addiu $v0, $v0, %lo(whirlsand_aim)
    lui $at, %hi(whirlsand_other_point)
    sw $v0, %lo(whirlsand_other_point)($at)
.L801B1994:
    lui $v0, %hi(whirlsand_point)
    lw $v0, %lo(whirlsand_point)($v0)
    nop
    lh $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801B1BF0
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0028)
    addu $at, $at, $v0
    lw $v0, %lo(D_801B0028)($at)
    nop
    jr $v0
     nop
.L801B19CC:
    lui $a0, %hi(whirlsand_point)
    lw $a0, %lo(whirlsand_point)($a0)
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
.L801B1A08:
    lui $a0, %hi(whirlsand_point)
    lw $a0, %lo(whirlsand_point)($a0)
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
    j .L801B1BEC
     sh $v0, 0x12($a0)
.L801B1A44:
    lui $a1, %hi(whirlsand_point)
    lw $a1, %lo(whirlsand_point)($a1)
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
    lui $a2, %hi(whirlsand_other_point)
    lw $a2, %lo(whirlsand_other_point)($a2)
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
    lui $a0, %hi(whirlsand_point)
    lw $a0, %lo(whirlsand_point)($a0)
    lh $v1, 0x0($s1)
    lw $v0, 0x4($a0)
    nop
    mult $v1, $v0
    lui $a1, %hi(whirlsand_other_point)
    lw $a1, %lo(whirlsand_other_point)($a1)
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
    j .L801B1BEC
     subu $v1, $v1, $v0
.L801B1B60:
    lui $v0, %hi(whirlsand_point)
    lw $v0, %lo(whirlsand_point)($v0)
    nop
    lw $a0, 0x4($v0)
    lw $v1, 0x8($v0)
    lh $a1, 0x28($v0)
    addu $a0, $a0, $v1
    jal EaseWhirlsandShare
     sw $a0, 0x4($v0)
    lui $a0, %hi(whirlsand_point)
    lw $a0, %lo(whirlsand_point)($a0)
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
.L801B1BEC:
    sh $v1, 0x14($a0)
.L801B1BF0:
    addiu $s2, $s2, 0x1
    lui $a0, %hi(whirlsand_point)
    lw $a0, %lo(whirlsand_point)($a0)
    lui $v0, %hi(whirlsand_aim)
    addiu $v0, $v0, %lo(whirlsand_aim)
    lui $at, %hi(whirlsand_point)
    sw $v0, %lo(whirlsand_point)($at)
    lui $v0, %hi(whirlsand_eye)
    addiu $v0, $v0, %lo(whirlsand_eye)
    lui $at, %hi(whirlsand_other_point)
    sw $v0, %lo(whirlsand_other_point)($at)
    lhu $v1, 0x2($a0)
    slti $v0, $s2, 0x2
    addiu $v1, $v1, -0x1
    bne $v0, $zero, .L801B1994
     sh $v1, 0x2($a0)
.L801B1C30:
    lw $a0, 0x10($s0)
    nop
    beq $a0, $zero, .L801B1E04
     ori $v0, $zero, 0x9
    lui $s2, %hi(whirlsand_eye)
    addiu $s2, $s2, %lo(whirlsand_eye)
    lh $v1, 0x0($s2)
    nop
    beq $v1, $v0, .L801B1D28
     nop
    jal SetRotMatrix
     nop
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
    lui $a0, %hi(D_801E40EC)
    lh $a0, %lo(D_801E40EC)($a0)
    addiu $v0, $zero, -0x1
    bne $a0, $v0, .L801B1C88
     nop
    j .L801B1CF8
     addiu $a0, $s2, 0x10
.L801B1C88:
    lui $a1, %hi(D_801E40EE)
    lh $a1, %lo(D_801E40EE)($a1)
    lw $a2, 0x10($s0)
    jal GetWhirlsandActorPlace
     addu $a3, $s1, $zero
    lhu $v0, %lo(D_1F800000)($s1)
    lui $v1, %hi(D_801E40F0)
    lhu $v1, %lo(D_801E40F0)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800000)($s1)
    lhu $v0, %lo(D_1F800002)($s1)
    lui $a0, %hi(D_801E40F2)
    lhu $a0, %lo(D_801E40F2)($a0)
    lhu $v1, %lo(D_1F800004)($s1)
    lui $a1, %hi(D_801E40F4)
    lhu $a1, %lo(D_801E40F4)($a1)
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
.L801B1CF8:
    addu $a1, $s3, $zero
    jal RotTrans
     addiu $a2, $sp, 0x110
    lhu $v0, 0x0($s3)
    lhu $v1, 0x4($s3)
    lhu $a0, 0x8($s3)
    lui $at, %hi(camera_eye)
    sh $v0, %lo(camera_eye)($at)
    lui $at, %hi(D_801590FE)
    sh $v1, %lo(D_801590FE)($at)
    lui $at, %hi(D_80159100)
    sh $a0, %lo(D_80159100)($at)
.L801B1D28:
    lui $a1, %hi(whirlsand_aim)
    addiu $a1, $a1, %lo(whirlsand_aim)
    lh $v1, 0x0($a1)
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L801B1E8C
     addiu $v0, $zero, -0x1
    lui $a0, %hi(D_801E4118)
    lh $a0, %lo(D_801E4118)($a0)
    nop
    bne $a0, $v0, .L801B1D5C
     nop
    j .L801B1DCC
     addiu $a0, $a1, 0x10
.L801B1D5C:
    lui $a1, %hi(D_801E411A)
    lh $a1, %lo(D_801E411A)($a1)
    lw $a2, 0x10($s0)
    jal GetWhirlsandActorPlace
     addu $a3, $s1, $zero
    lhu $v0, %lo(D_1F800000)($s1)
    lui $v1, %hi(D_801E411C)
    lhu $v1, %lo(D_801E411C)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800000)($s1)
    lhu $v0, %lo(D_1F800002)($s1)
    lui $a0, %hi(D_801E411E)
    lhu $a0, %lo(D_801E411E)($a0)
    lhu $v1, %lo(D_1F800004)($s1)
    lui $a1, %hi(D_801E4120)
    lhu $a1, %lo(D_801E4120)($a1)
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
.L801B1DCC:
    addu $a1, $s3, $zero
    jal RotTrans
     addiu $a2, $sp, 0x110
    lhu $v0, 0x0($s3)
    lhu $v1, 0x4($s3)
    lhu $a0, 0x8($s3)
    lui $at, %hi(camera_target)
    sh $v0, %lo(camera_target)($at)
    lui $at, %hi(D_801035E6)
    sh $v1, %lo(D_801035E6)($at)
    lui $at, %hi(D_801035E8)
    sh $a0, %lo(D_801035E8)($at)
    j .L801B1E8C
     nop
.L801B1E04:
    lui $v0, %hi(whirlsand_eye)
    lh $v0, %lo(whirlsand_eye)($v0)
    ori $a2, $zero, 0x9
    beq $v0, $a2, .L801B1E48
     nop
    lui $a1, %hi(D_801E40F0)
    addiu $a1, $a1, %lo(D_801E40F0)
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
.L801B1E48:
    lui $v0, %hi(whirlsand_aim)
    lh $v0, %lo(whirlsand_aim)($v0)
    nop
    beq $v0, $a2, .L801B1E8C
     nop
    lui $a1, %hi(D_801E411C)
    addiu $a1, $a1, %lo(D_801E411C)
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
.L801B1E8C:
    lw $ra, 0x128($sp)
    lw $s3, 0x124($sp)
    lw $s2, 0x120($sp)
    lw $s1, 0x11C($sp)
    lw $s0, 0x118($sp)
    addiu $sp, $sp, 0x130
    jr $ra
     nop

# @table m_antlion 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B1900
    .word .L801B1074
    .word .L801B10CC
    .word .L801B11E0
    .word .L801B153C
    .word .L801B16F4
    .word .L801B17E8
    .word .L801B1898
    .word .L801B1918
    .word .L801B1900

# @table m_antlion 801B0028 D_801B0028
.section .rodata.D_801B0028, "a", @progbits
.globl D_801B0028
D_801B0028:
    .word .L801B1BF0
    .word .L801B1BF0
    .word .L801B1A08
    .word .L801B1A44
    .word .L801B19CC
    .word .L801B1B60
