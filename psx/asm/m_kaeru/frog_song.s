# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kaeru 801B048C DrawFrogSongPictures
# WHAT IT DOES: Draws four of the small pictures.
# HOW: They lie one behind the other in the table, which goes on at its start after the last. All four show the same picture, one for each frame.
#      They end after frame 11.
# Entry: nothing; the running task holds the first one's number in valueD. Exit: the packet pointer moves on.
.section .text.DrawFrogSongPictures, "ax", @progbits
.globl DrawFrogSongPictures
DrawFrogSongPictures:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lhu $v0, 0x2($s2)
    nop
    lui $at, %hi(D_801BD270)
    sh $v0, %lo(D_801BD270)($at)
    lh $v0, 0x18($s2)
    addu $s1, $zero, $zero
    sll $s0, $v0, 3
.L801B04D4:
    lui $a0, %hi(frog_song_pictures)
    addiu $a0, $a0, %lo(frog_song_pictures)
    addu $a0, $s0, $a0
    lui $at, %hi(D_801D52A6)
    addiu $at, $at, %lo(D_801D52A6)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    addiu $s0, $s0, 0x8
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 18
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(frog_song_picture_request)
    addiu $a0, $a0, %lo(frog_song_picture_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(frog_song_packet_pointer)
    lw $a3, %lo(frog_song_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(frog_song_packet_pointer)
    sw $v0, %lo(frog_song_packet_pointer)($at)
    slti $v0, $s0, 0x6F0
    bne $v0, $zero, .L801B0544
     addiu $s1, $s1, 0x1
    addu $s0, $zero, $zero
.L801B0544:
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L801B04D4
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xB
    bne $v0, $zero, .L801B0568
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0568:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B058C
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B058C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kaeru 801B05A8 RunFrogSong
# WHAT IT DOES: Runs Frog Song at the target.
# HOW: Each of the frames 18 to 53 puts four new pictures at random places round the target, between the ground and twice its middle's height, with
#      random sizes, and starts a task that draws them. A sound comes in frame 17, the hit in frame 30, and frame 60 is the end.
# Entry: nothing; the running task holds the target's middle, how far the pictures lie to the sides (step) and their size (valueC). Exit: nothing.
.section .text.RunFrogSong, "ax", @progbits
.globl RunFrogSong
RunFrogSong:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B0814
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x12
    sltiu $v0, $v0, 0x24
    beq $v0, $zero, .L801B07A4
     nop
    lui $a0, %hi(DrawFrogSongPictures)
    addiu $a0, $a0, %lo(DrawFrogSongPictures)
    lui $s3, %hi(frog_song_next_picture)
    lw $s3, %lo(frog_song_next_picture)($s3)
    jal StartEffectTask
     addu $s4, $zero, $zero
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    sll $s2, $s3, 3
    sh $s3, 0x18($v0)
.L801B0628:
    jal func_80042DA8
     nop
    bgez $v0, .L801B063C
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B063C:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    jal func_80042DA8
     addiu $s0, $s0, 0x800
    lh $v1, 0xE($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0668
     nop
    break 7
.L801B0668:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0680
     lui $at, 0x8000
    bne $v0, $at, .L801B0680
     nop
    break 6
.L801B0680:
    mfhi $a0
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(frog_song_pictures)
    addiu $at, $at, %lo(frog_song_pictures)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042DA8
     addiu $s3, $s3, 0x1
    lh $v1, 0x10($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B06C4
     nop
    break 7
.L801B06C4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B06DC
     lui $at, 0x8000
    bne $v0, $at, .L801B06DC
     nop
    break 6
.L801B06DC:
    mfhi $v1
    nop
    subu $v1, $zero, $v1
    lui $at, %hi(D_801D52A2)
    addiu $at, $at, %lo(D_801D52A2)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    jal func_80042DA8
     nop
    lh $v1, 0xE($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0718
     nop
    break 7
.L801B0718:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0730
     lui $at, 0x8000
    bne $v0, $at, .L801B0730
     nop
    break 6
.L801B0730:
    mfhi $a0
    lhu $v0, 0x8($s1)
    lhu $v1, 0xC($s1)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D52A4)
    addiu $at, $at, %lo(D_801D52A4)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lh $v0, 0x14($s1)
    nop
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D52A6)
    addiu $at, $at, %lo(D_801D52A6)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    slti $v0, $s3, 0xDE
    bne $v0, $zero, .L801B078C
     addiu $s2, $s2, 0x8
    addu $s2, $zero, $zero
    addu $s3, $zero, $zero
.L801B078C:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x4
    bne $v0, $zero, .L801B0628
     nop
    lui $at, %hi(frog_song_next_picture)
    sw $s3, %lo(frog_song_next_picture)($at)
.L801B07A4:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x11
    bne $v1, $v0, .L801B07D4
     ori $v0, $zero, 0x1E
    jal GetSoundPan
     addiu $a0, $s1, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x134
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x1E
.L801B07D4:
    bne $v1, $v0, .L801B07EC
     nop
    lui $a0, %hi(frog_song_target)
    lw $a0, %lo(frog_song_target)($a0)
    jal ShowTargetHit
     nop
.L801B07EC:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B0804
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0804:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0814:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_kaeru 801B0838 DrawFrogSongNote
# WHAT IT DOES: Draws one note.
# HOW: The notes lie on a circle that is turned towards the camera. A note goes round it and away from the middle; from frame 8 on it gets darker,
#      and it ends in frame 12.
# Entry: nothing; the running task holds the middle in place, the size in stepX, the angle and its step in stepZ and valueB, the distance and its
#        step in valueC and stepC. Exit: the packet pointer moves on.
.section .text.DrawFrogSongNote, "ax", @progbits
.globl DrawFrogSongNote
DrawFrogSongNote:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    addiu $a0, $sp, 0x10
    sw $ra, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x10($s1)
    addiu $s0, $sp, 0x20
    sh $zero, 0x18($sp)
    sh $v0, 0x14($sp)
    lhu $v0, 0x14($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x1C($sp)
    subu $v0, $zero, $v0
    jal RotMatrix
     sh $v0, 0x1A($sp)
    addu $a0, $s0, $zero
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    jal ApplyMatrixSV
     addu $a2, $s0, $zero
    lui $a0, %hi(frog_song_circle_matrix)
    addiu $a0, $a0, %lo(frog_song_circle_matrix)
    addu $a1, $s0, $zero
    jal ApplyMatrixSV
     addu $a2, $s0, $zero
    lhu $v0, 0x18($sp)
    lhu $v1, 0x4($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($sp)
    lhu $v0, 0x1A($sp)
    lhu $v1, 0x6($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1A($sp)
    lhu $v0, 0x1C($sp)
    lhu $v1, 0x8($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1C($sp)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801B0934
     addu $a0, $s0, $zero
    addiu $v1, $v1, -0x8
    sll $v1, $v1, 5
    addiu $v0, $zero, -0x80
    subu $v0, $v0, $v1
    lui $at, %hi(D_801BD27A)
    sb $v0, %lo(D_801BD27A)($at)
    lui $at, %hi(D_801BD279)
    sb $v0, %lo(D_801BD279)($at)
    lui $at, %hi(D_801BD278)
    sb $v0, %lo(D_801BD278)($at)
.L801B0934:
    lhu $a2, 0xC($s1)
    nop
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 18
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(frog_song_note_request)
    addiu $a0, $a0, %lo(frog_song_note_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(frog_song_packet_pointer)
    lw $a3, %lo(frog_song_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(frog_song_packet_pointer)
    sw $v0, %lo(frog_song_packet_pointer)($at)
    slti $v1, $v1, 0xC
    bne $v1, $zero, .L801B0990
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0990:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B09D0
     nop
    lhu $a0, 0x2($s1)
    lhu $v0, 0x10($s1)
    lhu $a1, 0x12($s1)
    lhu $v1, 0x14($s1)
    lhu $a2, 0x16($s1)
    addiu $a0, $a0, 0x1
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x10($s1)
    sh $v1, 0x14($s1)
    sh $a0, 0x2($s1)
.L801B09D0:
    lw $ra, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_kaeru 801B09E8 StartFrogSongNotes
# WHAT IT DOES: Turns the circle of notes to the camera and starts a note in each of 20 frames.
# HOW: Only the direction on the ground counts. The matrix turns a fixed direction into it. The angles go down by an eighth of a circle from note
#      to note.
# Entry: nothing; the running task holds the middle, the size (stepX) and the circle's size (stepY). Exit: the matrix of the circle is set.
.section .text.StartFrogSongNotes, "ax", @progbits
.globl StartFrogSongNotes
StartFrogSongNotes:
    addiu $sp, $sp, -0x50
    sw $s2, 0x48($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x4C($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    lui $v0, %hi(camera_eye)
    lh $v0, %lo(camera_eye)($v0)
    lh $v1, 0x4($s1)
    addiu $s0, $sp, 0x20
    sw $zero, 0x14($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lui $v0, %hi(D_80158D04)
    lh $v0, %lo(D_80158D04)($v0)
    lh $v1, 0x8($s1)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x18($sp)
    lui $a0, %hi(frog_song_facing)
    addiu $a0, $a0, %lo(frog_song_facing)
    addu $a1, $s0, $zero
    addiu $s0, $sp, 0x30
    jal AngleBetweenVectors
     addu $a2, $s0, $zero
    addu $a0, $v0, $zero
    lui $a1, %hi(frog_song_circle_matrix)
    addiu $a1, $a1, %lo(frog_song_circle_matrix)
    jal BuildAxisAngleMatrix
     addu $a2, $s0, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0B4C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x14
    beq $v0, $zero, .L801B0B24
     nop
    lui $a0, %hi(DrawFrogSongNote)
    addiu $a0, $a0, %lo(DrawFrogSongNote)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s2
    lwl $v1, 0x7($s1)
    lwr $v1, 0x4($s1)
    lwl $a0, 0xB($s1)
    lwr $a0, 0x8($s1)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lhu $v1, 0xC($s1)
    nop
    sh $v1, 0xC($v0)
    lhu $a0, 0x2($s1)
    ori $v1, $zero, 0x60
    sh $v1, 0x12($v0)
    ori $v1, $zero, 0x7
    andi $a0, $a0, 0x7
    subu $v1, $v1, $a0
    sll $v1, $v1, 9
    sh $v1, 0x10($v0)
    lhu $v1, 0xE($s1)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 18
    sh $v1, 0x16($v0)
    sh $v1, 0x14($v0)
.L801B0B24:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x15
    bne $v0, $zero, .L801B0B3C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0B3C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0B4C:
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_kaeru 801B0B68 SetUpFrogSong
# WHAT IT DOES: Sets Frog Song up for the target and starts its two parts.
# HOW: Ends the task it runs in. All sizes follow the size of the target's body, up to a limit.
# Entry: nothing; the target's number is set. Exit: nothing.
.section .text.SetUpFrogSong, "ax", @progbits
.globl SetUpFrogSong
SetUpFrogSong:
    addiu $sp, $sp, -0x28
    lui $a0, %hi(RunFrogSong)
    addiu $a0, $a0, %lo(RunFrogSong)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    sll $v0, $v0, 5
    lui $a0, %hi(frog_song_target)
    lw $a0, %lo(frog_song_target)($a0)
    addu $s3, $v0, $s4
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s3, 0x4
    lui $a0, %hi(frog_song_target)
    lw $a0, %lo(frog_song_target)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    addiu $s1, $v0, 0xE0
    slti $v0, $s1, 0x4F3
    bne $v0, $zero, .L801B0C50
     lui $v0, 0x91A2
    ori $s1, $zero, 0x4F2
.L801B0C50:
    ori $v0, $v0, 0xB3C5
    sll $s0, $s1, 12
    mult $s0, $v0
    lui $a0, %hi(StartFrogSongNotes)
    addiu $a0, $a0, %lo(StartFrogSongNotes)
    sll $v1, $s1, 1
    lhu $v0, 0x6($s3)
    sra $s2, $s0, 31
    sh $s1, 0xC($s3)
    sh $v1, 0xE($s3)
    sll $v0, $v0, 1
    subu $v0, $zero, $v0
    sh $v0, 0x10($s3)
    mfhi $v0
    addu $v0, $v0, $s0
    sra $v0, $v0, 8
    subu $v0, $v0, $s2
    jal StartEffectTask
     sh $v0, 0x14($s3)
    lui $v1, 0x576
    ori $v1, $v1, 0x19F1
    mult $s0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $s4
    lwl $v1, 0x7($s3)
    lwr $v1, 0x4($s3)
    lwl $a0, 0xB($s3)
    lwr $a0, 0x8($s3)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    sh $s1, 0xE($v0)
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $s2
    sh $v1, 0xC($v0)
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_kaeru 801B0D08 BeginFrogSong
# WHAT IT DOES: Starts Frog Song.
# HOW: Starts the task for the drawing memory and sends the pictures to the texture memory. Only the first of the targets counts.
# Entry: the targets as bits. Exit: the target's number is set; the table of pictures is empty.
.section .text.BeginFrogSong, "ax", @progbits
.globl BeginFrogSong
BeginFrogSong:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(FrogSongPacketBufferTask)
    addiu $a0, $a0, %lo(FrogSongPacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(frog_song_textures)
    addiu $a0, $a0, %lo(frog_song_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(frog_song_buffer_task)
    sw $v0, %lo(frog_song_buffer_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    srav $v0, $s0, $v1
.L801B0D68:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0D88
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B0D88
     nop
    lui $at, %hi(frog_song_target)
    sw $v1, %lo(frog_song_target)($at)
.L801B0D88:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0D68
     srav $v0, $s0, $v1
    lui $a0, %hi(SetUpFrogSong)
    addiu $a0, $a0, %lo(SetUpFrogSong)
    jal StartEffectTask
     nop
    lui $at, %hi(frog_song_next_picture)
    sw $zero, %lo(frog_song_next_picture)($at)
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x9B
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
