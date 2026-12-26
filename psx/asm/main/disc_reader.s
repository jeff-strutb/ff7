# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80033B70 DiscStart
# WHAT IT DOES: Starts the disc drive and finds out which disc is in it.
# HOW: Tries until the drive answers, sets it to double speed, reads the number of the disc and the table
#      of its movies.
# Entry: nothing. Exit: the reader is free and disc_reader knows the disc.
.section .text.DiscStart, "ax", @progbits
.globl DiscStart
DiscStart:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
.L80033B78:
    jal CdInit
     nop
    beq $v0, $zero, .L80033B78
     nop
    lui $at, %hi(disc_reader)
    sw $zero, %lo(disc_reader)($at)
    jal CdSetDebug
     addu $a0, $zero, $zero
    jal MovieDecoderReset
     nop
    ori $a0, $zero, 0xE
    ori $a1, $zero, 0x80
    jal CdControlB
     addu $a2, $zero, $zero
    jal VSync
     ori $a0, $zero, 0x3
    jal DiscReadNumber
     nop
    lui $at, %hi(D_80071A64)
    sw $v0, %lo(D_80071A64)($at)
    jal MovieTableRead
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80033BE0 DiscReset
# WHAT IT DOES: Stops whatever the disc drive does and resets it.
# HOW: Breaks off the reading, waits until the reader is free, then clears the drive.
# Entry: nothing. Exit: the reader is free.
.section .text.DiscReset, "ax", @progbits
.globl DiscReset
DiscReset:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal DiscStop
     nop
.L80033BF0:
    jal DiscStep
     nop
    bne $v0, $zero, .L80033BF0
     nop
    jal CdFlush
     nop
    jal CdReset
     addu $a0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80033C20 DiscSetVolume
# WHAT IT DOES: Sets how loud the disc's own sound is on each side.
# HOW: In stereo the four values go to the drive as they are. In mono each side gives half to both
#      speakers. In the Japanese release mono gives the whole left side to both speakers and drops the right one.
# Entry: left and right, and how much of each goes to the other side. Exit: the drive.
.section .text.DiscSetVolume, "ax", @progbits
.globl DiscSetVolume
DiscSetVolume:
    lui $v0, %hi(music_player)
    lw $v0, %lo(music_player)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L80033C60
     sw $ra, 0x10($sp)
    lui $at, %hi(disc_volume_sides)
    sb $a0, %lo(disc_volume_sides)($at)
    lui $at, %hi(D_800698E5)
    sb $a1, %lo(D_800698E5)($at)
    lui $at, %hi(D_800698E6)
    sb $a2, %lo(D_800698E6)($at)
    lui $at, %hi(D_800698E7)
    sb $a3, %lo(D_800698E7)($at)
    j .L80033C98
     nop
.L80033C60:
    srl $v0, $a0, 31
    addu $v0, $a0, $v0
    sra $v0, $v0, 1
    lui $at, %hi(disc_volume_sides)
    sb $v0, %lo(disc_volume_sides)($at)
    lui $at, %hi(D_800698E5)
    sb $v0, %lo(D_800698E5)($at)
    srl $v0, $a2, 31
    addu $v0, $a2, $v0
    sra $v0, $v0, 1
    lui $at, %hi(D_800698E6)
    sb $v0, %lo(D_800698E6)($at)
    lui $at, %hi(D_800698E7)
    sb $v0, %lo(D_800698E7)($at)
.L80033C98:
    lui $a0, %hi(disc_volume_sides)
    addiu $a0, $a0, %lo(disc_volume_sides)
    jal CdMix
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80033CB8 DiscBegin
# WHAT IT DOES: Gives the reader something new to do.
# HOW: Waits until it is free. A movie that runs is stopped, and music that plays from the disc is paused.
# Entry: the first state, the sector on the disc, the size in bytes, where it goes to and what is called at
#      the end. Exit: disc_reader.
.section .text.DiscBegin, "ax", @progbits
.globl DiscBegin
DiscBegin:
    addiu $sp, $sp, -0x30
    sw $s6, 0x28($sp)
    lw $s6, 0x40($sp)
    sw $s5, 0x24($sp)
    addu $s5, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a3, $zero
    sw $s3, 0x1C($sp)
    ori $s3, $zero, 0x12
    sw $ra, 0x2C($sp)
    sw $s0, 0x10($sp)
.L80033CF4:
    jal DiscStep
     nop
    addu $s0, $v0, $zero
    slti $v0, $s0, 0x8
    bne $v0, $zero, .L80033D40
     slti $v0, $s0, 0xB
    bne $v0, $zero, .L80033D24
     nop
    beq $s0, $s3, .L80033D34
     ori $a0, $zero, 0x9
    j .L80033D40
     nop
.L80033D24:
    jal MovieStop
     nop
    j .L80033D40
     nop
.L80033D34:
    addu $a1, $zero, $zero
    jal CdControl
     addu $a2, $zero, $zero
