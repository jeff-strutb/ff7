# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gospel 801B01C8 RunGreatGospelCamera
# WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
# HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the point looked at and
#      sets its mode, its frames and what the mode needs. Then both points make one step: straight, with a growing speed, along a sine, or at a
#      changing distance from the other point. A soft move takes the sine as often as its script says. The places go out through the parent
#      matrix and may be added to an actor's place or bone. Without a parent matrix they go out as they are. An unknown command ends the task at
#      once. 256 bytes of its stack are never used.
# Entry: nothing; the running task holds the script. Exit: the camera's two places.
.section .text.RunGreatGospelCamera, "ax", @progbits
.globl RunGreatGospelCamera
RunGreatGospelCamera:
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
    bne $v0, $zero, .L801B0E08
     sw $s3, 0x12C($sp)
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0AE4
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801E0928)
    sh $v0, %lo(D_801E0928)($at)
    lui $at, %hi(D_801E0954)
    sh $v0, %lo(D_801E0954)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801E091E)
    sh $zero, %lo(D_801E091E)($at)
    lui $at, %hi(D_801E094A)
    sh $zero, %lo(D_801E094A)($at)
    j .L801B0AE4
     sh $v0, 0x2($s1)
.L801B0258:
    lw $v0, 0xC($s1)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s1)
    lhu $v1, 0x0($v0)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801B029C
     nop
    lui $v0, %hi(gospel_camera_eye)
    addiu $v0, $v0, %lo(gospel_camera_eye)
    lui $at, %hi(gospel_camera_point)
    sw $v0, %lo(gospel_camera_point)($at)
    lui $v0, %hi(gospel_camera_focus)
    addiu $v0, $v0, %lo(gospel_camera_focus)
    j .L801B02B4
     nop
.L801B029C:
    lui $v0, %hi(gospel_camera_focus)
    addiu $v0, $v0, %lo(gospel_camera_focus)
    lui $at, %hi(gospel_camera_point)
    sw $v0, %lo(gospel_camera_point)($at)
    lui $v0, %hi(gospel_camera_eye)
    addiu $v0, $v0, %lo(gospel_camera_eye)
.L801B02B4:
    lui $at, %hi(gospel_camera_other_point)
    sw $v0, %lo(gospel_camera_other_point)($at)
    lui $v0, %hi(gospel_camera_point)
    lw $v0, %lo(gospel_camera_point)($v0)
    andi $v1, $v1, 0xFF3F
    sh $v1, 0x0($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sltiu $v0, $v1, 0x9
    beq $v0, $zero, .L801B0AD8
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B02FC:
    lw $v1, 0xC($s1)
    lui $a0, %hi(gospel_camera_point)
    lw $a0, %lo(gospel_camera_point)($a0)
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
    j .L801B0AE4
     sh $v0, 0x14($a0)
.L801B0354:
    jal ReadGreatGospelFrames
     addiu $a0, $s1, 0xC
    lui $a1, %hi(gospel_camera_point)
    lw $a1, %lo(gospel_camera_point)($a1)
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
    bne $v1, $zero, .L801B039C
     nop
    break 7
.L801B039C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B03B4
     lui $at, 0x8000
    bne $v0, $at, .L801B03B4
     nop
    break 6
.L801B03B4:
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
    bne $v1, $zero, .L801B03F0
     nop
    break 7
.L801B03F0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0408
     lui $at, 0x8000
    bne $v0, $at, .L801B0408
     nop
    break 6
.L801B0408:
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
    bne $v1, $zero, .L801B0444
     nop
    break 7
.L801B0444:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B045C
     lui $at, 0x8000
    bne $v0, $at, .L801B045C
     nop
    break 6
.L801B045C:
    mflo $v0
    j .L801B0AE4
     sh $v0, 0x24($a1)
.L801B0468:
    lui $a0, %hi(gospel_camera_other_point)
    lw $a0, %lo(gospel_camera_other_point)($a0)
    lui $a2, %hi(gospel_camera_point)
    lw $a2, %lo(gospel_camera_point)($a2)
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
    lui $v1, %hi(gospel_camera_point)
    lw $v1, %lo(gospel_camera_point)($v1)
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
    jal ReadGreatGospelFrames
     addiu $a0, $s1, 0xC
    lui $a1, %hi(gospel_camera_point)
    lw $a1, %lo(gospel_camera_point)($a1)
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
    bne $v1, $zero, .L801B05B0
     nop
    break 7
.L801B05B0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B05C8
     lui $at, 0x8000
    bne $v0, $at, .L801B05C8
     nop
    break 6
.L801B05C8:
    mflo $v0
    lh $a0, 0x12($a1)
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s2)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B05F8
     nop
    break 7
