# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800B2E5C PlaceStoryPiece316IceRocks
# WHAT IT DOES: Puts two rocks of ice on piece 316 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with model 259, turned by 568 like all rocks of
#      ice, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece316IceRocks, "ax", @progbits
.globl PlaceStoryPiece316IceRocks
PlaceStoryPiece316IceRocks:
    beq $a1, $zero, .L800B30A8
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_316_ice_rocks)
    lw $v1, %lo(story_piece_316_ice_rocks)($v1)
    lui $a0, %hi(D_800DC2C8)
    lw $a0, %lo(D_800DC2C8)($a0)
    lui $a1, %hi(D_800DC2CC)
    lw $a1, %lo(D_800DC2CC)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B2EBC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B2EF8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B2F08
     addu $a2, $v1, $zero
.L800B2EF8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B2EBC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B2F08:
    beq $a2, $zero, .L800B2F88
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B2F2C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B2F2C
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
.L800B2F88:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DC2D0)
    lw $v1, %lo(D_800DC2D0)($v1)
    lui $a0, %hi(D_800DC2D4)
    lw $a0, %lo(D_800DC2D4)($a0)
    lui $a1, %hi(D_800DC2D8)
    lw $a1, %lo(D_800DC2D8)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B2FDC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B3018
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B3028
     addu $a2, $v1, $zero
.L800B3018:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B2FDC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B3028:
    beq $a2, $zero, .L800B30A8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B304C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B304C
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
.L800B30A8:
    jr $ra
     nop

# @routine snobo 800B30B0 PlaceStoryPiece326IceRocks
# WHAT IT DOES: Puts two rocks of ice on piece 326 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with model 259, turned by 568 like all rocks of
#      ice, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece326IceRocks, "ax", @progbits
.globl PlaceStoryPiece326IceRocks
PlaceStoryPiece326IceRocks:
    beq $a1, $zero, .L800B32FC
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_326_ice_rocks)
    lw $v1, %lo(story_piece_326_ice_rocks)($v1)
    lui $a0, %hi(D_800DC394)
    lw $a0, %lo(D_800DC394)($a0)
    lui $a1, %hi(D_800DC398)
    lw $a1, %lo(D_800DC398)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B3110:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B314C
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B315C
     addu $a2, $v1, $zero
.L800B314C:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B3110
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B315C:
    beq $a2, $zero, .L800B31DC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B3180:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B3180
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
.L800B31DC:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DC39C)
    lw $v1, %lo(D_800DC39C)($v1)
    lui $a0, %hi(D_800DC3A0)
    lw $a0, %lo(D_800DC3A0)($a0)
    lui $a1, %hi(D_800DC3A4)
    lw $a1, %lo(D_800DC3A4)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B3230:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B326C
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B327C
     addu $a2, $v1, $zero
.L800B326C:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B3230
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B327C:
    beq $a2, $zero, .L800B32FC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B32A0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B32A0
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
.L800B32FC:
    jr $ra
     nop

# @routine snobo 800B3304 PlaceStoryPiece327IceRocks
# WHAT IT DOES: Puts two rocks of ice on piece 327 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with model 259, turned by 568 like all rocks of
#      ice, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece327IceRocks, "ax", @progbits
.globl PlaceStoryPiece327IceRocks
PlaceStoryPiece327IceRocks:
    beq $a1, $zero, .L800B3550
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_327_ice_rocks)
    lw $v1, %lo(story_piece_327_ice_rocks)($v1)
    lui $a0, %hi(D_800DC3AC)
    lw $a0, %lo(D_800DC3AC)($a0)
    lui $a1, %hi(D_800DC3B0)
    lw $a1, %lo(D_800DC3B0)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B3364:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B33A0
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B33B0
     addu $a2, $v1, $zero
.L800B33A0:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B3364
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B33B0:
    beq $a2, $zero, .L800B3430
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B33D4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B33D4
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
.L800B3430:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DC3B4)
    lw $v1, %lo(D_800DC3B4)($v1)
    lui $a0, %hi(D_800DC3B8)
    lw $a0, %lo(D_800DC3B8)($a0)
    lui $a1, %hi(D_800DC3BC)
    lw $a1, %lo(D_800DC3BC)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B3484:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B34C0
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B34D0
     addu $a2, $v1, $zero
