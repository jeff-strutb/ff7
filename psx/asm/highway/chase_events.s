# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800AD854 FadeOutHighwaySounds
# WHAT IT DOES: lets the music and the sounds fade out.
# HOW: commands 193 and 185 of the sound program, over 240 steps down to 0.
# Entry: nothing. Exit: the sound program works on it.
.section .text.FadeOutHighwaySounds, "ax", @progbits
.globl FadeOutHighwaySounds
FadeOutHighwaySounds:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    ori $v0, $zero, 0xC1
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0xF0
    sw $ra, 0x18($sp)
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xB9
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine highway 800AD8C8 StartHighwayMusic
# WHAT IT DOES: begins the chase's music at full volume.
# HOW: commands 192 and 184 for the volumes and 16 for the song.
# Entry: nothing. Exit: the song plays.
.section .text.StartHighwayMusic, "ax", @progbits
.globl StartHighwayMusic
StartHighwayMusic:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    ori $v0, $zero, 0xC0
    sw $s1, 0x14($sp)
    ori $s1, $zero, 0x7F
    sw $ra, 0x18($sp)
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $s1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xB8
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $s1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lui $v1, %hi(chase_song)
    lw $v1, %lo(chase_song)($v1)
    ori $v0, $zero, 0x10
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $v1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine highway 800AD94C PlayHighwaySound
# WHAT IT DOES: plays a sound on one of four channels.
# HOW: commands 40 to 43. Channels 1 and 2 can be kept for some frames; until then other sounds are left out there. A
#      negative time breaks in: the channel gets the sound at once, and is kept for that time.
# Entry: sound = its number, 0 for silence, channel = 1 to 4, time = frames the channel is kept. Exit: sound_first_kept and
#      sound_second_kept.
.section .text.PlayHighwaySound, "ax", @progbits
.globl PlayHighwaySound
PlayHighwaySound:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    ori $v0, $zero, 0x1
    bne $s0, $v0, .L800AD98C
     sw $ra, 0x20($sp)
    lui $v0, %hi(sound_first_kept)
    lh $v0, %lo(sound_first_kept)($v0)
    nop
    slt $s2, $zero, $v0
.L800AD98C:
    ori $v0, $zero, 0x2
    bne $s0, $v0, .L800AD9B0
     ori $v0, $zero, 0x1
    lui $v0, %hi(sound_second_kept)
    lh $v0, %lo(sound_second_kept)($v0)
    nop
    blez $v0, .L800AD9B0
     ori $v0, $zero, 0x1
    ori $s2, $zero, 0x1
.L800AD9B0:
    bne $s0, $v0, .L800AD9E4
     nop
    bgez $s1, .L800AD9E8
     ori $v0, $zero, 0x2
    ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $s3, %lo(sound_second_value)($at)
    jal RunSoundCommand
     addu $s2, $zero, $zero
.L800AD9E4:
    ori $v0, $zero, 0x2
.L800AD9E8:
    bne $s0, $v0, .L800ADA1C
     nop
    bgez $s1, .L800ADA20
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0x29
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $s3, %lo(sound_second_value)($at)
    jal RunSoundCommand
     addu $s2, $zero, $zero
.L800ADA1C:
    ori $v0, $zero, 0x1
.L800ADA20:
    beq $s2, $v0, .L800ADAA0
     nop
    bne $s0, $v0, .L800ADA40
     ori $v0, $zero, 0x2
    ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x2
.L800ADA40:
    bne $s0, $v0, .L800ADA58
     ori $v0, $zero, 0x3
    ori $v0, $zero, 0x29
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x3
.L800ADA58:
    bne $s0, $v0, .L800ADA70
     ori $v0, $zero, 0x4
    ori $v0, $zero, 0x2A
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x4
.L800ADA70:
    bne $s0, $v0, .L800ADA88
     ori $v0, $zero, 0x40
    ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
.L800ADA88:
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $s3, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L800ADAA0:
    bne $s2, $zero, .L800ADAC8
     ori $v0, $zero, 0x1
    bne $s0, $v0, .L800ADAB8
     ori $v0, $zero, 0x2
    lui $at, %hi(sound_first_kept)
    sh $s1, %lo(sound_first_kept)($at)
.L800ADAB8:
    bne $s0, $v0, .L800ADAC8
     ori $v0, $zero, 0x1
    lui $at, %hi(sound_second_kept)
    sh $s1, %lo(sound_second_kept)($at)
