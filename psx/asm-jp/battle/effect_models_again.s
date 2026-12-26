# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @behaves battle 800D8304 ScatteredTriangleIsOffScreen
# WHAT IT DOES: Tells whether a triangle lies outside the battle's picture.
# HOW: It does when all corners are past the same edge. A corner has x in its lower half and y in the upper one. The
#      original is written in assembly: it goes back to its caller, or straight on to the next face.
# Entry: the corners on the screen. Exit: 1 when nothing of it can be seen.
.section .text.ScatteredTriangleIsOffScreen, "ax", @progbits
.globl ScatteredTriangleIsOffScreen
ScatteredTriangleIsOffScreen:
    sll $v0, $t0, 16
    bltz $v0, .L800D833C
     lui $v1, 0x140
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D8358
     sll $v0, $t1, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D8358
     sll $v0, $t2, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D8358
     nop
    jr $at
     nop
.L800D833C:
    sll $v0, $t1, 16
    bgez $v0, .L800D8358
     sll $v0, $t2, 16
    bgez $v0, .L800D8358
     nop
    jr $at
     nop
.L800D8358:
    bltz $t0, .L800D8384
     lui $v1, 0xA6
    slt $v0, $t0, $v1
    bne $v0, $zero, .L800D839C
     slt $v0, $t1, $v1
    bne $v0, $zero, .L800D839C
     slt $v0, $t2, $v1
    bne $v0, $zero, .L800D839C
     nop
    jr $at
     nop
.L800D8384:
    bgez $t1, .L800D839C
     nop
    bgez $t2, .L800D839C
     nop
    jr $at
     nop
.L800D839C:
    jr $ra
     nop

# @behaves battle 800D83A4 ScatteredQuadIsOffScreen
# WHAT IT DOES: Tells whether a quad lies outside the battle's picture.
# HOW: As TriangleIsOffScreen, with a fourth corner. The original is written in assembly.
# Entry: the corners on the screen. Exit: 1 when nothing of it can be seen.
.section .text.ScatteredQuadIsOffScreen, "ax", @progbits
.globl ScatteredQuadIsOffScreen
ScatteredQuadIsOffScreen:
    sll $v0, $t0, 16
    bltz $v0, .L800D83E8
     lui $v1, 0x140
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D840C
     sll $v0, $t1, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D840C
     sll $v0, $t2, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D840C
     sll $v0, $t3, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D840C
     nop
    jr $at
     nop
.L800D83E8:
    sll $v0, $t1, 16
    bgez $v0, .L800D840C
     sll $v0, $t2, 16
    bgez $v0, .L800D840C
     sll $v0, $t3, 16
    bgez $v0, .L800D840C
     nop
    jr $at
     nop
.L800D840C:
    bltz $t0, .L800D8440
     lui $v1, 0xA6
    slt $v0, $t0, $v1
    bne $v0, $zero, .L800D8460
     slt $v0, $t1, $v1
    bne $v0, $zero, .L800D8460
     slt $v0, $t2, $v1
    bne $v0, $zero, .L800D8460
     slt $v0, $t3, $v1
    bne $v0, $zero, .L800D8460
     nop
    jr $at
     nop
.L800D8440:
    bgez $t1, .L800D8460
     nop
    bgez $t2, .L800D8460
     nop
    bgez $t3, .L800D8460
     nop
    jr $at
     nop
.L800D8460:
    jr $ra
     nop
