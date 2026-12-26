# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine chocobo 800AC554 RunResultScreen
# WHAT IT DOES: shows the result of a race until the player leaves, and gives out the prize.
# HOW: finds the card of the first two racers. The cards turn over after 10 frames and back after 110; after 115 they show
#      their prizes, and if a ticket lies on the winning card the number of its prize goes into the entry record. When the
#      player has raced and lost, all cards go to their first side after 30. From frame 160 on it can be left.
# Entry: nothing. Exit: nothing; the prize and the player's place are in the entry record.
.section .text.RunResultScreen, "ax", @progbits
.globl RunResultScreen
RunResultScreen:
    addiu $sp, $sp, -0x58
    addiu $v0, $zero, -0x1
    sw $s0, 0x30($sp)
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    lui $at, %hi(chosen_card_is_shown)
    sw $v0, %lo(chosen_card_is_shown)($at)
    addiu $v0, $zero, 0xC1
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $zero, 0x28($sp)
    sh $v0, 0x0($s0)
    addiu $v0, $zero, 0x1E
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     addu $s1, $zero, $zero
    lui $a0, %hi(both_pictures_area)
    addiu $a0, $a0, %lo(both_pictures_area)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal ClearImage
     addu $a3, $zero, $zero
    jal StopRaceSounds
     nop
    addiu $v0, $zero, -0x10
    lui $at, %hi(screen_darkness_step)
    sw $v0, %lo(screen_darkness_step)($at)
    addiu $v0, $zero, 0xFF
    lui $at, %hi(screen_darkness)
    sw $v0, %lo(screen_darkness)($at)
    addiu $v0, $zero, 0x10
    sh $v0, 0x0($s0)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    addiu $a2, $zero, 0x1
    addiu $a1, $zero, 0x2
    lui $a0, %hi(racers)
    addiu $a0, $a0, %lo(racers)
.L800AC61C:
    lh $v0, 0x70($a0)
    nop
    bne $v0, $a2, .L800AC63C
     nop
    sw $s1, 0x10($sp)
    lw $t8, 0x10($sp)
    nop
    sw $t8, 0x20($sp)
.L800AC63C:
    bne $v0, $a1, .L800AC648
     nop
    sw $s1, 0x18($sp)
.L800AC648:
    lh $v1, 0x114($a0)
    nop
    bne $v1, $a2, .L800AC668
     addiu $v0, $s1, 0x1
    sw $v0, 0x10($sp)
    lw $t9, 0x10($sp)
    nop
    sw $t9, 0x20($sp)
.L800AC668:
    bne $v1, $a1, .L800AC674
     nop
    sw $v0, 0x18($sp)
.L800AC674:
    lh $v1, 0x1B8($a0)
    nop
    bne $v1, $a2, .L800AC694
     addiu $v0, $s1, 0x2
    sw $v0, 0x10($sp)
    lw $t8, 0x10($sp)
    nop
    sw $t8, 0x20($sp)
.L800AC694:
    bne $v1, $a1, .L800AC6A0
     nop
    sw $v0, 0x18($sp)
.L800AC6A0:
    addiu $s1, $s1, 0x3
    slti $v0, $s1, 0x6
    bne $v0, $zero, .L800AC61C
     addiu $a0, $a0, 0x1EC
    lw $t9, 0x18($sp)
    lw $t8, 0x10($sp)
    nop
    slt $v0, $t9, $t8
    beq $v0, $zero, .L800AC6D8
     addu $s1, $zero, $zero
    lw $s1, 0x10($sp)
    sw $t9, 0x10($sp)
    sw $s1, 0x18($sp)
    addu $s1, $zero, $zero
.L800AC6D8:
    lui $v1, %hi(betting_pairs)
    addiu $v1, $v1, %lo(betting_pairs)
    addu $a0, $v1, $zero
.L800AC6E4:
    lh $v0, 0x0($a0)
    lw $t8, 0x10($sp)
    nop
    bne $t8, $v0, .L800AC70C
     nop
    lh $v0, 0x2($v1)
    lw $t9, 0x18($sp)
    nop
    beq $t9, $v0, .L800AC79C
     addiu $v0, $zero, 0x10
.L800AC70C:
    lh $v0, 0x8($a0)
    lw $t8, 0x10($sp)
    nop
    bne $t8, $v0, .L800AC734
     addiu $s1, $s1, 0x1
    lh $v0, 0xA($v1)
    lw $t9, 0x18($sp)
    nop
    beq $t9, $v0, .L800AC79C
     addiu $v0, $zero, 0x10
.L800AC734:
    lh $v0, 0x10($a0)
    lw $t8, 0x10($sp)
    nop
    bne $t8, $v0, .L800AC75C
     addiu $s1, $s1, 0x1
    lh $v0, 0x12($v1)
    lw $t9, 0x18($sp)
    nop
    beq $t9, $v0, .L800AC79C
     addiu $v0, $zero, 0x10
.L800AC75C:
    lh $v0, 0x18($a0)
    lw $t8, 0x10($sp)
    nop
    bne $t8, $v0, .L800AC784
     addiu $s1, $s1, 0x1
    lh $v0, 0x1A($v1)
    lw $t9, 0x18($sp)
    nop
    beq $t9, $v0, .L800AC79C
     addiu $v0, $zero, 0x10
