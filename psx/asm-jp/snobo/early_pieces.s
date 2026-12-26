# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800ADDD8 PlaceStoryPiece8Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 8 of the course.
# HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2048 (4096 is a full turn),
#      160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece8Balloon, "ax", @progbits
.globl PlaceStoryPiece8Balloon
PlaceStoryPiece8Balloon:
    beq $a1, $zero, .L800ADF2C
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
    lui $v1, %hi(piece_8_balloon_place)
    lw $v1, %lo(piece_8_balloon_place)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0x800
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DBFD4)
    lw $v0, %lo(D_800DBFD4)($v0)
    lui $a0, %hi(D_800DBFD8)
    lw $a0, %lo(D_800DBFD8)($a0)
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
.L800ADE60:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800ADE9C
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800ADEAC
     addu $a2, $v1, $zero
.L800ADE9C:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800ADE60
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800ADEAC:
    beq $a2, $zero, .L800ADF2C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800ADED0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800ADED0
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
.L800ADF2C:
    jr $ra
     nop

# @routine snobo 800ADF34 PlaceStoryPiece16Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 16 of the course.
# HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2882 (4096 is a full turn),
#      160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece16Balloon, "ax", @progbits
.globl PlaceStoryPiece16Balloon
PlaceStoryPiece16Balloon:
    beq $a1, $zero, .L800AE088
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
    lui $v1, %hi(piece_16_balloon_place)
    lw $v1, %lo(piece_16_balloon_place)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xB42
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DBFEC)
    lw $v0, %lo(D_800DBFEC)($v0)
    lui $a0, %hi(D_800DBFF0)
    lw $a0, %lo(D_800DBFF0)($a0)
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
.L800ADFBC:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800ADFF8
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AE008
     addu $a2, $v1, $zero
.L800ADFF8:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800ADFBC
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AE008:
    beq $a2, $zero, .L800AE088
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AE02C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AE02C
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
.L800AE088:
    jr $ra
     nop

# @routine snobo 800AE090 PlaceStoryPiece20Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 20 of the course.
# HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2931 (4096 is a full turn),
#      160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece20Balloon, "ax", @progbits
.globl PlaceStoryPiece20Balloon
PlaceStoryPiece20Balloon:
    beq $a1, $zero, .L800AE1E4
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
    lui $v1, %hi(piece_20_balloon_place)
    lw $v1, %lo(piece_20_balloon_place)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xB73
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DBFF8)
    lw $v0, %lo(D_800DBFF8)($v0)
    lui $a0, %hi(D_800DBFFC)
    lw $a0, %lo(D_800DBFFC)($a0)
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
.L800AE118:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AE154
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AE164
     addu $a2, $v1, $zero
.L800AE154:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800AE118
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AE164:
    beq $a2, $zero, .L800AE1E4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AE188:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AE188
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
.L800AE1E4:
    jr $ra
     nop

# @routine snobo 800AE1EC PlaceStoryPiece26Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 26 of the course.
# HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 1906 (4096 is a full turn),
#      160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece26Balloon, "ax", @progbits
.globl PlaceStoryPiece26Balloon
PlaceStoryPiece26Balloon:
    beq $a1, $zero, .L800AE340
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
    lui $v1, %hi(piece_26_balloon_place)
    lw $v1, %lo(piece_26_balloon_place)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0x772
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC004)
    lw $v0, %lo(D_800DC004)($v0)
    lui $a0, %hi(D_800DC008)
    lw $a0, %lo(D_800DC008)($a0)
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
.L800AE274:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AE2B0
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AE2C0
     addu $a2, $v1, $zero
.L800AE2B0:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800AE274
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AE2C0:
    beq $a2, $zero, .L800AE340
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AE2E4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AE2E4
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
.L800AE340:
    jr $ra
     nop

# @routine snobo 800AE348 PlaceStoryPiece31Snowmen
# WHAT IT DOES: Puts two snowmen on piece 31 of the course.
# HOW: Only when the piece is drawn for the first time: two figures of snow with model 234, turned by 1082 (4096 is a
#      full turn), at the two places of a table. They stand still.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece31Snowmen, "ax", @progbits
.globl PlaceStoryPiece31Snowmen
PlaceStoryPiece31Snowmen:
    beq $a1, $zero, .L800AE5DC
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(piece_31_snowman_places)
    lw $a0, %lo(piece_31_snowman_places)($a0)
    lui $v1, %hi(D_800DC010)
    lw $v1, %lo(D_800DC010)($v1)
    lui $a1, %hi(D_800DC014)
    lw $a1, %lo(D_800DC014)($a1)
    ori $v0, $zero, 0xEA
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0x43A
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(UpdateStorySnowman)
    addiu $v0, $v0, %lo(UpdateStorySnowman)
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
.L800AE3CC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AE408
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AE418
     addu $a2, $v1, $zero
.L800AE408:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800AE3CC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AE418:
    beq $a2, $zero, .L800AE498
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800AE43C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AE43C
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
.L800AE498:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC018)
    lw $a0, %lo(D_800DC018)($a0)
    lui $v1, %hi(D_800DC01C)
    lw $v1, %lo(D_800DC01C)($v1)
    lui $a1, %hi(D_800DC020)
    lw $a1, %lo(D_800DC020)($a1)
    ori $v0, $zero, 0xEA
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0x43A
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(UpdateStorySnowman)
    addiu $v0, $v0, %lo(UpdateStorySnowman)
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
.L800AE510:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AE54C
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AE55C
     addu $a2, $v1, $zero
.L800AE54C:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800AE510
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AE55C:
    beq $a2, $zero, .L800AE5DC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AE580:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AE580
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
.L800AE5DC:
    jr $ra
     nop

# @routine snobo 800AE5E4 PlaceStoryPiece32Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 32 of the course.
# HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 1052 (4096 is a full turn),
#      160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece32Balloon, "ax", @progbits
.globl PlaceStoryPiece32Balloon
PlaceStoryPiece32Balloon:
    beq $a1, $zero, .L800AE738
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
    lui $v1, %hi(piece_32_balloon_place)
    lw $v1, %lo(piece_32_balloon_place)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0x41C
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC028)
    lw $v0, %lo(D_800DC028)($v0)
    lui $a0, %hi(D_800DC02C)
    lw $a0, %lo(D_800DC02C)($a0)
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
.L800AE66C:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AE6A8
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AE6B8
     addu $a2, $v1, $zero
.L800AE6A8:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800AE66C
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AE6B8:
    beq $a2, $zero, .L800AE738
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AE6DC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AE6DC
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
.L800AE738:
    jr $ra
     nop

# @routine snobo 800AE740 PlaceStoryPiece40Snowmen
# WHAT IT DOES: Puts a balloon worth one point and two snowmen on piece 40 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: a balloon of kind 0, turned by 1053 (4096 is a
#      full turn), 160 pixels above its place; two figures of snow with model 234, turned by 1053, at the two places
#      of a table. The figures stand still.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece40Snowmen, "ax", @progbits
.globl PlaceStoryPiece40Snowmen
PlaceStoryPiece40Snowmen:
    beq $a1, $zero, .L800AEB24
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
    lui $v1, %hi(piece_40_balloon_place)
    lw $v1, %lo(piece_40_balloon_place)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0x41D
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC04C)
    lw $v0, %lo(D_800DC04C)($v0)
    lui $a0, %hi(D_800DC050)
    lw $a0, %lo(D_800DC050)($a0)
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
.L800AE7CC:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AE808
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AE818
     addu $a2, $v1, $zero
