# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800B5178 PlaceCourse2ClosedSign
# WHAT IT DOES: Puts the sign that keeps out on piece 206, where the second course begins, while that course is
#       closed.
# HOW: Only when the piece is drawn for the first time, and only while that part of the course is marked as closed,
#      which the start of a race does with fewer than 70 points on the course before: hands the place and the models
#      238 and 248 to the routine that makes a banner.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2ClosedSign, "ax", @progbits
.globl PlaceCourse2ClosedSign
PlaceCourse2ClosedSign:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B51A8
     sw $ra, 0x10($sp)
    lui $v0, %hi(D_800C828E)
    lbu $v0, %lo(D_800C828E)($v0)
    nop
    beq $v0, $zero, .L800B51A8
     sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_206_banner)
    addiu $a1, $a1, %lo(saucer_piece_206_banner)
    jal PlaceSlopeBanner
     sra $a0, $a0, 16
.L800B51A8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B51B8 PlaceCourse2Start
# WHAT IT DOES: Puts the banner at the start of the second course, a balloon and a pointed rock on piece 219, and
#       starts the race when the rider is there.
# HOW: With the clock and a best time under 1:20 a balloon that lets the rider gain speed faster is there too.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Start, "ax", @progbits
.globl PlaceCourse2Start
PlaceCourse2Start:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    beq $a1, $zero, .L800B5250
     sw $s0, 0x10($sp)
    sll $v0, $s1, 16
    sra $s0, $v0, 16
    lui $a1, %hi(saucer_piece_219_banner)
    addiu $a1, $a1, %lo(saucer_piece_219_banner)
    jal PlaceSlopeBanner
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_219_first_balloon)
    addiu $a1, $a1, %lo(saucer_piece_219_first_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_219_rock_spire)
    addiu $a1, $a1, %lo(saucer_piece_219_rock_spire)
    jal PlaceRockSpire
     addu $a0, $s0, $zero
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    beq $v0, $zero, .L800B5250
     nop
    lui $v1, %hi(D_80106B1C)
    lw $v1, %lo(D_80106B1C)($v1)
    nop
    beq $v1, $zero, .L800B5250
     lui $v0, 0x11F
    ori $v0, $v0, 0xFFFF
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L800B5250
     nop
    lui $a1, %hi(saucer_piece_219_second_balloon)
    addiu $a1, $a1, %lo(saucer_piece_219_second_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B5250:
    lui $v0, %hi(saucer_is_race_timed)
    lbu $v0, %lo(saucer_is_race_timed)($v0)
    nop
    bne $v0, $zero, .L800B528C
     nop
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s1, .L800B528C
     ori $v0, $zero, 0x2
    lui $at, %hi(saucer_course_number)
    sh $v0, %lo(saucer_course_number)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(saucer_is_race_timed)
    sb $v0, %lo(saucer_is_race_timed)($at)
.L800B528C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B52A4 PlaceCourse2Piece221RockSpire
# WHAT IT DOES: Puts a pointed rock and a balloon worth one point on piece 221 of the course. With the clock there is
#       nothing.
# HOW: Only when the piece is drawn for the first time: hands the rock's place to the routine that makes a pointed rock
#      and then the balloon's place to the routine that makes a balloon, with kind 0, which is worth one point. Those
#      routines leave everything out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece221RockSpire, "ax", @progbits
.globl PlaceCourse2Piece221RockSpire
PlaceCourse2Piece221RockSpire:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B52DC
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_221_rock_spire)
    addiu $a1, $a1, %lo(saucer_piece_221_rock_spire)
    jal PlaceRockSpire
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_221_balloon)
    addiu $a1, $a1, %lo(saucer_piece_221_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B52DC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B52F0 PlaceCourse2Piece222RockSpire
# WHAT IT DOES: Puts a pointed rock on piece 222 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a pointed rock. That
#      routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece222RockSpire, "ax", @progbits
.globl PlaceCourse2Piece222RockSpire
PlaceCourse2Piece222RockSpire:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B5310
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_222_rock_spire)
    addiu $a1, $a1, %lo(saucer_piece_222_rock_spire)
    jal PlaceRockSpire
     sra $a0, $a0, 16
.L800B5310:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B5320 PlaceCourse2Piece224RockSpire
# WHAT IT DOES: Puts a pointed rock on piece 224 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a pointed rock. That
#      routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece224RockSpire, "ax", @progbits
.globl PlaceCourse2Piece224RockSpire
PlaceCourse2Piece224RockSpire:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B5340
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_224_rock_spire)
    addiu $a1, $a1, %lo(saucer_piece_224_rock_spire)
    jal PlaceRockSpire
     sra $a0, $a0, 16
.L800B5340:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B5350 PlaceCourse2Piece225RockSpire
# WHAT IT DOES: Puts a pointed rock on piece 225 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a pointed rock. That
#      routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece225RockSpire, "ax", @progbits
.globl PlaceCourse2Piece225RockSpire
PlaceCourse2Piece225RockSpire:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B5370
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_225_rock_spire)
    addiu $a1, $a1, %lo(saucer_piece_225_rock_spire)
    jal PlaceRockSpire
     sra $a0, $a0, 16
.L800B5370:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B5380 PlaceCourse2Piece226RockSpire
# WHAT IT DOES: Puts a pointed rock and a balloon worth one point on piece 226 of the course. With the clock there is
#       nothing.
# HOW: Only when the piece is drawn for the first time: hands the rock's place to the routine that makes a pointed rock
#      and then the balloon's place to the routine that makes a balloon, with kind 0, which is worth one point. Those
#      routines leave everything out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece226RockSpire, "ax", @progbits
.globl PlaceCourse2Piece226RockSpire
PlaceCourse2Piece226RockSpire:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B53B8
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_226_rock_spire)
    addiu $a1, $a1, %lo(saucer_piece_226_rock_spire)
    jal PlaceRockSpire
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_226_balloon)
    addiu $a1, $a1, %lo(saucer_piece_226_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B53B8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B53CC PlaceCourse2Piece227RockSpire
# WHAT IT DOES: Puts a pointed rock on piece 227 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a pointed rock. That
#      routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece227RockSpire, "ax", @progbits
.globl PlaceCourse2Piece227RockSpire
PlaceCourse2Piece227RockSpire:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B53EC
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_227_rock_spire)
    addiu $a1, $a1, %lo(saucer_piece_227_rock_spire)
    jal PlaceRockSpire
     sra $a0, $a0, 16
.L800B53EC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B53FC PlaceCourse2Piece228RockSpire
# WHAT IT DOES: Puts a pointed rock on piece 228 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a pointed rock. That
#      routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece228RockSpire, "ax", @progbits
.globl PlaceCourse2Piece228RockSpire
PlaceCourse2Piece228RockSpire:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B541C
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_228_rock_spire)
    addiu $a1, $a1, %lo(saucer_piece_228_rock_spire)
    jal PlaceRockSpire
     sra $a0, $a0, 16
.L800B541C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B542C PlaceCourse2Piece229RockSpires
# WHAT IT DOES: Puts two pointed rocks on piece 229 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      pointed rock. That routine leaves both out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece229RockSpires, "ax", @progbits
.globl PlaceCourse2Piece229RockSpires
PlaceCourse2Piece229RockSpires:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B5468
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_229_rock_spires)
    addiu $s1, $s1, %lo(saucer_piece_229_rock_spires)
    jal PlaceRockSpire
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceRockSpire
     addiu $a1, $s1, 0x8