.L800AC784:
    addiu $a0, $a0, 0x20
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L800AC6E4
     addiu $v1, $v1, 0x20
    addiu $v0, $zero, 0x10
.L800AC79C:
    bne $s1, $v0, .L800AC7A8
     nop
    addu $s1, $zero, $zero
.L800AC7A8:
    lui $s5, %hi(race_frame)
    addiu $s5, $s5, %lo(race_frame)
    sll $v0, $s1, 3
    lui $v1, %hi(betting_pairs)
    addiu $v1, $v1, %lo(betting_pairs)
    addu $v0, $v0, $v1
    lh $v1, 0x4($v0)
    lh $v0, 0x6($v0)
    lui $s6, %hi(course_packet_count)
    addiu $s6, $s6, %lo(course_packet_count)
    lui $at, %hi(chosen_card_column)
    sw $v1, %lo(chosen_card_column)($at)
    lui $at, %hi(chosen_card_row)
    sw $v0, %lo(chosen_card_row)($at)
.L800AC7E0:
    lui $a0, %hi(race_frame_buffers)
    addiu $a0, $a0, %lo(race_frame_buffers)
    lui $v0, %hi(picture_number)
    lbu $v0, %lo(picture_number)($v0)
    lw $v1, 0x0($s5)
    xori $v0, $v0, 0x1
    lui $at, %hi(picture_number)
    sb $v0, %lo(picture_number)($at)
    bne $v1, $a0, .L800AC814
     addiu $a1, $zero, 0x1000
    lui $v0, 0x1
    ori $v0, $v0, 0xEAE0
    addu $a0, $a0, $v0
.L800AC814:
    jal ClearOTagR
     sw $a0, 0x0($s5)
    lw $a0, 0x0($s5)
    addiu $a1, $zero, 0x1
    jal ClearOTagR
     addiu $a0, $a0, 0x4000
    lw $a0, 0x0($s5)
    jal DrawListSet
     addiu $a0, $a0, 0x4000
    lui $v0, %hi(picture_number)
    lbu $v0, %lo(picture_number)($v0)
    lui $a0, %hi(window_packet_buffers)
    addiu $a0, $a0, %lo(window_packet_buffers)
    beq $v0, $zero, .L800AC858
     nop
    lui $a0, %hi(window_second_packets)
    addiu $a0, $a0, %lo(window_second_packets)
.L800AC858:
    jal PacketPlaceSet
     addu $s1, $zero, $zero
    lui $v0, %hi(race_frame)
    lw $v0, %lo(race_frame)($v0)
    lui $fp, %hi(result_line_heights)
    addiu $fp, $fp, %lo(result_line_heights)
    lui $at, %hi(course_packet_count)
    sw $zero, %lo(course_packet_count)($at)
    lui $at, %hi(model_frame)
    sw $v0, %lo(model_frame)($at)
    jal TurnBettingCards
     addu $a0, $zero, $zero
.L800AC888:
    addu $s4, $zero, $zero
    addu $s3, $fp, $zero
    lui $s2, %hi(D_800B7654)
    addiu $s2, $s2, %lo(D_800B7654)
    lui $s0, %hi(racers)
    addiu $s0, $s0, %lo(racers)
.L800AC8A0:
    lh $v0, 0x70($s0)
    addiu $s7, $s1, 0x1
    bne $v0, $s7, .L800ACA60
     addu $a0, $s2, $zero
    addiu $a1, $zero, 0x7
    lw $a3, 0x0($s3)
    jal DrawRaceText
     addiu $a2, $zero, 0xDC
    lui $a0, 0x2E80
    lw $v0, 0x0($s6)
    ori $a0, $a0, 0x8080
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($s5)
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    addiu $v0, $zero, 0x12A
    sh $v0, 0x4028($v1)
    sh $v0, 0x4018($v1)
    addiu $v0, $zero, 0x13A
    sw $a0, 0x4014($v1)
    sh $v0, 0x4030($v1)
    sh $v0, 0x4020($v1)
    lhu $v0, 0x0($s3)
    nop
    sh $v0, 0x4022($v1)
    sh $v0, 0x401A($v1)
    lw $v0, 0x0($s3)
    nop
    addiu $v0, $v0, 0x10
    sh $v0, 0x4032($v1)
    sh $v0, 0x402A($v1)
    lh $v0, 0x92($s0)
    addiu $a2, $zero, 0x280
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x30
    sb $v0, 0x402C($v1)
    sb $v0, 0x401C($v1)
    lh $a1, 0x92($s0)
    lw $v1, 0x0($s6)
    sll $a1, $a1, 4
    addiu $a1, $a1, 0x40
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s5)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    sb $a1, 0x4034($v1)
    sb $a1, 0x4024($v1)
    lw $v1, 0x0($s6)
    addiu $a3, $zero, 0x100
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s5)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    addiu $v0, $zero, 0x58
    sb $v0, 0x4025($v1)
    sb $v0, 0x401D($v1)
    lw $v1, 0x0($s6)
    addu $a0, $zero, $zero
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s5)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    addiu $v0, $zero, 0x68
    sb $v0, 0x4035($v1)
    sb $v0, 0x402D($v1)
    lw $v1, 0x0($s6)
    addu $a1, $zero, $zero
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s5)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    addiu $v0, $zero, 0x7A24
    jal GetTPage
     sh $v0, 0x401E($v1)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lw $a0, 0x0($s6)
    lui $a3, 0xFF00
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    lw $a0, 0x0($s5)
    sll $v1, $v1, 3
    addu $a0, $a0, $v1
    sh $v0, 0x4026($a0)
    addiu $v0, $zero, 0x9
    sb $v0, 0x4013($a0)
    lw $t0, 0x0($s6)
    lw $a1, 0x0($s5)
    sll $a0, $t0, 2
    addu $a0, $a0, $t0
    sll $a0, $a0, 3
    addu $a2, $a0, $a1
    addiu $a0, $a0, 0x4010
    addu $a0, $a1, $a0
    and $a0, $a0, $t1
    lw $v1, 0x4010($a2)
    lw $v0, 0x3E80($a1)
    and $v1, $v1, $a3
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x4010($a2)
    lw $v0, 0x3E80($a1)
    addiu $t0, $t0, 0x1
    and $v0, $v0, $a3
    or $v0, $v0, $a0
    sw $v0, 0x3E80($a1)
    sw $t0, 0x0($s6)