.L800AE808:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800AE7CC
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AE818:
    beq $a2, $zero, .L800AE898
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800AE83C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AE83C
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
.L800AE898:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(piece_40_snowman_places)
    lw $a0, %lo(piece_40_snowman_places)($a0)
    lui $v1, %hi(D_800DC058)
    lw $v1, %lo(D_800DC058)($v1)
    lui $a1, %hi(D_800DC05C)
    lw $a1, %lo(D_800DC05C)($a1)
    ori $v0, $zero, 0xEA
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0x41D
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(UpdateStorySnowman)
    addiu $v0, $v0, %lo(UpdateStorySnowman)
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
.L800AE914:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AE950
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AE960
     addu $a2, $v1, $zero
.L800AE950:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800AE914
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AE960:
    beq $a2, $zero, .L800AE9E0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800AE984:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AE984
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
.L800AE9E0:
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC060)
    lw $a0, %lo(D_800DC060)($a0)
    lui $v1, %hi(D_800DC064)
    lw $v1, %lo(D_800DC064)($v1)
    lui $a1, %hi(D_800DC068)
    lw $a1, %lo(D_800DC068)($a1)
    ori $v0, $zero, 0xEA
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0x41D
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(UpdateStorySnowman)
    addiu $v0, $v0, %lo(UpdateStorySnowman)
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
.L800AEA58:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AEA94
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AEAA4
     addu $a2, $v1, $zero
.L800AEA94:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800AEA58
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AEAA4:
    beq $a2, $zero, .L800AEB24
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AEAC8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AEAC8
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
.L800AEB24:
    jr $ra
     nop

# @routine snobo 800AEB2C PlaceStoryPiece48Snowmen
# WHAT IT DOES: Puts two snowmen and a balloon worth one point on piece 48 of the course.
# HOW: Only when the piece is drawn for the first time, in this order: two figures of snow with model 234, turned by
#      1165 (4096 is a full turn), at the two places of a table; a balloon of kind 0, turned by 1165, 160 pixels
#      above its place. The figures stand still.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece48Snowmen, "ax", @progbits
.globl PlaceStoryPiece48Snowmen
PlaceStoryPiece48Snowmen:
    beq $a1, $zero, .L800AEF10
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(piece_48_snowman_places)
    lw $a0, %lo(piece_48_snowman_places)($a0)
    lui $v1, %hi(D_800DC070)
    lw $v1, %lo(D_800DC070)($v1)
    lui $a1, %hi(D_800DC074)
    lw $a1, %lo(D_800DC074)($a1)
    ori $v0, $zero, 0xEA
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0x48D
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(UpdateStorySnowman)
    addiu $v0, $v0, %lo(UpdateStorySnowman)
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
.L800AEBB0:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AEBEC
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AEBFC
     addu $a2, $v1, $zero
.L800AEBEC:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800AEBB0
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AEBFC:
    beq $a2, $zero, .L800AEC7C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800AEC20:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AEC20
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
.L800AEC7C:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(D_800DC078)
    lw $a0, %lo(D_800DC078)($a0)
    lui $v1, %hi(D_800DC07C)
    lw $v1, %lo(D_800DC07C)($v1)
    lui $a1, %hi(D_800DC080)
    lw $a1, %lo(D_800DC080)($a1)
    ori $v0, $zero, 0xEA
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0x48D
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(UpdateStorySnowman)
    addiu $v0, $v0, %lo(UpdateStorySnowman)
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
.L800AECF8:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AED34
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AED44
     addu $a2, $v1, $zero
.L800AED34:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800AECF8
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AED44:
    beq $a2, $zero, .L800AEDC4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800AED68:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AED68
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
.L800AEDC4:
    lui $v1, 0x200
    ori $v1, $v1, 0x7C00
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(piece_48_balloon_place)
    lw $v1, %lo(piece_48_balloon_place)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0x48D
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC088)
    lw $v0, %lo(D_800DC088)($v0)
    lui $a0, %hi(D_800DC08C)
    lw $a0, %lo(D_800DC08C)($a0)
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
.L800AEE44:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AEE80
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AEE90
     addu $a2, $v1, $zero
.L800AEE80:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800AEE44
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AEE90:
    beq $a2, $zero, .L800AEF10
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AEEB4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AEEB4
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
.L800AEF10:
    jr $ra
     nop

# @routine snobo 800AEF18 PlaceStoryPiece56Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 56 of the course.
# HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2244 (4096 is a full turn),
#      160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece56Balloon, "ax", @progbits
.globl PlaceStoryPiece56Balloon
PlaceStoryPiece56Balloon:
    beq $a1, $zero, .L800AF06C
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
    lui $v1, %hi(piece_56_balloon_place)
    lw $v1, %lo(piece_56_balloon_place)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0x8C4
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC0A0)
    lw $v0, %lo(D_800DC0A0)($v0)
    lui $a0, %hi(D_800DC0A4)
    lw $a0, %lo(D_800DC0A4)($a0)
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
.L800AEFA0:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AEFDC
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AEFEC
     addu $a2, $v1, $zero
.L800AEFDC:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800AEFA0
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AEFEC:
    beq $a2, $zero, .L800AF06C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AF010:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AF010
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
.L800AF06C:
    jr $ra
     nop

# @routine snobo 800AF074 PlaceStoryPiece58Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 58 of the course.
# HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 3072 (4096 is a full turn),
#      160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece58Balloon, "ax", @progbits
.globl PlaceStoryPiece58Balloon
PlaceStoryPiece58Balloon:
    beq $a1, $zero, .L800AF1C8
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
    lui $v1, %hi(piece_58_balloon_place)
    lw $v1, %lo(piece_58_balloon_place)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xC00
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC0AC)
    lw $v0, %lo(D_800DC0AC)($v0)
    lui $a0, %hi(D_800DC0B0)
    lw $a0, %lo(D_800DC0B0)($a0)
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
.L800AF0FC:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AF138
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AF148
     addu $a2, $v1, $zero
.L800AF138:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800AF0FC
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AF148:
    beq $a2, $zero, .L800AF1C8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AF16C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AF16C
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
.L800AF1C8:
    jr $ra
     nop

# @routine snobo 800AF1D0 PlaceStoryPiece66Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 66 of the course.
# HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2136 (4096 is a full turn),
#      160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece66Balloon, "ax", @progbits
.globl PlaceStoryPiece66Balloon
PlaceStoryPiece66Balloon:
    beq $a1, $zero, .L800AF324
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
    lui $v1, %hi(piece_66_balloon_place)
    lw $v1, %lo(piece_66_balloon_place)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0x858
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC0D0)
    lw $v0, %lo(D_800DC0D0)($v0)
    lui $a0, %hi(D_800DC0D4)
    lw $a0, %lo(D_800DC0D4)($a0)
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
.L800AF258:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AF294
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AF2A4
     addu $a2, $v1, $zero
.L800AF294:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800AF258
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AF2A4:
    beq $a2, $zero, .L800AF324
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AF2C8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AF2C8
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
.L800AF324:
    jr $ra
     nop

