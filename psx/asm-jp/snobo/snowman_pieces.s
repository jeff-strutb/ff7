# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800B23B4 PlaceStoryPiece265Snowmen
# WHAT IT DOES: Puts two chocobos made of snow and a balloon worth one point on piece 265 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: two figures of snow with model 236, turned by
#      2560 (4096 is a full turn), at the two places of a table; a balloon of kind 0, turned by 2560, 160 pixels
#      above its place. The figures have the routine that hops.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece265Snowmen, "ax", @progbits
.globl PlaceStoryPiece265Snowmen
PlaceStoryPiece265Snowmen:
    beq $a1, $zero, .L800B2798
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_265_snowmen)
    lw $a0, %lo(story_piece_265_snowmen)($a0)
    lui $v1, %hi(D_800DC25C)
    lw $v1, %lo(D_800DC25C)($v1)
    lui $a1, %hi(D_800DC260)
    lw $a1, %lo(D_800DC260)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(HopStorySnowman)
    addiu $v0, $v0, %lo(HopStorySnowman)
    lui $at, %hi(D_800DBACC)
    sw $v0, %lo(D_800DBACC)($at)
    lui $at, %hi(D_800DBABC)
    sw $a0, %lo(D_800DBABC)($at)
    lui $at, %hi(D_800DBAC8)
    sw $v1, %lo(D_800DBAC8)($at)
    lui $at, %hi(D_800DBAC0)
    sw $v1, %lo(D_800DBAC0)($at)
    lui $at, %hi(D_800DBAC4)
    sw $a1, %lo(D_800DBAC4)($at)
.L800B2438:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B2474
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B2484
     addu $a2, $v1, $zero
.L800B2474:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B2438
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B2484:
    beq $a2, $zero, .L800B2504
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B24A8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B24A8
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
.L800B2504:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC264)
    lw $a0, %lo(D_800DC264)($a0)
    lui $v1, %hi(D_800DC268)
    lw $v1, %lo(D_800DC268)($v1)
    lui $a1, %hi(D_800DC26C)
    lw $a1, %lo(D_800DC26C)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(HopStorySnowman)
    addiu $v0, $v0, %lo(HopStorySnowman)
    lui $at, %hi(D_800DBACC)
    sw $v0, %lo(D_800DBACC)($at)
    lui $at, %hi(D_800DBABC)
    sw $a0, %lo(D_800DBABC)($at)
    lui $at, %hi(D_800DBAC8)
    sw $v1, %lo(D_800DBAC8)($at)
    lui $at, %hi(D_800DBAC0)
    sw $v1, %lo(D_800DBAC0)($at)
    lui $at, %hi(D_800DBAC4)
    sw $a1, %lo(D_800DBAC4)($at)
.L800B2580:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B25BC
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B25CC
     addu $a2, $v1, $zero
.L800B25BC:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B2580
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B25CC:
    beq $a2, $zero, .L800B264C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B25F0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B25F0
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
.L800B264C:
    lui $v1, 0x200
    ori $v1, $v1, 0x7C00
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(story_piece_265_balloon)
    lw $v1, %lo(story_piece_265_balloon)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC274)
    lw $v0, %lo(D_800DC274)($v0)
    lui $a0, %hi(D_800DC278)
    lw $a0, %lo(D_800DC278)($a0)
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
.L800B26CC:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B2708
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B2718
     addu $a2, $v1, $zero
.L800B2708:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B26CC
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B2718:
    beq $a2, $zero, .L800B2798
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B273C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B273C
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
.L800B2798:
    jr $ra
     nop

