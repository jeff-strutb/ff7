# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut2 801B17D4 RunNeoBahamutCameraScript
# WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
# HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
#      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
#      with a growing speed, softly, or at a changing distance from the other point. The places go out through the parent
#      matrix and may be added to an actor's place or bone. Without a parent matrix they go out as they are. A script may
#      also set how far away the screen is. An unknown command ends the task at once. 256 bytes of its stack are never used.
# Entry: nothing; the running task holds the script. Exit: the camera's two places.
.section .text.RunNeoBahamutCameraScript, "ax", @progbits
.globl RunNeoBahamutCameraScript
RunNeoBahamutCameraScript:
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
    bne $v0, $zero, .L801B2404
     sw $s3, 0x124($sp)
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B2118
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801EF514)
    sh $v0, %lo(D_801EF514)($at)
    lui $at, %hi(D_801EF540)
    sh $v0, %lo(D_801EF540)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801EF50A)
    sh $zero, %lo(D_801EF50A)($at)
    lui $at, %hi(D_801EF536)
    sh $zero, %lo(D_801EF536)($at)
    j .L801B2118
     sh $v0, 0x2($s0)
.L801B1864:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v1, 0x0($v0)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801B18A8
     nop
    lui $v0, %hi(neo_bahamut_camera_eye)
    addiu $v0, $v0, %lo(neo_bahamut_camera_eye)
    lui $at, %hi(neo_bahamut_camera_point)
    sw $v0, %lo(neo_bahamut_camera_point)($at)
    lui $v0, %hi(neo_bahamut_camera_aim)
    addiu $v0, $v0, %lo(neo_bahamut_camera_aim)
    j .L801B18C0
     nop
.L801B18A8:
    lui $v0, %hi(neo_bahamut_camera_aim)
    addiu $v0, $v0, %lo(neo_bahamut_camera_aim)
    lui $at, %hi(neo_bahamut_camera_point)
    sw $v0, %lo(neo_bahamut_camera_point)($at)
    lui $v0, %hi(neo_bahamut_camera_eye)
    addiu $v0, $v0, %lo(neo_bahamut_camera_eye)
