# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine ending 800A1958 ScriptStep
# WHAT IT DOES: Runs the script for one picture.
# HOW: Calls the routine of the order. When it has not finished, the script goes back to the order. An order can ask for
#      the next one to run in the same picture.
# Entry: nothing. Exit: the place in the script, and whether the next order is called for the first time.
.section .text.ScriptStep, "ax", @progbits
.globl ScriptStep
ScriptStep:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, %hi(script_orders)
    addiu $s2, $s2, %lo(script_orders)
    sw $s1, 0x14($sp)
    ori $s1, $zero, 0x1
    sw $ra, 0x1C($sp)
    sw $s0, 0x10($sp)
.L800A1978:
    lui $s0, %hi(ending_script_next)
    lw $s0, %lo(ending_script_next)($s0)
    lui $at, %hi(order_goes_on)
    sw $zero, %lo(order_goes_on)($at)
    addiu $v0, $s0, 0x2
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lh $v0, 0x0($s0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lw $v0, 0x0($v0)
    nop
    jalr $v0
     nop
    bne $v0, $zero, .L800A19D4
     nop
    lui $at, %hi(ending_script_next)
    sw $s0, %lo(ending_script_next)($at)
    lui $at, %hi(order_is_new)
    sw $zero, %lo(order_is_new)($at)
    j .L800A19DC
     nop
.L800A19D4:
    lui $at, %hi(order_is_new)
    sw $s1, %lo(order_is_new)($at)
.L800A19DC:
    lui $v0, %hi(order_goes_on)
    lw $v0, %lo(order_goes_on)($v0)
    nop
    bne $v0, $zero, .L800A1978
     nop
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine ending 800A1A0C ScriptSet
# WHAT IT DOES: Sets the script.
# HOW: Only keeps the place.
# Entry: the script. Exit: nothing.
.section .text.ScriptSet, "ax", @progbits
.globl ScriptSet
ScriptSet:
    lui $at, %hi(ending_script_next)
    sw $a0, %lo(ending_script_next)($at)
    jr $ra
     nop

# @routine ending 800A1A1C ScriptEnd
# WHAT IT DOES: Script order 0: the script stays here for good.
# HOW: Never says that it has finished.
# Entry: nothing. Exit: 0.
.section .text.ScriptEnd, "ax", @progbits
.globl ScriptEnd
ScriptEnd:
    jr $ra
     addu $v0, $zero, $zero

# @routine ending 800A1A24 ScriptReadFile
# WHAT IT DOES: Script order 1: starts to read a file.
# HOW: The table gives its sector and size.
# Entry: in the script the number of the file. Exit: 1, the script goes on while the disc reads.
.section .text.ScriptReadFile, "ax", @progbits
.globl ScriptReadFile
ScriptReadFile:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(ending_script_next)
    lw $v1, %lo(ending_script_next)($v1)
    lui $a2, 0x800D
    sw $ra, 0x10($sp)
    addiu $v0, $v1, 0x2
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lh $v0, 0x0($v1)
    lui $v1, %hi(script_files)
    addiu $v1, $v1, %lo(script_files)
    sll $v0, $v0, 3
    addu $a0, $v0, $v1
    addu $v1, $v1, $v0
    lw $a0, 0x0($a0)
    lw $a1, 0x4($v1)
    jal DiscRead
     addu $a3, $zero, $zero
    ori $v0, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine ending 800A1A80 ScriptReadPackedFile
# WHAT IT DOES: Script order 2: starts to read a packed file.
# HOW: The kernel unpacks it while it reads.
# Entry: in the script the number of the file. Exit: 1, the script goes on while the disc reads.
.section .text.ScriptReadPackedFile, "ax", @progbits
.globl ScriptReadPackedFile
ScriptReadPackedFile:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(ending_script_next)
    lw $v1, %lo(ending_script_next)($v1)
    lui $a2, 0x800D
    sw $ra, 0x10($sp)
    addiu $v0, $v1, 0x2
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lh $v0, 0x0($v1)
    lui $v1, %hi(script_files)
    addiu $v1, $v1, %lo(script_files)
    sll $v0, $v0, 3
    addu $a0, $v0, $v1
    addu $v1, $v1, $v0
    lw $a0, 0x0($a0)
    lw $a1, 0x4($v1)
    jal DiscReadPacked
     addu $a3, $zero, $zero
    ori $v0, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine ending 800A1ADC ScriptWaitForFile
# WHAT IT DOES: Script order 3: waits until the file is read.
# HOW: Asks for the state of the disc.
# Entry: nothing. Exit: 1 when the disc has nothing to do.
.section .text.ScriptWaitForFile, "ax", @progbits
.globl ScriptWaitForFile
ScriptWaitForFile:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal DiscGetState
     nop
    sltiu $v0, $v0, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine ending 800A1B00 ScriptLoadPicture
# WHAT IT DOES: Script order 4: puts a picture of the file that was read into video memory.
# HOW: The picture says itself where it goes.
# Entry: in the script the entry of the file. Exit: 1, the script goes on.
.section .text.ScriptLoadPicture, "ax", @progbits
.globl ScriptLoadPicture
ScriptLoadPicture:
    lui $v1, %hi(ending_script_next)
    lw $v1, %lo(ending_script_next)($v1)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    addiu $v0, $v1, 0x2
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lh $a1, 0x0($v1)
    jal FileFindEntry
     lui $a0, 0x800D
    addu $a0, $v0, $zero
    addiu $a1, $sp, 0x10
    jal ScreenPictureLoad
     addiu $a2, $sp, 0x12
    ori $v0, $zero, 0x1
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine ending 800A1B4C ScriptUnpackPicture
# WHAT IT DOES: Script order 5: unpacks a picture of the file that was read and puts it into video memory.
# HOW: The first call starts the unpacking, each call does a part of it.
# Entry: in the script the entry of the file. Exit: 1 when the picture is there.
.section .text.ScriptUnpackPicture, "ax", @progbits
.globl ScriptUnpackPicture
ScriptUnpackPicture:
    lui $v0, %hi(ending_script_next)
    lw $v0, %lo(ending_script_next)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    addiu $v1, $v0, 0x2
    lui $at, %hi(ending_script_next)
    sw $v1, %lo(ending_script_next)($at)
    lui $v1, %hi(order_is_new)
    lw $v1, %lo(order_is_new)($v1)
    lh $a1, 0x0($v0)
    beq $v1, $zero, .L800A1B90
     nop
    jal FileFindEntry
     lui $a0, 0x800D
    addu $a0, $v0, $zero
    jal UnpackBegin
     lui $a1, 0x8018
.L800A1B90:
    jal UnpackPart
     nop
    bne $v0, $zero, .L800A1BB4
     addu $v0, $zero, $zero
    lui $a0, 0x8018
    addiu $a1, $sp, 0x10
    jal ScreenPictureLoad
     addiu $a2, $sp, 0x12
    ori $v0, $zero, 0x1
.L800A1BB4:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine ending 800A1BC4 ScriptStartMovie
# WHAT IT DOES: Script order 6: starts a movie.
# HOW: The kernel plays it and needs memory of its own.
# Entry: in the script the number of the movie. Exit: 1, the script goes on.
.section .text.ScriptStartMovie, "ax", @progbits
.globl ScriptStartMovie
ScriptStartMovie:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(ending_script_next)
    lw $v0, %lo(ending_script_next)($v0)
    lui $v1, 0x801A
    sw $ra, 0x10($sp)
    lui $at, %hi(movie_buffer)
    sw $v1, %lo(movie_buffer)($at)
    addiu $v1, $v0, 0x2
    lui $at, %hi(ending_script_next)
    sw $v1, %lo(ending_script_next)($at)
    lh $a1, 0x0($v0)
    jal MovieStart
     lui $a0, 0x801A
    ori $v0, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine ending 800A1C0C ScriptWaitForMovie
# WHAT IT DOES: Script order 7: waits until the movie ends.
# HOW: Asks for the state of the disc.
# Entry: nothing. Exit: 1 when the disc has nothing to do.
.section .text.ScriptWaitForMovie, "ax", @progbits
.globl ScriptWaitForMovie
ScriptWaitForMovie:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal DiscGetState
     nop
    sltiu $v0, $v0, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine ending 800A1C30 ScriptSetScreen
# WHAT IT DOES: Script order 8: sets up the screen anew.
# HOW: Changes over to the next picture once.
# Entry: in the script the width, the height, the distance of the view and the colour behind everything.
# Exit: 1, the script goes on; the screen is off.
.section .text.ScriptSetScreen, "ax", @progbits
.globl ScriptSetScreen
ScriptSetScreen:
    lui $v0, %hi(ending_script_next)
    lw $v0, %lo(ending_script_next)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    addiu $v1, $v0, 0x2
    lui $at, %hi(ending_script_next)
    sw $v1, %lo(ending_script_next)($at)
    lh $a0, 0x0($v0)
    addiu $v1, $v0, 0x4
    lui $at, %hi(ending_script_next)
    sw $v1, %lo(ending_script_next)($at)
    lh $a1, 0x2($v0)
    addiu $v1, $v0, 0x6
    lui $at, %hi(ending_script_next)
    sw $v1, %lo(ending_script_next)($at)
    lh $a2, 0x4($v0)
    addiu $v1, $v0, 0x8
    lui $at, %hi(ending_script_next)
    sw $v1, %lo(ending_script_next)($at)
    lbu $a3, 0x6($v0)
    addiu $v1, $v0, 0xA
    lui $at, %hi(ending_script_next)
    sw $v1, %lo(ending_script_next)($at)
    lbu $t0, 0x8($v0)
    addiu $v1, $v0, 0xC
    lui $at, %hi(ending_script_next)
    sw $v1, %lo(ending_script_next)($at)
    sw $t0, 0x10($sp)
    lbu $v0, 0xA($v0)
    jal ScreenSet
     sw $v0, 0x14($sp)
    jal ScreenShowNext
     addu $a0, $zero, $zero
    ori $v0, $zero, 0x1
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine ending 800A1CC8 ScriptSwitchScreen
# WHAT IT DOES: Script order 9: switches the screen on or off.
# HOW: Hands the value to the library.
# Entry: in the script 1 for on. Exit: 1, the script goes on.
.section .text.ScriptSwitchScreen, "ax", @progbits
.globl ScriptSwitchScreen
ScriptSwitchScreen:
    lui $v1, %hi(ending_script_next)
    lw $v1, %lo(ending_script_next)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addiu $v0, $v1, 0x2
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lh $a0, 0x0($v1)
    jal SetDispMask
     nop
    ori $v0, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine ending 800A1D04 ScriptWait
# WHAT IT DOES: Script order 10: waits a number of pictures.
# HOW: The first call takes the number, each call counts down.
# Entry: in the script the number. Exit: 1 when the time is over.
.section .text.ScriptWait, "ax", @progbits
.globl ScriptWait
ScriptWait:
    lui $v0, %hi(order_is_new)
    lw $v0, %lo(order_is_new)($v0)
    nop
    beq $v0, $zero, .L800A1D48
     nop
    lui $v0, %hi(ending_script_next)
    lw $v0, %lo(ending_script_next)($v0)
    nop
    addiu $v1, $v0, 0x2
    lui $at, %hi(ending_script_next)
    sw $v1, %lo(ending_script_next)($at)
    lh $v0, 0x0($v0)
    nop
    lui $at, %hi(script_wait)
    sw $v0, %lo(script_wait)($at)
    j .L800A1D60
     nop
.L800A1D48:
    lui $v0, %hi(ending_script_next)
    lw $v0, %lo(ending_script_next)($v0)
    nop
    addiu $v0, $v0, 0x2
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
.L800A1D60:
    lui $v0, %hi(script_wait)
    lw $v0, %lo(script_wait)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(script_wait)
    sw $v0, %lo(script_wait)($at)
    jr $ra
     sltiu $v0, $v0, 0x1

# @routine ending 800A1D80 ScriptStopFigures
# WHAT IT DOES: Script order 12: ends the task of the figures.
# HOW: Looks for it by its kind and takes it out of the list.
# Entry: nothing. Exit: 1, the script goes on.
.section .text.ScriptStopFigures, "ax", @progbits
.globl ScriptStopFigures
ScriptStopFigures:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal TaskFind
     ori $a0, $zero, 0x4
    jal TaskRemove
     addu $a0, $v0, $zero
    ori $v0, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine ending 800A1DAC ScriptGoBack
# WHAT IT DOES: Script order 14: goes back in the script.
# HOW: Counts from the order itself, which is one more than from its value.
# Entry: in the script how many numbers. Exit: 1, the script goes on there.
.section .text.ScriptGoBack, "ax", @progbits
.globl ScriptGoBack
ScriptGoBack:
    lui $v1, %hi(ending_script_next)
    lw $v1, %lo(ending_script_next)($v1)
    nop
    lh $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    lui $at, %hi(ending_script_next)
    sw $v1, %lo(ending_script_next)($at)
    jr $ra
     ori $v0, $zero, 0x1

# @routine ending 800A1DDC ScriptSetPictureTime
# WHAT IT DOES: Script order 16: sets how long each picture is shown.
# HOW: The value goes to the library's wait: 2 is 30 pictures a second.
# Entry: in the script the number of screen times. Exit: 1, the script goes on.
.section .text.ScriptSetPictureTime, "ax", @progbits
.globl ScriptSetPictureTime
ScriptSetPictureTime:
    lui $v0, %hi(ending_script_next)
    lw $v0, %lo(ending_script_next)($v0)
    nop
    addiu $v1, $v0, 0x2
    lui $at, %hi(ending_script_next)
    sw $v1, %lo(ending_script_next)($at)
    lh $v0, 0x0($v0)
    nop
    lui $at, %hi(picture_time)
    sw $v0, %lo(picture_time)($at)
    jr $ra
     ori $v0, $zero, 0x1

# @routine ending 800A1E0C ScriptStop
# WHAT IT DOES: Script order 19: ends the script, which begins again then.
# HOW: Clears a word that the main loop reads.
# Entry: nothing. Exit: 1.
.section .text.ScriptStop, "ax", @progbits
.globl ScriptStop
ScriptStop:
    lui $at, %hi(script_runs)
    sw $zero, %lo(script_runs)($at)
    jr $ra
     ori $v0, $zero, 0x1

# @routine ending 800A1E1C ScriptRemoveFigure
# WHAT IT DOES: Script order 22: takes a figure away.
# HOW: Clears its flags.
# Entry: in the script the figure. Exit: 1, the script goes on.
.section .text.ScriptRemoveFigure, "ax", @progbits
.globl ScriptRemoveFigure
ScriptRemoveFigure:
    lui $v1, %hi(ending_script_next)
    lw $v1, %lo(ending_script_next)($v1)
    nop
    addiu $v0, $v1, 0x2
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lh $v1, 0x0($v1)
    nop
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(figures)
    addiu $at, $at, %lo(figures)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    jr $ra
     ori $v0, $zero, 0x1

# @routine ending 800A1E60 ScriptPlayMusic
# WHAT IT DOES: Script order 24: plays a piece of music from the file that was read.
# HOW: Hands its address to the sound driver.
# Entry: in the script the entry of the file. Exit: 1, the script goes on.
.section .text.ScriptPlayMusic, "ax", @progbits
.globl ScriptPlayMusic
ScriptPlayMusic:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(ending_script_next)
    lw $v0, %lo(ending_script_next)($v0)
    ori $v1, $zero, 0x10
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_command)
    sh $v1, %lo(sound_command)($at)
    addiu $v1, $v0, 0x2
    lui $at, %hi(ending_script_next)
    sw $v1, %lo(ending_script_next)($at)
    lh $a1, 0x0($v0)
    jal FileFindEntry
     lui $a0, 0x800D
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine ending 800A1EB8 ScriptSoundCommand
# WHAT IT DOES: Script order 26: gives the sound driver a command.
# HOW: The three numbers go to it as they are.
# Entry: in the script the command and its two values. Exit: 1, the script goes on.
.section .text.ScriptSoundCommand, "ax", @progbits
.globl ScriptSoundCommand
ScriptSoundCommand:
    lui $v1, %hi(ending_script_next)
    lw $v1, %lo(ending_script_next)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addiu $v0, $v1, 0x2
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lhu $a0, 0x0($v1)
    addiu $v0, $v1, 0x4
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lui $at, %hi(sound_command)
    sh $a0, %lo(sound_command)($at)
    lh $a0, 0x2($v1)
    addiu $v0, $v1, 0x6
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lui $at, %hi(sound_first_value)
    sw $a0, %lo(sound_first_value)($at)
    lh $v0, 0x4($v1)
    nop
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine ending 800A1F30 ScriptWaitForMovieStart
# WHAT IT DOES: Script order 25: waits until a movie has begun to play.
# HOW: Asks for the state of the disc: 8 once the first picture of the movie has been read.
# Entry: nothing. Exit: 1 when it is so.
.section .text.ScriptWaitForMovieStart, "ax", @progbits
.globl ScriptWaitForMovieStart
ScriptWaitForMovieStart:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal DiscGetState
     nop
    xori $v0, $v0, 0x8
    sltiu $v0, $v0, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine ending 800A1F58 ScriptWaitForMoviePicture
# WHAT IT DOES: Script order 27: waits for a picture of the movie.
# HOW: The kernel counts the pictures it has shown.
# Entry: in the script the number of the picture. Exit: 1 when the movie has come that far.
.section .text.ScriptWaitForMoviePicture, "ax", @progbits
.globl ScriptWaitForMoviePicture
ScriptWaitForMoviePicture:
    lui $v1, %hi(ending_script_next)
    lw $v1, %lo(ending_script_next)($v1)
    nop
    addiu $v0, $v1, 0x2
    lui $at, %hi(ending_script_next)
    sw $v0, %lo(ending_script_next)($at)
    lui $v0, %hi(movie_frame_head)
    lw $v0, %lo(movie_frame_head)($v0)
    lh $v1, 0x0($v1)
    lw $v0, 0x8($v0)
    nop
    sltu $v0, $v0, $v1
    jr $ra
     xori $v0, $v0, 0x1
