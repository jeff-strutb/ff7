# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_siva 801B02C4 RunShivaCameraScript
# WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
# HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
#      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
#      with a growing speed, softly, or at a changing distance from the other point. The places go out through the parent
#      matrix and may be added to an actor's place or bone. Without a parent matrix they go out as they are. A script may
#      also set how far away the screen is. An unknown command ends the task at once. 256 bytes of its stack are never used.
# Entry: nothing; the running task holds the script. Exit: the camera's two places.
.section .text.RunShivaCameraScript, "ax", @progbits
.globl RunShivaCameraScript
RunShivaCameraScript:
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
    bne $v0, $zero, .L801B0F00
     sw $s3, 0x124($sp)
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B0C18
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801F03A0)
    sh $v0, %lo(D_801F03A0)($at)
    lui $at, %hi(D_801F03CC)
    sh $v0, %lo(D_801F03CC)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801F0396)
    sh $zero, %lo(D_801F0396)($at)
    lui $at, %hi(D_801F03C2)
    sh $zero, %lo(D_801F03C2)($at)
    j .L801B0C18
     sh $v0, 0x2($s0)
.L801B0354:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v1, 0x0($v0)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801B0398
     nop
    lui $v0, %hi(shiva_camera_eye)
    addiu $v0, $v0, %lo(shiva_camera_eye)
    lui $at, %hi(shiva_camera_current)
    sw $v0, %lo(shiva_camera_current)($at)
    lui $v0, %hi(shiva_camera_aim)
    addiu $v0, $v0, %lo(shiva_camera_aim)
    j .L801B03B0
     nop
.L801B0398:
    lui $v0, %hi(shiva_camera_aim)
    addiu $v0, $v0, %lo(shiva_camera_aim)
    lui $at, %hi(shiva_camera_current)
    sw $v0, %lo(shiva_camera_current)($at)
    lui $v0, %hi(shiva_camera_eye)
    addiu $v0, $v0, %lo(shiva_camera_eye)
