# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800B7EC0 DrawFortUnitWindow
# WHAT IT DOES: Draws the window of the chosen unit: name, health and three small pictures over a frame.
# HOW: Three bits of the unit's actionFlags choose between two palettes for the three small pictures. The frame gets
#      the palette of the unit's side, chosen_fort_side.
# Entry: the place, relative to fort_window_place. Exit: nothing.
.section .text.DrawFortUnitWindow, "ax", @progbits
.globl DrawFortUnitWindow
DrawFortUnitWindow:
    addiu $sp, $sp, -0xB0
    sw $s3, 0x9C($sp)
    addu $s3, $a0, $zero
    addiu $a2, $a1, 0x2
    sw $s5, 0xA4($sp)
    addu $s5, $a1, $zero
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    lui $a3, %hi(fort_current_buffer)
    lw $a3, %lo(fort_current_buffer)($a3)
    lui $a1, %hi(D_8010BBCC)
    addiu $a1, $a1, %lo(D_8010BBCC)
    sw $ra, 0xA8($sp)
    sw $s4, 0xA0($sp)
    sw $s2, 0x98($sp)
    sw $s1, 0x94($sp)
    sw $s0, 0x90($sp)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    ori $v1, $zero, 0xFFFF
    lui $at, %hi(D_800BE8C4)
    addiu $at, $at, %lo(D_800BE8C4)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    subu $s4, $v1, $v0
    andi $v0, $s3, 0xFFFF
    beq $v0, $v1, .L800B7F48
     addiu $a0, $a3, 0x70
    lui $at, %hi(D_8010BBD2)
    sh $s3, %lo(D_8010BBD2)($at)
    lui $at, %hi(D_8010BBD4)
    sh $a2, %lo(D_8010BBD4)($at)
.L800B7F48:
    lui $a2, %hi(D_8010BBD8)
    lw $a2, %lo(D_8010BBD8)($a2)
    nop
    beq $a2, $zero, .L800B7F94
     addu $t2, $zero, $zero
    lui $v0, %hi(D_8010BBD2)
    lhu $v0, %lo(D_8010BBD2)($v0)
    lhu $v1, 0x0($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BBD2)
    sh $v0, %lo(D_8010BBD2)($at)
    lui $v0, %hi(D_8010BBD4)
    lhu $v0, %lo(D_8010BBD4)($v0)
    lhu $v1, 0x2($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BBD4)
    sh $v0, %lo(D_8010BBD4)($at)
.L800B7F94:
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BBD0)
    lhu $v1, %lo(D_8010BBD0)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B8068
     addu $a3, $v0, $a3
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800B7FCC:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800B8050
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800B7FE0:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B7FE0
     addiu $a3, $a3, 0x10
.L800B8050:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800B7FCC
     nop
.L800B8068:
    jal AddPrim
     addiu $a1, $a1, 0x10
    addiu $a2, $s3, 0xA
    lui $t0, %hi(fort_current_buffer)
    lw $t0, %lo(fort_current_buffer)($t0)
    addiu $a3, $s5, 0x15
    lui $a1, %hi(D_8010BBE8)
    addiu $a1, $a1, %lo(D_8010BBE8)
    andi $v1, $a2, 0xFFFF
    ori $v0, $zero, 0xFFFF
    beq $v1, $v0, .L800B80A8
     addiu $a0, $t0, 0x70
    lui $at, %hi(D_8010BBEE)
    sh $a2, %lo(D_8010BBEE)($at)
    lui $at, %hi(D_8010BBF0)
    sh $a3, %lo(D_8010BBF0)($at)
.L800B80A8:
    lui $a2, %hi(D_8010BBF4)
    lw $a2, %lo(D_8010BBF4)($a2)
    nop
    beq $a2, $zero, .L800B80F4
     addu $t2, $zero, $zero
    lui $v0, %hi(D_8010BBEE)
    lhu $v0, %lo(D_8010BBEE)($v0)
    lhu $v1, 0x0($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BBEE)
    sh $v0, %lo(D_8010BBEE)($at)
    lui $v0, %hi(D_8010BBF0)
    lhu $v0, %lo(D_8010BBF0)($v0)
    lhu $v1, 0x2($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BBF0)
    sh $v0, %lo(D_8010BBF0)($at)
.L800B80F4:
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BBEC)
    lhu $v1, %lo(D_8010BBEC)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B81C8
     addu $a3, $v0, $t0
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800B812C:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800B81B0
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800B8140:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B8140
     addiu $a3, $a3, 0x10
.L800B81B0:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800B812C
     nop
