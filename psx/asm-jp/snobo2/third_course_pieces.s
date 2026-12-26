# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800B7294 PlaceCourse3ClosedSign
# WHAT IT DOES: Puts the sign that keeps out on piece 421, where the third course begins, while that course is closed.
# HOW: Only when the piece is drawn for the first time, and only while that part of the course is marked as closed,
#      which the start of a race does with fewer than 70 points on the course before: hands the place and the models
#      238 and 248 to the routine that makes a banner.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3ClosedSign, "ax", @progbits
.globl PlaceCourse3ClosedSign
PlaceCourse3ClosedSign:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B72C4
     sw $ra, 0x10($sp)
    lui $v0, %hi(D_800C828E)
    lbu $v0, %lo(D_800C828E)($v0)
    nop
    beq $v0, $zero, .L800B72C4
     sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_421_banner)
    addiu $a1, $a1, %lo(saucer_piece_421_banner)
    jal PlaceSlopeBanner
     sra $a0, $a0, 16
.L800B72C4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B72D4 PlaceCourse3Start
# WHAT IT DOES: Puts the banner at the start of the third course on piece 425, and starts the race when the rider is
#       there.
# HOW: With the clock and a best time under 1:35 a balloon that lets the rider gain speed faster is there too.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Start, "ax", @progbits
.globl PlaceCourse3Start
PlaceCourse3Start:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    beq $a1, $zero, .L800B734C
     sw $s0, 0x10($sp)
    sll $v0, $s1, 16
    sra $s0, $v0, 16
    lui $a1, %hi(saucer_piece_425_banner)
    addiu $a1, $a1, %lo(saucer_piece_425_banner)
    jal PlaceSlopeBanner
     addu $a0, $s0, $zero
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    beq $v0, $zero, .L800B734C
     nop
    lui $v1, %hi(D_80106B00)
    lw $v1, %lo(D_80106B00)($v1)
    nop
    beq $v1, $zero, .L800B734C
     lui $v0, 0x134
    ori $v0, $v0, 0xFFFF
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L800B734C
     nop
    lui $a1, %hi(saucer_piece_425_balloon)
    addiu $a1, $a1, %lo(saucer_piece_425_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B734C:
    lui $v0, %hi(saucer_is_race_timed)
    lbu $v0, %lo(saucer_is_race_timed)($v0)
    nop
    bne $v0, $zero, .L800B7388
     nop
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s1, .L800B7388
     ori $v0, $zero, 0x3
    lui $at, %hi(saucer_course_number)
    sh $v0, %lo(saucer_course_number)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(saucer_is_race_timed)
    sb $v0, %lo(saucer_is_race_timed)($at)
.L800B7388:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B73A0 PlaceCourse3Piece431Balloons
# WHAT IT DOES: Puts two balloons worth one point on piece 431 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      balloon, with kind 0, which is worth one point. That routine leaves both out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece431Balloons, "ax", @progbits
.globl PlaceCourse3Piece431Balloons
PlaceCourse3Piece431Balloons:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B73DC
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_431_balloons)
    addiu $s1, $s1, %lo(saucer_piece_431_balloons)
    jal PlaceSlopeBalloon
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeBalloon
     addiu $a1, $s1, 0xA
.L800B73DC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B73F4 PlaceCourse3Piece432Balloons
# WHAT IT DOES: Puts two balloons worth one point on piece 432 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      balloon, with kind 0, which is worth one point. That routine leaves both out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece432Balloons, "ax", @progbits
.globl PlaceCourse3Piece432Balloons
PlaceCourse3Piece432Balloons:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B7430
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_432_balloons)
    addiu $s1, $s1, %lo(saucer_piece_432_balloons)
    jal PlaceSlopeBalloon
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeBalloon
     addiu $a1, $s1, 0xA
.L800B7430:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B7448 PlaceCourse3Piece433Balloons
# WHAT IT DOES: Puts two balloons worth one point on piece 433 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      balloon, with kind 0, which is worth one point. That routine leaves both out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece433Balloons, "ax", @progbits
.globl PlaceCourse3Piece433Balloons
PlaceCourse3Piece433Balloons:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B7484
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_433_balloons)
    addiu $s1, $s1, %lo(saucer_piece_433_balloons)
    jal PlaceSlopeBalloon
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeBalloon
     addiu $a1, $s1, 0xA
