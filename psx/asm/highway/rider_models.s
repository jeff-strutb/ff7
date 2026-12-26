# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800AF990 SetUpRiderModels
# WHAT IT DOES: sets up the models that move.
# HOW: each gets its room for matrices and packets behind the one before. Then the number of frames of each of its
#      animations is noted and its pose is cleared.
# Entry: the model file at 801A0000. Exit: rider_model_file, motions, chase_rider_poses.
.section .text.SetUpRiderModels, "ax", @progbits
.globl SetUpRiderModels
SetUpRiderModels:
    addiu $sp, $sp, -0x38
    sw $s1, 0x2C($sp)
    lui $a0, %hi(D_801A0004)
    lw $a0, %lo(D_801A0004)($a0)
    lui $v1, %hi(D_801A0000)
    sw $ra, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s0, 0x28($sp)
    lui $at, %hi(rider_setup_zero_first)
    sw $zero, %lo(rider_setup_zero_first)($at)
    lui $at, %hi(rider_setup_zero_second)
    sw $zero, %lo(rider_setup_zero_second)($at)
    lui $at, %hi(rider_setup_zero_third)
    sw $zero, %lo(rider_setup_zero_third)($at)
    lbu $a1, %lo(D_801A0000)($v1)
    lui $v0, 0x801C
    lui $at, %hi(rider_packet_room)
    sw $v0, %lo(rider_packet_room)($at)
    lui $at, %hi(rider_model_file)
    sw $v1, %lo(rider_model_file)($at)
    lui $at, %hi(motions)
    sw $a0, %lo(motions)($at)
    blez $a1, .L800AFAA8
     addu $s1, $zero, $zero
    addu $s2, $zero, $zero
    addu $s0, $zero, $zero
.L800AF9F8:
    addu $a2, $s1, $zero
    lui $a0, %hi(motions)
    lw $a0, %lo(motions)($a0)
    lui $a1, %hi(rider_packet_room)
    lw $a1, %lo(rider_packet_room)($a1)
    jal ModelMemoryGive
     addu $a0, $s0, $a0
    lui $v1, %hi(motions)
    lw $v1, %lo(motions)($v1)
    lui $at, %hi(rider_packet_room)
    sw $v0, %lo(rider_packet_room)($at)
    addu $v1, $s0, $v1
    sb $zero, 0x0($v1)
    lui $v1, %hi(motions)
    lw $v1, %lo(motions)($v1)
    nop
    addu $v1, $s0, $v1
    lbu $v0, 0x4($v1)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_800BC760)
    addiu $at, $at, %lo(D_800BC760)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x40
    sb $v0, 0x5($v1)
    lui $v0, %hi(motions)
    lw $v0, %lo(motions)($v0)
    addiu $s1, $s1, 0x1
    addu $v0, $s0, $v0
    sb $zero, 0x6($v0)
    lui $v1, %hi(motions)
    lw $v1, %lo(motions)($v1)
    ori $v0, $zero, 0x80
    addu $v1, $s0, $v1
    sb $v0, 0x7($v1)
    lui $v0, %hi(rider_model_file)
    lw $v0, %lo(rider_model_file)($v0)
    addiu $s2, $s2, 0xB4
    lbu $v0, 0x0($v0)
    nop
    slt $v0, $s1, $v0
    bne $v0, $zero, .L800AF9F8
     addiu $s0, $s0, 0x24
.L800AFAA8:
    lui $v0, %hi(rider_model_file)
    lw $v0, %lo(rider_model_file)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    blez $v0, .L800AFC0C
     addu $s1, $zero, $zero
    addu $a2, $zero, $zero
    lui $t2, %hi(D_800BC6D0)
    addiu $t2, $t2, %lo(D_800BC6D0)
    lui $t1, %hi(motions)
    lw $t1, %lo(motions)($t1)
.L800AFAD8:
    ori $v1, $zero, 0x13
    addiu $v0, $t2, 0x4C
.L800AFAE0:
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800AFAE0
     addiu $v0, $v0, -0x4
    lbu $t0, 0x4($t1)
    nop
    beq $t0, $zero, .L800AFB44
     addu $a0, $zero, $zero
    addu $a3, $t1, $zero
    addu $a1, $t2, $zero
