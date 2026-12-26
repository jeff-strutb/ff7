# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800AEB90 AimNewFortUnit
# WHAT IT DOES: Lets the player turn a unit that was just placed, or take it back.
# HOW: Left and right turn it. One button keeps it; the other gives the money back, frees its slot and takes its number
#      back.
# Entry: nothing. Exit: fort_state is 0 when it is done.
.section .text.AimNewFortUnit, "ax", @progbits
.globl AimNewFortUnit
AimNewFortUnit:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(chosen_fort_unit)
    lh $v0, %lo(chosen_fort_unit)($v0)
    lui $a0, %hi(fort_units)
    addiu $a0, $a0, %lo(fort_units)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $v0, %hi(fort_buttons_held)
    lw $v0, %lo(fort_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L800AEBFC
     addu $s0, $v1, $a0
    lui $v0, %hi(hire_wheel_angle)
    lhu $v0, %lo(hire_wheel_angle)($v0)
    nop
    addiu $v0, $v0, -0x20
    lui $at, %hi(hire_wheel_angle)
    sh $v0, %lo(hire_wheel_angle)($at)
    sll $v0, $v0, 16
    bgez $v0, .L800AEBFC
     nop
    lui $at, %hi(hire_wheel_angle)
    sh $zero, %lo(hire_wheel_angle)($at)
.L800AEBFC:
    lui $v0, %hi(fort_buttons_held)
    lw $v0, %lo(fort_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L800AEC48
     nop
    lui $v0, %hi(hire_wheel_angle)
    lhu $v0, %lo(hire_wheel_angle)($v0)
    nop
    addiu $v0, $v0, 0x20
    lui $at, %hi(hire_wheel_angle)
    sh $v0, %lo(hire_wheel_angle)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x401
    bne $v0, $zero, .L800AEC48
     ori $v0, $zero, 0x400
    lui $at, %hi(hire_wheel_angle)
    sh $v0, %lo(hire_wheel_angle)($at)
.L800AEC48:
    lui $v0, %hi(hire_wheel_angle)
    lhu $v0, %lo(hire_wheel_angle)($v0)
    lui $v1, %hi(fort_buttons_pressed)
    lw $v1, %lo(fort_buttons_pressed)($v1)
    addiu $v0, $v0, -0x200
    andi $v1, $v1, 0x20
    sh $v0, 0x34($s0)
    sh $v0, 0x36($s0)
    lui $at, %hi(fort_aim_angle)
    sh $v0, %lo(fort_aim_angle)($at)
    beq $v1, $zero, .L800AECCC
     ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
.L800AECCC:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800AEDCC
     ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x4
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    lui $v0, %hi(fort_money)
    lw $v0, %lo(fort_money)($v0)
    lui $v1, %hi(fort_price)
    lw $v1, %lo(fort_price)($v1)
    lui $a0, %hi(chosen_fort_unit)
    lh $a0, %lo(chosen_fort_unit)($a0)
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
    addu $v0, $v0, $v1
    lui $at, %hi(fort_money)
    sw $v0, %lo(fort_money)($at)
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(fort_units)
    addiu $at, $at, %lo(fort_units)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $v0, %hi(fort_ally_count)
    lw $v0, %lo(fort_ally_count)($v0)
    lhu $v1, 0x6($s0)
    addiu $v0, $v0, -0x1
    lui $at, %hi(fort_ally_count)
    sw $v0, %lo(fort_ally_count)($at)
    lui $at, %hi(next_fort_unit_numbers)
    addiu $at, $at, %lo(next_fort_unit_numbers)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, -0x1
    bne $v0, $zero, .L800AEDB4
     addu $a0, $v0, $zero
    ori $a0, $zero, 0x63
.L800AEDB4:
    lui $at, %hi(next_fort_unit_numbers)
    addiu $at, $at, %lo(next_fort_unit_numbers)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    jal UpdateFortUnitCounts
     nop
.L800AEDCC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine condor 800AEDE0 AimFortUnit
# WHAT IT DOES: Lets the player turn a unit that shoots, after the order for it.
# HOW: Left and right turn it. One button keeps the turn, the other brings the old one back. Both close the menu.
# Entry: nothing. Exit: fort_state is 0 when it is done.
.section .text.AimFortUnit, "ax", @progbits
.globl AimFortUnit
AimFortUnit:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(chosen_fort_unit)
    lh $v0, %lo(chosen_fort_unit)($v0)
    lui $a0, %hi(fort_units)
    addiu $a0, $a0, %lo(fort_units)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $v0, %hi(fort_buttons_held)
    lw $v0, %lo(fort_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L800AEE50
     addu $s1, $v1, $a0
    lui $v0, %hi(hire_wheel_angle)
    lhu $v0, %lo(hire_wheel_angle)($v0)
    nop
    addiu $v0, $v0, -0x20
    lui $at, %hi(hire_wheel_angle)
    sh $v0, %lo(hire_wheel_angle)($at)
    sll $v0, $v0, 16
    bgez $v0, .L800AEE50
     nop
    lui $at, %hi(hire_wheel_angle)
    sh $zero, %lo(hire_wheel_angle)($at)
.L800AEE50:
    lui $v0, %hi(fort_buttons_held)
    lw $v0, %lo(fort_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L800AEE9C
     nop
    lui $v0, %hi(hire_wheel_angle)
    lhu $v0, %lo(hire_wheel_angle)($v0)
    nop
    addiu $v0, $v0, 0x20
    lui $at, %hi(hire_wheel_angle)
    sh $v0, %lo(hire_wheel_angle)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x401
    bne $v0, $zero, .L800AEE9C
     ori $v0, $zero, 0x400
    lui $at, %hi(hire_wheel_angle)
    sh $v0, %lo(hire_wheel_angle)($at)
.L800AEE9C:
    lui $v0, %hi(hire_wheel_angle)
    lhu $v0, %lo(hire_wheel_angle)($v0)
    lui $v1, %hi(fort_buttons_pressed)
    lw $v1, %lo(fort_buttons_pressed)($v1)
    addiu $v0, $v0, -0x200
    andi $v1, $v1, 0x20
    sh $v0, 0x34($s1)
    sh $v0, 0x36($s1)
    lui $at, %hi(fort_aim_angle)
    sh $v0, %lo(fort_aim_angle)($at)
    beq $v1, $zero, .L800AEF60
     ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    ori $s0, $zero, 0x1
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $s0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v0, %hi(fort_aim_range)
    lbu $v0, %lo(fort_aim_range)($v0)
    ori $v1, $zero, 0x1
    lui $at, %hi(fort_fade)
    sh $v1, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v1, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v1, %lo(fort_fade_first_buffer)($at)
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
    sb $v0, 0x14($s1)
    addiu $v0, $zero, -0x1
    lui $at, %hi(fort_cursor_mode)
    sw $s0, %lo(fort_cursor_mode)($at)
    lui $at, %hi(fort_fade)
    sh $v1, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v1, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v1, %lo(fort_fade_first_buffer)($at)
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    lui $at, %hi(fort_cursor_moved)
    sh $v1, %lo(fort_cursor_moved)($at)
.L800AEF60:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800AF014
     ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x4
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v1, $zero, 0x1
    lui $a0, %hi(fort_aim_before)
    lhu $a0, %lo(fort_aim_before)($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_cursor_mode)
    sw $v0, %lo(fort_cursor_mode)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(fort_fade)
    sh $v1, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v1, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v1, %lo(fort_fade_first_buffer)($at)
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
    lui $at, %hi(fort_fade)
    sh $v1, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v1, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v1, %lo(fort_fade_first_buffer)($at)
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    lui $at, %hi(fort_cursor_moved)
    sh $v1, %lo(fort_cursor_moved)($at)
    sh $a0, 0x34($s1)
    sh $a0, 0x36($s1)
.L800AF014:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
