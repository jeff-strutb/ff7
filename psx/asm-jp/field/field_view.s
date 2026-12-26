# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800A33E8 InterpolateLinear
# WHAT IT DOES: Gives the value between two values after a number of even steps.
# HOW: Multiplies first. When the values lie 0x80000 or more apart it divides first, so that nothing overflows.
# Entry: first and last value, number of steps, step. Exit: the value.
.section .text.InterpolateLinear, "ax", @progbits
.globl InterpolateLinear
InterpolateLinear:
    lui $v1, 0x7
    ori $v1, $v1, 0xFFFF
    lui $v0, 0xF
    ori $v0, $v0, 0xFFFE
    subu $a1, $a1, $a0
    addu $v1, $a1, $v1
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L800A3444
     mult $a1, $a3
    mflo $v0
    div $zero, $v0, $a2
    bne $a2, $zero, .L800A3420
     nop
    break 7
.L800A3420:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L800A3438
     lui $at, 0x8000
    bne $v0, $at, .L800A3438
     nop
    break 6
.L800A3438:
    mflo $v0
    j .L800A3480
     addu $a0, $a0, $v0
.L800A3444:
    div $zero, $a1, $a2
    bne $a2, $zero, .L800A3454
     nop
    break 7
.L800A3454:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L800A346C
     lui $at, 0x8000
    bne $a1, $at, .L800A346C
     nop
    break 6
.L800A346C:
    mflo $v1
    nop
    mult $v1, $a3
    mflo $v0
    addu $a0, $a0, $v0
.L800A3480:
    jr $ra
     addu $v0, $a0, $zero

# @routine field 800A3488 InterpolateSmooth
# WHAT IT DOES: Gives the value between two values with a slow start and a slow end.
# HOW: Half a turn of the cosine, from -1 to 1, stands for the steps.
# Entry: first and last value, number of steps, step. Exit: the value.
.section .text.InterpolateSmooth, "ax", @progbits
.globl InterpolateSmooth
InterpolateSmooth:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sll $a3, $a3, 12
    div $zero, $a3, $a2
    bne $a2, $zero, .L800A34A8
     nop
    break 7
.L800A34A8:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L800A34C0
     lui $at, 0x8000
    bne $a3, $at, .L800A34C0
     nop
    break 6
.L800A34C0:
    mflo $a0
    sw $ra, 0x18($sp)
    bgez $a0, .L800A34D4
     sw $s0, 0x10($sp)
    addiu $a0, $a0, 0x1F
.L800A34D4:
    sra $a0, $a0, 5
    addiu $a0, $a0, -0x80
    subu $s0, $a1, $s1
    jal FieldCosine
     andi $a0, $a0, 0xFF
    addiu $v0, $v0, 0x1000
    mult $v0, $s0
    mflo $v0
    bgez $v0, .L800A3500
     nop
    addiu $v0, $v0, 0x1FFF
