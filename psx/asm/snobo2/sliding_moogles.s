# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800AE18C PlaceCrossingMoogle
# WHAT IT DOES: Puts a moogle on a snowboard at the side of the course, ready to cross it. With the clock there is none.
# HOW: It is not drawn until it starts, and stays when the rider has passed. The way it looks says to which side it goes.
# Entry: the piece, the place. Exit: one more actor.
.section .text.PlaceCrossingMoogle, "ax", @progbits
.globl PlaceCrossingMoogle
PlaceCrossingMoogle:
    addu $t1, $a1, $zero
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800AE31C
     addu $t3, $a0, $zero
    ori $t4, $zero, 0x2
    lhu $v0, 0x0($t1)
    ori $a1, $zero, 0x1F
    lui $at, %hi(D_800DFB44)
    sh $v0, %lo(D_800DFB44)($at)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(saucer_piece_places)
    addiu $v0, $v0, %lo(saucer_piece_places)
    addu $v1, $v1, $v0
    lh $v0, 0x2($t1)
    lw $a0, 0x0($v1)
    lui $a3, %hi(saucer_actors)
    addiu $a3, $a3, %lo(saucer_actors)
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFB4C)
    sw $v0, %lo(D_800DFB4C)($at)
    lh $v0, 0x4($t1)
    lw $a0, 0x4($v1)
    addiu $a2, $zero, -0x1
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFB50)
    sw $v0, %lo(D_800DFB50)($at)
    lh $v0, 0x6($t1)
    lw $v1, 0x8($v1)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFB54)
    sw $v0, %lo(D_800DFB54)($at)
.L800AE234:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $a3
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AE270
     addiu $v0, $a0, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800AE280
     addu $a2, $v1, $zero
.L800AE270:
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800AE234
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AE280:
    beq $a2, $zero, .L800AE2FC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_crossing_moogle_template)
    addiu $a3, $a3, %lo(saucer_crossing_moogle_template)
    addiu $t2, $a3, 0x40
    sb $t4, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800AE2A0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t2, .L800AE2A0
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $zero, 0x6C($a2)
    sw $zero, 0x70($a2)
    sw $zero, 0x74($a2)
    sw $zero, 0x78($a2)
    sh $zero, 0x84($a2)
    sh $zero, 0x86($a2)
    sh $zero, 0x88($a2)
    sh $zero, 0x8A($a2)
.L800AE2FC:
    addiu $v0, $zero, -0x1
    sh $v0, 0x8A($a2)
    lhu $v0, 0x0($t1)
    nop
    srl $v0, $v0, 11
    xori $v0, $v0, 0x1
    andi $v0, $v0, 0x1
    sh $v0, 0x84($a2)
.L800AE31C:
    jr $ra
     nop

# @routine snobo2 800AE324 StartSlopeCrosser
# WHAT IT DOES: Waits until the rider comes near, and sends the moogle across the course.
# HOW: It starts when he is 1792 pixels away, with half of his speed forwards and to the side, but at least 8 pixels a
#      frame.
# Entry: the actor. Exit: its movement and its next routine, once it starts.
.section .text.StartSlopeCrosser, "ax", @progbits
.globl StartSlopeCrosser
StartSlopeCrosser:
    lw $v0, 0x30($a0)
    lui $v1, %hi(D_800DDE90)
    lw $v1, %lo(D_800DDE90)($v1)
    nop
    subu $v0, $v0, $v1
    lui $v1, 0x70
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800AE39C
     nop
    lui $v0, %hi(D_800DDEA0)
    lw $v0, %lo(D_800DDEA0)($v0)
    nop
    sra $v1, $v0, 1
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800AE36C
     nop
    ori $v1, $zero, 0x8000
.L800AE36C:
    lh $v0, 0x84($a0)
    nop
    beq $v0, $zero, .L800AE380
     sw $v1, 0x74($a0)
    subu $v1, $zero, $v1
.L800AE380:
    ori $v0, $zero, 0x40
    sh $v0, 0x14($a0)
    lui $v0, %hi(MoveSlopeCrosser)
    addiu $v0, $v0, %lo(MoveSlopeCrosser)
    sw $v1, 0x6C($a0)
    sh $zero, 0x8A($a0)
    sw $v0, 0x38($a0)
.L800AE39C:
    jr $ra
     nop

# @routine snobo2 800AE3A4 MoveSlopeCrosser
# WHAT IT DOES: Lets a moogle on a snowboard cross the course.
# HOW: It follows the ground. Near the other side it turns, and behind the edge it falls. It goes when the rider is more
#      than 512 pixels past it.
# Entry: the actor. Exit: its place, and its next routine at the edge or after a hit.
.section .text.MoveSlopeCrosser, "ax", @progbits
.globl MoveSlopeCrosser
MoveSlopeCrosser:
    addiu $sp, $sp, -0x18
    addu $a3, $a0, $zero
    sw $ra, 0x10($sp)
    lbu $v0, 0x1($a3)
    nop
    beq $v0, $zero, .L800AE3D0
     nop
    jal KnockOffSlopeBoarder
     nop
    j .L800AE524
     nop
.L800AE3D0:
    lui $v0, %hi(D_800DDE90)
    lw $v0, %lo(D_800DDE90)($v0)
    lw $v1, 0x30($a3)
    nop
    subu $v0, $v0, $v1
    sra $a1, $v0, 12
    slti $v0, $a1, 0x201
    bne $v0, $zero, .L800AE3FC
     lui $a0, 0xFFFF
    j .L800AE524
     sb $zero, 0x0($a3)
.L800AE3FC:
    ori $a0, $a0, 0x4FBE
    lui $a2, 0x633C
    lw $a1, 0x30($a3)
    lw $v0, 0x74($a3)
    ori $a2, $a2, 0xB007
    addu $a1, $a1, $v0
    sra $v1, $a1, 12
    addu $v1, $v1, $a0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $a0, $v0, 2
    subu $a0, $a0, $v0
    mult $a0, $a2
    lui $a2, 0x1
    ori $a2, $a2, 0xA36
    lw $v0, 0x28($a3)
    lw $v1, 0x6C($a3)
    sra $a0, $a0, 31
    sw $a1, 0x30($a3)
    addu $v0, $v0, $v1
    sw $v0, 0x28($a3)
    lw $v0, 0x28($a3)
    lh $v1, 0x84($a3)
    srl $a1, $v0, 12
    mfhi $v0
    sra $v0, $v0, 15
    subu $v0, $v0, $a0
    addu $v0, $v0, $a2
    sll $v0, $v0, 12
    beq $v1, $zero, .L800AE4D0
     sw $v0, 0x2C($a3)
    lui $v0, 0xF
    ori $v0, $v0, 0x363
    slt $v0, $v0, $a1
    bne $v0, $zero, .L800AE524
     lui $v0, 0xE
    ori $v0, $v0, 0xFDE5
    lui $a0, 0xFFFF
    lhu $v1, 0x20($a3)
    slt $v0, $v0, $a1
    sh $zero, 0x24($a3)
    sw $a0, 0x70($a3)
    addiu $v1, $v1, 0x80
    bne $v0, $zero, .L800AE524
     sh $v1, 0x20($a3)
    j .L800AE508
     nop
.L800AE4D0:
    lui $v0, 0xF
    ori $v0, $v0, 0x364
    slt $v0, $v0, $a1
    beq $v0, $zero, .L800AE524
     lui $v0, 0xF
    ori $v0, $v0, 0x8E5
    lui $a0, 0xFFFF
    lhu $v1, 0x20($a3)
    slt $v0, $v0, $a1
    sh $zero, 0x24($a3)
    sw $a0, 0x70($a3)
    addiu $v1, $v1, -0x80
    beq $v0, $zero, .L800AE524
     sh $v1, 0x20($a3)
