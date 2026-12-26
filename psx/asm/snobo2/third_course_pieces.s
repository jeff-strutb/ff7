# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800B72DC PlaceCourse3ClosedSign
# WHAT IT DOES: Puts the sign that keeps out on piece 421, where the third course begins, while that course is closed.
# HOW: Only when the piece is drawn for the first time, and only while that part of the course is marked as closed,
#      which the start of a race does with fewer than 70 points on the course before: hands the place and the models
#      238 and 248 to the routine that makes a banner.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3ClosedSign, "ax", @progbits
.globl PlaceCourse3ClosedSign
PlaceCourse3ClosedSign:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B730C
     sw $ra, 0x10($sp)
    lui $v0, %hi(D_800C82CE)
    lbu $v0, %lo(D_800C82CE)($v0)
    nop
    beq $v0, $zero, .L800B730C
     sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_421_banner)
    addiu $a1, $a1, %lo(saucer_piece_421_banner)
    jal PlaceSlopeBanner
     sra $a0, $a0, 16
.L800B730C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B731C PlaceCourse3Start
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
    beq $a1, $zero, .L800B7394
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
    beq $v0, $zero, .L800B7394
     nop
    lui $v1, %hi(D_80106B30)
    lw $v1, %lo(D_80106B30)($v1)
    nop
    beq $v1, $zero, .L800B7394
     lui $v0, 0x134
    ori $v0, $v0, 0xFFFF
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L800B7394
     nop
    lui $a1, %hi(saucer_piece_425_balloon)
    addiu $a1, $a1, %lo(saucer_piece_425_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B7394:
    lui $v0, %hi(saucer_is_race_timed)
    lbu $v0, %lo(saucer_is_race_timed)($v0)
    nop
    bne $v0, $zero, .L800B73D0
     nop
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s1, .L800B73D0
     ori $v0, $zero, 0x3
    lui $at, %hi(saucer_course_number)
    sh $v0, %lo(saucer_course_number)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(saucer_is_race_timed)
    sb $v0, %lo(saucer_is_race_timed)($at)
.L800B73D0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B73E8 PlaceCourse3Piece431Balloons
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
    beq $a1, $zero, .L800B7424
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
.L800B7424:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B743C PlaceCourse3Piece432Balloons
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
    beq $a1, $zero, .L800B7478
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
.L800B7478:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B7490 PlaceCourse3Piece433Balloons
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
    beq $a1, $zero, .L800B74CC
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
.L800B74CC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B74E4 PlaceCourse3Piece434Balloons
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
    beq $a1, $zero, .L800B7520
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
.L800B7520:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B7538 PlaceCourse3Piece437Balloon
# WHAT IT DOES: Puts a balloon worth three points on piece 437 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      1, which is worth three points. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece437Balloon, "ax", @progbits
.globl PlaceCourse3Piece437Balloon
PlaceCourse3Piece437Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7558
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_437_balloon)
    addiu $a1, $a1, %lo(saucer_piece_437_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7558:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7568 PlaceCourse3Piece454Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 454 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece454Balloon, "ax", @progbits
.globl PlaceCourse3Piece454Balloon
PlaceCourse3Piece454Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7588
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_454_balloon)
    addiu $a1, $a1, %lo(saucer_piece_454_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7588:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7598 PlaceCourse3Piece459Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 459 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece459Balloon, "ax", @progbits
.globl PlaceCourse3Piece459Balloon
PlaceCourse3Piece459Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B75B8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_459_balloon)
    addiu $a1, $a1, %lo(saucer_piece_459_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B75B8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B75C8 PlaceCourse3Piece463Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 463 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece463Balloon, "ax", @progbits
.globl PlaceCourse3Piece463Balloon
PlaceCourse3Piece463Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B75E8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_463_balloon)
    addiu $a1, $a1, %lo(saucer_piece_463_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B75E8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B75F8 PlaceCourse3Piece467Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 467 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece467Balloon, "ax", @progbits
.globl PlaceCourse3Piece467Balloon
PlaceCourse3Piece467Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7618
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_467_balloon)
    addiu $a1, $a1, %lo(saucer_piece_467_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7618:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7628 PlaceCourse3Piece473Snowman
# WHAT IT DOES: Puts a snowman on piece 473 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 0 for a snowman. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece473Snowman, "ax", @progbits
.globl PlaceCourse3Piece473Snowman
PlaceCourse3Piece473Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7648
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_473_snowman)
    addiu $a1, $a1, %lo(saucer_piece_473_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B7648:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7658 PlaceCourse3Piece488Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 488 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece488Balloon, "ax", @progbits
.globl PlaceCourse3Piece488Balloon
PlaceCourse3Piece488Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7678
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_488_balloon)
    addiu $a1, $a1, %lo(saucer_piece_488_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7678:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7688 PlaceCourse3Piece493Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 493 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      544 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece493Icicle, "ax", @progbits
.globl PlaceCourse3Piece493Icicle
PlaceCourse3Piece493Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B76A8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_493_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_493_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B76A8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B76B8 PlaceCourse3Piece494Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 494 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      576 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece494Icicle, "ax", @progbits
.globl PlaceCourse3Piece494Icicle
PlaceCourse3Piece494Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B76D8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_494_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_494_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B76D8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B76E8 PlaceCourse3Piece495Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 495 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      560 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece495Icicle, "ax", @progbits
.globl PlaceCourse3Piece495Icicle
PlaceCourse3Piece495Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7708
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_495_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_495_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7708:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7718 PlaceCourse3Piece496Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 496 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      576 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece496Icicle, "ax", @progbits
.globl PlaceCourse3Piece496Icicle
PlaceCourse3Piece496Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7738
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_496_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_496_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7738:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7748 PlaceCourse3Piece497Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 497 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      560 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece497Icicle, "ax", @progbits
.globl PlaceCourse3Piece497Icicle
PlaceCourse3Piece497Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7768
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_497_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_497_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7768:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7778 PlaceCourse3Piece498Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 498 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      544 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece498Icicle, "ax", @progbits
.globl PlaceCourse3Piece498Icicle
PlaceCourse3Piece498Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7798
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_498_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_498_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7798:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B77A8 PlaceCourse3Piece499Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 499 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      576 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece499Icicle, "ax", @progbits
.globl PlaceCourse3Piece499Icicle
PlaceCourse3Piece499Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B77C8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_499_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_499_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B77C8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B77D8 PlaceCourse3Piece500Icicle
# WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 500 of the course. With the clock there
#       is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      576 pixels above the place, free to fall. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece500Icicle, "ax", @progbits
.globl PlaceCourse3Piece500Icicle
PlaceCourse3Piece500Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B77F8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_500_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_500_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B77F8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7808 PlaceCourse3Piece501Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 501 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      560 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece501Icicle, "ax", @progbits
.globl PlaceCourse3Piece501Icicle
PlaceCourse3Piece501Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7828
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_501_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_501_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7828:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7838 PlaceCourse3Piece502Icicle
# WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 502 of the course. With the clock there
#       is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      576 pixels above the place, free to fall. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece502Icicle, "ax", @progbits
.globl PlaceCourse3Piece502Icicle
PlaceCourse3Piece502Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7858
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_502_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_502_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7858:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7868 PlaceCourse3Piece503Icicle
# WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 503 of the course. With the clock there
#       is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      592 pixels above the place, free to fall. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece503Icicle, "ax", @progbits
.globl PlaceCourse3Piece503Icicle
PlaceCourse3Piece503Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7888
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_503_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_503_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7888:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7898 PlaceCourse3Piece504Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 504 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      544 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece504Icicle, "ax", @progbits
.globl PlaceCourse3Piece504Icicle
PlaceCourse3Piece504Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B78B8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_504_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_504_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B78B8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B78C8 PlaceCourse3Piece505Icicle
# WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 505 of the course. With the clock there
#       is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      576 pixels above the place, free to fall. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece505Icicle, "ax", @progbits
.globl PlaceCourse3Piece505Icicle
PlaceCourse3Piece505Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B78E8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_505_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_505_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B78E8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B78F8 PlaceCourse3Piece506Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 506 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      544 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece506Icicle, "ax", @progbits
.globl PlaceCourse3Piece506Icicle
PlaceCourse3Piece506Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7918
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_506_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_506_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7918:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7928 PlaceCourse3Piece507Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 507 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      512 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece507Icicle, "ax", @progbits
.globl PlaceCourse3Piece507Icicle
PlaceCourse3Piece507Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7948
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_507_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_507_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7948:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7958 PlaceCourse3Piece508Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 508 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      512 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece508Icicle, "ax", @progbits
.globl PlaceCourse3Piece508Icicle
PlaceCourse3Piece508Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7978
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_508_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_508_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7978:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7988 PlaceCourse3Piece509Icicle
# WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 509 of the course. With the clock there
#       is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      576 pixels above the place, free to fall. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece509Icicle, "ax", @progbits
.globl PlaceCourse3Piece509Icicle
PlaceCourse3Piece509Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B79A8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_509_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_509_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B79A8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B79B8 PlaceCourse3Piece510Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 510 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      544 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece510Icicle, "ax", @progbits
.globl PlaceCourse3Piece510Icicle
PlaceCourse3Piece510Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B79D8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_510_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_510_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B79D8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B79E8 PlaceCourse3Piece513IceBoulder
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
    beq $a1, $zero, .L800B7A20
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
.L800B7A20:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7A34 PlaceCourse3Piece514Icicle
# WHAT IT DOES: Puts an icicle that hangs there on piece 514 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      576 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece514Icicle, "ax", @progbits
.globl PlaceCourse3Piece514Icicle
PlaceCourse3Piece514Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7A54
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_514_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_514_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7A54:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7A64 PlaceCourse3Piece515Icicle
# WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 515 of the course. With the clock there
#       is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      544 pixels above the place, free to fall. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece515Icicle, "ax", @progbits
.globl PlaceCourse3Piece515Icicle
PlaceCourse3Piece515Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7A84
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_515_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_515_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7A84:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7A94 PlaceCourse3Piece516Icicle
# WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 516 of the course. With the clock there
#       is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
#      560 pixels above the place, free to fall. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece516Icicle, "ax", @progbits
.globl PlaceCourse3Piece516Icicle
PlaceCourse3Piece516Icicle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7AB4
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_516_hanging_ice)
    addiu $a1, $a1, %lo(saucer_piece_516_hanging_ice)
    jal PlaceHangingIce
     sra $a0, $a0, 16
