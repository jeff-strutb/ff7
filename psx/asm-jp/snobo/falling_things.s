# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800AD3F8 DropStoryStalactite
# WHAT IT DOES: Lets a stalactite fall to the ground.
# HOW: It glows in its first eight frames. The sound comes shortly before it is down. It stays there for 60 frames.
# Entry: the actor. Exit: its place, and its next routine.
.section .text.DropStoryStalactite, "ax", @progbits
.globl DropStoryStalactite
DropStoryStalactite:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lhu $v0, 0x84($s0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800AD448
     sh $v1, 0x84($s0)
    lh $v1, 0x84($s0)
    ori $v0, $zero, 0x1
    sw $v0, 0xC($s0)
    ori $v0, $zero, 0x8
    subu $v0, $v0, $v1
    sll $v0, $v0, 7
    j .L800AD44C
     sw $v0, 0x10($s0)
.L800AD448:
    sw $zero, 0xC($s0)
.L800AD44C:
    lw $v0, 0x70($s0)
    lw $v1, 0x2C($s0)
    lw $a0, 0x34($s0)
    addiu $v0, $v0, 0x1000
    addu $v1, $v1, $v0
    slt $a0, $a0, $v1
    sw $v0, 0x70($s0)
    beq $a0, $zero, .L800AD484
     sw $v1, 0x2C($s0)
    lui $v0, %hi(FadeStoryStalactite)
    addiu $v0, $v0, %lo(FadeStoryStalactite)
    sw $v0, 0x38($s0)
    ori $v0, $zero, 0x3C
    sh $v0, 0x84($s0)
.L800AD484:
    lh $v0, 0x86($s0)
    nop
    bne $v0, $zero, .L800AD4C0
     lui $v0, 0xFFFE
    lw $v1, 0x34($s0)
    lw $a0, 0x2C($s0)
    addu $v1, $v1, $v0
    slt $v1, $v1, $a0
    beq $v1, $zero, .L800AD4C0
     ori $a0, $zero, 0x3
    ori $a1, $zero, 0x1AB
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
    ori $v0, $zero, 0x1
    sh $v0, 0x86($s0)
.L800AD4C0:
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800AD4E8
     ori $a0, $zero, 0x2
    ori $a1, $zero, 0xF0
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
    sb $zero, 0x1($s0)
    sh $zero, 0x14($s0)
.L800AD4E8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800AD4FC FadeStoryStalactite
# WHAT IT DOES: Leaves a stalactite on the ground for its time, lets it flicker for 31 frames and go.
# HOW: Its time counts down first; a hit at a speed above 256 in that time sounds, and it cannot be hit again. With
#      the time over nothing hits it any more, and a second count hides it in every other frame until it is above 30.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.FadeStoryStalactite, "ax", @progbits
.globl FadeStoryStalactite
FadeStoryStalactite:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x1C($sp)
    lh $v0, 0x84($s0)
    nop
    beq $v0, $zero, .L800AD54C
     addu $v1, $v0, $zero
    lbu $v0, 0x1($s0)
    addiu $v1, $v1, -0x1
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800AD570
     sh $v1, 0x84($s0)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0xF0
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
    sb $zero, 0x1($s0)
    j .L800AD570
     sh $zero, 0x14($s0)
.L800AD54C:
    lhu $v0, 0x8A($s0)
    sh $zero, 0x14($s0)
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800AD570
     sh $v1, 0x8A($s0)
    sb $zero, 0x0($s0)
.L800AD570:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800AD584 PlaceStoryStalactite
# WHAT IT DOES: Puts a stalactite on a piece of the course.
# HOW: Bit 0 of the kind chooses the model. With bit 1 it never falls and cannot be hit.
# Entry: the piece, the way it is turned, the kind, the place on the ground and the height. Exit: a new actor.
.section .text.PlaceStoryStalactite, "ax", @progbits
.globl PlaceStoryStalactite
PlaceStoryStalactite:
    addu $t0, $a2, $zero
    andi $a2, $a2, 0x2
    beq $a2, $zero, .L800AD5C0
     ori $a2, $zero, 0x1F
    lui $at, %hi(D_800DBE8C)
    sw $zero, %lo(D_800DBE8C)($at)
    lui $at, %hi(D_800DBE68)
    sh $zero, %lo(D_800DBE68)($at)
    j .L800AD5D0
     nop
.L800AD5AC:
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AD684
     addu $a2, $v1, $zero
.L800AD5C0:
    lui $v0, %hi(WaitStoryStalactite)
    addiu $v0, $v0, %lo(WaitStoryStalactite)
    lui $at, %hi(D_800DBE8C)
    sw $v0, %lo(D_800DBE8C)($at)
.L800AD5D0:
    lui $t2, %hi(story_actors)
    addiu $t2, $t2, %lo(story_actors)
    andi $v0, $t0, 0x1
    addiu $v0, $v0, 0x10C
    lui $at, %hi(stalactite_template)
    sh $v0, %lo(stalactite_template)($at)
    lui $at, %hi(D_800DBE74)
    sh $a1, %lo(D_800DBE74)($at)
    lw $v0, 0x0($a3)
    addiu $t1, $zero, -0x1
    lui $at, %hi(D_800DBE7C)
    sw $v0, %lo(D_800DBE7C)($at)
    lw $v0, 0x4($a3)
    lw $v1, 0xC($a3)
    lui $a1, %hi(story_actor_slot)
    lh $a1, %lo(story_actor_slot)($a1)
    subu $v0, $v0, $v1
    lui $at, %hi(D_800DBE80)
    sw $v0, %lo(D_800DBE80)($at)
    lw $v0, 0x4($a3)
    lui $v1, 0x2
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBE88)
    sw $v0, %lo(D_800DBE88)($at)
    sll $v0, $t0, 16
    lw $v1, 0x8($a3)
    sra $v0, $v0, 16
    lui $at, %hi(D_800DBE90)
    sw $v0, %lo(D_800DBE90)($at)
    lui $at, %hi(D_800DBE84)
    sw $v1, %lo(D_800DBE84)($at)
