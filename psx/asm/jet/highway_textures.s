# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A27F0 LoadCoasterPictureFile
# WHAT IT DOES: loads a picture file into the picture memory.
# HOW: all its pictures one after another, each palette before its picture.
# Entry: file = the file. Exit: nothing.
.section .text.LoadCoasterPictureFile, "ax", @progbits
.globl LoadCoasterPictureFile
LoadCoasterPictureFile:
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    jal OpenTIM
     nop
.L800A2800:
    jal ReadTIM
     addiu $a0, $sp, 0x10
    beq $v0, $zero, .L800A2850
     nop
    lw $a1, 0x18($sp)
    nop
    beq $a1, $zero, .L800A282C
     nop
    lw $a0, 0x14($sp)
    jal LoadImage
     nop
.L800A282C:
    lw $a1, 0x20($sp)
    nop
    beq $a1, $zero, .L800A2800
     nop
    lw $a0, 0x1C($sp)
    jal LoadImage
     nop
    j .L800A2800
     nop
.L800A2850:
    lw $ra, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
