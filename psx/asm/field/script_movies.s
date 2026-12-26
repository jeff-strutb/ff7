# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800CCD54 PrepareMovieOpcode
# WHAT IT DOES: Opcode F8, pmvie: makes a movie ready to be played.
# HOW: Asks the main loop for it with the movie's number and waits. When movies are off it is skipped.
# Entry: nothing. Exit: goes on when the movie is ready, else the turn is over.
.section .text.PrepareMovieOpcode, "ax", @progbits
.globl PrepareMovieOpcode
PrepareMovieOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CCD7C
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0BE8)
    addiu $a0, $a0, %lo(D_800A0BE8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800CCD7C:
    lui $v0, %hi(moviesLocked)
    lbu $v0, %lo(moviesLocked)($v0)
    nop
    beq $v0, $zero, .L800CCDBC
     nop
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x2
    j .L800CCE84
     sh $a0, 0x0($v1)
.L800CCDBC:
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    lbu $a0, 0x1($v1)
    nop
    beq $a0, $zero, .L800CCE34
     ori $v0, $zero, 0x3
    bne $a0, $v0, .L800CCE84
     ori $v0, $zero, 0x1
    lh $a0, 0x26($v1)
    nop
    beq $a0, $v0, .L800CCE80
     ori $v0, $zero, 0x2
    bne $a0, $v0, .L800CCE84
     ori $v0, $zero, 0x1
    sb $zero, 0x1($v1)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    sh $zero, 0x26($v0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x2
    j .L800CCE84
     sh $v1, 0x0($a0)
.L800CCE34:
    ori $v0, $zero, 0x3
    sb $v0, 0x1($v1)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lbu $v0, 0x1($v0)
    sh $zero, 0x26($v1)
    sh $v0, 0x2($v1)
.L800CCE80:
    ori $v0, $zero, 0x1
.L800CCE84:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CCE94 PlayMovieOpcode
# WHAT IT DOES: Opcode F9, movie: plays the movie that is ready.
# HOW: The pointing hand is hidden. Asks the main loop for the movie and waits for its end, or until another
#      script has put request 20 in its place. When movies are off the count that stands for the picture begins at
#      0 and the script goes on.
# Entry: nothing. Exit: goes on when the movie is over, else the turn is over.
.section .text.PlayMovieOpcode, "ax", @progbits
.globl PlayMovieOpcode
PlayMovieOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CCEBC
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0BF0)
    addiu $a0, $a0, %lo(D_800A0BF0)
    jal ScriptTraceOpcode
     addu $a1, $zero, $zero
.L800CCEBC:
    lui $v1, %hi(moviesLocked)
    lbu $v1, %lo(moviesLocked)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(pointerHidden)
    sb $v0, %lo(pointerHidden)($at)
    beq $v1, $zero, .L800CCEF8
     ori $v0, $zero, 0x4
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    lui $at, %hi(unplayed_movie_frame)
    sh $zero, %lo(unplayed_movie_frame)($at)
    j .L800CCFA8
     sll $v1, $v1, 1
.L800CCEF8:
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    nop
    lbu $v1, 0x1($a0)
    nop
    beq $v1, $v0, .L800CCF40
     slti $v0, $v1, 0x5
    beq $v0, $zero, .L800CCF2C
     nop
    beq $v1, $zero, .L800CCFC0
     ori $v0, $zero, 0x4
    j .L800CCFD8
     ori $v0, $zero, 0x1
.L800CCF2C:
    ori $v0, $zero, 0x14
    beq $v1, $v0, .L800CCF94
     ori $v0, $zero, 0x1
    j .L800CCFD8
     nop
.L800CCF40:
    lh $v1, 0x26($a0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800CCFD4
     ori $v0, $zero, 0x2
    bne $v1, $v0, .L800CCFD8
     ori $v0, $zero, 0x1
    sb $zero, 0x1($a0)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    sh $zero, 0x26($v0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x1
    j .L800CCFD8
     sh $v1, 0x0($a0)
.L800CCF94:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
.L800CCFA8:
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x1
    j .L800CCFD8
     sh $a0, 0x0($v1)
.L800CCFC0:
    sb $v0, 0x1($a0)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sh $zero, 0x26($v0)
.L800CCFD4:
    ori $v0, $zero, 0x1
.L800CCFD8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800CCFE8 GetMovieFrameOpcode
# WHAT IT DOES: Opcode FA, mvief: gives a variable the number of the movie's picture.
# HOW: When movies are off a count takes its place and grows by one each time, so scripts that wait for a picture go on.
# Entry: nothing. Exit: goes on.
.section .text.GetMovieFrameOpcode, "ax", @progbits
.globl GetMovieFrameOpcode
GetMovieFrameOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800CD010
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0BF8)
    addiu $a0, $a0, %lo(D_800A0BF8)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800CD010:
    lui $v0, %hi(moviesLocked)
    lbu $v0, %lo(moviesLocked)($v0)
    nop
    bne $v0, $zero, .L800CD068
     ori $a0, $zero, 0x2
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lh $a2, 0x88($v0)
    jal WriteFieldVariableWord
     ori $a1, $zero, 0x2
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x3
    j .L800CD0B4
     sh $v1, 0x0($a0)
.L800CD068:
    lui $a2, %hi(unplayed_movie_frame)
    lh $a2, %lo(unplayed_movie_frame)($a2)
    jal WriteFieldVariableWord
     ori $a1, $zero, 0x2
    addu $v0, $zero, $zero
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    lui $v1, %hi(scriptPlace)
    addiu $v1, $v1, %lo(scriptPlace)
    sll $a1, $a1, 1
    addu $a1, $a1, $v1
    lui $v1, %hi(unplayed_movie_frame)
    lhu $v1, %lo(unplayed_movie_frame)($v1)
    lhu $a0, 0x0($a1)
    addiu $v1, $v1, 0x1
    addiu $a0, $a0, 0x3
    lui $at, %hi(unplayed_movie_frame)
    sh $v1, %lo(unplayed_movie_frame)($at)
    sh $a0, 0x0($a1)
.L800CD0B4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