.L800AD64C:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t2
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L800AD5AC
     addiu $v0, $a1, 0x1
    addiu $a2, $a2, -0x1
    bne $a2, $t1, .L800AD64C
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AD684:
    beq $a2, $zero, .L800AD704
     addiu $t0, $a2, 0x4
    lui $a3, %hi(stalactite_template)
    addiu $a3, $a3, %lo(stalactite_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $a0, 0x2($a2)
.L800AD6A8:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AD6A8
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
.L800AD704:
    jr $ra
     nop

# @routine snobo 800AD70C BounceStorySnowball
# WHAT IT DOES: Lets a ball of snow bounce along until its time is over. Then it waits to start again.
# HOW: It flickers in the last 15 frames. A ball that hit the rider does not come back. Its first three bounces are
#      heard, the louder the nearer they are.
# Entry: the actor. Exit: its place, and its next routine.
.section .text.BounceStorySnowball, "ax", @progbits
.globl BounceStorySnowball
BounceStorySnowball:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lhu $v0, 0x84($s0)
    nop
    addiu $v1, $v0, -0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $zero, .L800AD77C
     sh $v1, 0x84($s0)
    lh $v0, 0x86($s0)
    nop
    beq $v0, $zero, .L800AD750
     nop
    j .L800AD8DC
     sb $zero, 0x0($s0)
.L800AD750:
    jal func_80042BE0
     sh $zero, 0x14($s0)
    andi $v0, $v0, 0x1F
    addiu $v0, $v0, 0x8
    sh $v0, 0x84($s0)
    lui $v0, %hi(StartStorySnowball)
    addiu $v0, $v0, %lo(StartStorySnowball)
    sw $v0, 0x38($s0)
    addiu $v0, $zero, -0x1
    j .L800AD8DC
     sh $v0, 0x8A($s0)
.L800AD77C:
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L800AD798
     nop
    lhu $v0, 0x8A($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x8A($s0)
.L800AD798:
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800AD7C4
     ori $a0, $zero, 0x2
    ori $a1, $zero, 0xF0
    addu $a2, $zero, $zero
    ori $v0, $zero, 0x1
    sb $zero, 0x1($s0)
    sh $zero, 0x14($s0)
    jal PlaySnowboardSound
     sh $v0, 0x86($s0)
.L800AD7C4:
    lw $v0, 0x28($s0)
    lw $v1, 0x6C($s0)
    lw $a0, 0x74($s0)
    lw $a1, 0x70($s0)
    sh $zero, 0x24($s0)
    addu $v0, $v0, $v1
    sw $v0, 0x28($s0)
    lw $v0, 0x30($s0)
    lw $v1, 0x2C($s0)
    addu $v0, $v0, $a0
    sw $v0, 0x30($s0)
    lw $v0, 0x70($s0)
    lw $a0, 0x6C($s0)
    addu $v1, $v1, $a1
    sw $v1, 0x2C($s0)
    lw $v1, 0x2C($s0)
    lw $a1, 0x34($s0)
    addiu $v0, $v0, 0x1000
    subu $a0, $zero, $a0
    sra $a0, $a0, 11
    sw $v0, 0x70($s0)
    lhu $v0, 0x22($s0)
    slt $v1, $a1, $v1
    addu $v0, $v0, $a0
    beq $v1, $zero, .L800AD8DC
     sh $v0, 0x22($s0)
    lw $v0, 0x70($s0)
    lhu $v1, 0x88($s0)
    sw $a1, 0x2C($s0)
    subu $v0, $zero, $v0
    sra $v0, $v0, 1
    sw $v0, 0x70($s0)
    addiu $v0, $v1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    beq $v1, $zero, .L800AD8DC
     sh $v0, 0x88($s0)
    lhu $v1, 0x2($s0)
    lui $v0, %hi(piece_in_course)
    lhu $v0, %lo(piece_in_course)($v0)
    nop
    subu $v1, $v1, $v0
    ori $v0, $zero, 0x7
    subu $v0, $v0, $v1
    sll $a3, $v0, 4
    sll $v0, $v0, 20
    lui $v1, %hi(bounce_sound_volume)
    lh $v1, %lo(bounce_sound_volume)($v1)
    sra $a2, $v0, 16
    slt $v1, $a2, $v1
    beq $v1, $zero, .L800AD8BC
     ori $a0, $zero, 0x4
    lui $v0, %hi(snowboard_frame)
    lh $v0, %lo(snowboard_frame)($v0)
    lui $v1, %hi(bounce_sound_frame)
    lh $v1, %lo(bounce_sound_frame)($v1)
    nop
    subu $v0, $v0, $v1
    slti $v0, $v0, 0xB
    bne $v0, $zero, .L800AD8DC
     nop
.L800AD8BC:
    lui $v0, %hi(snowboard_frame)
    lhu $v0, %lo(snowboard_frame)($v0)
    lui $at, %hi(bounce_sound_volume)
    sh $a3, %lo(bounce_sound_volume)($at)
    lui $at, %hi(bounce_sound_frame)
    sh $v0, %lo(bounce_sound_frame)($at)
    jal PlaySnowboardSound
     ori $a1, $zero, 0x1AB
.L800AD8DC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800AD8F0 PlaceStoryBouncingBall
# WHAT IT DOES: Puts a bouncing ball of snow on a piece of the course.
# HOW: Bit 0 of the kind says the side it comes from, bit 1 which of two speeds and times it has. A free actor is taken
#      for granted. It is not drawn until it starts.
# Entry: the piece, the way it is turned, the kind, the place. Exit: a new actor.
.section .text.PlaceStoryBouncingBall, "ax", @progbits
.globl PlaceStoryBouncingBall
PlaceStoryBouncingBall:
    lui $t0, 0xC
    andi $v0, $a2, 0x1
    beq $v0, $zero, .L800AD904
     addu $t2, $a2, $zero
    lui $t0, 0xFFF4
.L800AD904:
    lui $at, %hi(D_800DBEC4)
    sh $a1, %lo(D_800DBEC4)($at)
    lw $v0, 0x0($a3)
    nop
    addu $v0, $t0, $v0
    lui $at, %hi(D_800DBEE0)
    sw $v0, %lo(D_800DBEE0)($at)
    lw $v0, 0x4($a3)
    lui $v1, 0xFFC0
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBEE4)
    sw $v0, %lo(D_800DBEE4)($at)
    lw $v0, 0x8($a3)
    nop
    addu $v0, $t0, $v0
    lui $at, %hi(D_800DBEE8)
    sw $v0, %lo(D_800DBEE8)($at)
    lw $v0, 0x4($a3)
    lui $v1, 0xFFF8
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBED8)
    sw $v0, %lo(D_800DBED8)($at)
    andi $v0, $a2, 0x2
    beq $v0, $zero, .L800AD984
     ori $v0, $zero, 0x68
    j .L800AD988
     nop