.L800B34C0:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B3484
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B34D0:
    beq $a2, $zero, .L800B3550
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B34F4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B34F4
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
.L800B3550:
    jr $ra
     nop

# @routine snobo 800B3558 PlaceStoryPiece329IceRocks
# WHAT IT DOES: Puts two rocks of ice on piece 329 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with model 259, turned by 568 like all rocks of
#      ice, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece329IceRocks, "ax", @progbits
.globl PlaceStoryPiece329IceRocks
PlaceStoryPiece329IceRocks:
    beq $a1, $zero, .L800B37A4
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_329_ice_rocks)
    lw $v1, %lo(story_piece_329_ice_rocks)($v1)
    lui $a0, %hi(D_800DC3C4)
    lw $a0, %lo(D_800DC3C4)($a0)
    lui $a1, %hi(D_800DC3C8)
    lw $a1, %lo(D_800DC3C8)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B35B8:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B35F4
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B3604
     addu $a2, $v1, $zero
.L800B35F4:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B35B8
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B3604:
    beq $a2, $zero, .L800B3684
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B3628:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B3628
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
.L800B3684:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DC3CC)
    lw $v1, %lo(D_800DC3CC)($v1)
    lui $a0, %hi(D_800DC3D0)
    lw $a0, %lo(D_800DC3D0)($a0)
    lui $a1, %hi(D_800DC3D4)
    lw $a1, %lo(D_800DC3D4)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B36D8:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B3714
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B3724
     addu $a2, $v1, $zero
.L800B3714:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B36D8
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B3724:
    beq $a2, $zero, .L800B37A4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B3748:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B3748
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
.L800B37A4:
    jr $ra
     nop

# @routine snobo 800B37AC PlaceStoryPiece331CrossingSnowball
# WHAT IT DOES: Puts a snowball that rolls across the way and two rocks of ice on piece 331 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: a snowball of kind 3, 128 pixels above its
#      place, which rolls towards smaller z for 152 frames at a time; two rocks with model 259, turned by 568 like
#      all rocks of ice, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece331CrossingSnowball, "ax", @progbits
.globl PlaceStoryPiece331CrossingSnowball
PlaceStoryPiece331CrossingSnowball:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800B3A24
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    sra $a0, $a0, 16
    lui $a2, %hi(story_piece_331_crossing_snowball)
    addiu $a2, $a2, %lo(story_piece_331_crossing_snowball)
    jal PlaceStoryCrossingBall
     ori $a1, $zero, 0x3
    addu $v0, $s0, $zero
    addu $t2, $v0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_331_ice_rocks)
    lw $v1, %lo(story_piece_331_ice_rocks)($v1)
    lui $a0, %hi(D_800DC3E8)
    lw $a0, %lo(D_800DC3E8)($a0)
    lui $a1, %hi(D_800DC3EC)
    lw $a1, %lo(D_800DC3EC)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B3834:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B3870
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B3880
     addu $a2, $v1, $zero
.L800B3870:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B3834
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B3880:
    beq $a2, $zero, .L800B3900
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B38A4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B38A4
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
.L800B3900:
    addu $t2, $s0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DC3F0)
    lw $v1, %lo(D_800DC3F0)($v1)
    lui $a0, %hi(D_800DC3F4)
    lw $a0, %lo(D_800DC3F4)($a0)
    lui $a1, %hi(D_800DC3F8)
    lw $a1, %lo(D_800DC3F8)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B3958:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B3994
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B39A4
     addu $a2, $v1, $zero
.L800B3994:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B3958
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B39A4:
    beq $a2, $zero, .L800B3A24
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B39C8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B39C8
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
.L800B3A24:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B3A38 PlaceStoryPiece338IceRocks
# WHAT IT DOES: Puts two rocks of ice on piece 338 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with model 259, turned by 568 like all rocks of
#      ice, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece338IceRocks, "ax", @progbits
.globl PlaceStoryPiece338IceRocks
PlaceStoryPiece338IceRocks:
    beq $a1, $zero, .L800B3C84
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_338_ice_rocks)
    lw $v1, %lo(story_piece_338_ice_rocks)($v1)
    lui $a0, %hi(D_800DC484)
    lw $a0, %lo(D_800DC484)($a0)
    lui $a1, %hi(D_800DC488)
    lw $a1, %lo(D_800DC488)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B3A98:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B3AD4
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B3AE4
     addu $a2, $v1, $zero
