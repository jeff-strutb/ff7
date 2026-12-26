# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A4D90 SubPanelInit
# WHAT IT DOES: Ties the packets of the panel together and gives each its palette.
# HOW: The places and the sizes stand in the packets already. A part of the panel is a chain of packets; it is put into
#      the panel's order table later, as a whole. The palettes lie below one another, so a number is added to the
#      first one's. The word for the stage's count of enemies is written here as well.
# Entry: the two pictures are loaded. Exit: the packets from panel_warning_lamps on.
.section .text.SubPanelInit, "ax", @progbits
.globl SubPanelInit
SubPanelInit:
    addiu $sp, $sp, -0x38
    lui $a0, %hi(panel_order_table)
    addiu $a0, $a0, %lo(panel_order_table)
    sw $s0, 0x18($sp)
    lui $s0, %hi(D_800AD91A)
    addiu $s0, $s0, %lo(D_800AD91A)
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    lhu $s5, 0x0($s0)
    jal ClearOTag
     ori $a1, $zero, 0x14
    lui $a0, %hi(warning_order_table)
    addiu $a0, $a0, %lo(warning_order_table)
    jal ClearOTag
     ori $a1, $zero, 0x8
    addu $s4, $zero, $zero
    addiu $s0, $s0, -0x16
    lui $v0, %hi(panel_warning_lamps)
    addiu $v0, $v0, %lo(panel_warning_lamps)
    addiu $s2, $v0, 0xC
    addu $s1, $v0, $zero
.L800A4DF4:
    jal GetGraphType
     nop
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A4E1C
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A4E50
     nop
.L800A4E1C:
    lw $v0, 0x0($s0)
    lhu $v1, 0x6($s0)
    lhu $a0, 0x4($s0)
    andi $v0, $v0, 0x3
    sll $v0, $v0, 9
    andi $v1, $v1, 0x300
    srl $v1, $v1, 3
    ori $v1, $v1, 0x80
    or $v0, $v0, $v1
    andi $a0, $a0, 0x3FF
    srl $a0, $a0, 6
    j .L800A4E8C
     or $a3, $v0, $a0
.L800A4E50:
    lw $a0, 0x0($s0)
    lhu $a1, 0x6($s0)
    lhu $v1, 0x4($s0)
    andi $a0, $a0, 0x3
    sll $a0, $a0, 7
    srl $v0, $a1, 4
    andi $v0, $v0, 0x10
    ori $v0, $v0, 0x20
    or $a0, $a0, $v0
    andi $v1, $v1, 0x3FF
    srl $v1, $v1, 6
    or $a0, $a0, $v1
    andi $a1, $a1, 0x200
    sll $a1, $a1, 2
    or $a3, $a0, $a1
.L800A4E8C:
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addu $a0, $s1, $zero
    addu $a1, $s2, $zero
    addiu $v0, $s5, 0x3
    jal MargePrim
     sh $v0, 0x1A($s1)
    addiu $s2, $s2, 0x20
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x4
    bne $v0, $zero, .L800A4DF4
     addiu $s1, $s1, 0x20
    addiu $v0, $s5, 0x1
    lui $at, %hi(D_800AD996)
    sh $v0, %lo(D_800AD996)($at)
    lui $at, %hi(D_800AD9B6)
    sh $v0, %lo(D_800AD9B6)($at)
    jal GetGraphType
     nop
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A4F04
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A4F44
     nop
.L800A4F04:
    lui $v0, %hi(sub_panel_picture)
    lw $v0, %lo(sub_panel_picture)($v0)
    lui $v1, %hi(D_800AD90A)
    lhu $v1, %lo(D_800AD90A)($v1)
    lui $a0, %hi(D_800AD908)
    lhu $a0, %lo(D_800AD908)($a0)
    andi $v0, $v0, 0x3
    sll $v0, $v0, 9
    andi $v1, $v1, 0x300
    srl $v1, $v1, 3
    ori $v1, $v1, 0x80
    or $v0, $v0, $v1
    andi $a0, $a0, 0x3FF
    srl $a0, $a0, 6
    j .L800A4F8C
     or $a3, $v0, $a0
.L800A4F44:
    lui $a0, %hi(sub_panel_picture)
    lw $a0, %lo(sub_panel_picture)($a0)
    lui $a1, %hi(D_800AD90A)
    lhu $a1, %lo(D_800AD90A)($a1)
    lui $v1, %hi(D_800AD908)
    lhu $v1, %lo(D_800AD908)($v1)
    andi $a0, $a0, 0x3
    sll $a0, $a0, 7
    srl $v0, $a1, 4
    andi $v0, $v0, 0x10
    ori $v0, $v0, 0x20
    or $a0, $a0, $v0
    andi $v1, $v1, 0x3FF
    srl $v1, $v1, 6
    or $a0, $a0, $v1
    andi $a1, $a1, 0x200
    sll $a1, $a1, 2
    or $a3, $a0, $a1
.L800A4F8C:
    lui $s0, %hi(panel_depth_scale)
    addiu $s0, $s0, %lo(panel_depth_scale)
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addu $a0, $s0, $zero
    lui $at, %hi(D_800ADA16)
    sh $s5, %lo(D_800ADA16)($at)
    jal MargePrim
     addiu $a1, $a0, 0xC
    jal GetGraphType
     nop
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A4FE4
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A5020
     nop
.L800A4FE4:
    lui $v0, %hi(sub_panel_picture)
    lw $v0, %lo(sub_panel_picture)($v0)
    lui $a0, %hi(D_800AD90A)
    lhu $a0, %lo(D_800AD90A)($a0)
    lui $v1, %hi(D_800AD908)
    lhu $v1, %lo(D_800AD908)($v1)
    andi $v0, $v0, 0x3
    sll $v0, $v0, 9
    andi $a0, $a0, 0x300
    srl $a0, $a0, 3
    or $v0, $v0, $a0
    andi $v1, $v1, 0x3FF
    srl $v1, $v1, 6
    j .L800A5064
     or $a3, $v0, $v1
