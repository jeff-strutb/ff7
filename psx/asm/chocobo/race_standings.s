# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine chocobo 800A8AE8 DrawRaceStandings
# WHAT IT DOES: draws the standings, the marks of the racers on the map, the signs and the bar of the player's stamina.
# HOW: every 16th frame the racers are sorted: those that are in by their place, the others by their rank behind them. Then
#      the pictures of all six lines are set up, in a row at the top or, without the player, lower and wider apart. The
#      marks of racers that are not in yet are placed on the map; the one the camera follows is bright every other 8
#      frames, and lies on top. The two signs that the race may be left are hung in once for each racer.
# Entry: nothing. Exit: nothing; the packets are in the table of the picture that is built.
.section .text.DrawRaceStandings, "ax", @progbits
.globl DrawRaceStandings
DrawRaceStandings:
    lui $v0, %hi(race_frames)
    lw $v0, %lo(race_frames)($v0)
    addiu $sp, $sp, -0x48
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    andi $v0, $v0, 0xF
    bne $v0, $zero, .L800A8E08
     sw $s0, 0x38($sp)
    addu $t0, $zero, $zero
    addu $a0, $sp, $zero
    lui $v1, %hi(racers)
    addiu $v1, $v1, %lo(racers)
    addu $a1, $sp, $zero
.L800A8B1C:
    lh $v0, 0x7E($v1)
    nop
    beq $v0, $zero, .L800A8B38
     nop
    lh $v0, 0x70($v1)
    j .L800A8B48
     sw $v0, 0x4($a0)
.L800A8B38:
    lh $v0, 0x82($v1)
    nop
    addiu $v0, $v0, 0xA
    sw $v0, 0x4($a0)
.L800A8B48:
    sw $t0, 0x0($a1)
    lh $v0, 0x122($v1)
    nop
    beq $v0, $zero, .L800A8B68
     addiu $a2, $t0, 0x1
    lh $v0, 0x114($v1)
    j .L800A8B78
     sw $v0, 0xC($a0)
.L800A8B68:
    lh $v0, 0x126($v1)
    nop
    addiu $v0, $v0, 0xA
    sw $v0, 0xC($a0)
.L800A8B78:
    sw $a2, 0x8($a1)
    lh $v0, 0x1C6($v1)
    nop
    beq $v0, $zero, .L800A8B98
     addiu $a2, $t0, 0x2
    lh $v0, 0x1B8($v1)
    j .L800A8BA8
     sw $v0, 0x14($a0)
.L800A8B98:
    lh $v0, 0x1CA($v1)
    nop
    addiu $v0, $v0, 0xA
    sw $v0, 0x14($a0)
.L800A8BA8:
    sw $a2, 0x10($a1)
    addiu $a1, $a1, 0x18
    addiu $a0, $a0, 0x18
    addiu $t0, $t0, 0x3
    sltiu $v0, $t0, 0x6
    bne $v0, $zero, .L800A8B1C
     addiu $v1, $v1, 0x1EC
    addu $t0, $zero, $zero
    addu $v1, $zero, $zero
.L800A8BCC:
    sll $v0, $v1, 3