.L800ACA60:
    addiu $s2, $s2, 0xA4
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x6
    bne $v0, $zero, .L800AC8A0
     addiu $s0, $s0, 0xA4
    addu $s1, $s7, $zero
    slti $v0, $s1, 0x6
    bne $v0, $zero, .L800AC888
     addiu $fp, $fp, 0x4
    lw $t8, 0x28($sp)
    addiu $v0, $zero, 0xA
    bne $t8, $v0, .L800ACB74
     addiu $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    addiu $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    addiu $v0, $zero, 0x84
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    addu $a3, $zero, $zero
    lui $a2, %hi(betting_cards)
    addiu $a2, $a2, %lo(betting_cards)
.L800ACAC8:
    sll $a1, $a3, 3
    addu $a0, $a1, $a2
    lbu $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L800ACAE4
     addiu $v1, $zero, 0x2
    addiu $v1, $zero, 0x1
.L800ACAE4:
    addiu $v0, $a1, 0x18
    sb $v1, 0x5($a0)
    addu $a0, $v0, $a2
    lbu $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L800ACB04
     addiu $v1, $zero, 0x2
    addiu $v1, $zero, 0x1
.L800ACB04:
    addiu $v0, $a1, 0x30
    sb $v1, 0x5($a0)
    addu $a0, $v0, $a2
    lbu $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L800ACB24
     addiu $v1, $zero, 0x2
    addiu $v1, $zero, 0x1
.L800ACB24:
    addiu $v0, $a1, 0x48
    sb $v1, 0x5($a0)
    addu $a0, $v0, $a2
    lbu $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L800ACB44
     addiu $v1, $zero, 0x2
    addiu $v1, $zero, 0x1
.L800ACB44:
    addiu $v0, $a1, 0x60
    sb $v1, 0x5($a0)
    addu $a0, $v0, $a2
    lbu $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L800ACB64
     addiu $v1, $zero, 0x2
    addiu $v1, $zero, 0x1
.L800ACB64:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x3
    bne $v0, $zero, .L800ACAC8
     sb $v1, 0x5($a0)
.L800ACB74:
    lw $t9, 0x28($sp)
    addiu $v0, $zero, 0x1E
    bne $t9, $v0, .L800ACC14
     addiu $v0, $zero, 0x6E
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800ACC14
     addiu $v0, $zero, 0x6E
    lui $v0, %hi(D_800B765E)
    lh $v0, %lo(D_800B765E)($v0)
    lw $t8, 0x20($sp)
    nop
    beq $t8, $v0, .L800ACC14
     addiu $v0, $zero, 0x6E
    addu $t2, $zero, $zero
    lui $t1, %hi(betting_cards)
    addiu $t1, $t1, %lo(betting_cards)
    addiu $t0, $zero, 0x1
    sll $v0, $t2, 3
.L800ACBC4:
    addu $a2, $v0, $t1
    addiu $a3, $v0, 0x18
    addu $a1, $a3, $t1
    addiu $a3, $v0, 0x30
    addu $a0, $a3, $t1
    addiu $a3, $v0, 0x48
    addu $v1, $a3, $t1
    addiu $a3, $v0, 0x60
    addu $v0, $a3, $t1
    sb $t0, 0x5($a2)
    sb $t0, 0x5($a1)
    sb $t0, 0x5($a0)
    sb $t0, 0x5($v1)
    sb $t0, 0x5($v0)
    addiu $t2, $t2, 0x1
    slti $v0, $t2, 0x3
    bne $v0, $zero, .L800ACBC4
     sll $v0, $t2, 3
    lw $t9, 0x28($sp)
    addiu $v0, $zero, 0x6E
.L800ACC14:
    bne $t9, $v0, .L800ACCD4
     nop
    addu $a3, $zero, $zero
    lui $a2, %hi(betting_cards)
    addiu $a2, $a2, %lo(betting_cards)
.L800ACC28:
    sll $a1, $a3, 3
    addu $a0, $a1, $a2
    lbu $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L800ACC44
     addiu $v1, $zero, 0x2
    addiu $v1, $zero, 0x1
.L800ACC44:
    addiu $v0, $a1, 0x18
    sb $v1, 0x5($a0)
    addu $a0, $v0, $a2
    lbu $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L800ACC64
     addiu $v1, $zero, 0x2
    addiu $v1, $zero, 0x1
