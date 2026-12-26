# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800B18B0 PlaceStoryTrees
# WHAT IT DOES: Puts four trees on a piece of the course.
# HOW: There are four sets of places, which take turns from piece to piece. A shift from a small table is added to x
#      and z of each tree. That table goes round on its own, so that the same set does not look the same again.
# Entry: the piece's number. Exit: story_tree_shift_index is the shift that comes next.
.section .text.PlaceStoryTrees, "ax", @progbits
.globl PlaceStoryTrees
PlaceStoryTrees:
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(course_places)
    addiu $v1, $v1, %lo(course_places)
    addu $t6, $v0, $v1
    andi $v1, $a0, 0x3
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(story_tree_places)
    addiu $v1, $v1, %lo(story_tree_places)
    addu $t4, $v0, $v1
    ori $t3, $zero, 0x3
    lui $t7, %hi(story_tree_place)
    addiu $t7, $t7, %lo(story_tree_place)
    addu $t9, $a0, $zero
    lui $t8, %hi(story_actors)
    addiu $t8, $t8, %lo(story_actors)
    addiu $t2, $t4, 0x4
.L800B1900:
    lui $v1, %hi(story_tree_shift_index)
    lh $v1, %lo(story_tree_shift_index)($v1)
    lh $v0, 0x0($t4)
    lw $a0, 0x0($t6)
    sll $v1, $v1, 1
    lui $at, %hi(story_tree_shifts)
    addu $at, $at, $v1
    lh $a1, %lo(story_tree_shifts)($at)
    addu $v0, $v0, $a0
    addu $v0, $v0, $a1
    sll $v0, $v0, 12
    sw $v0, 0x0($t7)
    lh $v0, -0x2($t2)
    lw $v1, 0x4($t6)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    sw $v0, 0x4($t7)
    lh $v0, 0x0($t2)
    lw $v1, 0x8($t6)
    nop
    addu $v0, $v0, $v1
    addu $v0, $v0, $a1
    sll $v0, $v0, 12
    sw $v0, 0x8($t7)
    andi $v0, $t3, 0x1
    beq $v0, $zero, .L800B1974
     ori $t0, $zero, 0xE80
    ori $t0, $zero, 0xD80
.L800B1974:
    addu $t5, $t9, $zero
    ori $a3, $zero, 0x1F
    addiu $t1, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_tree_place)
    lw $v1, %lo(story_tree_place)($v1)
    lui $a0, %hi(D_800FFDA8)
    lw $a0, %lo(D_800FFDA8)($a0)
    lui $a1, %hi(D_800FFDAC)
    lw $a1, %lo(D_800FFDAC)($a1)
    ori $v0, $zero, 0xE7
    lui $at, %hi(story_tree_template)
    sh $v0, %lo(story_tree_template)($at)
    lui $at, %hi(D_800DBD48)
    sh $t0, %lo(D_800DBD48)($at)
    lui $at, %hi(D_800DBD50)
    sw $v1, %lo(D_800DBD50)($at)
    lui $at, %hi(D_800DBD54)
    sw $a0, %lo(D_800DBD54)($at)
    lui $at, %hi(D_800DBD58)
    sw $a1, %lo(D_800DBD58)($at)
.L800B19CC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t8
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B1A08
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B1A18
     addu $a2, $v1, $zero
.L800B1A08:
    addiu $a3, $a3, -0x1
    bne $a3, $t1, .L800B19CC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B1A18:
    beq $a2, $zero, .L800B1A98
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_tree_template)
    addiu $a3, $a3, %lo(story_tree_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t5, 0x2($a2)
.L800B1A3C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B1A3C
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
.L800B1A98:
    lui $v0, %hi(story_tree_shift_index)
    lhu $v0, %lo(story_tree_shift_index)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(story_tree_shift_index)
    sh $v0, %lo(story_tree_shift_index)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L800B1ACC
     addiu $t2, $t2, 0x6
    lui $at, %hi(story_tree_shift_index)
    sh $zero, %lo(story_tree_shift_index)($at)
.L800B1ACC:
    addiu $t3, $t3, -0x1
    addiu $v0, $zero, -0x1
    bne $t3, $v0, .L800B1900
     addiu $t4, $t4, 0x6
    jr $ra
     nop

# @routine snobo 800B1AE4 PlaceStoryPiece236Trees
# WHAT IT DOES: Puts a balloon worth one point and four trees on piece 236 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: a balloon of kind 0, turned by 1536 (4096 is a
#      full turn), 160 pixels above its place; four trees by the routine that all pieces of the wood share.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece236Trees, "ax", @progbits
.globl PlaceStoryPiece236Trees
PlaceStoryPiece236Trees:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B1C4C
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    lui $v1, 0x200
    ori $v1, $v1, 0x7C00
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(story_piece_236_balloon)
    lw $v1, %lo(story_piece_236_balloon)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0x600
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC214)
    lw $v0, %lo(D_800DC214)($v0)
    lui $a0, %hi(D_800DC218)
    lw $a0, %lo(D_800DC218)($a0)
    addiu $a3, $zero, -0x1
    lui $at, %hi(D_800DBD10)
    sw $zero, %lo(D_800DBD10)($at)
    lui $at, %hi(D_800DBCFC)
    sw $v1, %lo(D_800DBCFC)($at)
    lui $v1, 0xFFF6
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBD00)
    sw $v0, %lo(D_800DBD00)($at)
    lui $at, %hi(D_800DBD04)
    sw $a0, %lo(D_800DBD04)($at)
