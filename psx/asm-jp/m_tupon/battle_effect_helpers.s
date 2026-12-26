# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tupon 801B2258 EndTyphonWhite
# WHAT IT DOES: Takes the white cover off the screen over some pictures.
# HOW: Does nothing when there is no cover.
# Entry: the number of pictures. Exit: nothing.
.section .text.EndTyphonWhite, "ax", @progbits
.globl EndTyphonWhite
EndTyphonWhite:
    lui $a1, %hi(typhon_white_task)
    lw $a1, %lo(typhon_white_task)($a1)
    nop
    beq $a1, $zero, .L801B22AC
     nop
    lw $v0, 0x4($a1)
    nop
    subu $v0, $zero, $v0
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B2288
     nop
    break 7
.L801B2288:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B22A0
     lui $at, 0x8000
    bne $v0, $at, .L801B22A0
     nop
    break 6
.L801B22A0:
    mflo $v0
    nop
    sw $v0, 0xC($a1)
.L801B22AC:
    jr $ra
     nop
