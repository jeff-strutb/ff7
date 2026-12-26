# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine eqipmenu 801D1BD4 NumberIsNegative
# WHAT IT DOES: Tells whether a number is below 0.
# HOW: One comparison.
# Entry: the number. Exit: 1 if it is, else 0.
.section .text.NumberIsNegative, "ax", @progbits
.globl NumberIsNegative
NumberIsNegative:
    jr $ra
     srl $v0, $a0, 31

# @routine eqipmenu 801D1BF4 DrawMateriaStatChangesLow
# WHAT IT DOES: Draws the list of figures the materia changes when it is worn.
# HOW: Only figures that change get a row. A loss is red with a minus, a gain green with a plus. HP and MP
#      get a percent sign.
# Entry: materia_shown_info what the kernel told about the materia. Exit: nothing.
.section .text.DrawMateriaStatChangesLow, "ax", @progbits
.globl DrawMateriaStatChangesLow
DrawMateriaStatChangesLow:
    addiu $sp, $sp, -0x38
    sw $s3, 0x24($sp)
    addu $s3, $zero, $zero
    sw $s5, 0x2C($sp)
    addu $s5, $zero, $zero
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    sw $s4, 0x28($sp)
    ori $s4, $zero, 0x98
    sw $s1, 0x1C($sp)
    ori $s1, $zero, 0x9A
    sw $ra, 0x30($sp)
    sw $s0, 0x18($sp)
.L801D1C28:
    lui $v0, %hi(materia_shown_info)
    lw $v0, %lo(materia_shown_info)($v0)
    nop
    addu $v0, $s2, $v0
    lh $a0, 0xA($v0)
    nop
    beq $a0, $zero, .L801D1D0C
     nop
    jal NumberIsNegative
     nop
    beq $v0, $zero, .L801D1C70
     ori $a0, $zero, 0xB4
    addu $a1, $s1, $zero
    ori $a2, $zero, 0xE1
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    j .L801D1C84
     ori $s0, $zero, 0x2
.L801D1C70:
    addu $a1, $s1, $zero
    ori $a2, $zero, 0xB3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    ori $s0, $zero, 0x6
