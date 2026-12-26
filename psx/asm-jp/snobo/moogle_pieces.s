# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800B450C PlaceStoryPiece358PatrolMoogle
# WHAT IT DOES: Puts a moogle that runs to and fro on piece 358 of the course.
# HOW: Only when the piece is drawn for the first time: a moogle, turned by 2616 (4096 is a full turn). Eight numbers
#      give it its start, the x of the two ends of its run, its movement and the end it goes to first.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece358PatrolMoogle, "ax", @progbits
.globl PlaceStoryPiece358PatrolMoogle
PlaceStoryPiece358PatrolMoogle:
    beq $a1, $zero, .L800B4694
     addu $t3, $a0, $zero
    ori $t0, $zero, 0x1F
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    addiu $t1, $zero, -0x1
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    lui $a0, %hi(story_piece_358_patrol_moogle)
    lw $a0, %lo(story_piece_358_patrol_moogle)($a0)
    lui $v1, %hi(D_800DC508)
    lw $v1, %lo(D_800DC508)($v1)
    lui $a1, %hi(D_800DC510)
    lw $a1, %lo(D_800DC510)($a1)
    lui $a2, %hi(D_800DC514)
    lw $a2, %lo(D_800DC514)($a2)
    ori $v0, $zero, 0xA38
    lui $at, %hi(D_800DBD90)
    sh $v0, %lo(D_800DBD90)($at)
    lui $at, %hi(D_800DBD98)
    sw $a0, %lo(D_800DBD98)($at)
    lui $a0, %hi(D_800DC50C)
    lw $a0, %lo(D_800DC50C)($a0)
    lui $v0, 0x60
    lui $at, %hi(D_800DBD9C)
    sw $v1, %lo(D_800DBD9C)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBDA4)
    sw $v1, %lo(D_800DBDA4)($at)
    lui $at, %hi(D_800DBDAC)
    sw $a1, %lo(D_800DBDAC)($at)
    lui $at, %hi(D_800DBDB0)
    sw $a2, %lo(D_800DBDB0)($at)
    lui $at, %hi(D_800DBDA0)
    sw $a0, %lo(D_800DBDA0)($at)
.L800B4598:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B45D4
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B45E4
     addu $a2, $v1, $zero
.L800B45D4:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B4598
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B45E4:
    beq $a2, $zero, .L800B4664
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_patrol_template)
    addiu $a3, $a3, %lo(story_patrol_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B4608:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B4608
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
.L800B4664:
    lui $v0, %hi(D_800DC518)
    lw $v0, %lo(D_800DC518)($v0)
    nop
    sw $v0, 0x6C($a2)
    lui $v0, %hi(D_800DC51C)
    lw $v0, %lo(D_800DC51C)($v0)
    nop
    sw $v0, 0x74($a2)
    lui $v0, %hi(D_800DC520)
    lw $v0, %lo(D_800DC520)($v0)
    nop
    sw $v0, 0x78($a2)
.L800B4694:
    jr $ra
     nop

# @routine snobo 800B469C PlaceStoryPiece359PatrolMoogle
# WHAT IT DOES: Puts a moogle that runs to and fro on piece 359 of the course.
# HOW: Only when the piece is drawn for the first time: a moogle, turned by 4664 (4096 is a full turn). Eight numbers
#      give it its start, the x of the two ends of its run, its movement and the end it goes to first.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece359PatrolMoogle, "ax", @progbits
.globl PlaceStoryPiece359PatrolMoogle
PlaceStoryPiece359PatrolMoogle:
    beq $a1, $zero, .L800B4824
     addu $t3, $a0, $zero
    ori $t0, $zero, 0x1F
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    addiu $t1, $zero, -0x1
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    lui $a0, %hi(story_piece_359_patrol_moogle)
    lw $a0, %lo(story_piece_359_patrol_moogle)($a0)
    lui $v1, %hi(D_800DC528)
    lw $v1, %lo(D_800DC528)($v1)
    lui $a1, %hi(D_800DC530)
    lw $a1, %lo(D_800DC530)($a1)
    lui $a2, %hi(D_800DC534)
    lw $a2, %lo(D_800DC534)($a2)
    ori $v0, $zero, 0x1238
    lui $at, %hi(D_800DBD90)
    sh $v0, %lo(D_800DBD90)($at)
    lui $at, %hi(D_800DBD98)
    sw $a0, %lo(D_800DBD98)($at)
    lui $a0, %hi(D_800DC52C)
    lw $a0, %lo(D_800DC52C)($a0)
    lui $v0, 0x60
    lui $at, %hi(D_800DBD9C)
    sw $v1, %lo(D_800DBD9C)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBDA4)
    sw $v1, %lo(D_800DBDA4)($at)
    lui $at, %hi(D_800DBDAC)
    sw $a1, %lo(D_800DBDAC)($at)
    lui $at, %hi(D_800DBDB0)
    sw $a2, %lo(D_800DBDB0)($at)
    lui $at, %hi(D_800DBDA0)
    sw $a0, %lo(D_800DBDA0)($at)
