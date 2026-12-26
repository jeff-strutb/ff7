# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_ifleet 801B00A4 EaseIfritCamera
# WHAT IT DOES: Bends an even move so that it ends softly, or begins softly when the amount is below zero.
# HOW: The upper bits of the amount tell how often the part goes through a sine. Its low eight bits then mix the result with the part as it came.
# Entry: the part done, 0x1000 for all; the amount. Exit: the part to use.
.section .text.EaseIfritCamera, "ax", @progbits
.globl EaseIfritCamera
EaseIfritCamera:
    addiu $sp, $sp, -0x38
    sw $s2, 0x28($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x2C($sp)
    addu $s3, $a0, $zero
    sw $ra, 0x30($sp)
    sw $s1, 0x24($sp)
    blez $s2, .L801B0104
     sw $s0, 0x20($sp)
    sra $s1, $s2, 8
    blez $s1, .L801B014C
     addu $s0, $zero, $zero
.L801B00D4:
    bgez $a0, .L801B00E0
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B00E0:
    jal rsin
     sra $a0, $v0, 2
    addu $a0, $v0, $zero
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s1
    bne $v0, $zero, .L801B00D4
     nop
    j .L801B0150
     andi $v0, $s2, 0xFF
.L801B0104:
    subu $s2, $zero, $s2
    sra $s1, $s2, 8
    ori $v0, $zero, 0x1000
    subu $a0, $v0, $a0
    blez $s1, .L801B0148
     addu $s0, $zero, $zero
.L801B011C:
    bgez $a0, .L801B0128
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B0128:
    jal rsin
     sra $a0, $v0, 2
    addu $a0, $v0, $zero
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s1
    bne $v0, $zero, .L801B011C
     nop
    ori $v0, $zero, 0x1000
.L801B0148:
    subu $a0, $v0, $a0
.L801B014C:
    andi $v0, $s2, 0xFF
.L801B0150:
    addiu $s1, $v0, 0x1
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

# @routine m_ifleet 801B0194 RunIfritCameraScript
# WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
# HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
#      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
#      with a growing speed, softly, or at a changing distance from the other point. The places go out through the parent
#      matrix and may be added to an actor's place or bone. Without a parent matrix they go out as they are. A script may
#      also set how far away the screen is. An unknown command ends the task at once. 256 bytes of its stack are never used.
# Entry: nothing; the running task holds the script. Exit: the camera's two places.
.section .text.RunIfritCameraScript, "ax", @progbits
.globl RunIfritCameraScript
RunIfritCameraScript:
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
    bne $v0, $zero, .L801B0DD0
     sw $s3, 0x124($sp)
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B0AE8
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801F02F8)
    sh $v0, %lo(D_801F02F8)($at)
    lui $at, %hi(D_801F0324)
    sh $v0, %lo(D_801F0324)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801F02EE)
    sh $zero, %lo(D_801F02EE)($at)
    lui $at, %hi(D_801F031A)
    sh $zero, %lo(D_801F031A)($at)
    j .L801B0AE8
     sh $v0, 0x2($s0)
.L801B0224:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v1, 0x0($v0)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801B0268
     nop
    lui $v0, %hi(ifrit_camera_eye)
    addiu $v0, $v0, %lo(ifrit_camera_eye)
    lui $at, %hi(ifrit_camera_point)
    sw $v0, %lo(ifrit_camera_point)($at)
    lui $v0, %hi(ifrit_camera_target)
    addiu $v0, $v0, %lo(ifrit_camera_target)
    j .L801B0280
     nop
.L801B0268:
    lui $v0, %hi(ifrit_camera_target)
    addiu $v0, $v0, %lo(ifrit_camera_target)
    lui $at, %hi(ifrit_camera_point)
    sw $v0, %lo(ifrit_camera_point)($at)
    lui $v0, %hi(ifrit_camera_eye)
    addiu $v0, $v0, %lo(ifrit_camera_eye)
