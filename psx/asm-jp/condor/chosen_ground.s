# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800BE77C ChooseFortGround
# WHAT IT DOES: Chooses the piece of ground whose outline is filled: the one the chosen unit stands on.
# HOW: Reads the piece's number from the unit's record. A unit counts only while the cursor is used for something,
#      that is, while its mode is above 0.
# Entry: nothing. Exit: fort_chosen_ground is the piece, or -1 without a chosen unit or while the cursor is not used.
.section .text.ChooseFortGround, "ax", @progbits
.globl ChooseFortGround
ChooseFortGround:
    lui $v0, %hi(fort_cursor_mode)
    lw $v0, %lo(fort_cursor_mode)($v0)
    nop
    blez $v0, .L800BE7C4
     addiu $v0, $zero, -0x1
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    nop
    beq $v1, $v0, .L800BE7C4
     sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE8CA)
    addiu $at, $at, %lo(D_800BE8CA)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    j .L800BE7C8
     nop
.L800BE7C4:
    addiu $v0, $zero, -0x1
.L800BE7C8:
    lui $at, %hi(fort_chosen_ground)
    sw $v0, %lo(fort_chosen_ground)($at)
    jr $ra
     nop