# @routine snobo 800AF32C PlaceStoryPiece73Snowman
# WHAT IT DOES: Puts a moogle made of snow on piece 73 of the course.
# HOW: Only when the piece is drawn for the first time: a figure of snow with model 235, turned by 3642 (4096 is a
#      full turn), at its one place. It stands still.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece73Snowman, "ax", @progbits
.globl PlaceStoryPiece73Snowman
PlaceStoryPiece73Snowman:
    beq $a1, $zero, .L800AF478
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(piece_73_snowman_place)
    lw $a0, %lo(piece_73_snowman_place)($a0)
    lui $v1, %hi(D_800DC0DC)
    lw $v1, %lo(D_800DC0DC)($v1)
    lui $a1, %hi(D_800DC0E0)
    lw $a1, %lo(D_800DC0E0)($a1)
    ori $v0, $zero, 0xEB
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0xE3A
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(UpdateStorySnowman)
    addiu $v0, $v0, %lo(UpdateStorySnowman)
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
.L800AF3AC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AF3E8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AF3F8
     addu $a2, $v1, $zero
.L800AF3E8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800AF3AC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AF3F8:
    beq $a2, $zero, .L800AF478
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AF41C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AF41C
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
.L800AF478:
    jr $ra
     nop

# @routine snobo 800AF480 PlaceStoryPiece74Snowman
# WHAT IT DOES: Puts a moogle made of snow on piece 74 of the course.
# HOW: Only when the piece is drawn for the first time: a figure of snow with model 235, turned by 3356 (4096 is a
#      full turn), at its one place. It stands still.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece74Snowman, "ax", @progbits
.globl PlaceStoryPiece74Snowman
PlaceStoryPiece74Snowman:
    beq $a1, $zero, .L800AF5CC
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(piece_74_snowman_place)
    lw $a0, %lo(piece_74_snowman_place)($a0)
    lui $v1, %hi(D_800DC0E8)
    lw $v1, %lo(D_800DC0E8)($v1)
    lui $a1, %hi(D_800DC0EC)
    lw $a1, %lo(D_800DC0EC)($a1)
    ori $v0, $zero, 0xEB
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0xD1C
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(UpdateStorySnowman)
    addiu $v0, $v0, %lo(UpdateStorySnowman)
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
.L800AF500:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AF53C
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AF54C
     addu $a2, $v1, $zero
.L800AF53C:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800AF500
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AF54C:
    beq $a2, $zero, .L800AF5CC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AF570:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AF570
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
.L800AF5CC:
    jr $ra
     nop

# @routine snobo 800AF5D4 PlaceStoryPiece75Snowman
# WHAT IT DOES: Puts a moogle made of snow on piece 75 of the course.
# HOW: Only when the piece is drawn for the first time: a figure of snow with model 235, turned by 3072 (4096 is a
#      full turn), at its one place. It stands still.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece75Snowman, "ax", @progbits
.globl PlaceStoryPiece75Snowman
PlaceStoryPiece75Snowman:
    beq $a1, $zero, .L800AF720
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(piece_75_snowman_place)
    lw $a0, %lo(piece_75_snowman_place)($a0)
    lui $v1, %hi(D_800DC0F4)
    lw $v1, %lo(D_800DC0F4)($v1)
    lui $a1, %hi(D_800DC0F8)
    lw $a1, %lo(D_800DC0F8)($a1)
    ori $v0, $zero, 0xEB
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0xC00
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(UpdateStorySnowman)
    addiu $v0, $v0, %lo(UpdateStorySnowman)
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
.L800AF654:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AF690
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AF6A0
     addu $a2, $v1, $zero
.L800AF690:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800AF654
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AF6A0:
    beq $a2, $zero, .L800AF720
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AF6C4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AF6C4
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
.L800AF720:
    jr $ra
     nop

# @routine snobo 800AF728 PlaceStoryPiece76Snowman
# WHAT IT DOES: Puts a moogle made of snow on piece 76 of the course.
# HOW: Only when the piece is drawn for the first time: a figure of snow with model 235, turned by 2789 (4096 is a
#      full turn), at its one place. It stands still.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece76Snowman, "ax", @progbits
.globl PlaceStoryPiece76Snowman
PlaceStoryPiece76Snowman:
    beq $a1, $zero, .L800AF874
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lui $a0, %hi(piece_76_snowman_place)
    lw $a0, %lo(piece_76_snowman_place)($a0)
    lui $v1, %hi(D_800DC100)
    lw $v1, %lo(D_800DC100)($v1)
    lui $a1, %hi(D_800DC104)
    lw $a1, %lo(D_800DC104)($a1)
    ori $v0, $zero, 0xEB
    lui $at, %hi(story_snowman_template)
    sh $v0, %lo(story_snowman_template)($at)
    ori $v0, $zero, 0xAE5
    lui $at, %hi(D_800DBAB4)
    sh $v0, %lo(D_800DBAB4)($at)
    lui $v0, %hi(UpdateStorySnowman)
    addiu $v0, $v0, %lo(UpdateStorySnowman)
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
.L800AF7A8:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AF7E4
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AF7F4
     addu $a2, $v1, $zero
.L800AF7E4:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800AF7A8
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AF7F4:
    beq $a2, $zero, .L800AF874
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_snowman_template)
    addiu $a3, $a3, %lo(story_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AF818:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AF818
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
.L800AF874:
    jr $ra
     nop

# @routine snobo 800AF87C PlaceStoryPiece79Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 79 of the course.
# HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2106 (4096 is a full turn),
#      160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece79Balloon, "ax", @progbits
.globl PlaceStoryPiece79Balloon
PlaceStoryPiece79Balloon:
    beq $a1, $zero, .L800AF9D0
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
    lui $v1, %hi(piece_79_balloon_place)
    lw $v1, %lo(piece_79_balloon_place)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0x83A
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC10C)
    lw $v0, %lo(D_800DC10C)($v0)
    lui $a0, %hi(D_800DC110)
    lw $a0, %lo(D_800DC110)($a0)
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
.L800AF904:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AF940
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AF950
     addu $a2, $v1, $zero
.L800AF940:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800AF904
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AF950:
    beq $a2, $zero, .L800AF9D0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AF974:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AF974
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
.L800AF9D0:
    jr $ra
     nop

# @routine snobo 800AF9D8 PlaceStoryPiece85Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 85 of the course.
# HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 3813 (4096 is a full turn),
#      160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece85Balloon, "ax", @progbits
.globl PlaceStoryPiece85Balloon
PlaceStoryPiece85Balloon:
    beq $a1, $zero, .L800AFB2C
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
    lui $v1, %hi(piece_85_balloon_place)
    lw $v1, %lo(piece_85_balloon_place)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xEE5
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC118)
    lw $v0, %lo(D_800DC118)($v0)
    lui $a0, %hi(D_800DC11C)
    lw $a0, %lo(D_800DC11C)($a0)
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
.L800AFA60:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AFA9C
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AFAAC
     addu $a2, $v1, $zero
.L800AFA9C:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800AFA60
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AFAAC:
    beq $a2, $zero, .L800AFB2C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AFAD0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AFAD0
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
.L800AFB2C:
    jr $ra
     nop

