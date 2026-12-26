# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_catastro 801B0B7C EaseCatastropheMove
# WHAT IT DOES: Bends an even move so that it ends softly, or begins softly when the amount is below zero.
# HOW: The upper bits of the amount tell how often the part goes through a sine. Its low eight bits then mix the result with the part as it came.
# Entry: the part done, 0x1000 for all; the amount. Exit: the part to use.
.section .text.EaseCatastropheMove, "ax", @progbits
.globl EaseCatastropheMove
EaseCatastropheMove:
    addiu $sp, $sp, -0x38
    sw $s2, 0x28($sp)
    addu $s2, $a1, $zero
    sw $s1, 0x24($sp)
    sra $s1, $s2, 8
    sw $s3, 0x2C($sp)
    addu $s3, $a0, $zero
    sw $ra, 0x30($sp)
    blez $s1, .L801B0BDC
     sw $s0, 0x20($sp)
    blez $s1, .L801B0C24
     addu $s0, $zero, $zero
.L801B0BAC:
    bgez $a0, .L801B0BB8
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B0BB8:
    jal rsin
     sra $a0, $v0, 2
    addu $a0, $v0, $zero
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s1
    bne $v0, $zero, .L801B0BAC
     nop
    j .L801B0C28
     andi $s1, $s2, 0xFF
.L801B0BDC:
    ori $v0, $zero, 0x1000
    subu $a0, $v0, $a0
    subu $v0, $zero, $s1
    blez $v0, .L801B0C1C
     addu $s0, $zero, $zero
    addu $s1, $v0, $zero
.L801B0BF4:
    bgez $a0, .L801B0C00
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B0C00:
    jal rsin
     sra $a0, $v0, 2
    addu $a0, $v0, $zero
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s1
    bne $v0, $zero, .L801B0BF4
     nop
.L801B0C1C:
    ori $v0, $zero, 0x1000
    subu $a0, $v0, $a0
.L801B0C24:
    andi $s1, $s2, 0xFF
.L801B0C28:
    mult $a0, $s1
    mflo $v0
    ori $v1, $zero, 0x100
    subu $v1, $v1, $s1
    mult $s3, $v1
    mflo $v1
    addu $v0, $v0, $v1
    sra $v0, $v0, 8
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_catastro 801B0C68 RunCatastropheCamera
# WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
# HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
#      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
#      with a growing speed, softly, or at a changing distance from the other point. The places go out through the parent
#      matrix and may be added to an actor's place or bone. Without a parent matrix they go out as they are. A script may
#      also set how far away the screen is. An unknown command ends the task at once. 256 bytes of its stack are never used.
# Entry: nothing; the running task holds the script. Exit: the camera's two places.
.section .text.RunCatastropheCamera, "ax", @progbits
.globl RunCatastropheCamera
RunCatastropheCamera:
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
    bne $v0, $zero, .L801B1898
     sw $s3, 0x124($sp)
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B15AC
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801C8738)
    sh $v0, %lo(D_801C8738)($at)
    lui $at, %hi(D_801C8764)
    sh $v0, %lo(D_801C8764)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801C872E)
    sh $zero, %lo(D_801C872E)($at)
    lui $at, %hi(D_801C875A)
    sh $zero, %lo(D_801C875A)($at)
    j .L801B15AC
     sh $v0, 0x2($s0)
.L801B0CF8:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v1, 0x0($v0)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801B0D3C
     nop
    lui $v0, %hi(catastrophe_camera_eye)
    addiu $v0, $v0, %lo(catastrophe_camera_eye)
    lui $at, %hi(catastrophe_camera_point)
    sw $v0, %lo(catastrophe_camera_point)($at)
    lui $v0, %hi(catastrophe_camera_look_at)
    addiu $v0, $v0, %lo(catastrophe_camera_look_at)
    j .L801B0D54
     nop
.L801B0D3C:
    lui $v0, %hi(catastrophe_camera_look_at)
    addiu $v0, $v0, %lo(catastrophe_camera_look_at)
    lui $at, %hi(catastrophe_camera_point)
    sw $v0, %lo(catastrophe_camera_point)($at)
    lui $v0, %hi(catastrophe_camera_eye)
    addiu $v0, $v0, %lo(catastrophe_camera_eye)