.L800AD970:
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AD9E0
     addu $a2, $a1, $zero
.L800AD984:
    ori $v0, $zero, 0x90
.L800AD988:
    lui $at, %hi(D_800DBEEC)
    sw $v0, %lo(D_800DBEEC)($at)
    lui $v1, %hi(story_actor_slot)
    lh $v1, %lo(story_actor_slot)($v1)
    ori $a2, $zero, 0x1F
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    addiu $a3, $zero, -0x1
.L800AD9A8:
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a1, $v0, $t0
    lbu $v0, 0x0($a1)
    nop
    beq $v0, $zero, .L800AD970
     addiu $v0, $v1, 0x1
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800AD9A8
     andi $v1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AD9E0:
    beq $a2, $zero, .L800ADA60
     addiu $t0, $a2, 0x4
    lui $a3, %hi(bouncing_ball_template)
    addiu $a3, $a3, %lo(bouncing_ball_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $a0, 0x2($a2)
.L800ADA04:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800ADA04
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
.L800ADA60:
    sll $v0, $t2, 16
    sra $v0, $v0, 15
    lui $at, %hi(bouncing_ball_speeds)
    addu $at, $at, $v0
    lh $v1, %lo(bouncing_ball_speeds)($at)
    addiu $v0, $zero, -0x1
    sh $v0, 0x8A($a2)
    sll $t0, $v1, 12
    sw $t0, 0x6C($a2)
    jr $ra
     sw $t0, 0x74($a2)

# @routine snobo 800ADA8C PlaceStoryCrossingBall
# WHAT IT DOES: Puts a ball of snow on a piece of the course that rolls across the way.
# HOW: The kind gives its turn, movement, time and spin. A free actor is taken for granted. It is not drawn until it
#      starts.
# Entry: the piece, the kind, the place. Exit: a new actor.
.section .text.PlaceStoryCrossingBall, "ax", @progbits
.globl PlaceStoryCrossingBall
PlaceStoryCrossingBall:
    addu $t2, $a1, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $v0, $a1, 1
    ori $t0, $zero, 0x1F
    lui $at, %hi(crossing_ball_turns)
    addu $at, $at, $v0
    lhu $v0, %lo(crossing_ball_turns)($at)
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    lui $at, %hi(D_800DBF14)
    sh $v0, %lo(D_800DBF14)($at)
    lw $v0, 0x0($a2)
    lui $v1, 0xFFF8
    lui $at, %hi(D_800DBF30)
    sw $v0, %lo(D_800DBF30)($at)
    lw $v0, 0x4($a2)
    lui $a3, %hi(story_actor_slot)
    lh $a3, %lo(story_actor_slot)($a3)
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DBF34)
    sw $v0, %lo(D_800DBF34)($at)
    lw $v0, 0x8($a2)
    addiu $a2, $zero, -0x1
    lui $at, %hi(D_800DBF3C)
    sw $a1, %lo(D_800DBF3C)($at)
    lui $at, %hi(D_800DBF38)
    sw $v0, %lo(D_800DBF38)($at)
