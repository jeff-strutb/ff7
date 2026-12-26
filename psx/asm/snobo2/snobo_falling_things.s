# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800B3370 FadeFallenIce
# WHAT IT DOES: Leaves fallen ice on the ground for its time, lets it flicker for 31 frames and go.
# HOW: Its time counts down first; a hit at a speed above 256 in that time sounds, and it cannot be hit again. With
#      the time over nothing hits it any more, and a second count hides it in every other frame until it is above 30.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.FadeFallenIce, "ax", @progbits
.globl FadeFallenIce
FadeFallenIce:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x1C($sp)
    lh $v0, 0x84($s0)
    nop
    beq $v0, $zero, .L800B33C0
     addu $v1, $v0, $zero
    lbu $v0, 0x1($s0)
    addiu $v1, $v1, -0x1
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B33E4
     sh $v1, 0x84($s0)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0xF0
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
    sb $zero, 0x1($s0)
    j .L800B33E4
     sh $zero, 0x14($s0)
.L800B33C0:
    lhu $v0, 0x8A($s0)
    sh $zero, 0x14($s0)
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800B33E4
     sh $v1, 0x8A($s0)
    sb $zero, 0x0($s0)
.L800B33E4:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