.L800B5468:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B5480 PlaceCourse2Piece233Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 233 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece233Balloon, "ax", @progbits
.globl PlaceCourse2Piece233Balloon
PlaceCourse2Piece233Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B54A0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_233_balloon)
    addiu $a1, $a1, %lo(saucer_piece_233_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B54A0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B54B0 PlaceCourse2Piece237Cactus
# WHAT IT DOES: Puts a cactus on piece 237 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
#      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
#      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece237Cactus, "ax", @progbits
.globl PlaceCourse2Piece237Cactus
PlaceCourse2Piece237Cactus:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B54D8
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_237_cactus)
    addiu $a1, $a1, %lo(saucer_piece_237_cactus)
    jal PlaceSlopeCactus
     sra $a0, $a0, 16
.L800B54D8:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s0, .L800B5530
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B5530
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B5530
     nop
    jal CheckSlopeCeiling
     nop
.L800B5530:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B5544 PlaceCourse2Piece238Cactus
# WHAT IT DOES: Puts a cactus on piece 238 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
#      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
#      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece238Cactus, "ax", @progbits
.globl PlaceCourse2Piece238Cactus
PlaceCourse2Piece238Cactus:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B556C
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_238_cactus)
    addiu $a1, $a1, %lo(saucer_piece_238_cactus)
    jal PlaceSlopeCactus
     sra $a0, $a0, 16
.L800B556C:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s0, .L800B55C4
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B55C4
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B55C4
     nop
    jal CheckSlopeCeiling
     nop
.L800B55C4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B55D8 PlaceCourse2Piece239Cactus
# WHAT IT DOES: Puts a cactus on piece 239 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
#      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
#      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece239Cactus, "ax", @progbits
.globl PlaceCourse2Piece239Cactus
PlaceCourse2Piece239Cactus:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B5600
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_239_cactus)
    addiu $a1, $a1, %lo(saucer_piece_239_cactus)
    jal PlaceSlopeCactus
     sra $a0, $a0, 16
.L800B5600:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s0, .L800B5658
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B5658
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B5658
     nop
    jal CheckSlopeCeiling
     nop
.L800B5658:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B566C PlaceCourse2Piece240Cactus
# WHAT IT DOES: Puts a cactus on piece 240 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
#      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
#      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece240Cactus, "ax", @progbits
.globl PlaceCourse2Piece240Cactus
PlaceCourse2Piece240Cactus:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B5694
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_240_cactus)
    addiu $a1, $a1, %lo(saucer_piece_240_cactus)
    jal PlaceSlopeCactus
     sra $a0, $a0, 16
.L800B5694:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s0, .L800B56EC
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B56EC
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B56EC
     nop
    jal CheckSlopeCeiling
     nop
.L800B56EC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B5700 PlaceCourse2Piece241Cactus
# WHAT IT DOES: Puts a cactus on piece 241 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
#      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
#      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece241Cactus, "ax", @progbits
.globl PlaceCourse2Piece241Cactus
PlaceCourse2Piece241Cactus:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B5728
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_241_cactus)
    addiu $a1, $a1, %lo(saucer_piece_241_cactus)
    jal PlaceSlopeCactus
     sra $a0, $a0, 16
.L800B5728:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s0, .L800B5780
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B5780
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B5780
     nop
    jal CheckSlopeCeiling
     nop
.L800B5780:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B5794 PlaceCourse2Piece242Cactus
# WHAT IT DOES: Puts a cactus and a balloon worth one point on piece 242 of the course. With the clock there is
#       nothing. The rider can hit the ceiling there.
# HOW: Only when the piece is drawn for the first time: hands the cactus's place to the routine that makes a cactus and
#      then the balloon's place to the routine that makes a balloon, with kind 0, which is worth one point. Those
#      routines leave everything out against the clock. The ceiling is looked at in every call: with the rider on this
#      piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece242Cactus, "ax", @progbits
.globl PlaceCourse2Piece242Cactus
PlaceCourse2Piece242Cactus:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    beq $a1, $zero, .L800B57D4
     sw $s0, 0x10($sp)
    sll $s0, $s1, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_242_cactus)
    addiu $a1, $a1, %lo(saucer_piece_242_cactus)
    jal PlaceSlopeCactus
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_242_balloon)
    addiu $a1, $a1, %lo(saucer_piece_242_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B57D4:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s1, .L800B582C
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B582C
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B582C
     nop
    jal CheckSlopeCeiling
     nop
.L800B582C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B5844 PlaceCourse2Piece243Cactus
# WHAT IT DOES: Puts a cactus on piece 243 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
#      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
#      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece243Cactus, "ax", @progbits
.globl PlaceCourse2Piece243Cactus
PlaceCourse2Piece243Cactus:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B586C
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_243_cactus)
    addiu $a1, $a1, %lo(saucer_piece_243_cactus)
    jal PlaceSlopeCactus
     sra $a0, $a0, 16
.L800B586C:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s0, .L800B58C4
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B58C4
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B58C4
     nop
    jal CheckSlopeCeiling
     nop
.L800B58C4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B58D8 PlaceCourse2Piece244Cactus
# WHAT IT DOES: Puts a cactus on piece 244 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
#      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
#      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece244Cactus, "ax", @progbits
.globl PlaceCourse2Piece244Cactus
PlaceCourse2Piece244Cactus:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B5900
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_244_cactus)
    addiu $a1, $a1, %lo(saucer_piece_244_cactus)
    jal PlaceSlopeCactus
     sra $a0, $a0, 16
.L800B5900:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s0, .L800B5958
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B5958
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B5958
     nop
    jal CheckSlopeCeiling
     nop
.L800B5958:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B596C PlaceCourse2Piece245Cactus
# WHAT IT DOES: Puts a cactus on piece 245 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
#      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
#      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece245Cactus, "ax", @progbits
.globl PlaceCourse2Piece245Cactus
PlaceCourse2Piece245Cactus:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B5994
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_245_cactus)
    addiu $a1, $a1, %lo(saucer_piece_245_cactus)
    jal PlaceSlopeCactus
     sra $a0, $a0, 16
.L800B5994:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s0, .L800B59EC
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B59EC
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B59EC
     nop
    jal CheckSlopeCeiling
     nop
.L800B59EC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B5A00 PlaceCourse2Piece248Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 248 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece248Balloon, "ax", @progbits
.globl PlaceCourse2Piece248Balloon
PlaceCourse2Piece248Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B5A20
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_248_balloon)
    addiu $a1, $a1, %lo(saucer_piece_248_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B5A20:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B5A30 PlaceCourse2Piece252Cactus
# WHAT IT DOES: Puts a cactus on piece 252 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
#      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
#      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece252Cactus, "ax", @progbits
.globl PlaceCourse2Piece252Cactus
PlaceCourse2Piece252Cactus:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B5A58
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_252_cactus)
    addiu $a1, $a1, %lo(saucer_piece_252_cactus)
    jal PlaceSlopeCactus
     sra $a0, $a0, 16
.L800B5A58:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s0, .L800B5AB0
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B5AB0
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B5AB0
     nop
    jal CheckSlopeCeiling
     nop
