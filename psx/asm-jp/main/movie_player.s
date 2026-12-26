# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80034EA4 MovieTableRead
# WHAT IT DOES: Reads the table of the movies of the disc.
# HOW: Tries until the disc has the file and it is read without an error.
# Entry: nothing. Exit: the table in movie_table.
.section .text.MovieTableRead, "ax", @progbits
.globl MovieTableRead
MovieTableRead:
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
.L80034EAC:
    lui $a1, %hi(D_8001049C)
    addiu $a1, $a1, %lo(D_8001049C)
    jal CdSearchFile
     addiu $a0, $sp, 0x10
    beq $v0, $zero, .L80034EAC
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
.L80034EE8:
    jal CdReadSync
     addu $a1, $zero, $zero
    bgtz $v0, .L80034EE8
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L80034EAC
     nop
    lw $ra, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine main 80034F10 MovieStart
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
    beq $v0, $zero, .L80034F40
     sw $s0, 0x18($sp)
.L80034F38:
    j .L80035330
     addu $v0, $zero, $zero
.L80034F40:
    lui $v1, %hi(D_800718CC)
    lw $v1, %lo(D_800718CC)($v1)
    ori $v0, $zero, 0x1E
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x7FFF
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L80034FA0
     ori $v0, $zero, 0xC9
    ori $v0, $zero, 0x26
    bne $s2, $v0, .L80034F88
     ori $v0, $zero, 0x31
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    j .L80034FA0
     ori $v0, $zero, 0xC9
.L80034F88:
    bne $s2, $v0, .L80034FA0
     ori $v0, $zero, 0xC9
    ori $v0, $zero, 0x1800
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    ori $v0, $zero, 0xC9
.L80034FA0:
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
    lui $at, %hi(D_80095400)
    sw $zero, %lo(D_80095400)($at)
    lui $at, %hi(D_80095408)
    sw $zero, %lo(D_80095408)($at)
    lui $at, %hi(D_80095404)
    sw $zero, %lo(D_80095404)($at)
    lui $at, %hi(D_80099856)
    addiu $at, $at, %lo(D_80099856)
    addu $at, $at, $s0
    lhu $a0, 0x0($at)
    ori $v0, $zero, 0x140
    sh $zero, 0x0($v1)
    lui $at, %hi(D_80075C64)
    sh $v0, %lo(D_80075C64)($at)
    ori $v0, $zero, 0xE0
    lui $at, %hi(D_80075C66)
    sh $v0, %lo(D_80075C66)($at)
    sw $v1, %gp_rel(movie_frame_head)($gp)
    lui $at, %hi(D_8009541C)
    sh $a0, %lo(D_8009541C)($at)
    lui $v1, %hi(D_8009541C)
    lhu $v1, %lo(D_8009541C)($v1)
    ori $v0, $zero, 0x1
    sw $zero, %gp_rel(movie_strips_done)($gp)
    lui $at, %hi(D_80075C56)
    sh $zero, %lo(D_80075C56)($at)
    lui $at, %hi(D_80075C58)
    sh $zero, %lo(D_80075C58)($at)
    lui $at, %hi(D_80075C5A)
    sh $zero, %lo(D_80075C5A)($at)
    lui $at, %hi(D_80075C60)
    sw $zero, %lo(D_80075C60)($at)
    lui $at, %hi(D_80075C68)
    sw $zero, %lo(D_80075C68)($at)
    lui $at, %hi(D_80075C6C)
    sw $zero, %lo(D_80075C6C)($at)
    lui $at, %hi(D_80075C5C)
    sw $zero, %lo(D_80075C5C)($at)
    sw $v0, %gp_rel(movie_file_frame)($gp)
    sw $zero, %gp_rel(movie_last_frame)($gp)
    beq $v1, $v0, .L80034F38
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L8003508C
     nop
    beq $v1, $zero, .L800350A0
     lui $v1, 0x1
    j .L80035330
     addu $v0, $s1, $zero
.L8003508C:
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L80035330
     addu $v0, $s1, $zero
    j .L800351D4
     sll $s0, $s2, 2