# @routine snobo 800B27A0 PlaceStoryPiece269Snowman
# WHAT IT DOES: Puts a chocobo made of snow on piece 269 of the course.
# HOW: Only when the piece is drawn for the first time: a figure of snow with model 236, turned by 3525 (4096 is a
#      full turn), at its one place. It has the routine that hops.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece269Snowman, "ax", @progbits
.globl PlaceStoryPiece269Snowman
PlaceStoryPiece269Snowman:
    beq $a1, $zero, .L800B28EC
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_269_snowman)
    lw $a0, %lo(story_piece_269_snowman)($a0)
    lui $v1, %hi(D_800DC280)
    lw $v1, %lo(D_800DC280)($v1)
    lui $a1, %hi(D_800DC284)
    lw $a1, %lo(D_800DC284)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0xDC5
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(HopStorySnowman)
    addiu $v0, $v0, %lo(HopStorySnowman)
    lui $at, %hi(D_800DBACC)
    sw $v0, %lo(D_800DBACC)($at)
    lui $at, %hi(D_800DBABC)
    sw $a0, %lo(D_800DBABC)($at)
    lui $at, %hi(D_800DBAC8)
    sw $v1, %lo(D_800DBAC8)($at)
    lui $at, %hi(D_800DBAC0)
    sw $v1, %lo(D_800DBAC0)($at)
    lui $at, %hi(D_800DBAC4)
    sw $a1, %lo(D_800DBAC4)($at)
.L800B2820:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B285C
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B286C
     addu $a2, $v1, $zero
.L800B285C:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B2820
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B286C:
    beq $a2, $zero, .L800B28EC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B2890:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B2890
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
.L800B28EC:
    jr $ra
     nop

# @routine snobo 800B28F4 PlaceStoryPiece270Snowmen
# WHAT IT DOES: Puts two chocobos made of snow and a balloon worth three points on piece 270 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: two figures of snow with model 236, turned by
#      3653 (4096 is a full turn), at the two places of a table; a balloon of kind 1, turned by 3624, 160 pixels
#      above its place. The figures have the routine that hops.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece270Snowmen, "ax", @progbits
.globl PlaceStoryPiece270Snowmen
PlaceStoryPiece270Snowmen:
    beq $a1, $zero, .L800B2CDC
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_270_snowmen)
    lw $a0, %lo(story_piece_270_snowmen)($a0)
    lui $v1, %hi(D_800DC28C)
    lw $v1, %lo(D_800DC28C)($v1)
    lui $a1, %hi(D_800DC290)
    lw $a1, %lo(D_800DC290)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0xE45
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(HopStorySnowman)
    addiu $v0, $v0, %lo(HopStorySnowman)
    lui $at, %hi(D_800DBACC)
    sw $v0, %lo(D_800DBACC)($at)
    lui $at, %hi(D_800DBABC)
    sw $a0, %lo(D_800DBABC)($at)
    lui $at, %hi(D_800DBAC8)
    sw $v1, %lo(D_800DBAC8)($at)
    lui $at, %hi(D_800DBAC0)
    sw $v1, %lo(D_800DBAC0)($at)
    lui $at, %hi(D_800DBAC4)
    sw $a1, %lo(D_800DBAC4)($at)
.L800B2978:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B29B4
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B29C4
     addu $a2, $v1, $zero
.L800B29B4:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B2978
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B29C4:
    beq $a2, $zero, .L800B2A44
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B29E8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B29E8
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
.L800B2A44:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC294)
    lw $a0, %lo(D_800DC294)($a0)
    lui $v1, %hi(D_800DC298)
    lw $v1, %lo(D_800DC298)($v1)
    lui $a1, %hi(D_800DC29C)
    lw $a1, %lo(D_800DC29C)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0xE45
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(HopStorySnowman)
    addiu $v0, $v0, %lo(HopStorySnowman)
    lui $at, %hi(D_800DBACC)
    sw $v0, %lo(D_800DBACC)($at)
    lui $at, %hi(D_800DBABC)
    sw $a0, %lo(D_800DBABC)($at)
    lui $at, %hi(D_800DBAC8)
    sw $v1, %lo(D_800DBAC8)($at)
    lui $at, %hi(D_800DBAC0)
    sw $v1, %lo(D_800DBAC0)($at)
    lui $at, %hi(D_800DBAC4)
    sw $a1, %lo(D_800DBAC4)($at)