.L800ACC64:
    addiu $v0, $a1, 0x30
    sb $v1, 0x5($a0)
    addu $a0, $v0, $a2
    lbu $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L800ACC84
     addiu $v1, $zero, 0x2
    addiu $v1, $zero, 0x1
.L800ACC84:
    addiu $v0, $a1, 0x48
    sb $v1, 0x5($a0)
    addu $a0, $v0, $a2
    lbu $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L800ACCA4
     addiu $v1, $zero, 0x2
    addiu $v1, $zero, 0x1
.L800ACCA4:
    addiu $v0, $a1, 0x60
    sb $v1, 0x5($a0)
    addu $a0, $v0, $a2
    lbu $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L800ACCC4
     addiu $v1, $zero, 0x2
    addiu $v1, $zero, 0x1
.L800ACCC4:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x3
    bne $v0, $zero, .L800ACC28
     sb $v1, 0x5($a0)
.L800ACCD4:
    lw $t8, 0x28($sp)
    addiu $v0, $zero, 0x73
    bne $t8, $v0, .L800ACD9C
     addu $t2, $zero, $zero
    lui $t1, %hi(betting_cards)
    addiu $t1, $t1, %lo(betting_cards)
    addiu $t0, $zero, 0xFF
    sll $v0, $t2, 3
.L800ACCF4:
    addu $a2, $v0, $t1
    addiu $a3, $v0, 0x18
    addu $a1, $a3, $t1
    addiu $a3, $v0, 0x30
    addu $a0, $a3, $t1
    addiu $a3, $v0, 0x48
    addu $v1, $a3, $t1
    addiu $a3, $v0, 0x60
    addu $v0, $a3, $t1
    sb $t0, 0x3($a2)
    sb $t0, 0x3($a1)
    sb $t0, 0x3($a0)
    sb $t0, 0x3($v1)
    sb $t0, 0x3($v0)
    addiu $t2, $t2, 0x1
    slti $v0, $t2, 0x3
    bne $v0, $zero, .L800ACCF4
     sll $v0, $t2, 3
    lui $v1, %hi(chosen_card_column)
    lw $v1, %lo(chosen_card_column)($v1)
    lui $a0, %hi(chosen_card_row)
    lw $a0, %lo(chosen_card_row)($a0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $v1, %hi(betting_cards)
    addiu $v1, $v1, %lo(betting_cards)
    addu $v1, $v0, $v1
    lbu $v0, 0x4($v1)
    nop
    beq $v0, $zero, .L800ACD84
     nop
    lbu $v0, 0x6($v1)
    lui $at, %hi(D_8009D4A4)
    sb $v0, %lo(D_8009D4A4)($at)
.L800ACD84:
    lui $v0, %hi(D_800B763C)
    lbu $v0, %lo(D_800B763C)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_8009D4A1)
    sb $v0, %lo(D_8009D4A1)($at)
.L800ACD9C:
    lui $a0, %hi(race_frames)
    addiu $a0, $a0, %lo(race_frames)
    lw $t9, 0x28($sp)
    lui $a1, %hi(chosen_card_blink)
    addiu $a1, $a1, %lo(chosen_card_blink)
    addiu $t9, $t9, 0x1
    sw $t9, 0x28($sp)
    lw $v0, 0x0($a0)
    lw $v1, 0x0($a1)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, 0x2
    sw $v0, 0x0($a0)
    jal PadReadBoth
     sw $v1, 0x0($a1)
    lui $v1, %hi(race_buttons_before)
    lw $v1, %lo(race_buttons_before)($v1)
    lui $at, %hi(race_buttons)
    sw $v0, %lo(race_buttons)($at)
    beq $v0, $v1, .L800ACE10
     andi $v0, $v0, 0x8F0
    beq $v0, $zero, .L800ACE10
     nop
    lw $t8, 0x28($sp)
    nop
    slti $v0, $t8, 0xA0
    bne $v0, $zero, .L800ACE10
     addiu $v0, $zero, 0x10
    lui $at, %hi(screen_darkness_step)
    sw $v0, %lo(screen_darkness_step)($at)
.L800ACE10:
    lui $v0, %hi(screen_darkness)
    lw $v0, %lo(screen_darkness)($v0)
    nop
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800ACE70
     nop
    lui $v1, %hi(screen_darkness_step)
    addiu $v1, $v1, %lo(screen_darkness_step)
    lw $v0, 0x0($v1)
    nop
    blez $v0, .L800ACE70
     addiu $v0, $zero, 0xC1
    sw $zero, 0x0($v1)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    addiu $v0, $zero, 0x1E
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    j .L800AD4F8
     nop