.L800350A0:
    lui $at, %hi(D_8009984C)
    addiu $at, $at, %lo(D_8009984C)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(movie_player)
    sw $v0, %lo(movie_player)($at)
    lui $at, %hi(D_8009984E)
    addiu $at, $at, %lo(D_8009984E)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    ori $v1, $v1, 0x9B00
    lui $at, %hi(D_800953E4)
    sw $v0, %lo(D_800953E4)($at)
    lui $at, %hi(D_80099854)
    addiu $at, $at, %lo(D_80099854)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    ori $a1, $zero, 0x24
    lui $at, %hi(D_800953F4)
    sw $s1, %lo(D_800953F4)($at)
    addu $s1, $s1, $v1
    lui $at, %hi(D_800953F8)
    sw $s1, %lo(D_800953F8)($at)
    addu $s1, $s1, $v1
    lui $at, %hi(D_800953FC)
    sw $s1, %lo(D_800953FC)($at)
    addiu $s1, $s1, 0x2D00
    ori $v0, $zero, 0x140
    lui $at, %hi(D_800953E8)
    sw $v0, %lo(D_800953E8)($at)
    ori $v0, $zero, 0xE0
    lui $at, %hi(D_800953EC)
    sw $v0, %lo(D_800953EC)($at)
    lui $at, %hi(D_800953F0)
    sw $a2, %lo(D_800953F0)($at)
    jal StSetRing
     addu $a0, $s1, $zero
    lui $v0, 0x1
    ori $v0, $v0, 0x2000
    addu $s1, $s1, $v0
    lui $a0, %hi(MovieStripDone)
    addiu $a0, $a0, %lo(MovieStripDone)
    lui $v0, %hi(movie_kept_head)
    addiu $v0, $v0, %lo(movie_kept_head)
    sw $v0, %gp_rel(movie_kept_head_pointer)($gp)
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
    lui $at, %hi(D_80099850)
    addiu $at, $at, %lo(D_80099850)
    addu $at, $at, $s0
    lhu $a0, 0x0($at)
    lui $at, %hi(D_80099852)
    addiu $at, $at, %lo(D_80099852)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    jal DiscSetVolume
     addu $a3, $zero, $zero
    sw $zero, %gp_rel(movie_from_memory)($gp)
    sw $zero, %gp_rel(movie_from_memory_too)($gp)
    j .L80035330
     addu $v0, $s1, $zero
.L800351D4:
    addu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $at, %hi(D_8009984C)
    addiu $at, $at, %lo(D_8009984C)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(movie_player)
    sw $v0, %lo(movie_player)($at)
    lui $at, %hi(D_8009984E)
    addiu $at, $at, %lo(D_8009984E)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_800953E4)
    sw $v0, %lo(D_800953E4)($at)
    lui $at, %hi(D_80099854)
    addiu $at, $at, %lo(D_80099854)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_800953F0)
    sw $v0, %lo(D_800953F0)($at)
    lui $at, %hi(D_80099850)
    addiu $at, $at, %lo(D_80099850)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_800953E8)
    sw $v0, %lo(D_800953E8)($at)
    lui $at, %hi(D_80099852)
    addiu $at, $at, %lo(D_80099852)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_800953EC)
    sw $v0, %lo(D_800953EC)($at)
    lui $at, %hi(D_80099848)
    addiu $at, $at, %lo(D_80099848)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    lui $a0, %hi(MovieStripDoneMemory)
    addiu $a0, $a0, %lo(MovieStripDoneMemory)
    sw $s1, %gp_rel(movie_file)($gp)
    addiu $v0, $v0, 0x3
    srl $v0, $v0, 2
    sll $v0, $v0, 2
    addu $s1, $s1, $v0
    ori $v0, $zero, 0xC800
    lui $at, %hi(D_800953F4)
    sw $s1, %lo(D_800953F4)($at)
    addu $s1, $s1, $v0
    lui $at, %hi(D_800953F8)
    sw $s1, %lo(D_800953F8)($at)
    addu $s1, $s1, $v0
    lui $at, %hi(D_800953FC)
    sw $s1, %lo(D_800953FC)($at)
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
    lui $at, %hi(D_80099848)
    addiu $at, $at, %lo(D_80099848)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    lw $a2, %gp_rel(movie_file)($gp)
    lui $a3, %hi(MovieArrived)
    addiu $a3, $a3, %lo(MovieArrived)
    jal DiscRead
     nop
    ori $v0, $zero, 0x1
    sw $v0, %gp_rel(movie_from_memory)($gp)
    sw $v0, %gp_rel(movie_from_memory_too)($gp)
    addu $v0, $s1, $zero
.L80035330:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8003534C MovieStepWait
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
    bne $v1, $v0, .L800353C4
     nop
    lui $v0, %hi(D_8009541C)
    lhu $v0, %lo(D_8009541C)($v0)
    nop
    bne $v0, $zero, .L800353A0
     addiu $a0, $sp, 0x10
    jal StRingStatus
     addiu $a1, $sp, 0x12
    lh $v0, 0x12($sp)
    nop
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L800353C4
     nop