.L800B2AC0:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B2AFC
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B2B0C
     addu $a2, $v1, $zero
.L800B2AFC:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B2AC0
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B2B0C:
    beq $a2, $zero, .L800B2B8C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B2B30:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B2B30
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
.L800B2B8C:
    lui $v1, 0x200
    ori $v1, $v1, 0x7C40
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(story_piece_270_balloon)
    lw $v1, %lo(story_piece_270_balloon)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800DBD10)
    sw $v0, %lo(D_800DBD10)($at)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xE28
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC2A4)
    lw $v0, %lo(D_800DC2A4)($v0)
    lui $a0, %hi(D_800DC2A8)
    lw $a0, %lo(D_800DC2A8)($a0)
    addiu $a3, $zero, -0x1
    lui $at, %hi(D_800DBCFC)
    sw $v1, %lo(D_800DBCFC)($at)
    lui $v1, 0xFFF6
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBD00)
    sw $v0, %lo(D_800DBD00)($at)
    lui $at, %hi(D_800DBD04)
    sw $a0, %lo(D_800DBD04)($at)
.L800B2C10:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B2C4C
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B2C5C
     addu $a2, $v1, $zero
.L800B2C4C:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B2C10
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B2C5C:
    beq $a2, $zero, .L800B2CDC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B2C80:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B2C80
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
.L800B2CDC:
    jr $ra
     nop

# @routine snobo 800BB580 PlaceStoryPiece557Snowmen
# WHAT IT DOES: Puts three chocobos made of snow on piece 557 of the course.
# HOW: Only when the piece is drawn for the first time: three figures of snow with model 236, turned by 4779 (4096 is
#      a full turn), at the three places of a table. They have the routine that hops.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece557Snowmen, "ax", @progbits
.globl PlaceStoryPiece557Snowmen
PlaceStoryPiece557Snowmen:
    beq $a1, $zero, .L800BB95C
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_557_snowmen)
    lw $a0, %lo(story_piece_557_snowmen)($a0)
    lui $v1, %hi(D_800DCD3C)
    lw $v1, %lo(D_800DCD3C)($v1)
    lui $a1, %hi(D_800DCD40)
    lw $a1, %lo(D_800DCD40)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0x12AB
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(HopStorySnowman)
    addiu $v0, $v0, %lo(HopStorySnowman)
    lui $at, %hi(D_800DBACC)
    sw $v0, %lo(D_800DBACC)($at)
    lui $at, %hi(D_800DBABC)
    sw $a0, %lo(D_800DBABC)($at)
    lui $at, %hi(D_800DBAC8)
    sw $v1, %lo(D_800DBAC8)($at)
    lui $at, %hi(D_800DBAC0)
    sw $v1, %lo(D_800DBAC0)($at)
    lui $at, %hi(D_800DBAC4)
    sw $a1, %lo(D_800DBAC4)($at)
.L800BB604:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BB640
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BB650
     addu $a2, $v1, $zero
.L800BB640:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BB604
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BB650:
    beq $a2, $zero, .L800BB6D0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BB674:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BB674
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
.L800BB6D0:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DCD44)
    lw $a0, %lo(D_800DCD44)($a0)
    lui $v1, %hi(D_800DCD48)
    lw $v1, %lo(D_800DCD48)($v1)
    lui $a1, %hi(D_800DCD4C)
    lw $a1, %lo(D_800DCD4C)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0x12AB
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(HopStorySnowman)
    addiu $v0, $v0, %lo(HopStorySnowman)
    lui $at, %hi(D_800DBACC)
    sw $v0, %lo(D_800DBACC)($at)
    lui $at, %hi(D_800DBABC)
    sw $a0, %lo(D_800DBABC)($at)
    lui $at, %hi(D_800DBAC8)
    sw $v1, %lo(D_800DBAC8)($at)
    lui $at, %hi(D_800DBAC0)
    sw $v1, %lo(D_800DBAC0)($at)
    lui $at, %hi(D_800DBAC4)
    sw $a1, %lo(D_800DBAC4)($at)