.L800ADAFC:
    sll $v0, $a3, 3
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800ADB38
     addiu $v0, $a3, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800ADB48
     addu $a2, $v1, $zero
.L800ADB38:
    addiu $t0, $t0, -0x1
    bne $t0, $a2, .L800ADAFC
     andi $a3, $v0, 0x1F
    addu $a2, $zero, $zero
.L800ADB48:
    beq $a2, $zero, .L800ADBC8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(crossing_ball_template)
    addiu $a3, $a3, %lo(crossing_ball_template)
    addiu $t1, $a3, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $a0, 0x2($a2)
.L800ADB6C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800ADB6C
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
.L800ADBC8:
    sll $v1, $t2, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(crossing_ball_movements)
    addu $at, $at, $v0
    lw $v1, %lo(crossing_ball_movements)($at)
    nop
    sw $v1, 0x6C($a2)
    lui $at, %hi(D_800DBF44)
    addu $at, $at, $v0
    lw $v1, %lo(D_800DBF44)($at)
    nop
    sw $v1, 0x70($a2)
    lui $at, %hi(D_800DBF48)
    addu $at, $at, $v0
    lw $v1, %lo(D_800DBF48)($at)
    addiu $v0, $zero, -0x1
    sh $v0, 0x8A($a2)
    jr $ra
     sw $v1, 0x74($a2)

