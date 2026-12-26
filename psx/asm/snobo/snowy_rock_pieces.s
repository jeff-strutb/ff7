# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800B9928 PlaceStoryPiece465SnowyRocks
# WHAT IT DOES: Puts two rocks with snow on them on piece 465 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with models 258 and 257, turned by 3584 like all
#      rocks with snow, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece465SnowyRocks, "ax", @progbits
.globl PlaceStoryPiece465SnowyRocks
PlaceStoryPiece465SnowyRocks:
    beq $a1, $zero, .L800B9B8C
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_465_snowy_rocks)
    lw $v1, %lo(story_piece_465_snowy_rocks)($v1)
    lui $a0, %hi(D_800DC944)
    lw $a0, %lo(D_800DC944)($a0)
    lui $a1, %hi(D_800DC948)
    lw $a1, %lo(D_800DC948)($a1)
    ori $v0, $zero, 0x102
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800B9994:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B99D0
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B99E0
     addu $a2, $v1, $zero
.L800B99D0:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B9994
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B99E0:
    beq $a2, $zero, .L800B9A60
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B9A04:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B9A04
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
.L800B9A60:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DC94C)
    lw $v1, %lo(D_800DC94C)($v1)
    lui $a0, %hi(D_800DC950)
    lw $a0, %lo(D_800DC950)($a0)
    lui $a1, %hi(D_800DC954)
    lw $a1, %lo(D_800DC954)($a1)
    ori $v0, $zero, 0x101
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800B9AC0:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B9AFC
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B9B0C
     addu $a2, $v1, $zero
.L800B9AFC:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B9AC0
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B9B0C:
    beq $a2, $zero, .L800B9B8C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B9B30:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B9B30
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
.L800B9B8C:
    jr $ra
     nop

# @routine snobo 800B9B94 PlaceStoryPiece467SnowyRocks
# WHAT IT DOES: Puts two rocks with snow on them on piece 467 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with models 257 and 258, turned by 3584 like all
#      rocks with snow, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece467SnowyRocks, "ax", @progbits
.globl PlaceStoryPiece467SnowyRocks
PlaceStoryPiece467SnowyRocks:
    beq $a1, $zero, .L800B9DF8
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_467_snowy_rocks)
    lw $v1, %lo(story_piece_467_snowy_rocks)($v1)
    lui $a0, %hi(D_800DC95C)
    lw $a0, %lo(D_800DC95C)($a0)
    lui $a1, %hi(D_800DC960)
    lw $a1, %lo(D_800DC960)($a1)
    ori $v0, $zero, 0x101
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800B9C00:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B9C3C
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B9C4C
     addu $a2, $v1, $zero
.L800B9C3C:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B9C00
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B9C4C:
    beq $a2, $zero, .L800B9CCC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B9C70:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B9C70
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
.L800B9CCC:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DC964)
    lw $v1, %lo(D_800DC964)($v1)
    lui $a0, %hi(D_800DC968)
    lw $a0, %lo(D_800DC968)($a0)
    lui $a1, %hi(D_800DC96C)
    lw $a1, %lo(D_800DC96C)($a1)
    ori $v0, $zero, 0x102
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800B9D2C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B9D68
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B9D78
     addu $a2, $v1, $zero
.L800B9D68:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B9D2C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B9D78:
    beq $a2, $zero, .L800B9DF8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B9D9C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B9D9C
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
.L800B9DF8:
    jr $ra
     nop

# @routine snobo 800B9E00 PlaceStoryPiece469SnowyRocks
# WHAT IT DOES: Puts two rocks with snow on them on piece 469 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with models 257 and 258, turned by 3584 like all
#      rocks with snow, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece469SnowyRocks, "ax", @progbits
.globl PlaceStoryPiece469SnowyRocks
PlaceStoryPiece469SnowyRocks:
    beq $a1, $zero, .L800BA064
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_469_snowy_rocks)
    lw $v1, %lo(story_piece_469_snowy_rocks)($v1)
    lui $a0, %hi(D_800DC98C)
    lw $a0, %lo(D_800DC98C)($a0)
    lui $a1, %hi(D_800DC990)
    lw $a1, %lo(D_800DC990)($a1)
    ori $v0, $zero, 0x101
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800B9E6C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B9EA8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B9EB8
     addu $a2, $v1, $zero