.L801D1C84:
    lui $v0, %hi(materia_shown_info)
    lw $v0, %lo(materia_shown_info)($v0)
    nop
    addu $v0, $s2, $v0
    lh $a0, 0xA($v0)
    jal GetAbsoluteValue
     nop
    ori $a0, $zero, 0xBC
    addu $a1, $s1, $zero
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x2
    jal DrawNumberZerosLow
     sw $s0, 0x10($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x78
    addu $a1, $s4, $zero
    lui $a2, %hi(D_801D8674)
    addiu $a2, $a2, %lo(D_801D8674)
    addu $a2, $s5, $a2
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    slti $v0, $s3, 0x6
    bne $v0, $zero, .L801D1D04
     ori $a0, $zero, 0xCA
    addu $a1, $s1, $zero
    ori $a2, $zero, 0xD3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
.L801D1D04:
    addiu $s4, $s4, 0xB
    addiu $s1, $s1, 0xB
.L801D1D0C:
    addiu $s5, $s5, 0x14
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x8
    bne $v0, $zero, .L801D1C28
     addiu $s2, $s2, 0x2
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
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

# @routine eqipmenu 801D1D5C DrawMateriaInfoLow
# WHAT IT DOES: Draws the window about one materia.
# HOW: The kernel has worked the materia out before, in materia_shown_info, and materia_effect_kind says what kind of thing
#      it gives. Master materia show only name and element. Enemy Skill shows the skills learned in a
#      list that slides by itself, and a star for each of the 24. In the Japanese release the element is
#      one letter of a text of the kernel and the labels are small letters.
# Entry: the materia, how far the list of skills has slid, and the drawing area. Exit: nothing.
.section .text.DrawMateriaInfoLow, "ax", @progbits
.globl DrawMateriaInfoLow
DrawMateriaInfoLow:
    addiu $sp, $sp, -0x80
    sw $s5, 0x6C($sp)
    addu $s5, $a0, $zero
    sw $s3, 0x64($sp)
    andi $s3, $s5, 0xFF
    addiu $v0, $zero, -0x1
    sw $ra, 0x7C($sp)
    sw $fp, 0x78($sp)
    sw $s7, 0x74($sp)
    sw $s6, 0x70($sp)
    sw $s4, 0x68($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sw $a1, 0x28($sp)
    beq $s5, $v0, .L801D2670
     sw $a2, 0x30($sp)
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0xB
    jal GetKernelText
     ori $a2, $zero, 0x8
    sll $v0, $s3, 2
    addu $v0, $v0, $s3
    sll $v0, $v0, 2
    lui $at, %hi(D_800730DC)
    addiu $at, $at, %lo(D_800730DC)
    addu $at, $at, $v0
    lbu $s0, 0x0($at)
    nop
    slti $v0, $s0, 0x9
    beq $v0, $zero, .L801D1E00
     ori $a1, $zero, 0x72
    ori $a0, $zero, 0x18
    sll $a2, $s0, 2
    addu $a2, $a2, $s0
    sll $a2, $a2, 1
    lui $v0, %hi(element_names)
    addiu $v0, $v0, %lo(element_names)
    addu $a2, $a2, $v0
    jal DrawMenuTextLow
     ori $a3, $zero, 0x6
.L801D1E00:
    jal GetMateriaName
     addu $a0, $s3, $zero
    ori $a0, $zero, 0x18
    ori $a1, $zero, 0x64
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    jal GetMateriaColour
     addu $a0, $s3, $zero
    addu $s7, $v0, $zero
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x63
    ori $a2, $zero, 0x80
    ori $a3, $zero, 0x20
    ori $v0, $zero, 0x10
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    sll $v0, $s7, 16
    sra $s0, $v0, 16
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    ori $v0, $zero, 0x30
    beq $s3, $v0, .L801D2410
     ori $v0, $zero, 0x49
    beq $s3, $v0, .L801D2670
     ori $v0, $zero, 0x5A
    beq $s3, $v0, .L801D2410
     ori $v0, $zero, 0x2C
    beq $s3, $v0, .L801D2414
     ori $v0, $zero, 0x49
    lui $v1, %hi(materia_shown_info)
    lw $v1, %lo(materia_shown_info)($v1)
    nop
    lbu $v0, 0x1($v1)
    nop
    blez $v0, .L801D1F0C
     addu $s1, $zero, $zero
    ori $s2, $zero, 0x10
    addu $s4, $s0, $zero
    lui $s0, 0x7C
.L801D1EA4:
    lbu $v0, 0x0($v1)
    nop
    slt $v0, $s1, $v0
    beq $v0, $zero, .L801D1EC8
     sra $a0, $s0, 16
    ori $a1, $zero, 0x63
    ori $a2, $zero, 0x90
    j .L801D1ED4
     ori $a3, $zero, 0x20
.L801D1EC8:
    ori $a1, $zero, 0x63
    ori $a2, $zero, 0x90
    ori $a3, $zero, 0x30
.L801D1ED4:
    sw $s2, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s4, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    lui $v0, 0xF
    lui $v1, %hi(materia_shown_info)
    lw $v1, %lo(materia_shown_info)($v1)
    addu $s0, $s0, $v0
    lbu $v0, 0x1($v1)
    addiu $s1, $s1, 0x1
    slt $v0, $s1, $v0
    bne $v0, $zero, .L801D1EA4
     nop
.L801D1F0C:
    ori $a0, $zero, 0x96
    ori $a1, $zero, 0x7E
    lui $v0, %hi(materia_shown_info)
    lw $v0, %lo(materia_shown_info)($v0)
    ori $s0, $zero, 0x7
    sw $s0, 0x10($sp)
    lw $a2, 0x4($v0)
    jal DrawNumberLow
     ori $a3, $zero, 0x7
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    srl $a2, $s5, 8
    beq $a2, $v0, .L801D1F70
     ori $a0, $zero, 0x8F
    sw $s0, 0x10($sp)
    ori $a1, $zero, 0x72
    jal DrawNumberLow
     ori $a3, $zero, 0x8
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    j .L801D1FA0
     ori $a0, $zero, 0x3C
.L801D1F70:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x96
    ori $a1, $zero, 0x72
    lui $a2, %hi(D_801D8598)
    addiu $a2, $a2, %lo(D_801D8598)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x3C
.L801D1FA0:
    ori $a1, $zero, 0x7E
    lui $s0, %hi(D_801D8584)
    addiu $s0, $s0, %lo(D_801D8584)
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x70
    ori $a1, $zero, 0x8C
    addiu $s1, $s0, -0x64
    addu $a2, $s1, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x7C
    ori $a1, $zero, 0x72
    addiu $a2, $s0, -0x14
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x8C
    addiu $a2, $s0, -0x78
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x70
    ori $a1, $zero, 0x8C
    addu $a2, $s1, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    lui $v1, %hi(materia_effect_kind)
    lbu $v1, %lo(materia_effect_kind)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D20C0
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L801D2038
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D2054
     addu $s1, $zero, $zero
    j .L801D2164
     sltiu $v0, $s3, 0x11
.L801D2038:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L801D20F4
     ori $v0, $zero, 0x13
    beq $v1, $v0, .L801D20F8
     addu $s1, $zero, $zero
    j .L801D2164
     sltiu $v0, $s3, 0x11
.L801D2054:
    ori $s0, $zero, 0x98
.L801D2058:
    lui $v0, %hi(materia_shown_info)
    lw $v0, %lo(materia_shown_info)($v0)
    sll $v1, $s1, 1
    addu $v1, $v0, $v1
    lbu $a1, 0x1A($v1)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D20A8
     addu $a0, $zero, $zero
    lbu $v0, 0x1B($v1)
    ori $a2, $zero, 0x8
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    jal GetKernelText
     andi $s7, $v0, 0x7
    ori $a0, $zero, 0x18
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     addu $a3, $s7, $zero
    addiu $s0, $s0, 0xC
.L801D20A8:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x5
    beq $v0, $zero, .L801D2400
     nop
    j .L801D2058
     nop
.L801D20C0:
    lui $v0, %hi(materia_shown_info)
    lw $v0, %lo(materia_shown_info)($v0)
    ori $a0, $zero, 0x1
    lbu $a1, 0x1A($v0)
    jal GetKernelText
     ori $a2, $zero, 0x8
    ori $a0, $zero, 0x14
    ori $a1, $zero, 0x98
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    j .L801D2400
     nop
.L801D20F4:
    addu $s1, $zero, $zero
.L801D20F8:
    ori $s0, $zero, 0x98
.L801D20FC:
    lui $v0, %hi(materia_shown_info)
    lw $v0, %lo(materia_shown_info)($v0)
    sll $v1, $s1, 1
    addu $v1, $v0, $v1
    lbu $a1, 0x1A($v1)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D214C
     ori $a0, $zero, 0x5
    lbu $v0, 0x1B($v1)
    ori $a2, $zero, 0x8
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    jal GetKernelText
     andi $s7, $v0, 0x7
    ori $a0, $zero, 0x18
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     addu $a3, $s7, $zero
    addiu $s0, $s0, 0xC
.L801D214C:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x5
    beq $v0, $zero, .L801D2400
     nop
    j .L801D20FC
     nop
.L801D2164:
    beq $v0, $zero, .L801D23D0
     sll $v0, $s3, 2
    lui $at, %hi(D_801D0000)
    addiu $at, $at, %lo(D_801D0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D2188:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D8728)
    addiu $a2, $a2, %lo(D_801D8728)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x54
    ori $a1, $zero, 0x9A
    lui $v0, %hi(materia_shown_info)
    lw $v0, %lo(materia_shown_info)($v0)
    ori $a3, $zero, 0x2
    lbu $a2, 0x1B($v0)
    ori $v0, $zero, 0x6
    jal DrawNumberZerosLow
     sw $v0, 0x10($sp)
    ori $a0, $zero, 0x4C
    ori $a1, $zero, 0x9A
    ori $a2, $zero, 0xB3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    j .L801D2394
     ori $a0, $zero, 0x62
.L801D21E0:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D8714)
    addiu $a2, $a2, %lo(D_801D8714)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x54
    ori $a1, $zero, 0x9A
    lui $v0, %hi(materia_shown_info)
    lw $v0, %lo(materia_shown_info)($v0)
    ori $a3, $zero, 0x2
    lbu $a2, 0x1B($v0)
    ori $v0, $zero, 0x6
    jal DrawNumberZerosLow
     sw $v0, 0x10($sp)
    ori $a0, $zero, 0x4C
    ori $a1, $zero, 0x9A
    ori $a2, $zero, 0xB3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    j .L801D2394
     ori $a0, $zero, 0x62
.L801D2238:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D8610)
    addiu $a2, $a2, %lo(D_801D8610)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x56
    ori $a1, $zero, 0x9A
    lui $v0, %hi(materia_shown_info)
    lw $v0, %lo(materia_shown_info)($v0)
    ori $a3, $zero, 0x2
    lbu $a2, 0x1B($v0)
    ori $v0, $zero, 0x6
    jal DrawNumberZerosLow
     sw $v0, 0x10($sp)
    ori $a0, $zero, 0x4E
    ori $a1, $zero, 0x9A
    ori $a2, $zero, 0xB3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    j .L801D2394
     ori $a0, $zero, 0x64