.L800353A0:
    lw $v1, %gp_rel(shown_display)($gp)
    ori $v0, $zero, 0xA
    sw $v0, 0x0($s0)
    sb $zero, 0x11($v1)
    sw $zero, %gp_rel(movie_colours_change)($gp)
    sw $zero, %gp_rel(movie_colours_next)($gp)
    sw $zero, %gp_rel(movie_colours_now)($gp)
    lui $at, %hi(D_80095408)
    sw $zero, %lo(D_80095408)($at)
.L800353C4:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 800353D8 MoviePlay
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
    bne $v1, $v0, .L80035520
     sw $s0, 0x10($sp)
    lui $s0, %hi(D_8009541C)
    addiu $s0, $s0, %lo(D_8009541C)
    lhu $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L800354E4
     nop
    lui $s0, 0x80
.L80035414:
    jal MovieNextFrame
     nop
    addu $s1, $v0, $zero
    bne $s1, $zero, .L80035438
     addiu $s0, $s0, -0x1
    bne $s0, $zero, .L80035414
     addu $v0, $zero, $zero
    j .L80035528
     nop
.L80035438:
    addu $s0, $zero, $zero
    lui $v1, %hi(movie_kept_head)
    addiu $v1, $v1, %lo(movie_kept_head)
.L80035444:
    lw $v0, 0x0($s1)
    addiu $s1, $s1, 0x4
    addiu $s0, $s0, 0x1
    sw $v0, 0x0($v1)
    sltiu $v0, $s0, 0xA
    bne $v0, $zero, .L80035444
     addiu $v1, $v1, 0x4
    lw $v0, %gp_rel(movie_colours_change)($gp)
    nop
    beq $v0, $zero, .L80035488
     nop
    lw $v0, %gp_rel(movie_colours_next)($gp)
    sw $zero, %gp_rel(movie_colours_change)($gp)
    lui $at, %hi(D_80095408)
    sw $v0, %lo(D_80095408)($at)
    j .L800354AC
     nop
.L80035488:
    lui $v1, %hi(movie_kept_colours)
    lhu $v1, %lo(movie_kept_colours)($v1)
    lw $v0, %gp_rel(movie_colours_now)($gp)
    nop
    beq $v0, $v1, .L800354AC
     ori $v0, $zero, 0x1
    sw $v1, %gp_rel(movie_colours_now)($gp)
    sw $v1, %gp_rel(movie_colours_next)($gp)
    sw $v0, %gp_rel(movie_colours_change)($gp)
.L800354AC:
    lui $v0, %hi(D_80095400)
    lw $v0, %lo(D_80095400)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(D_800953F4)
    addiu $at, $at, %lo(D_800953F4)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal DecDCTvlc
     addu $a0, $s1, $zero
    jal StFreeRing
     addu $a0, $s1, $zero
    j .L80035514
     ori $v0, $zero, 0x8
.L800354E4:
    lw $a0, %gp_rel(movie_file)($gp)
    jal FileFindEntry
     addu $a1, $zero, $zero
    lui $v1, %hi(D_80095400)
    lw $v1, %lo(D_80095400)($v1)
    nop
    sll $v1, $v1, 2
    addu $v1, $s0, $v1
    lw $a1, -0x28($v1)
    jal DecDCTvlc
     addu $a0, $v0, $zero
    ori $v0, $zero, 0x8
.L80035514:
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    sw $zero, %gp_rel(movie_sound_fades)($gp)
.L80035520:
    lui $v0, %hi(disc_reader)
    lw $v0, %lo(disc_reader)($v0)
.L80035528:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80035540 MovieStop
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
    beq $v0, $zero, .L80035608
     sltiu $v0, $v1, 0x8
    bne $v0, $zero, .L80035608
     ori $a0, $zero, 0x9
    addu $a1, $zero, $zero
    jal CdControl
     addu $a2, $zero, $zero
    lui $v0, %hi(D_8009541C)
    lhu $v0, %lo(D_8009541C)($v0)
    nop
    bne $v0, $zero, .L80035598
     nop
    jal StUnSetRing
     nop