.L800B3AD4:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B3A98
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B3AE4:
    beq $a2, $zero, .L800B3B64
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B3B08:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B3B08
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
.L800B3B64:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DC48C)
    lw $v1, %lo(D_800DC48C)($v1)
    lui $a0, %hi(D_800DC490)
    lw $a0, %lo(D_800DC490)($a0)
    lui $a1, %hi(D_800DC494)
    lw $a1, %lo(D_800DC494)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B3BB8:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B3BF4
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B3C04
     addu $a2, $v1, $zero
.L800B3BF4:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B3BB8
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B3C04:
    beq $a2, $zero, .L800B3C84
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B3C28:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B3C28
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
.L800B3C84:
    jr $ra
     nop

# @routine snobo 800B3C8C PlaceStoryPiece340IceRocks
# WHAT IT DOES: Puts two rocks of ice on piece 340 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with model 259, turned by 568 like all rocks of
#      ice, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece340IceRocks, "ax", @progbits
.globl PlaceStoryPiece340IceRocks
PlaceStoryPiece340IceRocks:
    beq $a1, $zero, .L800B3ED8
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_340_ice_rocks)
    lw $v1, %lo(story_piece_340_ice_rocks)($v1)
    lui $a0, %hi(D_800DC49C)
    lw $a0, %lo(D_800DC49C)($a0)
    lui $a1, %hi(D_800DC4A0)
    lw $a1, %lo(D_800DC4A0)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B3CEC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B3D28
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B3D38
     addu $a2, $v1, $zero
.L800B3D28:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B3CEC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B3D38:
    beq $a2, $zero, .L800B3DB8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B3D5C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B3D5C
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
.L800B3DB8:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DC4A4)
    lw $v1, %lo(D_800DC4A4)($v1)
    lui $a0, %hi(D_800DC4A8)
    lw $a0, %lo(D_800DC4A8)($a0)
    lui $a1, %hi(D_800DC4AC)
    lw $a1, %lo(D_800DC4AC)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B3E0C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B3E48
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B3E58
     addu $a2, $v1, $zero
.L800B3E48:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B3E0C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B3E58:
    beq $a2, $zero, .L800B3ED8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B3E7C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B3E7C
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
.L800B3ED8:
    jr $ra
     nop

# @routine snobo 800B3EE0 PlaceStoryPiece342IceRock
# WHAT IT DOES: Puts a rock of ice and two snowballs that roll across the way on piece 342 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: a rock with model 259, turned by 568 like all
#      rocks of ice, at its one place; two snowballs of kinds 3 and 2, 128 pixels above their places. The first rolls
#      towards smaller z for 152 frames at a time, the second towards smaller x for 152 frames.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece342IceRock, "ax", @progbits
.globl PlaceStoryPiece342IceRock
PlaceStoryPiece342IceRock:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    beq $a1, $zero, .L800B404C
     sw $s1, 0x14($sp)
    addu $t2, $s0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_342_ice_rock)
    lw $v1, %lo(story_piece_342_ice_rock)($v1)
    lui $a0, %hi(D_800DC4B4)
    lw $a0, %lo(D_800DC4B4)($a0)
    lui $a1, %hi(D_800DC4B8)
    lw $a1, %lo(D_800DC4B8)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B3F50:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B3F8C
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B3F9C
     addu $a2, $v1, $zero
.L800B3F8C:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B3F50
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B3F9C:
    beq $a2, $zero, .L800B401C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B3FC0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B3FC0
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
.L800B401C:
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x3
    lui $s1, %hi(story_piece_342_crossing_snowballs)
    addiu $s1, $s1, %lo(story_piece_342_crossing_snowballs)
    jal PlaceStoryCrossingBall
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x2
    jal PlaceStoryCrossingBall
     addiu $a2, $s1, 0xC
