# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sting 801B35B0 TentacleGroundCopy
# WHAT IT DOES: Takes a picture of the stage's ground, so that the mesh can show it bent.
# HOW: Draws the ground, seen from its own place, into a piece of the texture memory.
# Entry: nothing. Exit: the picture is ready when the frame is drawn.
.section .text.TentacleGroundCopy, "ax", @progbits
.globl TentacleGroundCopy
TentacleGroundCopy:
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    lui $a0, %hi(ruby_tentacle_ground_view)
    addiu $a0, $a0, %lo(ruby_tentacle_ground_view)
    lui $a1, %hi(ruby_tentacle_ground_place)
    addiu $a1, $a1, %lo(ruby_tentacle_ground_place)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    lui $a1, %hi(ruby_tentacle_ground_area)
    addiu $a1, $a1, %lo(ruby_tentacle_ground_area)
    jal TakeRubyTentacleGroundPicture
     addiu $a0, $sp, 0x10
    lw $ra, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_sting 801B37F8 BulgeRubyTentacleGroundTask
# WHAT IT DOES: Lets the ground bulge and draws it.
# HOW: In 28 frames the mesh goes through seven shapes, four frames for each, while smoke comes up and the fade goes from 0x1000 to 0. It
#      stays in the last shape for 45 frames. The mesh is drawn twice, turned to both sides, for the two halves of the ground.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.BulgeRubyTentacleGroundTask, "ax", @progbits
.globl BulgeRubyTentacleGroundTask
BulgeRubyTentacleGroundTask:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3944
     addu $s3, $v0, $v1
    lh $s0, 0x2($s3)
    nop
    slti $v0, $s0, 0x1C
    beq $v0, $zero, .L801B3914
     lui $v0, 0x9249
    ori $v0, $v0, 0x2493
    sll $v1, $s0, 12
    mult $v1, $v0
    addu $a0, $s0, $zero
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    bgez $s0, .L801B387C
     subu $s4, $v0, $v1
    addiu $a0, $s0, 0x3
.L801B387C:
    sra $s1, $a0, 2
    addu $s2, $s1, $zero
    sll $v0, $s2, 2
    subu $s1, $s0, $v0
    bne $s1, $zero, .L801B38B8
     nop
    lui $a0, %hi(ruby_tentacle_ground_mesh)
    addiu $a0, $a0, %lo(ruby_tentacle_ground_mesh)
    lui $at, %hi(ruby_tentacle_ground_shapes)
    addu $at, $at, $v0
    lw $a1, %lo(ruby_tentacle_ground_shapes)($at)
    lui $a2, %hi(ruby_tentacle_ground_ways)
    addiu $a2, $a2, %lo(ruby_tentacle_ground_ways)
    jal StartRubyTentacleShape
     nop
.L801B38B8:
    addiu $v0, $s1, 0x1
    sll $a3, $v0, 12
    lui $v1, %hi(ruby_tentacle_ground_shapes)
    addiu $v1, $v1, %lo(ruby_tentacle_ground_shapes)
    sll $v0, $s2, 2
    bgez $a3, .L801B38D8
     addu $v0, $v0, $v1
    addiu $a3, $a3, 0x3
.L801B38D8:
    lui $a0, %hi(ruby_tentacle_ground_mesh)
    addiu $a0, $a0, %lo(ruby_tentacle_ground_mesh)
    lui $a2, %hi(ruby_tentacle_ground_ways)
    addiu $a2, $a2, %lo(ruby_tentacle_ground_ways)
    lw $a1, 0x0($v0)
    jal MixRubyTentacleShape
     sra $a3, $a3, 2
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $s4
    lui $at, %hi(D_801CC832)
    sh $v0, %lo(D_801CC832)($at)
    jal SmokeRubyTentacleGround
     nop
    j .L801B3934
     nop
.L801B3914:
    addiu $s0, $s0, -0x1C
    slti $v0, $s0, 0x2D
    bne $v0, $zero, .L801B392C
     addiu $v0, $zero, -0x1
    j .L801B3A88
     sh $v0, 0x0($s3)
.L801B392C:
    lui $at, %hi(D_801CC832)
    sh $zero, %lo(D_801CC832)($at)