.L800AE508:
    lui $v0, %hi(DropSlopeMoogle)
    addiu $v0, $v0, %lo(DropSlopeMoogle)
    sw $v0, 0x38($a3)
    ori $v0, $zero, 0xD3
    sh $v0, 0x4($a3)
    ori $v0, $zero, 0xD4
    sh $v0, 0x6($a3)
.L800AE524:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800AE534 KnockOffSlopeBoarder
# WHAT IT DOES: Knocks a moogle off its snowboard: it is thrown up with three quarters of the rider's movement.
# HOW: The three quarters are for the movement sideways and forwards; upwards it is always 32 pixels a frame. It
#      cannot be hit again, and a sound is played.
# Entry: the actor. Exit: its movement and its next routine.
.section .text.KnockOffSlopeBoarder, "ax", @progbits
.globl KnockOffSlopeBoarder
KnockOffSlopeBoarder:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v1, 0x7C($a0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    bgez $v0, .L800AE558
     sh $zero, 0x14($a0)
    addiu $v0, $v0, 0x3
.L800AE558:
    lw $v1, 0x80($a0)
    sra $v0, $v0, 2
    sw $v0, 0x6C($a0)
    lui $v0, 0xFFFE
    sw $v0, 0x70($a0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    bgez $v0, .L800AE580
     ori $a1, $zero, 0x135
    addiu $v0, $v0, 0x3
.L800AE580:
    sra $v0, $v0, 2
    sw $v0, 0x74($a0)
    lui $v0, %hi(ThrowSlopeBoarder)
    addiu $v0, $v0, %lo(ThrowSlopeBoarder)
    sw $v0, 0x38($a0)
    ori $a0, $zero, 0x3
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800AE5B0 ThrowSlopeBoarder
# WHAT IT DOES: Lets a moogle and its snowboard fly until they are on the ground.
# HOW: There the actor becomes the empty snowboard, which slides on at half the speed, and a new actor is the moogle that
#      sticks in the snow. The sound is louder the nearer the rider is.
# Entry: the actor. Exit: its place, its next routine on the ground.
.section .text.ThrowSlopeBoarder, "ax", @progbits
.globl ThrowSlopeBoarder
ThrowSlopeBoarder:
    lui $v0, %hi(D_800DDE90)
    lw $v0, %lo(D_800DDE90)($v0)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lw $v1, 0x30($s0)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x201
    bne $v0, $zero, .L800AE604
     lui $t1, 0xFFFF
    j .L800AE890
     sb $zero, 0x0($s0)
.L800AE5F0:
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800AE7A8
     addu $a2, $v1, $zero
.L800AE604:
    ori $t1, $t1, 0x4FBE
    lui $a0, 0x633C
    ori $a0, $a0, 0xB007
    lui $t0, 0x1
    ori $t0, $t0, 0xA36
    lw $a3, 0x30($s0)
    lw $v1, 0x74($s0)
    lw $a2, 0x70($s0)
    ori $v0, $zero, 0xD3
    sh $v0, 0x4($s0)
    addu $a3, $a3, $v1
    sra $v1, $a3, 12
    addu $v1, $v1, $t1
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $a1, $v0, 2
    subu $a1, $a1, $v0
    ori $v0, $zero, 0xD4
    mult $a1, $a0
    addiu $a2, $a2, 0x1000
    sh $v0, 0x6($s0)
    lw $v0, 0x28($s0)
    lw $v1, 0x2C($s0)
    lw $a0, 0x6C($s0)
    sra $a1, $a1, 31
    sw $a3, 0x30($s0)
    sw $a2, 0x70($s0)
    addu $s1, $a2, $v1
    addu $v0, $v0, $a0
    sw $v0, 0x28($s0)
    mfhi $v0
    sra $v0, $v0, 15
    subu $v0, $v0, $a1
    addu $v0, $v0, $t0
    blez $a2, .L800AE860
     sll $v1, $v0, 12
    lui $v0, 0xFFFC
    addu $v0, $v1, $v0
    slt $v0, $v0, $s1
    beq $v0, $zero, .L800AE860
     ori $v0, $zero, 0xE2
    addu $s1, $v1, $zero
    lw $v1, 0x6C($s0)
    sh $v0, 0x4($s0)
    ori $v0, $zero, 0x200
    sh $v0, 0x20($s0)
    lui $v0, %hi(ThrowSlopeSnowboard)
    addiu $v0, $v0, %lo(ThrowSlopeSnowboard)
    sw $v0, 0x38($s0)
    lui $v0, 0xFFFE
    sw $v0, 0x70($s0)
    lw $v0, 0x74($s0)
    sh $zero, 0x6($s0)
    sh $zero, 0x84($s0)
    sra $v1, $v1, 1
    sw $v1, 0x6C($s0)
    lw $v1, 0x28($s0)
    sra $v0, $v0, 1
    sw $v0, 0x74($s0)
    lui $at, %hi(D_800DFB98)
    sw $s1, %lo(D_800DFB98)($at)
    lui $at, %hi(D_800DFB94)
    sw $v1, %lo(D_800DFB94)($at)
    lw $v0, 0x30($s0)
    lui $a0, 0xB0C4
    lui $at, %hi(D_800DFB9C)
    sw $v0, %lo(D_800DFB9C)($at)
    lw $v1, 0x30($s0)
    ori $a0, $a0, 0x198D
    sra $v1, $v1, 12
    addu $v1, $v1, $t1
    mult $v1, $a0
    ori $t3, $zero, 0x1
    ori $a1, $zero, 0x1F
    lui $a3, %hi(saucer_actors)
    addiu $a3, $a3, %lo(saucer_actors)
    addiu $a2, $zero, -0x1
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 10
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $t2, $v0, 0x8E
.L800AE770:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $a3
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L800AE5F0
     addiu $v0, $a0, 0x1
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800AE770
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AE7A8:
    beq $a2, $zero, .L800AE824
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_stuck_moogle_template)
    addiu $a3, $a3, %lo(saucer_stuck_moogle_template)
    addiu $t1, $a3, 0x40
    sb $t3, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AE7C8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AE7C8
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $zero, 0x6C($a2)
    sw $zero, 0x70($a2)
    sw $zero, 0x74($a2)
    sw $zero, 0x78($a2)
    sh $zero, 0x84($a2)
    sh $zero, 0x86($a2)
    sh $zero, 0x88($a2)
    sh $zero, 0x8A($a2)
.L800AE824:
    lw $v1, 0x30($s0)
    lui $v0, %hi(D_800DDE90)
    lw $v0, %lo(D_800DDE90)($v0)
    nop
    subu $v1, $v1, $v0
    sra $v0, $v1, 12
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0xFFF
    beq $v0, $zero, .L800AE860
     sra $v0, $v1, 17
    ori $a2, $zero, 0x7F
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x1AB
    jal PlaySnowboardSound
     subu $a2, $a2, $v0
.L800AE860:
    lhu $v0, 0x86($s0)
    sw $s1, 0x2C($s0)
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x40
    beq $v0, $zero, .L800AE890
     sh $v1, 0x86($s0)
    lhu $v0, 0x1E($s0)
    sh $zero, 0x24($s0)
    addiu $v0, $v0, -0x20
    sh $v0, 0x1E($s0)
.L800AE890:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800AE8A8 ThrowSlopeSnowboard
# WHAT IT DOES: Lets the snowboard a moogle has lost fly on, turning over. After 61 frames it flickers for 31 and goes.
# HOW: It keeps the movement it got and falls faster by a pixel a frame. One turn over takes 8 frames.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.ThrowSlopeSnowboard, "ax", @progbits
.globl ThrowSlopeSnowboard
ThrowSlopeSnowboard:
    addu $a1, $a0, $zero
    lhu $v0, 0x84($a1)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800AE8F4
     sh $v1, 0x84($a1)
    lhu $v0, 0x8A($a1)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800AE8F4
     sh $v1, 0x8A($a1)
    j .L800AE93C
     sb $zero, 0x0($a1)
.L800AE8F4:
    lw $v0, 0x28($a1)
    lw $v1, 0x6C($a1)
    lw $a0, 0x74($a1)
    sh $zero, 0x24($a1)
    addu $v0, $v0, $v1
    sw $v0, 0x28($a1)
    lw $v0, 0x70($a1)
    lw $v1, 0x2C($a1)
    addiu $v0, $v0, 0x1000
    sw $v0, 0x70($a1)
    addu $v0, $v0, $v1
    sw $v0, 0x2C($a1)
    lw $v0, 0x30($a1)
    lhu $v1, 0x1E($a1)
    addu $v0, $v0, $a0
    addiu $v1, $v1, -0x200
    sw $v0, 0x30($a1)
    sh $v1, 0x1E($a1)
.L800AE93C:
    jr $ra
     nop

# @routine snobo2 800AE944 KickStuckSlopeMoogle
# WHAT IT DOES: Lets a moogle that sticks in the snow kick with its legs, until the rider hits it.
# HOW: It takes the next of four models every fourth frame.
# Entry: the actor. Exit: its model, and its next routine once it was hit.
.section .text.KickStuckSlopeMoogle, "ax", @progbits
.globl KickStuckSlopeMoogle
KickStuckSlopeMoogle:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800AE998
     nop
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800AE988
     ori $a0, $zero, 0x3
    sh $zero, 0x14($s0)
    ori $a1, $zero, 0x135
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
.L800AE988:
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
    sh $zero, 0x84($s0)
    sw $v0, 0x38($s0)
.L800AE998:
    lhu $v0, 0x84($s0)
    nop
    addiu $v1, $v0, 0x1
    srl $v0, $v0, 1
    andi $v0, $v0, 0x6
    sh $v1, 0x84($s0)
    lui $at, %hi(saucer_stuck_moogle_models)
    addu $at, $at, $v0
    lhu $v0, %lo(saucer_stuck_moogle_models)($at)
    nop
    sh $v0, 0x4($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800AE9D8 DropSlopeMoogle
# WHAT IT DOES: Lets a moogle fall over the edge of the course, turning over.
# HOW: It keeps its movement, falls faster by a pixel a frame and turns over once in 64 frames. It is taken out as
#      soon as it is less than 64 pixels above the height the ground has there. In the Japanese release every moogle that
#      falls gets the look of the one from a snowboard here, also the one that came on a sled.
# Entry: the actor. Exit: the actor is free on the ground, or when the rider is more than 512 pixels past it.
.section .text.DropSlopeMoogle, "ax", @progbits
.globl DropSlopeMoogle
DropSlopeMoogle:
    addu $t0, $a0, $zero
    lui $v0, %hi(D_800DDE90)
    lw $v0, %lo(D_800DDE90)($v0)
    lw $v1, 0x30($t0)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x201
    beq $v0, $zero, .L800AEAAC
     lui $a0, 0xFFFF
    ori $a0, $a0, 0x4FBE
    lui $a1, 0x633C
    ori $a1, $a1, 0xB007
    lui $a3, 0x1
    lw $a2, 0x30($t0)
    lw $v0, 0x74($t0)
    ori $a3, $a3, 0xA36
    addu $a2, $a2, $v0
    sra $v1, $a2, 12
    addu $v1, $v1, $a0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $a0, $v0, 2
    subu $a0, $a0, $v0
    mult $a0, $a1
    lw $v0, 0x28($t0)
    lw $v1, 0x6C($t0)
    lw $a1, 0x70($t0)
    sra $a0, $a0, 31
    sw $a2, 0x30($t0)
    addu $v0, $v0, $v1
    lw $v1, 0x2C($t0)
    addiu $a1, $a1, 0x1000
    sw $v0, 0x28($t0)
    sw $a1, 0x70($t0)
    addu $v1, $a1, $v1
    mfhi $v0
    sra $v0, $v0, 15
    subu $v0, $v0, $a0
    addu $v0, $v0, $a3
    blez $a1, .L800AEAB4
     sll $a0, $v0, 12
    lui $v0, 0xFFFC
    addu $v0, $a0, $v0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800AEAB4
     nop
.L800AEAAC:
    j .L800AEAC8
     sb $zero, 0x0($t0)
.L800AEAB4:
    lhu $v0, 0x1E($t0)
    sw $v1, 0x2C($t0)
    sh $zero, 0x24($t0)
    addiu $v0, $v0, -0x40
    sh $v0, 0x1E($t0)
.L800AEAC8:
    jr $ra
     nop

# @routine snobo2 800AEAD0 PlaceRacingMoogle
# WHAT IT DOES: Puts a moogle on a snowboard on the course, ready to race the rider. With the clock there is none.
# HOW: It is not drawn until it starts, and stays when the rider has passed.
# Entry: the piece, the place with the angle its swaying begins at and how far it races. Exit: one more actor.
.section .text.PlaceRacingMoogle, "ax", @progbits
.globl PlaceRacingMoogle
PlaceRacingMoogle:
    addu $t1, $a1, $zero
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800AEC68
     addu $t3, $a0, $zero
    ori $t4, $zero, 0x2
    lhu $v0, 0x0($t1)
    ori $a1, $zero, 0x1F
    lui $at, %hi(D_800DFBDC)
    sh $v0, %lo(D_800DFBDC)($at)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(saucer_piece_places)
    addiu $v0, $v0, %lo(saucer_piece_places)
    addu $v1, $v1, $v0
    lh $v0, 0x2($t1)
    lw $a0, 0x0($v1)
    lui $a3, %hi(saucer_actors)
    addiu $a3, $a3, %lo(saucer_actors)
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFBE4)
    sw $v0, %lo(D_800DFBE4)($at)
    lh $v0, 0x4($t1)
    lw $a0, 0x4($v1)
    addiu $a2, $zero, -0x1
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFBE8)
    sw $v0, %lo(D_800DFBE8)($at)
    lh $v0, 0x6($t1)
    lw $v1, 0x8($v1)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFBEC)
    sw $v0, %lo(D_800DFBEC)($at)
