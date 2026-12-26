# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800AC518 ClearChasePad
# WHAT IT DOES: clears what the pad does, for the start of the chase.
# HOW: four values are set to 0.
# Entry: nothing. Exit: chase_pad_unread, chase_pad_direction, player_swing, player_out_of_control.
.section .text.ClearChasePad, "ax", @progbits
.globl ClearChasePad
ClearChasePad:
    lui $at, %hi(chase_pad_unread)
    sw $zero, %lo(chase_pad_unread)($at)
    lui $at, %hi(chase_pad_direction)
    sw $zero, %lo(chase_pad_direction)($at)
    lui $at, %hi(player_swing)
    sw $zero, %lo(player_swing)($at)
    lui $at, %hi(player_out_of_control)
    sw $zero, %lo(player_out_of_control)($at)
    jr $ra
     nop

# @routine highway 800AC540 ReadHighwayButtons
# WHAT IT DOES: reads the pad for the player.
# HOW: the direction becomes a number as on a number pad, 0 for none. Square swings the sword to one side and circle to
#      the other.
# Entry: player_out_of_control = the player has no hold. Exit: chase_pad_held the buttons, chase_pad_direction the direction, player_swing the
#      swing.
.section .text.ReadHighwayButtons, "ax", @progbits
.globl ReadHighwayButtons
ReadHighwayButtons:
    lui $v0, %hi(player_out_of_control)
    lw $v0, %lo(player_out_of_control)($v0)
    addiu $sp, $sp, -0x28
    bne $v0, $zero, .L800AC56C
     sw $ra, 0x20($sp)
    jal PadReadBoth
     ori $a0, $zero, 0x1
    lui $at, %hi(chase_pad_held)
    sw $v0, %lo(chase_pad_held)($at)
    j .L800AC578
     addu $v0, $zero, $zero
.L800AC56C:
    lui $at, %hi(chase_pad_held)
    sw $zero, %lo(chase_pad_held)($at)
    addu $v0, $zero, $zero
.L800AC578:
    bne $v0, $zero, .L800AC670
     nop
    lui $v1, %hi(chase_pad_held)
    lw $v1, %lo(chase_pad_held)($v1)
    lui $at, %hi(chase_pad_direction)
    sw $zero, %lo(chase_pad_direction)($at)
    lui $at, %hi(player_swing)
    sw $zero, %lo(player_swing)($at)
    andi $a1, $v1, 0x8000
    beq $a1, $zero, .L800AC5B0
     andi $a0, $v1, 0x2000
    ori $v0, $zero, 0x4
    lui $at, %hi(chase_pad_direction)
    sw $v0, %lo(chase_pad_direction)($at)
.L800AC5B0:
    beq $a0, $zero, .L800AC5C0
     ori $v0, $zero, 0x6
    lui $at, %hi(chase_pad_direction)
    sw $v0, %lo(chase_pad_direction)($at)
.L800AC5C0:
    andi $v0, $v1, 0x1000
    beq $v0, $zero, .L800AC5F4
     ori $v0, $zero, 0x8
    lui $at, %hi(chase_pad_direction)
    sw $v0, %lo(chase_pad_direction)($at)
    beq $a1, $zero, .L800AC5E4
     ori $v0, $zero, 0x7
    lui $at, %hi(chase_pad_direction)
    sw $v0, %lo(chase_pad_direction)($at)
.L800AC5E4:
    beq $a0, $zero, .L800AC5F4
     ori $v0, $zero, 0x9
    lui $at, %hi(chase_pad_direction)
    sw $v0, %lo(chase_pad_direction)($at)
.L800AC5F4:
    lui $v1, %hi(chase_pad_held)
    lw $v1, %lo(chase_pad_held)($v1)
    nop
    andi $v0, $v1, 0x4000
    beq $v0, $zero, .L800AC644
     ori $v0, $zero, 0x2
    lui $at, %hi(chase_pad_direction)
    sw $v0, %lo(chase_pad_direction)($at)
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800AC628
     ori $v0, $zero, 0x1
    lui $at, %hi(chase_pad_direction)
    sw $v0, %lo(chase_pad_direction)($at)
.L800AC628:
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L800AC63C
     ori $v0, $zero, 0x3
    lui $at, %hi(chase_pad_direction)
    sw $v0, %lo(chase_pad_direction)($at)
.L800AC63C:
    lui $v1, %hi(chase_pad_held)
    lw $v1, %lo(chase_pad_held)($v1)
.L800AC644:
    nop
    andi $v0, $v1, 0x80
    beq $v0, $zero, .L800AC65C
     ori $v0, $zero, 0x1
    lui $at, %hi(player_swing)
    sw $v0, %lo(player_swing)($at)
.L800AC65C:
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800AC670
     ori $v0, $zero, 0x2
    lui $at, %hi(player_swing)
    sw $v0, %lo(player_swing)($at)
.L800AC670:
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