.L800B404C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800B4064 PlaceStoryPiece344IceRocks
# WHAT IT DOES: Puts two rocks of ice on piece 344 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with model 259, turned by 568 like all rocks of
#      ice, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece344IceRocks, "ax", @progbits
.globl PlaceStoryPiece344IceRocks
PlaceStoryPiece344IceRocks:
    beq $a1, $zero, .L800B42B0
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_344_ice_rocks)
    lw $v1, %lo(story_piece_344_ice_rocks)($v1)
    lui $a0, %hi(D_800DC4D8)
    lw $a0, %lo(D_800DC4D8)($a0)
    lui $a1, %hi(D_800DC4DC)
    lw $a1, %lo(D_800DC4DC)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B40C4:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B4100
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B4110
     addu $a2, $v1, $zero
.L800B4100:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B40C4
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B4110:
    beq $a2, $zero, .L800B4190
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B4134:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B4134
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
.L800B4190:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DC4E0)
    lw $v1, %lo(D_800DC4E0)($v1)
    lui $a0, %hi(D_800DC4E4)
    lw $a0, %lo(D_800DC4E4)($a0)
    lui $a1, %hi(D_800DC4E8)
    lw $a1, %lo(D_800DC4E8)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B41E4:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B4220
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B4230
     addu $a2, $v1, $zero
.L800B4220:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B41E4
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B4230:
    beq $a2, $zero, .L800B42B0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B4254:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B4254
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
.L800B42B0:
    jr $ra
     nop

# @routine snobo 800B42B8 PlaceStoryPiece346IceRocks
# WHAT IT DOES: Puts two rocks of ice on piece 346 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with model 259, turned by 568 like all rocks of
#      ice, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece346IceRocks, "ax", @progbits
.globl PlaceStoryPiece346IceRocks
PlaceStoryPiece346IceRocks:
    beq $a1, $zero, .L800B4504
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_346_ice_rocks)
    lw $v1, %lo(story_piece_346_ice_rocks)($v1)
    lui $a0, %hi(D_800DC4F0)
    lw $a0, %lo(D_800DC4F0)($a0)
    lui $a1, %hi(D_800DC4F4)
    lw $a1, %lo(D_800DC4F4)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B4318:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B4354
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B4364
     addu $a2, $v1, $zero
.L800B4354:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B4318
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B4364:
    beq $a2, $zero, .L800B43E4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B4388:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B4388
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
.L800B43E4:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DC4F8)
    lw $v1, %lo(D_800DC4F8)($v1)
    lui $a0, %hi(D_800DC4FC)
    lw $a0, %lo(D_800DC4FC)($a0)
    lui $a1, %hi(D_800DC500)
    lw $a1, %lo(D_800DC500)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800B4438:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B4474
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B4484
     addu $a2, $v1, $zero
.L800B4474:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B4438
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B4484:
    beq $a2, $zero, .L800B4504
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B44A8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B44A8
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
.L800B4504:
    jr $ra
     nop

# @routine snobo 800BD678 PlaceStoryPiece317IceRock
# WHAT IT DOES: Puts a rock of ice on piece 317 of the course.
# HOW: Only when the piece is drawn for the first time: a rock with model 259, turned by 568 like all rocks of ice,
#      at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece317IceRock, "ax", @progbits
.globl PlaceStoryPiece317IceRock
PlaceStoryPiece317IceRock:
    beq $a1, $zero, .L800BD7A0
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_317_ice_rock)
    lw $v1, %lo(story_piece_317_ice_rock)($v1)
    lui $a0, %hi(D_800DC2E0)
    lw $a0, %lo(D_800DC2E0)($a0)
    lui $a1, %hi(D_800DC2E4)
    lw $a1, %lo(D_800DC2E4)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800BD6D4:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BD710
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BD720
     addu $a2, $v1, $zero
.L800BD710:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BD6D4
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BD720:
    beq $a2, $zero, .L800BD7A0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BD744:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BD744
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
.L800BD7A0:
    jr $ra
     nop

# @routine snobo 800BD7A8 PlaceStoryPiece318CrossingSnowball
# WHAT IT DOES: Puts a snowball that rolls across the way and a rock of ice on piece 318 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: a snowball of kind 0, 128 pixels above its
#      place, which rolls towards smaller x for 128 frames at a time; a rock with model 259, turned by 568 like all
#      rocks of ice, at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece318CrossingSnowball, "ax", @progbits
.globl PlaceStoryPiece318CrossingSnowball
PlaceStoryPiece318CrossingSnowball:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800BD8F4
     sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    lui $a2, %hi(story_piece_318_crossing_snowball)
    addiu $a2, $a2, %lo(story_piece_318_crossing_snowball)
    jal PlaceStoryCrossingBall
     addu $a1, $zero, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_318_ice_rock)
    lw $v1, %lo(story_piece_318_ice_rock)($v1)
    lui $a0, %hi(D_800DC2EC)
    lw $a0, %lo(D_800DC2EC)($a0)
    lui $a1, %hi(D_800DC2F0)
    lw $a1, %lo(D_800DC2F0)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800BD828:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BD864
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BD874
     addu $a2, $v1, $zero
