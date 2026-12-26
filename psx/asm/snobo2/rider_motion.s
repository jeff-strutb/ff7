# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A9D20 MixSaucerRiderPoses
# WHAT IT DOES: Mixes the present pose from two others.
# HOW: Adds that share of the difference to the first pose, angle by angle; how many angles there are depends on the
#      rider. Then the same for the three values of the offset.
# Entry: the two poses, their two offsets, the share of the second one, 0x1000 is all. Exit: the present pose and its
#        offset.
.section .text.MixSaucerRiderPoses, "ax", @progbits
.globl MixSaucerRiderPoses
MixSaucerRiderPoses:
    addiu $sp, $sp, -0x10
    lui $t1, %hi(saucer_pose)
    addiu $t1, $t1, %lo(saucer_pose)
    lui $v0, %hi(saucer_rider_model)
    lw $v0, %lo(saucer_rider_model)($v0)
    lw $t2, 0x20($sp)
    lh $t0, 0x0($v0)
    addiu $v0, $zero, -0x1
    addiu $t0, $t0, -0x1
    beq $t0, $v0, .L800A9D88
     nop
    addiu $t3, $zero, -0x1
.L800A9D50:
    lh $v0, 0x0($a1)
    lh $v1, 0x0($a0)
    nop
    subu $v0, $v0, $v1
    mult $v0, $t2
    addiu $a0, $a0, 0x2
    addiu $a1, $a1, 0x2
    addiu $t0, $t0, -0x1
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($t1)
    bne $t0, $t3, .L800A9D50
     addiu $t1, $t1, 0x2
.L800A9D88:
    addu $a0, $a2, $zero
    addu $a1, $a3, $zero
    lui $t1, %hi(saucer_pose_offset)
    addiu $t1, $t1, %lo(saucer_pose_offset)
    ori $t0, $zero, 0x2
    addiu $a2, $zero, -0x1
.L800A9DA0:
    lh $v0, 0x0($a1)
    lh $v1, 0x0($a0)
    nop
    subu $v0, $v0, $v1
    mult $v0, $t2
    addiu $a0, $a0, 0x2
    addiu $a1, $a1, 0x2
    addiu $t0, $t0, -0x1
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($t1)
    bne $t0, $a2, .L800A9DA0
     addiu $t1, $t1, 0x2
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine snobo2 800A9E40 AccelerateRider
# WHAT IT DOES: Moves the rider over the ground by a frame.
# HOW: On the ground the slope drives him. What it adds in the way he goes gets less with his speed and is nothing at
#      0x800; what it adds against it counts in full. While saucer_has_boost is set
#      it counts twice. In the air he loses a little speed, less from frame to frame.
#      On ground of kind 8 he is thrown up, unless he is in one of the steps of a jump.
# Entry: the rider, the fast RAM. Exit: his place, movement, direction and speed.
.section .text.AccelerateRider, "ax", @progbits
.globl AccelerateRider
AccelerateRider:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lw $v0, 0x0($s0)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A9FEC
     nop
    lhu $v0, 0x12($s0)
    nop
    sll $v0, $v0, 16
    bgtz $v0, .L800A9F74
     sra $v0, $v0, 18
    lh $v1, 0x6C($s0)
    lh $v0, 0x72($s0)
    nop
    srav $a2, $v1, $v0
    lw $v0, 0x34($s0)
    nop
    xor $v0, $a2, $v0
    bltz $v0, .L800A9EC0
     addu $a3, $a2, $zero
    lh $v0, 0x14($s0)
    nop
    mult $a2, $v0
    mflo $v0
    bgez $v0, .L800A9EB8
     nop
    addiu $v0, $v0, 0x7FF
.L800A9EB8:
    sra $v0, $v0, 11
    subu $a3, $a2, $v0
.L800A9EC0:
    lh $v1, 0x70($s0)
    lh $v0, 0x72($s0)
    nop
    srav $a2, $v1, $v0
    lw $v0, 0x3C($s0)
    nop
    xor $v0, $a2, $v0
    bltz $v0, .L800A9F08
     addu $a0, $a2, $zero
    lh $v0, 0x14($s0)
    nop
    mult $a2, $v0
    mflo $v0
    bgez $v0, .L800A9F00
     nop
    addiu $v0, $v0, 0x7FF
.L800A9F00:
    sra $v0, $v0, 11
    subu $a0, $a2, $v0
.L800A9F08:
    lui $v0, %hi(saucer_has_boost)
    lh $v0, %lo(saucer_has_boost)($v0)
    nop
    beq $v0, $zero, .L800A9F24
     nop
    sll $a3, $a3, 1
    sll $a0, $a0, 1
