# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800A4B2C StartFortDimming
# WHAT IT DOES: Dims the map to half its brightness, for a notice.
# HOW: Notes whether the map is above or below that now, so that the fade goes the right way.
# Entry: nothing. Exit: fade 2 runs in both draw buffers.
.section .text.StartFortDimming, "ax", @progbits
.globl StartFortDimming
StartFortDimming:
    lui $a0, %hi(fort_draw_buffer)
    lw $a0, %lo(fort_draw_buffer)($a0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v1, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80121EF0)
    addiu $at, $at, %lo(D_80121EF0)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sltiu $v0, $v0, 0x51
    bne $v0, $zero, .L800A4B80
     ori $v0, $zero, 0x3
    ori $v0, $zero, 0x1
.L800A4B80:
    lui $at, %hi(last_fort_fade)
    sh $v0, %lo(last_fort_fade)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    jr $ra
     nop

# @routine condor 800A4BB0 StepFortDimming
# WHAT IT DOES: Does one step of the fade to half brightness.
# HOW: Lowers the tiles of this draw buffer after a bright map and raises them after a dark one. The fade ends when both
#      buffers have the value.
# Entry: nothing. Exit: last_fort_fade is the last fade once it is over.
.section .text.StepFortDimming, "ax", @progbits
.globl StepFortDimming
StepFortDimming:
    lui $a0, %hi(fort_draw_buffer)
    lw $a0, %lo(fort_draw_buffer)($a0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v1, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(D_80121EEC)
    addiu $v1, $v1, %lo(D_80121EEC)
    addu $a2, $v0, $v1
    lui $v1, %hi(last_fort_fade)
    lh $v1, %lo(last_fort_fade)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A4CBC
     ori $v0, $zero, 0x3
    lbu $v0, 0x4($a2)
    nop
    sltiu $v0, $v0, 0x51
    bne $v0, $zero, .L800A4C58
     addu $a1, $zero, $zero
    addiu $a0, $a2, 0x6
.L800A4C18:
    addiu $a2, $a2, 0x10
    addiu $a1, $a1, 0x1
    lbu $v0, -0x2($a0)
    lbu $v1, 0x0($a0)
    addiu $v0, $v0, 0xF0
    sb $v0, -0x2($a0)
    lbu $v0, -0x1($a0)
    addiu $v1, $v1, 0xF0
    sb $v1, 0x0($a0)
    addiu $v0, $v0, 0xF0
    sb $v0, -0x1($a0)
    slti $v0, $a1, 0x126
    bne $v0, $zero, .L800A4C18
     addiu $a0, $a0, 0x10
    j .L800A4CB0
     nop
.L800A4C58:
    bne $a0, $zero, .L800A4C70
     nop
    lui $at, %hi(fort_fade_first_buffer)
    sh $zero, %lo(fort_fade_first_buffer)($at)
    j .L800A4C78
     nop
.L800A4C70:
    lui $at, %hi(fort_fade_second_buffer)
    sh $zero, %lo(fort_fade_second_buffer)($at)
.L800A4C78:
    lui $v0, %hi(fort_fade_first_buffer)
    lhu $v0, %lo(fort_fade_first_buffer)($v0)
    lui $v1, %hi(fort_fade_second_buffer)
    lhu $v1, %lo(fort_fade_second_buffer)($v1)
    nop
    or $v0, $v0, $v1
    bne $v0, $zero, .L800A4CB0
     nop
    lui $v0, %hi(fort_fade)
    lhu $v0, %lo(fort_fade)($v0)
    lui $at, %hi(fort_fade)
    sh $zero, %lo(fort_fade)($at)
    lui $at, %hi(last_fort_fade)
    sh $v0, %lo(last_fort_fade)($at)
.L800A4CB0:
    lui $v1, %hi(last_fort_fade)
    lh $v1, %lo(last_fort_fade)($v1)
    ori $v0, $zero, 0x3
.L800A4CBC:
    bne $v1, $v0, .L800A4D7C
     nop
    lbu $v0, 0x4($a2)
    nop
    sltiu $v0, $v0, 0x50
    beq $v0, $zero, .L800A4D18
     addu $a1, $zero, $zero
    addiu $a0, $a2, 0x6
.L800A4CDC:
    addiu $a1, $a1, 0x1
    lbu $v0, -0x2($a0)
    lbu $v1, 0x0($a0)
    addiu $v0, $v0, 0x10
    sb $v0, -0x2($a0)
    lbu $v0, -0x1($a0)
    addiu $v1, $v1, 0x10
    sb $v1, 0x0($a0)
    addiu $v0, $v0, 0x10
    sb $v0, -0x1($a0)
    slti $v0, $a1, 0x126
    bne $v0, $zero, .L800A4CDC
     addiu $a0, $a0, 0x10
    j .L800A4D7C
     nop
.L800A4D18:
    lui $v0, %hi(fort_draw_buffer)
    lw $v0, %lo(fort_draw_buffer)($v0)
    nop
    bne $v0, $zero, .L800A4D3C
     nop
    lui $at, %hi(fort_fade_first_buffer)
    sh $zero, %lo(fort_fade_first_buffer)($at)
    j .L800A4D44
     nop
.L800A4D3C:
    lui $at, %hi(fort_fade_second_buffer)
    sh $zero, %lo(fort_fade_second_buffer)($at)
.L800A4D44:
    lui $v0, %hi(fort_fade_first_buffer)
    lhu $v0, %lo(fort_fade_first_buffer)($v0)
    lui $v1, %hi(fort_fade_second_buffer)
    lhu $v1, %lo(fort_fade_second_buffer)($v1)
    nop
    or $v0, $v0, $v1
    bne $v0, $zero, .L800A4D7C
     nop
    lui $v0, %hi(fort_fade)
    lhu $v0, %lo(fort_fade)($v0)
    lui $at, %hi(fort_fade)
    sh $zero, %lo(fort_fade)($at)
    lui $at, %hi(last_fort_fade)
    sh $v0, %lo(last_fort_fade)($at)
.L800A4D7C:
    lui $v1, %hi(last_fort_fade)
    lh $v1, %lo(last_fort_fade)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800A4DF4
     nop
    lui $v0, %hi(fort_draw_buffer)
    lw $v0, %lo(fort_draw_buffer)($v0)
    nop
    bne $v0, $zero, .L800A4DB4
     nop
    lui $at, %hi(fort_fade_first_buffer)
    sh $zero, %lo(fort_fade_first_buffer)($at)
    j .L800A4DBC
     nop
.L800A4DB4:
    lui $at, %hi(fort_fade_second_buffer)
    sh $zero, %lo(fort_fade_second_buffer)($at)
.L800A4DBC:
    lui $v0, %hi(fort_fade_first_buffer)
    lhu $v0, %lo(fort_fade_first_buffer)($v0)
    lui $v1, %hi(fort_fade_second_buffer)
    lhu $v1, %lo(fort_fade_second_buffer)($v1)
    nop
    or $v0, $v0, $v1
    bne $v0, $zero, .L800A4DF4
     nop
    lui $v0, %hi(fort_fade)
    lhu $v0, %lo(fort_fade)($v0)
    lui $at, %hi(fort_fade)
    sh $zero, %lo(fort_fade)($at)
    lui $at, %hi(last_fort_fade)
    sh $v0, %lo(last_fort_fade)($at)
.L800A4DF4:
    jr $ra
     nop

# @routine condor 800A4DFC UpdateFortBrightness
# WHAT IT DOES: Gives models their new colours and does one step of the map's fade.
# HOW: The list of colour changes is worked off for this draw buffer and emptied. An entry with its top bit set gets a
#      blue tint: the strongest colour of each corner in blue and half of it in the others. Fade 1 goes to full
#      brightness, 2 to half, 3 to dark.
# Entry: nothing. Exit: fort_colour_change_count is 0.
.section .text.UpdateFortBrightness, "ax", @progbits
.globl UpdateFortBrightness
UpdateFortBrightness:
    lui $v0, %hi(fort_colour_change_count)
    lw $v0, %lo(fort_colour_change_count)($v0)
    addiu $sp, $sp, -0x30
    beq $v0, $zero, .L800A5028
     sw $ra, 0x28($sp)
    blez $v0, .L800A5020
     addu $t4, $zero, $zero
    addu $t3, $zero, $zero
.L800A4E1C:
    lui $at, %hi(fort_colour_changes)
    addiu $at, $at, %lo(fort_colour_changes)
    addu $at, $at, $t3
    lw $t1, 0x0($at)
    lui $at, %hi(D_8012C024)
    addiu $at, $at, %lo(D_8012C024)
    addu $at, $at, $t3
    lh $t2, 0x0($at)
    lui $at, %hi(D_8012C020)
    addiu $at, $at, %lo(D_8012C020)
    addu $at, $at, $t3
    lw $t0, 0x0($at)
    andi $v0, $t2, 0x8000
    bne $v0, $zero, .L800A4EFC
     andi $t2, $t2, 0x7FFF
    beq $t2, $zero, .L800A5008
     addu $a3, $zero, $zero
    addiu $a0, $t0, 0x8
.L800A4E64:
    lui $v1, %hi(fort_draw_buffer)
    lw $v1, %lo(fort_draw_buffer)($v1)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lbu $v1, 0x0($t0)
    addu $a2, $t1, $v0
    sb $v1, 0x4($a2)
    lbu $v0, -0x7($a0)
    nop
    sb $v0, 0x5($a2)
    lbu $v0, -0x6($a0)
    nop
    sb $v0, 0x6($a2)
    lbu $v0, -0x5($a0)
    nop
    sb $v0, 0xC($a2)
    lbu $v0, -0x4($a0)
    nop
    sb $v0, 0xD($a2)
    lbu $v0, -0x3($a0)
    addiu $a3, $a3, 0x1
    sb $v0, 0xE($a2)
    lbu $v0, -0x2($a0)
    addiu $t0, $t0, 0xC
    sb $v0, 0x14($a2)
    lbu $v0, -0x1($a0)
    addiu $t1, $t1, 0x50
    sb $v0, 0x15($a2)
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0x16($a2)
    slt $v0, $a3, $t2
    bne $v0, $zero, .L800A4E64
     addiu $a0, $a0, 0xC
    j .L800A5008
     nop
.L800A4EFC:
    blez $t2, .L800A5008
     addu $a3, $zero, $zero
    addiu $a1, $t0, 0x8
.L800A4F08:
    lui $v0, %hi(fort_draw_buffer)
    lw $v0, %lo(fort_draw_buffer)($v0)
    lbu $a0, 0x0($t0)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    lbu $v0, -0x7($a1)
    nop
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A4F38
     addu $a2, $t1, $v1
    lbu $a0, -0x7($a1)
.L800A4F38:
    lbu $v0, -0x6($a1)
    nop
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A4F58
     srl $v0, $a0, 1
    lbu $a0, -0x6($a1)
    nop
    srl $v0, $a0, 1
.L800A4F58:
    sb $a0, 0x6($a2)
    sb $v0, 0x5($a2)
    sb $v0, 0x4($a2)
    lbu $a0, -0x5($a1)
    lbu $v0, -0x4($a1)
    nop
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A4F80
     nop
    lbu $a0, -0x4($a1)
.L800A4F80:
    lbu $v0, -0x3($a1)
    nop
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A4FA0
     srl $v0, $a0, 1
    lbu $a0, -0x3($a1)
    nop
    srl $v0, $a0, 1
.L800A4FA0:
    sb $a0, 0xE($a2)
    sb $v0, 0xD($a2)
    sb $v0, 0xC($a2)
    lbu $a0, -0x2($a1)
    lbu $v0, -0x1($a1)
    nop
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A4FC8
     nop
    lbu $a0, -0x1($a1)
.L800A4FC8:
    lbu $v0, 0x0($a1)
    nop
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A4FE0
     addiu $t1, $t1, 0x50
    lbu $a0, 0x0($a1)
.L800A4FE0:
    nop
    srl $v0, $a0, 1
    addiu $a1, $a1, 0xC
    addiu $t0, $t0, 0xC
    addiu $a3, $a3, 0x1
    sb $v0, 0x15($a2)
    sb $v0, 0x14($a2)
    slt $v0, $a3, $t2
    bne $v0, $zero, .L800A4F08
     sb $a0, 0x16($a2)
.L800A5008:
    lui $v0, %hi(fort_colour_change_count)
    lw $v0, %lo(fort_colour_change_count)($v0)
    addiu $t4, $t4, 0x1
    slt $v0, $t4, $v0
    bne $v0, $zero, .L800A4E1C
     addiu $t3, $t3, 0xC
.L800A5020:
    lui $at, %hi(fort_colour_change_count)
    sw $zero, %lo(fort_colour_change_count)($at)
.L800A5028:
    lui $v1, %hi(fort_fade)
    lh $v1, %lo(fort_fade)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A5108
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L800A5054
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800A5068
     nop
    j .L800A5200
     nop
.L800A5054:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800A5118
     nop
    j .L800A5200
     nop
.L800A5068:
    lui $a0, %hi(fort_draw_buffer)
    lw $a0, %lo(fort_draw_buffer)($a0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v1, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(D_80121EEC)
    addiu $v1, $v1, %lo(D_80121EEC)
    addu $v1, $v0, $v1
    lbu $v0, 0x4($v1)
    nop
    slti $v0, $v0, 0x80
    beq $v0, $zero, .L800A50F8
     addu $a1, $zero, $zero
    addiu $a0, $v1, 0x6
.L800A50BC:
    addiu $a1, $a1, 0x1
    lbu $v0, -0x2($a0)
    lbu $v1, 0x0($a0)
    addiu $v0, $v0, 0x10
    sb $v0, -0x2($a0)
    lbu $v0, -0x1($a0)
    addiu $v1, $v1, 0x10
    sb $v1, 0x0($a0)
    addiu $v0, $v0, 0x10
    sb $v0, -0x1($a0)
    slti $v0, $a1, 0x126
    bne $v0, $zero, .L800A50BC
     addiu $a0, $a0, 0x10
    j .L800A5200
     nop
.L800A50F8:
    beq $a0, $zero, .L800A51B0
     nop
    j .L800A51C0
     nop
.L800A5108:
    jal StepFortDimming
     nop
    j .L800A5200
     nop
.L800A5118:
    lui $a0, %hi(fort_draw_buffer)
    lw $a0, %lo(fort_draw_buffer)($a0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v1, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(D_80121EEC)
    addiu $v1, $v1, %lo(D_80121EEC)
    addu $v1, $v0, $v1
    lbu $v0, 0x4($v1)
    nop
    sltiu $v0, $v0, 0x31
    bne $v0, $zero, .L800A51A8
     addu $a1, $zero, $zero
    addiu $a0, $v1, 0x6
.L800A516C:
    addiu $a1, $a1, 0x1
    lbu $v0, -0x2($a0)
    lbu $v1, 0x0($a0)
    addiu $v0, $v0, 0xF0
    sb $v0, -0x2($a0)
    lbu $v0, -0x1($a0)
    addiu $v1, $v1, 0xF0
    sb $v1, 0x0($a0)
    addiu $v0, $v0, 0xF0
    sb $v0, -0x1($a0)
    slti $v0, $a1, 0x126
    bne $v0, $zero, .L800A516C
     addiu $a0, $a0, 0x10
    j .L800A5200
     nop
.L800A51A8:
    bne $a0, $zero, .L800A51C0
     nop
.L800A51B0:
    lui $at, %hi(fort_fade_first_buffer)
    sh $zero, %lo(fort_fade_first_buffer)($at)
    j .L800A51C8
     nop
.L800A51C0:
    lui $at, %hi(fort_fade_second_buffer)
    sh $zero, %lo(fort_fade_second_buffer)($at)
.L800A51C8:
    lui $v0, %hi(fort_fade_first_buffer)
    lhu $v0, %lo(fort_fade_first_buffer)($v0)
    lui $v1, %hi(fort_fade_second_buffer)
    lhu $v1, %lo(fort_fade_second_buffer)($v1)
    nop
    or $v0, $v0, $v1
    bne $v0, $zero, .L800A5200
     nop
    lui $v0, %hi(fort_fade)
    lhu $v0, %lo(fort_fade)($v0)
    lui $at, %hi(fort_fade)
    sh $zero, %lo(fort_fade)($at)
    lui $at, %hi(last_fort_fade)
    sh $v0, %lo(last_fort_fade)($at)
.L800A5200:
    lw $ra, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