.L800A5020:
    lui $a0, %hi(sub_panel_picture)
    lw $a0, %lo(sub_panel_picture)($a0)
    lui $a1, %hi(D_800AD90A)
    lhu $a1, %lo(D_800AD90A)($a1)
    lui $v0, %hi(D_800AD908)
    lhu $v0, %lo(D_800AD908)($v0)
    andi $a0, $a0, 0x3
    sll $a0, $a0, 7
    srl $v1, $a1, 4
    andi $v1, $v1, 0x10
    or $a0, $a0, $v1
    andi $v0, $v0, 0x3FF
    srl $v0, $v0, 6
    or $a0, $a0, $v0
    andi $a1, $a1, 0x200
    sll $a1, $a1, 2
    or $a3, $a0, $a1
.L800A5064:
    lui $s0, %hi(D_800ADA1C)
    addiu $s0, $s0, %lo(D_800ADA1C)
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal SetDrawMode
     sw $zero, 0x10($sp)
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    addu $s4, $zero, $zero
    addiu $a2, $s0, -0x20
    addiu $v0, $s0, 0xC
    addu $a3, $v0, $zero
    addiu $t2, $s0, 0x20
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $t1, 0xFF00
    lui $v1, 0xFF00
    lw $v0, 0x0($s0)
    and $a0, $a3, $a0
    and $v0, $v0, $v1
    or $v0, $v0, $a0
    sw $v0, 0x0($s0)
    sll $v1, $s4, 2
.L800A50C4:
    addu $v1, $v1, $s4
    sll $v1, $v1, 2
    addu $v0, $v1, $a2
    addiu $a0, $s4, 0x1
    sh $s5, 0x3A($v0)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    addu $a1, $v1, $a3
    addu $s4, $a0, $zero
    addu $v1, $v1, $t2
    sh $s5, 0x3A($v0)
    lw $v0, 0x0($a1)
    and $v1, $v1, $t0
    and $v0, $v0, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a1)
    slti $v0, $s4, 0x6
    bne $v0, $zero, .L800A50C4
     sll $v1, $s4, 2
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lui $a0, %hi(panel_depth_scale)
    addiu $a0, $a0, %lo(panel_depth_scale)
    lw $v1, 0x0($a0)
    lui $v0, 0xFF00
    and $v1, $v1, $v0
    addiu $v0, $a0, 0x20
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    jal GetGraphType
     sw $v1, 0x0($a0)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A5168
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A51A8
     nop
.L800A5168:
    lui $v0, %hi(sub_panel_picture)
    lw $v0, %lo(sub_panel_picture)($v0)
    lui $v1, %hi(D_800AD90A)
    lhu $v1, %lo(D_800AD90A)($v1)
    lui $a0, %hi(D_800AD908)
    lhu $a0, %lo(D_800AD908)($a0)
    andi $v0, $v0, 0x3
    sll $v0, $v0, 9
    andi $v1, $v1, 0x300
    srl $v1, $v1, 3
    ori $v1, $v1, 0x80
    or $v0, $v0, $v1
    andi $a0, $a0, 0x3FF
    srl $a0, $a0, 6
    j .L800A51F0
     or $a3, $v0, $a0
.L800A51A8:
    lui $a0, %hi(sub_panel_picture)
    lw $a0, %lo(sub_panel_picture)($a0)
    lui $a1, %hi(D_800AD90A)
    lhu $a1, %lo(D_800AD90A)($a1)
    lui $v1, %hi(D_800AD908)
    lhu $v1, %lo(D_800AD908)($v1)
    andi $a0, $a0, 0x3
    sll $a0, $a0, 7
    srl $v0, $a1, 4
    andi $v0, $v0, 0x10
    ori $v0, $v0, 0x20
    or $a0, $a0, $v0
    andi $v1, $v1, 0x3FF
    srl $v1, $v1, 6
    or $a0, $a0, $v1
    andi $a1, $a1, 0x200
    sll $a1, $a1, 2
    or $a3, $a0, $a1
.L800A51F0:
    lui $s0, %hi(panel_speed_scale)
    addiu $s0, $s0, %lo(panel_speed_scale)
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addu $a0, $s0, $zero
    lui $at, %hi(D_800ADACE)
    sh $s5, %lo(D_800ADACE)($at)
    jal MargePrim
     addiu $a1, $a0, 0xC
    jal GetGraphType
     nop
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A5248
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A5284
     nop
.L800A5248:
    lui $v0, %hi(sub_panel_picture)
    lw $v0, %lo(sub_panel_picture)($v0)
    lui $a0, %hi(D_800AD90A)
    lhu $a0, %lo(D_800AD90A)($a0)
    lui $v1, %hi(D_800AD908)
    lhu $v1, %lo(D_800AD908)($v1)
    andi $v0, $v0, 0x3
    sll $v0, $v0, 9
    andi $a0, $a0, 0x300
    srl $a0, $a0, 3
    or $v0, $v0, $a0
    andi $v1, $v1, 0x3FF
    srl $v1, $v1, 6
    j .L800A52C8
     or $a3, $v0, $v1
.L800A5284:
    lui $a0, %hi(sub_panel_picture)
    lw $a0, %lo(sub_panel_picture)($a0)
    lui $a1, %hi(D_800AD90A)
    lhu $a1, %lo(D_800AD90A)($a1)
    lui $v0, %hi(D_800AD908)
    lhu $v0, %lo(D_800AD908)($v0)
    andi $a0, $a0, 0x3
    sll $a0, $a0, 7
    srl $v1, $a1, 4
    andi $v1, $v1, 0x10
    or $a0, $a0, $v1
    andi $v0, $v0, 0x3FF
    srl $v0, $v0, 6
    or $a0, $a0, $v0
    andi $a1, $a1, 0x200
    sll $a1, $a1, 2
    or $a3, $a0, $a1
