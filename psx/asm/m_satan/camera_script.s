# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_satan 801B29CC RunSatanSlamCamera
# WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
# HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the point looked at
#      and sets its mode, its frames and what the mode needs. Then both points make one step: straight, with a growing speed, softly,
#      or at a changing distance from the other point. The places go out through the parent matrix and may be added to an actor's place
#      or bone. Without a parent matrix they go out as they are. A script may also set how far away the screen is. An unknown command
#      ends the task at once, and so does the end of the effect's second part. 256 bytes of its stack are never used.
# Entry: nothing; the running task holds the script. Exit: the camera's two places.
.section .text.RunSatanSlamCamera, "ax", @progbits
.globl RunSatanSlamCamera
RunSatanSlamCamera:
    addiu $sp, $sp, -0x130
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(satan_state)
    lw $v1, %lo(satan_state)($v1)
    lui $a0, %hi(drawTasks)
    addiu $a0, $a0, %lo(drawTasks)
    sw $ra, 0x12C($sp)
    sw $s4, 0x128($sp)
    sw $s3, 0x124($sp)
    sw $s2, 0x120($sp)
    sw $s1, 0x11C($sp)
    sw $s0, 0x118($sp)
    sll $v0, $v0, 5
    andi $v1, $v1, 0x80
    bne $v1, $zero, .L801B3318
     addu $s0, $v0, $a0
    lui $s2, 0x1F80
    ori $s2, $s2, 0x8
    lui $s4, 0x1F80
    ori $s4, $s4, 0x10
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3610
     lui $s1, %hi(D_1F800004)
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B3324
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801C86FC)
    sh $v0, %lo(D_801C86FC)($at)
    lui $at, %hi(D_801C8728)
    sh $v0, %lo(D_801C8728)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801C86F2)
    sh $zero, %lo(D_801C86F2)($at)
    lui $at, %hi(D_801C871E)
    sh $zero, %lo(D_801C871E)($at)
    j .L801B3324
     sh $v0, 0x2($s0)
.L801B2A70:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v1, 0x0($v0)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801B2AB4
     nop
    lui $v0, %hi(satan_camera_eye)
    addiu $v0, $v0, %lo(satan_camera_eye)
    lui $at, %hi(satan_camera_point)
    sw $v0, %lo(satan_camera_point)($at)
    lui $v0, %hi(satan_camera_aim)
    addiu $v0, $v0, %lo(satan_camera_aim)
    j .L801B2ACC
     nop
.L801B2AB4:
    lui $v0, %hi(satan_camera_aim)
    addiu $v0, $v0, %lo(satan_camera_aim)
    lui $at, %hi(satan_camera_point)
    sw $v0, %lo(satan_camera_point)($at)
    lui $v0, %hi(satan_camera_eye)
    addiu $v0, $v0, %lo(satan_camera_eye)