.L801B03B0:
    lui $at, %hi(shiva_camera_other)
    sw $v0, %lo(shiva_camera_other)($at)
    lui $v0, %hi(shiva_camera_current)
    lw $v0, %lo(shiva_camera_current)($v0)
    andi $v1, $v1, 0xFF3F
    sh $v1, 0x0($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sltiu $v0, $v1, 0xA
    beq $v0, $zero, .L801B0C0C
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addu $at, $at, $v0
    lw $v0, %lo(D_801B0000)($at)
    nop
    jr $v0
     nop
.L801B03F4:
    lw $v1, 0xC($s0)
    lui $a0, %hi(shiva_camera_current)
    lw $a0, %lo(shiva_camera_current)($a0)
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
    j .L801B0C18
     sh $v0, 0x14($a0)
.L801B044C:
    jal ReadShivaCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(shiva_camera_current)
    lw $a1, %lo(shiva_camera_current)($a1)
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
    bne $v1, $zero, .L801B0494
     nop
    break 7
.L801B0494:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B04AC
     lui $at, 0x8000
    bne $v0, $at, .L801B04AC
     nop
    break 6
.L801B04AC:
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
    bne $v1, $zero, .L801B04E8
     nop
    break 7
.L801B04E8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0500
     lui $at, 0x8000
    bne $v0, $at, .L801B0500
     nop
    break 6
.L801B0500:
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
    bne $v1, $zero, .L801B053C
     nop
    break 7
.L801B053C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0554
     lui $at, 0x8000
    bne $v0, $at, .L801B0554
     nop
    break 6
.L801B0554:
    mflo $v0
    j .L801B0C18
     sh $v0, 0x24($a1)
.L801B0560:
    lui $a0, %hi(shiva_camera_other)
    lw $a0, %lo(shiva_camera_other)($a0)
    lui $a2, %hi(shiva_camera_current)
    lw $a2, %lo(shiva_camera_current)($a2)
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
    lui $v1, %hi(shiva_camera_current)
    lw $v1, %lo(shiva_camera_current)($v1)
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
    jal ReadShivaCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(shiva_camera_current)
    lw $a1, %lo(shiva_camera_current)($a1)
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
    bne $v1, $zero, .L801B06A8
     nop
    break 7
.L801B06A8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B06C0
     lui $at, 0x8000
    bne $v0, $at, .L801B06C0
     nop
    break 6
.L801B06C0:
    mflo $v0
    lh $a0, 0x12($a1)
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B06F0
     nop
    break 7
.L801B06F0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0708
     lui $at, 0x8000
    bne $v0, $at, .L801B0708
     nop
    break 6
.L801B0708:
    mflo $v0
    lh $a0, 0x14($a1)
    sh $v0, 0x22($a1)
    lhu $v0, 0x4($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0738
     nop
    break 7
.L801B0738:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0750
     lui $at, 0x8000
    bne $v0, $at, .L801B0750
     nop
    break 6
.L801B0750:
    mflo $v0
    lui $a0, %hi(shiva_camera_other)
    lw $a0, %lo(shiva_camera_other)($a0)
    sh $v0, 0x24($a1)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B07D0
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
    j .L801B07EC
     addu $v0, $v0, $v1
.L801B07D0:
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x0($s2)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x2($s2)
    lhu $v0, 0x14($a0)
.L801B07EC:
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
    lui $a0, %hi(shiva_camera_current)
    lw $a0, %lo(shiva_camera_current)($a0)
    nop
    lw $a1, 0x4($a0)
    lh $v1, 0x2($a0)
    subu $v0, $v0, $a1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0898
     nop
    break 7
.L801B0898:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B08B0
     lui $at, 0x8000
    bne $v0, $at, .L801B08B0
     nop
    break 6
.L801B08B0:
    mflo $v0
    j .L801B0C18
     sw $v0, 0x8($a0)
.L801B08BC:
    jal ReadShivaCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(shiva_camera_current)
    lw $a1, %lo(shiva_camera_current)($a1)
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
    bne $v0, $zero, .L801B0980
     nop
    break 7
.L801B0980:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0998
     lui $at, 0x8000
    bne $v1, $at, .L801B0998
     nop
    break 6
.L801B0998:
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
    bne $v1, $zero, .L801B09E8
     nop
    break 7
.L801B09E8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0A00
     lui $at, 0x8000
    bne $v0, $at, .L801B0A00
     nop
    break 6
.L801B0A00:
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
    bne $v1, $zero, .L801B0A50
     nop
    break 7
.L801B0A50:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0A68
     lui $at, 0x8000
    bne $v0, $at, .L801B0A68
     nop
    break 6
.L801B0A68:
    mflo $v0
    j .L801B0C18
     sh $v0, 0x1C($a1)
.L801B0A74:
    jal ReadShivaCameraFrames
     addiu $a0, $s0, 0xC
    lui $a0, %hi(shiva_camera_current)
    lw $a0, %lo(shiva_camera_current)($a0)
    nop
    sh $v0, 0x2($a0)
    lw $a1, 0xC($s0)
    nop
    addiu $v0, $a1, 0x2
    sw $v0, 0xC($s0)
    lh $v0, 0x2($a0)
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B0AB4
     nop
    break 7
.L801B0AB4:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0ACC
     lui $at, 0x8000
    bne $v1, $at, .L801B0ACC
     nop
    break 6
.L801B0ACC:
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
    j .L801B0C18
     sh $v0, 0x24($a0)
.L801B0B68:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lui $v1, %hi(shiva_camera_current)
    lw $v1, %lo(shiva_camera_current)($v1)
    lhu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L801B0B9C
     sh $v0, 0xC($v1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0xC($v1)
.L801B0B9C:
    lw $a0, 0xC($s0)
    lui $v1, %hi(shiva_camera_current)
    lw $v1, %lo(shiva_camera_current)($v1)
    addiu $v0, $a0, 0x2
    sw $v0, 0xC($s0)
    lhu $v0, 0x0($a0)
    j .L801B0C18
     sh $v0, 0xE($v1)
.L801B0BBC:
    lui $v1, %hi(shiva_camera_current)
    lw $v1, %lo(shiva_camera_current)($v1)
    addiu $v0, $zero, -0x1
    j .L801B0C18
     sh $v0, 0xC($v1)
.L801B0BD0:
    jal ReadShivaCameraFrames
     addiu $a0, $s0, 0xC
    lui $v1, %hi(shiva_camera_current)
    lw $v1, %lo(shiva_camera_current)($v1)
    j .L801B0C18
     sh $v0, 0x2($v1)
.L801B0BE8:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v0, 0x0($v0)
    lui $at, %hi(battleViewDistance)
    sh $v0, %lo(battleViewDistance)($at)
    j .L801B0C18
     nop
.L801B0C0C:
    addiu $v0, $zero, -0x1
    j .L801B12DC
     sh $v0, 0x0($s0)
.L801B0C18:
    lui $v0, %hi(D_801F0396)
    lh $v0, %lo(D_801F0396)($v0)
    nop
    beq $v0, $zero, .L801B0354
     nop
    lui $v0, %hi(D_801F03C2)
    lh $v0, %lo(D_801F03C2)($v0)
    nop
    beq $v0, $zero, .L801B0354
     nop
    addu $s2, $zero, $zero
    lui $v0, %hi(shiva_camera_eye)
    addiu $v0, $v0, %lo(shiva_camera_eye)
    lui $at, %hi(shiva_camera_current)
    sw $v0, %lo(shiva_camera_current)($at)
    lui $v0, %hi(shiva_camera_aim)
    addiu $v0, $v0, %lo(shiva_camera_aim)
    lui $at, %hi(shiva_camera_other)
    sw $v0, %lo(shiva_camera_other)($at)
.L801B0C64:
    lui $v0, %hi(shiva_camera_current)
    lw $v0, %lo(shiva_camera_current)($v0)
    nop
    lh $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801B0EC0
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0028)
    addu $at, $at, $v0
    lw $v0, %lo(D_801B0028)($at)
    nop
    jr $v0
     nop
.L801B0C9C:
    lui $a0, %hi(shiva_camera_current)
    lw $a0, %lo(shiva_camera_current)($a0)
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
.L801B0CD8:
    lui $a0, %hi(shiva_camera_current)
    lw $a0, %lo(shiva_camera_current)($a0)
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
    j .L801B0EBC
     sh $v0, 0x12($a0)
.L801B0D14:
    lui $a1, %hi(shiva_camera_current)
    lw $a1, %lo(shiva_camera_current)($a1)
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
    lui $a2, %hi(shiva_camera_other)
    lw $a2, %lo(shiva_camera_other)($a2)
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
    lui $a0, %hi(shiva_camera_current)
    lw $a0, %lo(shiva_camera_current)($a0)
    lh $v1, 0x0($s1)
    lw $v0, 0x4($a0)
    nop
    mult $v1, $v0
    lui $a1, %hi(shiva_camera_other)
    lw $a1, %lo(shiva_camera_other)($a1)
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
    j .L801B0EBC
     subu $v1, $v1, $v0
.L801B0E30:
    lui $v0, %hi(shiva_camera_current)
    lw $v0, %lo(shiva_camera_current)($v0)
    nop
    lw $a0, 0x4($v0)
    lw $v1, 0x8($v0)
    lh $a1, 0x28($v0)
    addu $a0, $a0, $v1
    jal EaseShivaProgress
     sw $a0, 0x4($v0)
    lui $a0, %hi(shiva_camera_current)
    lw $a0, %lo(shiva_camera_current)($a0)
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
.L801B0EBC:
    sh $v1, 0x14($a0)
.L801B0EC0:
    addiu $s2, $s2, 0x1
    lui $a0, %hi(shiva_camera_current)
    lw $a0, %lo(shiva_camera_current)($a0)
    lui $v0, %hi(shiva_camera_aim)
    addiu $v0, $v0, %lo(shiva_camera_aim)
    lui $at, %hi(shiva_camera_current)
    sw $v0, %lo(shiva_camera_current)($at)
    lui $v0, %hi(shiva_camera_eye)
    addiu $v0, $v0, %lo(shiva_camera_eye)
    lui $at, %hi(shiva_camera_other)
    sw $v0, %lo(shiva_camera_other)($at)
    lhu $v1, 0x2($a0)
    slti $v0, $s2, 0x2
    addiu $v1, $v1, -0x1
    bne $v0, $zero, .L801B0C64
     sh $v1, 0x2($a0)
.L801B0F00:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B12DC
     nop
    lw $a0, 0x10($s0)
    nop
    beq $a0, $zero, .L801B1254
     ori $v0, $zero, 0x9
    lui $s2, %hi(shiva_camera_eye)
    addiu $s2, $s2, %lo(shiva_camera_eye)
    lh $v1, 0x0($s2)
    nop
    beq $v1, $v0, .L801B10CC
     nop
    jal SetRotMatrix
     addiu $s3, $zero, -0x1
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
    lui $v0, %hi(D_801F03A0)
    lh $v0, %lo(D_801F03A0)($v0)
    nop
    bne $v0, $s3, .L801B0F9C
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
    j .L801B10CC
     nop
.L801B0F9C:
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801F03A2)
    lh $a1, %lo(D_801F03A2)($a1)
    nop
    beq $a1, $s3, .L801B0FD0
     nop
    lui $a0, %hi(D_801F03A0)
    lh $a0, %lo(D_801F03A0)($a0)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    j .L801B1074
     nop
.L801B0FD0:
    lui $a0, %hi(D_801F03A0)
    lh $a0, %lo(D_801F03A0)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801F03A0)
    lh $a0, %lo(D_801F03A0)($a0)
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
    lui $a0, %hi(D_801F03A0)
    lh $a0, %lo(D_801F03A0)($a0)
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
.L801B1074:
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
.L801B10CC:
    lui $a0, %hi(shiva_camera_aim)
    addiu $a0, $a0, %lo(shiva_camera_aim)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L801B12DC
     addiu $s0, $zero, -0x1
    lui $v0, %hi(D_801F03CC)
    lh $v0, %lo(D_801F03CC)($v0)
    nop
    bne $v0, $s0, .L801B1130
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
    j .L801B12DC
     nop