.L80033D40:
    bne $s0, $zero, .L80033CF4
     nop
    lui $a1, %hi(D_80071A68)
    addiu $a1, $a1, %lo(D_80071A68)
    jal CdIntToPos
     addu $a0, $s1, $zero
    addiu $v0, $s2, 0x7FF
    srl $v0, $v0, 11
    lui $at, %hi(D_80071A6C)
    sw $v0, %lo(D_80071A6C)($at)
    lui $at, %hi(D_80071A80)
    sw $s4, %lo(D_80071A80)($at)
    lui $at, %hi(D_80071A84)
    sw $s6, %lo(D_80071A84)($at)
    lui $at, %hi(disc_reader)
    sw $s5, %lo(disc_reader)($at)
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine main 80033DAC DiscSeek
# WHAT IT DOES: Has the head move to a sector.
# HOW: Only starts it. The reader goes on with each call of DiscStep.
# Entry: the sector, what is called at the end. Exit: 0.
.section .text.DiscSeek, "ax", @progbits
.globl DiscSeek
DiscSeek:
    addiu $sp, $sp, -0x20
    addu $v0, $a0, $zero
    ori $a0, $zero, 0x1
    sw $a1, 0x10($sp)
    addu $a1, $v0, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal DiscBegin
     addu $a3, $zero, $zero
    addu $v0, $zero, $zero
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80033DE4 DiscSetPlace
# WHAT IT DOES: Tells the drive a sector and does not wait.
# HOW: Sends the command until the drive takes it. Nothing is known to reach it.
# Entry: the sector. Exit: 0.
.section .text.DiscSetPlace, "ax", @progbits
.globl DiscSetPlace
DiscSetPlace:
    addiu $sp, $sp, -0x20
    addu $a1, $a0, $zero
    addu $a0, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    sw $ra, 0x18($sp)
    jal DiscBegin
     sw $zero, 0x10($sp)
    ori $a0, $zero, 0x2
.L80033E08:
    lui $a1, %hi(D_80071A68)
    addiu $a1, $a1, %lo(D_80071A68)
    jal CdControl
     addu $a2, $zero, $zero
    beq $v0, $zero, .L80033E08
     ori $a0, $zero, 0x2
    addu $v0, $zero, $zero
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80033E34 DiscRead
# WHAT IT DOES: Starts to read a file.
# HOW: The reader goes on with each call of DiscStep, which gives 0 when the file is there.
# Entry: the sector, the size in bytes, where it goes to, what is called at the end. Exit: 0.
.section .text.DiscRead, "ax", @progbits
.globl DiscRead
DiscRead:
    addiu $sp, $sp, -0x20
    addu $v0, $a0, $zero
    addu $v1, $a1, $zero
    addu $t0, $a2, $zero
    ori $a0, $zero, 0x3
    addu $a1, $v0, $zero
    addu $a2, $v1, $zero
    sw $a3, 0x10($sp)
    sw $ra, 0x18($sp)
    jal DiscBegin
     addu $a3, $t0, $zero
    addu $v0, $zero, $zero
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80033E74 DiscReadPacked
# WHAT IT DOES: Starts to read a packed file, which is unpacked as it comes in.
# HOW: Reads nine sectors at a time into packed_part, and the unpacking goes on with each part.
# Entry: the sector, the packed size in bytes, where the unpacked file goes to, what is called at the end.
#      Exit: 0.
.section .text.DiscReadPacked, "ax", @progbits
.globl DiscReadPacked
DiscReadPacked:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    addu $v0, $a1, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a2, $zero
    ori $a0, $zero, 0xB
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    sw $a3, 0x10($sp)
    sw $ra, 0x20($sp)
    jal DiscBegin
     addu $a3, $s1, $zero
    lui $a0, %hi(packed_part)
    addiu $a0, $a0, %lo(packed_part)
    lui $at, %hi(packed_sector)
    sw $s0, %lo(packed_sector)($at)
    jal UnpackBegin
     addu $a1, $s1, $zero
    addu $v0, $zero, $zero
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 80033EDC DiscSeekWait
# WHAT IT DOES: Has the head move to a sector and waits for it.
# HOW: One step a picture. Nothing is known to reach it.
# Entry: the sector, what is called at the end. Exit: 0.
.section .text.DiscSeekWait, "ax", @progbits
.globl DiscSeekWait
DiscSeekWait:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x18($sp)
    addu $a0, $s0, $zero
.L80033EF8:
    jal DiscSeek
     addu $a1, $s1, $zero
    bne $v0, $zero, .L80033EF8
     addu $a0, $s0, $zero
.L80033F08:
    jal DiscStep
     nop
    beq $v0, $zero, .L80033F28
     addu $v0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    j .L80033F08
     nop
.L80033F28:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80033F40 DiscReadWait
# WHAT IT DOES: Reads a file and waits for it.
# HOW: One step a picture.
# Entry: as DiscRead. Exit: 0, the file is there.
.section .text.DiscReadWait, "ax", @progbits
.globl DiscReadWait
DiscReadWait:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a3, $zero
    sw $ra, 0x20($sp)
    addu $a0, $s0, $zero
