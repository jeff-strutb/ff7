# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800B2CE4 PlaceStoryPiece301Balloon
# WHAT IT DOES: Puts a balloon worth no points on piece 301 of the course, when the rider has more than 60 points.
# HOW: Only when the piece is drawn for the first time, and with more than 60 points from the count at piece 278: a
#      balloon of kind 3, turned by 3043 (4096 is a full turn), 160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece301Balloon, "ax", @progbits
.globl PlaceStoryPiece301Balloon
PlaceStoryPiece301Balloon:
    beq $a1, $zero, .L800B2E54
     nop
    lui $v0, %hi(total_points)
    lh $v0, %lo(total_points)($v0)
    nop
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800B2E54
     addu $t2, $a0, $zero
    lui $v1, 0x200
    ori $v1, $v1, 0x7CC0
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(story_piece_301_balloon)
    lw $v1, %lo(story_piece_301_balloon)($v1)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_800DBD10)
    sw $v0, %lo(D_800DBD10)($at)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xBE3
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC2BC)
    lw $v0, %lo(D_800DC2BC)($v0)
    lui $a0, %hi(D_800DC2C0)
    lw $a0, %lo(D_800DC2C0)($a0)
    addiu $a3, $zero, -0x1
    lui $at, %hi(D_800DBCFC)
    sw $v1, %lo(D_800DBCFC)($at)
    lui $v1, 0xFFF6
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBD00)
    sw $v0, %lo(D_800DBD00)($at)
    lui $at, %hi(D_800DBD04)
    sw $a0, %lo(D_800DBD04)($at)
.L800B2D88:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B2DC4
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B2DD4
     addu $a2, $v1, $zero
.L800B2DC4:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B2D88
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B2DD4:
    beq $a2, $zero, .L800B2E54
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B2DF8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B2DF8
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
.L800B2E54:
    jr $ra
     nop

# @routine snobo 800B6050 PlaceStoryPiece401Balloon
# WHAT IT DOES: Puts a balloon worth no points on piece 401 of the course, when the rider has more than 80 points.
# HOW: Only when the piece is drawn for the first time, and with more than 80 points from the count at piece 278: a
#      balloon of kind 3, turned by 2389 (4096 is a full turn), 160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece401Balloon, "ax", @progbits
.globl PlaceStoryPiece401Balloon
PlaceStoryPiece401Balloon:
    beq $a1, $zero, .L800B61C0
     nop
    lui $v0, %hi(total_points)
    lh $v0, %lo(total_points)($v0)
    nop
    slti $v0, $v0, 0x51
    bne $v0, $zero, .L800B61C0
     addu $t2, $a0, $zero
    lui $v1, 0x200
    ori $v1, $v1, 0x7CC0
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(story_piece_401_balloon)
    lw $v1, %lo(story_piece_401_balloon)($v1)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_800DBD10)
    sw $v0, %lo(D_800DBD10)($at)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0x955
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC770)
    lw $v0, %lo(D_800DC770)($v0)
    lui $a0, %hi(D_800DC774)
    lw $a0, %lo(D_800DC774)($a0)
    addiu $a3, $zero, -0x1
    lui $at, %hi(D_800DBCFC)
    sw $v1, %lo(D_800DBCFC)($at)
    lui $v1, 0xFFF6
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBD00)
    sw $v0, %lo(D_800DBD00)($at)
    lui $at, %hi(D_800DBD04)
    sw $a0, %lo(D_800DBD04)($at)
.L800B60F4:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B6130
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B6140
     addu $a2, $v1, $zero
.L800B6130:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B60F4
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B6140:
    beq $a2, $zero, .L800B61C0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B6164:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B6164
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
.L800B61C0:
    jr $ra
     nop

# @routine snobo 800BB408 PlaceStoryPiece501Balloon
# WHAT IT DOES: Puts a balloon worth no points on piece 501 of the course, when the rider has more than 80 points.
# HOW: Only when the piece is drawn for the first time, and with more than 80 points from the count at piece 278: a
#      balloon of kind 3, turned by 1925 (4096 is a full turn), 160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece501Balloon, "ax", @progbits
.globl PlaceStoryPiece501Balloon
PlaceStoryPiece501Balloon:
    beq $a1, $zero, .L800BB578
     nop
    lui $v0, %hi(total_points)
    lh $v0, %lo(total_points)($v0)
    nop
    slti $v0, $v0, 0x51
    bne $v0, $zero, .L800BB578
     addu $t2, $a0, $zero
    lui $v1, 0x200
    ori $v1, $v1, 0x7CC0
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(story_piece_501_balloon)
    lw $v1, %lo(story_piece_501_balloon)($v1)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_800DBD10)
    sw $v0, %lo(D_800DBD10)($at)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0x785
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DCB00)
    lw $v0, %lo(D_800DCB00)($v0)
    lui $a0, %hi(D_800DCB04)
    lw $a0, %lo(D_800DCB04)($a0)
    addiu $a3, $zero, -0x1
    lui $at, %hi(D_800DBCFC)
    sw $v1, %lo(D_800DBCFC)($at)
    lui $v1, 0xFFF6
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBD00)
    sw $v0, %lo(D_800DBD00)($at)
    lui $at, %hi(D_800DBD04)
    sw $a0, %lo(D_800DBD04)($at)
.L800BB4AC:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800BB4E8
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800BB4F8
     addu $a2, $v1, $zero
.L800BB4E8:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800BB4AC
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800BB4F8:
    beq $a2, $zero, .L800BB578
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800BB51C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800BB51C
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
.L800BB578:
    jr $ra
     nop