.L800A52C8:
    lui $s0, %hi(D_800ADAD4)
    addiu $s0, $s0, %lo(D_800ADAD4)
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal SetDrawMode
     sw $zero, 0x10($sp)
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    addu $s4, $zero, $zero
    addiu $a2, $s0, -0x20
    addiu $v0, $s0, 0xC
    addu $a3, $v0, $zero
    addiu $t2, $s0, 0x20
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $t1, 0xFF00
    lui $v1, 0xFF00
    lw $v0, 0x0($s0)
    and $a0, $a3, $a0
    and $v0, $v0, $v1
    or $v0, $v0, $a0
    sw $v0, 0x0($s0)
    sll $v1, $s4, 2
.L800A5328:
    addu $v1, $v1, $s4
    sll $v1, $v1, 2
    addu $v0, $v1, $a2
    addiu $a0, $s4, 0x1
    sh $s5, 0x3A($v0)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    addu $a1, $v1, $a3
    addu $s4, $a0, $zero
    addu $v1, $v1, $t2
    sh $s5, 0x3A($v0)
    lw $v0, 0x0($a1)
    and $v1, $v1, $t0
    and $v0, $v0, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a1)
    slti $v0, $s4, 0x6
    bne $v0, $zero, .L800A5328
     sll $v1, $s4, 2
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    addu $s4, $zero, $zero
    lui $s0, 0xFF
    ori $s0, $s0, 0xFFFF
    lui $s1, 0xFF00
    lui $a0, %hi(panel_depth_needle)
    addiu $a0, $a0, %lo(panel_depth_needle)
    addiu $v0, $a0, 0x14
    addu $t5, $v0, $zero
    addiu $t7, $a0, 0x28
    lui $t4, %hi(panel_speed_scale)
    addiu $t4, $t4, %lo(panel_speed_scale)
    lui $v1, %hi(panel_pitch_gauge)
    addiu $v1, $v1, %lo(panel_pitch_gauge)
    addu $t6, $a0, $zero
    lw $t1, 0x0($a0)
    lui $a0, 0xFF00
    addiu $v0, $t4, 0x20
    lw $t2, 0x0($t4)
    lw $a2, 0x0($v1)
    lw $a3, 0x14($v1)
    lw $t0, 0x28($v1)
    lw $t3, 0x3C($v1)
    and $v0, $v0, $a1
    lui $at, %hi(D_800ADB7A)
    sh $s5, %lo(D_800ADB7A)($at)
    lui $at, %hi(D_800ADB8E)
    sh $s5, %lo(D_800ADB8E)($at)
    lui $at, %hi(D_800ADBA2)
    sh $s5, %lo(D_800ADBA2)($at)
    lui $at, %hi(D_800ADBB6)
    sh $s5, %lo(D_800ADBB6)($at)
    lui $at, %hi(D_800ADBCA)
    sh $s5, %lo(D_800ADBCA)($at)
    and $t2, $t2, $a0
    or $t2, $t2, $v0
    and $a2, $a2, $a0
    addiu $v0, $v1, 0x14
    and $v0, $v0, $a1
    or $a2, $a2, $v0
    and $a3, $a3, $a0
    addiu $v0, $v1, 0x28
    and $v0, $v0, $a1
    or $a3, $a3, $v0
    and $t0, $t0, $a0
    addiu $v0, $v1, 0x3C
    and $v0, $v0, $a1
    or $t0, $t0, $v0
    or $t3, $t3, $a1
    and $t1, $t1, $a0
    and $a1, $t5, $a1
    or $t1, $t1, $a1
    sw $t2, 0x0($t4)
    sw $a2, 0x0($v1)
    sw $a3, 0x14($v1)
    sw $t0, 0x28($v1)
    sw $t3, 0x3C($v1)
    sw $t1, 0x0($t6)
.L800A5468:
    and $v0, $t7, $s0
    addiu $t7, $t7, 0x14
    sh $s5, 0x22($t6)
    addiu $t6, $t6, 0x14
    lw $v1, 0x0($t5)
    addiu $s4, $s4, 0x1
    and $v1, $v1, $s1
    or $v1, $v1, $v0
    sw $v1, 0x0($t5)
    slti $v0, $s4, 0x3
    bne $v0, $zero, .L800A5468
     addiu $t5, $t5, 0x14
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
    addu $s4, $zero, $zero
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $t3, 0xFF00
    lui $v1, %hi(panel_speed_needle)
    addiu $v1, $v1, %lo(panel_speed_needle)
    addiu $v0, $v1, 0x14
    addu $a3, $v0, $zero
    addiu $t1, $v1, 0x28
    addu $t0, $v1, $zero
    lui $a1, %hi(D_800ADC0C)
    lw $a1, %lo(D_800ADC0C)($a1)
    lw $a0, 0x0($v1)
    lui $v0, 0xFF00
    lui $at, %hi(D_800ADC1A)
    sh $s5, %lo(D_800ADC1A)($at)
    lui $at, %hi(D_800ADC2E)
    sh $s5, %lo(D_800ADC2E)($at)
    or $a1, $a1, $a2
    and $a0, $a0, $v0
    and $a2, $a3, $a2
    or $a0, $a0, $a2
    lui $at, %hi(D_800ADC0C)
    sw $a1, %lo(D_800ADC0C)($at)
    sw $a0, 0x0($t0)
