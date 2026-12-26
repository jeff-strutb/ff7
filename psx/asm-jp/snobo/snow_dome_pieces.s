# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800B55D0 PlaceStoryPiece383SnowDomes
# WHAT IT DOES: Puts two domes of snow on piece 383 of the course.
# HOW: Only when the piece is drawn for the first time: two domes with model 244, turned by 2446 (4096 is a full
#      turn), at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece383SnowDomes, "ax", @progbits
.globl PlaceStoryPiece383SnowDomes
PlaceStoryPiece383SnowDomes:
    beq $a1, $zero, .L800B581C
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_383_snow_domes)
    lw $v1, %lo(story_piece_383_snow_domes)($v1)
    lui $a0, %hi(D_800DC6A0)
    lw $a0, %lo(D_800DC6A0)($a0)
    lui $a1, %hi(D_800DC6A4)
    lw $a1, %lo(D_800DC6A4)($a1)
    ori $v0, $zero, 0x98E
    lui $at, %hi(D_800DBB8C)
    sh $v0, %lo(D_800DBB8C)($at)
    lui $at, %hi(D_800DBB94)
    sw $v1, %lo(D_800DBB94)($at)
    lui $at, %hi(D_800DBB98)
    sw $a0, %lo(D_800DBB98)($at)
    lui $at, %hi(D_800DBB9C)
    sw $a1, %lo(D_800DBB9C)($at)
.L800B5630:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B566C
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B567C
     addu $a2, $v1, $zero
.L800B566C:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B5630
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B567C:
    beq $a2, $zero, .L800B56FC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_dome_template)
    addiu $a3, $a3, %lo(story_dome_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B56A0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B56A0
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
.L800B56FC:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DC6A8)
    lw $v1, %lo(D_800DC6A8)($v1)
    lui $a0, %hi(D_800DC6AC)
    lw $a0, %lo(D_800DC6AC)($a0)
    lui $a1, %hi(D_800DC6B0)
    lw $a1, %lo(D_800DC6B0)($a1)
    ori $v0, $zero, 0x98E
    lui $at, %hi(D_800DBB8C)
    sh $v0, %lo(D_800DBB8C)($at)
    lui $at, %hi(D_800DBB94)
    sw $v1, %lo(D_800DBB94)($at)
    lui $at, %hi(D_800DBB98)
    sw $a0, %lo(D_800DBB98)($at)
    lui $at, %hi(D_800DBB9C)
    sw $a1, %lo(D_800DBB9C)($at)
.L800B5750:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B578C
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B579C
     addu $a2, $v1, $zero
.L800B578C:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B5750
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B579C:
    beq $a2, $zero, .L800B581C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_dome_template)
    addiu $a3, $a3, %lo(story_dome_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B57C0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B57C0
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
.L800B581C:
    jr $ra
     nop

# @routine snobo 800B5B10 PlaceStoryPiece393SnowDomes
# WHAT IT DOES: Puts two domes of snow on piece 393 of the course.
# HOW: Only when the piece is drawn for the first time: two domes with model 244, turned by 2446 (4096 is a full
#      turn), at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece393SnowDomes, "ax", @progbits
.globl PlaceStoryPiece393SnowDomes
PlaceStoryPiece393SnowDomes:
    beq $a1, $zero, .L800B5D5C
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_393_snow_domes)
    lw $v1, %lo(story_piece_393_snow_domes)($v1)
    lui $a0, %hi(D_800DC720)
    lw $a0, %lo(D_800DC720)($a0)
    lui $a1, %hi(D_800DC724)
    lw $a1, %lo(D_800DC724)($a1)
    ori $v0, $zero, 0x98E
    lui $at, %hi(D_800DBB8C)
    sh $v0, %lo(D_800DBB8C)($at)
    lui $at, %hi(D_800DBB94)
    sw $v1, %lo(D_800DBB94)($at)
    lui $at, %hi(D_800DBB98)
    sw $a0, %lo(D_800DBB98)($at)
    lui $at, %hi(D_800DBB9C)
    sw $a1, %lo(D_800DBB9C)($at)