.L800B7484:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B749C PlaceCourse3Piece434Balloons
# WHAT IT DOES: Puts two balloons worth one point on piece 434 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      balloon, with kind 0, which is worth one point. That routine leaves both out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece434Balloons, "ax", @progbits
.globl PlaceCourse3Piece434Balloons
PlaceCourse3Piece434Balloons:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B74D8
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_434_balloons)
    addiu $s1, $s1, %lo(saucer_piece_434_balloons)
    jal PlaceSlopeBalloon
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeBalloon
     addiu $a1, $s1, 0xA
.L800B74D8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B74F0 PlaceCourse3Piece437Balloon
# WHAT IT DOES: Puts a balloon worth three points on piece 437 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      1, which is worth three points. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece437Balloon, "ax", @progbits
.globl PlaceCourse3Piece437Balloon
PlaceCourse3Piece437Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7510
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_437_balloon)
    addiu $a1, $a1, %lo(saucer_piece_437_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7510:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7520 PlaceCourse3Piece454Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 454 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece454Balloon, "ax", @progbits
.globl PlaceCourse3Piece454Balloon
PlaceCourse3Piece454Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7540
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_454_balloon)
    addiu $a1, $a1, %lo(saucer_piece_454_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7540:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7550 PlaceCourse3Piece459Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 459 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece459Balloon, "ax", @progbits
.globl PlaceCourse3Piece459Balloon
PlaceCourse3Piece459Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7570
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_459_balloon)
    addiu $a1, $a1, %lo(saucer_piece_459_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7570:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7580 PlaceCourse3Piece463Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 463 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece463Balloon, "ax", @progbits
.globl PlaceCourse3Piece463Balloon
PlaceCourse3Piece463Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B75A0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_463_balloon)
    addiu $a1, $a1, %lo(saucer_piece_463_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B75A0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B75B0 PlaceCourse3Piece467Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 467 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece467Balloon, "ax", @progbits
.globl PlaceCourse3Piece467Balloon
PlaceCourse3Piece467Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B75D0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_467_balloon)
    addiu $a1, $a1, %lo(saucer_piece_467_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B75D0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B75E0 PlaceCourse3Piece473Snowman
# WHAT IT DOES: Puts a snowman on piece 473 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 0 for a snowman. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece473Snowman, "ax", @progbits
.globl PlaceCourse3Piece473Snowman
PlaceCourse3Piece473Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7600
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_473_snowman)
    addiu $a1, $a1, %lo(saucer_piece_473_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B7600:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7610 PlaceCourse3Piece488Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 488 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece488Balloon, "ax", @progbits
.globl PlaceCourse3Piece488Balloon
PlaceCourse3Piece488Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7630
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_488_balloon)
    addiu $a1, $a1, %lo(saucer_piece_488_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7630:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7640 PlaceCourse3Piece493Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 493 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      544 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece493Icicle, "ax", @progbits
.globl PlaceCourse3Piece493Icicle
PlaceCourse3Piece493Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7660
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_493_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_493_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7660:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7670 PlaceCourse3Piece494Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 494 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      576 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece494Icicle, "ax", @progbits
.globl PlaceCourse3Piece494Icicle
PlaceCourse3Piece494Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7690
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_494_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_494_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7690:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B76A0 PlaceCourse3Piece495Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 495 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      560 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece495Icicle, "ax", @progbits
.globl PlaceCourse3Piece495Icicle
PlaceCourse3Piece495Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B76C0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_495_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_495_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B76C0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B76D0 PlaceCourse3Piece496Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 496 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      576 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece496Icicle, "ax", @progbits
.globl PlaceCourse3Piece496Icicle
PlaceCourse3Piece496Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B76F0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_496_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_496_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B76F0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7700 PlaceCourse3Piece497Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 497 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      560 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece497Icicle, "ax", @progbits
.globl PlaceCourse3Piece497Icicle
PlaceCourse3Piece497Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7720
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_497_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_497_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7720:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7730 PlaceCourse3Piece498Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 498 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      544 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece498Icicle, "ax", @progbits
.globl PlaceCourse3Piece498Icicle
PlaceCourse3Piece498Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7750
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_498_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_498_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7750:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7760 PlaceCourse3Piece499Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 499 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      576 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece499Icicle, "ax", @progbits
.globl PlaceCourse3Piece499Icicle
PlaceCourse3Piece499Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7780
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_499_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_499_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7780:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7790 PlaceCourse3Piece500Icicle
# WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 500 of the course. With the clock there
#       is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      576 pixels above the place, free to fall. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece500Icicle, "ax", @progbits
.globl PlaceCourse3Piece500Icicle
PlaceCourse3Piece500Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B77B0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_500_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_500_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B77B0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B77C0 PlaceCourse3Piece501Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 501 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      560 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece501Icicle, "ax", @progbits
.globl PlaceCourse3Piece501Icicle
PlaceCourse3Piece501Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B77E0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_501_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_501_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B77E0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B77F0 PlaceCourse3Piece502Icicle
# WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 502 of the course. With the clock there
#       is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      576 pixels above the place, free to fall. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece502Icicle, "ax", @progbits
.globl PlaceCourse3Piece502Icicle
PlaceCourse3Piece502Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7810
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_502_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_502_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7810:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7820 PlaceCourse3Piece503Icicle
# WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 503 of the course. With the clock there
#       is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      592 pixels above the place, free to fall. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece503Icicle, "ax", @progbits
.globl PlaceCourse3Piece503Icicle
PlaceCourse3Piece503Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7840
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_503_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_503_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7840:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7850 PlaceCourse3Piece504Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 504 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      544 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece504Icicle, "ax", @progbits
.globl PlaceCourse3Piece504Icicle
PlaceCourse3Piece504Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7870
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_504_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_504_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7870:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7880 PlaceCourse3Piece505Icicle
# WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 505 of the course. With the clock there
#       is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      576 pixels above the place, free to fall. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece505Icicle, "ax", @progbits
.globl PlaceCourse3Piece505Icicle
PlaceCourse3Piece505Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B78A0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_505_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_505_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B78A0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B78B0 PlaceCourse3Piece506Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 506 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      544 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece506Icicle, "ax", @progbits
.globl PlaceCourse3Piece506Icicle
PlaceCourse3Piece506Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B78D0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_506_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_506_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B78D0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B78E0 PlaceCourse3Piece507Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 507 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      512 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece507Icicle, "ax", @progbits
.globl PlaceCourse3Piece507Icicle
PlaceCourse3Piece507Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7900
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_507_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_507_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7900:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7910 PlaceCourse3Piece508Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 508 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      512 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece508Icicle, "ax", @progbits
.globl PlaceCourse3Piece508Icicle
PlaceCourse3Piece508Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7930
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_508_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_508_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7930:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7940 PlaceCourse3Piece509Icicle
# WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 509 of the course. With the clock there
#       is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      576 pixels above the place, free to fall. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece509Icicle, "ax", @progbits
.globl PlaceCourse3Piece509Icicle
PlaceCourse3Piece509Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7960
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_509_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_509_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7960:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7970 PlaceCourse3Piece510Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 510 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      544 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece510Icicle, "ax", @progbits
.globl PlaceCourse3Piece510Icicle
PlaceCourse3Piece510Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7990
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_510_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_510_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7990:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B79A0 PlaceCourse3Piece513IceBoulder
# WHAT IT DOES: Puts a boulder of ice that falls when the rider comes near and a balloon worth one point on piece 513
#       of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the ice's place to the routine that hangs up ice: a
#      boulder, 896 pixels above the place, free to fall; then the balloon's place to the routine that makes a balloon,
#      with kind 0, which is worth one point. Those routines leave everything out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece513IceBoulder, "ax", @progbits
.globl PlaceCourse3Piece513IceBoulder
PlaceCourse3Piece513IceBoulder:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B79D8
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_513_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_513_hanging_ice)
    jal PlaceHangingIce
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_513_balloon)
    addiu $a1, $a1, %lo(saucer_piece_513_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B79D8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B79EC PlaceCourse3Piece514Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 514 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      576 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece514Icicle, "ax", @progbits
.globl PlaceCourse3Piece514Icicle
PlaceCourse3Piece514Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7A0C
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_514_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_514_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7A0C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7A1C PlaceCourse3Piece515Icicle
# WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 515 of the course. With the clock there
#       is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      544 pixels above the place, free to fall. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece515Icicle, "ax", @progbits
.globl PlaceCourse3Piece515Icicle
PlaceCourse3Piece515Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7A3C
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_515_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_515_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7A3C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7A4C PlaceCourse3Piece516Icicle
# WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 516 of the course. With the clock there
#       is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      560 pixels above the place, free to fall. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece516Icicle, "ax", @progbits
.globl PlaceCourse3Piece516Icicle
PlaceCourse3Piece516Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7A6C
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_516_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_516_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7A6C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7A7C PlaceCourse3Piece519IceBoulder
# WHAT IT DOES: Puts a boulder of ice that falls when the rider comes near and a balloon worth one point on piece 519
#       of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the ice's place to the routine that hangs up ice: a
#      boulder, 896 pixels above the place, free to fall; then the balloon's place to the routine that makes a balloon,
#      with kind 0, which is worth one point. Those routines leave everything out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece519IceBoulder, "ax", @progbits
.globl PlaceCourse3Piece519IceBoulder
PlaceCourse3Piece519IceBoulder:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B7AB4
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_519_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_519_hanging_ice)
    jal PlaceHangingIce
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_519_balloon)
    addiu $a1, $a1, %lo(saucer_piece_519_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B7AB4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7AC8 PlaceCourse3Piece532Balloon
# WHAT IT DOES: Puts a balloon worth three points on piece 532 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      1, which is worth three points. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece532Balloon, "ax", @progbits
.globl PlaceCourse3Piece532Balloon
PlaceCourse3Piece532Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7AE8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_532_balloon)
    addiu $a1, $a1, %lo(saucer_piece_532_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7AE8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7AF8 PlaceCourse3Piece537IceRock
# WHAT IT DOES: Puts a small rock of ice on piece 537 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
#      kind 0 for a small one. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece537IceRock, "ax", @progbits
.globl PlaceCourse3Piece537IceRock
PlaceCourse3Piece537IceRock:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7B18
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_537_ice_rock)
    addiu $a1, $a1, %lo(saucer_piece_537_ice_rock)
    jal PlaceIceRock
     sra $a0, $a0, 16
