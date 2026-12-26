# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800B4414 PlaceSlopeTimeAttackBalloon
# WHAT IT DOES: Puts the balloon that starts the race against the clock on piece 3, before the courses part, once 70
#       points were won on the third course.
# HOW: Only when the piece is drawn for the first time, and with at least 70 points kept for the third course: hands
#      its place to the routine that makes a balloon, with kind 3 for the one that starts the race against the clock.
#      That routine makes none when such a race is on already.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceSlopeTimeAttackBalloon, "ax", @progbits
.globl PlaceSlopeTimeAttackBalloon
PlaceSlopeTimeAttackBalloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4448
     sw $ra, 0x10($sp)
    lui $v0, %hi(D_80106AF6)
    lbu $v0, %lo(D_80106AF6)($v0)
    nop
    sltiu $v0, $v0, 0x46
    bne $v0, $zero, .L800B4448
     sll $a0, $a0, 16
    lui $a1, %hi(saucer_time_attack_balloon)
    addiu $a1, $a1, %lo(saucer_time_attack_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4448:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4458 PlaceCourse1Start
# WHAT IT DOES: Puts the banner at the start of the first course on piece 12, and starts the race when the rider is
#       there.
# HOW: With the clock and a best time under 1:05 a balloon that lets the rider gain speed faster is there too.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Start, "ax", @progbits
.globl PlaceCourse1Start
PlaceCourse1Start:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    beq $a1, $zero, .L800B44D0
     sw $s0, 0x10($sp)
    sll $v0, $s1, 16
    sra $s0, $v0, 16
    lui $a1, %hi(saucer_piece_12_banner)
    addiu $a1, $a1, %lo(saucer_piece_12_banner)
    jal PlaceSlopeBanner
     addu $a0, $s0, $zero
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    beq $v0, $zero, .L800B44D0
     nop
    lui $v1, %hi(saucer_ranked_times)
    lw $v1, %lo(saucer_ranked_times)($v1)
    nop
    beq $v1, $zero, .L800B44D0
     lui $v0, 0x104
    ori $v0, $v0, 0xFFFF
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L800B44D0
     nop
    lui $a1, %hi(saucer_piece_12_balloon)
    addiu $a1, $a1, %lo(saucer_piece_12_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B44D0:
    lui $v0, %hi(saucer_is_race_timed)
    lbu $v0, %lo(saucer_is_race_timed)($v0)
    nop
    bne $v0, $zero, .L800B450C
     nop
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s1, .L800B450C
     ori $v0, $zero, 0x1
    lui $at, %hi(saucer_course_number)
    sh $v0, %lo(saucer_course_number)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(saucer_is_race_timed)
    sb $v0, %lo(saucer_is_race_timed)($at)
.L800B450C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B4524 PlaceCourse1Piece18Balloon
# WHAT IT DOES: Puts a balloon worth three points on piece 18 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      1, which is worth three points. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece18Balloon, "ax", @progbits
.globl PlaceCourse1Piece18Balloon
PlaceCourse1Piece18Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4544
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_18_balloon)
    addiu $a1, $a1, %lo(saucer_piece_18_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4544:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4554 PlaceCourse1Piece22Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 22 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece22Balloon, "ax", @progbits
.globl PlaceCourse1Piece22Balloon
PlaceCourse1Piece22Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4574
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_22_balloon)
    addiu $a1, $a1, %lo(saucer_piece_22_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4574:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4584 PlaceCourse1Piece29Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 29 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece29Balloon, "ax", @progbits
.globl PlaceCourse1Piece29Balloon
PlaceCourse1Piece29Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B45A4
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_29_balloon)
    addiu $a1, $a1, %lo(saucer_piece_29_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B45A4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B45B4 PlaceCourse1Piece35Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 35 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece35Balloon, "ax", @progbits
.globl PlaceCourse1Piece35Balloon
PlaceCourse1Piece35Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B45D4
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_35_balloon)
    addiu $a1, $a1, %lo(saucer_piece_35_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B45D4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B45E4 PlaceCourse1Piece40Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 40 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece40Balloon, "ax", @progbits
.globl PlaceCourse1Piece40Balloon
PlaceCourse1Piece40Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4604
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_40_balloon)
    addiu $a1, $a1, %lo(saucer_piece_40_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4604:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4614 PlaceCourse1Piece48Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 48 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece48Balloon, "ax", @progbits
.globl PlaceCourse1Piece48Balloon
PlaceCourse1Piece48Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4634
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_48_balloon)
    addiu $a1, $a1, %lo(saucer_piece_48_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4634:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4644 PlaceCourse1Piece53Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 53 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece53Balloon, "ax", @progbits
.globl PlaceCourse1Piece53Balloon
PlaceCourse1Piece53Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4664
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_53_balloon)
    addiu $a1, $a1, %lo(saucer_piece_53_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4664:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4674 PlaceCourse1Piece56Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 56 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece56Balloon, "ax", @progbits
.globl PlaceCourse1Piece56Balloon
PlaceCourse1Piece56Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4694
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_56_balloon)
    addiu $a1, $a1, %lo(saucer_piece_56_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4694:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B46A4 PlaceCourse1Piece59Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 59 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece59Balloon, "ax", @progbits
.globl PlaceCourse1Piece59Balloon
PlaceCourse1Piece59Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B46C4
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_59_balloon)
    addiu $a1, $a1, %lo(saucer_piece_59_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B46C4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B46D4 PlaceCourse1Piece66Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 66 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece66Balloon, "ax", @progbits
.globl PlaceCourse1Piece66Balloon
PlaceCourse1Piece66Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B46F4
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_66_balloon)
    addiu $a1, $a1, %lo(saucer_piece_66_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B46F4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4704 PlaceCourse1Piece70Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 70 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece70Balloon, "ax", @progbits
.globl PlaceCourse1Piece70Balloon
PlaceCourse1Piece70Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4724
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_70_balloon)
    addiu $a1, $a1, %lo(saucer_piece_70_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4724:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4734 PlaceCourse1Piece76Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 76 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece76Balloon, "ax", @progbits
.globl PlaceCourse1Piece76Balloon
PlaceCourse1Piece76Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4754
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_76_balloon)
    addiu $a1, $a1, %lo(saucer_piece_76_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4754:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4764 PlaceCourse1Piece82Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 82 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece82Balloon, "ax", @progbits
.globl PlaceCourse1Piece82Balloon
PlaceCourse1Piece82Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4784
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_82_balloon)
    addiu $a1, $a1, %lo(saucer_piece_82_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4784:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4794 PlaceCourse1Piece90Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 90 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece90Balloon, "ax", @progbits
.globl PlaceCourse1Piece90Balloon
PlaceCourse1Piece90Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B47B4
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_90_balloon)
    addiu $a1, $a1, %lo(saucer_piece_90_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B47B4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B47C4 PlaceCourse1Piece99Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 99 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece99Balloon, "ax", @progbits
.globl PlaceCourse1Piece99Balloon
PlaceCourse1Piece99Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B47E4
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_99_balloon)
    addiu $a1, $a1, %lo(saucer_piece_99_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B47E4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B47F4 PlaceCourse1Piece106Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 106 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece106Balloon, "ax", @progbits
.globl PlaceCourse1Piece106Balloon
PlaceCourse1Piece106Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4814
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_106_balloon)
    addiu $a1, $a1, %lo(saucer_piece_106_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4814:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4824 PlaceCourse1Piece108SignMoogle
# WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 108 of the course. With the clock there is
#       nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a moogle with an
#      arrow, with kind 0 for an arrow to the left. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece108SignMoogle, "ax", @progbits
.globl PlaceCourse1Piece108SignMoogle
PlaceCourse1Piece108SignMoogle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4844
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_108_sign_moogle)
    addiu $a1, $a1, %lo(saucer_piece_108_sign_moogle)
    jal PlaceSignMoogle
     sra $a0, $a0, 16
.L800B4844:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4854 PlaceCourse1Piece112Snowman
# WHAT IT DOES: Puts a moogle of snow on piece 112 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 1 for a moogle. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece112Snowman, "ax", @progbits
.globl PlaceCourse1Piece112Snowman
PlaceCourse1Piece112Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4874
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_112_snowman)
    addiu $a1, $a1, %lo(saucer_piece_112_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B4874:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4884 PlaceCourse1Piece113Snowmen
# WHAT IT DOES: Puts a balloon worth three points and two moogles of snow on piece 113 of the course. With the clock
#       there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the balloon's place to the routine that makes a balloon,
#      with kind 1, which is worth three points; then the two places of a table to the routine that makes a figure of
#      snow, with kind 1 for a moogle. Those routines leave everything out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece113Snowmen, "ax", @progbits
.globl PlaceCourse1Piece113Snowmen
PlaceCourse1Piece113Snowmen:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B48D0
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_113_balloon)
    addiu $a1, $a1, %lo(saucer_piece_113_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_113_snowmen)
    addiu $s1, $s1, %lo(saucer_piece_113_snowmen)
    jal PlaceSlopeSnowman
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeSnowman
     addiu $a1, $s1, 0xA