.L800ACE70:
    jal VSync
     addiu $a0, $zero, 0x1
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addiu $a0, $zero, 0x1
    jal VSync
     addiu $a0, $zero, 0x2
    lui $s0, 0x1
    ori $s0, $s0, 0xEA70
    lw $a0, 0x0($s5)
    addu $s1, $zero, $zero
    jal PutDrawEnv
     addu $a0, $a0, $s0
    lui $v0, 0x1
    lw $a0, 0x0($s5)
    ori $v0, $v0, 0xEACC
    jal PutDispEnv
     addu $a0, $a0, $v0
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lw $a0, 0x0($s5)
    addu $a3, $zero, $zero
    jal ClearImage
     addu $a0, $a0, $s0
    addiu $a0, $zero, 0x1
    addu $a1, $zero, $zero
    addiu $a2, $zero, 0x1C0
    jal GetTPage
     addiu $a3, $zero, 0x100
    lui $s0, %hi(texture_page_packet)
    addiu $s0, $s0, %lo(texture_page_packet)
    lui $at, %hi(D_800B159A)
    sh $v0, %lo(D_800B159A)($at)
    jal DrawPrim
     addu $a0, $s0, $zero
    lui $a0, %hi(betting_background_left)
    addiu $a0, $a0, %lo(betting_background_left)
    jal DrawPrim
     nop
    addiu $a0, $zero, 0x1
    addu $a1, $zero, $zero
    addiu $a2, $zero, 0x240
    jal GetTPage
     addiu $a3, $zero, 0x100
    lui $at, %hi(D_800B159A)
    sh $v0, %lo(D_800B159A)($at)
    jal DrawPrim
     addu $a0, $s0, $zero
    lui $a0, %hi(betting_background_right)
    addiu $a0, $a0, %lo(betting_background_right)
    jal DrawPrim
     nop
    lui $t3, %hi(result_panels)
    addiu $t3, $t3, %lo(result_panels)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t2, 0xFF00
.L800ACF58:
    lw $v1, 0x0($s6)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s5)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $v0, %hi(race_class)
    lw $v0, %lo(race_class)($v0)
    addiu $a3, $v1, 0x4010
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    addu $v1, $v1, $s1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $a2, $v0, $t3
    addiu $t0, $a2, 0x20
.L800ACFA0:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800ACFA0
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    addiu $s1, $s1, 0x1
    lw $a3, 0x0($s6)
    lw $a1, 0x0($s5)
    sll $a0, $a3, 2
    addu $a0, $a0, $a3
    sll $a0, $a0, 3
    addu $a2, $a0, $a1
    addiu $a0, $a0, 0x4010
    addu $a0, $a1, $a0
    and $a0, $a0, $t1
    lw $v0, 0x4010($a2)
    lw $v1, 0x3E80($a1)
    and $v0, $v0, $t2
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x4010($a2)
    lw $v0, 0x3E80($a1)
    addiu $a3, $a3, 0x1
    and $v0, $v0, $t2
    or $v0, $v0, $a0
    sw $v0, 0x3E80($a1)
    slti $v0, $s1, 0x9
    bne $v0, $zero, .L800ACF58
     sw $a3, 0x0($s6)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addiu $a2, $zero, 0x280
    jal GetTPage
     addiu $a3, $zero, 0x100
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $t3, 0xFF
    lui $at, %hi(D_800B159A)
    sh $v0, %lo(D_800B159A)($at)
    addiu $v0, $zero, 0x24
    ori $t3, $t3, 0xFFFF
    lui $t0, 0xFF00
    lui $t1, %hi(result_signs)
    addiu $t1, $t1, %lo(result_signs)
    lw $v1, 0x0($s6)
    addiu $s1, $zero, 0x1
    lui $at, %hi(D_800B158B)
    sb $v0, %lo(D_800B158B)($at)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s5)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $a2, %hi(texture_page_packet)
    addiu $a2, $a2, %lo(texture_page_packet)
    lw $v0, 0x0($a2)
    lw $a0, 0x4($a2)
    lw $a1, 0x8($a2)
    sw $v0, 0x4010($v1)
    sw $a0, 0x4014($v1)
    sw $a1, 0x4018($v1)
    lw $v0, 0xC($a2)
    lw $a0, 0x10($a2)
    lw $a1, 0x14($a2)
    sw $v0, 0x401C($v1)
    sw $a0, 0x4020($v1)
    sw $a1, 0x4024($v1)
    lw $v0, 0x18($a2)
    lw $a0, 0x1C($a2)
    sw $v0, 0x4028($v1)
    sw $a0, 0x402C($v1)
    lw $a1, 0x0($s6)
    lw $a2, 0x0($s5)
    sll $a0, $a1, 2
    addu $a0, $a0, $a1
    sll $a0, $a0, 3
    addu $a3, $a0, $a2
    addiu $a0, $a0, 0x4010
    addu $a0, $a2, $a0
    and $a0, $a0, $t2
    lw $v1, 0x4010($a3)
    lw $v0, 0x7C($a2)
    and $v1, $v1, $t0
    and $v0, $v0, $t2
    or $v1, $v1, $v0
    sw $v1, 0x4010($a3)
    lw $v0, 0x7C($a2)
    addiu $a1, $a1, 0x1
    and $v0, $v0, $t0
    or $v0, $v0, $a0
    sw $v0, 0x7C($a2)
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 3
    sw $a1, 0x0($s6)
    lw $v1, 0x0($s5)
    nop
    addu $v1, $v1, $v0
    lw $v0, 0x0($t1)
    lw $a0, 0x4($t1)
    lw $a1, 0x8($t1)
    lw $a2, 0xC($t1)
    sw $v0, 0x4010($v1)
    sw $a0, 0x4014($v1)
    sw $a1, 0x4018($v1)
    sw $a2, 0x401C($v1)
    lw $v0, 0x10($t1)
    nop
    sw $v0, 0x4020($v1)
    addiu $t1, $t1, 0x14
    lw $a3, 0x0($s6)
    lw $a1, 0x0($s5)
    sll $a0, $a3, 2
    addu $a0, $a0, $a3
    sll $a0, $a0, 3
    addu $a2, $a0, $a1
    addiu $a0, $a0, 0x4010
    addu $a0, $a1, $a0
    and $a0, $a0, $t3
    lw $v1, 0x4010($a2)
    lw $v0, 0x78($a1)
    and $v1, $v1, $t0
    and $v0, $v0, $t3
    or $v1, $v1, $v0
    sw $v1, 0x4010($a2)
    lw $v0, 0x78($a1)
    addiu $a3, $a3, 0x1
    and $v0, $v0, $t0
    or $v0, $v0, $a0
    sw $v0, 0x78($a1)
    sw $a3, 0x0($s6)
