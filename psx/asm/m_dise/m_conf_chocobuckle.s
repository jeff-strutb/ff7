# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dise 801B0494 CountDieFlightFrames
# WHAT IT DOES: Counts how many frames a spring of the die takes until it is down at a height.
# HOW: Goes through it frame by frame as the die does, 99 at most. The fall gets a sixteenth smaller each time.
# Entry: height, speed, how much faster it falls, the height to reach. Exit: the frames.
.section .text.CountDieFlightFrames, "ax", @progbits
.globl CountDieFlightFrames
CountDieFlightFrames:
    addu $a0, $a0, $a1
    addu $a1, $a1, $a2
    addu $v1, $zero, $zero
    addu $a0, $a0, $a1
.L801B04A4:
    addu $a1, $a1, $a2
    sra $v0, $a2, 4
    subu $a2, $a2, $v0
    slt $v0, $a0, $a3
    bne $v0, $zero, .L801B04C4
     nop
    bgtz $a1, .L801B04D8
     nop
.L801B04C4:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x63
    bne $v0, $zero, .L801B04A4
     addu $a0, $a0, $a1
    subu $a0, $a0, $a1
.L801B04D8:
    jr $ra
     addu $v0, $v1, $zero