.L800B7B18:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7B28 PlaceCourse3Piece539Nothing
# WHAT IT DOES: Nothing: piece 539 of the course has nothing on it.
# HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
#      pieces have none.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceCourse3Piece539Nothing, "ax", @progbits
.globl PlaceCourse3Piece539Nothing
PlaceCourse3Piece539Nothing:
    jr $ra
     nop

# @routine snobo2 800B7B30 PlaceCourse3Piece540IceRock
# WHAT IT DOES: Puts a big rock of ice and a balloon worth one point on piece 540 of the course. With the clock there
#       is nothing.
# HOW: Only when the piece is drawn for the first time: hands the rock's place to the routine that makes a rock of ice,
#      with kind 1 for a big one; then the balloon's place to the routine that makes a balloon, with kind 0, which is
#      worth one point. Those routines leave everything out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece540IceRock, "ax", @progbits
.globl PlaceCourse3Piece540IceRock
PlaceCourse3Piece540IceRock:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B7B68
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_540_ice_rock)
    addiu $a1, $a1, %lo(saucer_piece_540_ice_rock)
    jal PlaceIceRock
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_540_balloon)
    addiu $a1, $a1, %lo(saucer_piece_540_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B7B68:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7B7C PlaceCourse3Piece543IceRock
# WHAT IT DOES: Puts a small rock of ice on piece 543 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
#      kind 0 for a small one. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece543IceRock, "ax", @progbits
.globl PlaceCourse3Piece543IceRock
PlaceCourse3Piece543IceRock:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7B9C
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_543_ice_rock)
    addiu $a1, $a1, %lo(saucer_piece_543_ice_rock)
    jal PlaceIceRock
     sra $a0, $a0, 16
