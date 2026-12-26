# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800ADD1C UpdateSlopeSnowman
# WHAT IT DOES: Waits until the rider hits the snowman. A fast rider throws it up the slope, a slow one lets it go.
# HOW: The piece it stood on is kept, so that a balloon near it goes up.
# Entry: the actor. Exit: its next routine, once it was hit.
.section .text.UpdateSlopeSnowman, "ax", @progbits
.globl UpdateSlopeSnowman
UpdateSlopeSnowman:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800ADDA0
     nop
    lhu $v0, 0x2($s0)
    lui $at, %hi(saucer_hit_piece)
    sh $v0, %lo(saucer_hit_piece)($at)
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800ADD94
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
    lui $v0, %hi(ThrowSlopeSnowman)
    addiu $v0, $v0, %lo(ThrowSlopeSnowman)
    j .L800ADD9C
     sh $zero, 0x14($s0)
.L800ADD94:
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
.L800ADD9C:
    sw $v0, 0x38($s0)
.L800ADDA0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800ADDB4 ThrowSlopeSnowman
# WHAT IT DOES: Lets a snowman fly that was hit, until it is below the ground.
# HOW: It counts as standing on the rider's piece, so that it is not taken out. It turns over, and flickers on its
#      way down.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.ThrowSlopeSnowman, "ax", @progbits
.globl ThrowSlopeSnowman
ThrowSlopeSnowman:
    addu $a2, $a0, $zero
    lw $v1, 0x2C($a2)
    lw $v0, 0x34($a2)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800ADDD8
     nop
    j .L800ADE44
     sb $zero, 0x0($a2)
.L800ADDD8:
    lui $v0, %hi(saucer_piece_in_course)
    lhu $v0, %lo(saucer_piece_in_course)($v0)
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
    blez $v1, .L800ADE44
     sh $v0, 0x1E($a2)
    lhu $v0, 0x8A($a2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x8A($a2)
.L800ADE44:
    jr $ra
     nop

# @routine snobo2 800AE068 WobbleSlopeBigSnowman
# WHAT IT DOES: Lets a big snowman wobble for 121 frames, flicker for 31 and go.
# HOW: Its lean is a sine of a sine.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.WobbleSlopeBigSnowman, "ax", @progbits
.globl WobbleSlopeBigSnowman
WobbleSlopeBigSnowman:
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
    bne $v1, $zero, .L800AE0DC
     sh $v0, 0x84($s0)
    lhu $v0, 0x8A($s0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800AE0DC
     sh $v1, 0x8A($s0)
    sb $zero, 0x0($s0)
.L800AE0DC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800AE0F0 SwaySlopeBigSnowman
# WHAT IT DOES: Lets a big snowman sway from side to side.
# HOW: Its lean is a sine of a sine. It goes to about 17 degrees on either side and comes round every 128 frames.
# Entry: the actor. Exit: its lean.
.section .text.SwaySlopeBigSnowman, "ax", @progbits
.globl SwaySlopeBigSnowman
SwaySlopeBigSnowman:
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

# @routine snobo2 800B4380 FadeStorySnowman
# WHAT IT DOES: Lets whatever has been hit stand for 61 more frames, flicker for 31 and go.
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
    bne $v0, $zero, .L800B43C4
     sh $v1, 0x84($a0)
    lhu $v0, 0x8A($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800B43C4
     sh $v1, 0x8A($a0)
    sb $zero, 0x0($a0)
.L800B43C4:
    jr $ra
     nop