# @routine snobo 800AFB34 PlaceStoryPiece132Balloons
# WHAT IT DOES: Puts two balloons, worth one and three points, on piece 132 of the course.
# HOW: Only when the piece is drawn for the first time: two balloons of kinds 0 and 1, turned by 2560 (4096 is a full
#      turn), 160 pixels above the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece132Balloons, "ax", @progbits
.globl PlaceStoryPiece132Balloons
PlaceStoryPiece132Balloons:
    beq $a1, $zero, .L800AFDDC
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
    lui $v1, %hi(piece_132_balloon_places)
    lw $v1, %lo(piece_132_balloon_places)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC130)
    lw $v0, %lo(D_800DC130)($v0)
    lui $a0, %hi(D_800DC134)
    lw $a0, %lo(D_800DC134)($a0)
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
.L800AFBC0:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AFBFC
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AFC0C
     addu $a2, $v1, $zero
.L800AFBFC:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800AFBC0
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AFC0C:
    beq $a2, $zero, .L800AFC8C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800AFC30:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AFC30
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
.L800AFC8C:
    lui $v1, 0x200
    ori $v1, $v1, 0x7C40
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(D_800DC138)
    lw $v1, %lo(D_800DC138)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800DBD10)
    sw $v0, %lo(D_800DBD10)($at)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC13C)
    lw $v0, %lo(D_800DC13C)($v0)
    lui $a0, %hi(D_800DC140)
    lw $a0, %lo(D_800DC140)($a0)
    addiu $a3, $zero, -0x1
    lui $at, %hi(D_800DBCFC)
    sw $v1, %lo(D_800DBCFC)($at)
    lui $v1, 0xFFF6
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBD00)
    sw $v0, %lo(D_800DBD00)($at)
    lui $at, %hi(D_800DBD04)
    sw $a0, %lo(D_800DBD04)($at)
.L800AFD10:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AFD4C
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AFD5C
     addu $a2, $v1, $zero
.L800AFD4C:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800AFD10
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AFD5C:
    beq $a2, $zero, .L800AFDDC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AFD80:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AFD80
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
.L800AFDDC:
    jr $ra
     nop

# @routine snobo 800AFDE4 PlaceStoryPiece133Balloon
# WHAT IT DOES: Puts a balloon worth five points on piece 133 of the course.
# HOW: Only when the piece is drawn for the first time: a balloon of kind 2, turned by 2560 (4096 is a full turn),
#      160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece133Balloon, "ax", @progbits
.globl PlaceStoryPiece133Balloon
PlaceStoryPiece133Balloon:
    beq $a1, $zero, .L800AFF3C
     addu $t2, $a0, $zero
    lui $v1, 0x200
    ori $v1, $v1, 0x7C80
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(piece_133_balloon_place)
    lw $v1, %lo(piece_133_balloon_place)($v1)
    ori $v0, $zero, 0x2
    lui $at, %hi(D_800DBD10)
    sw $v0, %lo(D_800DBD10)($at)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC148)
    lw $v0, %lo(D_800DC148)($v0)
    lui $a0, %hi(D_800DC14C)
    lw $a0, %lo(D_800DC14C)($a0)
    addiu $a3, $zero, -0x1
    lui $at, %hi(D_800DBCFC)
    sw $v1, %lo(D_800DBCFC)($at)
    lui $v1, 0xFFF6
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBD00)
    sw $v0, %lo(D_800DBD00)($at)
    lui $at, %hi(D_800DBD04)
    sw $a0, %lo(D_800DBD04)($at)
.L800AFE70:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AFEAC
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AFEBC
     addu $a2, $v1, $zero
.L800AFEAC:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800AFE70
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AFEBC:
    beq $a2, $zero, .L800AFF3C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AFEE0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AFEE0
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
.L800AFF3C:
    jr $ra
     nop

# @routine snobo 800AFF44 PlaceStoryPiece138Balloon
# WHAT IT DOES: Puts a balloon worth one point on piece 138 of the course.
# HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2560 (4096 is a full turn),
#      160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece138Balloon, "ax", @progbits
.globl PlaceStoryPiece138Balloon
PlaceStoryPiece138Balloon:
    beq $a1, $zero, .L800B0098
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
    lui $v1, %hi(piece_138_balloon_place)
    lw $v1, %lo(piece_138_balloon_place)($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC154)
    lw $v0, %lo(D_800DC154)($v0)
    lui $a0, %hi(D_800DC158)
    lw $a0, %lo(D_800DC158)($a0)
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
.L800AFFCC:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B0008
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B0018
     addu $a2, $v1, $zero
.L800B0008:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800AFFCC
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B0018:
    beq $a2, $zero, .L800B0098
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B003C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B003C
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
.L800B0098:
    jr $ra
     nop

# @routine snobo 800B01FC PlaceStoryPiece148Balloon
# WHAT IT DOES: Puts a balloon worth three points on piece 148 of the course.
# HOW: Only when the piece is drawn for the first time: a balloon of kind 1, turned by 2560 (4096 is a full turn),
#      160 pixels above its place.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece148Balloon, "ax", @progbits
.globl PlaceStoryPiece148Balloon
PlaceStoryPiece148Balloon:
    beq $a1, $zero, .L800B0354
     addu $t2, $a0, $zero
    lui $v1, 0x200
    ori $v1, $v1, 0x7C40
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(piece_148_balloon_place)
    lw $v1, %lo(piece_148_balloon_place)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800DBD10)
    sw $v0, %lo(D_800DBD10)($at)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC16C)
    lw $v0, %lo(D_800DC16C)($v0)
    lui $a0, %hi(D_800DC170)
    lw $a0, %lo(D_800DC170)($a0)
    addiu $a3, $zero, -0x1
    lui $at, %hi(D_800DBCFC)
    sw $v1, %lo(D_800DBCFC)($at)
    lui $v1, 0xFFF6
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBD00)
    sw $v0, %lo(D_800DBD00)($at)
    lui $at, %hi(D_800DBD04)
    sw $a0, %lo(D_800DBD04)($at)
.L800B0288:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B02C4
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B02D4
     addu $a2, $v1, $zero
.L800B02C4:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B0288
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B02D4:
    beq $a2, $zero, .L800B0354
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B02F8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B02F8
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
.L800B0354:
    jr $ra
     nop

# @routine snobo 800B04B8 PlaceStoryPiece161JumpSigns
# WHAT IT DOES: Puts two signs for a jump on piece 161 of the course.
# HOW: Only when the piece is drawn for the first time: two signs with model 271, turned by 2560 (4096 is a full
#      turn), at the two places of a table.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece161JumpSigns, "ax", @progbits
.globl PlaceStoryPiece161JumpSigns
PlaceStoryPiece161JumpSigns:
    beq $a1, $zero, .L800B0724
     addu $t3, $a0, $zero
    addu $t4, $t3, $zero
    ori $t0, $zero, 0x1F
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    addiu $t1, $zero, -0x1
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    lui $v1, %hi(jump_sign_models)
    lhu $v1, %lo(jump_sign_models)($v1)
    lui $a0, %hi(piece_161_jump_sign_places)
    lw $a0, %lo(piece_161_jump_sign_places)($a0)
    lui $a1, %hi(D_800DC184)
    lw $a1, %lo(D_800DC184)($a1)
    lui $a2, %hi(D_800DC188)
    lw $a2, %lo(D_800DC188)($a2)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBFA0)
    sh $v0, %lo(D_800DBFA0)($at)
    lui $at, %hi(jump_sign_template)
    sh $v1, %lo(jump_sign_template)($at)
    lui $at, %hi(D_800DBFA8)
    sw $a0, %lo(D_800DBFA8)($at)
    lui $at, %hi(D_800DBFAC)
    sw $a1, %lo(D_800DBFAC)($at)
    lui $at, %hi(D_800DBFB0)
    sw $a2, %lo(D_800DBFB0)($at)