.L801B3934:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B3944:
    ori $a0, $zero, 0x80
    ori $a1, $zero, 0x80
    jal SetFarColor
     ori $a2, $zero, 0x80
    lui $s1, %hi(D_801CC85A)
    addiu $s1, $s1, %lo(D_801CC85A)
    addiu $s4, $s1, -0x2
    addu $a0, $s4, $zero
    addiu $a1, $sp, 0x10
    ori $v0, $zero, 0x80
    jal RotMatrixYXZ
     sh $v0, 0x0($s1)
    addiu $a0, $sp, 0x10
    lui $s5, %hi(ruby_tentacle_ground_scale)
    addiu $s5, $s5, %lo(ruby_tentacle_ground_scale)
    jal ScaleMatrix
     addu $a1, $s5, $zero
    lui $s3, %hi(ruby_tentacle_view)
    addiu $s3, $s3, %lo(ruby_tentacle_view)
    addu $a0, $s3, $zero
    addiu $a1, $sp, 0x10
    addu $a2, $a1, $zero
    addiu $v0, $zero, -0x3E8
    sw $v0, 0x24($sp)
    sw $zero, 0x28($sp)
    jal CompMatrix
     sw $zero, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $s0, %hi(D_801CC82C)
    addiu $s0, $s0, %lo(D_801CC82C)
    addiu $s2, $s0, -0x4
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $v0, 0x0($s0)
    addiu $a1, $a1, 0x70
    ori $v0, $v0, 0x1
    jal DrawEffectModel
     sw $v0, 0x0($s0)
    addu $a0, $s4, $zero
    addiu $a1, $sp, 0x10
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addiu $v0, $zero, -0x80
    jal RotMatrixYXZ
     sh $v0, 0x0($s1)
    addiu $a0, $sp, 0x10
    jal ScaleMatrix
     addu $a1, $s5, $zero
    addu $a0, $s3, $zero
    addiu $a1, $sp, 0x10
    addu $a2, $a1, $zero
    ori $v0, $zero, 0x3E8
    sw $v0, 0x24($sp)
    sw $zero, 0x28($sp)
    jal CompMatrix
     sw $zero, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    addiu $v1, $zero, -0x2
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lw $v0, 0x0($s0)
    addiu $a1, $a1, 0x70
    and $v0, $v0, $v1
    jal DrawMirroredMesh
     sw $v0, 0x0($s0)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B3A88:
    lw $ra, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_sting 801B4460 LeadRubyTentacleRise