.L800B48D0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B48E8 PlaceCourse1Piece119Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 119 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece119Balloon, "ax", @progbits
.globl PlaceCourse1Piece119Balloon
PlaceCourse1Piece119Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4908
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_119_balloon)
    addiu $a1, $a1, %lo(saucer_piece_119_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4908:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4918 PlaceCourse1Piece125Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 125 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece125Balloon, "ax", @progbits
.globl PlaceCourse1Piece125Balloon
PlaceCourse1Piece125Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4938
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_125_balloon)
    addiu $a1, $a1, %lo(saucer_piece_125_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4938:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4948 PlaceCourse1Piece137Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 137 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece137Balloon, "ax", @progbits
.globl PlaceCourse1Piece137Balloon
PlaceCourse1Piece137Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4968
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_137_balloon)
    addiu $a1, $a1, %lo(saucer_piece_137_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4968:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4978 PlaceCourse1Piece140Balloon
# WHAT IT DOES: Puts a balloon worth three points on piece 140 of the course. With the clock there is nothing. The
#       rider can hit what hangs over the piece.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      1, which is worth three points. That routine leaves it out against the clock. What hangs there is looked at in
#      every call: with the rider on this piece, on triangles 24 to 47, the middle of it, and 256 to 455 pixels above
#      the ground, he falls, unless he is in step 10 or 12 already.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece140Balloon, "ax", @progbits
.globl PlaceCourse1Piece140Balloon
PlaceCourse1Piece140Balloon:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B49A0
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_140_balloon)
    addiu $a1, $a1, %lo(saucer_piece_140_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B49A0:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $s0, $v0, .L800B4A40
     nop
    lui $v0, %hi(saucer_face_number)
    lhu $v0, %lo(saucer_face_number)($v0)
    nop
    addiu $v0, $v0, -0x18
    sltiu $v0, $v0, 0x18
    beq $v0, $zero, .L800B4A40
     ori $v0, $zero, 0xA
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B4A40
     ori $v0, $zero, 0xC
    beq $v1, $v0, .L800B4A40
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v1, $v0, 12
    slti $v0, $v1, 0x100
    bne $v0, $zero, .L800B4A40
     slti $v0, $v1, 0x1C0
    bne $v0, $zero, .L800B4A28
     ori $v0, $zero, 0xC
    slti $v0, $v1, 0x1C8
    beq $v0, $zero, .L800B4A40
     ori $v0, $zero, 0xA
.L800B4A28:
    lui $at, %hi(D_800DDE70)
    sh $v0, %lo(D_800DDE70)($at)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0xF0
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
.L800B4A40:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4A54 PlaceCourse1Piece142CrossingMoogle
# WHAT IT DOES: Puts a moogle that crosses on a snowboard and a tree on pieces 142, 144, 146, 155 and 161 of the
#       course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: makes the moogle on its snowboard and then the tree, at the
#      same edge of the piece, 2943 pixels from its origin across the way. The turn in his place sends him to the other
#      edge. One pair of places serves all these pieces, as they are measured from the piece.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece142CrossingMoogle, "ax", @progbits
.globl PlaceCourse1Piece142CrossingMoogle
PlaceCourse1Piece142CrossingMoogle:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B4A8C
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_142_crossing_moogle)
    addiu $a1, $a1, %lo(saucer_piece_142_crossing_moogle)
    jal PlaceCrossingMoogle
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_142_tree)
    addiu $a1, $a1, %lo(saucer_piece_142_tree)
    jal PlaceCourse1Tree
     addu $a0, $s0, $zero