.L801D2290:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D8638)
    addiu $a2, $a2, %lo(D_801D8638)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x44
    ori $a1, $zero, 0x9A
    lui $v0, %hi(materia_shown_info)
    lw $v0, %lo(materia_shown_info)($v0)
    ori $a3, $zero, 0x2
    lbu $a2, 0x1B($v0)
    ori $v0, $zero, 0x6
    jal DrawNumberZerosLow
     sw $v0, 0x10($sp)
    ori $a0, $zero, 0x3C
    ori $a1, $zero, 0x9A
    ori $a2, $zero, 0xB3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    j .L801D2394
     ori $a0, $zero, 0x52
.L801D22E8:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D864C)
    addiu $a2, $a2, %lo(D_801D864C)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x3C
    ori $a1, $zero, 0x9A
    lui $v0, %hi(materia_shown_info)
    lw $v0, %lo(materia_shown_info)($v0)
    ori $a3, $zero, 0x2
    lbu $a2, 0x1B($v0)
    ori $v0, $zero, 0x6
    jal DrawNumberZerosLow
     sw $v0, 0x10($sp)
    ori $a0, $zero, 0x34
    ori $a1, $zero, 0x9A
    ori $a2, $zero, 0xB3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    j .L801D2394
     ori $a0, $zero, 0x4A