.L800B7B9C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7BAC PlaceCourse3Piece544IceRock
# WHAT IT DOES: Puts a big rock of ice on piece 544 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
#      kind 1 for a big one. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece544IceRock, "ax", @progbits
.globl PlaceCourse3Piece544IceRock
PlaceCourse3Piece544IceRock:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7BCC
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_544_ice_rock)
    addiu $a1, $a1, %lo(saucer_piece_544_ice_rock)
    jal PlaceIceRock
     sra $a0, $a0, 16
.L800B7BCC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7BDC PlaceCourse3Piece545IceRock
# WHAT IT DOES: Puts a small rock of ice on piece 545 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
#      kind 0 for a small one. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece545IceRock, "ax", @progbits
.globl PlaceCourse3Piece545IceRock
PlaceCourse3Piece545IceRock:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7BFC
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_545_ice_rock)
    addiu $a1, $a1, %lo(saucer_piece_545_ice_rock)
    jal PlaceIceRock
     sra $a0, $a0, 16
.L800B7BFC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7C0C PlaceCourse3Piece546Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 546 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece546Balloon, "ax", @progbits
.globl PlaceCourse3Piece546Balloon
PlaceCourse3Piece546Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7C2C
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_546_balloon)
    addiu $a1, $a1, %lo(saucer_piece_546_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7C2C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7C3C PlaceCourse3Piece547Nothing
# WHAT IT DOES: Nothing: piece 547 of the course has nothing on it.
# HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
#      pieces have none.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceCourse3Piece547Nothing, "ax", @progbits
.globl PlaceCourse3Piece547Nothing
PlaceCourse3Piece547Nothing:
    jr $ra
     nop

# @routine snobo2 800B7C44 PlaceCourse3Piece548Nothing
# WHAT IT DOES: Nothing: piece 548 of the course has nothing on it.
# HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
#      pieces have none.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceCourse3Piece548Nothing, "ax", @progbits
.globl PlaceCourse3Piece548Nothing
PlaceCourse3Piece548Nothing:
    jr $ra
     nop

# @routine snobo2 800B7C4C PlaceCourse3Piece549IceRock
# WHAT IT DOES: Puts a big rock of ice on piece 549 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
#      kind 1 for a big one. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece549IceRock, "ax", @progbits
.globl PlaceCourse3Piece549IceRock
PlaceCourse3Piece549IceRock:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7C6C
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_549_ice_rock)
    addiu $a1, $a1, %lo(saucer_piece_549_ice_rock)
    jal PlaceIceRock
     sra $a0, $a0, 16
