# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801B0DA8 DrawKnightsTube
# WHAT IT DOES: Draws a tube of light that sinks through the ground.
# HOW: Only the list of textured quads is read. Every point is moved down first. A quad with one of its first three corners under the
#      ground goes in the order list for that; the others go behind everything. The texture can be turned over, so that two
#      tubes, one above the other, meet at their edges. A fade mixes a quad's own shade with the far colour.
# Entry: what to draw, two values that are not used, the place for the packets, how far down the tube is moved, whether the texture is
#        turned over. Exit: the place behind the last packet.
.section .text.DrawKnightsTube, "ax", @progbits
.globl DrawKnightsTube
DrawKnightsTube:
    addiu $sp, $sp, -0x40
    addu $t2, $a0, $zero
    sw $s0, 0x20($sp)
    addu $s0, $zero, $zero
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    lw $v0, 0x0($t2)
    lw $s2, 0x50($sp)
    lw $s7, 0x54($sp)
    lw $v1, 0x0($v0)
    addiu $t1, $v0, 0x4
    addu $a1, $t1, $v1
    addiu $a1, $a1, 0x2
    lhu $v0, 0x0($a1)
    addiu $a1, $a1, 0x2
    lh $s3, 0x0($a1)
    addiu $a1, $a1, 0x4
    lhu $v1, 0xC($t2)
    lh $a0, 0x0($a1)
    andi $v0, $v0, 0x19F
    or $v1, $v1, $v0
    addu $t3, $t1, $a0
    sh $v1, 0x18($sp)
    lh $v0, 0x2($a1)
    lh $v1, 0x4($a1)
    addu $t8, $t1, $v0
    blez $s3, .L801B1214
     addu $t9, $t1, $v1
    lui $s4, 0x900
    lui $s1, 0xFF
    ori $s1, $s1, 0xFFFF
    lui $s6, 0xFF00
    addiu $t0, $a1, 0x12
    addiu $a2, $a3, 0x7
.L801B0E44:
    lui $v1, %hi(tube_corners)
    lw $v1, %lo(tube_corners)($v1)
    lhu $v0, 0x0($t3)
    nop
    sh $v0, 0x0($v1)
    lhu $v0, 0x2($t3)
    nop
    addu $v0, $v0, $s2
    sh $v0, 0x2($v1)
    lhu $v0, 0x4($t3)
    nop
    sh $v0, 0x4($v1)
    lhu $v0, 0x0($t8)
    nop
    sh $v0, 0x8($v1)
    lhu $v0, 0x2($t8)
    nop
    addu $v0, $v0, $s2
    sh $v0, 0xA($v1)
    lhu $v0, 0x4($t8)
    nop
    sh $v0, 0xC($v1)
    lhu $v0, 0x0($t9)
    nop
    sh $v0, 0x10($v1)
    lhu $v0, 0x2($t9)
    lui $s5, %hi(tube_corners)
    lw $s5, %lo(tube_corners)($s5)
    addu $v0, $v0, $s2
    sh $v0, 0x12($v1)
    lhu $v0, 0x4($t9)
    nop
    sh $v0, 0x14($v1)
    addu $t4, $s5, $zero
    lui $v0, %hi(tube_corners)
    lw $v0, %lo(tube_corners)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t5, $v0, $zero
    lui $v0, %hi(tube_corners)
    lw $v0, %lo(tube_corners)($v0)
    nop
    addiu $v0, $v0, 0x10
    addu $t6, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lui $v1, %hi(tube_corners)
    lw $v1, %lo(tube_corners)($v1)
    nop
    lh $v0, 0x2($v1)
    nop
    bgtz $v0, .L801B0F54
     nop
    lh $v0, 0xA($v1)
    nop
    bgtz $v0, .L801B0F54
     nop
    lh $v0, 0x12($v1)
    nop
    blez $v0, .L801B0F64
     nop
.L801B0F54:
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    j .L801B0F74
     addiu $a0, $v0, 0x4078
.L801B0F64:
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    nop
    addiu $a0, $v0, 0x4084
.L801B0F74:
    lh $v0, 0x2($t0)
    lh $v1, 0x6($t0)
    addu $t3, $t1, $v0
    lh $v0, 0x4($t0)
    addu $t9, $t1, $v1
    addu $t8, $t1, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B1204
     nop
    lw $v0, 0x4($t2)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B0FCC
     ori $v0, $zero, 0x1
    j .L801B0FE4
     sw $v0, 0x4($sp)
.L801B0FCC:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B0FE4:
    lw $v0, 0x4($sp)
    nop
    bltz $v0, .L801B1204
     addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lh $v0, -0xC($t0)
    lui $v1, %hi(tube_corners)
    lw $v1, %lo(tube_corners)($v1)
    addu $v0, $t1, $v0
    lhu $v0, 0x0($v0)
    nop
    sh $v0, 0x18($v1)
    lh $v0, -0xC($t0)
    nop
    addu $v0, $t1, $v0
    lhu $v0, 0x2($v0)
    nop
    addu $v0, $v0, $s2
    sh $v0, 0x1A($v1)
    lh $v0, -0xC($t0)
    nop
    addu $v0, $t1, $v0
    lhu $v0, 0x4($v0)
    nop
    sh $v0, 0x1C($v1)
    addiu $v1, $v1, 0x18
    addu $t4, $v1, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $a3, 0x20
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    sw $s4, 0x0($a3)
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $s1
    or $v0, $v0, $s4
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $s1
    and $v0, $v0, $s6
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, -0xA($t0)
    nop
    sw $v0, 0x5($a2)
    lhu $v0, -0x6($t0)
    nop
    sh $v0, 0xD($a2)
    lhu $v0, -0x4($t0)
    nop
    sh $v0, 0x15($a2)
    lhu $v0, -0x2($t0)
    beq $s7, $zero, .L801B1128
     sh $v0, 0x1D($a2)
    lbu $v0, 0x6($a2)
    lbu $v1, 0xE($a2)
    lbu $a0, 0x16($a2)
    addiu $v0, $v0, 0x2
    nor $v0, $zero, $v0
    addiu $v1, $v1, 0x2
    nor $v1, $zero, $v1
    addiu $a0, $a0, 0x2
    sb $v0, 0x6($a2)
    lbu $v0, 0x1E($a2)
    nor $a0, $zero, $a0
    sb $v1, 0xE($a2)
    sb $a0, 0x16($a2)
    addiu $v0, $v0, 0x2
    nor $v0, $zero, $v0
    sb $v0, 0x1E($a2)
.L801B1128:
    lhu $s5, 0x18($sp)
    nop
    sh $s5, 0xF($a2)
    lw $v0, 0x4($t2)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B11B8
     lui $v1, 0x2C00
    lbu $a1, 0x0($t0)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    lh $v0, 0xA($t2)
    or $a1, $a1, $a0
    beq $v0, $zero, .L801B11B0
     sw $a1, 0x8($sp)
    addiu $v0, $sp, 0x8
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    lhu $s5, 0xA($t2)
    nop
    addu $t4, $s5, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x2C
    j .L801B11DC
     sb $v0, 0x0($a2)
.L801B11B0:
    j .L801B11DC
     sw $a1, -0x3($a2)
.L801B11B8:
    lbu $a1, 0xA($t2)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sw $a1, 0x8($sp)
    sw $a0, -0x3($a2)
.L801B11DC:
    lw $v0, 0x4($t2)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B1200
     addiu $a3, $a3, 0x28
    lbu $v0, 0x0($a2)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($a2)
.L801B1200:
    addiu $a2, $a2, 0x28
.L801B1204:
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s3
    bne $v0, $zero, .L801B0E44
     addiu $t0, $t0, 0x14
.L801B1214:
    addu $v0, $a3, $zero
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_knights 801B1244 DrawKnightsShellPieces
# WHAT IT DOES: Draws the pieces of the shell that breaks apart.
# HOW: Every triangle of the model is a piece with a matrix and a colour of its own. Its corners are measured from its own middle before
#      they go through the matrix, so that it turns about itself. It comes out as a flat triangle without its texture. A piece is left
#      out when a corner lies too far out or when it shows its back.
# Entry: the request with the model, the order table, the shift that is taken from 14 to make a depth coarser, the place for the
#        packets, a matrix and a colour for every piece. Exit: the place behind the last packet.
.section .text.DrawKnightsShellPieces, "ax", @progbits
.globl DrawKnightsShellPieces
DrawKnightsShellPieces:
    addiu $sp, $sp, -0x40
    sw $s7, 0x3C($sp)
    addu $s7, $a1, $zero
    addu $a1, $a2, $zero
    sw $s0, 0x20($sp)
    addu $s0, $zero, $zero
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    lw $v0, 0x0($a0)
    lw $a2, 0x50($sp)
    lw $s3, 0x54($sp)
    lw $v1, 0x0($v0)
    addiu $t8, $v0, 0x4
    addu $a0, $t8, $v1
    lh $s4, 0x0($a0)
    addiu $a0, $a0, 0x4
    lh $v0, 0x0($a0)
    lh $v1, 0x4($a0)
    addu $t0, $t8, $v0
    lh $v0, 0x2($a0)
    addu $t2, $t8, $v1
    blez $s4, .L801B15B8
     addu $t1, $t8, $v0
    lui $s2, 0x5555
    ori $s2, $s2, 0x5556
    ori $v0, $zero, 0xE
    subu $v0, $v0, $a1
    sw $v0, 0x18($sp)
    lui $s1, 0xFF
    ori $s1, $s1, 0xFFFF
    lui $s5, 0xFF00
    addiu $t3, $a0, 0x14
    addiu $t9, $a3, 0x10
.L801B12D8:
    lh $v0, 0x0($t0)
    lh $v1, 0x0($t1)
    lh $a0, 0x0($t2)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    mult $v0, $s2
    lui $a1, %hi(shell_piece_work)
    lw $a1, %lo(shell_piece_work)($a1)
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sh $v1, 0x20($a1)
    lh $v1, 0x2($t0)
    lh $v0, 0x2($t1)
    lh $a0, 0x2($t2)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s2
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x22($a1)
    lh $v1, 0x4($t0)
    lh $v0, 0x4($t1)
    lh $a0, 0x4($t2)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s2
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x24($a1)
    lhu $v0, 0x0($t0)
    lhu $v1, 0x20($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    lhu $v0, 0x2($t0)
    lhu $v1, 0x22($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x2($a1)
    lhu $v0, 0x4($t0)
    lhu $v1, 0x24($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x4($a1)
    lhu $v0, 0x0($t1)
    lhu $v1, 0x20($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x8($a1)
    lhu $v0, 0x2($t1)
    lhu $v1, 0x22($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xA($a1)
    lhu $v0, 0x4($t1)
    lhu $v1, 0x24($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xC($a1)
    lhu $v0, 0x0($t2)
    lhu $v1, 0x20($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($a1)
    lhu $v0, 0x2($t2)
    lhu $v1, 0x22($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x12($a1)
    lhu $v0, 0x4($t2)
    lhu $v1, 0x24($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x14($a1)
    addu $t4, $a2, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    addu $t4, $a2, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $a2, $a2, 0x20
    lui $s6, %hi(shell_piece_work)
    lw $s6, %lo(shell_piece_work)($s6)
    nop
    addu $t4, $s6, $zero
    lui $v0, %hi(shell_piece_work)
    lw $v0, %lo(shell_piece_work)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t5, $v0, $zero
    lui $v0, %hi(shell_piece_work)
    lw $v0, %lo(shell_piece_work)($v0)
    nop
    addiu $v0, $v0, 0x10
    addu $t6, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, -0x4($t3)
    lh $v1, 0x0($t3)
    addu $t0, $t8, $v0
    lh $v0, -0x2($t3)
    addu $t2, $t8, $v1
    addu $t1, $t8, $v0
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B15A8
     addiu $t3, $t3, 0x10
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x4($sp)
    nop
    blez $v0, .L801B15A8
     nop
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v0, 0x400
    sw $v0, 0x0($a3)
    addiu $v0, $sp, 0x8
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lw $a0, 0x8($sp)
    lw $s6, 0x18($sp)
    lw $v1, 0x0($a3)
    srav $a0, $a0, $s6
    sll $a0, $a0, 2
    addu $a0, $a0, $s7
    lw $v0, 0x0($a0)
    and $v1, $v1, $s5
    and $v0, $v0, $s1
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $s1
    and $v0, $v0, $s5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0xC
    addu $t5, $v0, $zero
    addu $t6, $t9, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lw $v0, 0x0($s3)
    addiu $a3, $a3, 0x14
    sw $v0, -0xC($t9)
    addiu $t9, $t9, 0x14
.L801B15A8:
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s4
    bne $v0, $zero, .L801B12D8
     addiu $s3, $s3, 0x4
.L801B15B8:
    addu $v0, $a3, $zero
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_knights 801B15E8 DrawKnightsTunnelSection
# WHAT IT DOES: Draws a section of the tunnel at its distance.
# HOW: Only the list of textured quads is read. The section's distance is added to every point. A quad is left out when it lies
#      beside the screen as a whole. The texture places are doubled across, and turned over when the request says so. A fade mixes a
#      quad's own shade with the far colour.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the
#        packets. Exit: the place behind the last packet.
.section .text.DrawKnightsTunnelSection, "ax", @progbits
.globl DrawKnightsTunnelSection
DrawKnightsTunnelSection:
    addiu $sp, $sp, -0x58
    addu $t3, $a0, $zero
    sw $s5, 0x4C($sp)
    addu $s5, $a1, $zero
    sw $s6, 0x50($sp)
    addu $s6, $a2, $zero
    sw $s7, 0x54($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    lw $v0, 0x0($t3)
    addu $s1, $zero, $zero
    lw $v1, 0x0($v0)
    addiu $t2, $v0, 0x4
    addu $a0, $t2, $v1
    addiu $a0, $a0, 0x4
    lh $s3, 0x0($a0)
    addiu $a0, $a0, 0x4
    lh $v0, 0x0($a0)
    lh $v1, 0x2($a0)
    addu $t8, $t2, $v0
    addu $t9, $t2, $v1
    lh $v0, 0x4($a0)
    lw $v1, 0x10($t3)
    nop
    lhu $s0, 0x4($v1)
    blez $s3, .L801B1C00
     addu $a2, $t2, $v0
    lui $s4, 0x900
    lui $s2, 0xFF
    ori $s2, $s2, 0xFFFF
    addiu $t0, $a3, 0x7
    addiu $t1, $a0, 0x12
.L801B1674:
    lui $v1, %hi(tunnel_face_work)
    lw $v1, %lo(tunnel_face_work)($v1)
    lhu $v0, 0x0($t8)
    nop
    sh $v0, 0x0($v1)
    lhu $v0, 0x2($t8)
    nop
    sh $v0, 0x2($v1)
    lhu $v0, 0x4($t8)
    nop
    addu $v0, $s0, $v0
    sh $v0, 0x4($v1)
    lhu $v0, 0x0($t9)
    nop
    sh $v0, 0x8($v1)
    lhu $v0, 0x2($t9)
    nop
    sh $v0, 0xA($v1)
    lhu $v0, 0x4($t9)
    nop
    addu $v0, $s0, $v0
    sh $v0, 0xC($v1)
    lhu $v0, 0x0($a2)
    nop
    sh $v0, 0x10($v1)
    lhu $v0, 0x2($a2)
    nop
    sh $v0, 0x12($v1)
    lhu $v0, 0x4($a2)
    lui $s7, %hi(tunnel_face_work)
    lw $s7, %lo(tunnel_face_work)($s7)
    addu $v0, $s0, $v0
    sh $v0, 0x14($v1)
    addu $t4, $s7, $zero
    lui $v0, %hi(tunnel_face_work)
    lw $v0, %lo(tunnel_face_work)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t5, $v0, $zero
    lui $v0, %hi(tunnel_face_work)
    lw $v0, %lo(tunnel_face_work)($v0)
    nop
    addiu $v0, $v0, 0x10
    addu $t6, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0x2($t1)
    lh $v1, 0x6($t1)
    addu $t8, $t2, $v0
    lh $v0, 0x4($t1)
    addu $a2, $t2, $v1
    addu $t9, $t2, $v0
    addiu $v0, $sp, 0x20
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x20($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B1BF0
     nop
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B17A4
     ori $v0, $zero, 0x1
    j .L801B17BC
     sw $v0, 0x24($sp)
.L801B17A4:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x24
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B17BC:
    lw $v0, 0x24($sp)
    nop
    bltz $v0, .L801B1BF0
     nop
    lui $v0, %hi(tunnel_face_work)
    lw $v0, %lo(tunnel_face_work)($v0)
    nop
    addiu $v0, $v0, 0x20
    addu $t4, $v0, $zero
    lui $v0, %hi(tunnel_face_work)
    lw $v0, %lo(tunnel_face_work)($v0)
    nop
    addiu $v0, $v0, 0x24
    addu $t5, $v0, $zero
    lui $v0, %hi(tunnel_face_work)
    lw $v0, %lo(tunnel_face_work)($v0)
    nop
    addiu $v0, $v0, 0x28
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lh $v0, -0xC($t1)
    lui $v1, %hi(tunnel_face_work)
    lw $v1, %lo(tunnel_face_work)($v1)
    addu $v0, $t2, $v0
    lhu $v0, 0x0($v0)
    nop
    sh $v0, 0x18($v1)
    lh $v0, -0xC($t1)
    nop
    addu $v0, $t2, $v0
    lhu $v0, 0x2($v0)
    nop
    sh $v0, 0x1A($v1)
    lh $v0, -0xC($t1)
    nop
    addu $v0, $t2, $v0
    lhu $v0, 0x4($v0)
    nop
    addu $v0, $s0, $v0
    sh $v0, 0x1C($v1)
    addiu $v1, $v1, 0x18
    addu $t4, $v1, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    lui $v0, %hi(tunnel_face_work)
    lw $v0, %lo(tunnel_face_work)($v0)
    nop
    addiu $v0, $v0, 0x2C
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    lui $v1, %hi(tunnel_face_work)
    lw $v1, %lo(tunnel_face_work)($v1)
    nop
    lh $v0, 0x20($v1)
    nop
    bgez $v0, .L801B18F0
     slti $v0, $v0, 0x141
    lh $v0, 0x24($v1)
    nop
    bgez $v0, .L801B18E4
     nop
    lh $v0, 0x28($v1)
    nop
    bgez $v0, .L801B18E4
     nop
    lh $v0, 0x2C($v1)
    nop
    bltz $v0, .L801B1BF0
     nop
.L801B18E4:
    lh $v0, 0x20($v1)
    nop
    slti $v0, $v0, 0x141
.L801B18F0:
    bne $v0, $zero, .L801B1934
     nop
    lh $v0, 0x24($v1)
    nop
    slti $v0, $v0, 0x141
    bne $v0, $zero, .L801B1934
     nop
    lh $v0, 0x28($v1)
    nop
    slti $v0, $v0, 0x141
    bne $v0, $zero, .L801B1934
     nop
    lh $v0, 0x2C($v1)
    nop
    slti $v0, $v0, 0x141
    beq $v0, $zero, .L801B1BF0
     nop
.L801B1934:
    lui $v1, %hi(tunnel_face_work)
    lw $v1, %lo(tunnel_face_work)($v1)
    nop
    lh $v0, 0x22($v1)
    nop
    bgez $v0, .L801B198C
     slti $v0, $v0, 0xA7
    lh $v0, 0x26($v1)
    nop
    bgez $v0, .L801B1980
     nop
    lh $v0, 0x2A($v1)
    nop
    bgez $v0, .L801B1980
     nop
    lh $v0, 0x2E($v1)
    nop
    bltz $v0, .L801B1BF0
     nop
.L801B1980:
    lh $v0, 0x22($v1)
    nop
    slti $v0, $v0, 0xA7
.L801B198C:
    bne $v0, $zero, .L801B19D0
     nop
    lh $v0, 0x26($v1)
    nop
    slti $v0, $v0, 0xA7
    bne $v0, $zero, .L801B19D0
     nop
    lh $v0, 0x2A($v1)
    nop
    slti $v0, $v0, 0xA7
    bne $v0, $zero, .L801B19D0
     nop
    lh $v0, 0x2E($v1)
    nop
    slti $v0, $v0, 0xA7
    beq $v0, $zero, .L801B1BF0
     nop
.L801B19D0:
    lui $v1, %hi(tunnel_face_work)
    lw $v1, %lo(tunnel_face_work)($v1)
    nop
    lw $v0, 0x20($v1)
    nop
    sw $v0, 0x1($t0)
    lw $v0, 0x24($v1)
    nop
    sw $v0, 0x9($t0)
    lw $v0, 0x28($v1)
    nop
    sw $v0, 0x11($t0)
    lw $v0, 0x2C($v1)
    nop
    sw $v0, 0x19($t0)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $sp, 0x28
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    ori $v0, $zero, 0xE
    sw $s4, 0x0($a3)
    lw $a0, 0x28($sp)
    subu $v0, $v0, $s6
    srav $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $s2
    or $v0, $v0, $s4
    sw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    lui $v0, 0xFF00
    and $v1, $v1, $v0
    and $v0, $a3, $s2
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $v0, -0xA($t1)
    nop
    sw $v0, 0x5($t0)
    lhu $v0, -0x6($t1)
    nop
    sh $v0, 0xD($t0)
    lhu $v0, -0x4($t1)
    lbu $v1, 0xD($t0)
    sh $v0, 0x15($t0)
    lbu $v0, 0x5($t0)
    lhu $a0, -0x2($t1)
    sll $v0, $v0, 1
    sb $v0, 0x5($t0)
    lbu $v0, 0x15($t0)
    sll $v1, $v1, 1
    sb $v1, 0xD($t0)
    sh $a0, 0x1D($t0)
    lbu $v1, 0x1D($t0)
    sll $v0, $v0, 1
    sll $v1, $v1, 1
    sb $v0, 0x15($t0)
    sb $v1, 0x1D($t0)
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x200
    beq $v0, $zero, .L801B1B1C
     ori $v0, $zero, 0x2C
    lbu $v0, 0x6($t0)
    lbu $v1, 0xE($t0)
    lbu $a0, 0x16($t0)
    addiu $v0, $v0, 0x2
    nor $v0, $zero, $v0
    addiu $v1, $v1, 0x2
    nor $v1, $zero, $v1
    addiu $a0, $a0, 0x2
    sb $v0, 0x6($t0)
    lbu $v0, 0x1E($t0)
    nor $a0, $zero, $a0
    sb $v1, 0xE($t0)
    sb $a0, 0x16($t0)
    addiu $v0, $v0, 0x2
    nor $v0, $zero, $v0
    sb $v0, 0x1E($t0)
    ori $v0, $zero, 0x2C
.L801B1B1C:
    sh $v0, 0xF($t0)
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B1BA4
     lui $v1, 0x2C00
    lbu $a1, 0x0($t1)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    lh $v0, 0xA($t3)
    or $a1, $a1, $a0
    beq $v0, $zero, .L801B1B9C
     sw $a1, 0x2C($sp)
    addiu $v0, $sp, 0x2C
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    lhu $s7, 0xA($t3)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x2C
    j .L801B1BC8
     sb $v0, 0x0($t0)
.L801B1B9C:
    j .L801B1BC8
     sw $a1, -0x3($t0)
.L801B1BA4:
    lbu $a1, 0xA($t3)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sw $a1, 0x2C($sp)
    sw $a0, -0x3($t0)
.L801B1BC8:
    lw $v0, 0x4($t3)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B1BEC
     addiu $a3, $a3, 0x28
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B1BEC:
    addiu $t0, $t0, 0x28
.L801B1BF0:
    addiu $s1, $s1, 0x1
    slt $v0, $s1, $s3
    bne $v0, $zero, .L801B1674
     addiu $t1, $t1, 0x14
.L801B1C00:
    addu $v0, $a3, $zero
    lw $s7, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