.L801B18C0:
    lui $at, %hi(neo_bahamut_camera_other_point)
    sw $v0, %lo(neo_bahamut_camera_other_point)($at)
    lui $v0, %hi(neo_bahamut_camera_point)
    lw $v0, %lo(neo_bahamut_camera_point)($v0)
    andi $v1, $v1, 0xFF3F
    sh $v1, 0x0($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sltiu $v0, $v1, 0xA
    beq $v0, $zero, .L801B210C
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B1908:
    lw $v1, 0xC($s0)
    lui $a0, %hi(neo_bahamut_camera_point)
    lw $a0, %lo(neo_bahamut_camera_point)($a0)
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
    j .L801B2118
     sh $v0, 0x14($a0)
.L801B1960:
    jal ReadNeoBahamutCameraLength
     addiu $a0, $s0, 0xC
    lui $a1, %hi(neo_bahamut_camera_point)
    lw $a1, %lo(neo_bahamut_camera_point)($a1)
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
    bne $v1, $zero, .L801B19A8
     nop
    break 7
.L801B19A8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B19C0
     lui $at, 0x8000
    bne $v0, $at, .L801B19C0
     nop
    break 6
.L801B19C0:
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
    bne $v1, $zero, .L801B19FC
     nop
    break 7
.L801B19FC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1A14
     lui $at, 0x8000
    bne $v0, $at, .L801B1A14
     nop
    break 6
.L801B1A14:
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
    bne $v1, $zero, .L801B1A50
     nop
    break 7
.L801B1A50:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1A68
     lui $at, 0x8000
    bne $v0, $at, .L801B1A68
     nop
    break 6
.L801B1A68:
    mflo $v0
    j .L801B2118
     sh $v0, 0x24($a1)
.L801B1A74:
    lui $a0, %hi(neo_bahamut_camera_other_point)
    lw $a0, %lo(neo_bahamut_camera_other_point)($a0)
    lui $a2, %hi(neo_bahamut_camera_point)
    lw $a2, %lo(neo_bahamut_camera_point)($a2)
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
    lui $v1, %hi(neo_bahamut_camera_point)
    lw $v1, %lo(neo_bahamut_camera_point)($v1)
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
    jal ReadNeoBahamutCameraLength
     addiu $a0, $s0, 0xC
    lui $a1, %hi(neo_bahamut_camera_point)
    lw $a1, %lo(neo_bahamut_camera_point)($a1)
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
    bne $v1, $zero, .L801B1BBC
     nop
    break 7
.L801B1BBC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1BD4
     lui $at, 0x8000
    bne $v0, $at, .L801B1BD4
     nop
    break 6
.L801B1BD4:
    mflo $v0
    lh $a0, 0x12($a1)
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1C04
     nop
    break 7
.L801B1C04:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1C1C
     lui $at, 0x8000
    bne $v0, $at, .L801B1C1C
     nop
    break 6
.L801B1C1C:
    mflo $v0
    lh $a0, 0x14($a1)
    sh $v0, 0x22($a1)
    lhu $v0, 0x4($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1C4C
     nop
    break 7
.L801B1C4C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1C64
     lui $at, 0x8000
    bne $v0, $at, .L801B1C64
     nop
    break 6
.L801B1C64:
    mflo $v0
    lui $a0, %hi(neo_bahamut_camera_other_point)
    lw $a0, %lo(neo_bahamut_camera_other_point)($a0)
    sh $v0, 0x24($a1)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B1CE4
     nop
    lhu $v1, 0x20($a0)
    lhu $v0, 0x2($a0)
    nop
    mult $v1, $v0
    lhu $v0, 0x10($a0)
    mflo $v1
    addu $v0, $v0, $v1
    sh $v0, 0x0($s2)
    lhu $v1, 0x22($a0)
    lhu $v0, 0x2($a0)
    nop
    mult $v1, $v0
    lhu $v0, 0x12($a0)
    mflo $v1
    addu $v0, $v0, $v1
    sh $v0, 0x2($s2)
    lhu $v1, 0x24($a0)
    lhu $v0, 0x2($a0)
    nop
    mult $v1, $v0
    lhu $v0, 0x14($a0)
    mflo $v1
    j .L801B1D00
     addu $v0, $v0, $v1
.L801B1CE4:
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x0($s2)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x2($s2)
    lhu $v0, 0x14($a0)
.L801B1D00:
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
    lui $a0, %hi(neo_bahamut_camera_point)
    lw $a0, %lo(neo_bahamut_camera_point)($a0)
    nop
    lw $a1, 0x4($a0)
    lh $v1, 0x2($a0)
    subu $v0, $v0, $a1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1DAC
     nop
    break 7
.L801B1DAC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1DC4
     lui $at, 0x8000
    bne $v0, $at, .L801B1DC4
     nop
    break 6
.L801B1DC4:
    mflo $v0
    j .L801B2118
     sw $v0, 0x8($a0)
.L801B1DD0:
    jal ReadNeoBahamutCameraLength
     addiu $a0, $s0, 0xC
    lui $a1, %hi(neo_bahamut_camera_point)
    lw $a1, %lo(neo_bahamut_camera_point)($a1)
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
    bne $v0, $zero, .L801B1E8C
     nop
    break 7
.L801B1E8C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B1EA4
     lui $at, 0x8000
    bne $v1, $at, .L801B1EA4
     nop
    break 6
.L801B1EA4:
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
    bne $v1, $zero, .L801B1EEC
     nop
    break 7
.L801B1EEC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1F04
     lui $at, 0x8000
    bne $v0, $at, .L801B1F04
     nop
    break 6
.L801B1F04:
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
    bne $v1, $zero, .L801B1F4C
     nop
    break 7
.L801B1F4C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1F64
     lui $at, 0x8000
    bne $v0, $at, .L801B1F64
     nop
    break 6
.L801B1F64:
    mflo $v0
    j .L801B2118
     sh $v0, 0x1C($a1)
.L801B1F70:
    jal ReadNeoBahamutCameraLength
     addiu $a0, $s0, 0xC
    lui $a0, %hi(neo_bahamut_camera_point)
    lw $a0, %lo(neo_bahamut_camera_point)($a0)
    nop
    sh $v0, 0x2($a0)
    lw $a1, 0xC($s0)
    nop
    addiu $v0, $a1, 0x2
    sw $v0, 0xC($s0)
    lh $v0, 0x2($a0)
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B1FB0
     nop
    break 7
.L801B1FB0:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B1FC8
     lui $at, 0x8000
    bne $v1, $at, .L801B1FC8
     nop
    break 6
.L801B1FC8:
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
    j .L801B2118
     sh $v0, 0x24($a0)
.L801B2064:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lui $v1, %hi(neo_bahamut_camera_point)
    lw $v1, %lo(neo_bahamut_camera_point)($v1)
    lhu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L801B2098
     sh $v0, 0xC($v1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0xC($v1)
.L801B2098:
    lw $a0, 0xC($s0)
    lui $v1, %hi(neo_bahamut_camera_point)
    lw $v1, %lo(neo_bahamut_camera_point)($v1)
    addiu $v0, $a0, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($a0)
    j .L801B2118
     sh $v0, 0xE($v1)
.L801B20B8:
    lui $v1, %hi(neo_bahamut_camera_point)
    lw $v1, %lo(neo_bahamut_camera_point)($v1)
    addiu $v0, $zero, -0x1
    j .L801B2118
     sh $v0, 0xC($v1)
.L801B20CC:
    jal ReadNeoBahamutCameraLength
     addiu $a0, $s0, 0xC
    lui $v1, %hi(neo_bahamut_camera_point)
    lw $v1, %lo(neo_bahamut_camera_point)($v1)
    j .L801B2118
     sh $v0, 0x2($v1)
.L801B20E4:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v0, 0x0($v0)
    nop
    lui $at, %hi(battleViewDistance)
    sh $v0, %lo(battleViewDistance)($at)
    j .L801B2118
     nop
.L801B210C:
    addiu $v0, $zero, -0x1
    j .L801B27E4
     sh $v0, 0x0($s0)
.L801B2118:
    lui $v0, %hi(D_801EF50A)
    lh $v0, %lo(D_801EF50A)($v0)
    nop
    beq $v0, $zero, .L801B1864
     nop
    lui $v0, %hi(D_801EF536)
    lh $v0, %lo(D_801EF536)($v0)
    nop
    beq $v0, $zero, .L801B1864
     nop
    addu $s2, $zero, $zero
    lui $v0, %hi(neo_bahamut_camera_eye)
    addiu $v0, $v0, %lo(neo_bahamut_camera_eye)
    lui $at, %hi(neo_bahamut_camera_point)
    sw $v0, %lo(neo_bahamut_camera_point)($at)
    lui $v0, %hi(neo_bahamut_camera_aim)
    addiu $v0, $v0, %lo(neo_bahamut_camera_aim)
    lui $at, %hi(neo_bahamut_camera_other_point)
    sw $v0, %lo(neo_bahamut_camera_other_point)($at)
.L801B2164:
    lui $v0, %hi(neo_bahamut_camera_point)
    lw $v0, %lo(neo_bahamut_camera_point)($v0)
    nop
    lh $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801B23C4
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0028)
    addiu $at, $at, %lo(D_801B0028)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B21A0:
    lui $a0, %hi(neo_bahamut_camera_point)
    lw $a0, %lo(neo_bahamut_camera_point)($a0)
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
.L801B21DC:
    lui $a0, %hi(neo_bahamut_camera_point)
    lw $a0, %lo(neo_bahamut_camera_point)($a0)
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
    j .L801B23C0
     sh $v0, 0x12($a0)
.L801B2218:
    lui $a1, %hi(neo_bahamut_camera_point)
    lw $a1, %lo(neo_bahamut_camera_point)($a1)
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
    lui $a2, %hi(neo_bahamut_camera_other_point)
    lw $a2, %lo(neo_bahamut_camera_other_point)($a2)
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
    lui $a0, %hi(neo_bahamut_camera_point)
    lw $a0, %lo(neo_bahamut_camera_point)($a0)
    lh $v1, 0x0($s1)
    lw $v0, 0x4($a0)
    nop
    mult $v1, $v0
    lui $a1, %hi(neo_bahamut_camera_other_point)
    lw $a1, %lo(neo_bahamut_camera_other_point)($a1)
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
    j .L801B23C0
     subu $v1, $v1, $v0
.L801B2334:
    lui $v0, %hi(neo_bahamut_camera_point)
    lw $v0, %lo(neo_bahamut_camera_point)($v0)
    nop
    lw $a0, 0x4($v0)
    lw $v1, 0x8($v0)
    lh $a1, 0x28($v0)
    addu $a0, $a0, $v1
    jal EaseNeoBahamutValue
     sw $a0, 0x4($v0)
    lui $a0, %hi(neo_bahamut_camera_point)
    lw $a0, %lo(neo_bahamut_camera_point)($a0)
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
.L801B23C0:
    sh $v1, 0x14($a0)
.L801B23C4:
    addiu $s2, $s2, 0x1
    lui $a0, %hi(neo_bahamut_camera_point)
    lw $a0, %lo(neo_bahamut_camera_point)($a0)
    lui $v0, %hi(neo_bahamut_camera_aim)
    addiu $v0, $v0, %lo(neo_bahamut_camera_aim)
    lui $at, %hi(neo_bahamut_camera_point)
    sw $v0, %lo(neo_bahamut_camera_point)($at)
    lui $v0, %hi(neo_bahamut_camera_eye)
    addiu $v0, $v0, %lo(neo_bahamut_camera_eye)
    lui $at, %hi(neo_bahamut_camera_other_point)
    sw $v0, %lo(neo_bahamut_camera_other_point)($at)
    lhu $v1, 0x2($a0)
    slti $v0, $s2, 0x2
    addiu $v1, $v1, -0x1
    bne $v0, $zero, .L801B2164
     sh $v1, 0x2($a0)
.L801B2404:
    lw $a0, 0x10($s0)
    nop
    beq $a0, $zero, .L801B275C
     ori $v0, $zero, 0x9
    lui $s2, %hi(neo_bahamut_camera_eye)
    addiu $s2, $s2, %lo(neo_bahamut_camera_eye)
    lh $v1, 0x0($s2)
    nop
    beq $v1, $v0, .L801B25C8
     nop
    jal SetRotMatrix
     addiu $s3, $zero, -0x1
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
    lui $v0, %hi(D_801EF514)
    lh $v0, %lo(D_801EF514)($v0)
    nop
    bne $v0, $s3, .L801B248C
     addiu $a0, $s2, 0x10
    addu $a1, $s4, $zero
    jal RotTrans
     addiu $a2, $sp, 0x110
    lhu $v0, 0x0($s4)
    lhu $v1, 0x4($s4)
    lhu $a0, 0x8($s4)
    lui $at, %hi(camera_eye)
    sh $v0, %lo(camera_eye)($at)
    lui $at, %hi(D_801590FE)
    sh $v1, %lo(D_801590FE)($at)
    lui $at, %hi(D_80159100)
    sh $a0, %lo(D_80159100)($at)
    j .L801B25C8
     nop
.L801B248C:
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801EF516)
    lh $a1, %lo(D_801EF516)($a1)
    nop
    beq $a1, $s3, .L801B24C0
     nop
    lui $a0, %hi(D_801EF514)
    lh $a0, %lo(D_801EF514)($a0)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    j .L801B2570
     nop
.L801B24C0:
    lui $a0, %hi(D_801EF514)
    lh $a0, %lo(D_801EF514)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801EF514)
    lh $a0, %lo(D_801EF514)($a0)
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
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
    lui $a0, %hi(D_801EF514)
    lh $a0, %lo(D_801EF514)($a0)
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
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
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, %lo(D_1F800004)($s1)
.L801B2570:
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
    lui $at, %hi(D_801590FE)
    sh $v0, %lo(D_801590FE)($at)
    lui $at, %hi(D_80159100)
    sh $v1, %lo(D_80159100)($at)
    lw $a0, 0x10($s0)
    jal SetRotMatrix
     nop
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
.L801B25C8:
    lui $a0, %hi(neo_bahamut_camera_aim)
    addiu $a0, $a0, %lo(neo_bahamut_camera_aim)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L801B27E4
     addiu $s0, $zero, -0x1
    lui $v0, %hi(D_801EF540)
    lh $v0, %lo(D_801EF540)($v0)
    nop
    bne $v0, $s0, .L801B262C
     addu $a1, $s4, $zero
    addiu $a0, $a0, 0x10
    jal RotTrans
     addiu $a2, $sp, 0x110
    lhu $v0, 0x0($s4)
    lhu $v1, 0x4($s4)
    lhu $a0, 0x8($s4)
    lui $at, %hi(camera_target)
    sh $v0, %lo(camera_target)($at)
    lui $at, %hi(D_801035E6)
    sh $v1, %lo(D_801035E6)($at)
    lui $at, %hi(D_801035E8)
    sh $a0, %lo(D_801035E8)($at)
    j .L801B27E4
     nop
