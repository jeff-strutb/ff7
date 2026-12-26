# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A1F9C SeaGroundDraw
# WHAT IT DOES: Draws the ground of the sea around the player.
# HOW: Only the cells in a rectangle ahead of the player are gone through, and of those only the ones that are not
#      at their usual height. The first pass draws their tops. The second draws the walls toward those of the four
#      cells beside them that lie deeper, in pieces of 64. A piece is lit by the player's light: the share follows
#      from the angle to the light's direction and from the distance, and what lies out of its range is left out.
# Entry: the camera's matrix is set; the cells, the light. Exit: the packet after the last one.
.section .text.SeaGroundDraw, "ax", @progbits
.globl SeaGroundDraw
SeaGroundDraw:
    addiu $sp, $sp, -0x10
    lui $t3, %hi(D_1F8000EA)
    addu $t6, $zero, $zero
    lui $t5, %hi(sea_ground_colours)
    addiu $t5, $t5, %lo(sea_ground_colours)
    lui $t4, %hi(D_1F800004)
    lui $a0, %hi(sub_draw_buffer)
    lh $a0, %lo(sub_draw_buffer)($a0)
    lui $a1, %hi(D_800AD474)
    lw $a1, %lo(D_800AD474)($a1)
    lui $a2, %hi(D_800AD478)
    lw $a2, %lo(D_800AD478)($a2)
    lui $a3, %hi(D_800AD47C)
    lw $a3, %lo(D_800AD47C)($a3)
    lui $t0, %hi(D_800AD480)
    lw $t0, %lo(D_800AD480)($t0)
    lui $t1, %hi(D_800AD484)
    lw $t1, %lo(D_800AD484)($t1)
    lui $t2, %hi(D_800AD488)
    lw $t2, %lo(D_800AD488)($t2)
    lui $v0, 0x2A00
    sw $s3, 0xC($sp)
    sw $s2, 0x8($sp)
    sw $s1, 0x4($sp)
    sw $s0, 0x0($sp)
    lui $at, %hi(D_1F80008C)
    sw $v0, %lo(D_1F80008C)($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lui $a0, %hi(sea_ground_packets)
    addiu $a0, $a0, %lo(sea_ground_packets)
    sll $v0, $v1, 16
    addu $t7, $v0, $a0
    lui $v0, %hi(sub_order_tables)
    addiu $v0, $v0, %lo(sub_order_tables)
    sll $v1, $v1, 11
    lui $a0, %hi(sub_light)
    lw $a0, %lo(sub_light)($a0)
    addu $v1, $v1, $v0
    lui $at, %hi(D_1F8000DC)
    sw $v1, %lo(D_1F8000DC)($at)
    lui $at, %hi(D_1F8000B4)
    sw $a1, %lo(D_1F8000B4)($at)
    lui $at, %hi(D_1F8000B8)
    sw $a2, %lo(D_1F8000B8)($at)
    lui $at, %hi(D_1F8000BC)
    sw $a3, %lo(D_1F8000BC)($at)
    lui $at, %hi(D_1F8000C0)
    sw $t0, %lo(D_1F8000C0)($at)
    lui $at, %hi(D_1F8000C4)
    sw $t1, %lo(D_1F8000C4)($at)
    lui $at, %hi(D_1F8000C8)
    sw $t2, %lo(D_1F8000C8)($at)
    lui $at, %hi(D_1F8000B0)
    sw $a0, %lo(D_1F8000B0)($at)
.L800A2078:
    lw $v0, 0x0($t5)
    addiu $t5, $t5, 0x4
    addiu $t6, $t6, 0x1
    sw $v0, %lo(D_1F800104)($t4)
    slti $v0, $t6, 0x11
    bne $v0, $zero, .L800A2078
     addiu $t4, $t4, %lo(D_1F800004)
    lui $v0, 0x1000
    sw $v0, %lo(D_1F800090)($t3)
    sw $zero, %lo(D_1F800094)($t3)
    lui $v1, %hi(D_800AE95C)
    lh $v1, %lo(D_800AE95C)($v1)
    ori $v0, $zero, 0x800
    subu $v0, $v0, $v1
    bgez $v0, .L800A20BC
     nop
    addiu $v0, $v0, 0x3F
.L800A20BC:
    lui $v1, %hi(D_800AE958)
    lh $v1, %lo(D_800AE958)($v1)
    nop
    addiu $a0, $v1, 0x800
    bgez $a0, .L800A20D8
     sra $a1, $v0, 6
    addiu $a0, $v1, 0x83F
.L800A20D8:
    lui $v0, %hi(sea_last_row)
    lhu $v0, %lo(sea_last_row)($v0)
    sra $a0, $a0, 6
    addu $v0, $a1, $v0
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x40
    bne $v0, $zero, .L800A2108
     sh $v1, %lo(D_1F8000E8)($t3)
    ori $v0, $zero, 0x3F
    sh $v0, %lo(D_1F8000E8)($t3)
.L800A2108:
    lhu $v0, %lo(D_1F8000E8)($t3)
    nop
    sll $v0, $v0, 16
    bgez $v0, .L800A2120
     nop
    sh $zero, %lo(D_1F8000E8)($t3)
.L800A2120:
    lui $v0, %hi(sea_first_row)
    lhu $v0, %lo(sea_first_row)($v0)
    nop
    addu $v0, $a1, $v0
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x40
    bne $v0, $zero, .L800A2150
     sh $v1, %lo(D_1F8000EA)($t3)
    ori $v0, $zero, 0x3F
    sh $v0, %lo(D_1F8000EA)($t3)
.L800A2150:
    lhu $v0, %lo(D_1F8000EA)($t3)
    nop
    sll $v0, $v0, 16
    bgez $v0, .L800A2168
     nop
    sh $zero, %lo(D_1F8000EA)($t3)
.L800A2168:
    lui $v0, %hi(sea_last_column)
    lhu $v0, %lo(sea_last_column)($v0)
    nop
    addu $v0, $a0, $v0
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x40
    bne $v0, $zero, .L800A2198
     sh $v1, %lo(D_1F8000E4)($t3)
    ori $v0, $zero, 0x3F
    sh $v0, %lo(D_1F8000E4)($t3)
.L800A2198:
    lhu $v0, %lo(D_1F8000E4)($t3)
    nop
    sll $v0, $v0, 16
    bgez $v0, .L800A21B0
     nop
    sh $zero, %lo(D_1F8000E4)($t3)
.L800A21B0:
    lui $v0, %hi(sea_first_column)
    lhu $v0, %lo(sea_first_column)($v0)
    nop
    addu $v0, $a0, $v0
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x40
    bne $v0, $zero, .L800A21E0
     sh $v1, %lo(D_1F8000E6)($t3)
    ori $v0, $zero, 0x3F
    sh $v0, %lo(D_1F8000E6)($t3)
.L800A21E0:
    lhu $v0, %lo(D_1F8000E6)($t3)
    nop
    sll $v0, $v0, 16
    bgez $v0, .L800A21F8
     addu $v1, $zero, $zero
    sh $zero, %lo(D_1F8000E6)($t3)
.L800A21F8:
    addu $v0, $zero, $zero
    .word 0x48C26800         # ctc2 $v0, $13
    .word 0x48C27000         # ctc2 $v0, $14
    .word 0x48C37800         # ctc2 $v1, $15
    lhu $v1, %lo(D_1F8000E8)($t3)
    lhu $v0, %lo(D_1F8000EA)($t3)
    sll $v1, $v1, 16
    sra $t8, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $t8, $v0
    bne $v0, $zero, .L800A2690
     nop
    lui $t5, %hi(sea_cells)
    addiu $t5, $t5, %lo(sea_cells)
    addiu $t4, $t3, %lo(D_1F8000B8)
    sll $t2, $t8, 6
.L800A223C:
    ori $v0, $zero, 0x800
    subu $v0, $v0, $t2
    addiu $a0, $v0, -0x40
    lhu $v1, %lo(D_1F8000E4)($t3)
    sh $v0, %lo(D_1F800004)($t3)
    sh $v0, %lo(D_1F80000C)($t3)
    lhu $v0, %lo(D_1F8000E6)($t3)
    sh $a0, %lo(D_1F800014)($t3)
    sh $a0, %lo(D_1F80001C)($t3)
    sll $v1, $v1, 16
    j .L800A2660
     sra $t6, $v1, 16
.L800A226C:
    sll $v0, $v0, 4
    addu $a0, $v0, $t5
    lhu $v1, 0x0($a0)
    nop
    sh $v1, 0xCC($t3)
    lhu $v0, 0xE($a0)
    nop
    beq $v1, $v0, .L800A2658
     nop
    lhu $v0, 0xC($a0)
    nop
    bgez $v0, .L800A22A4
     nop
    addiu $v0, $v0, 0x3F
.L800A22A4:
    sra $v0, $v0, 6
    sll $v0, $v0, 2
    addu $v0, $v0, $t3
    lw $v1, 0x8C($t3)
    lw $v0, 0x104($v0)
    nop
    or $v1, $v1, $v0
    mtc2 $v1, $6
    sll $v0, $t6, 6
    addiu $v1, $v0, -0x800
    lhu $a0, 0xCC($t3)
    addiu $v0, $v0, -0x7C0
    sh $v1, 0x0($t3)
    sh $v1, 0x10($t3)
    sh $v0, 0x8($t3)
    sh $v0, 0x18($t3)
    sh $a0, 0x2($t3)
    sh $a0, 0xA($t3)
    sh $a0, 0x12($t3)
    sh $a0, 0x1A($t3)
    lh $a2, 0x0($t3)
    lh $t0, 0x2($t3)
    lh $a3, 0x4($t3)
    lhu $v0, 0xB0($t3)
    lhu $v1, 0xB2($t3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $a2, $a2, $v0
    addiu $a2, $a2, 0x20
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lhu $v0, 0xB4($t3)
    subu $t0, $t0, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $a3, $a3, $v0
    addiu $a3, $a3, -0x20
    mtc2 $a2, $9
    mtc2 $t0, $10
    mtc2 $a3, $11
    nop
    nop
    .word 0x4AA00428         # cop2 0x0A00428
    nop
    mfc2 $a1, $25
    mfc2 $t1, $26
    mfc2 $a0, $27
    addu $a1, $a1, $t1
    addu $a1, $a1, $a0
    mtc2 $a1, $30
    mtc2 $a2, $9
    mtc2 $t0, $10
    mtc2 $a3, $11
    mfc2 $a0, $31
    nop
    sra $v0, $a0, 1
    sll $a0, $v0, 1
    ori $v0, $zero, 0x1F
    subu $v0, $v0, $a0
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $t1, $v0, 1
    ori $v0, $zero, 0x20
    bne $a0, $v0, .L800A23AC
     slti $v0, $a0, 0x18
    addu $a1, $zero, $zero
.L800A23AC:
    beq $v0, $zero, .L800A23C0
     ori $v0, $zero, 0x18
    subu $v0, $v0, $a0
    j .L800A23C8
     srav $a1, $a1, $v0
.L800A23C0:
    addiu $v0, $a0, -0x18
    sllv $a1, $a1, $v0
.L800A23C8:
    sll $v1, $a1, 1
    lui $at, %hi(D_800AD58C)
    addiu $at, $at, %lo(D_800AD58C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    mtc2 $v0, $8
    lui $at, %hi(sub_view_length)
    addiu $at, $at, %lo(sub_view_length)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    sllv $v0, $v0, $t1
    sra $a1, $v0, 12
    lw $v0, 0xC4($t3)
    addu $v1, $a1, $zero
    sw $a1, 0xF4($t3)
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A2658
     addu $a1, $t1, $zero
    .word 0x4B90003D         # cop2 0x190003D
    lwc2 $0, 0x0($t3)
    lwc2 $1, 0x4($t3)
    lwc2 $2, 0x8($t3)
    lwc2 $3, 0xC($t3)
    lwc2 $4, 0x10($t3)
    lwc2 $5, 0x14($t3)
    mfc2 $a2, $25
    mfc2 $t0, $26
    mfc2 $a3, $27
    .word 0x4A280030         # cop2 0x0280030
    srav $v0, $a2, $a1
    andi $a2, $v0, 0xFFFF
    srav $v0, $t0, $a1
    sll $v0, $v0, 16
    or $a2, $a2, $v0
    srav $v0, $a3, $a1
    andi $a3, $v0, 0xFFFF
    .word 0x48C64000         # ctc2 $a2, $8
    .word 0x48C74800         # ctc2 $a3, $9
    .word 0x4842F800         # cfc2 $v0, $31
    swc2 $12, 0x8($t7)
    swc2 $13, 0xC($t7)
    swc2 $14, 0x10($t7)
    .word 0x4B400006         # cop2 0x1400006
    bltz $v0, .L800A2658
     nop
    lwc2 $0, 0x18($t3)
    lwc2 $1, 0x1C($t3)
    lwc2 $2, 0x0($t4)
    lwc2 $3, 0x4($t4)
    mfc2 $v0, $24
    nop
    .word 0x4A180001         # cop2 0x0180001
    blez $v0, .L800A2658
     nop
    .word 0x48C08000         # ctc2 $zero, $16
    .word 0x48C08800         # ctc2 $zero, $17
    .word 0x48C09800         # ctc2 $zero, $19
    .word 0x4842F800         # cfc2 $v0, $31
    swc2 $14, 0x14($t7)
    bltz $v0, .L800A2658
     nop
    .word 0x4B68002E         # cop2 0x168002E
    lwc2 $0, 0x90($t3)
    lwc2 $1, 0x94($t3)
    mfc2 $v0, $7
    swc2 $7, 0x88($t3)
    slti $v0, $v0, 0x600
    beq $v0, $zero, .L800A2658
     nop
    .word 0x4A4AE012         # cop2 0x04AE012
    addu $a0, $zero, $zero
    lbu $v0, 0xC0($t3)
    lbu $v1, 0xC2($t3)
    andi $t0, $v0, 0xFF
    lbu $v0, 0xC1($t3)
    andi $a3, $v1, 0xFF
    andi $a2, $v0, 0xFF
    mfc2 $v1, $25
    lw $a1, 0xC8($t3)
    nop
    slt $v0, $v1, $a1
    bne $v0, $zero, .L800A25BC
     subu $v1, $v1, $a1
    sll $v1, $v1, 7
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a1
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A2538
     nop
    break 7
.L800A2538:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A2550
     lui $at, 0x8000
    bne $v1, $at, .L800A2550
     nop
    break 6
.L800A2550:
    mflo $a0
    nop
    slti $v0, $a0, 0x81
    bne $v0, $zero, .L800A256C
     sll $a0, $a0, 1
    ori $a0, $zero, 0x80
    sll $a0, $a0, 1
.L800A256C:
    lw $v1, 0xC4($t3)
    lw $v0, 0xF4($t3)
    lui $at, %hi(sub_light_shares)
    addiu $at, $at, %lo(sub_light_shares)
    addu $at, $at, $a0
    lh $a0, 0x0($at)
    subu $v0, $v1, $v0
    mult $a0, $v0
    mflo $v0
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A25A0
     nop
    break 7
.L800A25A0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A25B8
     lui $at, 0x8000
    bne $v0, $at, .L800A25B8
     nop
    break 6
.L800A25B8:
    mflo $a0
.L800A25BC:
    nop
    blez $a0, .L800A2610
     nop
    mtc2 $t0, $9
    mtc2 $a2, $10
    mtc2 $a3, $11
    mtc2 $a0, $8
    nop
    nop
    .word 0x4B90003D         # cop2 0x190003D
    nop
    mfc2 $t0, $25
    mfc2 $a2, $26
    mfc2 $a3, $27
    sra $t0, $t0, 8
    sra $a2, $a2, 8
    sll $a2, $a2, 16
    sra $a3, $a3, 8
    .word 0x48C88000         # ctc2 $t0, $16
    .word 0x48C68800         # ctc2 $a2, $17
    .word 0x48C79800         # ctc2 $a3, $19
.L800A2610:
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    lw $v0, 0x88($t3)
    lw $a0, 0xDC($t3)
    sll $v0, $v0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    lui $v1, 0x500
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $v1
    sw $v0, 0x0($t7)
    sll $v0, $t7, 8
    addiu $t7, $t7, 0x18
    srl $v0, $v0, 8
    sw $v0, 0x0($a0)
    swc2 $22, -0x14($t7)
.L800A2658:
    lhu $v0, 0xE6($t3)
    addiu $t6, $t6, -0x1
.L800A2660:
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $t6, $v0
    beq $v0, $zero, .L800A226C
     addu $v0, $t2, $t6
    lhu $v0, %lo(D_1F8000EA)($t3)
    addiu $t8, $t8, -0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $t8, $v0
    beq $v0, $zero, .L800A223C
     addiu $t2, $t2, -0x40
.L800A2690:
    lhu $v1, %lo(D_1F8000E8)($t3)
    lhu $v0, %lo(D_1F8000EA)($t3)
    sll $v1, $v1, 16
    sra $t8, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $t8, $v0
    bne $v0, $zero, .L800A2E5C
     sll $a0, $t8, 6
    ori $t9, $zero, 0x1
    ori $s1, $zero, 0x1000
    addiu $s0, $t3, %lo(D_1F8000B8)
.L800A26C0:
    ori $v0, $zero, 0x800
    lhu $v1, %lo(D_1F8000E4)($t3)
    subu $v0, $v0, $a0
    sh $v0, %lo(D_1F8000AE)($t3)
    lhu $v0, %lo(D_1F8000E6)($t3)
    sll $v1, $v1, 16
    sra $t6, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $t6, $v0
    bne $v0, $zero, .L800A2E40
     nop
    addu $s2, $zero, $zero
.L800A26F4:
    lui $v1, %hi(sea_cells)
    addiu $v1, $v1, %lo(sea_cells)
    sll $v0, $t8, 6
    addu $v0, $v0, $t6
    sll $v0, $v0, 4
    addu $a0, $v0, $v1
    lw $v0, 0x0($a0)
    nop
    sw $v0, %lo(D_1F8000CC)($t3)
    lw $v0, 0x4($a0)
    nop
    sw $v0, %lo(D_1F8000D0)($t3)
    lw $v0, 0x8($a0)
    nop
    sw $v0, %lo(D_1F8000D4)($t3)
    lhu $v1, 0x0($a0)
    nop
    sh $v1, %lo(D_1F8000CC)($t3)
    lhu $v0, 0xE($a0)
    nop
    beq $v1, $v0, .L800A2E24
     nop
    lhu $v0, 0xC($a0)
    lw $v1, %lo(D_1F80008C)($t3)
    srl $v0, $v0, 6
    sll $v0, $v0, 2
    addu $v0, $v0, $t3
    lw $v0, 0x104($v0)
    nop
    or $v0, $v1, $v0
    mtc2 $v0, $6
    .word 0x48D26800         # ctc2 $s2, $13
    .word 0x48D27000         # ctc2 $s2, $14
    .word 0x48D27800         # ctc2 $s2, $15
    sll $v0, $t6, 6
    addiu $v0, $v0, -0x800
    sh $v0, %lo(D_1F8000AC)($t3)
    sw $zero, %lo(D_1F8000FC)($t3)
.L800A278C:
    lw $v1, %lo(D_1F8000FC)($t3)
    sw $zero, %lo(D_1F800100)($t3)
    addiu $v0, $v1, 0x1
    beq $v1, $t9, .L800A281C
     sw $v0, %lo(D_1F8000FC)($t3)
    beq $v1, $zero, .L800A27C0
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A2874
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800A28CC
     nop
    j .L800A2924
     nop
.L800A27C0:
    lhu $v1, %lo(D_1F8000CE)($t3)
    lhu $v0, %lo(D_1F8000CC)($t3)
    nop
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800A2924
     nop
    lhu $v0, %lo(D_1F8000AC)($t3)
    sh $v1, %lo(D_1F8000D6)($t3)
    lhu $v1, %lo(D_1F8000AE)($t3)
    sw $zero, %lo(D_1F800090)($t3)
    sw $s1, %lo(D_1F800094)($t3)
    sw $t9, %lo(D_1F800100)($t3)
    addiu $a0, $v0, 0x40
    addiu $v1, $v1, -0x40
    sh $v0, %lo(D_1F800000)($t3)
    sh $v0, %lo(D_1F800010)($t3)
    sh $a0, %lo(D_1F800008)($t3)
    sh $a0, %lo(D_1F800018)($t3)
    sh $v1, %lo(D_1F800004)($t3)
    sh $v1, %lo(D_1F80000C)($t3)
    sh $v1, %lo(D_1F800014)($t3)
    j .L800A2924
     sh $v1, %lo(D_1F80001C)($t3)
.L800A281C:
    lhu $v1, %lo(D_1F8000D4)($t3)
    lhu $v0, %lo(D_1F8000CC)($t3)
    nop
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800A2924
     ori $v0, $zero, 0xF000
    sw $v0, %lo(D_1F800094)($t3)
    lhu $v0, %lo(D_1F8000AC)($t3)
    lhu $a0, %lo(D_1F8000AE)($t3)
    sh $v1, %lo(D_1F8000D6)($t3)
    sw $zero, %lo(D_1F800090)($t3)
    sw $t9, %lo(D_1F800100)($t3)
    addiu $v1, $v0, 0x40
    sh $v0, %lo(D_1F800008)($t3)
    sh $v0, %lo(D_1F800018)($t3)
    sh $v1, %lo(D_1F800000)($t3)
    sh $v1, %lo(D_1F800010)($t3)
    sh $a0, %lo(D_1F800004)($t3)
    sh $a0, %lo(D_1F80000C)($t3)
    sh $a0, %lo(D_1F800014)($t3)
    j .L800A2924
     sh $a0, %lo(D_1F80001C)($t3)
.L800A2874:
    lhu $v1, %lo(D_1F8000D0)($t3)
    lhu $v0, %lo(D_1F8000CC)($t3)
    nop
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800A2924
     nop
    lhu $v0, %lo(D_1F8000AE)($t3)
    sh $v1, %lo(D_1F8000D6)($t3)
    lhu $v1, %lo(D_1F8000AC)($t3)
    sw $s1, %lo(D_1F800090)($t3)
    sw $zero, %lo(D_1F800094)($t3)
    sw $t9, %lo(D_1F800100)($t3)
    addiu $a0, $v0, -0x40
    sh $v1, %lo(D_1F800000)($t3)
    sh $v1, %lo(D_1F800008)($t3)
    sh $v1, %lo(D_1F800010)($t3)
    sh $v1, %lo(D_1F800018)($t3)
    sh $v0, %lo(D_1F800004)($t3)
    sh $v0, %lo(D_1F800014)($t3)
    sh $a0, %lo(D_1F80000C)($t3)
    j .L800A2924
     sh $a0, %lo(D_1F80001C)($t3)
.L800A28CC:
    lhu $v1, %lo(D_1F8000D2)($t3)
    lhu $v0, %lo(D_1F8000CC)($t3)
    nop
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800A2924
     ori $v0, $zero, 0xF000
    sw $v0, %lo(D_1F800090)($t3)
    lhu $v0, %lo(D_1F8000AC)($t3)
    sh $v1, %lo(D_1F8000D6)($t3)
    lhu $v1, %lo(D_1F8000AE)($t3)
    sw $zero, %lo(D_1F800094)($t3)
    sw $t9, %lo(D_1F800100)($t3)
    addiu $v0, $v0, 0x40
    addiu $a0, $v1, -0x40
    sh $v0, %lo(D_1F800000)($t3)
    sh $v0, %lo(D_1F800008)($t3)
    sh $v0, %lo(D_1F800010)($t3)
    sh $v0, %lo(D_1F800018)($t3)
    sh $v1, %lo(D_1F80000C)($t3)
    sh $v1, %lo(D_1F80001C)($t3)
    sh $a0, %lo(D_1F800004)($t3)
    sh $a0, %lo(D_1F800014)($t3)
.L800A2924:
    lw $v0, %lo(D_1F800100)($t3)
    nop
    beq $v0, $zero, .L800A2E10
     nop
    lhu $v0, %lo(D_1F8000CC)($t3)
    nop
    andi $t2, $v0, 0xFFFF
    addu $a0, $t2, $zero
    sh $a0, %lo(D_1F800002)($t3)
    sh $a0, %lo(D_1F80000A)($t3)
    lwc2 $0, %lo(D_1F800000)($t3)
    lwc2 $1, %lo(D_1F800004)($t3)
    lwc2 $2, %lo(D_1F800008)($t3)
    lwc2 $3, %lo(D_1F80000C)($t3)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    andi $v1, $t2, 0x3F
    ori $v0, $zero, 0x40
    subu $t4, $v0, $v1
    lhu $v1, %lo(D_1F8000D6)($t3)
    addu $v0, $t2, $t4
    andi $v1, $v1, 0xFFFF
    sltu $v0, $v1, $v0
    beq $v0, $zero, .L800A2994
     addu $v0, $t2, $t4
    subu $t4, $v1, $t2
    addu $v0, $t2, $t4
.L800A2994:
    sh $a0, %lo(D_1F800012)($t3)
    sh $v0, %lo(D_1F800002)($t3)
    sh $v0, %lo(D_1F80000A)($t3)
    swc2 $12, %lo(D_1F800040)($t3)
    swc2 $13, %lo(D_1F800044)($t3)
    swc2 $17, %lo(D_1F800060)($t3)
    swc2 $18, %lo(D_1F800064)($t3)
    addiu $t5, $t7, 0x14
.L800A29B4:
    lh $a3, %lo(D_1F800000)($t3)
    lh $a0, %lo(D_1F800008)($t3)
    lh $t0, %lo(D_1F800002)($t3)
    addu $a3, $a3, $a0
    lh $a0, %lo(D_1F800012)($t3)
    srl $v0, $a3, 31
    addu $v0, $a3, $v0
    sra $a3, $v0, 1
    lh $a2, %lo(D_1F800004)($t3)
    addu $t0, $t0, $a0
    lh $a0, %lo(D_1F80000C)($t3)
    srl $v0, $t0, 31
    addu $v0, $t0, $v0
    sra $t0, $v0, 1
    addu $a2, $a2, $a0
    srl $v0, $a2, 31
    addu $v0, $a2, $v0
    sra $a2, $v0, 1
    lhu $v1, %lo(D_1F8000B0)($t3)
    lhu $a0, %lo(D_1F8000B2)($t3)
    lhu $v0, %lo(D_1F8000B4)($t3)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    subu $a3, $a3, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    subu $t0, $t0, $a0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $a2, $a2, $v0
    mtc2 $a3, $9
    mtc2 $t0, $10
    mtc2 $a2, $11
    lwc2 $0, %lo(D_1F800000)($t3)
    lwc2 $1, %lo(D_1F800004)($t3)
    .word 0x4AA00428         # cop2 0x0A00428
    lwc2 $2, %lo(D_1F800008)($t3)
    lwc2 $3, %lo(D_1F80000C)($t3)
    lwc2 $4, %lo(D_1F800008)($t3)
    lwc2 $5, %lo(D_1F80000C)($t3)
    nop
    mfc2 $a0, $25
    mfc2 $t1, $26
    mfc2 $a1, $27
    addu $a0, $a0, $t1
    addu $a0, $a0, $a1
    mtc2 $a0, $30
    mtc2 $a3, $9
    mtc2 $t0, $10
    mtc2 $a2, $11
    mfc2 $a1, $31
    nop
    sra $v0, $a1, 1
    sll $a1, $v0, 1
    ori $v0, $zero, 0x1F
    subu $v0, $v0, $a1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $t1, $v0, 1
    ori $v0, $zero, 0x20
    bne $a1, $v0, .L800A2AB0
     slti $v0, $a1, 0x18
    addu $a0, $zero, $zero
.L800A2AB0:
    beq $v0, $zero, .L800A2AC4
     ori $v0, $zero, 0x18
    subu $v0, $v0, $a1
    j .L800A2ACC
     srav $a0, $a0, $v0
.L800A2AC4:
    addiu $v0, $a1, -0x18
    sllv $a0, $a0, $v0
.L800A2ACC:
    sll $v1, $a0, 1
    lui $at, %hi(D_800AD58C)
    addiu $at, $at, %lo(D_800AD58C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    mtc2 $v0, $8
    nop
    nop
    .word 0x4B90003D         # cop2 0x190003D
    lui $at, %hi(sub_view_length)
    addiu $at, $at, %lo(sub_view_length)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lw $v1, %lo(D_1F8000C4)($t3)
    sllv $v0, $v0, $t1
    sra $a0, $v0, 12
    slt $v1, $v1, $a0
    beq $v1, $zero, .L800A2B3C
     sw $a0, %lo(D_1F8000F4)($t3)
    lhu $v0, %lo(D_1F8000D6)($t3)
    addu $t2, $t2, $t4
    subu $t4, $v0, $t2
    sltiu $v0, $t4, 0x41
    bne $v0, $zero, .L800A2DFC
     nop
    j .L800A2DFC
     ori $t4, $zero, 0x40
.L800A2B3C:
    mfc2 $a3, $25
    mfc2 $t0, $26
    mfc2 $a2, $27
    .word 0x4A280030         # cop2 0x0280030
    srav $v0, $a3, $t1
    andi $a3, $v0, 0xFFFF
    srav $v0, $t0, $t1
    sll $v0, $v0, 16
    or $a3, $a3, $v0
    srav $v0, $a2, $t1
    andi $a2, $v0, 0xFFFF
    .word 0x48C74000         # ctc2 $a3, $8
    .word 0x48C64800         # ctc2 $a2, $9
    addu $t2, $t2, $t4
    lw $a1, %lo(D_1F800060)($t3)
    lhu $v0, %lo(D_1F8000D6)($t3)
    lw $a2, %lo(D_1F800064)($t3)
    subu $t4, $v0, $t2
    sltiu $v0, $t4, 0x41
    bne $v0, $zero, .L800A2B98
     addu $v0, $t2, $t4
    ori $t4, $zero, 0x40
    addu $v0, $t2, $t4
.L800A2B98:
    sh $t2, %lo(D_1F800012)($t3)
    sh $v0, %lo(D_1F800002)($t3)
    sh $v0, %lo(D_1F80000A)($t3)
    .word 0x4844F800         # cfc2 $a0, $31
    swc2 $12, %lo(D_1F800048)($t3)
    swc2 $13, %lo(D_1F80004C)($t3)
    mtc2 $a1, $16
    mtc2 $a2, $19
    swc2 $17, %lo(D_1F800060)($t3)
    swc2 $18, %lo(D_1F800064)($t3)
    .word 0x4B68002E         # cop2 0x168002E
    lw $v0, %lo(D_1F800048)($t3)
    lw $a1, %lo(D_1F800040)($t3)
    lw $a2, %lo(D_1F800044)($t3)
    lw $v1, %lo(D_1F80004C)($t3)
    sw $v0, %lo(D_1F800040)($t3)
    bltz $a0, .L800A2DFC
     sw $v1, %lo(D_1F800044)($t3)
    nop
    mtc2 $a1, $14
    mfc2 $a0, $7
    nop
    slti $v0, $a0, 0x600
    beq $v0, $zero, .L800A2DFC
     nop
    sw $a0, %lo(D_1F800088)($t3)
    .word 0x4B400006         # cop2 0x1400006
    sw $a1, -0xC($t5)
    sw $a2, -0x8($t5)
    lw $v0, %lo(D_1F800048)($t3)
    nop
    sw $v0, -0x4($t5)
    lw $v0, %lo(D_1F80004C)($t3)
    nop
    sw $v0, 0x0($t5)
    swc2 $24, %lo(D_1F800080)($t3)
    mtc2 $a2, $15
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    nop
    lwc2 $2, 0x0($s0)
    lwc2 $3, 0x4($s0)
    mfc2 $v1, $24
    nop
    lw $v0, %lo(D_1F800080)($t3)
    nop
    bltz $v0, .L800A2C64
     nop
    blez $v1, .L800A2DFC
     nop
.L800A2C64:
    addu $a0, $zero, $zero
    nop
    nop
    .word 0x4A4AE012         # cop2 0x04AE012
    lbu $v0, %lo(D_1F8000C0)($t3)
    lbu $v1, %lo(D_1F8000C2)($t3)
    andi $t0, $v0, 0xFF
    lbu $v0, %lo(D_1F8000C1)($t3)
    andi $a3, $v1, 0xFF
    andi $a2, $v0, 0xFF
    lwc2 $0, %lo(D_1F800090)($t3)
    lwc2 $1, %lo(D_1F800094)($t3)
    .word 0x48C08000         # ctc2 $zero, $16
    .word 0x48C08800         # ctc2 $zero, $17
    .word 0x48C09800         # ctc2 $zero, $19
    mfc2 $v1, $25
    lw $a1, %lo(D_1F8000C8)($t3)
    nop
    slt $v0, $v1, $a1
    bne $v0, $zero, .L800A2D60
     subu $v1, $v1, $a1
    sll $v1, $v1, 7
    subu $v0, $s1, $a1
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A2CD0
     nop
    break 7
.L800A2CD0:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A2CE8
     lui $at, 0x8000
    bne $v1, $at, .L800A2CE8
     nop
    break 6
.L800A2CE8:
    mflo $a0
    nop
    slti $v0, $a0, 0x81
    bne $v0, $zero, .L800A2D04
     sll $a0, $a0, 1
    ori $a0, $zero, 0x80
    sll $a0, $a0, 1
.L800A2D04:
    lui $v0, %hi(D_800AD484)
    lw $v0, %lo(D_800AD484)($v0)
    lw $v1, %lo(D_1F8000F4)($t3)
    lui $at, %hi(sub_light_shares)
    addiu $at, $at, %lo(sub_light_shares)
    addu $at, $at, $a0
    lh $a0, 0x0($at)
    subu $v0, $v0, $v1
    mult $a0, $v0
    mflo $v1
    lw $v0, %lo(D_1F8000C4)($t3)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A2D44
     nop
    break 7
.L800A2D44:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A2D5C
     lui $at, 0x8000
    bne $v1, $at, .L800A2D5C
     nop
    break 6
.L800A2D5C:
    mflo $a0
.L800A2D60:
    nop
    blez $a0, .L800A2DB0
     nop
    mtc2 $t0, $9
    mtc2 $a2, $10
    mtc2 $a3, $11
    mtc2 $a0, $8
    nop
    nop
    .word 0x4B90003D         # cop2 0x190003D
    mfc2 $t0, $25
    mfc2 $a2, $26
    mfc2 $a3, $27
    sra $t0, $t0, 8
    sra $a2, $a2, 8
    sll $a2, $a2, 16
    sra $a3, $a3, 8
    .word 0x48C88000         # ctc2 $t0, $16
    .word 0x48C68800         # ctc2 $a2, $17
    .word 0x48C79800         # ctc2 $a3, $19
.L800A2DB0:
    nop
    nop
    .word 0x4B08041B         # cop2 0x108041B
    addiu $t5, $t5, 0x18
    lw $v0, %lo(D_1F800088)($t3)
    lw $a0, %lo(D_1F8000DC)($t3)
    sll $v0, $v0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    lui $v1, 0x500
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $v1
    sw $v0, 0x0($t7)
    sll $v0, $t7, 8
    addiu $t7, $t7, 0x18
    srl $v0, $v0, 8
    sw $v0, 0x0($a0)
    swc2 $22, -0x14($t7)
.L800A2DFC:
    lhu $v0, %lo(D_1F8000D6)($t3)
    nop
    sltu $v0, $t2, $v0
    bne $v0, $zero, .L800A29B4
     nop
.L800A2E10:
    lw $v0, %lo(D_1F8000FC)($t3)
    nop
    sltiu $v0, $v0, 0x4
    bne $v0, $zero, .L800A278C
     nop
.L800A2E24:
    lhu $v0, %lo(D_1F8000E6)($t3)
    addiu $t6, $t6, -0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $t6, $v0
    beq $v0, $zero, .L800A26F4
     nop
.L800A2E40:
    lhu $v0, %lo(D_1F8000EA)($t3)
    addiu $t8, $t8, -0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $t8, $v0
    beq $v0, $zero, .L800A26C0
     sll $a0, $t8, 6
.L800A2E5C:
    addu $v0, $t7, $zero
    lw $s3, 0xC($sp)
    lw $s2, 0x8($sp)
    lw $s1, 0x4($sp)
    lw $s0, 0x0($sp)
    addiu $sp, $sp, 0x10
    jr $ra
     nop