.L800A8BD0:
    addu $a2, $sp, $v0
    addiu $a3, $v1, 0x1
    sll $v0, $a3, 3
    addu $v0, $sp, $v0
    lw $v1, 0x4($a2)
    lw $v0, 0x4($v0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A8C2C
     addu $v1, $a3, $zero
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    sw $v0, 0x30($sp)
    sw $v1, 0x34($sp)
    lw $v0, 0x8($a2)
    lw $v1, 0xC($a2)
    sw $v0, 0x0($a2)
    sw $v1, 0x4($a2)
    lw $v0, 0x30($sp)
    lw $v1, 0x34($sp)
    sw $v0, 0x8($a2)
    sw $v1, 0xC($a2)
    addu $v1, $a3, $zero
.L800A8C2C:
    sltiu $v0, $v1, 0x5
    bne $v0, $zero, .L800A8BD0
     sll $v0, $v1, 3
    addiu $t0, $t0, 0x1
    sltiu $v0, $t0, 0x6
    bne $v0, $zero, .L800A8BCC
     addu $v1, $zero, $zero
    addu $t0, $zero, $zero
    lui $s1, %hi(racers)
    addiu $s1, $s1, %lo(racers)
    lui $t9, 0x6480
    ori $t9, $t9, 0x8080
    lui $s0, %hi(standings_pictures)
    addiu $s0, $s0, %lo(standings_pictures)
    addiu $t8, $s0, 0x4
    lui $v0, %hi(standings_numbers)
    addiu $v0, $v0, %lo(standings_numbers)
    addiu $t7, $v0, 0x4
    addu $a0, $v0, $zero
    addu $a1, $s0, $zero
    addu $t1, $zero, $zero
    lui $a3, %hi(standings_line_heights)
    addiu $a3, $a3, %lo(standings_line_heights)
    addiu $t6, $zero, 0x18
    addiu $t5, $zero, 0x10
    addiu $t4, $zero, 0x10
    addiu $t3, $zero, 0x8
    addu $t2, $sp, $zero
.L800A8C9C:
    lw $v0, 0x0($t2)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A8CEC
     addu $a2, $v1, $s1
    sh $t3, 0x8($a1)
    sh $t4, 0x8($a0)
    lw $v0, 0x0($a3)
    nop
    sh $v0, 0xA($a0)
    addiu $v0, $v0, 0x16
    j .L800A8D0C
     sh $v0, 0xA($a1)
.L800A8CEC:
    sh $t5, 0x8($a1)
    sh $t6, 0x8($a0)
    lw $v1, 0x0($a3)
    nop
    addiu $v0, $v1, 0x8C
    addiu $v1, $v1, 0xA2
    sh $v0, 0xA($a0)
    sh $v1, 0xA($a1)
.L800A8D0C:
    lh $v1, 0x92($a2)
    addiu $v0, $zero, 0xC7
    sb $v0, 0xD($a0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x30
    sb $v0, 0xC($a0)
    lh $v0, 0x7E($a2)
    nop
    beq $v0, $zero, .L800A8D5C
     addu $v1, $t1, $s0
    lh $v0, 0x70($a2)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(standings_place_pictures)
    addu $at, $at, $v0
    lw $v0, %lo(standings_place_pictures)($at)
    j .L800A8D74
     nop
.L800A8D5C:
    lh $v0, 0x80($a2)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(standings_animation_pictures)
    addu $at, $at, $v0
    lw $v0, %lo(standings_animation_pictures)($at)
.L800A8D74:
    nop
    sll $v0, $v0, 5
    sb $v0, 0xC($v1)
    addiu $t1, $t1, 0x14
    addiu $a3, $a3, 0x4
    addiu $t6, $t6, 0x32
    addiu $t5, $t5, 0x32
    addiu $t4, $t4, 0x28
    addiu $t3, $t3, 0x28
    addiu $t2, $t2, 0x8
    addiu $v0, $zero, 0xDF
    sb $v0, 0xD($a1)
    addiu $v0, $zero, 0x3D67
    sh $v0, 0xE($a0)
    lhu $v0, 0x92($a2)
    addiu $t0, $t0, 0x1
    addiu $v0, $v0, 0xFA
    sll $v0, $v0, 6
    ori $v0, $v0, 0x27
    sh $v0, 0xE($a1)
    addiu $v0, $zero, 0x18
    sh $v0, 0x12($a0)
    sh $v0, 0x10($a0)
    addiu $v0, $zero, 0x20
    sh $v0, 0x12($a1)
    sh $v0, 0x10($a1)
    sw $t9, 0x0($t7)
    sw $t9, 0x0($t8)
    addiu $t8, $t8, 0x14
    addiu $t7, $t7, 0x14
    addiu $v0, $zero, 0x4
    sb $v0, 0x3($a0)
    addiu $a0, $a0, 0x14
    sb $v0, 0x3($a1)
    sltiu $v0, $t0, 0x6
    bne $v0, $zero, .L800A8C9C
     addiu $a1, $a1, 0x14
.L800A8E08:
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A8F6C
     nop
    lui $v0, %hi(D_800B762C)
    lh $v0, %lo(D_800B762C)($v0)
    nop
    beq $v0, $zero, .L800A8E94
     nop
    lui $a3, %hi(automatic_sign)
    addiu $a3, $a3, %lo(automatic_sign)
    lui $v0, %hi(course_packet_count)
    lw $v0, %lo(course_packet_count)($v0)
    addiu $t0, $a3, 0x20
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(race_frame)
    lw $v0, %lo(race_frame)($v0)
    sll $v1, $v1, 3
    addu $v0, $v0, $v1
    addiu $a2, $v0, 0x4010
.L800A8E60:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($a2)
    sw $v1, 0x4($a2)
    sw $a0, 0x8($a2)
    sw $a1, 0xC($a2)
    addiu $a3, $a3, 0x10
    bne $a3, $t0, .L800A8E60
     addiu $a2, $a2, 0x10
    j .L800A8EF0
     nop
.L800A8E94:
    lui $a3, %hi(manual_sign)
    addiu $a3, $a3, %lo(manual_sign)
    lui $v0, %hi(course_packet_count)
    lw $v0, %lo(course_packet_count)($v0)
    addiu $t0, $a3, 0x20
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(race_frame)
    lw $v0, %lo(race_frame)($v0)
    sll $v1, $v1, 3
    addu $v0, $v0, $v1
    addiu $a2, $v0, 0x4010
.L800A8EC4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($a2)
    sw $v1, 0x4($a2)
    sw $a0, 0x8($a2)
    sw $a1, 0xC($a2)
    addiu $a3, $a3, 0x10
    bne $a3, $t0, .L800A8EC4
     addiu $a2, $a2, 0x10
.L800A8EF0:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($a2)
    sw $v1, 0x4($a2)
    lui $t1, 0xFF
    lui $t2, %hi(course_packet_count)
    addiu $t2, $t2, %lo(course_packet_count)
    ori $t1, $t1, 0xFFFF
    lui $t0, 0xFF00
    lw $a2, 0x0($t2)
    lui $a1, %hi(race_frame)
    lw $a1, %lo(race_frame)($a1)
    sll $v1, $a2, 2
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    addu $a3, $v1, $a1
    addiu $v1, $v1, 0x4010
    addu $v1, $a1, $v1
    and $v1, $v1, $t1
    lw $a0, 0x4010($a3)
    lw $v0, 0x8($a1)
    and $a0, $a0, $t0
    and $v0, $v0, $t1
    or $a0, $a0, $v0
    sw $a0, 0x4010($a3)
    lw $v0, 0x8($a1)
    addiu $a2, $a2, 0x1
    and $v0, $v0, $t0
    or $v0, $v0, $v1
    sw $v0, 0x8($a1)
    sw $a2, 0x0($t2)
.L800A8F6C:
    addu $t6, $zero, $zero
    lui $t1, %hi(race_frame)
    addiu $t1, $t1, %lo(race_frame)
    lui $t3, %hi(course_packet_count)
    addiu $t3, $t3, %lo(course_packet_count)
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $t5, 0xFF00
    lui $t7, 0x1
    ori $t7, $t7, 0xC6B0
    lui $s0, 0x1
    ori $s0, $s0, 0xC6B0
    addu $t2, $zero, $zero
    addu $t9, $zero, $zero
    addu $s1, $zero, $zero
    addu $t8, $zero, $zero
.L800A8FAC:
    lui $v0, %hi(second_place_taken)
    lw $v0, %lo(second_place_taken)($v0)
    nop
    beq $v0, $zero, .L800A9228
     nop
    lw $v1, 0x0($t3)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t1)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $v0, %hi(race_frames)
    lw $v0, %lo(race_frames)($v0)
    lui $a3, %hi(leave_sign_left)
    addiu $a3, $a3, %lo(leave_sign_left)
    lw $a0, 0x0($a3)
    lw $a1, 0x4($a3)
    lw $a2, 0x8($a3)
    sw $a0, 0x4010($v1)
    sw $a1, 0x4014($v1)
    sw $a2, 0x4018($v1)
    lw $a0, 0xC($a3)
    lw $a1, 0x10($a3)
    sw $a0, 0x401C($v1)
    sw $a1, 0x4020($v1)
    andi $t4, $v0, 0x8
    beq $t4, $zero, .L800A9044
     nop
    lw $v1, 0x0($t3)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t1)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    j .L800A9064
     addiu $v0, $zero, 0x3CE7