.L800A5504:
    and $v0, $t1, $t2
    addiu $t1, $t1, 0x14
    sh $s5, 0x22($t0)
    addiu $t0, $t0, 0x14
    lw $v1, 0x0($a3)
    addiu $s4, $s4, 0x1
    and $v1, $v1, $t3
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    slti $v0, $s4, 0x3
    bne $v0, $zero, .L800A5504
     addiu $a3, $a3, 0x14
    lui $t0, 0xFF
    lui $a2, %hi(panel_compass)
    addiu $a2, $a2, %lo(panel_compass)
    ori $t0, $t0, 0xFFFF
    lui $a1, 0xFF00
    addiu $v0, $a2, 0x28
    lui $t1, %hi(D_800ADC70)
    lw $t1, %lo(D_800ADC70)($t1)
    lw $v1, 0x0($a2)
    lui $a0, %hi(D_800ADC98)
    lw $a0, %lo(D_800ADC98)($a0)
    lw $a3, 0x28($a2)
    and $v0, $v0, $t0
    lui $at, %hi(D_800ADC7E)
    sh $s5, %lo(D_800ADC7E)($at)
    lui $at, %hi(D_800ADC92)
    sh $s5, %lo(D_800ADC92)($at)
    lui $at, %hi(D_800ADCA6)
    sh $s5, %lo(D_800ADCA6)($at)
    lui $at, %hi(D_800ADCBA)
    sh $s5, %lo(D_800ADCBA)($at)
    or $t1, $t1, $t0
    and $v1, $v1, $a1
    or $v1, $v1, $v0
    and $a0, $a0, $a1
    or $a0, $a0, $v0
    or $a3, $a3, $t0
    lui $at, %hi(D_800ADC70)
    sw $t1, %lo(D_800ADC70)($at)
    sw $v1, 0x0($a2)
    lui $at, %hi(D_800ADC98)
    sw $a0, %lo(D_800ADC98)($at)
    jal GetGraphType
     sw $a3, 0x28($a2)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A55DC
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A561C
     nop
.L800A55DC:
    lui $v0, %hi(sub_panel_picture)
    lw $v0, %lo(sub_panel_picture)($v0)
    lui $v1, %hi(D_800AD90A)
    lhu $v1, %lo(D_800AD90A)($v1)
    lui $a0, %hi(D_800AD908)
    lhu $a0, %lo(D_800AD908)($a0)
    andi $v0, $v0, 0x3
    sll $v0, $v0, 9
    andi $v1, $v1, 0x300
    srl $v1, $v1, 3
    ori $v1, $v1, 0x80
    or $v0, $v0, $v1
    andi $a0, $a0, 0x3FF
    srl $a0, $a0, 6
    j .L800A5664
     or $a3, $v0, $a0
.L800A561C:
    lui $a0, %hi(sub_panel_picture)
    lw $a0, %lo(sub_panel_picture)($a0)
    lui $a1, %hi(D_800AD90A)
    lhu $a1, %lo(D_800AD90A)($a1)
    lui $v1, %hi(D_800AD908)
    lhu $v1, %lo(D_800AD908)($v1)
    andi $a0, $a0, 0x3
    sll $a0, $a0, 7
    srl $v0, $a1, 4
    andi $v0, $v0, 0x10
    ori $v0, $v0, 0x20
    or $a0, $a0, $v0
    andi $v1, $v1, 0x3FF
    srl $v1, $v1, 6
    or $a0, $a0, $v1
    andi $a1, $a1, 0x200
    sll $a1, $a1, 2
    or $a3, $a0, $a1
.L800A5664:
    sw $zero, 0x10($sp)
    lui $a0, %hi(panel_hull_bar)
    addiu $a0, $a0, %lo(panel_hull_bar)
    addu $a1, $zero, $zero
    jal SetDrawMode
     addu $a2, $zero, $zero
    jal GetGraphType
     nop
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A56A4
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A56E0
     nop
.L800A56A4:
    lui $v0, %hi(sub_panel_picture)
    lw $v0, %lo(sub_panel_picture)($v0)
    lui $a0, %hi(D_800AD90A)
    lhu $a0, %lo(D_800AD90A)($a0)
    lui $v1, %hi(D_800AD908)
    lhu $v1, %lo(D_800AD908)($v1)
    andi $v0, $v0, 0x3
    sll $v0, $v0, 9
    andi $a0, $a0, 0x300
    srl $a0, $a0, 3
    or $v0, $v0, $a0
    andi $v1, $v1, 0x3FF
    srl $v1, $v1, 6
    j .L800A5724
     or $a3, $v0, $v1
.L800A56E0:
    lui $a0, %hi(sub_panel_picture)
    lw $a0, %lo(sub_panel_picture)($a0)
    lui $a1, %hi(D_800AD90A)
    lhu $a1, %lo(D_800AD90A)($a1)
    lui $v0, %hi(D_800AD908)
    lhu $v0, %lo(D_800AD908)($v0)
    andi $a0, $a0, 0x3
    sll $a0, $a0, 7
    srl $v1, $a1, 4
    andi $v1, $v1, 0x10
    or $a0, $a0, $v1
    andi $v0, $v0, 0x3FF
    srl $v0, $v0, 6
    or $a0, $a0, $v0
    andi $a1, $a1, 0x200
    sll $a1, $a1, 2
    or $a3, $a0, $a1
.L800A5724:
    lui $s0, %hi(D_800ADCF0)
    addiu $s0, $s0, %lo(D_800ADCF0)
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addiu $a0, $s0, -0x30
    lui $at, %hi(D_800ADD0A)
    sh $s5, %lo(D_800ADD0A)($at)
    jal MargePrim
     addiu $a1, $s0, -0x24
    addu $a0, $s0, $zero
    jal MargePrim
     addiu $a1, $s0, 0xC
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lui $v0, 0xFF00
    lw $v1, -0x30($s0)
    lw $a0, 0x0($s0)
    and $v1, $v1, $v0
    and $v0, $s0, $a1
    or $v1, $v1, $v0
    or $a0, $a0, $a1
    sw $v1, -0x30($s0)
    jal GetGraphType
     sw $a0, 0x0($s0)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A57B0
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A57EC
     nop
