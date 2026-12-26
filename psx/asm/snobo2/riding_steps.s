# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A86C0 SaucerRiderRide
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
    beq $v0, $zero, .L800A872C
     nop
    lh $v0, 0x12($s0)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800A872C
     nop
    jal ChooseRiderJump
     addu $a0, $s0, $zero
    j .L800A87E8
     sh $v0, 0xC($s0)
.L800A872C:
    lui $v1, %hi(saucer_buttons_held)
    lw $v1, %lo(saucer_buttons_held)($v1)
    nop
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800A876C
     andi $v0, $v1, 0x2000
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x21
    beq $v0, $zero, .L800A87E4
     ori $v0, $zero, 0x11
    lhu $v0, 0x76($s0)
    nop
    addiu $v0, $v0, -0x20
    j .L800A87E8
     sh $v0, 0x76($s0)
.L800A876C:
    beq $v0, $zero, .L800A879C
     andi $v0, $v1, 0x4080
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x21
    beq $v0, $zero, .L800A87E4
     ori $v0, $zero, 0x12
    lhu $v0, 0x76($s0)
    nop
    addiu $v0, $v0, 0x20
    j .L800A87E8
     sh $v0, 0x76($s0)
.L800A879C:
    beq $v0, $zero, .L800A87B8
     nop
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x101
    beq $v0, $zero, .L800A87E4
     ori $v0, $zero, 0x16
.L800A87B8:
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x100
    beq $v0, $zero, .L800A87E8
     nop
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800A87E8
     ori $v0, $zero, 0x2
.L800A87E4:
    sh $v0, 0xC($s0)
.L800A87E8:
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A8804 SaucerRiderTurnLeft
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
    beq $a1, $zero, .L800A88A0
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
    beq $v1, $v0, .L800A8870
     nop
    addiu $a2, $zero, -0x1
.L800A8858:
    lw $v0, 0x0($a0)
    addiu $a0, $a0, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a1)
    bne $v1, $a2, .L800A8858
     addiu $a1, $a1, 0x4
.L800A8870:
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
.L800A88A0:
    lui $v1, %hi(saucer_buttons_held)
    lw $v1, %lo(saucer_buttons_held)($v1)
    nop
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800A88C8
     andi $v0, $v1, 0xC
    beq $v0, $zero, .L800A88CC
     ori $a1, $zero, 0x20
    j .L800A88CC
     ori $a1, $zero, 0x80
.L800A88C8:
    addu $a1, $zero, $zero
.L800A88CC:
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0xC
    beq $v0, $zero, .L800A88E8
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x2
.L800A88E8:
    bne $a1, $zero, .L800A88F4
     nop
    sll $a0, $a0, 1