.L800ADAC8:
    bne $s0, $v0, .L800ADAE4
     nop
    bgez $s1, .L800ADAE8
     ori $v0, $zero, 0x2
    subu $v0, $zero, $s1
    lui $at, %hi(sound_first_kept)
    sh $v0, %lo(sound_first_kept)($at)
.L800ADAE4:
    ori $v0, $zero, 0x2
.L800ADAE8:
    bne $s0, $v0, .L800ADB00
     nop
    bgez $s1, .L800ADB00
     subu $v0, $zero, $s1
    lui $at, %hi(sound_second_kept)
    sh $v0, %lo(sound_second_kept)($at)
.L800ADB00:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine highway 800ADB20 SetHighwaySoundPitch
# WHAT IT DOES: changes the pitch of a sound channel.
# HOW: commands 176 to 179.
# Entry: value = the pitch, channel = 1 to 4. Exit: nothing.
.section .text.SetHighwaySoundPitch, "ax", @progbits
.globl SetHighwaySoundPitch
SetHighwaySoundPitch:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x1
    bne $a1, $v0, .L800ADB3C
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0xB0
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
.L800ADB3C:
    ori $v0, $zero, 0x2
    bne $a1, $v0, .L800ADB58
     ori $v0, $zero, 0x3
    ori $v0, $zero, 0xB1
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x3
.L800ADB58:
    bne $a1, $v0, .L800ADB70
     ori $v0, $zero, 0x4
    ori $v0, $zero, 0xB2
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x4
.L800ADB70:
    bne $a1, $v0, .L800ADB80
     ori $v0, $zero, 0xB3
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
.L800ADB80:
    lui $at, %hi(sound_first_value)
    sw $a0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800ADBA0 SetHighwaySoundVolume
# WHAT IT DOES: sets how loud a sound channel is.
# HOW: commands 160 to 163.
# Entry: volume = 0 to 127, channel = 1 to 4. Exit: nothing.
.section .text.SetHighwaySoundVolume, "ax", @progbits
.globl SetHighwaySoundVolume
SetHighwaySoundVolume:
    addiu $sp, $sp, -0x18
    andi $a1, $a1, 0xFF
    ori $v0, $zero, 0x1
    bne $a1, $v0, .L800ADBC0
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0xA0
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
.L800ADBC0:
    ori $v0, $zero, 0x2
    bne $a1, $v0, .L800ADBDC
     ori $v0, $zero, 0x3
    ori $v0, $zero, 0xA1
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x3
.L800ADBDC:
    bne $a1, $v0, .L800ADBF4
     ori $v0, $zero, 0x4
    ori $v0, $zero, 0xA2
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x4
.L800ADBF4:
    bne $a1, $v0, .L800ADC04
     ori $v0, $zero, 0xA3
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
.L800ADC04:
    lui $at, %hi(sound_first_value)
    sw $a0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800ADC24 SetHighwaySoundSide
# WHAT IT DOES: sets from which side a sound channel is heard.
# HOW: commands 168 to 171.
# Entry: side = 0 to 127, 64 the middle, channel = 1 to 4. Exit: nothing.
.section .text.SetHighwaySoundSide, "ax", @progbits
.globl SetHighwaySoundSide
SetHighwaySoundSide:
    addiu $sp, $sp, -0x18
    andi $a1, $a1, 0xFF
    ori $v0, $zero, 0x1
    bne $a1, $v0, .L800ADC44
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0xA8
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
.L800ADC44:
    ori $v0, $zero, 0x2
    bne $a1, $v0, .L800ADC60
     ori $v0, $zero, 0x3
    ori $v0, $zero, 0xA9
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x3
.L800ADC60:
    bne $a1, $v0, .L800ADC78
     ori $v0, $zero, 0x4
    ori $v0, $zero, 0xAA
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x4
.L800ADC78:
    bne $a1, $v0, .L800ADC90
     sll $v0, $a0, 16
    ori $v0, $zero, 0xAB
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    sll $v0, $a0, 16
.L800ADC90:
    sra $v0, $v0, 16
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800ADCB4 AdvanceHighwayRoad
# WHAT IT DOES: moves the chase on along the road.
# HOW: adds the speed. For each piece of road that has passed, its things go and a new piece is laid ahead.
# Entry: chase_speed = the speed. Exit: chase_place, road_pieces_passed and the road.
.section .text.AdvanceHighwayRoad, "ax", @progbits
.globl AdvanceHighwayRoad
AdvanceHighwayRoad:
    lui $a0, %hi(chase_way_ridden)
    lw $a0, %lo(chase_way_ridden)($a0)
    lui $v1, %hi(chase_speed)
    lw $v1, %lo(chase_speed)($v1)
    lui $v0, %hi(piece_part_passed)
    lw $v0, %lo(piece_part_passed)($v0)
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    sw $ra, 0x1C($sp)
    addu $a0, $a0, $v1
    addu $v0, $v0, $v1
    lui $v1, %hi(road_pieces_passed)
    lw $v1, %lo(road_pieces_passed)($v1)
    sra $a1, $v0, 8
    lui $at, %hi(piece_part_passed)
    sw $v0, %lo(piece_part_passed)($at)
    andi $v0, $v0, 0xFF
    lui $at, %hi(chase_way_ridden)
    sw $a0, %lo(chase_way_ridden)($at)
    addiu $a0, $a0, 0x2300
    lui $at, %hi(pieces_this_frame)
    sw $a1, %lo(pieces_this_frame)($at)
    lui $at, %hi(piece_part_passed)
    sw $v0, %lo(piece_part_passed)($at)
    lui $at, %hi(chase_place)
    sw $a0, %lo(chase_place)($at)
    addu $v1, $v1, $a1
    lui $at, %hi(road_pieces_passed)
    sw $v1, %lo(road_pieces_passed)($at)
    blez $a1, .L800ADD58
     addu $s0, $zero, $zero