.L800BD864:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BD828
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BD874:
    beq $a2, $zero, .L800BD8F4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $s0, 0x2($a2)
.L800BD898:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BD898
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
.L800BD8F4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BD908 PlaceStoryPiece319IceRock
# WHAT IT DOES: Puts a rock of ice and a snowball that rolls across the way on piece 319 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: a rock with model 259, turned by 568 like all
#      rocks of ice, at its one place; a snowball of kind 1, 128 pixels above its place, which rolls towards smaller
#      z for 128 frames at a time.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece319IceRock, "ax", @progbits
.globl PlaceStoryPiece319IceRock
PlaceStoryPiece319IceRock:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800BDA54
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_319_ice_rock)
    lw $v1, %lo(story_piece_319_ice_rock)($v1)
    lui $a0, %hi(D_800DC304)
    lw $a0, %lo(D_800DC304)($a0)
    lui $a1, %hi(D_800DC308)
    lw $a1, %lo(D_800DC308)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800BD970:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BD9AC
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BD9BC
     addu $a2, $v1, $zero
.L800BD9AC:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BD970
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BD9BC:
    beq $a2, $zero, .L800BDA3C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BD9E0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BD9E0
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
.L800BDA3C:
    sll $a0, $t2, 16
    sra $a0, $a0, 16
    lui $a2, %hi(story_piece_319_crossing_snowball)
    addiu $a2, $a2, %lo(story_piece_319_crossing_snowball)
    jal PlaceStoryCrossingBall
     ori $a1, $zero, 0x1
.L800BDA54:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BDA64 PlaceStoryPiece320IceRock
# WHAT IT DOES: Puts a rock of ice and a snowball that rolls across the way on piece 320 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: a rock with model 259, turned by 568 like all
#      rocks of ice, at its one place; a snowball of kind 0, 128 pixels above its place, which rolls towards smaller
#      x for 128 frames at a time.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece320IceRock, "ax", @progbits
.globl PlaceStoryPiece320IceRock
PlaceStoryPiece320IceRock:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800BDBB0
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_320_ice_rock)
    lw $v1, %lo(story_piece_320_ice_rock)($v1)
    lui $a0, %hi(D_800DC31C)
    lw $a0, %lo(D_800DC31C)($a0)
    lui $a1, %hi(D_800DC320)
    lw $a1, %lo(D_800DC320)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800BDACC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BDB08
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BDB18
     addu $a2, $v1, $zero
.L800BDB08:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BDACC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BDB18:
    beq $a2, $zero, .L800BDB98
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BDB3C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BDB3C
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
.L800BDB98:
    sll $a0, $t2, 16
    sra $a0, $a0, 16
    lui $a2, %hi(story_piece_320_crossing_snowball)
    addiu $a2, $a2, %lo(story_piece_320_crossing_snowball)
    jal PlaceStoryCrossingBall
     addu $a1, $zero, $zero
.L800BDBB0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BDBC0 PlaceStoryPiece321IceRock
# WHAT IT DOES: Puts a rock of ice and a snowball that rolls across the way on piece 321 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: a rock with model 259, turned by 568 like all
#      rocks of ice, at its one place; a snowball of kind 1, 128 pixels above its place, which rolls towards smaller
#      z for 128 frames at a time.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece321IceRock, "ax", @progbits
.globl PlaceStoryPiece321IceRock
PlaceStoryPiece321IceRock:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800BDD0C
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_321_ice_rock)
    lw $v1, %lo(story_piece_321_ice_rock)($v1)
    lui $a0, %hi(D_800DC334)
    lw $a0, %lo(D_800DC334)($a0)
    lui $a1, %hi(D_800DC338)
    lw $a1, %lo(D_800DC338)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800BDC28:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BDC64
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BDC74
     addu $a2, $v1, $zero
