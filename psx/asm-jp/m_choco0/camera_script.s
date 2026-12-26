# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_choco0 801B009C RunChocoboMogCamera
# WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
# HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
#      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
#      with a growing speed, along a sine, or at a changing distance from the other point. The places
#      go out through the parent matrix and may be added to an actor's place or bone. Without a parent
#      matrix they go out as they are. An unknown command ends the task at once. 256 bytes of its stack are never used.
# Entry: nothing; the running task holds the script. Exit: the camera's two places.
.section .text.RunChocoboMogCamera, "ax", @progbits
.globl RunChocoboMogCamera
RunChocoboMogCamera:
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
    lui $s2, %hi(D_1F800004)
    sw $ra, 0x12C($sp)
    bne $v0, $zero, .L801B0CC4
     sw $s3, 0x124($sp)
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B09B4
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801E5984)
    sh $v0, %lo(D_801E5984)($at)
    lui $at, %hi(D_801E59AC)
    sh $v0, %lo(D_801E59AC)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801E597A)
    sh $zero, %lo(D_801E597A)($at)
    lui $at, %hi(D_801E59A2)
    sh $zero, %lo(D_801E59A2)($at)
    j .L801B09B4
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
    lui $v0, %hi(chocobo_camera_eye)
    addiu $v0, $v0, %lo(chocobo_camera_eye)
    lui $at, %hi(chocobo_camera_point)
    sw $v0, %lo(chocobo_camera_point)($at)
    lui $v0, %hi(chocobo_camera_look_at)
    addiu $v0, $v0, %lo(chocobo_camera_look_at)
    j .L801B0188
     nop
.L801B0170:
    lui $v0, %hi(chocobo_camera_look_at)
    addiu $v0, $v0, %lo(chocobo_camera_look_at)
    lui $at, %hi(chocobo_camera_point)
    sw $v0, %lo(chocobo_camera_point)($at)
    lui $v0, %hi(chocobo_camera_eye)
    addiu $v0, $v0, %lo(chocobo_camera_eye)
.L801B0188:
    lui $at, %hi(chocobo_camera_other_point)
    sw $v0, %lo(chocobo_camera_other_point)($at)
    lui $v0, %hi(chocobo_camera_point)
    lw $v0, %lo(chocobo_camera_point)($v0)
    andi $v1, $v1, 0xFF3F
    sh $v1, 0x0($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L801B09A8
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addu $at, $at, $v0
    lw $v0, %lo(D_801B0000)($at)
    nop
    jr $v0
     nop
.L801B01CC:
    jal ReadChocoboMogCameraFrames
     addiu $a0, $s0, 0xC
    lui $v1, %hi(chocobo_camera_point)
    lw $v1, %lo(chocobo_camera_point)($v1)
    j .L801B09B4
     sh $v0, 0x2($v1)
.L801B01E4:
    lw $v1, 0xC($s0)
    lui $a0, %hi(chocobo_camera_point)
    lw $a0, %lo(chocobo_camera_point)($a0)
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
    j .L801B09B4
     sh $v0, 0x14($a0)
.L801B023C:
    jal ReadChocoboMogCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(chocobo_camera_point)
    lw $a1, %lo(chocobo_camera_point)($a1)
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
    bne $v1, $zero, .L801B0284
     nop
    break 7
.L801B0284:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B029C
     lui $at, 0x8000
    bne $v0, $at, .L801B029C
     nop
    break 6
.L801B029C:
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
    bne $v1, $zero, .L801B02D8
     nop
    break 7
.L801B02D8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B02F0
     lui $at, 0x8000
    bne $v0, $at, .L801B02F0
     nop
    break 6
.L801B02F0:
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
    bne $v1, $zero, .L801B032C
     nop
    break 7
.L801B032C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0344
     lui $at, 0x8000
    bne $v0, $at, .L801B0344
     nop
    break 6
.L801B0344:
    mflo $v0
    j .L801B09B4
     sh $v0, 0x24($a1)
.L801B0350:
    lui $a0, %hi(chocobo_camera_other_point)
    lw $a0, %lo(chocobo_camera_other_point)($a0)
    lui $a2, %hi(chocobo_camera_point)
    lw $a2, %lo(chocobo_camera_point)($a2)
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
    lui $v1, %hi(chocobo_camera_point)
    lw $v1, %lo(chocobo_camera_point)($v1)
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
    jal ReadChocoboMogCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(chocobo_camera_point)
    lw $a1, %lo(chocobo_camera_point)($a1)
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
    bne $v1, $zero, .L801B0498
     nop
    break 7
.L801B0498:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B04B0
     lui $at, 0x8000
    bne $v0, $at, .L801B04B0
     nop
    break 6
.L801B04B0:
    mflo $v0
    lh $a0, 0x12($a1)
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s2)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B04E0
     nop
    break 7