.L800BB74C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BB788
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BB798
     addu $a2, $v1, $zero
.L800BB788:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BB74C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BB798:
    beq $a2, $zero, .L800BB818
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BB7BC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BB7BC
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
.L800BB818:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DCD50)
    lw $a0, %lo(D_800DCD50)($a0)
    lui $v1, %hi(D_800DCD54)
    lw $v1, %lo(D_800DCD54)($v1)
    lui $a1, %hi(D_800DCD58)
    lw $a1, %lo(D_800DCD58)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0x12AB
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(HopStorySnowman)
    addiu $v0, $v0, %lo(HopStorySnowman)
    lui $at, %hi(D_800DBACC)
    sw $v0, %lo(D_800DBACC)($at)
    lui $at, %hi(D_800DBABC)
    sw $a0, %lo(D_800DBABC)($at)
    lui $at, %hi(D_800DBAC8)
    sw $v1, %lo(D_800DBAC8)($at)
    lui $at, %hi(D_800DBAC0)
    sw $v1, %lo(D_800DBAC0)($at)
    lui $at, %hi(D_800DBAC4)
    sw $a1, %lo(D_800DBAC4)($at)
.L800BB890:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BB8CC
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BB8DC
     addu $a2, $v1, $zero
.L800BB8CC:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BB890
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BB8DC:
    beq $a2, $zero, .L800BB95C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BB900:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BB900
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
.L800BB95C:
    jr $ra
     nop

# @routine snobo 800BB964 PlaceStoryPiece558Snowmen
# WHAT IT DOES: Puts two chocobos made of snow on piece 558 of the course.
# HOW: Only when the piece is drawn for the first time: two figures of snow with model 236, turned by 4779 (4096 is a
#      full turn), at the two places of a table. They have the routine that hops.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece558Snowmen, "ax", @progbits
.globl PlaceStoryPiece558Snowmen
PlaceStoryPiece558Snowmen:
    beq $a1, $zero, .L800BBBF8
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_558_snowmen)
    lw $a0, %lo(story_piece_558_snowmen)($a0)
    lui $v1, %hi(D_800DCD60)
    lw $v1, %lo(D_800DCD60)($v1)
    lui $a1, %hi(D_800DCD64)
    lw $a1, %lo(D_800DCD64)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0x12AB
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(HopStorySnowman)
    addiu $v0, $v0, %lo(HopStorySnowman)
    lui $at, %hi(D_800DBACC)
    sw $v0, %lo(D_800DBACC)($at)
    lui $at, %hi(D_800DBABC)
    sw $a0, %lo(D_800DBABC)($at)
    lui $at, %hi(D_800DBAC8)
    sw $v1, %lo(D_800DBAC8)($at)
    lui $at, %hi(D_800DBAC0)
    sw $v1, %lo(D_800DBAC0)($at)
    lui $at, %hi(D_800DBAC4)
    sw $a1, %lo(D_800DBAC4)($at)
.L800BB9E8:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BBA24
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BBA34
     addu $a2, $v1, $zero
.L800BBA24:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BB9E8
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BBA34:
    beq $a2, $zero, .L800BBAB4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BBA58:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BBA58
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
.L800BBAB4:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DCD68)
    lw $a0, %lo(D_800DCD68)($a0)
    lui $v1, %hi(D_800DCD6C)
    lw $v1, %lo(D_800DCD6C)($v1)
    lui $a1, %hi(D_800DCD70)
    lw $a1, %lo(D_800DCD70)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0x12AB
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(HopStorySnowman)
    addiu $v0, $v0, %lo(HopStorySnowman)
    lui $at, %hi(D_800DBACC)
    sw $v0, %lo(D_800DBACC)($at)
    lui $at, %hi(D_800DBABC)
    sw $a0, %lo(D_800DBABC)($at)
    lui $at, %hi(D_800DBAC8)
    sw $v1, %lo(D_800DBAC8)($at)
    lui $at, %hi(D_800DBAC0)
    sw $v1, %lo(D_800DBAC0)($at)
    lui $at, %hi(D_800DBAC4)
    sw $a1, %lo(D_800DBAC4)($at)