.L800B0528:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B0564
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B0574
     addu $a2, $v1, $zero
.L800B0564:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B0528
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B0574:
    beq $a2, $zero, .L800B05F4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(jump_sign_template)
    addiu $a3, $a3, %lo(jump_sign_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t4, 0x2($a2)
.L800B0598:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B0598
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
.L800B05F4:
    ori $t0, $zero, 0x1F
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    addiu $t1, $zero, -0x1
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    lui $v1, %hi(jump_sign_models)
    lhu $v1, %lo(jump_sign_models)($v1)
    lui $a0, %hi(D_800DC18C)
    lw $a0, %lo(D_800DC18C)($a0)
    lui $a1, %hi(D_800DC190)
    lw $a1, %lo(D_800DC190)($a1)
    lui $a2, %hi(D_800DC194)
    lw $a2, %lo(D_800DC194)($a2)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBFA0)
    sh $v0, %lo(D_800DBFA0)($at)
    lui $at, %hi(jump_sign_template)
    sh $v1, %lo(jump_sign_template)($at)
    lui $at, %hi(D_800DBFA8)
    sw $a0, %lo(D_800DBFA8)($at)
    lui $at, %hi(D_800DBFAC)
    sw $a1, %lo(D_800DBFAC)($at)
    lui $at, %hi(D_800DBFB0)
    sw $a2, %lo(D_800DBFB0)($at)
.L800B0658:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B0694
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B06A4
     addu $a2, $v1, $zero
.L800B0694:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B0658
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B06A4:
    beq $a2, $zero, .L800B0724
     addiu $t0, $a2, 0x4
    lui $a3, %hi(jump_sign_template)
    addiu $a3, $a3, %lo(jump_sign_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B06C8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B06C8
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
.L800B0724:
    jr $ra
     nop

# @routine snobo 800B072C PlaceStoryPiece163Balloon
# WHAT IT DOES: Puts a balloon worth five points on piece 163 of the course, and catches the rider who flies over the
#               piece too low.
# HOW: Only on faces 24 to 47, and only from 80 pixels above the ground on. Below 448 he gets step 12, from there to
#      455 step 10. In one of the two steps already he is left alone.
# Entry: the piece's number, whether it is drawn for the first time. Exit: the rider may have a new step.
.section .text.PlaceStoryPiece163Balloon, "ax", @progbits
.globl PlaceStoryPiece163Balloon
PlaceStoryPiece163Balloon:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    beq $a1, $zero, .L800B087C
     addu $t2, $a0, $zero
    addu $t3, $t2, $zero
    lui $v1, 0x200
    ori $v1, $v1, 0x7C80
    ori $a2, $zero, 0x1F
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $at, %hi(D_800DBCE4)
    sw $v1, %lo(D_800DBCE4)($at)
    lui $v1, %hi(piece_163_balloon_place)
    lw $v1, %lo(piece_163_balloon_place)($v1)
    ori $v0, $zero, 0x2
    lui $at, %hi(D_800DBD10)
    sw $v0, %lo(D_800DBD10)($at)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, %hi(D_800DC19C)
    lw $v0, %lo(D_800DC19C)($v0)
    lui $a0, %hi(D_800DC1A0)
    lw $a0, %lo(D_800DC1A0)($a0)
    addiu $a3, $zero, -0x1
    lui $at, %hi(D_800DBCFC)
    sw $v1, %lo(D_800DBCFC)($at)
    lui $v1, 0xFFF6
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBD00)
    sw $v0, %lo(D_800DBD00)($at)
    lui $at, %hi(D_800DBD04)
    sw $a0, %lo(D_800DBD04)($at)
.L800B07C4:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L800B0904
     addiu $v0, $a1, 0x1
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B07C4
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B07FC:
    beq $a2, $zero, .L800B087C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B0820:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B0820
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
.L800B087C:
    lui $v0, %hi(piece_in_course)
    lh $v0, %lo(piece_in_course)($v0)
    nop
    bne $t2, $v0, .L800B0938
     nop
    lui $v0, %hi(face_number)
    lhu $v0, %lo(face_number)($v0)
    nop
    addiu $v0, $v0, -0x18
    sltiu $v0, $v0, 0x18
    beq $v0, $zero, .L800B0938
     ori $v0, $zero, 0xA
    lui $a0, %hi(D_800DB1E0)
    addiu $a0, $a0, %lo(D_800DB1E0)
    lbu $v1, 0x0($a0)
    nop
    beq $v1, $v0, .L800B0938
     ori $v0, $zero, 0xC
    beq $v1, $v0, .L800B0938
     nop
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    nop
    subu $v0, $v0, $v1
    sra $v1, $v0, 12
    slti $v0, $v1, 0x50
    bne $v0, $zero, .L800B0938
     slti $v0, $v1, 0x1C0
    beq $v0, $zero, .L800B0918
     ori $v0, $zero, 0xC
    j .L800B0928
     sh $v0, 0x0($a0)
.L800B0904:
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B07FC
     addu $a2, $v1, $zero
.L800B0918:
    slti $v0, $v1, 0x1C8
    beq $v0, $zero, .L800B0938
     ori $v0, $zero, 0xA
    sh $v0, 0x0($a0)
.L800B0928:
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0xF0
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
.L800B0938:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800B0948 PlaceStoryPiece173JumpSign
# WHAT IT DOES: Puts a sign for a jump on piece 173 of the course, and on every eighth after it up to 213.
# HOW: The place is measured from the place of the piece.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece173JumpSign, "ax", @progbits
.globl PlaceStoryPiece173JumpSign
PlaceStoryPiece173JumpSign:
    beq $a1, $zero, .L800B0AC4
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $v0, %hi(course_places)
    addiu $v0, $v0, %lo(course_places)
    addu $v1, $v1, $v0
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    lw $v0, 0x0($v1)
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    addiu $v0, $v0, -0x25A
    sll $v0, $v0, 12
    lui $at, %hi(piece_173_jump_sign_place)
    sw $v0, %lo(piece_173_jump_sign_place)($at)
    lw $a0, 0x4($v1)
    lui $v0, %hi(jump_sign_models)
    lhu $v0, %lo(jump_sign_models)($v0)
    lui $a1, %hi(piece_173_jump_sign_place)
    lw $a1, %lo(piece_173_jump_sign_place)($a1)
    addiu $a0, $a0, 0x2
    sll $a0, $a0, 12
    lui $at, %hi(D_800FFD48)
    sw $a0, %lo(D_800FFD48)($at)
    lw $v1, 0x8($v1)
    addiu $t0, $zero, -0x1
    lui $at, %hi(jump_sign_template)
    sh $v0, %lo(jump_sign_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBFA0)
    sh $v0, %lo(D_800DBFA0)($at)
    lui $at, %hi(D_800DBFA8)
    sw $a1, %lo(D_800DBFA8)($at)
    lui $at, %hi(D_800DBFAC)
    sw $a0, %lo(D_800DBFAC)($at)
    addiu $v1, $v1, -0x1BA
    sll $v1, $v1, 12
    lui $at, %hi(D_800FFD4C)
    sw $v1, %lo(D_800FFD4C)($at)
    lui $at, %hi(D_800DBFB0)
    sw $v1, %lo(D_800DBFB0)($at)
