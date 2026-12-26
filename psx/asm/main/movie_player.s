# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80034F5C MovieTableRead
# WHAT IT DOES: Reads the table of the movies of the disc.
# HOW: Tries until the disc has the file and it is read without an error.
# Entry: nothing. Exit: the table in movie_table.
.section .text.MovieTableRead, "ax", @progbits
.globl MovieTableRead
MovieTableRead:
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
.L80034F64:
    lui $a1, %hi(D_8001049C)
    addiu $a1, $a1, %lo(D_8001049C)
    jal CdSearchFile
     addiu $a0, $sp, 0x10
    beq $v0, $zero, .L80034F64
     ori $a0, $zero, 0x2
    addiu $a1, $sp, 0x10
    jal CdControlB
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x1
    lui $a1, %hi(movie_table)
    addiu $a1, $a1, %lo(movie_table)
    jal CdRead
     ori $a2, $zero, 0x80
    ori $a0, $zero, 0x1
.L80034FA0:
    jal CdReadSync
     addu $a1, $zero, $zero
    bgtz $v0, .L80034FA0
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L80034F64
     nop
    lw $ra, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine main 80034FC8 MovieStart
# WHAT IT DOES: Starts a movie.
# HOW: Sets the disc's own sound to its full volume, but less for two movies of the first disc: 38 is
#      silent and 49 is soft. A movie from the disc gets a ring of sectors, and the head moves to its
#      start. A short one is read as a whole.
# Entry: the memory the movie may use, its number in the table. Exit: the first address behind what it
#      uses; 0 when the reader is busy or there is no such movie.
.section .text.MovieStart, "ax", @progbits
.globl MovieStart
MovieStart:
    lui $v0, %hi(disc_reader)
    lw $v0, %lo(disc_reader)($v0)
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    sw $ra, 0x24($sp)
    beq $v0, $zero, .L80034FF8
     sw $s0, 0x18($sp)
.L80034FF0:
    j .L80035414
     addu $v0, $zero, $zero
.L80034FF8:
    lui $v1, %hi(D_80071A64)
    lw $v1, %lo(D_80071A64)($v1)
    ori $v0, $zero, 0x1E
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x7FFF
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L80035058
     ori $v0, $zero, 0xC9
    ori $v0, $zero, 0x26
    bne $s2, $v0, .L80035040
     ori $v0, $zero, 0x31
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    j .L80035058
     ori $v0, $zero, 0xC9
.L80035040:
    bne $s2, $v0, .L80035058
     ori $v0, $zero, 0xC9
    ori $v0, $zero, 0x1800
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    ori $v0, $zero, 0xC9
.L80035058:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal RunSoundCommand
     nop
    jal DecDCTReset
     ori $a0, $zero, 0x1
    sll $v0, $s2, 2
    addu $v0, $v0, $s2
    sll $s0, $v0, 2
    lui $v1, %hi(movie_first_head)
    addiu $v1, $v1, %lo(movie_first_head)
    lui $at, %hi(D_80095DA8)
    sw $zero, %lo(D_80095DA8)($at)
    lui $at, %hi(D_80095DB0)
    sw $zero, %lo(D_80095DB0)($at)
    lui $at, %hi(D_80095DAC)
    sw $zero, %lo(D_80095DAC)($at)
    lui $at, %hi(D_8009A206)
    addiu $at, $at, %lo(D_8009A206)
    addu $at, $at, $s0
    lhu $a0, 0x0($at)
    ori $v0, $zero, 0x140
    sh $zero, 0x0($v1)
    lui $at, %hi(D_80075E00)
    sh $v0, %lo(D_80075E00)($at)
    ori $v0, $zero, 0xE0
    lui $at, %hi(D_80075E02)
    sh $v0, %lo(D_80075E02)($at)
    lui $at, %hi(movie_frame_head)
    sw $v1, %lo(movie_frame_head)($at)
    lui $at, %hi(D_80095DC4)
    sh $a0, %lo(D_80095DC4)($at)
    lui $v1, %hi(D_80095DC4)
    lhu $v1, %lo(D_80095DC4)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(movie_strips_done)
    sw $zero, %lo(movie_strips_done)($at)
    lui $at, %hi(D_80075DF2)
    sh $zero, %lo(D_80075DF2)($at)
    lui $at, %hi(D_80075DF4)
    sh $zero, %lo(D_80075DF4)($at)
    lui $at, %hi(D_80075DF6)
    sh $zero, %lo(D_80075DF6)($at)
    lui $at, %hi(D_80075DFC)
    sw $zero, %lo(D_80075DFC)($at)
    lui $at, %hi(D_80075E04)
    sw $zero, %lo(D_80075E04)($at)
    lui $at, %hi(D_80075E08)
    sw $zero, %lo(D_80075E08)($at)
    lui $at, %hi(D_80075DF8)
    sw $zero, %lo(D_80075DF8)($at)
    lui $at, %hi(movie_file_frame)
    sw $v0, %lo(movie_file_frame)($at)
    lui $at, %hi(movie_last_frame)
    sw $zero, %lo(movie_last_frame)($at)
    beq $v1, $v0, .L80034FF0
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L80035154
     nop
    beq $v1, $zero, .L80035168
     lui $v1, 0x1
    j .L80035414
     addu $v0, $s1, $zero
.L80035154:
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L80035414
     addu $v0, $s1, $zero
    j .L800352A8
     sll $s0, $s2, 2