.L800B5B70:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B5BAC
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B5BBC
     addu $a2, $v1, $zero
.L800B5BAC:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B5B70
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B5BBC:
    beq $a2, $zero, .L800B5C3C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_dome_template)
    addiu $a3, $a3, %lo(story_dome_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B5BE0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B5BE0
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
.L800B5C3C:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DC728)
    lw $v1, %lo(D_800DC728)($v1)
    lui $a0, %hi(D_800DC72C)
    lw $a0, %lo(D_800DC72C)($a0)
    lui $a1, %hi(D_800DC730)
    lw $a1, %lo(D_800DC730)($a1)
    ori $v0, $zero, 0x98E
    lui $at, %hi(D_800DBB8C)
    sh $v0, %lo(D_800DBB8C)($at)
    lui $at, %hi(D_800DBB94)
    sw $v1, %lo(D_800DBB94)($at)
    lui $at, %hi(D_800DBB98)
    sw $a0, %lo(D_800DBB98)($at)
    lui $at, %hi(D_800DBB9C)
    sw $a1, %lo(D_800DBB9C)($at)
.L800B5C90:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B5CCC
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B5CDC
     addu $a2, $v1, $zero
.L800B5CCC:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B5C90
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B5CDC:
    beq $a2, $zero, .L800B5D5C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_dome_template)
    addiu $a3, $a3, %lo(story_dome_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B5D00:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B5D00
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
.L800B5D5C:
    jr $ra
     nop

# @routine snobo 800BE740 PlaceStoryPiece371SnowDome
# WHAT IT DOES: Puts a dome of snow on piece 371 of the course.
# HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
#      at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece371SnowDome, "ax", @progbits
.globl PlaceStoryPiece371SnowDome
PlaceStoryPiece371SnowDome:
    beq $a1, $zero, .L800BE868
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_371_snow_dome)
    lw $v1, %lo(story_piece_371_snow_dome)($v1)
    lui $a0, %hi(D_800DC5E8)
    lw $a0, %lo(D_800DC5E8)($a0)
    lui $a1, %hi(D_800DC5EC)
    lw $a1, %lo(D_800DC5EC)($a1)
    ori $v0, $zero, 0x98E
    lui $at, %hi(D_800DBB8C)
    sh $v0, %lo(D_800DBB8C)($at)
    lui $at, %hi(D_800DBB94)
    sw $v1, %lo(D_800DBB94)($at)
    lui $at, %hi(D_800DBB98)
    sw $a0, %lo(D_800DBB98)($at)
    lui $at, %hi(D_800DBB9C)
    sw $a1, %lo(D_800DBB9C)($at)
.L800BE79C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BE7D8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BE7E8
     addu $a2, $v1, $zero
.L800BE7D8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BE79C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BE7E8:
    beq $a2, $zero, .L800BE868
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_dome_template)
    addiu $a3, $a3, %lo(story_dome_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BE80C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BE80C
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
.L800BE868:
    jr $ra
     nop

# @routine snobo 800BE870 PlaceStoryPiece373SnowDome
# WHAT IT DOES: Puts a dome of snow on piece 373 of the course.
# HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
#      at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece373SnowDome, "ax", @progbits
.globl PlaceStoryPiece373SnowDome
PlaceStoryPiece373SnowDome:
    beq $a1, $zero, .L800BE998
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_373_snow_dome)
    lw $v1, %lo(story_piece_373_snow_dome)($v1)
    lui $a0, %hi(D_800DC5F4)
    lw $a0, %lo(D_800DC5F4)($a0)
    lui $a1, %hi(D_800DC5F8)
    lw $a1, %lo(D_800DC5F8)($a1)
    ori $v0, $zero, 0x98E
    lui $at, %hi(D_800DBB8C)
    sh $v0, %lo(D_800DBB8C)($at)
    lui $at, %hi(D_800DBB94)
    sw $v1, %lo(D_800DBB94)($at)
    lui $at, %hi(D_800DBB98)
    sw $a0, %lo(D_800DBB98)($at)
    lui $at, %hi(D_800DBB9C)
    sw $a1, %lo(D_800DBB9C)($at)