.L800B5AB0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B5AC4 PlaceCourse2Piece253Cacti
# WHAT IT DOES: Puts two cacti on piece 253 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      cactus. That routine leaves both out against the clock. The ceiling is looked at in every call: with the rider
#      on this piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece253Cacti, "ax", @progbits
.globl PlaceCourse2Piece253Cacti
PlaceCourse2Piece253Cacti:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B5B08
     sw $s0, 0x10($sp)
    sll $s0, $s2, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_253_cacti)
    addiu $s1, $s1, %lo(saucer_piece_253_cacti)
    jal PlaceSlopeCactus
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeCactus
     addiu $a1, $s1, 0x8
.L800B5B08:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s2, .L800B5B60
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B5B60
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B5B60
     nop
    jal CheckSlopeCeiling
     nop
.L800B5B60:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B5B7C PlaceCourse2Piece254Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 254 of the course. With the clock there is nothing. The rider
#       can hit the ceiling there.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock. The ceiling is looked at in every
#      call: with the rider on this piece more than 576 pixels above the ground, and not in step 11 already, he is
#      thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece254Balloon, "ax", @progbits
.globl PlaceCourse2Piece254Balloon
PlaceCourse2Piece254Balloon:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B5BA4
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_254_balloon)
    addiu $a1, $a1, %lo(saucer_piece_254_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B5BA4:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s0, .L800B5BFC
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B5BFC
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B5BFC
     nop
    jal CheckSlopeCeiling
     nop
.L800B5BFC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B5C10 PlaceCourse2Piece255Cacti
# WHAT IT DOES: Puts two cacti on piece 255 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      cactus. That routine leaves both out against the clock. The ceiling is looked at in every call: with the rider
#      on this piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece255Cacti, "ax", @progbits
.globl PlaceCourse2Piece255Cacti
PlaceCourse2Piece255Cacti:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B5C54
     sw $s0, 0x10($sp)
    sll $s0, $s2, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_255_cacti)
    addiu $s1, $s1, %lo(saucer_piece_255_cacti)
    jal PlaceSlopeCactus
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeCactus
     addiu $a1, $s1, 0x8
.L800B5C54:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s2, .L800B5CAC
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B5CAC
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B5CAC
     nop
    jal CheckSlopeCeiling
     nop
.L800B5CAC:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B5CC8 PlaceCourse2Piece256Cactus
# WHAT IT DOES: Puts a cactus on piece 256 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
#      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
#      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece256Cactus, "ax", @progbits
.globl PlaceCourse2Piece256Cactus
PlaceCourse2Piece256Cactus:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B5CF0
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_256_cactus)
    addiu $a1, $a1, %lo(saucer_piece_256_cactus)
    jal PlaceSlopeCactus
     sra $a0, $a0, 16
.L800B5CF0:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s0, .L800B5D48
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B5D48
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B5D48
     nop
    jal CheckSlopeCeiling
     nop
.L800B5D48:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B5D5C PlaceCourse2Piece257Cacti
# WHAT IT DOES: Puts two cacti on piece 257 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      cactus. That routine leaves both out against the clock. The ceiling is looked at in every call: with the rider
#      on this piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece257Cacti, "ax", @progbits
.globl PlaceCourse2Piece257Cacti
PlaceCourse2Piece257Cacti:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B5DA0
     sw $s0, 0x10($sp)
    sll $s0, $s2, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_257_cacti)
    addiu $s1, $s1, %lo(saucer_piece_257_cacti)
    jal PlaceSlopeCactus
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeCactus
     addiu $a1, $s1, 0x8
.L800B5DA0:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s2, .L800B5DF8
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B5DF8
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B5DF8
     nop
    jal CheckSlopeCeiling
     nop
.L800B5DF8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B5E14 PlaceCourse2Piece258Cacti
# WHAT IT DOES: Puts two cacti on piece 258 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      cactus. That routine leaves both out against the clock. The ceiling is looked at in every call: with the rider
#      on this piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece258Cacti, "ax", @progbits
.globl PlaceCourse2Piece258Cacti
PlaceCourse2Piece258Cacti:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B5E58
     sw $s0, 0x10($sp)
    sll $s0, $s2, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_258_cacti)
    addiu $s1, $s1, %lo(saucer_piece_258_cacti)
    jal PlaceSlopeCactus
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeCactus
     addiu $a1, $s1, 0x8
.L800B5E58:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s2, .L800B5EB0
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B5EB0
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B5EB0
     nop
    jal CheckSlopeCeiling
     nop
.L800B5EB0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B5ECC PlaceCourse2Piece259Cactus
# WHAT IT DOES: Puts a cactus on piece 259 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
#      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
#      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece259Cactus, "ax", @progbits
.globl PlaceCourse2Piece259Cactus
PlaceCourse2Piece259Cactus:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B5EF4
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_259_cactus)
    addiu $a1, $a1, %lo(saucer_piece_259_cactus)
    jal PlaceSlopeCactus
     sra $a0, $a0, 16
.L800B5EF4:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s0, .L800B5F4C
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B5F4C
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B5F4C
     nop
    jal CheckSlopeCeiling
     nop
.L800B5F4C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B5F60 PlaceCourse2Piece260Cacti
# WHAT IT DOES: Puts two cacti and a balloon worth one point on piece 260 of the course. With the clock there is
#       nothing. The rider can hit the ceiling there.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      cactus and then the balloon's place to the routine that makes a balloon, with kind 0, which is worth one point.
#      Those routines leave everything out against the clock. The ceiling is looked at in every call: with the rider on
#      this piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece260Cacti, "ax", @progbits
.globl PlaceCourse2Piece260Cacti
PlaceCourse2Piece260Cacti:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B5FB4
     sw $s0, 0x10($sp)
    sll $s0, $s2, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_260_cacti)
    addiu $s1, $s1, %lo(saucer_piece_260_cacti)
    jal PlaceSlopeCactus
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeCactus
     addiu $a1, $s1, 0x8
    lui $a1, %hi(saucer_piece_260_balloon)
    addiu $a1, $a1, %lo(saucer_piece_260_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B5FB4:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s2, .L800B600C
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B600C
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B600C
     nop
    jal CheckSlopeCeiling
     nop
.L800B600C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B6028 PlaceCourse2Piece261Cactus
# WHAT IT DOES: Puts a cactus on piece 261 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
#      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
#      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece261Cactus, "ax", @progbits
.globl PlaceCourse2Piece261Cactus
PlaceCourse2Piece261Cactus:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B6050
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_261_cactus)
    addiu $a1, $a1, %lo(saucer_piece_261_cactus)
    jal PlaceSlopeCactus
     sra $a0, $a0, 16
.L800B6050:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s0, .L800B60A8
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B60A8
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B60A8
     nop
    jal CheckSlopeCeiling
     nop
.L800B60A8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B60BC PlaceCourse2Piece262Cactus
# WHAT IT DOES: Puts a cactus on piece 262 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
#      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
#      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece262Cactus, "ax", @progbits
.globl PlaceCourse2Piece262Cactus
PlaceCourse2Piece262Cactus:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B60E4
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_262_cactus)
    addiu $a1, $a1, %lo(saucer_piece_262_cactus)
    jal PlaceSlopeCactus
     sra $a0, $a0, 16
.L800B60E4:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s0, .L800B613C
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B613C
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B613C
     nop
    jal CheckSlopeCeiling
     nop