.L800B81C8:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $v1, %hi(D_8010BDFE)
    lhu $v1, %lo(D_8010BDFE)($v1)
    lui $v0, %hi(D_8010BE00)
    lhu $v0, %lo(D_8010BE00)($v0)
    nop
    mult $v1, $v0
    ori $a0, $zero, 0x380
    andi $a1, $s4, 0x1
    ori $a1, $a1, 0xF0
    lui $v1, %hi(D_8010BDFC)
    lhu $v1, %lo(D_8010BDFC)($v1)
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    sll $v1, $v1, 4
    addu $s1, $v1, $v0
    addiu $v0, $v0, 0x69BC
    mflo $s2
    jal GetClut
     addu $s0, $v1, $v0
    addu $v1, $zero, $zero
    blez $s2, .L800B8244
     addu $a0, $v0, $zero
.L800B8228:
    sh $a0, 0xE($s0)
    sh $a0, 0xE($s1)
    addiu $s1, $s1, 0x10
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $s2
    bne $v0, $zero, .L800B8228
     addiu $s0, $s0, 0x10
.L800B8244:
    lui $a3, %hi(fort_current_buffer)
    lw $a3, %lo(fort_current_buffer)($a3)
    addiu $a2, $s5, 0x20
    lui $a1, %hi(D_8010BDFC)
    addiu $a1, $a1, %lo(D_8010BDFC)
    andi $v1, $s3, 0xFFFF
    ori $v0, $zero, 0xFFFF
    beq $v1, $v0, .L800B8278
     addiu $a0, $a3, 0x70
    lui $at, %hi(D_8010BE02)
    sh $s3, %lo(D_8010BE02)($at)
    lui $at, %hi(D_8010BE04)
    sh $a2, %lo(D_8010BE04)($at)
.L800B8278:
    lui $a2, %hi(D_8010BE08)
    lw $a2, %lo(D_8010BE08)($a2)
    nop
    beq $a2, $zero, .L800B82C4
     addu $t2, $zero, $zero
    lui $v0, %hi(D_8010BE02)
    lhu $v0, %lo(D_8010BE02)($v0)
    lhu $v1, 0x0($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BE02)
    sh $v0, %lo(D_8010BE02)($at)
    lui $v0, %hi(D_8010BE04)
    lhu $v0, %lo(D_8010BE04)($v0)
    lhu $v1, 0x2($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BE04)
    sh $v0, %lo(D_8010BE04)($at)
.L800B82C4:
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BE00)
    lhu $v1, %lo(D_8010BE00)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B8398
     addu $a3, $v0, $a3
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800B82FC:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800B8380
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800B8310:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B8310
     addiu $a3, $a3, 0x10
.L800B8380:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800B82FC
     nop
.L800B8398:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $v1, %hi(D_8010BE1A)
    lhu $v1, %lo(D_8010BE1A)($v1)
    lui $v0, %hi(D_8010BE1C)
    lhu $v0, %lo(D_8010BE1C)($v0)
    andi $a1, $s4, 0xFFFF
    mult $v1, $v0
    srl $a1, $a1, 1
    addu $s4, $a1, $zero
    ori $a0, $zero, 0x380
    andi $a1, $a1, 0x1
    ori $a1, $a1, 0xF0
    lui $v1, %hi(D_8010BE18)
    lhu $v1, %lo(D_8010BE18)($v1)
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    sll $v1, $v1, 4
    addu $s1, $v1, $v0
    addiu $v0, $v0, 0x69BC
    mflo $s2
    jal GetClut
     addu $s0, $v1, $v0
    addu $v1, $zero, $zero
    blez $s2, .L800B841C
     addu $a0, $v0, $zero
.L800B8400:
    sh $a0, 0xE($s0)
    sh $a0, 0xE($s1)
    addiu $s1, $s1, 0x10
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $s2
    bne $v0, $zero, .L800B8400
     addiu $s0, $s0, 0x10
.L800B841C:
    addiu $a2, $s3, 0x10
    lui $t0, %hi(fort_current_buffer)
    lw $t0, %lo(fort_current_buffer)($t0)
    addiu $a3, $s5, 0x20
    lui $a1, %hi(D_8010BE18)
    addiu $a1, $a1, %lo(D_8010BE18)
    andi $v1, $a2, 0xFFFF
    ori $v0, $zero, 0xFFFF
    beq $v1, $v0, .L800B8454
     addiu $a0, $t0, 0x70
    lui $at, %hi(D_8010BE1E)
    sh $a2, %lo(D_8010BE1E)($at)
    lui $at, %hi(D_8010BE20)
    sh $a3, %lo(D_8010BE20)($at)