.L80035598:
    jal DecDCToutCallback
     addu $a0, $zero, $zero
    lw $v0, %gp_rel(shown_display)($gp)
    sw $zero, 0x0($s0)
    sw $zero, %gp_rel(movie_from_memory)($gp)
    sw $zero, %gp_rel(movie_from_memory_too)($gp)
    lbu $v0, 0x11($v0)
    nop
    beq $v0, $zero, .L80035608
     addiu $a0, $sp, 0x10
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lw $v0, %gp_rel(shown_scene_area)($gp)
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
.L80035608:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8003561C MovieStepPlay
# WHAT IT DOES: A step of the reader: shows one picture of a movie.
# HOW: The picture that was unpacked last goes to the picture chip, which hands it back strip by strip, and
#      the next one is unpacked meanwhile. If no sector comes the head goes back to the last good place.
#      Fifteen pictures before the end the sound fades out. A movie in memory starts over or ends.
# Entry: nothing. Exit: the picture in the video memory; the state.
.section .text.MovieStepPlay, "ax", @progbits
.globl MovieStepPlay
MovieStepPlay:
    lw $v1, %gp_rel(shown_display)($gp)
    lbu $v0, %gp_rel(movie_colours_next)($gp)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s0, 0x20($sp)
    sb $v0, 0x11($v1)
    lw $a0, %gp_rel(shown_scene_area)($gp)
    nop
    lhu $a1, 0x0($a0)
    lui $a3, %hi(D_80095414)
    addiu $a3, $a3, %lo(D_80095414)
    sh $a1, 0x0($a3)
    lhu $a2, 0x2($a0)
    lui $v0, %hi(D_800953E8)
    lhu $v0, %lo(D_800953E8)($v0)
    lui $at, %hi(D_80095416)
    sh $a2, %lo(D_80095416)($at)
    lhu $v1, 0x0($a0)
    nop
    addu $t0, $v1, $v0
    lui $at, %hi(D_80095418)
    sh $t0, %lo(D_80095418)($at)
    lhu $v0, -0x34($a3)
    lhu $v1, 0x2($a0)
    addu $a1, $a1, $v0
    lui $v0, %hi(D_800953E4)
    lhu $v0, %lo(D_800953E4)($v0)
    lui $a0, %hi(D_800953EC)
    lhu $a0, %lo(D_800953EC)($a0)
    addu $a2, $a2, $v0
    lui $v0, %hi(D_80095408)
    lw $v0, %lo(D_80095408)($v0)
    addu $v1, $v1, $a0
    lui $at, %hi(D_8009540C)
    sh $a1, %lo(D_8009540C)($at)
    lui $at, %hi(D_80095412)
    sh $a0, %lo(D_80095412)($at)
    lui $at, %hi(D_8009541A)
    sh $v1, %lo(D_8009541A)($at)
    lui $at, %hi(D_8009540E)
    sh $a2, %lo(D_8009540E)($at)
    bne $v0, $zero, .L800356D4
     ori $v0, $zero, 0x18
    ori $v0, $zero, 0x10
    j .L80035700
     sh $v0, -0x4($a3)
.L800356D4:
    sll $v1, $t0, 16
    sra $v1, $v1, 16
    lui $at, %hi(D_80095410)
    sh $v0, %lo(D_80095410)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lui $at, %hi(D_80095418)
    sh $v0, %lo(D_80095418)($at)
.L80035700:
    lui $s0, %hi(D_8009541C)
    addiu $s0, $s0, %lo(D_8009541C)
    lhu $v1, 0x0($s0)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L80035914
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L80035730
     nop
    beq $v1, $zero, .L80035744
     nop
    j .L80035B58
     nop
.L80035730:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800359D8
     addiu $s0, $s0, -0x28
    j .L80035B58
     nop
.L80035744:
    lui $v0, %hi(D_80095400)
    lw $v0, %lo(D_80095400)($v0)
    lui $a1, %hi(D_80095408)
    lw $a1, %lo(D_80095408)($a1)
    sll $v0, $v0, 2
    addu $v0, $s0, $v0
    lw $a0, -0x28($v0)
    jal DecDCTin
     nop
    lui $v1, %hi(D_80095410)
    lh $v1, %lo(D_80095410)($v1)
    lui $v0, %hi(D_80095412)
    lh $v0, %lo(D_80095412)($v0)
    nop
    mult $v1, $v0
    lui $a0, %hi(D_800953FC)
    lw $a0, %lo(D_800953FC)($a0)
    mflo $a1
    srl $v0, $a1, 31
    addu $a1, $a1, $v0
    jal DecDCTout
     sra $a1, $a1, 1
.L8003579C:
    jal MovieUnpackNext
     nop
    bne $v0, $zero, .L800357D4
     nop
    jal StGetBackloc
     addiu $a0, $sp, 0x10
    ori $a0, $zero, 0x1
    addu $a1, $v0, $zero
    jal StSetMask
     addiu $a2, $zero, -0x1
    jal MovieReadOn
     addiu $a0, $sp, 0x10
    j .L8003579C
     nop
