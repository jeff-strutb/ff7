# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sting 801B2040 EaseRubyTentacleProgress
# WHAT IT DOES: Bends an even move so that it ends softly, or begins softly when the amount is below zero.
# HOW: The upper bits of the amount tell how often the part goes through a sine. Its low eight bits then mix the result with the part as it came.
# Entry: the part done, 0x1000 for all; the amount. Exit: the part to use.
.section .text.EaseRubyTentacleProgress, "ax", @progbits
.globl EaseRubyTentacleProgress
EaseRubyTentacleProgress:
    addiu $sp, $sp, -0x38
    sw $s2, 0x28($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x2C($sp)
    addu $s3, $a0, $zero
    sw $ra, 0x30($sp)
    sw $s1, 0x24($sp)
    blez $s2, .L801B20A0
     sw $s0, 0x20($sp)
    sra $s1, $s2, 8
    blez $s1, .L801B20F0
     addu $s0, $zero, $zero
.L801B2070:
    bgez $a0, .L801B207C
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B207C:
    jal rsin
     sra $a0, $v0, 2
    addu $a0, $v0, $zero
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s1
    bne $v0, $zero, .L801B2070
     nop
    j .L801B20F4
     andi $v0, $s2, 0xFF
.L801B20A0:
    bgez $s2, .L801B2118
     addu $v0, $a0, $zero
    subu $s2, $zero, $s2
    sra $s1, $s2, 8
    ori $v0, $zero, 0x1000
    subu $a0, $v0, $a0
    blez $s1, .L801B20EC
     addu $s0, $zero, $zero
.L801B20C0:
    bgez $a0, .L801B20CC
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B20CC:
    jal rsin
     sra $a0, $v0, 2
    addu $a0, $v0, $zero
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s1
    bne $v0, $zero, .L801B20C0
     nop
    ori $v0, $zero, 0x1000
.L801B20EC:
    subu $a0, $v0, $a0
.L801B20F0:
    andi $v0, $s2, 0xFF
.L801B20F4:
    addiu $s1, $v0, 0x1
    mult $a0, $s1
    mflo $v0
    ori $v1, $zero, 0x100
    subu $v1, $v1, $s1
    mult $s3, $v1
    mflo $v1
    addu $v0, $v0, $v1
    sra $v0, $v0, 8
.L801B2118:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_sting 801B2138 GetRubyTentacleScenePlace
# WHAT IT DOES: Tells where an actor or one of its bones is, as seen from a matrix.
# HOW: Takes the matrix's place away and turns the rest by the opposite of its turn.
# Entry: the actor, the bone or -1 for the actor's own place, the matrix, room for the place. Exit: the place.
.section .text.GetRubyTentacleScenePlace, "ax", @progbits
.globl GetRubyTentacleScenePlace
GetRubyTentacleScenePlace:
    addiu $sp, $sp, -0x40
    sw $s1, 0x34($sp)
    addu $s1, $a2, $zero
    sw $s0, 0x30($sp)
    addu $s0, $a3, $zero
    addiu $v0, $zero, -0x1
    beq $a1, $v0, .L801B2168
     sw $ra, 0x38($sp)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    j .L801B21C0
     nop
.L801B2168:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E48)
    addu $at, $at, $v0
    lhu $v1, %lo(D_80151E48)($at)
    nop
    sh $v1, 0x0($s0)
    lui $at, %hi(D_80151E4A)
    addu $at, $at, $v0
    lhu $v1, %lo(D_80151E4A)($at)
    nop
    sh $v1, 0x2($s0)
    lui $at, %hi(D_80151E4C)
    addu $at, $at, $v0
    lhu $v0, %lo(D_80151E4C)($at)
    nop
    sh $v0, 0x4($s0)