.L800ADD30:
    jal RemoveRoadThings
     addiu $s0, $s0, 0x1
    jal LayRoadPiece
     nop
    lui $v0, %hi(pieces_this_frame)
    lw $v0, %lo(pieces_this_frame)($v0)
    nop
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800ADD30
     nop
.L800ADD58:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine highway 800ADD6C RunHighwayEvents
# WHAT IT DOES: lets the next event of the chase happen when the road has come to it, and plays the chase's end.
# HOW: a list gives a place and a kind for each event: the camera's paths, the things far away, the messages, the end
#      of the enemies, the boss's coming and the last blow. The arcade's end and the story's end each count their
#      frames: the chase slows down, the sounds change, the picture fades and the chase is over.
# Entry: chase_events the list, next_chase_event the next event. Exit: what the events change.
.section .text.RunHighwayEvents, "ax", @progbits
.globl RunHighwayEvents
RunHighwayEvents:
    lui $v0, %hi(sound_first_kept)
    lh $v0, %lo(sound_first_kept)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    blez $v0, .L800ADD9C
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
    lui $at, %hi(sound_first_kept)
    sh $v0, %lo(sound_first_kept)($at)
.L800ADD9C:
    lui $v0, %hi(sound_second_kept)
    lh $v0, %lo(sound_second_kept)($v0)
    nop
    blez $v0, .L800ADDBC
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
    lui $at, %hi(sound_second_kept)
    sh $v0, %lo(sound_second_kept)($at)
.L800ADDBC:
    lui $v0, %hi(next_chase_event)
    lw $v0, %lo(next_chase_event)($v0)
    lui $v1, %hi(chase_events)
    lw $v1, %lo(chase_events)($v1)
    sll $v0, $v0, 3
    addu $a0, $v0, $v1
    lui $v0, %hi(road_pieces_passed)
    lw $v0, %lo(road_pieces_passed)($v0)
    lw $v1, 0x0($a0)
    addiu $v0, $v0, -0x2D
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800AE198
     nop
    lw $v0, 0x4($a0)
    nop
    addiu $v1, $v0, -0x5
    sltiu $v0, $v1, 0x18
    beq $v0, $zero, .L800AE180
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0070)
    addiu $at, $at, %lo(D_800A0070)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800ADE24:
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0x4
    lui $a2, 0x2
    jal StartHighwayCameraPath
     ori $a2, $a2, 0x7100
    j .L800AE180
     nop
.L800ADE40:
    ori $v0, $zero, 0x5A
    lui $at, %hi(waiting_camera_offset)
    sh $v0, %lo(waiting_camera_offset)($at)
    ori $v0, $zero, 0xB4
    lui $at, %hi(D_800BE2FA)
    sh $v0, %lo(D_800BE2FA)($at)
    lui $v0, %hi(chase_place)
    lw $v0, %lo(chase_place)($v0)
    ori $v1, $zero, 0x5
    lui $at, %hi(chase_camera_kind)
    sb $v1, %lo(chase_camera_kind)($at)
    addiu $v0, $v0, 0x29E0
    lui $at, %hi(waiting_camera_place)
    sw $v0, %lo(waiting_camera_place)($at)
    j .L800AE180
     nop