.L801D2340:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    lui $a2, %hi(D_801D8624)
    addiu $a2, $a2, %lo(D_801D8624)
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x44
    ori $a1, $zero, 0x9A
    lui $v0, %hi(materia_shown_info)
    lw $v0, %lo(materia_shown_info)($v0)
    ori $a3, $zero, 0x3
    lbu $a2, 0x1B($v0)
    ori $v0, $zero, 0x6
    jal DrawNumberZerosLow
     sw $v0, 0x10($sp)
    ori $a0, $zero, 0x3D
    ori $a1, $zero, 0x9A
    ori $a2, $zero, 0xB3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x59
.L801D2394:
    ori $a1, $zero, 0x9A
    ori $a2, $zero, 0xD3
    jal DrawMenuSignLow
     ori $a3, $zero, 0x7
    j .L801D23F0
     addu $a0, $zero, $zero
.L801D23AC:
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    sll $a2, $s3, 2
    addu $a2, $a2, $s3
    sll $a2, $a2, 2
    lui $v0, %hi(D_801D86D8)
    addiu $v0, $v0, %lo(D_801D86D8)
    j .L801D23E4
     addu $a2, $a2, $v0
.L801D23D0:
    jal GetMateriaName
     addu $a0, $s3, $zero
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x98
    addu $a2, $v0, $zero
.L801D23E4:
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    addu $a0, $zero, $zero
.L801D23F0:
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
.L801D2400:
    jal DrawMateriaStatChangesLow
     nop
    j .L801D2670
     nop