.L801B05F8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0610
     lui $at, 0x8000
    bne $v0, $at, .L801B0610
     nop
    break 6
.L801B0610:
    mflo $v0
    lh $a0, 0x14($a1)
    sh $v0, 0x22($a1)
    lhu $v0, 0x4($s2)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0640
     nop
    break 7
.L801B0640:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0658
     lui $at, 0x8000
    bne $v0, $at, .L801B0658
     nop
    break 6
.L801B0658:
    mflo $v0
    lui $a0, %hi(gospel_camera_other_point)
    lw $a0, %lo(gospel_camera_other_point)($a0)
    sh $v0, 0x24($a1)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B06D8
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
    j .L801B06F4
     addu $v0, $v0, $v1
.L801B06D8:
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x0($s0)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x2($s0)
    lhu $v0, 0x14($a0)
.L801B06F4:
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
    lui $a0, %hi(gospel_camera_point)
    lw $a0, %lo(gospel_camera_point)($a0)
    nop
    lw $a1, 0x4($a0)
    lh $v1, 0x2($a0)
    subu $v0, $v0, $a1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B07A0
     nop
    break 7
.L801B07A0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B07B8
     lui $at, 0x8000
    bne $v0, $at, .L801B07B8
     nop
    break 6
.L801B07B8:
    mflo $v0
    j .L801B0AE4
     sw $v0, 0x8($a0)
.L801B07C4:
    jal ReadGreatGospelFrames
     addiu $a0, $s1, 0xC
    lui $a1, %hi(gospel_camera_point)
    lw $a1, %lo(gospel_camera_point)($a1)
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
    bne $v1, $zero, .L801B08E0
     nop
    break 7
.L801B08E0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B08F8
     lui $at, 0x8000
    bne $v0, $at, .L801B08F8
     nop
    break 6
.L801B08F8:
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
    bne $v1, $zero, .L801B0940
     nop
    break 7
.L801B0940:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0958
     lui $at, 0x8000
    bne $v0, $at, .L801B0958
     nop
    break 6
.L801B0958:
    mflo $v0
    j .L801B0AE4
     sh $v0, 0x1C($a1)
.L801B0964:
    jal ReadGreatGospelFrames
     addiu $a0, $s1, 0xC
    lui $a0, %hi(gospel_camera_point)
    lw $a0, %lo(gospel_camera_point)($a0)
    nop
    sh $v0, 0x2($a0)
    lw $a1, 0xC($s1)
    nop
    addiu $v0, $a1, 0x2
    sw $v0, 0xC($s1)
    lh $v0, 0x2($a0)
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B09A4
     nop
    break 7
.L801B09A4:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B09BC
     lui $at, 0x8000
    bne $v1, $at, .L801B09BC
     nop
    break 6
.L801B09BC:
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
    j .L801B0AE4
     sh $v0, 0x24($a0)
.L801B0A58:
    lw $v0, 0xC($s1)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s1)
    lui $v1, %hi(gospel_camera_point)
    lw $v1, %lo(gospel_camera_point)($v1)
    lhu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L801B0A8C
     sh $v0, 0xC($v1)
    lhu $v0, 0x14($s1)
    nop
    sh $v0, 0xC($v1)
.L801B0A8C:
    lw $a0, 0xC($s1)
    lui $v1, %hi(gospel_camera_point)
    lw $v1, %lo(gospel_camera_point)($v1)
    addiu $v0, $a0, 0x2
    sw $v0, 0xC($s1)
    lhu $v0, 0x0($a0)
    j .L801B0AE4
     sh $v0, 0xE($v1)
.L801B0AAC:
    lui $v1, %hi(gospel_camera_point)
    lw $v1, %lo(gospel_camera_point)($v1)
    addiu $v0, $zero, -0x1
    j .L801B0AE4
     sh $v0, 0xC($v1)
.L801B0AC0:
    jal ReadGreatGospelFrames
     addiu $a0, $s1, 0xC
    lui $v1, %hi(gospel_camera_point)
    lw $v1, %lo(gospel_camera_point)($v1)
    j .L801B0AE4
     sh $v0, 0x2($v1)