.L800B613C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6150 PlaceCourse2Piece265Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 265 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece265Balloon, "ax", @progbits
.globl PlaceCourse2Piece265Balloon
PlaceCourse2Piece265Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6170
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_265_balloon)
    addiu $a1, $a1, %lo(saucer_piece_265_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B6170:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6180 PlaceCourse2Piece269Cacti
# WHAT IT DOES: Puts three cacti on piece 269 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands the three places of a table to the routine that makes a
#      cactus. That routine leaves them out against the clock. The ceiling is looked at in every call: with the rider
#      on this piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece269Cacti, "ax", @progbits
.globl PlaceCourse2Piece269Cacti
PlaceCourse2Piece269Cacti:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B61D0
     sw $s0, 0x10($sp)
    sll $s0, $s2, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_269_cacti)
    addiu $s1, $s1, %lo(saucer_piece_269_cacti)
    jal PlaceSlopeCactus
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeCactus
     addiu $a1, $s1, 0x8
    addu $a0, $s0, $zero
    jal PlaceSlopeCactus
     addiu $a1, $s1, 0x10
.L800B61D0:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s2, .L800B6228
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B6228
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B6228
     nop
    jal CheckSlopeCeiling
     nop
.L800B6228:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B6244 CheckCourse2Piece270Ceiling
# WHAT IT DOES: Lets the rider hit the ceiling on piece 270 of the course. Nothing stands there.
# HOW: It has nothing to do for the first time. In every call, when the rider is on this piece, it compares his height
#      above the ground with 576 pixels; in step 11, the one after such a hit, he is not looked at.
# Entry: the piece's number, whether it is drawn for the first time. Exit: his step after a hit.
.section .text.CheckCourse2Piece270Ceiling, "ax", @progbits
.globl CheckCourse2Piece270Ceiling
CheckCourse2Piece270Ceiling:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $a0, .L800B629C
     sw $ra, 0x10($sp)
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    ori $v0, $zero, 0xB
    beq $v1, $v0, .L800B629C
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B629C
     nop
    jal CheckSlopeCeiling
     nop
.L800B629C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B62AC PlaceCourse2Piece271Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 271 of the course. With the clock there is nothing. The rider
#       can hit the ceiling there.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock. The ceiling is looked at in every
#      call: with the rider on this piece more than 576 pixels above the ground, and not in step 11 already, he is
#      thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece271Balloon, "ax", @progbits
.globl PlaceCourse2Piece271Balloon
PlaceCourse2Piece271Balloon:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B62D4
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_271_balloon)
    addiu $a1, $a1, %lo(saucer_piece_271_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B62D4:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s0, .L800B632C
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B632C
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B632C
     nop
    jal CheckSlopeCeiling
     nop
.L800B632C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6340 PlaceCourse2Piece272Cacti
# WHAT IT DOES: Puts three cacti on piece 272 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands the three places of a table to the routine that makes a
#      cactus. That routine leaves them out against the clock. The ceiling is looked at in every call: with the rider
#      on this piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece272Cacti, "ax", @progbits
.globl PlaceCourse2Piece272Cacti
PlaceCourse2Piece272Cacti:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B6390
     sw $s0, 0x10($sp)
    sll $s0, $s2, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_272_cacti)
    addiu $s1, $s1, %lo(saucer_piece_272_cacti)
    jal PlaceSlopeCactus
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeCactus
     addiu $a1, $s1, 0x8
    addu $a0, $s0, $zero
    jal PlaceSlopeCactus
     addiu $a1, $s1, 0x10
.L800B6390:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s2, .L800B63E8
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B63E8
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B63E8
     nop
    jal CheckSlopeCeiling
     nop
.L800B63E8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B6404 CheckCourse2Piece273Ceiling
# WHAT IT DOES: Lets the rider hit the ceiling on piece 273 of the course. Nothing stands there.
# HOW: It has nothing to do for the first time. In every call, when the rider is on this piece, it compares his height
#      above the ground with 576 pixels; in step 11, the one after such a hit, he is not looked at.
# Entry: the piece's number, whether it is drawn for the first time. Exit: his step after a hit.
.section .text.CheckCourse2Piece273Ceiling, "ax", @progbits
.globl CheckCourse2Piece273Ceiling
CheckCourse2Piece273Ceiling:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $a0, .L800B645C
     sw $ra, 0x10($sp)
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    ori $v0, $zero, 0xB
    beq $v1, $v0, .L800B645C
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B645C
     nop
    jal CheckSlopeCeiling
     nop
.L800B645C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B646C PlaceCourse2Piece274Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 274 of the course. With the clock there is nothing. The rider
#       can hit the ceiling there.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock. The ceiling is looked at in every
#      call: with the rider on this piece more than 576 pixels above the ground, and not in step 11 already, he is
#      thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece274Balloon, "ax", @progbits
.globl PlaceCourse2Piece274Balloon
PlaceCourse2Piece274Balloon:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B6494
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    lui $a1, %hi(saucer_piece_274_balloon)
    addiu $a1, $a1, %lo(saucer_piece_274_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B6494:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s0, .L800B64EC
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B64EC
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B64EC
     nop
    jal CheckSlopeCeiling
     nop
.L800B64EC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6500 PlaceCourse2Piece275Cacti
# WHAT IT DOES: Puts three cacti on piece 275 of the course. With the clock there is nothing. The rider can hit the
#       ceiling there.
# HOW: Only when the piece is drawn for the first time: hands the three places of a table to the routine that makes a
#      cactus. That routine leaves them out against the clock. The ceiling is looked at in every call: with the rider
#      on this piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece275Cacti, "ax", @progbits
.globl PlaceCourse2Piece275Cacti
PlaceCourse2Piece275Cacti:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B6550
     sw $s0, 0x10($sp)
    sll $s0, $s2, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_275_cacti)
    addiu $s1, $s1, %lo(saucer_piece_275_cacti)
    jal PlaceSlopeCactus
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeCactus
     addiu $a1, $s1, 0x8
    addu $a0, $s0, $zero
    jal PlaceSlopeCactus
     addiu $a1, $s1, 0x10
.L800B6550:
    lui $v0, %hi(saucer_piece_in_course)
    lh $v0, %lo(saucer_piece_in_course)($v0)
    nop
    bne $v0, $s2, .L800B65A8
     ori $v0, $zero, 0xB
    lui $v1, %hi(D_800DDE70)
    lbu $v1, %lo(D_800DDE70)($v1)
    nop
    beq $v1, $v0, .L800B65A8
     nop
    lui $v0, %hi(D_800DDE7C)
    lw $v0, %lo(D_800DDE7C)($v0)
    lui $v1, %hi(D_800DDE8C)
    lw $v1, %lo(D_800DDE8C)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x241
    bne $v0, $zero, .L800B65A8
     nop
    jal CheckSlopeCeiling
     nop