.L800B7AB4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7AC4 PlaceCourse3Piece519IceBoulder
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
    beq $a1, $zero, .L800B7AFC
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
.L800B7AFC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7B10 PlaceCourse3Piece532Balloon
# WHAT IT DOES: Puts a balloon worth three points on piece 532 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      1, which is worth three points. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece532Balloon, "ax", @progbits
.globl PlaceCourse3Piece532Balloon
PlaceCourse3Piece532Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7B30
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_532_balloon)
    addiu $a1, $a1, %lo(saucer_piece_532_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7B30:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7B40 PlaceCourse3Piece537IceRock
# WHAT IT DOES: Puts a small rock of ice on piece 537 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
#      kind 0 for a small one. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece537IceRock, "ax", @progbits
.globl PlaceCourse3Piece537IceRock
PlaceCourse3Piece537IceRock:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7B60
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_537_ice_rock)
    addiu $a1, $a1, %lo(saucer_piece_537_ice_rock)
    jal PlaceIceRock
     sra $a0, $a0, 16
.L800B7B60:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7B70 PlaceCourse3Piece539Nothing
# WHAT IT DOES: Nothing: piece 539 of the course has nothing on it.
# HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
#      pieces have none.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceCourse3Piece539Nothing, "ax", @progbits
.globl PlaceCourse3Piece539Nothing
PlaceCourse3Piece539Nothing:
    jr $ra
     nop

