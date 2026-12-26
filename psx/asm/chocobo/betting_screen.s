# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine chocobo 800A9D94 RunBettingScreen
# WHAT IT DOES: runs the betting screen until START is pressed, and takes the price of the tickets.
# HOW: two buttons and SELECT change the racer in the paddock. In a race without the player the cross chooses a card and a
#      button buys or gives back a ticket for it. There are three tickets: a fourth card takes the place of the oldest one.
#      A ticket the party cannot pay is given back at once. The price goes by the class and the number of tickets.
# Entry: nothing. Exit: nothing; the cards that were bought show their second side.
.section .text.RunBettingScreen, "ax", @progbits
.globl RunBettingScreen
RunBettingScreen:
    addiu $sp, $sp, -0x58
    addiu $v0, $zero, 0x10
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $v0, %hi(betting_song)
    addiu $v0, $v0, %lo(betting_song)
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     addu $s3, $zero, $zero
    lui $a0, %hi(both_pictures_area)
    addiu $a0, $a0, %lo(both_pictures_area)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal ClearImage
     addu $a3, $zero, $zero
    addiu $v0, $zero, 0x384
    lui $at, %hi(paddock_place_z)
    sw $v0, %lo(paddock_place_z)($at)
    addiu $v0, $zero, 0xF0
    lui $at, %hi(paddock_place_y)
    sw $v0, %lo(paddock_place_y)($at)
    addiu $v0, $zero, 0x140
    lui $at, %hi(paddock_place_x)
    sw $v0, %lo(paddock_place_x)($at)
    jal SetUpBettingCards
     addu $s1, $zero, $zero
    lui $s4, %hi(race_frame)
    addiu $s4, $s4, %lo(race_frame)
    addiu $s7, $zero, -0x1
    lui $fp, %hi(followed_racer)
    addiu $fp, $fp, %lo(followed_racer)
    addiu $s5, $sp, 0x10
    lui $v0, %hi(chosen_card_column)
    addiu $v0, $v0, %lo(chosen_card_column)
    addu $s6, $v0, $zero
    addiu $v0, $zero, -0x1
    lui $at, %hi(chosen_card_row)
    sw $zero, %lo(chosen_card_row)($at)
    sw $zero, 0x0($s6)
    lui $at, %hi(chosen_card_blink)
    sw $zero, %lo(chosen_card_blink)($at)
    sw $v0, 0x18($sp)
    sw $v0, 0x14($sp)
    sw $v0, 0x10($sp)
    lui $at, %hi(chosen_card_is_shown)
    sw $v0, %lo(chosen_card_is_shown)($at)
    addu $s2, $zero, $zero
.L800A9E7C:
    lui $a0, %hi(race_frame_buffers)
    addiu $a0, $a0, %lo(race_frame_buffers)
    lui $v0, %hi(picture_number)
    lbu $v0, %lo(picture_number)($v0)
    lw $v1, 0x0($s4)
    xori $v0, $v0, 0x1
    lui $at, %hi(picture_number)
    sb $v0, %lo(picture_number)($at)
    bne $v1, $a0, .L800A9EB0
     addiu $a1, $zero, 0x1000
    lui $v0, 0x1
    ori $v0, $v0, 0xEAE0
    addu $a0, $a0, $v0
.L800A9EB0:
    jal ClearOTagR
     sw $a0, 0x0($s4)
    lw $a0, 0x0($s4)
    addiu $a1, $zero, 0x1
    jal ClearOTagR
     addiu $a0, $a0, 0x4000
    lw $a0, 0x0($s4)
    jal DrawListSet
     addiu $a0, $a0, 0x4000
    lui $v0, %hi(picture_number)
    lbu $v0, %lo(picture_number)($v0)
    lui $a0, %hi(window_packet_buffers)
    addiu $a0, $a0, %lo(window_packet_buffers)
    beq $v0, $zero, .L800A9EF4
     nop
    lui $a0, %hi(window_second_packets)
    addiu $a0, $a0, %lo(window_second_packets)
.L800A9EF4:
    jal PacketPlaceSet
     nop
    lui $v0, %hi(race_frame)
    lw $v0, %lo(race_frame)($v0)
    lui $at, %hi(course_packet_count)
    sw $zero, %lo(course_packet_count)($at)
    lui $at, %hi(model_frame)
    sw $v0, %lo(model_frame)($at)
    jal TurnBettingCards
     addiu $a0, $zero, 0x1
    lui $v0, %hi(screen_darkness)
    lw $v0, %lo(screen_darkness)($v0)
    nop
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800A9FB8
     nop
    lui $v1, %hi(screen_darkness_step)
    addiu $v1, $v1, %lo(screen_darkness_step)
    lw $v0, 0x0($v1)
    nop
    blez $v0, .L800A9FB8
     nop
    sw $zero, 0x0($v1)
    lui $v1, %hi(ticket_prices)
    addiu $v1, $v1, %lo(ticket_prices)
    lui $v0, %hi(race_class)
    lw $v0, %lo(race_class)($v0)
    lui $a0, %hi(betting_money)
    lw $a0, %lo(betting_money)($a0)
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v1, $s3, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($a0)
    lw $v1, 0x0($v1)
    nop
    subu $v0, $v0, $v1
    j .L800AABCC
     sw $v0, 0x0($a0)
.L800A9F90:
    addu $v0, $v0, $a0
    addu $v0, $v0, $a1
    sll $v0, $v0, 3
    lui $t7, %hi(betting_cards)
    addiu $t7, $t7, %lo(betting_cards)
    addu $v0, $v0, $t7
    addiu $v1, $zero, 0x2
    sb $v1, 0x5($v0)
    j .L800AA104
     sw $s7, 0x0($a2)
.L800A9FB8:
    lui $a0, %hi(race_frames)
    addiu $a0, $a0, %lo(race_frames)
    lui $s0, %hi(chosen_card_blink)
    addiu $s0, $s0, %lo(chosen_card_blink)
    lw $v0, 0x0($a0)
    lw $v1, 0x0($s0)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, 0x1
    sw $v0, 0x0($a0)
    jal PadReadBoth
     sw $v1, 0x0($s0)
    lui $v1, %hi(race_buttons_before)
    lw $v1, %lo(race_buttons_before)($v1)
    addu $a0, $v0, $zero
    lui $at, %hi(race_buttons)
    sw $a0, %lo(race_buttons)($at)
    beq $a0, $v1, .L800AA408
     andi $v0, $a0, 0x800
    beq $v0, $zero, .L800AA010
     addiu $v0, $zero, 0x10
    lui $at, %hi(screen_darkness_step)
    sw $v0, %lo(screen_darkness_step)($at)
.L800AA010:
    andi $v0, $a0, 0x4
    beq $v0, $zero, .L800AA03C
     sw $zero, 0x0($s0)
    lw $v0, 0x0($fp)
    nop
    addiu $v0, $v0, -0x1
    bgez $v0, .L800AA038
     sw $v0, 0x0($fp)
    addiu $v0, $zero, 0x5
    sw $v0, 0x0($fp)
.L800AA038:
    addiu $s2, $zero, -0x1
.L800AA03C:
    lui $v0, %hi(race_buttons)
    lw $v0, %lo(race_buttons)($v0)
    nop
    andi $v0, $v0, 0x9
    beq $v0, $zero, .L800AA074
     nop
    lw $v0, 0x0($fp)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($fp)
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L800AA074
     addiu $s2, $zero, -0x1
    sw $zero, 0x0($fp)
.L800AA074:
    lui $v0, %hi(race_buttons)
    lw $v0, %lo(race_buttons)($v0)
    nop
    andi $v0, $v0, 0x120
    beq $v0, $zero, .L800AA408
     nop
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    bne $v0, $zero, .L800AA518
     addu $t0, $zero, $zero
    addiu $s2, $zero, -0x1
    lui $a3, %hi(chosen_card_row)
    addiu $a3, $a3, %lo(chosen_card_row)
    sll $v0, $s1, 2
    addu $a2, $v0, $s5
    addiu $s1, $s1, 0x1
.L800AA0B8:
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800AA0CC
     addiu $a2, $a2, 0x4
    addu $a2, $s5, $zero
    addu $s1, $zero, $zero
.L800AA0CC:
    lw $a0, 0x0($s6)
    lw $a1, 0x0($a3)
    lw $v1, 0x0($a2)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    addu $v0, $v0, $a1
    beq $v1, $v0, .L800A9F90
     sll $v0, $a0, 1
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x3
    bne $v0, $zero, .L800AA0B8
     addiu $s1, $s1, 0x1
    addiu $s1, $s1, -0x1
.L800AA104:
    addiu $v0, $zero, 0x3
    bne $t0, $v0, .L800AA354
     addu $t0, $zero, $zero
    sll $v0, $s1, 2
    addu $a1, $v0, $s5
    addiu $a1, $a1, 0x4
    addiu $s1, $s1, 0x1
    lui $t1, %hi(chosen_card_row)
    addiu $t1, $t1, %lo(chosen_card_row)
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800AA13C
     addiu $t2, $zero, 0x1
    addu $a1, $s5, $zero
    addu $s1, $zero, $zero
.L800AA13C:
    lw $a0, 0x0($a1)
    nop
    beq $a0, $s7, .L800AA170
     nop
    lw $v0, 0x0($s6)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($t1)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    bne $a0, $v1, .L800AA194
     nop