.L800A57B0:
    lui $v0, %hi(sub_panel_picture)
    lw $v0, %lo(sub_panel_picture)($v0)
    lui $a0, %hi(D_800AD90A)
    lhu $a0, %lo(D_800AD90A)($a0)
    lui $v1, %hi(D_800AD908)
    lhu $v1, %lo(D_800AD908)($v1)
    andi $v0, $v0, 0x3
    sll $v0, $v0, 9
    andi $a0, $a0, 0x300
    srl $a0, $a0, 3
    or $v0, $v0, $a0
    andi $v1, $v1, 0x3FF
    srl $v1, $v1, 6
    j .L800A5830
     or $v0, $v0, $v1
.L800A57EC:
    lui $a0, %hi(sub_panel_picture)
    lw $a0, %lo(sub_panel_picture)($a0)
    lui $a1, %hi(D_800AD90A)
    lhu $a1, %lo(D_800AD90A)($a1)
    lui $v0, %hi(D_800AD908)
    lhu $v0, %lo(D_800AD908)($v0)
    andi $a0, $a0, 0x3
    sll $a0, $a0, 7
    srl $v1, $a1, 4
    andi $v1, $v1, 0x10
    or $a0, $a0, $v1
    andi $v0, $v0, 0x3FF
    srl $v0, $v0, 6
    or $a0, $a0, $v0
    andi $a1, $a1, 0x200
    sll $a1, $a1, 2
    or $v0, $a0, $a1
.L800A5830:
    lui $s0, %hi(panel_right_window)
    addiu $s0, $s0, %lo(panel_right_window)
    addu $a0, $s0, $zero
    lui $at, %hi(D_800ADD5E)
    sh $v0, %lo(D_800ADD5E)($at)
    addiu $v0, $s5, 0x2
    lui $at, %hi(D_800ADD2A)
    sh $v0, %lo(D_800ADD2A)($at)
    addiu $v0, $s5, 0x1
    lui $at, %hi(D_800ADD3E)
    sh $s5, %lo(D_800ADD3E)($at)
    lui $at, %hi(D_800ADD52)
    sh $v0, %lo(D_800ADD52)($at)
    jal MargePrim
     addiu $a1, $s0, 0x14
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lui $v0, 0xFF00
    lw $v1, 0x0($s0)
    lw $a0, 0x28($s0)
    and $v1, $v1, $v0
    addiu $v0, $s0, 0x28
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    or $a0, $a0, $a1
    sw $v1, 0x0($s0)
    jal GetGraphType
     sw $a0, 0x28($s0)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A58C0
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A58FC
     nop
.L800A58C0:
    lui $v0, %hi(sub_panel_picture)
    lw $v0, %lo(sub_panel_picture)($v0)
    lui $a0, %hi(D_800AD90A)
    lhu $a0, %lo(D_800AD90A)($a0)
    lui $v1, %hi(D_800AD908)
    lhu $v1, %lo(D_800AD908)($v1)
    andi $v0, $v0, 0x3
    sll $v0, $v0, 9
    andi $a0, $a0, 0x300
    srl $a0, $a0, 3
    or $v0, $v0, $a0
    andi $v1, $v1, 0x3FF
    srl $v1, $v1, 6
    j .L800A5940
     or $v0, $v0, $v1
.L800A58FC:
    lui $a0, %hi(sub_panel_picture)
    lw $a0, %lo(sub_panel_picture)($a0)
    lui $a1, %hi(D_800AD90A)
    lhu $a1, %lo(D_800AD90A)($a1)
    lui $v0, %hi(D_800AD908)
    lhu $v0, %lo(D_800AD908)($v0)
    andi $a0, $a0, 0x3
    sll $a0, $a0, 7
    srl $v1, $a1, 4
    andi $v1, $v1, 0x10
    or $a0, $a0, $v1
    andi $v0, $v0, 0x3FF
    srl $v0, $v0, 6
    or $a0, $a0, $v0
    andi $a1, $a1, 0x200
    sll $a1, $a1, 2
    or $v0, $a0, $a1