.L80033F6C:
    addu $a1, $s1, $zero
    addu $a2, $s2, $zero
    jal DiscRead
     addu $a3, $s3, $zero
    bne $v0, $zero, .L80033F6C
     addu $a0, $s0, $zero
.L80033F84:
    jal DiscStep
     nop
    beq $v0, $zero, .L80033FA4
     addu $v0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    j .L80033F84
     nop
.L80033FA4:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 80033FC4 DiscReadPackedWait
# WHAT IT DOES: Reads a packed file and waits for it.
# HOW: One step a picture.
# Entry: as DiscReadPacked. Exit: 0, the file is there and unpacked.
.section .text.DiscReadPackedWait, "ax", @progbits
.globl DiscReadPackedWait
DiscReadPackedWait:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a3, $zero
    sw $ra, 0x20($sp)
    addu $a0, $s0, $zero
.L80033FF0:
    addu $a1, $s1, $zero
    addu $a2, $s2, $zero
    jal DiscReadPacked
     addu $a3, $s3, $zero
    bne $v0, $zero, .L80033FF0
     addu $a0, $s0, $zero
.L80034008:
    jal DiscStep
     nop
    beq $v0, $zero, .L80034028
     addu $v0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    j .L80034008
     nop
.L80034028:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 80034048 DiscBreakOff
# WHAT IT DOES: Breaks off what is read.
# HOW: Forgets the file and has the drive pause.
# Entry: nothing. Exit: the reader waits for the pause, then it is free.
.section .text.DiscBreakOff, "ax", @progbits
.globl DiscBreakOff
DiscBreakOff:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x13
    sw $ra, 0x10($sp)
    lui $at, %hi(D_80071A6C)
    sw $zero, %lo(D_80071A6C)($at)
    lui $at, %hi(D_80071A80)
    sw $zero, %lo(D_80071A80)($at)
    lui $at, %hi(D_80071A84)
    sw $zero, %lo(D_80071A84)($at)
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    jal DiscStep
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8003408C DiscStop
# WHAT IT DOES: Stops the reader, whatever it does.
# HOW: A movie is stopped, a file is broken off. If sectors come in, the library's calls are taken off
#      first. A free reader and one that waits for another disc are left alone.
# Entry: nothing. Exit: the reader.
.section .text.DiscStop, "ax", @progbits
.globl DiscStop
DiscStop:
    lui $v1, %hi(disc_reader)
    lw $v1, %lo(disc_reader)($v1)
    addiu $sp, $sp, -0x18
    sltiu $v0, $v1, 0x13
    beq $v0, $zero, .L800340EC
     sw $ra, 0x10($sp)
    sll $v0, $v1, 2
    lui $at, %hi(D_80010438)
    addiu $at, $at, %lo(D_80010438)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800340C4:
    jal CdSyncCallback
     addu $a0, $zero, $zero
    jal CdReadyCallback
     addu $a0, $zero, $zero
    j .L800340EC
     nop
.L800340DC:
    jal MovieStop
     nop
    j .L800340F4
     nop
.L800340EC:
    jal DiscBreakOff
     nop
.L800340F4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table main 80010438 D_80010438
.section .rodata.D_80010438, "a", @progbits
.globl D_80010438
D_80010438:
    .word .L800340F4
    .word .L800340EC
    .word .L800340EC
    .word .L800340EC
    .word .L800340EC
    .word .L800340C4
    .word .L800340C4
    .word .L800340F4
    .word .L800340DC
    .word .L800340DC
    .word .L800340DC
    .word .L800340EC
    .word .L800340EC
    .word .L800340C4
    .word .L800340C4
    .word .L800340EC
    .word .L800340EC
    .word .L800340EC
    .word .L800340EC

# @routine main 80034104 DiscStopForChange
# WHAT IT DOES: Stops the disc, so that the player can change it.
# HOW: Sets the drive to normal speed first.
# Entry: nothing. Exit: the reader waits for a disc.
.section .text.DiscStopForChange, "ax", @progbits
.globl DiscStopForChange
DiscStopForChange:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0xE
    addu $a1, $zero, $zero
    sw $ra, 0x10($sp)
    jal CdControlB
     addu $a2, $zero, $zero
    jal VSync
     ori $a0, $zero, 0x3
    ori $a0, $zero, 0x8
    addu $a1, $zero, $zero
    jal CdControlB
     addu $a2, $zero, $zero
    ori $v0, $zero, 0x7
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80034150 DiscCheckNew
# WHAT IT DOES: Looks whether the player has put in a disc of the game.
# HOW: Only while the reader waits for a disc. Has the disc spin, for ten seconds at most, asks what kind
#      it is, moves the head to a sector and then reads the disc's number. A disc that is not of the game
#      is stopped again.
# Entry: nothing. Exit: 0 all is well; 1 the disc cannot be read; 2 the drive reports an error; 3 the lid
#      is open; 4 it is a music disc; 5 there is no disc; 6 the disc's number is 0.
.section .text.DiscCheckNew, "ax", @progbits
.globl DiscCheckNew
DiscCheckNew:
    addiu $sp, $sp, -0x28
    lui $v1, %hi(disc_reader)
    lw $v1, %lo(disc_reader)($v1)
    ori $v0, $zero, 0x7
    sw $ra, 0x24($sp)
    bne $v1, $v0, .L80034338
     sw $s0, 0x20($sp)
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    jal CdControlB
     addiu $a2, $sp, 0x10
    lbu $v0, 0x10($sp)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L80034198
     ori $s0, $zero, 0x258
    j .L8003433C
     ori $v0, $zero, 0x3