.L800357D4:
    jal MovieWaitStrips
     nop
    lui $v1, %hi(D_80095404)
    lw $v1, %lo(D_80095404)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800358B0
     nop
    lui $v1, %hi(disc_reader)
    lw $v1, %lo(disc_reader)($v1)
    nop
    sltiu $v0, $v1, 0xB
    beq $v0, $zero, .L800358B0
     addiu $s0, $sp, 0x18
    sltiu $v0, $v1, 0x8
    bne $v0, $zero, .L800358B0
     addu $a1, $zero, $zero
    ori $a0, $zero, 0x9
    jal CdControl
     addu $a2, $zero, $zero
    lui $v0, %hi(D_8009541C)
    lhu $v0, %lo(D_8009541C)($v0)
    nop
    bne $v0, $zero, .L8003583C
     nop
    jal StUnSetRing
     nop
.L8003583C:
    jal DecDCToutCallback
     addu $a0, $zero, $zero
    lw $v0, %gp_rel(shown_display)($gp)
    lui $at, %hi(disc_reader)
    sw $zero, %lo(disc_reader)($at)
    sw $zero, %gp_rel(movie_from_memory)($gp)
    sw $zero, %gp_rel(movie_from_memory_too)($gp)
    lbu $v0, 0x11($v0)
    nop
    beq $v0, $zero, .L800358B0
     addu $a1, $zero, $zero
    addu $a0, $s0, $zero
    addu $a2, $zero, $zero
    lw $v0, %gp_rel(shown_scene_area)($gp)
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
.L800358B0:
    lw $v0, %gp_rel(movie_sound_fades)($gp)
    nop
    bne $v0, $zero, .L80035B58
     nop
    lw $v0, %gp_rel(movie_frame_head)($gp)
    lui $v1, %hi(D_800953F0)
    lw $v1, %lo(D_800953F0)($v1)
    lw $v0, 0x8($v0)
    addiu $v1, $v1, -0xF
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L80035B58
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
    sw $v0, %gp_rel(movie_sound_fades)($gp)
    j .L80035B58
     nop
.L80035914:
    lui $v0, %hi(D_80095400)
    lw $v0, %lo(D_80095400)($v0)
    addiu $s0, $s0, -0x28
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $a0, 0x0($v0)
    jal DecDCTin
     ori $a1, $zero, 0x2
    lui $v1, %hi(D_80095410)
    lh $v1, %lo(D_80095410)($v1)
    lui $v0, %hi(D_80095412)
    lh $v0, %lo(D_80095412)($v0)
    nop
    mult $v1, $v0
    lui $a0, %hi(D_800953FC)
    lw $a0, %lo(D_800953FC)($a0)
    mflo $a1
    srl $v0, $a1, 31
    addu $a1, $a1, $v0
    jal DecDCTout
     sra $a1, $a1, 1
    lw $a0, %gp_rel(movie_file)($gp)
    lui $v0, %hi(D_80095400)
    lw $v0, %lo(D_80095400)($v0)
    lw $a1, %gp_rel(movie_file_frame)($gp)
    sltiu $v0, $v0, 0x1
    lui $at, %hi(D_80095400)
    sw $v0, %lo(D_80095400)($at)
    jal FileFindEntry
     nop
    lui $v1, %hi(D_80095400)
    lw $v1, %lo(D_80095400)($v1)
    nop
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    lw $a1, 0x0($v1)
    jal DecDCTvlc
     addu $a0, $v0, $zero
    lw $v0, %gp_rel(movie_file_frame)($gp)
    lui $a0, %hi(D_800953F0)
    lw $a0, %lo(D_800953F0)($a0)
    addiu $v1, $v0, 0x1
    sltu $v0, $v0, $a0
    sw $v1, %gp_rel(movie_file_frame)($gp)
    bne $v0, $zero, .L80035B50
     nop
    sw $zero, %gp_rel(movie_file_frame)($gp)
    j .L80035B50
     nop