.L800B9EA8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B9E6C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B9EB8:
    beq $a2, $zero, .L800B9F38
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B9EDC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B9EDC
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
.L800B9F38:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DC994)
    lw $v1, %lo(D_800DC994)($v1)
    lui $a0, %hi(D_800DC998)
    lw $a0, %lo(D_800DC998)($a0)
    lui $a1, %hi(D_800DC99C)
    lw $a1, %lo(D_800DC99C)($a1)
    ori $v0, $zero, 0x102
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800B9F98:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B9FD4
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B9FE4
     addu $a2, $v1, $zero
.L800B9FD4:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B9F98
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B9FE4:
    beq $a2, $zero, .L800BA064
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BA008:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BA008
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
.L800BA064:
    jr $ra
     nop

# @routine snobo 800BA06C PlaceStoryPiece473SnowyRocks
# WHAT IT DOES: Puts two rocks with snow on them on piece 473 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with model 257, turned by 3584 like all rocks with
#      snow, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece473SnowyRocks, "ax", @progbits
.globl PlaceStoryPiece473SnowyRocks
PlaceStoryPiece473SnowyRocks:
    beq $a1, $zero, .L800BA2D0
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_473_snowy_rocks)
    lw $v1, %lo(story_piece_473_snowy_rocks)($v1)
    lui $a0, %hi(D_800DC9BC)
    lw $a0, %lo(D_800DC9BC)($a0)
    lui $a1, %hi(D_800DC9C0)
    lw $a1, %lo(D_800DC9C0)($a1)
    ori $v0, $zero, 0x101
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800BA0D8:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BA114
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BA124
     addu $a2, $v1, $zero
.L800BA114:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BA0D8
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BA124:
    beq $a2, $zero, .L800BA1A4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BA148:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BA148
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
.L800BA1A4:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DC9C4)
    lw $v1, %lo(D_800DC9C4)($v1)
    lui $a0, %hi(D_800DC9C8)
    lw $a0, %lo(D_800DC9C8)($a0)
    lui $a1, %hi(D_800DC9CC)
    lw $a1, %lo(D_800DC9CC)($a1)
    ori $v0, $zero, 0x101
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800BA204:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BA240
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BA250
     addu $a2, $v1, $zero
.L800BA240:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BA204
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BA250:
    beq $a2, $zero, .L800BA2D0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BA274:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BA274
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
.L800BA2D0:
    jr $ra
     nop

# @routine snobo 800BA2D8 PlaceStoryPiece474SnowyRocks
# WHAT IT DOES: Puts two rocks with snow on them on piece 474 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with models 257 and 258, turned by 3584 like all
#      rocks with snow, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece474SnowyRocks, "ax", @progbits
.globl PlaceStoryPiece474SnowyRocks
PlaceStoryPiece474SnowyRocks:
    beq $a1, $zero, .L800BA53C
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_474_snowy_rocks)
    lw $v1, %lo(story_piece_474_snowy_rocks)($v1)
    lui $a0, %hi(D_800DC9D4)
    lw $a0, %lo(D_800DC9D4)($a0)
    lui $a1, %hi(D_800DC9D8)
    lw $a1, %lo(D_800DC9D8)($a1)
    ori $v0, $zero, 0x101
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800BA344:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BA380
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BA390
     addu $a2, $v1, $zero
.L800BA380:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BA344
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BA390:
    beq $a2, $zero, .L800BA410
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BA3B4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BA3B4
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
.L800BA410:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DC9DC)
    lw $v1, %lo(D_800DC9DC)($v1)
    lui $a0, %hi(D_800DC9E0)
    lw $a0, %lo(D_800DC9E0)($a0)
    lui $a1, %hi(D_800DC9E4)
    lw $a1, %lo(D_800DC9E4)($a1)
    ori $v0, $zero, 0x102
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800BA470:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BA4AC
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BA4BC
     addu $a2, $v1, $zero
.L800BA4AC:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BA470
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BA4BC:
    beq $a2, $zero, .L800BA53C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BA4E0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BA4E0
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
.L800BA53C:
    jr $ra
     nop