.L80035168:
    lui $at, %hi(D_8009A1FC)
    addiu $at, $at, %lo(D_8009A1FC)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(movie_player)
    sw $v0, %lo(movie_player)($at)
    lui $at, %hi(D_8009A1FE)
    addiu $at, $at, %lo(D_8009A1FE)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    ori $v1, $v1, 0x9B00
    lui $at, %hi(D_80095D8C)
    sw $v0, %lo(D_80095D8C)($at)
    lui $at, %hi(D_8009A204)
    addiu $at, $at, %lo(D_8009A204)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    ori $a1, $zero, 0x24
    lui $at, %hi(D_80095D9C)
    sw $s1, %lo(D_80095D9C)($at)
    addu $s1, $s1, $v1
    lui $at, %hi(D_80095DA0)
    sw $s1, %lo(D_80095DA0)($at)
    addu $s1, $s1, $v1
    lui $at, %hi(D_80095DA4)
    sw $s1, %lo(D_80095DA4)($at)
    addiu $s1, $s1, 0x2D00
    ori $v0, $zero, 0x140
    lui $at, %hi(D_80095D90)
    sw $v0, %lo(D_80095D90)($at)
    ori $v0, $zero, 0xE0
    lui $at, %hi(D_80095D94)
    sw $v0, %lo(D_80095D94)($at)
    lui $at, %hi(D_80095D98)
    sw $a2, %lo(D_80095D98)($at)
    jal StSetRing
     addu $a0, $s1, $zero
    lui $v0, 0x1
    ori $v0, $v0, 0x2000
    addu $s1, $s1, $v0
    lui $a0, %hi(MovieStripDone)
    addiu $a0, $a0, %lo(MovieStripDone)
    lui $v0, %hi(movie_kept_head)
    addiu $v0, $v0, %lo(movie_kept_head)
    lui $at, %hi(movie_kept_head_pointer)
    sw $v0, %lo(movie_kept_head_pointer)($at)
    jal DecDCToutCallback
     nop
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    addiu $a2, $zero, -0x1
    addu $a3, $zero, $zero
    jal StSetStream
     sw $zero, 0x10($sp)
    lui $at, %hi(movie_table)
    addiu $at, $at, %lo(movie_table)
    addu $at, $at, $s0
    lw $a0, 0x0($at)
    lui $a1, %hi(MovieArrived)
    addiu $a1, $a1, %lo(MovieArrived)
    jal DiscSeek
     nop
    addu $a1, $zero, $zero
    lui $at, %hi(D_8009A200)
    addiu $at, $at, %lo(D_8009A200)
    addu $at, $at, $s0
    lhu $a0, 0x0($at)
    lui $at, %hi(D_8009A202)
    addiu $at, $at, %lo(D_8009A202)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    jal DiscSetVolume
     addu $a3, $zero, $zero
    lui $at, %hi(movie_from_memory)
    sw $zero, %lo(movie_from_memory)($at)
    lui $at, %hi(movie_from_memory_too)
    sw $zero, %lo(movie_from_memory_too)($at)
    j .L80035414
     addu $v0, $s1, $zero
.L800352A8:
    addu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $at, %hi(D_8009A1FC)
    addiu $at, $at, %lo(D_8009A1FC)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(movie_player)
    sw $v0, %lo(movie_player)($at)
    lui $at, %hi(D_8009A1FE)
    addiu $at, $at, %lo(D_8009A1FE)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80095D8C)
    sw $v0, %lo(D_80095D8C)($at)
    lui $at, %hi(D_8009A204)
    addiu $at, $at, %lo(D_8009A204)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80095D98)
    sw $v0, %lo(D_80095D98)($at)
    lui $at, %hi(D_8009A200)
    addiu $at, $at, %lo(D_8009A200)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80095D90)
    sw $v0, %lo(D_80095D90)($at)
    lui $at, %hi(D_8009A202)
    addiu $at, $at, %lo(D_8009A202)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80095D94)
    sw $v0, %lo(D_80095D94)($at)
    lui $at, %hi(D_8009A1F8)
    addiu $at, $at, %lo(D_8009A1F8)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    lui $a0, %hi(MovieStripDoneMemory)
    addiu $a0, $a0, %lo(MovieStripDoneMemory)
    lui $at, %hi(movie_file)
    sw $s1, %lo(movie_file)($at)
    addiu $v0, $v0, 0x3
    srl $v0, $v0, 2
    sll $v0, $v0, 2
    addu $s1, $s1, $v0
    ori $v0, $zero, 0xC800
    lui $at, %hi(D_80095D9C)
    sw $s1, %lo(D_80095D9C)($at)
    addu $s1, $s1, $v0
    lui $at, %hi(D_80095DA0)
    sw $s1, %lo(D_80095DA0)($at)
    addu $s1, $s1, $v0
    lui $at, %hi(D_80095DA4)
    sw $s1, %lo(D_80095DA4)($at)
    jal DecDCToutCallback
     addiu $s1, $s1, 0x1C00
    ori $a0, $zero, 0xFF
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xFF
    jal DiscSetVolume
     addu $a3, $zero, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addiu $a2, $zero, -0x1
    addu $a3, $zero, $zero
    jal StSetStream
     sw $zero, 0x10($sp)
    lui $at, %hi(movie_table)
    addiu $at, $at, %lo(movie_table)
    addu $at, $at, $s0
    lw $a0, 0x0($at)
    lui $at, %hi(D_8009A1F8)
    addiu $at, $at, %lo(D_8009A1F8)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    lui $a2, %hi(movie_file)
    lw $a2, %lo(movie_file)($a2)
    lui $a3, %hi(MovieArrived)
    addiu $a3, $a3, %lo(MovieArrived)
    jal DiscRead
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(movie_from_memory)
    sw $v0, %lo(movie_from_memory)($at)
    lui $at, %hi(movie_from_memory_too)
    sw $v0, %lo(movie_from_memory_too)($at)
    addu $v0, $s1, $zero