.L800A9044:
    lw $v1, 0x0($t3)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t1)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    addiu $v0, $zero, 0x3D27
.L800A9064:
    sh $v0, 0x401E($v1)
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    bne $v0, $zero, .L800A90AC
     nop
    lw $v1, 0x0($t3)
    lw $a0, 0x0($t1)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $a0, $a0, $v0
    lhu $v0, 0x401A($a0)
    lhu $v1, 0x4018($a0)
    addiu $v0, $v0, 0x8C
    addiu $v1, $v1, 0x8
    sh $v0, 0x401A($a0)
    sh $v1, 0x4018($a0)
.L800A90AC:
    lw $a2, 0x0($t3)
    lw $a1, 0x0($t1)
    sll $a0, $a2, 2
    addu $a0, $a0, $a2
    sll $a0, $a0, 3
    addu $a3, $a0, $a1
    addiu $a0, $a0, 0x4010
    addu $a0, $a1, $a0
    and $a0, $a0, $t0
    lw $v1, 0x4010($a3)
    lw $v0, 0xC($a1)
    and $v1, $v1, $t5
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x4010($a3)
    lw $v0, 0xC($a1)
    addiu $a2, $a2, 0x1
    and $v0, $v0, $t5
    or $v0, $v0, $a0
    sw $v0, 0xC($a1)
    sll $v0, $a2, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    addu $a1, $a1, $v0
    sw $a2, 0x0($t3)
    lui $a2, %hi(leave_sign_right)
    addiu $a2, $a2, %lo(leave_sign_right)
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    sw $v0, 0x4010($a1)
    sw $v1, 0x4014($a1)
    sw $a0, 0x4018($a1)
    lw $v0, 0xC($a2)
    lw $v1, 0x10($a2)
    sw $v0, 0x401C($a1)
    sw $v1, 0x4020($a1)
    beq $t4, $zero, .L800A916C
     nop
    lw $v1, 0x0($t3)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t1)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    j .L800A918C
     addiu $v0, $zero, 0x3CE7
