# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80027354 DrawMenuSignsLow
# WHAT IT DOES: Draws a row of small letters.
# HOW: Letter by letter, 8 dots apart, until a 255 or until most_letters letters are drawn.
# Entry: the place, the letters (none if the pointer is 0), the colour. Exit: the packets.
.section .text.DrawMenuSignsLow, "ax", @progbits
.globl DrawMenuSignsLow
DrawMenuSignsLow:
    addiu $sp, $sp, -0x30
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a3, $zero
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s3, 0x1C($sp)
    beq $s0, $zero, .L800273E0
     sw $s2, 0x18($sp)
    lbu $v0, %gp_rel(most_letters)($gp)
    nop
    beq $v0, $zero, .L800273E0
     addu $s2, $zero, $zero
    ori $s5, $zero, 0xFF
    sll $s3, $a1, 16
.L8002739C:
    lbu $a2, 0x0($s0)
    nop
    beq $a2, $s5, .L800273E0
     addiu $s0, $s0, 0x1
    sll $a0, $s1, 16
    sra $a0, $a0, 16
    sra $a1, $s3, 16
    jal DrawMenuSignLow
     andi $a3, $s4, 0xFF
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    lbu $v1, %gp_rel(most_letters)($gp)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L8002739C
     addiu $s1, $s1, 0x8
.L800273E0:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine main 80027408 DrawGaugeLow
# WHAT IT DOES: Draws a thin gauge of a value against its maximum, with the change that is about to come.
# HOW: Three shaded rectangles: the value from its colour to light grey, the value after the change in
#      green for a gain and red for a loss, and a dark red ground a line higher than the others.
# Entry: the gauge. Exit: up to three packets; none if the maximum is 0.
.section .text.DrawGaugeLow, "ax", @progbits
.globl DrawGaugeLow
DrawGaugeLow:
    addiu $sp, $sp, -0x40
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x3C($sp)
    sw $fp, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s0, 0x18($sp)
    lh $a0, 0xA($s1)
    nop
    beq $a0, $zero, .L8002795C
     nop
    lh $v1, 0x4($s1)
    lh $v0, 0xE($s1)
    nop
    mult $v1, $v0
    mflo $v0
    div $zero, $v0, $a0
    bne $a0, $zero, .L8002746C
     nop
    break 7
.L8002746C:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L80027484
     lui $at, 0x8000
    bne $v0, $at, .L80027484
     nop
    break 6
.L80027484:
    mflo $a1
    lh $v0, 0x8($s1)
    nop
    mult $v1, $v0
    mflo $v0
    div $zero, $v0, $a0
    bne $a0, $zero, .L800274A8
     nop
    break 7
.L800274A8:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800274C0
     lui $at, 0x8000
    bne $v0, $at, .L800274C0
     nop
    break 6