.L800B65A8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B65C4 PlaceCourse2Piece281Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 281 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece281Balloon, "ax", @progbits
.globl PlaceCourse2Piece281Balloon
PlaceCourse2Piece281Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B65E4
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_281_balloon)
    addiu $a1, $a1, %lo(saucer_piece_281_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B65E4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B65F4 PlaceCourse2Piece286Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 286 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece286Balloon, "ax", @progbits
.globl PlaceCourse2Piece286Balloon
PlaceCourse2Piece286Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6614
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_286_balloon)
    addiu $a1, $a1, %lo(saucer_piece_286_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B6614:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6624 PlaceCourse2Piece295Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 295 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece295Balloon, "ax", @progbits
.globl PlaceCourse2Piece295Balloon
PlaceCourse2Piece295Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6644
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_295_balloon)
    addiu $a1, $a1, %lo(saucer_piece_295_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B6644:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6654 PlaceCourse2Piece301CirclingCubes
# WHAT IT DOES: Puts a balloon worth three points and two cubes that circle on piece 301 of the course. With the clock
#       there is nothing.
# HOW: Only when the piece is drawn for the first time: makes the balloon, with kind 1, which is worth three points,
#      and then two cubes round the same spot. They begin at angles 0 and 2048, on opposite sides of the circle. Their
#      routines leave all three out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece301CirclingCubes, "ax", @progbits
.globl PlaceCourse2Piece301CirclingCubes
PlaceCourse2Piece301CirclingCubes:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B66A0
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_301_balloon)
    addiu $a1, $a1, %lo(saucer_piece_301_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_301_circling_cubes)
    addiu $s1, $s1, %lo(saucer_piece_301_circling_cubes)
    jal PlaceCirclingCube
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceCirclingCube
     addiu $a1, $s1, 0xA
.L800B66A0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B66B8 PlaceCourse2Piece302FloatingCubes
# WHAT IT DOES: Puts two cubes that float up and down on piece 302 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      cube that floats up and down. Both float 64 pixels up, turn in opposite ways, and one goes up while the other
#      goes down. That routine leaves both out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece302FloatingCubes, "ax", @progbits
.globl PlaceCourse2Piece302FloatingCubes
PlaceCourse2Piece302FloatingCubes:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B66F4
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_302_floating_cubes)
    addiu $s1, $s1, %lo(saucer_piece_302_floating_cubes)
    jal PlaceFloatingCube
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceFloatingCube
     addiu $a1, $s1, 0xE
.L800B66F4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B670C PlaceCourse2Piece303FloatingCubes
# WHAT IT DOES: Puts two cubes that float up and down on piece 303 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      cube that floats up and down. Both float 64 pixels up, turn in opposite ways, and one goes up while the other
#      goes down. That routine leaves both out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece303FloatingCubes, "ax", @progbits
.globl PlaceCourse2Piece303FloatingCubes
PlaceCourse2Piece303FloatingCubes:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B6748
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_303_floating_cubes)
    addiu $s1, $s1, %lo(saucer_piece_303_floating_cubes)
    jal PlaceFloatingCube
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceFloatingCube
     addiu $a1, $s1, 0xE
.L800B6748:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B6760 PlaceCourse2Piece304FloatingCubes
# WHAT IT DOES: Puts two cubes that float up and down on piece 304 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      cube that floats up and down. Both float 64 pixels up, turn in opposite ways, and one goes up while the other
#      goes down. That routine leaves both out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece304FloatingCubes, "ax", @progbits
.globl PlaceCourse2Piece304FloatingCubes
PlaceCourse2Piece304FloatingCubes:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B679C
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_304_floating_cubes)
    addiu $s1, $s1, %lo(saucer_piece_304_floating_cubes)
    jal PlaceFloatingCube
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceFloatingCube
     addiu $a1, $s1, 0xE
.L800B679C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B67B4 PlaceCourse2Piece305FloatingCubes
# WHAT IT DOES: Puts two cubes that float up and down on piece 305 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      cube that floats up and down. Both float 64 pixels up, turn in opposite ways, and one goes up while the other
#      goes down. That routine leaves both out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece305FloatingCubes, "ax", @progbits
.globl PlaceCourse2Piece305FloatingCubes
PlaceCourse2Piece305FloatingCubes:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B67F0
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_305_floating_cubes)
    addiu $s1, $s1, %lo(saucer_piece_305_floating_cubes)
    jal PlaceFloatingCube
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceFloatingCube
     addiu $a1, $s1, 0xE
.L800B67F0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B6808 PlaceCourse2Piece306FloatingCube
# WHAT IT DOES: Puts a cube that floats up and down on piece 306 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cube that floats up
#      and down. It floats 64 pixels up. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece306FloatingCube, "ax", @progbits
.globl PlaceCourse2Piece306FloatingCube
PlaceCourse2Piece306FloatingCube:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6828
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_306_floating_cube)
    addiu $a1, $a1, %lo(saucer_piece_306_floating_cube)
    jal PlaceFloatingCube
     sra $a0, $a0, 16
.L800B6828:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6838 PlaceCourse2Piece307FloatingCubes
# WHAT IT DOES: Puts two cubes that float up and down on piece 307 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      cube that floats up and down. Both float 64 pixels up, turn in opposite ways, and one goes up while the other
#      goes down. That routine leaves both out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece307FloatingCubes, "ax", @progbits
.globl PlaceCourse2Piece307FloatingCubes
PlaceCourse2Piece307FloatingCubes:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B6874
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_307_floating_cubes)
    addiu $s1, $s1, %lo(saucer_piece_307_floating_cubes)
    jal PlaceFloatingCube
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceFloatingCube
     addiu $a1, $s1, 0xE
.L800B6874:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B688C PlaceCourse2Piece309SignMoogle
# WHAT IT DOES: Puts a hopping moogle with an arrow to the right, a balloon worth one point and two chocobos of snow
#       on piece 309 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the moogle's place to the routine that makes a moogle
#      with an arrow, with kind 1 for an arrow to the right; then the balloon's place to the routine that makes a
#      balloon, with kind 0, which is worth one point; and last the two places of a table to the routine that makes a
#      figure of snow, with kind 2 for a chocobo. Those routines leave everything out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece309SignMoogle, "ax", @progbits
.globl PlaceCourse2Piece309SignMoogle
PlaceCourse2Piece309SignMoogle:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B68E8
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_309_sign_moogle)
    addiu $a1, $a1, %lo(saucer_piece_309_sign_moogle)
    jal PlaceSignMoogle
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_309_balloon)
    addiu $a1, $a1, %lo(saucer_piece_309_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_309_snowmen)
    addiu $s1, $s1, %lo(saucer_piece_309_snowmen)
    jal PlaceSlopeSnowman
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeSnowman
     addiu $a1, $s1, 0xA
.L800B68E8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B6900 PlaceCourse2Piece314BigSnowman
# WHAT IT DOES: Puts a big chocobo of snow on piece 314 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a big figure of snow,
#      with kind 2 for a chocobo. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece314BigSnowman, "ax", @progbits
.globl PlaceCourse2Piece314BigSnowman
PlaceCourse2Piece314BigSnowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6920
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_314_big_snowman)
    addiu $a1, $a1, %lo(saucer_piece_314_big_snowman)
    jal PlaceSlopeBigSnowman
     sra $a0, $a0, 16