.L800BE8CC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BE908
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BE918
     addu $a2, $v1, $zero
.L800BE908:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BE8CC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BE918:
    beq $a2, $zero, .L800BE998
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_dome_template)
    addiu $a3, $a3, %lo(story_dome_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BE93C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BE93C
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
.L800BE998:
    jr $ra
     nop

# @routine snobo 800BE9A0 PlaceStoryPiece375SnowDome
# WHAT IT DOES: Puts a dome of snow on piece 375 of the course.
# HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
#      at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece375SnowDome, "ax", @progbits
.globl PlaceStoryPiece375SnowDome
PlaceStoryPiece375SnowDome:
    beq $a1, $zero, .L800BEAC8
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_375_snow_dome)
    lw $v1, %lo(story_piece_375_snow_dome)($v1)
    lui $a0, %hi(D_800DC61C)
    lw $a0, %lo(D_800DC61C)($a0)
    lui $a1, %hi(D_800DC620)
    lw $a1, %lo(D_800DC620)($a1)
    ori $v0, $zero, 0x98E
    lui $at, %hi(D_800DBB8C)
    sh $v0, %lo(D_800DBB8C)($at)
    lui $at, %hi(D_800DBB94)
    sw $v1, %lo(D_800DBB94)($at)
    lui $at, %hi(D_800DBB98)
    sw $a0, %lo(D_800DBB98)($at)
    lui $at, %hi(D_800DBB9C)
    sw $a1, %lo(D_800DBB9C)($at)
.L800BE9FC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BEA38
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BEA48
     addu $a2, $v1, $zero
.L800BEA38:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BE9FC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BEA48:
    beq $a2, $zero, .L800BEAC8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_dome_template)
    addiu $a3, $a3, %lo(story_dome_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BEA6C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BEA6C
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
.L800BEAC8:
    jr $ra
     nop

# @routine snobo 800BEAD0 PlaceStoryPiece377SnowDome
# WHAT IT DOES: Puts a dome of snow on piece 377 of the course.
# HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
#      at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece377SnowDome, "ax", @progbits
.globl PlaceStoryPiece377SnowDome
PlaceStoryPiece377SnowDome:
    beq $a1, $zero, .L800BEBF8
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_377_snow_dome)
    lw $v1, %lo(story_piece_377_snow_dome)($v1)
    lui $a0, %hi(D_800DC644)
    lw $a0, %lo(D_800DC644)($a0)
    lui $a1, %hi(D_800DC648)
    lw $a1, %lo(D_800DC648)($a1)
    ori $v0, $zero, 0x98E
    lui $at, %hi(D_800DBB8C)
    sh $v0, %lo(D_800DBB8C)($at)
    lui $at, %hi(D_800DBB94)
    sw $v1, %lo(D_800DBB94)($at)
    lui $at, %hi(D_800DBB98)
    sw $a0, %lo(D_800DBB98)($at)
    lui $at, %hi(D_800DBB9C)
    sw $a1, %lo(D_800DBB9C)($at)
.L800BEB2C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BEB68
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BEB78
     addu $a2, $v1, $zero
.L800BEB68:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BEB2C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BEB78:
    beq $a2, $zero, .L800BEBF8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_dome_template)
    addiu $a3, $a3, %lo(story_dome_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BEB9C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BEB9C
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
.L800BEBF8:
    jr $ra
     nop

# @routine snobo 800BEC00 PlaceStoryPiece379SnowDome
# WHAT IT DOES: Puts a dome of snow on piece 379 of the course.
# HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
#      at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece379SnowDome, "ax", @progbits
.globl PlaceStoryPiece379SnowDome
PlaceStoryPiece379SnowDome:
    beq $a1, $zero, .L800BED28
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_379_snow_dome)
    lw $v1, %lo(story_piece_379_snow_dome)($v1)
    lui $a0, %hi(D_800DC650)
    lw $a0, %lo(D_800DC650)($a0)
    lui $a1, %hi(D_800DC654)
    lw $a1, %lo(D_800DC654)($a1)
    ori $v0, $zero, 0x98E
    lui $at, %hi(D_800DBB8C)
    sh $v0, %lo(D_800DBB8C)($at)
    lui $at, %hi(D_800DBB94)
    sw $v1, %lo(D_800DBB94)($at)
    lui $at, %hi(D_800DBB98)
    sw $a0, %lo(D_800DBB98)($at)
    lui $at, %hi(D_800DBB9C)
    sw $a1, %lo(D_800DBB9C)($at)