.L800ADE80:
    ori $v0, $zero, 0x5A
    lui $at, %hi(waiting_camera_offset)
    sh $v0, %lo(waiting_camera_offset)($at)
    ori $v0, $zero, 0xB4
    lui $at, %hi(D_800BE2FA)
    sh $v0, %lo(D_800BE2FA)($at)
    lui $v0, %hi(chase_place)
    lw $v0, %lo(chase_place)($v0)
    ori $v1, $zero, 0x5
    lui $at, %hi(chase_camera_kind)
    sb $v1, %lo(chase_camera_kind)($at)
    addiu $v0, $v0, 0x14F0
    lui $at, %hi(waiting_camera_place)
    sw $v0, %lo(waiting_camera_place)($at)
    j .L800AE180
     nop
.L800ADEC0:
    ori $v0, $zero, 0x1
    lui $at, %hi(chase_camera_kind)
    sb $v0, %lo(chase_camera_kind)($at)
    j .L800AE180
     nop
.L800ADED4:
    lui $at, %hi(backdrop_first_shown)
    sb $zero, %lo(backdrop_first_shown)($at)
    j .L800AE180
     nop
.L800ADEE4:
    ori $v0, $zero, 0x1
    lui $at, %hi(backdrop_first_shown)
    sb $v0, %lo(backdrop_first_shown)($at)
    j .L800AE180
     nop
.L800ADEF8:
    lui $at, %hi(backdrop_second_shown)
    sb $zero, %lo(backdrop_second_shown)($at)
    j .L800AE180
     nop
.L800ADF08:
    ori $v0, $zero, 0x1
    lui $at, %hi(backdrop_second_shown)
    sb $v0, %lo(backdrop_second_shown)($at)
    j .L800AE180
     nop
.L800ADF1C:
    lui $at, %hi(backdrop_third_shown)
    sb $zero, %lo(backdrop_third_shown)($at)
    j .L800AE180
     nop
.L800ADF2C:
    ori $v0, $zero, 0x1
    lui $at, %hi(backdrop_third_shown)
    sb $v0, %lo(backdrop_third_shown)($at)
    j .L800AE180
     nop
.L800ADF40:
    lui $at, %hi(backdrop_fourth_shown)
    sb $zero, %lo(backdrop_fourth_shown)($at)
    j .L800AE180
     nop
.L800ADF50:
    ori $v0, $zero, 0x1
    lui $at, %hi(backdrop_fourth_shown)
    sb $v0, %lo(backdrop_fourth_shown)($at)
    j .L800AE180
     nop
.L800ADF64:
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800B53A0)
    sw $v0, %lo(D_800B53A0)($at)
    lui $at, %hi(D_800B5520)
    sw $v0, %lo(D_800B5520)($at)
    lui $at, %hi(D_800B56A0)
    sw $v0, %lo(D_800B56A0)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(enemies_stopped)
    sb $v0, %lo(enemies_stopped)($at)
    j .L800AE180
     nop
.L800ADF94:
    lui $s2, %hi(sound_command)
    addiu $s2, $s2, %lo(sound_command)
    ori $s1, $zero, 0x2A
    ori $s0, $zero, 0x40
    sh $s1, 0x0($s2)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x126
    sh $s1, 0x0($s2)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $at, %hi(D_800B570C)
    sw $zero, %lo(D_800B570C)($at)
    j .L800AE180
     nop
.L800ADFF0:
    lui $v1, 0xFFFF
    ori $v1, $v1, 0x3800
    lui $v0, 0x3
    ori $v0, $v0, 0x8400
    addu $a0, $zero, $zero
    lui $at, %hi(D_800B5094)
    sw $zero, %lo(D_800B5094)($at)
    lui $at, %hi(D_800B4FC8)
    sw $v1, %lo(D_800B4FC8)($at)
    lui $at, %hi(D_800B4FCC)
    sw $v0, %lo(D_800B4FCC)($at)
    jal SendChaseRiderOnPath
     ori $a1, $zero, 0x7
    lui $s0, %hi(D_800B570C)
    addiu $s0, $s0, %lo(D_800B570C)
    lui $v1, 0x1
    ori $v1, $v1, 0xF400
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0x6
    ori $v0, $zero, 0xAA00
    ori $s1, $zero, 0x6
    lui $at, %hi(D_800B5748)
    sw $v0, %lo(D_800B5748)($at)
    lui $at, %hi(D_800B574C)
    sw $v1, %lo(D_800B574C)($at)
    jal SendChaseRiderOnPath
     sw $s1, 0x0($s0)
    lui $v1, 0xFFFF
    ori $v1, $v1, 0x4C00
    lui $v0, 0x5
    ori $v0, $v0, 0xDC00
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x8
    lui $at, %hi(D_800B5148)
    sw $v1, %lo(D_800B5148)($at)
    lui $at, %hi(D_800B514C)
    sw $v0, %lo(D_800B514C)($at)
    jal SendChaseRiderOnPath
     sw $s1, -0x600($s0)
    ori $a0, $zero, 0x2
    ori $a1, $zero, 0x4
    jal StartHighwayCameraPath
     lui $a2, 0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(player_out_of_control)
    sw $v0, %lo(player_out_of_control)($at)
    lui $at, %hi(story_end_going)
    sw $v0, %lo(story_end_going)($at)
    lui $at, %hi(chase_end_frames)
    sw $zero, %lo(chase_end_frames)($at)
    j .L800AE180
     nop