.L800B09F8:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B0A34
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B0A44
     addu $a2, $v1, $zero
.L800B0A34:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B09F8
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B0A44:
    beq $a2, $zero, .L800B0AC4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(jump_sign_template)
    addiu $a3, $a3, %lo(jump_sign_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B0A68:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B0A68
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
.L800B0AC4:
    jr $ra
     nop

# @routine snobo 800B0ACC PlaceStoryPiece177JumpSign
# WHAT IT DOES: Puts a sign for a jump on piece 177 of the course, and on every eighth after it up to 217.
# HOW: The place is measured from the place of the piece.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece177JumpSign, "ax", @progbits
.globl PlaceStoryPiece177JumpSign
PlaceStoryPiece177JumpSign:
    beq $a1, $zero, .L800B0C48
     addu $t2, $a0, $zero
    ori $a3, $zero, 0x1F
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $v0, %hi(course_places)
    addiu $v0, $v0, %lo(course_places)
    addu $v1, $v1, $v0
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    lw $v0, 0x0($v1)
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    addiu $v0, $v0, 0x6C1
    sll $v0, $v0, 12
    lui $at, %hi(piece_177_jump_sign_place)
    sw $v0, %lo(piece_177_jump_sign_place)($at)
    lw $a0, 0x4($v1)
    lui $v0, %hi(jump_sign_models)
    lhu $v0, %lo(jump_sign_models)($v0)
    lui $a1, %hi(piece_177_jump_sign_place)
    lw $a1, %lo(piece_177_jump_sign_place)($a1)
    addiu $a0, $a0, 0x2
    sll $a0, $a0, 12
    lui $at, %hi(D_800FFD54)
    sw $a0, %lo(D_800FFD54)($at)
    lw $v1, 0x8($v1)
    addiu $t0, $zero, -0x1
    lui $at, %hi(jump_sign_template)
    sh $v0, %lo(jump_sign_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBFA0)
    sh $v0, %lo(D_800DBFA0)($at)
    lui $at, %hi(D_800DBFA8)
    sw $a1, %lo(D_800DBFA8)($at)
    lui $at, %hi(D_800DBFAC)
    sw $a0, %lo(D_800DBFAC)($at)
    addiu $v1, $v1, -0xADB
    sll $v1, $v1, 12
    lui $at, %hi(D_800FFD58)
    sw $v1, %lo(D_800FFD58)($at)
    lui $at, %hi(D_800DBFB0)
    sw $v1, %lo(D_800DBFB0)($at)
.L800B0B7C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B0BB8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B0BC8
     addu $a2, $v1, $zero
.L800B0BB8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B0B7C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B0BC8:
    beq $a2, $zero, .L800B0C48
     addiu $t0, $a2, 0x4
    lui $a3, %hi(jump_sign_template)
    addiu $a3, $a3, %lo(jump_sign_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B0BEC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B0BEC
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
.L800B0C48:
    jr $ra
     nop

# @routine snobo 800B0C50 PlaceStoryPiece174Balloon
# WHAT IT DOES: Puts a balloon worth one point on pieces 174, 182, 190 and 198 of the course.
# HOW: The place is measured from the place of the piece.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece174Balloon, "ax", @progbits
.globl PlaceStoryPiece174Balloon
PlaceStoryPiece174Balloon:
    beq $a1, $zero, .L800B0DE8
     addu $t2, $a0, $zero
    lui $a1, 0x200
    ori $a1, $a1, 0x7C00
    ori $a3, $zero, 0x1F
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $v0, %hi(course_places)
    addiu $v0, $v0, %lo(course_places)
    addu $v1, $v1, $v0
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    lw $v0, 0x0($v1)
    addiu $t0, $zero, -0x1
    addiu $v0, $v0, 0xF
    sll $v0, $v0, 12
    lui $at, %hi(piece_174_balloon_place)
    sw $v0, %lo(piece_174_balloon_place)($at)
    lw $a0, 0x4($v1)
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    addiu $a0, $a0, -0x13D
    sll $a0, $a0, 12
    lui $at, %hi(D_800FFD60)
    sw $a0, %lo(D_800FFD60)($at)
    lw $v1, 0x8($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, 0xFFF6
    lui $at, %hi(D_800DBCE4)
    sw $a1, %lo(D_800DBCE4)($at)
    lui $a1, %hi(piece_174_balloon_place)
    lw $a1, %lo(piece_174_balloon_place)($a1)
    addu $a0, $a0, $v0
    lui $at, %hi(D_800DBD10)
    sw $zero, %lo(D_800DBD10)($at)
    lui $at, %hi(D_800DBD00)
    sw $a0, %lo(D_800DBD00)($at)
    addiu $v1, $v1, -0x2C8
    sll $v1, $v1, 12
    lui $at, %hi(D_800DBCFC)
    sw $a1, %lo(D_800DBCFC)($at)
    lui $at, %hi(D_800FFD64)
    sw $v1, %lo(D_800FFD64)($at)
    lui $at, %hi(D_800DBD04)
    sw $v1, %lo(D_800DBD04)($at)
.L800B0D1C:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B0D58
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B0D68
     addu $a2, $v1, $zero
.L800B0D58:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B0D1C
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B0D68:
    beq $a2, $zero, .L800B0DE8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B0D8C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B0D8C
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
.L800B0DE8:
    jr $ra
     nop

# @routine snobo 800B0DF0 PlaceStoryPiece178Balloon
# WHAT IT DOES: Puts a balloon worth one point on pieces 178, 186, 194 and 202 of the course.
# HOW: The place is measured from the place of the piece.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece178Balloon, "ax", @progbits
.globl PlaceStoryPiece178Balloon
PlaceStoryPiece178Balloon:
    beq $a1, $zero, .L800B0F88
     addu $t2, $a0, $zero
    lui $a1, 0x200
    ori $a1, $a1, 0x7C00
    ori $a3, $zero, 0x1F
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $v0, %hi(course_places)
    addiu $v0, $v0, %lo(course_places)
    addu $v1, $v1, $v0
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    lw $v0, 0x0($v1)
    addiu $t0, $zero, -0x1
    addiu $v0, $v0, 0x5B7
    sll $v0, $v0, 12
    lui $at, %hi(piece_178_balloon_place)
    sw $v0, %lo(piece_178_balloon_place)($at)
    lw $a0, 0x4($v1)
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    addiu $a0, $a0, -0x13D
    sll $a0, $a0, 12
    lui $at, %hi(D_800FFD6C)
    sw $a0, %lo(D_800FFD6C)($at)
    lw $v1, 0x8($v1)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, 0xFFF6
    lui $at, %hi(D_800DBCE4)
    sw $a1, %lo(D_800DBCE4)($at)
    lui $a1, %hi(piece_178_balloon_place)
    lw $a1, %lo(piece_178_balloon_place)($a1)
    addu $a0, $a0, $v0
    lui $at, %hi(D_800DBD10)
    sw $zero, %lo(D_800DBD10)($at)
    lui $at, %hi(D_800DBD00)
    sw $a0, %lo(D_800DBD00)($at)
    addiu $v1, $v1, -0x870
    sll $v1, $v1, 12
    lui $at, %hi(D_800DBCFC)
    sw $a1, %lo(D_800DBCFC)($at)
    lui $at, %hi(D_800FFD70)
    sw $v1, %lo(D_800FFD70)($at)
    lui $at, %hi(D_800DBD04)
    sw $v1, %lo(D_800DBD04)($at)
.L800B0EBC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B0EF8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B0F08
     addu $a2, $v1, $zero
.L800B0EF8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B0EBC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B0F08:
    beq $a2, $zero, .L800B0F88
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B0F2C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B0F2C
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
.L800B0F88:
    jr $ra
     nop

# @routine snobo 800B0F90 PlaceStoryPiece206Balloon
# WHAT IT DOES: Puts a balloon worth three points on pieces 206 and 214 of the course.
# HOW: The place is measured from the place of the piece.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece206Balloon, "ax", @progbits
.globl PlaceStoryPiece206Balloon
PlaceStoryPiece206Balloon:
    beq $a1, $zero, .L800B112C
     addu $t2, $a0, $zero
    lui $a1, 0x200
    ori $a1, $a1, 0x7C40
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $v0, %hi(course_places)
    addiu $v0, $v0, %lo(course_places)
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t0, $zero, -0x1
    addiu $v0, $v0, -0xA1
    sll $v0, $v0, 12
    lui $at, %hi(piece_206_balloon_place)
    sw $v0, %lo(piece_206_balloon_place)($at)
    lw $a0, 0x4($v1)
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    addiu $a0, $a0, -0x17A
    sll $a0, $a0, 12
    lui $at, %hi(D_800FFD78)
    sw $a0, %lo(D_800FFD78)($at)
    lw $v1, 0x8($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800DBD10)
    sw $v0, %lo(D_800DBD10)($at)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, 0xFFF6
    lui $at, %hi(D_800DBCE4)
    sw $a1, %lo(D_800DBCE4)($at)
    lui $a1, %hi(piece_206_balloon_place)
    lw $a1, %lo(piece_206_balloon_place)($a1)
    addu $a0, $a0, $v0
    lui $at, %hi(D_800DBD00)
    sw $a0, %lo(D_800DBD00)($at)
    addiu $v1, $v1, -0x377
    sll $v1, $v1, 12
    lui $at, %hi(D_800DBCFC)
    sw $a1, %lo(D_800DBCFC)($at)
    lui $at, %hi(D_800FFD7C)
    sw $v1, %lo(D_800FFD7C)($at)
    lui $at, %hi(D_800DBD04)
    sw $v1, %lo(D_800DBD04)($at)
.L800B1060:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B109C
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B10AC
     addu $a2, $v1, $zero
.L800B109C:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B1060
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B10AC:
    beq $a2, $zero, .L800B112C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B10D0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B10D0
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
.L800B112C:
    jr $ra
     nop

# @routine snobo 800B1134 PlaceStoryPiece210Balloon
# WHAT IT DOES: Puts a balloon worth three points on pieces 210 and 218 of the course.
# HOW: The place is measured from the place of the piece.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece210Balloon, "ax", @progbits
.globl PlaceStoryPiece210Balloon
PlaceStoryPiece210Balloon:
    beq $a1, $zero, .L800B12D0
     addu $t2, $a0, $zero
    lui $a1, 0x200
    ori $a1, $a1, 0x7C40
    ori $a3, $zero, 0x1F
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $v0, %hi(course_places)
    addiu $v0, $v0, %lo(course_places)
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t0, $zero, -0x1
    addiu $v0, $v0, 0x507
    sll $v0, $v0, 12
    lui $at, %hi(piece_210_balloon_place)
    sw $v0, %lo(piece_210_balloon_place)($at)
    lw $a0, 0x4($v1)
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    addiu $a0, $a0, -0x17A
    sll $a0, $a0, 12
    lui $at, %hi(D_800FFD84)
    sw $a0, %lo(D_800FFD84)($at)
    lw $v1, 0x8($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800DBD10)
    sw $v0, %lo(D_800DBD10)($at)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, 0xFFF6
    lui $at, %hi(D_800DBCE4)
    sw $a1, %lo(D_800DBCE4)($at)
    lui $a1, %hi(piece_210_balloon_place)
    lw $a1, %lo(piece_210_balloon_place)($a1)
    addu $a0, $a0, $v0
    lui $at, %hi(D_800DBD00)
    sw $a0, %lo(D_800DBD00)($at)
    addiu $v1, $v1, -0x91F
    sll $v1, $v1, 12
    lui $at, %hi(D_800DBCFC)
    sw $a1, %lo(D_800DBCFC)($at)
    lui $at, %hi(D_800FFD88)
    sw $v1, %lo(D_800FFD88)($at)
    lui $at, %hi(D_800DBD04)
    sw $v1, %lo(D_800DBD04)($at)
.L800B1204:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B1240
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B1250
     addu $a2, $v1, $zero
.L800B1240:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B1204
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B1250:
    beq $a2, $zero, .L800B12D0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B1274:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B1274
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
.L800B12D0:
    jr $ra
     nop

# @routine snobo 800B12D8 PlaceStoryPiece175BigSnowman
# WHAT IT DOES: Puts a big snowman with a balloon worth three points above him on pieces 175, 179, 183, 187, 191 and 195
#               of the course.
# HOW: The place is measured from the place of the piece.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece175BigSnowman, "ax", @progbits
.globl PlaceStoryPiece175BigSnowman
PlaceStoryPiece175BigSnowman:
    beq $a1, $zero, .L800B15BC
     addu $t2, $a0, $zero
    addu $t4, $t2, $zero
    lui $a1, 0x200
    ori $a1, $a1, 0x7C40
    ori $a3, $zero, 0x1F
    lui $t3, %hi(story_actors)
    addiu $t3, $t3, %lo(story_actors)
    sll $v0, $t2, 1
    addu $v0, $v0, $t2
    sll $v0, $v0, 2
    lui $v1, %hi(course_places)
    addiu $v1, $v1, %lo(course_places)
    addu $t1, $v0, $v1
    lw $v0, 0x0($t1)
    addiu $t0, $zero, -0x1
    addiu $v0, $v0, 0xD0
    sll $v0, $v0, 12
    lui $at, %hi(piece_175_big_snowman_place)
    sw $v0, %lo(piece_175_big_snowman_place)($at)
    lw $v1, 0x4($t1)
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    addiu $v1, $v1, -0x133
    sll $v1, $v1, 12
    lui $at, %hi(D_800FFD90)
    sw $v1, %lo(D_800FFD90)($at)
    lw $a0, 0x8($t1)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800DBD10)
    sw $v0, %lo(D_800DBD10)($at)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, 0xFFF6
    lui $at, %hi(D_800DBCE4)
    sw $a1, %lo(D_800DBCE4)($at)
    lui $a1, %hi(piece_175_big_snowman_place)
    lw $a1, %lo(piece_175_big_snowman_place)($a1)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBD00)
    sw $v1, %lo(D_800DBD00)($at)
    addiu $a0, $a0, -0x7AC
    sll $a0, $a0, 12
    lui $at, %hi(D_800DBCFC)
    sw $a1, %lo(D_800DBCFC)($at)
    lui $at, %hi(D_800FFD94)
    sw $a0, %lo(D_800FFD94)($at)
    lui $at, %hi(D_800DBD04)
    sw $a0, %lo(D_800DBD04)($at)
.L800B13AC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t3
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B13E8
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B13F8
     addu $a2, $v1, $zero
.L800B13E8:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B13AC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B13F8:
    beq $a2, $zero, .L800B1478
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t3, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t4, 0x2($a2)
.L800B141C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t3, .L800B141C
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
.L800B1478:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lw $v0, 0x4($t1)
    lui $a0, %hi(piece_175_big_snowman_place)
    lw $a0, %lo(piece_175_big_snowman_place)($a0)
    ori $v1, $zero, 0xEB
    lui $at, %hi(story_big_snowman_template)
    sh $v1, %lo(story_big_snowman_template)($at)
    lui $v1, %hi(D_800FFD94)
    lw $v1, %lo(D_800FFD94)($v1)
    addiu $v0, $v0, 0x14D
    sll $v0, $v0, 12
    lui $at, %hi(D_800FFD90)
    sw $v0, %lo(D_800FFD90)($at)
    lui $a1, %hi(D_800FFD90)
    lw $a1, %lo(D_800FFD90)($a1)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBAFC)
    sh $v0, %lo(D_800DBAFC)($at)
    lui $at, %hi(D_800DBB04)
    sw $a0, %lo(D_800DBB04)($at)
    lui $at, %hi(D_800DBB0C)
    sw $v1, %lo(D_800DBB0C)($at)
    lui $at, %hi(D_800DBB08)
    sw $a1, %lo(D_800DBB08)($at)
