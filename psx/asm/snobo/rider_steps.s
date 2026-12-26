# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800A7284 RiderAnimate
# WHAT IT DOES: A step in which only the animation runs.
# HOW: When the step is new, three values of the rider are cleared. No button is looked at, so the next step comes
#      from the script.
# Entry: see above. Exit: nothing.
.section .text.RiderAnimate, "ax", @progbits
.globl RiderAnimate
RiderAnimate:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800A72A8
     sw $ra, 0x10($sp)
    lui $at, %hi(D_800DB264)
    sh $zero, %lo(D_800DB264)($at)
    lui $at, %hi(D_800DB262)
    sh $zero, %lo(D_800DB262)($at)
    lui $at, %hi(D_800DB260)
    sh $zero, %lo(D_800DB260)($at)
.L800A72A8:
    jal UpdateRiderAnimation
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A72C0 RiderRide
# WHAT IT DOES: The step of riding straight on.
# HOW: Looks at the buttons for the next step: a jump, a turn to a side, braking, pushing off. A slow rider does not
#      turn, he only looks to the side.
# Entry: see above. Exit: the rider's step may be another one.
.section .text.RiderRide, "ax", @progbits
.globl RiderRide
RiderRide:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lh $v0, 0x14($s0)
    sh $zero, 0x72($s0)
    sh $zero, 0x66($s0)
    slti $v0, $v0, 0x100
    lui $at, %hi(script_choice)
    sb $v0, %lo(script_choice)($at)
    jal UpdateRiderAnimation
     nop
    lui $v0, %hi(snowboard_buttons_pressed)
    lw $v0, %lo(snowboard_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A732C
     nop
    lh $v0, 0x12($s0)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800A732C
     nop
    jal ChooseRiderJump
     addu $a0, $s0, $zero
    j .L800A73E8
     sh $v0, 0xC($s0)
.L800A732C:
    lui $v1, %hi(snowboard_buttons_held)
    lw $v1, %lo(snowboard_buttons_held)($v1)
    nop
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800A736C
     andi $v0, $v1, 0x2000
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x21
    beq $v0, $zero, .L800A73E4
     ori $v0, $zero, 0x11
    lhu $v0, 0x76($s0)
    nop
    addiu $v0, $v0, -0x20
    j .L800A73E8
     sh $v0, 0x76($s0)
.L800A736C:
    beq $v0, $zero, .L800A739C
     andi $v0, $v1, 0x4080
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x21
    beq $v0, $zero, .L800A73E4
     ori $v0, $zero, 0x12
    lhu $v0, 0x76($s0)
    nop
    addiu $v0, $v0, 0x20
    j .L800A73E8
     sh $v0, 0x76($s0)
.L800A739C:
    beq $v0, $zero, .L800A73B8
     nop
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x101
    beq $v0, $zero, .L800A73E4
     ori $v0, $zero, 0x16
.L800A73B8:
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x100
    beq $v0, $zero, .L800A73E8
     nop
    lui $v0, %hi(snowboard_buttons_held)
    lw $v0, %lo(snowboard_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800A73E8
     ori $v0, $zero, 0x2
.L800A73E4:
    sh $v0, 0xC($s0)
.L800A73E8:
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A7404 RiderTurnLeft
# WHAT IT DOES: The step of turning to the left.
# HOW: The lean grows by 1 or 2 a frame, up to 32, or to 128 for a sharp turn, and falls when the button is let go.
#      The pose is mixed from two by the lean. Too much lean at a high speed lets him fall. When the lean is gone he
#      rides straight on, or turns to the other side.
# Entry: see above. Exit: the rider's step may be another one.
.section .text.RiderTurnLeft, "ax", @progbits
.globl RiderTurnLeft
RiderTurnLeft:
    addiu $sp, $sp, -0x38
    sw $s0, 0x28($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x2C($sp)
    addu $s1, $a2, $zero
    beq $a1, $zero, .L800A748C
     sw $ra, 0x30($sp)
    lui $a1, %hi(pose_from)
    addiu $a1, $a1, %lo(pose_from)
    lui $a0, %hi(D_800D5758)
    addiu $a0, $a0, %lo(D_800D5758)
    ori $v1, $zero, 0x1C
    addiu $a2, $zero, -0x1
    sh $zero, 0x72($s0)
    sh $zero, 0x10($s0)
    sh $zero, 0xA($s0)
.L800A7444:
    lw $v0, 0x0($a0)
    addiu $a0, $a0, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a1)
    bne $v1, $a2, .L800A7444
     addiu $a1, $a1, 0x4
    lui $a1, %hi(pose_offset)
    addiu $a1, $a1, %lo(pose_offset)
    lui $a0, %hi(pose_offset_from)
    addiu $a0, $a0, %lo(pose_offset_from)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
.L800A748C:
    lui $v1, %hi(snowboard_buttons_held)
    lw $v1, %lo(snowboard_buttons_held)($v1)
    nop
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800A74B4
     andi $v0, $v1, 0xC
    beq $v0, $zero, .L800A74B8
     ori $a3, $zero, 0x20
    j .L800A74B8
     ori $a3, $zero, 0x80
.L800A74B4:
    addu $a3, $zero, $zero
.L800A74B8:
    lui $v0, %hi(snowboard_buttons_held)
    lw $v0, %lo(snowboard_buttons_held)($v0)
    nop
    andi $v0, $v0, 0xC
    beq $v0, $zero, .L800A74D4
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x2
.L800A74D4:
    bne $a3, $zero, .L800A74E0
     nop
    sll $a0, $a0, 1
.L800A74E0:
    lh $a1, 0x10($s0)
    nop
    slt $v0, $a1, $a3
    beq $v0, $zero, .L800A7518
     addu $v1, $a1, $zero
    addu $v0, $v1, $a0
    sh $v0, 0x10($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $a3, $v0
    beq $v0, $zero, .L800A7538
     nop
    j .L800A7538
     sh $a3, 0x10($s0)
.L800A7518:
    slt $v0, $a3, $a1
    beq $v0, $zero, .L800A7538
     subu $v0, $v1, $a0
    sh $v0, 0x10($s0)
    sll $v0, $v0, 16
    bgez $v0, .L800A7538
     nop
    sh $zero, 0x10($s0)
.L800A7538:
    lh $a3, 0x10($s0)
    nop
    slti $v0, $a3, 0x21
    bne $v0, $zero, .L800A7560
     ori $v0, $zero, 0x20
    subu $v0, $v0, $a3
    sll $v0, $v0, 3
    sh $v0, 0x66($s0)
    j .L800A7564
     ori $a3, $zero, 0x20
.L800A7560:
    sh $zero, 0x66($s0)
.L800A7564:
    lui $a0, %hi(pose_from)
    addiu $a0, $a0, %lo(pose_from)
    lui $a1, %hi(D_800D4368)
    addiu $a1, $a1, %lo(D_800D4368)
    lui $a2, %hi(pose_offset_from)
    addiu $a2, $a2, %lo(pose_offset_from)
    sll $v0, $a3, 7
    lui $a3, %hi(D_800D6F66)
    addiu $a3, $a3, %lo(D_800D6F66)
    jal MixRiderPoses
     sw $v0, 0x10($sp)
    lhu $v0, 0x10($s0)
    nop
    sll $v1, $v0, 16
    sra $v0, $v1, 16
    slti $v0, $v0, 0x21
    bne $v0, $zero, .L800A75BC
     nop
    lhu $v0, 0xA($s0)
    sra $v1, $v1, 21
    j .L800A75D0
     addu $v0, $v0, $v1
.L800A75BC:
    lh $v0, 0xA($s0)
    nop
    beq $v0, $zero, .L800A75D4
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
.L800A75D0:
    sh $v0, 0xA($s0)
.L800A75D4:
    addu $a0, $s0, $zero
    lh $a1, 0x10($s0)
    addu $a2, $s1, $zero
    jal TurnRiderCourse
     subu $a1, $zero, $a1
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    jal LosesRiderFooting
     addu $a0, $s0, $zero
    bne $v0, $zero, .L800A76C8
     ori $v0, $zero, 0x17
    lui $v0, %hi(snowboard_buttons_pressed)
    lw $v0, %lo(snowboard_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A763C
     nop
    lh $v0, 0x12($s0)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800A763C
     nop
    jal ChooseRiderJump
     addu $a0, $s0, $zero
    j .L800A76CC
     sh $v0, 0xC($s0)
.L800A763C:
    lh $v0, 0x10($s0)
    nop
    bne $v0, $zero, .L800A7670
     nop
    lui $v0, %hi(snowboard_buttons_held)
    lw $v0, %lo(snowboard_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L800A7668
     ori $v1, $zero, 0x1
    ori $v1, $zero, 0x12
.L800A7668:
    j .L800A76CC
     sh $v1, 0xC($s0)
.L800A7670:
    lui $v0, %hi(snowboard_buttons_held)
    lw $v0, %lo(snowboard_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x4080
    beq $v0, $zero, .L800A769C
     nop
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x101
    beq $v0, $zero, .L800A76C8
     ori $v0, $zero, 0x16
.L800A769C:
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x100
    beq $v0, $zero, .L800A76CC
     nop
    lui $v0, %hi(snowboard_buttons_held)
    lw $v0, %lo(snowboard_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800A76CC
     ori $v0, $zero, 0x2
.L800A76C8:
    sh $v0, 0xC($s0)
.L800A76CC:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine snobo 800A76E4 RiderTurnRight
# WHAT IT DOES: The step of turning to the right.
# HOW: The same as the turn to the left, with the other pose and the other signs.
# Entry: see above. Exit: the rider's step may be another one.
.section .text.RiderTurnRight, "ax", @progbits
.globl RiderTurnRight
RiderTurnRight:
    addiu $sp, $sp, -0x38
    sw $s0, 0x28($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x2C($sp)
    addu $s1, $a2, $zero
    beq $a1, $zero, .L800A776C
     sw $ra, 0x30($sp)
    lui $a1, %hi(pose_from)
    addiu $a1, $a1, %lo(pose_from)
    lui $a0, %hi(D_800D5758)
    addiu $a0, $a0, %lo(D_800D5758)
    ori $v1, $zero, 0x1C
    addiu $a2, $zero, -0x1
    sh $zero, 0x72($s0)
    sh $zero, 0x10($s0)
    sh $zero, 0xA($s0)
.L800A7724:
    lw $v0, 0x0($a0)
    addiu $a0, $a0, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a1)
    bne $v1, $a2, .L800A7724
     addiu $a1, $a1, 0x4
    lui $a1, %hi(pose_offset)
    addiu $a1, $a1, %lo(pose_offset)
    lui $a0, %hi(pose_offset_from)
    addiu $a0, $a0, %lo(pose_offset_from)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
.L800A776C:
    lui $v1, %hi(snowboard_buttons_held)
    lw $v1, %lo(snowboard_buttons_held)($v1)
    nop
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L800A7794
     andi $v0, $v1, 0xC
    beq $v0, $zero, .L800A7798
     ori $a3, $zero, 0x20
    j .L800A7798
     ori $a3, $zero, 0x80
.L800A7794:
    addu $a3, $zero, $zero
.L800A7798:
    lui $v0, %hi(snowboard_buttons_held)
    lw $v0, %lo(snowboard_buttons_held)($v0)
    nop
    andi $v0, $v0, 0xC
    beq $v0, $zero, .L800A77B4
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x2
.L800A77B4:
    bne $a3, $zero, .L800A77C0
     nop
    sll $a0, $a0, 1
.L800A77C0:
    lh $a1, 0x10($s0)
    nop
    slt $v0, $a1, $a3
    beq $v0, $zero, .L800A77F8
     addu $v1, $a1, $zero
    addu $v0, $v1, $a0
    sh $v0, 0x10($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $a3, $v0
    beq $v0, $zero, .L800A7818
     nop
    j .L800A7818
     sh $a3, 0x10($s0)
.L800A77F8:
    slt $v0, $a3, $a1
    beq $v0, $zero, .L800A7818
     subu $v0, $v1, $a0
    sh $v0, 0x10($s0)
    sll $v0, $v0, 16
    bgez $v0, .L800A7818
     nop
    sh $zero, 0x10($s0)
.L800A7818:
    lh $a3, 0x10($s0)
    nop
    slti $v0, $a3, 0x21
    bne $v0, $zero, .L800A783C
     addiu $v0, $a3, -0x20
    sll $v0, $v0, 3
    sh $v0, 0x66($s0)
    j .L800A7840
     ori $a3, $zero, 0x20
.L800A783C:
    sh $zero, 0x66($s0)
.L800A7840:
    lui $a0, %hi(pose_from)
    addiu $a0, $a0, %lo(pose_from)
    lui $a1, %hi(D_800D42F4)
    addiu $a1, $a1, %lo(D_800D42F4)
    lui $a2, %hi(pose_offset_from)
    addiu $a2, $a2, %lo(pose_offset_from)
    sll $v0, $a3, 7
    lui $a3, %hi(D_800D6F60)
    addiu $a3, $a3, %lo(D_800D6F60)
    jal MixRiderPoses
     sw $v0, 0x10($sp)
    lhu $v0, 0x10($s0)
    nop
    sll $v1, $v0, 16
    sra $v0, $v1, 16
    slti $v0, $v0, 0x21
    bne $v0, $zero, .L800A7898
     nop
    lhu $v0, 0xA($s0)
    sra $v1, $v1, 21
    j .L800A78AC
     addu $v0, $v0, $v1
.L800A7898:
    lh $v0, 0xA($s0)
    nop
    beq $v0, $zero, .L800A78B0
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
.L800A78AC:
    sh $v0, 0xA($s0)
.L800A78B0:
    addu $a0, $s0, $zero
    lh $a1, 0x10($s0)
    jal TurnRiderCourse
     addu $a2, $s1, $zero
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    jal LosesRiderFooting
     addu $a0, $s0, $zero
    bne $v0, $zero, .L800A79A0
     ori $v0, $zero, 0x18
    lui $v0, %hi(snowboard_buttons_pressed)
    lw $v0, %lo(snowboard_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A7914
     nop
    lh $v0, 0x12($s0)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800A7914
     nop
    jal ChooseRiderJump
     addu $a0, $s0, $zero
    j .L800A79A4
     sh $v0, 0xC($s0)
.L800A7914:
    lh $v0, 0x10($s0)
    nop
    bne $v0, $zero, .L800A7948
     nop
    lui $v0, %hi(snowboard_buttons_held)
    lw $v0, %lo(snowboard_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L800A7940
     ori $v1, $zero, 0x1
    ori $v1, $zero, 0x11
.L800A7940:
    j .L800A79A4
     sh $v1, 0xC($s0)
.L800A7948:
    lui $v0, %hi(snowboard_buttons_held)
    lw $v0, %lo(snowboard_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x4080
    beq $v0, $zero, .L800A7974
     nop
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x101
    beq $v0, $zero, .L800A79A0
     ori $v0, $zero, 0x16
.L800A7974:
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x100
    beq $v0, $zero, .L800A79A4
     nop
    lui $v0, %hi(snowboard_buttons_held)
    lw $v0, %lo(snowboard_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800A79A4
     ori $v0, $zero, 0x2
.L800A79A0:
    sh $v0, 0xC($s0)
.L800A79A4:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine snobo 800A79BC ChooseRiderJump
# WHAT IT DOES: Chooses the jump the rider makes.
# HOW: A fast rider on ground of kind 8, or on a piece with flag 1, makes the big jump 6. Otherwise the buttons left
#      and right choose between 5, 4 and 3.
# Entry: the rider. Exit: the step.
.section .text.ChooseRiderJump, "ax", @progbits
.globl ChooseRiderJump
ChooseRiderJump:
    lh $v0, 0x14($a0)
    nop
    slti $v0, $v0, 0x401
    bne $v0, $zero, .L800A7A18
     nop
    lui $v0, %hi(ground_kind)
    lbu $v0, %lo(ground_kind)($v0)
    nop
    andi $v0, $v0, 0x8
    bne $v0, $zero, .L800A7A44
     ori $v0, $zero, 0x6
    lui $v0, %hi(course_part)
    lw $v0, %lo(course_part)($v0)
    lui $v1, %hi(piece_in_part)
    lh $v1, %lo(piece_in_part)($v1)
    lw $v0, 0xC($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A7A44
     ori $v0, $zero, 0x6
.L800A7A18:
    lui $v1, %hi(snowboard_buttons_held)
    lw $v1, %lo(snowboard_buttons_held)($v1)
    nop
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800A7A38
     andi $v1, $v1, 0x2000
    j .L800A7A44
     ori $v0, $zero, 0x5
.L800A7A38:
    bne $v1, $zero, .L800A7A44
     ori $v0, $zero, 0x4
    ori $v0, $zero, 0x3
.L800A7A44:
    jr $ra
     nop

# @routine snobo 800A7A4C TurnRiderCourse
# WHAT IT DOES: Turns the rider's movement by his lean and slows him down for it.
# HOW: The faster he is, the less he turns. In the air the turn gets weaker from the ninth frame on and ends with the
#      24th.
# Entry: the rider, the lean, the fast RAM. Exit: his movement is changed.
.section .text.TurnRiderCourse, "ax", @progbits
.globl TurnRiderCourse
TurnRiderCourse:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lh $a0, 0x12($s3)
    nop
    slti $v0, $a0, 0x19
    beq $v0, $zero, .L800A7B80
     addu $s0, $a2, $zero
    lh $v0, 0x14($s3)
    nop
    mult $v0, $v0
    mflo $v0
    sra $s2, $v0, 15
    ori $v0, $zero, 0x180
    subu $v0, $v0, $s2
    mult $s1, $v0
    mflo $v1
    lui $v0, 0x2AAA
    ori $v0, $v0, 0xAAAB
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 6
    subu $s1, $v0, $v1
    slti $v0, $a0, 0x9
    bne $v0, $zero, .L800A7AE0
     addiu $a1, $s3, 0x34
    ori $v0, $zero, 0x18
    subu $v0, $v0, $a0
    mult $s1, $v0
    mflo $v0
    sra $s1, $v0, 4
.L800A7AE0:
    andi $v0, $s1, 0x3FFC
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a0, 0x2($v0)
    ori $v0, $zero, 0x1000
    addiu $a2, $s0, 0x20
    sh $zero, 0x42($s0)
    sh $zero, 0x46($s0)
    sh $v0, 0x48($s0)
    sh $zero, 0x4A($s0)
    sh $zero, 0x4E($s0)
    sh $v1, 0x44($s0)
    subu $v1, $zero, $v1
    sh $a0, 0x40($s0)
    sh $a0, 0x50($s0)
    addiu $a0, $s0, 0x40
    jal ApplyMatrixLV
     sh $v1, 0x4C($s0)
    bgez $s1, .L800A7B3C
     addu $v0, $s1, $zero
    subu $v0, $zero, $v0
.L800A7B3C:
    mult $s2, $v0
    ori $v1, $zero, 0x4000
    mflo $v0
    sra $v0, $v0, 4
    subu $v1, $v1, $v0
    lw $v0, 0x20($s0)
    sra $s2, $v1, 2
    mult $s2, $v0
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x34($s3)
    lw $v0, 0x28($s0)
    nop
    mult $s2, $v0
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x3C($s3)
.L800A7B80:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo 800A7BA0 LosesRiderFooting
# WHAT IT DOES: Tells whether the rider leans too much for his speed.
# HOW: The lean allowed is 140 less a 65536th of the square of his speed. That is 76 at a speed of 0x800, so only a
#      sharp turn can be too much there.
# Entry: the rider. Exit: 1 when he does.
.section .text.LosesRiderFooting, "ax", @progbits
.globl LosesRiderFooting
LosesRiderFooting:
    lh $v0, 0x14($a0)
    nop
    mult $v0, $v0
    lh $a0, 0x10($a0)
    ori $v0, $zero, 0x8C
    mflo $v1
    sra $v1, $v1, 16
    subu $v0, $v0, $v1
    jr $ra
     slt $v0, $v0, $a0

# @routine snobo 800A7BC8 RunRiderJump
# WHAT IT DOES: A step in which the animation runs and the rider looks where he goes.
# HOW: The lean that is shown is taken away in every frame, then the script runs, and then he is turned towards his
#      movement. The next step comes from the script. The three smaller jumps have this routine.
# Entry: see above. Exit: nothing.
.section .text.RunRiderJump, "ax", @progbits
.globl RunRiderJump
RunRiderJump:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal UpdateRiderAnimation
     sh $zero, 0x66($s0)
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A7BFC RunRiderBigJump
# WHAT IT DOES: The step of the big jump: the animation runs and the rider looks where he goes.
# HOW: The code is that of the routine before it, word for word. The table of the steps names this one for the big
#      jump.
# Entry: see above. Exit: nothing.
.section .text.RunRiderBigJump, "ax", @progbits
.globl RunRiderBigJump
RunRiderBigJump:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal UpdateRiderAnimation
     sh $zero, 0x66($s0)
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A7C30 StumbleRider
# WHAT IT DOES: The steps after a hit against the edge: the rider staggers.
# HOW: He loses half of his speed, and his way turns by itself, less with every frame. The buttons left and right turn
#      it by a random amount more.
# Entry: see above; step 8 staggers to one side, the others to the other. Exit: one more mistake is counted.
.section .text.StumbleRider, "ax", @progbits
.globl StumbleRider
StumbleRider:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    beq $a1, $zero, .L800A7C98
     sw $ra, 0x18($sp)
    lbu $v1, 0xC($s0)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L800A7C60
     ori $a0, $zero, 0x18
    addiu $a0, $zero, -0x18
.L800A7C60:
    lui $v0, %hi(mistake_count)
    lhu $v0, %lo(mistake_count)($v0)
    lw $v1, 0x34($s0)
    sh $a0, 0x4($s0)
    lw $a0, 0x3C($s0)
    sh $zero, 0x66($s0)
    sh $zero, 0x72($s0)
    addiu $v0, $v0, 0x1
    sra $v1, $v1, 1
    sra $a0, $a0, 1
    sw $v1, 0x34($s0)
    sw $a0, 0x3C($s0)
    lui $at, %hi(mistake_count)
    sh $v0, %lo(mistake_count)($at)
.L800A7C98:
    lui $v1, %hi(snowboard_buttons_held)
    lw $v1, %lo(snowboard_buttons_held)($v1)
    nop
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800A7CC8
     andi $v0, $v1, 0x2000
    jal func_80042DA8
     nop
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x4
    j .L800A7CE0
     subu $v1, $zero, $v0
.L800A7CC8:
    beq $v0, $zero, .L800A7CE0
     addu $v1, $zero, $zero
    jal func_80042DA8
     nop
    andi $v0, $v0, 0xF
    addiu $v1, $v0, 0x4
.L800A7CE0:
    lhu $v0, 0x4($s0)
    addiu $a0, $s1, 0x40
    addu $v0, $v1, $v0
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a1, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $zero, 0x42($s1)
    sh $zero, 0x46($s1)
    sh $v0, 0x48($s1)
    sh $zero, 0x4A($s1)
    sh $zero, 0x4E($s1)
    sh $v1, 0x44($s1)
    subu $v1, $zero, $v1
    sh $a1, 0x40($s1)
    sh $a1, 0x50($s1)
    addiu $a1, $s0, 0x34
    addu $a2, $a1, $zero
    jal ApplyMatrixLV
     sh $v1, 0x4C($s1)
    lh $v0, 0x4($s0)
    nop
    beq $v0, $zero, .L800A7D68
     nop
    blez $v0, .L800A7D60
     nop
    j .L800A7D64
     addiu $v0, $v0, -0x2
.L800A7D60:
    addiu $v0, $v0, 0x2
.L800A7D64:
    sh $v0, 0x4($s0)
.L800A7D68:
    jal UpdateRiderAnimation
     nop
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800A7D90 PushRiderOff
# WHAT IT DOES: The step of pushing off with a foot, which gives a slow rider speed.
# HOW: The animation says through script_signal in which frames he is pushed, 12288 a frame in the way he looks. He turns
#      quickly while he is slow. The animation is told to end when he is fast enough or the button is let go.
# Entry: see above. Exit: nothing.
.section .text.PushRiderOff, "ax", @progbits
.globl PushRiderOff
PushRiderOff:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    beq $a1, $zero, .L800A7DB4
     sw $ra, 0x18($sp)
    ori $v0, $zero, 0x1
    sh $v0, 0x72($s1)
.L800A7DB4:
    lui $v0, %hi(script_signal)
    lbu $v0, %lo(script_signal)($v0)
    nop
    beq $v0, $zero, .L800A7E68
     addiu $a0, $s0, 0x40
    addiu $v0, $zero, -0x3000
    addiu $a1, $s0, 0x20
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    sw $zero, 0x20($s0)
    sw $zero, 0x24($s0)
    sw $v0, 0x28($s0)
    lhu $v0, 0x76($s1)
    addu $a2, $a1, $zero
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a3, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $zero, 0x42($s0)
    sh $zero, 0x46($s0)
    sh $v0, 0x48($s0)
    sh $zero, 0x4A($s0)
    sh $zero, 0x4E($s0)
    sh $v1, 0x44($s0)
    subu $v1, $zero, $v1
    sh $a3, 0x40($s0)
    sh $v1, 0x4C($s0)
    jal ApplyMatrixLV
     sh $a3, 0x50($s0)
    lw $v0, 0x34($s1)
    lw $v1, 0x20($s0)
    nop
    addu $v0, $v0, $v1
    lw $v1, 0x3C($s1)
    sw $v0, 0x34($s1)
    lui $v0, %hi(script_signal)
    lbu $v0, %lo(script_signal)($v0)
    lw $a0, 0x28($s0)
    addiu $v0, $v0, -0x1
    addu $v1, $v1, $a0
    lui $at, %hi(script_signal)
    sb $v0, %lo(script_signal)($at)
    sw $v1, 0x3C($s1)
.L800A7E68:
    ori $v1, $zero, 0x20
    lhu $v0, 0x14($s1)
    lui $a0, %hi(snowboard_buttons_held)
    lw $a0, %lo(snowboard_buttons_held)($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    andi $v0, $a0, 0x8000
    beq $v0, $zero, .L800A7E98
     andi $v0, $a0, 0x2000
    j .L800A7EA4
     subu $v1, $zero, $v1
.L800A7E98:
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    and $v1, $v1, $v0
.L800A7EA4:
    sll $v0, $v1, 16
    beq $v0, $zero, .L800A7F10
     addiu $a0, $s0, 0x40
    addiu $a1, $s1, 0x34
    lhu $v0, 0x76($s1)
    addu $a2, $a1, $zero
    addu $v0, $v1, $v0
    sh $v0, 0x76($s1)
    andi $v0, $v1, 0xFFF
    sll $v0, $v0, 2
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a3, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $zero, 0x42($s0)
    sh $zero, 0x46($s0)
    sh $v0, 0x48($s0)
    sh $zero, 0x4A($s0)
    sh $zero, 0x4E($s0)
    sh $v1, 0x44($s0)
    subu $v1, $zero, $v1
    sh $a3, 0x40($s0)
    sh $v1, 0x4C($s0)
    jal ApplyMatrixLV
     sh $a3, 0x50($s0)
.L800A7F10:
    lh $v0, 0x14($s1)
    nop
    slti $v0, $v0, 0x100
    beq $v0, $zero, .L800A7F3C
     addu $v1, $zero, $zero
    lui $v0, %hi(snowboard_buttons_held)
    lw $v0, %lo(snowboard_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x1000
    bne $v0, $zero, .L800A7F40
     nop
.L800A7F3C:
    ori $v1, $zero, 0x1
.L800A7F40:
    lui $at, %hi(script_choice)
    sb $v1, %lo(script_choice)($at)
    jal UpdateRiderAnimation
     nop
    lbu $v1, 0xC($s1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A7F64
     nop
    sh $zero, 0x72($s1)
.L800A7F64:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800A7F7C GetRiderUp
# WHAT IT DOES: The step in which the rider sits after a fall: he stands still and is then turned back to the course.
# HOW: When the step is new he loses his movement and is held, and the way he sits is handed to the script as its
#      choice. From the moment the script sets its count, he turns towards the way the course goes, by 16 a frame at
#      most.
# Entry: see above; fall_pose_choice has the way he sits. Exit: nothing.
.section .text.GetRiderUp, "ax", @progbits
.globl GetRiderUp
GetRiderUp:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800A7FB4
     sw $ra, 0x14($sp)
    lui $v1, %hi(fall_pose_choice)
    lbu $v1, %lo(fall_pose_choice)($v1)
    lw $v0, 0x0($s0)
    sw $zero, 0x34($s0)
    sw $zero, 0x3C($s0)
    ori $v0, $v0, 0x1
    lui $at, %hi(script_choice)
    sb $v1, %lo(script_choice)($at)
    sw $v0, 0x0($s0)
.L800A7FB4:
    jal UpdateRiderAnimation
     nop
    lui $v0, %hi(script_signal)
    lbu $v0, %lo(script_signal)($v0)
    nop
    beq $v0, $zero, .L800A7FE8
     nop
    lui $a0, %hi(path_angle)
    lh $a0, %lo(path_angle)($a0)
    lh $a1, 0x76($s0)
    jal TurnTowardAngle
     ori $a2, $zero, 0x10
    sh $v0, 0x76($s0)
.L800A7FE8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A7FFC HoldRiderStill
# WHAT IT DOES: A step in which the rider stands still, until the button up is held.
# HOW: When the step is new he loses his movement and is held. In every frame the script is told by its choice, 1 or
#      0, whether the button is held, and the script then leads to the next step.
# Entry: see above. Exit: nothing.
.section .text.HoldRiderStill, "ax", @progbits
.globl HoldRiderStill
HoldRiderStill:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800A801C
     sw $ra, 0x10($sp)
    lw $v0, 0x0($a0)
    sw $zero, 0x3C($a0)
    sw $zero, 0x34($a0)
    ori $v0, $v0, 0x1
    sw $v0, 0x0($a0)
.L800A801C:
    lui $v0, %hi(snowboard_buttons_held)
    lw $v0, %lo(snowboard_buttons_held)($v0)
    nop
    srl $v0, $v0, 12
    andi $v0, $v0, 0x1
    lui $at, %hi(script_choice)
    sb $v0, %lo(script_choice)($at)
    jal UpdateRiderAnimation
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A8050 RiderBrake
# WHAT IT DOES: The step of braking.
# HOW: The rider goes into the pose of braking by 2 a frame up to 32 while a button for it is held, and out of it when
#      not. On the ground he loses a 32nd of his speed with every frame. When he stands upright again he rides on.
# Entry: see above. Exit: the rider's step may be another one.
.section .text.RiderBrake, "ax", @progbits
.globl RiderBrake
RiderBrake:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800A8074
     sw $ra, 0x1C($sp)
    ori $v0, $zero, 0x4
    sh $zero, 0x4($s0)
    sh $zero, 0x10($s0)
    sh $v0, 0x72($s0)
.L800A8074:
    lui $v0, %hi(snowboard_buttons_held)
    lw $v0, %lo(snowboard_buttons_held)($v0)
    lh $v1, 0x10($s0)
    andi $v0, $v0, 0x4080
    beq $v0, $zero, .L800A809C
     addu $a0, $zero, $zero
    lh $v0, 0x4($s0)
    nop
    sltiu $v0, $v0, 0x1
    sll $a0, $v0, 5
.L800A809C:
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A80B0
     slt $v0, $a0, $v1
    j .L800A80C8
     addiu $v1, $v1, 0x2
.L800A80B0:
    beq $v0, $zero, .L800A80C8
     nop
    addiu $v1, $v1, -0x2
    bgez $v1, .L800A80CC
     sll $a0, $v1, 5
    addu $v1, $zero, $zero
.L800A80C8:
    sll $a0, $v1, 5
.L800A80CC:
    addiu $a0, $a0, 0x800
    jal rsin
     sh $v1, 0x10($s0)
    lui $a0, %hi(D_800D4280)
    addiu $a0, $a0, %lo(D_800D4280)
    subu $v0, $zero, $v0
    lui $a2, %hi(D_800D6F5A)
    addiu $a2, $a2, %lo(D_800D6F5A)
    addiu $a1, $a0, 0x26F8
    addiu $a3, $a2, 0x204
    jal MixRiderPoses
     sw $v0, 0x10($sp)
    lh $v0, 0x12($s0)
    nop
    bne $v0, $zero, .L800A8130
     addu $a0, $s0, $zero
    lw $v0, 0x34($s0)
    lw $v1, 0x3C($s0)
    sra $a1, $v0, 5
    subu $v0, $v0, $a1
    sw $v0, 0x34($s0)
    sra $v0, $v1, 5
    subu $v1, $v1, $v0
    jal TurnRiderToCourse
     sw $v1, 0x3C($s0)
.L800A8130:
    lh $v0, 0x10($s0)
    nop
    bne $v0, $zero, .L800A8148
     ori $v0, $zero, 0x1
    sh $v0, 0xC($s0)
    sh $zero, 0x72($s0)
.L800A8148:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800A815C RiderSpinLeft
# WHAT IT DOES: The step of spinning to the left, after too sharp a turn.
# HOW: When the step is new the spin's speed is set to -128 a frame, still to be reached from 0, and its time to 64
#      frames. In every frame his way bends to the left by the lean he had, and then he is spun.
# Entry: see above. Exit: one more mistake is counted.
.section .text.RiderSpinLeft, "ax", @progbits
.globl RiderSpinLeft
RiderSpinLeft:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    beq $a1, $zero, .L800A81B0
     sw $s2, 0x18($sp)
    lui $v1, %hi(mistake_count)
    lhu $v1, %lo(mistake_count)($v1)
    addiu $v0, $zero, -0x80
    sh $v0, 0x4($s1)
    ori $v0, $zero, 0x40
    sh $zero, 0x6($s1)
    sh $v0, 0x8($s1)
    sh $zero, 0x66($s1)
    sh $zero, 0x72($s1)
    addiu $v1, $v1, 0x1
    lui $at, %hi(mistake_count)
    sh $v1, %lo(mistake_count)($at)
.L800A81B0:
    lh $v0, 0x10($s1)
    lh $a0, 0x12($s1)
    subu $s2, $zero, $v0
    slti $v0, $a0, 0x19
    beq $v0, $zero, .L800A82C8
     nop
    lh $v0, 0x14($s1)
    nop
    mult $v0, $v0
    mflo $v0
    sra $s3, $v0, 15
    ori $v0, $zero, 0x180
    subu $v0, $v0, $s3
    mult $s2, $v0
    mflo $v1
    lui $v0, 0x2AAA
    ori $v0, $v0, 0xAAAB
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 6
    subu $s2, $v0, $v1
    slti $v0, $a0, 0x9
    bne $v0, $zero, .L800A8228
     addiu $a1, $s1, 0x34
    ori $v0, $zero, 0x18
    subu $v0, $v0, $a0
    mult $s2, $v0
    mflo $v0
    sra $s2, $v0, 4
.L800A8228:
    addiu $a0, $s0, 0x40
    andi $v0, $s2, 0x3FFC
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a2, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $zero, 0x42($s0)
    sh $zero, 0x46($s0)
    sh $v0, 0x48($s0)
    sh $zero, 0x4A($s0)
    sh $zero, 0x4E($s0)
    sh $v1, 0x44($s0)
    subu $v1, $zero, $v1
    sh $a2, 0x40($s0)
    sh $a2, 0x50($s0)
    addiu $a2, $s0, 0x20
    jal ApplyMatrixLV
     sh $v1, 0x4C($s0)
    bgez $s2, .L800A8284
     addu $v0, $s2, $zero
    subu $v0, $zero, $v0
.L800A8284:
    mult $s3, $v0
    ori $v1, $zero, 0x4000
    mflo $v0
    sra $v0, $v0, 4
    subu $v1, $v1, $v0
    lw $v0, 0x20($s0)
    sra $s3, $v1, 2
    mult $s3, $v0
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x34($s1)
    lw $v0, 0x28($s0)
    nop
    mult $s3, $v0
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x3C($s1)
.L800A82C8:
    addu $a0, $s1, $zero
    jal TurnSpinningRider
     addu $a1, $s0, $zero
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo 800A82F4 RiderSpinRight
# WHAT IT DOES: The step of spinning to the right, after too sharp a turn.
# HOW: His way bends to the left here too: the original has the same sign in both steps.
# Entry: see above. Exit: one more mistake is counted.
.section .text.RiderSpinRight, "ax", @progbits
.globl RiderSpinRight
RiderSpinRight:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    beq $a1, $zero, .L800A8348
     sw $s2, 0x18($sp)
    lui $v1, %hi(mistake_count)
    lhu $v1, %lo(mistake_count)($v1)
    ori $v0, $zero, 0x80
    sh $v0, 0x4($s1)
    ori $v0, $zero, 0x40
    sh $zero, 0x6($s1)
    sh $v0, 0x8($s1)
    sh $zero, 0x66($s1)
    sh $zero, 0x72($s1)
    addiu $v1, $v1, 0x1
    lui $at, %hi(mistake_count)
    sh $v1, %lo(mistake_count)($at)
.L800A8348:
    lh $v0, 0x10($s1)
    lh $a0, 0x12($s1)
    subu $s2, $zero, $v0
    slti $v0, $a0, 0x19
    beq $v0, $zero, .L800A8460
     nop
    lh $v0, 0x14($s1)
    nop
    mult $v0, $v0
    mflo $v0
    sra $s3, $v0, 15
    ori $v0, $zero, 0x180
    subu $v0, $v0, $s3
    mult $s2, $v0
    mflo $v1
    lui $v0, 0x2AAA
    ori $v0, $v0, 0xAAAB
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 6
    subu $s2, $v0, $v1
    slti $v0, $a0, 0x9
    bne $v0, $zero, .L800A83C0
     addiu $a1, $s1, 0x34
    ori $v0, $zero, 0x18
    subu $v0, $v0, $a0
    mult $s2, $v0
    mflo $v0
    sra $s2, $v0, 4
.L800A83C0:
    addiu $a0, $s0, 0x40
    andi $v0, $s2, 0x3FFC
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a2, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $zero, 0x42($s0)
    sh $zero, 0x46($s0)
    sh $v0, 0x48($s0)
    sh $zero, 0x4A($s0)
    sh $zero, 0x4E($s0)
    sh $v1, 0x44($s0)
    subu $v1, $zero, $v1
    sh $a2, 0x40($s0)
    sh $a2, 0x50($s0)
    addiu $a2, $s0, 0x20
    jal ApplyMatrixLV
     sh $v1, 0x4C($s0)
    bgez $s2, .L800A841C
     addu $v0, $s2, $zero
    subu $v0, $zero, $v0
.L800A841C:
    mult $s3, $v0
    ori $v1, $zero, 0x4000
    mflo $v0
    sra $v0, $v0, 4
    subu $v1, $v1, $v0
    lw $v0, 0x20($s0)
    sra $s3, $v1, 2
    mult $s3, $v0
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x34($s1)
    lw $v0, 0x28($s0)
    nop
    mult $s3, $v0
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x3C($s1)
.L800A8460:
    addu $a0, $s1, $zero
    jal TurnSpinningRider
     addu $a1, $s0, $zero
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo 800A848C TurnSpinningRider
# WHAT IT DOES: Spins the rider.
# HOW: The spin comes up to its speed in eight frames, goes on until its time is over or he is slow, and stops in two
#      frames. Then the animation is told so.
# Entry: the rider, the fast RAM. Exit: nothing.
.section .text.TurnSpinningRider, "ax", @progbits
.globl TurnSpinningRider
TurnSpinningRider:
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    lh $v0, 0x14($a0)
    nop
    slti $v0, $v0, 0x200
    beq $v0, $zero, .L800A84AC
     nop
    sh $zero, 0x8($a0)
.L800A84AC:
    lh $v0, 0x8($a0)
    nop
    beq $v0, $zero, .L800A84F4
     nop
    lhu $v0, 0x4($a0)
    lh $v1, 0x6($a0)
    sll $a2, $v0, 16
    sra $v0, $a2, 16
    beq $v0, $v1, .L800A84E0
     addu $a1, $v1, $zero
    sra $v0, $a2, 19
    addu $v0, $a1, $v0
    sh $v0, 0x6($a0)
.L800A84E0:
    lhu $v0, 0x8($a0)
    nop
    addiu $v0, $v0, -0x1
    j .L800A852C
     sh $v0, 0x8($a0)
.L800A84F4:
    lh $v0, 0x6($a0)
    nop
    beq $v0, $zero, .L800A8520
     addu $v1, $v0, $zero
    lhu $v0, 0x4($a0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $v1, $v0
    j .L800A852C
     sh $v0, 0x6($a0)
.L800A8520:
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800FFC21)
    sb $v0, %lo(D_800FFC21)($at)
.L800A852C:
    lhu $v0, 0x76($a0)
    lhu $v1, 0x6($a0)
    nop
    addu $v0, $v0, $v1
    jal UpdateRiderAnimation
     sh $v0, 0x76($a0)
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo 800A8554 CrashRider
# WHAT IT DOES: The steps of a bad fall.
# HOW: The rider loses half of his speed; in step 12 he is thrown back. After a fast fall one of three ways to sit is
#      taken by the frame's number.
# Entry: see above. Exit: two more mistakes are counted.
.section .text.CrashRider, "ax", @progbits
.globl CrashRider
CrashRider:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800A860C
     sw $ra, 0x14($sp)
    lbu $v1, 0xC($s0)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L800A8590
     nop
    lw $v0, 0x34($s0)
    lw $v1, 0x3C($s0)
    subu $v0, $zero, $v0
    subu $v1, $zero, $v1
    sw $v0, 0x34($s0)
    sw $v1, 0x3C($s0)
.L800A8590:
    lw $v0, 0x34($s0)
    lw $v1, 0x3C($s0)
    sh $zero, 0x66($s0)
    sh $zero, 0x72($s0)
    sra $v0, $v0, 1
    sw $v0, 0x34($s0)
    lui $v0, %hi(mistake_count)
    lhu $v0, %lo(mistake_count)($v0)
    sra $v1, $v1, 1
    sw $v1, 0x3C($s0)
    lh $v1, 0x14($s0)
    addiu $v0, $v0, 0x2
    slti $v1, $v1, 0x501
    lui $at, %hi(mistake_count)
    sh $v0, %lo(mistake_count)($at)
    bne $v1, $zero, .L800A8600
     lui $v0, 0xAAAA
    lui $a0, %hi(snowboard_frame)
    lhu $a0, %lo(snowboard_frame)($a0)
    ori $v0, $v0, 0xAAAB
    multu $a0, $v0
    mfhi $v1
    srl $v1, $v1, 1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    j .L800A8604
     addiu $a0, $a0, 0x1
.L800A8600:
    addu $a0, $zero, $zero
.L800A8604:
    lui $at, %hi(fall_pose_choice)
    sb $a0, %lo(fall_pose_choice)($at)
.L800A860C:
    lui $v0, %hi(script_signal)
    lbu $v0, %lo(script_signal)($v0)
    nop
    beq $v0, $zero, .L800A8628
     nop
    jal SlideFallenRider
     addu $a0, $s0, $zero
.L800A8628:
    jal UpdateRiderAnimation
     nop
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A864C KnockRiderDown
# WHAT IT DOES: A step of sliding after a fall.
# HOW: When the step is new the lean that is shown is taken away. Every frame slows him down on the ground, runs the
#      script and turns him towards his movement.
# Entry: see above. Exit: one more mistake is counted.
.section .text.KnockRiderDown, "ax", @progbits
.globl KnockRiderDown
KnockRiderDown:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800A8678
     sw $ra, 0x14($sp)
    lui $v0, %hi(mistake_count)
    lhu $v0, %lo(mistake_count)($v0)
    sh $zero, 0x66($s0)
    addiu $v0, $v0, 0x1
    lui $at, %hi(mistake_count)
    sh $v0, %lo(mistake_count)($at)
.L800A8678:
    jal SlideFallenRider
     addu $a0, $s0, $zero
    jal UpdateRiderAnimation
     nop
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