.L800AA170:
    lui $t7, %hi(betting_cards)
    addiu $t7, $t7, %lo(betting_cards)
    lw $v1, 0x0($s6)
    lw $a0, 0x0($t1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    j .L800AA250
     sll $v0, $v0, 3
.L800AA194:
    addiu $t0, $zero, 0x1
    addiu $s1, $s1, 0x1
.L800AA19C:
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800AA1B0
     addiu $a1, $a1, 0x4
    addu $a1, $s5, $zero
    addu $s1, $zero, $zero
.L800AA1B0:
    lw $v1, 0x0($a1)
    nop
    beq $v1, $s7, .L800AA1E0
     nop
    lw $a0, 0x0($s6)
    lw $a3, 0x0($t1)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    addu $a2, $v0, $a3
    bne $v1, $a2, .L800AA204
     nop
.L800AA1E0:
    lui $t7, %hi(betting_cards)
    addiu $t7, $t7, %lo(betting_cards)
    lw $v1, 0x0($s6)
    lw $a0, 0x0($t1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    j .L800AA250
     sll $v0, $v0, 3
.L800AA204:
    addiu $t0, $t0, 0x1
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800AA220
     addiu $a1, $a1, 0x4
    addu $a1, $s5, $zero
    addu $s1, $zero, $zero
.L800AA220:
    lw $v0, 0x0($a1)
    nop
    beq $v0, $s7, .L800AA238
     nop
    bne $v0, $a2, .L800AA27C
     nop
.L800AA238:
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $v0, $v0, $a3
    sll $v0, $v0, 3
    lui $t7, %hi(betting_cards)
    addiu $t7, $t7, %lo(betting_cards)
.L800AA250:
    addu $v0, $v0, $t7
    sb $t2, 0x5($v0)
    lw $v1, 0x0($s6)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t1)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    j .L800AA290
     sw $v0, 0x0($a1)
.L800AA27C:
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x3
    bne $v0, $zero, .L800AA19C
     addiu $s1, $s1, 0x1
    addiu $s1, $s1, -0x1
.L800AA290:
    addiu $v0, $zero, 0x3
    bne $t0, $v0, .L800AA354
     nop
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800AA2B0
     lui $v0, 0x6666
    addu $s1, $zero, $zero
.L800AA2B0:
    sll $a2, $s1, 2
    addu $a2, $a2, $s5
    lw $a0, 0x0($a2)
    ori $v0, $v0, 0x6667
    mult $a0, $v0
    lui $a1, %hi(chosen_card_row)
    addiu $a1, $a1, %lo(chosen_card_row)
    sra $v0, $a0, 31
    mfhi $t7
    sra $v1, $t7, 2
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a0, $a0, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $t7, %hi(betting_cards)
    addiu $t7, $t7, %lo(betting_cards)
    addu $v0, $v0, $t7
    addiu $v1, $zero, 0x2
    sb $v1, 0x5($v0)
    lw $a0, 0x0($s6)
    lw $v1, 0x0($a1)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $t7
    addiu $v1, $zero, 0x1
    sb $v1, 0x5($v0)
    lw $v1, 0x0($s6)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($a1)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    sw $v0, 0x0($a2)
.L800AA354:
    lw $v0, 0x0($s5)
    lw $v1, 0x4($s5)
    xor $v0, $v0, $s7
    beq $v1, $s7, .L800AA36C
     sltu $s3, $zero, $v0
    addiu $s3, $s3, 0x1
.L800AA36C:
    lw $v0, 0x8($s5)
    nop
    beq $v0, $s7, .L800AA380
     nop
    addiu $s3, $s3, 0x1
.L800AA380:
    lui $v1, %hi(ticket_prices)
    addiu $v1, $v1, %lo(ticket_prices)
    lui $v0, %hi(race_class)
    lw $v0, %lo(race_class)($v0)
    sll $a0, $s3, 2
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    addu $a0, $a0, $v0
    lui $v1, %hi(betting_money)
    lw $v1, %lo(betting_money)($v1)
    lw $v0, 0x0($a0)
    lw $v1, 0x0($v1)
    nop
    subu $v0, $v1, $v0
    sltu $v1, $v1, $v0
    beq $v1, $zero, .L800AA408
     nop
    addiu $s3, $s3, -0x1
    lui $t7, %hi(betting_cards)
    addiu $t7, $t7, %lo(betting_cards)
    lui $a0, %hi(chosen_card_column)
    lw $a0, %lo(chosen_card_column)($a0)
    lui $v1, %hi(chosen_card_row)
    lw $v1, %lo(chosen_card_row)($v1)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $t7
    addiu $v1, $zero, 0x2
    sb $v1, 0x5($v0)
    sll $v0, $s1, 2
    addu $v0, $v0, $s5
    sw $s7, 0x0($v0)
.L800AA408:
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    bne $v0, $zero, .L800AA518
     nop
    lui $v0, %hi(race_buttons_before)
    lw $v0, %lo(race_buttons_before)($v0)
    lui $v1, %hi(race_buttons)
    lw $v1, %lo(race_buttons)($v1)
    nop
    beq $v0, $v1, .L800AA518
     andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800AA460
     nop
    lw $v0, 0x0($s6)
    nop
    addiu $v0, $v0, -0x1
    bgez $v0, .L800AA45C
     sw $v0, 0x0($s6)
    addiu $v0, $zero, 0x4
    sw $v0, 0x0($s6)
.L800AA45C:
    addiu $s2, $zero, -0x1
.L800AA460:
    lui $v0, %hi(race_buttons)
    lw $v0, %lo(race_buttons)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L800AA498
     nop
    lw $v0, 0x0($s6)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s6)
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L800AA498
     addiu $s2, $zero, -0x1
    sw $zero, 0x0($s6)
.L800AA498:
    lui $v0, %hi(race_buttons)
    lw $v0, %lo(race_buttons)($v0)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800AA4D8
     nop
    lui $v1, %hi(chosen_card_row)
    addiu $v1, $v1, %lo(chosen_card_row)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    bgez $v0, .L800AA4D4
     sw $v0, 0x0($v1)
    addiu $v0, $zero, 0x2
    sw $v0, 0x0($v1)
.L800AA4D4:
    addiu $s2, $zero, -0x1
.L800AA4D8:
    lui $v0, %hi(race_buttons)
    lw $v0, %lo(race_buttons)($v0)
    nop
    andi $v0, $v0, 0x4000
    beq $v0, $zero, .L800AA518
     nop
    lui $v1, %hi(chosen_card_row)
    addiu $v1, $v1, %lo(chosen_card_row)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($v1)
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800AA518
     addiu $s2, $zero, -0x1
    sw $zero, 0x0($v1)
.L800AA518:
    lui $v0, %hi(race_buttons)
    lw $v0, %lo(race_buttons)($v0)
    lui $at, %hi(race_buttons_before)
    sw $v0, %lo(race_buttons_before)($at)
    jal VSync
     addiu $a0, $zero, 0x1
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addiu $a0, $zero, 0x1
    beq $s2, $zero, .L800AA570
     addiu $v0, $zero, 0x20
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    addiu $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    addiu $v0, $zero, 0x1
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L800AA570:
    jal VSync
     addiu $a0, $zero, 0x2
    lui $s0, 0x1
    lw $a0, 0x0($s4)
    ori $s0, $s0, 0xEA70
    jal PutDrawEnv
     addu $a0, $a0, $s0
    lui $v0, 0x1
    lw $a0, 0x0($s4)
    ori $v0, $v0, 0xEACC
    jal PutDispEnv
     addu $a0, $a0, $v0
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lw $a0, 0x0($s4)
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
    lui $a0, %hi(followed_racer)
    lw $a0, %lo(followed_racer)($a0)
    jal ShowPaddockRacer
     nop
    addu $t3, $zero, $zero
    lui $t2, %hi(course_packet_count)
    addiu $t2, $t2, %lo(course_packet_count)
    lui $t5, %hi(betting_panels)
    addiu $t5, $t5, %lo(betting_panels)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t4, 0xFF00
.L800AA658:
    lw $v1, 0x0($t2)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s4)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $v0, %hi(race_class)
    lw $v0, %lo(race_class)($v0)
    addiu $a3, $v1, 0x4010
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addu $v1, $v1, $t3
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $a2, $v0, $t5
    addiu $t0, $a2, 0x20
.L800AA6A4:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800AA6A4
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    addiu $t3, $t3, 0x1
    lw $a3, 0x0($t2)
    lw $a1, 0x0($s4)
    sll $a0, $a3, 2
    addu $a0, $a0, $a3
    sll $a0, $a0, 3
    addu $a2, $a0, $a1
    addiu $a0, $a0, 0x4010
    addu $a0, $a1, $a0
    and $a0, $a0, $t1
    lw $v0, 0x4010($a2)
    lw $v1, 0x3E80($a1)
    and $v0, $v0, $t4
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x4010($a2)
    lw $v0, 0x3E80($a1)
    addiu $a3, $a3, 0x1
    and $v0, $v0, $t4
    or $v0, $v0, $a0
    sw $v0, 0x3E80($a1)
    slti $v0, $t3, 0xA
    bne $v0, $zero, .L800AA658
     sw $a3, 0x0($t2)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addiu $a2, $zero, 0x280
    jal GetTPage
     addiu $a3, $zero, 0x100
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    addu $t3, $zero, $zero
    lui $v1, %hi(course_packet_count)
    addiu $v1, $v1, %lo(course_packet_count)
    addu $t5, $v1, $zero
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $t6, 0xFF00
    lui $t0, 0xFF00
    lw $v1, 0x0($t5)
    lui $t4, %hi(betting_signs)
    addiu $t4, $t4, %lo(betting_signs)
    lui $at, %hi(D_800B159A)
    sh $v0, %lo(D_800B159A)($at)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s4)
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
    lw $a3, 0x0($t5)
    lw $a1, 0x0($s4)
    sll $a0, $a3, 2
    addu $a0, $a0, $a3
    sll $a0, $a0, 3
    addu $a2, $a0, $a1
    addiu $a0, $a0, 0x4010
    addu $a0, $a1, $a0
    and $a0, $a0, $t1
    lw $v1, 0x4010($a2)
    lw $v0, 0x20C($a1)
    and $v1, $v1, $t0
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x4010($a2)
    lw $v0, 0x20C($a1)
    addiu $a3, $a3, 0x1
    and $v0, $v0, $t0
    or $v0, $v0, $a0
    sw $v0, 0x20C($a1)
    sw $a3, 0x0($t5)