.L800B7C6C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7C7C PlaceCourse3Piece550Nothing
# WHAT IT DOES: Nothing: piece 550 of the course has nothing on it.
# HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
#      pieces have none.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceCourse3Piece550Nothing, "ax", @progbits
.globl PlaceCourse3Piece550Nothing
PlaceCourse3Piece550Nothing:
    jr $ra
     nop

# @routine snobo2 800B7C84 PlaceCourse3Piece551Nothing
# WHAT IT DOES: Nothing: piece 551 of the course has nothing on it.
# HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
#      pieces have none.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceCourse3Piece551Nothing, "ax", @progbits
.globl PlaceCourse3Piece551Nothing
PlaceCourse3Piece551Nothing:
    jr $ra
     nop

# @routine snobo2 800B7C8C PlaceCourse3Piece552IceRock
# WHAT IT DOES: Puts a small rock of ice on piece 552 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
#      kind 0 for a small one. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece552IceRock, "ax", @progbits
.globl PlaceCourse3Piece552IceRock
PlaceCourse3Piece552IceRock:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7CAC
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_552_ice_rock)
    addiu $a1, $a1, %lo(saucer_piece_552_ice_rock)
    jal PlaceIceRock
     sra $a0, $a0, 16
.L800B7CAC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7CBC PlaceCourse3Piece553IceRock
# WHAT IT DOES: Puts a big rock of ice and a balloon worth one point on piece 553 of the course. With the clock there
#       is nothing.
# HOW: Only when the piece is drawn for the first time: hands the rock's place to the routine that makes a rock of ice,
#      with kind 1 for a big one; then the balloon's place to the routine that makes a balloon, with kind 0, which is
#      worth one point. Those routines leave everything out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece553IceRock, "ax", @progbits
.globl PlaceCourse3Piece553IceRock
PlaceCourse3Piece553IceRock:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B7CF4
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_553_ice_rock)
    addiu $a1, $a1, %lo(saucer_piece_553_ice_rock)
    jal PlaceIceRock
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_553_balloon)
    addiu $a1, $a1, %lo(saucer_piece_553_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B7CF4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7D08 PlaceCourse3Piece554Nothing
# WHAT IT DOES: Nothing: piece 554 of the course has nothing on it.
# HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
#      pieces have none.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceCourse3Piece554Nothing, "ax", @progbits
.globl PlaceCourse3Piece554Nothing
PlaceCourse3Piece554Nothing:
    jr $ra
     nop

# @routine snobo2 800B7D10 PlaceCourse3Piece557Nothing
# WHAT IT DOES: Nothing: piece 557 of the course has nothing on it.
# HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
#      pieces have none.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceCourse3Piece557Nothing, "ax", @progbits
.globl PlaceCourse3Piece557Nothing
PlaceCourse3Piece557Nothing:
    jr $ra
     nop

# @routine snobo2 800B7D18 PlaceCourse3Piece560IceRock
# WHAT IT DOES: Puts a small rock of ice on piece 560 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
#      kind 0 for a small one. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece560IceRock, "ax", @progbits
.globl PlaceCourse3Piece560IceRock
PlaceCourse3Piece560IceRock:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7D38
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_560_ice_rock)
    addiu $a1, $a1, %lo(saucer_piece_560_ice_rock)
    jal PlaceIceRock
     sra $a0, $a0, 16