.L800B8454:
    lui $a2, %hi(D_8010BE24)
    lw $a2, %lo(D_8010BE24)($a2)
    nop
    beq $a2, $zero, .L800B84A0
     addu $t2, $zero, $zero
    lui $v0, %hi(D_8010BE1E)
    lhu $v0, %lo(D_8010BE1E)($v0)
    lhu $v1, 0x0($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BE1E)
    sh $v0, %lo(D_8010BE1E)($at)
    lui $v0, %hi(D_8010BE20)
    lhu $v0, %lo(D_8010BE20)($v0)
    lhu $v1, 0x2($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BE20)
    sh $v0, %lo(D_8010BE20)($at)
.L800B84A0:
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BE1C)
    lhu $v1, %lo(D_8010BE1C)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B8574
     addu $a3, $v0, $t0
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800B84D8:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800B855C
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800B84EC:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B84EC
     addiu $a3, $a3, 0x10
.L800B855C:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800B84D8
     nop
.L800B8574:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $v1, %hi(D_8010BE36)
    lhu $v1, %lo(D_8010BE36)($v1)
    lui $v0, %hi(D_8010BE38)
    lhu $v0, %lo(D_8010BE38)($v0)
    nop
    mult $v1, $v0
    ori $a0, $zero, 0x380
    srl $a1, $s4, 1
    andi $a1, $a1, 0x1
    ori $a1, $a1, 0xF0
    lui $v1, %hi(D_8010BE34)
    lhu $v1, %lo(D_8010BE34)($v1)
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    sll $v1, $v1, 4
    addu $s1, $v1, $v0
    addiu $v0, $v0, 0x69BC
    mflo $s2
    jal GetClut
     addu $s0, $v1, $v0
    addu $v1, $zero, $zero
    blez $s2, .L800B85F4
     addu $a0, $v0, $zero
.L800B85D8:
    sh $a0, 0xE($s0)
    sh $a0, 0xE($s1)
    addiu $s1, $s1, 0x10
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $s2
    bne $v0, $zero, .L800B85D8
     addiu $s0, $s0, 0x10
.L800B85F4:
    addiu $a2, $s3, 0x20
    lui $t0, %hi(fort_current_buffer)
    lw $t0, %lo(fort_current_buffer)($t0)
    addiu $a3, $s5, 0x20
    lui $a1, %hi(D_8010BE34)
    addiu $a1, $a1, %lo(D_8010BE34)
    andi $v1, $a2, 0xFFFF
    ori $v0, $zero, 0xFFFF
    beq $v1, $v0, .L800B862C
     addiu $a0, $t0, 0x70
    lui $at, %hi(D_8010BE3A)
    sh $a2, %lo(D_8010BE3A)($at)
    lui $at, %hi(D_8010BE3C)
    sh $a3, %lo(D_8010BE3C)($at)
.L800B862C:
    lui $a2, %hi(D_8010BE40)
    lw $a2, %lo(D_8010BE40)($a2)
    nop
    beq $a2, $zero, .L800B8678
     addu $t2, $zero, $zero
    lui $v0, %hi(D_8010BE3A)
    lhu $v0, %lo(D_8010BE3A)($v0)
    lhu $v1, 0x0($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BE3A)
    sh $v0, %lo(D_8010BE3A)($at)
    lui $v0, %hi(D_8010BE3C)
    lhu $v0, %lo(D_8010BE3C)($v0)
    lhu $v1, 0x2($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BE3C)
    sh $v0, %lo(D_8010BE3C)($at)
.L800B8678:
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BE38)
    lhu $v1, %lo(D_8010BE38)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B874C
     addu $a3, $v0, $t0
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800B86B0:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800B8734
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800B86C4:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B86C4
     addiu $a3, $a3, 0x10
.L800B8734:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800B86B0
     nop
.L800B874C:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $v1, %hi(D_8010BC06)
    lhu $v1, %lo(D_8010BC06)($v1)
    lui $v0, %hi(D_8010BC08)
    lhu $v0, %lo(D_8010BC08)($v0)
    nop
    mult $v1, $v0
    lui $a1, %hi(chosen_fort_side)
    lhu $a1, %lo(chosen_fort_side)($a1)
    ori $a0, $zero, 0x380
    addiu $a1, $a1, 0x2
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    andi $a1, $a1, 0xFFFF
    lui $v1, %hi(D_8010BC04)
    lhu $v1, %lo(D_8010BC04)($v1)
    addiu $a1, $a1, 0xF0
    sll $v1, $v1, 4
    addu $s1, $v1, $v0
    addiu $v0, $v0, 0x69BC
    mflo $s2
    jal GetClut
     addu $s0, $v1, $v0
    addu $v1, $zero, $zero
    blez $s2, .L800B87D4
     addu $a0, $v0, $zero
