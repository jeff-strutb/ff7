# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800ADBD8 PlaceSlopeSnowman
# WHAT IT DOES: Puts a snowman on a piece of the course. With the clock there is none.
# HOW: The kind picks the model: a snowman, a moogle or a chocobo.
# Entry: the piece, the place with the kind. Exit: one more actor.
.section .text.PlaceSlopeSnowman, "ax", @progbits
.globl PlaceSlopeSnowman
PlaceSlopeSnowman:
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800ADD5C
     addu $t2, $a0, $zero
    lhu $v0, 0x0($a1)
    ori $t3, $zero, 0x1
    lui $at, %hi(D_800DFAB4)
    sh $v0, %lo(D_800DFAB4)($at)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(saucer_piece_places)
    addiu $v0, $v0, %lo(saucer_piece_places)
    addu $v1, $v1, $v0
    lh $v0, 0x2($a1)
    lw $a0, 0x0($v1)
    ori $a2, $zero, 0x1F
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFABC)
    sw $v0, %lo(D_800DFABC)($at)
    lh $a0, 0x4($a1)
    lw $v0, 0x4($v1)
    lui $t0, %hi(saucer_actors)
    addiu $t0, $t0, %lo(saucer_actors)
    addu $a0, $a0, $v0
    sll $a0, $a0, 12
    lui $at, %hi(D_800DFAC0)
    sw $a0, %lo(D_800DFAC0)($at)
    lh $v0, 0x6($a1)
    lw $v1, 0x8($v1)
    addiu $a3, $zero, -0x1
    lui $at, %hi(D_800DFAC8)
    sw $a0, %lo(D_800DFAC8)($at)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFAC4)
    sw $v0, %lo(D_800DFAC4)($at)
    lhu $v0, 0x8($a1)
    lui $v1, %hi(saucer_actor_slot)
    lh $v1, %lo(saucer_actor_slot)($v1)
    addiu $v0, $v0, 0xB2
    lui $at, %hi(saucer_snowman_template)
    sh $v0, %lo(saucer_snowman_template)($at)
.L800ADC94:
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $v0, $t0
    lbu $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L800ADCD0
     addiu $v0, $v1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800ADCE0
     addu $a2, $a0, $zero
.L800ADCD0:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800ADC94
     andi $v1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800ADCE0:
    beq $a2, $zero, .L800ADD5C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_snowman_template)
    addiu $a3, $a3, %lo(saucer_snowman_template)
    addiu $t1, $a3, 0x40
    sb $t3, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800ADD00:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800ADD00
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
.L800ADD5C:
    jr $ra
     nop

# @routine snobo2 800ADE94 PlaceSlopeBigSnowman
# WHAT IT DOES: Puts a big snowman on a piece of the course. With the clock there is none.
# HOW: The kind picks the model as with the small ones. The routine keeps it, because the chocobo sways.
# Entry: the piece, the place with the kind. Exit: one more actor.
.section .text.PlaceSlopeBigSnowman, "ax", @progbits
.globl PlaceSlopeBigSnowman
PlaceSlopeBigSnowman:
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800AE01C
     addu $t2, $a0, $zero
    lh $v0, 0x8($a1)
    lui $at, %hi(D_800DFB18)
    sw $v0, %lo(D_800DFB18)($at)
    lhu $v0, 0x8($a1)
    ori $t3, $zero, 0x1
    addiu $v0, $v0, 0xB2
    lui $at, %hi(saucer_big_snowman_template)
    sh $v0, %lo(saucer_big_snowman_template)($at)
    lhu $v0, 0x0($a1)
    ori $a2, $zero, 0x1F
    lui $at, %hi(D_800DFAFC)
    sh $v0, %lo(D_800DFAFC)($at)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(saucer_piece_places)
    addiu $v0, $v0, %lo(saucer_piece_places)
    addu $v1, $v1, $v0
    lh $v0, 0x2($a1)
    lw $a0, 0x0($v1)
    lui $t0, %hi(saucer_actors)
    addiu $t0, $t0, %lo(saucer_actors)
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFB04)
    sw $v0, %lo(D_800DFB04)($at)
    lh $v0, 0x4($a1)
    lw $a0, 0x4($v1)
    addiu $a3, $zero, -0x1
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFB08)
    sw $v0, %lo(D_800DFB08)($at)
    lh $v0, 0x6($a1)
    lw $v1, 0x8($v1)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFB0C)
    sw $v0, %lo(D_800DFB0C)($at)
.L800ADF54:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800ADF90
     addiu $v0, $a0, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800ADFA0
     addu $a2, $v1, $zero
.L800ADF90:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800ADF54
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800ADFA0:
    beq $a2, $zero, .L800AE01C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_big_snowman_template)
    addiu $a3, $a3, %lo(saucer_big_snowman_template)
    addiu $t1, $a3, 0x40
    sb $t3, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800ADFC0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800ADFC0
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
.L800AE01C:
    jr $ra
     nop

# @routine snobo2 800AE024 UpdateSlopeBigSnowman
# WHAT IT DOES: Waits until the rider hits the big snowman. A hard hit makes it wobble, a soft one lets it go.
# HOW: The chocobo sways all the time.
# Entry: the actor. Exit: its next routine, once it was hit.
.section .text.UpdateSlopeBigSnowman, "ax", @progbits
.globl UpdateSlopeBigSnowman
UpdateSlopeBigSnowman:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800AE084
     nop
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800AE078
     ori $a0, $zero, 0x3
    ori $a1, $zero, 0xF0
    addu $a2, $zero, $zero
    jal PlaySnowboardSound
     sh $zero, 0x14($s0)
    lui $v0, %hi(WobbleSlopeBigSnowman)
    addiu $v0, $v0, %lo(WobbleSlopeBigSnowman)
    j .L800AE084
     sw $v0, 0x38($s0)
.L800AE078:
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
    sw $v0, 0x38($s0)
.L800AE084:
    lw $v1, 0x3C($s0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800AE09C
     nop
    jal SwaySlopeBigSnowman
     addu $a0, $s0, $zero
.L800AE09C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
