# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800A3908 DrawingStop
# WHAT IT DOES: Stops what the graphics processor is drawing and waits until it is still.
# HOW: Tries once a screen time until the library can break the list. The map calls it when it
#      ends and before the main menu opens.
# Entry: nothing. Exit: nothing.
.section .text.DrawingStop, "ax", @progbits
.globl DrawingStop
DrawingStop:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addiu $s0, $zero, -0x1
    sw $ra, 0x14($sp)
.L800A3918:
    jal BreakDraw
     nop
    bne $v0, $s0, .L800A3938
     nop
    jal VSync
     addu $a0, $zero, $zero
    j .L800A3918
     nop
.L800A3938:
    beq $v0, $zero, .L800A3950
     nop
.L800A3940:
    jal IsIdleGPU
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L800A3940
     nop
.L800A3950:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