.L800B6920:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6930 PlaceCourse2Piece317Snowman
# WHAT IT DOES: Puts a chocobo of snow on piece 317 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 2 for a chocobo. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece317Snowman, "ax", @progbits
.globl PlaceCourse2Piece317Snowman
PlaceCourse2Piece317Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6950
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_317_snowman)
    addiu $a1, $a1, %lo(saucer_piece_317_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B6950:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6960 PlaceCourse2Piece318Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 318 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece318Balloon, "ax", @progbits
.globl PlaceCourse2Piece318Balloon
PlaceCourse2Piece318Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6980
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_318_balloon)
    addiu $a1, $a1, %lo(saucer_piece_318_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B6980:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6990 PlaceCourse2Piece319Snowman
# WHAT IT DOES: Puts a chocobo of snow on piece 319 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 2 for a chocobo. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece319Snowman, "ax", @progbits
.globl PlaceCourse2Piece319Snowman
PlaceCourse2Piece319Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B69B0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_319_snowman)
    addiu $a1, $a1, %lo(saucer_piece_319_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B69B0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B69C0 PlaceCourse2Piece323Snowman
# WHAT IT DOES: Puts a balloon worth one point and a chocobo of snow on piece 323 of the course. With the clock there
#       is nothing.
# HOW: Only when the piece is drawn for the first time: hands the balloon's place to the routine that makes a balloon,
#      with kind 0, which is worth one point; then the figure's place to the routine that makes a figure of snow, with
#      kind 2 for a chocobo. Those routines leave everything out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece323Snowman, "ax", @progbits
.globl PlaceCourse2Piece323Snowman
PlaceCourse2Piece323Snowman:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B69F8
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_323_balloon)
    addiu $a1, $a1, %lo(saucer_piece_323_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_323_snowman)
    addiu $a1, $a1, %lo(saucer_piece_323_snowman)
    jal PlaceSlopeSnowman
     addu $a0, $s0, $zero
.L800B69F8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6A0C PlaceCourse2Piece326Snowman
# WHAT IT DOES: Puts a chocobo of snow on piece 326 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 2 for a chocobo. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece326Snowman, "ax", @progbits
.globl PlaceCourse2Piece326Snowman
PlaceCourse2Piece326Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6A2C
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_326_snowman)
    addiu $a1, $a1, %lo(saucer_piece_326_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B6A2C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6A3C PlaceCourse2Piece328Snowmen
# WHAT IT DOES: Puts a balloon worth one point and two chocobos of snow on piece 328 of the course. With the clock
#       there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the balloon's place to the routine that makes a balloon,
#      with kind 0, which is worth one point; then the two places of a table to the routine that makes a figure of
#      snow, with kind 2 for a chocobo. Those routines leave everything out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece328Snowmen, "ax", @progbits
.globl PlaceCourse2Piece328Snowmen
PlaceCourse2Piece328Snowmen:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B6A88
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_328_balloon)
    addiu $a1, $a1, %lo(saucer_piece_328_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_328_snowmen)
    addiu $s1, $s1, %lo(saucer_piece_328_snowmen)
    jal PlaceSlopeSnowman
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeSnowman
     addiu $a1, $s1, 0xA
.L800B6A88:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B6AA0 PlaceCourse2Piece332Tree
# WHAT IT DOES: Puts a tree on piece 332 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
#      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece332Tree, "ax", @progbits
.globl PlaceCourse2Piece332Tree
PlaceCourse2Piece332Tree:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6AC0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_332_tree)
    addiu $a1, $a1, %lo(saucer_piece_332_tree)
    jal PlaceCourse2Tree
     sra $a0, $a0, 16
.L800B6AC0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6AD0 PlaceCourse2Piece333Tree
# WHAT IT DOES: Puts a tree on piece 333 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
#      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece333Tree, "ax", @progbits
.globl PlaceCourse2Piece333Tree
PlaceCourse2Piece333Tree:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6AF0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_333_tree)
    addiu $a1, $a1, %lo(saucer_piece_333_tree)
    jal PlaceCourse2Tree
     sra $a0, $a0, 16
.L800B6AF0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6B00 PlaceCourse2Piece334Tree
# WHAT IT DOES: Puts a tree on piece 334 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
#      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece334Tree, "ax", @progbits
.globl PlaceCourse2Piece334Tree
PlaceCourse2Piece334Tree:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6B20
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_334_tree)
    addiu $a1, $a1, %lo(saucer_piece_334_tree)
    jal PlaceCourse2Tree
     sra $a0, $a0, 16
.L800B6B20:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6B30 PlaceCourse2Piece335Tree
# WHAT IT DOES: Puts a tree on piece 335 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
#      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece335Tree, "ax", @progbits
.globl PlaceCourse2Piece335Tree
PlaceCourse2Piece335Tree:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6B50
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_335_tree)
    addiu $a1, $a1, %lo(saucer_piece_335_tree)
    jal PlaceCourse2Tree
     sra $a0, $a0, 16
.L800B6B50:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6B60 PlaceCourse2Piece336Tree
# WHAT IT DOES: Puts a tree on piece 336 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
#      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece336Tree, "ax", @progbits
.globl PlaceCourse2Piece336Tree
PlaceCourse2Piece336Tree:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6B80
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_336_tree)
    addiu $a1, $a1, %lo(saucer_piece_336_tree)
    jal PlaceCourse2Tree
     sra $a0, $a0, 16
.L800B6B80:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6B90 PlaceCourse2Piece337Tree
# WHAT IT DOES: Puts a tree on piece 337 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
#      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece337Tree, "ax", @progbits
.globl PlaceCourse2Piece337Tree
PlaceCourse2Piece337Tree:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6BB0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_337_tree)
    addiu $a1, $a1, %lo(saucer_piece_337_tree)
    jal PlaceCourse2Tree
     sra $a0, $a0, 16
.L800B6BB0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6BC0 PlaceCourse2Piece338Tree
# WHAT IT DOES: Puts a tree on piece 338 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
#      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece338Tree, "ax", @progbits
.globl PlaceCourse2Piece338Tree
PlaceCourse2Piece338Tree:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6BE0
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_338_tree)
    addiu $a1, $a1, %lo(saucer_piece_338_tree)
    jal PlaceCourse2Tree
     sra $a0, $a0, 16
.L800B6BE0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6BF0 PlaceCourse2Piece339Trees
# WHAT IT DOES: Puts two trees on piece 339 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      tree of the second course, with kind 1, the second of its two models. That routine leaves both out against the
#      clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece339Trees, "ax", @progbits
.globl PlaceCourse2Piece339Trees
PlaceCourse2Piece339Trees:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B6C2C
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_339_trees)
    addiu $s1, $s1, %lo(saucer_piece_339_trees)
    jal PlaceCourse2Tree
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceCourse2Tree
     addiu $a1, $s1, 0xA
.L800B6C2C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B6C44 PlaceCourse2Piece340Trees
# WHAT IT DOES: Puts two trees and a balloon worth three points on piece 340 of the course. With the clock there is
#       nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      tree of the second course, with kind 1, the second of its two models; then the balloon's place to the routine
#      that makes a balloon, with kind 1, which is worth three points. Those routines leave everything out against the
#      clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece340Trees, "ax", @progbits
.globl PlaceCourse2Piece340Trees
PlaceCourse2Piece340Trees:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B6C90
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_340_trees)
    addiu $s1, $s1, %lo(saucer_piece_340_trees)
    jal PlaceCourse2Tree
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceCourse2Tree
     addiu $a1, $s1, 0xA
    lui $a1, %hi(saucer_piece_340_balloon)
    addiu $a1, $a1, %lo(saucer_piece_340_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
.L800B6C90:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B6CA8 PlaceCourse2Piece341Tree
# WHAT IT DOES: Puts a tree on piece 341 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
#      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece341Tree, "ax", @progbits
.globl PlaceCourse2Piece341Tree
PlaceCourse2Piece341Tree:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6CC8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_341_tree)
    addiu $a1, $a1, %lo(saucer_piece_341_tree)
    jal PlaceCourse2Tree
     sra $a0, $a0, 16