# @routine snobo 800BA544 PlaceStoryPiece475SnowyRocks
# WHAT IT DOES: Puts two rocks with snow on them on piece 475 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with model 258, turned by 3584 like all rocks with
#      snow, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece475SnowyRocks, "ax", @progbits
.globl PlaceStoryPiece475SnowyRocks
PlaceStoryPiece475SnowyRocks:
    beq $a1, $zero, .L800BA7A8
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_475_snowy_rocks)
    lw $v1, %lo(story_piece_475_snowy_rocks)($v1)
    lui $a0, %hi(D_800DC9EC)
    lw $a0, %lo(D_800DC9EC)($a0)
    lui $a1, %hi(D_800DC9F0)
    lw $a1, %lo(D_800DC9F0)($a1)
    ori $v0, $zero, 0x102
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800BA5B0:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BA5EC
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BA5FC
     addu $a2, $v1, $zero
.L800BA5EC:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BA5B0
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BA5FC:
    beq $a2, $zero, .L800BA67C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BA620:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BA620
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
.L800BA67C:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DC9F4)
    lw $v1, %lo(D_800DC9F4)($v1)
    lui $a0, %hi(D_800DC9F8)
    lw $a0, %lo(D_800DC9F8)($a0)
    lui $a1, %hi(D_800DC9FC)
    lw $a1, %lo(D_800DC9FC)($a1)
    ori $v0, $zero, 0x102
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800BA6DC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BA718
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BA728
     addu $a2, $v1, $zero
.L800BA718:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BA6DC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BA728:
    beq $a2, $zero, .L800BA7A8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BA74C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BA74C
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
.L800BA7A8:
    jr $ra
     nop

# @routine snobo 800BA7B0 PlaceStoryPiece479SnowyRocks
# WHAT IT DOES: Puts two rocks with snow on them on piece 479 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with models 257 and 258, turned by 3584 like all
#      rocks with snow, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece479SnowyRocks, "ax", @progbits
.globl PlaceStoryPiece479SnowyRocks
PlaceStoryPiece479SnowyRocks:
    beq $a1, $zero, .L800BAA14
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_479_snowy_rocks)
    lw $v1, %lo(story_piece_479_snowy_rocks)($v1)
    lui $a0, %hi(D_800DCA1C)
    lw $a0, %lo(D_800DCA1C)($a0)
    lui $a1, %hi(D_800DCA20)
    lw $a1, %lo(D_800DCA20)($a1)
    ori $v0, $zero, 0x101
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800BA81C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BA858
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BA868
     addu $a2, $v1, $zero
.L800BA858:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BA81C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BA868:
    beq $a2, $zero, .L800BA8E8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BA88C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BA88C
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
.L800BA8E8:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DCA24)
    lw $v1, %lo(D_800DCA24)($v1)
    lui $a0, %hi(D_800DCA28)
    lw $a0, %lo(D_800DCA28)($a0)
    lui $a1, %hi(D_800DCA2C)
    lw $a1, %lo(D_800DCA2C)($a1)
    ori $v0, $zero, 0x102
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800BA948:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BA984
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BA994
     addu $a2, $v1, $zero
.L800BA984:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BA948
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BA994:
    beq $a2, $zero, .L800BAA14
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BA9B8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BA9B8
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
.L800BAA14:
    jr $ra
     nop

# @routine snobo 800BAA1C PlaceStoryPiece480SnowyRocks
# WHAT IT DOES: Puts two rocks with snow on them on piece 480 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with models 257 and 258, turned by 3584 like all
#      rocks with snow, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece480SnowyRocks, "ax", @progbits
.globl PlaceStoryPiece480SnowyRocks
PlaceStoryPiece480SnowyRocks:
    beq $a1, $zero, .L800BAC80
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_480_snowy_rocks)
    lw $v1, %lo(story_piece_480_snowy_rocks)($v1)
    lui $a0, %hi(D_800DCA34)
    lw $a0, %lo(D_800DCA34)($a0)
    lui $a1, %hi(D_800DCA38)
    lw $a1, %lo(D_800DCA38)($a1)
    ori $v0, $zero, 0x101
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800BAA88:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BAAC4
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BAAD4
     addu $a2, $v1, $zero
.L800BAAC4:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BAA88
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BAAD4:
    beq $a2, $zero, .L800BAB54
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BAAF8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BAAF8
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
.L800BAB54:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DCA3C)
    lw $v1, %lo(D_800DCA3C)($v1)
    lui $a0, %hi(D_800DCA40)
    lw $a0, %lo(D_800DCA40)($a0)
    lui $a1, %hi(D_800DCA44)
    lw $a1, %lo(D_800DCA44)($a1)
    ori $v0, $zero, 0x102
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800BABB4:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BABF0
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BAC00
     addu $a2, $v1, $zero