.L801B21C0:
    lhu $v0, 0x0($s0)
    lhu $v1, 0x14($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lhu $v0, 0x2($s0)
    lhu $v1, 0x18($s1)
    addu $a0, $s1, $zero
    subu $v0, $v0, $v1
    sh $v0, 0x2($s0)
    lhu $v0, 0x4($s0)
    lhu $v1, 0x1C($a0)
    addiu $a1, $sp, 0x10
    subu $v0, $v0, $v1
    jal TransposeMatrix
     sh $v0, 0x4($s0)
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lw $ra, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_sting 801B2228 RunRubyTentacleCameraScript
# WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at, and sets how wide it sees.
# HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
#      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
#      with a growing speed, softly along a sine by a given amount, or at a changing distance from the other point. A point that is tied to an actor
#      keeps its place relative to that actor, so its place is changed over when the tie begins and ends. The places go out through the parent
#      matrix; without one they go out as they are. An unknown command ends the task at once. 256 bytes of its stack are never used.
# Entry: nothing; the running task holds the script. Exit: the camera's two places.
.section .text.RunRubyTentacleCameraScript, "ax", @progbits
.globl RunRubyTentacleCameraScript
RunRubyTentacleCameraScript:
    addiu $sp, $sp, -0x130
    sw $s2, 0x120($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x8
    sw $s3, 0x124($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x10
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
    bne $v0, $zero, .L801B2F10
     sw $ra, 0x128($sp)
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B2C28
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801CC8F4)
    sh $v0, %lo(D_801CC8F4)($at)
    lui $at, %hi(D_801CC920)
    sh $v0, %lo(D_801CC920)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801CC8EA)
    sh $zero, %lo(D_801CC8EA)($at)
    lui $at, %hi(D_801CC916)
    sh $zero, %lo(D_801CC916)($at)
    j .L801B2C28
     sh $v0, 0x2($s0)
.L801B22B4:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v1, 0x0($v0)
    nop
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801B22F8
     nop
    lui $v0, %hi(ruby_tentacle_camera_eye)
    addiu $v0, $v0, %lo(ruby_tentacle_camera_eye)
    lui $at, %hi(ruby_tentacle_camera_point)
    sw $v0, %lo(ruby_tentacle_camera_point)($at)
    lui $v0, %hi(ruby_tentacle_camera_aim)
    addiu $v0, $v0, %lo(ruby_tentacle_camera_aim)
    j .L801B2310
     nop
.L801B22F8:
    lui $v0, %hi(ruby_tentacle_camera_aim)
    addiu $v0, $v0, %lo(ruby_tentacle_camera_aim)
    lui $at, %hi(ruby_tentacle_camera_point)
    sw $v0, %lo(ruby_tentacle_camera_point)($at)
    lui $v0, %hi(ruby_tentacle_camera_eye)
    addiu $v0, $v0, %lo(ruby_tentacle_camera_eye)
.L801B2310:
    lui $at, %hi(ruby_tentacle_camera_other_point)
    sw $v0, %lo(ruby_tentacle_camera_other_point)($at)
    lui $v0, %hi(ruby_tentacle_camera_point)
    lw $v0, %lo(ruby_tentacle_camera_point)($v0)
    andi $v1, $v1, 0xFF3F
    sh $v1, 0x0($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sltiu $v0, $v1, 0xA
    beq $v0, $zero, .L801B2C1C
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addu $at, $at, $v0
    lw $v0, %lo(D_801B0000)($at)
    nop
    jr $v0
     nop
.L801B2354:
    lw $v1, 0xC($s0)
    lui $a0, %hi(ruby_tentacle_camera_point)
    lw $a0, %lo(ruby_tentacle_camera_point)($a0)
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
    j .L801B2C28
     sh $v0, 0x14($a0)
.L801B23AC:
    jal ReadRubyTentacleCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(ruby_tentacle_camera_point)
    lw $a1, %lo(ruby_tentacle_camera_point)($a1)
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
    bne $v1, $zero, .L801B23F4
     nop
    break 7
.L801B23F4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B240C
     lui $at, 0x8000
    bne $v0, $at, .L801B240C
     nop
    break 6
.L801B240C:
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
    bne $v1, $zero, .L801B2448
     nop
    break 7
.L801B2448:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2460
     lui $at, 0x8000
    bne $v0, $at, .L801B2460
     nop
    break 6
.L801B2460:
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
    bne $v1, $zero, .L801B249C
     nop
    break 7
.L801B249C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B24B4
     lui $at, 0x8000
    bne $v0, $at, .L801B24B4
     nop
    break 6
.L801B24B4:
    mflo $v0
    j .L801B2C28
     sh $v0, 0x24($a1)
.L801B24C0:
    lui $a0, %hi(ruby_tentacle_camera_other_point)
    lw $a0, %lo(ruby_tentacle_camera_other_point)($a0)
    lui $a2, %hi(ruby_tentacle_camera_point)
    lw $a2, %lo(ruby_tentacle_camera_point)($a2)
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
    lui $v1, %hi(ruby_tentacle_camera_point)
    lw $v1, %lo(ruby_tentacle_camera_point)($v1)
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
    jal ReadRubyTentacleCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(ruby_tentacle_camera_point)
    lw $a1, %lo(ruby_tentacle_camera_point)($a1)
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
    bne $v1, $zero, .L801B2608
     nop
    break 7
.L801B2608:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2620
     lui $at, 0x8000
    bne $v0, $at, .L801B2620
     nop
    break 6
.L801B2620:
    mflo $v0
    lh $a0, 0x12($a1)
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B2650
     nop
    break 7
.L801B2650:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2668
     lui $at, 0x8000
    bne $v0, $at, .L801B2668
     nop
    break 6
.L801B2668:
    mflo $v0
    lh $a0, 0x14($a1)
    sh $v0, 0x22($a1)
    lhu $v0, 0x4($s1)
    lh $v1, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B2698
     nop
    break 7
.L801B2698:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B26B0
     lui $at, 0x8000
    bne $v0, $at, .L801B26B0
     nop
    break 6
.L801B26B0:
    mflo $v0
    lui $a0, %hi(ruby_tentacle_camera_other_point)
    lw $a0, %lo(ruby_tentacle_camera_other_point)($a0)
    sh $v0, 0x24($a1)
    lh $v1, 0x0($a0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B2730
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
    j .L801B274C
     addu $v0, $v0, $v1
.L801B2730:
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x0($s2)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x2($s2)
    lhu $v0, 0x14($a0)
.L801B274C:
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
    lui $a0, %hi(ruby_tentacle_camera_point)
    lw $a0, %lo(ruby_tentacle_camera_point)($a0)
    nop
    lw $a1, 0x4($a0)
    lh $v1, 0x2($a0)
    subu $v0, $v0, $a1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B27F8
     nop
    break 7
.L801B27F8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2810
     lui $at, 0x8000
    bne $v0, $at, .L801B2810
     nop
    break 6
.L801B2810:
    mflo $v0
    j .L801B2C28
     sw $v0, 0x8($a0)
.L801B281C:
    jal ReadRubyTentacleCameraFrames
     addiu $a0, $s0, 0xC
    lui $a1, %hi(ruby_tentacle_camera_point)
    lw $a1, %lo(ruby_tentacle_camera_point)($a1)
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
    bne $v0, $zero, .L801B28E0
     nop
    break 7
.L801B28E0:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B28F8
     lui $at, 0x8000
    bne $v1, $at, .L801B28F8
     nop
    break 6
.L801B28F8:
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
    bne $v1, $zero, .L801B2948
     nop
    break 7
.L801B2948:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2960
     lui $at, 0x8000
    bne $v0, $at, .L801B2960
     nop
    break 6
.L801B2960:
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
    bne $v1, $zero, .L801B29B0
     nop
    break 7
.L801B29B0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B29C8
     lui $at, 0x8000
    bne $v0, $at, .L801B29C8
     nop
    break 6
.L801B29C8:
    mflo $v0
    j .L801B2C28
     sh $v0, 0x1C($a1)
.L801B29D4:
    jal ReadRubyTentacleCameraFrames
     addiu $a0, $s0, 0xC
    lui $a0, %hi(ruby_tentacle_camera_point)
    lw $a0, %lo(ruby_tentacle_camera_point)($a0)
    nop
    sh $v0, 0x2($a0)
    lw $a1, 0xC($s0)
    nop
    addiu $v0, $a1, 0x2
    sw $v0, 0xC($s0)
    lh $v0, 0x2($a0)
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B2A14
     nop
    break 7
.L801B2A14:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B2A2C
     lui $at, 0x8000
    bne $v1, $at, .L801B2A2C
     nop
    break 6
.L801B2A2C:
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
    j .L801B2C28
     sh $v0, 0x24($a0)
.L801B2AC8:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lui $v1, %hi(ruby_tentacle_camera_point)
    lw $v1, %lo(ruby_tentacle_camera_point)($v1)
    lhu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L801B2AFC
     sh $v0, 0xC($v1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0xC($v1)
.L801B2AFC:
    lw $v1, 0xC($s0)
    lui $a2, %hi(ruby_tentacle_camera_point)
    lw $a2, %lo(ruby_tentacle_camera_point)($a2)
    addiu $v0, $v1, 0x2
    sw $v0, 0xC($s0)
    lh $a0, 0xC($a2)
    lhu $a1, 0x0($v1)
    addu $a3, $s1, $zero
    sh $a1, 0xE($a2)
    sll $a1, $a1, 16
    lw $a2, 0x10($s0)
    jal GetRubyTentacleScenePlace
     sra $a1, $a1, 16
    lui $a0, %hi(ruby_tentacle_camera_point)
    lw $a0, %lo(ruby_tentacle_camera_point)($a0)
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
    j .L801B2C28
     sh $v0, 0x14($a0)
.L801B2B78:
    lui $v0, %hi(ruby_tentacle_camera_point)
    lw $v0, %lo(ruby_tentacle_camera_point)($v0)
    lw $a2, 0x10($s0)
    lh $a0, 0xC($v0)
    lh $a1, 0xE($v0)
    jal GetRubyTentacleScenePlace
     addu $a3, $s1, $zero
    lui $a0, %hi(ruby_tentacle_camera_point)
    lw $a0, %lo(ruby_tentacle_camera_point)($a0)
    lhu $v1, 0x0($s1)
    lhu $v0, 0x10($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lhu $v0, 0x12($a0)
    lhu $v1, 0x2($s1)
    nop
    addu $v0, $v0, $v1
    lhu $v1, 0x14($a0)
    sh $v0, 0x12($a0)
    lhu $a1, 0x4($s1)
    addiu $v0, $zero, -0x1
    sh $v0, 0xC($a0)
    addu $v1, $v1, $a1
    j .L801B2C28
     sh $v1, 0x14($a0)
.L801B2BE0:
    jal ReadRubyTentacleCameraFrames
     addiu $a0, $s0, 0xC
    lui $v1, %hi(ruby_tentacle_camera_point)
    lw $v1, %lo(ruby_tentacle_camera_point)($v1)
    j .L801B2C28
     sh $v0, 0x2($v1)
.L801B2BF8:
    lw $v0, 0xC($s0)
    nop
    addiu $v1, $v0, 0x2
    sw $v1, 0xC($s0)
    lhu $v0, 0x0($v0)
    lui $at, %hi(battleViewDistance)
    sh $v0, %lo(battleViewDistance)($at)
    j .L801B2C28
     nop
.L801B2C1C:
    addiu $v0, $zero, -0x1
    j .L801B316C
     sh $v0, 0x0($s0)
.L801B2C28:
    lui $v0, %hi(D_801CC8EA)
    lh $v0, %lo(D_801CC8EA)($v0)
    nop
    beq $v0, $zero, .L801B22B4
     nop
    lui $v0, %hi(D_801CC916)
    lh $v0, %lo(D_801CC916)($v0)
    nop
    beq $v0, $zero, .L801B22B4
     nop
    addu $s2, $zero, $zero
    lui $v0, %hi(ruby_tentacle_camera_eye)
    addiu $v0, $v0, %lo(ruby_tentacle_camera_eye)
    lui $at, %hi(ruby_tentacle_camera_point)
    sw $v0, %lo(ruby_tentacle_camera_point)($at)
    lui $v0, %hi(ruby_tentacle_camera_aim)
    addiu $v0, $v0, %lo(ruby_tentacle_camera_aim)
    lui $at, %hi(ruby_tentacle_camera_other_point)
    sw $v0, %lo(ruby_tentacle_camera_other_point)($at)
.L801B2C74:
    lui $v0, %hi(ruby_tentacle_camera_point)
    lw $v0, %lo(ruby_tentacle_camera_point)($v0)
    nop
    lh $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801B2ED0
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0028)
    addu $at, $at, $v0
    lw $v0, %lo(D_801B0028)($at)
    nop
    jr $v0
     nop
.L801B2CAC:
    lui $a0, %hi(ruby_tentacle_camera_point)
    lw $a0, %lo(ruby_tentacle_camera_point)($a0)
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
.L801B2CE8:
    lui $a0, %hi(ruby_tentacle_camera_point)
    lw $a0, %lo(ruby_tentacle_camera_point)($a0)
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
    j .L801B2ECC
     sh $v0, 0x12($a0)
.L801B2D24:
    lui $a1, %hi(ruby_tentacle_camera_point)
    lw $a1, %lo(ruby_tentacle_camera_point)($a1)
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
    lui $a2, %hi(ruby_tentacle_camera_other_point)
    lw $a2, %lo(ruby_tentacle_camera_other_point)($a2)
    addu $v0, $v0, $v1
    sw $v0, 0x4($a1)
    lh $v0, 0x10($a2)
    lh $v1, 0x18($a1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($s3)
    lh $v0, 0x12($a2)
    lh $v1, 0x1A($a1)
    addu $a0, $s3, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x4($s3)
    lh $v0, 0x14($a2)
    lh $v1, 0x1C($a1)
    addu $a1, $s1, $zero
    subu $v0, $v0, $v1
    jal VectorNormalS
     sw $v0, 0x8($s3)
    lui $a0, %hi(ruby_tentacle_camera_point)
    lw $a0, %lo(ruby_tentacle_camera_point)($a0)
    lh $v1, 0x0($s1)
    lw $v0, 0x4($a0)
    nop
    mult $v1, $v0
    lui $a1, %hi(ruby_tentacle_camera_other_point)
    lw $a1, %lo(ruby_tentacle_camera_other_point)($a1)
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
    j .L801B2ECC
     subu $v1, $v1, $v0
.L801B2E40:
    lui $v0, %hi(ruby_tentacle_camera_point)
    lw $v0, %lo(ruby_tentacle_camera_point)($v0)
    nop
    lw $a0, 0x4($v0)
    lw $v1, 0x8($v0)
    lh $a1, 0x28($v0)
    addu $a0, $a0, $v1
    jal EaseRubyTentacleProgress
     sw $a0, 0x4($v0)
    lui $a0, %hi(ruby_tentacle_camera_point)
    lw $a0, %lo(ruby_tentacle_camera_point)($a0)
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
.L801B2ECC:
    sh $v1, 0x14($a0)
.L801B2ED0:
    addiu $s2, $s2, 0x1
    lui $a0, %hi(ruby_tentacle_camera_point)
    lw $a0, %lo(ruby_tentacle_camera_point)($a0)
    lui $v0, %hi(ruby_tentacle_camera_aim)
    addiu $v0, $v0, %lo(ruby_tentacle_camera_aim)
    lui $at, %hi(ruby_tentacle_camera_point)
    sw $v0, %lo(ruby_tentacle_camera_point)($at)
    lui $v0, %hi(ruby_tentacle_camera_eye)
    addiu $v0, $v0, %lo(ruby_tentacle_camera_eye)
    lui $at, %hi(ruby_tentacle_camera_other_point)
    sw $v0, %lo(ruby_tentacle_camera_other_point)($at)
    lhu $v1, 0x2($a0)
    slti $v0, $s2, 0x2
    addiu $v1, $v1, -0x1
    bne $v0, $zero, .L801B2C74
     sh $v1, 0x2($a0)
.L801B2F10:
    lw $a0, 0x10($s0)
    nop
    beq $a0, $zero, .L801B30E4
     ori $v0, $zero, 0x9
    lui $s2, %hi(ruby_tentacle_camera_eye)
    addiu $s2, $s2, %lo(ruby_tentacle_camera_eye)
    lh $v1, 0x0($s2)
    nop
    beq $v1, $v0, .L801B3008
     nop
    jal SetRotMatrix
     nop
    lw $a0, 0x10($s0)
    jal SetTransMatrix
     nop
    lui $a0, %hi(D_801CC8F4)
    lh $a0, %lo(D_801CC8F4)($a0)
    addiu $v0, $zero, -0x1
    bne $a0, $v0, .L801B2F68
     nop
    j .L801B2FD8
     addiu $a0, $s2, 0x10
.L801B2F68:
    lui $a1, %hi(D_801CC8F6)
    lh $a1, %lo(D_801CC8F6)($a1)
    lw $a2, 0x10($s0)
    jal GetRubyTentacleScenePlace
     addu $a3, $s1, $zero
    lhu $v0, %lo(D_1F800000)($s1)
    lui $v1, %hi(D_801CC8F8)
    lhu $v1, %lo(D_801CC8F8)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800000)($s1)
    lhu $v0, %lo(D_1F800002)($s1)
    lui $a0, %hi(D_801CC8FA)
    lhu $a0, %lo(D_801CC8FA)($a0)
    lhu $v1, %lo(D_1F800004)($s1)
    lui $a1, %hi(D_801CC8FC)
    lhu $a1, %lo(D_801CC8FC)($a1)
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
.L801B2FD8:
    addu $a1, $s3, $zero
    jal RotTrans
     addiu $a2, $sp, 0x110
    lhu $v0, 0x0($s3)
    lhu $v1, 0x4($s3)
    lhu $a0, 0x8($s3)
    lui $at, %hi(camera_eye)
    sh $v0, %lo(camera_eye)($at)
    lui $at, %hi(D_801590FE)
    sh $v1, %lo(D_801590FE)($at)
    lui $at, %hi(D_80159100)
    sh $a0, %lo(D_80159100)($at)
.L801B3008:
    lui $a1, %hi(ruby_tentacle_camera_aim)
    addiu $a1, $a1, %lo(ruby_tentacle_camera_aim)
    lh $v1, 0x0($a1)
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L801B316C
     addiu $v0, $zero, -0x1
    lui $a0, %hi(D_801CC920)
    lh $a0, %lo(D_801CC920)($a0)
    nop
    bne $a0, $v0, .L801B303C
     nop
    j .L801B30AC
     addiu $a0, $a1, 0x10
.L801B303C:
    lui $a1, %hi(D_801CC922)
    lh $a1, %lo(D_801CC922)($a1)
    lw $a2, 0x10($s0)
    jal GetRubyTentacleScenePlace
     addu $a3, $s1, $zero
    lhu $v0, %lo(D_1F800000)($s1)
    lui $v1, %hi(D_801CC924)
    lhu $v1, %lo(D_801CC924)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800000)($s1)
    lhu $v0, %lo(D_1F800002)($s1)
    lui $a0, %hi(D_801CC926)
    lhu $a0, %lo(D_801CC926)($a0)
    lhu $v1, %lo(D_1F800004)($s1)
    lui $a1, %hi(D_801CC928)
    lhu $a1, %lo(D_801CC928)($a1)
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
.L801B30AC:
    addu $a1, $s3, $zero
    jal RotTrans
     addiu $a2, $sp, 0x110
    lhu $v0, 0x0($s3)
    lhu $v1, 0x4($s3)
    lhu $a0, 0x8($s3)
    lui $at, %hi(camera_target)
    sh $v0, %lo(camera_target)($at)
    lui $at, %hi(D_801035E6)
    sh $v1, %lo(D_801035E6)($at)
    lui $at, %hi(D_801035E8)
    sh $a0, %lo(D_801035E8)($at)
    j .L801B316C
     nop
.L801B30E4:
    lui $v0, %hi(ruby_tentacle_camera_eye)
    lh $v0, %lo(ruby_tentacle_camera_eye)($v0)
    ori $a2, $zero, 0x9
    beq $v0, $a2, .L801B3128
     nop
    lui $a1, %hi(D_801CC8F8)
    addiu $a1, $a1, %lo(D_801CC8F8)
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
.L801B3128:
    lui $v0, %hi(ruby_tentacle_camera_aim)
    lh $v0, %lo(ruby_tentacle_camera_aim)($v0)
    nop
    beq $v0, $a2, .L801B316C
     nop
    lui $a1, %hi(D_801CC924)
    addiu $a1, $a1, %lo(D_801CC924)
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
.L801B316C:
    lw $ra, 0x128($sp)
    lw $s3, 0x124($sp)
    lw $s2, 0x120($sp)
    lw $s1, 0x11C($sp)
    lw $s0, 0x118($sp)
    addiu $sp, $sp, 0x130
    jr $ra
     nop

# @table m_sting 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B2BE0
    .word .L801B2354
    .word .L801B23AC
    .word .L801B24C0
    .word .L801B281C
    .word .L801B29D4
    .word .L801B2AC8
    .word .L801B2B78
    .word .L801B2BF8
    .word .L801B2BE0

# @table m_sting 801B0028 D_801B0028
.section .rodata.D_801B0028, "a", @progbits
.globl D_801B0028
D_801B0028:
    .word .L801B2ED0
    .word .L801B2ED0
    .word .L801B2CE8
    .word .L801B2D24
    .word .L801B2CAC
    .word .L801B2E40