.L800BBB2C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BBB68
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BBB78
     addu $a2, $v1, $zero
.L800BBB68:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BBB2C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BBB78:
    beq $a2, $zero, .L800BBBF8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BBB9C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BBB9C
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
.L800BBBF8:
    jr $ra
     nop

# @routine snobo 800BBC00 PlaceStoryPiece559Snowmen
# WHAT IT DOES: Puts three chocobos made of snow on piece 559 of the course.
# HOW: Only when the piece is drawn for the first time: three figures of snow with model 236, turned by 4779 (4096 is
#      a full turn), at the three places of a table. They have the routine that hops.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece559Snowmen, "ax", @progbits
.globl PlaceStoryPiece559Snowmen
PlaceStoryPiece559Snowmen:
    beq $a1, $zero, .L800BBFDC
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_559_snowmen)
    lw $a0, %lo(story_piece_559_snowmen)($a0)
    lui $v1, %hi(D_800DCD78)
    lw $v1, %lo(D_800DCD78)($v1)
    lui $a1, %hi(D_800DCD7C)
    lw $a1, %lo(D_800DCD7C)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0x12AB
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(HopStorySnowman)
    addiu $v0, $v0, %lo(HopStorySnowman)
    lui $at, %hi(D_800DBACC)
    sw $v0, %lo(D_800DBACC)($at)
    lui $at, %hi(D_800DBABC)
    sw $a0, %lo(D_800DBABC)($at)
    lui $at, %hi(D_800DBAC8)
    sw $v1, %lo(D_800DBAC8)($at)
    lui $at, %hi(D_800DBAC0)
    sw $v1, %lo(D_800DBAC0)($at)
    lui $at, %hi(D_800DBAC4)
    sw $a1, %lo(D_800DBAC4)($at)
.L800BBC84:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BBCC0
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BBCD0
     addu $a2, $v1, $zero
.L800BBCC0:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BBC84
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BBCD0:
    beq $a2, $zero, .L800BBD50
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BBCF4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BBCF4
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
.L800BBD50:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DCD80)
    lw $a0, %lo(D_800DCD80)($a0)
    lui $v1, %hi(D_800DCD84)
    lw $v1, %lo(D_800DCD84)($v1)
    lui $a1, %hi(D_800DCD88)
    lw $a1, %lo(D_800DCD88)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0x12AB
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(HopStorySnowman)
    addiu $v0, $v0, %lo(HopStorySnowman)
    lui $at, %hi(D_800DBACC)
    sw $v0, %lo(D_800DBACC)($at)
    lui $at, %hi(D_800DBABC)
    sw $a0, %lo(D_800DBABC)($at)
    lui $at, %hi(D_800DBAC8)
    sw $v1, %lo(D_800DBAC8)($at)
    lui $at, %hi(D_800DBAC0)
    sw $v1, %lo(D_800DBAC0)($at)
    lui $at, %hi(D_800DBAC4)
    sw $a1, %lo(D_800DBAC4)($at)
.L800BBDCC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BBE08
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BBE18
     addu $a2, $v1, $zero
.L800BBE08:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BBDCC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BBE18:
    beq $a2, $zero, .L800BBE98
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BBE3C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BBE3C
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
.L800BBE98:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DCD8C)
    lw $a0, %lo(D_800DCD8C)($a0)
    lui $v1, %hi(D_800DCD90)
    lw $v1, %lo(D_800DCD90)($v1)
    lui $a1, %hi(D_800DCD94)
    lw $a1, %lo(D_800DCD94)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0x12AB
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(HopStorySnowman)
    addiu $v0, $v0, %lo(HopStorySnowman)
    lui $at, %hi(D_800DBACC)
    sw $v0, %lo(D_800DBACC)($at)
    lui $at, %hi(D_800DBABC)
    sw $a0, %lo(D_800DBABC)($at)
    lui $at, %hi(D_800DBAC8)
    sw $v1, %lo(D_800DBAC8)($at)
    lui $at, %hi(D_800DBAC0)
    sw $v1, %lo(D_800DBAC0)($at)
    lui $at, %hi(D_800DBAC4)
    sw $a1, %lo(D_800DBAC4)($at)