.L800B87B8:
    sh $a0, 0xE($s0)
    sh $a0, 0xE($s1)
    addiu $s1, $s1, 0x10
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $s2
    bne $v0, $zero, .L800B87B8
     addiu $s0, $s0, 0x10
.L800B87D4:
    lui $a3, %hi(fort_current_buffer)
    lw $a3, %lo(fort_current_buffer)($a3)
    lui $a1, %hi(D_8010BC04)
    addiu $a1, $a1, %lo(D_8010BC04)
    andi $v1, $s3, 0xFFFF
    ori $v0, $zero, 0xFFFF
    beq $v1, $v0, .L800B8804
     addiu $a0, $a3, 0x70
    lui $at, %hi(D_8010BC0A)
    sh $s3, %lo(D_8010BC0A)($at)
    lui $at, %hi(D_8010BC0C)
    sh $s5, %lo(D_8010BC0C)($at)
.L800B8804:
    lui $a2, %hi(D_8010BC10)
    lw $a2, %lo(D_8010BC10)($a2)
    nop
    beq $a2, $zero, .L800B8850
     addu $t2, $zero, $zero
    lui $v0, %hi(D_8010BC0A)
    lhu $v0, %lo(D_8010BC0A)($v0)
    lhu $v1, 0x0($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BC0A)
    sh $v0, %lo(D_8010BC0A)($at)
    lui $v0, %hi(D_8010BC0C)
    lhu $v0, %lo(D_8010BC0C)($v0)
    lhu $v1, 0x2($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BC0C)
    sh $v0, %lo(D_8010BC0C)($at)
.L800B8850:
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BC08)
    lhu $v1, %lo(D_8010BC08)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B8924
     addu $a3, $v0, $a3
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800B8888:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800B890C
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800B889C:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B889C
     addiu $a3, $a3, 0x10
.L800B890C:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800B8888
     nop
.L800B8924:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lw $ra, 0xA8($sp)
    lw $s5, 0xA4($sp)
    lw $s4, 0xA0($sp)
    lw $s3, 0x9C($sp)
    lw $s2, 0x98($sp)
    lw $s1, 0x94($sp)
    lw $s0, 0x90($sp)
    addiu $sp, $sp, 0xB0
    jr $ra
     nop

# @routine condor 800B8954 DrawFortOrderMenu
# WHAT IT DOES: Draws the menu of orders beside the window of the chosen unit.
# HOW: fort_order_count tells how many lines there are, up to three; with none only the window is drawn. Each line is the
#      picture of its order over a bar in the palette of the unit's side. A hand stands beside the chosen line.
# Entry: nothing. Exit: always 0.
.section .text.DrawFortOrderMenu, "ax", @progbits
.globl DrawFortOrderMenu
DrawFortOrderMenu:
    lui $v0, %hi(fort_order_count)
    lbu $v0, %lo(fort_order_count)($v0)
    addiu $sp, $sp, -0xD8
    sw $ra, 0xD4($sp)
    sw $s2, 0xD0($sp)
    sw $s1, 0xCC($sp)
    bne $v0, $zero, .L800B8988
     sw $s0, 0xC8($sp)
    addiu $a0, $zero, -0x28
    jal DrawFortUnitWindow
     ori $a1, $zero, 0x10
    j .L800B964C
     addu $v0, $zero, $zero
.L800B8988:
    lui $a1, %hi(D_8010BC3C)
    addiu $a1, $a1, %lo(D_8010BC3C)
    lui $v0, %hi(fort_order_hand_x)
    lhu $v0, %lo(fort_order_hand_x)($v0)
    lui $t0, %hi(fort_current_buffer)
    lw $t0, %lo(fort_current_buffer)($t0)
    addiu $a2, $v0, 0x38
    lui $v0, %hi(fort_answer_y)
    lhu $v0, %lo(fort_answer_y)($v0)
    andi $v1, $a2, 0xFFFF
    addiu $a3, $v0, 0x10
    ori $v0, $zero, 0xFFFF
    beq $v1, $v0, .L800B89D0
     addiu $a0, $t0, 0x70
    lui $at, %hi(D_8010BC42)
    sh $a2, %lo(D_8010BC42)($at)
    lui $at, %hi(D_8010BC44)
    sh $a3, %lo(D_8010BC44)($at)
.L800B89D0:
    lui $a2, %hi(D_8010BC48)
    lw $a2, %lo(D_8010BC48)($a2)
    nop
    beq $a2, $zero, .L800B8A1C
     addu $t2, $zero, $zero
    lui $v0, %hi(D_8010BC42)
    lhu $v0, %lo(D_8010BC42)($v0)
    lhu $v1, 0x0($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BC42)
    sh $v0, %lo(D_8010BC42)($at)
    lui $v0, %hi(D_8010BC44)
    lhu $v0, %lo(D_8010BC44)($v0)
    lhu $v1, 0x2($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BC44)
    sh $v0, %lo(D_8010BC44)($at)
