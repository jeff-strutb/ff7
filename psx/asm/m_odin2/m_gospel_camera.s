# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_odin2 801B00A4 RunOdinSwordCamera
# WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
# HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the point looked at and
#      sets its mode, its frames and what the mode needs. Then both points make one step: straight, with a growing speed, along a sine, or at a
#      changing distance from the other point. A soft move takes the sine as often as its script says. The places go out through the parent
#      matrix and may be added to an actor's place or bone. Without a parent matrix they go out as they are. An unknown command ends the task at
#      once. 256 bytes of its stack are never used.
# Entry: nothing; the running task holds the script. Exit: the camera's two places.
.section .text.RunOdinSwordCamera, "ax", @progbits
.globl RunOdinSwordCamera
RunOdinSwordCamera:
    addiu $sp, $sp, -0x138
    sw $s0, 0x120($sp)
    lui $s0, 0x1F80
    ori $s0, $s0, 0x8
    sw $s4, 0x130($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s2, 0x128($sp)
    sw $s1, 0x124($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s2, %hi(D_1F800004)
    sw $ra, 0x134($sp)
    bne $v0, $zero, .L801B0CE4
     sw $s3, 0x12C($sp)
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B09C0
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801F1DCC)
    sh $v0, %lo(D_801F1DCC)($at)
    lui $at, %hi(D_801F1DF8)
    sh $v0, %lo(D_801F1DF8)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801F1DC2)
    sh $zero, %lo(D_801F1DC2)($at)
    lui $at, %hi(D_801F1DEE)
    sh $zero, %lo(D_801F1DEE)($at)
    j .L801B09C0
     sh $v0, 0x2($s1)
.L801B0134:
    lw $v0, 0xC($s1)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s1)
    lhu $v1, 0x0($v0)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801B0178
     nop
    lui $v0, %hi(odin_sword_camera_eye)
    addiu $v0, $v0, %lo(odin_sword_camera_eye)
    lui $at, %hi(odin_sword_camera_point)
    sw $v0, %lo(odin_sword_camera_point)($at)
    lui $v0, %hi(odin_sword_camera_look_at)
    addiu $v0, $v0, %lo(odin_sword_camera_look_at)
    j .L801B0190
     nop
.L801B0178:
    lui $v0, %hi(odin_sword_camera_look_at)
    addiu $v0, $v0, %lo(odin_sword_camera_look_at)
    lui $at, %hi(odin_sword_camera_point)
    sw $v0, %lo(odin_sword_camera_point)($at)
    lui $v0, %hi(odin_sword_camera_eye)
    addiu $v0, $v0, %lo(odin_sword_camera_eye)
.L801B0190:
    lui $at, %hi(odin_sword_camera_other_point)
    sw $v0, %lo(odin_sword_camera_other_point)($at)
    lui $v0, %hi(odin_sword_camera_point)
    lw $v0, %lo(odin_sword_camera_point)($v0)
    andi $v1, $v1, 0xFF3F
    sh $v1, 0x0($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sltiu $v0, $v1, 0x9
    beq $v0, $zero, .L801B09B4
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B01D8:
    lw $v1, 0xC($s1)
    lui $a0, %hi(odin_sword_camera_point)
    lw $a0, %lo(odin_sword_camera_point)($a0)
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s1)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x10($a0)
    lw $v1, 0xC($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s1)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x12($a0)
    lw $v1, 0xC($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s1)
    lhu $v0, 0x0($v1)
    j .L801B09C0
     sh $v0, 0x14($a0)