.L801D2410:
    ori $v0, $zero, 0x49
.L801D2414:
    beq $s3, $v0, .L801D2670
     slti $v0, $s3, 0x4A
    beq $v0, $zero, .L801D2670
     ori $v0, $zero, 0x2C
    bne $s3, $v0, .L801D2670
     addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    addiu $a1, $sp, 0x20
    lw $a0, 0x30($sp)
    ori $v0, $zero, 0x5
    sh $v0, 0x22($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x24($sp)
    ori $v0, $zero, 0xDB
    sh $zero, 0x20($sp)
    jal DrawAreaAdd
     sh $v0, 0x26($sp)
    lui $fp, 0x2AAA
    lw $t0, 0x28($sp)
    ori $fp, $fp, 0xAAAB
    mult $t0, $fp
    sra $s5, $s5, 8
    addu $s1, $zero, $zero
    addu $s4, $zero, $zero
    sw $s5, 0x38($sp)
    sra $t1, $t0, 31
    sw $t1, 0x48($sp)
    mfhi $t0
    sra $t0, $t0, 1
    sw $t0, 0x40($sp)
.L801D2498:
    addu $s0, $zero, $zero
    sll $s6, $s1, 1
    lw $t1, 0x40($sp)
    lw $t0, 0x48($sp)
    addu $s5, $s4, $zero
    subu $v0, $t1, $t0
    sll $s2, $v0, 1
    addu $v0, $s2, $v0
    lw $t1, 0x28($sp)
    sll $v0, $v0, 2
    subu $v0, $t1, $v0
    addiu $s3, $v0, -0x90
    addu $a0, $s6, $s0
.L801D24CC:
    addu $a0, $a0, $s2
    mult $a0, $fp
    sra $v0, $a0, 31
    lw $t1, 0x38($sp)
    mfhi $t0
    sra $v1, $t0, 2
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $a1, $a0, $v0
    srav $v0, $t1, $a1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D252C
     ori $a0, $zero, 0x2
    jal GetKernelText
     ori $a2, $zero, 0x8
    beq $s0, $zero, .L801D251C
     ori $a0, $zero, 0x1D
    ori $a0, $zero, 0x7A
.L801D251C:
    subu $a1, $s5, $s3
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
.L801D252C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L801D24CC
     addu $a0, $s6, $s0
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x7
    bne $v0, $zero, .L801D2498
     addiu $s4, $s4, 0xC
    addiu $a1, $sp, 0x20
    ori $s1, $zero, 0x18
    ori $v0, $zero, 0x8F
    lw $a0, 0x30($sp)
    ori $s0, $zero, 0xB4
    sh $v0, 0x22($sp)
    ori $v0, $zero, 0x49
    sh $s1, 0x20($sp)
    sh $s0, 0x24($sp)
    jal DrawAreaAdd
     sh $v0, 0x26($sp)
    addiu $a0, $sp, 0x20
    ori $v0, $zero, 0x8E
    sh $v0, 0x22($sp)
    ori $v0, $zero, 0x4B
    sh $s1, 0x20($sp)
    sh $s0, 0x24($sp)
    jal DrawRectFrameLow
     sh $v0, 0x26($sp)
    addu $s1, $zero, $zero
    lui $s3, 0x2AAA
    ori $s3, $s3, 0xAAAB
    ori $s0, $zero, 0x10
    sll $v0, $s7, 16
    sra $s2, $v0, 16
.L801D25B0:
    lw $t0, 0x38($sp)
    nop
    srav $v0, $t0, $s1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D25F0
     mult $s1, $s3
    ori $a2, $zero, 0x90
    ori $a3, $zero, 0x20
    sra $v0, $s1, 31
    sw $s0, 0x10($sp)
    sw $s0, 0x14($sp)
    sw $s2, 0x18($sp)
    sw $zero, 0x1C($sp)
    mfhi $t1
    j .L801D2614
     sra $v1, $t1, 1
.L801D25F0:
    ori $a2, $zero, 0x90
    ori $a3, $zero, 0x30
    sra $v0, $s1, 31
    sw $s0, 0x10($sp)
    sw $s0, 0x14($sp)
    sw $s2, 0x18($sp)
    sw $zero, 0x1C($sp)
    mfhi $t0
    sra $v1, $t0, 1
.L801D2614:
    subu $v1, $v1, $v0
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $a1, $a1, 2
    subu $v0, $s1, $a1
    sll $a0, $v0, 4
    subu $a0, $a0, $v0
    addiu $a0, $a0, 0x18
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addu $a1, $a1, $v1
    addiu $a1, $a1, 0x73
    sll $a1, $a1, 16
    jal DrawMenuSpriteLow
     sra $a1, $a1, 16
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x18
    bne $v0, $zero, .L801D25B0
     addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x1F
    jal DrawModeAdd
     addu $a3, $zero, $zero
.L801D2670:
    lw $ra, 0x7C($sp)
    lw $fp, 0x78($sp)
    lw $s7, 0x74($sp)
    lw $s6, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @table eqipmenu 801D0000 D_801D0000
.section .rodata.D_801D0000, "a", @progbits
.globl D_801D0000
D_801D0000:
    .word .L801D2188
    .word .L801D21E0
    .word .L801D2238
    .word .L801D2290
    .word .L801D22E8
    .word .L801D23AC
    .word .L801D23AC
    .word .L801D23AC
    .word .L801D23AC
    .word .L801D23AC
    .word .L801D23AC
    .word .L801D23AC
    .word .L801D23AC
    .word .L801D23AC
    .word .L801D23AC
    .word .L801D23AC
    .word .L801D2340

# @routine eqipmenu 801D26A4 DrawAbilityCostLow
# WHAT IT DOES: Draws the box beside a list of spells: MP cost, MP left, and how often All and Quadra
#               Magic can be used with the spell under the cursor.
# HOW: 255 uses are drawn as the sign for without end. Enemy skills know neither. In the Japanese release
#      signs of the menus' picture stand for the two materia, for summons a letter from the kernel's texts.
# Entry: the place, the line in the list, the member, and 0 magic, 1 summons, 2 enemy skills.
# Exit: nothing.
.section .text.DrawAbilityCostLow, "ax", @progbits
.globl DrawAbilityCostLow
DrawAbilityCostLow:
    addiu $sp, $sp, -0x48
    sw $s2, 0x28($sp)
    addu $s2, $a1, $zero
    sw $s7, 0x3C($sp)
    addu $s7, $a2, $zero
    sw $s3, 0x2C($sp)
    addu $s3, $a3, $zero
    sw $s1, 0x24($sp)
    addiu $s1, $a0, 0xC
    addiu $a0, $s1, 0x3
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $s2, 16
    sra $a1, $a1, 16
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x10
    sw $s4, 0x30($sp)
    lw $s4, 0x58($sp)
    ori $v0, $zero, 0x28
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x10
    sw $s0, 0x20($sp)
    ori $s0, $zero, 0x1
    sw $ra, 0x40($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $v0, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    beq $s4, $s0, .L801D27CC
     sll $v0, $s3, 4
    slti $v0, $s4, 0x2
    beq $v0, $zero, .L801D2740
     nop
    beq $s4, $zero, .L801D2754
     sll $v0, $s3, 4
    j .L801D27F8
     sll $v0, $s7, 3
.L801D2740:
    ori $v0, $zero, 0x2
    beq $s4, $v0, .L801D27E0
     sll $v0, $s3, 4
    j .L801D27F8
     sll $v0, $s7, 3
.L801D2754:
    addu $v0, $v0, $s3
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009D954)
    addiu $v1, $v1, %lo(D_8009D954)
    addu $s5, $v0, $v1
    sll $v0, $s7, 3
    addu $a0, $v0, $s5
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L801D29DC
     nop
    lbu $v0, 0x2($a0)
    nop
    beq $v0, $zero, .L801D27F4
     addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0xE
    jal GetKernelText
     ori $a2, $zero, 0x8
    addiu $a0, $s1, -0x5
    addiu $a1, $s2, 0x27
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    j .L801D27F8
     sll $v0, $s7, 3
.L801D27CC:
    addu $v0, $v0, $s3
    lui $v1, %hi(D_8009DB14)
    addiu $v1, $v1, %lo(D_8009DB14)
    j .L801D27F0
     sll $v0, $v0, 6
.L801D27E0:
    addu $v0, $v0, $s3
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009DB94)
    addiu $v1, $v1, %lo(D_8009DB94)