.L800B8A1C:
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BC40)
    lhu $v1, %lo(D_8010BC40)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B8AF0
     addu $a3, $v0, $t0
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800B8A54:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800B8AD8
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800B8A68:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B8A68
     addiu $a3, $a3, 0x10
.L800B8AD8:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800B8A54
     nop
.L800B8AF0:
    jal AddPrim
     addiu $a1, $a1, 0x10
    addiu $a0, $zero, -0x28
    jal DrawFortUnitWindow
     ori $a1, $zero, 0x10
    lui $v0, %hi(fort_order_first)
    lbu $v0, %lo(fort_order_first)($v0)
    lui $v1, %hi(D_8010BCC8)
    lhu $v1, %lo(D_8010BCC8)($v1)
    sll $a0, $v0, 4
    sll $v1, $v1, 4
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    addu $t0, $v1, $v0
    addiu $v0, $v0, 0x69BC
    addu $v1, $v1, $v0
    lui $v0, %hi(D_8010BCCC)
    lhu $v0, %lo(D_8010BCCC)($v0)
    lui $t2, %hi(D_8010BCC8)
    addiu $t2, $t2, %lo(D_8010BCC8)
    beq $v0, $zero, .L800B8BB8
     addu $t1, $zero, $zero
    addu $t3, $a0, $zero
.L800B8B4C:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800B8BA0
     addu $a0, $zero, $zero
    addu $a3, $t3, $t1
    addiu $a2, $v1, 0xD
    addiu $a1, $t0, 0xD
.L800B8B68:
    addiu $v0, $a0, -0x40
    sb $v0, -0x1($a2)
    sb $v0, -0x1($a1)
    sb $a3, 0x0($a2)
    sb $a3, 0x0($a1)
    addiu $a1, $a1, 0x10
    addiu $t0, $t0, 0x10
    addiu $a2, $a2, 0x10
    lhu $v0, 0x2($t2)
    addiu $a0, $a0, 0x10
    sll $v0, $v0, 4
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800B8B68
     addiu $v1, $v1, 0x10
.L800B8BA0:
    lhu $v0, 0x4($t2)
    addiu $t1, $t1, 0x10
    sll $v0, $v0, 4
    slt $v0, $t1, $v0
    bne $v0, $zero, .L800B8B4C
     nop
.L800B8BB8:
    ori $v0, $zero, 0x40
    lui $at, %hi(D_8010BCCE)
    sh $v0, %lo(D_8010BCCE)($at)
    ori $v0, $zero, 0x10
    lui $a2, %hi(fort_current_buffer)
    lw $a2, %lo(fort_current_buffer)($a2)
    lui $v1, %hi(D_8010BCD4)
    lw $v1, %lo(D_8010BCD4)($v1)
    lui $a1, %hi(D_8010BCC8)
    addiu $a1, $a1, %lo(D_8010BCC8)
    lui $at, %hi(D_8010BCD0)
    sh $v0, %lo(D_8010BCD0)($at)
    beq $v1, $zero, .L800B8C18
     addiu $a0, $a2, 0x70
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x40
    lui $at, %hi(D_8010BCCE)
    sh $v0, %lo(D_8010BCCE)($at)
    lhu $v0, 0x2($v1)
    nop
    addiu $v0, $v0, 0x10
    lui $at, %hi(D_8010BCD0)
    sh $v0, %lo(D_8010BCD0)($at)
.L800B8C18:
    addu $t2, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BCCC)
    lhu $v1, %lo(D_8010BCCC)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B8CF0
     addu $a3, $v0, $a2
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800B8C54:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800B8CD8
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800B8C68:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B8C68
     addiu $a3, $a3, 0x10
.L800B8CD8:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800B8C54
     nop
.L800B8CF0:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $v1, %hi(D_8010BD1E)
    lhu $v1, %lo(D_8010BD1E)($v1)
    lui $v0, %hi(D_8010BD20)
    lhu $v0, %lo(D_8010BD20)($v0)
    nop
    mult $v1, $v0
    lui $a1, %hi(chosen_fort_side)
    lhu $a1, %lo(chosen_fort_side)($a1)
    ori $a0, $zero, 0x380
    addiu $a1, $a1, 0x2
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    andi $a1, $a1, 0xFFFF
    lui $v1, %hi(D_8010BD1C)
    lhu $v1, %lo(D_8010BD1C)($v1)
    addiu $a1, $a1, 0xF0
    sll $v1, $v1, 4
    addu $s1, $v1, $v0
    addiu $v0, $v0, 0x69BC
    mflo $s2
    jal GetClut
     addu $s0, $v1, $v0
    addu $v1, $zero, $zero
    blez $s2, .L800B8D78
     addu $a0, $v0, $zero