.L800AEB78:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $a3
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AEBB4
     addiu $v0, $a0, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800AEBC4
     addu $a2, $v1, $zero
.L800AEBB4:
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800AEB78
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AEBC4:
    beq $a2, $zero, .L800AEC40
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_racing_moogle_template)
    addiu $a3, $a3, %lo(saucer_racing_moogle_template)
    addiu $t2, $a3, 0x40
    sb $t4, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800AEBE4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t2, .L800AEBE4
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $zero, 0x6C($a2)
    sw $zero, 0x70($a2)
    sw $zero, 0x74($a2)
    sw $zero, 0x78($a2)
    sh $zero, 0x84($a2)
    sh $zero, 0x86($a2)
    sh $zero, 0x88($a2)
    sh $zero, 0x8A($a2)
.L800AEC40:
    lhu $v0, 0x8($t1)
    nop
    sh $v0, 0x84($a2)
    lh $v0, 0xA($t1)
    addiu $v1, $zero, -0x1
    sh $v1, 0x8A($a2)
    lw $v1, 0x30($a2)
    sll $v0, $v0, 12
    addu $v0, $v0, $v1
    sw $v0, 0x3C($a2)
.L800AEC68:
    jr $ra
     nop

# @routine snobo2 800AEC70 StartSlopeRacer
# WHAT IT DOES: Waits until the rider is 512 pixels away, then lets the moogle race with his speed.
# HOW: The distance is taken along the course only. From then on the moogle is seen and can be hit, within 64 pixels;
#      it starts with the rider's speed along the course.
# Entry: the actor. Exit: its movement and its next routine, once it starts.
.section .text.StartSlopeRacer, "ax", @progbits
.globl StartSlopeRacer
StartSlopeRacer:
    lw $v0, 0x30($a0)
    lui $v1, %hi(D_800DDE90)
    lw $v1, %lo(D_800DDE90)($v1)
    nop
    subu $v0, $v0, $v1
    lui $v1, 0x20
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800AECB4
     ori $v1, $zero, 0x40
    sh $zero, 0x8A($a0)
    lui $v0, %hi(D_800DDEA0)
    lw $v0, %lo(D_800DDEA0)($v0)
    sh $v1, 0x14($a0)
    lui $v1, %hi(MoveSlopeRacer)
    addiu $v1, $v1, %lo(MoveSlopeRacer)
    sw $v1, 0x38($a0)
    sw $v0, 0x74($a0)
