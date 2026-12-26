# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_antlion 801B3BD8 RunWhirlsand
# WHAT IT DOES: Runs the effect's timetable.
# HOW: Works out the pit's matrix for this frame. Frame 5 starts the mesh, the sand, the ground, the actors' tasks and the grains and plays three
#      sounds. From frame 125 on the camera is given back, the sounds stop and the task ends.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunWhirlsand, "ax", @progbits
.globl RunWhirlsand
RunWhirlsand:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(whirlsand_space)
    addiu $a1, $a1, %lo(whirlsand_space)
    lui $a2, %hi(whirlsand_view)
    addiu $a2, $a2, %lo(whirlsand_view)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s0, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3D1C
     nop
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L801B3D0C
     addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B3CC8
     nop
    bne $v1, $zero, .L801B3D0C
     nop
    lui $a0, %hi(RunWhirlsandPit)
    addiu $a0, $a0, %lo(RunWhirlsandPit)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunWhirlsandSand)
    addiu $a0, $a0, %lo(RunWhirlsandSand)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunWhirlsandGround)
    addiu $a0, $a0, %lo(RunWhirlsandGround)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x7
    addu $a1, $zero, $zero
    lui $a3, %hi(StartWhirlsandActor)
    addiu $a3, $a3, %lo(StartWhirlsandActor)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lui $a0, %hi(StartWhirlsandGrains)
    addiu $a0, $a0, %lo(StartWhirlsandGrains)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x27E
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x105
    j .L801B3D04
     ori $a3, $zero, 0x17F
.L801B3CC8:
    addiu $v1, $v1, -0x1E
    slti $v0, $v1, 0x3C
    bne $v0, $zero, .L801B3D0C
     addiu $v1, $v1, -0x3C
    slti $v0, $v1, 0x1E
    bne $v0, $zero, .L801B3D0C
     ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    addiu $v0, $zero, -0x1
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
    sh $v0, 0x0($s0)
    sw $zero, 0x10($sp)
.L801B3D04:
    jal PlayEffectSound
     nop
.L801B3D0C:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B3D1C:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_antlion 801B3D30 StartWhirlsand
# WHAT IT DOES: Starts the effect Whirlsand.
# HOW: Sends the pictures to the texture memory, puts the pit before the party's side, starts the camera's script and the timetable. A
#      random number chooses between two camera scripts, but both are the same one.
# Entry: the targets as bits, the attacker's number. Exit: the effect has the camera.
.section .text.StartWhirlsand, "ax", @progbits
.globl StartWhirlsand
StartWhirlsand:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(whirlsand_textures)
    addiu $a0, $a0, %lo(whirlsand_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    sw $ra, 0x24($sp)
    jal EffectTexturesLoad
     sw $s1, 0x1C($sp)
    lui $a0, %hi(whirlsand_turn)
    addiu $a0, $a0, %lo(whirlsand_turn)
    lui $v1, %hi(D_801E3F28)
    addiu $v1, $v1, %lo(D_801E3F28)
    addiu $s1, $v1, -0x1C
    addu $a1, $s1, $zero
    addiu $v0, $zero, -0x7D0
    lui $at, %hi(whirlsand_targets)
    sh $s0, %lo(whirlsand_targets)($at)
    jal RotMatrixYXZ
     sw $v0, 0x0($v1)
    jal func_80042BE0
     nop
    lui $a0, %hi(whirlsand_camera_script)
    addiu $a0, $a0, %lo(whirlsand_camera_script)
    addu $a1, $s1, $zero
    jal StartWhirlsandCamera
     addu $a2, $s2, $zero
    lui $a0, %hi(RunWhirlsand)
    addiu $a0, $a0, %lo(RunWhirlsand)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(cinematicEffectActive)
    sb $v0, %lo(cinematicEffectActive)($at)
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