.L800B6CC8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6CD8 PlaceCourse2Piece342Tree
# WHAT IT DOES: Puts a tree on piece 342 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
#      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece342Tree, "ax", @progbits
.globl PlaceCourse2Piece342Tree
PlaceCourse2Piece342Tree:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6CF8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_342_tree)
    addiu $a1, $a1, %lo(saucer_piece_342_tree)
    jal PlaceCourse2Tree
     sra $a0, $a0, 16
.L800B6CF8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6D08 PlaceCourse2Piece343Tree
# WHAT IT DOES: Puts a tree on piece 343 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
#      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece343Tree, "ax", @progbits
.globl PlaceCourse2Piece343Tree
PlaceCourse2Piece343Tree:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6D28
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_343_tree)
    addiu $a1, $a1, %lo(saucer_piece_343_tree)
    jal PlaceCourse2Tree
     sra $a0, $a0, 16
.L800B6D28:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6D38 PlaceCourse2Piece344Tree
# WHAT IT DOES: Puts a tree on piece 344 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
#      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece344Tree, "ax", @progbits
.globl PlaceCourse2Piece344Tree
PlaceCourse2Piece344Tree:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6D58
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_344_tree)
    addiu $a1, $a1, %lo(saucer_piece_344_tree)
    jal PlaceCourse2Tree
     sra $a0, $a0, 16
.L800B6D58:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6D68 PlaceCourse2Piece345Tree
# WHAT IT DOES: Puts a tree on piece 345 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
#      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece345Tree, "ax", @progbits
.globl PlaceCourse2Piece345Tree
PlaceCourse2Piece345Tree:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6D88
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_345_tree)
    addiu $a1, $a1, %lo(saucer_piece_345_tree)
    jal PlaceCourse2Tree
     sra $a0, $a0, 16
.L800B6D88:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6D98 PlaceCourse2Piece346Trees
# WHAT IT DOES: Puts two trees on piece 346 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
#      tree of the second course, with kind 1, the second of its two models. That routine leaves both out against the
#      clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece346Trees, "ax", @progbits
.globl PlaceCourse2Piece346Trees
PlaceCourse2Piece346Trees:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B6DD4
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_346_trees)
    addiu $s1, $s1, %lo(saucer_piece_346_trees)
    jal PlaceCourse2Tree
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceCourse2Tree
     addiu $a1, $s1, 0xA
.L800B6DD4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B6DEC PlaceCourse2Piece347Tree
# WHAT IT DOES: Puts a tree on piece 347 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
#      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece347Tree, "ax", @progbits
.globl PlaceCourse2Piece347Tree
PlaceCourse2Piece347Tree:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6E0C
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_347_tree)
    addiu $a1, $a1, %lo(saucer_piece_347_tree)
    jal PlaceCourse2Tree
     sra $a0, $a0, 16
.L800B6E0C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6E1C PlaceCourse2Piece348Tree
# WHAT IT DOES: Puts a tree on piece 348 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
#      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece348Tree, "ax", @progbits
.globl PlaceCourse2Piece348Tree
PlaceCourse2Piece348Tree:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6E3C
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_348_tree)
    addiu $a1, $a1, %lo(saucer_piece_348_tree)
    jal PlaceCourse2Tree
     sra $a0, $a0, 16
.L800B6E3C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6E4C PlaceCourse2Piece349Tree
# WHAT IT DOES: Puts a tree on piece 349 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
#      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece349Tree, "ax", @progbits
.globl PlaceCourse2Piece349Tree
PlaceCourse2Piece349Tree:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6E6C
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_349_tree)
    addiu $a1, $a1, %lo(saucer_piece_349_tree)
    jal PlaceCourse2Tree
     sra $a0, $a0, 16
.L800B6E6C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6E7C PlaceCourse2Piece350BigSnowman
# WHAT IT DOES: Puts a balloon worth five points and a big chocobo of snow on piece 350 of the course. With the clock
#       there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the balloon's place to the routine that makes a balloon,
#      with kind 2, which is worth five points; then the figure's place to the routine that makes a big figure of snow,
#      with kind 2 for a chocobo. Those routines leave everything out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece350BigSnowman, "ax", @progbits
.globl PlaceCourse2Piece350BigSnowman
PlaceCourse2Piece350BigSnowman:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800B6EB4
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    lui $a1, %hi(saucer_piece_350_balloon)
    addiu $a1, $a1, %lo(saucer_piece_350_balloon)
    jal PlaceSlopeBalloon
     addu $a0, $s0, $zero
    lui $a1, %hi(saucer_piece_350_big_snowman)
    addiu $a1, $a1, %lo(saucer_piece_350_big_snowman)
    jal PlaceSlopeBigSnowman
     addu $a0, $s0, $zero
.L800B6EB4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6EC8 PlaceCourse2Piece355Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 355 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece355Balloon, "ax", @progbits
.globl PlaceCourse2Piece355Balloon
PlaceCourse2Piece355Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6EE8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_355_balloon)
    addiu $a1, $a1, %lo(saucer_piece_355_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B6EE8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6EF8 PlaceCourse2Piece356SignMoogle
# WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 356 of the course. With the clock there is
#       nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a moogle with an
#      arrow, with kind 0 for an arrow to the left. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece356SignMoogle, "ax", @progbits
.globl PlaceCourse2Piece356SignMoogle
PlaceCourse2Piece356SignMoogle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6F18
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_356_sign_moogle)
    addiu $a1, $a1, %lo(saucer_piece_356_sign_moogle)
    jal PlaceSignMoogle
     sra $a0, $a0, 16
.L800B6F18:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6F28 PlaceCourse2Piece360Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 360 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece360Balloon, "ax", @progbits
.globl PlaceCourse2Piece360Balloon
PlaceCourse2Piece360Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6F48
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_360_balloon)
    addiu $a1, $a1, %lo(saucer_piece_360_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B6F48:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6F58 PlaceCourse2Piece361SignMoogle
# WHAT IT DOES: Puts a hopping moogle with an arrow to the right on piece 361 of the course. With the clock there is
#       nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a moogle with an
#      arrow, with kind 1 for an arrow to the right. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece361SignMoogle, "ax", @progbits
.globl PlaceCourse2Piece361SignMoogle
PlaceCourse2Piece361SignMoogle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6F78
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_361_sign_moogle)
    addiu $a1, $a1, %lo(saucer_piece_361_sign_moogle)
    jal PlaceSignMoogle
     sra $a0, $a0, 16
.L800B6F78:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6F88 PlaceCourse2Piece364BigSnowman
# WHAT IT DOES: Puts a big chocobo of snow on piece 364 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a big figure of snow,
#      with kind 2 for a chocobo. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece364BigSnowman, "ax", @progbits
.globl PlaceCourse2Piece364BigSnowman
PlaceCourse2Piece364BigSnowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6FA8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_364_big_snowman)
    addiu $a1, $a1, %lo(saucer_piece_364_big_snowman)
    jal PlaceSlopeBigSnowman
     sra $a0, $a0, 16