.L801B1130:
    addiu $a0, $a0, 0x10
    jal ApplyRotMatrix
     addu $a1, $s4, $zero
    lui $a1, %hi(D_801F03CE)
    lh $a1, %lo(D_801F03CE)($a1)
    nop
    beq $a1, $s0, .L801B1168
     nop
    lui $a0, %hi(D_801F03CC)
    lh $a0, %lo(D_801F03CC)($a0)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    j .L801B120C
     nop
.L801B1168:
    lui $a0, %hi(D_801F03CC)
    lh $a0, %lo(D_801F03CC)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_801F03CC)
    lh $a0, %lo(D_801F03CC)($a0)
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
    lui $a0, %hi(D_801F03CC)
    lh $a0, %lo(D_801F03CC)($a0)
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
.L801B120C:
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
    j .L801B12DC
     nop
.L801B1254:
    lui $v0, %hi(shiva_camera_eye)
    lh $v0, %lo(shiva_camera_eye)($v0)
    ori $a2, $zero, 0x9
    beq $v0, $a2, .L801B1298
     nop
    lui $a1, %hi(D_801F03A4)
    addiu $a1, $a1, %lo(D_801F03A4)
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
.L801B1298:
    lui $v0, %hi(shiva_camera_aim)
    lh $v0, %lo(shiva_camera_aim)($v0)
    nop
    beq $v0, $a2, .L801B12DC
     nop
    lui $a1, %hi(D_801F03D0)
    addiu $a1, $a1, %lo(D_801F03D0)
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
.L801B12DC:
    lw $ra, 0x12C($sp)
    lw $s4, 0x128($sp)
    lw $s3, 0x124($sp)
    lw $s2, 0x120($sp)
    lw $s1, 0x11C($sp)
    lw $s0, 0x118($sp)
    addiu $sp, $sp, 0x130
    jr $ra
     nop

# @table m_siva 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B0BD0
    .word .L801B03F4
    .word .L801B044C
    .word .L801B0560
    .word .L801B08BC
    .word .L801B0A74
    .word .L801B0B68
    .word .L801B0BBC
    .word .L801B0BE8
    .word .L801B0BD0

# @table m_siva 801B0028 D_801B0028
.section .rodata.D_801B0028, "a", @progbits
.globl D_801B0028
D_801B0028:
    .word .L801B0EC0
    .word .L801B0EC0
    .word .L801B0CD8
    .word .L801B0D14
    .word .L801B0C9C
    .word .L801B0E30