.L800B4728:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B4764
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B4774
     addu $a2, $v1, $zero
.L800B4764:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B4728
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B4774:
    beq $a2, $zero, .L800B47F4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_patrol_template)
    addiu $a3, $a3, %lo(story_patrol_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B4798:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B4798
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
.L800B47F4:
    lui $v0, %hi(D_800DC538)
    lw $v0, %lo(D_800DC538)($v0)
    nop
    sw $v0, 0x6C($a2)
    lui $v0, %hi(D_800DC53C)
    lw $v0, %lo(D_800DC53C)($v0)
    nop
    sw $v0, 0x74($a2)
    lui $v0, %hi(D_800DC540)
    lw $v0, %lo(D_800DC540)($v0)
    nop
    sw $v0, 0x78($a2)
.L800B4824:
    jr $ra
     nop

# @routine snobo 800B482C PlaceStoryPiece360PatrolMoogle
# WHAT IT DOES: Puts a moogle that runs to and fro on piece 360 of the course.
# HOW: Only when the piece is drawn for the first time: a moogle, turned by 2616 (4096 is a full turn). Eight numbers
#      give it its start, the x of the two ends of its run, its movement and the end it goes to first.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece360PatrolMoogle, "ax", @progbits
.globl PlaceStoryPiece360PatrolMoogle
PlaceStoryPiece360PatrolMoogle:
    beq $a1, $zero, .L800B49B4
     addu $t3, $a0, $zero
    ori $t0, $zero, 0x1F
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    addiu $t1, $zero, -0x1
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    lui $a0, %hi(story_piece_360_patrol_moogle)
    lw $a0, %lo(story_piece_360_patrol_moogle)($a0)
    lui $v1, %hi(D_800DC548)
    lw $v1, %lo(D_800DC548)($v1)
    lui $a1, %hi(D_800DC550)
    lw $a1, %lo(D_800DC550)($a1)
    lui $a2, %hi(D_800DC554)
    lw $a2, %lo(D_800DC554)($a2)
    ori $v0, $zero, 0xA38
    lui $at, %hi(D_800DBD90)
    sh $v0, %lo(D_800DBD90)($at)
    lui $at, %hi(D_800DBD98)
    sw $a0, %lo(D_800DBD98)($at)
    lui $a0, %hi(D_800DC54C)
    lw $a0, %lo(D_800DC54C)($a0)
    lui $v0, 0x60
    lui $at, %hi(D_800DBD9C)
    sw $v1, %lo(D_800DBD9C)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBDA4)
    sw $v1, %lo(D_800DBDA4)($at)
    lui $at, %hi(D_800DBDAC)
    sw $a1, %lo(D_800DBDAC)($at)
    lui $at, %hi(D_800DBDB0)
    sw $a2, %lo(D_800DBDB0)($at)
    lui $at, %hi(D_800DBDA0)
    sw $a0, %lo(D_800DBDA0)($at)
.L800B48B8:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B48F4
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B4904
     addu $a2, $v1, $zero
.L800B48F4:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B48B8
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B4904:
    beq $a2, $zero, .L800B4984
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_patrol_template)
    addiu $a3, $a3, %lo(story_patrol_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B4928:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B4928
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
.L800B4984:
    lui $v0, %hi(D_800DC558)
    lw $v0, %lo(D_800DC558)($v0)
    nop
    sw $v0, 0x6C($a2)
    lui $v0, %hi(D_800DC55C)
    lw $v0, %lo(D_800DC55C)($v0)
    nop
    sw $v0, 0x74($a2)
    lui $v0, %hi(D_800DC560)
    lw $v0, %lo(D_800DC560)($v0)
    nop
    sw $v0, 0x78($a2)
.L800B49B4:
    jr $ra
     nop

# @routine snobo 800B49BC PlaceStoryPiece361PatrolMoogle
# WHAT IT DOES: Puts a moogle that runs to and fro on piece 361 of the course.
# HOW: Only when the piece is drawn for the first time: a moogle, turned by 4664 (4096 is a full turn). Eight numbers
#      give it its start, the x of the two ends of its run, its movement and the end it goes to first.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece361PatrolMoogle, "ax", @progbits
.globl PlaceStoryPiece361PatrolMoogle
PlaceStoryPiece361PatrolMoogle:
    beq $a1, $zero, .L800B4B44
     addu $t3, $a0, $zero
    ori $t0, $zero, 0x1F
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    addiu $t1, $zero, -0x1
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    lui $a0, %hi(story_piece_361_patrol_moogle)
    lw $a0, %lo(story_piece_361_patrol_moogle)($a0)
    lui $v1, %hi(D_800DC568)
    lw $v1, %lo(D_800DC568)($v1)
    lui $a1, %hi(D_800DC570)
    lw $a1, %lo(D_800DC570)($a1)
    lui $a2, %hi(D_800DC574)
    lw $a2, %lo(D_800DC574)($a2)
    ori $v0, $zero, 0x1238
    lui $at, %hi(D_800DBD90)
    sh $v0, %lo(D_800DBD90)($at)
    lui $at, %hi(D_800DBD98)
    sw $a0, %lo(D_800DBD98)($at)
    lui $a0, %hi(D_800DC56C)
    lw $a0, %lo(D_800DC56C)($a0)
    lui $v0, 0x60
    lui $at, %hi(D_800DBD9C)
    sw $v1, %lo(D_800DBD9C)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBDA4)
    sw $v1, %lo(D_800DBDA4)($at)
    lui $at, %hi(D_800DBDAC)
    sw $a1, %lo(D_800DBDAC)($at)
    lui $at, %hi(D_800DBDB0)
    sw $a2, %lo(D_800DBDB0)($at)
    lui $at, %hi(D_800DBDA0)
    sw $a0, %lo(D_800DBDA0)($at)