.L800BBF10:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BBF4C
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BBF5C
     addu $a2, $v1, $zero
.L800BBF4C:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BBF10
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BBF5C:
    beq $a2, $zero, .L800BBFDC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BBF80:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BBF80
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
.L800BBFDC:
    jr $ra
     nop

# @routine snobo 800BBFE4 PlaceStoryPiece560Snowmen
# WHAT IT DOES: Puts two chocobos made of snow on piece 560 of the course.
# HOW: Only when the piece is drawn for the first time: two figures of snow with model 236, turned by 4779 (4096 is a
#      full turn), at the two places of a table. They have the routine that hops.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece560Snowmen, "ax", @progbits
.globl PlaceStoryPiece560Snowmen
PlaceStoryPiece560Snowmen:
    beq $a1, $zero, .L800BC278
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(story_piece_560_snowmen)
    lw $a0, %lo(story_piece_560_snowmen)($a0)
    lui $v1, %hi(D_800DCD9C)
    lw $v1, %lo(D_800DCD9C)($v1)
    lui $a1, %hi(D_800DCDA0)
    lw $a1, %lo(D_800DCDA0)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0x12AB
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(HopStorySnowman)
    addiu $v0, $v0, %lo(HopStorySnowman)
    lui $at, %hi(D_800DBACC)
    sw $v0, %lo(D_800DBACC)($at)
    lui $at, %hi(D_800DBABC)
    sw $a0, %lo(D_800DBABC)($at)
    lui $at, %hi(D_800DBAC8)
    sw $v1, %lo(D_800DBAC8)($at)
    lui $at, %hi(D_800DBAC0)
    sw $v1, %lo(D_800DBAC0)($at)
    lui $at, %hi(D_800DBAC4)
    sw $a1, %lo(D_800DBAC4)($at)
.L800BC068:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BC0A4
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BC0B4
     addu $a2, $v1, $zero
.L800BC0A4:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BC068
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BC0B4:
    beq $a2, $zero, .L800BC134
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BC0D8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BC0D8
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
.L800BC134:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DCDA4)
    lw $a0, %lo(D_800DCDA4)($a0)
    lui $v1, %hi(D_800DCDA8)
    lw $v1, %lo(D_800DCDA8)($v1)
    lui $a1, %hi(D_800DCDAC)
    lw $a1, %lo(D_800DCDAC)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0x12AB
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(HopStorySnowman)
    addiu $v0, $v0, %lo(HopStorySnowman)
    lui $at, %hi(D_800DBACC)
    sw $v0, %lo(D_800DBACC)($at)
    lui $at, %hi(D_800DBABC)
    sw $a0, %lo(D_800DBABC)($at)
    lui $at, %hi(D_800DBAC8)
    sw $v1, %lo(D_800DBAC8)($at)
    lui $at, %hi(D_800DBAC0)
    sw $v1, %lo(D_800DBAC0)($at)
    lui $at, %hi(D_800DBAC4)
    sw $a1, %lo(D_800DBAC4)($at)
.L800BC1AC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BC1E8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BC1F8
     addu $a2, $v1, $zero
.L800BC1E8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BC1AC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BC1F8:
    beq $a2, $zero, .L800BC278
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BC21C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BC21C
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
.L800BC278:
    jr $ra
     nop

