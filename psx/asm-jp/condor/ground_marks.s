# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800A1A80 DrawFortLimitLine
# WHAT IT DOES: Draws the red line behind which units can be placed, while it fades.
# HOW: The line gets two steps darker each frame. In the first part of the battle it lies at a fixed height, later at
#      the limit. A packet with the draw mode goes in front of it.
# Entry: nothing. Exit: fort_limit_glow is the brightness that is left.
.section .text.DrawFortLimitLine, "ax", @progbits
.globl DrawFortLimitLine
DrawFortLimitLine:
    lui $v0, %hi(fort_limit_glow)
    lh $v0, %lo(fort_limit_glow)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    beq $v0, $zero, .L800A1B84
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x2
    lui $a0, %hi(fort_current_buffer)
    lw $a0, %lo(fort_current_buffer)($a0)
    lui $v1, %hi(fort_phase)
    lw $v1, %lo(fort_phase)($v1)
    lui $at, %hi(fort_limit_glow)
    sh $v0, %lo(fort_limit_glow)($at)
    addiu $v0, $zero, -0x60
    sh $v0, 0x69A4($a0)
    ori $v0, $zero, 0x200
    sh $v0, 0x69A8($a0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800A1AE0
     ori $v0, $zero, 0x116
    lui $v0, %hi(fort_place_limit)
    lhu $v0, %lo(fort_place_limit)($v0)
    nop
    addiu $v0, $v0, -0x18A
.L800A1AE0:
    sh $v0, 0x69AA($a0)
    sh $v0, 0x69A6($a0)
    lui $v1, %hi(fort_current_buffer)
    lw $v1, %lo(fort_current_buffer)($v1)
    lui $v0, %hi(fort_limit_glow)
    lbu $v0, %lo(fort_limit_glow)($v0)
    nop
    sb $v0, 0x69A0($v1)
    lui $v0, %hi(fort_current_buffer)
    lw $v0, %lo(fort_current_buffer)($v0)
    nop
    sb $zero, 0x69A1($v0)
    lui $v0, %hi(fort_current_buffer)
    lw $v0, %lo(fort_current_buffer)($v0)
    nop
    sb $zero, 0x69A2($v0)
    lui $a1, %hi(fort_current_buffer)
    lw $a1, %lo(fort_current_buffer)($a1)
    nop
    addiu $a0, $a1, 0x4068
    jal AddPrim
     addiu $a1, $a1, 0x699C
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x340
    jal GetTPage
     addu $a3, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $a0, %hi(fort_current_buffer)
    lw $a0, %lo(fort_current_buffer)($a0)
    andi $a3, $v0, 0xFFFF
    sw $zero, 0x10($sp)
    jal SetDrawMode
     addiu $a0, $a0, 0x65F0
    lui $a1, %hi(fort_current_buffer)
    lw $a1, %lo(fort_current_buffer)($a1)
    nop
    addiu $a0, $a1, 0x4068
    jal AddPrim
     addiu $a1, $a1, 0x65F0
.L800A1B84:
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine condor 800A1B94 DrawFortGroundMarks
# WHAT IT DOES: Draws the outlines of the pieces of ground, and fills the chosen piece and the ones beside it.
# HOW: Each outline is a closed line of three corners, drawn when it faces the camera and is near enough. The chosen
#      piece and its three neighbours have a triangle each in the draw buffer.
# Entry: the place in the list of packets, the draw buffer's number. Exit: nothing.
.section .text.DrawFortGroundMarks, "ax", @progbits
.globl DrawFortGroundMarks
DrawFortGroundMarks:
    addiu $sp, $sp, -0x70
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 11
    lui $v1, %hi(fort_ground_outlines)
    addiu $v1, $v1, %lo(fort_ground_outlines)
    sw $s1, 0x4C($sp)
    addu $s1, $v0, $v1
    lui $v0, %hi(fort_ground_count)
    lw $v0, %lo(fort_ground_count)($v0)
    sw $s6, 0x60($sp)
    addu $s6, $a0, $zero
    sw $s0, 0x48($sp)
    lui $s0, %hi(fort_ground)
    addiu $s0, $s0, %lo(fort_ground)
    sw $s2, 0x50($sp)
    addu $s2, $zero, $zero
    sw $ra, 0x6C($sp)
    sw $fp, 0x68($sp)
    sw $s7, 0x64($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    blez $v0, .L800A1C84
     sw $s3, 0x54($sp)
.L800A1BF4:
    addiu $a0, $s0, 0x8
    addiu $a1, $s0, 0x10
    addiu $a2, $s0, 0x18
    addu $a3, $a0, $zero
    addiu $v0, $s1, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s1, 0xC
    sw $v0, 0x14($sp)
    addiu $v0, $s1, 0x10
    sw $v0, 0x18($sp)
    addiu $v0, $s1, 0x14
    sw $v0, 0x1C($sp)
    addiu $v0, $sp, 0x30
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x34
    sw $v0, 0x24($sp)
    addiu $v0, $sp, 0x38
    jal RotAverageNclip4
     sw $v0, 0x28($sp)
    blez $v0, .L800A1C68
     addiu $s2, $s2, 0x1
    lw $v0, 0x34($sp)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0xFFF
    beq $v0, $zero, .L800A1C68
     addu $a0, $s6, $zero
    jal AddPrim
     addu $a1, $s1, $zero
.L800A1C68:
    addiu $s0, $s0, 0x4C
    lui $v0, %hi(fort_ground_count)
    lw $v0, %lo(fort_ground_count)($v0)
    nop
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800A1BF4
     addiu $s1, $s1, 0x1C
.L800A1C84:
    lui $v1, %hi(fort_chosen_ground)
    lw $v1, %lo(fort_chosen_ground)($v1)
    addiu $fp, $zero, -0x1
    beq $v1, $fp, .L800A1EB8
     sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $s7, %hi(fort_ground)
    addiu $s7, $s7, %lo(fort_ground)
    addu $s0, $v0, $s7
    addiu $a0, $s0, 0x8
    addiu $a1, $s0, 0x10
    addiu $a2, $s0, 0x18
    addiu $s5, $sp, 0x30
    addiu $s4, $sp, 0x34
    lui $s1, %hi(fort_current_buffer)
    lw $s1, %lo(fort_current_buffer)($s1)
    addiu $s3, $sp, 0x38
    sw $s5, 0x18($sp)
    sw $s4, 0x1C($sp)
    sw $s3, 0x20($sp)
    addiu $s2, $s1, 0x67E4
    addiu $a3, $s1, 0x67EC
    addiu $v0, $s1, 0x67F0
    sw $v0, 0x10($sp)
    addiu $v0, $s1, 0x67F4
    jal RotAverageNclip3
     sw $v0, 0x14($sp)
    addu $a0, $s6, $zero
    jal AddPrim
     addu $a1, $s2, $zero
    lui $v1, %hi(fort_chosen_ground)
    lw $v1, %lo(fort_chosen_ground)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8010C35C)
    addiu $at, $at, %lo(D_8010C35C)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    nop
    beq $v1, $fp, .L800A1D98
     addiu $s2, $s1, 0x67F8
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $s0, $v0, $s7
    addiu $a0, $s0, 0x8
    addiu $a1, $s0, 0x10
    addiu $a2, $s0, 0x18
    addiu $a3, $s1, 0x6800
    addiu $v0, $s1, 0x6804
    sw $v0, 0x10($sp)
    addiu $v0, $s1, 0x6808
    sw $v0, 0x14($sp)
    sw $s5, 0x18($sp)
    sw $s4, 0x1C($sp)
    jal RotAverageNclip3
     sw $s3, 0x20($sp)
    addu $a0, $s6, $zero
    jal AddPrim
     addu $a1, $s2, $zero
.L800A1D98:
    lui $v1, %hi(fort_chosen_ground)
    lw $v1, %lo(fort_chosen_ground)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8010C35E)
    addiu $at, $at, %lo(D_8010C35E)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    nop
    beq $v1, $fp, .L800A1E28
     addiu $s2, $s1, 0x680C
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $s0, $v0, $s7
    addiu $a0, $s0, 0x8
    addiu $a1, $s0, 0x10
    addiu $a2, $s0, 0x18
    addiu $a3, $s1, 0x6814
    addiu $v0, $s1, 0x6818
    sw $v0, 0x10($sp)
    addiu $v0, $s1, 0x681C
    sw $v0, 0x14($sp)
    sw $s5, 0x18($sp)
    sw $s4, 0x1C($sp)
    jal RotAverageNclip3
     sw $s3, 0x20($sp)
    addu $a0, $s6, $zero
    jal AddPrim
     addu $a1, $s2, $zero
.L800A1E28:
    lui $v1, %hi(fort_chosen_ground)
    lw $v1, %lo(fort_chosen_ground)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8010C360)
    addiu $at, $at, %lo(D_8010C360)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    nop
    beq $v1, $fp, .L800A1EB8
     addiu $s2, $s1, 0x6820
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $s0, $v0, $s7
    addiu $a0, $s0, 0x8
    addiu $a1, $s0, 0x10
    addiu $a2, $s0, 0x18
    addiu $a3, $s1, 0x6828
    addiu $v0, $s1, 0x682C
    sw $v0, 0x10($sp)
    addiu $v0, $s1, 0x6830
    sw $v0, 0x14($sp)
    sw $s5, 0x18($sp)
    sw $s4, 0x1C($sp)
    jal RotAverageNclip3
     sw $s3, 0x20($sp)
    addu $a0, $s6, $zero
    jal AddPrim
     addu $a1, $s2, $zero
.L800A1EB8:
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