.L800B4A48:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B4A84
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B4A94
     addu $a2, $v1, $zero
.L800B4A84:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B4A48
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B4A94:
    beq $a2, $zero, .L800B4B14
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_patrol_template)
    addiu $a3, $a3, %lo(story_patrol_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B4AB8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B4AB8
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
.L800B4B14:
    lui $v0, %hi(D_800DC578)
    lw $v0, %lo(D_800DC578)($v0)
    nop
    sw $v0, 0x6C($a2)
    lui $v0, %hi(D_800DC57C)
    lw $v0, %lo(D_800DC57C)($v0)
    nop
    sw $v0, 0x74($a2)
    lui $v0, %hi(D_800DC580)
    lw $v0, %lo(D_800DC580)($v0)
    nop
    sw $v0, 0x78($a2)
.L800B4B44:
    jr $ra
     nop

# @routine snobo 800B4B4C PlaceStoryPiece362PatrolMoogle
# WHAT IT DOES: Puts a moogle that runs to and fro on piece 362 of the course.
# HOW: Only when the piece is drawn for the first time: a moogle, turned by 2616 (4096 is a full turn). Eight numbers
#      give it its start, the x of the two ends of its run, its movement and the end it goes to first.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece362PatrolMoogle, "ax", @progbits
.globl PlaceStoryPiece362PatrolMoogle
PlaceStoryPiece362PatrolMoogle:
    beq $a1, $zero, .L800B4CD4
     addu $t3, $a0, $zero
    ori $t0, $zero, 0x1F
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    addiu $t1, $zero, -0x1
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    lui $a0, %hi(story_piece_362_patrol_moogle)
    lw $a0, %lo(story_piece_362_patrol_moogle)($a0)
    lui $v1, %hi(D_800DC588)
    lw $v1, %lo(D_800DC588)($v1)
    lui $a1, %hi(D_800DC590)
    lw $a1, %lo(D_800DC590)($a1)
    lui $a2, %hi(D_800DC594)
    lw $a2, %lo(D_800DC594)($a2)
    ori $v0, $zero, 0xA38
    lui $at, %hi(D_800DBD90)
    sh $v0, %lo(D_800DBD90)($at)
    lui $at, %hi(D_800DBD98)
    sw $a0, %lo(D_800DBD98)($at)
    lui $a0, %hi(D_800DC58C)
    lw $a0, %lo(D_800DC58C)($a0)
    lui $v0, 0x60
    lui $at, %hi(D_800DBD9C)
    sw $v1, %lo(D_800DBD9C)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBDA4)
    sw $v1, %lo(D_800DBDA4)($at)
    lui $at, %hi(D_800DBDAC)
    sw $a1, %lo(D_800DBDAC)($at)
    lui $at, %hi(D_800DBDB0)
    sw $a2, %lo(D_800DBDB0)($at)
    lui $at, %hi(D_800DBDA0)
    sw $a0, %lo(D_800DBDA0)($at)
.L800B4BD8:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B4C14
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B4C24
     addu $a2, $v1, $zero