.L800AD1D4:
    lw $v1, 0x0($s6)
    addiu $s1, $s1, 0x2
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s5)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lw $v0, 0x0($t1)
    lw $a0, 0x4($t1)
    lw $a1, 0x8($t1)
    lw $a2, 0xC($t1)
    sw $v0, 0x4010($v1)
    sw $a0, 0x4014($v1)
    sw $a1, 0x4018($v1)
    sw $a2, 0x401C($v1)
    lw $v0, 0x10($t1)
    nop
    sw $v0, 0x4020($v1)
    lw $a3, 0x0($s6)
    lw $a1, 0x0($s5)
    sll $v1, $a3, 2
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $a2, $v1, $a1
    addiu $v1, $v1, 0x4010
    addu $v1, $a1, $v1
    and $v1, $v1, $t3
    lw $v0, 0x4010($a2)
    lw $a0, 0x78($a1)
    and $v0, $v0, $t0
    and $a0, $a0, $t3
    or $v0, $v0, $a0
    sw $v0, 0x4010($a2)
    lw $v0, 0x78($a1)
    addiu $a3, $a3, 0x1
    and $v0, $v0, $t0
    or $v0, $v0, $v1
    sw $v0, 0x78($a1)
    sll $v0, $a3, 2
    addu $v0, $v0, $a3
    sw $a3, 0x0($s6)
    lw $v1, 0x0($s5)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lw $v0, 0x14($t1)
    lw $a0, 0x18($t1)
    lw $a1, 0x1C($t1)
    lw $a2, 0x20($t1)
    sw $v0, 0x4010($v1)
    sw $a0, 0x4014($v1)
    sw $a1, 0x4018($v1)
    sw $a2, 0x401C($v1)
    lw $v0, 0x24($t1)
    nop
    sw $v0, 0x4020($v1)
    addiu $t1, $t1, 0x28
    lw $a3, 0x0($s6)
    lw $a1, 0x0($s5)
    sll $a0, $a3, 2
    addu $a0, $a0, $a3
    sll $a0, $a0, 3
    addu $a2, $a0, $a1
    addiu $a0, $a0, 0x4010
    addu $a0, $a1, $a0
    and $a0, $a0, $t3
    lw $v0, 0x4010($a2)
    lw $v1, 0x78($a1)
    and $v0, $v0, $t0
    and $v1, $v1, $t3
    or $v0, $v0, $v1
    sw $v0, 0x4010($a2)
    lw $v0, 0x78($a1)
    addiu $a3, $a3, 0x1
    and $v0, $v0, $t0
    or $v0, $v0, $a0
    sw $v0, 0x78($a1)
    slti $v0, $s1, 0xB
    bne $v0, $zero, .L800AD1D4
     sw $a3, 0x0($s6)
    lui $s0, 0x6480
    ori $s0, $s0, 0x8080
    sll $v0, $a3, 2
    addu $v0, $v0, $a3
    sll $v0, $v0, 3
    addiu $t7, $zero, 0x4
    addiu $t6, $zero, 0xA
    addiu $t5, $zero, 0xD0
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    addiu $t3, $zero, 0x7D24
    addiu $t4, $zero, 0x14
    lw $v1, 0x0($s5)
    addiu $t2, $zero, 0x18
    addu $v0, $v0, $v1
    sw $s0, 0x4014($v0)
    sb $t7, 0x4013($v0)
    lw $v1, 0x0($s6)
    lui $t0, 0xFF00
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s5)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    addiu $v0, $zero, 0xD5
    sh $v0, 0x4018($v1)
    sh $t6, 0x401A($v1)
    sb $t5, 0x401D($v1)
    lw $v1, 0x0($s6)
    lw $t9, 0x10($sp)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s5)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    sll $v0, $t9, 5
    sb $v0, 0x401C($v1)
    lw $a2, 0x0($s6)
    lw $a3, 0x0($s5)
    sll $v1, $a2, 2
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    addu $a1, $a3, $v1
    addiu $v1, $v1, 0x4010
    addu $v1, $a3, $v1
    lw $a0, 0x4010($a1)
    and $v1, $v1, $t1
    sh $t3, 0x401E($a1)
    sh $t4, 0x4020($a1)
    sh $t2, 0x4022($a1)
    lw $v0, 0x78($a3)
    and $a0, $a0, $t0
    and $v0, $v0, $t1
    or $a0, $a0, $v0
    sw $a0, 0x4010($a1)
    lw $v0, 0x78($a3)
    addiu $a2, $a2, 0x1
    and $v0, $v0, $t0
    or $v0, $v0, $v1
    sw $v0, 0x78($a3)
    sll $v0, $a2, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    sw $a2, 0x0($s6)
    sw $s0, 0x4014($v0)
    sb $t7, 0x4013($v0)
    lw $v1, 0x0($s6)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s5)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    addiu $v0, $zero, 0xF3
    sh $v0, 0x4018($v1)
    sh $t6, 0x401A($v1)
    sb $t5, 0x401D($v1)
    lw $v1, 0x0($s6)
    lw $t8, 0x18($sp)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s5)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    sll $v0, $t8, 5
    sb $v0, 0x401C($v1)
    lw $a3, 0x0($s6)
    lw $a2, 0x0($s5)
    sll $v1, $a3, 2
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $a1, $a2, $v1
    addiu $v1, $v1, 0x4010
    addu $v1, $a2, $v1
    sh $t3, 0x401E($a1)
    lw $a0, 0x4010($a1)
    and $v1, $v1, $t1
    sh $t4, 0x4020($a1)
    sh $t2, 0x4022($a1)
    lw $v0, 0x78($a2)
    and $a0, $a0, $t0
    and $v0, $v0, $t1
    or $a0, $a0, $v0
    sw $a0, 0x4010($a1)
    lw $v0, 0x78($a2)
    addiu $a3, $a3, 0x1
    and $v0, $v0, $t0
    or $v0, $v0, $v1
    sw $v0, 0x78($a2)
    jal DrawPrizeList
     sw $a3, 0x0($s6)
    lw $a0, 0x0($s5)
    jal DrawOTag
     addiu $a0, $a0, 0x3FFC
    lw $a0, 0x0($s5)
    jal DrawOTag
     addiu $a0, $a0, 0x4000
    jal FadeRaceScreen
     nop
    j .L800AC7E0
     nop