.L801B2ACC:
    lui $at, %hi(satan_camera_other_point)
    sw $v0, %lo(satan_camera_other_point)($at)
    lui $v0, %hi(satan_camera_point)
    lw $v0, %lo(satan_camera_point)($v0)
    andi $v1, $v1, 0xFF3F
    sh $v1, 0x0($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sltiu $v0, $v1, 0xA
    beq $v0, $zero, .L801B3318
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B2B14:
    lw $v1, 0xC($s0)
    lui $a0, %hi(satan_camera_point)
    lw $a0, %lo(satan_camera_point)($a0)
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
    j .L801B3324
     sh $v0, 0x14($a0)
.L801B2B6C:
    jal ReadSatanSlamCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(satan_camera_point)
    lw $a1, %lo(satan_camera_point)($a1)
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
    bne $v1, $zero, .L801B2BB4
     nop
    break 7
.L801B2BB4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2BCC
     lui $at, 0x8000
    bne $v0, $at, .L801B2BCC
     nop
    break 6
.L801B2BCC:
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
    bne $v1, $zero, .L801B2C08
     nop
    break 7
.L801B2C08:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2C20
     lui $at, 0x8000
    bne $v0, $at, .L801B2C20
     nop
    break 6
.L801B2C20:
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
    bne $v1, $zero, .L801B2C5C
     nop
    break 7
.L801B2C5C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2C74
     lui $at, 0x8000
    bne $v0, $at, .L801B2C74
     nop
    break 6
.L801B2C74:
    mflo $v0
    j .L801B3324
     sh $v0, 0x24($a1)
.L801B2C80:
    lui $a0, %hi(satan_camera_other_point)
    lw $a0, %lo(satan_camera_other_point)($a0)
    lui $a2, %hi(satan_camera_point)
    lw $a2, %lo(satan_camera_point)($a2)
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
    lui $v1, %hi(satan_camera_point)
    lw $v1, %lo(satan_camera_point)($v1)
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
    jal ReadSatanSlamCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(satan_camera_point)
    lw $a1, %lo(satan_camera_point)($a1)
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
    bne $v1, $zero, .L801B2DC8
     nop
    break 7
.L801B2DC8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2DE0
     lui $at, 0x8000
    bne $v0, $at, .L801B2DE0
     nop
    break 6
.L801B2DE0:
    mflo $v0
    lh $a0, 0x12($a1)
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B2E10
     nop
    break 7
.L801B2E10:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2E28
     lui $at, 0x8000
    bne $v0, $at, .L801B2E28
     nop
    break 6
.L801B2E28:
    mflo $v0
    lh $a0, 0x14($a1)
    sh $v0, 0x22($a1)
    lhu $v0, 0x4($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B2E58
     nop
    break 7
.L801B2E58:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2E70
     lui $at, 0x8000
    bne $v0, $at, .L801B2E70
     nop
    break 6
.L801B2E70:
    mflo $v0
    lui $a0, %hi(satan_camera_other_point)
    lw $a0, %lo(satan_camera_other_point)($a0)
    sh $v0, 0x24($a1)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B2EF0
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
    j .L801B2F0C
     addu $v0, $v0, $v1
.L801B2EF0:
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x0($s2)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x2($s2)
    lhu $v0, 0x14($a0)
.L801B2F0C:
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
    lui $a0, %hi(satan_camera_point)
    lw $a0, %lo(satan_camera_point)($a0)
    nop
    lw $a1, 0x4($a0)
    lh $v1, 0x2($a0)
    subu $v0, $v0, $a1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B2FB8
     nop
    break 7
.L801B2FB8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2FD0
     lui $at, 0x8000
    bne $v0, $at, .L801B2FD0
     nop
    break 6
.L801B2FD0:
    mflo $v0
    j .L801B3324
     sw $v0, 0x8($a0)
.L801B2FDC:
    jal ReadSatanSlamCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(satan_camera_point)
    lw $a1, %lo(satan_camera_point)($a1)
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
    bne $v0, $zero, .L801B3098
     nop
    break 7
.L801B3098:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B30B0
     lui $at, 0x8000
    bne $v1, $at, .L801B30B0
     nop
    break 6
.L801B30B0:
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
    bne $v1, $zero, .L801B30F8
     nop
    break 7
.L801B30F8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B3110
     lui $at, 0x8000
    bne $v0, $at, .L801B3110
     nop
    break 6
.L801B3110:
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
    bne $v1, $zero, .L801B3158
     nop
    break 7
.L801B3158:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B3170
     lui $at, 0x8000
    bne $v0, $at, .L801B3170
     nop
    break 6
.L801B3170:
    mflo $v0
    j .L801B3324
     sh $v0, 0x1C($a1)
.L801B317C:
    jal ReadSatanSlamCameraFrames
     addiu $a0, $s0, 0xC
    lui $a0, %hi(satan_camera_point)
    lw $a0, %lo(satan_camera_point)($a0)
    nop
    sh $v0, 0x2($a0)
    lw $a1, 0xC($s0)
    nop
    addiu $v0, $a1, 0x2
    sw $v0, 0xC($s0)
    lh $v0, 0x2($a0)
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B31BC
     nop
    break 7
.L801B31BC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B31D4
     lui $at, 0x8000
    bne $v1, $at, .L801B31D4
     nop
    break 6
.L801B31D4:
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
    j .L801B3324
     sh $v0, 0x24($a0)
.L801B3270:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lui $v1, %hi(satan_camera_point)
    lw $v1, %lo(satan_camera_point)($v1)
    lhu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L801B32A4
     sh $v0, 0xC($v1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0xC($v1)
.L801B32A4:
    lw $a0, 0xC($s0)
    lui $v1, %hi(satan_camera_point)
    lw $v1, %lo(satan_camera_point)($v1)
    addiu $v0, $a0, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($a0)
    j .L801B3324
     sh $v0, 0xE($v1)
.L801B32C4:
    lui $v1, %hi(satan_camera_point)
    lw $v1, %lo(satan_camera_point)($v1)
    addiu $v0, $zero, -0x1
    j .L801B3324
     sh $v0, 0xC($v1)
.L801B32D8:
    jal ReadSatanSlamCameraFrames
     addiu $a0, $s0, 0xC
    lui $v1, %hi(satan_camera_point)
    lw $v1, %lo(satan_camera_point)($v1)
    j .L801B3324
     sh $v0, 0x2($v1)
.L801B32F0:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v0, 0x0($v0)
    nop
    lui $at, %hi(battleViewDistance)
    sh $v0, %lo(battleViewDistance)($at)
    j .L801B3324
     nop
.L801B3318:
    addiu $v0, $zero, -0x1
    j .L801B39F0
     sh $v0, 0x0($s0)
.L801B3324:
    lui $v0, %hi(D_801C86F2)
    lh $v0, %lo(D_801C86F2)($v0)
    nop
    beq $v0, $zero, .L801B2A70
     nop
    lui $v0, %hi(D_801C871E)
    lh $v0, %lo(D_801C871E)($v0)
    nop
    beq $v0, $zero, .L801B2A70
     nop
    addu $s2, $zero, $zero
    lui $v0, %hi(satan_camera_eye)
    addiu $v0, $v0, %lo(satan_camera_eye)
    lui $at, %hi(satan_camera_point)
    sw $v0, %lo(satan_camera_point)($at)
    lui $v0, %hi(satan_camera_aim)
    addiu $v0, $v0, %lo(satan_camera_aim)
    lui $at, %hi(satan_camera_other_point)
    sw $v0, %lo(satan_camera_other_point)($at)
.L801B3370:
    lui $v0, %hi(satan_camera_point)
    lw $v0, %lo(satan_camera_point)($v0)
    nop
    lh $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801B35D0
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0028)
    addiu $at, $at, %lo(D_801B0028)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B33AC:
    lui $a0, %hi(satan_camera_point)
    lw $a0, %lo(satan_camera_point)($a0)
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
.L801B33E8:
    lui $a0, %hi(satan_camera_point)
    lw $a0, %lo(satan_camera_point)($a0)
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
    j .L801B35CC
     sh $v0, 0x12($a0)
.L801B3424:
    lui $a1, %hi(satan_camera_point)
    lw $a1, %lo(satan_camera_point)($a1)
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
    lui $a2, %hi(satan_camera_other_point)
    lw $a2, %lo(satan_camera_other_point)($a2)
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
    addu $a1, $s1, $zero
    subu $v0, $v0, $v1
    jal VectorNormalS
     sw $v0, 0x8($s4)
    lui $a0, %hi(satan_camera_point)
    lw $a0, %lo(satan_camera_point)($a0)
    lh $v1, 0x0($s1)
    lw $v0, 0x4($a0)
    nop
    mult $v1, $v0
    lui $a1, %hi(satan_camera_other_point)
    lw $a1, %lo(satan_camera_other_point)($a1)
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
    j .L801B35CC
     subu $v1, $v1, $v0
.L801B3540:
    lui $v0, %hi(satan_camera_point)
    lw $v0, %lo(satan_camera_point)($v0)
    nop
    lw $a0, 0x4($v0)
    lw $v1, 0x8($v0)
    lh $a1, 0x28($v0)
    addu $a0, $a0, $v1
    jal EaseSatanSlamCamera
     sw $a0, 0x4($v0)
    lui $a0, %hi(satan_camera_point)
    lw $a0, %lo(satan_camera_point)($a0)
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
.L801B35CC:
    sh $v1, 0x14($a0)
.L801B35D0:
    addiu $s2, $s2, 0x1
    lui $a0, %hi(satan_camera_point)
    lw $a0, %lo(satan_camera_point)($a0)
    lui $v0, %hi(satan_camera_aim)
    addiu $v0, $v0, %lo(satan_camera_aim)
    lui $at, %hi(satan_camera_point)
    sw $v0, %lo(satan_camera_point)($at)
    lui $v0, %hi(satan_camera_eye)
    addiu $v0, $v0, %lo(satan_camera_eye)
    lui $at, %hi(satan_camera_other_point)
    sw $v0, %lo(satan_camera_other_point)($at)
    lhu $v1, 0x2($a0)
    slti $v0, $s2, 0x2
    addiu $v1, $v1, -0x1
    bne $v0, $zero, .L801B3370
     sh $v1, 0x2($a0)
.L801B3610:
    lw $a0, 0x10($s0)
    nop
    beq $a0, $zero, .L801B3968
     ori $v0, $zero, 0x9
    lui $s2, %hi(satan_camera_eye)
    addiu $s2, $s2, %lo(satan_camera_eye)
    lh $v1, 0x0($s2)
    nop
    beq $v1, $v0, .L801B37D4
     nop
    jal SetRotMatrix
     addiu $s3, $zero, -0x1
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
    lui $v0, %hi(D_801C86FC)
    lh $v0, %lo(D_801C86FC)($v0)
    nop
    bne $v0, $s3, .L801B3698
     addiu $a0, $s2, 0x10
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
    j .L801B37D4
     nop
.L801B3698:
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801C86FE)
    lh $a1, %lo(D_801C86FE)($a1)
    nop
    beq $a1, $s3, .L801B36CC
     nop
    lui $a0, %hi(D_801C86FC)
    lh $a0, %lo(D_801C86FC)($a0)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    j .L801B377C
     nop
.L801B36CC:
    lui $a0, %hi(D_801C86FC)
    lh $a0, %lo(D_801C86FC)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801C86FC)
    lh $a0, %lo(D_801C86FC)($a0)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800000)($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801C86FC)
    lh $a0, %lo(D_801C86FC)($a0)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800002)($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, %lo(D_1F800004)($s1)
.L801B377C:
    lhu $v0, 0x0($s4)
    lhu $v1, %lo(D_1F800000)($s1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(camera_eye)
    sh $v0, %lo(camera_eye)($at)
    lhu $v0, 0x4($s4)
    lhu $a0, %lo(D_1F800002)($s1)
    lhu $v1, 0x8($s4)
    lhu $a1, %lo(D_1F800004)($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_80158D02)
    sh $v0, %lo(D_80158D02)($at)
    lui $at, %hi(D_80158D04)
    sh $v1, %lo(D_80158D04)($at)
    lw $a0, 0x10($s0)
    jal SetRotMatrix
     nop
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
.L801B37D4:
    lui $a0, %hi(satan_camera_aim)
    addiu $a0, $a0, %lo(satan_camera_aim)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L801B39F0
     addiu $s0, $zero, -0x1
    lui $v0, %hi(D_801C8728)
    lh $v0, %lo(D_801C8728)($v0)
    nop
    bne $v0, $s0, .L801B3838
     addu $a1, $s4, $zero
    addiu $a0, $a0, 0x10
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
    j .L801B39F0
     nop
.L801B3838:
    addiu $a0, $a0, 0x10
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801C872A)
    lh $a1, %lo(D_801C872A)($a1)
    nop
    beq $a1, $s0, .L801B3870
     nop
    lui $a0, %hi(D_801C8728)
    lh $a0, %lo(D_801C8728)($a0)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    j .L801B3920
     nop
.L801B3870:
    lui $a0, %hi(D_801C8728)
    lh $a0, %lo(D_801C8728)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801C8728)
    lh $a0, %lo(D_801C8728)($a0)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800000)($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801C8728)
    lh $a0, %lo(D_801C8728)($a0)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800002)($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, %lo(D_1F800004)($s1)
.L801B3920:
    lhu $v0, 0x0($s4)
    lhu $v1, %lo(D_1F800000)($s1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(camera_target)
    sh $v0, %lo(camera_target)($at)
    lhu $v0, 0x4($s4)
    lhu $a0, %lo(D_1F800002)($s1)
    lhu $v1, 0x8($s4)
    lhu $a1, %lo(D_1F800004)($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_801031EA)
    sh $v0, %lo(D_801031EA)($at)
    lui $at, %hi(D_801031EC)
    sh $v1, %lo(D_801031EC)($at)
    j .L801B39F0
     nop
.L801B3968:
    lui $v0, %hi(satan_camera_eye)
    lh $v0, %lo(satan_camera_eye)($v0)
    ori $a2, $zero, 0x9
    beq $v0, $a2, .L801B39AC
     nop
    lui $a1, %hi(D_801C8700)
    addiu $a1, $a1, %lo(D_801C8700)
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
.L801B39AC:
    lui $v0, %hi(satan_camera_aim)
    lh $v0, %lo(satan_camera_aim)($v0)
    nop
    beq $v0, $a2, .L801B39F0
     nop
    lui $a1, %hi(D_801C872C)
    addiu $a1, $a1, %lo(D_801C872C)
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
.L801B39F0:
    lw $ra, 0x12C($sp)
    lw $s4, 0x128($sp)
    lw $s3, 0x124($sp)
    lw $s2, 0x120($sp)
    lw $s1, 0x11C($sp)
    lw $s0, 0x118($sp)
    addiu $sp, $sp, 0x130
    jr $ra
     nop

# @table m_satan 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B32D8
    .word .L801B2B14
    .word .L801B2B6C
    .word .L801B2C80
    .word .L801B2FDC
    .word .L801B317C
    .word .L801B3270
    .word .L801B32C4
    .word .L801B32F0
    .word .L801B32D8

# @table m_satan 801B0028 D_801B0028
.section .rodata.D_801B0028, "a", @progbits
.globl D_801B0028
D_801B0028:
    .word .L801B35D0
    .word .L801B35D0
    .word .L801B33E8
    .word .L801B3424
    .word .L801B33AC
    .word .L801B3540