.L800AA840:
    lw $v1, 0x0($t5)
    addiu $t3, $t3, 0x2
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s4)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lw $v0, 0x0($t4)
    lw $a0, 0x4($t4)
    lw $a1, 0x8($t4)
    lw $a2, 0xC($t4)
    sw $v0, 0x4010($v1)
    sw $a0, 0x4014($v1)
    sw $a1, 0x4018($v1)
    sw $a2, 0x401C($v1)
    lw $v0, 0x10($t4)
    nop
    sw $v0, 0x4020($v1)
    lw $a3, 0x0($t5)
    lw $a1, 0x0($s4)
    sll $v1, $a3, 2
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $a2, $v1, $a1
    addiu $v1, $v1, 0x4010
    addu $v1, $a1, $v1
    and $v1, $v1, $t2
    lw $v0, 0x4010($a2)
    lw $a0, 0x208($a1)
    and $v0, $v0, $t6
    and $a0, $a0, $t2
    or $v0, $v0, $a0
    sw $v0, 0x4010($a2)
    lw $v0, 0x208($a1)
    addiu $a3, $a3, 0x1
    and $v0, $v0, $t6
    or $v0, $v0, $v1
    sw $v0, 0x208($a1)
    sll $v0, $a3, 2
    addu $v0, $v0, $a3
    sw $a3, 0x0($t5)
    lw $v1, 0x0($s4)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lw $v0, 0x14($t4)
    lw $a0, 0x18($t4)
    lw $a1, 0x1C($t4)
    lw $a2, 0x20($t4)
    sw $v0, 0x4010($v1)
    sw $a0, 0x4014($v1)
    sw $a1, 0x4018($v1)
    sw $a2, 0x401C($v1)
    lw $v0, 0x24($t4)
    nop
    sw $v0, 0x4020($v1)
    addiu $t4, $t4, 0x28
    lw $a3, 0x0($t5)
    lw $a1, 0x0($s4)
    sll $a0, $a3, 2
    addu $a0, $a0, $a3
    sll $a0, $a0, 3
    addu $a2, $a0, $a1
    addiu $a0, $a0, 0x4010
    addu $a0, $a1, $a0
    and $a0, $a0, $t2
    lw $v0, 0x4010($a2)
    lw $v1, 0x208($a1)
    and $v0, $v0, $t6
    and $v1, $v1, $t2
    or $v0, $v0, $v1
    sw $v0, 0x4010($a2)
    lw $v0, 0x208($a1)
    addiu $a3, $a3, 0x1
    and $v0, $v0, $t6
    or $v0, $v0, $a0
    sw $v0, 0x208($a1)
    slti $v0, $t3, 0xA
    bne $v0, $zero, .L800AA840
     sw $a3, 0x0($t5)
    lw $a0, 0x0($s4)
    lui $t2, %hi(course_packet_count)
    addiu $t2, $t2, %lo(course_packet_count)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lw $v1, 0x0($t2)
    lui $t0, 0xFF00
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $a0, $a0, $v0
    sll $v0, $t3, 2
    addu $v0, $v0, $t3
    sll $v0, $v0, 2
    lui $at, %hi(betting_signs)
    addu $at, $at, $v0
    lw $v1, %lo(betting_signs)($at)
    lui $at, %hi(D_800A00E0)
    addu $at, $at, $v0
    lw $a1, %lo(D_800A00E0)($at)
    lui $at, %hi(D_800A00E4)
    addu $at, $at, $v0
    lw $a2, %lo(D_800A00E4)($at)
    lui $at, %hi(D_800A00E8)
    addu $at, $at, $v0
    lw $a3, %lo(D_800A00E8)($at)
    sw $v1, 0x4010($a0)
    sw $a1, 0x4014($a0)
    sw $a2, 0x4018($a0)
    sw $a3, 0x401C($a0)
    lui $at, %hi(D_800A00EC)
    addu $at, $at, $v0
    lw $v1, %lo(D_800A00EC)($at)
    nop
    sw $v1, 0x4020($a0)
    lw $v0, 0x0($t2)
    lw $a0, 0x0($s4)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lw $v0, 0x0($fp)
    addu $a0, $a0, $v1
    sll $v0, $v0, 5
    sb $v0, 0x401C($a0)
    lw $a3, 0x0($t2)
    lw $a2, 0x0($s4)
    sll $a0, $a3, 2
    addu $a0, $a0, $a3
    sll $a0, $a0, 3
    addu $a1, $a0, $a2
    addiu $a0, $a0, 0x4010
    addu $a0, $a2, $a0
    and $a0, $a0, $t1
    addiu $a3, $a3, 0x1
    lw $v1, 0x4010($a1)
    lw $v0, 0x208($a2)
    and $v1, $v1, $t0
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x4010($a1)
    addiu $a1, $zero, 0x114
    lw $v0, 0x208($a2)
    lui $v1, %hi(ticket_prices)
    addiu $v1, $v1, %lo(ticket_prices)
    and $v0, $v0, $t0
    or $v0, $v0, $a0
    sw $v0, 0x208($a2)
    sw $a3, 0x0($t2)
    lui $v0, %hi(race_class)
    lw $v0, %lo(race_class)($v0)
    lui $a0, %hi(betting_money)
    lw $a0, %lo(betting_money)($a0)
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v1, $s3, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($a0)
    lw $a0, 0x0($v1)
    addiu $a2, $zero, 0xD6
    jal DrawBettingNumber
     subu $a0, $v0, $a0
    lw $v1, 0x0($fp)
    lui $a0, 0x7878
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B7624)
    addu $at, $at, $v0
    lhu $v1, %lo(D_800B7624)($at)
    ori $a0, $a0, 0x7879
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    addiu $a1, $zero, 0x11C
    addiu $a2, $zero, 0x2B
    sra $v1, $v1, 31
    mfhi $t7
    sra $a0, $t7, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 16
    jal DrawBettingNumber
     sra $a0, $a0, 16
    lw $v1, 0x0($fp)
    lui $a1, 0x6666
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B7634)
    addu $at, $at, $v0
    lw $a0, %lo(D_800B7634)($at)
    ori $a1, $a1, 0x6667
    mult $a0, $a1
    addiu $a2, $zero, 0x42
    addiu $a1, $zero, 0x11C
    sra $a0, $a0, 31
    mfhi $t7
    sra $v0, $t7, 2
    jal DrawBettingNumber
     subu $a0, $v0, $a0
    jal DrawPrizeList
     addu $s2, $zero, $zero
    addiu $a1, $zero, 0x6
    addiu $a2, $zero, 0xF0
    lw $v0, 0x0($fp)
    addiu $a3, $zero, 0x58
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(D_800B7654)
    addiu $v0, $v0, %lo(D_800B7654)
    jal DrawRaceText
     addu $a0, $a0, $v0
    lw $a0, 0x0($s4)
    jal DrawOTag
     addiu $a0, $a0, 0x3FFC
    lw $a0, 0x0($s4)
    jal DrawOTag
     addiu $a0, $a0, 0x4000
    jal FadeRaceScreen
     nop
    j .L800A9E7C
     nop
.L800AABCC:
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

# @routine chocobo 800AAC00 DrawBettingNumber
# WHAT IT DOES: draws a number on the betting screen.
# HOW: from its last digit to the left. It always hangs in eleven pictures; those before the number are empty. 0 is one
#      picture alone.
# Entry: the number and the place of its last digit. Exit: nothing.
.section .text.DrawBettingNumber, "ax", @progbits
.globl DrawBettingNumber
DrawBettingNumber:
    addiu $sp, $sp, -0xD0
    sw $s0, 0xC0($sp)
    addu $s0, $a0, $zero
    sw $s2, 0xC8($sp)
    addu $s2, $a1, $zero
    sw $s1, 0xC4($sp)
    addu $s1, $a2, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addiu $a2, $zero, 0x280
    sw $ra, 0xCC($sp)
    jal GetTPage
     addiu $a3, $zero, 0x100
    lui $t0, 0xFF
    lui $t2, %hi(course_packet_count)
    addiu $t2, $t2, %lo(course_packet_count)
    lui $t4, %hi(race_frame)
    addiu $t4, $t4, %lo(race_frame)
    ori $t0, $t0, 0xFFFF
    lui $at, %hi(D_800B159A)
    sh $v0, %lo(D_800B159A)($at)
    lw $v1, 0x0($t2)
    lui $t1, 0xFF00
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t4)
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
    lw $a2, 0x0($t2)
    lw $a3, 0x0($t4)
    sll $v1, $a2, 2
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    addu $a1, $v1, $a3
    addiu $v1, $v1, 0x4010
    addu $v1, $a3, $v1
    and $v1, $v1, $t0
    lw $a0, 0x4010($a1)
    lw $v0, 0xF4($a3)
    and $a0, $a0, $t1
    and $v0, $v0, $t0
    or $a0, $a0, $v0
    sw $a0, 0x4010($a1)
    lw $v0, 0xF4($a3)
    addiu $a2, $a2, 0x1
    and $v0, $v0, $t1
    or $v0, $v0, $v1
    sw $v0, 0xF4($a3)
    bne $s0, $zero, .L800AADCC
     sw $a2, 0x0($t2)
    lui $v1, 0x7C80
    ori $v1, $v1, 0x8080
    addiu $v0, $zero, 0x8
    sb $v0, 0x1C($sp)
    addiu $v0, $zero, 0xF0
    sb $v0, 0x1D($sp)
    addiu $v0, $zero, 0x79E4
    sh $v0, 0x1E($sp)
    addiu $v0, $zero, 0x3
    sb $v0, 0x13($sp)
    sll $v0, $a2, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    addu $v0, $a3, $v0
    sh $s2, 0x18($sp)
    sh $s1, 0x1A($sp)
    sw $v1, 0x14($sp)
    lw $v1, 0x10($sp)
    lw $a0, 0x14($sp)
    lw $a1, 0x18($sp)
    lw $a2, 0x1C($sp)
    sw $v1, 0x4010($v0)
    sw $a0, 0x4014($v0)
    sw $a1, 0x4018($v0)
    sw $a2, 0x401C($v0)
    lw $a2, 0x0($t2)
    lw $a1, 0x0($t4)
    sll $v1, $a2, 2
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    addu $a3, $v1, $a1
    addiu $v1, $v1, 0x4010
    addu $v1, $a1, $v1
    and $v1, $v1, $t0
    lw $a0, 0x4010($a3)
    lw $v0, 0xF0($a1)
    and $a0, $a0, $t1
    and $v0, $v0, $t0
    or $a0, $a0, $v0
    sw $a0, 0x4010($a3)
    lw $v0, 0xF0($a1)
    addiu $a2, $a2, 0x1
    and $v0, $v0, $t1
    or $v0, $v0, $v1
    sw $v0, 0xF0($a1)
    j .L800AAF00
     sw $a2, 0x0($t2)