.L80035414:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 80035430 MovieStepWait
# WHAT IT DOES: A step of the reader: waits until enough of a movie is there to show it.
# HOW: A movie from the disc needs eight sectors in the ring; one in memory is ready at once.
# Entry: nothing. Exit: the state; the screen shows 16 bits a point.
.section .text.MovieStepWait, "ax", @progbits
.globl MovieStepWait
MovieStepWait:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    lui $s0, %hi(disc_reader)
    addiu $s0, $s0, %lo(disc_reader)
    sw $ra, 0x1C($sp)
    lw $v1, 0x0($s0)
    ori $v0, $zero, 0x9
    bne $v1, $v0, .L800354B8
     nop
    lui $v0, %hi(D_80095DC4)
    lhu $v0, %lo(D_80095DC4)($v0)
    nop
    bne $v0, $zero, .L80035484
     addiu $a0, $sp, 0x10
    jal StRingStatus
     addiu $a1, $sp, 0x12
    lh $v0, 0x12($sp)
    nop
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L800354B8
     nop
.L80035484:
    lui $v1, %hi(shown_display)
    lw $v1, %lo(shown_display)($v1)
    ori $v0, $zero, 0xA
    sw $v0, 0x0($s0)
    sb $zero, 0x11($v1)
    lui $at, %hi(movie_colours_change)
    sw $zero, %lo(movie_colours_change)($at)
    lui $at, %hi(movie_colours_next)
    sw $zero, %lo(movie_colours_next)($at)
    lui $at, %hi(movie_colours_now)
    sw $zero, %lo(movie_colours_now)($at)
    lui $at, %hi(D_80095DB0)
    sw $zero, %lo(D_80095DB0)($at)
.L800354B8:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 800354CC MoviePlay
# WHAT IT DOES: Lets a movie that is ready begin to play.
# HOW: Unpacks the first picture. A change of the kind of colours is taken over one picture later, when the
#      picture is on the screen.
# Entry: nothing. Exit: the state of the reader; 0 when no picture came.
.section .text.MoviePlay, "ax", @progbits
.globl MoviePlay
MoviePlay:
    addiu $sp, $sp, -0x20
    lui $v1, %hi(disc_reader)
    lw $v1, %lo(disc_reader)($v1)
    ori $v0, $zero, 0xA
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v1, $v0, .L80035638
     sw $s0, 0x10($sp)
    lui $s0, %hi(D_80095DC4)
    addiu $s0, $s0, %lo(D_80095DC4)
    lhu $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L800355F4
     nop
    lui $s0, 0x80
.L80035508:
    jal MovieNextFrame
     nop
    addu $s1, $v0, $zero
    bne $s1, $zero, .L8003552C
     addiu $s0, $s0, -0x1
    bne $s0, $zero, .L80035508
     addu $v0, $zero, $zero
    j .L80035640
     nop
.L8003552C:
    addu $s0, $zero, $zero
    lui $v1, %hi(movie_kept_head)
    addiu $v1, $v1, %lo(movie_kept_head)
.L80035538:
    lw $v0, 0x0($s1)
    addiu $s1, $s1, 0x4
    addiu $s0, $s0, 0x1
    sw $v0, 0x0($v1)
    sltiu $v0, $s0, 0xA
    bne $v0, $zero, .L80035538
     addiu $v1, $v1, 0x4
    lui $v0, %hi(movie_colours_change)
    lw $v0, %lo(movie_colours_change)($v0)
    nop
    beq $v0, $zero, .L80035588
     nop
    lui $v0, %hi(movie_colours_next)
    lw $v0, %lo(movie_colours_next)($v0)
    lui $at, %hi(movie_colours_change)
    sw $zero, %lo(movie_colours_change)($at)
    lui $at, %hi(D_80095DB0)
    sw $v0, %lo(D_80095DB0)($at)
    j .L800355BC
     nop
.L80035588:
    lui $v1, %hi(movie_kept_colours)
    lhu $v1, %lo(movie_kept_colours)($v1)
    lui $v0, %hi(movie_colours_now)
    lw $v0, %lo(movie_colours_now)($v0)
    nop
    beq $v0, $v1, .L800355BC
     ori $v0, $zero, 0x1
    lui $at, %hi(movie_colours_now)
    sw $v1, %lo(movie_colours_now)($at)
    lui $at, %hi(movie_colours_next)
    sw $v1, %lo(movie_colours_next)($at)
    lui $at, %hi(movie_colours_change)
    sw $v0, %lo(movie_colours_change)($at)
.L800355BC:
    lui $v0, %hi(D_80095DA8)
    lw $v0, %lo(D_80095DA8)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(D_80095D9C)
    addiu $at, $at, %lo(D_80095D9C)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal DecDCTvlc
     addu $a0, $s1, $zero
    jal StFreeRing
     addu $a0, $s1, $zero
    j .L80035628
     ori $v0, $zero, 0x8
.L800355F4:
    lui $a0, %hi(movie_file)
    lw $a0, %lo(movie_file)($a0)
    jal FileFindEntry
     addu $a1, $zero, $zero
    lui $v1, %hi(D_80095DA8)
    lw $v1, %lo(D_80095DA8)($v1)
    nop
    sll $v1, $v1, 2
    addu $v1, $s0, $v1
    lw $a1, -0x28($v1)
    jal DecDCTvlc
     addu $a0, $v0, $zero
    ori $v0, $zero, 0x8
.L80035628:
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    lui $at, %hi(movie_sound_fades)
    sw $zero, %lo(movie_sound_fades)($at)
.L80035638:
    lui $v0, %hi(disc_reader)
    lw $v0, %lo(disc_reader)($v0)
.L80035640:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80035658 MovieStop
# WHAT IT DOES: Stops a movie.
# HOW: Has the drive pause and takes the calls of the libraries off. If the screen shows 24 bits a point,
#      the picture is made black, so that nothing wrong is seen when the screen changes back.
# Entry: nothing. Exit: the reader is free. Without a movie nothing happens.
.section .text.MovieStop, "ax", @progbits
.globl MovieStop
MovieStop:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    lui $s0, %hi(disc_reader)
    addiu $s0, $s0, %lo(disc_reader)
    sw $ra, 0x1C($sp)
    lw $v1, 0x0($s0)
    nop
    sltiu $v0, $v1, 0xB
    beq $v0, $zero, .L80035730
     sltiu $v0, $v1, 0x8
    bne $v0, $zero, .L80035730
     ori $a0, $zero, 0x9
    addu $a1, $zero, $zero
    jal CdControl
     addu $a2, $zero, $zero
    lui $v0, %hi(D_80095DC4)
    lhu $v0, %lo(D_80095DC4)($v0)
    nop
    bne $v0, $zero, .L800356B0
     nop
    jal StUnSetRing
     nop
