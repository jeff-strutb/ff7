# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800BFF88 PutEyeAtActor
# WHAT IT DOES: Puts the camera's eye beside a part of a unit, or beside the middle of everybody aimed at.
# HOW: The distance stands in the first three words of fast RAM; beside a unit it is fitted to the unit first.
# Entry: the unit or 15, the part, the eye, whether the unit is the one aimed at. Exit: camera_eye_ends[].
.section .text.PutEyeAtActor, "ax", @progbits
.globl PutEyeAtActor
PutEyeAtActor:
    addiu $sp, $sp, -0x28
    sw $s2, 0x20($sp)
    addu $s2, $a2, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a3, $zero
    sll $a0, $a0, 16
    sw $s0, 0x18($sp)
    sra $s0, $a0, 16
    ori $v0, $zero, 0xF
    bne $s0, $v0, .L800BFFCC
     sw $ra, 0x24($sp)
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    j .L800BFFF4
     sll $v0, $s2, 16
.L800BFFCC:
    addu $a0, $s0, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    addu $a0, $s0, $zero
    andi $a1, $s2, 0xFF
    jal FitCameraOffsetToActor
     andi $a2, $s1, 0xFF
    sll $v0, $s2, 16
.L800BFFF4:
    sra $v0, $v0, 16
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    lhu $v0, 0x10($sp)
    lui $v1, %hi(D_1F800000)
    lhu $v1, %lo(D_1F800000)($v1)
    sll $a0, $a0, 1
    addu $v0, $v0, $v1
    lui $at, %hi(camera_eye_ends)
    addiu $at, $at, %lo(camera_eye_ends)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x12($sp)
    lui $v1, %hi(D_1F800004)
    lhu $v1, %lo(D_1F800004)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151C42)
    addiu $at, $at, %lo(D_80151C42)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x14($sp)
    lui $v1, %hi(D_1F800008)
    lhu $v1, %lo(D_1F800008)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151C44)
    addiu $at, $at, %lo(D_80151C44)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800C0088 PutTargetAtActor
# WHAT IT DOES: Aims the camera beside a part of a unit, or beside the middle of everybody aimed at.
# HOW: The distance stands in the first three words of fast RAM; the unit's own lift is added to its height.
# Entry: the unit or 15, the part, the target. Exit: camera_target_ends[].
.section .text.PutTargetAtActor, "ax", @progbits
.globl PutTargetAtActor
PutTargetAtActor:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a2, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $v0, $zero, 0xF
    sw $ra, 0x24($sp)
    bne $a0, $v0, .L800C00CC
     sw $s0, 0x18($sp)
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    j .L800C00F8
     sll $v0, $s2, 16
.L800C00CC:
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lui $s0, 0x1F80
    ori $s0, $s0, 0x4
    lw $a0, 0x0($s0)
    jal AddActorCameraLift
     andi $a1, $s1, 0xFF
    sw $v0, 0x0($s0)
    sll $v0, $s2, 16
.L800C00F8:
    sra $v0, $v0, 16
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    lhu $v0, 0x10($sp)
    lui $v1, %hi(D_1F800000)
    lhu $v1, %lo(D_1F800000)($v1)
    sll $a0, $a0, 1
    addu $v0, $v0, $v1
    lui $at, %hi(camera_target_ends)
    addiu $at, $at, %lo(camera_target_ends)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x12($sp)
    lui $v1, %hi(D_1F800004)
    lhu $v1, %lo(D_1F800004)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151CA2)
    addiu $at, $at, %lo(D_80151CA2)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x14($sp)
    lui $v1, %hi(D_1F800008)
    lhu $v1, %lo(D_1F800008)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151CA4)
    addiu $at, $at, %lo(D_80151CA4)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800C018C FindEyePlaceAtActor
# WHAT IT DOES: Finds the place for the camera's eye beside a part of a unit without going there.
# HOW: As PutEyeAtActor, but the place goes back to fast RAM.
# Entry: the unit or 15, the part, the eye, whether the unit is the one aimed at. Exit: the first three words of fast RAM.
.section .text.FindEyePlaceAtActor, "ax", @progbits
.globl FindEyePlaceAtActor
FindEyePlaceAtActor:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a2, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a3, $zero
    sll $a0, $a0, 16
    sw $s0, 0x18($sp)
    sra $s0, $a0, 16
    ori $v0, $zero, 0xF
    bne $s0, $v0, .L800C01D0
     sw $ra, 0x24($sp)
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    j .L800C01F8
     lui $a2, 0x1F80
.L800C01D0:
    addu $a0, $s0, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    addu $a0, $s0, $zero
    andi $a1, $s1, 0xFF
    jal FitCameraOffsetToActor
     andi $a2, $s2, 0xFF
    lui $a2, 0x1F80