.L800B8D5C:
    sh $a0, 0xE($s0)
    sh $a0, 0xE($s1)
    addiu $s1, $s1, 0x10
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $s2
    bne $v0, $zero, .L800B8D5C
     addiu $s0, $s0, 0x10
.L800B8D78:
    ori $v0, $zero, 0x38
    lui $at, %hi(D_8010BD22)
    sh $v0, %lo(D_8010BD22)($at)
    ori $v0, $zero, 0x10
    lui $a2, %hi(fort_current_buffer)
    lw $a2, %lo(fort_current_buffer)($a2)
    lui $v1, %hi(D_8010BD28)
    lw $v1, %lo(D_8010BD28)($v1)
    lui $a1, %hi(D_8010BD1C)
    addiu $a1, $a1, %lo(D_8010BD1C)
    lui $at, %hi(D_8010BD24)
    sh $v0, %lo(D_8010BD24)($at)
    beq $v1, $zero, .L800B8DD8
     addiu $a0, $a2, 0x70
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x38
    lui $at, %hi(D_8010BD22)
    sh $v0, %lo(D_8010BD22)($at)
    lhu $v0, 0x2($v1)
    nop
    addiu $v0, $v0, 0x10
    lui $at, %hi(D_8010BD24)
    sh $v0, %lo(D_8010BD24)($at)
.L800B8DD8:
    addu $t2, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BD20)
    lhu $v1, %lo(D_8010BD20)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B8EB0
     addu $a3, $v0, $a2
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800B8E14:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800B8E98
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800B8E28:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B8E28
     addiu $a3, $a3, 0x10
.L800B8E98:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800B8E14
     nop
.L800B8EB0:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $v1, %hi(fort_order_count)
    lbu $v1, %lo(fort_order_count)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B964C
     addu $v0, $zero, $zero
    lui $v0, %hi(fort_order_second)
    lbu $v0, %lo(fort_order_second)($v0)
    lui $v1, %hi(D_8010BCE4)
    lhu $v1, %lo(D_8010BCE4)($v1)
    sll $a0, $v0, 4
    sll $v1, $v1, 4
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    addu $t0, $v1, $v0
    addiu $v0, $v0, 0x69BC
    addu $v1, $v1, $v0
    lui $v0, %hi(D_8010BCE8)
    lhu $v0, %lo(D_8010BCE8)($v0)
    lui $t2, %hi(D_8010BCE4)
    addiu $t2, $t2, %lo(D_8010BCE4)
    beq $v0, $zero, .L800B8F80
     addu $t1, $zero, $zero
    addu $t3, $a0, $zero
.L800B8F14:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800B8F68
     addu $a0, $zero, $zero
    addu $a3, $t3, $t1
    addiu $a2, $v1, 0xD
    addiu $a1, $t0, 0xD
.L800B8F30:
    addiu $v0, $a0, -0x40
    sb $v0, -0x1($a2)
    sb $v0, -0x1($a1)
    sb $a3, 0x0($a2)
    sb $a3, 0x0($a1)
    addiu $a1, $a1, 0x10
    addiu $t0, $t0, 0x10
    addiu $a2, $a2, 0x10
    lhu $v0, 0x2($t2)
    addiu $a0, $a0, 0x10
    sll $v0, $v0, 4
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800B8F30
     addiu $v1, $v1, 0x10
.L800B8F68:
    lhu $v0, 0x4($t2)
    addiu $t1, $t1, 0x10
    sll $v0, $v0, 4
    slt $v0, $t1, $v0
    bne $v0, $zero, .L800B8F14
     nop
.L800B8F80:
    ori $v0, $zero, 0x40
    lui $at, %hi(D_8010BCEA)
    sh $v0, %lo(D_8010BCEA)($at)
    ori $v0, $zero, 0x20
    lui $a2, %hi(fort_current_buffer)
    lw $a2, %lo(fort_current_buffer)($a2)
    lui $v1, %hi(D_8010BCF0)
    lw $v1, %lo(D_8010BCF0)($v1)
    lui $a1, %hi(D_8010BCE4)
    addiu $a1, $a1, %lo(D_8010BCE4)
    lui $at, %hi(D_8010BCEC)
    sh $v0, %lo(D_8010BCEC)($at)
    beq $v1, $zero, .L800B8FE0
     addiu $a0, $a2, 0x70
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x40
    lui $at, %hi(D_8010BCEA)
    sh $v0, %lo(D_8010BCEA)($at)
    lhu $v0, 0x2($v1)
    nop
    addiu $v0, $v0, 0x20
    lui $at, %hi(D_8010BCEC)
    sh $v0, %lo(D_8010BCEC)($at)