.L800BABF0:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BABB4
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BAC00:
    beq $a2, $zero, .L800BAC80
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BAC24:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BAC24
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
.L800BAC80:
    jr $ra
     nop

# @routine snobo 800BAC88 PlaceStoryPiece485BouncingSnowball
# WHAT IT DOES: Puts a snowball that bounces down the slope and two rocks with snow on them on piece 485 of the
#      course.
# HOW: Only when the piece is drawn for the first time, in this order: a snowball of kind 2, turned by 1536 (4096 is
#      a full turn), 1024 pixels above its place; two rocks with models 258 and 257, turned by 3584 like all rocks
#      with snow, at the two places of a table. The snowball comes from the side of larger x and z, 20 pixels a frame
#      in both, for 104 frames at a time.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece485BouncingSnowball, "ax", @progbits
.globl PlaceStoryPiece485BouncingSnowball
PlaceStoryPiece485BouncingSnowball:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800BAF1C
     sw $ra, 0x14($sp)
    sll $a0, $s0, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x600
    lui $a3, %hi(story_piece_485_bouncing_snowball)
    addiu $a3, $a3, %lo(story_piece_485_bouncing_snowball)
    jal PlaceStoryBouncingBall
     ori $a2, $zero, 0x2
    addu $v0, $s0, $zero
    addu $t2, $v0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_485_snowy_rocks)
    lw $v1, %lo(story_piece_485_snowy_rocks)($v1)
    lui $a0, %hi(D_800DCA7C)
    lw $a0, %lo(D_800DCA7C)($a0)
    lui $a1, %hi(D_800DCA80)
    lw $a1, %lo(D_800DCA80)($a1)
    ori $v0, $zero, 0x102
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800BAD20:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BAD5C
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BAD6C
     addu $a2, $v1, $zero
.L800BAD5C:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BAD20
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BAD6C:
    beq $a2, $zero, .L800BADEC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BAD90:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BAD90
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
.L800BADEC:
    addu $t2, $s0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DCA84)
    lw $v1, %lo(D_800DCA84)($v1)
    lui $a0, %hi(D_800DCA88)
    lw $a0, %lo(D_800DCA88)($a0)
    lui $a1, %hi(D_800DCA8C)
    lw $a1, %lo(D_800DCA8C)($a1)
    ori $v0, $zero, 0x101
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800BAE50:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BAE8C
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BAE9C
     addu $a2, $v1, $zero
.L800BAE8C:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BAE50
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BAE9C:
    beq $a2, $zero, .L800BAF1C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BAEC0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BAEC0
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
.L800BAF1C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BAF30 PlaceStoryPiece489SnowyRocks
# WHAT IT DOES: Puts two rocks with snow on them on piece 489 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with models 258 and 257, turned by 3584 like all
#      rocks with snow, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece489SnowyRocks, "ax", @progbits
.globl PlaceStoryPiece489SnowyRocks
PlaceStoryPiece489SnowyRocks:
    beq $a1, $zero, .L800BB194
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_489_snowy_rocks)
    lw $v1, %lo(story_piece_489_snowy_rocks)($v1)
    lui $a0, %hi(D_800DCAB8)
    lw $a0, %lo(D_800DCAB8)($a0)
    lui $a1, %hi(D_800DCABC)
    lw $a1, %lo(D_800DCABC)($a1)
    ori $v0, $zero, 0x102
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800BAF9C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BAFD8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BAFE8
     addu $a2, $v1, $zero
.L800BAFD8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BAF9C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BAFE8:
    beq $a2, $zero, .L800BB068
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BB00C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BB00C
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
.L800BB068:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DCAC0)
    lw $v1, %lo(D_800DCAC0)($v1)
    lui $a0, %hi(D_800DCAC4)
    lw $a0, %lo(D_800DCAC4)($a0)
    lui $a1, %hi(D_800DCAC8)
    lw $a1, %lo(D_800DCAC8)($a1)
    ori $v0, $zero, 0x101
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800BB0C8:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BB104
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BB114
     addu $a2, $v1, $zero
