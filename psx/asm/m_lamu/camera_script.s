# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lamu 801B009C RunRamuhCamera
# WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
# HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
#      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
#      with a growing speed, along a sine, or at a changing distance from the other point. The places
#      go out through the parent matrix and may be added to an actor's place or bone. Without a parent
#      matrix they go out as they are. An unknown command ends the task at once. 256 bytes of its stack are never used.
# Entry: nothing; the running task holds the script. Exit: the camera's two places.
.section .text.RunRamuhCamera, "ax", @progbits
.globl RunRamuhCamera
RunRamuhCamera:
    addiu $sp, $sp, -0x130
    sw $s1, 0x11C($sp)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x8
    sw $s4, 0x128($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s2, 0x120($sp)
    sw $s0, 0x118($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s2, 0x1F80
    sw $ra, 0x12C($sp)
    bne $v0, $zero, .L801B1008
     sw $s3, 0x124($sp)
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B09A0
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801E7DCC)
    sh $v0, %lo(D_801E7DCC)($at)
    lui $at, %hi(D_801E7DF4)
    sh $v0, %lo(D_801E7DF4)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801E7DC2)
    sh $zero, %lo(D_801E7DC2)($at)
    lui $at, %hi(D_801E7DEA)
    sh $zero, %lo(D_801E7DEA)($at)
    j .L801B09A0
     sh $v0, 0x2($s0)
.L801B012C:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v1, 0x0($v0)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801B0170
     nop
    lui $v0, %hi(ramuh_camera_eye)
    addiu $v0, $v0, %lo(ramuh_camera_eye)
    lui $at, %hi(ramuh_camera_current)
    sw $v0, %lo(ramuh_camera_current)($at)
    lui $v0, %hi(ramuh_camera_aim)
    addiu $v0, $v0, %lo(ramuh_camera_aim)
    j .L801B0188
     nop
.L801B0170:
    lui $v0, %hi(ramuh_camera_aim)
    addiu $v0, $v0, %lo(ramuh_camera_aim)
    lui $at, %hi(ramuh_camera_current)
    sw $v0, %lo(ramuh_camera_current)($at)
    lui $v0, %hi(ramuh_camera_eye)
    addiu $v0, $v0, %lo(ramuh_camera_eye)