.L800BEC5C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BEC98
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BECA8
     addu $a2, $v1, $zero
.L800BEC98:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BEC5C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BECA8:
    beq $a2, $zero, .L800BED28
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_dome_template)
    addiu $a3, $a3, %lo(story_dome_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BECCC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BECCC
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
.L800BED28:
    jr $ra
     nop

# @routine snobo 800BED30 PlaceStoryPiece381SnowDome
# WHAT IT DOES: Puts a dome of snow on piece 381 of the course.
# HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
#      at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece381SnowDome, "ax", @progbits
.globl PlaceStoryPiece381SnowDome
PlaceStoryPiece381SnowDome:
    beq $a1, $zero, .L800BEE58
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_381_snow_dome)
    lw $v1, %lo(story_piece_381_snow_dome)($v1)
    lui $a0, %hi(D_800DC694)
    lw $a0, %lo(D_800DC694)($a0)
    lui $a1, %hi(D_800DC698)
    lw $a1, %lo(D_800DC698)($a1)
    ori $v0, $zero, 0x98E
    lui $at, %hi(D_800DBB8C)
    sh $v0, %lo(D_800DBB8C)($at)
    lui $at, %hi(D_800DBB94)
    sw $v1, %lo(D_800DBB94)($at)
    lui $at, %hi(D_800DBB98)
    sw $a0, %lo(D_800DBB98)($at)
    lui $at, %hi(D_800DBB9C)
    sw $a1, %lo(D_800DBB9C)($at)
.L800BED8C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BEDC8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BEDD8
     addu $a2, $v1, $zero
.L800BEDC8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BED8C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BEDD8:
    beq $a2, $zero, .L800BEE58
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_dome_template)
    addiu $a3, $a3, %lo(story_dome_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BEDFC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BEDFC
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
.L800BEE58:
    jr $ra
     nop

# @routine snobo 800BEE60 PlaceStoryPiece385SnowDome
# WHAT IT DOES: Puts a dome of snow on piece 385 of the course.
# HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
#      at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece385SnowDome, "ax", @progbits
.globl PlaceStoryPiece385SnowDome
PlaceStoryPiece385SnowDome:
    beq $a1, $zero, .L800BEF88
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_385_snow_dome)
    lw $v1, %lo(story_piece_385_snow_dome)($v1)
    lui $a0, %hi(D_800DC6F0)
    lw $a0, %lo(D_800DC6F0)($a0)
    lui $a1, %hi(D_800DC6F4)
    lw $a1, %lo(D_800DC6F4)($a1)
    ori $v0, $zero, 0x98E
    lui $at, %hi(D_800DBB8C)
    sh $v0, %lo(D_800DBB8C)($at)
    lui $at, %hi(D_800DBB94)
    sw $v1, %lo(D_800DBB94)($at)
    lui $at, %hi(D_800DBB98)
    sw $a0, %lo(D_800DBB98)($at)
    lui $at, %hi(D_800DBB9C)
    sw $a1, %lo(D_800DBB9C)($at)
.L800BEEBC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BEEF8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BEF08
     addu $a2, $v1, $zero