.L801B0AD8:
    addiu $v0, $zero, -0x1
    j .L801B11E8
     sh $v0, 0x0($s1)
.L801B0AE4:
    lui $v0, %hi(D_801E091E)
    lh $v0, %lo(D_801E091E)($v0)
    nop
    beq $v0, $zero, .L801B0258
     nop
    lui $v0, %hi(D_801E094A)
    lh $v0, %lo(D_801E094A)($v0)
    nop
    beq $v0, $zero, .L801B0258
     addu $s3, $zero, $zero
    lui $v0, %hi(gospel_camera_eye)
    addiu $v0, $v0, %lo(gospel_camera_eye)
    lui $at, %hi(gospel_camera_point)
    sw $v0, %lo(gospel_camera_point)($at)
    lui $v0, %hi(gospel_camera_focus)
    addiu $v0, $v0, %lo(gospel_camera_focus)
    lui $at, %hi(gospel_camera_other_point)
    sw $v0, %lo(gospel_camera_other_point)($at)
.L801B0B2C:
    lui $v0, %hi(gospel_camera_point)
    lw $v0, %lo(gospel_camera_point)($v0)
    nop
    lh $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801B0DC8
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0028)
    addiu $at, $at, %lo(D_801B0028)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B0B68:
    lui $a0, %hi(gospel_camera_point)
    lw $a0, %lo(gospel_camera_point)($a0)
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
.L801B0BA4:
    lui $a0, %hi(gospel_camera_point)
    lw $a0, %lo(gospel_camera_point)($a0)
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
    j .L801B0DC4
     sh $v0, 0x12($a0)
.L801B0BE0:
    lui $a1, %hi(gospel_camera_point)
    lw $a1, %lo(gospel_camera_point)($a1)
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
    lui $a2, %hi(gospel_camera_other_point)
    lw $a2, %lo(gospel_camera_other_point)($a2)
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
    lui $a0, %hi(gospel_camera_point)
    lw $a0, %lo(gospel_camera_point)($a0)
    lh $v1, 0x0($s2)
    lw $v0, 0x4($a0)
    nop
    mult $v1, $v0
    lui $a1, %hi(gospel_camera_other_point)
    lw $a1, %lo(gospel_camera_other_point)($a1)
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
    j .L801B0DC4
     subu $v1, $v1, $v0
.L801B0CFC:
    lui $v1, %hi(gospel_camera_point)
    lw $v1, %lo(gospel_camera_point)($v1)
    nop
    lw $v0, 0x4($v1)
    lw $a0, 0x8($v1)
    addu $s0, $zero, $zero
    addu $v0, $v0, $a0
    lh $a0, 0x28($v1)
    addu $a2, $v0, $zero
    blez $a0, .L801B0D5C
     sw $a2, 0x4($v1)
.L801B0D28:
    bgez $a2, .L801B0D34
     addu $a0, $a2, $zero
    addiu $a0, $a2, 0x3
.L801B0D34:
    jal rsin
     sra $a0, $a0, 2
    lui $v1, %hi(gospel_camera_point)
    lw $v1, %lo(gospel_camera_point)($v1)
    addu $a2, $v0, $zero
    lh $v0, 0x28($v1)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B0D28
     nop
.L801B0D5C:
    lui $a0, %hi(gospel_camera_point)
    lw $a0, %lo(gospel_camera_point)($a0)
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
.L801B0DC4:
    sh $v1, 0x14($a0)
.L801B0DC8:
    addiu $s3, $s3, 0x1
    lui $a0, %hi(gospel_camera_point)
    lw $a0, %lo(gospel_camera_point)($a0)
    lui $v0, %hi(gospel_camera_focus)
    addiu $v0, $v0, %lo(gospel_camera_focus)
    lui $at, %hi(gospel_camera_point)
    sw $v0, %lo(gospel_camera_point)($at)
    lui $v0, %hi(gospel_camera_eye)
    addiu $v0, $v0, %lo(gospel_camera_eye)
    lui $at, %hi(gospel_camera_other_point)
    sw $v0, %lo(gospel_camera_other_point)($at)
    lhu $v1, 0x2($a0)
    slti $v0, $s3, 0x2
    addiu $v1, $v1, -0x1
    bne $v0, $zero, .L801B0B2C
     sh $v1, 0x2($a0)