.L800356B0:
    jal DecDCToutCallback
     addu $a0, $zero, $zero
    lui $v0, %hi(shown_display)
    lw $v0, %lo(shown_display)($v0)
    sw $zero, 0x0($s0)
    lui $at, %hi(movie_from_memory)
    sw $zero, %lo(movie_from_memory)($at)
    lui $at, %hi(movie_from_memory_too)
    sw $zero, %lo(movie_from_memory_too)($at)
    lbu $v0, 0x11($v0)
    nop
    beq $v0, $zero, .L80035730
     addiu $a0, $sp, 0x10
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $v0, %hi(shown_scene_area)
    lw $v0, %lo(shown_scene_area)($v0)
    addu $a3, $zero, $zero
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    lh $v1, 0x4($v0)
    ori $v0, $zero, 0x1E0
    sh $v0, 0x16($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    jal ClearImage
     sh $v0, 0x14($sp)
    jal DrawSync
     addu $a0, $zero, $zero
.L80035730:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80035744 MovieStepPlay
# WHAT IT DOES: A step of the reader: shows one picture of a movie.
# HOW: The picture that was unpacked last goes to the picture chip, which hands it back strip by strip, and
#      the next one is unpacked meanwhile. If no sector comes the head goes back to the last good place.
#      Fifteen pictures before the end the sound fades out. A movie in memory starts over or ends.
# Entry: nothing. Exit: the picture in the video memory; the state.
.section .text.MovieStepPlay, "ax", @progbits
.globl MovieStepPlay
MovieStepPlay:
    lui $v1, %hi(shown_display)
    lw $v1, %lo(shown_display)($v1)
    lui $v0, %hi(movie_colours_next)
    lbu $v0, %lo(movie_colours_next)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s0, 0x20($sp)
    sb $v0, 0x11($v1)
    lui $a0, %hi(shown_scene_area)
    lw $a0, %lo(shown_scene_area)($a0)
    nop
    lhu $a1, 0x0($a0)
    lui $a3, %hi(D_80095DBC)
    addiu $a3, $a3, %lo(D_80095DBC)
    sh $a1, 0x0($a3)
    lhu $a2, 0x2($a0)
    lui $v0, %hi(D_80095D90)
    lhu $v0, %lo(D_80095D90)($v0)
    lui $at, %hi(D_80095DBE)
    sh $a2, %lo(D_80095DBE)($at)
    lhu $v1, 0x0($a0)
    nop
    addu $t0, $v1, $v0
    lui $at, %hi(D_80095DC0)
    sh $t0, %lo(D_80095DC0)($at)
    lhu $v0, -0x34($a3)
    lhu $v1, 0x2($a0)
    addu $a1, $a1, $v0
    lui $v0, %hi(D_80095D8C)
    lhu $v0, %lo(D_80095D8C)($v0)
    lui $a0, %hi(D_80095D94)
    lhu $a0, %lo(D_80095D94)($a0)
    addu $a2, $a2, $v0
    lui $v0, %hi(D_80095DB0)
    lw $v0, %lo(D_80095DB0)($v0)
    addu $v1, $v1, $a0
    lui $at, %hi(D_80095DB4)
    sh $a1, %lo(D_80095DB4)($at)
    lui $at, %hi(D_80095DBA)
    sh $a0, %lo(D_80095DBA)($at)
    lui $at, %hi(D_80095DC2)
    sh $v1, %lo(D_80095DC2)($at)
    lui $at, %hi(D_80095DB6)
    sh $a2, %lo(D_80095DB6)($at)
    bne $v0, $zero, .L80035808
     ori $v0, $zero, 0x18
    ori $v0, $zero, 0x10
    j .L80035834
     sh $v0, -0x4($a3)
.L80035808:
    sll $v1, $t0, 16
    sra $v1, $v1, 16
    lui $at, %hi(D_80095DB8)
    sh $v0, %lo(D_80095DB8)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lui $at, %hi(D_80095DC0)
    sh $v0, %lo(D_80095DC0)($at)
.L80035834:
    lui $s0, %hi(D_80095DC4)
    addiu $s0, $s0, %lo(D_80095DC4)
    lhu $v1, 0x0($s0)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L80035A64
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L80035864
     nop
    beq $v1, $zero, .L80035878
     nop
    j .L80035CDC
     nop
.L80035864:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L80035B3C
     addiu $s0, $s0, -0x28
    j .L80035CDC
     nop
.L80035878:
    lui $v0, %hi(D_80095DA8)
    lw $v0, %lo(D_80095DA8)($v0)
    lui $a1, %hi(D_80095DB0)
    lw $a1, %lo(D_80095DB0)($a1)
    sll $v0, $v0, 2
    addu $v0, $s0, $v0
    lw $a0, -0x28($v0)
    jal DecDCTin
     nop
    lui $v1, %hi(D_80095DB8)
    lh $v1, %lo(D_80095DB8)($v1)
    lui $v0, %hi(D_80095DBA)
    lh $v0, %lo(D_80095DBA)($v0)
    nop
    mult $v1, $v0
    lui $a0, %hi(D_80095DA4)
    lw $a0, %lo(D_80095DA4)($a0)
    mflo $a1
    srl $v0, $a1, 31
    addu $a1, $a1, $v0
    jal DecDCTout
     sra $a1, $a1, 1
.L800358D0:
    jal MovieUnpackNext
     nop
    bne $v0, $zero, .L80035908
     nop
    jal StGetBackloc
     addiu $a0, $sp, 0x10
    ori $a0, $zero, 0x1
    addu $a1, $v0, $zero
    jal StSetMask
     addiu $a2, $zero, -0x1
    jal MovieReadOn
     addiu $a0, $sp, 0x10
    j .L800358D0
     nop
.L80035908:
    jal MovieWaitStrips
     nop
    lui $v1, %hi(D_80095DAC)
    lw $v1, %lo(D_80095DAC)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800359F4
     nop
    lui $v1, %hi(disc_reader)
    lw $v1, %lo(disc_reader)($v1)
    nop
    sltiu $v0, $v1, 0xB
    beq $v0, $zero, .L800359F4
     addiu $s0, $sp, 0x18
    sltiu $v0, $v1, 0x8
    bne $v0, $zero, .L800359F4
     addu $a1, $zero, $zero
    ori $a0, $zero, 0x9
    jal CdControl
     addu $a2, $zero, $zero
    lui $v0, %hi(D_80095DC4)
    lhu $v0, %lo(D_80095DC4)($v0)
    nop
    bne $v0, $zero, .L80035970
     nop
    jal StUnSetRing
     nop
.L80035970:
    jal DecDCToutCallback
     addu $a0, $zero, $zero
    lui $v0, %hi(shown_display)
    lw $v0, %lo(shown_display)($v0)
    lui $at, %hi(disc_reader)
    sw $zero, %lo(disc_reader)($at)
    lui $at, %hi(movie_from_memory)
    sw $zero, %lo(movie_from_memory)($at)
    lui $at, %hi(movie_from_memory_too)
    sw $zero, %lo(movie_from_memory_too)($at)
    lbu $v0, 0x11($v0)
    nop
    beq $v0, $zero, .L800359F4
     addu $a1, $zero, $zero
    addu $a0, $s0, $zero
    addu $a2, $zero, $zero
    lui $v0, %hi(shown_scene_area)
    lw $v0, %lo(shown_scene_area)($v0)
    addu $a3, $zero, $zero
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    lh $v1, 0x4($v0)
    ori $v0, $zero, 0x1E0
    sh $v0, 0x1E($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    jal ClearImage
     sh $v0, 0x1C($sp)
    jal DrawSync
     addu $a0, $zero, $zero
.L800359F4:
    lui $v0, %hi(movie_sound_fades)
    lw $v0, %lo(movie_sound_fades)($v0)
    nop
    bne $v0, $zero, .L80035CDC
     nop
    lui $v0, %hi(movie_frame_head)
    lw $v0, %lo(movie_frame_head)($v0)
    lui $v1, %hi(D_80095D98)
    lw $v1, %lo(D_80095D98)($v1)
    lw $v0, 0x8($v0)
    addiu $v1, $v1, -0xF
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L80035CDC
     ori $v0, $zero, 0xC9
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x1E
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(movie_sound_fades)
    sw $v0, %lo(movie_sound_fades)($at)
    j .L80035CDC
     nop
.L80035A64:
    lui $v0, %hi(D_80095DA8)
    lw $v0, %lo(D_80095DA8)($v0)
    addiu $s0, $s0, -0x28
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $a0, 0x0($v0)
    jal DecDCTin
     ori $a1, $zero, 0x2
    lui $v1, %hi(D_80095DB8)
    lh $v1, %lo(D_80095DB8)($v1)
    lui $v0, %hi(D_80095DBA)
    lh $v0, %lo(D_80095DBA)($v0)
    nop
    mult $v1, $v0
    lui $a0, %hi(D_80095DA4)
    lw $a0, %lo(D_80095DA4)($a0)
    mflo $a1
    srl $v0, $a1, 31
    addu $a1, $a1, $v0
    jal DecDCTout
     sra $a1, $a1, 1
    lui $a0, %hi(movie_file)
    lw $a0, %lo(movie_file)($a0)
    lui $v0, %hi(D_80095DA8)
    lw $v0, %lo(D_80095DA8)($v0)
    lui $a1, %hi(movie_file_frame)
    lw $a1, %lo(movie_file_frame)($a1)
    sltiu $v0, $v0, 0x1
    lui $at, %hi(D_80095DA8)
    sw $v0, %lo(D_80095DA8)($at)
    jal FileFindEntry
     nop
    lui $v1, %hi(D_80095DA8)
    lw $v1, %lo(D_80095DA8)($v1)
    nop
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    lw $a1, 0x0($v1)
    jal DecDCTvlc
     addu $a0, $v0, $zero
    lui $v0, %hi(movie_file_frame)
    lw $v0, %lo(movie_file_frame)($v0)
    lui $a0, %hi(D_80095D98)
    lw $a0, %lo(D_80095D98)($a0)
    addiu $v1, $v0, 0x1
    sltu $v0, $v0, $a0
    lui $at, %hi(movie_file_frame)
    sw $v1, %lo(movie_file_frame)($at)
    bne $v0, $zero, .L80035CD4
     nop
    lui $at, %hi(movie_file_frame)
    sw $zero, %lo(movie_file_frame)($at)
    j .L80035CD4
     nop
.L80035B3C:
    lui $v0, %hi(D_80095DA8)
    lw $v0, %lo(D_80095DA8)($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $a0, 0x0($v0)
    jal DecDCTin
     ori $a1, $zero, 0x2
    lui $v1, %hi(D_80095DB8)
    lh $v1, %lo(D_80095DB8)($v1)
    lui $v0, %hi(D_80095DBA)
    lh $v0, %lo(D_80095DBA)($v0)
    nop
    mult $v1, $v0
    lui $a0, %hi(D_80095DA4)
    lw $a0, %lo(D_80095DA4)($a0)
    mflo $a1
    srl $v0, $a1, 31
    addu $a1, $a1, $v0
    jal DecDCTout
     sra $a1, $a1, 1
    lui $a0, %hi(movie_file)
    lw $a0, %lo(movie_file)($a0)
    lui $v0, %hi(D_80095DA8)
    lw $v0, %lo(D_80095DA8)($v0)
    lui $a1, %hi(movie_file_frame)
    lw $a1, %lo(movie_file_frame)($a1)
    sltiu $v0, $v0, 0x1
    lui $at, %hi(D_80095DA8)
    sw $v0, %lo(D_80095DA8)($at)
    jal FileFindEntry
     nop
    lui $v1, %hi(D_80095DA8)
    lw $v1, %lo(D_80095DA8)($v1)
    nop
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    lw $a1, 0x0($v1)
    jal DecDCTvlc
     addu $a0, $v0, $zero
    lui $v0, %hi(movie_file_frame)
    lw $v0, %lo(movie_file_frame)($v0)
    lui $a0, %hi(D_80095D98)
    lw $a0, %lo(D_80095D98)($a0)
    addiu $v1, $v0, 0x1
    sltu $v0, $v0, $a0
    lui $at, %hi(movie_file_frame)
    sw $v1, %lo(movie_file_frame)($at)
    bne $v0, $zero, .L80035CD4
     nop
    lui $v1, %hi(disc_reader)
    lw $v1, %lo(disc_reader)($v1)
    nop
    sltiu $v0, $v1, 0xB
    beq $v0, $zero, .L80035CD4
     addiu $s0, $sp, 0x18
    sltiu $v0, $v1, 0x8
    bne $v0, $zero, .L80035CD4
     ori $a0, $zero, 0x9
    addu $a1, $zero, $zero
    jal CdControl
     addu $a2, $zero, $zero
    lui $v0, %hi(D_80095DC4)
    lhu $v0, %lo(D_80095DC4)($v0)
    nop
    bne $v0, $zero, .L80035C50
     nop
    jal StUnSetRing
     nop
.L80035C50:
    jal DecDCToutCallback
     addu $a0, $zero, $zero
    lui $v0, %hi(shown_display)
    lw $v0, %lo(shown_display)($v0)
    lui $at, %hi(disc_reader)
    sw $zero, %lo(disc_reader)($at)
    lui $at, %hi(movie_from_memory)
    sw $zero, %lo(movie_from_memory)($at)
    lui $at, %hi(movie_from_memory_too)
    sw $zero, %lo(movie_from_memory_too)($at)
    lbu $v0, 0x11($v0)
    nop
    beq $v0, $zero, .L80035CD4
     addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $v0, %hi(shown_scene_area)
    lw $v0, %lo(shown_scene_area)($v0)
    addu $a3, $zero, $zero
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    lh $v1, 0x4($v0)
    ori $v0, $zero, 0x1E0
    sh $v0, 0x1E($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    jal ClearImage
     sh $v0, 0x1C($sp)
    jal DrawSync
     addu $a0, $zero, $zero
.L80035CD4:
    jal MovieWaitStrips
     nop
.L80035CDC:
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 80035CF0 MovieReadOn
# WHAT IT DOES: Reads a movie on from a place on the disc.
# HOW: Sets the place and the double speed, each until the drive takes it, and starts again if the library
#      refuses.
# Entry: the place on the disc. Exit: the sectors come in again.
.section .text.MovieReadOn, "ax", @progbits
.globl MovieReadOn
MovieReadOn:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    ori $v0, $zero, 0x80
    sw $ra, 0x1C($sp)
    sb $v0, 0x10($sp)
    ori $a0, $zero, 0x2
.L80035D0C:
    addu $a1, $s0, $zero
    jal CdControl
     addu $a2, $zero, $zero
    beq $v0, $zero, .L80035D0C
     ori $a0, $zero, 0x2
    ori $a0, $zero, 0xE
.L80035D24:
    addiu $a1, $sp, 0x10
    jal CdControl
     addu $a2, $zero, $zero
    beq $v0, $zero, .L80035D24
     ori $a0, $zero, 0xE
    jal VSync
     ori $a0, $zero, 0x3
    jal CdRead2
     ori $a0, $zero, 0x1E0
    beq $v0, $zero, .L80035D0C
     ori $a0, $zero, 0x2
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80035D64 MovieArrived
# WHAT IT DOES: Goes on with a movie when its start is reached or it is read.
# HOW: The reader calls it at the end of the seek or of the file. A movie from the disc begins to come in.
# Entry: nothing. Exit: the reader waits for enough of the movie.
.section .text.MovieArrived, "ax", @progbits
.globl MovieArrived
MovieArrived:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(D_80095DC4)
    lhu $v1, %lo(D_80095DC4)($v1)
    ori $v0, $zero, 0x9
    sw $ra, 0x10($sp)
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    bne $v1, $zero, .L80035DB8
     nop
.L80035D88:
    jal CdRead2
     ori $a0, $zero, 0x1E0
    bne $v0, $zero, .L80035DB8
     ori $a0, $zero, 0x2
.L80035D98:
    lui $a1, %hi(D_80071A68)
    addiu $a1, $a1, %lo(D_80071A68)
    jal CdControl
     addu $a2, $zero, $zero
    beq $v0, $zero, .L80035D98
     ori $a0, $zero, 0x2
    j .L80035D88
     nop
.L80035DB8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80035DC8 MovieNextFrame
# WHAT IT DOES: Takes the next picture from the ring of sectors.
# HOW: Marks the end of the movie, which is the last picture or one with a number that is not higher than
#      the last. When the size of the pictures changes, the edges change too.
# Entry: nothing. Exit: the picture, or 0 when none came.
.section .text.MovieNextFrame, "ax", @progbits
.globl MovieNextFrame
MovieNextFrame:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    lui $s0, 0x80
    sw $ra, 0x1C($sp)
.L80035DD8:
    lui $a1, %hi(movie_frame_head)
    addiu $a1, $a1, %lo(movie_frame_head)
    jal StGetNext
     addiu $a0, $sp, 0x10
    beq $v0, $zero, .L80035E00
     addiu $s0, $s0, -0x1
    bne $s0, $zero, .L80035DD8
     addu $v0, $zero, $zero
    j .L80035F00
     nop
.L80035E00:
    lui $a1, %hi(movie_frame_head)
    lw $a1, %lo(movie_frame_head)($a1)
    lui $v1, %hi(D_80095D98)
    lw $v1, %lo(D_80095D98)($v1)
    lw $v0, 0x8($a1)
    nop
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L80035E2C
     ori $v0, $zero, 0x1
    lui $at, %hi(D_80095DAC)
    sw $v0, %lo(D_80095DAC)($at)
.L80035E2C:
    lui $v0, %hi(movie_last_frame)
    lw $v0, %lo(movie_last_frame)($v0)
    lw $v1, 0x8($a1)
    nop
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L80035E50
     ori $v0, $zero, 0x1
    lui $at, %hi(D_80095DAC)
    sw $v0, %lo(D_80095DAC)($at)
.L80035E50:
    lhu $a0, 0x10($a1)
    lui $v0, %hi(D_80095D90)
    lw $v0, %lo(D_80095D90)($v0)
    nop
    bne $v0, $a0, .L80035E80
     nop
    lhu $v1, 0x12($a1)
    lui $v0, %hi(D_80095D94)
    lw $v0, %lo(D_80095D94)($v0)
    nop
    beq $v0, $v1, .L80035EE4
     nop
.L80035E80:
    lui $at, %hi(D_80095D90)
    sw $a0, %lo(D_80095D90)($at)
    lhu $v0, 0x12($a1)
    lui $v1, %hi(D_80095DB0)
    lw $v1, %lo(D_80095DB0)($v1)
    lui $at, %hi(D_80095D94)
    sw $v0, %lo(D_80095D94)($at)
    bne $v1, $zero, .L80035EBC
     sll $v0, $a0, 1
    lui $v0, %hi(D_80095D90)
    lhu $v0, %lo(D_80095D90)($v0)
    lui $v1, %hi(D_80095D94)
    lhu $v1, %lo(D_80095D94)($v1)
    j .L80035ECC
     nop
.L80035EBC:
    addu $v0, $v0, $a0
    lui $v1, %hi(D_80095D94)
    lhu $v1, %lo(D_80095D94)($v1)
    sra $v0, $v0, 1
.L80035ECC:
    lui $at, %hi(D_80095DC0)
    sh $v0, %lo(D_80095DC0)($at)
    lui $at, %hi(D_80095DC2)
    sh $v1, %lo(D_80095DC2)($at)
    lui $at, %hi(D_80095DBA)
    sh $v1, %lo(D_80095DBA)($at)
.L80035EE4:
    lui $v1, %hi(movie_frame_head)
    lw $v1, %lo(movie_frame_head)($v1)
    lw $v0, 0x10($sp)
    lw $v1, 0x8($v1)
    nop
    lui $at, %hi(movie_last_frame)
    sw $v1, %lo(movie_last_frame)($at)
.L80035F00:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80035F14 MovieUnpackNext
# WHAT IT DOES: Unpacks the next picture of a movie from the disc.
# HOW: Into the buffer that does not play. A change of the kind of colours is taken over one picture later.
# Entry: nothing. Exit: 1, or 0 when no picture came.
.section .text.MovieUnpackNext, "ax", @progbits
.globl MovieUnpackNext
MovieUnpackNext:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, 0x80
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
.L80035F28:
    jal MovieNextFrame
     nop
    addu $s1, $v0, $zero
    bne $s1, $zero, .L80035F4C
     addiu $s0, $s0, -0x1
    bne $s0, $zero, .L80035F28
     addu $v0, $zero, $zero
    j .L80036020
     nop
.L80035F4C:
    addu $s0, $zero, $zero
    lui $v1, %hi(movie_kept_head)
    addiu $v1, $v1, %lo(movie_kept_head)
.L80035F58:
    lw $v0, 0x0($s1)
    addiu $s1, $s1, 0x4
    addiu $s0, $s0, 0x1
    sw $v0, 0x0($v1)
    sltiu $v0, $s0, 0xA
    bne $v0, $zero, .L80035F58
     addiu $v1, $v1, 0x4
    lui $v0, %hi(movie_colours_change)
    lw $v0, %lo(movie_colours_change)($v0)
    nop
    beq $v0, $zero, .L80035FA8
     nop
    lui $v0, %hi(movie_colours_next)
    lw $v0, %lo(movie_colours_next)($v0)
    lui $at, %hi(movie_colours_change)
    sw $zero, %lo(movie_colours_change)($at)
    lui $at, %hi(D_80095DB0)
    sw $v0, %lo(D_80095DB0)($at)
    j .L80035FDC
     nop
.L80035FA8:
    lui $v1, %hi(movie_kept_colours)
    lhu $v1, %lo(movie_kept_colours)($v1)
    lui $v0, %hi(movie_colours_now)
    lw $v0, %lo(movie_colours_now)($v0)
    nop
    beq $v0, $v1, .L80035FDC
     ori $v0, $zero, 0x1
    lui $at, %hi(movie_colours_now)
    sw $v1, %lo(movie_colours_now)($at)
    lui $at, %hi(movie_colours_next)
    sw $v1, %lo(movie_colours_next)($at)
    lui $at, %hi(movie_colours_change)
    sw $v0, %lo(movie_colours_change)($at)
.L80035FDC:
    lui $v0, %hi(D_80095DA8)
    addiu $v0, $v0, %lo(D_80095DA8)
    lw $v1, 0x0($v0)
    nop
    sltiu $v1, $v1, 0x1
    sw $v1, 0x0($v0)
    lui $v1, %hi(D_80095DA8)
    lw $v1, %lo(D_80095DA8)($v1)
    nop
    sll $v1, $v1, 2
    addu $v0, $v0, $v1
    lw $a1, -0xC($v0)
    jal DecDCTvlc
     addu $a0, $s1, $zero
    jal StFreeRing
     addu $a0, $s1, $zero
    ori $v0, $zero, 0x1
.L80036020:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80036038 MovieStripDone
# WHAT IT DOES: Puts a strip of a picture into the video memory and has the picture chip make the next one.
# HOW: The library calls it when a strip is done. A sector that came in the meantime is dealt with first.
# Entry: nothing. Exit: the strip; movie_strips_done is 1 behind the last one.
.section .text.MovieStripDone, "ax", @progbits
.globl MovieStripDone
MovieStripDone:
    lui $v0, %hi(movie_sector_waits)
    lw $v0, %lo(movie_sector_waits)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $v0, $zero, .L80036060
     sw $s0, 0x10($sp)
    jal StCdInterrupt
     nop
    lui $at, %hi(movie_sector_waits)
    sw $zero, %lo(movie_sector_waits)($at)
.L80036060:
    lui $s0, %hi(D_80095DB4)
    addiu $s0, $s0, %lo(D_80095DB4)
    lui $a1, %hi(D_80095DA4)
    lw $a1, %lo(D_80095DA4)($a1)
    jal LoadImage
     addu $a0, $s0, $zero
    lhu $v0, 0x0($s0)
    lui $a0, %hi(D_80095DB8)
    lhu $a0, %lo(D_80095DB8)($a0)
    nop
    addu $v0, $v0, $a0
    sh $v0, 0x0($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_80095DC0)
    lh $v1, %lo(D_80095DC0)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800360E0
     sll $v0, $a0, 16
    lui $v1, %hi(D_80095DBA)
    lh $v1, %lo(D_80095DBA)($v1)
    sra $v0, $v0, 16
    mult $v0, $v1
    lui $a0, %hi(D_80095DA4)
    lw $a0, %lo(D_80095DA4)($a0)
    mflo $a1
    srl $v0, $a1, 31
    addu $a1, $a1, $v0
    jal DecDCTout
     sra $a1, $a1, 1
    j .L800360EC
     nop
.L800360E0:
    ori $v0, $zero, 0x1
    lui $at, %hi(movie_strips_done)
    sw $v0, %lo(movie_strips_done)($at)
.L800360EC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80036100 MovieWaitStrips
# WHAT IT DOES: Waits until all strips of a picture are done.
# HOW: Only while a movie plays. After a long time it gives the picture up and starts at its first strip
#      again.
# Entry: nothing. Exit: the mark is taken off again.
.section .text.MovieWaitStrips, "ax", @progbits
.globl MovieWaitStrips
MovieWaitStrips:
    lui $v1, %hi(disc_reader)
    lw $v1, %lo(disc_reader)($v1)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L80036188
     nop
    lui $v0, %hi(movie_strips_done)
    lw $v0, %lo(movie_strips_done)($v0)
    nop
    bne $v0, $zero, .L80036180
     lui $a3, 0x80
    ori $t0, $zero, 0x1
    lui $a2, %hi(D_80095DB4)
    addiu $a2, $a2, %lo(D_80095DB4)
    addiu $a3, $a3, -0x1
.L80036138:
    bne $a3, $zero, .L80036168
     nop
    lhu $v0, 0x8($a2)
    lhu $a0, -0x2C($a2)
    lhu $v1, 0xA($a2)
    lhu $a1, -0x28($a2)
    lui $at, %hi(movie_strips_done)
    sw $t0, %lo(movie_strips_done)($at)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x0($a2)
    sh $v1, 0x2($a2)
.L80036168:
    lui $v0, %hi(movie_strips_done)
    lw $v0, %lo(movie_strips_done)($v0)
    nop
    beq $v0, $zero, .L80036138
     addiu $a3, $a3, -0x1
    addiu $a3, $a3, 0x1
.L80036180:
    lui $at, %hi(movie_strips_done)
    sw $zero, %lo(movie_strips_done)($at)
.L80036188:
    jr $ra
     nop

# @routine main 80036190 MovieStripDoneMemory
# WHAT IT DOES: Puts a strip of a picture into the video memory, for a movie that plays from memory.
# HOW: As MovieStripDone, but no sectors come in.
# Entry: nothing. Exit: the strip; movie_strips_done is 1 behind the last one.
.section .text.MovieStripDoneMemory, "ax", @progbits
.globl MovieStripDoneMemory
MovieStripDoneMemory:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_80095DB4)
    addiu $s0, $s0, %lo(D_80095DB4)
    lui $a1, %hi(D_80095DA4)
    lw $a1, %lo(D_80095DA4)($a1)
    sw $ra, 0x14($sp)
    jal LoadImage
     addu $a0, $s0, $zero
    lhu $v0, 0x0($s0)
    lui $a0, %hi(D_80095DB8)
    lhu $a0, %lo(D_80095DB8)($a0)
    nop
    addu $v0, $v0, $a0
    sh $v0, 0x0($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_80095DC0)
    lh $v1, %lo(D_80095DC0)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L8003621C
     sll $v0, $a0, 16
    lui $v1, %hi(D_80095DBA)
    lh $v1, %lo(D_80095DBA)($v1)
    sra $v0, $v0, 16
    mult $v0, $v1
    lui $a0, %hi(D_80095DA4)
    lw $a0, %lo(D_80095DA4)($a0)
    mflo $a1
    srl $v0, $a1, 31
    addu $a1, $a1, $v0
    jal DecDCTout
     sra $a1, $a1, 1
    j .L80036228
     nop
.L8003621C:
    ori $v0, $zero, 0x1
    lui $at, %hi(movie_strips_done)
    sw $v0, %lo(movie_strips_done)($at)
.L80036228:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