.L800BDC64:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BDC28
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BDC74:
    beq $a2, $zero, .L800BDCF4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BDC98:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BDC98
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
.L800BDCF4:
    sll $a0, $t2, 16
    sra $a0, $a0, 16
    lui $a2, %hi(story_piece_321_crossing_snowball)
    addiu $a2, $a2, %lo(story_piece_321_crossing_snowball)
    jal PlaceStoryCrossingBall
     ori $a1, $zero, 0x1
.L800BDD0C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BDD1C PlaceStoryPiece322IceRock
# WHAT IT DOES: Puts a rock of ice and a snowball that rolls across the way on piece 322 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: a rock with model 259, turned by 568 like all
#      rocks of ice, at its one place; a snowball of kind 0, 128 pixels above its place, which rolls towards smaller
#      x for 128 frames at a time.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece322IceRock, "ax", @progbits
.globl PlaceStoryPiece322IceRock
PlaceStoryPiece322IceRock:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800BDE68
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_322_ice_rock)
    lw $v1, %lo(story_piece_322_ice_rock)($v1)
    lui $a0, %hi(D_800DC34C)
    lw $a0, %lo(D_800DC34C)($a0)
    lui $a1, %hi(D_800DC350)
    lw $a1, %lo(D_800DC350)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800BDD84:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BDDC0
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BDDD0
     addu $a2, $v1, $zero
.L800BDDC0:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BDD84
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BDDD0:
    beq $a2, $zero, .L800BDE50
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BDDF4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BDDF4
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
.L800BDE50:
    sll $a0, $t2, 16
    sra $a0, $a0, 16
    lui $a2, %hi(story_piece_322_crossing_snowball)
    addiu $a2, $a2, %lo(story_piece_322_crossing_snowball)
    jal PlaceStoryCrossingBall
     addu $a1, $zero, $zero
.L800BDE68:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BDE78 PlaceStoryPiece323IceRock
# WHAT IT DOES: Puts a rock of ice and a snowball that rolls across the way on piece 323 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: a rock with model 259, turned by 568 like all
#      rocks of ice, at its one place; a snowball of kind 1, 128 pixels above its place, which rolls towards smaller
#      z for 128 frames at a time.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece323IceRock, "ax", @progbits
.globl PlaceStoryPiece323IceRock
PlaceStoryPiece323IceRock:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800BDFC4
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_323_ice_rock)
    lw $v1, %lo(story_piece_323_ice_rock)($v1)
    lui $a0, %hi(D_800DC364)
    lw $a0, %lo(D_800DC364)($a0)
    lui $a1, %hi(D_800DC368)
    lw $a1, %lo(D_800DC368)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800BDEE0:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BDF1C
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BDF2C
     addu $a2, $v1, $zero
.L800BDF1C:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BDEE0
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BDF2C:
    beq $a2, $zero, .L800BDFAC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BDF50:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BDF50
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
.L800BDFAC:
    sll $a0, $t2, 16
    sra $a0, $a0, 16
    lui $a2, %hi(story_piece_323_crossing_snowball)
    addiu $a2, $a2, %lo(story_piece_323_crossing_snowball)
    jal PlaceStoryCrossingBall
     ori $a1, $zero, 0x1
.L800BDFC4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BDFD4 PlaceStoryPiece324CrossingSnowball
# WHAT IT DOES: Puts a snowball that rolls across the way on piece 324 of the course.
# HOW: Only when the piece is drawn for the first time: a snowball of kind 0, 128 pixels above its place, which rolls
#      towards smaller x for 128 frames at a time.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece324CrossingSnowball, "ax", @progbits
.globl PlaceStoryPiece324CrossingSnowball
PlaceStoryPiece324CrossingSnowball:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800BDFF8
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    lui $a2, %hi(story_piece_324_crossing_snowball)
    addiu $a2, $a2, %lo(story_piece_324_crossing_snowball)
    jal PlaceStoryCrossingBall
     addu $a1, $zero, $zero