.L801B0E08:
    lw $a0, 0x10($s1)
    nop
    beq $a0, $zero, .L801B1160
     ori $v0, $zero, 0x8
    lui $s0, %hi(gospel_camera_eye)
    addiu $s0, $s0, %lo(gospel_camera_eye)
    lh $v1, 0x0($s0)
    nop
    beq $v1, $v0, .L801B0FCC
     nop
    jal SetRotMatrix
     addiu $s3, $zero, -0x1
    lw $a0, 0x10($s1)
    jal SetTransMatrix
     nop
    lui $v0, %hi(D_801E0928)
    lh $v0, %lo(D_801E0928)($v0)
    nop
    bne $v0, $s3, .L801B0E90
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
    j .L801B0FCC
     nop
.L801B0E90:
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801E092A)
    lh $a1, %lo(D_801E092A)($a1)
    nop
    beq $a1, $s3, .L801B0EC4
     nop
    lui $a0, %hi(D_801E0928)
    lh $a0, %lo(D_801E0928)($a0)
    jal GetActorBonePosition
     addu $a2, $s2, $zero
    j .L801B0F74
     nop
.L801B0EC4:
    lui $a0, %hi(D_801E0928)
    lh $a0, %lo(D_801E0928)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801E0928)
    lh $a0, %lo(D_801E0928)($a0)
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
    lui $a0, %hi(D_801E0928)
    lh $a0, %lo(D_801E0928)($a0)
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
.L801B0F74:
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
.L801B0FCC:
    lui $a0, %hi(gospel_camera_focus)
    addiu $a0, $a0, %lo(gospel_camera_focus)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x8
    beq $v1, $v0, .L801B11E8
     addiu $s0, $zero, -0x1
    lui $v0, %hi(D_801E0954)
    lh $v0, %lo(D_801E0954)($v0)
    nop
    bne $v0, $s0, .L801B1030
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
    j .L801B11E8
     nop
.L801B1030:
    addiu $a0, $a0, 0x10
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801E0956)
    lh $a1, %lo(D_801E0956)($a1)
    nop
    beq $a1, $s0, .L801B1068
     nop
    lui $a0, %hi(D_801E0954)
    lh $a0, %lo(D_801E0954)($a0)
    jal GetActorBonePosition
     addu $a2, $s2, $zero
    j .L801B1118
     nop
.L801B1068:
    lui $a0, %hi(D_801E0954)
    lh $a0, %lo(D_801E0954)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801E0954)
    lh $a0, %lo(D_801E0954)($a0)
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
    lui $a0, %hi(D_801E0954)
    lh $a0, %lo(D_801E0954)($a0)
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
.L801B1118:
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
    j .L801B11E8
     nop
.L801B1160:
    lui $v0, %hi(gospel_camera_eye)
    lh $v0, %lo(gospel_camera_eye)($v0)
    ori $a2, $zero, 0x8
    beq $v0, $a2, .L801B11A4
     nop
    lui $a1, %hi(D_801E092C)
    addiu $a1, $a1, %lo(D_801E092C)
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
.L801B11A4:
    lui $v0, %hi(gospel_camera_focus)
    lh $v0, %lo(gospel_camera_focus)($v0)
    nop
    beq $v0, $a2, .L801B11E8
     nop
    lui $a1, %hi(D_801E0958)
    addiu $a1, $a1, %lo(D_801E0958)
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
.L801B11E8:
    lw $ra, 0x134($sp)
    lw $s4, 0x130($sp)
    lw $s3, 0x12C($sp)
    lw $s2, 0x128($sp)
    lw $s1, 0x124($sp)
    lw $s0, 0x120($sp)
    addiu $sp, $sp, 0x138
    jr $ra
     nop

# @table m_gospel 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B0AC0
    .word .L801B02FC
    .word .L801B0354
    .word .L801B0468
    .word .L801B07C4
    .word .L801B0964
    .word .L801B0A58
    .word .L801B0AAC
    .word .L801B0AC0

# @table m_gospel 801B0028 D_801B0028
.section .rodata.D_801B0028, "a", @progbits
.globl D_801B0028
D_801B0028:
    .word .L801B0DC8
    .word .L801B0DC8
    .word .L801B0BA4
    .word .L801B0BE0
    .word .L801B0B68
    .word .L801B0CFC