.L800BB104:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BB0C8
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BB114:
    beq $a2, $zero, .L800BB194
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BB138:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BB138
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
.L800BB194:
    jr $ra
     nop

# @routine snobo 800BB19C PlaceStoryPiece490SnowyRocks
# WHAT IT DOES: Puts two rocks with snow on them on piece 490 of the course.
# HOW: Only when the piece is drawn for the first time: two rocks with models 257 and 258, turned by 3584 like all
#      rocks with snow, at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece490SnowyRocks, "ax", @progbits
.globl PlaceStoryPiece490SnowyRocks
PlaceStoryPiece490SnowyRocks:
    beq $a1, $zero, .L800BB400
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_490_snowy_rocks)
    lw $v1, %lo(story_piece_490_snowy_rocks)($v1)
    lui $a0, %hi(D_800DCAE8)
    lw $a0, %lo(D_800DCAE8)($a0)
    lui $a1, %hi(D_800DCAEC)
    lw $a1, %lo(D_800DCAEC)($a1)
    ori $v0, $zero, 0x101
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800BB208:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BB244
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BB254
     addu $a2, $v1, $zero
.L800BB244:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BB208
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BB254:
    beq $a2, $zero, .L800BB2D4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BB278:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BB278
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
.L800BB2D4:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DCAF0)
    lw $v1, %lo(D_800DCAF0)($v1)
    lui $a0, %hi(D_800DCAF4)
    lw $a0, %lo(D_800DCAF4)($a0)
    lui $a1, %hi(D_800DCAF8)
    lw $a1, %lo(D_800DCAF8)($a1)
    ori $v0, $zero, 0x102
    lui $at, %hi(story_snowy_rock_template)
    sh $v0, %lo(story_snowy_rock_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBC64)
    sh $v0, %lo(D_800DBC64)($at)
    lui $at, %hi(D_800DBC6C)
    sw $v1, %lo(D_800DBC6C)($at)
    lui $at, %hi(D_800DBC70)
    sw $a0, %lo(D_800DBC70)($at)
    lui $at, %hi(D_800DBC74)
    sw $a1, %lo(D_800DBC74)($at)
.L800BB334:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BB370
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BB380
     addu $a2, $v1, $zero