# @routine snobo2 800B7B78 PlaceCourse3Piece540IceRock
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
    beq $a1, $zero, .L800B7BB0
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
.L800B7BB0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7BC4 PlaceCourse3Piece543IceRock
# WHAT IT DOES: Puts a small rock of ice on piece 543 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
#      kind 0 for a small one. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece543IceRock, "ax", @progbits
.globl PlaceCourse3Piece543IceRock
PlaceCourse3Piece543IceRock:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7BE4
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_543_ice_rock)
    addiu $a1, $a1, %lo(saucer_piece_543_ice_rock)
    jal PlaceIceRock
     sra $a0, $a0, 16
.L800B7BE4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7BF4 PlaceCourse3Piece544IceRock
# WHAT IT DOES: Puts a big rock of ice on piece 544 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
#      kind 1 for a big one. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece544IceRock, "ax", @progbits
.globl PlaceCourse3Piece544IceRock
PlaceCourse3Piece544IceRock:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7C14
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_544_ice_rock)
    addiu $a1, $a1, %lo(saucer_piece_544_ice_rock)
    jal PlaceIceRock
     sra $a0, $a0, 16
.L800B7C14:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7C24 PlaceCourse3Piece545IceRock
# WHAT IT DOES: Puts a small rock of ice on piece 545 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
#      kind 0 for a small one. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece545IceRock, "ax", @progbits
.globl PlaceCourse3Piece545IceRock
PlaceCourse3Piece545IceRock:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7C44
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_545_ice_rock)
    addiu $a1, $a1, %lo(saucer_piece_545_ice_rock)
    jal PlaceIceRock
     sra $a0, $a0, 16