.L801B0280:
    lui $at, %hi(ifrit_camera_other_point)
    sw $v0, %lo(ifrit_camera_other_point)($at)
    lui $v0, %hi(ifrit_camera_point)
    lw $v0, %lo(ifrit_camera_point)($v0)
    andi $v1, $v1, 0xFF3F
    sh $v1, 0x0($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sltiu $v0, $v1, 0xA
    beq $v0, $zero, .L801B0ADC
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addu $at, $at, $v0
    lw $v0, %lo(D_801B0000)($at)
    nop
    jr $v0
     nop
.L801B02C4:
    lw $v1, 0xC($s0)
    lui $a0, %hi(ifrit_camera_point)
    lw $a0, %lo(ifrit_camera_point)($a0)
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
    j .L801B0AE8
     sh $v0, 0x14($a0)
.L801B031C:
    jal ReadIfritCameraLength
     addiu $a0, $s0, 0xC
    lui $a1, %hi(ifrit_camera_point)
    lw $a1, %lo(ifrit_camera_point)($a1)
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
    bne $v1, $zero, .L801B0364
     nop
    break 7
.L801B0364:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B037C
     lui $at, 0x8000
    bne $v0, $at, .L801B037C
     nop
    break 6
.L801B037C:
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
    bne $v1, $zero, .L801B03B8
     nop
    break 7
.L801B03B8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B03D0
     lui $at, 0x8000
    bne $v0, $at, .L801B03D0
     nop
    break 6
.L801B03D0:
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
    bne $v1, $zero, .L801B040C
     nop
    break 7
.L801B040C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0424
     lui $at, 0x8000
    bne $v0, $at, .L801B0424
     nop
    break 6
.L801B0424:
    mflo $v0
    j .L801B0AE8
     sh $v0, 0x24($a1)
.L801B0430:
    lui $a0, %hi(ifrit_camera_other_point)
    lw $a0, %lo(ifrit_camera_other_point)($a0)
    lui $a2, %hi(ifrit_camera_point)
    lw $a2, %lo(ifrit_camera_point)($a2)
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
    lui $v1, %hi(ifrit_camera_point)
    lw $v1, %lo(ifrit_camera_point)($v1)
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
    jal ReadIfritCameraLength
     addiu $a0, $s0, 0xC
    lui $a1, %hi(ifrit_camera_point)
    lw $a1, %lo(ifrit_camera_point)($a1)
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
    bne $v1, $zero, .L801B0578
     nop
    break 7
.L801B0578:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0590
     lui $at, 0x8000
    bne $v0, $at, .L801B0590
     nop
    break 6
.L801B0590:
    mflo $v0
    lh $a0, 0x12($a1)
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B05C0
     nop
    break 7
.L801B05C0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B05D8
     lui $at, 0x8000
    bne $v0, $at, .L801B05D8
     nop
    break 6
.L801B05D8:
    mflo $v0
    lh $a0, 0x14($a1)
    sh $v0, 0x22($a1)
    lhu $v0, 0x4($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0608
     nop
    break 7
.L801B0608:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0620
     lui $at, 0x8000
    bne $v0, $at, .L801B0620
     nop
    break 6
.L801B0620:
    mflo $v0
    lui $a0, %hi(ifrit_camera_other_point)
    lw $a0, %lo(ifrit_camera_other_point)($a0)
    sh $v0, 0x24($a1)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B06A0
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
    j .L801B06BC
     addu $v0, $v0, $v1
.L801B06A0:
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x0($s2)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x2($s2)
    lhu $v0, 0x14($a0)
.L801B06BC:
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
    lui $a0, %hi(ifrit_camera_point)
    lw $a0, %lo(ifrit_camera_point)($a0)
    nop
    lw $a1, 0x4($a0)
    lh $v1, 0x2($a0)
    subu $v0, $v0, $a1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0768
     nop
    break 7
.L801B0768:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0780
     lui $at, 0x8000
    bne $v0, $at, .L801B0780
     nop
    break 6
.L801B0780:
    mflo $v0
    j .L801B0AE8
     sw $v0, 0x8($a0)
.L801B078C:
    jal ReadIfritCameraLength
     addiu $a0, $s0, 0xC
    lui $a1, %hi(ifrit_camera_point)
    lw $a1, %lo(ifrit_camera_point)($a1)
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
    bne $v0, $zero, .L801B0850
     nop
    break 7
.L801B0850:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0868
     lui $at, 0x8000
    bne $v1, $at, .L801B0868
     nop
    break 6
.L801B0868:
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
    bne $v1, $zero, .L801B08B8
     nop
    break 7
.L801B08B8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B08D0
     lui $at, 0x8000
    bne $v0, $at, .L801B08D0
     nop
    break 6
.L801B08D0:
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
    bne $v1, $zero, .L801B0920
     nop
    break 7
.L801B0920:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0938
     lui $at, 0x8000
    bne $v0, $at, .L801B0938
     nop
    break 6
.L801B0938:
    mflo $v0
    j .L801B0AE8
     sh $v0, 0x1C($a1)
.L801B0944:
    jal ReadIfritCameraLength
     addiu $a0, $s0, 0xC
    lui $a0, %hi(ifrit_camera_point)
    lw $a0, %lo(ifrit_camera_point)($a0)
    nop
    sh $v0, 0x2($a0)
    lw $a1, 0xC($s0)
    nop
    addiu $v0, $a1, 0x2
    sw $v0, 0xC($s0)
    lh $v0, 0x2($a0)
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B0984
     nop
    break 7
.L801B0984:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B099C
     lui $at, 0x8000
    bne $v1, $at, .L801B099C
     nop
    break 6
.L801B099C:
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
    j .L801B0AE8
     sh $v0, 0x24($a0)
.L801B0A38:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lui $v1, %hi(ifrit_camera_point)
    lw $v1, %lo(ifrit_camera_point)($v1)
    lhu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L801B0A6C
     sh $v0, 0xC($v1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0xC($v1)
.L801B0A6C:
    lw $a0, 0xC($s0)
    lui $v1, %hi(ifrit_camera_point)
    lw $v1, %lo(ifrit_camera_point)($v1)
    addiu $v0, $a0, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($a0)
    j .L801B0AE8
     sh $v0, 0xE($v1)
.L801B0A8C:
    lui $v1, %hi(ifrit_camera_point)
    lw $v1, %lo(ifrit_camera_point)($v1)
    addiu $v0, $zero, -0x1
    j .L801B0AE8
     sh $v0, 0xC($v1)
.L801B0AA0:
    jal ReadIfritCameraLength
     addiu $a0, $s0, 0xC
    lui $v1, %hi(ifrit_camera_point)
    lw $v1, %lo(ifrit_camera_point)($v1)
    j .L801B0AE8
     sh $v0, 0x2($v1)
.L801B0AB8:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v0, 0x0($v0)
    lui $at, %hi(battleViewDistance)
    sh $v0, %lo(battleViewDistance)($at)
    j .L801B0AE8
     nop
.L801B0ADC:
    addiu $v0, $zero, -0x1
    j .L801B1198
     sh $v0, 0x0($s0)
.L801B0AE8:
    lui $v0, %hi(D_801F02EE)
    lh $v0, %lo(D_801F02EE)($v0)
    nop
    beq $v0, $zero, .L801B0224
     nop
    lui $v0, %hi(D_801F031A)
    lh $v0, %lo(D_801F031A)($v0)
    nop
    beq $v0, $zero, .L801B0224
     nop
    addu $s2, $zero, $zero
    lui $v0, %hi(ifrit_camera_eye)
    addiu $v0, $v0, %lo(ifrit_camera_eye)
    lui $at, %hi(ifrit_camera_point)
    sw $v0, %lo(ifrit_camera_point)($at)
    lui $v0, %hi(ifrit_camera_target)
    addiu $v0, $v0, %lo(ifrit_camera_target)
    lui $at, %hi(ifrit_camera_other_point)
    sw $v0, %lo(ifrit_camera_other_point)($at)
.L801B0B34:
    lui $v0, %hi(ifrit_camera_point)
    lw $v0, %lo(ifrit_camera_point)($v0)
    nop
    lh $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801B0D90
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0028)
    addu $at, $at, $v0
    lw $v0, %lo(D_801B0028)($at)
    nop
    jr $v0
     nop
.L801B0B6C:
    lui $a0, %hi(ifrit_camera_point)
    lw $a0, %lo(ifrit_camera_point)($a0)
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
.L801B0BA8:
    lui $a0, %hi(ifrit_camera_point)
    lw $a0, %lo(ifrit_camera_point)($a0)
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
    j .L801B0D8C
     sh $v0, 0x12($a0)
.L801B0BE4:
    lui $a1, %hi(ifrit_camera_point)
    lw $a1, %lo(ifrit_camera_point)($a1)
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
    lui $a2, %hi(ifrit_camera_other_point)
    lw $a2, %lo(ifrit_camera_other_point)($a2)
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
    lui $a0, %hi(ifrit_camera_point)
    lw $a0, %lo(ifrit_camera_point)($a0)
    lh $v1, 0x0($s1)
    lw $v0, 0x4($a0)
    nop
    mult $v1, $v0
    lui $a1, %hi(ifrit_camera_other_point)
    lw $a1, %lo(ifrit_camera_other_point)($a1)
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
    j .L801B0D8C
     subu $v1, $v1, $v0
.L801B0D00:
    lui $v0, %hi(ifrit_camera_point)
    lw $v0, %lo(ifrit_camera_point)($v0)
    nop
    lw $a0, 0x4($v0)
    lw $v1, 0x8($v0)
    lh $a1, 0x28($v0)
    addu $a0, $a0, $v1
    jal EaseIfritCamera
     sw $a0, 0x4($v0)
    lui $a0, %hi(ifrit_camera_point)
    lw $a0, %lo(ifrit_camera_point)($a0)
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
.L801B0D8C:
    sh $v1, 0x14($a0)
.L801B0D90:
    addiu $s2, $s2, 0x1
    lui $a0, %hi(ifrit_camera_point)
    lw $a0, %lo(ifrit_camera_point)($a0)
    lui $v0, %hi(ifrit_camera_target)
    addiu $v0, $v0, %lo(ifrit_camera_target)
    lui $at, %hi(ifrit_camera_point)
    sw $v0, %lo(ifrit_camera_point)($at)
    lui $v0, %hi(ifrit_camera_eye)
    addiu $v0, $v0, %lo(ifrit_camera_eye)
    lui $at, %hi(ifrit_camera_other_point)
    sw $v0, %lo(ifrit_camera_other_point)($at)
    lhu $v1, 0x2($a0)
    slti $v0, $s2, 0x2
    addiu $v1, $v1, -0x1
    bne $v0, $zero, .L801B0B34
     sh $v1, 0x2($a0)
.L801B0DD0:
    lw $a0, 0x10($s0)
    nop
    beq $a0, $zero, .L801B1110
     ori $v0, $zero, 0x9
    lui $s2, %hi(ifrit_camera_eye)
    addiu $s2, $s2, %lo(ifrit_camera_eye)
    lh $v1, 0x0($s2)
    nop
    beq $v1, $v0, .L801B0F88
     nop
    jal SetRotMatrix
     addiu $s3, $zero, -0x1
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
    lui $v0, %hi(D_801F02F8)
    lh $v0, %lo(D_801F02F8)($v0)
    nop
    bne $v0, $s3, .L801B0E58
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
    j .L801B0F88
     nop
.L801B0E58:
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801F02FA)
    lh $a1, %lo(D_801F02FA)($a1)
    nop
    beq $a1, $s3, .L801B0E8C
     nop
    lui $a0, %hi(D_801F02F8)
    lh $a0, %lo(D_801F02F8)($a0)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    j .L801B0F30
     nop
.L801B0E8C:
    lui $a0, %hi(D_801F02F8)
    lh $a0, %lo(D_801F02F8)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801F02F8)
    lh $a0, %lo(D_801F02F8)($a0)
    lui $at, %hi(D_80151E48)
    addu $at, $at, $v0
    lhu $v0, %lo(D_80151E48)($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800000)($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801F02F8)
    lh $a0, %lo(D_801F02F8)($a0)
    lui $at, %hi(D_80151E4A)
    addu $at, $at, $v0
    lhu $v0, %lo(D_80151E4A)($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800002)($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E4C)
    addu $at, $at, $v0
    lhu $v0, %lo(D_80151E4C)($at)
    nop
    sh $v0, %lo(D_1F800004)($s1)
