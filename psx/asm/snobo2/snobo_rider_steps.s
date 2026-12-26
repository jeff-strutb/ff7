# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A8684 HoldRiderScript
# WHAT IT DOES: Calls RunRiderScript, which moves the rider's animation on by a frame.
# HOW: The same few steps as RiderAnimate of snobo.
# Entry and exit: those of what it calls.
.section .text.HoldRiderScript, "ax", @progbits
.globl HoldRiderScript
HoldRiderScript:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800A86A8
     sw $ra, 0x10($sp)
    lui $at, %hi(D_800DDEF4)
    sh $zero, %lo(D_800DDEF4)($at)
    lui $at, %hi(D_800DDEF2)
    sh $zero, %lo(D_800DDEF2)($at)
    lui $at, %hi(D_800DDEF0)
    sh $zero, %lo(D_800DDEF0)($at)
.L800A86A8:
    jal RunRiderScript
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A8DEC ChooseRiderJump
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
    bne $v0, $zero, .L800A8E48
     nop
    lui $v0, %hi(saucer_ground_kind)
    lbu $v0, %lo(saucer_ground_kind)($v0)
    nop
    andi $v0, $v0, 0x8
    bne $v0, $zero, .L800A8E74
     ori $v0, $zero, 0x6
    lui $v0, %hi(saucer_course_part)
    lw $v0, %lo(saucer_course_part)($v0)
    lui $v1, %hi(saucer_piece_in_part)
    lh $v1, %lo(saucer_piece_in_part)($v1)
    lw $v0, 0xC($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800A8E74
     ori $v0, $zero, 0x6
.L800A8E48:
    lui $v1, %hi(saucer_buttons_held)
    lw $v1, %lo(saucer_buttons_held)($v1)
    nop
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800A8E68
     andi $v1, $v1, 0x2000
    j .L800A8E74
     ori $v0, $zero, 0x5
.L800A8E68:
    bne $v1, $zero, .L800A8E74
     ori $v0, $zero, 0x4
    ori $v0, $zero, 0x3
.L800A8E74:
    jr $ra
     nop

# @routine snobo2 800A9014 RunRiderJump
# WHAT IT DOES: Calls RunRiderScript, which moves the rider's animation on by a frame, then TurnRiderToCourse, which turns the rider to
#      look where he goes, by no more than 16 a frame.
# HOW: The same few steps as RunRiderJump of snobo.
# Entry and exit: those of what it calls.
.section .text.RunRiderJump, "ax", @progbits
.globl RunRiderJump
RunRiderJump:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal RunRiderScript
     sh $zero, 0x66($s0)
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A9048 RunRiderBigJump
# WHAT IT DOES: Calls RunRiderScript, which moves the rider's animation on by a frame, then TurnRiderToCourse, which turns the rider to
#      look where he goes, by no more than 16 a frame.
# HOW: The same few steps as RunRiderJump of snobo.
# Entry and exit: those of what it calls.
.section .text.RunRiderBigJump, "ax", @progbits
.globl RunRiderBigJump
RunRiderBigJump:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal RunRiderScript
     sh $zero, 0x66($s0)
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A9200 PushRiderOff
# WHAT IT DOES: The step of pushing off with a foot, which gives a slow rider speed.
# HOW: The animation says through saucer_script_signal in which frames he is pushed, 12288 a frame in the way he looks. He turns
#      quickly while he is slow. The animation is told to end when he is fast enough or the button is let go.
# Entry: the rider, whether the step is new, the fast RAM. Exit: nothing.
.section .text.PushRiderOff, "ax", @progbits
.globl PushRiderOff
PushRiderOff:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    beq $a1, $zero, .L800A9224
     sw $ra, 0x18($sp)
    ori $v0, $zero, 0x1
    sh $v0, 0x72($s1)
.L800A9224:
    lui $v0, %hi(saucer_script_signal)
    lbu $v0, %lo(saucer_script_signal)($v0)
    nop
    beq $v0, $zero, .L800A92D8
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
    lui $v0, %hi(saucer_script_signal)
    lbu $v0, %lo(saucer_script_signal)($v0)
    lw $a0, 0x28($s0)
    addiu $v0, $v0, -0x1
    addu $v1, $v1, $a0
    lui $at, %hi(saucer_script_signal)
    sb $v0, %lo(saucer_script_signal)($at)
    sw $v1, 0x3C($s1)
.L800A92D8:
    ori $v1, $zero, 0x20
    lhu $v0, 0x14($s1)
    lui $a0, %hi(saucer_buttons_held)
    lw $a0, %lo(saucer_buttons_held)($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    andi $v0, $a0, 0x8000
    beq $v0, $zero, .L800A9308
     andi $v0, $a0, 0x2000
    j .L800A9314
     subu $v1, $zero, $v1
.L800A9308:
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    and $v1, $v1, $v0
.L800A9314:
    sll $v0, $v1, 16
    beq $v0, $zero, .L800A9380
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
.L800A9380:
    lh $v0, 0x14($s1)
    nop
    slti $v0, $v0, 0x100
    beq $v0, $zero, .L800A93AC
     addu $v1, $zero, $zero
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x1000
    bne $v0, $zero, .L800A93B0
     nop
.L800A93AC:
    ori $v1, $zero, 0x1
.L800A93B0:
    lui $at, %hi(saucer_script_choice)
    sb $v1, %lo(saucer_script_choice)($at)
    jal RunRiderScript
     nop
    lbu $v1, 0xC($s1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A93D4
     nop
    sh $zero, 0x72($s1)
.L800A93D4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800A93EC GetRiderUp
# WHAT IT DOES: The step in which the rider sits after a fall: he stands still and is then turned back to the course.
# HOW: When the step is new he loses his movement and is held, and the way he sits is handed to the script as its
#      choice. From the moment the script sets its count, he turns towards the way the course goes, by 16 a frame at
#      most.
# Entry: the rider, whether the step is new, the fast RAM; fall_pose_choice has the way he sits. Exit: nothing.
.section .text.GetRiderUp, "ax", @progbits
.globl GetRiderUp
GetRiderUp:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800A9424
     sw $ra, 0x14($sp)
    lui $v1, %hi(fall_pose_choice)
    lbu $v1, %lo(fall_pose_choice)($v1)
    lw $v0, 0x0($s0)
    sw $zero, 0x34($s0)
    sw $zero, 0x3C($s0)
    ori $v0, $v0, 0x1
    lui $at, %hi(saucer_script_choice)
    sb $v1, %lo(saucer_script_choice)($at)
    sw $v0, 0x0($s0)
.L800A9424:
    jal RunRiderScript
     nop
    lui $v0, %hi(saucer_script_signal)
    lbu $v0, %lo(saucer_script_signal)($v0)
    nop
    beq $v0, $zero, .L800A9458
     nop
    lui $a0, %hi(saucer_path_angle)
    lh $a0, %lo(saucer_path_angle)($a0)
    lh $a1, 0x76($s0)
    jal TurnTowardAngle
     ori $a2, $zero, 0x10
    sh $v0, 0x76($s0)
.L800A9458:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A946C HoldRiderStill
# WHAT IT DOES: A step in which the rider stands still, until the button up is held.
# HOW: When the step is new he loses his movement and is held. In every frame the script is told by its choice, 1 or
#      0, whether the button is held, and the script then leads to the next step.
# Entry: the rider, whether the step is new, the fast RAM. Exit: nothing.
.section .text.HoldRiderStill, "ax", @progbits
.globl HoldRiderStill
HoldRiderStill:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800A948C
     sw $ra, 0x10($sp)
    lw $v0, 0x0($a0)
    sw $zero, 0x3C($a0)
    sw $zero, 0x34($a0)
    ori $v0, $v0, 0x1
    sw $v0, 0x0($a0)
.L800A948C:
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    srl $v0, $v0, 12
    andi $v0, $v0, 0x1
    lui $at, %hi(saucer_script_choice)
    sb $v0, %lo(saucer_script_choice)($at)
    jal RunRiderScript
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A9900 TurnSpinningRider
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
    beq $v0, $zero, .L800A9920
     nop
    sh $zero, 0x8($a0)
.L800A9920:
    lh $v0, 0x8($a0)
    nop
    beq $v0, $zero, .L800A9968
     nop
    lhu $v0, 0x4($a0)
    lh $v1, 0x6($a0)
    sll $a2, $v0, 16
    sra $v0, $a2, 16
    beq $v0, $v1, .L800A9954
     addu $a1, $v1, $zero
    sra $v0, $a2, 19
    addu $v0, $a1, $v0
    sh $v0, 0x6($a0)
.L800A9954:
    lhu $v0, 0x8($a0)
    nop
    addiu $v0, $v0, -0x1
    j .L800A99A0
     sh $v0, 0x8($a0)
.L800A9968:
    lh $v0, 0x6($a0)
    nop
    beq $v0, $zero, .L800A9994
     addu $v1, $v0, $zero
    lhu $v0, 0x4($a0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $v1, $v0
    j .L800A99A0
     sh $v0, 0x6($a0)
.L800A9994:
    ori $v0, $zero, 0x1
    lui $at, %hi(D_80103E49)
    sb $v0, %lo(D_80103E49)($at)
.L800A99A0:
    lhu $v0, 0x76($a0)
    lhu $v1, 0x6($a0)
    nop
    addu $v0, $v0, $v1
    jal RunRiderScript
     sh $v0, 0x76($a0)
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo2 800A99C8 CrashRider
# WHAT IT DOES: The steps of a bad fall.
# HOW: The rider loses half of his speed; in step 12 he is thrown back. After a fast fall one of three ways to sit is
#      taken by the frame's number.
# Entry: the rider, whether the step is new, the fast RAM. Exit: two more mistakes are counted.
.section .text.CrashRider, "ax", @progbits
.globl CrashRider
CrashRider:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800A9A80
     sw $ra, 0x14($sp)
    lbu $v1, 0xC($s0)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L800A9A04
     nop
    lw $v0, 0x34($s0)
    lw $v1, 0x3C($s0)
    subu $v0, $zero, $v0
    subu $v1, $zero, $v1
    sw $v0, 0x34($s0)
    sw $v1, 0x3C($s0)
.L800A9A04:
    lw $v0, 0x34($s0)
    lw $v1, 0x3C($s0)
    sh $zero, 0x66($s0)
    sh $zero, 0x72($s0)
    sra $v0, $v0, 1
    sw $v0, 0x34($s0)
    lui $v0, %hi(saucer_mistake_count)
    lhu $v0, %lo(saucer_mistake_count)($v0)
    sra $v1, $v1, 1
    sw $v1, 0x3C($s0)
    lh $v1, 0x14($s0)
    addiu $v0, $v0, 0x2
    slti $v1, $v1, 0x501
    lui $at, %hi(saucer_mistake_count)
    sh $v0, %lo(saucer_mistake_count)($at)
    bne $v1, $zero, .L800A9A74
     lui $v0, 0xAAAA
    lui $a0, %hi(saucer_frame)
    lhu $a0, %lo(saucer_frame)($a0)
    ori $v0, $v0, 0xAAAB
    multu $a0, $v0
    mfhi $v1
    srl $v1, $v1, 1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    j .L800A9A78
     addiu $a0, $a0, 0x1
.L800A9A74:
    addu $a0, $zero, $zero
.L800A9A78:
    lui $at, %hi(fall_pose_choice)
    sb $a0, %lo(fall_pose_choice)($at)
.L800A9A80:
    lui $v0, %hi(saucer_script_signal)
    lbu $v0, %lo(saucer_script_signal)($v0)
    nop
    beq $v0, $zero, .L800A9A9C
     nop
    jal SlideFallenRider
     addu $a0, $s0, $zero
.L800A9A9C:
    jal RunRiderScript
     nop
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A9AC0 KnockRiderDown
# WHAT IT DOES: A step of sliding after a fall.
# HOW: When the step is new the lean that is shown is taken away. Every frame slows him down on the ground, runs the
#      script and turns him towards his movement.
# Entry: the rider, whether the step is new, the fast RAM. Exit: one more mistake is counted.
.section .text.KnockRiderDown, "ax", @progbits
.globl KnockRiderDown
KnockRiderDown:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800A9AEC
     sw $ra, 0x14($sp)
    lui $v0, %hi(saucer_mistake_count)
    lhu $v0, %lo(saucer_mistake_count)($v0)
    sh $zero, 0x66($s0)
    addiu $v0, $v0, 0x1
    lui $at, %hi(saucer_mistake_count)
    sh $v0, %lo(saucer_mistake_count)($at)
.L800A9AEC:
    jal SlideFallenRider
     addu $a0, $s0, $zero
    jal RunRiderScript
     nop
    jal TurnRiderToCourse
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
