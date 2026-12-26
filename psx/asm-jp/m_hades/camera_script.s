# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B1AE8 RunHadesCameraScript
# WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
# HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
#      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
#      with a growing speed, softly, or at a changing distance from the other point. The places go out through the parent
#      matrix and may be added to an actor's place or bone. Without a parent matrix they go out as they are. A script may
#      also set how far away the screen is. An unknown command ends the task at once. 256 bytes of its stack are never used.
# Entry: nothing; the running task holds the script. Exit: the camera's two places.
.section .text.RunHadesCameraScript, "ax", @progbits
.globl RunHadesCameraScript
RunHadesCameraScript:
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
    bne $v0, $zero, .L801B2718
     sw $s3, 0x124($sp)
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B242C
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801F11EC)
    sh $v0, %lo(D_801F11EC)($at)
    lui $at, %hi(D_801F1218)
    sh $v0, %lo(D_801F1218)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801F11E2)
    sh $zero, %lo(D_801F11E2)($at)
    lui $at, %hi(D_801F120E)
    sh $zero, %lo(D_801F120E)($at)
    j .L801B242C
     sh $v0, 0x2($s0)
.L801B1B78:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v1, 0x0($v0)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801B1BBC
     nop
    lui $v0, %hi(hades_camera_eye)
    addiu $v0, $v0, %lo(hades_camera_eye)
    lui $at, %hi(camera_moved_point)
    sw $v0, %lo(camera_moved_point)($at)
    lui $v0, %hi(camera_aim)
    addiu $v0, $v0, %lo(camera_aim)
    j .L801B1BD4
     nop
.L801B1BBC:
    lui $v0, %hi(camera_aim)
    addiu $v0, $v0, %lo(camera_aim)
    lui $at, %hi(camera_moved_point)
    sw $v0, %lo(camera_moved_point)($at)
    lui $v0, %hi(hades_camera_eye)
    addiu $v0, $v0, %lo(hades_camera_eye)