.L801D27F0:
    addu $s5, $v0, $v1
.L801D27F4:
    sll $v0, $s7, 3
.L801D27F8:
    addu $s0, $v0, $s5
    lbu $v0, 0x0($s0)
    ori $s6, $zero, 0xFF
    beq $v0, $s6, .L801D29DC
     ori $v0, $zero, 0x2
    beq $s4, $v0, .L801D29BC
     addu $a0, $s1, $zero
    lbu $v0, 0x4($s0)
    nop
    beq $v0, $zero, .L801D2900
     addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3F
    jal DrawModeAdd
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0xF
    jal GetKernelText
     ori $a2, $zero, 0x8
    addiu $a0, $s1, -0x5
    addiu $a1, $s2, 0x1C
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lbu $a2, 0x4($s0)
    nop
    beq $a2, $s6, .L801D2888
     addiu $a0, $s1, 0x13
    addiu $a1, $s2, 0x1E
    ori $a3, $zero, 0x2
    ori $v0, $zero, 0x7
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     sw $zero, 0x14($sp)
    j .L801D28C8
     addiu $a0, $s1, 0x23
.L801D2888:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a1, $s2, 0x1E
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x90
    ori $a3, $zero, 0x60
    ori $v0, $zero, 0x10
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x8
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x6
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addiu $a0, $s1, 0x23
.L801D28C8:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a1, $s2, 0x1E
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x78
    ori $a3, $zero, 0x8
    ori $v0, $zero, 0x8
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x7
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
.L801D2900:
    sll $v0, $s7, 3
    addu $v0, $v0, $s5
    lbu $a2, 0x2($v0)
    nop
    beq $a2, $zero, .L801D29B8
     ori $v0, $zero, 0xFF
    beq $a2, $v0, .L801D2940
     addiu $a0, $s1, 0x13
    addiu $a1, $s2, 0x2A
    ori $a3, $zero, 0x2
    ori $v0, $zero, 0x7
    sw $v0, 0x10($sp)
    jal DrawNumberLow
     sw $zero, 0x14($sp)
    j .L801D2980
     addiu $a0, $s1, 0x23
