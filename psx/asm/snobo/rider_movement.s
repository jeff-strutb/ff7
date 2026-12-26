# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800A86A4 SlideFallenRider
# WHAT IT DOES: Slows down a rider who slides on the ground after a fall.
# HOW: He loses a 32nd of his speed with every frame, and the slope drives him less when he is slow. The animation is
#      told to go on when he is slow enough, or after 240 frames.
# Entry: the rider. Exit: nothing is done from the fifth frame in the air on.
.section .text.SlideFallenRider, "ax", @progbits
.globl SlideFallenRider
SlideFallenRider:
    addu $a1, $a0, $zero
    lh $v0, 0x12($a1)
    nop
    slti $v0, $v0, 0x5
    beq $v0, $zero, .L800A8738
     nop
    lw $v0, 0x34($a1)
    lw $v1, 0x3C($a1)
    sra $a0, $v0, 5
    subu $v0, $v0, $a0
    sra $a0, $v1, 5
    sw $v0, 0x34($a1)
    lh $v0, 0x14($a1)
    subu $v1, $v1, $a0
    slti $v0, $v0, 0x180
    beq $v0, $zero, .L800A86F0
     sw $v1, 0x3C($a1)
    ori $v0, $zero, 0x3
    sh $v0, 0x72($a1)
.L800A86F0:
    lui $v0, %hi(script_choice)
    lbu $v0, %lo(script_choice)($v0)
    nop
    bne $v0, $zero, .L800A8718
     nop
    lh $v0, 0x14($a1)
    nop
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800A872C
     ori $v0, $zero, 0x1
.L800A8718:
    lh $v0, 0xE($a1)
    nop
    slti $v0, $v0, 0xF1
    bne $v0, $zero, .L800A8738
     ori $v0, $zero, 0x1
.L800A872C:
    sh $zero, 0x72($a1)
    lui $at, %hi(script_choice)
    sb $v0, %lo(script_choice)($at)
.L800A8738:
    jr $ra
     nop