.L800AE0C0:
    lui $v0, %hi(arcade_end_going)
    lw $v0, %lo(arcade_end_going)($v0)
    nop
    bne $v0, $zero, .L800AE180
     ori $a0, $zero, 0x9
    ori $a1, $zero, 0x4
    lui $a2, 0x1
    ori $v0, $zero, 0x4A
    lui $a3, %hi(D_800B4F9C)
    addiu $a3, $a3, %lo(D_800B4F9C)
    lui $at, %hi(D_800B5094)
    sw $v0, %lo(D_800B5094)($at)
    lw $v0, 0x0($a3)
    ori $v1, $zero, 0x31
    lui $at, %hi(D_800B5208)
    sw $v1, %lo(D_800B5208)($at)
    addiu $v0, $v0, -0x1
    jal StartHighwayCameraPath
     sw $v0, 0x0($a3)
    ori $v0, $zero, 0x1
    lui $at, %hi(player_out_of_control)
    sw $v0, %lo(player_out_of_control)($at)
    lui $at, %hi(arcade_end_going)
    sw $v0, %lo(arcade_end_going)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(chase_end_frames)
    sw $zero, %lo(chase_end_frames)($at)
    lui $at, %hi(chase_message)
    sb $v0, %lo(chase_message)($at)
    j .L800AE180
     nop
.L800AE13C:
    ori $v0, $zero, 0x1
    lui $at, %hi(chase_message)
    sb $v0, %lo(chase_message)($at)
    j .L800AE180
     nop
.L800AE150:
    ori $v0, $zero, 0x3
    lui $at, %hi(chase_message)
    sb $v0, %lo(chase_message)($at)
    j .L800AE180
     nop
.L800AE164:
    lui $at, %hi(chase_message)
    sb $zero, %lo(chase_message)($at)
    j .L800AE180
     nop
.L800AE174:
    ori $v0, $zero, 0x6
    lui $at, %hi(D_800B4F8C)
    sw $v0, %lo(D_800B4F8C)($at)
.L800AE180:
    lui $v0, %hi(next_chase_event)
    lw $v0, %lo(next_chase_event)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(next_chase_event)
    sw $v0, %lo(next_chase_event)($at)
.L800AE198:
    lui $v0, %hi(arcade_end_going)
    lw $v0, %lo(arcade_end_going)($v0)
    nop
    beq $v0, $zero, .L800AE414
     nop
    lui $v0, %hi(chase_end_frames)
    lw $v0, %lo(chase_end_frames)($v0)
    nop
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L800AE1FC
     nop
    lui $v0, %hi(chase_speed)
    lw $v0, %lo(chase_speed)($v0)
    nop
    blez $v0, .L800AE1E0
     addiu $v0, $v0, -0xA
    lui $at, %hi(chase_speed)
    sw $v0, %lo(chase_speed)($at)
.L800AE1E0:
    lui $v0, %hi(chase_speed)
    lw $v0, %lo(chase_speed)($v0)
    nop
    bgez $v0, .L800AE1FC
     nop
    lui $at, %hi(chase_speed)
    sw $zero, %lo(chase_speed)($at)
.L800AE1FC:
    lui $v1, %hi(chase_end_frames)
    lw $v1, %lo(chase_end_frames)($v1)
    ori $v0, $zero, 0x109
    bne $v1, $v0, .L800AE268
     ori $v0, $zero, 0x5
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    ori $v0, $zero, 0xC1
    ori $s0, $zero, 0xF0
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xB9
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v1, %hi(chase_end_frames)
    lw $v1, %lo(chase_end_frames)($v1)
    ori $v0, $zero, 0x5