.L800AECB4:
    jr $ra
     nop

# @routine snobo2 800AECBC MoveSlopeRacer
# WHAT IT DOES: Lets a moogle on a snowboard race the rider.
# HOW: It gets slower while it is before him and faster while it is behind. While he is faster than 512 it stays at most
#      128 pixels behind and 4096 before him. It sways from side to side. At its goal it leaves the race.
# Entry: the actor. Exit: its place, and its next routine at the goal or after a hit.
.section .text.MoveSlopeRacer, "ax", @progbits
.globl MoveSlopeRacer
MoveSlopeRacer:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800AED4C
     nop
    lw $v1, 0x7C($s0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    bgez $v0, .L800AECFC
     sh $zero, 0x14($s0)
    addiu $v0, $v0, 0x3
.L800AECFC:
    lw $v1, 0x80($s0)
    sra $v0, $v0, 2
    sw $v0, 0x6C($s0)
    lui $v0, 0xFFFE
    sw $v0, 0x70($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    bgez $v0, .L800AED24
     ori $a0, $zero, 0x3
    addiu $v0, $v0, 0x3
.L800AED24:
    sra $v0, $v0, 2
    sw $v0, 0x74($s0)
    lui $v0, %hi(ThrowSlopeBoarder)
    addiu $v0, $v0, %lo(ThrowSlopeBoarder)
    ori $a1, $zero, 0x135
    addu $a2, $zero, $zero
    jal PlaySnowboardSound
     sw $v0, 0x38($s0)
    j .L800AEE94
     nop
.L800AED4C:
    lui $a0, %hi(D_800DDE90)
    lw $a0, %lo(D_800DDE90)($a0)
    lw $v0, 0x30($s0)
    lw $v1, 0x74($s0)
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800AED6C
     addiu $s1, $v1, -0x400
    addiu $s1, $v1, 0x800
.L800AED6C:
    slti $v0, $s1, 0x4000
    beq $v0, $zero, .L800AED7C
     nop
    ori $s1, $zero, 0x4000
.L800AED7C:
    lw $v0, 0x30($s0)
    addu $a2, $s1, $zero
    sw $s1, 0x74($s0)
    addu $s1, $v0, $s1
    lui $v0, %hi(D_800DDE78)
    lh $v0, %lo(D_800DDE78)($v0)
    nop
    slti $v0, $v0, 0x201
    bne $v0, $zero, .L800AEDE4
     subu $v1, $a0, $s1
    lui $a1, 0x8
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800AEDD4
     lui $v0, 0xFF00
    lui $v1, %hi(D_800DDEA0)
    lw $v1, %lo(D_800DDEA0)($v1)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800AEDE4
     subu $s1, $a0, $a1
    j .L800AEDE4
     sw $v1, 0x74($s0)
.L800AEDD4:
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800AEDE4
     lui $v0, 0x100
    addu $s1, $a0, $v0
.L800AEDE4:
    lui $v0, 0xFFFF
    ori $v0, $v0, 0x4FBE
    lui $a0, 0x633C
    ori $a0, $a0, 0xB007
    sra $v1, $s1, 12
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v1, $v0, 2
    subu $v1, $v1, $v0
    mult $v1, $a0
    lui $a1, 0x1
    ori $a1, $a1, 0xA36
    lhu $v0, 0x84($s0)
    sra $v1, $v1, 31
    sw $s1, 0x30($s0)
    addiu $v0, $v0, 0x10
    sll $a0, $v0, 16
    sra $a0, $a0, 16
    sh $v0, 0x84($s0)
    mfhi $v0
    sra $v0, $v0, 15
    subu $v0, $v0, $v1
    addu $v0, $v0, $a1
    sll $v0, $v0, 12
    jal rcos
     sw $v0, 0x2C($s0)
    sll $v0, $v0, 4
    lw $a0, 0x28($s0)
    lw $v1, 0x3C($s0)
    addu $v0, $v0, $a0
    slt $v1, $v1, $s1
    beq $v1, $zero, .L800AEE94
     sw $v0, 0x28($s0)
    lui $v0, %hi(LeaveSlopeRace)
    addiu $v0, $v0, %lo(LeaveSlopeRace)
    sh $zero, 0x86($s0)
    sw $v0, 0x38($s0)
.L800AEE94:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800AEEAC LeaveSlopeRace
# WHAT IT DOES: Lets the moogle on its snowboard spin faster and faster at the end of the race, and throws it up.
# HOW: The turn it makes in a frame grows by 8 with each frame. It goes on along the course with its speed and swings
#      up to 8 pixels a frame to the sides, on the ground. The throw is 32 pixels a frame upwards. After a hit it is
#      knocked off at once.
# Entry: the actor. Exit: its place and turn, and its next routine after 31 frames or a hit.
.section .text.LeaveSlopeRace, "ax", @progbits
.globl LeaveSlopeRace
LeaveSlopeRace:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800AEF38
     nop
    lw $v1, 0x7C($s0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    bgez $v0, .L800AEEE8
     sh $zero, 0x14($s0)
    addiu $v0, $v0, 0x3
.L800AEEE8:
    lw $v1, 0x80($s0)
    sra $v0, $v0, 2
    sw $v0, 0x6C($s0)
    lui $v0, 0xFFFE
    sw $v0, 0x70($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    bgez $v0, .L800AEF10
     ori $a0, $zero, 0x3
    addiu $v0, $v0, 0x3
.L800AEF10:
    sra $v0, $v0, 2
    sw $v0, 0x74($s0)
    lui $v0, %hi(ThrowSlopeBoarder)
    addiu $v0, $v0, %lo(ThrowSlopeBoarder)
    ori $a1, $zero, 0x135
    addu $a2, $zero, $zero
    jal PlaySnowboardSound
     sw $v0, 0x38($s0)
    j .L800AF02C
     nop
.L800AEF38:
    lhu $v0, 0x84($s0)
    nop
    addiu $v0, $v0, 0x10
    sll $a0, $v0, 16
    sra $a0, $a0, 16
    jal rcos
     sh $v0, 0x84($s0)
    lui $a1, 0xFFFF
    ori $a1, $a1, 0x4FBE
    lui $a3, 0x633C
    ori $a3, $a3, 0xB007
    lui $t0, 0x1
    ori $t0, $t0, 0xA36
    lw $a2, 0x30($s0)
    lw $v1, 0x74($s0)
    sll $v0, $v0, 3
    sh $zero, 0x24($s0)
    addu $a2, $a2, $v1
    sra $a0, $a2, 12
    addu $a0, $a0, $a1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $a1, $v1, 2
    subu $a1, $a1, $v1
    mult $a1, $a3
    lw $v1, 0x28($s0)
    lhu $a0, 0x88($s0)
    sra $a1, $a1, 31
    sw $a2, 0x30($s0)
    addu $v0, $v0, $v1
    sw $v0, 0x28($s0)
    lhu $v0, 0x20($s0)
    lhu $v1, 0x86($s0)
    addiu $a0, $a0, 0x8
    sh $a0, 0x88($s0)
    addu $a0, $a0, $v0
    addiu $v0, $v1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x1F
    sh $a0, 0x20($s0)
    sh $v0, 0x86($s0)
    mfhi $v0
    sra $v0, $v0, 15
    subu $v0, $v0, $a1
    addu $v0, $v0, $t0
    sll $v0, $v0, 12
    bne $v1, $zero, .L800AF02C
     sw $v0, 0x2C($s0)
    lui $v0, 0xFFFE
    sw $v0, 0x70($s0)
    lui $v0, %hi(ThrowSlopeBoarder)
    addiu $v0, $v0, %lo(ThrowSlopeBoarder)
    sh $zero, 0x14($s0)
    sw $v0, 0x38($s0)
.L800AF02C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800AF040 PlaceCrossingSled
# WHAT IT DOES: Puts a moogle on a sled at the side of the course, ready to cross it. With the clock there is none.
# HOW: It is not drawn until it starts, and stays when the rider has passed. The way it looks says to which side it goes.
# Entry: the piece, the place. Exit: one more actor.
.section .text.PlaceCrossingSled, "ax", @progbits
.globl PlaceCrossingSled
PlaceCrossingSled:
    addu $t1, $a1, $zero
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800AF1D0
     addu $t3, $a0, $zero
    ori $t4, $zero, 0x2
    lhu $v0, 0x0($t1)
    ori $a1, $zero, 0x1F
    lui $at, %hi(D_800DFC24)
    sh $v0, %lo(D_800DFC24)($at)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(saucer_piece_places)
    addiu $v0, $v0, %lo(saucer_piece_places)
    addu $v1, $v1, $v0
    lh $v0, 0x2($t1)
    lw $a0, 0x0($v1)
    lui $a3, %hi(saucer_actors)
    addiu $a3, $a3, %lo(saucer_actors)
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFC2C)
    sw $v0, %lo(D_800DFC2C)($at)
    lh $v0, 0x4($t1)
    lw $a0, 0x4($v1)
    addiu $a2, $zero, -0x1
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFC30)
    sw $v0, %lo(D_800DFC30)($at)
    lh $v0, 0x6($t1)
    lw $v1, 0x8($v1)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFC34)
    sw $v0, %lo(D_800DFC34)($at)
.L800AF0E8:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $a3
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AF124
     addiu $v0, $a0, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800AF134
     addu $a2, $v1, $zero
.L800AF124:
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800AF0E8
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AF134:
    beq $a2, $zero, .L800AF1B0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_crossing_sled_template)
    addiu $a3, $a3, %lo(saucer_crossing_sled_template)
    addiu $t2, $a3, 0x40
    sb $t4, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800AF154:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t2, .L800AF154
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $zero, 0x6C($a2)
    sw $zero, 0x70($a2)
    sw $zero, 0x74($a2)
    sw $zero, 0x78($a2)
    sh $zero, 0x84($a2)
    sh $zero, 0x86($a2)
    sh $zero, 0x88($a2)
    sh $zero, 0x8A($a2)