.L801B262C:
    addiu $a0, $a0, 0x10
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801EF542)
    lh $a1, %lo(D_801EF542)($a1)
    nop
    beq $a1, $s0, .L801B2664
     nop
    lui $a0, %hi(D_801EF540)
    lh $a0, %lo(D_801EF540)($a0)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    j .L801B2714
     nop
.L801B2664:
    lui $a0, %hi(D_801EF540)
    lh $a0, %lo(D_801EF540)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801EF540)
    lh $a0, %lo(D_801EF540)($a0)
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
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
    lui $a0, %hi(D_801EF540)
    lh $a0, %lo(D_801EF540)($a0)
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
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
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, %lo(D_1F800004)($s1)
.L801B2714:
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
    lui $at, %hi(D_801035E6)
    sh $v0, %lo(D_801035E6)($at)
    lui $at, %hi(D_801035E8)
    sh $v1, %lo(D_801035E8)($at)
    j .L801B27E4
     nop
.L801B275C:
    lui $v0, %hi(neo_bahamut_camera_eye)
    lh $v0, %lo(neo_bahamut_camera_eye)($v0)
    ori $a2, $zero, 0x9
    beq $v0, $a2, .L801B27A0
     nop
    lui $a1, %hi(D_801EF518)
    addiu $a1, $a1, %lo(D_801EF518)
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
.L801B27A0:
    lui $v0, %hi(neo_bahamut_camera_aim)
    lh $v0, %lo(neo_bahamut_camera_aim)($v0)
    nop
    beq $v0, $a2, .L801B27E4
     nop
    lui $a1, %hi(D_801EF544)
    addiu $a1, $a1, %lo(D_801EF544)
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
.L801B27E4:
    lw $ra, 0x12C($sp)
    lw $s4, 0x128($sp)
    lw $s3, 0x124($sp)
    lw $s2, 0x120($sp)
    lw $s1, 0x11C($sp)
    lw $s0, 0x118($sp)
    addiu $sp, $sp, 0x130
    jr $ra
     nop

# @table m_vahamut2 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B20CC
    .word .L801B1908
    .word .L801B1960
    .word .L801B1A74
    .word .L801B1DD0
    .word .L801B1F70
    .word .L801B2064
    .word .L801B20B8
    .word .L801B20E4
    .word .L801B20CC

# @table m_vahamut2 801B0028 D_801B0028
.section .rodata.D_801B0028, "a", @progbits
.globl D_801B0028
D_801B0028:
    .word .L801B23C4
    .word .L801B23C4
    .word .L801B21DC
    .word .L801B2218
    .word .L801B21A0
    .word .L801B2334