.L80034198:
    ori $a0, $zero, 0x7
    addu $a1, $zero, $zero
    jal CdControlB
     addu $a2, $zero, $zero
.L800341A8:
    jal VSync
     addu $a0, $zero, $zero
    addiu $s0, $s0, -0x1
    beq $s0, $zero, .L80034328
     ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    jal CdControlB
     addiu $a2, $sp, 0x10
    lbu $v0, 0x10($sp)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800341A8
     nop
    jal CdDiskReady
     addu $a0, $zero, $zero
    addu $s0, $v0, $zero
    ori $v0, $zero, 0x5
    beq $s0, $v0, .L80034220
     slti $v0, $s0, 0x6
    beq $v0, $zero, .L8003420C
     ori $v0, $zero, 0x2
    beq $s0, $v0, .L80034228
     ori $v0, $zero, 0x1
    j .L8003433C
     nop
.L8003420C:
    ori $v0, $zero, 0x10
    beq $s0, $v0, .L8003433C
     ori $v0, $zero, 0x3
    j .L8003433C
     ori $v0, $zero, 0x1
.L80034220:
    j .L8003433C
     ori $v0, $zero, 0x2
.L80034228:
    jal CdGetDiskType
     nop
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L80034270
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L80034258
     nop
    beq $v1, $zero, .L8003433C
     ori $v0, $zero, 0x5
    j .L8003433C
     ori $v0, $zero, 0x1
.L80034258:
    beq $v1, $s0, .L80034278
     ori $v0, $zero, 0x10
    beq $v1, $v0, .L8003433C
     ori $v0, $zero, 0x3
    j .L8003433C
     ori $v0, $zero, 0x1
.L80034270:
    j .L8003433C
     ori $v0, $zero, 0x4
.L80034278:
    ori $a0, $zero, 0x17
    addiu $s0, $sp, 0x18
    jal CdIntToPos
     addu $a1, $s0, $zero
    ori $a0, $zero, 0x15
    addu $a1, $s0, $zero
    jal CdControlB
     addiu $a2, $sp, 0x10
    lbu $v0, 0x10($sp)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L8003433C
     ori $v0, $zero, 0x1
    lbu $v0, 0x11($sp)
    nop
    andi $v0, $v0, 0x40
    bne $v0, $zero, .L8003433C
     ori $v0, $zero, 0x1
    ori $a0, $zero, 0xE
    ori $a1, $zero, 0x80
    jal CdControlB
     addiu $a2, $sp, 0x10
    jal VSync
     ori $a0, $zero, 0x3
    lui $at, %hi(disc_reader)
    sw $zero, %lo(disc_reader)($at)
    jal DiscReadNumber
     nop
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    lui $at, %hi(D_80071A64)
    sw $v1, %lo(D_80071A64)($at)
    beq $v1, $v0, .L80034318
     nop
    bne $v1, $zero, .L80034330
     nop
    jal DiscStopForChange
     nop
    j .L8003433C
     ori $v0, $zero, 0x6
.L80034318:
    jal DiscStopForChange
     nop
    j .L8003433C
     ori $v0, $zero, 0x1
.L80034328:
    j .L8003433C
     ori $v0, $zero, 0x5
.L80034330:
    jal MovieTableRead
     nop
.L80034338:
    addu $v0, $zero, $zero
.L8003433C:
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 80034350 DiscReadNumber
# WHAT IT DOES: Reads the number of the disc.
# HOW: It is a digit in the disc's own file, behind seven letters.
# Entry: nothing. Exit: the number, or -1 if the disc has no such file.
.section .text.DiscReadNumber, "ax", @progbits
.globl DiscReadNumber
DiscReadNumber:
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
.L80034358:
    jal DiscStep
     nop
    bne $v0, $zero, .L80034358
     nop
.L80034368:
    lui $a1, %hi(D_80010484)
    addiu $a1, $a1, %lo(D_80010484)
    jal CdSearchFile
     addiu $a0, $sp, 0x10
    bgtz $v0, .L80034390
     slti $v0, $v0, -0x1
    bne $v0, $zero, .L80034394
     ori $a0, $zero, 0x2
    j .L800343E0
     addiu $v0, $zero, -0x1
.L80034390:
    ori $a0, $zero, 0x2