.L800B4C14:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B4BD8
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B4C24:
    beq $a2, $zero, .L800B4CA4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_patrol_template)
    addiu $a3, $a3, %lo(story_patrol_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B4C48:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B4C48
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
.L800B4CA4:
    lui $v0, %hi(D_800DC598)
    lw $v0, %lo(D_800DC598)($v0)
    nop
    sw $v0, 0x6C($a2)
    lui $v0, %hi(D_800DC59C)
    lw $v0, %lo(D_800DC59C)($v0)
    nop
    sw $v0, 0x74($a2)
    lui $v0, %hi(D_800DC5A0)
    lw $v0, %lo(D_800DC5A0)($v0)
    nop
    sw $v0, 0x78($a2)
.L800B4CD4:
    jr $ra
     nop

# @routine snobo 800B4CDC PlaceStoryPiece363PatrolMoogles
# WHAT IT DOES: Puts two moogles that run to and fro on piece 363 of the course.
# HOW: Only when the piece is drawn for the first time: two moogles, turned by 2616 and 4664 (4096 is a full turn). A
#      row of eight numbers gives each its start, the x of the two ends of its run, its movement and the end it goes
#      to first.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece363PatrolMoogles, "ax", @progbits
.globl PlaceStoryPiece363PatrolMoogles
PlaceStoryPiece363PatrolMoogles:
    beq $a1, $zero, .L800B4FDC
     addu $t3, $a0, $zero
    addu $t4, $t3, $zero
    ori $t0, $zero, 0x1F
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    addiu $t1, $zero, -0x1
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    lui $a0, %hi(story_piece_363_patrol_moogles)
    lw $a0, %lo(story_piece_363_patrol_moogles)($a0)
    lui $v1, %hi(D_800DC5A8)
    lw $v1, %lo(D_800DC5A8)($v1)
    lui $a1, %hi(D_800DC5B0)
    lw $a1, %lo(D_800DC5B0)($a1)
    lui $a2, %hi(D_800DC5B4)
    lw $a2, %lo(D_800DC5B4)($a2)
    ori $v0, $zero, 0xA38
    lui $at, %hi(D_800DBD90)
    sh $v0, %lo(D_800DBD90)($at)
    lui $at, %hi(D_800DBD98)
    sw $a0, %lo(D_800DBD98)($at)
    lui $a0, %hi(D_800DC5AC)
    lw $a0, %lo(D_800DC5AC)($a0)
    lui $v0, 0x60
    lui $at, %hi(D_800DBD9C)
    sw $v1, %lo(D_800DBD9C)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBDA4)
    sw $v1, %lo(D_800DBDA4)($at)
    lui $at, %hi(D_800DBDAC)
    sw $a1, %lo(D_800DBDAC)($at)
    lui $at, %hi(D_800DBDB0)
    sw $a2, %lo(D_800DBDB0)($at)
    lui $at, %hi(D_800DBDA0)
    sw $a0, %lo(D_800DBDA0)($at)
.L800B4D6C:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B4DA8
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B4DB8
     addu $a2, $v1, $zero
.L800B4DA8:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B4D6C
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B4DB8:
    beq $a2, $zero, .L800B4E38
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_patrol_template)
    addiu $a3, $a3, %lo(story_patrol_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t4, 0x2($a2)
.L800B4DDC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B4DDC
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
.L800B4E38:
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    lui $v0, %hi(D_800DC5B8)
    lw $v0, %lo(D_800DC5B8)($v0)
    lui $a0, %hi(D_800DC5C4)
    lw $a0, %lo(D_800DC5C4)($a0)
    sw $v0, 0x6C($a2)
    lui $v0, %hi(D_800DC5BC)
    lw $v0, %lo(D_800DC5BC)($v0)
    ori $t0, $zero, 0x1F
    sw $v0, 0x74($a2)
    lui $v0, %hi(D_800DC5C0)
    lw $v0, %lo(D_800DC5C0)($v0)
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    sw $v0, 0x78($a2)
    lui $v1, %hi(D_800DC5C8)
    lw $v1, %lo(D_800DC5C8)($v1)
    addiu $t1, $zero, -0x1
    lui $at, %hi(D_800DBD98)
    sw $a0, %lo(D_800DBD98)($at)
    lui $a0, %hi(D_800DC5CC)
    lw $a0, %lo(D_800DC5CC)($a0)
    lui $a1, %hi(D_800DC5D0)
    lw $a1, %lo(D_800DC5D0)($a1)
    lui $a2, %hi(D_800DC5D4)
    lw $a2, %lo(D_800DC5D4)($a2)
    ori $v0, $zero, 0x1238
    lui $at, %hi(D_800DBD90)
    sh $v0, %lo(D_800DBD90)($at)
    lui $v0, 0x60
    lui $at, %hi(D_800DBD9C)
    sw $v1, %lo(D_800DBD9C)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBDA4)
    sw $v1, %lo(D_800DBDA4)($at)
    lui $at, %hi(D_800DBDA0)
    sw $a0, %lo(D_800DBDA0)($at)
    lui $at, %hi(D_800DBDAC)
    sw $a1, %lo(D_800DBDAC)($at)
    lui $at, %hi(D_800DBDB0)
    sw $a2, %lo(D_800DBDB0)($at)
.L800B4EE0:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B4F1C
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B4F2C
     addu $a2, $v1, $zero