.L800AADCC:
    addu $t3, $zero, $zero
    lui $t8, 0xCCCC
    ori $t8, $t8, 0xCCCD
    addiu $t7, $zero, 0xF0
    addu $t6, $t4, $zero
    addu $t4, $t2, $zero
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $t5, 0xFF00
    addiu $t0, $sp, 0x10
    addu $t1, $s2, $zero
.L800AADF8:
    multu $s0, $t8
    sh $t1, 0x8($t0)
    sh $s1, 0xA($t0)
    mfhi $t9
    srl $v1, $t9, 3
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    beq $s0, $zero, .L800AAE30
     subu $v1, $s0, $v0
    sll $v0, $v1, 4
    addiu $v0, $v0, 0x8
    j .L800AAE34
     sb $v0, 0xC($t0)
.L800AAE30:
    sb $t7, 0xC($t0)
.L800AAE34:
    lui $v1, 0x7C80
    ori $v1, $v1, 0x8080
    addiu $v0, $zero, 0x79E4
    sh $v0, 0xE($t0)
    addiu $v0, $zero, 0x3
    addiu $t1, $t1, -0xC
    addiu $t3, $t3, 0x1
    sb $t7, 0xD($t0)
    sb $v0, 0x3($t0)
    sw $v1, 0x4($t0)
    lw $v1, 0x0($t4)
    multu $s0, $t8
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t6)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lw $v0, 0x0($t0)
    lw $a0, 0x4($t0)
    lw $a1, 0x8($t0)
    lw $a2, 0xC($t0)
    sw $v0, 0x4010($v1)
    sw $a0, 0x4014($v1)
    sw $a1, 0x4018($v1)
    sw $a2, 0x401C($v1)
    addiu $t0, $t0, 0x10
    lw $a3, 0x0($t4)
    lw $a1, 0x0($t6)
    sll $a0, $a3, 2
    addu $a0, $a0, $a3
    sll $a0, $a0, 3
    addu $a2, $a0, $a1
    addiu $a0, $a0, 0x4010
    addu $a0, $a1, $a0
    and $a0, $a0, $t2
    lw $v1, 0x4010($a2)
    lw $v0, 0xF0($a1)
    and $v1, $v1, $t5
    and $v0, $v0, $t2
    or $v1, $v1, $v0
    sw $v1, 0x4010($a2)
    lw $v0, 0xF0($a1)
    addiu $a3, $a3, 0x1
    and $v0, $v0, $t5
    or $v0, $v0, $a0
    sw $v0, 0xF0($a1)
    slti $v0, $t3, 0xB
    sw $a3, 0x0($t4)
    mfhi $t9
    bne $v0, $zero, .L800AADF8
     srl $s0, $t9, 3
.L800AAF00:
    lw $ra, 0xCC($sp)
    lw $s2, 0xC8($sp)
    lw $s1, 0xC4($sp)
    lw $s0, 0xC0($sp)
    addiu $sp, $sp, 0xD0
    jr $ra
     nop