.L801B0F30:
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
.L801B0F88:
    lui $a0, %hi(ifrit_camera_target)
    addiu $a0, $a0, %lo(ifrit_camera_target)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L801B1198
     addiu $s0, $zero, -0x1
    lui $v0, %hi(D_801F0324)
    lh $v0, %lo(D_801F0324)($v0)
    nop
    bne $v0, $s0, .L801B0FEC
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
    j .L801B1198
     nop
.L801B0FEC:
    addiu $a0, $a0, 0x10
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801F0326)
    lh $a1, %lo(D_801F0326)($a1)
    nop
    beq $a1, $s0, .L801B1024
     nop
    lui $a0, %hi(D_801F0324)
    lh $a0, %lo(D_801F0324)($a0)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    j .L801B10C8
     nop
.L801B1024:
    lui $a0, %hi(D_801F0324)
    lh $a0, %lo(D_801F0324)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801F0324)
    lh $a0, %lo(D_801F0324)($a0)
    lui $at, %hi(D_80151E48)
    addu $at, $at, $v0
    lhu $v0, %lo(D_80151E48)($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800000)($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801F0324)
    lh $a0, %lo(D_801F0324)($a0)
    lui $at, %hi(D_80151E4A)
    addu $at, $at, $v0
    lhu $v0, %lo(D_80151E4A)($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800002)($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E4C)
    addu $at, $at, $v0
    lhu $v0, %lo(D_80151E4C)($at)
    nop
    sh $v0, %lo(D_1F800004)($s1)