.L800B8FE0:
    addu $t2, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BCE8)
    lhu $v1, %lo(D_8010BCE8)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B90B8
     addu $a3, $v0, $a2
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800B901C:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800B90A0
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800B9030:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B9030
     addiu $a3, $a3, 0x10
.L800B90A0:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800B901C
     nop
.L800B90B8:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $v1, %hi(D_8010BD3A)
    lhu $v1, %lo(D_8010BD3A)($v1)
    lui $v0, %hi(D_8010BD3C)
    lhu $v0, %lo(D_8010BD3C)($v0)
    nop
    mult $v1, $v0
    lui $a1, %hi(chosen_fort_side)
    lhu $a1, %lo(chosen_fort_side)($a1)
    ori $a0, $zero, 0x380
    addiu $a1, $a1, 0x2
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    andi $a1, $a1, 0xFFFF
    lui $v1, %hi(D_8010BD38)
    lhu $v1, %lo(D_8010BD38)($v1)
    addiu $a1, $a1, 0xF0
    sll $v1, $v1, 4
    addu $s1, $v1, $v0
    addiu $v0, $v0, 0x69BC
    mflo $s2
    jal GetClut
     addu $s0, $v1, $v0
    addu $v1, $zero, $zero
    blez $s2, .L800B9140
     addu $a0, $v0, $zero
.L800B9124:
    sh $a0, 0xE($s0)
    sh $a0, 0xE($s1)
    addiu $s1, $s1, 0x10
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $s2
    bne $v0, $zero, .L800B9124
     addiu $s0, $s0, 0x10
.L800B9140:
    ori $v0, $zero, 0x38
    lui $at, %hi(D_8010BD3E)
    sh $v0, %lo(D_8010BD3E)($at)
    ori $v0, $zero, 0x20
    lui $a2, %hi(fort_current_buffer)
    lw $a2, %lo(fort_current_buffer)($a2)
    lui $v1, %hi(D_8010BD44)
    lw $v1, %lo(D_8010BD44)($v1)
    lui $a1, %hi(D_8010BD38)
    addiu $a1, $a1, %lo(D_8010BD38)
    lui $at, %hi(D_8010BD40)
    sh $v0, %lo(D_8010BD40)($at)
    beq $v1, $zero, .L800B91A0
     addiu $a0, $a2, 0x70
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x38
    lui $at, %hi(D_8010BD3E)
    sh $v0, %lo(D_8010BD3E)($at)
    lhu $v0, 0x2($v1)
    nop
    addiu $v0, $v0, 0x20
    lui $at, %hi(D_8010BD40)
    sh $v0, %lo(D_8010BD40)($at)
.L800B91A0:
    addu $t2, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BD3C)
    lhu $v1, %lo(D_8010BD3C)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B9278
     addu $a3, $v0, $a2
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800B91DC:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800B9260
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800B91F0:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B91F0
     addiu $a3, $a3, 0x10
.L800B9260:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800B91DC
     nop
.L800B9278:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $v1, %hi(fort_order_count)
    lbu $v1, %lo(fort_order_count)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800B964C
     addu $v0, $zero, $zero
    lui $v0, %hi(fort_order_third)
    lbu $v0, %lo(fort_order_third)($v0)
    lui $v1, %hi(D_8010BD00)
    lhu $v1, %lo(D_8010BD00)($v1)
    sll $a0, $v0, 4
    sll $v1, $v1, 4
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    addu $t0, $v1, $v0
    addiu $v0, $v0, 0x69BC
    addu $v1, $v1, $v0
    lui $v0, %hi(D_8010BD04)
    lhu $v0, %lo(D_8010BD04)($v0)
    lui $t2, %hi(D_8010BD00)
    addiu $t2, $t2, %lo(D_8010BD00)
    beq $v0, $zero, .L800B9348
     addu $t1, $zero, $zero
    addu $t3, $a0, $zero
.L800B92DC:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800B9330
     addu $a0, $zero, $zero
    addu $a3, $t3, $t1
    addiu $a2, $v1, 0xD
    addiu $a1, $t0, 0xD
.L800B92F8:
    addiu $v0, $a0, -0x40
    sb $v0, -0x1($a2)
    sb $v0, -0x1($a1)
    sb $a3, 0x0($a2)
    sb $a3, 0x0($a1)
    addiu $a1, $a1, 0x10
    addiu $t0, $t0, 0x10
    addiu $a2, $a2, 0x10
    lhu $v0, 0x2($t2)
    addiu $a0, $a0, 0x10
    sll $v0, $v0, 4
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800B92F8
     addiu $v1, $v1, 0x10