.L800AF1B0:
    addiu $v0, $zero, -0x1
    sh $v0, 0x8A($a2)
    lhu $v0, 0x0($t1)
    nop
    srl $v0, $v0, 11
    xori $v0, $v0, 0x1
    andi $v0, $v0, 0x1
    sh $v0, 0x84($a2)
.L800AF1D0:
    jr $ra
     nop

# @routine snobo2 800AF1D8 StartSledCrosser
# WHAT IT DOES: Waits until the rider comes near, and sends the moogle on its sled across the course.
# HOW: It starts when he is 1792 pixels away, with half of his speed forwards and to the side, but at least 8 pixels a
#      frame.
# Entry: the actor. Exit: its movement and its next routine, once it starts.
.section .text.StartSledCrosser, "ax", @progbits
.globl StartSledCrosser
StartSledCrosser:
    lw $v0, 0x30($a0)
    lui $v1, %hi(D_800DDE90)
    lw $v1, %lo(D_800DDE90)($v1)
    nop
    subu $v0, $v0, $v1
    lui $v1, 0x70
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800AF250
     nop
    lui $v0, %hi(D_800DDEA0)
    lw $v0, %lo(D_800DDEA0)($v0)
    nop
    sra $v1, $v0, 1
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800AF220
     nop
    ori $v1, $zero, 0x8000
.L800AF220:
    lh $v0, 0x84($a0)
    nop
    beq $v0, $zero, .L800AF234
     sw $v1, 0x74($a0)
    subu $v1, $zero, $v1
.L800AF234:
    ori $v0, $zero, 0x40
    sh $v0, 0x14($a0)
    lui $v0, %hi(MoveSledCrosser)
    addiu $v0, $v0, %lo(MoveSledCrosser)
    sw $v1, 0x6C($a0)
    sh $zero, 0x8A($a0)
    sw $v0, 0x38($a0)
.L800AF250:
    jr $ra
     nop

# @routine snobo2 800AF258 MoveSledCrosser
# WHAT IT DOES: Lets a moogle on a sled cross the course.
# HOW: It follows the ground. Near the other side it turns, and behind the edge it falls. It goes when the rider is more
#      than 512 pixels past it.
# Entry: the actor. Exit: its place, and its next routine at the edge or after a hit.
.section .text.MoveSledCrosser, "ax", @progbits
.globl MoveSledCrosser
MoveSledCrosser:
    addiu $sp, $sp, -0x18
    addu $a3, $a0, $zero
    sw $ra, 0x10($sp)
    lbu $v0, 0x1($a3)
    nop
    beq $v0, $zero, .L800AF284
     nop
    jal KnockOffSledMoogle
     nop
    j .L800AF3C8
     nop
.L800AF284:
    lui $v0, %hi(D_800DDE90)
    lw $v0, %lo(D_800DDE90)($v0)
    lw $v1, 0x30($a3)
    nop
    subu $v0, $v0, $v1
    sra $a1, $v0, 12
    slti $v0, $a1, 0x201
    bne $v0, $zero, .L800AF2B0
     lui $a0, 0xFFFF
    j .L800AF3C8
     sb $zero, 0x0($a3)