.L800C01F8:
    ori $a2, $a2, 0x4
    lui $a3, 0x1F80
    lui $a0, %hi(D_1F800000)
    lh $v0, 0x10($sp)
    lw $v1, %lo(D_1F800000)($a0)
    ori $a3, $a3, 0x8
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F800000)($a0)
    lh $v0, 0x12($sp)
    lw $a0, 0x0($a2)
    lh $v1, 0x14($sp)
    lw $a1, 0x0($a3)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sw $v0, 0x0($a2)
    sw $v1, 0x0($a3)
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800C0254 FindTargetPlaceAtActor
# WHAT IT DOES: Finds the place to aim the camera at beside a part of a unit without turning there.
# HOW: As PutTargetAtActor, but the place goes back to fast RAM.
# Entry: the unit or 15, the part. Exit: the first three words of fast RAM.
.section .text.FindTargetPlaceAtActor, "ax", @progbits
.globl FindTargetPlaceAtActor
FindTargetPlaceAtActor:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $v0, $zero, 0xF
    sw $ra, 0x20($sp)
    bne $a0, $v0, .L800C0290
     sw $s0, 0x18($sp)
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    j .L800C02BC
     lui $a2, 0x1F80
.L800C0290:
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lui $s0, 0x1F80
    ori $s0, $s0, 0x4
    lw $a0, 0x0($s0)
    jal AddActorCameraLift
     andi $a1, $s1, 0xFF
    sw $v0, 0x0($s0)
    lui $a2, 0x1F80
.L800C02BC:
    ori $a2, $a2, 0x4
    lui $a3, 0x1F80
    lui $a0, %hi(D_1F800000)
    lh $v0, 0x10($sp)
    lw $v1, %lo(D_1F800000)($a0)
    ori $a3, $a3, 0x8
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F800000)($a0)
    lh $v0, 0x12($sp)
    lw $a0, 0x0($a2)
    lh $v1, 0x14($sp)
    lw $a1, 0x0($a3)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sw $v0, 0x0($a2)
    sw $v1, 0x0($a3)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800C0314 AddActorCameraLift
# WHAT IT DOES: Adds a unit's own lift to a height the camera aims at.
# HOW: Script 1 leaves out a lift above 0.
# Entry: the height, the unit. Exit: the height.
.section .text.AddActorCameraLift, "ax", @progbits
.globl AddActorCameraLift
AddActorCameraLift:
    andi $a2, $a1, 0xFF
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CE2)
    addiu $at, $at, %lo(D_80151CE2)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800C0384
     andi $v0, $a1, 0xFF
    sll $v0, $a2, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    lui $at, %hi(D_8015162C)
    addiu $at, $at, %lo(D_8015162C)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    bgtz $v0, .L800C03B0
     addu $v0, $a0, $zero
    andi $v0, $a1, 0xFF
.L800C0384:
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_8015162C)
    addiu $at, $at, %lo(D_8015162C)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    addu $v0, $a0, $v0
.L800C03B0:
    jr $ra
     nop

# @routine battle 800C03B8 GetCameraAxisDistance
# WHAT IT DOES: Gives the distance between two places on one axis.
# HOW: The root of the square, which takes the sign away.
# Entry: the two places. Exit: the distance.
.section .text.GetCameraAxisDistance, "ax", @progbits
.globl GetCameraAxisDistance
GetCameraAxisDistance:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    subu $a0, $a0, $a1
    mult $a0, $a0
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    mflo $a0
    jal SquareRoot0
     nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C03FC GiveCameraStepSign
# WHAT IT DOES: Gives a length the direction of a way.
# HOW: A way below 0 turns the length round.
# Entry: the way, the length. Exit: the length with its sign.
.section .text.GiveCameraStepSign, "ax", @progbits
.globl GiveCameraStepSign
GiveCameraStepSign:
    bgez $a0, .L800C0408
     addu $v0, $a1, $zero
    subu $v0, $zero, $v0
.L800C0408:
    jr $ra
     nop

# @routine battle 800C0410 MoveEyeTask
# WHAT IT DOES: Task: moves the camera's eye from one place to another.
# HOW: The first picture works out the steps, each picture goes one.
# Entry: nothing. Exit: nothing.
.section .text.MoveEyeTask, "ax", @progbits
.globl MoveEyeTask
MoveEyeTask:
    lui $a0, %hi(currentCameraTask)
    lh $a0, %lo(currentCameraTask)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F82D6)
    addiu $at, $at, %lo(D_800F82D6)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    nop
    beq $v1, $zero, .L800C0458
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C0468
     nop
    j .L800C0470
     nop