# @routine snobo 800BC280 PlaceStoryPiece561BigSnowmen
# WHAT IT DOES: Puts two big chocobos made of snow on piece 561 of the course.
# HOW: Only when the piece is drawn for the first time: two big figures of snow with model 236, turned by 683 (4096
#      is a full turn), at the two places of a table. They are the small one at twice its size.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece561BigSnowmen, "ax", @progbits
.globl PlaceStoryPiece561BigSnowmen
PlaceStoryPiece561BigSnowmen:
    beq $a1, $zero, .L800BC4E4
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_561_big_snowmen)
    lw $v1, %lo(story_piece_561_big_snowmen)($v1)
    lui $a0, %hi(D_800DCDB4)
    lw $a0, %lo(D_800DCDB4)($a0)
    lui $a1, %hi(D_800DCDB8)
    lw $a1, %lo(D_800DCDB8)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_big_snowman_template)
    sh $v0, %lo(story_big_snowman_template)($at)
    ori $v0, $zero, 0x2AB
    lui $at, %hi(D_800DBAFC)
    sh $v0, %lo(D_800DBAFC)($at)
    lui $at, %hi(D_800DBB04)
    sw $v1, %lo(D_800DBB04)($at)
    lui $at, %hi(D_800DBB08)
    sw $a0, %lo(D_800DBB08)($at)
    lui $at, %hi(D_800DBB0C)
    sw $a1, %lo(D_800DBB0C)($at)
.L800BC2EC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BC328
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BC338
     addu $a2, $v1, $zero
.L800BC328:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BC2EC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BC338:
    beq $a2, $zero, .L800BC3B8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_big_snowman_template)
    addiu $a3, $a3, %lo(story_big_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800BC35C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BC35C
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
.L800BC3B8:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(D_800DCDBC)
    lw $v1, %lo(D_800DCDBC)($v1)
    lui $a0, %hi(D_800DCDC0)
    lw $a0, %lo(D_800DCDC0)($a0)
    lui $a1, %hi(D_800DCDC4)
    lw $a1, %lo(D_800DCDC4)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_big_snowman_template)
    sh $v0, %lo(story_big_snowman_template)($at)
    ori $v0, $zero, 0x2AB
    lui $at, %hi(D_800DBAFC)
    sh $v0, %lo(D_800DBAFC)($at)
    lui $at, %hi(D_800DBB04)
    sw $v1, %lo(D_800DBB04)($at)
    lui $at, %hi(D_800DBB08)
    sw $a0, %lo(D_800DBB08)($at)
    lui $at, %hi(D_800DBB0C)
    sw $a1, %lo(D_800DBB0C)($at)
.L800BC418:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BC454
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BC464
     addu $a2, $v1, $zero
.L800BC454:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BC418
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BC464:
    beq $a2, $zero, .L800BC4E4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_big_snowman_template)
    addiu $a3, $a3, %lo(story_big_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BC488:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BC488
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
.L800BC4E4:
    jr $ra
     nop

# @routine snobo 800BD008 PlaceStoryPiece50BigSnowman
# WHAT IT DOES: Puts a big snowman on piece 50 of the course.
# HOW: Only when the piece is drawn for the first time: a big figure of snow with model 234, turned by 1830 (4096 is
#      a full turn), at its one place. It is the small one at twice its size.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece50BigSnowman, "ax", @progbits
.globl PlaceStoryPiece50BigSnowman
PlaceStoryPiece50BigSnowman:
    beq $a1, $zero, .L800BD13C
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_50_big_snowman)
    lw $v1, %lo(story_piece_50_big_snowman)($v1)
    lui $a0, %hi(D_800DC094)
    lw $a0, %lo(D_800DC094)($a0)
    lui $a1, %hi(D_800DC098)
    lw $a1, %lo(D_800DC098)($a1)
    ori $v0, $zero, 0xEA
    lui $at, %hi(story_big_snowman_template)
    sh $v0, %lo(story_big_snowman_template)($at)
    ori $v0, $zero, 0x726
    lui $at, %hi(D_800DBAFC)
    sh $v0, %lo(D_800DBAFC)($at)
    lui $at, %hi(D_800DBB04)
    sw $v1, %lo(D_800DBB04)($at)
    lui $at, %hi(D_800DBB08)
    sw $a0, %lo(D_800DBB08)($at)
    lui $at, %hi(D_800DBB0C)
    sw $a1, %lo(D_800DBB0C)($at)