.L800AF2B0:
    ori $a0, $a0, 0x4FBE
    lui $a2, 0x633C
    lw $a1, 0x30($a3)
    lw $v0, 0x74($a3)
    ori $a2, $a2, 0xB007
    addu $a1, $a1, $v0
    sra $v1, $a1, 12
    addu $v1, $v1, $a0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $a0, $v0, 2
    subu $a0, $a0, $v0
    mult $a0, $a2
    lui $a2, 0x1
    ori $a2, $a2, 0xA36
    lw $v0, 0x28($a3)
    lw $v1, 0x6C($a3)
    sra $a0, $a0, 31
    sw $a1, 0x30($a3)
    addu $v0, $v0, $v1
    sw $v0, 0x28($a3)
    lw $v0, 0x28($a3)
    lh $v1, 0x84($a3)
    srl $a1, $v0, 12
    mfhi $v0
    sra $v0, $v0, 15
    subu $v0, $v0, $a0
    addu $v0, $v0, $a2
    sll $v0, $v0, 12
    beq $v1, $zero, .L800AF384
     sw $v0, 0x2C($a3)
    lui $v0, 0xF
    ori $v0, $v0, 0x363
    slt $v0, $v0, $a1
    bne $v0, $zero, .L800AF3C8
     lui $v0, 0xE
    ori $v0, $v0, 0xFDE5
    lui $a0, 0xFFFF
    lhu $v1, 0x20($a3)
    slt $v0, $v0, $a1
    sh $zero, 0x24($a3)
    sw $a0, 0x70($a3)
    addiu $v1, $v1, 0x80
    bne $v0, $zero, .L800AF3C8
     sh $v1, 0x20($a3)
    j .L800AF3BC
     nop
.L800AF384:
    lui $v0, 0xF
    ori $v0, $v0, 0x364
    slt $v0, $v0, $a1
    beq $v0, $zero, .L800AF3C8
     lui $v0, 0xF
    ori $v0, $v0, 0x8E5
    lui $a0, 0xFFFF
    lhu $v1, 0x20($a3)
    slt $v0, $v0, $a1
    sh $zero, 0x24($a3)
    sw $a0, 0x70($a3)
    addiu $v1, $v1, -0x80
    beq $v0, $zero, .L800AF3C8
     sh $v1, 0x20($a3)
.L800AF3BC:
    lui $v0, %hi(DropSlopeMoogle)
    addiu $v0, $v0, %lo(DropSlopeMoogle)
    sw $v0, 0x38($a3)
.L800AF3C8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800AF3D8 KnockOffSledMoogle
# WHAT IT DOES: Knocks a moogle off its sled.
# HOW: The empty sled is a new actor with four fifths of the moogle's movement. The moogle is thrown up with three
#      quarters of the rider's. Nothing asks whether an actor was free for the sled.
# Entry: the actor. Exit: its movement and its next routine, one more actor.
.section .text.KnockOffSledMoogle, "ax", @progbits
.globl KnockOffSledMoogle
KnockOffSledMoogle:
    addiu $sp, $sp, -0x18
    addu $t1, $a0, $zero
    sw $ra, 0x10($sp)
    lw $v0, 0x28($t1)
    lui $t3, %hi(saucer_piece_in_course)
    lhu $t3, %lo(saucer_piece_in_course)($t3)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    lui $at, %hi(D_800DFC74)
    sw $v0, %lo(D_800DFC74)($at)
    lw $v0, 0x2C($t1)
    ori $t4, $zero, 0x1
    lui $at, %hi(D_800DFC78)
    sw $v0, %lo(D_800DFC78)($at)
    lw $v0, 0x30($t1)
    ori $a1, $zero, 0x1F
    lui $at, %hi(D_800DFC7C)
    sw $v0, %lo(D_800DFC7C)($at)
    lhu $v0, 0x1E($t1)
    lui $a3, %hi(saucer_actors)
    addiu $a3, $a3, %lo(saucer_actors)
    lui $at, %hi(D_800DFC6A)
    sh $v0, %lo(D_800DFC6A)($at)
    lhu $v0, 0x20($t1)
    addiu $a2, $zero, -0x1
    lui $at, %hi(D_800DFC6C)
    sh $v0, %lo(D_800DFC6C)($at)
.L800AF444:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $a3
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AF480
     addiu $v0, $a0, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800AF490
     addu $a2, $v1, $zero
.L800AF480:
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800AF444
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AF490:
    beq $a2, $zero, .L800AF50C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_empty_sled_template)
    addiu $a3, $a3, %lo(saucer_empty_sled_template)
    addiu $t2, $a3, 0x40
    sb $t4, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800AF4B0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t2, .L800AF4B0
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $zero, 0x6C($a2)
    sw $zero, 0x70($a2)
    sw $zero, 0x74($a2)
    sw $zero, 0x78($a2)
    sh $zero, 0x84($a2)
    sh $zero, 0x86($a2)
    sh $zero, 0x88($a2)
    sh $zero, 0x8A($a2)