.L800C0458:
    jal BeginEyeMove
     nop
    lui $a0, %hi(currentCameraTask)
    lh $a0, %lo(currentCameraTask)($a0)
.L800C0468:
    jal StepEyeMove
     nop
.L800C0470:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C0480 BeginEyeMove
# WHAT IT DOES: Prepares the way of the camera's eye.
# HOW: A steady way gets an even step for each axis, in sixteenths. Otherwise the pictures are counted, for
#      EaseCameraValue.
# Entry: the task. Exit: nothing.
.section .text.BeginEyeMove, "ax", @progbits
.globl BeginEyeMove
BeginEyeMove:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $v1, %hi(cameraTasks)
    addiu $v1, $v1, %lo(cameraTasks)
    sw $s0, 0x10($sp)
    addu $s0, $v0, $v1
    sw $ra, 0x14($sp)
    lhu $v0, 0x2($s0)
    lh $v1, 0x12($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_80151C4D)
    addiu $at, $at, %lo(D_80151C4D)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C04F4
     nop
    lhu $v0, 0x4($s0)
    sh $zero, 0x1E($s0)
    j .L800C061C
     sh $v0, 0x1A($s0)
.L800C04F4:
    lh $a0, 0x6($s0)
    lh $a1, 0xC($s0)
    jal GetCameraAxisDistance
     nop
    sll $v0, $v0, 16
    lh $v1, 0x6($s0)
    lh $a0, 0xC($s0)
    sra $a1, $v0, 16
    jal GiveCameraStepSign
     subu $a0, $v1, $a0
    addiu $v0, $v0, 0x1
    lh $v1, 0x4($s0)
    sll $v0, $v0, 4
    div $zero, $v0, $v1
    bne $v1, $zero, .L800C0538
     nop
    break 7
.L800C0538:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800C0550
     lui $at, 0x8000
    bne $v0, $at, .L800C0550
     nop
    break 6
.L800C0550:
    mflo $v0
    lh $a0, 0x8($s0)
    lh $a1, 0xE($s0)
    jal GetCameraAxisDistance
     sh $v0, 0x14($s0)
    sll $v0, $v0, 16
    lh $v1, 0x8($s0)
    lh $a0, 0xE($s0)
    sra $a1, $v0, 16
    jal GiveCameraStepSign
     subu $a0, $v1, $a0
    addiu $v0, $v0, 0x1
    lh $v1, 0x4($s0)
    sll $v0, $v0, 4
    div $zero, $v0, $v1
    bne $v1, $zero, .L800C0598
     nop
    break 7
.L800C0598:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800C05B0
     lui $at, 0x8000
    bne $v0, $at, .L800C05B0
     nop
    break 6
.L800C05B0:
    mflo $v0
    lh $a0, 0xA($s0)
    lh $a1, 0x10($s0)
    jal GetCameraAxisDistance
     sh $v0, 0x16($s0)
    sll $v0, $v0, 16
    lh $v1, 0xA($s0)
    lh $a0, 0x10($s0)
    sra $a1, $v0, 16
    jal GiveCameraStepSign
     subu $a0, $v1, $a0
    addiu $v0, $v0, 0x1
    lh $v1, 0x4($s0)
    sll $v0, $v0, 4
    div $zero, $v0, $v1
    bne $v1, $zero, .L800C05F8
     nop
    break 7
.L800C05F8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800C0610
     lui $at, 0x8000
    bne $v0, $at, .L800C0610
     nop
    break 6
.L800C0610:
    mflo $v0
    nop
    sh $v0, 0x18($s0)