.L800B6FA8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6FB8 PlaceCourse2Piece366SignMoogle
# WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 366 of the course. With the clock there is
#       nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a moogle with an
#      arrow, with kind 0 for an arrow to the left. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece366SignMoogle, "ax", @progbits
.globl PlaceCourse2Piece366SignMoogle
PlaceCourse2Piece366SignMoogle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B6FD8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_366_sign_moogle)
    addiu $a1, $a1, %lo(saucer_piece_366_sign_moogle)
    jal PlaceSignMoogle
     sra $a0, $a0, 16
.L800B6FD8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B6FE8 PlaceCourse2Piece371Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 371 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece371Balloon, "ax", @progbits
.globl PlaceCourse2Piece371Balloon
PlaceCourse2Piece371Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7008
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_371_balloon)
    addiu $a1, $a1, %lo(saucer_piece_371_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7008:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7018 PlaceCourse2Piece373SignMoogle
# WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 373 of the course. With the clock there is
#       nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a moogle with an
#      arrow, with kind 0 for an arrow to the left. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece373SignMoogle, "ax", @progbits
.globl PlaceCourse2Piece373SignMoogle
PlaceCourse2Piece373SignMoogle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7038
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_373_sign_moogle)
    addiu $a1, $a1, %lo(saucer_piece_373_sign_moogle)
    jal PlaceSignMoogle
     sra $a0, $a0, 16
.L800B7038:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7048 PlaceCourse2Piece378BigSnowman
# WHAT IT DOES: Puts a big chocobo of snow on piece 378 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a big figure of snow,
#      with kind 2 for a chocobo. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece378BigSnowman, "ax", @progbits
.globl PlaceCourse2Piece378BigSnowman
PlaceCourse2Piece378BigSnowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7068
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_378_big_snowman)
    addiu $a1, $a1, %lo(saucer_piece_378_big_snowman)
    jal PlaceSlopeBigSnowman
     sra $a0, $a0, 16
.L800B7068:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7078 PlaceCourse2Piece380SignMoogle
# WHAT IT DOES: Puts a hopping moogle with an arrow to the right on piece 380 of the course. With the clock there is
#       nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a moogle with an
#      arrow, with kind 1 for an arrow to the right. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece380SignMoogle, "ax", @progbits
.globl PlaceCourse2Piece380SignMoogle
PlaceCourse2Piece380SignMoogle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7098
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_380_sign_moogle)
    addiu $a1, $a1, %lo(saucer_piece_380_sign_moogle)
    jal PlaceSignMoogle
     sra $a0, $a0, 16
.L800B7098:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B70A8 PlaceCourse2Piece384Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 384 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece384Balloon, "ax", @progbits
.globl PlaceCourse2Piece384Balloon
PlaceCourse2Piece384Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B70C8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_384_balloon)
    addiu $a1, $a1, %lo(saucer_piece_384_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B70C8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B70D8 PlaceCourse2Piece385SignMoogle
# WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 385 of the course. With the clock there is
#       nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a moogle with an
#      arrow, with kind 0 for an arrow to the left. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece385SignMoogle, "ax", @progbits
.globl PlaceCourse2Piece385SignMoogle
PlaceCourse2Piece385SignMoogle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B70F8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_385_sign_moogle)
    addiu $a1, $a1, %lo(saucer_piece_385_sign_moogle)
    jal PlaceSignMoogle
     sra $a0, $a0, 16
.L800B70F8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7108 PlaceCourse2Piece390Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 390 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece390Balloon, "ax", @progbits
.globl PlaceCourse2Piece390Balloon
PlaceCourse2Piece390Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7128
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_390_balloon)
    addiu $a1, $a1, %lo(saucer_piece_390_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7128:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7138 PlaceCourse2Piece393Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 393 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece393Balloon, "ax", @progbits
.globl PlaceCourse2Piece393Balloon
PlaceCourse2Piece393Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7158
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_393_balloon)
    addiu $a1, $a1, %lo(saucer_piece_393_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7158:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7168 PlaceCourse2Piece396Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 396 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece396Balloon, "ax", @progbits
.globl PlaceCourse2Piece396Balloon
PlaceCourse2Piece396Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7188
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_396_balloon)
    addiu $a1, $a1, %lo(saucer_piece_396_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B7188:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7198 PlaceCourse2Piece402Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 402 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece402Balloon, "ax", @progbits
.globl PlaceCourse2Piece402Balloon
PlaceCourse2Piece402Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B71B8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_402_balloon)
    addiu $a1, $a1, %lo(saucer_piece_402_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B71B8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B71C8 PlaceCourse2Piece407SignMoogle
# WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 407 of the course. With the clock there is
#       nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a moogle with an
#      arrow, with kind 0 for an arrow to the left. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece407SignMoogle, "ax", @progbits
.globl PlaceCourse2Piece407SignMoogle
PlaceCourse2Piece407SignMoogle:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B71E8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_407_sign_moogle)
    addiu $a1, $a1, %lo(saucer_piece_407_sign_moogle)
    jal PlaceSignMoogle
     sra $a0, $a0, 16
.L800B71E8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B71F8 PlaceCourse2Piece410Snowman
# WHAT IT DOES: Puts a chocobo of snow on piece 410 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
#      with kind 2 for a chocobo. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece410Snowman, "ax", @progbits
.globl PlaceCourse2Piece410Snowman
PlaceCourse2Piece410Snowman:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B7218
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_410_snowman)
    addiu $a1, $a1, %lo(saucer_piece_410_snowman)
    jal PlaceSlopeSnowman
     sra $a0, $a0, 16
.L800B7218:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B7228 PlaceCourse2Piece416BigSnowmen
# WHAT IT DOES: Puts two big chocobos of snow on piece 416 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a big
#      figure of snow, with kind 2 for a chocobo. That routine leaves both out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece416BigSnowmen, "ax", @progbits
.globl PlaceCourse2Piece416BigSnowmen
PlaceCourse2Piece416BigSnowmen:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800B7264
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_piece_416_big_snowmen)
    addiu $s1, $s1, %lo(saucer_piece_416_big_snowmen)
    jal PlaceSlopeBigSnowman
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal PlaceSlopeBigSnowman
     addiu $a1, $s1, 0xA
.L800B7264:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800B727C PlaceCourse2Piece418Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 418 of the course. With the clock there is nothing.
# HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
#      0, which is worth one point. That routine leaves it out against the clock.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Piece418Balloon, "ax", @progbits
.globl PlaceCourse2Piece418Balloon
PlaceCourse2Piece418Balloon:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B729C
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_418_balloon)
    addiu $a1, $a1, %lo(saucer_piece_418_balloon)
    jal PlaceSlopeBalloon
     sra $a0, $a0, 16
.L800B729C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B72AC PlaceCourse2Goal
# WHAT IT DOES: Puts the banner of the goal on piece 420, the end of the second course.
# HOW: Only when the piece is drawn for the first time: hands the place and the models 239 and 247 to the routine that
#      makes a banner. It asks nothing about the clock, so the goal is there in every race.
# Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
.section .text.PlaceCourse2Goal, "ax", @progbits
.globl PlaceCourse2Goal
PlaceCourse2Goal:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800B72CC
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    lui $a1, %hi(saucer_piece_420_banner)
    addiu $a1, $a1, %lo(saucer_piece_420_banner)
    jal PlaceSlopeBanner
     sra $a0, $a0, 16
.L800B72CC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