.L801B0230:
    jal ReadOdinSwordCameraFrames
     addiu $a0, $s1, 0xC
    lui $a1, %hi(odin_sword_camera_point)
    lw $a1, %lo(odin_sword_camera_point)($a1)
    nop
    sh $v0, 0x2($a1)
    lw $v1, 0xC($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s1)
    lh $v0, 0x0($v1)
    lh $a0, 0x10($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0278
     nop
    break 7
.L801B0278:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0290
     lui $at, 0x8000
    bne $v0, $at, .L801B0290
     nop
    break 6
.L801B0290:
    mflo $v0
    nop
    sh $v0, 0x20($a1)
    lw $v1, 0xC($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s1)
    lh $v0, 0x0($v1)
    lh $a0, 0x12($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B02CC
     nop
    break 7
.L801B02CC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B02E4
     lui $at, 0x8000
    bne $v0, $at, .L801B02E4
     nop
    break 6
.L801B02E4:
    mflo $v0
    nop
    sh $v0, 0x22($a1)
    lw $v1, 0xC($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s1)
    lh $v0, 0x0($v1)
    lh $a0, 0x14($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0320
     nop
    break 7
.L801B0320:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0338
     lui $at, 0x8000
    bne $v0, $at, .L801B0338
     nop
    break 6
.L801B0338:
    mflo $v0
    j .L801B09C0
     sh $v0, 0x24($a1)
.L801B0344:
    lui $a0, %hi(odin_sword_camera_other_point)
    lw $a0, %lo(odin_sword_camera_other_point)($a0)
    lui $a2, %hi(odin_sword_camera_point)
    lw $a2, %lo(odin_sword_camera_point)($a2)
    lhu $v0, 0x10($a0)
    lhu $v1, 0x10($a2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s2)
    lh $v0, 0x0($s2)
    nop
    mult $v0, $v0
    lhu $v1, 0x12($a2)
    lhu $v0, 0x12($a0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($s2)
    lhu $v0, 0x2($s2)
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
    sh $v1, 0x4($s2)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $v1, %hi(odin_sword_camera_point)
    lw $v1, %lo(odin_sword_camera_point)($v1)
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
    jal ReadOdinSwordCameraFrames
     addiu $a0, $s1, 0xC
    lui $a1, %hi(odin_sword_camera_point)
    lw $a1, %lo(odin_sword_camera_point)($a1)
    nop
    sh $v0, 0x2($a1)
    lw $v1, 0xC($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s1)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x0($s2)
    lw $v1, 0xC($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s1)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x2($s2)
    lw $v1, 0xC($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s1)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x4($s2)
    lh $v0, 0x0($s2)
    lh $a0, 0x10($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B048C
     nop
    break 7
.L801B048C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B04A4
     lui $at, 0x8000
    bne $v0, $at, .L801B04A4
     nop
    break 6
.L801B04A4:
    mflo $v0
    lh $a0, 0x12($a1)
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s2)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B04D4
     nop
    break 7
.L801B04D4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B04EC
     lui $at, 0x8000
    bne $v0, $at, .L801B04EC
     nop
    break 6
.L801B04EC:
    mflo $v0
    lh $a0, 0x14($a1)
    sh $v0, 0x22($a1)
    lhu $v0, 0x4($s2)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B051C
     nop
    break 7
.L801B051C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0534
     lui $at, 0x8000
    bne $v0, $at, .L801B0534
     nop
    break 6
.L801B0534:
    mflo $v0
    lui $a0, %hi(odin_sword_camera_other_point)
    lw $a0, %lo(odin_sword_camera_other_point)($a0)
    sh $v0, 0x24($a1)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B05B4
     nop
    lhu $v1, 0x20($a0)
    lhu $v0, 0x2($a0)
    nop
    mult $v1, $v0
    lhu $v0, 0x10($a0)
    mflo $v1
    addu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lhu $v1, 0x22($a0)
    lhu $v0, 0x2($a0)
    nop
    mult $v1, $v0
    lhu $v0, 0x12($a0)
    mflo $v1
    addu $v0, $v0, $v1
    sh $v0, 0x2($s0)
    lhu $v1, 0x24($a0)
    lhu $v0, 0x2($a0)
    nop
    mult $v1, $v0
    lhu $v0, 0x14($a0)
    mflo $v1
    j .L801B05D0
     addu $v0, $v0, $v1
.L801B05B4:
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x0($s0)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x2($s0)
    lhu $v0, 0x14($a0)
.L801B05D0:
    nop
    sh $v0, 0x4($s0)
    lhu $v0, 0x0($s2)
    lhu $v1, 0x0($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s2)
    lh $v0, 0x0($s2)
    nop
    mult $v0, $v0
    lhu $v1, 0x2($s0)
    lhu $v0, 0x2($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($s2)
    lhu $v0, 0x2($s2)
    mflo $a1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    lhu $v1, 0x4($s2)
    lhu $v0, 0x4($s0)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x4($s2)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $a0, %hi(odin_sword_camera_point)
    lw $a0, %lo(odin_sword_camera_point)($a0)
    nop
    lw $a1, 0x4($a0)
    lh $v1, 0x2($a0)
    subu $v0, $v0, $a1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B067C
     nop
    break 7
.L801B067C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0694
     lui $at, 0x8000
    bne $v0, $at, .L801B0694
     nop
    break 6
.L801B0694:
    mflo $v0
    j .L801B09C0
     sw $v0, 0x8($a0)
.L801B06A0:
    jal ReadOdinSwordCameraFrames
     addiu $a0, $s1, 0xC
    lui $a1, %hi(odin_sword_camera_point)
    lw $a1, %lo(odin_sword_camera_point)($a1)
    nop
    sh $v0, 0x2($a1)
    lw $v1, 0xC($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s1)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x10($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s2)
    lw $v1, 0xC($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s1)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x12($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($s2)
    lw $v1, 0xC($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s1)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x14($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lh $v1, 0x20($a1)
    lh $v0, 0x2($a1)
    nop
    mult $v1, $v0
    mflo $a0
    mult $v0, $v0
    lh $v1, 0x0($s2)
    mflo $v0
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B075C
     nop
    break 7
.L801B075C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0774
     lui $at, 0x8000
    bne $v1, $at, .L801B0774
     nop
    break 6
.L801B0774:
    mflo $v1
    lh $a0, 0x22($a1)
    lh $v0, 0x2($a1)
    nop
    mult $a0, $v0
    mflo $a0
    mult $v0, $v0
    sh $v1, 0x18($a1)
    lhu $v0, 0x2($s2)
    mflo $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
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
    lh $a0, 0x24($a1)
    lh $v1, 0x2($a1)
    nop
    mult $a0, $v1
    mflo $a0
    mult $v1, $v1
    sh $v0, 0x1A($a1)
    lhu $v0, 0x4($s2)
    mflo $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B081C
     nop
    break 7
.L801B081C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0834
     lui $at, 0x8000
    bne $v0, $at, .L801B0834
     nop
    break 6
.L801B0834:
    mflo $v0
    j .L801B09C0
     sh $v0, 0x1C($a1)
.L801B0840:
    jal ReadOdinSwordCameraFrames
     addiu $a0, $s1, 0xC
    lui $a0, %hi(odin_sword_camera_point)
    lw $a0, %lo(odin_sword_camera_point)($a0)
    nop
    sh $v0, 0x2($a0)
    lw $a1, 0xC($s1)
    nop
    addiu $v0, $a1, 0x2
    sw $v0, 0xC($s1)
    lh $v0, 0x2($a0)
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B0880
     nop
    break 7
.L801B0880:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0898
     lui $at, 0x8000
    bne $v1, $at, .L801B0898
     nop
    break 6
.L801B0898:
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
    lw $v1, 0xC($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s1)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x10($a0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x20($a0)
    lw $v1, 0xC($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s1)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x12($a0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x22($a0)
    lw $v1, 0xC($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s1)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x14($a0)
    nop
    subu $v0, $v0, $v1
    j .L801B09C0
     sh $v0, 0x24($a0)
.L801B0934:
    lw $v0, 0xC($s1)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s1)
    lui $v1, %hi(odin_sword_camera_point)
    lw $v1, %lo(odin_sword_camera_point)($v1)
    lhu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L801B0968
     sh $v0, 0xC($v1)
    lhu $v0, 0x14($s1)
    nop
    sh $v0, 0xC($v1)
.L801B0968:
    lw $a0, 0xC($s1)
    lui $v1, %hi(odin_sword_camera_point)
    lw $v1, %lo(odin_sword_camera_point)($v1)
    addiu $v0, $a0, 0x2
    sw $v0, 0xC($s1)
    lhu $v0, 0x0($a0)
    j .L801B09C0
     sh $v0, 0xE($v1)
.L801B0988:
    lui $v1, %hi(odin_sword_camera_point)
    lw $v1, %lo(odin_sword_camera_point)($v1)
    addiu $v0, $zero, -0x1
    j .L801B09C0
     sh $v0, 0xC($v1)
.L801B099C:
    jal ReadOdinSwordCameraFrames
     addiu $a0, $s1, 0xC
    lui $v1, %hi(odin_sword_camera_point)
    lw $v1, %lo(odin_sword_camera_point)($v1)
    j .L801B09C0
     sh $v0, 0x2($v1)
.L801B09B4:
    addiu $v0, $zero, -0x1
    j .L801B10C4
     sh $v0, 0x0($s1)
.L801B09C0:
    lui $v0, %hi(D_801F1DC2)
    lh $v0, %lo(D_801F1DC2)($v0)
    nop
    beq $v0, $zero, .L801B0134
     nop
    lui $v0, %hi(D_801F1DEE)
    lh $v0, %lo(D_801F1DEE)($v0)
    nop
    beq $v0, $zero, .L801B0134
     addu $s3, $zero, $zero
    lui $v0, %hi(odin_sword_camera_eye)
    addiu $v0, $v0, %lo(odin_sword_camera_eye)
    lui $at, %hi(odin_sword_camera_point)
    sw $v0, %lo(odin_sword_camera_point)($at)
    lui $v0, %hi(odin_sword_camera_look_at)
    addiu $v0, $v0, %lo(odin_sword_camera_look_at)
    lui $at, %hi(odin_sword_camera_other_point)
    sw $v0, %lo(odin_sword_camera_other_point)($at)
.L801B0A08:
    lui $v0, %hi(odin_sword_camera_point)
    lw $v0, %lo(odin_sword_camera_point)($v0)
    nop
    lh $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801B0CA4
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0028)
    addiu $at, $at, %lo(D_801B0028)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B0A44:
    lui $a0, %hi(odin_sword_camera_point)
    lw $a0, %lo(odin_sword_camera_point)($a0)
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
.L801B0A80:
    lui $a0, %hi(odin_sword_camera_point)
    lw $a0, %lo(odin_sword_camera_point)($a0)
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
    j .L801B0CA0
     sh $v0, 0x12($a0)
.L801B0ABC:
    lui $a1, %hi(odin_sword_camera_point)
    lw $a1, %lo(odin_sword_camera_point)($a1)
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
    lui $a2, %hi(odin_sword_camera_other_point)
    lw $a2, %lo(odin_sword_camera_other_point)($a2)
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
    addu $a1, $s2, $zero
    subu $v0, $v0, $v1
    jal VectorNormalS
     sw $v0, 0x8($s4)
    lui $a0, %hi(odin_sword_camera_point)
    lw $a0, %lo(odin_sword_camera_point)($a0)
    lh $v1, 0x0($s2)
    lw $v0, 0x4($a0)
    nop
    mult $v1, $v0
    lui $a1, %hi(odin_sword_camera_other_point)
    lw $a1, %lo(odin_sword_camera_other_point)($a1)
    nop
    lhu $v1, 0x10($a1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x10($a0)
    lhu $v0, 0x2($s2)
    lw $v1, 0x4($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v1
    lhu $v1, 0x12($a1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x12($a0)
    lhu $v0, 0x4($s2)
    lw $v1, 0x4($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $v1
    lhu $v1, 0x14($a1)
    mflo $v0
    sra $v0, $v0, 12
    j .L801B0CA0
     subu $v1, $v1, $v0
.L801B0BD8:
    lui $v1, %hi(odin_sword_camera_point)
    lw $v1, %lo(odin_sword_camera_point)($v1)
    nop
    lw $v0, 0x4($v1)
    lw $a0, 0x8($v1)
    addu $s0, $zero, $zero
    addu $v0, $v0, $a0
    lh $a0, 0x28($v1)
    addu $a2, $v0, $zero
    blez $a0, .L801B0C38
     sw $a2, 0x4($v1)
.L801B0C04:
    bgez $a2, .L801B0C10
     addu $a0, $a2, $zero
    addiu $a0, $a2, 0x3
.L801B0C10:
    jal rsin
     sra $a0, $a0, 2
    lui $v1, %hi(odin_sword_camera_point)
    lw $v1, %lo(odin_sword_camera_point)($v1)
    addu $a2, $v0, $zero
    lh $v0, 0x28($v1)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B0C04
     nop
.L801B0C38:
    lui $a0, %hi(odin_sword_camera_point)
    lw $a0, %lo(odin_sword_camera_point)($a0)
    nop
    lh $v0, 0x20($a0)
    nop
    mult $v0, $a2
    mflo $v1
    lh $v0, 0x22($a0)
    nop
    mult $v0, $a2
    mflo $a1
    lh $v0, 0x24($a0)
    nop
    mult $v0, $a2
    sra $v1, $v1, 12
    lhu $v0, 0x18($a0)
    sra $a1, $a1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lhu $v0, 0x1A($a0)
    lhu $v1, 0x1C($a0)
    addu $v0, $v0, $a1
    sh $v0, 0x12($a0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
.L801B0CA0:
    sh $v1, 0x14($a0)
.L801B0CA4:
    addiu $s3, $s3, 0x1
    lui $a0, %hi(odin_sword_camera_point)
    lw $a0, %lo(odin_sword_camera_point)($a0)
    lui $v0, %hi(odin_sword_camera_look_at)
    addiu $v0, $v0, %lo(odin_sword_camera_look_at)
    lui $at, %hi(odin_sword_camera_point)
    sw $v0, %lo(odin_sword_camera_point)($at)
    lui $v0, %hi(odin_sword_camera_eye)
    addiu $v0, $v0, %lo(odin_sword_camera_eye)
    lui $at, %hi(odin_sword_camera_other_point)
    sw $v0, %lo(odin_sword_camera_other_point)($at)
    lhu $v1, 0x2($a0)
    slti $v0, $s3, 0x2
    addiu $v1, $v1, -0x1
    bne $v0, $zero, .L801B0A08
     sh $v1, 0x2($a0)
.L801B0CE4:
    lw $a0, 0x10($s1)
    nop
    beq $a0, $zero, .L801B103C
     ori $v0, $zero, 0x8
    lui $s0, %hi(odin_sword_camera_eye)
    addiu $s0, $s0, %lo(odin_sword_camera_eye)
    lh $v1, 0x0($s0)
    nop
    beq $v1, $v0, .L801B0EA8
     nop
    jal SetRotMatrix
     addiu $s3, $zero, -0x1
    lw $a0, 0x10($s1)
    jal SetTransMatrix
     nop
    lui $v0, %hi(D_801F1DCC)
    lh $v0, %lo(D_801F1DCC)($v0)
    nop
    bne $v0, $s3, .L801B0D6C
     addiu $a0, $s0, 0x10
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
    j .L801B0EA8
     nop
.L801B0D6C:
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801F1DCE)
    lh $a1, %lo(D_801F1DCE)($a1)
    nop
    beq $a1, $s3, .L801B0DA0
     nop
    lui $a0, %hi(D_801F1DCC)
    lh $a0, %lo(D_801F1DCC)($a0)
    jal GetActorBonePosition
     addu $a2, $s2, $zero
    j .L801B0E50
     nop
.L801B0DA0:
    lui $a0, %hi(D_801F1DCC)
    lh $a0, %lo(D_801F1DCC)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801F1DCC)
    lh $a0, %lo(D_801F1DCC)($a0)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800000)($s2)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801F1DCC)
    lh $a0, %lo(D_801F1DCC)($a0)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800002)($s2)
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
    sh $v0, %lo(D_1F800004)($s2)
.L801B0E50:
    lhu $v0, 0x0($s4)
    lhu $v1, %lo(D_1F800000)($s2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(camera_eye)
    sh $v0, %lo(camera_eye)($at)
    lhu $v0, 0x4($s4)
    lhu $a0, %lo(D_1F800002)($s2)
    lhu $v1, 0x8($s4)
    lhu $a1, %lo(D_1F800004)($s2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_80158D02)
    sh $v0, %lo(D_80158D02)($at)
    lui $at, %hi(D_80158D04)
    sh $v1, %lo(D_80158D04)($at)
    lw $a0, 0x10($s1)
    jal SetRotMatrix
     nop
    lw $a0, 0x10($s1)
    jal SetTransMatrix
     nop
.L801B0EA8:
    lui $a0, %hi(odin_sword_camera_look_at)
    addiu $a0, $a0, %lo(odin_sword_camera_look_at)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x8
    beq $v1, $v0, .L801B10C4
     addiu $s0, $zero, -0x1
    lui $v0, %hi(D_801F1DF8)
    lh $v0, %lo(D_801F1DF8)($v0)
    nop
    bne $v0, $s0, .L801B0F0C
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
    j .L801B10C4
     nop
.L801B0F0C:
    addiu $a0, $a0, 0x10
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801F1DFA)
    lh $a1, %lo(D_801F1DFA)($a1)
    nop
    beq $a1, $s0, .L801B0F44
     nop
    lui $a0, %hi(D_801F1DF8)
    lh $a0, %lo(D_801F1DF8)($a0)
    jal GetActorBonePosition
     addu $a2, $s2, $zero
    j .L801B0FF4
     nop
.L801B0F44:
    lui $a0, %hi(D_801F1DF8)
    lh $a0, %lo(D_801F1DF8)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801F1DF8)
    lh $a0, %lo(D_801F1DF8)($a0)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800000)($s2)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801F1DF8)
    lh $a0, %lo(D_801F1DF8)($a0)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800002)($s2)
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
    sh $v0, %lo(D_1F800004)($s2)
.L801B0FF4:
    lhu $v0, 0x0($s4)
    lhu $v1, %lo(D_1F800000)($s2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(camera_target)
    sh $v0, %lo(camera_target)($at)
    lhu $v0, 0x4($s4)
    lhu $a0, %lo(D_1F800002)($s2)
    lhu $v1, 0x8($s4)
    lhu $a1, %lo(D_1F800004)($s2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_801031EA)
    sh $v0, %lo(D_801031EA)($at)
    lui $at, %hi(D_801031EC)
    sh $v1, %lo(D_801031EC)($at)
    j .L801B10C4
     nop
.L801B103C:
    lui $v0, %hi(odin_sword_camera_eye)
    lh $v0, %lo(odin_sword_camera_eye)($v0)
    ori $a2, $zero, 0x8
    beq $v0, $a2, .L801B1080
     nop
    lui $a1, %hi(D_801F1DD0)
    addiu $a1, $a1, %lo(D_801F1DD0)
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
.L801B1080:
    lui $v0, %hi(odin_sword_camera_look_at)
    lh $v0, %lo(odin_sword_camera_look_at)($v0)
    nop
    beq $v0, $a2, .L801B10C4
     nop
    lui $a1, %hi(D_801F1DFC)
    addiu $a1, $a1, %lo(D_801F1DFC)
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
.L801B10C4:
    lw $ra, 0x134($sp)
    lw $s4, 0x130($sp)
    lw $s3, 0x12C($sp)
    lw $s2, 0x128($sp)
    lw $s1, 0x124($sp)
    lw $s0, 0x120($sp)
    addiu $sp, $sp, 0x138
    jr $ra
     nop

# @table m_odin2 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B099C
    .word .L801B01D8
    .word .L801B0230
    .word .L801B0344
    .word .L801B06A0
    .word .L801B0840
    .word .L801B0934
    .word .L801B0988
    .word .L801B099C

# @table m_odin2 801B0028 D_801B0028
.section .rodata.D_801B0028, "a", @progbits
.globl D_801B0028
D_801B0028:
    .word .L801B0CA4
    .word .L801B0CA4
    .word .L801B0A80
    .word .L801B0ABC
    .word .L801B0A44
    .word .L801B0BD8
