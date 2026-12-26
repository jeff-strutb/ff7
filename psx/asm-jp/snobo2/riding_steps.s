# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A8678 SaucerRiderRide
# WHAT IT DOES: The step of riding straight on.
# HOW: Looks at the buttons for the next step: a jump, a turn to a side, braking, pushing off. A slow rider does not
#      turn, he only looks to the side.
# Entry: see above. Exit: the rider's step may be another one.
.section .text.SaucerRiderRide, "ax", @progbits
.globl SaucerRiderRide
SaucerRiderRide:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lh $v0, 0x14($s0)
    sh $zero, 0x66($s0)
    sh $zero, 0x72($s0)
    slti $v0, $v0, 0x100
    lui $at, %hi(saucer_script_choice)
    sb $v0, %lo(saucer_script_choice)($at)
    jal RunRiderScript
     nop
    lui $v0, %hi(saucer_buttons_pressed)
    lw $v0, %lo(saucer_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A86E4
     nop
    lh $v0, 0x12($s0)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800A86E4
     nop
    jal ChooseRiderJump
     addu $a0, $s0, $zero
    j .L800A87A0
     sh $v0, 0xC($s0)
.L800A86E4:
    lui $v1, %hi(saucer_buttons_held)
    lw $v1, %lo(saucer_buttons_held)($v1)
    nop
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800A8724
     andi $v0, $v1, 0x2000
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x21
    beq $v0, $zero, .L800A879C
     ori $v0, $zero, 0x11
    lhu $v0, 0x76($s0)
    nop
    addiu $v0, $v0, -0x20
    j .L800A87A0
     sh $v0, 0x76($s0)
.L800A8724:
    beq $v0, $zero, .L800A8754
     andi $v0, $v1, 0x4080
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x21
    beq $v0, $zero, .L800A879C
     ori $v0, $zero, 0x12
    lhu $v0, 0x76($s0)
    nop
    addiu $v0, $v0, 0x20
    j .L800A87A0
     sh $v0, 0x76($s0)
.L800A8754:
    beq $v0, $zero, .L800A8770
     nop
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x101
    beq $v0, $zero, .L800A879C
     ori $v0, $zero, 0x16
.L800A8770:
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x100
    beq $v0, $zero, .L800A87A0
     nop
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800A87A0
     ori $v0, $zero, 0x2
.L800A879C:
    sh $v0, 0xC($s0)
.L800A87A0:
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A87BC SaucerRiderTurnLeft
# WHAT IT DOES: The step of turning to the left.
# HOW: The lean grows by 1 or 2 a frame, up to 32, or to 128 for a sharp turn, and falls when the button is let go.
#      The pose is mixed from two by the lean. Too much lean at a high speed lets him fall. When the lean is gone he
#      rides straight on, or turns to the other side.
# Entry: see above. Exit: the rider's step may be another one.
.section .text.SaucerRiderTurnLeft, "ax", @progbits
.globl SaucerRiderTurnLeft
SaucerRiderTurnLeft:
    addiu $sp, $sp, -0x38
    sw $s0, 0x28($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x2C($sp)
    addu $s1, $a2, $zero
    beq $a1, $zero, .L800A8858
     sw $ra, 0x30($sp)
    lui $v0, %hi(saucer_rider_model)
    lw $v0, %lo(saucer_rider_model)($v0)
    lui $a1, %hi(saucer_pose_from)
    addiu $a1, $a1, %lo(saucer_pose_from)
    sh $zero, 0x10($s0)
    sh $zero, 0xA($s0)
    sh $zero, 0x72($s0)
    lh $v1, 0x2($v0)
    lw $a0, 0x10($v0)
    addiu $v0, $zero, -0x1
    addiu $v1, $v1, -0x1
    beq $v1, $v0, .L800A8828
     nop
    addiu $a2, $zero, -0x1
.L800A8810:
    lw $v0, 0x0($a0)
    addiu $a0, $a0, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a1)
    bne $v1, $a2, .L800A8810
     addiu $a1, $a1, 0x4
.L800A8828:
    lui $a1, %hi(saucer_pose_offset)
    addiu $a1, $a1, %lo(saucer_pose_offset)
    lui $a0, %hi(saucer_pose_offset_from)
    addiu $a0, $a0, %lo(saucer_pose_offset_from)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
.L800A8858:
    lui $v1, %hi(saucer_buttons_held)
    lw $v1, %lo(saucer_buttons_held)($v1)
    nop
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800A8880
     andi $v0, $v1, 0xC
    beq $v0, $zero, .L800A8884
     ori $a1, $zero, 0x20
    j .L800A8884
     ori $a1, $zero, 0x80
.L800A8880:
    addu $a1, $zero, $zero
.L800A8884:
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0xC
    beq $v0, $zero, .L800A88A0
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x2
.L800A88A0:
    bne $a1, $zero, .L800A88AC
     nop
    sll $a0, $a0, 1
.L800A88AC:
    lh $a2, 0x10($s0)
    nop
    slt $v0, $a2, $a1
    beq $v0, $zero, .L800A88E4
     addu $v1, $a2, $zero
    addu $v0, $v1, $a0
    sh $v0, 0x10($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $a1, $v0
    beq $v0, $zero, .L800A8904
     nop
    j .L800A8904
     sh $a1, 0x10($s0)
.L800A88E4:
    slt $v0, $a1, $a2
    beq $v0, $zero, .L800A8904
     subu $v0, $v1, $a0
    sh $v0, 0x10($s0)
    sll $v0, $v0, 16
    bgez $v0, .L800A8904
     nop
    sh $zero, 0x10($s0)
.L800A8904:
    lh $a1, 0x10($s0)
    nop
    slti $v0, $a1, 0x21
    bne $v0, $zero, .L800A892C
     ori $v0, $zero, 0x20
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    sh $v0, 0x66($s0)
    j .L800A8930
     ori $a1, $zero, 0x20
.L800A892C:
    sh $zero, 0x66($s0)
.L800A8930:
    lui $a0, %hi(saucer_pose_from)
    addiu $a0, $a0, %lo(saucer_pose_from)
    lui $v1, %hi(saucer_rider_model)
    lw $v1, %lo(saucer_rider_model)($v1)
    sll $v0, $a1, 7
    sw $v0, 0x10($sp)
    lw $a1, 0x20($v1)
    lw $a3, 0x24($v1)
    lui $a2, %hi(saucer_pose_offset_from)
    addiu $a2, $a2, %lo(saucer_pose_offset_from)
    jal MixSaucerRiderPoses
     nop
    lhu $v0, 0x10($s0)
    nop
    sll $v1, $v0, 16
    sra $v0, $v1, 16
    slti $v0, $v0, 0x21
    bne $v0, $zero, .L800A898C
     nop
    lhu $v0, 0xA($s0)
    sra $v1, $v1, 21
    j .L800A89A0
     addu $v0, $v0, $v1
.L800A898C:
    lh $v0, 0xA($s0)
    nop
    beq $v0, $zero, .L800A89A4
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
.L800A89A0:
    sh $v0, 0xA($s0)
.L800A89A4:
    addu $a0, $s0, $zero
    lh $a1, 0x10($s0)
    addu $a2, $s1, $zero
    jal TurnRiderCourse
     subu $a1, $zero, $a1
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    jal LosesRiderFooting
     addu $a0, $s0, $zero
    bne $v0, $zero, .L800A8A98
     ori $v0, $zero, 0x17
    lui $v0, %hi(saucer_buttons_pressed)
    lw $v0, %lo(saucer_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A8A0C
     nop
    lh $v0, 0x12($s0)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800A8A0C
     nop
    jal ChooseRiderJump
     addu $a0, $s0, $zero
    j .L800A8A9C
     sh $v0, 0xC($s0)
.L800A8A0C:
    lh $v0, 0x10($s0)
    nop
    bne $v0, $zero, .L800A8A40
     nop
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L800A8A38
     ori $v1, $zero, 0x1
    ori $v1, $zero, 0x12
.L800A8A38:
    j .L800A8A9C
     sh $v1, 0xC($s0)
.L800A8A40:
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x4080
    beq $v0, $zero, .L800A8A6C
     nop
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x101
    beq $v0, $zero, .L800A8A98
     ori $v0, $zero, 0x16
.L800A8A6C:
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x100
    beq $v0, $zero, .L800A8A9C
     nop
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800A8A9C
     ori $v0, $zero, 0x2
.L800A8A98:
    sh $v0, 0xC($s0)
.L800A8A9C:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine snobo2 800A8AB4 SaucerRiderTurnRight
# WHAT IT DOES: The step of turning to the right.
# HOW: The same as the turn to the left, with the other pose and the other signs.
# Entry: see above. Exit: the rider's step may be another one.
.section .text.SaucerRiderTurnRight, "ax", @progbits
.globl SaucerRiderTurnRight
SaucerRiderTurnRight:
    addiu $sp, $sp, -0x38
    sw $s0, 0x28($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x2C($sp)
    addu $s1, $a2, $zero
    beq $a1, $zero, .L800A8B50
     sw $ra, 0x30($sp)
    lui $v0, %hi(saucer_rider_model)
    lw $v0, %lo(saucer_rider_model)($v0)
    lui $a1, %hi(saucer_pose_from)
    addiu $a1, $a1, %lo(saucer_pose_from)
    sh $zero, 0x10($s0)
    sh $zero, 0xA($s0)
    sh $zero, 0x72($s0)
    lh $v1, 0x2($v0)
    lw $a0, 0x10($v0)
    addiu $v0, $zero, -0x1
    addiu $v1, $v1, -0x1
    beq $v1, $v0, .L800A8B20
     nop
    addiu $a2, $zero, -0x1
.L800A8B08:
    lw $v0, 0x0($a0)
    addiu $a0, $a0, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a1)
    bne $v1, $a2, .L800A8B08
     addiu $a1, $a1, 0x4
.L800A8B20:
    lui $a1, %hi(saucer_pose_offset)
    addiu $a1, $a1, %lo(saucer_pose_offset)
    lui $a0, %hi(saucer_pose_offset_from)
    addiu $a0, $a0, %lo(saucer_pose_offset_from)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
.L800A8B50:
    lui $v1, %hi(saucer_buttons_held)
    lw $v1, %lo(saucer_buttons_held)($v1)
    nop
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L800A8B78
     andi $v0, $v1, 0xC
    beq $v0, $zero, .L800A8B7C
     ori $a1, $zero, 0x20
    j .L800A8B7C
     ori $a1, $zero, 0x80
.L800A8B78:
    addu $a1, $zero, $zero
.L800A8B7C:
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0xC
    beq $v0, $zero, .L800A8B98
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x2
.L800A8B98:
    bne $a1, $zero, .L800A8BA4
     nop
    sll $a0, $a0, 1
.L800A8BA4:
    lh $a2, 0x10($s0)
    nop
    slt $v0, $a2, $a1
    beq $v0, $zero, .L800A8BDC
     addu $v1, $a2, $zero
    addu $v0, $v1, $a0
    sh $v0, 0x10($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $a1, $v0
    beq $v0, $zero, .L800A8BFC
     nop
    j .L800A8BFC
     sh $a1, 0x10($s0)
.L800A8BDC:
    slt $v0, $a1, $a2
    beq $v0, $zero, .L800A8BFC
     subu $v0, $v1, $a0
    sh $v0, 0x10($s0)
    sll $v0, $v0, 16
    bgez $v0, .L800A8BFC
     nop
    sh $zero, 0x10($s0)
.L800A8BFC:
    lh $a1, 0x10($s0)
    nop
    slti $v0, $a1, 0x21
    bne $v0, $zero, .L800A8C20
     addiu $v0, $a1, -0x20
    sll $v0, $v0, 3
    sh $v0, 0x66($s0)
    j .L800A8C24
     ori $a1, $zero, 0x20
.L800A8C20:
    sh $zero, 0x66($s0)
.L800A8C24:
    lui $a0, %hi(saucer_pose_from)
    addiu $a0, $a0, %lo(saucer_pose_from)
    lui $v1, %hi(saucer_rider_model)
    lw $v1, %lo(saucer_rider_model)($v1)
    sll $v0, $a1, 7
    sw $v0, 0x10($sp)
    lw $a1, 0x28($v1)
    lw $a3, 0x2C($v1)
    lui $a2, %hi(saucer_pose_offset_from)
    addiu $a2, $a2, %lo(saucer_pose_offset_from)
    jal MixSaucerRiderPoses
     nop
    lhu $v0, 0x10($s0)
    nop
    sll $v1, $v0, 16
    sra $v0, $v1, 16
    slti $v0, $v0, 0x21
    bne $v0, $zero, .L800A8C80
     nop
    lhu $v0, 0xA($s0)
    sra $v1, $v1, 21
    j .L800A8C94
     addu $v0, $v0, $v1
.L800A8C80:
    lh $v0, 0xA($s0)
    nop
    beq $v0, $zero, .L800A8C98
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
.L800A8C94:
    sh $v0, 0xA($s0)
.L800A8C98:
    addu $a0, $s0, $zero
    lh $a1, 0x10($s0)
    jal TurnRiderCourse
     addu $a2, $s1, $zero
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    jal LosesRiderFooting
     addu $a0, $s0, $zero
    bne $v0, $zero, .L800A8D88
     ori $v0, $zero, 0x18
    lui $v0, %hi(saucer_buttons_pressed)
    lw $v0, %lo(saucer_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A8CFC
     nop
    lh $v0, 0x12($s0)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800A8CFC
     nop
    jal ChooseRiderJump
     addu $a0, $s0, $zero
    j .L800A8D8C
     sh $v0, 0xC($s0)
.L800A8CFC:
    lh $v0, 0x10($s0)
    nop
    bne $v0, $zero, .L800A8D30
     nop
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L800A8D28
     ori $v1, $zero, 0x1
    ori $v1, $zero, 0x11
.L800A8D28:
    j .L800A8D8C
     sh $v1, 0xC($s0)
.L800A8D30:
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x4080
    beq $v0, $zero, .L800A8D5C
     nop
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x101
    beq $v0, $zero, .L800A8D88
     ori $v0, $zero, 0x16
.L800A8D5C:
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x100
    beq $v0, $zero, .L800A8D8C
     nop
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800A8D8C
     ori $v0, $zero, 0x2
.L800A8D88:
    sh $v0, 0xC($s0)
.L800A8D8C:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine snobo2 800A8F88 LosesRiderFooting
# WHAT IT DOES: Tells whether the rider leans too much for his speed. In the air he never does.
# HOW: The lean he can hold is 140 less the square of his speed divided by 0x10000, so it gets smaller the faster he
#      is.
# Entry: the rider. Exit: 1 when he falls.
.section .text.LosesRiderFooting, "ax", @progbits
.globl LosesRiderFooting
LosesRiderFooting:
    lh $v0, 0x12($a0)
    nop
    bne $v0, $zero, .L800A8FC0
     nop
    lh $v0, 0x14($a0)
    nop
    mult $v0, $v0
    lh $a0, 0x10($a0)
    ori $v0, $zero, 0x8C
    mflo $v1
    sra $v1, $v1, 16
    subu $v0, $v0, $v1
    j .L800A8FC4
     slt $v0, $v0, $a0
.L800A8FC0:
    addu $v0, $zero, $zero
.L800A8FC4:
    jr $ra
     nop

# @routine snobo2 800A9034 StumbleRider
# WHAT IT DOES: The steps after a hit against the edge: the rider staggers.
# HOW: He keeps a third of his speed, and his way turns by itself, less with every frame. The buttons left and right turn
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
    beq $a1, $zero, .L800A90C0
     sw $ra, 0x18($sp)
    lbu $v1, 0xC($s0)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L800A9064
     ori $a2, $zero, 0x18
    addiu $a2, $zero, -0x18
.L800A9064:
    lui $v0, 0x5555
    lw $v1, 0x34($s0)
    ori $v0, $v0, 0x5556
    mult $v1, $v0
    mfhi $a1
    lw $a0, 0x3C($s0)
    nop
    mult $a0, $v0
    sh $a2, 0x4($s0)
    sh $zero, 0x66($s0)
    sh $zero, 0x72($s0)
    sra $v1, $v1, 31
    subu $a1, $a1, $v1
    lui $v0, %hi(saucer_mistake_count)
    lhu $v0, %lo(saucer_mistake_count)($v0)
    sra $a0, $a0, 31
    sw $a1, 0x34($s0)
    addiu $v0, $v0, 0x1
    lui $at, %hi(saucer_mistake_count)
    sh $v0, %lo(saucer_mistake_count)($at)
    mfhi $v0
    subu $v0, $v0, $a0
    sw $v0, 0x3C($s0)
.L800A90C0:
    lui $v1, %hi(saucer_buttons_held)
    lw $v1, %lo(saucer_buttons_held)($v1)
    nop
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800A90F0
     andi $v0, $v1, 0x2000
    jal func_80042BE0
     nop
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x4
    j .L800A9108
     subu $v1, $zero, $v0
.L800A90F0:
    beq $v0, $zero, .L800A9108
     addu $v1, $zero, $zero
    jal func_80042BE0
     nop
    andi $v0, $v0, 0xF
    addiu $v1, $v0, 0x4
.L800A9108:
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
    beq $v0, $zero, .L800A9190
     nop
    blez $v0, .L800A9188
     nop
    j .L800A918C
     addiu $v0, $v0, -0x2
.L800A9188:
    addiu $v0, $v0, 0x2
.L800A918C:
    sh $v0, 0x4($s0)
.L800A9190:
    jal RunRiderScript
     nop
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800A9478 BrakeRider
# WHAT IT DOES: The step of braking.
# HOW: The rider goes into the pose of braking by 2 a frame up to 32 while a button for it is held, and out of it when
#      not. On the ground he loses a 32nd of his speed with every frame. When he stands upright again he rides on.
# Entry: see above. Exit: the rider's step may be another one.
.section .text.BrakeRider, "ax", @progbits
.globl BrakeRider
BrakeRider:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800A949C
     sw $ra, 0x1C($sp)
    ori $v0, $zero, 0x4
    sh $zero, 0x4($s0)
    sh $zero, 0x10($s0)
    sh $v0, 0x72($s0)
.L800A949C:
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    lh $v1, 0x10($s0)
    andi $v0, $v0, 0x4080
    beq $v0, $zero, .L800A94C4
     addu $a0, $zero, $zero
    lh $v0, 0x4($s0)
    nop
    sltiu $v0, $v0, 0x1
    sll $a0, $v0, 5
.L800A94C4:
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A94D8
     slt $v0, $a0, $v1
    j .L800A94F0
     addiu $v1, $v1, 0x2
.L800A94D8:
    beq $v0, $zero, .L800A94F0
     nop
    addiu $v1, $v1, -0x2
    bgez $v1, .L800A94F4
     sll $a0, $v1, 5
    addu $v1, $zero, $zero
.L800A94F0:
    sll $a0, $v1, 5
.L800A94F4:
    addiu $a0, $a0, 0x800
    jal rsin
     sh $v1, 0x10($s0)
    lui $v1, %hi(saucer_rider_model)
    lw $v1, %lo(saucer_rider_model)($v1)
    subu $v0, $zero, $v0
    sw $v0, 0x10($sp)
    lw $a0, 0x18($v1)
    lw $a1, 0x30($v1)
    lw $a2, 0x1C($v1)
    lw $a3, 0x34($v1)
    jal MixSaucerRiderPoses
     nop
    lh $v0, 0x12($s0)
    nop
    bne $v0, $zero, .L800A955C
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
.L800A955C:
    lh $v0, 0x10($s0)
    nop
    bne $v0, $zero, .L800A9574
     ori $v0, $zero, 0x1
    sh $v0, 0xC($s0)
    sh $zero, 0x72($s0)
.L800A9574:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800A9BC4 HoldRiderInPlace
# WHAT IT DOES: A step in which only the animation runs, while the rider is held in his place.
# HOW: Moves the animation on by a frame and sets the flag that keeps the rider from being moved.
# Entry: see above. Exit: nothing.
.section .text.HoldRiderInPlace, "ax", @progbits
.globl HoldRiderInPlace
HoldRiderInPlace:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal RunRiderScript
     addu $s0, $a0, $zero
    lw $v0, 0x0($s0)
    nop
    ori $v0, $v0, 0x1
    sw $v0, 0x0($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A9BFC StopRiderAtGoal
# WHAT IT DOES: The step behind the finish: the rider swings round and comes to a stop.
# HOW: He loses a 16th of his speed with every frame, and turns to the left faster and faster, up to 64 a frame. When he
#      looks back up the way he came from, he stands, and the script is told so.
# Entry: see above. Exit: nothing.
.section .text.StopRiderAtGoal, "ax", @progbits
.globl StopRiderAtGoal
StopRiderAtGoal:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    beq $a1, $zero, .L800A9C10
     addu $a2, $a0, $zero
    sh $zero, 0x6($a2)
.L800A9C10:
    lui $v0, %hi(saucer_script_choice)
    lbu $v0, %lo(saucer_script_choice)($v0)
    nop
    bne $v0, $zero, .L800A9CC0
     nop
    lw $v0, 0x34($a2)
    lw $v1, 0x3C($a2)
    sra $a0, $v0, 4
    subu $v0, $v0, $a0
    sra $a0, $v1, 4
    sw $v0, 0x34($a2)
    lh $v0, 0x6($a2)
    subu $v1, $v1, $a0
    sw $v1, 0x3C($a2)
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x40
    beq $v0, $zero, .L800A9C5C
     addiu $v0, $v1, 0x8
    sh $v0, 0x6($a2)
.L800A9C5C:
    lhu $v0, 0x76($a2)
    lhu $v1, 0x6($a2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x76($a2)
    sll $v0, $v0, 16
    lui $v1, %hi(saucer_piece_angle)
    lh $v1, %lo(saucer_piece_angle)($v1)
    sra $v0, $v0, 16
    subu $v0, $v0, $v1
    bgez $v0, .L800A9C90
     nop
    subu $v0, $zero, $v0
.L800A9C90:
    addiu $v0, $v0, 0x800
    andi $v0, $v0, 0xFFF
    slti $v0, $v0, 0x40
    beq $v0, $zero, .L800A9CC0
     ori $v0, $zero, 0x1
    lw $v1, 0x0($a2)
    lui $at, %hi(saucer_script_choice)
    sb $v0, %lo(saucer_script_choice)($at)
    sw $zero, 0x3C($a2)
    sw $zero, 0x34($a2)
    ori $v1, $v1, 0x1
    sw $v1, 0x0($a2)
.L800A9CC0:
    jal RunRiderScript
     nop
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
