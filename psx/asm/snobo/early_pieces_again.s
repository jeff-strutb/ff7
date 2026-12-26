# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800B00A0 PlaceStoryPiece146Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 146 of the course.
# HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2560 (4096 is a full turn),
#      160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece146Balloon, "ax", @progbits
.globl PlaceStoryPiece146Balloon
PlaceStoryPiece146Balloon:
    beq $a1, $zero, .L800B01F4
     addu $t2, $a0, $zero
    lui $v1, 0x200
    ori $v1, $v1, 0x7C00
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(piece_146_balloon_place)
    lw $v1, %lo(piece_146_balloon_place)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC160)
    lw $v0, %lo(D_800DC160)($v0)
    lui $a0, %hi(D_800DC164)
    lw $a0, %lo(D_800DC164)($a0)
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
.L800B0128:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B0164
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B0174
     addu $a2, $v1, $zero
.L800B0164:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B0128
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B0174:
    beq $a2, $zero, .L800B01F4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B0198:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B0198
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
.L800B01F4:
    jr $ra
     nop

# @routine snobo 800B035C PlaceStoryPiece156Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 156 of the course.
# HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2560 (4096 is a full turn),
#      160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece156Balloon, "ax", @progbits
.globl PlaceStoryPiece156Balloon
PlaceStoryPiece156Balloon:
    beq $a1, $zero, .L800B04B0
     addu $t2, $a0, $zero
    lui $v1, 0x200
    ori $v1, $v1, 0x7C00
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(piece_156_balloon_place)
    lw $v1, %lo(piece_156_balloon_place)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC178)
    lw $v0, %lo(D_800DC178)($v0)
    lui $a0, %hi(D_800DC17C)
    lw $a0, %lo(D_800DC17C)($a0)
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
.L800B03E4:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B0420
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B0430
     addu $a2, $v1, $zero
.L800B0420:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B03E4
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B0430:
    beq $a2, $zero, .L800B04B0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B0454:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B0454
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
.L800B04B0:
    jr $ra
     nop