.L800B4A8C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4AA0 PlaceCourse1Piece143CrossingMoogle
# WHAT IT DOES: Puts a moogle that crosses on a snowboard and a tree on pieces 143, 145, 147, 158 and 163 of the
#       course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: makes the moogle on its snowboard and then the tree, at the
#      same edge of the piece, 128 pixels from its origin across the way. The turn in his place sends him to the other
#      edge. One pair of places serves all these pieces, as they are measured from the piece.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece143CrossingMoogle, "ax", @progbits
.globl PlaceCourse1Piece143CrossingMoogle
PlaceCourse1Piece143CrossingMoogle:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B4AD8
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_143_crossing_moogle)
    addiu $a1, $a1, %lo(saucer_piece_143_crossing_moogle)
    jal PlaceCrossingMoogle
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_143_tree)
    addiu $a1, $a1, %lo(saucer_piece_143_tree)
    jal PlaceCourse1Tree
     addu $a0, $s0, $zero
.L800B4AD8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4AEC PlaceCourse1Piece148Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 148 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece148Balloon, "ax", @progbits
.globl PlaceCourse1Piece148Balloon
PlaceCourse1Piece148Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4B0C
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_148_balloon)
    addiu $a1, $a1, %lo(saucer_piece_148_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4B0C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4B1C PlaceCourse1Piece149SnowDome
# WHAT IT DOES: Puts an empty snow dome and a moogle that races on a snowboard on piece 149 of the course. With the
#       clock there is nothing.
# HOW: Only when the piece is drawn for the first time: makes the dome, with kind 0 for an empty one, and at the very
#      same spot the moogle on its snowboard. He has 14336 pixels to race, and his swaying begins at angle 2048. Their
#      routines leave both out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece149SnowDome, "ax", @progbits
.globl PlaceCourse1Piece149SnowDome
PlaceCourse1Piece149SnowDome:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B4B54
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_149_dome)
    addiu $a1, $a1, %lo(saucer_piece_149_dome)
    jal PlaceSlopeDome
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_149_racing_moogle)
    addiu $a1, $a1, %lo(saucer_piece_149_racing_moogle)
    jal PlaceRacingMoogle
     addu $a0, $s0, $zero