.L801B1BD4:
    lui $at, %hi(camera_other_point)
    sw $v0, %lo(camera_other_point)($at)
    lui $v0, %hi(camera_moved_point)
    lw $v0, %lo(camera_moved_point)($v0)
    andi $v1, $v1, 0xFF3F
    sh $v1, 0x0($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sltiu $v0, $v1, 0xA
    beq $v0, $zero, .L801B2420
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B1C1C:
    lw $v1, 0xC($s0)
    lui $a0, %hi(camera_moved_point)
    lw $a0, %lo(camera_moved_point)($a0)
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
    j .L801B242C
     sh $v0, 0x14($a0)
.L801B1C74:
    jal ReadHadesCameraLength
     addiu $a0, $s0, 0xC
    lui $a1, %hi(camera_moved_point)
    lw $a1, %lo(camera_moved_point)($a1)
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
    bne $v1, $zero, .L801B1CBC
     nop
    break 7
.L801B1CBC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1CD4
     lui $at, 0x8000
    bne $v0, $at, .L801B1CD4
     nop
    break 6
.L801B1CD4:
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
    bne $v1, $zero, .L801B1D10
     nop
    break 7
.L801B1D10:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1D28
     lui $at, 0x8000
    bne $v0, $at, .L801B1D28
     nop
    break 6
.L801B1D28:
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
    bne $v1, $zero, .L801B1D64
     nop
    break 7
.L801B1D64:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1D7C
     lui $at, 0x8000
    bne $v0, $at, .L801B1D7C
     nop
    break 6
.L801B1D7C:
    mflo $v0
    j .L801B242C
     sh $v0, 0x24($a1)
.L801B1D88:
    lui $a0, %hi(camera_other_point)
    lw $a0, %lo(camera_other_point)($a0)
    lui $a2, %hi(camera_moved_point)
    lw $a2, %lo(camera_moved_point)($a2)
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
    lui $v1, %hi(camera_moved_point)
    lw $v1, %lo(camera_moved_point)($v1)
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
    jal ReadHadesCameraLength
     addiu $a0, $s0, 0xC
    lui $a1, %hi(camera_moved_point)
    lw $a1, %lo(camera_moved_point)($a1)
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
    bne $v1, $zero, .L801B1ED0
     nop
    break 7
.L801B1ED0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1EE8
     lui $at, 0x8000
    bne $v0, $at, .L801B1EE8
     nop
    break 6
.L801B1EE8:
    mflo $v0
    lh $a0, 0x12($a1)
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1F18
     nop
    break 7
.L801B1F18:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1F30
     lui $at, 0x8000
    bne $v0, $at, .L801B1F30
     nop
    break 6
.L801B1F30:
    mflo $v0
    lh $a0, 0x14($a1)
    sh $v0, 0x22($a1)
    lhu $v0, 0x4($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1F60
     nop
    break 7
.L801B1F60:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1F78
     lui $at, 0x8000
    bne $v0, $at, .L801B1F78
     nop
    break 6
.L801B1F78:
    mflo $v0
    lui $a0, %hi(camera_other_point)
    lw $a0, %lo(camera_other_point)($a0)
    sh $v0, 0x24($a1)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B1FF8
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
    j .L801B2014
     addu $v0, $v0, $v1
.L801B1FF8:
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x0($s2)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x2($s2)
    lhu $v0, 0x14($a0)
.L801B2014:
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
    lui $a0, %hi(camera_moved_point)
    lw $a0, %lo(camera_moved_point)($a0)
    nop
    lw $a1, 0x4($a0)
    lh $v1, 0x2($a0)
    subu $v0, $v0, $a1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B20C0
     nop
    break 7
.L801B20C0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B20D8
     lui $at, 0x8000
    bne $v0, $at, .L801B20D8
     nop
    break 6
.L801B20D8:
    mflo $v0
    j .L801B242C
     sw $v0, 0x8($a0)
.L801B20E4:
    jal ReadHadesCameraLength
     addiu $a0, $s0, 0xC
    lui $a1, %hi(camera_moved_point)
    lw $a1, %lo(camera_moved_point)($a1)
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
    bne $v0, $zero, .L801B21A0
     nop
    break 7
.L801B21A0:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B21B8
     lui $at, 0x8000
    bne $v1, $at, .L801B21B8
     nop
    break 6
.L801B21B8:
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
    bne $v1, $zero, .L801B2200
     nop
    break 7
.L801B2200:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2218
     lui $at, 0x8000
    bne $v0, $at, .L801B2218
     nop
    break 6
.L801B2218:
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
    bne $v1, $zero, .L801B2260
     nop
    break 7
.L801B2260:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2278
     lui $at, 0x8000
    bne $v0, $at, .L801B2278
     nop
    break 6
.L801B2278:
    mflo $v0
    j .L801B242C
     sh $v0, 0x1C($a1)
.L801B2284:
    jal ReadHadesCameraLength
     addiu $a0, $s0, 0xC
    lui $a0, %hi(camera_moved_point)
    lw $a0, %lo(camera_moved_point)($a0)
    nop
    sh $v0, 0x2($a0)
    lw $a1, 0xC($s0)
    nop
    addiu $v0, $a1, 0x2
    sw $v0, 0xC($s0)
    lh $v0, 0x2($a0)
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B22C4
     nop
    break 7
.L801B22C4:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B22DC
     lui $at, 0x8000
    bne $v1, $at, .L801B22DC
     nop
    break 6
.L801B22DC:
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
    j .L801B242C
     sh $v0, 0x24($a0)
.L801B2378:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lui $v1, %hi(camera_moved_point)
    lw $v1, %lo(camera_moved_point)($v1)
    lhu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L801B23AC
     sh $v0, 0xC($v1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0xC($v1)
.L801B23AC:
    lw $a0, 0xC($s0)
    lui $v1, %hi(camera_moved_point)
    lw $v1, %lo(camera_moved_point)($v1)
    addiu $v0, $a0, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($a0)
    j .L801B242C
     sh $v0, 0xE($v1)
.L801B23CC:
    lui $v1, %hi(camera_moved_point)
    lw $v1, %lo(camera_moved_point)($v1)
    addiu $v0, $zero, -0x1
    j .L801B242C
     sh $v0, 0xC($v1)
.L801B23E0:
    jal ReadHadesCameraLength
     addiu $a0, $s0, 0xC
    lui $v1, %hi(camera_moved_point)
    lw $v1, %lo(camera_moved_point)($v1)
    j .L801B242C
     sh $v0, 0x2($v1)
.L801B23F8:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v0, 0x0($v0)
    nop
    lui $at, %hi(battleViewDistance)
    sh $v0, %lo(battleViewDistance)($at)
    j .L801B242C
     nop
.L801B2420:
    addiu $v0, $zero, -0x1
    j .L801B2AF8
     sh $v0, 0x0($s0)
.L801B242C:
    lui $v0, %hi(D_801F11E2)
    lh $v0, %lo(D_801F11E2)($v0)
    nop
    beq $v0, $zero, .L801B1B78
     nop
    lui $v0, %hi(D_801F120E)
    lh $v0, %lo(D_801F120E)($v0)
    nop
    beq $v0, $zero, .L801B1B78
     nop
    addu $s2, $zero, $zero
    lui $v0, %hi(hades_camera_eye)
    addiu $v0, $v0, %lo(hades_camera_eye)
    lui $at, %hi(camera_moved_point)
    sw $v0, %lo(camera_moved_point)($at)
    lui $v0, %hi(camera_aim)
    addiu $v0, $v0, %lo(camera_aim)
    lui $at, %hi(camera_other_point)
    sw $v0, %lo(camera_other_point)($at)
.L801B2478:
    lui $v0, %hi(camera_moved_point)
    lw $v0, %lo(camera_moved_point)($v0)
    nop
    lh $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801B26D8
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0028)
    addiu $at, $at, %lo(D_801B0028)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B24B4:
    lui $a0, %hi(camera_moved_point)
    lw $a0, %lo(camera_moved_point)($a0)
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
.L801B24F0:
    lui $a0, %hi(camera_moved_point)
    lw $a0, %lo(camera_moved_point)($a0)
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
    j .L801B26D4
     sh $v0, 0x12($a0)
.L801B252C:
    lui $a1, %hi(camera_moved_point)
    lw $a1, %lo(camera_moved_point)($a1)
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
    lui $a2, %hi(camera_other_point)
    lw $a2, %lo(camera_other_point)($a2)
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
    lui $a0, %hi(camera_moved_point)
    lw $a0, %lo(camera_moved_point)($a0)
    lh $v1, 0x0($s1)
    lw $v0, 0x4($a0)
    nop
    mult $v1, $v0
    lui $a1, %hi(camera_other_point)
    lw $a1, %lo(camera_other_point)($a1)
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
    j .L801B26D4
     subu $v1, $v1, $v0
.L801B2648:
    lui $v0, %hi(camera_moved_point)
    lw $v0, %lo(camera_moved_point)($v0)
    nop
    lw $a0, 0x4($v0)
    lw $v1, 0x8($v0)
    lh $a1, 0x28($v0)
    addu $a0, $a0, $v1
    jal EaseHadesCamera
     sw $a0, 0x4($v0)
    lui $a0, %hi(camera_moved_point)
    lw $a0, %lo(camera_moved_point)($a0)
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
.L801B26D4:
    sh $v1, 0x14($a0)
.L801B26D8:
    addiu $s2, $s2, 0x1
    lui $a0, %hi(camera_moved_point)
    lw $a0, %lo(camera_moved_point)($a0)
    lui $v0, %hi(camera_aim)
    addiu $v0, $v0, %lo(camera_aim)
    lui $at, %hi(camera_moved_point)
    sw $v0, %lo(camera_moved_point)($at)
    lui $v0, %hi(hades_camera_eye)
    addiu $v0, $v0, %lo(hades_camera_eye)
    lui $at, %hi(camera_other_point)
    sw $v0, %lo(camera_other_point)($at)
    lhu $v1, 0x2($a0)
    slti $v0, $s2, 0x2
    addiu $v1, $v1, -0x1
    bne $v0, $zero, .L801B2478
     sh $v1, 0x2($a0)
.L801B2718:
    lw $a0, 0x10($s0)
    nop
    beq $a0, $zero, .L801B2A70
     ori $v0, $zero, 0x9
    lui $s2, %hi(hades_camera_eye)
    addiu $s2, $s2, %lo(hades_camera_eye)
    lh $v1, 0x0($s2)
    nop
    beq $v1, $v0, .L801B28DC
     nop
    jal SetRotMatrix
     addiu $s3, $zero, -0x1
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
    lui $v0, %hi(D_801F11EC)
    lh $v0, %lo(D_801F11EC)($v0)
    nop
    bne $v0, $s3, .L801B27A0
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
    j .L801B28DC
     nop
.L801B27A0:
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801F11EE)
    lh $a1, %lo(D_801F11EE)($a1)
    nop
    beq $a1, $s3, .L801B27D4
     nop
    lui $a0, %hi(D_801F11EC)
    lh $a0, %lo(D_801F11EC)($a0)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    j .L801B2884
     nop
.L801B27D4:
    lui $a0, %hi(D_801F11EC)
    lh $a0, %lo(D_801F11EC)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801F11EC)
    lh $a0, %lo(D_801F11EC)($a0)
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
    lui $a0, %hi(D_801F11EC)
    lh $a0, %lo(D_801F11EC)($a0)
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
.L801B2884:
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
.L801B28DC:
    lui $a0, %hi(camera_aim)
    addiu $a0, $a0, %lo(camera_aim)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L801B2AF8
     addiu $s0, $zero, -0x1
    lui $v0, %hi(D_801F1218)
    lh $v0, %lo(D_801F1218)($v0)
    nop
    bne $v0, $s0, .L801B2940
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
    j .L801B2AF8
     nop