.L801B04E0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B04F8
     lui $at, 0x8000
    bne $v0, $at, .L801B04F8
     nop
    break 6
.L801B04F8:
    mflo $v0
    lh $a0, 0x14($a1)
    sh $v0, 0x22($a1)
    lhu $v0, 0x4($s2)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0528
     nop
    break 7
.L801B0528:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0540
     lui $at, 0x8000
    bne $v0, $at, .L801B0540
     nop
    break 6
.L801B0540:
    mflo $v0
    lui $a0, %hi(chocobo_camera_other_point)
    lw $a0, %lo(chocobo_camera_other_point)($a0)
    sh $v0, 0x24($a1)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B05C0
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
    j .L801B05DC
     addu $v0, $v0, $v1
.L801B05C0:
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x0($s1)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x2($s1)
    lhu $v0, 0x14($a0)
.L801B05DC:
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
    lui $a0, %hi(chocobo_camera_point)
    lw $a0, %lo(chocobo_camera_point)($a0)
    nop
    lw $a1, 0x4($a0)
    lh $v1, 0x2($a0)
    subu $v0, $v0, $a1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0688
     nop
    break 7
.L801B0688:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B06A0
     lui $at, 0x8000
    bne $v0, $at, .L801B06A0
     nop
    break 6
.L801B06A0:
    mflo $v0
    j .L801B09B4
     sw $v0, 0x8($a0)
.L801B06AC:
    jal ReadChocoboMogCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(chocobo_camera_point)
    lw $a1, %lo(chocobo_camera_point)($a1)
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
    nop
    nop
    mult $v0, $v0
    lh $v1, 0x0($s2)
    mflo $v0
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B0770
     nop
    break 7
.L801B0770:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0788
     lui $at, 0x8000
    bne $v1, $at, .L801B0788
     nop
    break 6
.L801B0788:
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
    lhu $v0, 0x2($s2)
    mflo $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B07D8
     nop
    break 7
.L801B07D8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B07F0
     lui $at, 0x8000
    bne $v0, $at, .L801B07F0
     nop
    break 6
.L801B07F0:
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
    lhu $v0, 0x4($s2)
    mflo $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0840
     nop
    break 7
.L801B0840:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0858
     lui $at, 0x8000
    bne $v0, $at, .L801B0858
     nop
    break 6
.L801B0858:
    mflo $v0
    j .L801B09B4
     sh $v0, 0x1C($a1)
.L801B0864:
    jal ReadChocoboMogCameraFrames
     addiu $a0, $s0, 0xC
    lui $a0, %hi(chocobo_camera_point)
    lw $a0, %lo(chocobo_camera_point)($a0)
    nop
    sh $v0, 0x2($a0)
    lh $v0, 0x2($a0)
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B0894
     nop
    break 7
.L801B0894:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B08AC
     lui $at, 0x8000
    bne $v1, $at, .L801B08AC
     nop
    break 6
.L801B08AC:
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
    j .L801B09B4
     sh $v0, 0x24($a0)