.L800274C0:
    mflo $s0
    lhu $s4, 0x0($s1)
    lhu $s5, 0x2($s1)
    lhu $s6, 0x6($s1)
    addu $fp, $v1, $zero
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetPolyG4
     addu $s7, $a1, $zero
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s4, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s5, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $s0, $s4, $s0
    sh $s0, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s5, 0x12($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s4, 0x18($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $v1, $s5, $s6
    sh $v1, 0x1A($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s0, 0x20($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $v1, 0x22($v0)
    lbu $s0, 0x10($s1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    lbu $s2, 0x11($s1)
    lbu $s3, 0x12($s1)
    sb $s0, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0x6($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0xC8
    sb $v1, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0xE($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0x14($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x15($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0x16($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x1C($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x1D($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x1E($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x24
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lh $a0, 0xC($s1)
    nop
    beq $a0, $zero, .L800277EC
     ori $v0, $zero, 0x1
    bne $a0, $v0, .L80027674
     ori $s0, $zero, 0xC8
    addu $s0, $zero, $zero
    ori $s2, $zero, 0xC8
    j .L8002767C
     ori $s3, $zero, 0x50
.L80027674:
    addu $s2, $zero, $zero
    addu $s3, $zero, $zero
.L8002767C:
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetPolyG4
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s4, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s5, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $a0, $s4, $s7
    sh $a0, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s5, 0x12($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s4, 0x18($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $v1, $s5, $s6
    sh $v1, 0x1A($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $a0, 0x20($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $v1, 0x22($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0x6($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0xE($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0x14($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x15($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0x16($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0x1C($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x1D($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0x1E($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x24
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
.L800277EC:
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetPolyG4
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s4, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s5, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $a0, $s4, $fp
    sh $a0, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s5, 0x12($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $v1, $s5, $s6
    sh $s4, 0x18($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $v1, $v1, 0x1
    sh $v1, 0x1A($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $a0, 0x20($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $v1, 0x22($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0x50
    sb $v1, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x6($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0xE($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x14($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x15($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x16($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x1C($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x1D($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x1E($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x24
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
.L8002795C:
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine main 80027990 DrawGreyOutlineLow
# WHAT IT DOES: Draws the outline of a rectangle in a grey of any brightness.
# HOW: Three lines in a row for the top, the right and the bottom, one line for the left side.
# Entry: the place and the size, the brightness. Exit: two packets.
.section .text.DrawGreyOutlineLow, "ax", @progbits
.globl DrawGreyOutlineLow
DrawGreyOutlineLow:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, 0x5555
    sw $s3, 0x1C($sp)
    lw $s3, 0x38($sp)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x6
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x4C
    sb $v0, 0x7($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $a0, 0x5555
    sw $a0, 0x18($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $s2, $a1, $zero
    sh $s0, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $a2, $s0, $a2
    sh $s2, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $a2, $a2, -0x1
    sh $a2, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s2, 0xE($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $s1, $s2, $a3
    sh $a2, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $s1, $s1, -0x1
    sh $s1, 0x12($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s0, 0x14($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0x16($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0x6($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x1C
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x3
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x40
    sb $v0, 0x7($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s0, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s2, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s0, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0xE($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0x6($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x10
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 80027B84 DrawRectFrameLow
# WHAT IT DOES: Draws a see-through box that looks pressed in: the trough of a scroll bar.
# HOW: Dark lines at the top and the left, lighter ones at the bottom and the right, a grey ground.
# Entry: the rectangle. Exit: five packets.
.section .text.DrawRectFrameLow, "ax", @progbits
.globl DrawRectFrameLow
DrawRectFrameLow:
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s3, 0x1C($sp)
    ori $s3, $zero, 0x3
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sb $s3, 0x3($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $s2, $zero, 0x40
    sb $s2, 0x7($v0)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($s0)
    nop
    sh $v0, 0x8($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0xA($v1)
    lhu $v0, 0x0($s0)
    lhu $v1, 0x4($s0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x1
    sh $v0, 0xC($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0xE($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0x10
    sb $v1, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x6($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x10
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     ori $s1, $zero, 0x70
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0x3($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x7($v0)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($s0)
    nop
    sh $v0, 0x8($v1)
    lhu $v0, 0x2($s0)
    lhu $v1, 0x6($s0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x1
    sh $v0, 0xA($v1)
    lhu $v0, 0x0($s0)
    lhu $v1, 0x4($s0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x1
    sh $v0, 0xC($v1)
    lhu $v0, 0x2($s0)
    lhu $v1, 0x6($s0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x1
    sh $v0, 0xE($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s1, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s1, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s1, 0x6($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x10
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0x3($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x7($v0)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($s0)
    nop
    sh $v0, 0x8($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0xA($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($s0)
    nop
    sh $v0, 0xC($v1)
    lhu $v0, 0x2($s0)
    lhu $v1, 0x6($s0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x1
    sh $v0, 0xE($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0x20
    sb $v1, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x6($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x10
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0x3($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x7($v0)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lhu $v0, 0x0($s0)
    lhu $v1, 0x4($s0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x1
    sh $v0, 0x8($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0xA($v1)
    lhu $v0, 0x0($s0)
    lhu $v1, 0x4($s0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x1
    sh $v0, 0xC($v1)
    lhu $v0, 0x2($s0)
    lhu $v1, 0x6($s0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x1
    sh $v0, 0xE($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s1, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s1, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s1, 0x6($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x10
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0x3($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x60
    sb $v0, 0x7($v1)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($s0)
    nop
    sh $v0, 0x8($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0xA($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x4($s0)
    nop
    sh $v0, 0xC($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0xE($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0x50
    sb $v1, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x6($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x10
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 80028030 DrawRaisedBoxLow
# WHAT IT DOES: Draws a solid box that looks raised: the grip of a scroll bar.
# HOW: Light lines at the top and the left, darker ones at the bottom and the right, a grey ground.
# Entry: the rectangle. Exit: five packets.
.section .text.DrawRaisedBoxLow, "ax", @progbits
.globl DrawRaisedBoxLow
DrawRaisedBoxLow:
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x18($sp)
    ori $s2, $zero, 0x3
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sb $s2, 0x3($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $s1, $zero, 0x40
    sb $s1, 0x7($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($s0)
    nop
    sh $v0, 0x8($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0xA($v1)
    lhu $v0, 0x0($s0)
    lhu $v1, 0x4($s0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x1
    sh $v0, 0xC($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0xE($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0xF0
    sb $v1, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x6($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x10
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x3($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s1, 0x7($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($s0)
    nop
    sh $v0, 0x8($v1)
    lhu $v0, 0x2($s0)
    lhu $v1, 0x6($s0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x1
    sh $v0, 0xA($v1)
    lhu $v0, 0x0($s0)
    lhu $v1, 0x4($s0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x1
    sh $v0, 0xC($v1)
    lhu $v0, 0x2($s0)
    lhu $v1, 0x6($s0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x1
    sh $v0, 0xE($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s1, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s1, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s1, 0x6($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x10
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x3($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s1, 0x7($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($s0)
    nop
    sh $v0, 0x8($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0xA($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($s0)
    nop
    sh $v0, 0xC($v1)
    lhu $v0, 0x2($s0)
    lhu $v1, 0x6($s0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x1
    sh $v0, 0xE($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0xC8
    sb $v1, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x6($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x10
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x3($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s1, 0x7($v0)
    lhu $v0, 0x0($s0)
    lhu $v1, 0x4($s0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x1
    sh $v0, 0x8($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0xA($v1)
    lhu $v0, 0x0($s0)
    lhu $v1, 0x4($s0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x1
    sh $v0, 0xC($v1)
    lhu $v0, 0x2($s0)
    lhu $v1, 0x6($s0)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x1
    sh $v0, 0xE($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0x70
    sb $v1, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x6($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x10
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x3($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x60
    sb $v0, 0x7($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($s0)
    nop
    sh $v0, 0x8($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0xA($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x4($s0)
    nop
    sh $v0, 0xC($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0xE($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0xA0
    sb $v1, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x6($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x10
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80028484 DrawScrollBarLow
# WHAT IT DOES: Draws the scroll bar beside a list.
# HOW: The grip's place and height are the shown rows' share of the whole list. The trough comes last,
#      so it lies under the grip.
# Entry: the bar. Exit: ten packets and one that sets the page.
.section .text.DrawScrollBarLow, "ax", @progbits
.globl DrawScrollBarLow
DrawScrollBarLow:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x1C($sp)
    lh $a0, 0xC($s0)
    lh $v0, 0x4($s0)
    nop
    mult $a0, $v0
    mflo $v0
    lh $v1, 0x2($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800284C0
     nop
    break 7
.L800284C0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800284D8
     lui $at, 0x8000
    bne $v0, $at, .L800284D8
     nop
    break 6
.L800284D8:
    mflo $a1
    lh $v0, 0x0($s0)
    nop
    mult $a0, $v0
    mflo $v0
    div $zero, $v0, $v1
    bne $v1, $zero, .L800284FC
     nop
    break 7
.L800284FC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L80028514
     lui $at, 0x8000
    bne $v0, $at, .L80028514
     nop
    break 6
.L80028514:
    mflo $v1
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x10($sp)
    lhu $v0, 0x8($s0)
    nop
    addu $v0, $v0, $a1
    sh $v0, 0x12($sp)
    lhu $v0, 0xA($s0)
    addiu $a0, $sp, 0x10
    addiu $v0, $v0, -0x1
    sh $v0, 0x14($sp)
    addiu $v1, $v1, 0x1
    jal DrawRaisedBoxLow
     sh $v1, 0x16($sp)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x10($sp)
    lhu $v0, 0x8($s0)
    nop
    sh $v0, 0x12($sp)
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0x14($sp)
    lhu $v0, 0xC($s0)
    addiu $a0, $sp, 0x10
    jal DrawRectFrameLow
     sh $v0, 0x16($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 800285AC DrawShadedBarLow
# WHAT IT DOES: Draws a see-through bar that is brightest in the middle, as gauges are filled.
# HOW: Two shaded rectangles: the upper half from the colour to grey, the lower from the colour to black.
# Entry: the place and the size, the colour. Exit: two packets.
.section .text.DrawShadedBarLow, "ax", @progbits
.globl DrawShadedBarLow
DrawShadedBarLow:
    addiu $sp, $sp, -0x38
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    sw $s4, 0x20($sp)
    lbu $s4, 0x48($sp)
    sw $s5, 0x24($sp)
    lbu $s5, 0x4C($sp)
    sw $s6, 0x28($sp)
    lbu $s6, 0x50($sp)
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    sw $s7, 0x2C($sp)
    addu $s7, $a3, $zero
    sw $ra, 0x30($sp)
    jal SetPolyG4
     sw $s3, 0x1C($sp)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $s3, $s1, $zero
    sh $s3, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $v1, $s2, $zero
    sh $v1, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $s1, $s1, $s0
    sh $s1, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $v1, 0x12($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s3, 0x18($v0)
    sll $v0, $s7, 16
    sra $s0, $v0, 16
    srl $v0, $v0, 31
    addu $s0, $s0, $v0
    sra $s0, $s0, 1
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $s0, $s2, $s0
    sh $s0, 0x1A($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0x20($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s0, 0x22($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s4, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s5, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s6, 0x6($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s4, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s5, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s6, 0xE($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0x80
    sb $v1, 0x14($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x15($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x16($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x1C($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x1D($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x1E($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x24
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     addu $s2, $s2, $s7
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetPolyG4
     nop
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s3, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s0, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s0, 0x12($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s3, 0x18($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s2, 0x1A($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0x20($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s2, 0x22($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s4, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s5, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s6, 0x6($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s4, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s5, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s6, 0xE($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x14($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x15($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x16($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x1C($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x1D($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x1E($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x24
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lw $ra, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine main 80028930 DrawReelShadingLow
# WHAT IT DOES: Darkens the upper and the lower third of the slot reels in battle.
# HOW: Two see-through rectangles, white at the outer edge and black at the inner; the page set for them
#      decides that they darken.
# Entry: the place and the size. Exit: two packets.
.section .text.DrawReelShadingLow, "ax", @progbits
.globl DrawReelShadingLow
DrawReelShadingLow:
    addiu $sp, $sp, -0x30
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    sw $s5, 0x24($sp)
    addu $s5, $a3, $zero
    sw $ra, 0x28($sp)
    sw $s4, 0x20($sp)
    jal SetPolyG4
     sw $s2, 0x18($sp)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lui $a1, 0x5555
    ori $a1, $a1, 0x5556
    addu $s4, $s3, $zero
    addu $a0, $s1, $zero
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    sll $s2, $s5, 16
    sh $s4, 0x8($v0)
    sra $v0, $s2, 16
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    mult $v0, $a1
    sh $a0, 0xA($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $s3, $s3, $s0
    sh $s3, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $a0, 0x12($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    sra $s2, $s2, 31
    sh $s4, 0x18($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    mfhi $t0
    subu $s2, $t0, $s2
    addu $v1, $s1, $s2
    sh $v1, 0x1A($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s3, 0x20($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $v1, 0x22($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $s0, $zero, 0xFF
    sb $s0, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0x6($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0xE($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x14($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x15($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x16($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x1C($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x1D($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x1E($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x24
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     addu $s1, $s1, $s5
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetPolyG4
     subu $s1, $s1, $s2
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s4, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s3, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0x12($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s4, 0x18($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $s1, $s1, $s2
    sh $s1, 0x1A($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s3, 0x20($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0x22($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x6($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0xE($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0x14($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0x15($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0x16($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0x1C($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0x1D($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0x1E($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x24
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine main 80028CA0 DrawMenuSpriteLow
# WHAT IT DOES: Draws a part of the window picture.
# HOW: One textured rectangle; the page must be set already.
# Entry: the place on the screen, the place in the page, the size, the palette, whether it is
#      see-through. Exit: one packet.
.section .text.DrawMenuSpriteLow, "ax", @progbits
.globl DrawMenuSpriteLow
DrawMenuSpriteLow:
    addiu $sp, $sp, -0x38
    sw $s6, 0x28($sp)
    lw $s6, 0x50($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x54($sp)
    sw $s4, 0x20($sp)
    addu $s4, $a1, $zero
    sw $s5, 0x24($sp)
    lhu $s5, 0x48($sp)
    ori $a1, $zero, 0x1
    sw $s7, 0x2C($sp)
    lhu $s7, 0x4C($sp)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x4
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $ra, 0x30($sp)
    sw $s3, 0x1C($sp)
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x64
    sb $v0, 0x7($v1)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     addu $s3, $a3, $zero
    sll $s0, $s0, 16
    beq $s0, $zero, .L80028D34
     nop
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
.L80028D34:
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s4, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x100
    sb $s2, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    sll $a1, $s6, 16
    sb $s3, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    sra $a1, $a1, 16
    sh $s5, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $a1, $a1, 0x1E0
    jal GetClut
     sh $s7, 0x12($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    addiu $v0, $v0, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    lw $ra, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine main 80028E00 DrawNumberLow
# WHAT IT DOES: Draws a number with blanks before it.
# HOW: From the highest digit on; a digit is made as a packet but hung in only when it is not a zero in
#      front. The last digit always shows. A number of three digits stops at 999.
# Entry: the place, the number, how many digits it has room for, the palette. Exit: the packets.
.section .text.DrawNumberLow, "ax", @progbits
.globl DrawNumberLow
DrawNumberLow:
    addiu $sp, $sp, -0x38
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x1
    sw $s5, 0x24($sp)
    ori $s5, $zero, 0x1
    sw $s2, 0x18($sp)
    ori $s2, $zero, 0x1
    sw $s6, 0x28($sp)
    addu $s6, $a0, $zero
    sw $s7, 0x2C($sp)
    addu $s7, $a1, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a3, $zero
    andi $a0, $s4, 0xFF
    sw $fp, 0x30($sp)
    lbu $fp, 0x48($sp)
    slt $v0, $s0, $a0
    sw $ra, 0x34($sp)
    sw $s3, 0x1C($sp)
    beq $v0, $zero, .L80028E7C
     sw $s1, 0x14($sp)
    sll $v0, $s0, 2
.L80028E58:
    addu $v0, $v0, $s0
    sll $s0, $v0, 1
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a0
    bne $v0, $zero, .L80028E58
     sll $v0, $s0, 2
.L80028E7C:
    andi $v1, $s4, 0xFF
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L80028E9C
     addu $s1, $a2, $zero
    sltiu $v0, $s1, 0x3E8
    bne $v0, $zero, .L80028EA0
     ori $s2, $zero, 0x1
    ori $s1, $zero, 0x3E7
.L80028E9C:
    ori $s2, $zero, 0x1
.L80028EA0:
    j .L80028FF0
     ori $v0, $zero, 0x1
.L80028EA8:
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x64
    sb $v0, 0x7($v1)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    divu $zero, $s1, $s0
    bne $s0, $zero, .L80028EE8
     nop
    break 7
.L80028EE8:
    mflo $s3
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    addiu $v0, $v0, -0x1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $v1, $s6, $v1
    sh $v1, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x100
    sh $s7, 0xA($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    sll $v0, $s3, 3
    addiu $v0, $v0, 0x88
    sb $v0, 0xC($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $a1, $fp, 0x1E0
    sb $zero, 0xD($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x7
    sh $v0, 0x10($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x8
    jal GetClut
     sh $v0, 0x12($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    addu $v0, $s5, $zero
    beq $v0, $zero, .L80028F8C
     nop
    beq $s3, $zero, .L80028FB8
     nop
.L80028F8C:
    lw $a0, %gp_rel(menu_draw_list)($gp)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     addu $s5, $zero, $zero
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    addiu $v0, $v0, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
.L80028FB8:
    lui $v0, 0xCCCC
    ori $v0, $v0, 0xCCCD
    multu $s0, $v0
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    mfhi $a0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    divu $zero, $s1, $s0
    bne $s0, $zero, .L80028FE8
     nop
    break 7
.L80028FE8:
    mfhi $s1
    srl $s0, $a0, 3
.L80028FF0:
    andi $v1, $s4, 0xFF
    slt $v0, $v0, $v1
    bne $v0, $zero, .L80028EA8
     ori $v0, $zero, 0x4
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x64
    sb $v0, 0x7($v1)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    andi $v0, $s4, 0xFF
    addiu $v0, $v0, -0x1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $v1, $s6, $v1
    sh $v1, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x100
    sh $s7, 0xA($v0)
    sll $v0, $s1, 3
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, 0x88
    sb $v0, 0xC($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $a1, $fp, 0x1E0
    sb $zero, 0xD($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x7
    sh $v0, 0x10($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x8
    jal GetClut
     sh $v0, 0x12($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    addiu $v0, $v0, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine main 80029114 DrawNumberZerosLow
# WHAT IT DOES: Draws a number with zeros before it.
# HOW: From the highest digit on, every digit one packet.
# Entry: the place, the number, how many digits are drawn, the palette. Exit: the packets.
.section .text.DrawNumberZerosLow, "ax", @progbits
.globl DrawNumberZerosLow
DrawNumberZerosLow:
    addiu $sp, $sp, -0x30
    sw $s1, 0x14($sp)
    ori $s1, $zero, 0x1
    sw $s2, 0x18($sp)
    ori $s2, $zero, 0x1
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    sw $s5, 0x24($sp)
    addu $s5, $a1, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a3, $zero
    andi $v1, $s3, 0xFF
    sw $s6, 0x28($sp)
    lbu $s6, 0x40($sp)
    slt $v0, $s1, $v1
    sw $ra, 0x2C($sp)
    beq $v0, $zero, .L80029184
     sw $s0, 0x10($sp)
    sll $v0, $s1, 2
.L80029160:
    addu $v0, $v0, $s1
    sll $s1, $v0, 1
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L80029160
     sll $v0, $s1, 2
.L80029184:
    addu $s0, $a2, $zero
    ori $v0, $zero, 0x1
    andi $v1, $s3, 0xFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800292C4
     ori $s2, $zero, 0x1
.L8002919C:
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x4
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x64
    sb $v0, 0x7($v1)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    divu $zero, $s0, $s1
    bne $s1, $zero, .L800291DC
     nop
    break 7
.L800291DC:
    mflo $a1
    mfhi $s0
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    addiu $v0, $v0, -0x1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $v1, $s4, $v1
    sh $v1, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x100
    sh $s5, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    sll $a1, $a1, 3
    addiu $a1, $a1, 0x88
    sb $a1, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $a1, $s6, 0x1E0
    sb $zero, 0xD($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x7
    sh $v0, 0x10($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x8
    jal GetClut
     sh $v0, 0x12($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     nop
    lui $v0, 0xCCCC
    ori $v0, $v0, 0xCCCD
    multu $s1, $v0
    addiu $v1, $s2, 0x1
    addu $s2, $v1, $zero
    sll $v1, $v1, 16
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    sra $v1, $v1, 16
    addiu $v0, $v0, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    andi $v0, $s3, 0xFF
    slt $v1, $v1, $v0
    mfhi $t0
    bne $v1, $zero, .L8002919C
     srl $s1, $t0, 3
.L800292C4:
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x4
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x64
    sb $v0, 0x7($v1)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    andi $v0, $s3, 0xFF
    addiu $v0, $v0, -0x1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $v1, $s4, $v1
    sh $v1, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x100
    sh $s5, 0xA($v0)
    sll $v0, $s0, 3
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, 0x88
    sb $v0, 0xC($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $a1, $s6, 0x1E0
    sb $zero, 0xD($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x7
    sh $v0, 0x10($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x8
    jal GetClut
     sh $v0, 0x12($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    addiu $v0, $v0, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