.L801D2940:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a1, $s2, 0x2A
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x90
    ori $a3, $zero, 0x60
    ori $v0, $zero, 0x10
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x8
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x6
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    addiu $a0, $s1, 0x23
.L801D2980:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $a1, $s2, 0x2A
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    ori $a2, $zero, 0x78
    ori $a3, $zero, 0x8
    ori $v0, $zero, 0x8
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x7
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
.L801D29B8:
    addu $a0, $s1, $zero
.L801D29BC:
    addiu $a1, $s2, 0x12
    ori $a3, $zero, 0x3
    sll $v0, $s7, 3
    addu $v0, $v0, $s5
    lbu $a2, 0x1($v0)
    ori $v0, $zero, 0x7
    jal DrawNumberLow
     sw $v0, 0x10($sp)
.L801D29DC:
    addiu $a0, $s1, 0x19
    addiu $s0, $s2, 0x12
    addu $a1, $s0, $zero
    ori $a3, $zero, 0x3
    sll $v0, $s3, 4
    addu $v0, $v0, $s3
    sll $v0, $v0, 6
    lui $at, %hi(D_8009D860)
    addiu $at, $at, %lo(D_8009D860)
    addu $at, $at, $v0
    lh $a2, 0x0($at)
    ori $v0, $zero, 0x7
    jal DrawNumberLow
     sw $v0, 0x10($sp)
    addiu $a0, $s1, 0x15
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $s0, $s0, 16
    sra $a1, $s0, 16
    ori $a2, $zero, 0xD8
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x4
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x8
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x1
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    lw $ra, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