.L800B4B54:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4B68 PlaceCourse1Piece150SnowDome
# WHAT IT DOES: Puts an empty snow dome and a moogle that races on a snowboard on piece 150 of the course. With the
#       clock there is nothing.
# HOW: Only when the piece is drawn for the first time: makes the dome, with kind 0 for an empty one, and at the very
#      same spot the moogle on its snowboard. He has 14336 pixels to race, and his swaying begins at angle 0. Their
#      routines leave both out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece150SnowDome, "ax", @progbits
.globl PlaceCourse1Piece150SnowDome
PlaceCourse1Piece150SnowDome:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B4BA0
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_150_dome)
    addiu $a1, $a1, %lo(saucer_piece_150_dome)
    jal PlaceSlopeDome
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_150_racing_moogle)
    addiu $a1, $a1, %lo(saucer_piece_150_racing_moogle)
    jal PlaceRacingMoogle
     addu $a0, $s0, $zero
.L800B4BA0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4BB4 PlaceCourse1Piece154Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 154 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece154Balloon, "ax", @progbits
.globl PlaceCourse1Piece154Balloon
PlaceCourse1Piece154Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4BD4
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_154_balloon)
    addiu $a1, $a1, %lo(saucer_piece_154_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4BD4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4BE4 PlaceCourse1Piece159Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 159 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece159Balloon, "ax", @progbits
.globl PlaceCourse1Piece159Balloon
PlaceCourse1Piece159Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4C04
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_159_balloon)
    addiu $a1, $a1, %lo(saucer_piece_159_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4C04:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4C14 PlaceCourse1Piece167Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 167 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece167Balloon, "ax", @progbits
.globl PlaceCourse1Piece167Balloon
PlaceCourse1Piece167Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4C34
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_167_balloon)
    addiu $a1, $a1, %lo(saucer_piece_167_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4C34:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4C44 PlaceCourse1Piece168Trees
# WHAT IT DOES: Puts five trees on piece 168 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the five places of a table to the routine that makes a
#      tree of the first course, with kind 0, the first of its two models. That routine leaves them out against the
#      clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece168Trees, "ax", @progbits
.globl PlaceCourse1Piece168Trees
PlaceCourse1Piece168Trees:
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B4C88
     sw $s0, 0x10($sp)
    addu $s1, $zero, $zero
    sll $s2, $a0, 16
    lui $s0, %hi(saucer_piece_168_trees)
    addiu $s0, $s0, %lo(saucer_piece_168_trees)
.L800B4C6C:
    sra $a0, $s2, 16
    jal PlaceCourse1Tree
     addu $a1, $s0, $zero
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x5
    bne $v0, $zero, .L800B4C6C
     addiu $s0, $s0, 0xA
.L800B4C88:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B4CA4 PlaceCourse1Piece169Trees
# WHAT IT DOES: Puts six trees on piece 169 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the six places of a table to the routine that makes a
#      tree of the first course, with kind 0, the first of its two models. That routine leaves them out against the
#      clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece169Trees, "ax", @progbits
.globl PlaceCourse1Piece169Trees
PlaceCourse1Piece169Trees:
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B4CE8
     sw $s0, 0x10($sp)
    addu $s1, $zero, $zero
    sll $s2, $a0, 16
    lui $s0, %hi(saucer_piece_169_trees)
    addiu $s0, $s0, %lo(saucer_piece_169_trees)
.L800B4CCC:
    sra $a0, $s2, 16
    jal PlaceCourse1Tree
     addu $a1, $s0, $zero
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x6
    bne $v0, $zero, .L800B4CCC
     addiu $s0, $s0, 0xA
.L800B4CE8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B4D04 PlaceCourse1Piece172CrossingSled
# WHAT IT DOES: Puts a moogle that crosses on a sled and a tree on pieces 172 and 175 of the course. With the clock
#       there is nothing.
# HOW: Only when the piece is drawn for the first time: makes the moogle on its sled and then the tree, at the same
#      edge of the piece, 2943 pixels from its origin across the way. The turn in his place sends him to the other
#      edge. One pair of places serves all these pieces, as they are measured from the piece.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece172CrossingSled, "ax", @progbits
.globl PlaceCourse1Piece172CrossingSled
PlaceCourse1Piece172CrossingSled:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B4D3C
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_172_crossing_sled)
    addiu $a1, $a1, %lo(saucer_piece_172_crossing_sled)
    jal PlaceCrossingSled
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_172_tree)
    addiu $a1, $a1, %lo(saucer_piece_172_tree)
    jal PlaceCourse1Tree
     addu $a0, $s0, $zero
