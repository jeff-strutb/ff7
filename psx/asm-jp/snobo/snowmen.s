# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800ABA64 UpdateStorySnowman
# WHAT IT DOES: Waits until the rider hits the snowman. A fast rider throws it up the slope, a slow one lets it go.
# HOW: The piece it stood on is kept, so that a balloon near it goes up.
# Entry: the actor. Exit: its next routine, once it was hit.
.section .text.UpdateStorySnowman, "ax", @progbits
.globl UpdateStorySnowman
UpdateStorySnowman:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800ABAE8
     nop
    lhu $v0, 0x2($s0)
    lui $at, %hi(story_hit_piece)
    sh $v0, %lo(story_hit_piece)($at)
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800ABADC
     lui $v0, 0xFFFD
    ori $v0, $v0, 0x8000
    ori $a1, $zero, 0xF0
    lw $v1, 0x7C($s0)
    lw $a0, 0x80($s0)
    addu $a2, $zero, $zero
    sw $v0, 0x70($s0)
    sw $a0, 0x74($s0)
    ori $a0, $zero, 0x3
    jal PlaySnowboardSound
     sw $v1, 0x6C($s0)
    lui $v0, %hi(ThrowStorySnowman)
    addiu $v0, $v0, %lo(ThrowStorySnowman)
    j .L800ABAE4
     sh $zero, 0x14($s0)
.L800ABADC:
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
.L800ABAE4:
    sw $v0, 0x38($s0)
.L800ABAE8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800ABAFC ThrowStorySnowman
# WHAT IT DOES: Lets a snowman fly that was hit, until it is below the ground.
# HOW: It counts as standing on the rider's piece, so that it is not taken out. It turns over, and flickers on its
#      way down.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.ThrowStorySnowman, "ax", @progbits
.globl ThrowStorySnowman
ThrowStorySnowman:
    addu $a2, $a0, $zero
    lw $v1, 0x2C($a2)
    lw $v0, 0x34($a2)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800ABB20
     nop
    j .L800ABB8C
     sb $zero, 0x0($a2)