.L800B7D38:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7D48 PlaceCourse3Piece561IceRock
# WHAT IT DOES: Puts a small rock of ice and a balloon worth one point on piece 561 of the course. With the clock
#       there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the rock's place to the routine that makes a rock of ice,
#      with kind 0 for a small one; then the balloon's place to the routine that makes a balloon, with kind 0, which is
#      worth one point. Those routines leave everything out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece561IceRock, "ax", @progbits
.globl PlaceCourse3Piece561IceRock
PlaceCourse3Piece561IceRock:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B7D80
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_561_ice_rock)
    addiu $a1, $a1, %lo(saucer_piece_561_ice_rock)
    jal PlaceIceRock
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_561_balloon)
    addiu $a1, $a1, %lo(saucer_piece_561_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B7D80:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7D94 PlaceCourse3Piece563IceRocks
# WHAT IT DOES: Puts two small rocks of ice on piece 563 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      rock of ice, with kind 0 for a small one. That routine leaves both out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece563IceRocks, "ax", @progbits
.globl PlaceCourse3Piece563IceRocks
PlaceCourse3Piece563IceRocks:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B7DD0
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_563_ice_rocks)
    addiu $s1, $s1, %lo(saucer_piece_563_ice_rocks)
    jal PlaceIceRock
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceIceRock
     addiu $a1, $s1, 0xA