.L800AE268:
    bne $v1, $v0, .L800AE340
     ori $v0, $zero, 0xA2
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    ori $s0, $zero, 0x7F
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     ori $s2, $zero, 0x40
    ori $v0, $zero, 0xA3
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     ori $s0, $zero, 0x1
    ori $v0, $zero, 0xB2
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xB3
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     ori $s0, $zero, 0x241
    ori $v0, $zero, 0x2A
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s2, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $s0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x2B
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s2, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $s0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $a0, %hi(D_800B4FAC)
    addiu $a0, $a0, %lo(D_800B4FAC)
    lw $v0, 0x0($a0)
    lui $v1, %hi(D_800B512C)
    lw $v1, %lo(D_800B512C)($v1)
    addiu $v0, $v0, -0x2800
    addiu $v1, $v1, 0x6400
    sw $v0, 0x0($a0)
    lui $at, %hi(D_800B512C)
    sw $v1, %lo(D_800B512C)($at)
.L800AE340:
    lui $v1, %hi(chase_end_frames)
    lw $v1, %lo(chase_end_frames)($v1)
    ori $v0, $zero, 0x19
    bne $v1, $v0, .L800AE3DC
     ori $v0, $zero, 0x14A
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    ori $v0, $zero, 0x2A
    ori $s1, $zero, 0x40
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $s1, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x2B
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $s1, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xA2
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xA3
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lui $v1, %hi(chase_end_frames)
    lw $v1, %lo(chase_end_frames)($v1)
    ori $v0, $zero, 0x14A
.L800AE3DC:
    bne $v1, $v0, .L800AE3F4
     ori $v0, $zero, 0x190
    ori $v0, $zero, 0x2
    lui $at, %hi(chase_fade)
    sb $v0, %lo(chase_fade)($at)
    ori $v0, $zero, 0x190
.L800AE3F4:
    bne $v1, $v0, .L800AE40C
     addiu $v0, $v1, 0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(chase_over)
    sb $v0, %lo(chase_over)($at)
    addiu $v0, $v1, 0x1
.L800AE40C:
    lui $at, %hi(chase_end_frames)
    sw $v0, %lo(chase_end_frames)($at)
.L800AE414:
    lui $v0, %hi(story_end_going)
    lw $v0, %lo(story_end_going)($v0)
    nop
    beq $v0, $zero, .L800AE698
     nop
    lui $v0, %hi(chase_end_frames)
    lw $v0, %lo(chase_end_frames)($v0)
    nop
    slti $v0, $v0, 0xDD
    bne $v0, $zero, .L800AE458
     nop
    lui $v1, %hi(D_800B5838)
    addiu $v1, $v1, %lo(D_800B5838)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($v1)
.L800AE458:
    lui $v0, %hi(chase_end_frames)
    lw $v0, %lo(chase_end_frames)($v0)
    nop
    slti $v0, $v0, 0xB5
    bne $v0, $zero, .L800AE4A8
     nop
    lui $v0, %hi(chase_speed)
    lw $v0, %lo(chase_speed)($v0)
    nop
    blez $v0, .L800AE48C
     addiu $v0, $v0, -0x3
    lui $at, %hi(chase_speed)
    sw $v0, %lo(chase_speed)($at)
.L800AE48C:
    lui $v0, %hi(chase_speed)
    lw $v0, %lo(chase_speed)($v0)
    nop
    bgez $v0, .L800AE4A8
     nop
    lui $at, %hi(chase_speed)
    sw $zero, %lo(chase_speed)($at)
.L800AE4A8:
    lui $v1, %hi(chase_end_frames)
    lw $v1, %lo(chase_end_frames)($v1)
    ori $v0, $zero, 0x13B
    bne $v1, $v0, .L800AE514
     ori $v0, $zero, 0xB8
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    ori $v0, $zero, 0xC1
    ori $s0, $zero, 0xF0
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xB9
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v1, %hi(chase_end_frames)
    lw $v1, %lo(chase_end_frames)($v1)
    ori $v0, $zero, 0xB8
.L800AE514:
    bne $v1, $v0, .L800AE5C4
     ori $v0, $zero, 0xA2
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    ori $s0, $zero, 0x7F
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     ori $s2, $zero, 0x40
    ori $v0, $zero, 0xA3
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     ori $s0, $zero, 0x1
    ori $v0, $zero, 0xB2
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xB3
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     ori $s0, $zero, 0x241
    ori $v0, $zero, 0x2A
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s2, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $s0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x2B
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s2, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $s0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L800AE5C4:
    lui $v1, %hi(chase_end_frames)
    lw $v1, %lo(chase_end_frames)($v1)
    ori $v0, $zero, 0xCB
    bne $v1, $v0, .L800AE660
     ori $v0, $zero, 0x17C
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    ori $v0, $zero, 0x2A
    ori $s1, $zero, 0x40
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $s1, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x2B
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $s1, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xA2
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xA3
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lui $v1, %hi(chase_end_frames)
    lw $v1, %lo(chase_end_frames)($v1)
    ori $v0, $zero, 0x17C