.L800A916C:
    lw $v1, 0x0($t3)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t1)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    addiu $v0, $zero, 0x3D27
.L800A918C:
    sh $v0, 0x401E($v1)
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    bne $v0, $zero, .L800A91D4
     nop
    lw $v1, 0x0($t3)
    lw $a0, 0x0($t1)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $a0, $a0, $v0
    lhu $v0, 0x401A($a0)
    lhu $v1, 0x4018($a0)
    addiu $v0, $v0, 0x8C
    addiu $v1, $v1, 0x12
    sh $v0, 0x401A($a0)
    sh $v1, 0x4018($a0)
.L800A91D4:
    lw $a3, 0x0($t3)
    lw $a1, 0x0($t1)
    sll $a0, $a3, 2
    addu $a0, $a0, $a3
    sll $a0, $a0, 3
    addu $a2, $a0, $a1
    addiu $a0, $a0, 0x4010
    addu $a0, $a1, $a0
    and $a0, $a0, $t0
    lw $v1, 0x4010($a2)
    lw $v0, 0xC($a1)
    and $v1, $v1, $t5
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x4010($a2)
    lw $v0, 0xC($a1)
    addiu $a3, $a3, 0x1
    and $v0, $v0, $t5
    or $v0, $v0, $a0
    sw $v0, 0xC($a1)
    sw $a3, 0x0($t3)