.L800A88F4:
    lh $a2, 0x10($s0)
    nop
    slt $v0, $a2, $a1
    beq $v0, $zero, .L800A892C
     addu $v1, $a2, $zero
    addu $v0, $v1, $a0
    sh $v0, 0x10($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $a1, $v0
    beq $v0, $zero, .L800A894C
     nop
    j .L800A894C
     sh $a1, 0x10($s0)
.L800A892C:
    slt $v0, $a1, $a2
    beq $v0, $zero, .L800A894C
     subu $v0, $v1, $a0
    sh $v0, 0x10($s0)
    sll $v0, $v0, 16
    bgez $v0, .L800A894C
     nop
    sh $zero, 0x10($s0)
.L800A894C:
    lh $a1, 0x10($s0)
    nop
    slti $v0, $a1, 0x21
    bne $v0, $zero, .L800A8974
     ori $v0, $zero, 0x20
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    sh $v0, 0x66($s0)
    j .L800A8978
     ori $a1, $zero, 0x20
.L800A8974:
    sh $zero, 0x66($s0)
.L800A8978:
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
    bne $v0, $zero, .L800A89D4
     nop
    lhu $v0, 0xA($s0)
    sra $v1, $v1, 21
    j .L800A89E8
     addu $v0, $v0, $v1
.L800A89D4:
    lh $v0, 0xA($s0)
    nop
    beq $v0, $zero, .L800A89EC
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
.L800A89E8:
    sh $v0, 0xA($s0)
.L800A89EC:
    addu $a0, $s0, $zero
    lh $a1, 0x10($s0)
    addu $a2, $s1, $zero
    jal TurnRiderCourse
     subu $a1, $zero, $a1
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    jal LosesRiderFooting
     addu $a0, $s0, $zero
    bne $v0, $zero, .L800A8AE0
     ori $v0, $zero, 0x17
    lui $v0, %hi(saucer_buttons_pressed)
    lw $v0, %lo(saucer_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A8A54
     nop
    lh $v0, 0x12($s0)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800A8A54
     nop
    jal ChooseRiderJump
     addu $a0, $s0, $zero
    j .L800A8AE4
     sh $v0, 0xC($s0)
.L800A8A54:
    lh $v0, 0x10($s0)
    nop
    bne $v0, $zero, .L800A8A88
     nop
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L800A8A80
     ori $v1, $zero, 0x1
    ori $v1, $zero, 0x12
.L800A8A80:
    j .L800A8AE4
     sh $v1, 0xC($s0)
.L800A8A88:
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x4080
    beq $v0, $zero, .L800A8AB4
     nop
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x101
    beq $v0, $zero, .L800A8AE0
     ori $v0, $zero, 0x16
.L800A8AB4:
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x100
    beq $v0, $zero, .L800A8AE4
     nop
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800A8AE4
     ori $v0, $zero, 0x2
.L800A8AE0:
    sh $v0, 0xC($s0)
.L800A8AE4:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine snobo2 800A8AFC SaucerRiderTurnRight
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
    beq $a1, $zero, .L800A8B98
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
    beq $v1, $v0, .L800A8B68
     nop
    addiu $a2, $zero, -0x1
.L800A8B50:
    lw $v0, 0x0($a0)
    addiu $a0, $a0, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a1)
    bne $v1, $a2, .L800A8B50
     addiu $a1, $a1, 0x4
.L800A8B68:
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
.L800A8B98:
    lui $v1, %hi(saucer_buttons_held)
    lw $v1, %lo(saucer_buttons_held)($v1)
    nop
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L800A8BC0
     andi $v0, $v1, 0xC
    beq $v0, $zero, .L800A8BC4
     ori $a1, $zero, 0x20
    j .L800A8BC4
     ori $a1, $zero, 0x80
.L800A8BC0:
    addu $a1, $zero, $zero
.L800A8BC4:
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0xC
    beq $v0, $zero, .L800A8BE0
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x2
.L800A8BE0:
    bne $a1, $zero, .L800A8BEC
     nop
    sll $a0, $a0, 1
.L800A8BEC:
    lh $a2, 0x10($s0)
    nop
    slt $v0, $a2, $a1
    beq $v0, $zero, .L800A8C24
     addu $v1, $a2, $zero
    addu $v0, $v1, $a0
    sh $v0, 0x10($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $a1, $v0
    beq $v0, $zero, .L800A8C44
     nop
    j .L800A8C44
     sh $a1, 0x10($s0)
.L800A8C24:
    slt $v0, $a1, $a2
    beq $v0, $zero, .L800A8C44
     subu $v0, $v1, $a0
    sh $v0, 0x10($s0)
    sll $v0, $v0, 16
    bgez $v0, .L800A8C44
     nop
    sh $zero, 0x10($s0)
.L800A8C44:
    lh $a1, 0x10($s0)
    nop
    slti $v0, $a1, 0x21
    bne $v0, $zero, .L800A8C68
     addiu $v0, $a1, -0x20
    sll $v0, $v0, 3
    sh $v0, 0x66($s0)
    j .L800A8C6C
     ori $a1, $zero, 0x20
.L800A8C68:
    sh $zero, 0x66($s0)
.L800A8C6C:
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
    bne $v0, $zero, .L800A8CC8
     nop
    lhu $v0, 0xA($s0)
    sra $v1, $v1, 21
    j .L800A8CDC
     addu $v0, $v0, $v1
.L800A8CC8:
    lh $v0, 0xA($s0)
    nop
    beq $v0, $zero, .L800A8CE0
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
.L800A8CDC:
    sh $v0, 0xA($s0)
.L800A8CE0:
    addu $a0, $s0, $zero
    lh $a1, 0x10($s0)
    jal TurnRiderCourse
     addu $a2, $s1, $zero
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    jal LosesRiderFooting
     addu $a0, $s0, $zero
    bne $v0, $zero, .L800A8DD0
     ori $v0, $zero, 0x18
    lui $v0, %hi(saucer_buttons_pressed)
    lw $v0, %lo(saucer_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A8D44
     nop
    lh $v0, 0x12($s0)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800A8D44
     nop
    jal ChooseRiderJump
     addu $a0, $s0, $zero
    j .L800A8DD4
     sh $v0, 0xC($s0)
.L800A8D44:
    lh $v0, 0x10($s0)
    nop
    bne $v0, $zero, .L800A8D78
     nop
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L800A8D70
     ori $v1, $zero, 0x1
    ori $v1, $zero, 0x11
.L800A8D70:
    j .L800A8DD4
     sh $v1, 0xC($s0)
.L800A8D78:
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x4080
    beq $v0, $zero, .L800A8DA4
     nop
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x101
    beq $v0, $zero, .L800A8DD0
     ori $v0, $zero, 0x16
.L800A8DA4:
    lh $v0, 0x14($s0)
    nop
    slti $v0, $v0, 0x100
    beq $v0, $zero, .L800A8DD4
     nop
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800A8DD4
     ori $v0, $zero, 0x2
.L800A8DD0:
    sh $v0, 0xC($s0)
.L800A8DD4:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine snobo2 800A8FD0 LosesRiderFooting
# WHAT IT DOES: Tells whether the rider leans too much for his speed. In the air he never does.
# HOW: The lean he can hold is 140 less the square of his speed divided by 0x10000, so it gets smaller the faster he
#      is.
# Entry: the rider. Exit: 1 when he falls.
.section .text.LosesRiderFooting, "ax", @progbits
.globl LosesRiderFooting
LosesRiderFooting:
    lh $v0, 0x12($a0)
    nop
    bne $v0, $zero, .L800A9008
     nop
    lh $v0, 0x14($a0)
    nop
    mult $v0, $v0
    lh $a0, 0x10($a0)
    ori $v0, $zero, 0x8C
    mflo $v1
    sra $v1, $v1, 16
    subu $v0, $v0, $v1
    j .L800A900C
     slt $v0, $v0, $a0
.L800A9008:
    addu $v0, $zero, $zero
.L800A900C:
    jr $ra
     nop

# @routine snobo2 800A907C StumbleRider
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
    beq $a1, $zero, .L800A9108
     sw $ra, 0x18($sp)
    lbu $v1, 0xC($s0)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L800A90AC
     ori $a2, $zero, 0x18
    addiu $a2, $zero, -0x18
.L800A90AC:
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
.L800A9108:
    lui $v1, %hi(saucer_buttons_held)
    lw $v1, %lo(saucer_buttons_held)($v1)
    nop
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800A9138
     andi $v0, $v1, 0x2000
    jal func_80042DA8
     nop
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x4
    j .L800A9150
     subu $v1, $zero, $v0
.L800A9138:
    beq $v0, $zero, .L800A9150
     addu $v1, $zero, $zero
    jal func_80042DA8
     nop
    andi $v0, $v0, 0xF
    addiu $v1, $v0, 0x4
.L800A9150:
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
    beq $v0, $zero, .L800A91D8
     nop
    blez $v0, .L800A91D0
     nop
    j .L800A91D4
     addiu $v0, $v0, -0x2
.L800A91D0:
    addiu $v0, $v0, 0x2
.L800A91D4:
    sh $v0, 0x4($s0)
.L800A91D8:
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

# @routine snobo2 800A94C0 BrakeRider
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
    beq $a1, $zero, .L800A94E4
     sw $ra, 0x1C($sp)
    ori $v0, $zero, 0x4
    sh $zero, 0x4($s0)
    sh $zero, 0x10($s0)
    sh $v0, 0x72($s0)
.L800A94E4:
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    lh $v1, 0x10($s0)
    andi $v0, $v0, 0x4080
    beq $v0, $zero, .L800A950C
     addu $a0, $zero, $zero
    lh $v0, 0x4($s0)
    nop
    sltiu $v0, $v0, 0x1
    sll $a0, $v0, 5
.L800A950C:
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A9520
     slt $v0, $a0, $v1
    j .L800A9538
     addiu $v1, $v1, 0x2
.L800A9520:
    beq $v0, $zero, .L800A9538
     nop
    addiu $v1, $v1, -0x2
    bgez $v1, .L800A953C
     sll $a0, $v1, 5
    addu $v1, $zero, $zero
.L800A9538:
    sll $a0, $v1, 5
.L800A953C:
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
    bne $v0, $zero, .L800A95A4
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
.L800A95A4:
    lh $v0, 0x10($s0)
    nop
    bne $v0, $zero, .L800A95BC
     ori $v0, $zero, 0x1
    sh $v0, 0xC($s0)
    sh $zero, 0x72($s0)
.L800A95BC:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800A9C0C HoldRiderInPlace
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

# @routine snobo2 800A9C44 StopRiderAtGoal
# WHAT IT DOES: The step behind the finish: the rider swings round and comes to a stop.
# HOW: He loses a 16th of his speed with every frame, and turns to the left faster and faster, up to 64 a frame. When he
#      looks back up the way he came from, he stands, and the script is told so.
# Entry: see above. Exit: nothing.
.section .text.StopRiderAtGoal, "ax", @progbits
.globl StopRiderAtGoal
StopRiderAtGoal:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    beq $a1, $zero, .L800A9C58
     addu $a2, $a0, $zero
    sh $zero, 0x6($a2)
.L800A9C58:
    lui $v0, %hi(saucer_script_choice)
    lbu $v0, %lo(saucer_script_choice)($v0)
    nop
    bne $v0, $zero, .L800A9D08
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
    beq $v0, $zero, .L800A9CA4
     addiu $v0, $v1, 0x8
    sh $v0, 0x6($a2)
.L800A9CA4:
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
    bgez $v0, .L800A9CD8
     nop
    subu $v0, $zero, $v0
.L800A9CD8:
    addiu $v0, $v0, 0x800
    andi $v0, $v0, 0xFFF
    slti $v0, $v0, 0x40
    beq $v0, $zero, .L800A9D08
     ori $v0, $zero, 0x1
    lw $v1, 0x0($a2)
    lui $at, %hi(saucer_script_choice)
    sb $v0, %lo(saucer_script_choice)($at)
    sw $zero, 0x3C($a2)
    sw $zero, 0x34($a2)
    ori $v1, $v1, 0x1
    sw $v1, 0x0($a2)
.L800A9D08:
    jal RunRiderScript
     nop
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