# @routine snobo 800A8740 WaitForRiderStart
# WHAT IT DOES: The step of getting up: when the animation allows it, the button up lets the rider push off.
# HOW: The script runs first. Its count says from when on he may push off; the button counts as long as it is held,
#      and leads to step 2.
# Entry: the rider, whether the step is new, the fast RAM. Exit: the rider's step may be another one.
.section .text.WaitForRiderStart, "ax", @progbits
.globl WaitForRiderStart
WaitForRiderStart:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal UpdateRiderAnimation
     addu $s0, $a0, $zero
    lui $v0, %hi(script_signal)
    lbu $v0, %lo(script_signal)($v0)
    nop
    beq $v0, $zero, .L800A8784
     nop
    lui $v0, %hi(snowboard_buttons_held)
    lw $v0, %lo(snowboard_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800A8784
     ori $v0, $zero, 0x2
    sh $v0, 0xC($s0)
.L800A8784:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A8798 RiderIdle
# WHAT IT DOES: A step in which nothing is done.
# HOW: The routine is empty. It fills a place in the table of the steps.
# Entry: as the routine before. Exit: nothing.
.section .text.RiderIdle, "ax", @progbits
.globl RiderIdle
RiderIdle:
    jr $ra
     nop

# @routine snobo 800A87A0 MixRiderPoses
# WHAT IT DOES: Mixes the present pose from two others.
# HOW: 57 of the pose's 58 angles, and then the three values of the offset, each go from the first pose towards the
#      second by the share. The last angle stays as it was.
# Entry: the two poses, their two offsets, the share of the second one, 0x1000 is all. Exit: the present pose and its
#        offset.
.section .text.MixRiderPoses, "ax", @progbits
.globl MixRiderPoses
MixRiderPoses:
    addiu $sp, $sp, -0x10
    lw $t2, 0x20($sp)
    lui $t1, %hi(rider_pose)
    addiu $t1, $t1, %lo(rider_pose)
    ori $t0, $zero, 0x38
    addiu $t3, $zero, -0x1
.L800A87B8:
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
    bne $t0, $t3, .L800A87B8
     addiu $t1, $t1, 0x2
    addu $a0, $a2, $zero
    addu $a1, $a3, $zero
    lui $t1, %hi(pose_offset)
    addiu $t1, $t1, %lo(pose_offset)
    ori $t0, $zero, 0x2
    addiu $a2, $zero, -0x1
.L800A8808:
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
    bne $t0, $a2, .L800A8808
     addiu $t1, $t1, 0x2
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine snobo 800A884C TurnRiderToCourse
# WHAT IT DOES: Turns the rider to look where he goes, by no more than 16 a frame. A slow one is not turned.
# HOW: Below a speed of 128 nothing is done. The angle of his movement gets half a turn added, because with an angle
#      of 0 he looks towards smaller z, and the angle he looks in goes towards it the shorter way.
# Entry: the rider. Exit: nothing.
.section .text.TurnRiderToCourse, "ax", @progbits
.globl TurnRiderToCourse
TurnRiderToCourse:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x80
    bne $v0, $zero, .L800A8894
     nop
    lw $a0, 0x34($s0)
    lw $a1, 0x3C($s0)
    jal ratan2
     nop
    addiu $a0, $v0, 0x800
    lh $a1, 0x76($s0)
    jal TurnTowardAngle
     ori $a2, $zero, 0x10
    sh $v0, 0x76($s0)
.L800A8894:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A88A8 AccelerateRider
# WHAT IT DOES: Moves the rider over the ground by a frame.
# HOW: On the ground the slope drives him. What it adds in the way he goes gets less with his speed and is nothing at
#      0x800; what it adds against it counts in full. In the air he loses a little speed, less from frame to frame.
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
    bne $v0, $zero, .L800A8A24
     nop
    lhu $v0, 0x12($s0)
    nop
    sll $v0, $v0, 16
    bgtz $v0, .L800A89AC
     sra $v0, $v0, 18
    lh $v1, 0x6C($s0)
    lh $v0, 0x72($s0)
    lw $a0, 0x34($s0)
    srav $a2, $v1, $v0
    xor $v0, $a2, $a0
    bltz $v0, .L800A8924
     addu $v0, $a0, $a2
    lh $v0, 0x14($s0)
    nop
    mult $a2, $v0
    mflo $v0
    bgez $v0, .L800A8918
     nop
    addiu $v0, $v0, 0x7FF
.L800A8918:
    sra $v0, $v0, 11
    subu $v0, $a2, $v0
    addu $v0, $a0, $v0
.L800A8924:
    lh $v1, 0x70($s0)
    sw $v0, 0x34($s0)
    lh $v0, 0x72($s0)
    lw $a0, 0x3C($s0)
    srav $a2, $v1, $v0
    xor $v0, $a2, $a0
    bltz $v0, .L800A896C
     addu $v1, $a0, $a2
    lh $v0, 0x14($s0)
    nop
    mult $a2, $v0
    mflo $v0
    bgez $v0, .L800A8960
     nop
    addiu $v0, $v0, 0x7FF
.L800A8960:
    sra $v0, $v0, 11
    subu $v0, $a2, $v0
    addu $v1, $a0, $v0
.L800A896C:
    lbu $v0, 0xC($s0)
    nop
    addiu $v0, $v0, -0x3
    sltiu $v0, $v0, 0x4
    bne $v0, $zero, .L800A89E4
     sw $v1, 0x3C($s0)
    lui $v0, %hi(ground_kind)
    lbu $v0, %lo(ground_kind)($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A89E4
     nop
    lh $v0, 0x14($s0)
    sw $zero, 0x40($s0)
    j .L800A89E4
     sw $v0, 0x38($s0)
.L800A89AC:
    ori $v1, $zero, 0x10
    subu $a2, $v1, $v0
    slti $v0, $a2, 0x6
    beq $v0, $zero, .L800A89C4
     nop
    ori $a2, $zero, 0x6
.L800A89C4:
    lw $v0, 0x34($s0)
    lw $v1, 0x3C($s0)
    srav $a0, $v0, $a2
    subu $v0, $v0, $a0
    sw $v0, 0x34($s0)
    srav $v0, $v1, $a2
    subu $v1, $v1, $v0
    sw $v1, 0x3C($s0)
.L800A89E4:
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
.L800A8A24:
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
    beq $a0, $zero, .L800A8A68
     nop
    jal SquareRoot0
     nop
    j .L800A8A6C
     sh $v0, 0x14($s0)
.L800A8A68:
    sh $zero, 0x14($s0)
.L800A8A6C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A8A80 LandRider
# WHAT IT DOES: Lets the rider fall by a frame and puts him on the ground when he reaches it.
# HOW: On the ground his falling speed is kept as the next frame's gain, less one step, so he follows a slope that
#      goes down. In the air it is one step a frame, and the frames are counted.
# Entry: the rider. Exit: script_events tells the animation that he has landed.
.section .text.LandRider, "ax", @progbits
.globl LandRider
LandRider:
    addu $a1, $a0, $zero
    lw $v1, 0x38($a1)
    lw $v0, 0x40($a1)
    lw $a0, 0x1C($a1)
    addu $v1, $v1, $v0
    lw $v0, 0x28($a1)
    sw $v1, 0x38($a1)
    addu $v0, $v0, $v1
    bltz $a0, .L800A8B04
     sw $v0, 0x28($a1)
    lw $v1, 0x18($a1)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A8B04
     nop
    lw $v0, 0x38($a1)
    sw $v1, 0x28($a1)
    sw $zero, 0x38($a1)
    sh $zero, 0x12($a1)
    sw $v0, 0x40($a1)
    ori $v0, $zero, 0x1
    lui $at, %hi(script_events)
    sb $v0, %lo(script_events)($at)
    lw $v1, 0x40($a1)
    nop
    slti $v0, $v1, 0x1001
    bne $v0, $zero, .L800A8AFC
     ori $v0, $zero, 0x1000
    addiu $v0, $v1, -0x1000
    j .L800A8B18
     sw $v0, 0x40($a1)
.L800A8AFC:
    j .L800A8B18
     sw $v0, 0x40($a1)
.L800A8B04:
    lhu $v0, 0x12($a1)
    ori $v1, $zero, 0x1000
    sw $v1, 0x40($a1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x12($a1)
.L800A8B18:
    jr $ra
     nop

# @routine snobo 800A8B20 TurnTowardAngle
# WHAT IT DOES: Turns an angle toward another one, the shorter way round.
# HOW: The way up from the present angle to the other is worked out as 0 to 0xFFF. Below half a turn it is taken as
#      it is, else as a way down, and either is cut to the most that is allowed. The new angle is between 0 and
#      0xFFF.
# Entry: the angle to reach, the present one, the most it may change. Exit: the new angle.
.section .text.TurnTowardAngle, "ax", @progbits
.globl TurnTowardAngle
TurnTowardAngle:
    andi $a0, $a0, 0xFFF
    andi $v0, $a1, 0xFFF
    subu $a0, $a0, $v0
    bgez $a0, .L800A8B3C
     slti $v0, $a0, 0x800
    addiu $a0, $a0, 0x1000
    slti $v0, $a0, 0x800
.L800A8B3C:
    bne $v0, $zero, .L800A8B50
     slt $v0, $a2, $a0
    addiu $a0, $a0, -0x1000
    subu $a2, $zero, $a2
    slt $v0, $a0, $a2
.L800A8B50:
    beq $v0, $zero, .L800A8B5C
     nop
    addu $a0, $a2, $zero
.L800A8B5C:
    addu $v0, $a1, $a0
    jr $ra
     andi $v0, $v0, 0xFFF

# @routine snobo 800A8B68 BounceRider
# WHAT IT DOES: Decides what a hit against the edge does to the rider.
# HOW: A table holds nine answers for each of his steps, by three grades of speed and three of the angle: 255 is
#      nothing, 254 is a scrape that costs a quarter of the speed, all others are the step he goes on with. For step 8
#      the side of the course chooses between 8 and 9.
# Entry: the rider, the angle between his way and the edge. Exit: his step or his speed is changed.
.section .text.BounceRider, "ax", @progbits
.globl BounceRider
BounceRider:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lbu $v0, 0xC($s0)
    lh $a0, 0x14($s0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    slti $v0, $a0, 0x201
    bne $v0, $zero, .L800A8B9C
     slti $v0, $a0, 0x501
    addiu $v1, $v1, 0x1
.L800A8B9C:
    bne $v0, $zero, .L800A8BA8
     slti $v0, $a1, 0x201
    addiu $v1, $v1, 0x1
.L800A8BA8:
    bne $v0, $zero, .L800A8BB4
     slti $v0, $a1, 0x401
    addiu $v1, $v1, 0x3
.L800A8BB4:
    bne $v0, $zero, .L800A8BC0
     nop
    addiu $v1, $v1, 0x3
.L800A8BC0:
    lui $at, %hi(bounce_answers)
    addu $at, $at, $v1
    lbu $s1, %lo(bounce_answers)($at)
    ori $v0, $zero, 0xFE
    andi $v1, $s1, 0xFFFF
    beq $v1, $v0, .L800A8C08
     slti $v0, $v1, 0xFF
    beq $v0, $zero, .L800A8BF4
     ori $v0, $zero, 0x8
    beq $v1, $v0, .L800A8C3C
     lui $v1, 0x2AAA
    j .L800A8C8C
     ori $a0, $zero, 0x3
.L800A8BF4:
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800A8C8C
     ori $a0, $zero, 0x3
    j .L800A8C9C
     nop
.L800A8C08:
    ori $a0, $zero, 0x3
    ori $a1, $zero, 0x135
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
    lw $v0, 0x34($s0)
    lw $v1, 0x3C($s0)
    sra $a0, $v0, 2
    subu $v0, $v0, $a0
    sw $v0, 0x34($s0)
    sra $v0, $v1, 2
    subu $v1, $v1, $v0
    j .L800A8C9C
     sw $v1, 0x3C($s0)
.L800A8C3C:
    lui $v0, %hi(face_number)
    lhu $v0, %lo(face_number)($v0)
    ori $v1, $v1, 0xAAAB
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x7
    bne $a0, $zero, .L800A8C8C
     ori $a0, $zero, 0x3
    addiu $s1, $s1, 0x1
.L800A8C8C:
    ori $a1, $zero, 0xEF
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
    sh $s1, 0xC($s0)
.L800A8C9C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