.L800A9228:
    lui $v0, %hi(race_has_started)
    lw $v0, %lo(race_has_started)($v0)
    nop
    beq $v0, $zero, .L800A93B8
     nop
    lw $v1, 0x0($t3)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t1)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    lui $at, %hi(standings_numbers)
    addu $at, $at, $t8
    lw $v0, %lo(standings_numbers)($at)
    lui $at, %hi(D_800B73D0)
    addu $at, $at, $t8
    lw $a0, %lo(D_800B73D0)($at)
    lui $at, %hi(D_800B73D4)
    addu $at, $at, $t8
    lw $a1, %lo(D_800B73D4)($at)
    lui $at, %hi(D_800B73D8)
    addu $at, $at, $t8
    lw $a2, %lo(D_800B73D8)($at)
    sw $v0, 0x4010($v1)
    sw $a0, 0x4014($v1)
    sw $a1, 0x4018($v1)
    sw $a2, 0x401C($v1)
    lui $at, %hi(D_800B73DC)
    addu $at, $at, $t8
    lw $v0, %lo(D_800B73DC)($at)
    nop
    sw $v0, 0x4020($v1)
    lw $a2, 0x0($t3)
    lw $a1, 0x0($t1)
    sll $a0, $a2, 2
    addu $a0, $a0, $a2
    sll $a0, $a0, 3
    addu $a3, $a0, $a1
    addiu $a0, $a0, 0x4010
    addu $a0, $a1, $a0
    and $a0, $a0, $t0
    lw $v1, 0x4010($a3)
    lw $v0, 0xC($a1)
    and $v1, $v1, $t5
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x4010($a3)
    lw $v0, 0xC($a1)
    addiu $a2, $a2, 0x1
    and $v0, $v0, $t5
    or $v0, $v0, $a0
    sw $v0, 0xC($a1)
    sll $v0, $a2, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    addu $a1, $a1, $v0
    sw $a2, 0x0($t3)
    lui $at, %hi(standings_pictures)
    addu $at, $at, $t8
    lw $v0, %lo(standings_pictures)($at)
    lui $at, %hi(D_800B7358)
    addu $at, $at, $t8
    lw $v1, %lo(D_800B7358)($at)
    lui $at, %hi(D_800B735C)
    addu $at, $at, $t8
    lw $a0, %lo(D_800B735C)($at)
    lui $at, %hi(D_800B7360)
    addu $at, $at, $t8
    lw $a2, %lo(D_800B7360)($at)
    sw $v0, 0x4010($a1)
    sw $v1, 0x4014($a1)
    sw $a0, 0x4018($a1)
    sw $a2, 0x401C($a1)
    lui $at, %hi(D_800B7364)
    addu $at, $at, $t8
    lw $v0, %lo(D_800B7364)($at)
    nop
    sw $v0, 0x4020($a1)
    lw $a3, 0x0($t3)
    lw $a1, 0x0($t1)
    sll $a0, $a3, 2
    addu $a0, $a0, $a3
    sll $a0, $a0, 3
    addu $a2, $a0, $a1
    addiu $a0, $a0, 0x4010
    addu $a0, $a1, $a0
    and $a0, $a0, $t0
    lw $v1, 0x4010($a2)
    lw $v0, 0xC($a1)
    and $v1, $v1, $t5
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x4010($a2)
    lw $v0, 0xC($a1)
    addiu $a3, $a3, 0x1
    and $v0, $v0, $t5
    or $v0, $v0, $a0
    sw $v0, 0xC($a1)
    sw $a3, 0x0($t3)
