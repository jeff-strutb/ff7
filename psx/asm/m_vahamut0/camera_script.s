# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut0 801B03D4 RunBahamutZeroCameraScript
# WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
# HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
#      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
#      with a growing speed, along a curve the script names, or at a changing distance from the other point. A point that is tied
#      to an actor keeps where it is: the actor's place is taken off it. One command sets the distance from the eye to the
#      screen. The places go out through the parent matrix; without one they go out as they are. An unknown command ends the
#      task at once. 256 bytes of its stack are never used.
# Entry: nothing; the running task holds the script. Exit: the camera's two places.
.section .text.RunBahamutZeroCameraScript, "ax", @progbits
.globl RunBahamutZeroCameraScript
RunBahamutZeroCameraScript:
    addiu $sp, $sp, -0x130
    sw $s2, 0x120($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x8
    sw $s4, 0x128($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x10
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
    sw $ra, 0x12C($sp)
    bne $v0, $zero, .L801B1060
     sw $s3, 0x124($sp)
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B0D74
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801FD0A0)
    sh $v0, %lo(D_801FD0A0)($at)
    lui $at, %hi(D_801FD0CC)
    sh $v0, %lo(D_801FD0CC)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801FD096)
    sh $zero, %lo(D_801FD096)($at)
    lui $at, %hi(D_801FD0C2)
    sh $zero, %lo(D_801FD0C2)($at)
    j .L801B0D74
     sh $v0, 0x2($s0)
.L801B0464:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v1, 0x0($v0)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801B04A8
     nop
    lui $v0, %hi(bahamut_zero_camera_eye)
    addiu $v0, $v0, %lo(bahamut_zero_camera_eye)
    lui $at, %hi(camera_point)
    sw $v0, %lo(camera_point)($at)
    lui $v0, %hi(bahamut_zero_camera_aim)
    addiu $v0, $v0, %lo(bahamut_zero_camera_aim)
    j .L801B04C0
     nop
.L801B04A8:
    lui $v0, %hi(bahamut_zero_camera_aim)
    addiu $v0, $v0, %lo(bahamut_zero_camera_aim)
    lui $at, %hi(camera_point)
    sw $v0, %lo(camera_point)($at)
    lui $v0, %hi(bahamut_zero_camera_eye)
    addiu $v0, $v0, %lo(bahamut_zero_camera_eye)