# @routine chocobo 800AAF1C ShowPaddockRacer
# WHAT IT DOES: draws a racer and its chocobo in the paddock.
# HOW: they turn on the spot. While a button of the first pad is held the second pad turns and moves them by hand.
# Entry: the number of the racer. Exit: nothing.
.section .text.ShowPaddockRacer, "ax", @progbits
.globl ShowPaddockRacer
ShowPaddockRacer:
    addiu $sp, $sp, -0x70
    addu $v1, $a0, $zero
    addiu $a0, $sp, 0x30
    addiu $a1, $sp, 0x10
    addiu $v0, $zero, 0x800
    lui $a2, %hi(racers)
    addiu $a2, $a2, %lo(racers)
    sh $v0, 0x34($sp)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    sw $s4, 0x60($sp)
    addu $s4, $v0, $a2
    sw $ra, 0x6C($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sh $zero, 0x30($sp)
    jal RotMatrix
     sh $zero, 0x32($sp)
    addiu $a0, $sp, 0x10
    lui $s0, %hi(paddock_place_z)
    addiu $s0, $s0, %lo(paddock_place_z)
    lui $v0, %hi(paddock_place_x)
    lw $v0, %lo(paddock_place_x)($v0)
    lui $v1, %hi(paddock_place_y)
    lw $v1, %lo(paddock_place_y)($v1)
    lw $a2, 0x0($s0)
    addiu $a1, $sp, 0x38
    sw $v0, 0x38($sp)
    sw $v1, 0x3C($sp)
    jal TransMatrix
     sw $a2, 0x40($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    jal PushMatrix
     nop
    lh $v0, 0x4C($s4)
    lh $a0, 0x92($s4)
    lui $v1, %hi(race_models)
    lw $v1, %lo(race_models)($v1)
    xori $v0, $v0, 0x2
    sltiu $s6, $v0, 0x1
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    lw $v1, 0x4($v1)
    sll $v0, $v0, 2
    addu $s3, $v1, $v0
    lhu $v1, 0x1A($s3)
    lw $v0, 0x1C($s3)
    lui $a1, %hi(race_buttons)
    lw $a1, %lo(race_buttons)($a1)
    addu $a2, $v0, $v1
    andi $v0, $a1, 0x2
    beq $v0, $zero, .L800AB25C
     nop
    bgez $a1, .L800AB038
     srl $a0, $a1, 16
    lui $v1, %hi(paddock_turn_y)
    addiu $v1, $v1, %lo(paddock_turn_y)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($v1)
.L800AB038:
    andi $v0, $a0, 0x2000
    beq $v0, $zero, .L800AB060
     andi $v0, $a0, 0x1000
    lui $v1, %hi(paddock_turn_y)
    addiu $v1, $v1, %lo(paddock_turn_y)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x0($v1)
    andi $v0, $a0, 0x1000
.L800AB060:
    beq $v0, $zero, .L800AB084
     andi $v0, $a0, 0x4000
    lui $v1, %hi(paddock_turn_x)
    addiu $v1, $v1, %lo(paddock_turn_x)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($v1)
    andi $v0, $a0, 0x4000
.L800AB084:
    beq $v0, $zero, .L800AB0A8
     andi $v0, $a0, 0x4
    lui $v1, %hi(paddock_turn_x)
    addiu $v1, $v1, %lo(paddock_turn_x)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x0($v1)
    andi $v0, $a0, 0x4
.L800AB0A8:
    beq $v0, $zero, .L800AB0CC
     andi $v0, $a0, 0x1
    lui $v1, %hi(paddock_turn_z)
    addiu $v1, $v1, %lo(paddock_turn_z)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($v1)
    andi $v0, $a0, 0x1
.L800AB0CC:
    beq $v0, $zero, .L800AB0F0
     andi $v0, $a0, 0x8
    lui $v1, %hi(paddock_turn_z)
    addiu $v1, $v1, %lo(paddock_turn_z)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x0($v1)
    andi $v0, $a0, 0x8
.L800AB0F0:
    beq $v0, $zero, .L800AB11C
     andi $v0, $a0, 0x2
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, -0x14
    sw $v0, 0x0($s0)
    slti $v0, $v0, 0x96
    beq $v0, $zero, .L800AB118
     addiu $v0, $zero, 0x96
    sw $v0, 0x0($s0)
.L800AB118:
    andi $v0, $a0, 0x2
.L800AB11C:
    beq $v0, $zero, .L800AB154
     andi $v0, $a0, 0x80
    lui $v1, %hi(paddock_place_z)
    addiu $v1, $v1, %lo(paddock_place_z)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x14
    sw $v0, 0x0($v1)
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800AB154
     andi $v0, $a0, 0x80
    addiu $v0, $zero, 0x800
    sw $v0, 0x0($v1)
    andi $v0, $a0, 0x80
.L800AB154:
    beq $v0, $zero, .L800AB188
     andi $v0, $a0, 0x20
    lui $v1, %hi(paddock_place_x)
    addiu $v1, $v1, %lo(paddock_place_x)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x14
    sw $v0, 0x0($v1)
    slti $v0, $v0, -0x400
    beq $v0, $zero, .L800AB184
     addiu $v0, $zero, -0x400
    sw $v0, 0x0($v1)
.L800AB184:
    andi $v0, $a0, 0x20
.L800AB188:
    beq $v0, $zero, .L800AB1C0
     andi $v0, $a0, 0x10
    lui $v1, %hi(paddock_place_x)
    addiu $v1, $v1, %lo(paddock_place_x)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x14
    sw $v0, 0x0($v1)
    slti $v0, $v0, 0x401
    bne $v0, $zero, .L800AB1C0
     andi $v0, $a0, 0x10
    addiu $v0, $zero, 0x400
    sw $v0, 0x0($v1)
    andi $v0, $a0, 0x10
.L800AB1C0:
    beq $v0, $zero, .L800AB1F4
     andi $v0, $a0, 0x40
    lui $v1, %hi(paddock_place_y)
    addiu $v1, $v1, %lo(paddock_place_y)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x14
    sw $v0, 0x0($v1)
    slti $v0, $v0, -0x400
    beq $v0, $zero, .L800AB1F0
     addiu $v0, $zero, -0x400
    sw $v0, 0x0($v1)
.L800AB1F0:
    andi $v0, $a0, 0x40
.L800AB1F4:
    beq $v0, $zero, .L800AB22C
     andi $v0, $a0, 0x100
    lui $v1, %hi(paddock_place_y)
    addiu $v1, $v1, %lo(paddock_place_y)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x14
    sw $v0, 0x0($v1)
    slti $v0, $v0, 0x401
    bne $v0, $zero, .L800AB22C
     andi $v0, $a0, 0x100
    addiu $v0, $zero, 0x400
    sw $v0, 0x0($v1)
    andi $v0, $a0, 0x100
.L800AB22C:
    beq $v0, $zero, .L800AB28C
     addiu $v0, $zero, 0x384
    lui $at, %hi(paddock_place_z)
    sw $v0, %lo(paddock_place_z)($at)
    addiu $v0, $zero, 0xF0
    lui $at, %hi(paddock_place_y)
    sw $v0, %lo(paddock_place_y)($at)
    addiu $v0, $zero, 0x140
    lui $at, %hi(paddock_place_x)
    sw $v0, %lo(paddock_place_x)($at)
    j .L800AB28C
     nop
.L800AB25C:
    lui $v0, %hi(race_frames)
    lw $v0, %lo(race_frames)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800AB28C
     nop
    lui $v1, %hi(paddock_turn_y)
    addiu $v1, $v1, %lo(paddock_turn_y)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($v1)
.L800AB28C:
    lui $s5, %hi(race_models)
    addiu $s5, $s5, %lo(race_models)
    lui $s2, %hi(paddock_animation_frame)
    addiu $s2, $s2, %lo(paddock_animation_frame)
    lw $v0, 0x0($s5)
    lui $v1, %hi(paddock_turn_x)
    lw $v1, %lo(paddock_turn_x)($v1)
    lh $a0, 0x90($s4)
    subu $v1, $zero, $v1
    lw $a1, 0x4($v0)
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    sb $v1, 0x5($s3)
    addu $v0, $v0, $a1
    sb $v1, 0x5($v0)
    lw $v0, 0x0($s5)
    lui $v1, %hi(paddock_turn_y)
    lw $v1, %lo(paddock_turn_y)($v1)
    lh $a0, 0x90($s4)
    subu $v1, $zero, $v1
    lw $a1, 0x4($v0)
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    sb $v1, 0x6($s3)
    addu $v0, $v0, $a1
    sb $v1, 0x6($v0)
    lw $v0, 0x0($s5)
    lui $v1, %hi(paddock_turn_z)
    lw $v1, %lo(paddock_turn_z)($v1)
    lh $a0, 0x90($s4)
    subu $v1, $zero, $v1
    lw $a1, 0x4($v0)
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    sb $v1, 0x7($s3)
    addu $v0, $v0, $a1
    sb $v1, 0x7($v0)
    lw $v0, 0x0($s2)
    nop
    addiu $a0, $v0, 0x100
    sll $v0, $s6, 4
    addu $v0, $v0, $a2
    sw $a0, 0x0($s2)
    lhu $v1, 0x0($v0)
    sra $v0, $a0, 8
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800AB35C
     andi $v0, $a0, 0xFF
    sw $v0, 0x0($s2)
.L800AB35C:
    addu $a0, $s3, $zero
    addiu $a1, $sp, 0x10
    addu $a2, $s6, $zero
    lui $s1, %hi(D_1F800000)
    lw $a3, 0x0($s2)
    addiu $s0, $zero, 0x3
    sw $s0, %lo(D_1F800000)($s1)
    jal ModelPose
     sra $a3, $a3, 8
    jal ModelDraw
     addu $a0, $s3, $zero
    addiu $a1, $sp, 0x10
    addu $a2, $s6, $zero
    sw $s0, %lo(D_1F800000)($s1)
    lw $a3, 0x0($s2)
    lh $v1, 0x90($s4)
    lw $v0, 0x0($s5)
    sra $a3, $a3, 8
    sll $a0, $v1, 3
    addu $a0, $a0, $v1
    lw $v0, 0x4($v0)
    sll $a0, $a0, 2
    jal ModelPose
     addu $a0, $v0, $a0
    lh $v0, 0x90($s4)
    lw $v1, 0x0($s5)
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    lw $v0, 0x4($v1)
    sll $a0, $a0, 2
    jal ModelDraw
     addu $a0, $v0, $a0
    jal PopMatrix
     nop
    lw $ra, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine chocobo 800AB410 SetUpBettingCards
# WHAT IT DOES: chooses the three prizes of a race and lays out the board.
# HOW: draws from the list of the class until there are three different ones. At most one of them is rare, and some come up
#      only when the player has 1000 GP. They are sorted, but the rare one goes last. Seven cards carry the first prize,
#      five the second and three the third, shuffled by a hundred swaps.
# Entry: nothing. Exit: nothing; the money the tickets are paid from is set, and the first racer is shown.
.section .text.SetUpBettingCards, "ax", @progbits
.globl SetUpBettingCards
SetUpBettingCards:
    addiu $sp, $sp, -0xB8
    lui $v1, %hi(race_class)
    lw $v1, %lo(race_class)($v1)
    addiu $v0, $zero, 0x1
    sw $ra, 0xB4($sp)
    sw $s6, 0xB0($sp)
    sw $s5, 0xAC($sp)
    sw $s4, 0xA8($sp)
    sw $s3, 0xA4($sp)
    sw $s2, 0xA0($sp)
    sw $s1, 0x9C($sp)
    beq $v1, $v0, .L800AB48C
     sw $s0, 0x98($sp)
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L800AB460
     nop
    beq $v1, $zero, .L800AB47C
     addu $s1, $zero, $zero
    j .L800AB4C0
     nop
.L800AB460:
    addiu $v0, $zero, 0x2
    beq $v1, $v0, .L800AB49C
     addiu $v0, $zero, 0x3
    beq $v1, $v0, .L800AB4AC
     addu $s1, $zero, $zero
    j .L800AB4C0
     nop
.L800AB47C:
    lui $v0, %hi(prize_offers_class_0)
    addiu $v0, $v0, %lo(prize_offers_class_0)
    j .L800AB4B4
     nop
.L800AB48C:
    lui $v0, %hi(prize_offers_class_1)
    addiu $v0, $v0, %lo(prize_offers_class_1)
    j .L800AB4B4
     nop
.L800AB49C:
    lui $v0, %hi(prize_offers_class_2)
    addiu $v0, $v0, %lo(prize_offers_class_2)
    j .L800AB4B4
     nop
.L800AB4AC:
    lui $v0, %hi(prize_offers_class_3)
    addiu $v0, $v0, %lo(prize_offers_class_3)
.L800AB4B4:
    lui $at, %hi(race_prize_offers)
    sw $v0, %lo(race_prize_offers)($at)
    addu $s1, $zero, $zero
.L800AB4C0:
    addu $s2, $zero, $zero
    addiu $s3, $zero, -0x1
    lui $v0, %hi(race_prize_offers)
    addiu $v0, $v0, %lo(race_prize_offers)
    addu $s6, $v0, $zero
    lui $v0, %hi(race_prizes)
    addiu $v0, $v0, %lo(race_prizes)
    addu $s0, $v0, $zero
    lw $v0, 0x0($s6)
    addu $s5, $s0, $zero
    lw $s4, 0x0($v0)
    addiu $v0, $v0, 0x4
    sw $v0, 0x0($s6)
    addiu $v0, $zero, -0x1
    lui $at, %hi(D_800B7464)
    sw $v0, %lo(D_800B7464)($at)
    lui $at, %hi(D_800B7460)
    sw $v0, %lo(D_800B7460)($at)
    sw $v0, 0x0($s0)
.L800AB50C:
    jal func_80042DA8
     nop
    div $zero, $v0, $s4
    bne $s4, $zero, .L800AB524
     nop
    break 7
.L800AB524:
    addiu $at, $zero, -0x1
    bne $s4, $at, .L800AB53C
     lui $at, 0x8000
    bne $v0, $at, .L800AB53C
     nop
    break 6
.L800AB53C:
    mfhi $v1
    lw $v0, 0x0($s6)
    sll $v1, $v1, 2
    addu $a0, $v1, $v0
    lbu $a1, 0x0($a0)
    lw $v0, 0x0($s5)
    nop
    beq $a1, $v0, .L800AB634
     addiu $v0, $zero, 0x3
    lw $v0, 0x4($s5)
    nop
    beq $a1, $v0, .L800AB634
     addiu $v0, $zero, 0x3
    lw $v0, 0x8($s5)
    nop
    beq $a1, $v0, .L800AB634
     addiu $v0, $zero, 0x3
    lbu $v0, 0x1($a0)
    nop
    beq $v0, $zero, .L800AB5F0
     nop
    beq $s2, $zero, .L800AB5A8
     nop
    lbu $v0, 0x3($a0)
    nop
    bne $v0, $zero, .L800AB634
     addiu $v0, $zero, 0x3
.L800AB5A8:
    lui $v0, %hi(has_enough_gp)
    lw $v0, %lo(has_enough_gp)($v0)
    nop
    beq $v0, $zero, .L800AB5C8
     nop
    sw $a1, 0x0($s0)
    addiu $s0, $s0, 0x4
    addiu $s1, $s1, 0x1
.L800AB5C8:
    lw $v0, 0x0($s6)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x3($v1)
    nop
    beq $v0, $zero, .L800AB62C
     slti $v0, $s1, 0x3
    lbu $s3, 0x0($v1)
    j .L800AB62C
     addiu $s2, $zero, -0x1
.L800AB5F0:
    beq $s2, $zero, .L800AB608
     nop
    lbu $v0, 0x3($a0)
    nop
    bne $v0, $zero, .L800AB634
     addiu $v0, $zero, 0x3
.L800AB608:
    sw $a1, 0x0($s0)
    addiu $s0, $s0, 0x4
    lbu $v0, 0x3($a0)
    nop
    beq $v0, $zero, .L800AB628
     addiu $s1, $s1, 0x1
    lbu $s3, 0x0($a0)
    addiu $s2, $zero, -0x1
.L800AB628:
    slti $v0, $s1, 0x3
.L800AB62C:
    beq $v0, $zero, .L800AB63C
     addiu $v0, $zero, 0x3
.L800AB634:
    bne $s1, $v0, .L800AB50C
     nop
.L800AB63C:
    lui $a1, %hi(race_prizes)
    addiu $a1, $a1, %lo(race_prizes)
    lw $a0, 0x0($a1)
    lw $v1, 0x4($a1)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800AB664
     addiu $a2, $a1, 0x4
    sw $v1, 0x0($a1)
    sw $a0, 0x4($a1)
.L800AB664:
    lw $a0, 0x4($a1)
    lw $v1, 0x8($a1)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800AB684
     addiu $s1, $zero, 0x1
    sw $v1, 0x4($a1)
    sw $a0, 0x8($a1)
.L800AB684:
    lw $a0, 0x0($a1)
    lw $v1, 0x0($a2)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800AB6A4
     nop
    sw $v1, 0x0($a1)
    sw $a0, 0x0($a2)
.L800AB6A4:
    lw $a0, 0x4($a1)
    lw $v1, 0x4($a2)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800AB6C4
     nop
    sw $v1, 0x4($a1)
    sw $a0, 0x4($a2)
.L800AB6C4:
    lw $a0, 0x0($a1)
    lw $v1, 0x0($a2)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800AB6E4
     nop
    sw $v1, 0x0($a1)
    sw $a0, 0x0($a2)
.L800AB6E4:
    lw $a0, 0x4($a1)
    lw $v1, 0x4($a2)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800AB704
     nop
    sw $v1, 0x4($a1)
    sw $a0, 0x4($a2)
.L800AB704:
    addiu $s1, $s1, 0x2
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800AB684
     addiu $v0, $zero, -0x1
    beq $s3, $v0, .L800AB778
     nop
    lui $v1, %hi(race_prizes)
    addiu $v1, $v1, %lo(race_prizes)
    lw $v0, 0x0($v1)
    nop
    bne $v0, $s3, .L800AB74C
     nop
    lui $v0, %hi(D_800B7464)
    lw $v0, %lo(D_800B7464)($v0)
    lui $at, %hi(D_800B7464)
    sw $s3, %lo(D_800B7464)($at)
    j .L800AB778
     sw $v0, 0x0($v1)
.L800AB74C:
    lui $v0, %hi(D_800B7460)
    lw $v0, %lo(D_800B7460)($v0)
    nop
    bne $v0, $s3, .L800AB778
     nop
    lui $v0, %hi(D_800B7464)
    lw $v0, %lo(D_800B7464)($v0)
    lui $at, %hi(D_800B7464)
    sw $s3, %lo(D_800B7464)($at)
    lui $at, %hi(D_800B7460)
    sw $v0, %lo(D_800B7460)($at)
.L800AB778:
    lui $a0, %hi(race_prizes)
    addiu $a0, $a0, %lo(race_prizes)
    lw $v0, 0x0($a0)
    nop
    sw $v0, 0x10($sp)
    sw $zero, 0x50($sp)
    sw $v0, 0x14($sp)
    sw $zero, 0x54($sp)
    sw $v0, 0x18($sp)
    sw $zero, 0x58($sp)
    sw $v0, 0x1C($sp)
    sw $zero, 0x5C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x60($sp)
    sw $v0, 0x24($sp)
    sw $zero, 0x64($sp)
    sw $v0, 0x28($sp)
    sw $zero, 0x68($sp)
    addiu $v1, $zero, 0x1
    lw $v0, 0x4($a0)
    nop
    sw $v0, 0x2C($sp)
    sw $v1, 0x6C($sp)
    sw $v0, 0x30($sp)
    sw $v1, 0x70($sp)
    sw $v0, 0x34($sp)
    sw $v1, 0x74($sp)
    sw $v0, 0x38($sp)
    sw $v1, 0x78($sp)
    sw $v0, 0x3C($sp)
    sw $v1, 0x7C($sp)
    addiu $v1, $zero, 0x2
    lw $v0, 0x8($a0)
    nop
    sw $v0, 0x40($sp)
    sw $v1, 0x80($sp)
    sw $v0, 0x44($sp)
    sw $v1, 0x84($sp)
    sw $v0, 0x48($sp)
    sw $v1, 0x88($sp)
    addu $s1, $zero, $zero
    lui $s3, 0x8888
    ori $s3, $s3, 0x8889
    addiu $s2, $sp, 0x10
.L800AB828:
    jal func_80042DA8
     addiu $s1, $s1, 0x2
    mult $v0, $s3
    sra $a0, $v0, 31
    mfhi $t7
    addu $v1, $t7, $v0
    sra $v1, $v1, 3
    subu $s0, $v1, $a0
    sll $v1, $s0, 4
    subu $v1, $v1, $s0
    jal func_80042DA8
     subu $s0, $v0, $v1
    mult $v0, $s3
    sll $a1, $s0, 2
    addu $a1, $a1, $s2
    sra $a0, $v0, 31
    lw $a2, 0x0($a1)
    mfhi $t7
    addu $v1, $t7, $v0
    sra $v1, $v1, 3
    subu $a0, $v1, $a0
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    subu $a0, $v0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $s2
    lw $v0, 0x0($v1)
    nop
    sw $v0, 0x0($a1)
    lw $v0, 0x40($v1)
    sw $a2, 0x0($v1)
    lw $a2, 0x40($a1)
    sw $v0, 0x40($a1)
    jal func_80042DA8
     sw $a2, 0x40($v1)
    mult $v0, $s3
    sra $a0, $v0, 31
    mfhi $t7
    addu $v1, $t7, $v0
    sra $v1, $v1, 3
    subu $s0, $v1, $a0
    sll $v1, $s0, 4
    subu $v1, $v1, $s0
    jal func_80042DA8
     subu $s0, $v0, $v1
    mult $v0, $s3
    sll $a1, $s0, 2
    addu $a1, $a1, $s2
    sra $a0, $v0, 31
    lw $a2, 0x0($a1)
    mfhi $t7
    addu $v1, $t7, $v0
    sra $v1, $v1, 3
    subu $a0, $v1, $a0
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    subu $a0, $v0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $s2
    lw $v0, 0x0($v1)
    nop
    sw $v0, 0x0($a1)
    sw $a2, 0x0($v1)
    lw $a2, 0x40($a1)
    lw $v0, 0x40($v1)
    nop
    sw $v0, 0x40($a1)
    slti $v0, $s1, 0x64
    bne $v0, $zero, .L800AB828
     sw $a2, 0x40($v1)
    addu $t3, $zero, $zero
    lui $t6, %hi(betting_cards)
    addiu $t6, $t6, %lo(betting_cards)
    addiu $t2, $sp, 0x10
    addiu $t5, $zero, 0x2
    lui $t4, %hi(D_800D5DD0)
    addiu $t4, $t4, %lo(D_800D5DD0)
    addu $t1, $zero, $zero
    addu $t0, $zero, $zero
.L800AB964:
    sll $a1, $t3, 3
    addiu $a2, $t1, 0x78
    addu $a0, $a1, $t6
    sll $v0, $t0, 2
    addu $v0, $v0, $t2
    addiu $a1, $a1, 0x18
    sh $zero, 0x0($a0)
    sb $zero, 0x2($a0)
    sb $zero, 0x3($a0)
    lw $v1, 0x0($v0)
    addiu $s1, $zero, 0x1
    sb $v1, 0x6($a0)
    lw $v0, 0x40($v0)
    addiu $a3, $zero, 0x9
    sb $t5, 0x5($a0)
    sb $v0, 0x7($a0)
    addu $v0, $t1, $t4
    sb $a3, 0x3($v0)
    lui $at, %hi(D_800F48B3)
    addu $at, $at, $t1
    sb $a3, %lo(D_800F48B3)($at)
.L800AB9B8:
    addu $v1, $a1, $t6
    addu $v0, $t0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $t2
    sh $zero, 0x0($v1)
    sb $zero, 0x2($v1)
    sb $zero, 0x3($v1)
    lw $a0, 0x0($v0)
    nop
    sb $a0, 0x6($v1)
    addiu $a0, $a1, 0x18
    addiu $a1, $a1, 0x30
    lw $v0, 0x40($v0)
    addu $a0, $a0, $t6
    sb $t5, 0x5($v1)
    sb $v0, 0x7($v1)
    addu $v0, $a2, $t4
    sb $a3, 0x3($v0)
    addiu $v0, $s1, 0x1
    addu $v0, $t0, $v0
    sll $v0, $v0, 2
    addu $v0, $v0, $t2
    lui $at, %hi(D_800F48B3)
    addu $at, $at, $a2
    sb $a3, %lo(D_800F48B3)($at)
    sh $zero, 0x0($a0)
    sb $zero, 0x2($a0)
    sb $zero, 0x3($a0)
    lw $v1, 0x0($v0)
    addiu $s1, $s1, 0x2
    sb $v1, 0x6($a0)
    addiu $v1, $a2, 0x78
    lw $v0, 0x40($v0)
    sb $t5, 0x5($a0)
    sb $v0, 0x7($a0)
    addu $v0, $v1, $t4
    sb $a3, 0x3($v0)
    slti $v0, $s1, 0x5
    lui $at, %hi(D_800F48B3)
    addu $at, $at, $v1
    sb $a3, %lo(D_800F48B3)($at)
    bne $v0, $zero, .L800AB9B8
     addiu $a2, $a2, 0xF0
    addiu $t1, $t1, 0x28
    addiu $t3, $t3, 0x1
    slti $v0, $t3, 0x3
    bne $v0, $zero, .L800AB964
     addiu $t0, $t0, 0x5
    lui $v0, %hi(party_gil)
    addiu $v0, $v0, %lo(party_gil)
    lui $at, %hi(betting_money)
    sw $v0, %lo(betting_money)($at)
    lui $at, %hi(followed_racer)
    sw $zero, %lo(followed_racer)($at)
    lw $ra, 0xB4($sp)
    lw $s6, 0xB0($sp)
    lw $s5, 0xAC($sp)
    lw $s4, 0xA8($sp)
    lw $s3, 0xA4($sp)
    lw $s2, 0xA0($sp)
    lw $s1, 0x9C($sp)
    lw $s0, 0x98($sp)
    addiu $sp, $sp, 0xB8
    jr $ra
     nop

# @routine chocobo 800ABABC TurnBettingCards
# WHAT IT DOES: turns and draws the fifteen cards of the board.
# HOW: a card that is to show its other side grows narrow by two a frame until it stands edge on, then wide again. Its top
#      and bottom edges slant while it turns, one way for the first side and the other way for the second. On it lies the
#      picture of the pair, and at the end the picture of the prize. The chosen card blinks.
# Entry: not 0 when, in a race with the player, the cards of pairs with the player are to show their first side.
# Exit: nothing; the packets are in the table of the picture that is built.
.section .text.TurnBettingCards, "ax", @progbits
.globl TurnBettingCards
TurnBettingCards:
    addiu $sp, $sp, -0x60
    sw $s7, 0x54($sp)
    lui $s7, %hi(betting_cards)
    addiu $s7, $s7, %lo(betting_cards)
    sw $s4, 0x48($sp)
    lui $s4, %hi(race_frame)
    addiu $s4, $s4, %lo(race_frame)
    sw $fp, 0x58($sp)
    lui $fp, 0xFF
    ori $fp, $fp, 0xFFFF
    sw $s6, 0x50($sp)
    addu $s6, $zero, $zero
    sw $s3, 0x44($sp)
    addu $s3, $zero, $zero
    sw $ra, 0x5C($sp)
    sw $s5, 0x4C($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sw $a0, 0x10($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x30($sp)
.L800ABB14:
    addu $s5, $zero, $zero
    lw $t2, 0x20($sp)
    addu $s1, $s3, $zero
    sw $zero, 0x18($sp)
    sw $zero, 0x28($sp)
    sll $s2, $t2, 3
.L800ABB2C:
    addu $a0, $s2, $s7
    lbu $v1, 0x5($a0)
    addiu $v0, $zero, 0x1
    beq $v1, $v0, .L800ABB58
     slti $v0, $v1, 0x2
    bne $v0, $zero, .L800ABC44
     addiu $v0, $zero, 0x2
    beq $v1, $v0, .L800ABBC4
     nop
    j .L800ABC40
     nop
.L800ABB58:
    lh $v1, 0x0($a0)
    nop
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L800ABC40
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0294)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A0294)($at)
    nop
    jr $v0
     nop
.L800ABB84:
    addu $v1, $s2, $s7
    addiu $v0, $zero, 0x4
    j .L800ABC3C
     sb $zero, 0x2($v1)
.L800ABB94:
    addu $v0, $s2, $s7
    addiu $v1, $zero, 0x10
    sb $v1, 0x2($v0)
    addiu $v1, $zero, 0x5
    j .L800ABC40
     sh $v1, 0x0($v0)
.L800ABBAC:
    addu $v1, $s2, $s7
    j .L800ABC3C
     addiu $v0, $zero, 0x4
.L800ABBB8:
    addu $v1, $s2, $s7
    j .L800ABC3C
     addiu $v0, $zero, 0x5
.L800ABBC4:
    lh $v1, 0x0($a0)
    nop
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L800ABC40
     sll $v0, $v1, 2
    lui $at, %hi(D_800A02B4)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A02B4)($at)
    nop
    jr $v0
     nop
.L800ABBF0:
    addu $v1, $s2, $s7
    addiu $v0, $zero, 0x6
    j .L800ABC3C
     sb $zero, 0x2($v1)
.L800ABC00:
    addu $v0, $s2, $s7
    addiu $v1, $zero, 0x10
    sb $v1, 0x2($v0)
    addiu $v1, $zero, 0x3
    j .L800ABC40
     sh $v1, 0x0($v0)
.L800ABC18:
    addu $v1, $s2, $s7
    addiu $v0, $zero, 0xFF
    j .L800ABC40
     sb $v0, 0x5($v1)
.L800ABC28:
    addu $v1, $s2, $s7
    j .L800ABC3C
     addiu $v0, $zero, 0x3
.L800ABC34:
    addu $v1, $s2, $s7
    addiu $v0, $zero, 0x6
.L800ABC3C:
    sh $v0, 0x0($v1)
.L800ABC40:
    addu $a0, $s2, $s7
.L800ABC44:
    lh $v1, 0x0($a0)
    addiu $v0, $zero, 0x4
    beq $v1, $v0, .L800ABC94
     slti $v0, $v1, 0x5
    beq $v0, $zero, .L800ABC6C
     addiu $v0, $zero, 0x3
    beq $v1, $v0, .L800ABC88
     addu $a2, $s2, $s7
    j .L800ABD10
     nop
.L800ABC6C:
    addiu $v0, $zero, 0x5
    beq $v1, $v0, .L800ABCBC
     addiu $v0, $zero, 0x6
    beq $v1, $v0, .L800ABCE4
     addiu $v1, $zero, 0xFF
    j .L800ABD10
     addu $a2, $s2, $s7
.L800ABC88:
    lbu $v0, 0x2($a0)
    j .L800ABCC8
     sb $zero, 0x4($a0)
.L800ABC94:
    lbu $v0, 0x2($a0)
    sb $zero, 0x4($a0)
    addiu $v0, $v0, 0x2
    sb $v0, 0x2($a0)
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x10
    bne $v0, $zero, .L800ABD10
     addu $a2, $s2, $s7
    j .L800ABD08
     addiu $v0, $zero, 0x1
.L800ABCBC:
    lbu $v0, 0x2($a0)
    addiu $v1, $zero, 0xFF
    sb $v1, 0x4($a0)
.L800ABCC8:
    addiu $v0, $v0, -0x2
    sb $v0, 0x2($a0)
    andi $v0, $v0, 0xFF
    bne $v0, $zero, .L800ABD10
     addu $a2, $s2, $s7
    j .L800ABD10
     sh $zero, 0x0($a0)
.L800ABCE4:
    lbu $v0, 0x2($a0)
    sb $v1, 0x4($a0)
    addiu $v0, $v0, 0x2
    sb $v0, 0x2($a0)
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x10
    bne $v0, $zero, .L800ABD10
     addu $a2, $s2, $s7
    addiu $v0, $zero, 0x2
.L800ABD08:
    sh $v0, 0x0($a0)
    addu $a2, $s2, $s7
.L800ABD10:
    lbu $v0, 0x2($a2)
    lui $a1, %hi(race_frame)
    lw $a1, %lo(race_frame)($a1)
    lw $t3, 0x28($sp)
    addiu $v0, $v0, -0x17
    subu $v0, $t3, $v0
    addu $v1, $a1, $s1
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x1C80($at)
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x1C90($at)
    lbu $v0, 0x2($a2)
    lui $a0, %hi(player_takes_part)
    lw $a0, %lo(player_takes_part)($a0)
    addiu $v0, $v0, 0x17
    addu $v0, $t3, $v0
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x1C78($at)
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x1C88($at)
    beq $a0, $zero, .L800ABDE8
     nop
    lw $t2, 0x10($sp)
    nop
    beq $t2, $zero, .L800ABDE8
     lui $v1, 0x2E80
    ori $v1, $v1, 0x8080
    addu $v0, $s5, $a1
    addu $v0, $s3, $v0
    lui $at, 0x2
    addu $at, $v0, $at
    sw $v1, -0x1C94($at)
    lw $t3, 0x30($sp)
    lw $t2, 0x18($sp)
    lui $v1, %hi(betting_pairs)
    addiu $v1, $v1, %lo(betting_pairs)
    addu $v0, $t3, $t2
    sll $v0, $v0, 3
    addu $v1, $v0, $v1
    lh $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L800ABDE0
     addiu $v0, $zero, 0x1
    lh $v0, 0x2($v1)
    nop
    bne $v0, $zero, .L800ABEC0
     addiu $v0, $zero, 0x40
    addiu $v0, $zero, 0x1
.L800ABDE0:
    j .L800ABEBC
     sb $v0, 0x5($a2)
.L800ABDE8:
    lui $v0, %hi(chosen_card_column)
    lw $v0, %lo(chosen_card_column)($v0)
    lw $t3, 0x18($sp)
    nop
    bne $t3, $v0, .L800ABE9C
     lui $v1, 0x2E80
    lui $v0, %hi(chosen_card_row)
    lw $v0, %lo(chosen_card_row)($v0)
    lw $t2, 0x20($sp)
    nop
    bne $t2, $v0, .L800ABE9C
     nop
    lui $v0, %hi(chosen_card_is_shown)
    lw $v0, %lo(chosen_card_is_shown)($v0)
    nop
    beq $v0, $zero, .L800ABE9C
     lui $a1, 0x1
    ori $a1, $a1, 0xE36C
    lui $v1, 0x1
    ori $v1, $v1, 0xE36E
    lui $a0, 0x1
    ori $a0, $a0, 0xE36D
    lw $v0, 0x0($s4)
    addiu $a2, $zero, 0x50
    addu $v0, $v0, $s1
    addu $a3, $v0, $a1
    addu $a1, $v0, $v1
    lui $v1, %hi(chosen_card_blink)
    lw $v1, %lo(chosen_card_blink)($v1)
    nop
    andi $v1, $v1, 0x8
    beq $v1, $zero, .L800ABE70
     addu $v0, $v0, $a0
    addiu $a2, $zero, 0xB0
.L800ABE70:
    sb $a2, 0x0($v0)
    sb $a2, 0x0($a1)
    sb $a2, 0x0($a3)
    lw $v0, 0x0($s4)
    addiu $v1, $zero, 0x2E
    addu $v0, $v0, $s1
    lui $at, 0x2
    addu $at, $v0, $at
    sb $v1, -0x1C91($at)
    j .L800ABEC0
     addiu $v0, $zero, 0x40
.L800ABE9C:
    lui $v0, %hi(race_frame)
    lw $v0, %lo(race_frame)($v0)
    ori $v1, $v1, 0x8080
    addu $v0, $s5, $v0
    addu $v0, $s3, $v0
    lui $at, 0x2
    addu $at, $v0, $at
    sw $v1, -0x1C94($at)
.L800ABEBC:
    addiu $v0, $zero, 0x40
.L800ABEC0:
    lw $v1, 0x0($s4)
    addu $s0, $s2, $s7
    addu $v1, $v1, $s1
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x1C7C($at)
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x1C8C($at)
    lw $v1, 0x0($s4)
    addiu $v0, $zero, 0x62
    addu $v1, $v1, $s1
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x1C74($at)
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x1C84($at)
    lbu $v0, 0x4($s0)
    nop
    bne $v0, $zero, .L800AC01C
     addiu $a0, $zero, 0x1
    addiu $a1, $zero, 0x1
    addiu $a2, $zero, 0x240
    jal GetTPage
     addiu $a3, $zero, 0x100
    addiu $a0, $zero, 0x140
    lw $v1, 0x0($s4)
    nop
    addu $v1, $v1, $s1
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x1C82($at)
    jal GetClut
     addiu $a1, $zero, 0x1EA
    lw $v1, 0x0($s4)
    nop
    addu $v1, $v1, $s1
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x1C8A($at)
    lui $at, 0x2
    addu $at, $v1, $at
    sb $zero, -0x1C83($at)
    lui $at, 0x2
    addu $at, $v1, $at
    sb $zero, -0x1C8B($at)
    lw $v1, 0x0($s4)
    addiu $v0, $zero, 0x22
    addu $v1, $v1, $s1
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x1C73($at)
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x1C7B($at)
    lbu $v0, 0x2($s0)
    lw $v1, 0x0($s4)
    srl $v0, $v0, 2
    addu $v1, $v1, $s1
    subu $v0, $s6, $v0
    addiu $v0, $v0, 0x2D
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x1C8E($at)
    lbu $v0, 0x2($s0)
    nop
    srl $v0, $v0, 2
    addu $v0, $v0, $s6
    addiu $v0, $v0, 0x25
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x1C86($at)
    lbu $v0, 0x2($s0)
    nop
    srl $v0, $v0, 2
    addu $v0, $v0, $s6
    addiu $v0, $v0, 0x47
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x1C7E($at)
    lbu $v0, 0x2($s0)
    nop
    srl $v0, $v0, 2
    subu $v0, $s6, $v0
    j .L800AC120
     addiu $v0, $v0, 0x4F
.L800AC01C:
    addiu $a1, $zero, 0x1
    addiu $a2, $zero, 0x240
    jal GetTPage
     addiu $a3, $zero, 0x100
    addiu $a0, $zero, 0x140
    lw $v1, 0x0($s4)
    nop
    addu $v1, $v1, $s1
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x1C82($at)
    jal GetClut
     addiu $a1, $zero, 0x1EB
    lw $v1, 0x0($s4)
    nop
    addu $v1, $v1, $s1
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x1C8A($at)
    addiu $v0, $zero, 0x22
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x1C83($at)
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x1C8B($at)
    lw $v1, 0x0($s4)
    addiu $v0, $zero, 0x44
    addu $v1, $v1, $s1
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x1C73($at)
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x1C7B($at)
    lbu $v0, 0x2($s0)
    lw $v1, 0x0($s4)
    srl $v0, $v0, 2
    addu $v1, $v1, $s1
    addu $v0, $v0, $s6
    addiu $v0, $v0, 0x25
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x1C8E($at)
    lbu $v0, 0x2($s0)
    nop
    srl $v0, $v0, 2
    subu $v0, $s6, $v0
    addiu $v0, $v0, 0x2D
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x1C86($at)
    lbu $v0, 0x2($s0)
    nop
    srl $v0, $v0, 2
    subu $v0, $s6, $v0
    addiu $v0, $v0, 0x4F
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x1C7E($at)
    lbu $v0, 0x2($s0)
    nop
    srl $v0, $v0, 2
    addu $v0, $v0, $s6
    addiu $v0, $v0, 0x47
.L800AC120:
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x1C76($at)
    lui $v0, 0x1
    ori $v0, $v0, 0xE5C0
    lui $a0, 0x1
    lui $v1, %hi(race_frame)
    lw $v1, %lo(race_frame)($v1)
    ori $a0, $a0, 0xE368
    addu $v1, $s5, $v1
    addu $v0, $v1, $v0
    addu $a3, $s3, $v0
    addu $v1, $v1, $a0
    addu $a2, $s3, $v1
    addiu $t0, $a2, 0x20
.L800AC15C:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800AC15C
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addiu $a2, $zero, 0x280
    jal GetTPage
     addiu $a3, $zero, 0x100
    lw $v1, 0x0($s4)
    nop
    addu $v1, $v1, $s1
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x1A2A($at)
    addiu $v0, $zero, 0x7A24
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x1A32($at)
    lbu $v0, 0x28($sp)
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x1A24($at)
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x1A34($at)
    lw $t3, 0x28($sp)
    lw $v0, 0x0($s4)
    addiu $v1, $t3, 0x22
    addu $v0, $v0, $s1
    lui $at, 0x2
    addu $at, $v0, $at
    sb $v1, -0x1A1C($at)
    lui $at, 0x2
    addu $at, $v0, $at
    sb $v1, -0x1A2C($at)
    lw $v0, 0x0($s4)
    addiu $v1, $s6, 0x68
    addu $v0, $v0, $s1
    lui $at, 0x2
    addu $at, $v0, $at
    sb $v1, -0x1A2B($at)
    lui $at, 0x2
    addu $at, $v0, $at
    sb $v1, -0x1A33($at)
    lw $v0, 0x0($s4)
    addiu $v1, $s6, -0x76
    addu $v0, $v0, $s1
    lui $at, 0x2
    addu $at, $v0, $at
    sb $v1, -0x1A1B($at)
    lui $at, 0x2
    addu $at, $v0, $at
    sb $v1, -0x1A23($at)
    addu $v0, $s2, $s7
    lbu $v0, 0x3($v0)
    nop
    beq $v0, $zero, .L800AC430
     lui $v0, 0x1
    ori $v0, $v0, 0xE818
    lui $a0, 0x1
    lw $v1, 0x0($s4)
    ori $a0, $a0, 0xE368
    addu $v1, $s5, $v1
    addu $v0, $v1, $v0
    addu $a3, $s3, $v0
    addu $v1, $v1, $a0
    addu $a2, $s3, $v1
    addiu $t0, $a2, 0x20
.L800AC29C:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800AC29C
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addiu $a2, $zero, 0x280
    jal GetTPage
     addiu $a3, $zero, 0x100
    addu $a0, $s2, $s7
    lw $v1, 0x0($s4)
    lui $a2, 0x2E80
    addu $v1, $v1, $s1
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x17D2($at)
    addiu $v0, $zero, 0x7A64
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x17DA($at)
    addiu $v0, $zero, 0xD0
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x17CC($at)
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x17DC($at)
    lw $v1, 0x0($s4)
    addiu $v0, $zero, 0xF2
    addu $v1, $v1, $s1
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x17C4($at)
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x17D4($at)
    lbu $v1, 0x7($a0)
    ori $a2, $a2, 0x8080
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lw $v1, 0x0($s4)
    addiu $v0, $v0, -0x70
    addu $v1, $v1, $s1
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x17D3($at)
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x17DB($at)
    lbu $v1, 0x7($a0)
    lui $a1, 0x1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lw $v1, 0x0($s4)
    addiu $v0, $v0, -0x4E
    addu $v1, $v1, $s1
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x17C3($at)
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x17CB($at)
    lw $v0, 0x0($s4)
    ori $a1, $a1, 0xE818
    addu $v0, $s5, $v0
    addu $v0, $s3, $v0
    lui $at, 0x2
    addu $at, $v0, $at
    sw $a2, -0x17E4($at)
    lw $a3, 0x0($s4)
    lui $a2, 0xFF00
    addu $a0, $s5, $a3
    addu $a0, $s3, $a0
    addu $a0, $a0, $a1
    addu $a1, $s5, $a1
    addu $a1, $a3, $a1
    addu $a1, $a1, $s3
    lw $v0, 0x0($a0)
    lw $v1, 0xFA8($a3)
    and $v0, $v0, $a2
    and $v1, $v1, $fp
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, 0xFA8($a3)
    and $a1, $a1, $fp
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0xFA8($a3)
.L800AC430:
    lui $a0, 0x1
    ori $a0, $a0, 0xE5C0
    lui $a1, 0x1
    ori $a1, $a1, 0xE368
    addiu $s2, $s2, 0x18
    addiu $s1, $s1, 0x78
    lui $t1, 0xFF00
    lw $t2, 0x28($sp)
    lui $t0, %hi(race_frame)
    lw $t0, %lo(race_frame)($t0)
    addiu $t2, $t2, 0x22
    addu $a3, $s5, $t0
    addu $a3, $s3, $a3
    addu $a2, $a3, $a0
    addu $a0, $s5, $a0
    addu $a0, $t0, $a0
    addu $a0, $a0, $s3
    and $a0, $a0, $fp
    addu $a3, $a3, $a1
    addu $a1, $s5, $a1
    addu $a1, $t0, $a1
    addu $a1, $a1, $s3
    sw $t2, 0x28($sp)
    lw $v0, 0x0($a2)
    lw $v1, 0xFAC($t0)
    and $v0, $v0, $t1
    and $v1, $v1, $fp
    or $v0, $v0, $v1
    sw $v0, 0x0($a2)
    lw $t3, 0x18($sp)
    lw $v0, 0xFAC($t0)
    addiu $t3, $t3, 0x1
    and $v0, $v0, $t1
    or $v0, $v0, $a0
    sw $t3, 0x18($sp)
    sw $v0, 0xFAC($t0)
    lw $v0, 0x0($a3)
    lw $v1, 0xFB0($t0)
    and $v0, $v0, $t1
    and $v1, $v1, $fp
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0xFB0($t0)
    and $a1, $a1, $fp
    and $v0, $v0, $t1
    or $v0, $v0, $a1
    sw $v0, 0xFB0($t0)
    slti $v0, $t3, 0x5
    bne $v0, $zero, .L800ABB2C
     addiu $s5, $s5, 0x78
    addiu $s6, $s6, 0x22
    addiu $s3, $s3, 0x28
    lw $t2, 0x30($sp)
    lw $t3, 0x20($sp)
    addiu $t2, $t2, 0x5
    addiu $t3, $t3, 0x1
    slti $v0, $t3, 0x3
    sw $t2, 0x30($sp)
    bne $v0, $zero, .L800ABB14
     sw $t3, 0x20($sp)
    lw $ra, 0x5C($sp)
    lw $fp, 0x58($sp)
    lw $s7, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @table chocobo 800A0294 D_800A0294
.section .rodata.D_800A0294, "a", @progbits
.globl D_800A0294
D_800A0294:
    .word .L800ABB84
    .word .L800ABC18
    .word .L800ABB94
    .word .L800ABBAC
    .word .L800ABC40
    .word .L800ABC40
    .word .L800ABBB8

# @table chocobo 800A02B4 D_800A02B4
.section .rodata.D_800A02B4, "a", @progbits
.globl D_800A02B4
D_800A02B4:
    .word .L800ABBF0
    .word .L800ABC00
    .word .L800ABC18
    .word .L800ABC40
    .word .L800ABC28
    .word .L800ABC34
    .word .L800ABC40