.L800AF50C:
    lui $a0, 0x6666
    lw $v1, 0x6C($t1)
    ori $a0, $a0, 0x6667
    sll $v1, $v1, 2
    mult $v1, $a0
    lui $v0, 0xFFFD
    ori $v0, $v0, 0xE000
    sw $v0, 0x70($a2)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sw $v0, 0x6C($a2)
    lw $v1, 0x74($t1)
    nop
    sll $v1, $v1, 2
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sw $v0, 0x74($a2)
    lw $v1, 0x7C($t1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    bgez $v0, .L800AF580
     sb $zero, 0x1($t1)
    addiu $v0, $v0, 0x3
.L800AF580:
    lw $v1, 0x80($t1)
    sra $v0, $v0, 2
    sw $v0, 0x6C($t1)
    lui $v0, 0xFFFE
    sw $v0, 0x70($t1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    bgez $v0, .L800AF5A8
     ori $a0, $zero, 0x3
    addiu $v0, $v0, 0x3
.L800AF5A8:
    sra $v0, $v0, 2
    sw $v0, 0x74($t1)
    ori $v0, $zero, 0xC9
    sh $v0, 0x4($t1)
    ori $v0, $zero, 0xD0
    sh $v0, 0x6($t1)
    lui $v0, %hi(ThrowSlopeMoogle)
    addiu $v0, $v0, %lo(ThrowSlopeMoogle)
    ori $a1, $zero, 0x135
    addu $a2, $zero, $zero
    sh $zero, 0x14($t1)
    jal PlaySnowboardSound
     sw $v0, 0x38($t1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800AF5EC ThrowSlopeMoogle
# WHAT IT DOES: Lets a moogle fly, turning over, until it sticks in the snow.
# HOW: There it can be hit again. The sound is louder the nearer the rider is.
# Entry: the actor. Exit: its place, its next routine on the ground. It is free when the rider is more than 512 pixels
#      past it.
.section .text.ThrowSlopeMoogle, "ax", @progbits
.globl ThrowSlopeMoogle
ThrowSlopeMoogle:
    addiu $sp, $sp, -0x18
    addu $t0, $a0, $zero
    lui $t2, %hi(D_800DDE90)
    addiu $t2, $t2, %lo(D_800DDE90)
    sw $ra, 0x10($sp)
    lw $v0, 0x0($t2)
    lw $v1, 0x30($t0)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x201
    bne $v0, $zero, .L800AF628
     lui $t1, 0xFFFF
    j .L800AF7C4
     sb $zero, 0x0($t0)
.L800AF628:
    ori $t1, $t1, 0x4FBE
    lui $a1, 0x633C
    ori $a1, $a1, 0xB007
    lui $a3, 0x1
    lw $a2, 0x30($t0)
    lw $v0, 0x74($t0)
    ori $a3, $a3, 0xA36
    addu $a2, $a2, $v0
    sra $v1, $a2, 12
    addu $v1, $v1, $t1
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $a0, $v0, 2
    subu $a0, $a0, $v0
    mult $a0, $a1
    lw $v0, 0x28($t0)
    lw $v1, 0x6C($t0)
    lw $a1, 0x70($t0)
    sra $a0, $a0, 31
    sw $a2, 0x30($t0)
    addu $v0, $v0, $v1
    lw $v1, 0x2C($t0)
    addiu $a1, $a1, 0x1000
    sw $v0, 0x28($t0)
    sw $a1, 0x70($t0)
    addu $v1, $a1, $v1
    mfhi $v0
    sra $v0, $v0, 15
    subu $v0, $v0, $a0
    addu $v0, $v0, $a3
    blez $a1, .L800AF794
     sll $a2, $v0, 12
    lui $v0, 0xFFFC
    addu $v0, $a2, $v0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800AF794
     lui $a1, 0xB0C4
    ori $a1, $a1, 0x198D
    ori $v0, $zero, 0x1
    sb $v0, 0x0($t0)
    ori $v0, $zero, 0xD5
    lw $v1, 0x30($t0)
    ori $a0, $zero, 0x40
    sh $v0, 0x4($t0)
    addiu $v0, $zero, -0xAA
    sh $v0, 0x1E($t0)
    lui $v0, %hi(KickStuckSlopeMoogle)
    addiu $v0, $v0, %lo(KickStuckSlopeMoogle)
    sra $v1, $v1, 12
    addu $v1, $v1, $t1
    mult $v1, $a1
    sw $v0, 0x38($t0)
    ori $v0, $zero, 0xA
    sh $zero, 0x6($t0)
    sh $a0, 0x14($t0)
    sw $a2, 0x2C($t0)
    sh $zero, 0x20($t0)
    sh $zero, 0x24($t0)
    sh $a0, 0x18($t0)
    sh $a0, 0x16($t0)
    sb $v0, 0x1D($t0)
    sb $v0, 0x1C($t0)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 10
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lw $v1, 0x30($t0)
    addiu $v0, $v0, 0x8E
    sh $v0, 0x2($t0)
    lw $v0, 0x0($t2)
    nop
    subu $v1, $v1, $v0
    sra $v0, $v1, 12
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0xFFF
    beq $v0, $zero, .L800AF7C4
     sra $v0, $v1, 17
    ori $a2, $zero, 0x7F
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x1AB
    jal PlaySnowboardSound
     subu $a2, $a2, $v0
    j .L800AF7C4
     nop
.L800AF794:
    lhu $v0, 0x86($t0)
    sw $v1, 0x2C($t0)
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x40
    beq $v0, $zero, .L800AF7C4
     sh $v1, 0x86($t0)
    lhu $v0, 0x1E($t0)
    sh $zero, 0x24($t0)
    addiu $v0, $v0, -0x20
    sh $v0, 0x1E($t0)
.L800AF7C4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800AF7D4 ThrowSlopeSled
# WHAT IT DOES: Lets the sled a moogle has lost fly on, turning over. After 61 frames it flickers for 31 and goes.
# HOW: It keeps the movement it got and falls faster by a pixel a frame. One turn over takes 8 frames.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.ThrowSlopeSled, "ax", @progbits
.globl ThrowSlopeSled
ThrowSlopeSled:
    addu $a1, $a0, $zero
    lhu $v0, 0x84($a1)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800AF81C
     sh $v1, 0x84($a1)
    lhu $v0, 0x8A($a1)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800AF81C
     sh $v1, 0x8A($a1)
    sb $zero, 0x0($a1)
.L800AF81C:
    lw $v0, 0x28($a1)
    lw $v1, 0x6C($a1)
    lw $a0, 0x74($a1)
    sh $zero, 0x24($a1)
    addu $v0, $v0, $v1
    sw $v0, 0x28($a1)
    lw $v0, 0x70($a1)
    lw $v1, 0x2C($a1)
    addiu $v0, $v0, 0x1000
    sw $v0, 0x70($a1)
    addu $v0, $v0, $v1
    sw $v0, 0x2C($a1)
    lw $v0, 0x30($a1)
    lhu $v1, 0x1E($a1)
    addu $v0, $v0, $a0
    addiu $v1, $v1, -0x200
    sw $v0, 0x30($a1)
    jr $ra
     sh $v1, 0x1E($a1)

# @routine snobo2 800AF868 PlaceRacingSled
# WHAT IT DOES: Puts a moogle on a sled on the course, ready to race the rider. With the clock there is none.
# HOW: It is not drawn until it starts, and stays when the rider has passed.
# Entry: the piece, the place with the angle its swaying begins at and how far it races. Exit: one more actor.
.section .text.PlaceRacingSled, "ax", @progbits
.globl PlaceRacingSled
PlaceRacingSled:
    addu $t1, $a1, $zero
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800AFA00
     addu $t3, $a0, $zero
    ori $t4, $zero, 0x2
    lhu $v0, 0x0($t1)
    ori $a1, $zero, 0x1F
    lui $at, %hi(D_800DFCB4)
    sh $v0, %lo(D_800DFCB4)($at)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(saucer_piece_places)
    addiu $v0, $v0, %lo(saucer_piece_places)
    addu $v1, $v1, $v0
    lh $v0, 0x2($t1)
    lw $a0, 0x0($v1)
    lui $a3, %hi(saucer_actors)
    addiu $a3, $a3, %lo(saucer_actors)
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFCBC)
    sw $v0, %lo(D_800DFCBC)($at)
    lh $v0, 0x4($t1)
    lw $a0, 0x4($v1)
    addiu $a2, $zero, -0x1
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFCC0)
    sw $v0, %lo(D_800DFCC0)($at)
    lh $v0, 0x6($t1)
    lw $v1, 0x8($v1)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFCC4)
    sw $v0, %lo(D_800DFCC4)($at)
.L800AF910:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $a3
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AF94C
     addiu $v0, $a0, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800AF95C
     addu $a2, $v1, $zero
.L800AF94C:
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800AF910
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AF95C:
    beq $a2, $zero, .L800AF9D8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_racing_sled_template)
    addiu $a3, $a3, %lo(saucer_racing_sled_template)
    addiu $t2, $a3, 0x40
    sb $t4, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800AF97C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t2, .L800AF97C
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $zero, 0x6C($a2)
    sw $zero, 0x70($a2)
    sw $zero, 0x74($a2)
    sw $zero, 0x78($a2)
    sh $zero, 0x84($a2)
    sh $zero, 0x86($a2)
    sh $zero, 0x88($a2)
    sh $zero, 0x8A($a2)
.L800AF9D8:
    lhu $v0, 0x8($t1)
    nop
    sh $v0, 0x84($a2)
    lh $v0, 0xA($t1)
    addiu $v1, $zero, -0x1
    sh $v1, 0x8A($a2)
    lw $v1, 0x30($a2)
    sll $v0, $v0, 12
    addu $v0, $v0, $v1
    sw $v0, 0x3C($a2)
.L800AFA00:
    jr $ra
     nop