.L800A5940:
    lui $s0, %hi(panel_left_window)
    addiu $s0, $s0, %lo(panel_left_window)
    addu $a0, $s0, $zero
    lui $at, %hi(D_800ADDCE)
    sh $v0, %lo(D_800ADDCE)($at)
    addiu $v0, $s5, 0x2
    lui $at, %hi(D_800ADD9A)
    sh $v0, %lo(D_800ADD9A)($at)
    addiu $v0, $s5, 0x1
    lui $at, %hi(D_800ADDAE)
    sh $s5, %lo(D_800ADDAE)($at)
    lui $at, %hi(D_800ADDC2)
    sh $v0, %lo(D_800ADDC2)($at)
    lui $at, %hi(D_800ADDF6)
    sh $s5, %lo(D_800ADDF6)($at)
    jal MargePrim
     addiu $a1, $s0, 0x14
    lui $s3, 0xFF
    ori $s3, $s3, 0xFFFF
    lui $s2, %hi(panel_picture_one)
    addiu $s2, $s2, %lo(panel_picture_one)
    addu $a0, $s2, $zero
    addiu $a1, $s2, 0x14
    ori $s4, $zero, 0x3
    lui $a3, 0xFF00
    addiu $v0, $s0, 0x28
    lw $v1, 0x0($s0)
    lw $a2, 0x28($s0)
    lw $t0, 0x5C($s0)
    and $v0, $v0, $s3
    lui $at, %hi(D_800ADE0A)
    sh $s5, %lo(D_800ADE0A)($at)
    lui $at, %hi(D_800ADE1E)
    sh $s5, %lo(D_800ADE1E)($at)
    and $v1, $v1, $a3
    or $v1, $v1, $v0
    and $a2, $a2, $a3
    addiu $v0, $s0, 0x5C
    and $v0, $v0, $s3
    or $a2, $a2, $v0
    or $t0, $t0, $s3
    sw $v1, 0x0($s0)
    sw $a2, 0x28($s0)
    jal MargePrim
     sw $t0, 0x5C($s0)
    lui $s1, %hi(panel_picture_two)
    addiu $s1, $s1, %lo(panel_picture_two)
    addu $a0, $s1, $zero
    lw $v0, 0x0($s2)
    addiu $a1, $s1, 0x14
    lui $at, %hi(D_800ADE32)
    sh $s5, %lo(D_800ADE32)($at)
    lui $at, %hi(D_800ADE46)
    sh $s5, %lo(D_800ADE46)($at)
    or $v0, $v0, $s3
    jal MargePrim
     sw $v0, 0x0($s2)
    lui $s0, %hi(panel_picture_three)
    addiu $s0, $s0, %lo(panel_picture_three)
    addu $a0, $s0, $zero
    lw $v0, 0x0($s1)
    addiu $a1, $s0, 0x14
    lui $at, %hi(D_800ADE5A)
    sh $s5, %lo(D_800ADE5A)($at)
    lui $at, %hi(D_800ADE6E)
    sh $s5, %lo(D_800ADE6E)($at)
    or $v0, $v0, $s3
    jal MargePrim
     sw $v0, 0x0($s1)
    lw $v0, 0x0($s0)
    lui $v1, %hi(D_800ADEB0)
    addiu $v1, $v1, %lo(D_800ADEB0)
    or $v0, $v0, $s3
    sw $v0, 0x0($s0)
.L800A5A68:
    sh $s5, 0xE($v1)
    addiu $s4, $s4, -0x1
    bgez $s4, .L800A5A68
     addiu $v1, $v1, -0x14
    ori $s4, $zero, 0x4
    addiu $a0, $s5, 0x3
    lui $v1, %hi(D_800ADEC4)
    addiu $v1, $v1, %lo(D_800ADEC4)
.L800A5A88:
    sh $a0, 0xE($v1)
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x8
    bne $v0, $zero, .L800A5A88
     addiu $v1, $v1, 0x14
    addu $s4, $zero, $zero
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
    lui $a3, 0xFF00
    lui $v0, %hi(panel_tubes)
    addiu $v0, $v0, %lo(panel_tubes)
    addu $a0, $v0, $zero
    addiu $a1, $a0, 0x14
.L800A5ABC:
    and $v0, $a1, $a2
    addiu $a1, $a1, 0x14
    lw $v1, 0x0($a0)
    addiu $s4, $s4, 0x1
    and $v1, $v1, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    slti $v0, $s4, 0x7
    bne $v0, $zero, .L800A5ABC
     addiu $a0, $a0, 0x14
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    addu $s4, $zero, $zero
    addiu $t3, $s5, 0x7
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $t4, 0xFF00
    lui $v0, %hi(panel_time_left)
    addiu $v0, $v0, %lo(panel_time_left)
    addu $t0, $v0, $zero
    addiu $t1, $t0, 0x14
    lui $a2, %hi(D_800ADF00)
    addiu $a2, $a2, %lo(D_800ADF00)
    lui $a1, %hi(panel_pause_picture)
    addiu $a1, $a1, %lo(panel_pause_picture)
    lw $a0, 0x0($a2)
    lw $v1, 0x0($a1)
    addiu $v0, $s5, 0x4
    lui $at, %hi(D_800ADF22)
    sh $v0, %lo(D_800ADF22)($at)
    ori $v0, $zero, 0x60
    lui $at, %hi(D_800ADF20)
    sb $zero, %lo(D_800ADF20)($at)
    lui $at, %hi(D_800ADF21)
    sb $v0, %lo(D_800ADF21)($at)
    or $a0, $a0, $a3
    or $v1, $v1, $a3
    sw $a0, 0x0($a2)
    sw $v1, 0x0($a1)
.L800A5B58:
    and $v1, $t1, $t2
    addiu $t1, $t1, 0x14
    lw $v0, 0x0($t0)
    addiu $s4, $s4, 0x1
    sh $t3, 0xE($t0)
    and $v0, $v0, $t4
    or $v0, $v0, $v1
    sw $v0, 0x0($t0)
    slti $v0, $s4, 0x5
    bne $v0, $zero, .L800A5B58
     addiu $t0, $t0, 0x14
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $v0, %hi(D_800AE2E8)
    lw $v0, %lo(D_800AE2E8)($v0)
    addiu $v1, $s5, 0x7
    lui $at, %hi(D_800AE2F6)
    sh $v1, %lo(D_800AE2F6)($at)
    or $v0, $v0, $a0
    lui $at, %hi(D_800AE2E8)
    sw $v0, %lo(D_800AE2E8)($at)
    jal GetGraphType
     nop
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A5BD4
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A5C14
     nop
.L800A5BD4:
    lui $v0, %hi(sub_message_picture)
    lw $v0, %lo(sub_message_picture)($v0)
    lui $v1, %hi(D_800AD922)
    lhu $v1, %lo(D_800AD922)($v1)
    lui $a0, %hi(D_800AD920)
    lhu $a0, %lo(D_800AD920)($a0)
    andi $v0, $v0, 0x3
    sll $v0, $v0, 9
    andi $v1, $v1, 0x300
    srl $v1, $v1, 3
    ori $v1, $v1, 0x80
    or $v0, $v0, $v1
    andi $a0, $a0, 0x3FF
    srl $a0, $a0, 6
    j .L800A5C5C
     or $a3, $v0, $a0