.L800BD070:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BD0AC
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BD0BC
     addu $a2, $v1, $zero
.L800BD0AC:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BD070
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BD0BC:
    beq $a2, $zero, .L800BD13C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_big_snowman_template)
    addiu $a3, $a3, %lo(story_big_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BD0E0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BD0E0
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
.L800BD13C:
    jr $ra
     nop

# @routine snobo 800BD3CC PlaceStoryPiece115BigSnowman
# WHAT IT DOES: Puts a big snowman on piece 115 of the course.
# HOW: Only when the piece is drawn for the first time: a big figure of snow with model 234, turned by 3584 (4096 is
#      a full turn), at its one place. It is the small one at twice its size.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece115BigSnowman, "ax", @progbits
.globl PlaceStoryPiece115BigSnowman
PlaceStoryPiece115BigSnowman:
    beq $a1, $zero, .L800BD500
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_115_big_snowman)
    lw $v1, %lo(story_piece_115_big_snowman)($v1)
    lui $a0, %hi(D_800DC124)
    lw $a0, %lo(D_800DC124)($a0)
    lui $a1, %hi(D_800DC128)
    lw $a1, %lo(D_800DC128)($a1)
    ori $v0, $zero, 0xEA
    lui $at, %hi(story_big_snowman_template)
    sh $v0, %lo(story_big_snowman_template)($at)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_800DBAFC)
    sh $v0, %lo(D_800DBAFC)($at)
    lui $at, %hi(D_800DBB04)
    sw $v1, %lo(D_800DBB04)($at)
    lui $at, %hi(D_800DBB08)
    sw $a0, %lo(D_800DBB08)($at)
    lui $at, %hi(D_800DBB0C)
    sw $a1, %lo(D_800DBB0C)($at)
.L800BD434:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BD470
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BD480
     addu $a2, $v1, $zero
.L800BD470:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BD434
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BD480:
    beq $a2, $zero, .L800BD500
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_big_snowman_template)
    addiu $a3, $a3, %lo(story_big_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BD4A4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BD4A4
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
.L800BD500:
    jr $ra
     nop

# @routine snobo 800BD53C PlaceStoryPiece277BigSnowman
# WHAT IT DOES: Puts a big chocobo made of snow on piece 277 of the course.
# HOW: Only when the piece is drawn for the first time: a big figure of snow with model 236, turned by 3925 (4096 is
#      a full turn), at its one place. It is the small one at twice its size.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece277BigSnowman, "ax", @progbits
.globl PlaceStoryPiece277BigSnowman
PlaceStoryPiece277BigSnowman:
    beq $a1, $zero, .L800BD670
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $v1, %hi(story_piece_277_big_snowman)
    lw $v1, %lo(story_piece_277_big_snowman)($v1)
    lui $a0, %hi(D_800DC2B0)
    lw $a0, %lo(D_800DC2B0)($a0)
    lui $a1, %hi(D_800DC2B4)
    lw $a1, %lo(D_800DC2B4)($a1)
    ori $v0, $zero, 0xEC
    lui $at, %hi(story_big_snowman_template)
    sh $v0, %lo(story_big_snowman_template)($at)
    ori $v0, $zero, 0xF55
    lui $at, %hi(D_800DBAFC)
    sh $v0, %lo(D_800DBAFC)($at)
    lui $at, %hi(D_800DBB04)
    sw $v1, %lo(D_800DBB04)($at)
    lui $at, %hi(D_800DBB08)
    sw $a0, %lo(D_800DBB08)($at)
    lui $at, %hi(D_800DBB0C)
    sw $a1, %lo(D_800DBB0C)($at)
.L800BD5A4:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BD5E0
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BD5F0
     addu $a2, $v1, $zero
.L800BD5E0:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800BD5A4
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BD5F0:
    beq $a2, $zero, .L800BD670
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_big_snowman_template)
    addiu $a3, $a3, %lo(story_big_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BD614:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BD614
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
.L800BD670:
    jr $ra
     nop