.L800AE660:
    bne $v1, $v0, .L800AE678
     ori $v0, $zero, 0x1C2
    ori $v0, $zero, 0x2
    lui $at, %hi(chase_fade)
    sb $v0, %lo(chase_fade)($at)
    ori $v0, $zero, 0x1C2
.L800AE678:
    bne $v1, $v0, .L800AE690
     addiu $v0, $v1, 0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(chase_over)
    sb $v0, %lo(chase_over)($at)
    addiu $v0, $v1, 0x1
.L800AE690:
    lui $at, %hi(chase_end_frames)
    sw $v0, %lo(chase_end_frames)($at)
.L800AE698:
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @table highway 800A0070 D_800A0070
.section .rodata.D_800A0070, "a", @progbits
.globl D_800A0070
D_800A0070:
    .word .L800ADE40
    .word .L800ADEC0
    .word .L800AE180
    .word .L800ADF64
    .word .L800AE180
    .word .L800ADEE4
    .word .L800ADED4
    .word .L800ADF08
    .word .L800ADEF8
    .word .L800ADF94
    .word .L800AE180
    .word .L800ADF2C
    .word .L800ADF1C
    .word .L800ADE24
    .word .L800ADE80
    .word .L800ADFF0
    .word .L800AE0C0
    .word .L800AE13C
    .word .L800AE150
    .word .L800AE164
    .word .L800ADF50
    .word .L800ADF40
    .word .L800AE180
    .word .L800AE174