.L801B10C8:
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
    j .L801B1198
     nop
.L801B1110:
    lui $v0, %hi(ifrit_camera_eye)
    lh $v0, %lo(ifrit_camera_eye)($v0)
    ori $a2, $zero, 0x9
    beq $v0, $a2, .L801B1154
     nop
    lui $a1, %hi(D_801F02FC)
    addiu $a1, $a1, %lo(D_801F02FC)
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
.L801B1154:
    lui $v0, %hi(ifrit_camera_target)
    lh $v0, %lo(ifrit_camera_target)($v0)
    nop
    beq $v0, $a2, .L801B1198
     nop
    lui $a1, %hi(D_801F0328)
    addiu $a1, $a1, %lo(D_801F0328)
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
.L801B1198:
    lw $ra, 0x12C($sp)
    lw $s4, 0x128($sp)
    lw $s3, 0x124($sp)
    lw $s2, 0x120($sp)
    lw $s1, 0x11C($sp)
    lw $s0, 0x118($sp)
    addiu $sp, $sp, 0x130
    jr $ra
     nop

# @table m_ifleet 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B0AA0
    .word .L801B02C4
    .word .L801B031C
    .word .L801B0430
    .word .L801B078C
    .word .L801B0944
    .word .L801B0A38
    .word .L801B0A8C
    .word .L801B0AB8
    .word .L801B0AA0

# @table m_ifleet 801B0028 D_801B0028
.section .rodata.D_801B0028, "a", @progbits
.globl D_801B0028
D_801B0028:
    .word .L801B0D90
    .word .L801B0D90
    .word .L801B0BA8
    .word .L801B0BE4
    .word .L801B0B6C
    .word .L801B0D00