.L80034394:
    addiu $a1, $sp, 0x10
    jal CdControlB
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x1
    lui $a1, %hi(packed_part)
    addiu $a1, $a1, %lo(packed_part)
    jal CdRead
     ori $a2, $zero, 0x80
    ori $a0, $zero, 0x1
.L800343B8:
    jal CdReadSync
     addu $a1, $zero, $zero
    bgtz $v0, .L800343B8
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L80034368
     nop
    lui $v0, %hi(D_800698F7)
    lbu $v0, %lo(D_800698F7)($v0)
    nop
    addiu $v0, $v0, -0x30
.L800343E0:
    lw $ra, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine main 80034410 DiscGetState
# WHAT IT DOES: Tells what the reader is doing.
# HOW: Gives the state without taking a step.
# Entry: nothing. Exit: the state.
.section .text.DiscGetState, "ax", @progbits
.globl DiscGetState
DiscGetState:
    lui $v0, %hi(disc_reader)
    lw $v0, %lo(disc_reader)($v0)
    jr $ra
     nop

# @routine main 80034420 DiscStepNothing
# WHAT IT DOES: A step of the reader that does nothing.
# HOW: Stands in the table for the states 0, 10, 15 and 18.
# Entry: nothing. Exit: nothing.
.section .text.DiscStepNothing, "ax", @progbits
.globl DiscStepNothing
DiscStepNothing:
    jr $ra
     nop

# @routine main 80034428 DiscStepChange
# WHAT IT DOES: A step of the reader while the player changes the disc.
# HOW: Does nothing; DiscCheckNew ends this state.
# Entry: nothing. Exit: nothing.
.section .text.DiscStepChange, "ax", @progbits
.globl DiscStepChange
DiscStepChange:
    jr $ra
     nop

# @routine main 80034430 DiscStepDone
# WHAT IT DOES: A step of the reader when a file is complete.
# HOW: Goes on to the last state, which frees the reader.
# Entry: nothing. Exit: the state.
.section .text.DiscStepDone, "ax", @progbits
.globl DiscStepDone
DiscStepDone:
    ori $v0, $zero, 0x10
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    jr $ra
     nop

# @routine main 80034444 DiscStepEnd
# WHAT IT DOES: The end of a file: the reader is free again.
# HOW: Calls the routine that was given with the file, if there is one.
# Entry: nothing. Exit: the state.
.section .text.DiscStepEnd, "ax", @progbits
.globl DiscStepEnd
DiscStepEnd:
    lui $v0, %hi(D_80071A84)
    lw $v0, %lo(D_80071A84)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(disc_reader)
    sw $zero, %lo(disc_reader)($at)
    beq $v0, $zero, .L8003446C
     nop
    jalr $v0
     nop
.L8003446C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8003447C DiscStepSeek
# WHAT IT DOES: A step of the reader: begins to move the head.
# HOW: Sends the command and does not wait; the next state does.
# Entry: nothing. Exit: the state.
.section .text.DiscStepSeek, "ax", @progbits
.globl DiscStepSeek
DiscStepSeek:
    addiu $sp, $sp, -0x18
    lui $a1, %hi(D_80071A68)
    addiu $a1, $a1, %lo(D_80071A68)
    sw $ra, 0x10($sp)
    jal CdControlF
     ori $a0, $zero, 0x2
    ori $v0, $zero, 0x2
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    lui $at, %hi(disc_wait_count)
    sw $zero, %lo(disc_wait_count)($at)
    lui $at, %hi(seek_errors)
    sw $zero, %lo(seek_errors)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800344C0 DiscStepSeekWait
# WHAT IT DOES: A step of the reader: waits until the head has reached its place.
# HOW: When the drive reports an error it is tried again. After 16 errors the disc is stopped and looked at
#      until one of the game is in the drive. After a minute without an answer the seek begins anew.
# Entry: nothing. Exit: the state.
.section .text.DiscStepSeekWait, "ax", @progbits
.globl DiscStepSeekWait
DiscStepSeekWait:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    ori $a0, $zero, 0x1
    jal CdSync
     addu $a1, $zero, $zero
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800344F4
     ori $v0, $zero, 0x5
    beq $v1, $v0, .L80034508
     nop
    j .L8003455C
     nop
.L800344F4:
    ori $v0, $zero, 0x11
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    j .L800345AC
     nop
.L80034508:
    lui $v1, %hi(seek_errors)
    addiu $v1, $v1, %lo(seek_errors)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($v1)
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L8003454C
     ori $v0, $zero, 0x1
    jal DiscStopForChange
     sw $zero, 0x0($v1)
.L80034534:
    jal DiscErrorSound
     ori $a0, $zero, 0x3
    jal DiscCheckNew
     nop
    bne $v0, $zero, .L80034534
     ori $v0, $zero, 0x1
.L8003454C:
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    j .L800345AC
     nop