.L800ABB20:
    lui $v0, %hi(piece_in_course)
    lhu $v0, %lo(piece_in_course)($v0)
    lw $a0, 0x6C($a2)
    lw $a1, 0x70($a2)
    sh $zero, 0x24($a2)
    sh $v0, 0x2($a2)
    lw $v0, 0x28($a2)
    addu $v1, $v1, $a1
    sw $v1, 0x2C($a2)
    lw $v1, 0x70($a2)
    addu $v0, $v0, $a0
    sw $v0, 0x28($a2)
    lw $v0, 0x30($a2)
    lw $a0, 0x74($a2)
    addiu $v1, $v1, 0x1000
    sw $v1, 0x70($a2)
    addu $v0, $v0, $a0
    sw $v0, 0x30($a2)
    lhu $v0, 0x1E($a2)
    lw $v1, 0x70($a2)
    addiu $v0, $v0, -0x20
    blez $v1, .L800ABB8C
     sh $v0, 0x1E($a2)
    lhu $v0, 0x8A($a2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x8A($a2)
.L800ABB8C:
    jr $ra
     nop

# @routine snobo 800ABB94 FadeStorySnowman
# WHAT IT DOES: Lets a snowman stand for 61 more frames, flicker for 31 and go.
# HOW: The time goes up to above 60, then the flicker count, which hides it in every other frame, up to above 30.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.FadeStorySnowman, "ax", @progbits
.globl FadeStorySnowman
FadeStorySnowman:
    lhu $v0, 0x84($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800ABBD8
     sh $v1, 0x84($a0)
    lhu $v0, 0x8A($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800ABBD8
     sh $v1, 0x8A($a0)
    sb $zero, 0x0($a0)
.L800ABBD8:
    jr $ra
     nop

# @routine snobo 800ABBE0 HopStorySnowman
# WHAT IT DOES: Lets a snowman hop now and then until the rider hits it.
# HOW: The wait between two hops is 32 to 63 frames.
# Entry: the actor. Exit: its place, or its next routine.
.section .text.HopStorySnowman, "ax", @progbits
.globl HopStorySnowman
HopStorySnowman:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800ABC6C
     nop
    lhu $v0, 0x2($s0)
    lui $at, %hi(story_hit_piece)
    sh $v0, %lo(story_hit_piece)($at)
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800ABC5C
     lui $v0, 0xFFFD
    ori $v0, $v0, 0x8000
    ori $a1, $zero, 0xF0
    lw $v1, 0x7C($s0)
    lw $a0, 0x80($s0)
    addu $a2, $zero, $zero
    sw $v0, 0x70($s0)
    sw $a0, 0x74($s0)
    ori $a0, $zero, 0x3
    jal PlaySnowboardSound
     sw $v1, 0x6C($s0)
    lui $v0, %hi(ThrowStorySnowman)
    addiu $v0, $v0, %lo(ThrowStorySnowman)
    sh $zero, 0x14($s0)
    j .L800ABCD0
     sw $v0, 0x38($s0)
.L800ABC5C:
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
    j .L800ABCD0
     sw $v0, 0x38($s0)
.L800ABC6C:
    lhu $v0, 0x84($s0)
    nop
    addiu $v1, $v0, -0x1
    sll $v0, $v0, 16
    bgez $v0, .L800ABC9C
     sh $v1, 0x84($s0)
    addiu $v0, $zero, -0x8000
    jal func_80042BE0
     sw $v0, 0x70($s0)
    andi $v0, $v0, 0x1F
    addiu $v0, $v0, 0x20
    sh $v0, 0x84($s0)
.L800ABC9C:
    lw $v0, 0x2C($s0)
    lw $v1, 0x70($s0)
    lw $a0, 0x34($s0)
    addu $v0, $v0, $v1
    sw $v0, 0x2C($s0)
    lw $v0, 0x70($s0)
    lw $v1, 0x2C($s0)
    addiu $v0, $v0, 0x1000
    slt $v1, $a0, $v1
    beq $v1, $zero, .L800ABCD0
     sw $v0, 0x70($s0)
    sw $a0, 0x2C($s0)
    sw $zero, 0x70($s0)
.L800ABCD0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800ABCE4 UpdateStoryBigSnowman
# WHAT IT DOES: Waits until the rider hits the big snowman. After a hard hit it wobbles, after a soft one it goes.
# HOW: The third kind sways all the time.
# Entry: the actor. Exit: its next routine, once it was hit.
.section .text.UpdateStoryBigSnowman, "ax", @progbits
.globl UpdateStoryBigSnowman
UpdateStoryBigSnowman:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800ABD44
     nop
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800ABD38
     ori $a0, $zero, 0x3
    ori $a1, $zero, 0xF0
    addu $a2, $zero, $zero
    jal PlaySnowboardSound
     sh $zero, 0x14($s0)
    lui $v0, %hi(WobbleStoryBigSnowman)
    addiu $v0, $v0, %lo(WobbleStoryBigSnowman)
    j .L800ABD44
     sw $v0, 0x38($s0)
.L800ABD38:
    lui $v0, %hi(FadeStoryBigSnowman)
    addiu $v0, $v0, %lo(FadeStoryBigSnowman)
    sw $v0, 0x38($s0)
.L800ABD44:
    lh $v0, 0x4($s0)
    ori $v1, $zero, 0x2
    addiu $v0, $v0, -0xEA
    bne $v0, $v1, .L800ABD60
     nop
    jal SwayStoryBigSnowman
     addu $a0, $s0, $zero
.L800ABD60:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800ABD74 WobbleStoryBigSnowman
# WHAT IT DOES: Lets a big snowman wobble for 121 frames, flicker for 31 and go.
# HOW: Its lean is a sine of a sine.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.WobbleStoryBigSnowman, "ax", @progbits
.globl WobbleStoryBigSnowman
WobbleStoryBigSnowman:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lh $a0, 0x84($s0)
    jal rsin
     sll $a0, $a0, 5
    jal rsin
     sra $a0, $v0, 4
    subu $v0, $zero, $v0
    lhu $v1, 0x84($s0)
    sra $v0, $v0, 3
    sh $v0, 0x1E($s0)
    sh $zero, 0x24($s0)
    addiu $v0, $v1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x79
    bne $v1, $zero, .L800ABDE8
     sh $v0, 0x84($s0)
    lhu $v0, 0x8A($s0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800ABDE8
     sh $v1, 0x8A($s0)
    sb $zero, 0x0($s0)
.L800ABDE8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800ABDFC FadeStoryBigSnowman
# WHAT IT DOES: Lets a big snowman stand for 61 more frames, flicker for 31 and go.
# HOW: The time goes up to above 60, then the flicker count, which hides it in every other frame, up to above 30. The
#      third kind, model 236, sways on all the while.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.FadeStoryBigSnowman, "ax", @progbits
.globl FadeStoryBigSnowman
FadeStoryBigSnowman:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lhu $v0, 0x84($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800ABE48
     sh $v1, 0x84($a0)
    lhu $v0, 0x8A($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800ABE48
     sh $v1, 0x8A($a0)
    sb $zero, 0x0($a0)
.L800ABE48:
    lh $v0, 0x4($a0)
    ori $v1, $zero, 0x2
    addiu $v0, $v0, -0xEA
    bne $v0, $v1, .L800ABE64
     nop
    jal SwayStoryBigSnowman
     nop
.L800ABE64:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800ABE74 SwayStoryBigSnowman
# WHAT IT DOES: Lets a big snowman sway from side to side.
# HOW: Its lean is a sine of a sine. It goes to about 17 degrees on either side and comes round every 128 frames.
# Entry: the actor. Exit: its lean.
.section .text.SwayStoryBigSnowman, "ax", @progbits
.globl SwayStoryBigSnowman
SwayStoryBigSnowman:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lhu $v0, 0x86($s0)
    nop
    sll $a0, $v0, 16
    sra $a0, $a0, 11
    addiu $v0, $v0, 0x1
    jal rsin
     sh $v0, 0x86($s0)
    jal rsin
     sra $a0, $v0, 4
    sra $v0, $v0, 3
    sh $v0, 0x22($s0)
    sh $zero, 0x24($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