.L800B7DD0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B7DE8 PlaceCourse3Piece574Snowman
# WHAT IT DOES: Puts a snowman on piece 574 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 0 for a snowman. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece574Snowman, "ax", @progbits
.globl PlaceCourse3Piece574Snowman
PlaceCourse3Piece574Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7E08
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_574_snowman)
    addiu $a1, $a1, %lo(saucer_piece_574_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B7E08:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7E18 PlaceCourse3Piece575Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 575 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece575Balloon, "ax", @progbits
.globl PlaceCourse3Piece575Balloon
PlaceCourse3Piece575Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7E38
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_575_balloon)
    addiu $a1, $a1, %lo(saucer_piece_575_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7E38:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7E48 PlaceCourse3Piece576Snowman
# WHAT IT DOES: Puts a snowman on piece 576 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 0 for a snowman. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece576Snowman, "ax", @progbits
.globl PlaceCourse3Piece576Snowman
PlaceCourse3Piece576Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7E68
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_576_snowman)
    addiu $a1, $a1, %lo(saucer_piece_576_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B7E68:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7E78 PlaceCourse3Piece577Snowman
# WHAT IT DOES: Puts a snowman on piece 577 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 0 for a snowman. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece577Snowman, "ax", @progbits
.globl PlaceCourse3Piece577Snowman
PlaceCourse3Piece577Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7E98
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_577_snowman)
    addiu $a1, $a1, %lo(saucer_piece_577_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B7E98:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7EA8 PlaceCourse3Piece578Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 578 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece578Balloon, "ax", @progbits
.globl PlaceCourse3Piece578Balloon
PlaceCourse3Piece578Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7EC8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_578_balloon)
    addiu $a1, $a1, %lo(saucer_piece_578_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7EC8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7ED8 PlaceCourse3Piece579Snowman
# WHAT IT DOES: Puts a snowman on piece 579 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 0 for a snowman. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece579Snowman, "ax", @progbits
.globl PlaceCourse3Piece579Snowman
PlaceCourse3Piece579Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7EF8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_579_snowman)
    addiu $a1, $a1, %lo(saucer_piece_579_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B7EF8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7F08 PlaceCourse3Piece580Snowman
# WHAT IT DOES: Puts a snowman on piece 580 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 0 for a snowman. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece580Snowman, "ax", @progbits
.globl PlaceCourse3Piece580Snowman
PlaceCourse3Piece580Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7F28
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_580_snowman)
    addiu $a1, $a1, %lo(saucer_piece_580_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B7F28:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7F38 PlaceCourse3Piece581Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 581 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece581Balloon, "ax", @progbits
.globl PlaceCourse3Piece581Balloon
PlaceCourse3Piece581Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7F58
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_581_balloon)
    addiu $a1, $a1, %lo(saucer_piece_581_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7F58:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7F68 PlaceCourse3Piece582Snowman
# WHAT IT DOES: Puts a snowman on piece 582 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 0 for a snowman. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece582Snowman, "ax", @progbits
.globl PlaceCourse3Piece582Snowman
PlaceCourse3Piece582Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7F88
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_582_snowman)
    addiu $a1, $a1, %lo(saucer_piece_582_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B7F88:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7F98 PlaceCourse3Piece589Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 589 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece589Balloon, "ax", @progbits
.globl PlaceCourse3Piece589Balloon
PlaceCourse3Piece589Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7FB8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_589_balloon)
    addiu $a1, $a1, %lo(saucer_piece_589_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7FB8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7FC8 PlaceCourse3Piece603Snowball
# WHAT IT DOES: Puts a big snowball with a moogle on it and a balloon worth one point on piece 603 of the course. With
#       the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the snowball's place to the routine that makes a snowball
#      and its moogle, marked as big; then the balloon's place to the routine that makes a balloon, with kind 0, which
#      is worth one point. The shifts of the ball are 4 for how fast it rolls to and fro and 4 for how far. Those
#      routines leave everything out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece603Snowball, "ax", @progbits
.globl PlaceCourse3Piece603Snowball
PlaceCourse3Piece603Snowball:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B8000
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_603_snowball)
    addiu $a1, $a1, %lo(saucer_piece_603_snowball)
    jal PlaceRollingSnowball
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_603_balloon)
    addiu $a1, $a1, %lo(saucer_piece_603_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B8000:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B8014 PlaceCourse3Piece607Snowball
# WHAT IT DOES: Puts a small snowball with a moogle on it on piece 607 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a snowball and its
#      moogle, marked as small. The shifts of the ball are 4 for how fast it rolls to and fro and 4 for how far. That
#      routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece607Snowball, "ax", @progbits
.globl PlaceCourse3Piece607Snowball
PlaceCourse3Piece607Snowball:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B8034
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_607_snowball)
    addiu $a1, $a1, %lo(saucer_piece_607_snowball)
    jal PlaceRollingSnowball
     sra $a0, $a0, 16