.L800A93B8:
    lui $v0, %hi(racers)
    addiu $v0, $v0, %lo(racers)
    addu $a3, $s1, $v0
    lh $v0, 0x7E($a3)
    nop
    bne $v0, $zero, .L800A9600
     lui $a0, 0x64D3
    lhu $v1, 0x10($a3)
    ori $a0, $a0, 0x19FF
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    lui $a1, 0x6B6F
    sra $v1, $v1, 31
    mfhi $s2
    sra $v0, $s2, 8
    subu $v0, $v0, $v1
    addiu $a0, $v0, 0x11A
    lw $v1, 0x0($t1)
    addiu $v0, $v0, 0x11D
    addu $a2, $v1, $t2
    lui $at, 0x2
    addu $at, $a2, $at
    sh $a0, -0x3940($at)
    lui $at, 0x2
    addu $at, $a2, $at
    sh $a0, -0x3948($at)
    lui $at, 0x2
    addu $at, $a2, $at
    sh $v0, -0x393C($at)
    lui $at, 0x2
    addu $at, $a2, $at
    sh $v0, -0x3944($at)
    lhu $v1, 0x14($a3)
    ori $a1, $a1, 0xA1FF
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a1
    lui $a0, %hi(followed_racer)
    lw $a0, %lo(followed_racer)($a0)
    sra $v1, $v1, 31
    mfhi $s2
    sra $v0, $s2, 8
    subu $v0, $v0, $v1
    addiu $v1, $v0, 0x28
    addiu $v0, $v0, 0x2B
    lui $at, 0x2
    addu $at, $a2, $at
    sh $v1, -0x3942($at)
    lui $at, 0x2
    addu $at, $a2, $at
    sh $v1, -0x3946($at)
    lui $at, 0x2
    addu $at, $a2, $at
    sh $v0, -0x393A($at)
    lui $at, 0x2
    addu $at, $a2, $at
    sh $v0, -0x393E($at)
    bne $t6, $a0, .L800A9514
     nop
    lui $v0, %hi(race_frames)
    lw $v0, %lo(race_frames)($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A9514
     nop
    lui $v1, %hi(map_mark_colours)
    addiu $v1, $v1, %lo(map_mark_colours)
    addu $v1, $t9, $v1
    lbu $v0, 0x0($v1)
    lui $at, 0x2
    addu $at, $a2, $at
    sb $v0, -0x394C($at)
    lw $v0, 0x0($t1)
    lbu $a0, 0x1($v1)
    addu $v0, $t2, $v0
    lui $at, 0x2
    addu $at, $v0, $at
    sb $a0, -0x394B($at)
    lw $v0, 0x0($t1)
    lbu $v1, 0x2($v1)
    addu $v0, $t2, $v0
    lui $at, 0x2
    addu $at, $v0, $at
    sb $v1, -0x394A($at)
    j .L800A9568
     nop
.L800A9514:
    lui $a0, %hi(map_mark_colours)
    addiu $a0, $a0, %lo(map_mark_colours)
    addu $a0, $t9, $a0
    lw $v1, 0x0($t1)
    lbu $v0, 0x0($a0)
    addu $v1, $t2, $v1
    addu $v1, $v1, $t7
    srl $v0, $v0, 1
    sb $v0, 0x4($v1)
    lw $v1, 0x0($t1)
    lbu $v0, 0x1($a0)
    addu $v1, $t2, $v1
    addu $v1, $v1, $t7
    srl $v0, $v0, 1
    sb $v0, 0x5($v1)
    lw $v1, 0x0($t1)
    lbu $v0, 0x2($a0)
    addu $v1, $t2, $v1
    addu $v1, $v1, $t7
    srl $v0, $v0, 1
    sb $v0, 0x6($v1)
.L800A9568:
    lui $v0, %hi(followed_racer)
    lw $v0, %lo(followed_racer)($v0)
    nop
    bne $t6, $v0, .L800A95C0
     nop
    lw $a1, 0x0($t1)
    nop
    addu $a0, $t2, $a1
    addu $a0, $a0, $t7
    lw $v1, 0x0($a0)
    lw $v0, 0x4($a1)
    and $v1, $v1, $t5
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    addu $v0, $a1, $s0
    sw $v1, 0x0($a0)
    lw $v1, 0x4($a1)
    and $v0, $v0, $t0
    and $v1, $v1, $t5
    or $v1, $v1, $v0
    j .L800A9600
     sw $v1, 0x4($a1)
.L800A95C0:
    lw $a1, 0x0($t1)
    nop
    addu $a0, $t2, $a1
    addu $a0, $a0, $t7
    lw $v1, 0x0($a0)
    lw $v0, 0x8($a1)
    and $v1, $v1, $t5
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    addu $v0, $a1, $s0
    sw $v1, 0x0($a0)
    lw $v1, 0x8($a1)
    and $v0, $v0, $t0
    and $v1, $v1, $t5
    or $v1, $v1, $v0
    sw $v1, 0x8($a1)
.L800A9600:
    addiu $s0, $s0, 0x18
    addiu $t2, $t2, 0x18
    addiu $t9, $t9, 0x4
    addiu $s1, $s1, 0xA4
    addiu $t6, $t6, 0x1
    slti $v0, $t6, 0x6
    bne $v0, $zero, .L800A8FAC
     addiu $t8, $t8, 0x14
    lui $a0, 0x1
    ori $a0, $a0, 0xC740
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lui $a2, 0xFF00
    lui $t0, %hi(race_frame)
    lw $t0, %lo(race_frame)($t0)
    lui $a3, %hi(racers)
    addiu $a3, $a3, %lo(racers)
    addu $a0, $t0, $a0
    lw $v1, 0x0($a0)
    lw $v0, 0xC($t0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    and $a0, $a0, $a1
    lw $v0, 0xC($t0)
    lui $v1, %hi(player_takes_part)
    lw $v1, %lo(player_takes_part)($v1)
    and $v0, $v0, $a2
    or $v0, $v0, $a0
    beq $v1, $zero, .L800A9810
     sw $v0, 0xC($t0)
    lui $v0, %hi(D_800B7614)
    lh $v0, %lo(D_800B7614)($v0)
    nop
    beq $v0, $zero, .L800A96C0
     nop
    lui $v0, %hi(race_frames)
    lw $v0, %lo(race_frames)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800A96C0
     addiu $v0, $zero, 0x3CA7
    lui $at, 0x2
    addu $at, $t0, $at
    sh $v0, -0x3832($at)
    j .L800A96DC
     lui $a0, 0x1
.L800A96C0:
    lui $v1, %hi(race_frame)
    lw $v1, %lo(race_frame)($v1)
    addiu $v0, $zero, 0x2064
    lui $at, 0x2
    addu $at, $v1, $at
    sh $v0, -0x3832($at)
    lui $a0, 0x1
.L800A96DC:
    ori $a0, $a0, 0xC7C0
    lui $t0, 0xFF
    lui $a1, %hi(race_frame)
    addiu $a1, $a1, %lo(race_frame)
    ori $t0, $t0, 0xFFFF
    lw $a2, 0x0($a1)
    lui $t1, 0xFF00
    addu $a0, $a2, $a0
    lw $v1, 0x0($a0)
    lw $v0, 0x8($a2)
    and $v1, $v1, $t1
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $v0, 0x8($a2)
    and $a0, $a0, $t0
    and $v0, $v0, $t1
    or $v0, $v0, $a0
    sw $v0, 0x8($a2)
    lw $v1, 0x68($a3)
    nop
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    lw $v1, 0x6C($a3)
    sll $v0, $v0, 2
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A9750
     nop
    break 7
.L800A9750:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A9768
     lui $at, 0x8000
    bne $v0, $at, .L800A9768
     nop
    break 6
.L800A9768:
    mflo $v0
    addiu $v1, $zero, 0xD0
    subu $t6, $v1, $v0
    slti $v0, $t6, 0xD2
    bne $v0, $zero, .L800A9788
     addu $v0, $t6, $zero
    addiu $t6, $zero, 0xD1
    addu $v0, $t6, $zero
.L800A9788:
    lui $at, 0x2
    addu $at, $a2, $at
    sh $v0, -0x3872($at)
    lui $at, 0x2
    addu $at, $a2, $at
    sh $v0, -0x3876($at)
    addiu $v0, $zero, 0xFF
    lui $at, 0x2
    addu $at, $a2, $at
    sb $v0, -0x387C($at)
    lw $v0, 0x0($a1)
    addiu $v1, $zero, 0x14
    lui $at, 0x2
    addu $at, $v0, $at
    sb $v1, -0x387B($at)
    lw $v0, 0x0($a1)
    lui $a0, 0x1
    lui $at, 0x2
    addu $at, $v0, $at
    sb $v1, -0x387A($at)
    lw $a1, 0x0($a1)
    ori $a0, $a0, 0xC780
    addu $a0, $a1, $a0
    lw $v1, 0x0($a0)
    lw $v0, 0xC($a1)
    and $v1, $v1, $t1
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $v0, 0xC($a1)
    and $a0, $a0, $t0
    and $v0, $v0, $t1
    or $v0, $v0, $a0
    sw $v0, 0xC($a1)
.L800A9810:
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine chocobo 800A9828 LoadRaceStandingsPalettes
# WHAT IT DOES: loads the palettes of the six racers for the standings and sets the colours of their marks.
# HOW: the first palette and mark take the colour of the player's own chocobo, the second ones those of the rival.
# Entry: nothing. Exit: nothing.
.section .text.LoadRaceStandingsPalettes, "ax", @progbits
.globl LoadRaceStandingsPalettes
LoadRaceStandingsPalettes:
    addiu $sp, $sp, -0xE0
    sw $ra, 0xDC($sp)
    sw $s0, 0xD8($sp)
    lui $a1, %hi(D_800A00C0)
    addiu $a1, $a1, %lo(D_800A00C0)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x13($sp)
    swr $v0, 0x10($sp)
    swl $v1, 0x17($sp)
    swr $v1, 0x14($sp)
    addu $a1, $zero, $zero
    addiu $a0, $sp, 0x10
    lui $v1, %hi(racer_palettes)
    addiu $v1, $v1, %lo(racer_palettes)
.L800A986C:
    lw $v0, 0x0($v1)
    nop
    sw $v0, 0x8($a0)
    lw $v0, 0x4($v1)
    nop
    sw $v0, 0xC($a0)
    lw $v0, 0x8($v1)
    nop
    sw $v0, 0x10($a0)
    lw $v0, 0xC($v1)
    nop
    sw $v0, 0x14($a0)
    lw $v0, 0x10($v1)
    addiu $a1, $a1, 0x6
    sw $v0, 0x18($a0)
    lw $v0, 0x14($v1)
    addiu $v1, $v1, 0x18
    sw $v0, 0x1C($a0)
    sltiu $v0, $a1, 0x30
    bne $v0, $zero, .L800A986C
     addiu $a0, $a0, 0x18
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A999C
     nop
    lui $v1, %hi(D_8009D499)
    lbu $v1, %lo(D_8009D499)($v1)
    nop
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L800A993C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A00C8)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A00C8)($at)
    nop
    jr $v0
     nop