.L800BEEF8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BEEBC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BEF08:
    beq $a2, $zero, .L800BEF88
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_dome_template)
    addiu $a3, $a3, %lo(story_dome_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BEF2C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BEF2C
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
.L800BEF88:
    jr $ra
     nop

# @routine snobo 800BEF90 PlaceStoryPiece387SnowDome
# WHAT IT DOES: Puts a dome of snow on piece 387 of the course.
# HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
#      at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece387SnowDome, "ax", @progbits
.globl PlaceStoryPiece387SnowDome
PlaceStoryPiece387SnowDome:
    beq $a1, $zero, .L800BF0B8
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_387_snow_dome)
    lw $v1, %lo(story_piece_387_snow_dome)($v1)
    lui $a0, %hi(D_800DC6FC)
    lw $a0, %lo(D_800DC6FC)($a0)
    lui $a1, %hi(D_800DC700)
    lw $a1, %lo(D_800DC700)($a1)
    ori $v0, $zero, 0x98E
    lui $at, %hi(D_800DBB8C)
    sh $v0, %lo(D_800DBB8C)($at)
    lui $at, %hi(D_800DBB94)
    sw $v1, %lo(D_800DBB94)($at)
    lui $at, %hi(D_800DBB98)
    sw $a0, %lo(D_800DBB98)($at)
    lui $at, %hi(D_800DBB9C)
    sw $a1, %lo(D_800DBB9C)($at)
.L800BEFEC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BF028
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BF038
     addu $a2, $v1, $zero
.L800BF028:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BEFEC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BF038:
    beq $a2, $zero, .L800BF0B8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_dome_template)
    addiu $a3, $a3, %lo(story_dome_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BF05C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BF05C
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
.L800BF0B8:
    jr $ra
     nop

# @routine snobo 800BF0C0 PlaceStoryPiece389SnowDome
# WHAT IT DOES: Puts a dome of snow on piece 389 of the course.
# HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
#      at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece389SnowDome, "ax", @progbits
.globl PlaceStoryPiece389SnowDome
PlaceStoryPiece389SnowDome:
    beq $a1, $zero, .L800BF1E8
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_389_snow_dome)
    lw $v1, %lo(story_piece_389_snow_dome)($v1)
    lui $a0, %hi(D_800DC708)
    lw $a0, %lo(D_800DC708)($a0)
    lui $a1, %hi(D_800DC70C)
    lw $a1, %lo(D_800DC70C)($a1)
    ori $v0, $zero, 0x98E
    lui $at, %hi(D_800DBB8C)
    sh $v0, %lo(D_800DBB8C)($at)
    lui $at, %hi(D_800DBB94)
    sw $v1, %lo(D_800DBB94)($at)
    lui $at, %hi(D_800DBB98)
    sw $a0, %lo(D_800DBB98)($at)
    lui $at, %hi(D_800DBB9C)
    sw $a1, %lo(D_800DBB9C)($at)
.L800BF11C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BF158
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BF168
     addu $a2, $v1, $zero
.L800BF158:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BF11C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BF168:
    beq $a2, $zero, .L800BF1E8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_dome_template)
    addiu $a3, $a3, %lo(story_dome_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BF18C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BF18C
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
.L800BF1E8:
    jr $ra
     nop

# @routine snobo 800BF1F0 PlaceStoryPiece391SnowDome
# WHAT IT DOES: Puts a dome of snow on piece 391 of the course.
# HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
#      at its one place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece391SnowDome, "ax", @progbits
.globl PlaceStoryPiece391SnowDome
PlaceStoryPiece391SnowDome:
    beq $a1, $zero, .L800BF318
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_391_snow_dome)
    lw $v1, %lo(story_piece_391_snow_dome)($v1)
    lui $a0, %hi(D_800DC714)
    lw $a0, %lo(D_800DC714)($a0)
    lui $a1, %hi(D_800DC718)
    lw $a1, %lo(D_800DC718)($a1)
    ori $v0, $zero, 0x98E
    lui $at, %hi(D_800DBB8C)
    sh $v0, %lo(D_800DBB8C)($at)
    lui $at, %hi(D_800DBB94)
    sw $v1, %lo(D_800DBB94)($at)
    lui $at, %hi(D_800DBB98)
    sw $a0, %lo(D_800DBB98)($at)
    lui $at, %hi(D_800DBB9C)
    sw $a1, %lo(D_800DBB9C)($at)
.L800BF24C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BF288
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BF298
     addu $a2, $v1, $zero
.L800BF288:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BF24C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BF298:
    beq $a2, $zero, .L800BF318
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_dome_template)
    addiu $a3, $a3, %lo(story_dome_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BF2BC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BF2BC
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
.L800BF318:
    jr $ra
     nop