.L800B14F0:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B152C
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B153C
     addu $a2, $v1, $zero
.L800B152C:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B14F0
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B153C:
    beq $a2, $zero, .L800B15BC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_big_snowman_template)
    addiu $a3, $a3, %lo(story_big_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B1560:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B1560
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
.L800B15BC:
    jr $ra
     nop

# @routine snobo 800B15C4 PlaceStoryPiece199BigSnowman
# WHAT IT DOES: Puts a big snowman with a balloon worth five points above him on pieces 199, 203, 207, 211, 215 and 219
#               of the course.
# HOW: The place is measured from the place of the piece.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece199BigSnowman, "ax", @progbits
.globl PlaceStoryPiece199BigSnowman
PlaceStoryPiece199BigSnowman:
    beq $a1, $zero, .L800B18A8
     addu $t2, $a0, $zero
    addu $t4, $t2, $zero
    lui $a1, 0x200
    ori $a1, $a1, 0x7C80
    ori $a3, $zero, 0x1F
    lui $t3, %hi(story_actors)
    addiu $t3, $t3, %lo(story_actors)
    sll $v0, $t2, 1
    addu $v0, $v0, $t2
    sll $v0, $v0, 2
    lui $v1, %hi(course_places)
    addiu $v1, $v1, %lo(course_places)
    addu $t1, $v0, $v1
    lw $v0, 0x0($t1)
    addiu $t0, $zero, -0x1
    addiu $v0, $v0, 0xD0
    sll $v0, $v0, 12
    lui $at, %hi(piece_199_big_snowman_place)
    sw $v0, %lo(piece_199_big_snowman_place)($at)
    lw $v1, 0x4($t1)
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    addiu $v1, $v1, -0x173
    sll $v1, $v1, 12
    lui $at, %hi(D_800FFD9C)
    sw $v1, %lo(D_800FFD9C)($at)
    lw $a0, 0x8($t1)
    ori $v0, $zero, 0x2
    lui $at, %hi(D_800DBD10)
    sw $v0, %lo(D_800DBD10)($at)
    ori $v0, $zero, 0xF0
    lui $at, %hi(story_balloon_template)
    sh $v0, %lo(story_balloon_template)($at)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBCF4)
    sh $v0, %lo(D_800DBCF4)($at)
    lui $v0, 0xFFF6
    lui $at, %hi(D_800DBCE4)
    sw $a1, %lo(D_800DBCE4)($at)
    lui $a1, %hi(piece_199_big_snowman_place)
    lw $a1, %lo(piece_199_big_snowman_place)($a1)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBD00)
    sw $v1, %lo(D_800DBD00)($at)
    addiu $a0, $a0, -0x7AC
    sll $a0, $a0, 12
    lui $at, %hi(D_800DBCFC)
    sw $a1, %lo(D_800DBCFC)($at)
    lui $at, %hi(D_800FFDA0)
    sw $a0, %lo(D_800FFDA0)($at)
    lui $at, %hi(D_800DBD04)
    sw $a0, %lo(D_800DBD04)($at)