.L800B4F1C:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B4EE0
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B4F2C:
    beq $a2, $zero, .L800B4FAC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_patrol_template)
    addiu $a3, $a3, %lo(story_patrol_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B4F50:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B4F50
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
.L800B4FAC:
    lui $v0, %hi(D_800DC5D8)
    lw $v0, %lo(D_800DC5D8)($v0)
    nop
    sw $v0, 0x6C($a2)
    lui $v0, %hi(D_800DC5DC)
    lw $v0, %lo(D_800DC5DC)($v0)
    nop
    sw $v0, 0x74($a2)
    lui $v0, %hi(D_800DC5E0)
    lw $v0, %lo(D_800DC5E0)($v0)
    nop
    sw $v0, 0x78($a2)
.L800B4FDC:
    jr $ra
     nop

# @routine snobo 800B4FE4 PlaceStoryPiece374CrossingMoogle
# WHAT IT DOES: Puts a moogle that runs across the way on piece 374 of the course.
# HOW: Only when the piece is drawn for the first time: a moogle, turned by 3470 (4096 is a full turn). Seven numbers
#      give it its start, the x where it stops, the z at which the rider sets it off, and its movement.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece374CrossingMoogle, "ax", @progbits
.globl PlaceStoryPiece374CrossingMoogle
PlaceStoryPiece374CrossingMoogle:
    beq $a1, $zero, .L800B515C
     addu $t3, $a0, $zero
    ori $t0, $zero, 0x1F
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    addiu $t1, $zero, -0x1
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    lui $a0, %hi(story_piece_374_crossing_moogle)
    lw $a0, %lo(story_piece_374_crossing_moogle)($a0)
    lui $v1, %hi(D_800DC600)
    lw $v1, %lo(D_800DC600)($v1)
    lui $a1, %hi(D_800DC608)
    lw $a1, %lo(D_800DC608)($a1)
    lui $a2, %hi(D_800DC60C)
    lw $a2, %lo(D_800DC60C)($a2)
    ori $v0, $zero, 0xD8E
    lui $at, %hi(D_800DBDE4)
    sh $v0, %lo(D_800DBDE4)($at)
    lui $at, %hi(D_800DBDEC)
    sw $a0, %lo(D_800DBDEC)($at)
    lui $a0, %hi(D_800DC604)
    lw $a0, %lo(D_800DC604)($a0)
    lui $v0, 0x60
    lui $at, %hi(D_800DBDF0)
    sw $v1, %lo(D_800DBDF0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBDF8)
    sw $v1, %lo(D_800DBDF8)($at)
    lui $at, %hi(D_800DBE00)
    sw $a1, %lo(D_800DBE00)($at)
    lui $at, %hi(D_800DBE04)
    sw $a2, %lo(D_800DBE04)($at)
    lui $at, %hi(D_800DBDF4)
    sw $a0, %lo(D_800DBDF4)($at)
.L800B5070:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B50AC
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B50BC
     addu $a2, $v1, $zero
.L800B50AC:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B5070
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B50BC:
    beq $a2, $zero, .L800B513C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_runner_template)
    addiu $a3, $a3, %lo(story_runner_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B50E0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B50E0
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
.L800B513C:
    lui $v0, %hi(D_800DC610)
    lw $v0, %lo(D_800DC610)($v0)
    nop
    sw $v0, 0x6C($a2)
    lui $v0, %hi(D_800DC614)
    lw $v0, %lo(D_800DC614)($v0)
    nop
    sw $v0, 0x74($a2)
.L800B515C:
    jr $ra
     nop

# @routine snobo 800B5164 PlaceStoryPiece376CrossingMoogle
# WHAT IT DOES: Puts a moogle that runs across the way on piece 376 of the course.
# HOW: Only when the piece is drawn for the first time: a moogle, turned by 1422 (4096 is a full turn). Seven numbers
#      give it its start, the x where it stops, the z at which the rider sets it off, and its movement.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece376CrossingMoogle, "ax", @progbits
.globl PlaceStoryPiece376CrossingMoogle
PlaceStoryPiece376CrossingMoogle:
    beq $a1, $zero, .L800B52DC
     addu $t3, $a0, $zero
    ori $t0, $zero, 0x1F
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    addiu $t1, $zero, -0x1
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    lui $a0, %hi(story_piece_376_crossing_moogle)
    lw $a0, %lo(story_piece_376_crossing_moogle)($a0)
    lui $v1, %hi(D_800DC628)
    lw $v1, %lo(D_800DC628)($v1)
    lui $a1, %hi(D_800DC630)
    lw $a1, %lo(D_800DC630)($a1)
    lui $a2, %hi(D_800DC634)
    lw $a2, %lo(D_800DC634)($a2)
    ori $v0, $zero, 0x58E
    lui $at, %hi(D_800DBDE4)
    sh $v0, %lo(D_800DBDE4)($at)
    lui $at, %hi(D_800DBDEC)
    sw $a0, %lo(D_800DBDEC)($at)
    lui $a0, %hi(D_800DC62C)
    lw $a0, %lo(D_800DC62C)($a0)
    lui $v0, 0x60
    lui $at, %hi(D_800DBDF0)
    sw $v1, %lo(D_800DBDF0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBDF8)
    sw $v1, %lo(D_800DBDF8)($at)
    lui $at, %hi(D_800DBE00)
    sw $a1, %lo(D_800DBE00)($at)
    lui $at, %hi(D_800DBE04)
    sw $a2, %lo(D_800DBE04)($at)
    lui $at, %hi(D_800DBDF4)
    sw $a0, %lo(D_800DBDF4)($at)
.L800B51F0:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B522C
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B523C
     addu $a2, $v1, $zero
.L800B522C:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B51F0
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B523C:
    beq $a2, $zero, .L800B52BC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_runner_template)
    addiu $a3, $a3, %lo(story_runner_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B5260:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B5260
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
.L800B52BC:
    lui $v0, %hi(D_800DC638)
    lw $v0, %lo(D_800DC638)($v0)
    nop
    sw $v0, 0x6C($a2)
    lui $v0, %hi(D_800DC63C)
    lw $v0, %lo(D_800DC63C)($v0)
    nop
    sw $v0, 0x74($a2)
.L800B52DC:
    jr $ra
     nop

# @routine snobo 800B52E4 PlaceStoryPiece380CrossingMoogles
# WHAT IT DOES: Puts two moogles that run across the way on piece 380 of the course.
# HOW: Only when the piece is drawn for the first time: two moogles, turned by 3470 (4096 is a full turn). A row of
#      seven numbers gives each its start, the x where it stops, the z at which the rider sets it off, and its
#      movement.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece380CrossingMoogles, "ax", @progbits
.globl PlaceStoryPiece380CrossingMoogles
PlaceStoryPiece380CrossingMoogles:
    beq $a1, $zero, .L800B55C8
     addu $t3, $a0, $zero
    addu $t4, $t3, $zero
    ori $t0, $zero, 0x1F
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    addiu $t1, $zero, -0x1
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    lui $a0, %hi(story_piece_380_crossing_moogles)
    lw $a0, %lo(story_piece_380_crossing_moogles)($a0)
    lui $v1, %hi(D_800DC65C)
    lw $v1, %lo(D_800DC65C)($v1)
    lui $a1, %hi(D_800DC664)
    lw $a1, %lo(D_800DC664)($a1)
    lui $a2, %hi(D_800DC668)
    lw $a2, %lo(D_800DC668)($a2)
    ori $v0, $zero, 0xD8E
    lui $at, %hi(D_800DBDE4)
    sh $v0, %lo(D_800DBDE4)($at)
    lui $at, %hi(D_800DBDEC)
    sw $a0, %lo(D_800DBDEC)($at)
    lui $a0, %hi(D_800DC660)
    lw $a0, %lo(D_800DC660)($a0)
    lui $v0, 0x60
    lui $at, %hi(D_800DBDF0)
    sw $v1, %lo(D_800DBDF0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBDF8)
    sw $v1, %lo(D_800DBDF8)($at)
    lui $at, %hi(D_800DBE00)
    sw $a1, %lo(D_800DBE00)($at)
    lui $at, %hi(D_800DBE04)
    sw $a2, %lo(D_800DBE04)($at)
    lui $at, %hi(D_800DBDF4)
    sw $a0, %lo(D_800DBDF4)($at)
.L800B5374:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B53B0
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B53C0
     addu $a2, $v1, $zero
.L800B53B0:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B5374
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B53C0:
    beq $a2, $zero, .L800B5440
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_runner_template)
    addiu $a3, $a3, %lo(story_runner_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t4, 0x2($a2)
.L800B53E4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B53E4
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
.L800B5440:
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    lui $v0, %hi(D_800DC66C)
    lw $v0, %lo(D_800DC66C)($v0)
    lui $a0, %hi(D_800DC674)
    lw $a0, %lo(D_800DC674)($a0)
    ori $t0, $zero, 0x1F
    sw $v0, 0x6C($a2)
    lui $v0, %hi(D_800DC670)
    lw $v0, %lo(D_800DC670)($v0)
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    sw $v0, 0x74($a2)
    lui $v1, %hi(D_800DC678)
    lw $v1, %lo(D_800DC678)($v1)
    addiu $t1, $zero, -0x1
    lui $at, %hi(D_800DBDEC)
    sw $a0, %lo(D_800DBDEC)($at)
    lui $a0, %hi(D_800DC67C)
    lw $a0, %lo(D_800DC67C)($a0)
    lui $a1, %hi(D_800DC680)
    lw $a1, %lo(D_800DC680)($a1)
    lui $a2, %hi(D_800DC684)
    lw $a2, %lo(D_800DC684)($a2)
    ori $v0, $zero, 0xD8E
    lui $at, %hi(D_800DBDE4)
    sh $v0, %lo(D_800DBDE4)($at)
    lui $v0, 0x60
    lui $at, %hi(D_800DBDF0)
    sw $v1, %lo(D_800DBDF0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBDF8)
    sw $v1, %lo(D_800DBDF8)($at)
    lui $at, %hi(D_800DBDF4)
    sw $a0, %lo(D_800DBDF4)($at)
    lui $at, %hi(D_800DBE00)
    sw $a1, %lo(D_800DBE00)($at)
    lui $at, %hi(D_800DBE04)
    sw $a2, %lo(D_800DBE04)($at)
.L800B54DC:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B5518
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B5528
     addu $a2, $v1, $zero
.L800B5518:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B54DC
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B5528:
    beq $a2, $zero, .L800B55A8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_runner_template)
    addiu $a3, $a3, %lo(story_runner_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B554C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B554C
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
.L800B55A8:
    lui $v0, %hi(D_800DC688)
    lw $v0, %lo(D_800DC688)($v0)
    nop
    sw $v0, 0x6C($a2)
    lui $v0, %hi(D_800DC68C)
    lw $v0, %lo(D_800DC68C)($v0)
    nop
    sw $v0, 0x74($a2)
.L800B55C8:
    jr $ra
     nop

# @routine snobo 800B5824 PlaceStoryPiece384CrossingMoogles
# WHAT IT DOES: Puts two moogles that run across the way on piece 384 of the course.
# HOW: Only when the piece is drawn for the first time: two moogles, turned by 1422 and 3470 (4096 is a full turn). A
#      row of seven numbers gives each its start, the x where it stops, the z at which the rider sets it off, and its
#      movement.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece384CrossingMoogles, "ax", @progbits
.globl PlaceStoryPiece384CrossingMoogles
PlaceStoryPiece384CrossingMoogles:
    beq $a1, $zero, .L800B5B08
     addu $t3, $a0, $zero
    addu $t4, $t3, $zero
    ori $t0, $zero, 0x1F
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    addiu $t1, $zero, -0x1
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    lui $a0, %hi(story_piece_384_crossing_moogles)
    lw $a0, %lo(story_piece_384_crossing_moogles)($a0)
    lui $v1, %hi(D_800DC6B8)
    lw $v1, %lo(D_800DC6B8)($v1)
    lui $a1, %hi(D_800DC6C0)
    lw $a1, %lo(D_800DC6C0)($a1)
    lui $a2, %hi(D_800DC6C4)
    lw $a2, %lo(D_800DC6C4)($a2)
    ori $v0, $zero, 0x58E
    lui $at, %hi(D_800DBDE4)
    sh $v0, %lo(D_800DBDE4)($at)
    lui $at, %hi(D_800DBDEC)
    sw $a0, %lo(D_800DBDEC)($at)
    lui $a0, %hi(D_800DC6BC)
    lw $a0, %lo(D_800DC6BC)($a0)
    lui $v0, 0x60
    lui $at, %hi(D_800DBDF0)
    sw $v1, %lo(D_800DBDF0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBDF8)
    sw $v1, %lo(D_800DBDF8)($at)
    lui $at, %hi(D_800DBE00)
    sw $a1, %lo(D_800DBE00)($at)
    lui $at, %hi(D_800DBE04)
    sw $a2, %lo(D_800DBE04)($at)
    lui $at, %hi(D_800DBDF4)
    sw $a0, %lo(D_800DBDF4)($at)
.L800B58B4:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B58F0
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B5900
     addu $a2, $v1, $zero
.L800B58F0:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B58B4
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B5900:
    beq $a2, $zero, .L800B5980
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_runner_template)
    addiu $a3, $a3, %lo(story_runner_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t4, 0x2($a2)
.L800B5924:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B5924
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
.L800B5980:
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    lui $v0, %hi(D_800DC6C8)
    lw $v0, %lo(D_800DC6C8)($v0)
    lui $a0, %hi(D_800DC6D0)
    lw $a0, %lo(D_800DC6D0)($a0)
    ori $t0, $zero, 0x1F
    sw $v0, 0x6C($a2)
    lui $v0, %hi(D_800DC6CC)
    lw $v0, %lo(D_800DC6CC)($v0)
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    sw $v0, 0x74($a2)
    lui $v1, %hi(D_800DC6D4)
    lw $v1, %lo(D_800DC6D4)($v1)
    addiu $t1, $zero, -0x1
    lui $at, %hi(D_800DBDEC)
    sw $a0, %lo(D_800DBDEC)($at)
    lui $a0, %hi(D_800DC6D8)
    lw $a0, %lo(D_800DC6D8)($a0)
    lui $a1, %hi(D_800DC6DC)
    lw $a1, %lo(D_800DC6DC)($a1)
    lui $a2, %hi(D_800DC6E0)
    lw $a2, %lo(D_800DC6E0)($a2)
    ori $v0, $zero, 0xD8E
    lui $at, %hi(D_800DBDE4)
    sh $v0, %lo(D_800DBDE4)($at)
    lui $v0, 0x60
    lui $at, %hi(D_800DBDF0)
    sw $v1, %lo(D_800DBDF0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBDF8)
    sw $v1, %lo(D_800DBDF8)($at)
    lui $at, %hi(D_800DBDF4)
    sw $a0, %lo(D_800DBDF4)($at)
    lui $at, %hi(D_800DBE00)
    sw $a1, %lo(D_800DBE00)($at)
    lui $at, %hi(D_800DBE04)
    sw $a2, %lo(D_800DBE04)($at)
.L800B5A1C:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B5A58
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B5A68
     addu $a2, $v1, $zero
.L800B5A58:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B5A1C
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B5A68:
    beq $a2, $zero, .L800B5AE8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_runner_template)
    addiu $a3, $a3, %lo(story_runner_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B5A8C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B5A8C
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
.L800B5AE8:
    lui $v0, %hi(D_800DC6E4)
    lw $v0, %lo(D_800DC6E4)($v0)
    nop
    sw $v0, 0x6C($a2)
    lui $v0, %hi(D_800DC6E8)
    lw $v0, %lo(D_800DC6E8)($v0)
    nop
    sw $v0, 0x74($a2)
.L800B5B08:
    jr $ra
     nop

# @routine snobo 800B5D64 PlaceStoryPiece394CrossingMoogles
# WHAT IT DOES: Puts two moogles that run across the way on piece 394 of the course.
# HOW: Only when the piece is drawn for the first time: two moogles, turned by 3470 and 1422 (4096 is a full turn). A
#      row of seven numbers gives each its start, the x where it stops, the z at which the rider sets it off, and its
#      movement.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece394CrossingMoogles, "ax", @progbits
.globl PlaceStoryPiece394CrossingMoogles
PlaceStoryPiece394CrossingMoogles:
    beq $a1, $zero, .L800B6048
     addu $t3, $a0, $zero
    addu $t4, $t3, $zero
    ori $t0, $zero, 0x1F
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    addiu $t1, $zero, -0x1
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    lui $a0, %hi(story_piece_394_crossing_moogles)
    lw $a0, %lo(story_piece_394_crossing_moogles)($a0)
    lui $v1, %hi(D_800DC738)
    lw $v1, %lo(D_800DC738)($v1)
    lui $a1, %hi(D_800DC740)
    lw $a1, %lo(D_800DC740)($a1)
    lui $a2, %hi(D_800DC744)
    lw $a2, %lo(D_800DC744)($a2)
    ori $v0, $zero, 0xD8E
    lui $at, %hi(D_800DBDE4)
    sh $v0, %lo(D_800DBDE4)($at)
    lui $at, %hi(D_800DBDEC)
    sw $a0, %lo(D_800DBDEC)($at)
    lui $a0, %hi(D_800DC73C)
    lw $a0, %lo(D_800DC73C)($a0)
    lui $v0, 0x60
    lui $at, %hi(D_800DBDF0)
    sw $v1, %lo(D_800DBDF0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBDF8)
    sw $v1, %lo(D_800DBDF8)($at)
    lui $at, %hi(D_800DBE00)
    sw $a1, %lo(D_800DBE00)($at)
    lui $at, %hi(D_800DBE04)
    sw $a2, %lo(D_800DBE04)($at)
    lui $at, %hi(D_800DBDF4)
    sw $a0, %lo(D_800DBDF4)($at)
.L800B5DF4:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B5E30
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B5E40
     addu $a2, $v1, $zero
.L800B5E30:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B5DF4
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B5E40:
    beq $a2, $zero, .L800B5EC0
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_runner_template)
    addiu $a3, $a3, %lo(story_runner_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t4, 0x2($a2)
.L800B5E64:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B5E64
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
.L800B5EC0:
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    lui $v0, %hi(D_800DC748)
    lw $v0, %lo(D_800DC748)($v0)
    lui $a0, %hi(D_800DC750)
    lw $a0, %lo(D_800DC750)($a0)
    ori $t0, $zero, 0x1F
    sw $v0, 0x6C($a2)
    lui $v0, %hi(D_800DC74C)
    lw $v0, %lo(D_800DC74C)($v0)
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    sw $v0, 0x74($a2)
    lui $v1, %hi(D_800DC754)
    lw $v1, %lo(D_800DC754)($v1)
    addiu $t1, $zero, -0x1
    lui $at, %hi(D_800DBDEC)
    sw $a0, %lo(D_800DBDEC)($at)
    lui $a0, %hi(D_800DC758)
    lw $a0, %lo(D_800DC758)($a0)
    lui $a1, %hi(D_800DC75C)
    lw $a1, %lo(D_800DC75C)($a1)
    lui $a2, %hi(D_800DC760)
    lw $a2, %lo(D_800DC760)($a2)
    ori $v0, $zero, 0x58E
    lui $at, %hi(D_800DBDE4)
    sh $v0, %lo(D_800DBDE4)($at)
    lui $v0, 0x60
    lui $at, %hi(D_800DBDF0)
    sw $v1, %lo(D_800DBDF0)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DBDF8)
    sw $v1, %lo(D_800DBDF8)($at)
    lui $at, %hi(D_800DBDF4)
    sw $a0, %lo(D_800DBDF4)($at)
    lui $at, %hi(D_800DBE00)
    sw $a1, %lo(D_800DBE00)($at)
    lui $at, %hi(D_800DBE04)
    sw $a2, %lo(D_800DBE04)($at)
.L800B5F5C:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B5F98
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800B5FA8
     addu $a2, $v1, $zero
.L800B5F98:
    addiu $t0, $t0, -0x1
    bne $t0, $t1, .L800B5F5C
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B5FA8:
    beq $a2, $zero, .L800B6028
     addiu $t0, $a2, 0x4
    lui $a3, %hi(story_runner_template)
    addiu $a3, $a3, %lo(story_runner_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B5FCC:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B5FCC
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
.L800B6028:
    lui $v0, %hi(D_800DC764)
    lw $v0, %lo(D_800DC764)($v0)
    nop
    sw $v0, 0x6C($a2)
    lui $v0, %hi(D_800DC768)
    lw $v0, %lo(D_800DC768)($v0)
    nop
    sw $v0, 0x74($a2)
.L800B6048:
    jr $ra
     nop