.L8003455C:
    jal VSync
     addiu $a0, $zero, -0x1
    lui $a1, %hi(disc_last_look)
    addiu $a1, $a1, %lo(disc_last_look)
    lw $v1, 0x0($a1)
    addu $a0, $v0, $zero
    beq $v1, $a0, .L800345AC
     ori $v1, $zero, 0xE10
    lui $v0, %hi(disc_wait_count)
    lw $v0, %lo(disc_wait_count)($v0)
    sw $a0, 0x0($a1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(disc_wait_count)
    sw $v0, %lo(disc_wait_count)($at)
    bne $v0, $v1, .L800345AC
     ori $v0, $zero, 0x1
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    jal DiscErrorSound
     ori $a0, $zero, 0x3
.L800345AC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800345BC DiscStepReadSeek
# WHAT IT DOES: A step of the reader: begins to move the head to a file.
# HOW: Sends the command and does not wait; the next state does.
# Entry: nothing. Exit: the state.
.section .text.DiscStepReadSeek, "ax", @progbits
.globl DiscStepReadSeek
DiscStepReadSeek:
    addiu $sp, $sp, -0x18
    lui $a1, %hi(D_80071A68)
    addiu $a1, $a1, %lo(D_80071A68)
    sw $ra, 0x10($sp)
    jal CdControlF
     ori $a0, $zero, 0x2
    ori $v0, $zero, 0x4
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    lui $at, %hi(disc_wait_count)
    sw $zero, %lo(disc_wait_count)($at)
    lui $at, %hi(seek_errors)
    sw $zero, %lo(seek_errors)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80034600 DiscStepReadSeekWait
# WHAT IT DOES: A step of the reader: waits until the head has reached the file.
# HOW: When the drive reports an error it is tried again. After 16 errors the disc is stopped and looked at
#      until one of the game is in the drive. After a minute without an answer the seek begins anew.
# Entry: nothing. Exit: the state.
.section .text.DiscStepReadSeekWait, "ax", @progbits
.globl DiscStepReadSeekWait
DiscStepReadSeekWait:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    ori $a0, $zero, 0x1
    jal CdSync
     addu $a1, $zero, $zero
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L80034634
     ori $v0, $zero, 0x5
    beq $v1, $v0, .L80034644
     nop
    j .L80034698
     nop
.L80034634:
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    j .L800346E8
     nop
.L80034644:
    lui $v1, %hi(seek_errors)
    addiu $v1, $v1, %lo(seek_errors)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($v1)
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L80034688
     ori $v0, $zero, 0x3
    jal DiscStopForChange
     sw $zero, 0x0($v1)
.L80034670:
    jal DiscErrorSound
     ori $a0, $zero, 0x3
    jal DiscCheckNew
     nop
    bne $v0, $zero, .L80034670
     ori $v0, $zero, 0x3
.L80034688:
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    j .L800346E8
     nop
.L80034698:
    jal VSync
     addiu $a0, $zero, -0x1
    lui $a1, %hi(disc_last_look)
    addiu $a1, $a1, %lo(disc_last_look)
    lw $v1, 0x0($a1)
    addu $a0, $v0, $zero
    beq $v1, $a0, .L800346E8
     ori $v1, $zero, 0xE10
    lui $v0, %hi(disc_wait_count)
    lw $v0, %lo(disc_wait_count)($v0)
    sw $a0, 0x0($a1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(disc_wait_count)
    sw $v0, %lo(disc_wait_count)($at)
    bne $v0, $v1, .L800346E8
     ori $v0, $zero, 0x3
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    jal DiscErrorSound
     ori $a0, $zero, 0x3
.L800346E8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800346F8 DiscStepRead
# WHAT IT DOES: A step of the reader: begins to read a file.
# HOW: If the library refuses, the seek begins anew after a second.
# Entry: nothing. Exit: the state.
.section .text.DiscStepRead, "ax", @progbits
.globl DiscStepRead
DiscStepRead:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(D_80071A6C)
    lw $a0, %lo(D_80071A6C)($a0)
    lui $a1, %hi(D_80071A80)
    lw $a1, %lo(D_80071A80)($a1)
    sw $ra, 0x10($sp)
    jal CdRead
     ori $a2, $zero, 0x80
    bne $v0, $zero, .L8003473C
     ori $v0, $zero, 0x6
    ori $v0, $zero, 0x3
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    jal DiscErrorSound
     ori $a0, $zero, 0x10
    j .L80034744
     nop
.L8003473C:
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
.L80034744:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80034754 DiscStepReadWait
# WHAT IT DOES: A step of the reader: waits until the file is there.
# HOW: After an error the seek begins anew.
# Entry: nothing. Exit: the state.
.section .text.DiscStepReadWait, "ax", @progbits
.globl DiscStepReadWait
DiscStepReadWait:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    ori $a0, $zero, 0x1
    jal CdReadSync
     addu $a1, $zero, $zero
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L80034790
     nop
    bne $v1, $zero, .L800347A4
     ori $v0, $zero, 0x11
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    j .L800347A4
     nop
.L80034790:
    ori $v0, $zero, 0x3
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    jal DiscErrorSound
     ori $a0, $zero, 0x3
.L800347A4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800347B4 DiscStepPackedSeek
# WHAT IT DOES: A step of the reader: begins to move the head to the next part of a packed file.
# HOW: Sends the command and does not wait; the next state does.
# Entry: nothing. Exit: the state.
.section .text.DiscStepPackedSeek, "ax", @progbits
.globl DiscStepPackedSeek
DiscStepPackedSeek:
    addiu $sp, $sp, -0x18
    lui $a1, %hi(D_80071A68)
    addiu $a1, $a1, %lo(D_80071A68)
    sw $ra, 0x10($sp)
    jal CdControlF
     ori $a0, $zero, 0x2
    ori $v0, $zero, 0xC
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    lui $at, %hi(disc_wait_count)
    sw $zero, %lo(disc_wait_count)($at)
    lui $at, %hi(seek_errors)
    sw $zero, %lo(seek_errors)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800347F8 DiscStepPackedSeekWait
# WHAT IT DOES: A step of the reader: waits until the head has reached the part.
# HOW: When the drive reports an error it is tried again. After 16 errors the disc is stopped and looked at
#      until one of the game is in the drive. After a minute without an answer the seek begins anew.
# Entry: nothing. Exit: the state.
.section .text.DiscStepPackedSeekWait, "ax", @progbits
.globl DiscStepPackedSeekWait
DiscStepPackedSeekWait:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    ori $a0, $zero, 0x1
    jal CdSync
     addu $a1, $zero, $zero
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L8003482C
     ori $v0, $zero, 0x5
    beq $v1, $v0, .L80034840
     nop
    j .L80034894
     nop
.L8003482C:
    ori $v0, $zero, 0xD
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    j .L800348E4
     nop
.L80034840:
    lui $v1, %hi(seek_errors)
    addiu $v1, $v1, %lo(seek_errors)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($v1)
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L80034884
     ori $v0, $zero, 0xB
    jal DiscStopForChange
     sw $zero, 0x0($v1)
.L8003486C:
    jal DiscErrorSound
     ori $a0, $zero, 0x3
    jal DiscCheckNew
     nop
    bne $v0, $zero, .L8003486C
     ori $v0, $zero, 0xB
.L80034884:
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    j .L800348E4
     nop
.L80034894:
    jal VSync
     addiu $a0, $zero, -0x1
    lui $a1, %hi(disc_last_look)
    addiu $a1, $a1, %lo(disc_last_look)
    lw $v1, 0x0($a1)
    addu $a0, $v0, $zero
    beq $v1, $a0, .L800348E4
     ori $v1, $zero, 0xE10
    lui $v0, %hi(disc_wait_count)
    lw $v0, %lo(disc_wait_count)($v0)
    sw $a0, 0x0($a1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(disc_wait_count)
    sw $v0, %lo(disc_wait_count)($at)
    bne $v0, $v1, .L800348E4
     ori $v0, $zero, 0xB
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    jal DiscErrorSound
     ori $a0, $zero, 0x3
.L800348E4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800348F4 DiscStepPackedRead
# WHAT IT DOES: A step of the reader: begins to read a part of a packed file.
# HOW: Nine sectors at most. If the library refuses, the seek begins anew.
# Entry: nothing. Exit: the state.
.section .text.DiscStepPackedRead, "ax", @progbits
.globl DiscStepPackedRead
DiscStepPackedRead:
    lui $v0, %hi(D_80071A6C)
    lw $v0, %lo(D_80071A6C)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(packed_part_sectors)
    sw $v0, %lo(packed_part_sectors)($at)
    sltiu $v0, $v0, 0x9
    bne $v0, $zero, .L80034920
     ori $v0, $zero, 0x9
    lui $at, %hi(packed_part_sectors)
    sw $v0, %lo(packed_part_sectors)($at)
.L80034920:
    lui $a0, %hi(packed_part_sectors)
    lw $a0, %lo(packed_part_sectors)($a0)
    lui $a1, %hi(packed_part)
    addiu $a1, $a1, %lo(packed_part)
    jal CdRead
     ori $a2, $zero, 0x80
    bne $v0, $zero, .L8003495C
     ori $v0, $zero, 0xE
    ori $v0, $zero, 0xB
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    jal DiscErrorSound
     ori $a0, $zero, 0x3
    j .L80034964
     nop
.L8003495C:
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
.L80034964:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80034974 DiscStepPackedReadWait
# WHAT IT DOES: A step of the reader: waits until a part of a packed file is there and unpacks it.
# HOW: The unpacking says whether it needs more; then the head moves on to the next part. After an error
#      the same part is read again.
# Entry: nothing. Exit: the state.
.section .text.DiscStepPackedReadWait, "ax", @progbits
.globl DiscStepPackedReadWait
DiscStepPackedReadWait:
    addiu $sp, $sp, -0x20
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    jal CdReadSync
     sw $s0, 0x10($sp)
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L80034A14
     nop
    bne $v1, $zero, .L80034A40
     nop
    lui $v0, %hi(packed_part)
    addiu $v0, $v0, %lo(packed_part)
    lui $s1, %hi(packed_sector)
    addiu $s1, $s1, %lo(packed_sector)
    lui $s0, %hi(disc_reader)
    addiu $s0, $s0, %lo(disc_reader)
    lui $at, %hi(unpack_state)
    sw $v0, %lo(unpack_state)($at)
    lui $v0, %hi(D_80071A6C)
    lw $v0, %lo(D_80071A6C)($v0)
    lw $v1, 0x0($s1)
    addiu $v0, $v0, -0x9
    addiu $v1, $v1, 0x9
    lui $at, %hi(D_80071A6C)
    sw $v0, %lo(D_80071A6C)($at)
    jal UnpackPart
     sw $v1, 0x0($s1)
    bne $v0, $zero, .L800349FC
     ori $v0, $zero, 0x11
    j .L80034A40
     sw $v0, 0x0($s0)
.L800349FC:
    lw $a0, 0x0($s1)
    jal CdIntToPos
     addiu $a1, $s0, 0x8
    ori $v0, $zero, 0xB
    j .L80034A40
     sw $v0, 0x0($s0)
.L80034A14:
    lui $a0, %hi(packed_sector)
    lw $a0, %lo(packed_sector)($a0)
    lui $a1, %hi(D_80071A68)
    addiu $a1, $a1, %lo(D_80071A68)
    jal CdIntToPos
     nop
    ori $v0, $zero, 0xB
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    jal DiscErrorSound
     ori $a0, $zero, 0x3
.L80034A40:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80034A58 DiscStepStop
# WHAT IT DOES: A step of the reader: has the drive pause.
# HOW: Sends the command and does not wait; the next state does.
# Entry: nothing. Exit: the state.
.section .text.DiscStepStop, "ax", @progbits
.globl DiscStepStop
DiscStepStop:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x9
    sw $ra, 0x10($sp)
    jal CdControlF
     addu $a1, $zero, $zero
    ori $v0, $zero, 0x14
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    lui $at, %hi(disc_wait_count)
    sw $zero, %lo(disc_wait_count)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80034A90 DiscStepStopWait
# WHAT IT DOES: A step of the reader: waits until the drive pauses, then the reader is free.
# HOW: After an error, or a minute without an answer, the command is sent again.
# Entry: nothing. Exit: the state.
.section .text.DiscStepStopWait, "ax", @progbits
.globl DiscStepStopWait
DiscStepStopWait:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    ori $a0, $zero, 0x1
    jal CdSync
     addu $a1, $zero, $zero
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L80034AC4
     ori $v0, $zero, 0x5
    beq $v1, $v0, .L80034AD4
     ori $v0, $zero, 0x13
    j .L80034AE4
     nop
.L80034AC4:
    jal DiscStepEnd
     nop
    j .L80034B34
     nop
.L80034AD4:
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    j .L80034B34
     nop
.L80034AE4:
    jal VSync
     addiu $a0, $zero, -0x1
    lui $a1, %hi(disc_last_look)
    addiu $a1, $a1, %lo(disc_last_look)
    lw $v1, 0x0($a1)
    addu $a0, $v0, $zero
    beq $v1, $a0, .L80034B34
     ori $v1, $zero, 0xE10
    lui $v0, %hi(disc_wait_count)
    lw $v0, %lo(disc_wait_count)($v0)
    sw $a0, 0x0($a1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(disc_wait_count)
    sw $v0, %lo(disc_wait_count)($at)
    bne $v0, $v1, .L80034B34
     ori $v0, $zero, 0x13
    lui $at, %hi(disc_reader)
    sw $v0, %lo(disc_reader)($at)
    jal DiscErrorSound
     ori $a0, $zero, 0x3
.L80034B34:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80034B44 DiscStep
# WHAT IT DOES: Has the reader take one step.
# HOW: Calls the routine of its state. A state that does not exist stops the game here for good.
# Entry: nothing. Exit: the state after the step; 0 when the reader is free.
.section .text.DiscStep, "ax", @progbits
.globl DiscStep
DiscStep:
    lui $v0, %hi(disc_reader)
    lw $v0, %lo(disc_reader)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sltiu $v0, $v0, 0x15
    bne $v0, $zero, .L80034B68
     sw $s0, 0x10($sp)
.L80034B60:
    j .L80034B60
     nop
.L80034B68:
    lui $s0, %hi(disc_reader)
    addiu $s0, $s0, %lo(disc_reader)
    lw $v0, 0x0($s0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(disc_step_table)
    addiu $at, $at, %lo(disc_step_table)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jalr $v0
     nop
    lw $v0, 0x0($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80034CAC DiscErrorSound
# WHAT IT DOES: Plays a sound for an error of the disc and waits a second.
# HOW: Sound command 48 with the sound on both sides of the menu's voices.
# Entry: the number of the sound. Exit: a second later.
.section .text.DiscErrorSound, "ax", @progbits
.globl DiscErrorSound
DiscErrorSound:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x30
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $a0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $a0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    jal VSync
     ori $a0, $zero, 0x3C
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