.L800A5C14:
    lui $a0, %hi(sub_message_picture)
    lw $a0, %lo(sub_message_picture)($a0)
    lui $a1, %hi(D_800AD922)
    lhu $a1, %lo(D_800AD922)($a1)
    lui $v1, %hi(D_800AD920)
    lhu $v1, %lo(D_800AD920)($v1)
    andi $a0, $a0, 0x3
    sll $a0, $a0, 7
    srl $v0, $a1, 4
    andi $v0, $v0, 0x10
    ori $v0, $v0, 0x20
    or $a0, $a0, $v0
    andi $v1, $v1, 0x3FF
    srl $v1, $v1, 6
    or $a0, $a0, $v1
    andi $a1, $a1, 0x200
    sll $a1, $a1, 2
    or $a3, $a0, $a1
.L800A5C5C:
    lui $s0, %hi(panel_message_mode)
    addiu $s0, $s0, %lo(panel_message_mode)
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal SetDrawMode
     sw $zero, 0x10($sp)
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lui $a3, %hi(D_801BCF40)
    addiu $a3, $a3, %lo(D_801BCF40)
    lui $a2, 0xFF00
    lw $a0, 0x0($s0)
    lw $v1, 0x0($a3)
    and $a0, $a0, $a2
    and $v0, $v1, $a1
    or $a0, $a0, $v0
    and $v1, $v1, $a2
    and $a1, $s0, $a1
    or $v1, $v1, $a1
    sw $a0, 0x0($s0)
    jal GetGraphType
     sw $v1, 0x0($a3)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A5CD8
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A5D18
     nop
.L800A5CD8:
    lui $v0, %hi(sub_message_picture)
    lw $v0, %lo(sub_message_picture)($v0)
    lui $v1, %hi(D_800AD922)
    lhu $v1, %lo(D_800AD922)($v1)
    lui $a0, %hi(D_800AD920)
    lhu $a0, %lo(D_800AD920)($a0)
    andi $v0, $v0, 0x3
    sll $v0, $v0, 9
    andi $v1, $v1, 0x300
    srl $v1, $v1, 3
    ori $v1, $v1, 0x80
    or $v0, $v0, $v1
    andi $a0, $a0, 0x3FF
    srl $a0, $a0, 6
    j .L800A5D60
     or $a3, $v0, $a0
.L800A5D18:
    lui $a0, %hi(sub_message_picture)
    lw $a0, %lo(sub_message_picture)($a0)
    lui $a1, %hi(D_800AD922)
    lhu $a1, %lo(D_800AD922)($a1)
    lui $v1, %hi(D_800AD920)
    lhu $v1, %lo(D_800AD920)($v1)
    andi $a0, $a0, 0x3
    sll $a0, $a0, 7
    srl $v0, $a1, 4
    andi $v0, $v0, 0x10
    ori $v0, $v0, 0x20
    or $a0, $a0, $v0
    andi $v1, $v1, 0x3FF
    srl $v1, $v1, 6
    or $a0, $a0, $v1
    andi $a1, $a1, 0x200
    sll $a1, $a1, 2
    or $a3, $a0, $a1
.L800A5D60:
    lui $s0, %hi(sub_fade_tile)
    addiu $s0, $s0, %lo(sub_fade_tile)
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addu $a0, $s0, $zero
    jal MargePrim
     addiu $a1, $s0, 0xC
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    addu $s4, $zero, $zero
    addiu $a3, $s5, 0x5
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
    lui $t0, 0xFF00
    lui $v0, %hi(message_mission_complete)
    addiu $v0, $v0, %lo(message_mission_complete)
    addu $a0, $v0, $zero
    lw $v0, 0x0($s0)
    addiu $a1, $a0, 0x14
    or $v0, $v0, $v1
    sw $v0, 0x0($s0)
.L800A5DC0:
    and $v1, $a1, $a2
    addiu $a1, $a1, 0x14
    lw $v0, 0x0($a0)
    addiu $s4, $s4, 0x1
    sh $a3, 0xE($a0)
    and $v0, $v0, $t0
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    slti $v0, $s4, 0xE
    bne $v0, $zero, .L800A5DC0
     addiu $a0, $a0, 0x14
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    addu $s4, $zero, $zero
    addiu $v0, $s5, 0x5
    addu $a2, $v0, $zero
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $t0, 0xFF00
    lui $v0, %hi(message_mission_incomplete)
    addiu $v0, $v0, %lo(message_mission_incomplete)
    addu $a0, $v0, $zero
    lui $v0, %hi(D_800AE068)
    lw $v0, %lo(D_800AE068)($v0)
    addiu $a1, $a0, 0x14
    lui $at, %hi(D_800AE076)
    sh $a2, %lo(D_800AE076)($at)
    or $v0, $v0, $v1
    lui $at, %hi(D_800AE068)
    sw $v0, %lo(D_800AE068)($at)
.L800A5E38:
    and $v1, $a1, $a3
    addiu $a1, $a1, 0x14
    lw $v0, 0x0($a0)
    addiu $s4, $s4, 0x1
    sh $a2, 0xE($a0)
    and $v0, $v0, $t0
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    slti $v0, $s4, 0x10
    bne $v0, $zero, .L800A5E38
     addiu $a0, $a0, 0x14
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    addu $s4, $zero, $zero
    addiu $v0, $s5, 0x5
    addu $a2, $v0, $zero
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $t0, 0xFF00
    lui $v0, %hi(message_time_limit)
    addiu $v0, $v0, %lo(message_time_limit)
    addu $a0, $v0, $zero
    lui $v0, %hi(D_800AE1BC)
    lw $v0, %lo(D_800AE1BC)($v0)
    addiu $a1, $a0, 0x14
    lui $at, %hi(D_800AE1CA)
    sh $a2, %lo(D_800AE1CA)($at)
    or $v0, $v0, $v1
    lui $at, %hi(D_800AE1BC)
    sw $v0, %lo(D_800AE1BC)($at)