.L800359D8:
    lui $v0, %hi(D_80095400)
    lw $v0, %lo(D_80095400)($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $a0, 0x0($v0)
    jal DecDCTin
     ori $a1, $zero, 0x2
    lui $v1, %hi(D_80095410)
    lh $v1, %lo(D_80095410)($v1)
    lui $v0, %hi(D_80095412)
    lh $v0, %lo(D_80095412)($v0)
    nop
    mult $v1, $v0
    lui $a0, %hi(D_800953FC)
    lw $a0, %lo(D_800953FC)($a0)
    mflo $a1
    srl $v0, $a1, 31
    addu $a1, $a1, $v0
    jal DecDCTout
     sra $a1, $a1, 1
    lw $a0, %gp_rel(movie_file)($gp)
    lui $v0, %hi(D_80095400)
    lw $v0, %lo(D_80095400)($v0)
    lw $a1, %gp_rel(movie_file_frame)($gp)
    sltiu $v0, $v0, 0x1
    lui $at, %hi(D_80095400)
    sw $v0, %lo(D_80095400)($at)
    jal FileFindEntry
     nop
    lui $v1, %hi(D_80095400)
    lw $v1, %lo(D_80095400)($v1)
    nop
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    lw $a1, 0x0($v1)
    jal DecDCTvlc
     addu $a0, $v0, $zero
    lw $v0, %gp_rel(movie_file_frame)($gp)
    lui $a0, %hi(D_800953F0)
    lw $a0, %lo(D_800953F0)($a0)
    addiu $v1, $v0, 0x1
    sltu $v0, $v0, $a0
    sw $v1, %gp_rel(movie_file_frame)($gp)
    bne $v0, $zero, .L80035B50
     nop
    lui $v1, %hi(disc_reader)
    lw $v1, %lo(disc_reader)($v1)
    nop
    sltiu $v0, $v1, 0xB
    beq $v0, $zero, .L80035B50
     addiu $s0, $sp, 0x18
    sltiu $v0, $v1, 0x8
    bne $v0, $zero, .L80035B50
     ori $a0, $zero, 0x9
    addu $a1, $zero, $zero
    jal CdControl
     addu $a2, $zero, $zero
    lui $v0, %hi(D_8009541C)
    lhu $v0, %lo(D_8009541C)($v0)
    nop
    bne $v0, $zero, .L80035ADC
     nop
    jal StUnSetRing
     nop
.L80035ADC:
    jal DecDCToutCallback
     addu $a0, $zero, $zero
    lw $v0, %gp_rel(shown_display)($gp)
    lui $at, %hi(disc_reader)
    sw $zero, %lo(disc_reader)($at)
    sw $zero, %gp_rel(movie_from_memory)($gp)
    sw $zero, %gp_rel(movie_from_memory_too)($gp)
    lbu $v0, 0x11($v0)
    nop
    beq $v0, $zero, .L80035B50
     addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lw $v0, %gp_rel(shown_scene_area)($gp)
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
.L80035B50:
    jal MovieWaitStrips
     nop
.L80035B58:
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 80035B6C MovieReadOn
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
.L80035B88:
    addu $a1, $s0, $zero
    jal CdControl
     addu $a2, $zero, $zero
    beq $v0, $zero, .L80035B88
     ori $a0, $zero, 0x2
    ori $a0, $zero, 0xE
.L80035BA0:
    addiu $a1, $sp, 0x10
    jal CdControl
     addu $a2, $zero, $zero
    beq $v0, $zero, .L80035BA0
     ori $a0, $zero, 0xE
    jal VSync
     ori $a0, $zero, 0x3
    jal CdRead2
     ori $a0, $zero, 0x1E0
    beq $v0, $zero, .L80035B88
     ori $a0, $zero, 0x2
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80035BE0 MovieArrived
# WHAT IT DOES: Goes on with a movie when its start is reached or it is read.
# HOW: The reader calls it at the end of the seek or of the file. A movie from the disc begins to come in.
# Entry: nothing. Exit: the reader waits for enough of the movie.
.section .text.MovieArrived, "ax", @progbits
.globl MovieArrived
MovieArrived:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(D_8009541C)
    lhu $v1, %lo(D_8009541C)($v1)
    ori $v0, $zero, 0x9
    sw $ra, 0x10($sp)
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    bne $v1, $zero, .L80035C34
     nop
.L80035C04:
    jal CdRead2
     ori $a0, $zero, 0x1E0
    bne $v0, $zero, .L80035C34
     ori $a0, $zero, 0x2
.L80035C14:
    lui $a1, %hi(D_800718D0)
    addiu $a1, $a1, %lo(D_800718D0)
    jal CdControl
     addu $a2, $zero, $zero
    beq $v0, $zero, .L80035C14
     ori $a0, $zero, 0x2
    j .L80035C04
     nop
.L80035C34:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80035C44 MovieNextFrame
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
.L80035C54:
    lui $a1, %hi(movie_frame_head)
    addiu $a1, $a1, %lo(movie_frame_head)
    jal StGetNext
     addiu $a0, $sp, 0x10
    beq $v0, $zero, .L80035C7C
     addiu $s0, $s0, -0x1
    bne $s0, $zero, .L80035C54
     addu $v0, $zero, $zero
    j .L80035D6C
     nop
.L80035C7C:
    lw $a1, %gp_rel(movie_frame_head)($gp)
    lui $v1, %hi(D_800953F0)
    lw $v1, %lo(D_800953F0)($v1)
    lw $v0, 0x8($a1)
    nop
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L80035CA4
     ori $v0, $zero, 0x1
    lui $at, %hi(D_80095404)
    sw $v0, %lo(D_80095404)($at)
.L80035CA4:
    lw $v0, %gp_rel(movie_last_frame)($gp)
    lw $v1, 0x8($a1)
    nop
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L80035CC4
     ori $v0, $zero, 0x1
    lui $at, %hi(D_80095404)
    sw $v0, %lo(D_80095404)($at)
.L80035CC4:
    lhu $a0, 0x10($a1)
    lui $v0, %hi(D_800953E8)
    lw $v0, %lo(D_800953E8)($v0)
    nop
    bne $v0, $a0, .L80035CF4
     nop
    lhu $v1, 0x12($a1)
    lui $v0, %hi(D_800953EC)
    lw $v0, %lo(D_800953EC)($v0)
    nop
    beq $v0, $v1, .L80035D58
     nop
.L80035CF4:
    lui $at, %hi(D_800953E8)
    sw $a0, %lo(D_800953E8)($at)
    lhu $v0, 0x12($a1)
    lui $v1, %hi(D_80095408)
    lw $v1, %lo(D_80095408)($v1)
    lui $at, %hi(D_800953EC)
    sw $v0, %lo(D_800953EC)($at)
    bne $v1, $zero, .L80035D30
     sll $v0, $a0, 1
    lui $v0, %hi(D_800953E8)
    lhu $v0, %lo(D_800953E8)($v0)
    lui $v1, %hi(D_800953EC)
    lhu $v1, %lo(D_800953EC)($v1)
    j .L80035D40
     nop
.L80035D30:
    addu $v0, $v0, $a0
    lui $v1, %hi(D_800953EC)
    lhu $v1, %lo(D_800953EC)($v1)
    sra $v0, $v0, 1
.L80035D40:
    lui $at, %hi(D_80095418)
    sh $v0, %lo(D_80095418)($at)
    lui $at, %hi(D_8009541A)
    sh $v1, %lo(D_8009541A)($at)
    lui $at, %hi(D_80095412)
    sh $v1, %lo(D_80095412)($at)
.L80035D58:
    lw $v1, %gp_rel(movie_frame_head)($gp)
    lw $v0, 0x10($sp)
    lw $v1, 0x8($v1)
    nop
    sw $v1, %gp_rel(movie_last_frame)($gp)
.L80035D6C:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80035D80 MovieUnpackNext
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
.L80035D94:
    jal MovieNextFrame
     nop
    addu $s1, $v0, $zero
    bne $s1, $zero, .L80035DB8
     addiu $s0, $s0, -0x1
    bne $s0, $zero, .L80035D94
     addu $v0, $zero, $zero
    j .L80035E70
     nop
.L80035DB8:
    addu $s0, $zero, $zero
    lui $v1, %hi(movie_kept_head)
    addiu $v1, $v1, %lo(movie_kept_head)
.L80035DC4:
    lw $v0, 0x0($s1)
    addiu $s1, $s1, 0x4
    addiu $s0, $s0, 0x1
    sw $v0, 0x0($v1)
    sltiu $v0, $s0, 0xA
    bne $v0, $zero, .L80035DC4
     addiu $v1, $v1, 0x4
    lw $v0, %gp_rel(movie_colours_change)($gp)
    nop
    beq $v0, $zero, .L80035E08
     nop
    lw $v0, %gp_rel(movie_colours_next)($gp)
    sw $zero, %gp_rel(movie_colours_change)($gp)
    lui $at, %hi(D_80095408)
    sw $v0, %lo(D_80095408)($at)
    j .L80035E2C
     nop
.L80035E08:
    lui $v1, %hi(movie_kept_colours)
    lhu $v1, %lo(movie_kept_colours)($v1)
    lw $v0, %gp_rel(movie_colours_now)($gp)
    nop
    beq $v0, $v1, .L80035E2C
     ori $v0, $zero, 0x1
    sw $v1, %gp_rel(movie_colours_now)($gp)
    sw $v1, %gp_rel(movie_colours_next)($gp)
    sw $v0, %gp_rel(movie_colours_change)($gp)
.L80035E2C:
    lui $v0, %hi(D_80095400)
    addiu $v0, $v0, %lo(D_80095400)
    lw $v1, 0x0($v0)
    nop
    sltiu $v1, $v1, 0x1
    sw $v1, 0x0($v0)
    lui $v1, %hi(D_80095400)
    lw $v1, %lo(D_80095400)($v1)
    nop
    sll $v1, $v1, 2
    addu $v0, $v0, $v1
    lw $a1, -0xC($v0)
    jal DecDCTvlc
     addu $a0, $s1, $zero
    jal StFreeRing
     addu $a0, $s1, $zero
    ori $v0, $zero, 0x1
.L80035E70:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80035E88 MovieStripDone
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
    beq $v0, $zero, .L80035EB0
     sw $s0, 0x10($sp)
    jal StCdInterrupt
     nop
    lui $at, %hi(movie_sector_waits)
    sw $zero, %lo(movie_sector_waits)($at)
.L80035EB0:
    lui $s0, %hi(D_8009540C)
    addiu $s0, $s0, %lo(D_8009540C)
    lui $a1, %hi(D_800953FC)
    lw $a1, %lo(D_800953FC)($a1)
    jal LoadImage
     addu $a0, $s0, $zero
    lhu $v0, 0x0($s0)
    lui $a0, %hi(D_80095410)
    lhu $a0, %lo(D_80095410)($a0)
    nop
    addu $v0, $v0, $a0
    sh $v0, 0x0($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_80095418)
    lh $v1, %lo(D_80095418)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L80035F30
     sll $v0, $a0, 16
    lui $v1, %hi(D_80095412)
    lh $v1, %lo(D_80095412)($v1)
    sra $v0, $v0, 16
    mult $v0, $v1
    lui $a0, %hi(D_800953FC)
    lw $a0, %lo(D_800953FC)($a0)
    mflo $a1
    srl $v0, $a1, 31
    addu $a1, $a1, $v0
    jal DecDCTout
     sra $a1, $a1, 1
    j .L80035F38
     nop
.L80035F30:
    ori $v0, $zero, 0x1
    sw $v0, %gp_rel(movie_strips_done)($gp)
.L80035F38:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80035F4C MovieWaitStrips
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
    bne $v1, $v0, .L80035FC4
     nop
    lw $v0, %gp_rel(movie_strips_done)($gp)
    nop
    bne $v0, $zero, .L80035FC0
     lui $a3, 0x80
    ori $t0, $zero, 0x1
    lui $a2, %hi(D_8009540C)
    addiu $a2, $a2, %lo(D_8009540C)
    addiu $a3, $a3, -0x1
.L80035F80:
    bne $a3, $zero, .L80035FAC
     nop
    lhu $v0, 0x8($a2)
    lhu $a0, -0x2C($a2)
    lhu $v1, 0xA($a2)
    lhu $a1, -0x28($a2)
    sw $t0, %gp_rel(movie_strips_done)($gp)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x0($a2)
    sh $v1, 0x2($a2)
.L80035FAC:
    lw $v0, %gp_rel(movie_strips_done)($gp)
    nop
    beq $v0, $zero, .L80035F80
     addiu $a3, $a3, -0x1
    addiu $a3, $a3, 0x1
.L80035FC0:
    sw $zero, %gp_rel(movie_strips_done)($gp)
.L80035FC4:
    jr $ra
     nop

# @routine main 80035FCC MovieStripDoneMemory
# WHAT IT DOES: Puts a strip of a picture into the video memory, for a movie that plays from memory.
# HOW: As MovieStripDone, but no sectors come in.
# Entry: nothing. Exit: the strip; movie_strips_done is 1 behind the last one.
.section .text.MovieStripDoneMemory, "ax", @progbits
.globl MovieStripDoneMemory
MovieStripDoneMemory:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_8009540C)
    addiu $s0, $s0, %lo(D_8009540C)
    lui $a1, %hi(D_800953FC)
    lw $a1, %lo(D_800953FC)($a1)
    sw $ra, 0x14($sp)
    jal LoadImage
     addu $a0, $s0, $zero
    lhu $v0, 0x0($s0)
    lui $a0, %hi(D_80095410)
    lhu $a0, %lo(D_80095410)($a0)
    nop
    addu $v0, $v0, $a0
    sh $v0, 0x0($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_80095418)
    lh $v1, %lo(D_80095418)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L80036058
     sll $v0, $a0, 16
    lui $v1, %hi(D_80095412)
    lh $v1, %lo(D_80095412)($v1)
    sra $v0, $v0, 16
    mult $v0, $v1
    lui $a0, %hi(D_800953FC)
    lw $a0, %lo(D_800953FC)($a0)
    mflo $a1
    srl $v0, $a1, 31
    addu $a1, $a1, $v0
    jal DecDCTout
     sra $a1, $a1, 1
    j .L80036060
     nop
.L80036058:
    ori $v0, $zero, 0x1
    sw $v0, %gp_rel(movie_strips_done)($gp)
.L80036060:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