.L800A9904:
    lui $a2, %hi(player_palette_colour_1)
    addiu $a2, $a2, %lo(player_palette_colour_1)
    j .L800A993C
     nop
.L800A9914:
    lui $a2, %hi(player_palette_colour_2)
    addiu $a2, $a2, %lo(player_palette_colour_2)
    j .L800A993C
     nop
.L800A9924:
    lui $a2, %hi(player_palette_colour_3)
    addiu $a2, $a2, %lo(player_palette_colour_3)
    j .L800A993C
     nop
.L800A9934:
    lui $a2, %hi(player_palette_plain)
    addiu $a2, $a2, %lo(player_palette_plain)
.L800A993C:
    lw $v0, 0x0($a2)
    nop
    sw $v0, 0x18($sp)
    lw $v0, 0x4($a2)
    nop
    sw $v0, 0x1C($sp)
    lw $v0, 0x8($a2)
    nop
    sw $v0, 0x20($sp)
    lw $v0, 0xC($a2)
    nop
    sw $v0, 0x24($sp)
    lw $v0, 0x10($a2)
    nop
    sw $v0, 0x28($sp)
    lw $v0, 0x14($a2)
    nop
    sw $v0, 0x2C($sp)
    lw $v0, 0x18($a2)
    nop
    sw $v0, 0x30($sp)
    lw $v0, 0x1C($a2)
    nop
    sw $v0, 0x34($sp)