.L801B0940:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lui $v1, %hi(chocobo_camera_point)
    lw $v1, %lo(chocobo_camera_point)($v1)
    lhu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L801B0974
     sh $v0, 0xC($v1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0xC($v1)
.L801B0974:
    lw $a0, 0xC($s0)
    lui $v1, %hi(chocobo_camera_point)
    lw $v1, %lo(chocobo_camera_point)($v1)
    addiu $v0, $a0, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($a0)
    j .L801B09B4
     sh $v0, 0xE($v1)
.L801B0994:
    lui $v1, %hi(chocobo_camera_point)
    lw $v1, %lo(chocobo_camera_point)($v1)
    addiu $v0, $zero, -0x1
    j .L801B09B4
     sh $v0, 0xC($v1)
.L801B09A8:
    addiu $v0, $zero, -0x1
    j .L801B1018
     sh $v0, 0x0($s0)
.L801B09B4:
    lui $v0, %hi(D_801E597A)
    lh $v0, %lo(D_801E597A)($v0)
    nop
    beq $v0, $zero, .L801B012C
     nop
    lui $v0, %hi(D_801E59A2)
    lh $v0, %lo(D_801E59A2)($v0)
    nop
    beq $v0, $zero, .L801B012C
     nop
    addu $s1, $zero, $zero
    lui $v0, %hi(chocobo_camera_eye)
    addiu $v0, $v0, %lo(chocobo_camera_eye)
    lui $at, %hi(chocobo_camera_point)
    sw $v0, %lo(chocobo_camera_point)($at)
    lui $v0, %hi(chocobo_camera_look_at)
    addiu $v0, $v0, %lo(chocobo_camera_look_at)
    lui $at, %hi(chocobo_camera_other_point)
    sw $v0, %lo(chocobo_camera_other_point)($at)
.L801B0A00:
    lui $v0, %hi(chocobo_camera_point)
    lw $v0, %lo(chocobo_camera_point)($v0)
    nop
    lh $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801B0C84
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0020)
    addu $at, $at, $v0
    lw $v0, %lo(D_801B0020)($at)
    nop
    jr $v0
     nop
.L801B0A38:
    lui $a0, %hi(chocobo_camera_point)
    lw $a0, %lo(chocobo_camera_point)($a0)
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
.L801B0A74:
    lui $a0, %hi(chocobo_camera_point)
    lw $a0, %lo(chocobo_camera_point)($a0)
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
    j .L801B0C80
     sh $v0, 0x12($a0)
.L801B0AB0:
    lui $a1, %hi(chocobo_camera_point)
    lw $a1, %lo(chocobo_camera_point)($a1)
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
    lui $a2, %hi(chocobo_camera_other_point)
    lw $a2, %lo(chocobo_camera_other_point)($a2)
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
    lui $a0, %hi(chocobo_camera_point)
    lw $a0, %lo(chocobo_camera_point)($a0)
    lh $v1, 0x0($s2)
    lw $v0, 0x4($a0)
    nop
    mult $v1, $v0
    lui $a1, %hi(chocobo_camera_other_point)
    lw $a1, %lo(chocobo_camera_other_point)($a1)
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
    j .L801B0C80
     subu $v1, $v1, $v0
.L801B0BCC:
    lui $v0, %hi(chocobo_camera_point)
    lw $v0, %lo(chocobo_camera_point)($v0)
    nop
    lw $v1, 0x4($v0)
    lw $a0, 0x8($v0)
    nop
    addu $v1, $v1, $a0
    addu $a2, $v1, $zero
    addu $a0, $a2, $zero
    bgez $a2, .L801B0BFC
     sw $a2, 0x4($v0)
    addiu $a0, $a2, 0x3
.L801B0BFC:
    jal rsin
     sra $a0, $a0, 2
    bgez $v0, .L801B0C10
     nop
    addiu $v0, $v0, 0x3
.L801B0C10:
    jal rsin
     sra $a0, $v0, 2
    lui $a0, %hi(chocobo_camera_point)
    lw $a0, %lo(chocobo_camera_point)($a0)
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
.L801B0C80:
    sh $v1, 0x14($a0)
.L801B0C84:
    addiu $s1, $s1, 0x1
    lui $a0, %hi(chocobo_camera_point)
    lw $a0, %lo(chocobo_camera_point)($a0)
    lui $v0, %hi(chocobo_camera_look_at)
    addiu $v0, $v0, %lo(chocobo_camera_look_at)
    lui $at, %hi(chocobo_camera_point)
    sw $v0, %lo(chocobo_camera_point)($at)
    lui $v0, %hi(chocobo_camera_eye)
    addiu $v0, $v0, %lo(chocobo_camera_eye)
    lui $at, %hi(chocobo_camera_other_point)
    sw $v0, %lo(chocobo_camera_other_point)($at)
    lhu $v1, 0x2($a0)
    slti $v0, $s1, 0x2
    addiu $v1, $v1, -0x1
    bne $v0, $zero, .L801B0A00
     sh $v1, 0x2($a0)