.L800A3500:
    sra $v0, $v0, 13
    addu $v0, $s1, $v0
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800A3520 ProjectFieldPoint
# WHAT IT DOES: Turns a point of the field into a place on the screen.
# HOW: Projects it with the view's matrix, the middle of the screen being 0, 0.
# Entry: the point, where the place goes. Exit: the depth.
.section .text.ProjectFieldPoint, "ax", @progbits
.globl ProjectFieldPoint
ProjectFieldPoint:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    sw $ra, 0x20($sp)
    jal PushMatrix
     addu $s1, $a1, $zero
    lui $a0, %hi(model_view)
    lw $a0, %lo(model_view)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(model_view)
    lw $a0, %lo(model_view)($a0)
    jal SetTransMatrix
     nop
    addu $a0, $zero, $zero
    jal SetGeomOffset
     addu $a1, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    addiu $a2, $sp, 0x10
    jal RotTransPers
     addiu $a3, $sp, 0x14
    jal PopMatrix
     addu $s0, $v0, $zero
    addu $v0, $s0, $zero
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800A35A0 UpdateFieldShake
# WHAT IT DOES: Moves the shaking of the screen on by one picture, for one way.
# HOW: Goes smoothly from one end to the next. The ends lie by turns on both sides, and a table of random bytes says
#      how far. When it is turned off the screen first goes back to the middle.
# Entry: the shake. Exit: its shift.
.section .text.UpdateFieldShake, "ax", @progbits
.globl UpdateFieldShake
UpdateFieldShake:
    addiu $sp, $sp, -0x30
    sw $s0, 0x28($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x2C($sp)
    lbu $v0, 0x0($s0)
    ori $v1, $zero, 0x1
    bne $v0, $v1, .L800A36E4
     nop
    lbu $v0, 0x1($s0)
    nop
    bne $v0, $zero, .L800A3624
     nop
    lbu $v0, 0x2($s0)
    sh $zero, 0xC($s0)
    sh $zero, 0x6($s0)
    lui $at, %hi(random_numbers)
    addiu $at, $at, %lo(random_numbers)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lh $v0, 0x4($s0)
    nop
    mult $v1, $v0
    mflo $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bgez $v0, .L800A3610
     ori $v1, $zero, 0x1
    addiu $v0, $v0, 0xFF
.L800A3610:
    sra $v0, $v0, 8
    sh $v0, 0x8($s0)
    lbu $v0, 0x2($s0)
    j .L800A36D4
     sb $v1, 0x1($s0)
.L800A3624:
    lh $v1, 0xC($s0)
    lh $v0, 0xA($s0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A374C
     addu $a3, $v1, $zero
    lhu $v0, 0x8($s0)
    sh $zero, 0xC($s0)
    sh $v0, 0x6($s0)
    sll $v0, $v0, 16
    bgez $v0, .L800A3688
     nop
    lbu $v0, 0x2($s0)
    nop
    lui $at, %hi(random_numbers)
    addiu $at, $at, %lo(random_numbers)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lh $v0, 0x4($s0)
    nop
    mult $v1, $v0
    mflo $v0
    sll $v0, $v0, 16
    j .L800A36BC
     sra $v0, $v0, 16
.L800A3688:
    lbu $v0, 0x2($s0)
    nop
    lui $at, %hi(random_numbers)
    addiu $at, $at, %lo(random_numbers)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lh $v0, 0x4($s0)
    nop
    mult $v1, $v0
    mflo $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $zero, $v0
.L800A36BC:
    bgez $v0, .L800A36C8
     nop
    addiu $v0, $v0, 0xFF
.L800A36C8:
    sra $v0, $v0, 8
    sh $v0, 0x8($s0)
    lbu $v0, 0x2($s0)
.L800A36D4:
    nop
    addiu $v0, $v0, 0x1
    j .L800A3770
     sb $v0, 0x2($s0)
.L800A36E4:
    lbu $v0, 0x1($s0)
    nop
    bne $v0, $v1, .L800A3730
     nop
    lh $v1, 0xC($s0)
    lh $v0, 0xA($s0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A374C
     addu $a3, $v1, $zero
    lhu $v1, 0x8($s0)
    lbu $v0, 0x2($s0)
    sh $zero, 0xC($s0)
    sh $zero, 0x8($s0)
    sb $zero, 0x1($s0)
    addiu $v0, $v0, 0x1
    sh $v1, 0x6($s0)
    j .L800A3770
     sb $v0, 0x2($s0)
.L800A3730:
    lh $v1, 0xC($s0)
    lh $v0, 0xA($s0)
    nop
    bne $v0, $v1, .L800A374C
     addu $a3, $v1, $zero
    j .L800A3770
     sb $zero, 0x3($s0)
.L800A374C:
    addiu $v0, $a3, 0x1
    sll $a3, $v0, 16
    lh $a0, 0x6($s0)
    lh $a1, 0x8($s0)
    lh $a2, 0xA($s0)
    sra $a3, $a3, 16
    jal InterpolateSmooth
     sh $v0, 0xC($s0)
    sb $v0, 0x3($s0)
.L800A3770:
    lw $ra, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine field 800A3784 StartFieldScroll
# WHAT IT DOES: Begins what a script asked of the view: to follow the player, a model, or to go to a place.
# HOW: Ways 1 to 3 go to a model, at once, evenly or smoothly; 4 to 6 to a place; 0 gives the view back to the player.
#      Those that take time keep where they began.
# Entry: the state's scroll members. Exit: scriptScrolls, 1 while a script moves the view, and the scroll's globals.
.section .text.StartFieldScroll, "ax", @progbits
.globl StartFieldScroll
StartFieldScroll:
    lui $v0, %hi(D_8009A263)
    lbu $v0, %lo(D_8009A263)($v0)
    nop
    bne $v0, $zero, .L800A3920
     nop
    lui $v1, %hi(D_8009A261)
    lbu $v1, %lo(D_8009A261)($v1)
    nop
    sltiu $v0, $v1, 0xA
    beq $v0, $zero, .L800A3920
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0054)
    addiu $at, $at, %lo(D_800A0054)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800A37CC:
    ori $v0, $zero, 0x2
    lui $at, %hi(scriptScrolls)
    sh $zero, %lo(scriptScrolls)($at)
    lui $at, %hi(fieldScrollX)
    sh $zero, %lo(fieldScrollX)($at)
    lui $at, %hi(fieldScrollY)
    sh $zero, %lo(fieldScrollY)($at)
    lui $at, %hi(D_8009A263)
    sb $v0, %lo(D_8009A263)($at)
    j .L800A3920
     nop
.L800A37F8:
    ori $v0, $zero, 0x1
    lui $at, %hi(scriptScrolls)
    sh $v0, %lo(scriptScrolls)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8009A263)
    sb $v0, %lo(D_8009A263)($at)
    j .L800A3920
     nop
.L800A3818:
    lui $v1, %hi(D_8009A264)
    lhu $v1, %lo(D_8009A264)($v1)
    lui $a0, %hi(fieldScrollX)
    lhu $a0, %lo(fieldScrollX)($a0)
    lui $a1, %hi(fieldScrollY)
    lhu $a1, %lo(fieldScrollY)($a1)
    ori $v0, $zero, 0x1
    lui $at, %hi(scriptScrolls)
    sh $v0, %lo(scriptScrolls)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(scroll_step)
    sh $zero, %lo(scroll_step)($at)
    lui $at, %hi(D_8009A263)
    sb $v0, %lo(D_8009A263)($at)
    lui $at, %hi(scroll_steps)
    sh $v1, %lo(scroll_steps)($at)
    lui $at, %hi(scroll_from_x)
    sh $a0, %lo(scroll_from_x)($at)
    lui $at, %hi(scroll_from_y)
    sh $a1, %lo(scroll_from_y)($at)
    j .L800A3920
     nop
.L800A3870:
    lui $v1, %hi(D_8009A24E)
    lhu $v1, %lo(D_8009A24E)($v1)
    lui $a0, %hi(D_8009A250)
    lhu $a0, %lo(D_8009A250)($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(scriptScrolls)
    sh $v0, %lo(scriptScrolls)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(D_8009A263)
    sb $v0, %lo(D_8009A263)($at)
    lui $at, %hi(fieldScrollX)
    sh $v1, %lo(fieldScrollX)($at)
    lui $at, %hi(fieldScrollY)
    sh $a0, %lo(fieldScrollY)($at)
    j .L800A3920
     nop
.L800A38B0:
    lui $v1, %hi(D_8009A264)
    lhu $v1, %lo(D_8009A264)($v1)
    lui $a0, %hi(fieldScrollX)
    lhu $a0, %lo(fieldScrollX)($a0)
    lui $a1, %hi(fieldScrollY)
    lhu $a1, %lo(fieldScrollY)($a1)
    lui $a2, %hi(D_8009A24E)
    lhu $a2, %lo(D_8009A24E)($a2)
    lui $a3, %hi(D_8009A250)
    lhu $a3, %lo(D_8009A250)($a3)
    ori $v0, $zero, 0x1
    lui $at, %hi(scriptScrolls)
    sh $v0, %lo(scriptScrolls)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(scroll_step)
    sh $zero, %lo(scroll_step)($at)
    lui $at, %hi(D_8009A263)
    sb $v0, %lo(D_8009A263)($at)
    lui $at, %hi(scroll_steps)
    sh $v1, %lo(scroll_steps)($at)
    lui $at, %hi(scroll_from_x)
    sh $a0, %lo(scroll_from_x)($at)
    lui $at, %hi(scroll_from_y)
    sh $a1, %lo(scroll_from_y)($at)
    lui $at, %hi(scroll_to_x)
    sh $a2, %lo(scroll_to_x)($at)
    lui $at, %hi(scroll_to_y)
    sh $a3, %lo(scroll_to_y)($at)
.L800A3920:
    jr $ra
     nop

# @table field 800A0054 D_800A0054
.section .rodata.D_800A0054, "a", @progbits
.globl D_800A0054
D_800A0054:
    .word .L800A37CC
    .word .L800A37F8
    .word .L800A3818
    .word .L800A3818
    .word .L800A3870
    .word .L800A38B0
    .word .L800A38B0
    .word .L800A3920
    .word .L800A3920
    .word .L800A3920

# @routine field 800A3928 KeepViewOnDiagonal
# WHAT IT DOES: Keeps the view on a diagonal of the picture, in fields that ask for it.
# HOW: Drops the place on the line between two corners of the area the view may move in: kind 1 from the upper left to
#      the lower right, kind 2 from the lower left to the upper right. Lengths are in 256ths.
# Entry: the field's triggers, the place. Exit: the place is changed.
.section .text.KeepViewOnDiagonal, "ax", @progbits
.globl KeepViewOnDiagonal
KeepViewOnDiagonal:
    addiu $sp, $sp, -0x10
    addu $t3, $a0, $zero
    lbu $v1, 0x14($t3)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A3A38
     addu $t4, $a1, $zero
    lh $v1, 0x0($t4)
    lh $t0, 0xC($t3)
    lh $a2, 0x10($t3)
    addiu $v1, $v1, -0xA0
    subu $v1, $t0, $v1
    addiu $v0, $t0, 0x140
    subu $a2, $a2, $v0
    mult $v1, $a2
    lh $a0, 0x12($t3)
    lh $v1, 0x2($t4)
    lh $v0, 0xE($t3)
    addiu $v1, $v1, -0x78
    subu $v1, $v0, $v1
    mflo $a1
    addiu $v0, $v0, 0xF0
    subu $a0, $a0, $v0
    mult $v1, $a0
    mflo $v0
    mult $a2, $a2
    mflo $v1
    mult $a0, $a0
    mflo $a3
    addu $a1, $a1, $v0
    subu $t2, $zero, $a1
    mult $t2, $a2
    mflo $v0
    addu $v1, $v1, $a3
    sra $a2, $v1, 8
    div $zero, $v0, $a2
    bne $a2, $zero, .L800A39C0
     nop
    break 7
.L800A39C0:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L800A39D8
     lui $at, 0x8000
    bne $v0, $at, .L800A39D8
     nop
    break 6
.L800A39D8:
    mflo $v0
    mult $t2, $a0
    mflo $v1
    div $zero, $v1, $a2
    bne $a2, $zero, .L800A39F4
     nop
    break 7
.L800A39F4:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L800A3A0C
     lui $at, 0x8000
    bne $v1, $at, .L800A3A0C
     nop
    break 6
.L800A3A0C:
    mflo $v1
    sra $v0, $v0, 8
    addiu $v0, $v0, 0xA0
    addu $v0, $v0, $t0
    sh $v0, 0x0($t4)
    lhu $v0, 0xE($t3)
    sra $v1, $v1, 8
    addiu $v1, $v1, 0x78
    addu $v1, $v1, $v0
    sh $v1, 0x2($t4)
    lbu $v1, 0x14($t3)
.L800A3A38:
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800A3B40
     nop
    lh $v1, 0x0($t4)
    lh $t1, 0xC($t3)
    lh $t0, 0x10($t3)
    addiu $v1, $v1, -0xA0
    subu $v1, $t1, $v1
    addiu $v0, $t1, 0x140
    subu $t0, $t0, $v0
    mult $v1, $t0
    lh $a2, 0x12($t3)
    nop
    addiu $a1, $a2, -0xF0
    lh $v0, 0x2($t4)
    lh $v1, 0xE($t3)
    addiu $v0, $v0, 0x78
    mflo $a3
    subu $v0, $a2, $v0
    subu $a1, $v1, $a1
    mult $v0, $a1
    mflo $v0
    mult $t0, $t0
    mflo $a0
    subu $v1, $v1, $a2
    mult $v1, $a1
    mflo $v1
    addu $a3, $a3, $v0
    subu $t2, $zero, $a3
    mult $t2, $t0
    mflo $v0
    addu $a0, $a0, $v1
    sra $a2, $a0, 8
    div $zero, $v0, $a2
    bne $a2, $zero, .L800A3ACC
     nop
    break 7
.L800A3ACC:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L800A3AE4
     lui $at, 0x8000
    bne $v0, $at, .L800A3AE4
     nop
    break 6
.L800A3AE4:
    mflo $v0
    mult $t2, $a1
    mflo $v1
    div $zero, $v1, $a2
    bne $a2, $zero, .L800A3B00
     nop
    break 7
.L800A3B00:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L800A3B18
     lui $at, 0x8000
    bne $v1, $at, .L800A3B18
     nop
    break 6
.L800A3B18:
    mflo $v1
    sra $v0, $v0, 8
    addiu $v0, $v0, 0xA0
    addu $v0, $v0, $t1
    sh $v0, 0x0($t4)
    lhu $v0, 0x12($t3)
    sra $v1, $v1, 8
    addiu $v1, $v1, -0x78
    addu $v1, $v1, $v0
    sh $v1, 0x2($t4)
.L800A3B40:
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine field 800A3B4C KeepViewInsideField
# WHAT IT DOES: Keeps the view inside the field's picture.
# HOW: The middle of the screen stays 160 and 120 away from the camera's limits.
# Entry: the place. Exit: the place is changed.
.section .text.KeepViewInsideField, "ax", @progbits
.globl KeepViewInsideField
KeepViewInsideField:
    lui $v0, %hi(field_lines)
    lw $v0, %lo(field_lines)($v0)
    nop
    lh $v0, 0x10($v0)
    lh $v1, 0x0($a0)
    addu $a1, $v0, $zero
    addiu $v0, $v0, -0xA0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A3B7C
     addiu $sp, $sp, -0x20
    addiu $v0, $a1, -0xA0
    sh $v0, 0x0($a0)
.L800A3B7C:
    lui $v0, %hi(field_lines)
    lw $v0, %lo(field_lines)($v0)
    nop
    lh $v1, 0xC($v0)
    lh $v0, 0x0($a0)
    addu $a1, $v1, $zero
    addiu $v1, $v1, 0xA0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A3BA8
     addiu $v0, $a1, 0xA0
    sh $v0, 0x0($a0)
.L800A3BA8:
    lui $v0, %hi(field_lines)
    lw $v0, %lo(field_lines)($v0)
    nop
    lh $v0, 0x12($v0)
    lh $v1, 0x2($a0)
    addu $a1, $v0, $zero
    addiu $v0, $v0, -0x78
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A3BD4
     addiu $v0, $a1, -0x78
    sh $v0, 0x2($a0)
.L800A3BD4:
    lui $v0, %hi(field_lines)
    lw $v0, %lo(field_lines)($v0)
    nop
    lh $v1, 0xE($v0)
    lh $v0, 0x2($a0)
    addu $a1, $v1, $zero
    addiu $v1, $v1, 0x78
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A3C00
     addiu $v0, $a1, 0x78
    sh $v0, 0x2($a0)
.L800A3C00:
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800A3C0C ProjectFollowedModel
# WHAT IT DOES: Gives the place on the screen of the model that a script moves the view to.
# HOW: Projects the model's place, raised by the height the view looks at.
# Entry: where the place goes; the state's scroll model. Exit: nothing.
.section .text.ProjectFollowedModel, "ax", @progbits
.globl ProjectFollowedModel
ProjectFollowedModel:
    addiu $sp, $sp, -0x20
    addu $a1, $a0, $zero
    lui $a0, %hi(D_8009A262)
    addiu $a0, $a0, %lo(D_8009A262)
    sw $ra, 0x18($sp)
    lbu $v1, 0x0($a0)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074D18)
    addiu $at, $at, %lo(D_80074D18)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lbu $v1, 0x0($a0)
    sra $v0, $v0, 12
    sh $v0, 0x10($sp)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074D1C)
    addiu $at, $at, %lo(D_80074D1C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lbu $v1, 0x0($a0)
    addiu $a0, $sp, 0x10
    sra $v0, $v0, 12
    sh $v0, 0x12($sp)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074D20)
    addiu $at, $at, %lo(D_80074D20)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $v1, %hi(D_8009A25A)
    lhu $v1, %lo(D_8009A25A)($v1)
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    jal ProjectFieldPoint
     sh $v0, 0x14($sp)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800A3CC0 UpdateFieldScroll