.L800A999C:
    lui $s0, %hi(D_8009D49E)
    addiu $s0, $s0, %lo(D_8009D49E)
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L800A9A04
     addiu $a0, $sp, 0x10
    lui $v0, %hi(D_800B2228)
    addiu $v0, $v0, %lo(D_800B2228)
    lui $v1, %hi(player_palette_colour_3)
    lw $v1, %lo(player_palette_colour_3)($v1)
    lw $a0, 0x24($v0)
    lw $a1, 0x28($v0)
    lw $a2, 0x2C($v0)
    lw $a3, 0x30($v0)
    lw $t0, 0x34($v0)
    lw $t1, 0x38($v0)
    lw $v0, 0x3C($v0)
    sw $v1, 0x38($sp)
    sw $a0, 0x3C($sp)
    sw $a1, 0x40($sp)
    sw $a2, 0x44($sp)
    sw $a3, 0x48($sp)
    sw $t0, 0x4C($sp)
    sw $t1, 0x50($sp)
    sw $v0, 0x54($sp)
    addiu $a0, $sp, 0x10
.L800A9A04:
    jal LoadImage
     addiu $a1, $sp, 0x18
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A9A58
     nop
    lbu $v0, -0x5($s0)
    nop
    sll $v0, $v0, 2
    lui $a2, %hi(map_mark_colours)
    addiu $a2, $a2, %lo(map_mark_colours)
    lui $at, %hi(D_800B138B)
    addu $at, $at, $v0
    lwl $v1, %lo(D_800B138B)($at)
    lui $at, %hi(player_map_mark_colours)
    addu $at, $at, $v0
    lwr $v1, %lo(player_map_mark_colours)($at)
    nop
    swl $v1, 0x3($a2)
    swr $v1, 0x0($a2)
.L800A9A58:
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L800A9A80
     addiu $v0, $zero, 0x80
    lui $at, %hi(D_800B1376)
    sb $v0, %lo(D_800B1376)($at)
    lui $at, %hi(D_800B1375)
    sb $v0, %lo(D_800B1375)($at)
    lui $at, %hi(D_800B1374)
    sb $v0, %lo(D_800B1374)($at)
.L800A9A80:
    lw $ra, 0xDC($sp)
    lw $s0, 0xD8($sp)
    addiu $sp, $sp, 0xE0
    jr $ra
     nop

# @table chocobo 800A00C8 D_800A00C8
.section .rodata.D_800A00C8, "a", @progbits
.globl D_800A00C8
D_800A00C8:
    .word .L800A9934
    .word .L800A9904
    .word .L800A9914
    .word .L800A9924
    .word .L800A9934
