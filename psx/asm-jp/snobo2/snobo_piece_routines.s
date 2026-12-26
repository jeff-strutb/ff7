# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800B3AFC PlaceSlopePieceThings
# WHAT IT DOES: Calls the routine of a piece of the course that is drawn, if it has one.
# HOW: The routine is told whether the piece is drawn for the first time. Most put their things there only then.
# Entry: the piece's number within the course. Exit: the piece counts as drawn.
.section .text.PlaceSlopePieceThings, "ax", @progbits
.globl PlaceSlopePieceThings
PlaceSlopePieceThings:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sw $ra, 0x10($sp)
    lui $at, %hi(saucer_pieces_reached)
    addu $at, $at, $a0
    lbu $v0, %lo(saucer_pieces_reached)($at)
    nop
    bne $v0, $zero, .L800B3B38
     addu $a1, $zero, $zero
    ori $a1, $zero, 0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(saucer_pieces_reached)
    addu $at, $at, $a0
    sb $v0, %lo(saucer_pieces_reached)($at)
.L800B3B38:
    sll $v0, $a0, 2
    lui $at, %hi(saucer_piece_routines)
    addu $at, $at, $v0
    lw $v0, %lo(saucer_piece_routines)($at)
    nop
    beq $v0, $zero, .L800B3B5C
     nop
    jalr $v0
     nop
.L800B3B5C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