.L800B4D3C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4D50 PlaceCourse1Piece173CrossingSled
# WHAT IT DOES: Puts a moogle that crosses on a sled and a tree on pieces 173 and 176 of the course. With the clock
#       there is nothing.
# HOW: Only when the piece is drawn for the first time: makes the moogle on its sled and then the tree, at the same
#      edge of the piece, 128 pixels from its origin across the way. The turn in his place sends him to the other edge.
#      One pair of places serves all these pieces, as they are measured from the piece.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece173CrossingSled, "ax", @progbits
.globl PlaceCourse1Piece173CrossingSled
PlaceCourse1Piece173CrossingSled:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B4D88
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_173_crossing_sled)
    addiu $a1, $a1, %lo(saucer_piece_173_crossing_sled)
    jal PlaceCrossingSled
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_173_tree)
    addiu $a1, $a1, %lo(saucer_piece_173_tree)
    jal PlaceCourse1Tree
     addu $a0, $s0, $zero
.L800B4D88:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4D9C PlaceCourse1Piece174Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 174 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece174Balloon, "ax", @progbits
.globl PlaceCourse1Piece174Balloon
PlaceCourse1Piece174Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4DBC
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_174_balloon)
    addiu $a1, $a1, %lo(saucer_piece_174_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4DBC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4DCC PlaceCourse1Piece178Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 178 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece178Balloon, "ax", @progbits
.globl PlaceCourse1Piece178Balloon
PlaceCourse1Piece178Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4DEC
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_178_balloon)
    addiu $a1, $a1, %lo(saucer_piece_178_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4DEC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4DFC PlaceCourse1Piece179SnowDome
# WHAT IT DOES: Puts an empty snow dome and a moogle that races on a sled on piece 179 of the course. With the clock
#       there is nothing.
# HOW: Only when the piece is drawn for the first time: makes the dome, with kind 0 for an empty one, and at the very
#      same spot the moogle on its sled. He has 10240 pixels to race, and his swaying begins at angle 2048. Their
#      routines leave both out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece179SnowDome, "ax", @progbits
.globl PlaceCourse1Piece179SnowDome
PlaceCourse1Piece179SnowDome:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B4E34
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_179_dome)
    addiu $a1, $a1, %lo(saucer_piece_179_dome)
    jal PlaceSlopeDome
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_179_racing_sled)
    addiu $a1, $a1, %lo(saucer_piece_179_racing_sled)
    jal PlaceRacingSled
     addu $a0, $s0, $zero