.L801B0188:
    lui $at, %hi(ramuh_camera_other)
    sw $v0, %lo(ramuh_camera_other)($at)
    lui $v0, %hi(ramuh_camera_current)
    lw $v0, %lo(ramuh_camera_current)($v0)
    andi $v1, $v1, 0xFF3F
    sh $v1, 0x0($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L801B0994
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B01D0:
    jal ReadRamuhCameraFrames
     addiu $a0, $s0, 0xC
    lui $v1, %hi(ramuh_camera_current)
    lw $v1, %lo(ramuh_camera_current)($v1)
    j .L801B09A0
     sh $v0, 0x2($v1)
.L801B01E8:
    lw $v1, 0xC($s0)
    lui $a0, %hi(ramuh_camera_current)
    lw $a0, %lo(ramuh_camera_current)($a0)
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
    j .L801B09A0
     sh $v0, 0x14($a0)
.L801B0240:
    jal ReadRamuhCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(ramuh_camera_current)
    lw $a1, %lo(ramuh_camera_current)($a1)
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
    bne $v1, $zero, .L801B0288
     nop
    break 7
.L801B0288:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B02A0
     lui $at, 0x8000
    bne $v0, $at, .L801B02A0
     nop
    break 6
.L801B02A0:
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
    bne $v1, $zero, .L801B02DC
     nop
    break 7
.L801B02DC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B02F4
     lui $at, 0x8000
    bne $v0, $at, .L801B02F4
     nop
    break 6
.L801B02F4:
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
    bne $v1, $zero, .L801B0330
     nop
    break 7
.L801B0330:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0348
     lui $at, 0x8000
    bne $v0, $at, .L801B0348
     nop
    break 6
.L801B0348:
    mflo $v0
    j .L801B09A0
     sh $v0, 0x24($a1)
.L801B0354:
    lui $a0, %hi(ramuh_camera_other)
    lw $a0, %lo(ramuh_camera_other)($a0)
    lui $a2, %hi(ramuh_camera_current)
    lw $a2, %lo(ramuh_camera_current)($a2)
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
    lui $v1, %hi(ramuh_camera_current)
    lw $v1, %lo(ramuh_camera_current)($v1)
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
    jal ReadRamuhCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(ramuh_camera_current)
    lw $a1, %lo(ramuh_camera_current)($a1)
    nop
    sh $v0, 0x2($a1)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x0($s2)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x2($s2)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x4($s2)
    lh $v0, 0x0($s2)
    lh $a0, 0x10($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B049C
     nop
    break 7
.L801B049C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B04B4
     lui $at, 0x8000
    bne $v0, $at, .L801B04B4
     nop
    break 6
.L801B04B4:
    mflo $v0
    lh $a0, 0x12($a1)
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s2)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B04E4
     nop
    break 7
.L801B04E4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B04FC
     lui $at, 0x8000
    bne $v0, $at, .L801B04FC
     nop
    break 6
.L801B04FC:
    mflo $v0
    lh $a0, 0x14($a1)
    sh $v0, 0x22($a1)
    lhu $v0, 0x4($s2)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B052C
     nop
    break 7
.L801B052C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0544
     lui $at, 0x8000
    bne $v0, $at, .L801B0544
     nop
    break 6
.L801B0544:
    mflo $v0
    lui $a0, %hi(ramuh_camera_other)
    lw $a0, %lo(ramuh_camera_other)($a0)
    sh $v0, 0x24($a1)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B05C4
     nop
    lhu $v1, 0x20($a0)
    lhu $v0, 0x2($a0)
    nop
    mult $v1, $v0
    lhu $v0, 0x10($a0)
    mflo $v1
    addu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    lhu $v1, 0x22($a0)
    lhu $v0, 0x2($a0)
    nop
    mult $v1, $v0
    lhu $v0, 0x12($a0)
    mflo $v1
    addu $v0, $v0, $v1
    sh $v0, 0x2($s1)
    lhu $v1, 0x24($a0)
    lhu $v0, 0x2($a0)
    nop
    mult $v1, $v0
    lhu $v0, 0x14($a0)
    mflo $v1
    j .L801B05E0
     addu $v0, $v0, $v1
.L801B05C4:
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x0($s1)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x2($s1)
    lhu $v0, 0x14($a0)
.L801B05E0:
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x0($s2)
    lhu $v1, 0x0($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s2)
    lh $v0, 0x0($s2)
    nop
    mult $v0, $v0
    lhu $v1, 0x2($s1)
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
    lhu $v0, 0x4($s1)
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
    lui $a0, %hi(ramuh_camera_current)
    lw $a0, %lo(ramuh_camera_current)($a0)
    nop
    lw $a1, 0x4($a0)
    lh $v1, 0x2($a0)
    subu $v0, $v0, $a1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B068C
     nop
    break 7
.L801B068C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B06A4
     lui $at, 0x8000
    bne $v0, $at, .L801B06A4
     nop
    break 6
.L801B06A4:
    mflo $v0
    j .L801B09A0
     sw $v0, 0x8($a0)
.L801B06B0:
    jal ReadRamuhCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(ramuh_camera_current)
    lw $a1, %lo(ramuh_camera_current)($a1)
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
    sh $v0, 0x0($s2)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($v1)
    lhu $v1, 0x12($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($s2)
    lw $v1, 0xC($s0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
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
    bne $v0, $zero, .L801B076C
     nop
    break 7
.L801B076C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0784
     lui $at, 0x8000
    bne $v1, $at, .L801B0784
     nop
    break 6
.L801B0784:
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
    bne $v1, $zero, .L801B07CC
     nop
    break 7
.L801B07CC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B07E4
     lui $at, 0x8000
    bne $v0, $at, .L801B07E4
     nop
    break 6
.L801B07E4:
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
    bne $v1, $zero, .L801B082C
     nop
    break 7
.L801B082C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0844
     lui $at, 0x8000
    bne $v0, $at, .L801B0844
     nop
    break 6
.L801B0844:
    mflo $v0
    j .L801B09A0
     sh $v0, 0x1C($a1)
.L801B0850:
    jal ReadRamuhCameraFrames
     addiu $a0, $s0, 0xC
    lui $a0, %hi(ramuh_camera_current)
    lw $a0, %lo(ramuh_camera_current)($a0)
    nop
    sh $v0, 0x2($a0)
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
    lhu $a1, 0x12($a0)
    lhu $a2, 0x14($a0)
    lhu $v0, 0x10($a0)
    sw $zero, 0x4($a0)
    sh $a1, 0x1A($a0)
    sh $a2, 0x1C($a0)
    sh $v0, 0x18($a0)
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
    j .L801B09A0
     sh $v0, 0x24($a0)
.L801B092C:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lui $v1, %hi(ramuh_camera_current)
    lw $v1, %lo(ramuh_camera_current)($v1)
    lhu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L801B0960
     sh $v0, 0xC($v1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0xC($v1)
.L801B0960:
    lw $a0, 0xC($s0)
    lui $v1, %hi(ramuh_camera_current)
    lw $v1, %lo(ramuh_camera_current)($v1)
    addiu $v0, $a0, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($a0)
    j .L801B09A0
     sh $v0, 0xE($v1)
.L801B0980:
    lui $v1, %hi(ramuh_camera_current)
    lw $v1, %lo(ramuh_camera_current)($v1)
    addiu $v0, $zero, -0x1
    j .L801B09A0
     sh $v0, 0xC($v1)
.L801B0994:
    addiu $v0, $zero, -0x1
    j .L801B1008
     sh $v0, 0x0($s0)
.L801B09A0:
    lui $v0, %hi(D_801E7DC2)
    lh $v0, %lo(D_801E7DC2)($v0)
    nop
    beq $v0, $zero, .L801B012C
     nop
    lui $v0, %hi(D_801E7DEA)
    lh $v0, %lo(D_801E7DEA)($v0)
    nop
    beq $v0, $zero, .L801B012C
     addu $s3, $zero, $zero
    lui $v0, %hi(ramuh_camera_eye)
    addiu $v0, $v0, %lo(ramuh_camera_eye)
    lui $at, %hi(ramuh_camera_current)
    sw $v0, %lo(ramuh_camera_current)($at)
    lui $v0, %hi(ramuh_camera_aim)
    addiu $v0, $v0, %lo(ramuh_camera_aim)
    lui $at, %hi(ramuh_camera_other)
    sw $v0, %lo(ramuh_camera_other)($at)
.L801B09E8:
    lui $v0, %hi(ramuh_camera_current)
    lw $v0, %lo(ramuh_camera_current)($v0)
    nop
    lh $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801B0C70
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0020)
    addiu $at, $at, %lo(D_801B0020)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B0A24:
    lui $a0, %hi(ramuh_camera_current)
    lw $a0, %lo(ramuh_camera_current)($a0)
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
.L801B0A60:
    lui $a0, %hi(ramuh_camera_current)
    lw $a0, %lo(ramuh_camera_current)($a0)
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
    j .L801B0C6C
     sh $v0, 0x12($a0)
.L801B0A9C:
    lui $a1, %hi(ramuh_camera_current)
    lw $a1, %lo(ramuh_camera_current)($a1)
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
    lui $a2, %hi(ramuh_camera_other)
    lw $a2, %lo(ramuh_camera_other)($a2)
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
    lui $a0, %hi(ramuh_camera_current)
    lw $a0, %lo(ramuh_camera_current)($a0)
    lh $v1, 0x0($s2)
    lw $v0, 0x4($a0)
    nop
    mult $v1, $v0
    lui $a1, %hi(ramuh_camera_other)
    lw $a1, %lo(ramuh_camera_other)($a1)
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
    j .L801B0C6C
     subu $v1, $v1, $v0
.L801B0BB8:
    lui $v0, %hi(ramuh_camera_current)
    lw $v0, %lo(ramuh_camera_current)($v0)
    nop
    lw $v1, 0x4($v0)
    lw $a0, 0x8($v0)
    nop
    addu $v1, $v1, $a0
    addu $a2, $v1, $zero
    addu $a0, $a2, $zero
    bgez $a2, .L801B0BE8
     sw $a2, 0x4($v0)
    addiu $a0, $a2, 0x3
.L801B0BE8:
    jal rsin
     sra $a0, $a0, 2
    bgez $v0, .L801B0BFC
     nop
    addiu $v0, $v0, 0x3
.L801B0BFC:
    jal rsin
     sra $a0, $v0, 2
    lui $a0, %hi(ramuh_camera_current)
    lw $a0, %lo(ramuh_camera_current)($a0)
    nop
    lh $v1, 0x20($a0)
    addu $a2, $v0, $zero
    mult $v1, $a2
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
.L801B0C6C:
    sh $v1, 0x14($a0)
.L801B0C70:
    addiu $s3, $s3, 0x1
    lui $v1, %hi(ramuh_camera_current)
    lw $v1, %lo(ramuh_camera_current)($v1)
    lui $a2, %hi(ramuh_camera_aim)
    addiu $a2, $a2, %lo(ramuh_camera_aim)
    lhu $v0, 0x2($v1)
    lui $s1, %hi(ramuh_camera_eye)
    addiu $s1, $s1, %lo(ramuh_camera_eye)
    lui $at, %hi(ramuh_camera_current)
    sw $a2, %lo(ramuh_camera_current)($at)
    lui $at, %hi(ramuh_camera_other)
    sw $s1, %lo(ramuh_camera_other)($at)
    addiu $v0, $v0, -0x1
    sh $v0, 0x2($v1)
    slti $v0, $s3, 0x2
    bne $v0, $zero, .L801B09E8
     nop
    lw $a0, 0x10($s0)
    nop
    beq $a0, $zero, .L801B0FB8
     nop
    jal SetRotMatrix
     addiu $s3, $zero, -0x1
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
    lh $v0, 0xC($s1)
    nop
    bne $v0, $s3, .L801B0D20
     addiu $a0, $s1, 0x10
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
    j .L801B0E4C
     nop
.L801B0D20:
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801E7DCE)
    lh $a1, %lo(D_801E7DCE)($a1)
    nop
    beq $a1, $s3, .L801B0D50
     nop
    lh $a0, 0xC($s1)
    jal GetActorBonePosition
     addu $a2, $s2, $zero
    j .L801B0DF4
     nop
.L801B0D50:
    lh $a0, 0xC($s1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lh $a0, 0xC($s1)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, 0x0($s2)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lh $a0, 0xC($s1)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s2)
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
    sh $v0, 0x4($s2)
.L801B0DF4:
    lhu $v0, 0x0($s4)
    lhu $v1, 0x0($s2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(camera_eye)
    sh $v0, %lo(camera_eye)($at)
    lhu $v0, 0x4($s4)
    lhu $a0, 0x2($s2)
    lhu $v1, 0x8($s4)
    lhu $a1, 0x4($s2)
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
.L801B0E4C:
    lui $s0, %hi(D_801E7DF4)
    addiu $s0, $s0, %lo(D_801E7DF4)
    lh $v0, 0x0($s0)
    addiu $s1, $zero, -0x1
    bne $v0, $s1, .L801B0E9C
     addiu $a0, $s0, 0x4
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
    j .L801B1008
     nop
.L801B0E9C:
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801E7DF6)
    lh $a1, %lo(D_801E7DF6)($a1)
    nop
    beq $a1, $s1, .L801B0ECC
     nop
    lh $a0, 0x0($s0)
    jal GetActorBonePosition
     addu $a2, $s2, $zero
    j .L801B0F70
     nop
.L801B0ECC:
    lh $a0, 0x0($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lh $a0, 0x0($s0)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, 0x0($s2)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lh $a0, 0x0($s0)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s2)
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
    sh $v0, 0x4($s2)
.L801B0F70:
    lhu $v0, 0x0($s4)
    lhu $v1, 0x0($s2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(camera_target)
    sh $v0, %lo(camera_target)($at)
    lhu $v0, 0x4($s4)
    lhu $a0, 0x2($s2)
    lhu $v1, 0x8($s4)
    lhu $a1, 0x4($s2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_801031EA)
    sh $v0, %lo(D_801031EA)($at)
    lui $at, %hi(D_801031EC)
    sh $v1, %lo(D_801031EC)($at)
    j .L801B1008
     nop
.L801B0FB8:
    lui $a1, %hi(camera_eye)
    addiu $a1, $a1, %lo(camera_eye)
    lwl $v0, 0x13($s1)
    lwr $v0, 0x10($s1)
    lwl $v1, 0x17($s1)
    lwr $v1, 0x14($s1)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lui $a1, %hi(camera_target)
    addiu $a1, $a1, %lo(camera_target)
    lwl $v0, 0x13($a2)
    lwr $v0, 0x10($a2)
    lwl $v1, 0x17($a2)
    lwr $v1, 0x14($a2)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
.L801B1008:
    lw $ra, 0x12C($sp)
    lw $s4, 0x128($sp)
    lw $s3, 0x124($sp)
    lw $s2, 0x120($sp)
    lw $s1, 0x11C($sp)
    lw $s0, 0x118($sp)
    addiu $sp, $sp, 0x130
    jr $ra
     nop

# @table m_lamu 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B01D0
    .word .L801B01E8
    .word .L801B0240
    .word .L801B0354
    .word .L801B06B0
    .word .L801B0850
    .word .L801B092C
    .word .L801B0980

# @table m_lamu 801B0020 D_801B0020
.section .rodata.D_801B0020, "a", @progbits
.globl D_801B0020
D_801B0020:
    .word .L801B0C70
    .word .L801B0C70
    .word .L801B0A60
    .word .L801B0A9C
    .word .L801B0A24
    .word .L801B0BB8