.L801B0D54:
    lui $at, %hi(catastrophe_camera_other_point)
    sw $v0, %lo(catastrophe_camera_other_point)($at)
    lui $v0, %hi(catastrophe_camera_point)
    lw $v0, %lo(catastrophe_camera_point)($v0)
    andi $v1, $v1, 0xFF3F
    sh $v1, 0x0($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sltiu $v0, $v1, 0xA
    beq $v0, $zero, .L801B15A0
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B0D9C:
    lw $v1, 0xC($s0)
    lui $a0, %hi(catastrophe_camera_point)
    lw $a0, %lo(catastrophe_camera_point)($a0)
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
    j .L801B15AC
     sh $v0, 0x14($a0)
.L801B0DF4:
    jal ReadCatastropheFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(catastrophe_camera_point)
    lw $a1, %lo(catastrophe_camera_point)($a1)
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
    bne $v1, $zero, .L801B0E3C
     nop
    break 7
.L801B0E3C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0E54
     lui $at, 0x8000
    bne $v0, $at, .L801B0E54
     nop
    break 6
.L801B0E54:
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
    bne $v1, $zero, .L801B0E90
     nop
    break 7
.L801B0E90:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0EA8
     lui $at, 0x8000
    bne $v0, $at, .L801B0EA8
     nop
    break 6
.L801B0EA8:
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
    bne $v1, $zero, .L801B0EE4
     nop
    break 7
.L801B0EE4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0EFC
     lui $at, 0x8000
    bne $v0, $at, .L801B0EFC
     nop
    break 6
.L801B0EFC:
    mflo $v0
    j .L801B15AC
     sh $v0, 0x24($a1)
.L801B0F08:
    lui $a0, %hi(catastrophe_camera_other_point)
    lw $a0, %lo(catastrophe_camera_other_point)($a0)
    lui $a2, %hi(catastrophe_camera_point)
    lw $a2, %lo(catastrophe_camera_point)($a2)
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
    lui $v1, %hi(catastrophe_camera_point)
    lw $v1, %lo(catastrophe_camera_point)($v1)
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
    jal ReadCatastropheFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(catastrophe_camera_point)
    lw $a1, %lo(catastrophe_camera_point)($a1)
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
    bne $v1, $zero, .L801B1050
     nop
    break 7
.L801B1050:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1068
     lui $at, 0x8000
    bne $v0, $at, .L801B1068
     nop
    break 6
.L801B1068:
    mflo $v0
    lh $a0, 0x12($a1)
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1098
     nop
    break 7
.L801B1098:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B10B0
     lui $at, 0x8000
    bne $v0, $at, .L801B10B0
     nop
    break 6
.L801B10B0:
    mflo $v0
    lh $a0, 0x14($a1)
    sh $v0, 0x22($a1)
    lhu $v0, 0x4($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B10E0
     nop
    break 7
.L801B10E0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B10F8
     lui $at, 0x8000
    bne $v0, $at, .L801B10F8
     nop
    break 6
.L801B10F8:
    mflo $v0
    lui $a0, %hi(catastrophe_camera_other_point)
    lw $a0, %lo(catastrophe_camera_other_point)($a0)
    sh $v0, 0x24($a1)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B1178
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
    j .L801B1194
     addu $v0, $v0, $v1
.L801B1178:
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x0($s2)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x2($s2)
    lhu $v0, 0x14($a0)
.L801B1194:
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
    lui $a0, %hi(catastrophe_camera_point)
    lw $a0, %lo(catastrophe_camera_point)($a0)
    nop
    lw $a1, 0x4($a0)
    lh $v1, 0x2($a0)
    subu $v0, $v0, $a1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1240
     nop
    break 7
.L801B1240:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1258
     lui $at, 0x8000
    bne $v0, $at, .L801B1258
     nop
    break 6
.L801B1258:
    mflo $v0
    j .L801B15AC
     sw $v0, 0x8($a0)
.L801B1264:
    jal ReadCatastropheFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(catastrophe_camera_point)
    lw $a1, %lo(catastrophe_camera_point)($a1)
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
    bne $v0, $zero, .L801B1320
     nop
    break 7
.L801B1320:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B1338
     lui $at, 0x8000
    bne $v1, $at, .L801B1338
     nop
    break 6
.L801B1338:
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
    bne $v1, $zero, .L801B1380
     nop
    break 7
.L801B1380:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1398
     lui $at, 0x8000
    bne $v0, $at, .L801B1398
     nop
    break 6
.L801B1398:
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
    bne $v1, $zero, .L801B13E0
     nop
    break 7
.L801B13E0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B13F8
     lui $at, 0x8000
    bne $v0, $at, .L801B13F8
     nop
    break 6
.L801B13F8:
    mflo $v0
    j .L801B15AC
     sh $v0, 0x1C($a1)
.L801B1404:
    jal ReadCatastropheFrames
     addiu $a0, $s0, 0xC
    lui $a0, %hi(catastrophe_camera_point)
    lw $a0, %lo(catastrophe_camera_point)($a0)
    nop
    sh $v0, 0x2($a0)
    lw $a1, 0xC($s0)
    nop
    addiu $v0, $a1, 0x2
    sw $v0, 0xC($s0)
    lh $v0, 0x2($a0)
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B1444
     nop
    break 7
.L801B1444:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B145C
     lui $at, 0x8000
    bne $v1, $at, .L801B145C
     nop
    break 6
.L801B145C:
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
    j .L801B15AC
     sh $v0, 0x24($a0)
.L801B14F8:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lui $v1, %hi(catastrophe_camera_point)
    lw $v1, %lo(catastrophe_camera_point)($v1)
    lhu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L801B152C
     sh $v0, 0xC($v1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0xC($v1)
.L801B152C:
    lw $a0, 0xC($s0)
    lui $v1, %hi(catastrophe_camera_point)
    lw $v1, %lo(catastrophe_camera_point)($v1)
    addiu $v0, $a0, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($a0)
    j .L801B15AC
     sh $v0, 0xE($v1)
.L801B154C:
    lui $v1, %hi(catastrophe_camera_point)
    lw $v1, %lo(catastrophe_camera_point)($v1)
    addiu $v0, $zero, -0x1
    j .L801B15AC
     sh $v0, 0xC($v1)
.L801B1560:
    jal ReadCatastropheFrames
     addiu $a0, $s0, 0xC
    lui $v1, %hi(catastrophe_camera_point)
    lw $v1, %lo(catastrophe_camera_point)($v1)
    j .L801B15AC
     sh $v0, 0x2($v1)
.L801B1578:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v0, 0x0($v0)
    nop
    lui $at, %hi(battleViewDistance)
    sh $v0, %lo(battleViewDistance)($at)
    j .L801B15AC
     nop
.L801B15A0:
    addiu $v0, $zero, -0x1
    j .L801B1C78
     sh $v0, 0x0($s0)
.L801B15AC:
    lui $v0, %hi(D_801C872E)
    lh $v0, %lo(D_801C872E)($v0)
    nop
    beq $v0, $zero, .L801B0CF8
     nop
    lui $v0, %hi(D_801C875A)
    lh $v0, %lo(D_801C875A)($v0)
    nop
    beq $v0, $zero, .L801B0CF8
     nop
    addu $s2, $zero, $zero
    lui $v0, %hi(catastrophe_camera_eye)
    addiu $v0, $v0, %lo(catastrophe_camera_eye)
    lui $at, %hi(catastrophe_camera_point)
    sw $v0, %lo(catastrophe_camera_point)($at)
    lui $v0, %hi(catastrophe_camera_look_at)
    addiu $v0, $v0, %lo(catastrophe_camera_look_at)
    lui $at, %hi(catastrophe_camera_other_point)
    sw $v0, %lo(catastrophe_camera_other_point)($at)
.L801B15F8:
    lui $v0, %hi(catastrophe_camera_point)
    lw $v0, %lo(catastrophe_camera_point)($v0)
    nop
    lh $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801B1858
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0028)
    addiu $at, $at, %lo(D_801B0028)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B1634:
    lui $a0, %hi(catastrophe_camera_point)
    lw $a0, %lo(catastrophe_camera_point)($a0)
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
.L801B1670:
    lui $a0, %hi(catastrophe_camera_point)
    lw $a0, %lo(catastrophe_camera_point)($a0)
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
    j .L801B1854
     sh $v0, 0x12($a0)
.L801B16AC:
    lui $a1, %hi(catastrophe_camera_point)
    lw $a1, %lo(catastrophe_camera_point)($a1)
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
    lui $a2, %hi(catastrophe_camera_other_point)
    lw $a2, %lo(catastrophe_camera_other_point)($a2)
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
    lui $a0, %hi(catastrophe_camera_point)
    lw $a0, %lo(catastrophe_camera_point)($a0)
    lh $v1, 0x0($s1)
    lw $v0, 0x4($a0)
    nop
    mult $v1, $v0
    lui $a1, %hi(catastrophe_camera_other_point)
    lw $a1, %lo(catastrophe_camera_other_point)($a1)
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
    j .L801B1854
     subu $v1, $v1, $v0
.L801B17C8:
    lui $v0, %hi(catastrophe_camera_point)
    lw $v0, %lo(catastrophe_camera_point)($v0)
    nop
    lw $a0, 0x4($v0)
    lw $v1, 0x8($v0)
    lh $a1, 0x28($v0)
    addu $a0, $a0, $v1
    jal EaseCatastropheMove
     sw $a0, 0x4($v0)
    lui $a0, %hi(catastrophe_camera_point)
    lw $a0, %lo(catastrophe_camera_point)($a0)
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
.L801B1854:
    sh $v1, 0x14($a0)
.L801B1858:
    addiu $s2, $s2, 0x1
    lui $a0, %hi(catastrophe_camera_point)
    lw $a0, %lo(catastrophe_camera_point)($a0)
    lui $v0, %hi(catastrophe_camera_look_at)
    addiu $v0, $v0, %lo(catastrophe_camera_look_at)
    lui $at, %hi(catastrophe_camera_point)
    sw $v0, %lo(catastrophe_camera_point)($at)
    lui $v0, %hi(catastrophe_camera_eye)
    addiu $v0, $v0, %lo(catastrophe_camera_eye)
    lui $at, %hi(catastrophe_camera_other_point)
    sw $v0, %lo(catastrophe_camera_other_point)($at)
    lhu $v1, 0x2($a0)
    slti $v0, $s2, 0x2
    addiu $v1, $v1, -0x1
    bne $v0, $zero, .L801B15F8
     sh $v1, 0x2($a0)
.L801B1898:
    lw $a0, 0x10($s0)
    nop
    beq $a0, $zero, .L801B1BF0
     ori $v0, $zero, 0x9
    lui $s2, %hi(catastrophe_camera_eye)
    addiu $s2, $s2, %lo(catastrophe_camera_eye)
    lh $v1, 0x0($s2)
    nop
    beq $v1, $v0, .L801B1A5C
     nop
    jal SetRotMatrix
     addiu $s3, $zero, -0x1
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
    lui $v0, %hi(D_801C8738)
    lh $v0, %lo(D_801C8738)($v0)
    nop
    bne $v0, $s3, .L801B1920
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
    j .L801B1A5C
     nop
.L801B1920:
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801C873A)
    lh $a1, %lo(D_801C873A)($a1)
    nop
    beq $a1, $s3, .L801B1954
     nop
    lui $a0, %hi(D_801C8738)
    lh $a0, %lo(D_801C8738)($a0)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    j .L801B1A04
     nop
.L801B1954:
    lui $a0, %hi(D_801C8738)
    lh $a0, %lo(D_801C8738)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801C8738)
    lh $a0, %lo(D_801C8738)($a0)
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
    lui $a0, %hi(D_801C8738)
    lh $a0, %lo(D_801C8738)($a0)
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
.L801B1A04:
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
.L801B1A5C:
    lui $a0, %hi(catastrophe_camera_look_at)
    addiu $a0, $a0, %lo(catastrophe_camera_look_at)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L801B1C78
     addiu $s0, $zero, -0x1
    lui $v0, %hi(D_801C8764)
    lh $v0, %lo(D_801C8764)($v0)
    nop
    bne $v0, $s0, .L801B1AC0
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
    j .L801B1C78
     nop