.L800B7C44:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7C54 PlaceCourse3Piece546Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 546 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece546Balloon, "ax", @progbits
.globl PlaceCourse3Piece546Balloon
PlaceCourse3Piece546Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7C74
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_546_balloon)
    addiu $a1, $a1, %lo(saucer_piece_546_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7C74:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7C84 PlaceCourse3Piece547Nothing
# WHAT IT DOES: Nothing: piece 547 of the course has nothing on it.
# HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
#      pieces have none.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceCourse3Piece547Nothing, "ax", @progbits
.globl PlaceCourse3Piece547Nothing
PlaceCourse3Piece547Nothing:
    jr $ra
     nop

# @routine snobo2 800B7C8C PlaceCourse3Piece548Nothing
# WHAT IT DOES: Nothing: piece 548 of the course has nothing on it.
# HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
#      pieces have none.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceCourse3Piece548Nothing, "ax", @progbits
.globl PlaceCourse3Piece548Nothing
PlaceCourse3Piece548Nothing:
    jr $ra
     nop

# @routine snobo2 800B7C94 PlaceCourse3Piece549IceRock
# WHAT IT DOES: Puts a big rock of ice on piece 549 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
#      kind 1 for a big one. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece549IceRock, "ax", @progbits
.globl PlaceCourse3Piece549IceRock
PlaceCourse3Piece549IceRock:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7CB4
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_549_ice_rock)
    addiu $a1, $a1, %lo(saucer_piece_549_ice_rock)
    jal PlaceIceRock
     sra $a0, $a0, 16
.L800B7CB4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7CC4 PlaceCourse3Piece550Nothing
# WHAT IT DOES: Nothing: piece 550 of the course has nothing on it.
# HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
#      pieces have none.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceCourse3Piece550Nothing, "ax", @progbits
.globl PlaceCourse3Piece550Nothing
PlaceCourse3Piece550Nothing:
    jr $ra
     nop

# @routine snobo2 800B7CCC PlaceCourse3Piece551Nothing
# WHAT IT DOES: Nothing: piece 551 of the course has nothing on it.
# HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
#      pieces have none.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceCourse3Piece551Nothing, "ax", @progbits
.globl PlaceCourse3Piece551Nothing
PlaceCourse3Piece551Nothing:
    jr $ra
     nop

# @routine snobo2 800B7CD4 PlaceCourse3Piece552IceRock
# WHAT IT DOES: Puts a small rock of ice on piece 552 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
#      kind 0 for a small one. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece552IceRock, "ax", @progbits
.globl PlaceCourse3Piece552IceRock
PlaceCourse3Piece552IceRock:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7CF4
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_552_ice_rock)
    addiu $a1, $a1, %lo(saucer_piece_552_ice_rock)
    jal PlaceIceRock
     sra $a0, $a0, 16