.L800BDFF8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BE008 PlaceStoryPiece325IceRock
# WHAT IT DOES: Puts a rock of ice on piece 325 of the course.
# HOW: Only when the piece is drawn for the first time: a rock with model 259, turned by 568 like all rocks of ice,
#      at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece325IceRock, "ax", @progbits
.globl PlaceStoryPiece325IceRock
PlaceStoryPiece325IceRock:
    beq $a1, $zero, .L800BE130
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_325_ice_rock)
    lw $v1, %lo(story_piece_325_ice_rock)($v1)
    lui $a0, %hi(D_800DC388)
    lw $a0, %lo(D_800DC388)($a0)
    lui $a1, %hi(D_800DC38C)
    lw $a1, %lo(D_800DC38C)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800BE064:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BE0A0
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BE0B0
     addu $a2, $v1, $zero
.L800BE0A0:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BE064
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BE0B0:
    beq $a2, $zero, .L800BE130
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BE0D4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BE0D4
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
.L800BE130:
    jr $ra
     nop

# @routine snobo 800BE138 PlaceStoryPiece330CrossingSnowball
# WHAT IT DOES: Puts a snowball that rolls across the way on piece 330 of the course.
# HOW: Only when the piece is drawn for the first time: a snowball of kind 2, 128 pixels above its place, which rolls
#      towards smaller x for 152 frames at a time.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece330CrossingSnowball, "ax", @progbits
.globl PlaceStoryPiece330CrossingSnowball
PlaceStoryPiece330CrossingSnowball:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800BE15C
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    lui $a2, %hi(story_piece_330_crossing_snowball)
    addiu $a2, $a2, %lo(story_piece_330_crossing_snowball)
    jal PlaceStoryCrossingBall
     ori $a1, $zero, 0x2
.L800BE15C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BE16C PlaceStoryPiece332CrossingSnowballs
# WHAT IT DOES: Puts two snowballs that roll across the way on piece 332 of the course.
# HOW: Only when the piece is drawn for the first time: two snowballs of kinds 3 and 0, 128 pixels above their
#      places. The first rolls towards smaller z for 152 frames at a time, the second towards smaller x for 128
#      frames.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece332CrossingSnowballs, "ax", @progbits
.globl PlaceStoryPiece332CrossingSnowballs
PlaceStoryPiece332CrossingSnowballs:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BE1B0
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x3
    lui $s1, %hi(story_piece_332_crossing_snowballs)
    addiu $s1, $s1, %lo(story_piece_332_crossing_snowballs)
    jal PlaceStoryCrossingBall
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    jal PlaceStoryCrossingBall
     addiu $a2, $s1, 0xC
.L800BE1B0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BE1C8 PlaceStoryPiece333IceRock
# WHAT IT DOES: Puts a rock of ice on piece 333 of the course.
# HOW: Only when the piece is drawn for the first time: a rock with model 259, turned by 568 like all rocks of ice,
#      at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece333IceRock, "ax", @progbits
.globl PlaceStoryPiece333IceRock
PlaceStoryPiece333IceRock:
    beq $a1, $zero, .L800BE2F0
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_333_ice_rock)
    lw $v1, %lo(story_piece_333_ice_rock)($v1)
    lui $a0, %hi(D_800DC424)
    lw $a0, %lo(D_800DC424)($a0)
    lui $a1, %hi(D_800DC428)
    lw $a1, %lo(D_800DC428)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800BE224:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BE260
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BE270
     addu $a2, $v1, $zero
.L800BE260:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BE224
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BE270:
    beq $a2, $zero, .L800BE2F0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BE294:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BE294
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
.L800BE2F0:
    jr $ra
     nop

# @routine snobo 800BE2F8 PlaceStoryPiece334CrossingSnowball
# WHAT IT DOES: Puts a snowball that rolls across the way and a rock of ice on piece 334 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: a snowball of kind 1, 128 pixels above its
#      place, which rolls towards smaller z for 128 frames at a time; a rock with model 259, turned by 568 like all
#      rocks of ice, at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece334CrossingSnowball, "ax", @progbits
.globl PlaceStoryPiece334CrossingSnowball
PlaceStoryPiece334CrossingSnowball:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a1, $zero, .L800BE444
     sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    lui $a2, %hi(story_piece_334_crossing_snowball)
    addiu $a2, $a2, %lo(story_piece_334_crossing_snowball)
    jal PlaceStoryCrossingBall
     ori $a1, $zero, 0x1
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_334_ice_rock)
    lw $v1, %lo(story_piece_334_ice_rock)($v1)
    lui $a0, %hi(D_800DC430)
    lw $a0, %lo(D_800DC430)($a0)
    lui $a1, %hi(D_800DC434)
    lw $a1, %lo(D_800DC434)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800BE378:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BE3B4
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BE3C4
     addu $a2, $v1, $zero