.L801B1AC0:
    addiu $a0, $a0, 0x10
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801C8766)
    lh $a1, %lo(D_801C8766)($a1)
    nop
    beq $a1, $s0, .L801B1AF8
     nop
    lui $a0, %hi(D_801C8764)
    lh $a0, %lo(D_801C8764)($a0)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    j .L801B1BA8
     nop
.L801B1AF8:
    lui $a0, %hi(D_801C8764)
    lh $a0, %lo(D_801C8764)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801C8764)
    lh $a0, %lo(D_801C8764)($a0)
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
    lui $a0, %hi(D_801C8764)
    lh $a0, %lo(D_801C8764)($a0)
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
.L801B1BA8:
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
    j .L801B1C78
     nop
.L801B1BF0:
    lui $v0, %hi(catastrophe_camera_eye)
    lh $v0, %lo(catastrophe_camera_eye)($v0)
    ori $a2, $zero, 0x9
    beq $v0, $a2, .L801B1C34
     nop
    lui $a1, %hi(D_801C873C)
    addiu $a1, $a1, %lo(D_801C873C)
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
.L801B1C34:
    lui $v0, %hi(catastrophe_camera_look_at)
    lh $v0, %lo(catastrophe_camera_look_at)($v0)
    nop
    beq $v0, $a2, .L801B1C78
     nop
    lui $a1, %hi(D_801C8768)
    addiu $a1, $a1, %lo(D_801C8768)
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
.L801B1C78:
    lw $ra, 0x12C($sp)
    lw $s4, 0x128($sp)
    lw $s3, 0x124($sp)
    lw $s2, 0x120($sp)
    lw $s1, 0x11C($sp)
    lw $s0, 0x118($sp)
    addiu $sp, $sp, 0x130
    jr $ra
     nop

# @table m_catastro 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B1560
    .word .L801B0D9C
    .word .L801B0DF4
    .word .L801B0F08
    .word .L801B1264
    .word .L801B1404
    .word .L801B14F8
    .word .L801B154C
    .word .L801B1578
    .word .L801B1560

# @table m_catastro 801B0028 D_801B0028
.section .rodata.D_801B0028, "a", @progbits
.globl D_801B0028
D_801B0028:
    .word .L801B1858
    .word .L801B1858
    .word .L801B1670
    .word .L801B16AC
    .word .L801B1634
    .word .L801B17C8
