# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A9AD0 SlideFallenRider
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
    beq $v0, $zero, .L800A9B64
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
    beq $v0, $zero, .L800A9B1C
     sw $v1, 0x3C($a1)
    ori $v0, $zero, 0x3
    sh $v0, 0x72($a1)
.L800A9B1C:
    lui $v0, %hi(saucer_script_choice)
    lbu $v0, %lo(saucer_script_choice)($v0)
    nop
    bne $v0, $zero, .L800A9B44
     nop
    lh $v0, 0x14($a1)
    nop
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800A9B58
     ori $v0, $zero, 0x1
.L800A9B44:
    lh $v0, 0xE($a1)
    nop
    slti $v0, $v0, 0xF1
    bne $v0, $zero, .L800A9B64
     ori $v0, $zero, 0x1
.L800A9B58:
    sh $zero, 0x72($a1)
    lui $at, %hi(saucer_script_choice)
    sb $v0, %lo(saucer_script_choice)($at)
.L800A9B64:
    jr $ra
     nop

# @routine snobo2 800A9B6C WaitForRiderStart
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
    jal RunRiderScript
     addu $s0, $a0, $zero
    lui $v0, %hi(saucer_script_signal)
    lbu $v0, %lo(saucer_script_signal)($v0)
    nop
    beq $v0, $zero, .L800A9BB0
     nop
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800A9BB0
     ori $v0, $zero, 0x2
    sh $v0, 0xC($s0)
.L800A9BB0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A9D9C TurnRiderToCourse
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
    bne $v0, $zero, .L800A9DE4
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
.L800A9DE4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800AA0F8 TurnTowardAngle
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
    bgez $a0, .L800AA114
     slti $v0, $a0, 0x800
    addiu $a0, $a0, 0x1000
    slti $v0, $a0, 0x800
.L800AA114:
    bne $v0, $zero, .L800AA128
     slt $v0, $a2, $a0
    addiu $a0, $a0, -0x1000
    subu $a2, $zero, $a2
    slt $v0, $a0, $a2
.L800AA128:
    beq $v0, $zero, .L800AA134
     nop
    addu $a0, $a2, $zero
.L800AA134:
    addu $v0, $a1, $a0
    jr $ra
     andi $v0, $v0, 0xFFF

# @routine snobo2 800AA140 BounceRider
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
    bne $v0, $zero, .L800AA174
     slti $v0, $a0, 0x501
    addiu $v1, $v1, 0x1
.L800AA174:
    bne $v0, $zero, .L800AA180
     slti $v0, $a1, 0x201
    addiu $v1, $v1, 0x1
.L800AA180:
    bne $v0, $zero, .L800AA18C
     slti $v0, $a1, 0x401
    addiu $v1, $v1, 0x3
.L800AA18C:
    bne $v0, $zero, .L800AA198
     nop
    addiu $v1, $v1, 0x3
.L800AA198:
    lui $at, %hi(bounce_answers)
    addu $at, $at, $v1
    lbu $s1, %lo(bounce_answers)($at)
    ori $v0, $zero, 0xFE
    andi $v1, $s1, 0xFFFF
    beq $v1, $v0, .L800AA1E0
     slti $v0, $v1, 0xFF
    beq $v0, $zero, .L800AA1CC
     ori $v0, $zero, 0x8
    beq $v1, $v0, .L800AA214
     lui $v1, 0x2AAA
    j .L800AA264
     ori $a0, $zero, 0x3
.L800AA1CC:
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800AA264
     ori $a0, $zero, 0x3
    j .L800AA274
     nop
.L800AA1E0:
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
    j .L800AA274
     sw $v1, 0x3C($s0)
.L800AA214:
    lui $v0, %hi(saucer_face_number)
    lhu $v0, %lo(saucer_face_number)($v0)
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
    bne $a0, $zero, .L800AA264
     ori $a0, $zero, 0x3
    addiu $s1, $s1, 0x1
.L800AA264:
    ori $a1, $zero, 0xEF
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
    sh $s1, 0xC($s0)
.L800AA274:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