.L800B7CF4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7D04 PlaceCourse3Piece553IceRock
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
    beq $a1, $zero, .L800B7D3C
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
.L800B7D3C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7D50 PlaceCourse3Piece554Nothing
# WHAT IT DOES: Nothing: piece 554 of the course has nothing on it.
# HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
#      pieces have none.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceCourse3Piece554Nothing, "ax", @progbits
.globl PlaceCourse3Piece554Nothing
PlaceCourse3Piece554Nothing:
    jr $ra
     nop

# @routine snobo2 800B7D58 PlaceCourse3Piece557Nothing
# WHAT IT DOES: Nothing: piece 557 of the course has nothing on it.
# HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
#      pieces have none.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceCourse3Piece557Nothing, "ax", @progbits
.globl PlaceCourse3Piece557Nothing
PlaceCourse3Piece557Nothing:
    jr $ra
     nop

# @routine snobo2 800B7D60 PlaceCourse3Piece560IceRock
# WHAT IT DOES: Puts a small rock of ice on piece 560 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
#      kind 0 for a small one. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece560IceRock, "ax", @progbits
.globl PlaceCourse3Piece560IceRock
PlaceCourse3Piece560IceRock:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7D80
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_560_ice_rock)
    addiu $a1, $a1, %lo(saucer_piece_560_ice_rock)
    jal PlaceIceRock
     sra $a0, $a0, 16
.L800B7D80:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7D90 PlaceCourse3Piece561IceRock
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
    beq $a1, $zero, .L800B7DC8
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
.L800B7DC8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7DDC PlaceCourse3Piece563IceRocks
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
    beq $a1, $zero, .L800B7E18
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
.L800B7E18:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B7E30 PlaceCourse3Piece574Snowman
# WHAT IT DOES: Puts a snowman on piece 574 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 0 for a snowman. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece574Snowman, "ax", @progbits
.globl PlaceCourse3Piece574Snowman
PlaceCourse3Piece574Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7E50
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_574_snowman)
    addiu $a1, $a1, %lo(saucer_piece_574_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B7E50:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7E60 PlaceCourse3Piece575Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 575 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece575Balloon, "ax", @progbits
.globl PlaceCourse3Piece575Balloon
PlaceCourse3Piece575Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7E80
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_575_balloon)
    addiu $a1, $a1, %lo(saucer_piece_575_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7E80:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7E90 PlaceCourse3Piece576Snowman
# WHAT IT DOES: Puts a snowman on piece 576 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 0 for a snowman. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece576Snowman, "ax", @progbits
.globl PlaceCourse3Piece576Snowman
PlaceCourse3Piece576Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7EB0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_576_snowman)
    addiu $a1, $a1, %lo(saucer_piece_576_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B7EB0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7EC0 PlaceCourse3Piece577Snowman
# WHAT IT DOES: Puts a snowman on piece 577 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 0 for a snowman. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece577Snowman, "ax", @progbits
.globl PlaceCourse3Piece577Snowman
PlaceCourse3Piece577Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7EE0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_577_snowman)
    addiu $a1, $a1, %lo(saucer_piece_577_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B7EE0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7EF0 PlaceCourse3Piece578Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 578 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece578Balloon, "ax", @progbits
.globl PlaceCourse3Piece578Balloon
PlaceCourse3Piece578Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7F10
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_578_balloon)
    addiu $a1, $a1, %lo(saucer_piece_578_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7F10:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7F20 PlaceCourse3Piece579Snowman
# WHAT IT DOES: Puts a snowman on piece 579 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 0 for a snowman. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece579Snowman, "ax", @progbits
.globl PlaceCourse3Piece579Snowman
PlaceCourse3Piece579Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7F40
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_579_snowman)
    addiu $a1, $a1, %lo(saucer_piece_579_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B7F40:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7F50 PlaceCourse3Piece580Snowman
# WHAT IT DOES: Puts a snowman on piece 580 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 0 for a snowman. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece580Snowman, "ax", @progbits
.globl PlaceCourse3Piece580Snowman
PlaceCourse3Piece580Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7F70
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_580_snowman)
    addiu $a1, $a1, %lo(saucer_piece_580_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B7F70:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7F80 PlaceCourse3Piece581Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 581 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece581Balloon, "ax", @progbits
.globl PlaceCourse3Piece581Balloon
PlaceCourse3Piece581Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7FA0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_581_balloon)
    addiu $a1, $a1, %lo(saucer_piece_581_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7FA0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7FB0 PlaceCourse3Piece582Snowman
# WHAT IT DOES: Puts a snowman on piece 582 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 0 for a snowman. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece582Snowman, "ax", @progbits
.globl PlaceCourse3Piece582Snowman
PlaceCourse3Piece582Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7FD0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_582_snowman)
    addiu $a1, $a1, %lo(saucer_piece_582_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B7FD0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7FE0 PlaceCourse3Piece589Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 589 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece589Balloon, "ax", @progbits
.globl PlaceCourse3Piece589Balloon
PlaceCourse3Piece589Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B8000
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_589_balloon)
    addiu $a1, $a1, %lo(saucer_piece_589_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B8000:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B8010 PlaceCourse3Piece603Snowball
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
    beq $a1, $zero, .L800B8048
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
.L800B8048:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B805C PlaceCourse3Piece607Snowball
# WHAT IT DOES: Puts a small snowball with a moogle on it on piece 607 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a snowball and its
#      moogle, marked as small. The shifts of the ball are 4 for how fast it rolls to and fro and 4 for how far. That
#      routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece607Snowball, "ax", @progbits
.globl PlaceCourse3Piece607Snowball
PlaceCourse3Piece607Snowball:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B807C
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_607_snowball)
    addiu $a1, $a1, %lo(saucer_piece_607_snowball)
    jal PlaceRollingSnowball
     sra $a0, $a0, 16