.L801B04C0:
    lui $at, %hi(bahamut_zero_camera_other_point)
    sw $v0, %lo(bahamut_zero_camera_other_point)($at)
    lui $v0, %hi(camera_point)
    lw $v0, %lo(camera_point)($v0)
    andi $v1, $v1, 0xFF3F
    sh $v1, 0x0($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sltiu $v0, $v1, 0xA
    beq $v0, $zero, .L801B0D68
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B0508:
    lw $v1, 0xC($s0)
    lui $a0, %hi(camera_point)
    lw $a0, %lo(camera_point)($a0)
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
    j .L801B0D74
     sh $v0, 0x14($a0)
.L801B0560:
    jal ReadBahamutZeroCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(camera_point)
    lw $a1, %lo(camera_point)($a1)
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
    bne $v1, $zero, .L801B05A8
     nop
    break 7
.L801B05A8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B05C0
     lui $at, 0x8000
    bne $v0, $at, .L801B05C0
     nop
    break 6
.L801B05C0:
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
    bne $v1, $zero, .L801B05FC
     nop
    break 7
.L801B05FC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0614
     lui $at, 0x8000
    bne $v0, $at, .L801B0614
     nop
    break 6
.L801B0614:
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
    bne $v1, $zero, .L801B0650
     nop
    break 7
.L801B0650:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0668
     lui $at, 0x8000
    bne $v0, $at, .L801B0668
     nop
    break 6
.L801B0668:
    mflo $v0
    j .L801B0D74
     sh $v0, 0x24($a1)
.L801B0674:
    lui $a0, %hi(bahamut_zero_camera_other_point)
    lw $a0, %lo(bahamut_zero_camera_other_point)($a0)
    lui $a2, %hi(camera_point)
    lw $a2, %lo(camera_point)($a2)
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
    lui $v1, %hi(camera_point)
    lw $v1, %lo(camera_point)($v1)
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
    jal ReadBahamutZeroCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(camera_point)
    lw $a1, %lo(camera_point)($a1)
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
    bne $v1, $zero, .L801B07BC
     nop
    break 7
.L801B07BC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B07D4
     lui $at, 0x8000
    bne $v0, $at, .L801B07D4
     nop
    break 6
.L801B07D4:
    mflo $v0
    lh $a0, 0x12($a1)
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0804
     nop
    break 7
.L801B0804:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B081C
     lui $at, 0x8000
    bne $v0, $at, .L801B081C
     nop
    break 6
.L801B081C:
    mflo $v0
    lh $a0, 0x14($a1)
    sh $v0, 0x22($a1)
    lhu $v0, 0x4($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B084C
     nop
    break 7
.L801B084C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0864
     lui $at, 0x8000
    bne $v0, $at, .L801B0864
     nop
    break 6
.L801B0864:
    mflo $v0
    lui $a0, %hi(bahamut_zero_camera_other_point)
    lw $a0, %lo(bahamut_zero_camera_other_point)($a0)
    sh $v0, 0x24($a1)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B08E4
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
    j .L801B0900
     addu $v0, $v0, $v1
.L801B08E4:
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x0($s2)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x2($s2)
    lhu $v0, 0x14($a0)
.L801B0900:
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
    lui $a0, %hi(camera_point)
    lw $a0, %lo(camera_point)($a0)
    nop
    lw $a1, 0x4($a0)
    lh $v1, 0x2($a0)
    subu $v0, $v0, $a1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B09AC
     nop
    break 7
.L801B09AC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B09C4
     lui $at, 0x8000
    bne $v0, $at, .L801B09C4
     nop
    break 6
.L801B09C4:
    mflo $v0
    j .L801B0D74
     sw $v0, 0x8($a0)
.L801B09D0:
    jal ReadBahamutZeroCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(camera_point)
    lw $a1, %lo(camera_point)($a1)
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
    bne $v0, $zero, .L801B0A8C
     nop
    break 7
.L801B0A8C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0AA4
     lui $at, 0x8000
    bne $v1, $at, .L801B0AA4
     nop
    break 6
.L801B0AA4:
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
    bne $v1, $zero, .L801B0AEC
     nop
    break 7
.L801B0AEC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0B04
     lui $at, 0x8000
    bne $v0, $at, .L801B0B04
     nop
    break 6
.L801B0B04:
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
    bne $v1, $zero, .L801B0B4C
     nop
    break 7
.L801B0B4C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0B64
     lui $at, 0x8000
    bne $v0, $at, .L801B0B64
     nop
    break 6
.L801B0B64:
    mflo $v0
    j .L801B0D74
     sh $v0, 0x1C($a1)
.L801B0B70:
    jal ReadBahamutZeroCameraFrames
     addiu $a0, $s0, 0xC
    lui $a0, %hi(camera_point)
    lw $a0, %lo(camera_point)($a0)
    nop
    sh $v0, 0x2($a0)
    lw $a1, 0xC($s0)
    nop
    addiu $v0, $a1, 0x2
    sw $v0, 0xC($s0)
    lh $v0, 0x2($a0)
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B0BB0
     nop
    break 7
.L801B0BB0:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0BC8
     lui $at, 0x8000
    bne $v1, $at, .L801B0BC8
     nop
    break 6
.L801B0BC8:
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
    j .L801B0D74
     sh $v0, 0x24($a0)
.L801B0C64:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lui $v1, %hi(camera_point)
    lw $v1, %lo(camera_point)($v1)
    lhu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L801B0C98
     sh $v0, 0xC($v1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0xC($v1)
.L801B0C98:
    lw $v1, 0xC($s0)
    lui $a2, %hi(camera_point)
    lw $a2, %lo(camera_point)($a2)
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lh $a0, 0xC($a2)
    lhu $a1, 0x0($v1)
    addu $a3, $s1, $zero
    sh $a1, 0xE($a2)
    sll $a1, $a1, 16
    lw $a2, 0x10($s0)
    jal GetBahamutZeroScenePlace
     sra $a1, $a1, 16
    lui $a0, %hi(camera_point)
    lw $a0, %lo(camera_point)($a0)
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
    j .L801B0D74
     sh $v0, 0x14($a0)
.L801B0D14:
    lui $v1, %hi(camera_point)
    lw $v1, %lo(camera_point)($v1)
    addiu $v0, $zero, -0x1
    j .L801B0D74
     sh $v0, 0xC($v1)
.L801B0D28:
    jal ReadBahamutZeroCameraFrames
     addiu $a0, $s0, 0xC
    lui $v1, %hi(camera_point)
    lw $v1, %lo(camera_point)($v1)
    j .L801B0D74
     sh $v0, 0x2($v1)
.L801B0D40:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v0, 0x0($v0)
    nop
    lui $at, %hi(battleViewDistance)
    sh $v0, %lo(battleViewDistance)($at)
    j .L801B0D74
     nop
.L801B0D68:
    addiu $v0, $zero, -0x1
    j .L801B1388
     sh $v0, 0x0($s0)
.L801B0D74:
    lui $v0, %hi(D_801FD096)
    lh $v0, %lo(D_801FD096)($v0)
    nop
    beq $v0, $zero, .L801B0464
     nop
    lui $v0, %hi(D_801FD0C2)
    lh $v0, %lo(D_801FD0C2)($v0)
    nop
    beq $v0, $zero, .L801B0464
     nop
    addu $s2, $zero, $zero
    lui $v0, %hi(bahamut_zero_camera_eye)
    addiu $v0, $v0, %lo(bahamut_zero_camera_eye)
    lui $at, %hi(camera_point)
    sw $v0, %lo(camera_point)($at)
    lui $v0, %hi(bahamut_zero_camera_aim)
    addiu $v0, $v0, %lo(bahamut_zero_camera_aim)
    lui $at, %hi(bahamut_zero_camera_other_point)
    sw $v0, %lo(bahamut_zero_camera_other_point)($at)
.L801B0DC0:
    lui $v0, %hi(camera_point)
    lw $v0, %lo(camera_point)($v0)
    nop
    lh $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801B1020
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0028)
    addiu $at, $at, %lo(D_801B0028)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B0DFC:
    lui $a0, %hi(camera_point)
    lw $a0, %lo(camera_point)($a0)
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
.L801B0E38:
    lui $a0, %hi(camera_point)
    lw $a0, %lo(camera_point)($a0)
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
    j .L801B101C
     sh $v0, 0x12($a0)
.L801B0E74:
    lui $a1, %hi(camera_point)
    lw $a1, %lo(camera_point)($a1)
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
    lui $a2, %hi(bahamut_zero_camera_other_point)
    lw $a2, %lo(bahamut_zero_camera_other_point)($a2)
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
    lui $a0, %hi(camera_point)
    lw $a0, %lo(camera_point)($a0)
    lh $v1, 0x0($s1)
    lw $v0, 0x4($a0)
    nop
    mult $v1, $v0
    lui $a1, %hi(bahamut_zero_camera_other_point)
    lw $a1, %lo(bahamut_zero_camera_other_point)($a1)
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
    j .L801B101C
     subu $v1, $v1, $v0
.L801B0F90:
    lui $v0, %hi(camera_point)
    lw $v0, %lo(camera_point)($v0)
    nop
    lw $a0, 0x4($v0)
    lw $v1, 0x8($v0)
    lh $a1, 0x28($v0)
    addu $a0, $a0, $v1
    jal EaseBahamutZeroProgress
     sw $a0, 0x4($v0)
    lui $a0, %hi(camera_point)
    lw $a0, %lo(camera_point)($a0)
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
.L801B101C:
    sh $v1, 0x14($a0)
.L801B1020:
    addiu $s2, $s2, 0x1
    lui $a0, %hi(camera_point)
    lw $a0, %lo(camera_point)($a0)
    lui $v0, %hi(bahamut_zero_camera_aim)
    addiu $v0, $v0, %lo(bahamut_zero_camera_aim)
    lui $at, %hi(camera_point)
    sw $v0, %lo(camera_point)($at)
    lui $v0, %hi(bahamut_zero_camera_eye)
    addiu $v0, $v0, %lo(bahamut_zero_camera_eye)
    lui $at, %hi(bahamut_zero_camera_other_point)
    sw $v0, %lo(bahamut_zero_camera_other_point)($at)
    lhu $v1, 0x2($a0)
    slti $v0, $s2, 0x2
    addiu $v1, $v1, -0x1
    bne $v0, $zero, .L801B0DC0
     sh $v1, 0x2($a0)
.L801B1060:
    lw $a0, 0x10($s0)
    nop
    beq $a0, $zero, .L801B1300
     ori $v0, $zero, 0x9
    lui $s2, %hi(bahamut_zero_camera_eye)
    addiu $s2, $s2, %lo(bahamut_zero_camera_eye)
    lh $v1, 0x0($s2)
    nop
    beq $v1, $v0, .L801B1224
     nop
    jal SetRotMatrix
     addiu $s3, $zero, -0x1
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
    lui $v0, %hi(D_801FD0A0)
    lh $v0, %lo(D_801FD0A0)($v0)
    nop
    bne $v0, $s3, .L801B10E8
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
    j .L801B1224
     nop
.L801B10E8:
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801FD0A2)
    lh $a1, %lo(D_801FD0A2)($a1)
    nop
    beq $a1, $s3, .L801B111C
     nop
    lui $a0, %hi(D_801FD0A0)
    lh $a0, %lo(D_801FD0A0)($a0)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    j .L801B11CC
     nop
.L801B111C:
    lui $a0, %hi(D_801FD0A0)
    lh $a0, %lo(D_801FD0A0)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801FD0A0)
    lh $a0, %lo(D_801FD0A0)($a0)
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
    lui $a0, %hi(D_801FD0A0)
    lh $a0, %lo(D_801FD0A0)($a0)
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
.L801B11CC:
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
.L801B1224:
    lui $a1, %hi(bahamut_zero_camera_aim)
    addiu $a1, $a1, %lo(bahamut_zero_camera_aim)
    lh $v1, 0x0($a1)
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L801B1388
     addiu $v0, $zero, -0x1
    lui $a0, %hi(D_801FD0CC)
    lh $a0, %lo(D_801FD0CC)($a0)
    nop
    bne $a0, $v0, .L801B1258
     nop
    j .L801B12C8
     addiu $a0, $a1, 0x10