.L800A9F24:
    lw $v0, 0x34($s0)
    lbu $v1, 0xC($s0)
    addu $v0, $a3, $v0
    addiu $v1, $v1, -0x3
    sw $v0, 0x34($s0)
    lw $v0, 0x3C($s0)
    sltiu $v1, $v1, 0x4
    addu $v0, $a0, $v0
    bne $v1, $zero, .L800A9FAC
     sw $v0, 0x3C($s0)
    lui $v0, %hi(saucer_ground_kind)
    lbu $v0, %lo(saucer_ground_kind)($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A9FAC
     nop
    lh $v0, 0x14($s0)
    sw $zero, 0x40($s0)
    j .L800A9FAC
     sw $v0, 0x38($s0)
.L800A9F74:
    ori $v1, $zero, 0x10
    subu $a2, $v1, $v0
    slti $v0, $a2, 0x6
    beq $v0, $zero, .L800A9F8C
     nop
    ori $a2, $zero, 0x6
.L800A9F8C:
    lw $v0, 0x34($s0)
    lw $v1, 0x3C($s0)
    srav $a0, $v0, $a2
    subu $v0, $v0, $a0
    sw $v0, 0x34($s0)
    srav $v0, $v1, $a2
    subu $v1, $v1, $v0
    sw $v1, 0x3C($s0)
.L800A9FAC:
    lw $v0, 0x34($s0)
    sw $zero, 0x24($a1)
    sw $v0, 0x20($a1)
    lw $v0, 0x3C($s0)
    addiu $a0, $a1, 0x20
    sw $v0, 0x28($a1)
    jal func_8003A08C
     addiu $a1, $s0, 0x44
    lw $v0, 0x24($s0)
    lw $a0, 0x34($s0)
    lw $v1, 0x2C($s0)
    lw $a1, 0x3C($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sw $v0, 0x24($s0)
    sw $v1, 0x2C($s0)
.L800A9FEC:
    lw $v1, 0x34($s0)
    nop
    sra $v1, $v1, 8
    mult $v1, $v1
    lw $v0, 0x3C($s0)
    mflo $v1
    sra $v0, $v0, 8
    nop
    mult $v0, $v0
    mflo $v0
    addu $a0, $v1, $v0
    beq $a0, $zero, .L800AA030
     nop
    jal SquareRoot0
     nop
    j .L800AA034
     sh $v0, 0x14($s0)
.L800AA030:
    sh $zero, 0x14($s0)
.L800AA034:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800AA048 LandRider
# WHAT IT DOES: Lets the rider fall by a frame and puts him on the ground when he reaches it.
# HOW: On the ground his falling speed is kept as the next frame's gain, less one step, so he follows a slope that
#      goes down. In the air it is one step a frame, and the frames are counted.
#      On a piece with flag 0x20 a rider on the ground stays on it.
# Entry: the rider. Exit: saucer_script_events tells the animation that he has landed.
.section .text.LandRider, "ax", @progbits
.globl LandRider
LandRider:
    addu $a1, $a0, $zero
    lw $v0, 0x38($a1)
    lw $a0, 0x40($a1)
    lw $v1, 0x28($a1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    sw $v0, 0x38($a1)
    lui $v0, %hi(saucer_course_part)
    lw $v0, %lo(saucer_course_part)($v0)
    sw $v1, 0x28($a1)
    lui $v1, %hi(saucer_piece_in_part)
    lh $v1, %lo(saucer_piece_in_part)($v1)
    lw $v0, 0xC($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800AA0B4
     nop
    lh $v0, 0x12($a1)
    nop
    bne $v0, $zero, .L800AA0B4
     nop
    lw $v0, 0x18($a1)
    nop
    sw $v0, 0x28($a1)
.L800AA0B4:
    lw $v0, 0x1C($a1)
    nop
    bltz $v0, .L800AA124
     nop
    lw $v0, 0x28($a1)
    lw $v1, 0x18($a1)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800AA124
     nop
    lw $v0, 0x38($a1)
    sw $v1, 0x28($a1)
    sw $zero, 0x38($a1)
    sh $zero, 0x12($a1)
    sw $v0, 0x40($a1)
    ori $v0, $zero, 0x1
    lui $at, %hi(saucer_script_events)
    sb $v0, %lo(saucer_script_events)($at)
    lw $v1, 0x40($a1)
    nop
    slti $v0, $v1, 0x1001
    bne $v0, $zero, .L800AA11C
     ori $v0, $zero, 0x1000
    addiu $v0, $v1, -0x1000
    j .L800AA138
     sw $v0, 0x40($a1)
.L800AA11C:
    j .L800AA138
     sw $v0, 0x40($a1)
.L800AA124:
    lhu $v0, 0x12($a1)
    ori $v1, $zero, 0x1000
    sw $v1, 0x40($a1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x12($a1)
.L800AA138:
    jr $ra
     nop
