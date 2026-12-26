# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800ACB04 PatrolStoryMoogle
# WHAT IT DOES: Lets a moogle run to one of its two ends. There it turns round.
# HOW: Looks for a hit first. The legs are the second model, one of six steps of a walk that change in every second
#      frame. Within 8 pixels of the end's x the movement is turned round, and 16 frames of turning begin.
# Entry: the actor. Exit: its place, and its next routine.
.section .text.PatrolStoryMoogle, "ax", @progbits
.globl PatrolStoryMoogle
PatrolStoryMoogle:
    addu $t0, $a0, $zero
    lbu $v0, 0x1($t0)
    nop
    beq $v0, $zero, .L800ACB4C
     lui $v0, 0x2AAA
    lbu $v0, 0x1($t0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800ACB3C
     nop
    lui $v0, %hi(ThrowStoryMoogle)
    addiu $v0, $v0, %lo(ThrowStoryMoogle)
    j .L800ACB44
     sh $zero, 0x14($t0)
.L800ACB3C:
    lui $v0, %hi(FadeStoryMoogle)
    addiu $v0, $v0, %lo(FadeStoryMoogle)
.L800ACB44:
    sw $v0, 0x38($t0)
    lui $v0, 0x2AAA
.L800ACB4C:
    lw $a0, 0x48($t0)
    ori $v0, $v0, 0xAAAB
    sra $a1, $a0, 1
    mult $a1, $v0
    lw $a2, 0x6C($t0)
    lw $v1, 0x30($t0)
    lw $a3, 0x74($t0)
    lw $v0, 0x28($t0)
    addu $v1, $v1, $a3
    sw $v1, 0x30($t0)
    addu $v0, $v0, $a2
    sw $v0, 0x28($t0)
    addiu $v0, $a0, 0x1
    sra $a0, $a0, 31
    sw $v0, 0x48($t0)
    mfhi $v1
    subu $v1, $v1, $a0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a1, $a1, $v0
    sll $a1, $a1, 1
    lui $at, %hi(story_moogle_steps)
    addu $at, $at, $a1
    lhu $v0, %lo(story_moogle_steps)($at)
    lw $a0, 0x78($t0)
    sh $v0, 0x6($t0)
    sll $v0, $a0, 2
    addu $v0, $v0, $t0
    lw $v1, 0x3C($v0)
    lw $v0, 0x28($t0)
    nop
    subu $v1, $v1, $v0
    bgez $v1, .L800ACBDC
     nop
    subu $v1, $zero, $v1
.L800ACBDC:
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800ACC1C
     xori $v0, $a0, 0x1
    sw $v0, 0x78($t0)
    ori $v0, $zero, 0x10
    sw $v0, 0x44($t0)
    lui $v0, %hi(TurnStoryPatrol)
    addiu $v0, $v0, %lo(TurnStoryPatrol)
    sw $v0, 0x38($t0)
    lw $v0, 0x6C($t0)
    lw $v1, 0x74($t0)
    subu $v0, $zero, $v0
    subu $v1, $zero, $v1
    sw $v0, 0x6C($t0)
    sw $v1, 0x74($t0)
.L800ACC1C:
    jr $ra
     nop

# @routine snobo 800ACC24 TurnStoryPatrol
# WHAT IT DOES: Turns a moogle round in 16 frames, then it runs to the other end.
# HOW: Each frame turns it by 128, which makes half a turn in all; the end it goes to next says to which side. The
#      legs walk on, and a hit counts here too.
# Entry: the actor. Exit: its turn, and its next routine.
.section .text.TurnStoryPatrol, "ax", @progbits
.globl TurnStoryPatrol
TurnStoryPatrol:
    addu $a2, $a0, $zero
    lbu $v0, 0x1($a2)
    nop
    beq $v0, $zero, .L800ACC68
     nop
    lbu $v0, 0x1($a2)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800ACC5C
     nop
    lui $v0, %hi(ThrowStoryMoogle)
    addiu $v0, $v0, %lo(ThrowStoryMoogle)
    j .L800ACC64
     sh $zero, 0x14($a2)
.L800ACC5C:
    lui $v0, %hi(FadeStoryMoogle)
    addiu $v0, $v0, %lo(FadeStoryMoogle)
.L800ACC64:
    sw $v0, 0x38($a2)
.L800ACC68:
    lw $v0, 0x78($a2)
    lh $v1, 0x20($a2)
    beq $v0, $zero, .L800ACC80
     nop
    j .L800ACC84
     addiu $v1, $v1, -0x80
.L800ACC80:
    addiu $v1, $v1, 0x80
.L800ACC84:
    lui $v0, 0x2AAA
    lw $a0, 0x48($a2)
    ori $v0, $v0, 0xAAAB
    sra $a1, $a0, 1
    mult $a1, $v0
    sh $v1, 0x20($a2)
    sh $zero, 0x24($a2)
    addiu $v0, $a0, 0x1
    sra $a0, $a0, 31
    sw $v0, 0x48($a2)
    mfhi $v1
    subu $v1, $v1, $a0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a1, $a1, $v0
    sll $a1, $a1, 1
    lw $v0, 0x44($a2)
    lui $at, %hi(story_moogle_steps)
    addu $at, $at, $a1
    lhu $v1, %lo(story_moogle_steps)($at)
    addiu $v0, $v0, -0x1
    sw $v0, 0x44($a2)
    bne $v0, $zero, .L800ACCF4
     sh $v1, 0x6($a2)
    lui $v0, %hi(PatrolStoryMoogle)
    addiu $v0, $v0, %lo(PatrolStoryMoogle)
    sw $v0, 0x38($a2)
.L800ACCF4:
    jr $ra
     nop

# @routine snobo 800ACCFC ThrowStoryMoogle
# WHAT IT DOES: Lets a moogle fly that was hit, until it is below the ground.
# HOW: The first frame gives it the rider's movement and other models, and keeps its piece, so that a balloon near it
#      goes up. It spins, and counts as standing on the rider's piece.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.ThrowStoryMoogle, "ax", @progbits
.globl ThrowStoryMoogle
ThrowStoryMoogle:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800ACD64
     lui $v0, 0xFFFE
    ori $a1, $zero, 0x135
    lw $v1, 0x7C($s0)
    lw $a0, 0x80($s0)
    addu $a2, $zero, $zero
    sb $zero, 0x1($s0)
    sw $v0, 0x70($s0)
    sw $a0, 0x74($s0)
    ori $a0, $zero, 0x3
    jal PlaySnowboardSound
     sw $v1, 0x6C($s0)
    lhu $v1, 0x2($s0)
    ori $v0, $zero, 0x105
    sh $v0, 0x4($s0)
    ori $v0, $zero, 0x10B
    sh $v0, 0x6($s0)
    lui $at, %hi(story_hit_piece)
    sh $v1, %lo(story_hit_piece)($at)
.L800ACD64:
    lw $v0, 0x2C($s0)
    lw $a0, 0x70($s0)
    lw $v1, 0x34($s0)
    addu $v0, $v0, $a0
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800ACD88
     sw $v0, 0x2C($s0)
    j .L800ACDD0
     sb $zero, 0x0($s0)
.L800ACD88:
    lw $v0, 0x70($s0)
    lw $a0, 0x6C($s0)
    lw $v1, 0x30($s0)
    lw $a1, 0x74($s0)
    addiu $v0, $v0, 0x1000
    sw $v0, 0x70($s0)
    lw $v0, 0x28($s0)
    addu $v1, $v1, $a1
    sw $v1, 0x30($s0)
    lui $v1, %hi(piece_in_course)
    lhu $v1, %lo(piece_in_course)($v1)
    addu $v0, $v0, $a0
    sw $v0, 0x28($s0)
    lhu $v0, 0x20($s0)
    sh $zero, 0x24($s0)
    sh $v1, 0x2($s0)
    addiu $v0, $v0, 0x100
    sh $v0, 0x20($s0)
.L800ACDD0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800ACE30 WaitStoryMoogle
# WHAT IT DOES: Keeps a moogle waiting until the rider is near. It crosses the way when he is fast, else it stays.
# HOW: The rider is near when his z is below the value that came with the moogle, and fast at a speed above 512.
#      Nothing moves until then.
# Entry: the actor. Exit: its next routine.
.section .text.WaitStoryMoogle, "ax", @progbits
.globl WaitStoryMoogle
WaitStoryMoogle:
    lui $v0, %hi(D_800DB200)
    lw $v0, %lo(D_800DB200)($v0)
    lw $v1, 0x40($a0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800ACE80
     nop
    lui $v0, %hi(D_800DB1E8)
    lh $v0, %lo(D_800DB1E8)($v0)
    nop
    slti $v0, $v0, 0x201
    bne $v0, $zero, .L800ACE74
     nop
    lui $v0, %hi(CrossStoryMoogle)
    addiu $v0, $v0, %lo(CrossStoryMoogle)
    j .L800ACE80
     sw $v0, 0x38($a0)
.L800ACE74:
    lui $v0, %hi(HoldStoryMoogle)
    addiu $v0, $v0, %lo(HoldStoryMoogle)
    sw $v0, 0x38($a0)
.L800ACE80:
    jr $ra
     nop

# @routine snobo 800ACE88 CrossStoryMoogle
# WHAT IT DOES: Lets a moogle run across the way to the place where it stops.
# HOW: Looks for a hit first. The legs change in every second frame. Within 16 pixels of the x where it stops it
#      stands, and gets 8 frames to turn.
# Entry: the actor. Exit: its place, and its next routine.
.section .text.CrossStoryMoogle, "ax", @progbits
.globl CrossStoryMoogle
CrossStoryMoogle:
    addu $t0, $a0, $zero
    lbu $v0, 0x1($t0)
    nop
    beq $v0, $zero, .L800ACED0
     lui $v0, 0x2AAA
    lbu $v0, 0x1($t0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800ACEC0
     nop
    lui $v0, %hi(ThrowStoryMoogle)
    addiu $v0, $v0, %lo(ThrowStoryMoogle)
    j .L800ACEC8
     sh $zero, 0x14($t0)
.L800ACEC0:
    lui $v0, %hi(FadeStoryMoogle)
    addiu $v0, $v0, %lo(FadeStoryMoogle)
.L800ACEC8:
    sw $v0, 0x38($t0)
    lui $v0, 0x2AAA
.L800ACED0:
    lw $a0, 0x48($t0)
    ori $v0, $v0, 0xAAAB
    sra $a1, $a0, 1
    mult $a1, $v0
    lw $a2, 0x6C($t0)
    lw $v1, 0x30($t0)
    lw $a3, 0x74($t0)
    lw $v0, 0x28($t0)
    addu $v1, $v1, $a3
    sw $v1, 0x30($t0)
    addu $v0, $v0, $a2
    sw $v0, 0x28($t0)
    addiu $v0, $a0, 0x1
    sra $a0, $a0, 31
    sw $v0, 0x48($t0)
    mfhi $v1
    subu $v1, $v1, $a0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a1, $a1, $v0
    sll $a1, $a1, 1
    lw $v1, 0x3C($t0)
    lw $v0, 0x28($t0)
    lui $at, %hi(story_moogle_steps)
    addu $at, $at, $a1
    lhu $a0, %lo(story_moogle_steps)($at)
    subu $v1, $v1, $v0
    bgez $v1, .L800ACF4C
     nop
    subu $v1, $zero, $v1
.L800ACF4C:
    ori $v0, $zero, 0xFFFF
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800ACF78
     sh $a0, 0x6($t0)
    ori $v0, $zero, 0x106
    sh $v0, 0x6($t0)
    lui $v0, %hi(TurnStoryMoogle)
    addiu $v0, $v0, %lo(TurnStoryMoogle)
    sw $v0, 0x38($t0)
    ori $v0, $zero, 0x8
    sw $v0, 0x44($t0)
.L800ACF78:
    jr $ra
     nop

# @routine snobo 800ACF80 TurnStoryMoogle
# WHAT IT DOES: Turns a moogle towards the slope in a few frames, then it hops on the spot.
# HOW: The height it stands at is kept for the hops.
# Entry: the actor. Exit: its turn, and its next routine.
.section .text.TurnStoryMoogle, "ax", @progbits
.globl TurnStoryMoogle
TurnStoryMoogle:
    addu $a2, $a0, $zero
    lbu $v0, 0x1($a2)
    nop
    beq $v0, $zero, .L800ACFC4
     nop
    lbu $v0, 0x1($a2)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800ACFB8
     nop
    lui $v0, %hi(ThrowStoryMoogle)
    addiu $v0, $v0, %lo(ThrowStoryMoogle)
    j .L800ACFC0
     sh $zero, 0x14($a2)
.L800ACFB8:
    lui $v0, %hi(FadeStoryMoogle)
    addiu $v0, $v0, %lo(FadeStoryMoogle)
.L800ACFC0:
    sw $v0, 0x38($a2)
.L800ACFC4:
    lw $v0, 0x6C($a2)
    lh $v1, 0x20($a2)
    blez $v0, .L800ACFDC
     nop
    j .L800ACFE0
     addiu $v1, $v1, -0x80
.L800ACFDC:
    addiu $v1, $v1, 0x80
.L800ACFE0:
    lui $v0, 0x2AAA
    lw $a0, 0x48($a2)
    ori $v0, $v0, 0xAAAB
    sra $a1, $a0, 1
    mult $a1, $v0
    sh $v1, 0x20($a2)
    sh $zero, 0x24($a2)
    addiu $v0, $a0, 0x1
    sra $a0, $a0, 31
    sw $v0, 0x48($a2)
    mfhi $v1
    subu $v1, $v1, $a0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a1, $a1, $v0
    sll $a1, $a1, 1
    lw $v0, 0x44($a2)
    lui $at, %hi(story_moogle_steps)
    addu $at, $at, $a1
    lhu $v1, %lo(story_moogle_steps)($at)
    addiu $v0, $v0, -0x1
    sw $v0, 0x44($a2)
    bne $v0, $zero, .L800AD060
     sh $v1, 0x6($a2)
    lw $v1, 0x2C($a2)
    lui $v0, %hi(HopStoryMoogle)
    addiu $v0, $v0, %lo(HopStoryMoogle)
    sw $v0, 0x38($a2)
    ori $v0, $zero, 0x8
    sw $v0, 0x48($a2)
    sw $v1, 0x44($a2)
.L800AD060:
    jr $ra
     nop

# @routine snobo 800AD068 HopStoryMoogle
# WHAT IT DOES: Lets a moogle hop on the spot, until something on its piece was hit. Then it looks round.
# HOW: Above 0 the counter is the wait on the ground, at 0 it jumps, below 0 it is in the air.
# Entry: the actor. Exit: its place, or its next routine.
.section .text.HopStoryMoogle, "ax", @progbits
.globl HopStoryMoogle
HopStoryMoogle:
    addu $a1, $a0, $zero
    lbu $v0, 0x1($a1)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800AD094
     nop
    lui $v0, %hi(ThrowStoryMoogle)
    addiu $v0, $v0, %lo(ThrowStoryMoogle)
    sh $zero, 0x14($a1)
    j .L800AD16C
     sw $v0, 0x38($a1)
.L800AD094:
    lw $v0, 0x48($a1)
    nop
    blez $v0, .L800AD0C8
     ori $v1, $zero, 0x106
    lbu $v0, 0x1($a1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AD15C
     sh $v1, 0x6($a1)
    lui $v0, %hi(FadeStoryMoogle)
    addiu $v0, $v0, %lo(FadeStoryMoogle)
    j .L800AD16C
     sw $v0, 0x38($a1)
.L800AD0C8:
    bgez $v0, .L800AD118
     ori $v0, $zero, 0x10B
    sh $v0, 0x6($a1)
    lw $v0, 0x2C($a1)
    lw $a0, 0x70($a1)
    lw $v1, 0x70($a1)
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0x1000
    sw $v0, 0x2C($a1)
    blez $v1, .L800AD15C
     sw $v1, 0x70($a1)
    lw $v0, 0x2C($a1)
    lw $v1, 0x44($a1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800AD15C
     ori $v0, $zero, 0x10
    sw $v1, 0x2C($a1)
    j .L800AD15C
     sw $v0, 0x48($a1)
.L800AD118:
    lui $v1, %hi(story_hit_piece)
    lh $v1, %lo(story_hit_piece)($v1)
    lh $v0, 0x2($a1)
    nop
    bne $v1, $v0, .L800AD158
     addiu $v0, $zero, -0x8000
    lui $v0, %hi(LookRoundStoryMoogle)
    addiu $v0, $v0, %lo(LookRoundStoryMoogle)
    sw $v0, 0x38($a1)
    ori $v0, $zero, 0xE
    sw $v0, 0x44($a1)
    sw $zero, 0x48($a1)
    lui $at, %hi(story_hit_piece)
    sh $zero, %lo(story_hit_piece)($at)
    j .L800AD15C
     nop
.L800AD158:
    sw $v0, 0x70($a1)
.L800AD15C:
    lw $v0, 0x48($a1)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x48($a1)
.L800AD16C:
    jr $ra
     nop

# @routine snobo 800AD174 HoldStoryMoogle
# WHAT IT DOES: Leaves a moogle where it is until the rider hits it.
# HOW: Does nothing but look for a hit: one at a speed above 256 makes it fly off, a softer one lets it stand for its
#      time and go.
# Entry: the actor. Exit: its next routine, once it was hit.
.section .text.HoldStoryMoogle, "ax", @progbits
.globl HoldStoryMoogle
HoldStoryMoogle:
    lbu $v0, 0x1($a0)
    nop
    beq $v0, $zero, .L800AD1B4
     nop
    lbu $v0, 0x1($a0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800AD1A8
     nop
    lui $v0, %hi(ThrowStoryMoogle)
    addiu $v0, $v0, %lo(ThrowStoryMoogle)
    j .L800AD1B0
     sh $zero, 0x14($a0)
.L800AD1A8:
    lui $v0, %hi(FadeStoryMoogle)
    addiu $v0, $v0, %lo(FadeStoryMoogle)
.L800AD1B0:
    sw $v0, 0x38($a0)
.L800AD1B4:
    jr $ra
     nop

# @routine snobo 800AD1BC LookRoundStoryMoogle
# WHAT IT DOES: Lets a moogle look round: it turns for 14 frames, stands for 180, then turns back and hops again.
# HOW: One count does it all. From 14 down to 1 it turns by 128 a frame with walking legs, then it stands until the
#      count is at -180. For the way back it gets 12 frames, two fewer than it turned away.
# Entry: the actor. Exit: its turn, and its next routine.
.section .text.LookRoundStoryMoogle, "ax", @progbits
.globl LookRoundStoryMoogle
LookRoundStoryMoogle:
    addu $a2, $a0, $zero
    lbu $v0, 0x1($a2)
    nop
    beq $v0, $zero, .L800AD200
     nop
    lbu $v0, 0x1($a2)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800AD1F4
     nop
    lui $v0, %hi(ThrowStoryMoogle)
    addiu $v0, $v0, %lo(ThrowStoryMoogle)
    j .L800AD1FC
     sh $zero, 0x14($a2)
.L800AD1F4:
    lui $v0, %hi(FadeStoryMoogle)
    addiu $v0, $v0, %lo(FadeStoryMoogle)
.L800AD1FC:
    sw $v0, 0x38($a2)
.L800AD200:
    lw $v1, 0x44($a2)
    nop
    addiu $v0, $v1, -0x1
    blez $v1, .L800AD288
     sw $v0, 0x44($a2)
    lw $v0, 0x6C($a2)
    lh $v1, 0x20($a2)
    blez $v0, .L800AD22C
     nop
    j .L800AD230
     addiu $v1, $v1, 0x80
.L800AD22C:
    addiu $v1, $v1, -0x80
.L800AD230:
    lui $v0, 0x2AAA
    lw $a0, 0x48($a2)
    ori $v0, $v0, 0xAAAB
    sra $a1, $a0, 1
    mult $a1, $v0
    sh $v1, 0x20($a2)
    sh $zero, 0x24($a2)
    addiu $v0, $a0, 0x1
    sra $a0, $a0, 31
    sw $v0, 0x48($a2)
    mfhi $v1
    subu $v1, $v1, $a0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a1, $a1, $v0
    sll $a1, $a1, 1
    lui $at, %hi(story_moogle_steps)
    addu $at, $at, $a1
    lhu $v0, %lo(story_moogle_steps)($at)
    j .L800AD2B8
     sh $v0, 0x6($a2)
.L800AD288:
    slti $v0, $v1, -0xB3
    bne $v0, $zero, .L800AD2A0
     ori $v0, $zero, 0x105
    ori $v0, $zero, 0x106
    j .L800AD2B8
     sh $v0, 0x6($a2)
.L800AD2A0:
    sh $v0, 0x4($a2)
    ori $v0, $zero, 0xC
    sw $v0, 0x44($a2)
    lui $v0, %hi(TurnStoryMoogle)
    addiu $v0, $v0, %lo(TurnStoryMoogle)
    sw $v0, 0x38($a2)
.L800AD2B8:
    jr $ra
     nop

# @routine snobo 800AD2C0 AddStoryDomeMoogle
# WHAT IT DOES: Lets a moogle fly out of a dome of snow that broke.
# HOW: It moves as the dome's first piece, a little faster upwards. A free actor is taken for granted.
# Entry: the piece of the course, the way it looks, the place, the movement. Exit: a new actor.
.section .text.AddStoryDomeMoogle, "ax", @progbits
.globl AddStoryDomeMoogle
AddStoryDomeMoogle:
    lui $t0, %hi(story_actor_slot)
    lh $t0, %lo(story_actor_slot)($t0)
    lui $at, %hi(D_800DBE2C)
    sh $a1, %lo(D_800DBE2C)($at)
    lw $v0, 0x0($a2)
    ori $a1, $zero, 0x1F
    lui $at, %hi(D_800DBE34)
    sw $v0, %lo(D_800DBE34)($at)
    lw $v0, 0x4($a2)
    lui $t1, %hi(story_actors)
    addiu $t1, $t1, %lo(story_actors)
    lui $at, %hi(D_800DBE38)
    sw $v0, %lo(D_800DBE38)($at)
    lw $v0, 0x8($a2)
    addiu $a2, $zero, -0x1
    lui $at, %hi(D_800DBE3C)
    sw $v0, %lo(D_800DBE3C)($at)
.L800AD304:
    sll $v0, $t0, 3
    addu $v0, $v0, $t0
    sll $v0, $v0, 2
    subu $v0, $v0, $t0
    sll $v0, $v0, 2
    addu $v1, $v0, $t1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AD340
     addiu $v0, $t0, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AD350
     addu $a2, $v1, $zero
.L800AD340:
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800AD304
     andi $t0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AD350:
    beq $a2, $zero, .L800AD3D0
     addiu $t1, $a2, 0x4
    lui $t0, %hi(dome_moogle_template)
    addiu $t0, $t0, %lo(dome_moogle_template)
    addiu $t2, $t0, 0x40
    ori $v0, $zero, 0x1
    sb $v0, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $a0, 0x2($a2)
.L800AD374:
    lw $v0, 0x0($t0)
    lw $v1, 0x4($t0)
    lw $a0, 0x8($t0)
    lw $a1, 0xC($t0)
    sw $v0, 0x0($t1)
    sw $v1, 0x4($t1)
    sw $a0, 0x8($t1)
    sw $a1, 0xC($t1)
    addiu $t0, $t0, 0x10
    bne $t0, $t2, .L800AD374
     addiu $t1, $t1, 0x10
    lw $v0, 0x0($t0)
    lw $v1, 0x4($t0)
    sw $v0, 0x0($t1)
    sw $v1, 0x4($t1)
    sw $zero, 0x6C($a2)
    sw $zero, 0x70($a2)
    sw $zero, 0x74($a2)
    sw $zero, 0x78($a2)
    sh $zero, 0x84($a2)
    sh $zero, 0x86($a2)
    sh $zero, 0x88($a2)
    sh $zero, 0x8A($a2)
.L800AD3D0:
    lw $v0, 0x0($a3)
    nop
    sw $v0, 0x6C($a2)
    lw $v0, 0x4($a3)
    nop
    addiu $v0, $v0, -0x1000
    sw $v0, 0x70($a2)
    lw $v0, 0x8($a3)
    jr $ra
     sw $v0, 0x74($a2)