# WHAT IT DOES: Moves the view toward the model or the place a script chose.
# HOW: The view is kept inside the picture when it goes to a model. The last step ends the scroll; way 1 stays with
#      the model until something else is asked for.
# Entry: what StartFieldScroll kept. Exit: fieldScrollX and fieldScrollY, the view.
.section .text.UpdateFieldScroll, "ax", @progbits
.globl UpdateFieldScroll
UpdateFieldScroll:
    addiu $sp, $sp, -0x40
    lui $v1, %hi(D_8009A263)
    lbu $v1, %lo(D_8009A263)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A3F30
     sw $ra, 0x38($sp)
    lui $v1, %hi(D_8009A261)
    lbu $v1, %lo(D_8009A261)($v1)
    nop
    sltiu $v0, $v1, 0xA
    beq $v0, $zero, .L800A3F30
     sll $v0, $v1, 2
    lui $at, %hi(D_800A007C)
    addiu $at, $at, %lo(D_800A007C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800A3D0C:
    jal ProjectFollowedModel
     addiu $a0, $sp, 0x10
    jal KeepViewInsideField
     addiu $a0, $sp, 0x10
    lhu $v0, 0x10($sp)
    lhu $v1, 0x12($sp)
    subu $v0, $zero, $v0
    subu $v1, $zero, $v1
    lui $at, %hi(fieldScrollX)
    sh $v0, %lo(fieldScrollX)($at)
    lui $at, %hi(fieldScrollY)
    sh $v1, %lo(fieldScrollY)($at)
    j .L800A3F30
     nop
.L800A3D44:
    jal ProjectFollowedModel
     addiu $a0, $sp, 0x10
    jal KeepViewInsideField
     addiu $a0, $sp, 0x10
    lui $a0, %hi(scroll_from_x)
    lh $a0, %lo(scroll_from_x)($a0)
    lui $a2, %hi(scroll_steps)
    lh $a2, %lo(scroll_steps)($a2)
    lh $a1, 0x10($sp)
    lui $a3, %hi(scroll_step)
    lh $a3, %lo(scroll_step)($a3)
    jal InterpolateLinear
     subu $a1, $zero, $a1
    lui $a0, %hi(scroll_from_y)
    lh $a0, %lo(scroll_from_y)($a0)
    lui $a2, %hi(scroll_steps)
    lh $a2, %lo(scroll_steps)($a2)
    lui $a3, %hi(scroll_step)
    lh $a3, %lo(scroll_step)($a3)
    lh $a1, 0x12($sp)
    lui $at, %hi(fieldScrollX)
    sh $v0, %lo(fieldScrollX)($at)
    subu $a1, $zero, $a1
.L800A3DA0:
    jal InterpolateLinear
     nop
.L800A3DA8:
    lui $v1, %hi(scroll_step)
    lh $v1, %lo(scroll_step)($v1)
    lui $at, %hi(fieldScrollY)
    sh $v0, %lo(fieldScrollY)($at)
    lui $v0, %hi(scroll_steps)
    lh $v0, %lo(scroll_steps)($v0)
    nop
    beq $v0, $v1, .L800A3F10
     addu $a0, $v1, $zero
    j .L800A3F28
     addiu $v0, $a0, 0x1
.L800A3DD4:
    jal ProjectFollowedModel
     addiu $a0, $sp, 0x10
    jal KeepViewInsideField
     addiu $a0, $sp, 0x10
    lui $a0, %hi(scroll_from_x)
    lh $a0, %lo(scroll_from_x)($a0)
    lui $a2, %hi(scroll_steps)
    lh $a2, %lo(scroll_steps)($a2)
    lh $a1, 0x10($sp)
    lui $a3, %hi(scroll_step)
    lh $a3, %lo(scroll_step)($a3)
    jal InterpolateSmooth
     subu $a1, $zero, $a1
    lui $a0, %hi(scroll_from_y)
    lh $a0, %lo(scroll_from_y)($a0)
    lui $a2, %hi(scroll_steps)
    lh $a2, %lo(scroll_steps)($a2)
    lui $a3, %hi(scroll_step)
    lh $a3, %lo(scroll_step)($a3)
    lh $a1, 0x12($sp)
    lui $at, %hi(fieldScrollX)
    sh $v0, %lo(fieldScrollX)($at)
    jal InterpolateSmooth
     subu $a1, $zero, $a1
    j .L800A3DA8
     nop
.L800A3E3C:
    lui $a0, %hi(scroll_from_x)
    lh $a0, %lo(scroll_from_x)($a0)
    lui $a1, %hi(scroll_to_x)
    lh $a1, %lo(scroll_to_x)($a1)
    lui $a2, %hi(scroll_steps)
    lh $a2, %lo(scroll_steps)($a2)
    lui $a3, %hi(scroll_step)
    lh $a3, %lo(scroll_step)($a3)
    jal InterpolateLinear
     nop
    lui $a0, %hi(scroll_from_y)
    lh $a0, %lo(scroll_from_y)($a0)
    lui $a1, %hi(scroll_to_y)
    lh $a1, %lo(scroll_to_y)($a1)
    lui $a2, %hi(scroll_steps)
    lh $a2, %lo(scroll_steps)($a2)
    lui $a3, %hi(scroll_step)
    lh $a3, %lo(scroll_step)($a3)
    lui $at, %hi(fieldScrollX)
    sh $v0, %lo(fieldScrollX)($at)
    j .L800A3DA0
     nop
.L800A3E94:
    lui $a0, %hi(scroll_from_x)
    lh $a0, %lo(scroll_from_x)($a0)
    lui $a1, %hi(scroll_to_x)
    lh $a1, %lo(scroll_to_x)($a1)
    lui $a2, %hi(scroll_steps)
    lh $a2, %lo(scroll_steps)($a2)
    lui $a3, %hi(scroll_step)
    lh $a3, %lo(scroll_step)($a3)
    jal InterpolateSmooth
     nop
    lui $a0, %hi(scroll_from_y)
    lh $a0, %lo(scroll_from_y)($a0)
    lui $a1, %hi(scroll_to_y)
    lh $a1, %lo(scroll_to_y)($a1)
    lui $a2, %hi(scroll_steps)
    lh $a2, %lo(scroll_steps)($a2)
    lui $a3, %hi(scroll_step)
    lh $a3, %lo(scroll_step)($a3)
    lui $at, %hi(fieldScrollX)
    sh $v0, %lo(fieldScrollX)($at)
    jal InterpolateSmooth
     nop
    lui $v1, %hi(scroll_step)
    lh $v1, %lo(scroll_step)($v1)
    lui $at, %hi(fieldScrollY)
    sh $v0, %lo(fieldScrollY)($at)
    lui $v0, %hi(scroll_steps)
    lh $v0, %lo(scroll_steps)($v0)
    nop
    bne $v0, $v1, .L800A3F24
     addu $a0, $v1, $zero
.L800A3F10:
    ori $v0, $zero, 0x2
    lui $at, %hi(D_8009A263)
    sb $v0, %lo(D_8009A263)($at)
    j .L800A3F30
     nop
.L800A3F24:
    addiu $v0, $a0, 0x1
.L800A3F28:
    lui $at, %hi(scroll_step)
    sh $v0, %lo(scroll_step)($at)
.L800A3F30:
    lw $ra, 0x38($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @table field 800A007C D_800A007C
.section .rodata.D_800A007C, "a", @progbits
.globl D_800A007C
D_800A007C:
    .word .L800A3F30
    .word .L800A3D0C
    .word .L800A3D44
    .word .L800A3DD4
    .word .L800A3F30
    .word .L800A3E3C
    .word .L800A3E94
    .word .L800A3F30
    .word .L800A3F30
    .word .L800A3F30

# @routine field 800A3F40 PlaceFieldLayers
# WHAT IT DOES: Works out where the view stands and places the background's layers by it.
# HOW: Layers 3 and 4 move by themselves and go with the view at a rate of their own; they repeat after their width
#      and height. Unless a script moves the view, it follows the player: his place is projected and kept inside
#      the picture, and the height it looks at may change over some pictures. Each layer's drawing area gets the
#      shift, with the shake added. While a movie plays only the first area is placed, by the movie's camera or by
#      the view.
# Entry: the buffer of the picture. Exit: fieldScrollX and fieldScrollY the view; layer2_view, layer3_view and layer4_view
#      the lower right corner of the screen in layers 1 and 2, 3 and 4; pointerScreenX and pointerScreenY the player on the
#      screen; player_screen_place and player_screen_depth his place and depth before that.
.section .text.PlaceFieldLayers, "ax", @progbits
.globl PlaceFieldLayers
PlaceFieldLayers:
    addiu $sp, $sp, -0x70
    sw $s2, 0x50($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(field_lines)
    lw $a0, %lo(field_lines)($a0)
    lui $v1, %hi(D_8009A2EA)
    lhu $v1, %lo(D_8009A2EA)($v1)
    sw $ra, 0x6C($sp)
    sw $fp, 0x68($sp)
    sw $s7, 0x64($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    lhu $v0, 0x20($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x20($a0)
    lh $v0, 0x18($a0)
    lh $v1, 0x20($a0)
    sll $v0, $v0, 4
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A3FAC
     nop
    break 7
.L800A3FAC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A3FC4
     lui $at, 0x8000
    bne $v1, $at, .L800A3FC4
     nop
    break 6
.L800A3FC4:
    mfhi $a1
    lhu $v0, 0x22($a0)
    lui $v1, %hi(D_8009A2EC)
    lhu $v1, %lo(D_8009A2EC)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x22($a0)
    lh $v0, 0x1A($a0)
    lh $v1, 0x22($a0)
    sll $v0, $v0, 4
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A3FFC
     nop
    break 7
.L800A3FFC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A4014
     lui $at, 0x8000
    bne $v1, $at, .L800A4014
     nop
    break 6
.L800A4014:
    mfhi $v0
    sh $a1, 0x20($a0)
    sh $v0, 0x22($a0)
    lhu $v0, 0x24($a0)
    lui $v1, %hi(D_8009A2EE)
    lhu $v1, %lo(D_8009A2EE)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x24($a0)
    lh $v0, 0x1C($a0)
    lh $v1, 0x24($a0)
    sll $v0, $v0, 4
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A4054
     nop
    break 7
.L800A4054:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A406C
     lui $at, 0x8000
    bne $v1, $at, .L800A406C
     nop
    break 6
.L800A406C:
    mfhi $a1
    lhu $v0, 0x26($a0)
    lui $v1, %hi(D_8009A2F0)
    lhu $v1, %lo(D_8009A2F0)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x26($a0)
    lh $v0, 0x1E($a0)
    lh $v1, 0x26($a0)
    sll $v0, $v0, 4
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A40A4
     nop
    break 7
.L800A40A4:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A40BC
     lui $at, 0x8000
    bne $v1, $at, .L800A40BC
     nop
    break 6
.L800A40BC:
    mfhi $v0
    lui $v1, %hi(model_view)
    lw $v1, %lo(model_view)($v1)
    sh $a1, 0x24($a0)
    sh $v0, 0x26($a0)
    lh $a0, 0x24($v1)
    jal SetGeomScreen
     nop
    lui $v0, %hi(moviePlaying)
    lhu $v0, %lo(moviePlaying)($v0)
    nop
    beq $v0, $zero, .L800A4104
     nop
    lui $v0, %hi(D_8009A27E)
    lbu $v0, %lo(D_8009A27E)($v0)
    nop
    beq $v0, $zero, .L800A5178
     ori $v0, $zero, 0x1
.L800A4104:
    lui $v0, %hi(scriptScrolls)
    lh $v0, %lo(scriptScrolls)($v0)
    nop
    bne $v0, $zero, .L800A4A0C
     ori $v0, $zero, 0x1
    lui $v1, %hi(D_8009A258)
    lbu $v1, %lo(D_8009A258)($v1)
    nop
    beq $v1, $v0, .L800A4148
     slti $v0, $v1, 0x2
    bne $v0, $zero, .L800A4208
     addiu $a0, $sp, 0x10
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A419C
     nop
    j .L800A4204
     nop
.L800A4148:
    lui $a0, %hi(D_8009A25C)
    lh $a0, %lo(D_8009A25C)($a0)
    lui $a1, %hi(D_8009A25E)
    lh $a1, %lo(D_8009A25E)($a1)
    lui $a2, %hi(D_8009A256)
    lbu $a2, %lo(D_8009A256)($a2)
    lui $a3, %hi(D_8009A257)
    lbu $a3, %lo(D_8009A257)($a3)
    jal InterpolateLinear
     nop
    lui $a0, %hi(D_8009A257)
    lbu $a0, %lo(D_8009A257)($a0)
    lui $v1, %hi(D_8009A256)
    lbu $v1, %lo(D_8009A256)($v1)
    andi $v0, $v0, 0xFF
    lui $at, %hi(D_8009A25A)
    sh $v0, %lo(D_8009A25A)($at)
    beq $a0, $v1, .L800A41EC
     ori $v0, $zero, 0x3
    j .L800A41FC
     addiu $v0, $a0, 0x1
.L800A419C:
    lui $a0, %hi(D_8009A25C)
    lh $a0, %lo(D_8009A25C)($a0)
    lui $a1, %hi(D_8009A25E)
    lh $a1, %lo(D_8009A25E)($a1)
    lui $a2, %hi(D_8009A256)
    lbu $a2, %lo(D_8009A256)($a2)
    lui $a3, %hi(D_8009A257)
    lbu $a3, %lo(D_8009A257)($a3)
    jal InterpolateSmooth
     nop
    lui $a0, %hi(D_8009A257)
    lbu $a0, %lo(D_8009A257)($a0)
    lui $v1, %hi(D_8009A256)
    lbu $v1, %lo(D_8009A256)($v1)
    andi $v0, $v0, 0xFF
    lui $at, %hi(D_8009A25A)
    sh $v0, %lo(D_8009A25A)($at)
    bne $a0, $v1, .L800A41FC
     addiu $v0, $a0, 0x1
    ori $v0, $zero, 0x3
.L800A41EC:
    lui $at, %hi(D_8009A258)
    sb $v0, %lo(D_8009A258)($at)
    j .L800A4208
     addiu $a0, $sp, 0x10
.L800A41FC:
    lui $at, %hi(D_8009A257)
    sb $v0, %lo(D_8009A257)($at)
.L800A4204:
    addiu $a0, $sp, 0x10
.L800A4208:
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    addiu $s0, $sp, 0x18
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_80074D18)
    addiu $at, $at, %lo(D_80074D18)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    lui $at, %hi(D_80074D4C)
    addiu $at, $at, %lo(D_80074D4C)
    addu $at, $at, $v1
    lhu $a1, 0x0($at)
    sra $v0, $v0, 12
    addu $v0, $v0, $a1
    sh $v0, 0x10($sp)
    lui $at, %hi(D_80074D1C)
    addiu $at, $at, %lo(D_80074D1C)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    lui $at, %hi(D_80074D52)
    addiu $at, $at, %lo(D_80074D52)
    addu $at, $at, $v1
    lhu $a1, 0x0($at)
    sra $v0, $v0, 12
    addu $v0, $v0, $a1
    addu $a1, $s0, $zero
    sh $v0, 0x12($sp)
    lui $at, %hi(D_80074D20)
    addiu $at, $at, %lo(D_80074D20)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    lui $at, %hi(D_80074D58)
    addiu $at, $at, %lo(D_80074D58)
    addu $at, $at, $v1
    lhu $a2, 0x0($at)
    lui $v1, %hi(D_8009A254)
    lh $v1, %lo(D_8009A254)($v1)
    sra $v0, $v0, 12
    addu $v0, $v0, $a2
    sra $v1, $v1, 2
    addu $v0, $v0, $v1
    jal ProjectFieldPoint
     sh $v0, 0x14($sp)
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    lui $s3, %hi(screenCentreX)
    addiu $s3, $s3, %lo(screenCentreX)
    lui $s1, %hi(screenCentreY)
    addiu $s1, $s1, %lo(screenCentreY)
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    lhu $a3, 0x0($s3)
    sll $a2, $v0, 5
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    lhu $v0, 0x18($sp)
    lui $at, %hi(D_80074D18)
    addiu $at, $at, %lo(D_80074D18)
    addu $at, $at, $a2
    lw $v1, 0x0($at)
    addu $v0, $v0, $a3
    lui $at, %hi(pointerScreenX)
    sh $v0, %lo(pointerScreenX)($at)
    lhu $v0, 0x1A($sp)
    sra $v1, $v1, 12
    sh $v1, 0x10($sp)
    lhu $a3, 0x0($s1)
    lui $at, %hi(D_80074D1C)
    addiu $at, $at, %lo(D_80074D1C)
    addu $at, $at, $a2
    lw $v1, 0x0($at)
    addu $v0, $v0, $a3
    sra $v1, $v1, 12
    lui $at, %hi(pointerScreenY)
    sh $v0, %lo(pointerScreenY)($at)
    sh $v1, 0x12($sp)
    lui $at, %hi(D_80074D20)
    addiu $at, $at, %lo(D_80074D20)
    addu $at, $at, $a2
    lw $v0, 0x0($at)
    lui $v1, %hi(D_8009A25A)
    lhu $v1, %lo(D_8009A25A)($v1)
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    jal ProjectFieldPoint
     sh $v0, 0x14($sp)
    lhu $v1, 0x18($sp)
    lhu $a1, 0x1A($sp)
    lui $at, %hi(player_screen_depth)
    sw $v0, %lo(player_screen_depth)($at)
    lui $at, %hi(player_screen_place)
    sh $v1, %lo(player_screen_place)($at)
    lui $at, %hi(D_800D6A4A)
    sh $a1, %lo(D_800D6A4A)($at)
    jal KeepViewInsideField
     addu $a0, $s0, $zero
    lui $a0, %hi(field_lines)
    lw $a0, %lo(field_lines)($a0)
    jal KeepViewOnDiagonal
     addu $a1, $s0, $zero
    lhu $t1, 0x18($sp)
    lui $a1, %hi(field_lines)
    lw $a1, %lo(field_lines)($a1)
    sll $a3, $t1, 16
    lh $v0, 0x28($a1)
    sra $a3, $a3, 16
    mult $a3, $v0
    lhu $t2, 0x1A($sp)
    nop
    sll $a2, $t2, 16
    mflo $a0
    lh $v0, 0x2A($a1)
    sra $a2, $a2, 16
    mult $a2, $v0
    lhu $v0, 0x20($a1)
    sra $a0, $a0, 8
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    addu $a0, $a0, $v0
    sll $a0, $a0, 16
    mflo $v1
    lh $v0, 0x18($a1)
    sra $a0, $a0, 16
    div $zero, $a0, $v0
    bne $v0, $zero, .L800A440C
     nop
    break 7
.L800A440C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A4424
     lui $at, 0x8000
    bne $a0, $at, .L800A4424
     nop
    break 6
.L800A4424:
    mfhi $s5
    lhu $v0, 0x22($a1)
    sra $v1, $v1, 8
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sll $v1, $v1, 16
    lh $v0, 0x1A($a1)
    sra $v1, $v1, 16
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A4458
     nop
    break 7
.L800A4458:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A4470
     lui $at, 0x8000
    bne $v1, $at, .L800A4470
     nop
    break 6
.L800A4470:
    mfhi $s4
    lh $v0, 0x2C($a1)
    nop
    mult $a3, $v0
    mflo $v1
    lh $v0, 0x2E($a1)
    nop
    mult $a2, $v0
    lhu $v0, 0x24($a1)
    sra $v1, $v1, 8
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sll $v1, $v1, 16
    mflo $a0
    lh $v0, 0x1C($a1)
    sra $v1, $v1, 16
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A44C4
     nop
    break 7
.L800A44C4:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A44DC
     lui $at, 0x8000
    bne $v1, $at, .L800A44DC
     nop
    break 6
.L800A44DC:
    mfhi $s7
    lhu $v0, 0x26($a1)
    sra $a0, $a0, 8
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    addu $a0, $a0, $v0
    sll $a0, $a0, 16
    lh $v0, 0x1E($a1)
    sra $a0, $a0, 16
    div $zero, $a0, $v0
    bne $v0, $zero, .L800A4510
     nop
    break 7
.L800A4510:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A4528
     lui $at, 0x8000
    bne $a0, $at, .L800A4528
     nop
    break 6
.L800A4528:
    mfhi $s6
    lui $v1, %hi(pointerScreenY)
    lhu $v1, %lo(pointerScreenY)($v1)
    lui $v0, %hi(pointerScreenX)
    lhu $v0, %lo(pointerScreenX)($v0)
    subu $v1, $v1, $t2
    lui $at, %hi(pointerScreenY)
    sh $v1, %lo(pointerScreenY)($at)
    subu $v0, $v0, $t1
    lui $at, %hi(pointerScreenX)
    sh $v0, %lo(pointerScreenX)($at)
    lui $v0, %hi(field_buffers)
    addiu $v0, $v0, %lo(field_buffers)
    addu $fp, $s5, $zero
    sh $s4, 0x20($sp)
    sh $s7, 0x28($sp)
    bne $s2, $v0, .L800A4738
     sh $s6, 0x30($sp)
    addiu $a0, $s2, 0x41D4
    lui $t0, %hi(D_80106098)
    addiu $t0, $t0, %lo(D_80106098)
    lui $v0, %hi(D_8009A2D1)
    lbu $v0, %lo(D_8009A2D1)($v0)
    lui $v1, %hi(D_8009A2DF)
    lbu $v1, %lo(D_8009A2DF)($v1)
    lhu $a2, 0x0($s3)
    lhu $a3, 0x0($s1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    sll $v1, $v1, 24
    sra $v1, $v1, 24
    subu $a2, $a2, $t1
    addu $v0, $v0, $a2
    subu $a3, $a3, $t2
    addu $v1, $v1, $a3
    sh $v0, 0x0($t0)
    lui $at, %hi(D_8010609A)
    sh $v1, %lo(D_8010609A)($at)
    jal SetDrawEnv
     addiu $a1, $t0, -0x8
    addiu $a0, $s2, 0x4294
    lui $t1, %hi(D_801062C0)
    addiu $t1, $t1, %lo(D_801062C0)
    lui $v0, %hi(D_8009A2D1)
    lbu $v0, %lo(D_8009A2D1)($v0)
    lui $v1, %hi(D_8009A2DF)
    lbu $v1, %lo(D_8009A2DF)($v1)
    lhu $a3, 0x0($s3)
    lhu $a2, 0x18($sp)
    lhu $t0, 0x1A($sp)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    sll $v1, $v1, 24
    sra $v1, $v1, 24
    subu $a3, $a3, $a2
    lhu $a2, 0x0($s1)
    addu $v0, $v0, $a3
    sh $v0, 0x0($t1)
    subu $a2, $a2, $t0
    addu $v1, $v1, $a2
    lui $at, %hi(D_801062C2)
    sh $v1, %lo(D_801062C2)($at)
    jal SetDrawEnv
     addiu $a1, $t1, -0x8
    addiu $a0, $s2, 0x42D4
    lui $t1, %hi(D_80106378)
    addiu $t1, $t1, %lo(D_80106378)
    lui $v0, %hi(D_8009A2D1)
    lbu $v0, %lo(D_8009A2D1)($v0)
    lui $v1, %hi(D_8009A2DF)
    lbu $v1, %lo(D_8009A2DF)($v1)
    lhu $a3, 0x0($s3)
    lhu $a2, 0x18($sp)
    lhu $t0, 0x1A($sp)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    sll $v1, $v1, 24
    sra $v1, $v1, 24
    subu $a3, $a3, $a2
    lhu $a2, 0x0($s1)
    addu $v0, $v0, $a3
    sh $v0, 0x0($t1)
    subu $a2, $a2, $t0
    addu $v1, $v1, $a2
    lui $at, %hi(D_8010637A)
    sh $v1, %lo(D_8010637A)($at)
    jal SetDrawEnv
     addiu $a1, $t1, -0x8
    addiu $a0, $s2, 0x4214
    lui $t0, %hi(D_80106150)
    addiu $t0, $t0, %lo(D_80106150)
    lui $v0, %hi(D_8009A2D1)
    lbu $v0, %lo(D_8009A2D1)($v0)
    lui $v1, %hi(D_8009A2DF)
    lbu $v1, %lo(D_8009A2DF)($v1)
    lhu $a2, 0x0($s3)
    lhu $a3, 0x0($s1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    sll $v1, $v1, 24
    sra $v1, $v1, 24
    subu $a2, $a2, $s5
    addu $v0, $v0, $a2
    subu $a3, $a3, $s4
    addu $v1, $v1, $a3
    sh $v0, 0x0($t0)
    lui $at, %hi(D_80106152)
    sh $v1, %lo(D_80106152)($at)
    jal SetDrawEnv
     addiu $a1, $t0, -0x8
    addiu $a0, $s2, 0x4254
    lui $t0, %hi(D_80106208)
    addiu $t0, $t0, %lo(D_80106208)
    lui $v0, %hi(D_8009A2D1)
    lbu $v0, %lo(D_8009A2D1)($v0)
    lui $v1, %hi(D_8009A2DF)
    lbu $v1, %lo(D_8009A2DF)($v1)
    lhu $a2, 0x0($s3)
    lhu $a3, 0x0($s1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    sll $v1, $v1, 24
    sra $v1, $v1, 24
    subu $a2, $a2, $s7
    addu $v0, $v0, $a2
    subu $a3, $a3, $s6
    addu $v1, $v1, $a3
    sh $v0, 0x0($t0)
    lui $at, %hi(D_8010620A)
    sh $v1, %lo(D_8010620A)($at)
    j .L800A4918
     addiu $a1, $t0, -0x8
.L800A4738:
    lui $s0, %hi(D_800F29C4)
    addiu $s0, $s0, %lo(D_800F29C4)
    addu $a0, $s0, $zero
    lui $t0, %hi(D_801060F4)
    addiu $t0, $t0, %lo(D_801060F4)
    lui $v1, %hi(D_8009A2D1)
    lbu $v1, %lo(D_8009A2D1)($v1)
    lui $v0, %hi(D_8009A2DF)
    lbu $v0, %lo(D_8009A2DF)($v0)
    lhu $a2, 0x0($s3)
    lhu $a3, 0x0($s1)
    sll $v1, $v1, 24
    sra $v1, $v1, 24
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    subu $a2, $a2, $t1
    addu $v1, $v1, $a2
    subu $a3, $a3, $t2
    addu $v0, $v0, $a3
    addiu $v0, $v0, 0xE8
    sh $v1, 0x0($t0)
    lui $at, %hi(D_801060F6)
    sh $v0, %lo(D_801060F6)($at)
    jal SetDrawEnv
     addiu $a1, $t0, -0x8
    addiu $a0, $s0, 0xC0
    lui $t1, %hi(D_8010631C)
    addiu $t1, $t1, %lo(D_8010631C)
    lui $v1, %hi(D_8009A2D1)
    lbu $v1, %lo(D_8009A2D1)($v1)
    lui $v0, %hi(D_8009A2DF)
    lbu $v0, %lo(D_8009A2DF)($v0)
    lhu $a3, 0x0($s3)
    lhu $a2, 0x18($sp)
    lhu $t0, 0x1A($sp)
    sll $v1, $v1, 24
    sra $v1, $v1, 24
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    subu $a3, $a3, $a2
    lhu $a2, 0x0($s1)
    addu $v1, $v1, $a3
    sh $v1, 0x0($t1)
    subu $a2, $a2, $t0
    addu $v0, $v0, $a2
    addiu $v0, $v0, 0xE8
    lui $at, %hi(D_8010631E)
    sh $v0, %lo(D_8010631E)($at)
    jal SetDrawEnv
     addiu $a1, $t1, -0x8
    addiu $a0, $s0, 0x100
    lui $t1, %hi(D_801063D4)
    addiu $t1, $t1, %lo(D_801063D4)
    lui $v1, %hi(D_8009A2D1)
    lbu $v1, %lo(D_8009A2D1)($v1)
    lui $v0, %hi(D_8009A2DF)
    lbu $v0, %lo(D_8009A2DF)($v0)
    lhu $a3, 0x0($s3)
    lhu $a2, 0x18($sp)
    lhu $t0, 0x1A($sp)
    sll $v1, $v1, 24
    sra $v1, $v1, 24
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    subu $a3, $a3, $a2
    lhu $a2, 0x0($s1)
    addu $v1, $v1, $a3
    sh $v1, 0x0($t1)
    subu $a2, $a2, $t0
    addu $v0, $v0, $a2
    addiu $v0, $v0, 0xE8
    lui $at, %hi(D_801063D6)
    sh $v0, %lo(D_801063D6)($at)
    jal SetDrawEnv
     addiu $a1, $t1, -0x8
    addiu $a0, $s0, 0x40
    lui $t0, %hi(D_801061AC)
    addiu $t0, $t0, %lo(D_801061AC)
    lui $v1, %hi(D_8009A2D1)
    lbu $v1, %lo(D_8009A2D1)($v1)
    lui $v0, %hi(D_8009A2DF)
    lbu $v0, %lo(D_8009A2DF)($v0)
    lhu $a2, 0x0($s3)
    lhu $a3, 0x0($s1)
    sll $v1, $v1, 24
    sra $v1, $v1, 24
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    subu $a2, $a2, $s5
    addu $v1, $v1, $a2
    subu $a3, $a3, $s4
    addu $v0, $v0, $a3
    addiu $v0, $v0, 0xE8
    sh $v1, 0x0($t0)
    lui $at, %hi(D_801061AE)
    sh $v0, %lo(D_801061AE)($at)
    jal SetDrawEnv
     addiu $a1, $t0, -0x8
    addiu $a0, $s0, 0x80
    lui $t0, %hi(D_80106264)
    addiu $t0, $t0, %lo(D_80106264)
    addiu $a1, $t0, -0x8
    lui $v1, %hi(D_8009A2D1)
    lbu $v1, %lo(D_8009A2D1)($v1)
    lui $v0, %hi(D_8009A2DF)
    lbu $v0, %lo(D_8009A2DF)($v0)
    lhu $a2, 0x0($s3)
    lhu $a3, 0x0($s1)
    sll $v1, $v1, 24
    sra $v1, $v1, 24
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    subu $a2, $a2, $s7
    addu $v1, $v1, $a2
    subu $a3, $a3, $s6
    addu $v0, $v0, $a3
    addiu $v0, $v0, 0xE8
    sh $v1, 0x0($t0)
    lui $at, %hi(D_80106266)
    sh $v0, %lo(D_80106266)($at)
.L800A4918:
    jal SetDrawEnv
     nop
    lui $a1, %hi(D_8009A2D1)
    lbu $a1, %lo(D_8009A2D1)($a1)
    lui $a2, %hi(D_8009A2DF)
    lbu $a2, %lo(D_8009A2DF)($a2)
    lhu $v0, 0x18($sp)
    lhu $a0, 0x1A($sp)
    lui $a3, %hi(screenCentreX)
    lhu $a3, %lo(screenCentreX)($a3)
    lhu $t4, 0x20($sp)
    sll $a1, $a1, 24
    sra $t0, $a1, 24
    sll $a2, $a2, 24
    sra $t1, $a2, 24
    sra $t2, $a1, 24
    sra $t3, $a2, 24
    sra $a1, $a1, 24
    sra $a2, $a2, 24
    subu $v1, $zero, $v0
    lui $at, %hi(fieldScrollX)
    sh $v1, %lo(fieldScrollX)($at)
    subu $v1, $zero, $a0
    addiu $v0, $v0, 0x140
    subu $v0, $v0, $a3
    subu $v0, $v0, $t0
    addiu $a0, $a0, 0xE8
    lui $at, %hi(layer2_view)
    sh $v0, %lo(layer2_view)($at)
    addiu $v0, $fp, 0x140
    subu $v0, $v0, $a3
    subu $v0, $v0, $t2
    lui $at, %hi(layer3_view)
    sh $v0, %lo(layer3_view)($at)
    addiu $v0, $t4, 0xE8
    lui $at, %hi(fieldScrollY)
    sh $v1, %lo(fieldScrollY)($at)
    lui $v1, %hi(screenCentreY)
    lhu $v1, %lo(screenCentreY)($v1)
    lhu $t4, 0x28($sp)
    subu $a0, $a0, $v1
    subu $a0, $a0, $t1
    subu $v0, $v0, $v1
    subu $v0, $v0, $t3
    lui $at, %hi(D_800718B6)
    sh $v0, %lo(D_800718B6)($at)
    addiu $v0, $t4, 0x140
    subu $v0, $v0, $a3
    lhu $t4, 0x30($sp)
    subu $v0, $v0, $a1
    lui $at, %hi(D_800718B2)
    sh $a0, %lo(D_800718B2)($at)
    lui $at, %hi(layer4_view)
    sh $v0, %lo(layer4_view)($at)
    addiu $v0, $t4, 0xE8
    subu $v0, $v0, $v1
    subu $v0, $v0, $a2
    lui $at, %hi(D_800718BA)
    sh $v0, %lo(D_800718BA)($at)
    j .L800A52D4
     nop
.L800A4A0C:
    lui $a1, %hi(field_lines)
    lw $a1, %lo(field_lines)($a1)
    lui $t1, %hi(fieldScrollX)
    lh $t1, %lo(fieldScrollX)($t1)
    lh $v0, 0x28($a1)
    subu $a3, $zero, $t1
    mult $a3, $v0
    lui $t0, %hi(fieldScrollY)
    lh $t0, %lo(fieldScrollY)($t0)
    mflo $a0
    lh $v0, 0x2A($a1)
    subu $a2, $zero, $t0
    mult $a2, $v0
    lhu $v0, 0x20($a1)
    sra $a0, $a0, 8
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    addu $a0, $a0, $v0
    sll $a0, $a0, 16
    mflo $v1
    lh $v0, 0x18($a1)
    sra $a0, $a0, 16
    div $zero, $a0, $v0
    bne $v0, $zero, .L800A4A74
     nop
    break 7
.L800A4A74:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A4A8C
     lui $at, 0x8000
    bne $a0, $at, .L800A4A8C
     nop
    break 6
.L800A4A8C:
    mfhi $s3
    lhu $v0, 0x22($a1)
    sra $v1, $v1, 8
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sll $v1, $v1, 16
    lh $v0, 0x1A($a1)
    sra $v1, $v1, 16
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A4AC0
     nop
    break 7
.L800A4AC0:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A4AD8
     lui $at, 0x8000
    bne $v1, $at, .L800A4AD8
     nop
    break 6
.L800A4AD8:
    mfhi $s4
    lh $v0, 0x2C($a1)
    nop
    mult $a3, $v0
    mflo $v1
    lh $v0, 0x2E($a1)
    nop
    mult $a2, $v0
    lhu $v0, 0x24($a1)
    sra $v1, $v1, 8
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sll $v1, $v1, 16
    mflo $a0
    lh $v0, 0x1C($a1)
    sra $v1, $v1, 16
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A4B2C
     nop
    break 7
.L800A4B2C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A4B44
     lui $at, 0x8000
    bne $v1, $at, .L800A4B44
     nop
    break 6
.L800A4B44:
    mfhi $s5
    lhu $v0, 0x26($a1)
    sra $a0, $a0, 8
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    addu $a0, $a0, $v0
    sll $a0, $a0, 16
    lh $v0, 0x1E($a1)
    sra $a0, $a0, 16
    div $zero, $a0, $v0
    bne $v0, $zero, .L800A4B78
     nop
    break 7
.L800A4B78:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A4B90
     lui $at, 0x8000
    bne $a0, $at, .L800A4B90
     nop
    break 6
.L800A4B90:
    mfhi $s6
    addu $t2, $t0, $zero
    lui $v0, %hi(field_buffers)
    addiu $v0, $v0, %lo(field_buffers)
    addu $fp, $s3, $zero
    sh $s4, 0x20($sp)
    sh $s5, 0x28($sp)
    bne $s2, $v0, .L800A4E14
     sh $s6, 0x30($sp)
    addiu $a0, $s2, 0x41D4
    lui $a3, %hi(D_80106098)
    addiu $a3, $a3, %lo(D_80106098)
    lui $s1, %hi(screenCentreX)
    addiu $s1, $s1, %lo(screenCentreX)
    lui $s0, %hi(screenCentreY)
    addiu $s0, $s0, %lo(screenCentreY)
    lui $v0, %hi(D_8009A2D1)
    lbu $v0, %lo(D_8009A2D1)($v0)
    lui $t0, %hi(model_view)
    lw $t0, %lo(model_view)($t0)
    lhu $v1, 0x0($s1)
    sll $v0, $v0, 24
    lhu $a2, 0x20($t0)
    sra $v0, $v0, 24
    subu $v1, $v1, $a2
    addu $v1, $v1, $t1
    addu $v0, $v0, $v1
    sh $v0, 0x0($a3)
    lui $v0, %hi(D_8009A2DF)
    lbu $v0, %lo(D_8009A2DF)($v0)
    lhu $v1, 0x0($s0)
    lhu $a2, 0x22($t0)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    addu $v1, $v1, $a2
    addu $v1, $v1, $t2
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010609A)
    sh $v0, %lo(D_8010609A)($at)
    jal SetDrawEnv
     addiu $a1, $a3, -0x8
    addiu $a0, $s2, 0x4294
    lui $t2, %hi(D_801062C0)
    addiu $t2, $t2, %lo(D_801062C0)
    lui $v1, %hi(D_8009A2D1)
    lbu $v1, %lo(D_8009A2D1)($v1)
    lui $a2, %hi(D_8009A2DF)
    lbu $a2, %lo(D_8009A2DF)($a2)
    lui $t1, %hi(model_view)
    lw $t1, %lo(model_view)($t1)
    lhu $v0, 0x0($s1)
    lui $t0, %hi(fieldScrollX)
    lhu $t0, %lo(fieldScrollX)($t0)
    sll $v1, $v1, 24
    sra $v1, $v1, 24
    sll $a2, $a2, 24
    lhu $a3, 0x20($t1)
    sra $a2, $a2, 24
    subu $v0, $v0, $a3
    addu $v0, $v0, $t0
    addu $v1, $v1, $v0
    sh $v1, 0x0($t2)
    lhu $v0, 0x0($s0)
    lhu $v1, 0x22($t1)
    lui $a3, %hi(fieldScrollY)
    lhu $a3, %lo(fieldScrollY)($a3)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a3
    addu $a2, $a2, $v0
    lui $at, %hi(D_801062C2)
    sh $a2, %lo(D_801062C2)($at)
    jal SetDrawEnv
     addiu $a1, $t2, -0x8
    addiu $a0, $s2, 0x42D4
    lui $t2, %hi(D_80106378)
    addiu $t2, $t2, %lo(D_80106378)
    lui $v1, %hi(D_8009A2D1)
    lbu $v1, %lo(D_8009A2D1)($v1)
    lui $a2, %hi(D_8009A2DF)
    lbu $a2, %lo(D_8009A2DF)($a2)
    lui $t1, %hi(model_view)
    lw $t1, %lo(model_view)($t1)
    lhu $v0, 0x0($s1)
    lui $t0, %hi(fieldScrollX)
    lhu $t0, %lo(fieldScrollX)($t0)
    sll $v1, $v1, 24
    sra $v1, $v1, 24
    sll $a2, $a2, 24
    lhu $a3, 0x20($t1)
    sra $a2, $a2, 24
    subu $v0, $v0, $a3
    addu $v0, $v0, $t0
    addu $v1, $v1, $v0
    sh $v1, 0x0($t2)
    lhu $v0, 0x0($s0)
    lhu $v1, 0x22($t1)
    lui $a3, %hi(fieldScrollY)
    lhu $a3, %lo(fieldScrollY)($a3)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a3
    addu $a2, $a2, $v0
    lui $at, %hi(D_8010637A)
    sh $a2, %lo(D_8010637A)($at)
    jal SetDrawEnv
     addiu $a1, $t2, -0x8
    addiu $a0, $s2, 0x4214
    lui $t0, %hi(D_80106150)
    addiu $t0, $t0, %lo(D_80106150)
    lui $v1, %hi(D_8009A2D1)
    lbu $v1, %lo(D_8009A2D1)($v1)
    lui $a3, %hi(model_view)
    lw $a3, %lo(model_view)($a3)
    lhu $a2, 0x0($s1)
    sll $v1, $v1, 24
    lhu $v0, 0x20($a3)
    sra $v1, $v1, 24
    subu $a2, $a2, $v0
    subu $a2, $a2, $s3
    lui $v0, %hi(D_8009A2DF)
    lbu $v0, %lo(D_8009A2DF)($v0)
    addu $v1, $v1, $a2
    sh $v1, 0x0($t0)
    lhu $v1, 0x0($s0)
    lhu $a2, 0x22($a3)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    addu $v1, $v1, $a2
    subu $v1, $v1, $s4
    addu $v0, $v0, $v1
    lui $at, %hi(D_80106152)
    sh $v0, %lo(D_80106152)($at)
    jal SetDrawEnv
     addiu $a1, $t0, -0x8
    addiu $a0, $s2, 0x4254
    lui $t0, %hi(D_80106208)
    addiu $t0, $t0, %lo(D_80106208)
    lui $v1, %hi(D_8009A2D1)
    lbu $v1, %lo(D_8009A2D1)($v1)
    lui $a3, %hi(model_view)
    lw $a3, %lo(model_view)($a3)
    lhu $a2, 0x0($s1)
    sll $v1, $v1, 24
    lhu $v0, 0x20($a3)
    sra $v1, $v1, 24
    subu $a2, $a2, $v0
    subu $a2, $a2, $s5
    lui $v0, %hi(D_8009A2DF)
    lbu $v0, %lo(D_8009A2DF)($v0)
    addu $v1, $v1, $a2
    sh $v1, 0x0($t0)
    lhu $v1, 0x0($s0)
    lhu $a2, 0x22($a3)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    addu $v1, $v1, $a2
    subu $v1, $v1, $s6
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010620A)
    sh $v0, %lo(D_8010620A)($at)
    j .L800A508C
     addiu $a1, $t0, -0x8
.L800A4E14:
    lui $s1, %hi(D_800F29C4)
    addiu $s1, $s1, %lo(D_800F29C4)
    addu $a0, $s1, $zero
    lui $a3, %hi(D_801060F4)
    addiu $a3, $a3, %lo(D_801060F4)
    lui $s2, %hi(screenCentreX)
    addiu $s2, $s2, %lo(screenCentreX)
    lui $s0, %hi(screenCentreY)
    addiu $s0, $s0, %lo(screenCentreY)
    lui $v0, %hi(D_8009A2D1)
    lbu $v0, %lo(D_8009A2D1)($v0)
    lui $t0, %hi(model_view)
    lw $t0, %lo(model_view)($t0)
    lhu $v1, 0x0($s2)
    sll $v0, $v0, 24
    lhu $a2, 0x20($t0)
    sra $v0, $v0, 24
    subu $v1, $v1, $a2
    addu $v1, $v1, $t1
    addu $v0, $v0, $v1
    sh $v0, 0x0($a3)
    lui $v0, %hi(D_8009A2DF)
    lbu $v0, %lo(D_8009A2DF)($v0)
    lhu $v1, 0x0($s0)
    lhu $a2, 0x22($t0)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    addu $v1, $v1, $a2
    addu $v1, $v1, $t2
    addu $v0, $v0, $v1
    addiu $v0, $v0, 0xE8
    lui $at, %hi(D_801060F6)
    sh $v0, %lo(D_801060F6)($at)
    jal SetDrawEnv
     addiu $a1, $a3, -0x8
    addiu $a0, $s1, 0xC0
    lui $t2, %hi(D_8010631C)
    addiu $t2, $t2, %lo(D_8010631C)
    lui $v1, %hi(D_8009A2D1)
    lbu $v1, %lo(D_8009A2D1)($v1)
    lui $a2, %hi(D_8009A2DF)
    lbu $a2, %lo(D_8009A2DF)($a2)
    lui $t1, %hi(model_view)
    lw $t1, %lo(model_view)($t1)
    lhu $v0, 0x0($s2)
    lui $t0, %hi(fieldScrollX)
    lhu $t0, %lo(fieldScrollX)($t0)
    sll $v1, $v1, 24
    sra $v1, $v1, 24
    sll $a2, $a2, 24
    lhu $a3, 0x20($t1)
    sra $a2, $a2, 24
    subu $v0, $v0, $a3
    addu $v0, $v0, $t0
    addu $v1, $v1, $v0
    sh $v1, 0x0($t2)
    lhu $v0, 0x0($s0)
    lhu $v1, 0x22($t1)
    lui $a3, %hi(fieldScrollY)
    lhu $a3, %lo(fieldScrollY)($a3)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a3
    addu $a2, $a2, $v0
    addiu $a2, $a2, 0xE8
    lui $at, %hi(D_8010631E)
    sh $a2, %lo(D_8010631E)($at)
    jal SetDrawEnv
     addiu $a1, $t2, -0x8
    addiu $a0, $s1, 0x100
    lui $t2, %hi(D_801063D4)
    addiu $t2, $t2, %lo(D_801063D4)
    lui $v1, %hi(D_8009A2D1)
    lbu $v1, %lo(D_8009A2D1)($v1)
    lui $a2, %hi(D_8009A2DF)
    lbu $a2, %lo(D_8009A2DF)($a2)
    lui $t1, %hi(model_view)
    lw $t1, %lo(model_view)($t1)
    lhu $v0, 0x0($s2)
    lui $t0, %hi(fieldScrollX)
    lhu $t0, %lo(fieldScrollX)($t0)
    sll $v1, $v1, 24
    sra $v1, $v1, 24
    sll $a2, $a2, 24
    lhu $a3, 0x20($t1)
    sra $a2, $a2, 24
    subu $v0, $v0, $a3
    addu $v0, $v0, $t0
    addu $v1, $v1, $v0
    sh $v1, 0x0($t2)
    lhu $v0, 0x0($s0)
    lhu $v1, 0x22($t1)
    lui $a3, %hi(fieldScrollY)
    lhu $a3, %lo(fieldScrollY)($a3)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a3
    addu $a2, $a2, $v0
    addiu $a2, $a2, 0xE8
    lui $at, %hi(D_801063D6)
    sh $a2, %lo(D_801063D6)($at)
    jal SetDrawEnv
     addiu $a1, $t2, -0x8
    addiu $a0, $s1, 0x40
    lui $t0, %hi(D_801061AC)
    addiu $t0, $t0, %lo(D_801061AC)
    lui $v1, %hi(D_8009A2D1)
    lbu $v1, %lo(D_8009A2D1)($v1)
    lui $a3, %hi(model_view)
    lw $a3, %lo(model_view)($a3)
    lhu $a2, 0x0($s2)
    sll $v1, $v1, 24
    lhu $v0, 0x20($a3)
    sra $v1, $v1, 24
    subu $a2, $a2, $v0
    subu $a2, $a2, $s3
    lui $v0, %hi(D_8009A2DF)
    lbu $v0, %lo(D_8009A2DF)($v0)
    addu $v1, $v1, $a2
    sh $v1, 0x0($t0)
    lhu $v1, 0x0($s0)
    lhu $a2, 0x22($a3)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    addu $v1, $v1, $a2
    subu $v1, $v1, $s4
    addu $v0, $v0, $v1
    addiu $v0, $v0, 0xE8
    lui $at, %hi(D_801061AE)
    sh $v0, %lo(D_801061AE)($at)
    jal SetDrawEnv
     addiu $a1, $t0, -0x8
    addiu $a0, $s1, 0x80
    lui $t0, %hi(D_80106264)
    addiu $t0, $t0, %lo(D_80106264)
    addiu $a1, $t0, -0x8
    lui $v1, %hi(D_8009A2D1)
    lbu $v1, %lo(D_8009A2D1)($v1)
    lui $a3, %hi(model_view)
    lw $a3, %lo(model_view)($a3)
    lhu $a2, 0x0($s2)
    sll $v1, $v1, 24
    lhu $v0, 0x20($a3)
    sra $v1, $v1, 24
    subu $a2, $a2, $v0
    subu $a2, $a2, $s5
    lui $v0, %hi(D_8009A2DF)
    lbu $v0, %lo(D_8009A2DF)($v0)
    addu $v1, $v1, $a2
    sh $v1, 0x0($t0)
    lhu $v1, 0x0($s0)
    lhu $a2, 0x22($a3)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    addu $v1, $v1, $a2
    subu $v1, $v1, $s6
    addu $v0, $v0, $v1
    addiu $v0, $v0, 0xE8
    lui $at, %hi(D_80106266)
    sh $v0, %lo(D_80106266)($at)
.L800A508C:
    jal SetDrawEnv
     nop
    ori $v0, $zero, 0x140
    lui $a0, %hi(D_8009A2D1)
    lbu $a0, %lo(D_8009A2D1)($a0)
    lui $a1, %hi(D_8009A2DF)
    lbu $a1, %lo(D_8009A2DF)($a1)
    lui $v1, %hi(fieldScrollX)
    lhu $v1, %lo(fieldScrollX)($v1)
    lui $a3, %hi(screenCentreX)
    lhu $a3, %lo(screenCentreX)($a3)
    lhu $t4, 0x20($sp)
    sll $a0, $a0, 24
    sra $a2, $a0, 24
    sll $a1, $a1, 24
    sra $t0, $a1, 24
    sra $t1, $a0, 24
    sra $t2, $a1, 24
    sra $a0, $a0, 24
    sra $a1, $a1, 24
    subu $v0, $v0, $v1
    subu $v0, $v0, $a3
    subu $v0, $v0, $a2
    lui $at, %hi(layer2_view)
    sh $v0, %lo(layer2_view)($at)
    ori $v0, $zero, 0xE8
    lui $v1, %hi(fieldScrollY)
    lhu $v1, %lo(fieldScrollY)($v1)
    lui $a2, %hi(screenCentreY)
    lhu $a2, %lo(screenCentreY)($a2)
    subu $v0, $v0, $v1
    subu $v0, $v0, $a2
    subu $v0, $v0, $t0
    lui $at, %hi(D_800718B2)
    sh $v0, %lo(D_800718B2)($at)
    addiu $v0, $fp, 0x140
    subu $v0, $v0, $a3
    subu $v0, $v0, $t1
    lui $at, %hi(layer3_view)
    sh $v0, %lo(layer3_view)($at)
    addiu $v0, $t4, 0xE8
    subu $v0, $v0, $a2
    lhu $t4, 0x28($sp)
    subu $v0, $v0, $t2
    lui $at, %hi(D_800718B6)
    sh $v0, %lo(D_800718B6)($at)
    addiu $v0, $t4, 0x140
    subu $v0, $v0, $a3
    lhu $t4, 0x30($sp)
    subu $v0, $v0, $a0
    lui $at, %hi(layer4_view)
    sh $v0, %lo(layer4_view)($at)
    addiu $v0, $t4, 0xE8
    subu $v0, $v0, $a2
    subu $v0, $v0, $a1
    lui $at, %hi(D_800718BA)
    sh $v0, %lo(D_800718BA)($at)
    j .L800A52D4
     nop
.L800A5178:
    lui $v1, %hi(field_movie_camera_off)
    lbu $v1, %lo(field_movie_camera_off)($v1)
    nop
    bne $v1, $v0, .L800A5228
     nop
    lui $v0, %hi(field_buffers)
    addiu $v0, $v0, %lo(field_buffers)
    bne $s2, $v0, .L800A51E0
     addiu $a0, $s2, 0x41D4
    lui $t0, %hi(D_80106098)
    addiu $t0, $t0, %lo(D_80106098)
    lui $v0, %hi(screenCentreX)
    lhu $v0, %lo(screenCentreX)($v0)
    lui $a2, %hi(fieldScrollX)
    lhu $a2, %lo(fieldScrollX)($a2)
    lui $v1, %hi(screenCentreY)
    lhu $v1, %lo(screenCentreY)($v1)
    lui $a3, %hi(fieldScrollY)
    lhu $a3, %lo(fieldScrollY)($a3)
    addu $v0, $v0, $a2
    addu $v1, $v1, $a3
    sh $v0, 0x0($t0)
    lui $at, %hi(D_8010609A)
    sh $v1, %lo(D_8010609A)($at)
    j .L800A52CC
     addiu $a1, $t0, -0x8
.L800A51E0:
    lui $a0, %hi(D_800F29C4)
    addiu $a0, $a0, %lo(D_800F29C4)
    lui $t0, %hi(D_801060F4)
    addiu $t0, $t0, %lo(D_801060F4)
    addiu $a1, $t0, -0x8
    lui $v1, %hi(screenCentreX)
    lhu $v1, %lo(screenCentreX)($v1)
    lui $a2, %hi(fieldScrollX)
    lhu $a2, %lo(fieldScrollX)($a2)
    lui $v0, %hi(screenCentreY)
    lhu $v0, %lo(screenCentreY)($v0)
    lui $a3, %hi(fieldScrollY)
    lhu $a3, %lo(fieldScrollY)($a3)
    addu $v1, $v1, $a2
    addu $v0, $v0, $a3
    addiu $v0, $v0, 0xE8
    j .L800A52C4
     sh $v1, 0x0($t0)
.L800A5228:
    lui $v0, %hi(field_buffers)
    addiu $v0, $v0, %lo(field_buffers)
    bne $s2, $v0, .L800A5280
     addiu $a0, $s2, 0x41D4
    lui $a2, %hi(model_view)
    lw $a2, %lo(model_view)($a2)
    lui $v0, %hi(screenCentreX)
    lhu $v0, %lo(screenCentreX)($v0)
    lhu $v1, 0x20($a2)
    lui $a1, %hi(D_80106098)
    addiu $a1, $a1, %lo(D_80106098)
    subu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    lui $v0, %hi(screenCentreY)
    lhu $v0, %lo(screenCentreY)($v0)
    lhu $v1, 0x22($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010609A)
    sh $v0, %lo(D_8010609A)($at)
    j .L800A52CC
     addiu $a1, $a1, -0x8
.L800A5280:
    lui $a0, %hi(D_800F29C4)
    addiu $a0, $a0, %lo(D_800F29C4)
    lui $a2, %hi(model_view)
    lw $a2, %lo(model_view)($a2)
    lui $v0, %hi(screenCentreX)
    lhu $v0, %lo(screenCentreX)($v0)
    lhu $v1, 0x20($a2)
    lui $a1, %hi(D_801060F4)
    addiu $a1, $a1, %lo(D_801060F4)
    subu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    lui $v0, %hi(screenCentreY)
    lhu $v0, %lo(screenCentreY)($v0)
    lhu $v1, 0x22($a2)
    addiu $a1, $a1, -0x8
    addu $v0, $v0, $v1
    addiu $v0, $v0, 0xE8
.L800A52C4:
    lui $at, %hi(D_801060F6)
    sh $v0, %lo(D_801060F6)($at)
.L800A52CC:
    jal SetDrawEnv
     nop
.L800A52D4:
    lw $ra, 0x6C($sp)
    lw $fp, 0x68($sp)
    lw $s7, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop
