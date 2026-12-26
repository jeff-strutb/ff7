# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800AB484 SeaMinesList
# WHAT IT DOES: Makes a list of the places of the mines.
# HOW: Goes through the cells of the sea and notes the middle of each that holds a mine, 32 above its height. It
#      stops one mine later than the number asks for.
# Entry: the number of mines. Exit: mine_places.
.section .text.SeaMinesList, "ax", @progbits
.globl SeaMinesList
SeaMinesList:
    addu $a1, $zero, $zero
    addu $t0, $zero, $zero
    ori $t1, $zero, 0x7E0
    lui $a3, %hi(sea_cells)
    addiu $a3, $a3, %lo(sea_cells)
    lui $a2, %hi(mine_places)
    addiu $a2, $a2, %lo(mine_places)
.L800AB4A0:
    lhu $v0, 0xA($a3)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L800AB500
     nop
    bgez $a1, .L800AB4C0
     addu $v1, $a1, $zero
    addiu $v1, $a1, 0x3F
.L800AB4C0:
    addiu $t0, $t0, 0x1
    sra $v1, $v1, 6
    sll $v1, $v1, 6
    subu $v0, $a1, $v1
    sll $v0, $v0, 6
    addiu $v0, $v0, -0x7E0
    sh $v0, 0x0($a2)
    lhu $v0, 0xC($a3)
    subu $v1, $t1, $v1
    sh $v1, 0x4($a2)
    sh $a1, 0x6($a2)
    addiu $v0, $v0, -0x20
    sh $v0, 0x2($a2)
    slt $v0, $a0, $t0
    bne $v0, $zero, .L800AB510
     addiu $a2, $a2, 0x8
.L800AB500:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x1000
    bne $v0, $zero, .L800AB4A0
     addiu $a3, $a3, 0x10
.L800AB510:
    jr $ra
     nop

# @routine submar 800AB518 SeaMinesDraw
# WHAT IT DOES: Lets the ring of the sonar grow, and draws the mines it passes over.
# HOW: The ring grows by a step with each frame until it is out of range. A mine shows while the ring lies over it,
#      weaker the farther it is and the farther the ring has gone on; then its cell is marked, so the player can hit
#      it. A mine that was hit fades by its own count. Each is a body of eight faces around six points. The first
#      face that is out of range ends the mine.
# Entry: the mines, the sonar, the player's place. Exit: the packets in the order table; the ring.
.section .text.SeaMinesDraw, "ax", @progbits
.globl SeaMinesDraw
SeaMinesDraw:
    lui $a0, 0x1F80
    ori $a0, $a0, 0x60
    lui $v1, 0x1F80
    ori $v1, $v1, 0x90
    lui $t0, 0x1F80
    ori $t0, $t0, 0x4C
    lui $at, %hi(D_1F80002C)
    sw $v1, %lo(D_1F80002C)($at)
    lui $v1, %hi(sub_draw_buffer)
    lh $v1, %lo(sub_draw_buffer)($v1)
    lui $a1, %hi(sonar_ring_width)
    lw $a1, %lo(sonar_ring_width)($a1)
    lui $v0, %hi(mine_places)
    addiu $v0, $v0, %lo(mine_places)
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_1F800028)
    sw $a0, %lo(D_1F800028)($at)
    lui $a0, %hi(mine_packets)
    addiu $a0, $a0, %lo(mine_packets)
    sw $v0, 0x0($t0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 7
    addu $t3, $v0, $a0
    lui $a0, %hi(sub_order_tables)
    addiu $a0, $a0, %lo(sub_order_tables)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 11
    lui $v1, %hi(D_800B1E68)
    lw $v1, %lo(D_800B1E68)($v1)
    addu $v0, $v0, $a0
    lui $at, %hi(D_1F800020)
    sw $v0, %lo(D_1F800020)($at)
    lui $v0, %hi(player_sub)
    lw $v0, %lo(player_sub)($v0)
    lui $a0, %hi(sonar_range)
    lw $a0, %lo(sonar_range)($a0)
    lui $at, %hi(D_1F800030)
    sw $v1, %lo(D_1F800030)($at)
    lui $v1, %hi(D_800AE8D4)
    lw $v1, %lo(D_800AE8D4)($v1)
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800040)
    sw $v0, %lo(D_1F800040)($at)
    lui $v0, %hi(D_800AE8D8)
    lw $v0, %lo(D_800AE8D8)($v0)
    lui $a3, %hi(sonar_ring_active)
    addiu $a3, $a3, %lo(sonar_ring_active)
    lui $at, %hi(D_1F800050)
    sw $a1, %lo(D_1F800050)($at)
    lui $at, %hi(D_1F800058)
    sw $a0, %lo(D_1F800058)($at)
    sra $v1, $v1, 12
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800044)
    sw $v1, %lo(D_1F800044)($at)
    lui $at, %hi(D_1F800048)
    sw $v0, %lo(D_1F800048)($at)
    lw $v0, 0x0($a3)
    nop
    beq $v0, $zero, .L800AB668
     lui $t2, %hi(D_1F800030)
    lui $a2, %hi(sonar_ring_radius)
    addiu $a2, $a2, %lo(sonar_ring_radius)
    lw $v1, 0x0($a2)
    lui $v0, %hi(sonar_ring_step)
    lw $v0, %lo(sonar_ring_step)($v0)
    nop
    addu $v1, $v1, $v0
    addu $v0, $a0, $a1
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800AB660
     nop
    ori $v1, $zero, 0x1
    sw $zero, 0x0($a3)
.L800AB660:
    sw $v1, 0x0($a2)
    sw $v1, 0x0($t0)
.L800AB668:
    lui $a1, %hi(mine_points)
    addiu $a1, $a1, %lo(mine_points)
    addu $a0, $zero, $zero
    lw $v1, %lo(D_1F800028)($t2)
    lui $v0, 0x2200
    sw $v0, %lo(D_1F800038)($t2)
.L800AB680:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $a0, $a0, 0x1
    sw $v0, 0x0($v1)
    sltiu $v0, $a0, 0xC
    bne $v0, $zero, .L800AB680
     addiu $v1, $v1, 0x4
    lui $a1, %hi(mine_faces)
    addiu $a1, $a1, %lo(mine_faces)
    lw $a0, %lo(D_1F80002C)($t2)
    addu $v1, $zero, $zero
.L800AB6AC:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, 0x1
    sw $v0, 0x0($a0)
    sltiu $v0, $v1, 0x8
    bne $v0, $zero, .L800AB6AC
     addiu $a0, $a0, 0x4
    lui $t8, %hi(sea_cells)
    addiu $t8, $t8, %lo(sea_cells)
.L800AB6D0:
    lw $a1, %lo(D_1F800024)($t2)
    lw $a0, %lo(D_1F800040)($t2)
    lw $v0, %lo(D_1F800044)($t2)
    lw $v1, %lo(D_1F800048)($t2)
    lh $t7, 0x0($a1)
    lh $t6, 0x2($a1)
    lh $t5, 0x4($a1)
    subu $a0, $t7, $a0
    subu $v0, $t6, $v0
    subu $v1, $t5, $v1
    mtc2 $a0, $9
    mtc2 $v0, $10
    mtc2 $v1, $11
    nop
    nop
    .word 0x4AA00428         # cop2 0x0A00428
    lh $v0, 0x6($a1)
    nop
    sll $v0, $v0, 4
    addu $a0, $v0, $t8
    lhu $v1, 0xA($a0)
    nop
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L800ABA68
     andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800AB754
     nop
    sw $zero, %lo(D_1F800054)($t2)
    lbu $v0, 0xA($a0)
    nop
    sll $v0, $v0, 5
    j .L800AB8D0
     sw $v0, %lo(D_1F80005C)($t2)
.L800AB754:
    mfc2 $a0, $25
    mfc2 $a1, $26
    mfc2 $v1, $27
    addu $a0, $a0, $a1
    addu $a0, $a0, $v1
    mtc2 $a0, $30
    nop
    nop
    mfc2 $a1, $31
    nop
    sra $v0, $a1, 1
    sll $a1, $v0, 1
    ori $v0, $zero, 0x1F
    subu $v0, $v0, $a1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v1, $v0, 1
    ori $v0, $zero, 0x20
    bne $a1, $v0, .L800AB7A8
     slti $v0, $a1, 0x18
    addu $a0, $zero, $zero
.L800AB7A8:
    beq $v0, $zero, .L800AB7BC
     ori $v0, $zero, 0x18
    subu $v0, $v0, $a1
    j .L800AB7C4
     srav $a0, $a0, $v0
.L800AB7BC:
    addiu $v0, $a1, -0x18
    sllv $a0, $a0, $v0
.L800AB7C4:
    sll $v0, $a0, 1
    lui $at, %hi(sub_view_length)
    addiu $at, $at, %lo(sub_view_length)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sllv $v0, $v0, $v1
    lw $v1, %lo(D_1F800058)($t2)
    sra $a0, $v0, 12
    slt $v1, $a0, $v1
    beq $v1, $zero, .L800ABA68
     sw $a0, %lo(D_1F800054)($t2)
    lw $v0, %lo(D_1F80004C)($t2)
    nop
    subu $v1, $v0, $a0
    bltz $v1, .L800ABA68
     nop
    lw $v0, %lo(D_1F800050)($t2)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800ABA68
     nop
    lw $v0, %lo(D_1F800024)($t2)
    nop
    lh $v1, 0x6($v0)
    nop
    sll $v1, $v1, 4
    addu $v1, $v1, $t8
    lhu $v0, 0xA($v1)
    nop
    ori $v0, $v0, 0x1000
    sh $v0, 0xA($v1)
    lw $a1, %lo(D_1F800054)($t2)
    lw $v0, %lo(D_1F800058)($t2)
    nop
    subu $a0, $v0, $a1
    sll $a0, $a0, 12
    div $zero, $a0, $v0
    bne $v0, $zero, .L800AB868
     nop
    break 7
.L800AB868:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800AB880
     lui $at, 0x8000
    bne $a0, $at, .L800AB880
     nop
    break 6
.L800AB880:
    mflo $a0
    lw $v0, %lo(D_1F80004C)($t2)
    lw $v1, %lo(D_1F800050)($t2)
    subu $v0, $v0, $a1
    subu $v0, $v1, $v0
    mult $a0, $v0
    mflo $v0
    div $zero, $v0, $v1
    bne $v1, $zero, .L800AB8AC
     nop
    break 7
.L800AB8AC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800AB8C4
     lui $at, 0x8000
    bne $v0, $at, .L800AB8C4
     nop
    break 6
.L800AB8C4:
    mflo $v1
    nop
    sw $v1, %lo(D_1F80005C)($t2)
.L800AB8D0:
    sw $zero, %lo(D_1F800034)($t2)
.L800AB8D4:
    lw $a2, %lo(D_1F800034)($t2)
    lw $v0, %lo(D_1F80002C)($t2)
    sll $a2, $a2, 2
    addu $v0, $a2, $v0
    lw $a0, 0x0($v0)
    lw $a1, %lo(D_1F800028)($t2)
    andi $v0, $a0, 0xFF
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lh $a3, 0x0($v0)
    lh $t0, 0x2($v0)
    lh $t1, 0x4($v0)
    addu $a3, $a3, $t7
    addu $t0, $t0, $t6
    addu $t1, $t1, $t5
    andi $v1, $a3, 0xFFFF
    sll $v0, $t0, 16
    or $a3, $v1, $v0
    mtc2 $a3, $0
    mtc2 $t1, $1
    srl $v0, $a0, 5
    andi $v0, $v0, 0x7F8
    addu $v0, $v0, $a1
    lh $v1, 0x0($v0)
    nop
    addu $a3, $v1, $t7
    lh $v1, 0x2($v0)
    lh $v0, 0x4($v0)
    addu $t0, $v1, $t6
    addu $t1, $v0, $t5
    andi $v1, $a3, 0xFFFF
    sll $v0, $t0, 16
    or $a3, $v1, $v0
    mtc2 $a3, $2
    mtc2 $t1, $3
    srl $a0, $a0, 13
    andi $a0, $a0, 0x7F8
    addu $a0, $a0, $a1
    lh $v0, 0x0($a0)
    lh $v1, 0x4($a0)
    addu $a3, $v0, $t7
    addu $t1, $v1, $t5
    lh $v0, 0x2($a0)
    andi $v1, $a3, 0xFFFF
    addu $t0, $v0, $t6
    sll $v0, $t0, 16
    or $a3, $v1, $v0
    mtc2 $a3, $4
    mtc2 $t1, $5
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lw $v0, %lo(D_1F800038)($t2)
    lui $at, %hi(mine_colours)
    addiu $at, $at, %lo(mine_colours)
    addu $at, $at, $a2
    lw $v1, 0x0($at)
    nop
    or $v0, $v0, $v1
    mtc2 $v0, $6
    mtc2 $zero, $8
    lwc2 $9, %lo(D_1F80005C)($t2)
    lwc2 $10, %lo(D_1F80005C)($t2)
    lwc2 $11, %lo(D_1F80005C)($t2)
    .word 0x4842F800         # cfc2 $v0, $31
    .word 0x4B400006         # cop2 0x1400006
    bltz $v0, .L800ABA68
     nop
    swc2 $12, 0x8($t3)
    swc2 $13, 0xC($t3)
    swc2 $14, 0x10($t3)
    mfc2 $v0, $24
    .word 0x4B58002D         # cop2 0x158002D
    blez $v0, .L800ABA4C
     nop
    mfc2 $v1, $7
    .word 0x4A680029         # cop2 0x0680029
    slti $v0, $v1, 0x600
    beq $v0, $zero, .L800ABA4C
     sll $v0, $v1, 2
    lw $a0, %lo(D_1F800020)($t2)
    nop
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    lui $v1, 0x400
    sll $v0, $v0, 8
    srl $v0, $v0, 8
    or $v0, $v0, $v1
    sw $v0, 0x0($t3)
    sll $v0, $t3, 8
    addiu $t3, $t3, 0x14
    srl $v0, $v0, 8
    sw $v0, 0x0($a0)
    swc2 $22, -0x10($t3)
.L800ABA4C:
    lw $v0, %lo(D_1F800034)($t2)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, %lo(D_1F800034)($t2)
    sltiu $v0, $v0, 0x8
    bne $v0, $zero, .L800AB8D4
     nop
.L800ABA68:
    lw $v0, %lo(D_1F800024)($t2)
    lw $v1, %lo(D_1F800030)($t2)
    addiu $v0, $v0, 0x8
    addiu $v1, $v1, -0x1
    sw $v0, %lo(D_1F800024)($t2)
    bne $v1, $zero, .L800AB6D0
     sw $v1, %lo(D_1F800030)($t2)
    jr $ra
     nop
