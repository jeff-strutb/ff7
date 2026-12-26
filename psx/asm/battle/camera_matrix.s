# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800BB684 StartRecordCamera
# WHAT IT DOES: Starts the camera scripts that the current step of the show asks for.
# HOW: -4 keeps the camera as it is. Else every script begins anew, the running movements of the camera end, and one
#      of the first three of its four views is picked by the count of pictures, unless the fourth is in use.
# Entry: nothing. Exit: nothing; camera_script_number holds the camera number.
.section .text.StartRecordCamera, "ax", @progbits
.globl StartRecordCamera
StartRecordCamera:
    lui $v1, %hi(animRecordPlace)
    lbu $v1, %lo(animRecordPlace)($v1)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_801637A0)
    addiu $at, $at, %lo(D_801637A0)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x4
    beq $v1, $v0, .L800BB74C
     addu $a0, $v1, $zero
    ori $v0, $zero, 0xFF
    lui $at, %hi(camera_script_number)
    sh $a0, %lo(camera_script_number)($at)
    lui $at, %hi(camera_scripts_halted)
    sb $zero, %lo(camera_scripts_halted)($at)
    lui $at, %hi(D_801518D6)
    sh $v0, %lo(D_801518D6)($at)
    lui $at, %hi(D_801518C8)
    sh $v0, %lo(D_801518C8)($at)
    lui $at, %hi(D_801518BA)
    sh $v0, %lo(D_801518BA)($at)
    lui $at, %hi(D_801518AC)
    sh $v0, %lo(D_801518AC)($at)
    lui $at, %hi(D_80151876)
    sh $v0, %lo(D_80151876)($at)
    lui $at, %hi(D_80151868)
    sh $v0, %lo(D_80151868)($at)
    lui $at, %hi(D_8015185A)
    sh $v0, %lo(D_8015185A)($at)
    lui $at, %hi(D_8015184C)
    sh $v0, %lo(D_8015184C)($at)
    jal ClearCameraTasks
     nop
    lui $v0, %hi(cameraViewNumber)
    lbu $v0, %lo(cameraViewNumber)($v0)
    ori $v1, $zero, 0x3
    beq $v0, $v1, .L800BB74C
     nop
    lui $v0, %hi(battleFrameCounter)
    lbu $v0, %lo(battleFrameCounter)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $v1, .L800BB74C
     nop
    lui $at, %hi(cameraViewNumber)
    sb $v0, %lo(cameraViewNumber)($at)
.L800BB74C:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800BB75C BuildBattleCameraMatrix
# WHAT IT DOES: Makes the matrix of the battle camera.
# HOW: The view from the eye to the target is multiplied with the world's own turn and scale. The result is set for
#      drawing and stays in the node on which the summons hang.
# Entry: the camera's node, the matrix of the view, eye and target. Exit: nothing.
.section .text.BuildBattleCameraMatrix, "ax", @progbits
.globl BuildBattleCameraMatrix
BuildBattleCameraMatrix:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    addu $a0, $s1, $zero
    addu $a1, $a2, $zero
    addu $a2, $a3, $zero
    lui $a3, %hi(cameraUpDirection)
    addiu $a3, $a3, %lo(cameraUpDirection)
    sw $ra, 0x24($sp)
    jal BuildCameraMatrix
     sw $s2, 0x20($sp)
    addiu $a0, $s0, 0x20
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    addiu $s2, $s0, 0x28
    jal TransMatrix
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    jal MulMatrix2
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $s2, $zero
    addiu $a1, $s0, 0x14
    jal RotTrans
     addiu $a2, $sp, 0x10
    lui $a1, %hi(battle_world_scale)
    addiu $a1, $a1, %lo(battle_world_scale)
    jal ScaleAndUseMatrix
     addu $a0, $s0, $zero
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