.L801B1258:
    lui $a1, %hi(D_801FD0CE)
    lh $a1, %lo(D_801FD0CE)($a1)
    lw $a2, 0x10($s0)
    jal GetBahamutZeroScenePlace
     addu $a3, $s1, $zero
    lhu $v0, %lo(D_1F800000)($s1)
    lui $v1, %hi(D_801FD0D0)
    lhu $v1, %lo(D_801FD0D0)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800000)($s1)
    lhu $v0, %lo(D_1F800002)($s1)
    lui $a0, %hi(D_801FD0D2)
    lhu $a0, %lo(D_801FD0D2)($a0)
    lhu $v1, %lo(D_1F800004)($s1)
    lui $a1, %hi(D_801FD0D4)
    lhu $a1, %lo(D_801FD0D4)($a1)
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
.L801B12C8:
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
    j .L801B1388
     nop
.L801B1300:
    lui $v0, %hi(bahamut_zero_camera_eye)
    lh $v0, %lo(bahamut_zero_camera_eye)($v0)
    ori $a2, $zero, 0x9
    beq $v0, $a2, .L801B1344
     nop
    lui $a1, %hi(D_801FD0A4)
    addiu $a1, $a1, %lo(D_801FD0A4)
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
.L801B1344:
    lui $v0, %hi(bahamut_zero_camera_aim)
    lh $v0, %lo(bahamut_zero_camera_aim)($v0)
    nop
    beq $v0, $a2, .L801B1388
     nop
    lui $a1, %hi(D_801FD0D0)
    addiu $a1, $a1, %lo(D_801FD0D0)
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
.L801B1388:
    lw $ra, 0x12C($sp)
    lw $s4, 0x128($sp)
    lw $s3, 0x124($sp)
    lw $s2, 0x120($sp)
    lw $s1, 0x11C($sp)
    lw $s0, 0x118($sp)
    addiu $sp, $sp, 0x130
    jr $ra
     nop

# @table m_vahamut0 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B0D28
    .word .L801B0508
    .word .L801B0560
    .word .L801B0674
    .word .L801B09D0
    .word .L801B0B70
    .word .L801B0C64
    .word .L801B0D14
    .word .L801B0D40
    .word .L801B0D28

# @table m_vahamut0 801B0028 D_801B0028
.section .rodata.D_801B0028, "a", @progbits
.globl D_801B0028
D_801B0028:
    .word .L801B1020
    .word .L801B1020
    .word .L801B0E38
    .word .L801B0E74
    .word .L801B0DFC
    .word .L801B0F90