# @routine snobo 800ADC20 StartStoryCrossingBall
# WHAT IT DOES: Starts a ball that rolls across the way, when the rider is three pieces away or nearer and its wait is
#               over.
# HOW: The wait counts down only while the rider is that near, and the ball stays hidden. Then it is put at the place
#      in its values, can be hit from 160 pixels away, and gets its time to roll from a table: 128 frames for kinds 0
#      and 1, 152 for 2 and 3.
# Entry: the actor. Exit: its place, time and next routine.
.section .text.StartStoryCrossingBall, "ax", @progbits
.globl StartStoryCrossingBall
StartStoryCrossingBall:
    addu $a3, $a0, $zero
    lh $v0, 0x2($a3)
    lui $v1, %hi(piece_in_course)
    lh $v1, %lo(piece_in_course)($v1)
    nop
    subu $v0, $v0, $v1
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L800ADCB8
     addiu $v1, $zero, -0x1
    lhu $v0, 0x84($a3)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x84($a3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800ADC6C
     addiu $v0, $zero, -0x1
    j .L800ADCB8
     sh $v0, 0x8A($a3)
.L800ADC6C:
    lw $a0, 0x3C($a3)
    lw $a1, 0x40($a3)
    lw $a2, 0x44($a3)
    lw $v1, 0x48($a3)
    ori $v0, $zero, 0xA0
    sh $v0, 0x14($a3)
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    sw $a0, 0x28($a3)
    sw $a1, 0x2C($a3)
    sw $a2, 0x30($a3)
    lui $at, %hi(crossing_ball_times)
    addu $at, $at, $v1
    lhu $v1, %lo(crossing_ball_times)($at)
    lui $v0, %hi(RollStoryCrossingBall)
    addiu $v0, $v0, %lo(RollStoryCrossingBall)
    sh $zero, 0x8A($a3)
    sw $v0, 0x38($a3)
    sh $v1, 0x84($a3)
.L800ADCB8:
    jr $ra
     nop

# @routine snobo 800ADCC0 RollStoryCrossingBall
# WHAT IT DOES: Lets a ball of snow roll across the way until its time is over. Then it waits to start again.
# HOW: It flickers in the last 15 frames. A ball that hit the rider does not come back.
# Entry: the actor. Exit: its place, and its next routine.
.section .text.RollStoryCrossingBall, "ax", @progbits
.globl RollStoryCrossingBall
RollStoryCrossingBall:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800ADCFC
     ori $v0, $zero, 0x1
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0xF0
    addu $a2, $zero, $zero
    sb $zero, 0x1($s0)
    sh $zero, 0x14($s0)
    jal PlaySnowboardSound
     sh $v0, 0x86($s0)
.L800ADCFC:
    lhu $v0, 0x84($s0)
    nop
    addiu $v1, $v0, -0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $zero, .L800ADD54
     sh $v1, 0x84($s0)
    lh $v0, 0x86($s0)
    nop
    beq $v0, $zero, .L800ADD30
     nop
    j .L800ADD70
     sb $zero, 0x0($s0)
.L800ADD30:
    lui $v0, %hi(StartStoryCrossingBall)
    addiu $v0, $v0, %lo(StartStoryCrossingBall)
    sb $zero, 0x1($s0)
    jal func_80042BE0
     sw $v0, 0x38($s0)
    andi $v0, $v0, 0x1F
    addiu $v0, $v0, 0x8
    j .L800ADD70
     sh $v0, 0x84($s0)
.L800ADD54:
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L800ADD70
     nop
    lhu $v0, 0x8A($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x8A($s0)
.L800ADD70:
    lw $v0, 0x28($s0)
    lw $a0, 0x6C($s0)
    lw $v1, 0x2C($s0)
    lw $a1, 0x70($s0)
    addu $v0, $v0, $a0
    sw $v0, 0x28($s0)
    lw $v0, 0x30($s0)
    lw $a0, 0x74($s0)
    addu $v1, $v1, $a1
    sw $v1, 0x2C($s0)
    lw $v1, 0x48($s0)
    addu $v0, $v0, $a0
    sll $v1, $v1, 1
    sw $v0, 0x30($s0)
    lhu $v0, 0x1E($s0)
    lui $at, %hi(crossing_ball_rolls)
    addu $at, $at, $v1
    lhu $v1, %lo(crossing_ball_rolls)($at)
    sh $zero, 0x24($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x1E($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