.L800AFB08:
    lhu $v0, 0x1A($a3)
    lw $v1, 0x1C($a3)
    nop
    addu $v0, $v0, $v1
    sll $v1, $a0, 4
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    addiu $a0, $a0, 0x1
    lui $at, %hi(current_animation_head)
    sw $v0, %lo(current_animation_head)($at)
    slt $v0, $a0, $t0
    addiu $v1, $v1, -0x1
    sw $v1, 0x0($a1)
    bne $v0, $zero, .L800AFB08
     addiu $a1, $a1, 0x4
.L800AFB44:
    lui $at, %hi(D_800BC6C4)
    addiu $at, $at, %lo(D_800BC6C4)
    addu $at, $at, $a2
    sw $zero, 0x0($at)
    lui $at, %hi(D_800BC6C8)
    addiu $at, $at, %lo(D_800BC6C8)
    addu $at, $at, $a2
    sw $zero, 0x0($at)
    lui $at, %hi(D_800BC6CC)
    addiu $at, $at, %lo(D_800BC6CC)
    addu $at, $at, $a2
    sw $zero, 0x0($at)
    lui $at, %hi(D_800BC748)
    addiu $at, $at, %lo(D_800BC748)
    addu $at, $at, $a2
    sw $zero, 0x0($at)
    lui $at, %hi(D_800BC74C)
    addiu $at, $at, %lo(D_800BC74C)
    addu $at, $at, $a2
    sw $zero, 0x0($at)
    lui $at, %hi(D_800BC750)
    addiu $at, $at, %lo(D_800BC750)
    addu $at, $at, $a2
    sw $zero, 0x0($at)
    lui $at, %hi(D_800BC754)
    addiu $at, $at, %lo(D_800BC754)
    addu $at, $at, $a2
    sw $zero, 0x0($at)
    lui $at, %hi(D_800BC758)
    addiu $at, $at, %lo(D_800BC758)
    addu $at, $at, $a2
    sw $zero, 0x0($at)
    lui $at, %hi(D_800BC75C)
    addiu $at, $at, %lo(D_800BC75C)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
    lui $at, %hi(D_800BC75E)
    addiu $at, $at, %lo(D_800BC75E)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
    addiu $a2, $a2, 0xB4
    addiu $t2, $t2, 0xB4
    lui $v0, %hi(rider_model_file)
    lw $v0, %lo(rider_model_file)($v0)
    nop
    lbu $v0, 0x0($v0)
    addiu $s1, $s1, 0x1
    slt $v0, $s1, $v0
    bne $v0, $zero, .L800AFAD8
     addiu $t1, $t1, 0x24
.L800AFC0C:
    lw $ra, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine highway 800AFC28 DrawRiderModels
# WHAT IT DOES: poses, lights and draws the models that move.
# HOW: first every model gets its bones for the frame. Then the light after a hit gets weaker and is given to the
#      model, and in the end all are drawn.
# Entry: chase_rider_poses = the poses. Exit: the models' packets.
.section .text.DrawRiderModels, "ax", @progbits
.globl DrawRiderModels
DrawRiderModels:
    lui $v0, %hi(rider_model_file)
    lw $v0, %lo(rider_model_file)($v0)
    addiu $sp, $sp, -0x48
    sw $s2, 0x38($sp)
    lui $s2, %hi(chase_rider_poses)
    addiu $s2, $s2, %lo(chase_rider_poses)
    sw $ra, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    lbu $v0, 0x0($v0)
    nop
    blez $v0, .L800AFCBC
     addu $s3, $zero, $zero
    ori $s4, $zero, 0x3
    addiu $s0, $s2, 0xA4
    addu $s1, $zero, $zero
.L800AFC70:
    addu $a1, $s2, $zero
    addiu $s3, $s3, 0x1
    lui $a0, %hi(motions)
    lw $a0, %lo(motions)($a0)
    lw $a2, -0x4($s0)
    lw $a3, 0x0($s0)
    addiu $s0, $s0, 0xB4
    lui $at, %hi(D_1F800000)
    sw $s4, %lo(D_1F800000)($at)
    jal ModelPose
     addu $a0, $s1, $a0
    lui $v0, %hi(rider_model_file)
    lw $v0, %lo(rider_model_file)($v0)
    addiu $s2, $s2, 0xB4
    lbu $v0, 0x0($v0)
    nop
    slt $v0, $s3, $v0
    bne $v0, $zero, .L800AFC70
     addiu $s1, $s1, 0x24