.L800AD4F8:
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine chocobo 800AD52C DrawPrizeList
# WHAT IT DOES: draws the names of the three prizes of a race and the mark of each.
# HOW: the marks are the pictures the cards show at the end.
# Entry: nothing. Exit: nothing.
.section .text.DrawPrizeList, "ax", @progbits
.globl DrawPrizeList
DrawPrizeList:
    addiu $sp, $sp, -0x38
    addiu $a1, $zero, 0x10
    addiu $a2, $zero, 0x25
    addiu $a3, $zero, 0xAC
    sw $fp, 0x30($sp)
    addu $fp, $zero, $zero
    sw $s2, 0x18($sp)
    lui $s2, %hi(race_frame)
    addiu $s2, $s2, %lo(race_frame)
    sw $s1, 0x14($sp)
    lui $s1, %hi(course_packet_count)
    addiu $s1, $s1, %lo(course_packet_count)
    sw $s7, 0x2C($sp)
    lui $s7, 0xFF
    lui $a0, %hi(race_prizes)
    lw $a0, %lo(race_prizes)($a0)
    ori $s7, $s7, 0xFFFF
    sw $s6, 0x28($sp)
    addiu $s6, $zero, -0x58
    sw $s5, 0x24($sp)
    addiu $s5, $zero, -0x68
    sw $s4, 0x20($sp)
    addiu $s4, $zero, 0xB9
    sw $s3, 0x1C($sp)
    addiu $s3, $zero, 0xA9
    sw $s0, 0x10($sp)
    lui $s0, %hi(race_prize_names)
    addiu $s0, $s0, %lo(race_prize_names)
    sw $ra, 0x34($sp)
    sll $a0, $a0, 4
    jal DrawRaceText
     addu $a0, $a0, $s0
    addiu $a1, $zero, 0x10
    addiu $a2, $zero, 0x25
    lui $a0, %hi(D_800B7460)
    lw $a0, %lo(D_800B7460)($a0)
    addiu $a3, $zero, 0xC0
    sll $a0, $a0, 4
    jal DrawRaceText
     addu $a0, $a0, $s0
    addiu $a1, $zero, 0x10
    addiu $a2, $zero, 0x25
    lui $a0, %hi(D_800B7464)
    lw $a0, %lo(D_800B7464)($a0)
    addiu $a3, $zero, 0xD4
    sll $a0, $a0, 4
    jal DrawRaceText
     addu $a0, $a0, $s0
