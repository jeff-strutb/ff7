# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800AA2D4 UpdateBoardSound
# WHAT IT DOES: Lets the snowboard sound as the rider's step and the ground ask for.
# HOW: saucer_step_board_sounds gives the sound of each step. In the air there is none, and the common one is another on ground with
#      bit 4. Command 40 starts a sound, 164 stops it, 160 sets how loud it is: an eighth of the speed, 127 at most.
#      A command is only given when something changes.
# Entry: the rider. Exit: nothing.
.section .text.UpdateBoardSound, "ax", @progbits
.globl UpdateBoardSound
UpdateBoardSound:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x20($sp)
    sw $s0, 0x18($sp)
    lh $v0, 0x12($s1)
    nop
    slti $v0, $v0, 0x9
    beq $v0, $zero, .L800AA348
     addu $s0, $zero, $zero
    lbu $v0, 0xC($s1)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(saucer_step_board_sounds)
    addu $at, $at, $v0
    lhu $s0, %lo(saucer_step_board_sounds)($at)
    lui $at, %hi(saucer_step_board_sounds)
    addu $at, $at, $v0
    lh $v1, %lo(saucer_step_board_sounds)($at)
    ori $v0, $zero, 0xED
    bne $v1, $v0, .L800AA34C
     sll $v0, $s0, 16
    lui $v0, %hi(saucer_ground_kind)
    lbu $v0, %lo(saucer_ground_kind)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800AA34C
     sll $v0, $s0, 16
    ori $s0, $zero, 0x105
.L800AA348:
    sll $v0, $s0, 16
.L800AA34C:
    lui $v1, %hi(saucer_board_sound)
    lh $v1, %lo(saucer_board_sound)($v1)
    sra $a0, $v0, 16
    beq $a0, $v1, .L800AA3C4
     nop
    lui $at, %hi(saucer_board_sound)
    sh $s0, %lo(saucer_board_sound)($at)
    bne $a0, $zero, .L800AA3A0
     ori $v0, $zero, 0x28
    ori $v0, $zero, 0xA4
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(saucer_board_volume)
    sh $zero, %lo(saucer_board_volume)($at)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    j .L800AA3BC
     nop
.L800AA3A0:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $a0, %lo(sound_second_value)($at)
.L800AA3BC:
    jal RunSoundCommand
     nop
.L800AA3C4:
    beq $s0, $zero, .L800AA428
     nop
    lhu $v0, 0x14($s1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 19
    addu $a0, $v0, $zero
    slti $v0, $v0, 0x80
    bne $v0, $zero, .L800AA3F4
     sll $v0, $a0, 16
    ori $a0, $zero, 0x7F
    sll $v0, $a0, 16
.L800AA3F4:
    lui $v1, %hi(saucer_board_volume)
    lh $v1, %lo(saucer_board_volume)($v1)
    sra $a1, $v0, 16
    beq $a1, $v1, .L800AA428
     ori $v0, $zero, 0xA0
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(saucer_board_volume)
    sh $a0, %lo(saucer_board_volume)($at)
    lui $at, %hi(sound_first_value)
    sw $a1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
.L800AA428:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