.L800B1B78:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B1BB4
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B1BC4
     addu $a2, $v1, $zero
.L800B1BB4:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B1B78
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B1BC4:
    beq $a2, $zero, .L800B1C44
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B1BE8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B1BE8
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
.L800B1C44:
    jal PlaceStoryTrees
     addu $a0, $t2, $zero
.L800B1C4C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B1C5C PlaceStoryPiece239Trees
# WHAT IT DOES: Puts a balloon worth one point and four trees on piece 239 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: a balloon of kind 0, turned by 1536 (4096 is a
#      full turn), 160 pixels above its place; four trees by the routine that all pieces of the wood share.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece239Trees, "ax", @progbits
.globl PlaceStoryPiece239Trees
PlaceStoryPiece239Trees:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B1DC4
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    lui $v1, 0x200
    ori $v1, $v1, 0x7C00
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(story_piece_239_balloon)
    lw $v1, %lo(story_piece_239_balloon)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0x600
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC220)
    lw $v0, %lo(D_800DC220)($v0)
    lui $a0, %hi(D_800DC224)
    lw $a0, %lo(D_800DC224)($a0)
    addiu $a3, $zero, -0x1
    lui $at, %hi(D_800DBD10)
    sw $zero, %lo(D_800DBD10)($at)
    lui $at, %hi(D_800DBCFC)
    sw $v1, %lo(D_800DBCFC)($at)
    lui $v1, 0xFFF6
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBD00)
    sw $v0, %lo(D_800DBD00)($at)
    lui $at, %hi(D_800DBD04)
    sw $a0, %lo(D_800DBD04)($at)
.L800B1CF0:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B1D2C
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B1D3C
     addu $a2, $v1, $zero
.L800B1D2C:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B1CF0
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B1D3C:
    beq $a2, $zero, .L800B1DBC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B1D60:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B1D60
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
.L800B1DBC:
    jal PlaceStoryTrees
     addu $a0, $t2, $zero
.L800B1DC4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B1DD4 PlaceStoryPiece243Trees
# WHAT IT DOES: Puts a balloon worth one point and four trees on piece 243 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: a balloon of kind 0, turned by 1536 (4096 is a
#      full turn), 160 pixels above its place; four trees by the routine that all pieces of the wood share.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece243Trees, "ax", @progbits
.globl PlaceStoryPiece243Trees
PlaceStoryPiece243Trees:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B1F3C
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    lui $v1, 0x200
    ori $v1, $v1, 0x7C00
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(story_piece_243_balloon)
    lw $v1, %lo(story_piece_243_balloon)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0x600
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC22C)
    lw $v0, %lo(D_800DC22C)($v0)
    lui $a0, %hi(D_800DC230)
    lw $a0, %lo(D_800DC230)($a0)
    addiu $a3, $zero, -0x1
    lui $at, %hi(D_800DBD10)
    sw $zero, %lo(D_800DBD10)($at)
    lui $at, %hi(D_800DBCFC)
    sw $v1, %lo(D_800DBCFC)($at)
    lui $v1, 0xFFF6
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBD00)
    sw $v0, %lo(D_800DBD00)($at)
    lui $at, %hi(D_800DBD04)
    sw $a0, %lo(D_800DBD04)($at)
.L800B1E68:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B1EA4
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B1EB4
     addu $a2, $v1, $zero
.L800B1EA4:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B1E68
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B1EB4:
    beq $a2, $zero, .L800B1F34
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B1ED8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B1ED8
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
.L800B1F34:
    jal PlaceStoryTrees
     addu $a0, $t2, $zero