# @routine highway 800AE6B4 FadeChasePicture
# WHAT IT DOES: fades the picture in or out.
# HOW: a see-through polygon over the whole screen whose grey changes by 4 in a frame. An empty polygon with a texture
#      goes with it for its drawing mode.
# Entry: frame = the frame, step = 1 begin with the grey at 252, 2 begin with it at 0, 3 it sinks, 4 it rises to 255.
# Exit: the next step, 0 when the grey has sunk to 0.
.section .text.FadeChasePicture, "ax", @progbits
.globl FadeChasePicture
FadeChasePicture:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    sw $s5, 0x24($sp)
    addu $s5, $a1, $zero
    andi $v1, $s5, 0xFF
    ori $v0, $zero, 0x2
    sw $ra, 0x28($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $v1, $v0, .L800AE730
     sw $s0, 0x10($sp)
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800AE704
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800AE720
     ori $v0, $zero, 0xFC
    j .L800AE798
     nop
.L800AE704:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800AE740
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L800AE774
     nop
    j .L800AE798
     nop
.L800AE720:
    lui $at, %hi(chase_fade_level)
    sb $v0, %lo(chase_fade_level)($at)
    j .L800AE798
     ori $s5, $zero, 0x3
.L800AE730:
    lui $at, %hi(chase_fade_level)
    sb $zero, %lo(chase_fade_level)($at)
    j .L800AE798
     ori $s5, $zero, 0x4
.L800AE740:
    lui $v0, %hi(chase_fade_level)
    lbu $v0, %lo(chase_fade_level)($v0)
    nop
    addiu $v0, $v0, 0xFC
    lui $at, %hi(chase_fade_level)
    sb $v0, %lo(chase_fade_level)($at)
    lui $v0, %hi(chase_fade_level)
    lbu $v0, %lo(chase_fade_level)($v0)
    nop
    bne $v0, $zero, .L800AE798
     nop
    j .L800AE798
     addu $s5, $zero, $zero
.L800AE774:
    lui $v1, %hi(chase_fade_level)
    lbu $v1, %lo(chase_fade_level)($v1)
    nop
    sltiu $v0, $v1, 0xF0
    bne $v0, $zero, .L800AE790
     addiu $v0, $v1, 0x4
    ori $v0, $zero, 0xFF
.L800AE790:
    lui $at, %hi(chase_fade_level)
    sb $v0, %lo(chase_fade_level)($at)
.L800AE798:
    lw $s1, 0x5094($s4)
    lui $v0, %hi(chase_fade_level)
    lbu $v0, %lo(chase_fade_level)($v0)
    lw $s0, 0x509C($s4)
    sb $v0, 0x4($s1)
    lui $v0, %hi(chase_fade_level)
    lbu $v0, %lo(chase_fade_level)($v0)
    nop
    sb $v0, 0x5($s1)
    lui $v0, %hi(chase_fade_level)
    lbu $v0, %lo(chase_fade_level)($v0)
    nop
    sb $v0, 0x6($s1)
    lui $v0, %hi(chase_fade_level)
    lbu $v0, %lo(chase_fade_level)($v0)
    nop
    sb $v0, 0xC($s1)
    lui $v0, %hi(chase_fade_level)
    lbu $v0, %lo(chase_fade_level)($v0)
    nop
    sb $v0, 0xD($s1)
    lui $v0, %hi(chase_fade_level)
    lbu $v0, %lo(chase_fade_level)($v0)
    nop
    sb $v0, 0xE($s1)
    lui $v0, %hi(chase_fade_level)
    lbu $v0, %lo(chase_fade_level)($v0)
    ori $a1, $zero, 0x1
    sb $v0, 0x14($s1)
    lui $v0, %hi(chase_fade_level)
    lbu $v0, %lo(chase_fade_level)($v0)
    lui $s2, 0xFF
    sb $v0, 0x15($s1)
    lui $v0, %hi(chase_fade_level)
    lbu $v0, %lo(chase_fade_level)($v0)
    ori $s2, $s2, 0xFFFF
    sb $v0, 0x16($s1)
    lui $v0, %hi(chase_fade_level)
    lbu $v0, %lo(chase_fade_level)($v0)
    ori $a2, $zero, 0x140
    sb $v0, 0x1C($s1)
    lui $v0, %hi(chase_fade_level)
    lbu $v0, %lo(chase_fade_level)($v0)
    addu $a0, $s1, $zero
    sh $zero, 0x8($s1)
    sh $zero, 0xA($s1)
    sh $a2, 0x10($s1)
    sh $zero, 0x12($s1)
    sh $zero, 0x18($s1)
    sh $a2, 0x20($s1)
    sb $v0, 0x1D($s1)
    lui $v1, %hi(chase_fade_level)
    lbu $v1, %lo(chase_fade_level)($v1)
    ori $v0, $zero, 0xF0
    sh $v0, 0x1A($s1)
    sh $v0, 0x22($s1)
    jal SetSemiTrans
     sb $v1, 0x1E($s1)
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x2
    lui $s3, 0xFF00
    ori $a2, $zero, 0x140
    ori $a3, $zero, 0xE0
    lw $v1, 0x0($s1)
    lw $v0, 0x74($s4)
    and $v1, $v1, $s3
    and $v0, $v0, $s2
    or $v1, $v1, $v0
    sw $v1, 0x0($s1)
    and $v1, $s1, $s2
    lw $v0, 0x74($s4)
    addiu $s1, $s1, 0x24
    and $v0, $v0, $s3
    or $v0, $v0, $v1
    sw $v0, 0x74($s4)
    sh $zero, 0x8($s0)
    sh $zero, 0xA($s0)
    sh $zero, 0x10($s0)
    sh $zero, 0x12($s0)
    sh $zero, 0x18($s0)
    sh $zero, 0x1A($s0)
    sh $zero, 0x20($s0)
    sh $zero, 0x22($s0)
    sb $zero, 0x4($s0)
    sb $zero, 0x5($s0)
    sb $zero, 0x6($s0)
    sb $zero, 0xC($s0)
    sb $zero, 0xD($s0)
    sb $zero, 0x14($s0)
    sb $zero, 0x15($s0)
    sb $zero, 0x1C($s0)
    sb $zero, 0x1D($s0)
    sb $zero, 0x24($s0)
    jal GetTPage
     sb $zero, 0x25($s0)
    ori $a0, $zero, 0x10
    ori $a1, $zero, 0x1E4
    jal GetClut
     sh $v0, 0x16($s0)
    sh $v0, 0xE($s0)
    andi $v0, $s5, 0xFF
    lw $a0, 0x0($s0)
    lw $v1, 0x74($s4)
    and $a0, $a0, $s3
    and $v1, $v1, $s2
    or $a0, $a0, $v1
    and $s2, $s0, $s2
    sw $a0, 0x0($s0)
    lw $v1, 0x74($s4)
    addiu $s0, $s0, 0x28
    sw $s0, 0x509C($s4)
    sw $s1, 0x5094($s4)
    and $v1, $v1, $s3
    or $v1, $v1, $s2
    sw $v1, 0x74($s4)
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