.L800B9330:
    lhu $v0, 0x4($t2)
    addiu $t1, $t1, 0x10
    sll $v0, $v0, 4
    slt $v0, $t1, $v0
    bne $v0, $zero, .L800B92DC
     nop
.L800B9348:
    ori $v0, $zero, 0x40
    lui $at, %hi(D_8010BD06)
    sh $v0, %lo(D_8010BD06)($at)
    ori $v0, $zero, 0x30
    lui $a2, %hi(fort_current_buffer)
    lw $a2, %lo(fort_current_buffer)($a2)
    lui $v1, %hi(D_8010BD0C)
    lw $v1, %lo(D_8010BD0C)($v1)
    lui $a1, %hi(D_8010BD00)
    addiu $a1, $a1, %lo(D_8010BD00)
    lui $at, %hi(D_8010BD08)
    sh $v0, %lo(D_8010BD08)($at)
    beq $v1, $zero, .L800B93A8
     addiu $a0, $a2, 0x70
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x40
    lui $at, %hi(D_8010BD06)
    sh $v0, %lo(D_8010BD06)($at)
    lhu $v0, 0x2($v1)
    nop
    addiu $v0, $v0, 0x30
    lui $at, %hi(D_8010BD08)
    sh $v0, %lo(D_8010BD08)($at)
.L800B93A8:
    addu $t2, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BD04)
    lhu $v1, %lo(D_8010BD04)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B9480
     addu $a3, $v0, $a2
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800B93E4:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800B9468
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800B93F8:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B93F8
     addiu $a3, $a3, 0x10
.L800B9468:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800B93E4
     nop
.L800B9480:
    jal AddPrim
     addiu $a1, $a1, 0x10
    lui $v1, %hi(D_8010BD56)
    lhu $v1, %lo(D_8010BD56)($v1)
    lui $v0, %hi(D_8010BD58)
    lhu $v0, %lo(D_8010BD58)($v0)
    nop
    mult $v1, $v0
    lui $a1, %hi(chosen_fort_side)
    lhu $a1, %lo(chosen_fort_side)($a1)
    ori $a0, $zero, 0x380
    addiu $a1, $a1, 0x2
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    andi $a1, $a1, 0xFFFF
    lui $v1, %hi(D_8010BD54)
    lhu $v1, %lo(D_8010BD54)($v1)
    addiu $a1, $a1, 0xF0
    sll $v1, $v1, 4
    addu $s1, $v1, $v0
    addiu $v0, $v0, 0x69BC
    mflo $s2
    jal GetClut
     addu $s0, $v1, $v0
    addu $v1, $zero, $zero
    blez $s2, .L800B9508
     addu $a0, $v0, $zero
.L800B94EC:
    sh $a0, 0xE($s0)
    sh $a0, 0xE($s1)
    addiu $s1, $s1, 0x10
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $s2
    bne $v0, $zero, .L800B94EC
     addiu $s0, $s0, 0x10
.L800B9508:
    ori $v0, $zero, 0x38
    lui $at, %hi(D_8010BD5A)
    sh $v0, %lo(D_8010BD5A)($at)
    ori $v0, $zero, 0x30
    lui $a2, %hi(fort_current_buffer)
    lw $a2, %lo(fort_current_buffer)($a2)
    lui $v1, %hi(D_8010BD60)
    lw $v1, %lo(D_8010BD60)($v1)
    lui $a1, %hi(D_8010BD54)
    addiu $a1, $a1, %lo(D_8010BD54)
    lui $at, %hi(D_8010BD5C)
    sh $v0, %lo(D_8010BD5C)($at)
    beq $v1, $zero, .L800B9568
     addiu $a0, $a2, 0x70
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x38
    lui $at, %hi(D_8010BD5A)
    sh $v0, %lo(D_8010BD5A)($at)
    lhu $v0, 0x2($v1)
    nop
    addiu $v0, $v0, 0x30
    lui $at, %hi(D_8010BD5C)
    sh $v0, %lo(D_8010BD5C)($at)
.L800B9568:
    addu $t2, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BD58)
    lhu $v1, %lo(D_8010BD58)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B9640
     addu $a3, $v0, $a2
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800B95A4:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800B9628
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800B95B8:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B95B8
     addiu $a3, $a3, 0x10
.L800B9628:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800B95A4
     nop
.L800B9640:
    jal AddPrim
     addiu $a1, $a1, 0x10
    addu $v0, $zero, $zero
.L800B964C:
    lw $ra, 0xD4($sp)
    lw $s2, 0xD0($sp)
    lw $s1, 0xCC($sp)
    lw $s0, 0xC8($sp)
    addiu $sp, $sp, 0xD8
    jr $ra
     nop