# WHAT IT DOES: Runs the timetable of the rise.
# HOW: Works out the matrix of the effect's space for this frame. Frame 0 takes the ground's picture. Frame 1 shakes the camera and starts smoke at
#      both places with a sound. Frame 11 lets the ground bulge, frame 39 the tentacles rise with a second sound. After frame 83 the camera is given
#      back.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.LeadRubyTentacleRise, "ax", @progbits
.globl LeadRubyTentacleRise
LeadRubyTentacleRise:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(ruby_tentacle_space)
    addiu $a1, $a1, %lo(ruby_tentacle_space)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(ruby_tentacle_view)
    addiu $a2, $a2, %lo(ruby_tentacle_view)
    sw $s2, 0x18($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s1, $v0, $s2
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4624
     nop
    lh $v1, 0x2($s1)
    nop
    bgtz $v1, .L801B44E4
     nop
    bne $v1, $zero, .L801B4614
     nop
    jal TentacleGroundCopy
     nop
    j .L801B4614
     nop
.L801B44E4:
    addiu $v1, $v1, -0x1
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B4560
     nop
    bne $v1, $zero, .L801B4614
     ori $a0, $zero, 0x32
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xA
    jal ShakeRubyTentacleCamera
     addu $a3, $zero, $zero
    lui $s0, %hi(SmokeRubyTentacleRiseTask)
    addiu $s0, $s0, %lo(SmokeRubyTentacleRiseTask)
    jal StartEffectTask
     addu $a0, $s0, $zero
    sll $v0, $v0, 5
    addu $v1, $v0, $s2
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x9C4
    addiu $s0, $zero, -0xDAC
    sh $v0, 0x4($v1)
    jal StartEffectTask
     sh $s0, 0x8($v1)
    sll $v0, $v0, 5
    addu $v1, $v0, $s2
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x14C
    addiu $v0, $zero, -0x9C4
    sh $v0, 0x4($v1)
    j .L801B460C
     sh $s0, 0x8($v1)
.L801B4560:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x1C
    beq $v0, $zero, .L801B45A4
     nop
    bne $v1, $zero, .L801B4614
     nop
    lui $a0, %hi(BulgeRubyTentacleGroundTask)
    addiu $a0, $a0, %lo(BulgeRubyTentacleGroundTask)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x14
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1C
    jal ShakeRubyTentacleCamera
     ori $a3, $zero, 0xF
    j .L801B4614
     nop
.L801B45A4:
    addiu $v1, $v1, -0x1C
    slti $v0, $v1, 0xF
    bne $v0, $zero, .L801B45E4
     nop
    addiu $v1, $v1, -0xF
    slti $v0, $v1, 0x1E
    bne $v0, $zero, .L801B4614
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
    ori $v0, $zero, 0x1
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
    lui $at, %hi(fixedCameraNumber)
    sb $v0, %lo(fixedCameraNumber)($at)
    j .L801B4624
     nop
.L801B45E4:
    bne $v1, $zero, .L801B4614
     ori $a0, $zero, 0x60
    addu $a1, $zero, $zero
    lui $a3, %hi(TentacleRiseStart)
    addiu $a3, $a3, %lo(TentacleRiseStart)
    jal ForEachTarget
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x152
.L801B460C:
    jal PlayEffectSound
     nop
.L801B4614:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B4624:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_sting 801B4640 LeadRubyTentacleSink
# WHAT IT DOES: Runs the timetable of the way back.
# HOW: Works out the matrix of the effect's space for this frame. Frame 0 shakes the camera, starts smoke at both places, lets the tentacles go
#      down and plays the sound. The task ends in frame 46.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.LeadRubyTentacleSink, "ax", @progbits
.globl LeadRubyTentacleSink
LeadRubyTentacleSink:
    addiu $sp, $sp, -0x28
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(ruby_tentacle_space)
    addiu $a1, $a1, %lo(ruby_tentacle_space)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(ruby_tentacle_view)
    addiu $a2, $a2, %lo(ruby_tentacle_view)
    sw $s2, 0x20($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s1, $v0, $s2
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4754
     nop
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B4738
     addu $v1, $v0, $zero
    ori $a0, $zero, 0x14
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1E
    jal ShakeRubyTentacleCamera
     ori $a3, $zero, 0xA
    lui $s0, %hi(SmokeRubyTentacleSinkTask)
    addiu $s0, $s0, %lo(SmokeRubyTentacleSinkTask)
    jal StartEffectTask
     addu $a0, $s0, $zero
    sll $v0, $v0, 5
    addu $v1, $v0, $s2
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x9C4
    addiu $s0, $zero, -0xDAC
    sh $v0, 0x4($v1)
    jal StartEffectTask
     sh $s0, 0x8($v1)
    sll $v0, $v0, 5
    addu $v1, $v0, $s2
    ori $a0, $zero, 0x60
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $a3, %hi(TentacleSinkStart)
    addiu $a3, $a3, %lo(TentacleSinkStart)
    addiu $v0, $zero, -0x9C4
    sh $v0, 0x4($v1)
    jal ForEachTarget
     sh $s0, 0x8($v1)
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x278
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
.L801B4738:
    slti $v0, $v0, 0x2E
    bne $v0, $zero, .L801B4750
     addiu $v0, $v1, 0x1
    addiu $v0, $zero, -0x1
    j .L801B4754
     sh $v0, 0x0($s1)
.L801B4750:
    sh $v0, 0x2($s1)
.L801B4754:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_sting 801B4770 StageRubyTentacleRise
# WHAT IT DOES: Lets the tentacles come out of the ground.
# HOW: Sends the pictures to the texture memory, works out the effect's space, starts the camera's script and the timetable. It takes a
#      random number that nothing uses.
# Entry: the targets as bits, not used here; the attacker's number. Exit: the effect has the camera.
.section .text.StageRubyTentacleRise, "ax", @progbits
.globl StageRubyTentacleRise
StageRubyTentacleRise:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(ruby_tentacle_textures)
    addiu $a0, $a0, %lo(ruby_tentacle_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     sw $s0, 0x10($sp)
    lui $a0, %hi(ruby_tentacle_space_turn)
    addiu $a0, $a0, %lo(ruby_tentacle_space_turn)
    lui $s0, %hi(ruby_tentacle_space)
    addiu $s0, $s0, %lo(ruby_tentacle_space)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    jal func_80042BE0
     nop
    lui $a0, %hi(ruby_tentacle_camera_script)
    addiu $a0, $a0, %lo(ruby_tentacle_camera_script)
    addu $a1, $s0, $zero
    jal StartRubyTentacleCameraScript
     addu $a2, $s1, $zero
    lui $a0, %hi(LeadRubyTentacleRise)
    addiu $a0, $a0, %lo(LeadRubyTentacleRise)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(cinematicEffectActive)
    sb $v0, %lo(cinematicEffectActive)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_sting 801B4804 StageRubyTentacleSink
# WHAT IT DOES: Lets the tentacles go back into the ground.
# HOW: Sends the pictures to the texture memory, works out the effect's space and starts the timetable. The camera stays with the battle.
# Entry: nothing. Exit: nothing.
.section .text.StageRubyTentacleSink, "ax", @progbits
.globl StageRubyTentacleSink
StageRubyTentacleSink:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, %hi(ruby_tentacle_textures)
    addiu $a0, $a0, %lo(ruby_tentacle_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(ruby_tentacle_space_turn)
    addiu $a0, $a0, %lo(ruby_tentacle_space_turn)
    lui $a1, %hi(ruby_tentacle_space)
    addiu $a1, $a1, %lo(ruby_tentacle_space)
    jal RotMatrixYXZ
     nop
    lui $a0, %hi(LeadRubyTentacleSink)
    addiu $a0, $a0, %lo(LeadRubyTentacleSink)
    jal StartEffectTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