.L800B8034:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B8044 PlaceCourse3Piece611Snowballs
# WHAT IT DOES: Puts two small snowballs with moogles on them and a balloon worth three points on piece 611 of the
#       course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      snowball and its moogle, marked as small; then the balloon's place to the routine that makes a balloon, with
#      kind 1, which is worth three points. The balls begin at frames 0 and 128; their shifts are 5 and 5 for how fast
#      they roll to and fro, and 4 and 4 for how far. Those routines leave everything out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece611Snowballs, "ax", @progbits
.globl PlaceCourse3Piece611Snowballs
PlaceCourse3Piece611Snowballs:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B8090
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_611_snowballs)
    addiu $s1, $s1, %lo(saucer_piece_611_snowballs)
    jal PlaceRollingSnowball
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceRollingSnowball
     addiu $a1, $s1, 0x10
    lui $a1, %hi(saucer_piece_611_balloon)
    addiu $a1, $a1, %lo(saucer_piece_611_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B8090:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B80A8 PlaceCourse3Piece616Snowball
# WHAT IT DOES: Puts a big snowball with a moogle on it on piece 616 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a snowball and its
#      moogle, marked as big. The shifts of the ball are 5 for how fast it rolls to and fro and 5 for how far. That
#      routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece616Snowball, "ax", @progbits
.globl PlaceCourse3Piece616Snowball
PlaceCourse3Piece616Snowball:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B80C8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_616_snowball)
    addiu $a1, $a1, %lo(saucer_piece_616_snowball)
    jal PlaceRollingSnowball
     sra $a0, $a0, 16
.L800B80C8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B80D8 PlaceCourse3Piece620Snowballs
# WHAT IT DOES: Puts two small snowballs with moogles on them and a balloon worth five points on piece 620 of the
#       course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      snowball and its moogle, marked as small; then the balloon's place to the routine that makes a balloon, with
#      kind 2, which is worth five points. The balls begin at frames 0 and 64; their shifts are 6 and 5 for how fast
#      they roll to and fro, and 4 and 4 for how far. Those routines leave everything out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece620Snowballs, "ax", @progbits
.globl PlaceCourse3Piece620Snowballs
PlaceCourse3Piece620Snowballs:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B8124
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_620_snowballs)
    addiu $s1, $s1, %lo(saucer_piece_620_snowballs)
    jal PlaceRollingSnowball
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceRollingSnowball
     addiu $a1, $s1, 0x10
    lui $a1, %hi(saucer_piece_620_balloon)
    addiu $a1, $a1, %lo(saucer_piece_620_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B8124:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B813C PlaceCourse3Piece627Snowball
# WHAT IT DOES: Puts a small snowball with a moogle on it and a balloon worth one point on piece 627 of the course.
#       With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the snowball's place to the routine that makes a snowball
#      and its moogle, marked as small; then the balloon's place to the routine that makes a balloon, with kind 0,
#      which is worth one point. The shifts of the ball are 5 for how fast it rolls to and fro and 4 for how far. Those
#      routines leave everything out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece627Snowball, "ax", @progbits
.globl PlaceCourse3Piece627Snowball
PlaceCourse3Piece627Snowball:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B8174
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_627_snowball)
    addiu $a1, $a1, %lo(saucer_piece_627_snowball)
    jal PlaceRollingSnowball
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_627_balloon)
    addiu $a1, $a1, %lo(saucer_piece_627_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B8174:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B8188 PlaceCourse3Piece631Snowball
# WHAT IT DOES: Puts a big snowball with a moogle on it on piece 631 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a snowball and its
#      moogle, marked as big. The shifts of the ball are 5 for how fast it rolls to and fro and 5 for how far. That
#      routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece631Snowball, "ax", @progbits
.globl PlaceCourse3Piece631Snowball
PlaceCourse3Piece631Snowball:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B81A8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_631_snowball)
    addiu $a1, $a1, %lo(saucer_piece_631_snowball)
    jal PlaceRollingSnowball
     sra $a0, $a0, 16
.L800B81A8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B81B8 PlaceCourse3Piece634Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 634 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece634Balloon, "ax", @progbits
.globl PlaceCourse3Piece634Balloon
PlaceCourse3Piece634Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B81D8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_634_balloon)
    addiu $a1, $a1, %lo(saucer_piece_634_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B81D8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B81E8 PlaceCourse3Goal
# WHAT IT DOES: Puts the banner of the goal on piece 635, the end of the third course.
# HOW: Only when the piece is drawn for the first time: hands the place and the models 239 and 247 to the routine that
#      makes a banner. It asks nothing about the clock, so the goal is there in every race.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Goal, "ax", @progbits
.globl PlaceCourse3Goal
PlaceCourse3Goal:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B8208
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_635_banner)
    addiu $a1, $a1, %lo(saucer_piece_635_banner)
    jal PlaceSlopeBanner
     sra $a0, $a0, 16
.L800B8208:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