.L800C061C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C0630 StepEyeMove
# WHAT IT DOES: Moves the camera's eye on by one picture.
# HOW: The last picture sets the end itself and ends the task.
# Entry: the task. Exit: camera_eye_ends[].
.section .text.StepEyeMove, "ax", @progbits
.globl StepEyeMove
StepEyeMove:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $v1, %hi(cameraTasks)
    addiu $v1, $v1, %lo(cameraTasks)
    sw $s0, 0x10($sp)
    addu $s0, $v0, $v1
    sw $ra, 0x14($sp)
    lh $v1, 0x4($s0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800C06EC
     addiu $v0, $zero, -0x1
    lh $v1, 0x12($s0)
    sh $v0, 0x0($s0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    lhu $v1, 0x6($s0)
    sll $v0, $v0, 1
    lui $at, %hi(camera_eye_ends)
    addiu $at, $at, %lo(camera_eye_ends)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $v1, 0x12($s0)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    lhu $v1, 0x8($s0)
    sll $v0, $v0, 1
    lui $at, %hi(D_80151C42)
    addiu $at, $at, %lo(D_80151C42)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $v1, 0x12($s0)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    lhu $v1, 0xA($s0)
    sll $v0, $v0, 1
    lui $at, %hi(D_80151C44)
    addiu $at, $at, %lo(D_80151C44)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800C08EC
     nop
.L800C06EC:
    lh $v0, 0x12($s0)
    nop
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $at, %hi(D_80151C4D)
    addiu $at, $at, %lo(D_80151C4D)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C07E4
     nop
    lh $a0, 0xC($s0)
    lh $a1, 0x6($s0)
    lh $a2, 0x1A($s0)
    lh $a3, 0x1E($s0)
    jal EaseCameraValue
     nop
    lh $a0, 0x12($s0)
    nop
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    lui $at, %hi(camera_eye_ends)
    addiu $at, $at, %lo(camera_eye_ends)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $a0, 0xE($s0)
    lh $a1, 0x8($s0)
    lh $a2, 0x1A($s0)
    lh $a3, 0x1E($s0)
    jal EaseCameraValue
     nop
    lh $a0, 0x12($s0)
    nop
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    lui $at, %hi(D_80151C42)
    addiu $at, $at, %lo(D_80151C42)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $a0, 0x10($s0)
    lh $a1, 0xA($s0)
    lh $a2, 0x1A($s0)
    lh $a3, 0x1E($s0)
    jal EaseCameraValue
     nop
    lh $a0, 0x12($s0)
    nop
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    lui $at, %hi(D_80151C44)
    addiu $at, $at, %lo(D_80151C44)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x1E($s0)
    nop
    addiu $v0, $v0, 0x1
    j .L800C08DC
     sh $v0, 0x1E($s0)
.L800C07E4:
    lh $v0, 0x12($s0)
    lui $at, %hi(camera_eye_ends)
    addiu $at, $at, %lo(camera_eye_ends)
    addu $at, $at, $v1
    lh $a2, 0x0($at)
    sll $a1, $v0, 3
    subu $a1, $a1, $v0
    sll $a1, $a1, 1
    lh $v0, 0x12($s0)
    lui $at, %hi(D_80151C42)
    addiu $at, $at, %lo(D_80151C42)
    addu $at, $at, $a1
    lh $a1, 0x0($at)
    sll $a2, $a2, 4
    lui $at, %hi(D_1F800000)
    sw $a2, %lo(D_1F800000)($at)
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 1
    lh $v0, 0x12($s0)
    lui $at, %hi(D_80151C44)
    addiu $at, $at, %lo(D_80151C44)
    addu $at, $at, $a0
    lh $a0, 0x0($at)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    lh $v0, 0x14($s0)
    sll $v1, $v1, 1
    addu $v0, $v0, $a2
    sra $v0, $v0, 4
    lui $at, %hi(camera_eye_ends)
    addiu $at, $at, %lo(camera_eye_ends)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $v0, 0x12($s0)
    sll $a1, $a1, 4
    lui $at, %hi(D_1F800004)
    sw $a1, %lo(D_1F800004)($at)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    lh $v0, 0x16($s0)
    sll $v1, $v1, 1
    addu $v0, $v0, $a1
    sra $v0, $v0, 4
    lui $at, %hi(D_80151C42)
    addiu $at, $at, %lo(D_80151C42)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $v0, 0x12($s0)
    sll $a0, $a0, 4
    lui $at, %hi(D_1F800008)
    sw $a0, %lo(D_1F800008)($at)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    lh $v0, 0x18($s0)
    sll $v1, $v1, 1
    addu $v0, $v0, $a0
    sra $v0, $v0, 4
    lui $at, %hi(D_80151C44)
    addiu $at, $at, %lo(D_80151C44)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800C08DC:
    lhu $v0, 0x4($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x4($s0)
.L800C08EC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C0900 MoveTargetTask
# WHAT IT DOES: Task: moves what the camera aims at from one place to another.
# HOW: The first picture works out the steps, each picture goes one.
# Entry: nothing. Exit: nothing.
.section .text.MoveTargetTask, "ax", @progbits
.globl MoveTargetTask
MoveTargetTask:
    lui $a0, %hi(currentCameraTask)
    lh $a0, %lo(currentCameraTask)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F82D6)
    addiu $at, $at, %lo(D_800F82D6)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    nop
    beq $v1, $zero, .L800C0948
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C0958
     nop
    j .L800C0960
     nop
.L800C0948:
    jal BeginTargetMove
     nop
    lui $a0, %hi(currentCameraTask)
    lh $a0, %lo(currentCameraTask)($a0)
.L800C0958:
    jal StepTargetMove
     nop
.L800C0960:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C0970 BeginTargetMove
# WHAT IT DOES: Prepares the way of what the camera aims at.
# HOW: As BeginEyeMove. Here the byte before is the one that asks for a steady way.
# Entry: the task. Exit: nothing.
.section .text.BeginTargetMove, "ax", @progbits
.globl BeginTargetMove
BeginTargetMove:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $v1, %hi(cameraTasks)
    addiu $v1, $v1, %lo(cameraTasks)
    sw $s0, 0x10($sp)
    addu $s0, $v0, $v1
    sw $ra, 0x14($sp)
    lhu $v0, 0x2($s0)
    lh $v1, 0x12($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_80151CAC)
    addiu $at, $at, %lo(D_80151CAC)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C09E4
     nop
    lhu $v0, 0x4($s0)
    sh $zero, 0x1E($s0)
    j .L800C0B0C
     sh $v0, 0x1A($s0)
.L800C09E4:
    lh $a0, 0x6($s0)
    lh $a1, 0xC($s0)
    jal GetCameraAxisDistance
     nop
    sll $v0, $v0, 16
    lh $v1, 0x6($s0)
    lh $a0, 0xC($s0)
    sra $a1, $v0, 16
    jal GiveCameraStepSign
     subu $a0, $v1, $a0
    addiu $v0, $v0, 0x1
    lh $v1, 0x4($s0)
    sll $v0, $v0, 4
    div $zero, $v0, $v1
    bne $v1, $zero, .L800C0A28
     nop
    break 7
.L800C0A28:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800C0A40
     lui $at, 0x8000
    bne $v0, $at, .L800C0A40
     nop
    break 6
.L800C0A40:
    mflo $v0
    lh $a0, 0x8($s0)
    lh $a1, 0xE($s0)
    jal GetCameraAxisDistance
     sh $v0, 0x14($s0)
    sll $v0, $v0, 16
    lh $v1, 0x8($s0)
    lh $a0, 0xE($s0)
    sra $a1, $v0, 16
    jal GiveCameraStepSign
     subu $a0, $v1, $a0
    addiu $v0, $v0, 0x1
    lh $v1, 0x4($s0)
    sll $v0, $v0, 4
    div $zero, $v0, $v1
    bne $v1, $zero, .L800C0A88
     nop
    break 7
.L800C0A88:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800C0AA0
     lui $at, 0x8000
    bne $v0, $at, .L800C0AA0
     nop
    break 6
.L800C0AA0:
    mflo $v0
    lh $a0, 0xA($s0)
    lh $a1, 0x10($s0)
    jal GetCameraAxisDistance
     sh $v0, 0x16($s0)
    sll $v0, $v0, 16
    lh $v1, 0xA($s0)
    lh $a0, 0x10($s0)
    sra $a1, $v0, 16
    jal GiveCameraStepSign
     subu $a0, $v1, $a0
    addiu $v0, $v0, 0x1
    lh $v1, 0x4($s0)
    sll $v0, $v0, 4
    div $zero, $v0, $v1
    bne $v1, $zero, .L800C0AE8
     nop
    break 7
.L800C0AE8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800C0B00
     lui $at, 0x8000
    bne $v0, $at, .L800C0B00
     nop
    break 6
.L800C0B00:
    mflo $v0
    nop
    sh $v0, 0x18($s0)
.L800C0B0C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C0B20 StepTargetMove
# WHAT IT DOES: Moves what the camera aims at on by one picture.
# HOW: The last picture sets the end itself and ends the task.
# Entry: the task. Exit: camera_target_ends[].
.section .text.StepTargetMove, "ax", @progbits
.globl StepTargetMove
StepTargetMove:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $v1, %hi(cameraTasks)
    addiu $v1, $v1, %lo(cameraTasks)
    sw $s0, 0x10($sp)
    addu $s0, $v0, $v1
    sw $ra, 0x14($sp)
    lh $v1, 0x4($s0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800C0BDC
     addiu $v0, $zero, -0x1
    lh $v1, 0x12($s0)
    sh $v0, 0x0($s0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    lhu $v1, 0x6($s0)
    sll $v0, $v0, 1
    lui $at, %hi(camera_target_ends)
    addiu $at, $at, %lo(camera_target_ends)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $v1, 0x12($s0)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    lhu $v1, 0x8($s0)
    sll $v0, $v0, 1
    lui $at, %hi(D_80151CA2)
    addiu $at, $at, %lo(D_80151CA2)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $v1, 0x12($s0)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    lhu $v1, 0xA($s0)
    sll $v0, $v0, 1
    lui $at, %hi(D_80151CA4)
    addiu $at, $at, %lo(D_80151CA4)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800C0DC4
     nop
.L800C0BDC:
    lh $v0, 0x12($s0)
    nop
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $at, %hi(D_80151CAC)
    addiu $at, $at, %lo(D_80151CAC)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C0CB4
     nop
    lh $a0, 0xC($s0)
    lh $a1, 0x6($s0)
    lh $a2, 0x1A($s0)
    lh $a3, 0x1E($s0)
    jal EaseCameraValue
     nop
    lh $a0, 0x12($s0)
    nop
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    lui $at, %hi(camera_target_ends)
    addiu $at, $at, %lo(camera_target_ends)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $a0, 0xE($s0)
    lh $a1, 0x8($s0)
    lh $a2, 0x1A($s0)
    lh $a3, 0x1E($s0)
    jal EaseCameraValue
     nop
    lh $a0, 0x12($s0)
    nop
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    lui $at, %hi(D_80151CA2)
    addiu $at, $at, %lo(D_80151CA2)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $a0, 0x10($s0)
    lh $a1, 0xA($s0)
    lh $a2, 0x1A($s0)
    lh $a3, 0x1E($s0)
    jal EaseCameraValue
     nop
    lh $a0, 0x12($s0)
    nop
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    j .L800C0D9C
     sll $v1, $v1, 1
.L800C0CB4:
    lh $v0, 0x12($s0)
    lui $at, %hi(camera_target_ends)
    addiu $at, $at, %lo(camera_target_ends)
    addu $at, $at, $v1
    lh $a2, 0x0($at)
    sll $a1, $v0, 3
    subu $a1, $a1, $v0
    sll $a1, $a1, 1
    lh $v0, 0x12($s0)
    lui $at, %hi(D_80151CA2)
    addiu $at, $at, %lo(D_80151CA2)
    addu $at, $at, $a1
    lh $a1, 0x0($at)
    sll $a2, $a2, 4
    lui $at, %hi(D_1F800000)
    sw $a2, %lo(D_1F800000)($at)
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 1
    lh $v0, 0x12($s0)
    lui $at, %hi(D_80151CA4)
    addiu $at, $at, %lo(D_80151CA4)
    addu $at, $at, $a0
    lh $a0, 0x0($at)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    lh $v0, 0x14($s0)
    sll $v1, $v1, 1
    addu $v0, $v0, $a2
    sra $v0, $v0, 4
    lui $at, %hi(camera_target_ends)
    addiu $at, $at, %lo(camera_target_ends)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $v0, 0x12($s0)
    sll $a1, $a1, 4
    lui $at, %hi(D_1F800004)
    sw $a1, %lo(D_1F800004)($at)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    lh $v0, 0x16($s0)
    sll $v1, $v1, 1
    addu $v0, $v0, $a1
    sra $v0, $v0, 4
    lui $at, %hi(D_80151CA2)
    addiu $at, $at, %lo(D_80151CA2)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $v0, 0x12($s0)
    sll $a0, $a0, 4
    lui $at, %hi(D_1F800008)
    sw $a0, %lo(D_1F800008)($at)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    lh $v0, 0x18($s0)
    sll $v1, $v1, 1
    addu $v0, $v0, $a0
    sra $v0, $v0, 4
.L800C0D9C:
    lui $at, %hi(D_80151CA4)
    addiu $at, $at, %lo(D_80151CA4)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x1E($s0)
    lhu $v1, 0x4($s0)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, -0x1
    sh $v0, 0x1E($s0)
    sh $v1, 0x4($s0)
.L800C0DC4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C0DD8 FitCameraOffsetToActor
# WHAT IT DOES: Fits the distance between the camera and a unit to that unit.
# HOW: Each axis has a scale of its own. A unit that is drawn small gets half of it, but 0x100 at least. When the eye asks
#      for it, the distance is turned the way the unit looks: the way it rests for the one aimed at.
# Entry: the unit, the eye, whether the unit is the one aimed at; the distance in the first three words of fast RAM.
# Exit: the distance, in the same place.
.section .text.FitCameraOffsetToActor, "ax", @progbits
.globl FitCameraOffsetToActor
FitCameraOffsetToActor:
    addiu $sp, $sp, -0x28
    sll $a3, $a0, 16
    sra $a3, $a3, 16
    sll $v0, $a3, 3
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    addu $t1, $a1, $zero
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(D_80151600)
    addiu $at, $at, %lo(D_80151600)
    addu $at, $at, $v0
    lhu $t0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x1000
    beq $v0, $zero, .L800C0E78
     addu $s4, $a2, $zero
    srl $t0, $t0, 1
    slti $v0, $t0, 0x100
    beq $v0, $zero, .L800C0E7C
     lui $v1, 0x1F80
    ori $t0, $zero, 0x100
.L800C0E78:
    lui $v1, 0x1F80
.L800C0E7C:
    lw $v0, 0x0($v1)
    nop
    mult $t0, $v0
    sll $a1, $s2, 16
    sra $a1, $a1, 16
    sll $a0, $a1, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 2
    addu $a0, $a0, $a1
    sll $a0, $a0, 2
    mflo $v0
    sra $v0, $v0, 8
    sw $v0, 0x0($v1)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    lui $at, %hi(D_80151602)
    addiu $at, $at, %lo(D_80151602)
    addu $at, $at, $a0
    lhu $t0, 0x0($at)
    slti $v0, $v0, 0x1000
    beq $v0, $zero, .L800C0F0C
     lui $v1, 0x1F80
    srl $t0, $t0, 1
    slti $v0, $t0, 0x100
    beq $v0, $zero, .L800C0F0C
     nop
    ori $t0, $zero, 0x100
.L800C0F0C:
    ori $v1, $v1, 0x4
    lw $v0, 0x0($v1)
    nop
    mult $t0, $v0
    sll $a1, $s2, 16
    sra $a1, $a1, 16
    sll $a0, $a1, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 2
    addu $a0, $a0, $a1
    sll $a0, $a0, 2
    mflo $v0
    sra $v0, $v0, 8
    sw $v0, 0x0($v1)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    lui $at, %hi(D_80151604)
    addiu $at, $at, %lo(D_80151604)
    addu $at, $at, $a0
    lhu $t0, 0x0($at)
    slti $v0, $v0, 0x1000
    beq $v0, $zero, .L800C0FA0
     lui $s0, 0x1F80
    srl $t0, $t0, 1
    slti $v0, $t0, 0x100
    beq $v0, $zero, .L800C0FA0
     nop
    ori $t0, $zero, 0x100
.L800C0FA0:
    ori $s0, $s0, 0x8
    lw $v0, 0x0($s0)
    nop
    mult $t0, $v0
    andi $v1, $t1, 0xFF
    mflo $v0
    sra $a0, $v0, 8
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    sw $a0, 0x0($s0)
    lui $at, %hi(D_80151C4C)
    addiu $at, $at, %lo(D_80151C4C)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800C10E0
     lui $s1, %hi(D_1F800000)
    lw $v0, %lo(D_1F800000)($s1)
    nop
    mult $v0, $v0
    mflo $v0
    mult $a0, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $v0, $a0
    addu $s3, $v0, $zero
    andi $v0, $s4, 0xFF
    beq $v0, $zero, .L800C105C
     nop
    lw $a0, %lo(D_1F800000)($s1)
    lw $a1, 0x0($s0)
    jal ratan2
     nop
    sll $v1, $s2, 16
    sra $v1, $v1, 16
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $at, %hi(D_80151628)
    addiu $at, $at, %lo(D_80151628)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    j .L800C10A8
     addu $s0, $v0, $v1
.L800C105C:
    lw $a0, %lo(D_1F800000)($s1)
    lw $a1, 0x0($s0)
    jal ratan2
     nop
    sll $a1, $s2, 16
    sra $a1, $a1, 16
    sll $a0, $a1, 1
    addu $a0, $a0, $a1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    nop
    addu $s0, $v0, $v1
.L800C10A8:
    jal rsin
     addu $a0, $s0, $zero
    mult $v0, $s3
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal rcos
     addu $a0, $s0, $zero
    mult $v0, $s3
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
.L800C10E0:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800C1104 GlideCameraTowardsFixed
# WHAT IT DOES: Glides the camera back to the fixed camera of the formation.
# HOW: The fourth pair of ends starts where the camera is now and goes half of the way on each axis. When no axis moves any
#      more, cameraGlideOn says that it is there.
# Entry: nothing. Exit: camera_eye_ends[3], camera_target_ends[3].
.section .text.GlideCameraTowardsFixed, "ax", @progbits
.globl GlideCameraTowardsFixed
GlideCameraTowardsFixed:
    lui $v1, %hi(camera_eye)
    lhu $v1, %lo(camera_eye)($v1)
    lui $a2, %hi(D_801590FE)
    lhu $a2, %lo(D_801590FE)($a2)
    lui $a3, %hi(D_80159100)
    lhu $a3, %lo(D_80159100)($a3)
    lui $v0, %hi(cameraGlideOn)
    lbu $v0, %lo(cameraGlideOn)($v0)
    lui $t3, %hi(glide_camera_eye)
    addiu $t3, $t3, %lo(glide_camera_eye)
    sh $v1, 0x0($t3)
    lui $t0, %hi(camera_target)
    lhu $t0, %lo(camera_target)($t0)
    lui $t1, %hi(D_801035E6)
    lhu $t1, %lo(D_801035E6)($t1)
    lui $t2, %hi(D_801035E8)
    lhu $t2, %lo(D_801035E8)($t2)
    lui $t5, %hi(glide_camera_target)
    addiu $t5, $t5, %lo(glide_camera_target)
    lui $at, %hi(D_80151C6C)
    sh $a2, %lo(D_80151C6C)($at)
    lui $at, %hi(D_80151C6E)
    sh $a3, %lo(D_80151C6E)($at)
    sh $t0, 0x0($t5)
    lui $at, %hi(D_80151CCC)
    sh $t1, %lo(D_80151CCC)($at)
    lui $at, %hi(D_80151CCE)
    sh $t2, %lo(D_80151CCE)($at)
    beq $v0, $zero, .L800C12FC
     nop
    lui $v0, %hi(fixedCameraNumber)
    lbu $v0, %lo(fixedCameraNumber)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    sll $v0, $v1, 16
    lui $at, %hi(formationCameras)
    addiu $at, $at, %lo(formationCameras)
    addu $at, $at, $a0
    lh $a1, 0x0($at)
    sra $v0, $v0, 16
    subu $a1, $a1, $v0
    srl $v0, $a1, 31
    addu $a1, $a1, $v0
    sra $a1, $a1, 1
    addu $v0, $v1, $a1
    sll $v1, $a2, 16
    sh $v0, 0x0($t3)
    lui $at, %hi(D_80163A26)
    addiu $at, $at, %lo(D_80163A26)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    sra $v1, $v1, 16
    subu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $t4, $v0, 1
    addu $v0, $a2, $t4
    sll $v1, $a3, 16
    lui $at, %hi(D_80151C6C)
    sh $v0, %lo(D_80151C6C)($at)
    lui $at, %hi(D_80163A28)
    addiu $at, $at, %lo(D_80163A28)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    sra $v1, $v1, 16
    subu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $t3, $v0, 1
    addu $v0, $a3, $t3
    sll $v1, $t0, 16
    lui $at, %hi(D_80151C6E)
    sh $v0, %lo(D_80151C6E)($at)
    lui $at, %hi(D_80163A2A)
    addiu $at, $at, %lo(D_80163A2A)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    sra $v1, $v1, 16
    subu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $a3, $v0, 1
    addu $v0, $t0, $a3
    sll $v1, $t1, 16
    sh $v0, 0x0($t5)
    lui $at, %hi(D_80163A2C)
    addiu $at, $at, %lo(D_80163A2C)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    sra $v1, $v1, 16
    subu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $a2, $v0, 1
    addu $v0, $t1, $a2
    sll $v1, $t2, 16
    lui $at, %hi(D_80151CCC)
    sh $v0, %lo(D_80151CCC)($at)
    lui $at, %hi(D_80163A2E)
    addiu $at, $at, %lo(D_80163A2E)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    sra $v1, $v1, 16
    subu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v1, $v0, 1
    addu $v0, $t2, $v1
    lui $at, %hi(D_80151CCE)
    sh $v0, %lo(D_80151CCE)($at)
    bne $a1, $zero, .L800C12FC
     nop
    bne $t4, $zero, .L800C12FC
     nop
    bne $t3, $zero, .L800C12FC
     nop
    bne $a3, $zero, .L800C12FC
     nop
    bne $a2, $zero, .L800C12FC
     nop
    bne $v1, $zero, .L800C12FC
     nop
    lui $at, %hi(cameraGlideOn)
    sb $zero, %lo(cameraGlideOn)($at)
.L800C12FC:
    jr $ra
     nop

# @routine battle 800C1304 EaseCameraValue
# WHAT IT DOES: Gives a value on its way between two others, slow at both ends.
# HOW: The way follows half a turn of the cosine.
# Entry: the start, the end, the number of pictures, the picture. Exit: the value.
.section .text.EaseCameraValue, "ax", @progbits
.globl EaseCameraValue
EaseCameraValue:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sll $a0, $a3, 11
    div $zero, $a0, $a2
    bne $a2, $zero, .L800C1324
     nop
    break 7
.L800C1324:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L800C133C
     lui $at, 0x8000
    bne $a0, $at, .L800C133C
     nop
    break 6
.L800C133C:
    mflo $a0
    sw $s0, 0x10($sp)
    subu $s0, $a1, $s1
    sw $ra, 0x18($sp)
    addiu $a0, $a0, 0x800
    sll $a0, $a0, 16
    jal rcos
     sra $a0, $a0, 16
    addiu $v0, $v0, 0x1000
    mult $v0, $s0
    mflo $v0
    bgez $v0, .L800C1374
     nop
    addiu $v0, $v0, 0x1FFF
.L800C1374:
    sra $v0, $v0, 13
    addu $v0, $s1, $v0
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