.L800AD5EC:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addiu $a2, $zero, 0x280
    lw $v1, 0x0($s1)
    addiu $a3, $zero, 0x100
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s2)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    addiu $v0, $zero, 0xF
    sh $v0, 0x4028($v1)
    sh $v0, 0x4018($v1)
    addu $v0, $s3, $zero
    sh $v0, 0x4022($v1)
    sh $v0, 0x401A($v1)
    addiu $v0, $zero, 0x1F
    sh $v0, 0x4030($v1)
    sh $v0, 0x4020($v1)
    addu $v0, $s4, $zero
    sh $v0, 0x4032($v1)
    jal GetTPage
     sh $v0, 0x402A($v1)
    addiu $s4, $s4, 0x15
    addiu $s3, $s3, 0x15
    addiu $fp, $fp, 0x1
    lw $a0, 0x0($s1)
    lui $t0, 0xFF00
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    lw $a0, 0x0($s2)
    sll $v1, $v1, 3
    addu $a0, $a0, $v1
    sh $v0, 0x4026($a0)
    addiu $v0, $zero, 0x7A64
    sh $v0, 0x401E($a0)
    addiu $v0, $zero, 0xD8
    sb $v0, 0x402C($a0)
    sb $v0, 0x401C($a0)
    lw $v1, 0x0($s1)
    lui $a0, 0x2E80
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s2)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    addiu $v0, $zero, 0xE8
    sb $v0, 0x4034($v1)
    sb $v0, 0x4024($v1)
    lw $v1, 0x0($s1)
    ori $a0, $a0, 0x8080
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s2)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    addu $v0, $s5, $zero
    sb $v0, 0x4025($v1)
    sb $v0, 0x401D($v1)
    lw $v1, 0x0($s1)
    addiu $s5, $s5, 0x22
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s2)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    addu $v0, $s6, $zero
    sb $v0, 0x4035($v1)
    sb $v0, 0x402D($v1)
    lw $v1, 0x0($s1)
    addiu $s6, $s6, 0x22
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s2)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    addiu $v1, $zero, 0x9
    sw $a0, 0x4014($v0)
    sb $v1, 0x4013($v0)
    lw $a3, 0x0($s1)
    lw $a1, 0x0($s2)
    sll $a0, $a3, 2
    addu $a0, $a0, $a3
    sll $a0, $a0, 3
    addu $a2, $a0, $a1
    addiu $a0, $a0, 0x4010
    addu $a0, $a1, $a0
    and $a0, $a0, $s7
    lw $v1, 0x4010($a2)
    lw $v0, 0x8($a1)
    and $v1, $v1, $t0
    and $v0, $v0, $s7
    or $v1, $v1, $v0
    sw $v1, 0x4010($a2)
    lw $v0, 0x8($a1)
    addiu $a3, $a3, 0x1
    and $v0, $v0, $t0
    or $v0, $v0, $a0
    sw $v0, 0x8($a1)
    slti $v0, $fp, 0x3
    bne $v0, $zero, .L800AD5EC
     sw $a3, 0x0($s1)
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine chocobo 800AD7B8 DrawRaceText
# WHAT IT DOES: writes a text on the betting or the result screen.
# HOW: hands it to the kernel, in white.
# Entry: the text, how long it can be (not used) and its place. Exit: nothing.
.section .text.DrawRaceText, "ax", @progbits
.globl DrawRaceText
DrawRaceText:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $v0, $a0, $zero
    addu $a0, $a2, $zero
    addu $a1, $a3, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     addiu $a3, $zero, 0x7
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine chocobo 800AD7E8 FadeRaceScreen
# WHAT IT DOES: lays the shade over the screen and makes it darker or lighter for the next frame.
# HOW: a polygon over the whole picture takes its colour away. The shade stays between 0 and 256; at 0 it stops.
# Entry: nothing. Exit: nothing; a shade over 255 tells the screens that all is black.
.section .text.FadeRaceScreen, "ax", @progbits
.globl FadeRaceScreen
FadeRaceScreen:
    lui $v0, %hi(screen_darkness)
    lw $v0, %lo(screen_darkness)($v0)
    addiu $sp, $sp, -0xB8
    sw $ra, 0xB4($sp)
    beq $v0, $zero, .L800AD8C4
     sw $s0, 0xB0($sp)
    lui $v1, 0x1
    ori $v1, $v1, 0xEA70
    lui $v0, %hi(race_frame)
    lw $v0, %lo(race_frame)($v0)
    addiu $a3, $sp, 0x10
    addu $a2, $v0, $v1
    addiu $t0, $a2, 0x50
.L800AD81C:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800AD81C
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    addu $a0, $zero, $zero
    addiu $a1, $zero, 0x2
    addu $a2, $zero, $zero
    jal GetTPage
     addu $a3, $zero, $zero
    addiu $s0, $sp, 0x70
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    sh $v0, 0x24($sp)
    jal SetDrawEnv
     sb $zero, 0x28($sp)
    jal DrawPrim
     addu $a0, $s0, $zero
    lui $v0, %hi(screen_darkness)
    lbu $v0, %lo(screen_darkness)($v0)
    lui $a0, %hi(screen_shade_packet)
    addiu $a0, $a0, %lo(screen_shade_packet)
    lui $at, %hi(D_800B14BA)
    sb $v0, %lo(D_800B14BA)($at)
    lui $at, %hi(D_800B14B9)
    sb $v0, %lo(D_800B14B9)($at)
    lui $at, %hi(D_800B14B8)
    sb $v0, %lo(D_800B14B8)($at)
    jal DrawPrim
     nop
.L800AD8C4:
    lui $a0, %hi(screen_darkness)
    addiu $a0, $a0, %lo(screen_darkness)
    lui $a1, %hi(screen_darkness_step)
    addiu $a1, $a1, %lo(screen_darkness_step)
    lw $v1, 0x0($a0)
    lw $v0, 0x0($a1)
    nop
    addu $v0, $v1, $v0
    bgez $v0, .L800AD8F8
     sw $v0, 0x0($a0)
    sw $zero, 0x0($a0)
    j .L800AD908
     sw $zero, 0x0($a1)
.L800AD8F8:
    slti $v0, $v0, 0x101
    bne $v0, $zero, .L800AD908
     addiu $v0, $zero, 0x100
    sw $v0, 0x0($a0)
.L800AD908:
    lw $ra, 0xB4($sp)
    lw $s0, 0xB0($sp)
    addiu $sp, $sp, 0xB8
    jr $ra
     nop