.L800B4E34:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4E48 PlaceCourse1Piece180SnowDome
# WHAT IT DOES: Puts an empty snow dome and a moogle that races on a sled on piece 180 of the course. With the clock
#       there is nothing.
# HOW: Only when the piece is drawn for the first time: makes the dome, with kind 0 for an empty one, and at the very
#      same spot the moogle on its sled. He has 6144 pixels to race, and his swaying begins at angle 0. Their routines
#      leave both out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece180SnowDome, "ax", @progbits
.globl PlaceCourse1Piece180SnowDome
PlaceCourse1Piece180SnowDome:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B4E80
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_180_dome)
    addiu $a1, $a1, %lo(saucer_piece_180_dome)
    jal PlaceSlopeDome
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_180_racing_sled)
    addiu $a1, $a1, %lo(saucer_piece_180_racing_sled)
    jal PlaceRacingSled
     addu $a0, $s0, $zero
.L800B4E80:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4E94 PlaceCourse1Piece181SnowDome
# WHAT IT DOES: Puts an empty snow dome and a moogle that races on a sled on piece 181 of the course. With the clock
#       there is nothing.
# HOW: Only when the piece is drawn for the first time: makes the dome, with kind 0 for an empty one, and at the very
#      same spot the moogle on its sled. He has 10240 pixels to race, and his swaying begins at angle 2048. Their
#      routines leave both out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece181SnowDome, "ax", @progbits
.globl PlaceCourse1Piece181SnowDome
PlaceCourse1Piece181SnowDome:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B4ECC
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_181_dome)
    addiu $a1, $a1, %lo(saucer_piece_181_dome)
    jal PlaceSlopeDome
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_181_racing_sled)
    addiu $a1, $a1, %lo(saucer_piece_181_racing_sled)
    jal PlaceRacingSled
     addu $a0, $s0, $zero
.L800B4ECC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4EE0 PlaceCourse1Piece184Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 184 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece184Balloon, "ax", @progbits
.globl PlaceCourse1Piece184Balloon
PlaceCourse1Piece184Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4F00
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_184_balloon)
    addiu $a1, $a1, %lo(saucer_piece_184_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B4F00:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4F10 PlaceCourse1Piece194SnowDome
# WHAT IT DOES: Puts a snow dome with a moogle that runs away to the other side on piece 194 of the course. With the
#       clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a dome of snow. Kind
#      4 puts in a moogle that runs to the other side. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece194SnowDome, "ax", @progbits
.globl PlaceCourse1Piece194SnowDome
PlaceCourse1Piece194SnowDome:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B4F30
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_194_dome)
    addiu $a1, $a1, %lo(saucer_piece_194_dome)
    jal PlaceSlopeDome
     sra $a0, $a0, 16
.L800B4F30:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B4F40 PlaceCourse1Piece195SnowDomes
# WHAT IT DOES: Puts a snow dome out of which a moogle is thrown and a snow dome with a moogle that runs away to one
#       side on piece 195 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      dome of snow. Kind 2 puts a moogle that is thrown out in the first, kind 3 a moogle that runs to one side in the
#      second. That routine leaves them out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece195SnowDomes, "ax", @progbits
.globl PlaceCourse1Piece195SnowDomes
PlaceCourse1Piece195SnowDomes:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B4F7C
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_195_domes)
    addiu $s1, $s1, %lo(saucer_piece_195_domes)
    jal PlaceSlopeDome
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeDome
     addiu $a1, $s1, 0xA
