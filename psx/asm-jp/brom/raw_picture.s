# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine brom 800A0514 SwapPixelRedBlue
# WHAT IT DOES: Changes the red and the blue of a pixel over.
# HOW: Five bits each; the green stays between them.
# Entry: the pixel. Exit: the new one.
.section .text.SwapPixelRedBlue, "ax", @progbits
.globl SwapPixelRedBlue
SwapPixelRedBlue:
    andi $v1, $a0, 0x3E0
    andi $v0, $a0, 0x1F
    andi $a0, $a0, 0x7C00
    srl $a0, $a0, 10
    sll $v0, $v0, 10
    or $a0, $a0, $v1
    jr $ra
     or $v0, $v0, $a0

# @routine brom 800A0534 ConvertRawPicture
# WHAT IT DOES: Turns all pixels of a picture into the video memory's form.
# HOW: Swaps the two bytes of each and changes red and blue over.
# Entry: the picture. Exit: nothing; the size stays as it was.
.section .text.ConvertRawPicture, "ax", @progbits
.globl ConvertRawPicture
ConvertRawPicture:
    addiu $sp, $sp, -0x28
    addu $a1, $a0, $zero
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lhu $v0, 0x8($a1)
    lhu $v1, 0xA($a1)
    srl $a0, $v0, 8
    sll $v0, $v0, 8
    or $a0, $a0, $v0
    srl $v0, $v1, 8
    sll $v1, $v1, 8
    or $v0, $v0, $v1
    andi $a0, $a0, 0xFFFF
    andi $v0, $v0, 0xFFFF
    mult $a0, $v0
    mflo $a0
    blez $a0, .L800A05B8
     addu $s1, $zero, $zero
    addu $s2, $a0, $zero
    addu $s0, $a1, $zero
.L800A058C:
    lhu $v0, 0xC($s0)
    addiu $s1, $s1, 0x1
    srl $a0, $v0, 8
    sll $v0, $v0, 8
    or $a0, $a0, $v0
    jal SwapPixelRedBlue
     andi $a0, $a0, 0xFFFF
    sh $v0, 0xC($s0)
    slt $v0, $s1, $s2
    bne $v0, $zero, .L800A058C
     addiu $s0, $s0, 0x2
.L800A05B8:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine brom 800A05D4 SendRawPicture
# WHAT IT DOES: Sends a picture to the screen.
# HOW: Does nothing when the mark is not there.
# Entry: the picture, where its corner goes; -1 puts it in the middle. Exit: 0, or the part of the mark that
#        was wrong.
.section .text.SendRawPicture, "ax", @progbits
.globl SendRawPicture
SendRawPicture:
    addiu $sp, $sp, -0x20
    addu $a3, $a0, $zero
    sw $ra, 0x18($sp)
    lhu $v1, 0x0($a3)
    ori $v0, $zero, 0x4152
    bne $v1, $v0, .L800A06A4
     addu $v0, $v1, $zero
    lhu $v1, 0x2($a3)
    ori $v0, $zero, 0x2057
    bne $v1, $v0, .L800A06A4
     addu $v0, $v1, $zero
    lhu $v1, 0x4($a3)
    ori $v0, $zero, 0x4752
    bne $v1, $v0, .L800A06A4
     addu $v0, $v1, $zero
    lhu $v1, 0x6($a3)
    ori $v0, $zero, 0x2042
    bne $v1, $v0, .L800A06A4
     addu $v0, $v1, $zero
    addiu $t0, $zero, -0x1
    lhu $v0, 0x8($a3)
    lhu $v1, 0xA($a3)
    srl $a0, $v0, 8
    sll $v0, $v0, 8
    or $a0, $a0, $v0
    srl $v0, $v1, 8
    sll $v1, $v1, 8
    bne $a1, $t0, .L800A0660
     or $t1, $v0, $v1
    andi $v0, $a0, 0xFFFF
    ori $v1, $zero, 0x140
    subu $v1, $v1, $v0
    srl $v0, $v1, 31
    addu $v1, $v1, $v0
    sra $a1, $v1, 1
.L800A0660:
    bne $a2, $t0, .L800A0684
     addiu $v0, $a2, 0xE8
    andi $v0, $t1, 0xFFFF
    ori $v1, $zero, 0xF0
    subu $v1, $v1, $v0
    srl $v0, $v1, 31
    addu $v1, $v1, $v0
    sra $a2, $v1, 1
    addiu $v0, $a2, 0xE8
.L800A0684:
    sh $a0, 0x14($sp)
    addiu $a0, $sp, 0x10
    sh $a1, 0x10($sp)
    addiu $a1, $a3, 0xC
    sh $v0, 0x12($sp)
    jal LoadImage
     sh $t1, 0x16($sp)
    addu $v0, $zero, $zero
.L800A06A4:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