.L800BE3B4:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BE378
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BE3C4:
    beq $a2, $zero, .L800BE444
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $s0, 0x2($a2)
.L800BE3E8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BE3E8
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
.L800BE444:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BE458 PlaceStoryPiece335IceRock
# WHAT IT DOES: Puts a rock of ice and a snowball that rolls across the way on piece 335 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: a rock with model 259, turned by 568 like all
#      rocks of ice, at its one place; a snowball of kind 0, 128 pixels above its place, which rolls towards smaller
#      x for 128 frames at a time.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece335IceRock, "ax", @progbits
.globl PlaceStoryPiece335IceRock
PlaceStoryPiece335IceRock:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800BE5A4
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_335_ice_rock)
    lw $v1, %lo(story_piece_335_ice_rock)($v1)
    lui $a0, %hi(D_800DC454)
    lw $a0, %lo(D_800DC454)($a0)
    lui $a1, %hi(D_800DC458)
    lw $a1, %lo(D_800DC458)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800BE4C0:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BE4FC
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BE50C
     addu $a2, $v1, $zero
.L800BE4FC:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BE4C0
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BE50C:
    beq $a2, $zero, .L800BE58C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BE530:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BE530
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
.L800BE58C:
    sll $a0, $t2, 16
    sra $a0, $a0, 16
    lui $a2, %hi(story_piece_335_crossing_snowball)
    addiu $a2, $a2, %lo(story_piece_335_crossing_snowball)
    jal PlaceStoryCrossingBall
     addu $a1, $zero, $zero
.L800BE5A4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BE5B4 PlaceStoryPiece336CrossingSnowballs
# WHAT IT DOES: Puts two snowballs that roll across the way on piece 336 of the course.
# HOW: Only when the piece is drawn for the first time: two snowballs of kinds 2 and 1, 128 pixels above their
#      places. The first rolls towards smaller x for 152 frames at a time, the second towards smaller z for 128
#      frames.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece336CrossingSnowballs, "ax", @progbits
.globl PlaceStoryPiece336CrossingSnowballs
PlaceStoryPiece336CrossingSnowballs:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BE5F8
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x2
    lui $s1, %hi(story_piece_336_crossing_snowballs)
    addiu $s1, $s1, %lo(story_piece_336_crossing_snowballs)
    jal PlaceStoryCrossingBall
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x1
    jal PlaceStoryCrossingBall
     addiu $a2, $s1, 0xC
.L800BE5F8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BE610 PlaceStoryPiece337IceRock
# WHAT IT DOES: Puts a rock of ice on piece 337 of the course.
# HOW: Only when the piece is drawn for the first time: a rock with model 259, turned by 568 like all rocks of ice,
#      at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece337IceRock, "ax", @progbits
.globl PlaceStoryPiece337IceRock
PlaceStoryPiece337IceRock:
    beq $a1, $zero, .L800BE738
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_337_ice_rock)
    lw $v1, %lo(story_piece_337_ice_rock)($v1)
    lui $a0, %hi(D_800DC478)
    lw $a0, %lo(D_800DC478)($a0)
    lui $a1, %hi(D_800DC47C)
    lw $a1, %lo(D_800DC47C)($a1)
    ori $v0, $zero, 0x238
    lui $at, %hi(D_800DBCAC)
    sh $v0, %lo(D_800DBCAC)($at)
    lui $at, %hi(D_800DBCB4)
    sw $v1, %lo(D_800DBCB4)($at)
    lui $at, %hi(D_800DBCB8)
    sw $a0, %lo(D_800DBCB8)($at)
    lui $at, %hi(D_800DBCBC)
    sw $a1, %lo(D_800DBCBC)($at)
.L800BE66C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BE6A8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BE6B8
     addu $a2, $v1, $zero
.L800BE6A8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BE66C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BE6B8:
    beq $a2, $zero, .L800BE738
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_ice_rock_template)
    addiu $a3, $a3, %lo(story_ice_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BE6DC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BE6DC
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
.L800BE738:
    jr $ra
     nop