.L800B4F7C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B4F94 PlaceCourse1Piece196SnowDomes
# WHAT IT DOES: Puts a snow dome with a moogle that runs away to the other side and a snow dome out of which a moogle
#       is thrown on piece 196 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      dome of snow. Kind 4 puts a moogle that runs to the other side in the first, kind 2 a moogle that is thrown out
#      in the second. That routine leaves them out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece196SnowDomes, "ax", @progbits
.globl PlaceCourse1Piece196SnowDomes
PlaceCourse1Piece196SnowDomes:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B4FD0
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_196_domes)
    addiu $s1, $s1, %lo(saucer_piece_196_domes)
    jal PlaceSlopeDome
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeDome
     addiu $a1, $s1, 0xA
.L800B4FD0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B4FE8 PlaceCourse1Piece197SnowDomes
# WHAT IT DOES: Puts a snow dome with a moogle at a table and a snow dome with a moogle that runs away to one side on
#       piece 197 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      dome of snow. Kind 1 puts a moogle at a table in the first, kind 3 a moogle that runs to one side in the second.
#      That routine leaves them out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece197SnowDomes, "ax", @progbits
.globl PlaceCourse1Piece197SnowDomes
PlaceCourse1Piece197SnowDomes:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B5024
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_197_domes)
    addiu $s1, $s1, %lo(saucer_piece_197_domes)
    jal PlaceSlopeDome
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeDome
     addiu $a1, $s1, 0xA
.L800B5024:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B503C PlaceCourse1Piece200Balloon
# WHAT IT DOES: Puts a balloon worth five points on piece 200 of the course. With the clock there is nothing. The
#       rider can hit what hangs over the piece.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      2, which is worth five points. That routine leaves it out against the clock. What hangs there is looked at in
#      every call: with the rider on this piece, on triangles 24 to 47, the middle of it, and 256 to 455 pixels above
#      the ground, he falls, unless he is in step 10 or 12 already.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece200Balloon, "ax", @progbits
.globl PlaceCourse1Piece200Balloon
PlaceCourse1Piece200Balloon:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B5064
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_200_balloon)
    addiu $a1, $a1, %lo(saucer_piece_200_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B5064:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $s0, $v0, .L800B5104
     nop
    lui $v0, %hi(saucer_face_number)
    lhu $v0, %lo(saucer_face_number)($v0)
    nop
    addiu $v0, $v0, -0x18
    sltiu $v0, $v0, 0x18
    beq $v0, $zero, .L800B5104
     ori $v0, $zero, 0xA
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B5104
     ori $v0, $zero, 0xC
    beq $v1, $v0, .L800B5104
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v1, $v0, 12
    slti $v0, $v1, 0x100
    bne $v0, $zero, .L800B5104
     slti $v0, $v1, 0x1C0
    bne $v0, $zero, .L800B50EC
     ori $v0, $zero, 0xC
    slti $v0, $v1, 0x1C8
    beq $v0, $zero, .L800B5104
     ori $v0, $zero, 0xA
.L800B50EC:
    lui $at, %hi(D_800DDE70)
    sh $v0, %lo(D_800DDE70)($at)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0xF0
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
.L800B5104:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B5118 PlaceCourse1Piece204Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 204 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Piece204Balloon, "ax", @progbits
.globl PlaceCourse1Piece204Balloon
PlaceCourse1Piece204Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B5138
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_204_balloon)
    addiu $a1, $a1, %lo(saucer_piece_204_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B5138:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B5148 PlaceCourse1Goal
# WHAT IT DOES: Puts the banner of the goal on piece 205, the end of the first course.
# HOW: Only when the piece is drawn for the first time: hands the place and the models 239 and 247 to the routine that
#      makes a banner. It asks nothing about the clock, so the goal is there in every race.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse1Goal, "ax", @progbits
.globl PlaceCourse1Goal
PlaceCourse1Goal:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B5168
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_205_banner)
    addiu $a1, $a1, %lo(saucer_piece_205_banner)
    jal PlaceSlopeBanner
     sra $a0, $a0, 16
.L800B5168:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