# @routine snobo2 800AFA08 StartSledRacer
# WHAT IT DOES: Waits until the rider is 512 pixels away, then lets the moogle on its sled race with his speed.
# HOW: The distance is taken along the course only. From then on the moogle is seen and can be hit, within 64 pixels;
#      it starts with the rider's speed along the course.
# Entry: the actor. Exit: its movement and its next routine, once it starts.
.section .text.StartSledRacer, "ax", @progbits
.globl StartSledRacer
StartSledRacer:
    lw $v0, 0x30($a0)
    lui $v1, %hi(D_800DDE90)
    lw $v1, %lo(D_800DDE90)($v1)
    nop
    subu $v0, $v0, $v1
    lui $v1, 0x20
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800AFA4C
     ori $v1, $zero, 0x40
    sh $zero, 0x8A($a0)
    lui $v0, %hi(D_800DDEA0)
    lw $v0, %lo(D_800DDEA0)($v0)
    sh $v1, 0x14($a0)
    lui $v1, %hi(MoveSledRacer)
    addiu $v1, $v1, %lo(MoveSledRacer)
    sw $v1, 0x38($a0)
    sw $v0, 0x74($a0)
.L800AFA4C:
    jr $ra
     nop

# @routine snobo2 800AFA54 MoveSledRacer
# WHAT IT DOES: Lets a moogle on a sled race the rider.
# HOW: As a moogle on a snowboard does it in MoveSlopeRacer, but it sways faster and farther.
# Entry: the actor. Exit: its place, and its next routine at the goal or after a hit.
.section .text.MoveSledRacer, "ax", @progbits
.globl MoveSledRacer
MoveSledRacer:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800AFA88
     nop
    jal KnockOffSledMoogle
     nop
    j .L800AFBD0
     nop
.L800AFA88:
    lui $a0, %hi(D_800DDE90)
    lw $a0, %lo(D_800DDE90)($a0)
    lw $v0, 0x30($s0)
    lw $v1, 0x74($s0)
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800AFAA8
     addiu $s1, $v1, -0x400
    addiu $s1, $v1, 0x800
.L800AFAA8:
    slti $v0, $s1, 0x4000
    beq $v0, $zero, .L800AFAB8
     nop
    ori $s1, $zero, 0x4000
.L800AFAB8:
    lw $v0, 0x30($s0)
    addu $a2, $s1, $zero
    sw $s1, 0x74($s0)
    addu $s1, $v0, $s1
    lui $v0, %hi(D_800DDE78)
    lh $v0, %lo(D_800DDE78)($v0)
    nop
    slti $v0, $v0, 0x201
    bne $v0, $zero, .L800AFB20
     subu $v1, $a0, $s1
    lui $a1, 0x8
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800AFB10
     lui $v0, 0xFF00
    lui $v1, %hi(D_800DDEA0)
    lw $v1, %lo(D_800DDEA0)($v1)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800AFB20
     subu $s1, $a0, $a1
    j .L800AFB20
     sw $v1, 0x74($s0)
.L800AFB10:
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800AFB20
     lui $v0, 0x100
    addu $s1, $a0, $v0
.L800AFB20:
    lui $v0, 0xFFFF
    ori $v0, $v0, 0x4FBE
    lui $a0, 0x633C
    ori $a0, $a0, 0xB007
    sra $v1, $s1, 12
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v1, $v0, 2
    subu $v1, $v1, $v0
    mult $v1, $a0
    lui $a1, 0x1
    ori $a1, $a1, 0xA36
    lhu $v0, 0x84($s0)
    sra $v1, $v1, 31
    sw $s1, 0x30($s0)
    addiu $v0, $v0, 0x20
    sll $a0, $v0, 16
    sra $a0, $a0, 16
    sh $v0, 0x84($s0)
    mfhi $v0
    sra $v0, $v0, 15
    subu $v0, $v0, $v1
    addu $v0, $v0, $a1
    sll $v0, $v0, 12
    jal rcos
     sw $v0, 0x2C($s0)
    sll $v0, $v0, 5
    lw $a0, 0x28($s0)
    lw $v1, 0x3C($s0)
    addu $v0, $v0, $a0
    slt $v1, $v1, $s1
    beq $v1, $zero, .L800AFBD0
     sw $v0, 0x28($s0)
    lui $v0, %hi(LeaveSledRace)
    addiu $v0, $v0, %lo(LeaveSledRace)
    sh $zero, 0x86($s0)
    sw $v0, 0x38($s0)
.L800AFBD0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800AFBE8 LeaveSledRace
# WHAT IT DOES: Lets the moogle on its sled spin faster and faster at the end of the race, and throws it into the snow.
# HOW: A hit in this time is handled as for a moogle on a snowboard, so that a snowboard is left behind.
# Entry: the actor. Exit: its place and turn, and its next routine after 31 frames or a hit.
.section .text.LeaveSledRace, "ax", @progbits
.globl LeaveSledRace
LeaveSledRace:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800AFC74
     nop
    lw $v1, 0x7C($s0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    bgez $v0, .L800AFC24
     sh $zero, 0x14($s0)
    addiu $v0, $v0, 0x3
.L800AFC24:
    lw $v1, 0x80($s0)
    sra $v0, $v0, 2
    sw $v0, 0x6C($s0)
    lui $v0, 0xFFFE
    sw $v0, 0x70($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    bgez $v0, .L800AFC4C
     ori $a0, $zero, 0x3
    addiu $v0, $v0, 0x3
.L800AFC4C:
    sra $v0, $v0, 2
    sw $v0, 0x74($s0)
    lui $v0, %hi(ThrowSlopeBoarder)
    addiu $v0, $v0, %lo(ThrowSlopeBoarder)
    ori $a1, $zero, 0x135
    addu $a2, $zero, $zero
    jal PlaySnowboardSound
     sw $v0, 0x38($s0)
    j .L800AFD68
     nop
.L800AFC74:
    lhu $v0, 0x84($s0)
    nop
    addiu $v0, $v0, 0x10
    sll $a0, $v0, 16
    sra $a0, $a0, 16
    jal rcos
     sh $v0, 0x84($s0)
    lui $a1, 0xFFFF
    ori $a1, $a1, 0x4FBE
    lui $a3, 0x633C
    ori $a3, $a3, 0xB007
    lui $t0, 0x1
    ori $t0, $t0, 0xA36
    lw $a2, 0x30($s0)
    lw $v1, 0x74($s0)
    sll $v0, $v0, 3
    sh $zero, 0x24($s0)
    addu $a2, $a2, $v1
    sra $a0, $a2, 12
    addu $a0, $a0, $a1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $a1, $v1, 2
    subu $a1, $a1, $v1
    mult $a1, $a3
    lw $v1, 0x28($s0)
    lhu $a0, 0x88($s0)
    sra $a1, $a1, 31
    sw $a2, 0x30($s0)
    addu $v0, $v0, $v1
    sw $v0, 0x28($s0)
    lhu $v0, 0x20($s0)
    lhu $v1, 0x86($s0)
    addiu $a0, $a0, 0x8
    sh $a0, 0x88($s0)
    addu $a0, $a0, $v0
    addiu $v0, $v1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x1F
    sh $a0, 0x20($s0)
    sh $v0, 0x86($s0)
    mfhi $v0
    sra $v0, $v0, 15
    subu $v0, $v0, $a1
    addu $v0, $v0, $t0
    sll $v0, $v0, 12
    bne $v1, $zero, .L800AFD68
     sw $v0, 0x2C($s0)
    lui $v0, 0xFFFE
    sw $v0, 0x70($s0)
    lui $v0, %hi(ThrowSlopeMoogle)
    addiu $v0, $v0, %lo(ThrowSlopeMoogle)
    sh $zero, 0x14($s0)
    sw $v0, 0x38($s0)
.L800AFD68:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