.L800A5EB0:
    and $v1, $a1, $a3
    addiu $a1, $a1, 0x14
    lw $v0, 0x0($a0)
    addiu $s4, $s4, 0x1
    sh $a2, 0xE($a0)
    and $v0, $v0, $t0
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    slti $v0, $s4, 0x8
    bne $v0, $zero, .L800A5EB0
     addiu $a0, $a0, 0x14
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    addu $s4, $zero, $zero
    addiu $v0, $s5, 0x5
    addu $a2, $v0, $zero
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $t0, 0xFF00
    lui $v0, %hi(message_pause)
    addiu $v0, $v0, %lo(message_pause)
    addu $a0, $v0, $zero
    lui $v0, %hi(D_800AE270)
    lw $v0, %lo(D_800AE270)($v0)
    addiu $a1, $a0, 0x14
    lui $at, %hi(D_800AE27E)
    sh $a2, %lo(D_800AE27E)($at)
    or $v0, $v0, $v1
    lui $at, %hi(D_800AE270)
    sw $v0, %lo(D_800AE270)($at)
.L800A5F28:
    and $v1, $a1, $a3
    addiu $a1, $a1, 0x14
    lw $v0, 0x0($a0)
    addiu $s4, $s4, 0x1
    sh $a2, 0xE($a0)
    and $v0, $v0, $t0
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    slti $v0, $s4, 0x4
    bne $v0, $zero, .L800A5F28
     addiu $a0, $a0, 0x14
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    addu $s4, $zero, $zero
    addiu $v0, $s5, 0x5
    addu $a2, $v0, $zero
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $t0, 0xFF00
    lui $v0, %hi(message_quit)
    addiu $v0, $v0, %lo(message_quit)
    addu $a0, $v0, $zero
    lui $v0, %hi(D_800AE34C)
    lw $v0, %lo(D_800AE34C)($v0)
    addiu $a1, $a0, 0x14
    lui $at, %hi(D_800AE35A)
    sh $a2, %lo(D_800AE35A)($at)
    or $v0, $v0, $v1
    lui $at, %hi(D_800AE34C)
    sw $v0, %lo(D_800AE34C)($at)
.L800A5FA0:
    and $v1, $a1, $a3
    addiu $a1, $a1, 0x14
    lw $v0, 0x0($a0)
    addiu $s4, $s4, 0x1
    sh $a2, 0xE($a0)
    and $v0, $v0, $t0
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    slti $v0, $s4, 0x7
    bne $v0, $zero, .L800A5FA0
     addiu $a0, $a0, 0x14
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    addu $s4, $zero, $zero
    addiu $v0, $s5, 0x5
    addu $a2, $v0, $zero
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $t0, 0xFF00
    lui $v0, %hi(message_score)
    addiu $v0, $v0, %lo(message_score)
    addu $a0, $v0, $zero
    lui $v0, %hi(D_800AE3EC)
    lw $v0, %lo(D_800AE3EC)($v0)
    addiu $a1, $a0, 0x14
    lui $at, %hi(D_800AE3FA)
    sh $a2, %lo(D_800AE3FA)($at)
    or $v0, $v0, $v1
    lui $at, %hi(D_800AE3EC)
    sw $v0, %lo(D_800AE3EC)($at)
.L800A6018:
    and $v1, $a1, $a3
    addiu $a1, $a1, 0x14
    lw $v0, 0x0($a0)
    addiu $s4, $s4, 0x1
    sh $a2, 0xE($a0)
    and $v0, $v0, $t0
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    slti $v0, $s4, 0x9
    bne $v0, $zero, .L800A6018
     addiu $a0, $a0, 0x14
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    addu $s4, $zero, $zero
    addiu $v0, $s5, 0x5
    addu $a2, $v0, $zero
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $t0, 0xFF00
    lui $v0, %hi(message_targets)
    addiu $v0, $v0, %lo(message_targets)
    addu $a0, $v0, $zero
    lui $v0, %hi(D_800AE590)
    lw $v0, %lo(D_800AE590)($v0)
    addiu $a1, $a0, 0x14
    lui $at, %hi(D_800AE59E)
    sh $a2, %lo(D_800AE59E)($at)
    or $v0, $v0, $v1
    lui $at, %hi(D_800AE590)
    sw $v0, %lo(D_800AE590)($at)
.L800A6090:
    and $v1, $a1, $a3
    addiu $a1, $a1, 0x14
    lw $v0, 0x0($a0)
    addiu $s4, $s4, 0x1
    sh $a2, 0xE($a0)
    and $v0, $v0, $t0
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    slti $v0, $s4, 0xA
    bne $v0, $zero, .L800A6090
     addiu $a0, $a0, 0x14
    lui $v0, 0x6666
    lui $a0, %hi(enemy_sub_total)
    lw $a0, %lo(enemy_sub_total)($a0)
    ori $v0, $v0, 0x6667
    mult $a0, $v0
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lui $v0, %hi(D_800AE4C8)
    lw $v0, %lo(D_800AE4C8)($v0)
    addiu $v1, $s5, 0x5
    lui $at, %hi(D_800AE4D6)
    sh $v1, %lo(D_800AE4D6)($at)
    or $v0, $v0, $a1
    lui $at, %hi(D_800AE4C8)
    sw $v0, %lo(D_800AE4C8)($at)
    sra $v0, $a0, 31
    mfhi $t8
    sra $v1, $t8, 2
    subu $a1, $v1, $v0
    sll $v1, $a1, 4
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 1
    subu $a1, $a0, $v0
    sll $v0, $a1, 4
    lui $at, %hi(D_800AE4C0)
    sb $v1, %lo(D_800AE4C0)($at)
    lui $at, %hi(D_800AE4D4)
    sb $v0, %lo(D_800AE4D4)($at)
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