.L800B807C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B808C PlaceCourse3Piece611Snowballs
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
    beq $a1, $zero, .L800B80D8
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
.L800B80D8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B80F0 PlaceCourse3Piece616Snowball
# WHAT IT DOES: Puts a big snowball with a moogle on it on piece 616 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a snowball and its
#      moogle, marked as big. The shifts of the ball are 5 for how fast it rolls to and fro and 5 for how far. That
#      routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece616Snowball, "ax", @progbits
.globl PlaceCourse3Piece616Snowball
PlaceCourse3Piece616Snowball:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B8110
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_616_snowball)
    addiu $a1, $a1, %lo(saucer_piece_616_snowball)
    jal PlaceRollingSnowball
     sra $a0, $a0, 16
.L800B8110:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B8120 PlaceCourse3Piece620Snowballs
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
    beq $a1, $zero, .L800B816C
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
.L800B816C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B8184 PlaceCourse3Piece627Snowball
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
    beq $a1, $zero, .L800B81BC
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
.L800B81BC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B81D0 PlaceCourse3Piece631Snowball
# WHAT IT DOES: Puts a big snowball with a moogle on it on piece 631 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a snowball and its
#      moogle, marked as big. The shifts of the ball are 5 for how fast it rolls to and fro and 5 for how far. That
#      routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece631Snowball, "ax", @progbits
.globl PlaceCourse3Piece631Snowball
PlaceCourse3Piece631Snowball:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B81F0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_631_snowball)
    addiu $a1, $a1, %lo(saucer_piece_631_snowball)
    jal PlaceRollingSnowball
     sra $a0, $a0, 16
.L800B81F0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B8200 PlaceCourse3Piece634Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 634 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Piece634Balloon, "ax", @progbits
.globl PlaceCourse3Piece634Balloon
PlaceCourse3Piece634Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B8220
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_634_balloon)
    addiu $a1, $a1, %lo(saucer_piece_634_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B8220:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B8230 PlaceCourse3Goal
# WHAT IT DOES: Puts the banner of the goal on piece 635, the end of the third course.
# HOW: Only when the piece is drawn for the first time: hands the place and the models 239 and 247 to the routine that
#      makes a banner. It asks nothing about the clock, so the goal is there in every race.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse3Goal, "ax", @progbits
.globl PlaceCourse3Goal
PlaceCourse3Goal:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B8250
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_635_banner)
    addiu $a1, $a1, %lo(saucer_piece_635_banner)
    jal PlaceSlopeBanner
     sra $a0, $a0, 16
.L800B8250:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