.L801B2940:
    addiu $a0, $a0, 0x10
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801F121A)
    lh $a1, %lo(D_801F121A)($a1)
    nop
    beq $a1, $s0, .L801B2978
     nop
    lui $a0, %hi(D_801F1218)
    lh $a0, %lo(D_801F1218)($a0)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    j .L801B2A28
     nop
.L801B2978:
    lui $a0, %hi(D_801F1218)
    lh $a0, %lo(D_801F1218)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801F1218)
    lh $a0, %lo(D_801F1218)($a0)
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
    lui $a0, %hi(D_801F1218)
    lh $a0, %lo(D_801F1218)($a0)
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
.L801B2A28:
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
    j .L801B2AF8
     nop
.L801B2A70:
    lui $v0, %hi(hades_camera_eye)
    lh $v0, %lo(hades_camera_eye)($v0)
    ori $a2, $zero, 0x9
    beq $v0, $a2, .L801B2AB4
     nop
    lui $a1, %hi(D_801F11F0)
    addiu $a1, $a1, %lo(D_801F11F0)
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
.L801B2AB4:
    lui $v0, %hi(camera_aim)
    lh $v0, %lo(camera_aim)($v0)
    nop
    beq $v0, $a2, .L801B2AF8
     nop
    lui $a1, %hi(D_801F121C)
    addiu $a1, $a1, %lo(D_801F121C)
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
.L801B2AF8:
    lw $ra, 0x12C($sp)
    lw $s4, 0x128($sp)
    lw $s3, 0x124($sp)
    lw $s2, 0x120($sp)
    lw $s1, 0x11C($sp)
    lw $s0, 0x118($sp)
    addiu $sp, $sp, 0x130
    jr $ra
     nop

# @table m_hades 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B23E0
    .word .L801B1C1C
    .word .L801B1C74
    .word .L801B1D88
    .word .L801B20E4
    .word .L801B2284
    .word .L801B2378
    .word .L801B23CC
    .word .L801B23F8
    .word .L801B23E0

# @table m_hades 801B0028 D_801B0028
.section .rodata.D_801B0028, "a", @progbits
.globl D_801B0028
D_801B0028:
    .word .L801B26D8
    .word .L801B26D8
    .word .L801B24F0
    .word .L801B252C
    .word .L801B24B4
    .word .L801B2648