.L800BB370:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BB334
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BB380:
    beq $a2, $zero, .L800BB400
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowy_rock_template)
    addiu $a3, $a3, %lo(story_snowy_rock_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BB3A4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BB3A4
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
.L800BB400:
    jr $ra
     nop

# @routine snobo 800BCE0C StartStorySnowball
# WHAT IT DOES: The routine of a snowball that waits at the top: it starts it when its time is over.
# HOW: Nothing happens while the rider is more than three pieces away. The ball starts at the place its values give,
#      up to 240 pixels lower by chance, and takes its frames from the last value.
# Entry: the actor. Exit: it is hidden, or its next routine lets it bounce down.
.section .text.StartStorySnowball, "ax", @progbits
.globl StartStorySnowball
StartStorySnowball:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lh $v0, 0x2($s0)
    lui $v1, %hi(piece_in_course)
    lh $v1, %lo(piece_in_course)($v1)
    nop
    subu $v0, $v0, $v1
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L800BCEB8
     addiu $v1, $zero, -0x1
    lhu $v0, 0x84($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x84($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800BCE64
     addiu $v0, $zero, -0x1
    j .L800BCEB8
     sh $v0, 0x8A($s0)
.L800BCE64:
    lhu $v1, 0x48($s0)
    lw $a0, 0x3C($s0)
    ori $v0, $zero, 0xA0
    sh $v0, 0x14($s0)
    ori $v0, $zero, 0x8000
    sh $zero, 0x8A($s0)
    sw $v0, 0x70($s0)
    sh $zero, 0x88($s0)
    sh $v1, 0x84($s0)
    jal func_80042DA8
     sw $a0, 0x28($s0)
    lui $v1, %hi(BounceStorySnowball)
    addiu $v1, $v1, %lo(BounceStorySnowball)
    andi $v0, $v0, 0xF
    sll $v0, $v0, 16
    sw $v1, 0x38($s0)
    lw $v1, 0x40($s0)
    lw $a0, 0x44($s0)
    addu $v0, $v0, $v1
    sw $v0, 0x2C($s0)
    sw $a0, 0x30($s0)
.L800BCEB8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BF320 PlaceStoryPiece468BouncingSnowballs
# WHAT IT DOES: Puts two snowballs that bounce down the slope on piece 468 of the course.
# HOW: Only when the piece is drawn for the first time: two snowballs of kinds 0 and 1, turned by 1536 (4096 is a
#      full turn), 1024 pixels above their places. The first comes from the side of larger x and z, 16 pixels a frame
#      in both, for 144 frames at a time, the second from the side of smaller x and z, 16 pixels a frame in both, for
#      144 frames.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece468BouncingSnowballs, "ax", @progbits
.globl PlaceStoryPiece468BouncingSnowballs
PlaceStoryPiece468BouncingSnowballs:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BF36C
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x600
    addu $a2, $zero, $zero
    lui $s1, %hi(story_piece_468_bouncing_snowballs)
    addiu $s1, $s1, %lo(story_piece_468_bouncing_snowballs)
    jal PlaceStoryBouncingBall
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x600
    ori $a2, $zero, 0x1
    jal PlaceStoryBouncingBall
     addiu $a3, $s1, 0xC
.L800BF36C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BF384 PlaceStoryPiece470BouncingSnowballs
# WHAT IT DOES: Puts two snowballs that bounce down the slope on piece 470 of the course.
# HOW: Only when the piece is drawn for the first time: two snowballs of kinds 0 and 1, turned by 1536 (4096 is a
#      full turn), 1024 pixels above their places. The first comes from the side of larger x and z, 16 pixels a frame
#      in both, for 144 frames at a time, the second from the side of smaller x and z, 16 pixels a frame in both, for
#      144 frames.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece470BouncingSnowballs, "ax", @progbits
.globl PlaceStoryPiece470BouncingSnowballs
PlaceStoryPiece470BouncingSnowballs:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BF3D0
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x600
    addu $a2, $zero, $zero
    lui $s1, %hi(story_piece_470_bouncing_snowballs)
    addiu $s1, $s1, %lo(story_piece_470_bouncing_snowballs)
    jal PlaceStoryBouncingBall
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x600
    ori $a2, $zero, 0x1
    jal PlaceStoryBouncingBall
     addiu $a3, $s1, 0xC
.L800BF3D0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BF3E8 PlaceStoryPiece477BouncingSnowball
# WHAT IT DOES: Puts a snowball that bounces down the slope on piece 477 of the course.
# HOW: Only when the piece is drawn for the first time: a snowball of kind 3, turned by 1536 (4096 is a full turn),
#      1024 pixels above its place. It comes from the side of smaller x and z, 20 pixels a frame in both, for 104
#      frames at a time.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece477BouncingSnowball, "ax", @progbits
.globl PlaceStoryPiece477BouncingSnowball
PlaceStoryPiece477BouncingSnowball:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800BF410
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x600
    lui $a3, %hi(story_piece_477_bouncing_snowball)
    addiu $a3, $a3, %lo(story_piece_477_bouncing_snowball)
    jal PlaceStoryBouncingBall
     ori $a2, $zero, 0x3
.L800BF410:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BF420 PlaceStoryPiece478BouncingSnowball
# WHAT IT DOES: Puts a snowball that bounces down the slope on piece 478 of the course.
# HOW: Only when the piece is drawn for the first time: a snowball of kind 2, turned by 1536 (4096 is a full turn),
#      1024 pixels above its place. It comes from the side of larger x and z, 20 pixels a frame in both, for 104
#      frames at a time.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece478BouncingSnowball, "ax", @progbits
.globl PlaceStoryPiece478BouncingSnowball
PlaceStoryPiece478BouncingSnowball:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800BF448
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x600
    lui $a3, %hi(story_piece_478_bouncing_snowball)
    addiu $a3, $a3, %lo(story_piece_478_bouncing_snowball)
    jal PlaceStoryBouncingBall
     ori $a2, $zero, 0x2
.L800BF448:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BF458 PlaceStoryPiece483BouncingSnowballs
# WHAT IT DOES: Puts two snowballs that bounce down the slope on piece 483 of the course.
# HOW: Only when the piece is drawn for the first time: two snowballs of kinds 1 and 0, turned by 1536 (4096 is a
#      full turn), 1024 pixels above their places. The first comes from the side of smaller x and z, 16 pixels a
#      frame in both, for 144 frames at a time, the second from the side of larger x and z, 16 pixels a frame in
#      both, for 144 frames.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece483BouncingSnowballs, "ax", @progbits
.globl PlaceStoryPiece483BouncingSnowballs
PlaceStoryPiece483BouncingSnowballs:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $a1, $zero, .L800BF4A4
     sw $s0, 0x10($sp)
    sll $s0, $a0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x600
    ori $a2, $zero, 0x1
    lui $s1, %hi(story_piece_483_bouncing_snowballs)
    addiu $s1, $s1, %lo(story_piece_483_bouncing_snowballs)
    jal PlaceStoryBouncingBall
     addu $a3, $s1, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x600
    addu $a2, $zero, $zero
    jal PlaceStoryBouncingBall
     addiu $a3, $s1, 0xC
.L800BF4A4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800BF4BC PlaceStoryPiece484BouncingSnowball
# WHAT IT DOES: Puts a snowball that bounces down the slope on piece 484 of the course.
# HOW: Only when the piece is drawn for the first time: a snowball of kind 3, turned by 1536 (4096 is a full turn),
#      1024 pixels above its place. It comes from the side of smaller x and z, 20 pixels a frame in both, for 104
#      frames at a time.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece484BouncingSnowball, "ax", @progbits
.globl PlaceStoryPiece484BouncingSnowball
PlaceStoryPiece484BouncingSnowball:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800BF4E4
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x600
    lui $a3, %hi(story_piece_484_bouncing_snowball)
    addiu $a3, $a3, %lo(story_piece_484_bouncing_snowball)
    jal PlaceStoryBouncingBall
     ori $a2, $zero, 0x3
.L800BF4E4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BF4F4 PlaceStoryPiece486BouncingSnowball
# WHAT IT DOES: Puts a snowball that bounces down the slope on piece 486 of the course.
# HOW: Only when the piece is drawn for the first time: a snowball of kind 3, turned by 1536 (4096 is a full turn),
#      1024 pixels above its place. It comes from the side of smaller x and z, 20 pixels a frame in both, for 104
#      frames at a time.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece486BouncingSnowball, "ax", @progbits
.globl PlaceStoryPiece486BouncingSnowball
PlaceStoryPiece486BouncingSnowball:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800BF51C
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x600
    lui $a3, %hi(story_piece_486_bouncing_snowball)
    addiu $a3, $a3, %lo(story_piece_486_bouncing_snowball)
    jal PlaceStoryBouncingBall
     ori $a2, $zero, 0x3
.L800BF51C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BF52C PlaceStoryPiece487BouncingSnowball
# WHAT IT DOES: Puts a snowball that bounces down the slope on piece 487 of the course.
# HOW: Only when the piece is drawn for the first time: a snowball of kind 2, turned by 1536 (4096 is a full turn),
#      1024 pixels above its place. It comes from the side of larger x and z, 20 pixels a frame in both, for 104
#      frames at a time.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece487BouncingSnowball, "ax", @progbits
.globl PlaceStoryPiece487BouncingSnowball
PlaceStoryPiece487BouncingSnowball:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800BF554
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x600
    lui $a3, %hi(story_piece_487_bouncing_snowball)
    addiu $a3, $a3, %lo(story_piece_487_bouncing_snowball)
    jal PlaceStoryBouncingBall
     ori $a2, $zero, 0x2
.L800BF554:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BF564 PlaceStoryPiece488BouncingSnowball
# WHAT IT DOES: Puts a snowball that bounces down the slope on piece 488 of the course.
# HOW: Only when the piece is drawn for the first time: a snowball of kind 1, turned by 1536 (4096 is a full turn),
#      1024 pixels above its place. It comes from the side of smaller x and z, 16 pixels a frame in both, for 144
#      frames at a time.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece488BouncingSnowball, "ax", @progbits
.globl PlaceStoryPiece488BouncingSnowball
PlaceStoryPiece488BouncingSnowball:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800BF58C
     sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $a1, $zero, 0x600
    lui $a3, %hi(story_piece_488_bouncing_snowball)
    addiu $a3, $a3, %lo(story_piece_488_bouncing_snowball)
    jal PlaceStoryBouncingBall
     ori $a2, $zero, 0x1
.L800BF58C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