.L800AFCBC:
    lui $v0, %hi(rider_model_file)
    lw $v0, %lo(rider_model_file)($v0)
    lui $s2, %hi(chase_rider_poses)
    addiu $s2, $s2, %lo(chase_rider_poses)
    lbu $v0, 0x0($v0)
    nop
    blez $v0, .L800AFE24
     addu $s3, $zero, $zero
    ori $s4, $zero, 0x1
    lui $s1, %hi(hit_tint)
    addiu $s1, $s1, %lo(hit_tint)
    addiu $s0, $s2, 0xAE
    addu $s2, $zero, $zero
.L800AFCF0:
    lh $v0, 0x0($s0)
    nop
    bne $v0, $s4, .L800AFD68
     addu $a1, $s1, $zero
    lbu $v0, -0x2($s0)
    nop
    sb $v0, 0x0($s1)
    lhu $v0, -0x2($s0)
    nop
    srl $v0, $v0, 8
    sb $v0, 0x1($s1)
    lbu $v0, -0x2($s0)
    nop
    sb $v0, 0x2($s1)
    lhu $v0, -0x2($s0)
    nop
    srl $v0, $v0, 8
    sb $v0, 0x3($s1)
    lbu $v0, -0x2($s0)
    nop
    sb $v0, 0x4($s1)
    lui $a0, %hi(motions)
    lw $a0, %lo(motions)($a0)
    lhu $v0, -0x2($s0)
    sb $s4, 0x6($s1)
    addu $a0, $s2, $a0
    srl $v0, $v0, 8
    jal ModelTint
     sb $v0, 0x5($s1)
    sh $zero, 0x0($s0)
.L800AFD68:
    lh $v0, -0x2($s0)
    nop
    blez $v0, .L800AFE00
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x80
    sh $v0, -0x2($s0)
    lbu $v0, -0x2($s0)
    nop
    sb $v0, 0x0($s1)
    lhu $v0, -0x2($s0)
    nop
    srl $v0, $v0, 8
    sb $v0, 0x1($s1)
    lbu $v0, -0x2($s0)
    nop
    sb $v0, 0x2($s1)
    lhu $v0, -0x2($s0)
    nop
    srl $v0, $v0, 8
    sb $v0, 0x3($s1)
    lbu $v0, -0x2($s0)
    nop
    sb $v0, 0x4($s1)
    lui $a0, %hi(motions)
    lw $a0, %lo(motions)($a0)
    lhu $v0, -0x2($s0)
    addu $a1, $s1, $zero
    sb $s4, 0x6($s1)
    addu $a0, $s2, $a0
    srl $v0, $v0, 8
    jal ModelTint
     sb $v0, 0x5($s1)
    lh $v0, -0x2($s0)
    nop
    bgez $v0, .L800AFDFC
     nop
    sh $zero, -0x2($s0)
.L800AFDFC:
    sh $s4, 0x0($s0)
.L800AFE00:
    addiu $s2, $s2, 0x24
    lui $v0, %hi(rider_model_file)
    lw $v0, %lo(rider_model_file)($v0)
    addiu $s3, $s3, 0x1
    lbu $v0, 0x0($v0)
    nop
    slt $v0, $s3, $v0
    bne $v0, $zero, .L800AFCF0
     addiu $s0, $s0, 0xB4
.L800AFE24:
    lui $v0, %hi(rider_model_file)
    lw $v0, %lo(rider_model_file)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    blez $v0, .L800AFE74
     addu $s3, $zero, $zero
    addu $s0, $zero, $zero
.L800AFE44:
    lui $a0, %hi(motions)
    lw $a0, %lo(motions)($a0)
    jal ModelDraw
     addu $a0, $s0, $a0
    lui $v0, %hi(rider_model_file)
    lw $v0, %lo(rider_model_file)($v0)
    addiu $s3, $s3, 0x1
    lbu $v0, 0x0($v0)
    nop
    slt $v0, $s3, $v0
    bne $v0, $zero, .L800AFE44
     addiu $s0, $s0, 0x24
.L800AFE74:
    lw $ra, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