.L801B0CC4:
    lw $a0, 0x10($s0)
    nop
    beq $a0, $zero, .L801B0FB8
     nop
    jal SetRotMatrix
     addiu $s3, $zero, -0x1
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
    lui $s1, %hi(D_801E5984)
    addiu $s1, $s1, %lo(D_801E5984)
    lh $v0, 0x0($s1)
    nop
    bne $v0, $s3, .L801B0D38
     addiu $a0, $s1, 0x4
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
    j .L801B0E58
     nop
.L801B0D38:
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801E5986)
    lh $a1, %lo(D_801E5986)($a1)
    nop
    beq $a1, $s3, .L801B0D68
     nop
    lh $a0, 0x0($s1)
    jal GetActorBonePosition
     addu $a2, $s2, $zero
    j .L801B0E00
     nop
.L801B0D68:
    lh $a0, 0x0($s1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lh $a0, 0x0($s1)
    lui $at, %hi(D_80151E48)
    addu $at, $at, $v0
    lhu $v0, %lo(D_80151E48)($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800000)($s2)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lh $a0, 0x0($s1)
    lui $at, %hi(D_80151E4A)
    addu $at, $at, $v0
    lhu $v0, %lo(D_80151E4A)($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800002)($s2)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E4C)
    addu $at, $at, $v0
    lhu $v0, %lo(D_80151E4C)($at)
    nop
    sh $v0, %lo(D_1F800004)($s2)
.L801B0E00:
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
.L801B0E58:
    lui $s0, %hi(D_801E59AC)
    addiu $s0, $s0, %lo(D_801E59AC)
    lh $v0, 0x0($s0)
    addiu $s1, $zero, -0x1
    bne $v0, $s1, .L801B0EA8
     addiu $a0, $s0, 0x4
    addu $a1, $s4, $zero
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
    j .L801B1018
     nop
.L801B0EA8:
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801E59AE)
    lh $a1, %lo(D_801E59AE)($a1)
    nop
    beq $a1, $s1, .L801B0ED8
     nop
    lh $a0, 0x0($s0)
    jal GetActorBonePosition
     addu $a2, $s2, $zero
    j .L801B0F70
     nop
.L801B0ED8:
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
    lui $at, %hi(D_80151E48)
    addu $at, $at, $v0
    lhu $v0, %lo(D_80151E48)($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800000)($s2)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lh $a0, 0x0($s0)
    lui $at, %hi(D_80151E4A)
    addu $at, $at, $v0
    lhu $v0, %lo(D_80151E4A)($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, %lo(D_1F800002)($s2)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E4C)
    addu $at, $at, $v0
    lhu $v0, %lo(D_80151E4C)($at)
    nop
    sh $v0, %lo(D_1F800004)($s2)
.L801B0F70:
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
    lui $at, %hi(D_801035E6)
    sh $v0, %lo(D_801035E6)($at)
    lui $at, %hi(D_801035E8)
    sh $v1, %lo(D_801035E8)($at)
    j .L801B1018
     nop
.L801B0FB8:
    lui $a1, %hi(D_801E5988)
    addiu $a1, $a1, %lo(D_801E5988)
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
    lui $a1, %hi(D_801E59B0)
    addiu $a1, $a1, %lo(D_801E59B0)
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
.L801B1018:
    lw $ra, 0x12C($sp)
    lw $s4, 0x128($sp)
    lw $s3, 0x124($sp)
    lw $s2, 0x120($sp)
    lw $s1, 0x11C($sp)
    lw $s0, 0x118($sp)
    addiu $sp, $sp, 0x130
    jr $ra
     nop

# @table m_choco0 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B01CC
    .word .L801B01E4
    .word .L801B023C
    .word .L801B0350
    .word .L801B06AC
    .word .L801B0864
    .word .L801B0940
    .word .L801B0994

# @table m_choco0 801B0020 D_801B0020
.section .rodata.D_801B0020, "a", @progbits
.globl D_801B0020
D_801B0020:
    .word .L801B0C84
    .word .L801B0C84
    .word .L801B0A74
    .word .L801B0AB0
    .word .L801B0A38
    .word .L801B0BCC
