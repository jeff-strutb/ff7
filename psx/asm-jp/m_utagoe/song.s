# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_utagoe 801B0074 DrawSongNote
# WHAT IT DOES: Draws one note of the song and moves it on.
# HOW: A sprite that faces the camera. It grows for 13 frames and gets darker from frame 14 on. It goes straight on and swings up and down
#      around that way, wider and wider; the last swing is taken back before the new one is added. It ends in frame 22.
# Entry: nothing; the running task holds place and step, the last swing in place.pad, the size in valueC, how wide it swings in valueD and
#        the angle of the swing in stepD, which grows by valueB. Exit: the packet pointer moves on.
.section .text.DrawSongNote, "ax", @progbits
.globl DrawSongNote
DrawSongNote:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xE
    bne $v0, $zero, .L801B00C0
     addiu $v0, $v1, -0xE
    sll $v0, $v0, 4
    addiu $v1, $zero, -0x80
    j .L801B00C4
     subu $v1, $v1, $v0
.L801B00C0:
    ori $v1, $zero, 0x80
.L801B00C4:
    lui $s0, %hi(D_801B4834)
    addiu $s0, $s0, %lo(D_801B4834)
    lui $at, %hi(D_801B4836)
    sb $v1, %lo(D_801B4836)($at)
    lui $at, %hi(D_801B4835)
    sb $v1, %lo(D_801B4835)($at)
    sb $v1, 0x0($s0)
    lhu $a2, 0x14($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 18
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(song_packet_pointer)
    lw $a3, %lo(song_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(song_packet_pointer)
    sw $v0, %lo(song_packet_pointer)($at)
    slti $v1, $v1, 0x16
    bne $v1, $zero, .L801B0138
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0138:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0200
     nop
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lh $a0, 0x1A($s1)
    lhu $a1, 0xE($s1)
    lhu $a2, 0x10($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x6($s1)
    jal rsin
     sh $v1, 0x8($s1)
    lh $v1, 0x18($s1)
    lhu $a0, 0x1A($s1)
    mult $v1, $v0
    lhu $a1, 0x12($s1)
    lhu $v1, 0x18($s1)
    addu $a0, $a0, $a1
    sh $a0, 0x1A($s1)
    lh $a0, 0x2($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    lh $v0, 0xA($s1)
    sh $v1, 0x18($s1)
    mflo $v1
    sra $v1, $v1, 12
    subu $v1, $v1, $v0
    lhu $v0, 0x6($s1)
    slti $a0, $a0, 0xD
    sh $v1, 0xA($s1)
    subu $v0, $v0, $v1
    beq $a0, $zero, .L801B01F0
     sh $v0, 0x6($s1)
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
.L801B01F0:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0200:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_utagoe 801B0218 RunSong
# WHAT IT DOES: Runs the song: sends out the notes, darkens the stage and tells the battle of the hits.
# HOW: In frames 2 to 39 two notes a frame leave the singer for random places around the targets, each with a size and a swing of its own.
#      The stage goes a quarter dark in the first eight frames and light again in the last eight. In frame 53 every target is hit. The task
#      ends in frame 60.
# Entry: nothing; the running task holds the middle of the targets, how far the notes may land from it, and the growth of a note in valueC.
#        Exit: the stage's colour and level.
.section .text.RunSong, "ax", @progbits
.globl RunSong
RunSong:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x40
    sw $ra, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    bne $v0, $zero, .L801B05C0
     sw $s0, 0x20($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0x26
    beq $v0, $zero, .L801B04E0
     nop
    addu $s4, $zero, $zero
    lui $s6, %hi(song_singer_middle)
    addiu $s6, $s6, %lo(song_singer_middle)
    lui $s5, 0x30C3
    ori $s5, $s5, 0xC31
.L801B028C:
    lui $a0, %hi(DrawSongNote)
    addiu $a0, $a0, %lo(DrawSongNote)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    lwl $v0, 0x3($s6)
    lwr $v0, 0x0($s6)
    lwl $v1, 0x7($s6)
    lwr $v1, 0x4($s6)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    jal func_80042BE0
     sh $zero, 0xA($s2)
    lh $v1, 0xE($s3)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B02EC
     nop
    break 7
.L801B02EC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0304
     lui $at, 0x8000
    bne $v0, $at, .L801B0304
     nop
    break 6
.L801B0304:
    mfhi $v1
    lh $s1, 0x4($s3)
    lh $v0, 0xC($s3)
    addu $s1, $s1, $v1
    jal func_80042BE0
     subu $s1, $s1, $v0
    lh $v1, 0x12($s3)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0334
     nop
    break 7
.L801B0334:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B034C
     lui $at, 0x8000
    bne $v0, $at, .L801B034C
     nop
    break 6
.L801B034C:
    mfhi $v1
    lh $s0, 0x6($s3)
    lh $v0, 0x10($s3)
    subu $s0, $s0, $v1
    jal func_80042BE0
     addu $s0, $s0, $v0
    lh $v1, 0xE($s3)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B037C
     nop
    break 7
.L801B037C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0394
     lui $at, 0x8000
    bne $v0, $at, .L801B0394
     nop
    break 6
.L801B0394:
    mfhi $a1
    lh $v0, 0x0($s6)
    lh $a0, 0xC($s3)
    subu $s1, $s1, $v0
    mult $s1, $s5
    lh $v1, 0x2($s6)
    lh $v0, 0x8($s3)
    subu $s0, $s0, $v1
    sw $s1, 0x10($sp)
    sra $s1, $s1, 31
    sw $s0, 0x14($sp)
    lh $v1, 0x4($s6)
    addu $v0, $v0, $a1
    subu $v0, $v0, $a0
    subu $v0, $v0, $v1
    sw $v0, 0x18($sp)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $s1
    sh $v0, 0xC($s2)
    lw $v1, 0x14($sp)
    nop
    mult $v1, $s5
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xE($s2)
    lw $v1, 0x18($sp)
    nop
    mult $v1, $s5
    sh $zero, 0x14($s2)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x10($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B043C
     lui $a0, 0x4EC4
    addiu $v0, $v1, 0xFFF
.L801B043C:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    lh $v1, 0x14($s3)
    addiu $v0, $v0, 0x800
    mult $v1, $v0
    mflo $v1
    ori $a0, $a0, 0xEC4F
    sra $v0, $v1, 12
    mult $v0, $a0
    addiu $a0, $sp, 0x10
    sra $v1, $v1, 31
    addu $a1, $a0, $zero
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    jal func_80039EC4
     sh $v0, 0x16($s2)
    jal SquareRoot0
     addu $a0, $v0, $zero
    sra $v0, $v0, 5
    jal func_80042BE0
     sh $v0, 0x18($s2)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    addiu $s4, $s4, 0x1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xDC
    sh $v0, 0x12($s2)
    sh $v0, 0x1A($s2)
    slti $v0, $s4, 0x2
    bne $v0, $zero, .L801B028C
     nop
.L801B04E0:
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0518
     slti $v0, $v1, 0x34
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lh $v0, 0x2($s3)
    j .L801B0544
     sll $s0, $v0, 7
.L801B0518:
    bne $v0, $zero, .L801B0544
     ori $s0, $zero, 0x400
    addiu $v1, $v1, -0x34
    sll $v1, $v1, 7
    ori $v0, $zero, 0x400
    subu $v0, $v0, $v1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L801B0544
     nop
    addu $s0, $zero, $zero
.L801B0544:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x35
    bne $v1, $v0, .L801B058C
     nop
    addu $s4, $zero, $zero
    ori $s1, $zero, 0x1
.L801B055C:
    lui $v1, %hi(song_targets)
    lw $v1, %lo(song_targets)($v1)
    sllv $v0, $s1, $s4
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B057C
     nop
    jal ShowTargetHit
     addu $a0, $s4, $zero
.L801B057C:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0xA
    bne $v0, $zero, .L801B055C
     nop
.L801B058C:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B05A8
     addiu $v0, $zero, -0x1
    addu $s0, $zero, $zero
    sh $v0, 0x0($s3)
.L801B05A8:
    lui $at, %hi(stage_fade_level)
    sh $s0, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B05C0:
    lw $ra, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_utagoe 801B05EC PrepareSong
# WHAT IT DOES: Prepares the song: finds the singer and the targets.
# HOW: A task that ends at once. The notes start at the singer's middle. Their goals lie up to 2560 to each side of the middle of the
#      targets, from the ground up to a height of 2304.
# Entry: nothing. Exit: the singer's place is kept in a global.
.section .text.PrepareSong, "ax", @progbits
.globl PrepareSong
PrepareSong:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(song_singer)
    lw $a0, %lo(song_singer)($a0)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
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
    lui $a2, %hi(song_singer_middle)
    addiu $a2, $a2, %lo(song_singer_middle)
    jal GetActorBonePosition
     nop
    lui $a0, %hi(RunSong)
    addiu $a0, $a0, %lo(RunSong)
    jal StartEffectTask
     nop
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $s0, $v0, 5
    addu $s0, $s0, $v1
    lui $a0, %hi(song_targets)
    lw $a0, %lo(song_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    addiu $v0, $zero, -0x600
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0xA00
    sh $v0, 0xC($s0)
    ori $v0, $zero, 0x1400
    sh $v0, 0xE($s0)
    lhu $v0, 0x6($s0)
    ori $v1, $zero, 0xA3D
    sh $v1, 0x14($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $zero, $v0
    sll $v1, $v0, 1
    sh $v0, 0x10($s0)
    lhu $a0, 0x10($s0)
    addu $v1, $v1, $v0
    sh $v1, 0x12($s0)
    sll $a0, $a0, 1
    sh $a0, 0x10($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_utagoe 801B06EC StartSongNotes
# WHAT IT DOES: Begins the song.
# HOW: Starts the task that changes the packet buffer, loads the textures, starts the task that prepares the song and plays the sound.
# Entry: the targets as bits, the singer. Exit: both are kept in globals.
.section .text.StartSongNotes, "ax", @progbits
.globl StartSongNotes
StartSongNotes:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(SongPacketBufferTask)
    addiu $a0, $a0, %lo(SongPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(song_textures)
    addiu $a0, $a0, %lo(song_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(song_packet_buffer_task)
    sw $v0, %lo(song_packet_buffer_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(PrepareSong)
    addiu $a0, $a0, %lo(PrepareSong)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    lui $at, %hi(song_targets)
    sw $a0, %lo(song_targets)($at)
    lui $at, %hi(song_singer)
    sw $s1, %lo(song_singer)($at)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x16F
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