.L800B1F3C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B1F4C PlaceStoryPiece248Trees
# WHAT IT DOES: Puts a balloon worth one point and four trees on piece 248 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: a balloon of kind 0, turned by 1536 (4096 is a
#      full turn), 160 pixels above its place; four trees by the routine that all pieces of the wood share.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece248Trees, "ax", @progbits
.globl PlaceStoryPiece248Trees
PlaceStoryPiece248Trees:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B20B4
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    lui $v1, 0x200
    ori $v1, $v1, 0x7C00
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(story_piece_248_balloon)
    lw $v1, %lo(story_piece_248_balloon)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0x600
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC238)
    lw $v0, %lo(D_800DC238)($v0)
    lui $a0, %hi(D_800DC23C)
    lw $a0, %lo(D_800DC23C)($a0)
    addiu $a3, $zero, -0x1
    lui $at, %hi(D_800DBD10)
    sw $zero, %lo(D_800DBD10)($at)
    lui $at, %hi(D_800DBCFC)
    sw $v1, %lo(D_800DBCFC)($at)
    lui $v1, 0xFFF6
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBD00)
    sw $v0, %lo(D_800DBD00)($at)
    lui $at, %hi(D_800DBD04)
    sw $a0, %lo(D_800DBD04)($at)
.L800B1FE0:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B201C
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B202C
     addu $a2, $v1, $zero
.L800B201C:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B1FE0
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B202C:
    beq $a2, $zero, .L800B20AC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B2050:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B2050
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
.L800B20AC:
    jal PlaceStoryTrees
     addu $a0, $t2, $zero
.L800B20B4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B20C4 PlaceStoryPiece252Trees
# WHAT IT DOES: Puts a balloon worth one point and four trees on piece 252 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: a balloon of kind 0, turned by 1536 (4096 is a
#      full turn), 160 pixels above its place; four trees by the routine that all pieces of the wood share.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece252Trees, "ax", @progbits
.globl PlaceStoryPiece252Trees
PlaceStoryPiece252Trees:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B222C
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    lui $v1, 0x200
    ori $v1, $v1, 0x7C00
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(story_piece_252_balloon)
    lw $v1, %lo(story_piece_252_balloon)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0x600
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC244)
    lw $v0, %lo(D_800DC244)($v0)
    lui $a0, %hi(D_800DC248)
    lw $a0, %lo(D_800DC248)($a0)
    addiu $a3, $zero, -0x1
    lui $at, %hi(D_800DBD10)
    sw $zero, %lo(D_800DBD10)($at)
    lui $at, %hi(D_800DBCFC)
    sw $v1, %lo(D_800DBCFC)($at)
    lui $v1, 0xFFF6
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBD00)
    sw $v0, %lo(D_800DBD00)($at)
    lui $at, %hi(D_800DBD04)
    sw $a0, %lo(D_800DBD04)($at)
.L800B2158:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B2194
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B21A4
     addu $a2, $v1, $zero
.L800B2194:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B2158
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B21A4:
    beq $a2, $zero, .L800B2224
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B21C8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B21C8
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
.L800B2224:
    jal PlaceStoryTrees
     addu $a0, $t2, $zero
.L800B222C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B223C PlaceStoryPiece256Trees
# WHAT IT DOES: Puts a balloon worth one point and four trees on piece 256 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: a balloon of kind 0, turned by 1536 (4096 is a
#      full turn), 160 pixels above its place; four trees by the routine that all pieces of the wood share.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece256Trees, "ax", @progbits
.globl PlaceStoryPiece256Trees
PlaceStoryPiece256Trees:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B23A4
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    lui $v1, 0x200
    ori $v1, $v1, 0x7C00
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(story_piece_256_balloon)
    lw $v1, %lo(story_piece_256_balloon)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0x600
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC250)
    lw $v0, %lo(D_800DC250)($v0)
    lui $a0, %hi(D_800DC254)
    lw $a0, %lo(D_800DC254)($a0)
    addiu $a3, $zero, -0x1
    lui $at, %hi(D_800DBD10)
    sw $zero, %lo(D_800DBD10)($at)
    lui $at, %hi(D_800DBCFC)
    sw $v1, %lo(D_800DBCFC)($at)
    lui $v1, 0xFFF6
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBD00)
    sw $v0, %lo(D_800DBD00)($at)
    lui $at, %hi(D_800DBD04)
    sw $a0, %lo(D_800DBD04)($at)
.L800B22D0:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B230C
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B231C
     addu $a2, $v1, $zero
.L800B230C:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B22D0
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B231C:
    beq $a2, $zero, .L800B239C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B2340:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B2340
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
.L800B239C:
    jal PlaceStoryTrees
     addu $a0, $t2, $zero
.L800B23A4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BD518 PlaceStoryPiece233Trees
# WHAT IT DOES: Puts four trees on a piece of the wood that has nothing else.
# HOW: Only when the piece is drawn for the first time: one call of the routine that puts four trees on a piece. The
#      table of the pieces names it for 21 pieces from 233 to 259.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece233Trees, "ax", @progbits
.globl PlaceStoryPiece233Trees
PlaceStoryPiece233Trees:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800BD52C
     sw $ra, 0x10($sp)
    jal PlaceStoryTrees
     nop
.L800BD52C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
