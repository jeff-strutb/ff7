# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800BC4EC ClearStoryPieces
# WHAT IT DOES: Forgets which pieces of the course were drawn, for a new race.
# HOW: Clears a byte for each piece, a word at a time.
# Entry: nothing. Exit: story_pieces_reached and story_hit_piece are cleared.
.section .text.ClearStoryPieces, "ax", @progbits
.globl ClearStoryPieces
ClearStoryPieces:
    lui $v1, %hi(story_pieces_reached)
    addiu $v1, $v1, %lo(story_pieces_reached)
    ori $v0, $zero, 0x96
    addiu $a0, $zero, -0x1
.L800BC4FC:
    sw $zero, 0x0($v1)
    addiu $v0, $v0, -0x1
    bne $v0, $a0, .L800BC4FC
     addiu $v1, $v1, 0x4
    lui $at, %hi(story_hit_piece)
    sh $zero, %lo(story_hit_piece)($at)
    jr $ra
     nop

# @routine snobo 800BC51C PlaceStoryPieceThings
# WHAT IT DOES: Calls the routine of a piece of the course that is drawn, if it has one.
# HOW: The routine is told whether the piece is drawn for the first time. Most put their things there only then.
# Entry: the piece's number within the course. Exit: the piece counts as drawn.
.section .text.PlaceStoryPieceThings, "ax", @progbits
.globl PlaceStoryPieceThings
PlaceStoryPieceThings:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sw $ra, 0x10($sp)
    lui $at, %hi(story_pieces_reached)
    addu $at, $at, $a0
    lbu $v0, %lo(story_pieces_reached)($at)
    nop
    bne $v0, $zero, .L800BC558
     addu $a1, $zero, $zero
    ori $a1, $zero, 0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(story_pieces_reached)
    addu $at, $at, $a0
    sb $v0, %lo(story_pieces_reached)($at)
.L800BC558:
    sll $v0, $a0, 2
    lui $at, %hi(story_piece_routines)
    addu $at, $at, $v0
    lw $v0, %lo(story_piece_routines)($at)
    nop
    beq $v0, $zero, .L800BC57C
     nop
    jalr $v0
     nop
.L800BC57C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800BD280 PlaceStoryPiece62Nothing
# WHAT IT DOES: Nothing: piece 62 of the course has nothing on it.
# HOW: The routine is empty; the table of the pieces names it all the same.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece62Nothing, "ax", @progbits
.globl PlaceStoryPiece62Nothing
PlaceStoryPiece62Nothing:
    jr $ra
     nop

# @routine snobo 800BD3C4 PlaceStoryPiece91Nothing
# WHAT IT DOES: Nothing: piece 91 of the course has nothing on it.
# HOW: The routine is empty; the table of the pieces names it all the same.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece91Nothing, "ax", @progbits
.globl PlaceStoryPiece91Nothing
PlaceStoryPiece91Nothing:
    jr $ra
     nop

# @routine snobo 800BD508 PlaceStoryPiece230Nothing
# WHAT IT DOES: Nothing: piece 230 of the course has nothing on it.
# HOW: The routine is empty; the table of the pieces names it all the same.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece230Nothing, "ax", @progbits
.globl PlaceStoryPiece230Nothing
PlaceStoryPiece230Nothing:
    jr $ra
     nop

# @routine snobo 800BD510 PlaceStoryPiece231Nothing
# WHAT IT DOES: Nothing: piece 231 of the course has nothing on it.
# HOW: The routine is empty; the table of the pieces names it all the same.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlaceStoryPiece231Nothing, "ax", @progbits
.globl PlaceStoryPiece231Nothing
PlaceStoryPiece231Nothing:
    jr $ra
     nop

# @routine snobo 800BF744 PlayStoryPiece518Sound
# WHAT IT DOES: Plays a sound when piece 518 of the course is drawn for the first time, just before the stalactites.
# HOW: It is sound 205 on channel 4, whose volume is left as it is.
# Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
.section .text.PlayStoryPiece518Sound, "ax", @progbits
.globl PlayStoryPiece518Sound
PlayStoryPiece518Sound:
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800BF760
     sw $ra, 0x10($sp)
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0xCD
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
.L800BF760:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