.L800B1698:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t3
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B16D4
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B16E4
     addu $a2, $v1, $zero
.L800B16D4:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B1698
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B16E4:
    beq $a2, $zero, .L800B1764
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_balloon_template)
    addiu $a3, $a3, %lo(story_balloon_template)
    addiu $t3, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t4, 0x2($a2)
.L800B1708:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t3, .L800B1708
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
.L800B1764:
    addu $t3, $t2, $zero
    ori $a3, $zero, 0x1F
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    addiu $t0, $zero, -0x1
    lui $a2, %hi(story_actor_slot)
    lh $a2, %lo(story_actor_slot)($a2)
    lw $v0, 0x4($t1)
    lui $a0, %hi(piece_199_big_snowman_place)
    lw $a0, %lo(piece_199_big_snowman_place)($a0)
    ori $v1, $zero, 0xEB
    lui $at, %hi(story_big_snowman_template)
    sh $v1, %lo(story_big_snowman_template)($at)
    lui $v1, %hi(D_800FFDA0)
    lw $v1, %lo(D_800FFDA0)($v1)
    addiu $v0, $v0, 0x14D
    sll $v0, $v0, 12
    lui $at, %hi(D_800FFD9C)
    sw $v0, %lo(D_800FFD9C)($at)
    lui $a1, %hi(D_800FFD9C)
    lw $a1, %lo(D_800FFD9C)($a1)
    ori $v0, $zero, 0xA00
    lui $at, %hi(D_800DBAFC)
    sh $v0, %lo(D_800DBAFC)($at)
    lui $at, %hi(D_800DBB04)
    sw $a0, %lo(D_800DBB04)($at)
    lui $at, %hi(D_800DBB0C)
    sw $v1, %lo(D_800DBB0C)($at)
    lui $at, %hi(D_800DBB08)
    sw $a1, %lo(D_800DBB08)($at)
.L800B17DC:
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B1818
     addiu $v0, $a2, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B1828
     addu $a2, $v1, $zero
.L800B1818:
    addiu $a3, $a3, -0x1
    bne $a3, $t0, .L800B17DC
     andi $a2, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B1828:
    beq $a2, $zero, .L800B18A8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_big_snowman_template)
    addiu $a3, $a3, %lo(story_big_snowman_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B184C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B184C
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
.L800B18A8:
    jr $ra
     nop
