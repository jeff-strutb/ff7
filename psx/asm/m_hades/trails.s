# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B2B80 DrawHadesBandPiece
# WHAT IT DOES: Draws one piece of a band of light, whose two edges have colours of their own.
# HOW: The farther along the band, the more both colours go to their end. The piece lies between the edge drawn last and
#      the one before, half clear, at the middle of their depths. At depth 0 it is left out.
# Entry: the working memory, which piece it is, how many there are. Exit: the packet pointer moves on.
.section .text.DrawHadesBandPiece, "ax", @progbits
.globl DrawHadesBandPiece
DrawHadesBandPiece:
    ori $v0, $zero, 0x1000
    div $zero, $v0, $a2
    bne $a2, $zero, .L801B2B94
     nop
    break 7
.L801B2B94:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B2BAC
     lui $at, 0x8000
    bne $v0, $at, .L801B2BAC
     nop
    break 6
.L801B2BAC:
    mflo $v0
    nop
    mult $v0, $a1
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lbu $a0, 0xA8($s1)
    lbu $a2, 0xAA($s1)
    lbu $a1, 0xA9($s1)
    mflo $s0
    jal SetFarColor
     nop
    addiu $a0, $s1, 0xAC
    addu $a1, $s0, $zero
    jal DpqColor
     addiu $a2, $s1, 0xB0
    lbu $a0, 0xB8($s1)
    lbu $a1, 0xB9($s1)
    lbu $a2, 0xBA($s1)
    lw $s2, 0xB0($s1)
    lw $s3, 0xB4($s1)
    jal SetFarColor
     nop
    addiu $a0, $s1, 0xBC
    addu $a1, $s0, $zero
    jal DpqColor
     addiu $a2, $s1, 0xC0
    lw $v0, 0x1C($s1)
    lw $v1, 0x20($s1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lw $a2, 0xC0($s1)
    lw $t0, 0xC4($s1)
    addu $v0, $v0, $v1
    sra $a0, $v0, 3
    blez $a0, .L801B2CDC
     lui $a1, 0xFF
    lw $v0, 0x68($s1)
    nop
    sw $v0, 0x8($a3)
    lw $v0, 0x6C($s1)
    ori $a1, $a1, 0xFFFF
    sw $v0, 0x10($a3)
    lw $v0, 0x88($s1)
    sll $a0, $a0, 2
    sw $v0, 0x18($a3)
    lw $v1, 0x8C($s1)
    ori $v0, $zero, 0x8
    sb $v0, 0x3($a3)
    ori $v0, $zero, 0x3A
    sw $a2, 0xC($a3)
    lui $a2, 0xFF00
    sw $s2, 0x4($a3)
    sw $s3, 0x14($a3)
    sw $t0, 0x1C($a3)
    sb $v0, 0x7($a3)
    sw $v1, 0x20($a3)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($a3)
    addu $a0, $a0, $v0
    lw $v0, 0x70($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    and $a1, $a3, $a1
    sw $v1, 0x0($a3)
    lw $v0, 0x70($a0)
    addiu $a3, $a3, 0x24
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0x70($a0)
.L801B2CDC:
    lui $at, %hi(battle_packet_pointer)
    sw $a3, %lo(battle_packet_pointer)($at)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_hades 801B2D04 DrawHadesWallPiece
# WHAT IT DOES: Draws one storey of the wall of light: a ring of quads between two rings of points.
# HOW: The farther along the wall, the more its colour goes to its end. Each quad has a depth of its own and is left out at
#      depth 0.
# Entry: the working memory, which storey it is, how many there are, the sides of the ring. Exit: the packet pointer moves on.
.section .text.DrawHadesWallPiece, "ax", @progbits
.globl DrawHadesWallPiece
DrawHadesWallPiece:
    ori $v0, $zero, 0x1000
    div $zero, $v0, $a2
    bne $a2, $zero, .L801B2D18
     nop
    break 7
.L801B2D18:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B2D30
     lui $at, 0x8000
    bne $v0, $at, .L801B2D30
     nop
    break 6
.L801B2D30:
    mflo $v0
    nop
    mult $v0, $a1
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x20($sp)
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    lbu $a0, 0xA8($s0)
    lbu $a2, 0xAA($s0)
    lbu $a1, 0xA9($s0)
    mflo $s1
    jal SetFarColor
     addu $s2, $a3, $zero
    addiu $a0, $s0, 0xAC
    addu $a1, $s1, $zero
    jal DpqColor
     addiu $a2, $s0, 0xB0
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lw $t5, 0xB0($s0)
    lw $t4, 0xB4($s0)
    blez $s2, .L801B2EB0
     addu $s1, $zero, $zero
    lui $t3, 0xFF
    ori $t3, $t3, 0xFFFF
    lui $t6, 0xFF00
    lui $s0, %hi(wall_screen_last)
    addiu $s0, $s0, %lo(wall_screen_last)
    addu $t2, $s0, $zero
    lui $t7, %hi(wall_screen_now)
    addiu $t7, $t7, %lo(wall_screen_now)
    addu $t1, $t7, $zero
    addu $t0, $zero, $zero
    addiu $a2, $a3, 0x7
.L801B2DC0:
    addiu $a1, $s1, 0x1
    slt $v0, $a1, $s2
    bne $v0, $zero, .L801B2DD8
     sll $v0, $a1, 3
    addu $a1, $zero, $zero
    sll $v0, $a1, 3
.L801B2DD8:
    lui $at, %hi(D_801F74D6)
    addiu $at, $at, %lo(D_801F74D6)
    addu $at, $at, $t0
    lh $v1, 0x0($at)
    lui $at, %hi(D_801F74D6)
    addiu $at, $at, %lo(D_801F74D6)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    addu $v1, $v1, $v0
    sra $a0, $v1, 3
    blez $a0, .L801B2E9C
     addiu $t0, $t0, 0x8
    lw $v0, 0x0($t1)
    sll $v1, $a1, 2
    sw $v0, 0x1($a2)
    addu $v0, $v1, $t7
    lw $v0, 0x0($v0)
    sll $a0, $a0, 2
    sw $v0, 0x9($a2)
    lw $v0, 0x0($t2)
    addu $v1, $v1, $s0
    sw $v0, 0x11($a2)
    lw $v1, 0x0($v1)
    ori $v0, $zero, 0x8
    sb $v0, -0x4($a2)
    ori $v0, $zero, 0x3A
    sw $t5, -0x3($a2)
    sw $t5, 0x5($a2)
    sw $t4, 0xD($a2)
    sw $t4, 0x15($a2)
    sb $v0, 0x0($a2)
    sw $v1, 0x19($a2)
    addiu $a2, $a2, 0x24
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($a3)
    addu $a0, $a0, $v0
    lw $v0, 0x70($a0)
    and $v1, $v1, $t6
    and $v0, $v0, $t3
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    and $v1, $a3, $t3
    lw $v0, 0x70($a0)
    addiu $a3, $a3, 0x24
    and $v0, $v0, $t6
    or $v0, $v0, $v1
    sw $v0, 0x70($a0)
.L801B2E9C:
    addiu $t2, $t2, 0x4
    addiu $s1, $s1, 0x1
    slt $v0, $s1, $s2
    bne $v0, $zero, .L801B2DC0
     addiu $t1, $t1, 0x4
.L801B2EB0:
    lui $at, %hi(battle_packet_pointer)
    sw $a3, %lo(battle_packet_pointer)($at)
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_hades 801B2ED4 DrawHadesRibbonPiece
# WHAT IT DOES: Draws one piece of a ribbon with three edges, two quads side by side. Only a task that nothing starts
#      uses it.
# HOW: The first colour is that of both outer edges, the second that of the middle. The rest is as for the band.
# Entry: the working memory, which piece it is, how many there are. Exit: the packet pointer moves on.
.section .text.DrawHadesRibbonPiece, "ax", @progbits
.globl DrawHadesRibbonPiece
DrawHadesRibbonPiece:
    ori $v0, $zero, 0x1000
    div $zero, $v0, $a2
    bne $a2, $zero, .L801B2EE8
     nop
    break 7
.L801B2EE8:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B2F00
     lui $at, 0x8000
    bne $v0, $at, .L801B2F00
     nop
    break 6
.L801B2F00:
    mflo $v0
    nop
    mult $v0, $a1
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lbu $a0, 0xA8($s1)
    lbu $a2, 0xAA($s1)
    lbu $a1, 0xA9($s1)
    mflo $s0
    jal SetFarColor
     nop
    addiu $a0, $s1, 0xAC
    addu $a1, $s0, $zero
    jal DpqColor
     addiu $a2, $s1, 0xB0
    lbu $a0, 0xB8($s1)
    lbu $a1, 0xB9($s1)
    lbu $a2, 0xBA($s1)
    lw $s2, 0xB0($s1)
    lw $s3, 0xB4($s1)
    jal SetFarColor
     nop
    addiu $a0, $s1, 0xBC
    addu $a1, $s0, $zero
    jal DpqColor
     addiu $a2, $s1, 0xC0
    lw $v0, 0x1C($s1)
    lw $v1, 0x20($s1)
    lui $t2, %hi(battle_packet_pointer)
    lw $t2, %lo(battle_packet_pointer)($t2)
    lw $t3, 0xC0($s1)
    lw $t4, 0xC4($s1)
    addu $v0, $v0, $v1
    sra $a2, $v0, 3
    blez $a2, .L801B30A8
     lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lw $v0, 0x68($s1)
    ori $t0, $zero, 0x8
    sw $v0, 0x8($t2)
    lw $v0, 0x70($s1)
    ori $t1, $zero, 0x3A
    sw $v0, 0x10($t2)
    lw $v0, 0x88($s1)
    sll $a2, $a2, 2
    sw $v0, 0x18($t2)
    lw $v0, 0x90($s1)
    lui $a3, 0xFF00
    sw $s2, 0x4($t2)
    sw $t3, 0xC($t2)
    sw $s3, 0x14($t2)
    sw $t4, 0x1C($t2)
    sb $t0, 0x3($t2)
    sb $t1, 0x7($t2)
    sw $v0, 0x20($t2)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($t2)
    addu $a0, $a2, $a0
    lw $v0, 0x70($a0)
    and $v1, $v1, $a3
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($t2)
    lw $v0, 0x70($a0)
    and $v1, $t2, $a1
    and $v0, $v0, $a3
    or $v0, $v0, $v1
    sw $v0, 0x70($a0)
    lw $v0, 0x70($s1)
    addiu $t2, $t2, 0x24
    sw $v0, 0x8($t2)
    lw $v0, 0x6C($s1)
    nop
    sw $v0, 0x10($t2)
    lw $v0, 0x90($s1)
    nop
    sw $v0, 0x18($t2)
    lw $v0, 0x8C($s1)
    sw $t3, 0x4($t2)
    sw $s2, 0xC($t2)
    sw $t4, 0x14($t2)
    sw $s3, 0x1C($t2)
    sb $t0, 0x3($t2)
    sw $v0, 0x20($t2)
    sb $t1, 0x7($t2)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($t2)
    addu $a2, $a2, $v0
    lw $v0, 0x70($a2)
    and $v1, $v1, $a3
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    and $a1, $t2, $a1
    sw $v1, 0x0($t2)
    lw $v0, 0x70($a2)
    addiu $t2, $t2, 0x24
    and $v0, $v0, $a3
    or $v0, $v0, $a1
    sw $v0, 0x70($a2)
.L801B30A8:
    lui $at, %hi(battle_packet_pointer)
    sw $t2, %lo(battle_packet_pointer)($at)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_hades 801B30D0 DrawHadesShaftPiece
# WHAT IT DOES: Draws one piece of a shaft of light, a ribbon of one colour.
# HOW: The farther along the shaft, the more the colour goes to its end. The rest is as for the band.
# Entry: the working memory, which piece it is, how many there are. Exit: the packet pointer moves on.
.section .text.DrawHadesShaftPiece, "ax", @progbits
.globl DrawHadesShaftPiece
DrawHadesShaftPiece:
    ori $v0, $zero, 0x1000
    div $zero, $v0, $a2
    bne $a2, $zero, .L801B30E4
     nop
    break 7
.L801B30E4:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B30FC
     lui $at, 0x8000
    bne $v0, $at, .L801B30FC
     nop
    break 6
.L801B30FC:
    mflo $v0
    nop
    mult $v0, $a1
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lbu $a0, 0xA8($s1)
    lbu $a2, 0xAA($s1)
    lbu $a1, 0xA9($s1)
    mflo $s0
    jal SetFarColor
     nop
    addiu $a0, $s1, 0xAC
    addu $a1, $s0, $zero
    jal DpqColor
     addiu $a2, $s1, 0xB0
    lw $v0, 0x1C($s1)
    lw $v1, 0x20($s1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lw $a2, 0xB0($s1)
    lw $t0, 0xB4($s1)
    addu $v0, $v0, $v1
    sra $a0, $v0, 3
    blez $a0, .L801B31F8
     lui $a1, 0xFF
    lw $v0, 0x68($s1)
    nop
    sw $v0, 0x8($a3)
    lw $v0, 0x6C($s1)
    ori $a1, $a1, 0xFFFF
    sw $v0, 0x10($a3)
    lw $v0, 0x88($s1)
    sll $a0, $a0, 2
    sw $v0, 0x18($a3)
    lw $v1, 0x8C($s1)
    ori $v0, $zero, 0x8
    sb $v0, 0x3($a3)
    ori $v0, $zero, 0x3A
    sw $a2, 0x4($a3)
    sw $a2, 0xC($a3)
    lui $a2, 0xFF00
    sw $t0, 0x14($a3)
    sw $t0, 0x1C($a3)
    sb $v0, 0x7($a3)
    sw $v1, 0x20($a3)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($a3)
    addu $a0, $a0, $v0
    lw $v0, 0x70($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    and $a1, $a3, $a1
    sw $v1, 0x0($a3)
    lw $v0, 0x70($a0)
    addiu $a3, $a3, 0x24
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0x70($a0)
.L801B31F8:
    lui $at, %hi(battle_packet_pointer)
    sw $a3, %lo(battle_packet_pointer)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hades 801B3218 DrawHadesTrailLine
# WHAT IT DOES: Draws a half clear line of one colour between two points. Nothing is known to call it.
# HOW: The geometry processor must hold the matrix already. The line takes the depth of its first point.
# Entry: the two points, the colour. Exit: the packet pointer moves on.
.section .text.DrawHadesTrailLine, "ax", @progbits
.globl DrawHadesTrailLine
DrawHadesTrailLine:
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x24($sp)
    addu $s3, $a2, $zero
    addiu $a2, $sp, 0x10
    sw $s1, 0x1C($sp)
    addiu $s1, $sp, 0x14
    sw $s0, 0x18($sp)
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    addu $a3, $s1, $zero
    sw $ra, 0x28($sp)
    jal RotTransPers
     addiu $a1, $s0, 0x8
    addu $a0, $s2, $zero
    addiu $a1, $s0, 0x10
    addiu $a2, $sp, 0x10
    addu $a3, $s1, $zero
    jal RotTransPers
     addu $s1, $v0, $zero
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    ori $v0, $zero, 0x4
    sb $v0, 0x3($s0)
    ori $v0, $zero, 0x52
    sra $s1, $s1, 2
    sll $s1, $s1, 2
    lui $a1, 0xFF00
    sw $s3, 0x4($s0)
    sw $s3, 0xC($s0)
    sb $v0, 0x7($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($s0)
    addu $s1, $s1, $v0
    lw $v0, 0x70($s1)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    and $a0, $s0, $a0
    sw $v1, 0x0($s0)
    lw $v0, 0x70($s1)
    addiu $s0, $s0, 0x14
    lui $at, %hi(battle_packet_pointer)
    sw $s0, %lo(battle_packet_pointer)($at)
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x70($s1)
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_hades 801B32FC ProjectHadesRibbonEdge
# WHAT IT DOES: Brings three points across a ribbon to the screen.
# HOW: The depth kept is a quarter of the third point's.
# Entry: the working memory, the three points. Exit: the places on the screen and the depth, in the working memory.
.section .text.ProjectHadesRibbonEdge, "ax", @progbits
.globl ProjectHadesRibbonEdge
ProjectHadesRibbonEdge:
    lwc2 $0, 0x0($a1)
    lwc2 $1, 0x4($a1)
    lwc2 $2, 0x0($a2)
    lwc2 $3, 0x4($a2)
    lwc2 $4, 0x0($a3)
    lwc2 $5, 0x4($a3)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $a1, $a0, 0x68
    addiu $v1, $a0, 0x6C
    addiu $v0, $a0, 0x70
    swc2 $12, 0x0($a1)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    addiu $a0, $a0, 0x1C
    mfc2 $t4, $19
    nop
    sra $t4, $t4, 2
    sw $t4, 0x0($a0)
    jr $ra
     nop

# @routine m_hades 801B3354 ProjectHadesWallRing
# WHAT IT DOES: Brings the points of a ring to the screen.
# HOW: One after the other. A point's depth is kept beside it once the next one is through.
# Entry: the working memory, how many points. Exit: the places on the screen and the depths, in the ring's tables.
.section .text.ProjectHadesWallRing, "ax", @progbits
.globl ProjectHadesWallRing
ProjectHadesWallRing:
    lui $t2, %hi(wall_points)
    addiu $t2, $t2, %lo(wall_points)
    lwc2 $0, 0x0($t2)
    lwc2 $1, 0x4($t2)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    lui $t2, %hi(wall_screen_now)
    addiu $t2, $t2, %lo(wall_screen_now)
    swc2 $14, 0x0($t2)
    addiu $a2, $a0, 0x1C
    mfc2 $t4, $19
    nop
    sra $t4, $t4, 2
    sw $t4, 0x0($a2)
    ori $v1, $zero, 0x1
    slt $v0, $v1, $a1
    beq $v0, $zero, .L801B3414
     addiu $v0, $v1, -0x1
    addu $t1, $a2, $zero
    lui $t0, %hi(D_801F76D4)
    addiu $t0, $t0, %lo(D_801F76D4)
    addu $a3, $zero, $zero
    lui $a2, %hi(D_801F74D8)
    addiu $a2, $a2, %lo(D_801F74D8)
.L801B33B8:
    lwc2 $0, 0x0($a2)
    lwc2 $1, 0x4($a2)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    lhu $v0, 0x1C($a0)
    nop
    lui $at, %hi(D_801F74D6)
    addiu $at, $at, %lo(D_801F74D6)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    swc2 $14, 0x0($t0)
    mfc2 $t4, $19
    nop
    sra $t4, $t4, 2
    sw $t4, 0x0($t1)
    addiu $t0, $t0, 0x4
    addiu $a3, $a3, 0x8
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $a1
    bne $v0, $zero, .L801B33B8
     addiu $a2, $a2, 0x8
    addiu $v0, $v1, -0x1
.L801B3414:
    lhu $v1, 0x1C($a0)
    sll $v0, $v0, 3
    lui $at, %hi(D_801F74D6)
    addiu $at, $at, %lo(D_801F74D6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jr $ra
     nop

# @routine m_hades 801B3434 PlaceHadesWallRing
# WHAT IT DOES: Places the points of a flat ring round a middle.
# HOW: Turns an arm as long as the radius from one side to the next.
# Entry: the working memory, the middle, how many points, the radius. Exit: the points, in the ring's table.
.section .text.PlaceHadesWallRing, "ax", @progbits
.globl PlaceHadesWallRing
PlaceHadesWallRing:
    addiu $sp, $sp, -0x30
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a2, $zero
    ori $v0, $zero, 0x1000
    sw $s5, 0x24($sp)
    div $zero, $v0, $s4
    bne $s4, $zero, .L801B3468
     nop
    break 7
.L801B3468:
    addiu $at, $zero, -0x1
    bne $s4, $at, .L801B3480
     lui $at, 0x8000
    bne $v0, $at, .L801B3480
     nop
    break 6
.L801B3480:
    mflo $s5
    sw $ra, 0x28($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    sh $zero, 0x4A($s0)
    sh $zero, 0x48($s0)
    sh $a3, 0x4C($s0)
    sh $zero, 0xCC($s0)
    sh $zero, 0xCA($s0)
    blez $s4, .L801B3550
     sh $zero, 0xC8($s0)
    addiu $s3, $s0, 0xD0
    addu $s1, $zero, $zero
    addiu $a0, $s0, 0xC8
.L801B34B8:
    lhu $v0, 0xCA($s0)
    addu $a1, $s3, $zero
    addu $v0, $v0, $s5
    jal RotMatrix
     sh $v0, 0xCA($s0)
    addu $a0, $s3, $zero
    addiu $a1, $s0, 0x48
    jal ApplyMatrixSV
     addiu $a2, $s0, 0x50
    lhu $v0, 0x0($s2)
    lhu $v1, 0x50($s0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(wall_points)
    addiu $at, $at, %lo(wall_points)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lhu $v0, 0x2($s2)
    lhu $v1, 0x52($s0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801F74D2)
    addiu $at, $at, %lo(D_801F74D2)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lhu $v0, 0x4($s2)
    lhu $v1, 0x54($s0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801F74D4)
    addiu $at, $at, %lo(D_801F74D4)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    addiu $s1, $s1, 0x8
    sll $v0, $s4, 3
    slt $v0, $s1, $v0
    bne $v0, $zero, .L801B34B8
     addiu $a0, $s0, 0xC8
.L801B3550:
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

# @routine m_hades 801B3578 ClearHadesTrails
# WHAT IT DOES: Empties all trails. Nothing is known to call it.
# HOW: Their sizes are cleared too, so each trail would need its size again.
# Entry: nothing. Exit: nothing.
.section .text.ClearHadesTrails, "ax", @progbits
.globl ClearHadesTrails
ClearHadesTrails:
    addiu $a3, $zero, -0x1
    lui $v0, %hi(trails)
    addiu $v0, $v0, %lo(trails)
    addiu $a2, $v0, 0x14
    addu $a1, $zero, $zero
    addu $a0, $v0, $zero
.L801B3590:
    ori $v1, $zero, 0x3F
    addiu $v0, $a2, 0xFC
    sw $zero, 0xC($a0)
    sw $zero, 0x8($a0)
    sw $zero, 0x4($a0)
    lui $at, %hi(trails)
    addiu $at, $at, %lo(trails)
    addu $at, $at, $a1
    sw $zero, 0x0($at)
    lui $at, %hi(D_801F1260)
    addiu $at, $at, %lo(D_801F1260)
    addu $at, $at, $a1
    sw $a3, 0x0($at)
.L801B35C4:
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B35C4
     addiu $v0, $v0, -0x4
    addiu $a2, $a2, 0x114
    addiu $a1, $a1, 0x114
    slti $v0, $a1, 0x2280
    bne $v0, $zero, .L801B3590
     addiu $a0, $a0, 0x114
    jr $ra
     nop

# @routine m_hades 801B35F0 AddHadesTrailPoint
# WHAT IT DOES: Adds a point to a trail.
# HOW: The trail goes round in its table. When it is full, the oldest point falls out.
# Entry: the trail, the point, which must stay where it is. Exit: nothing.
.section .text.AddHadesTrailPoint, "ax", @progbits
.globl AddHadesTrailPoint
AddHadesTrailPoint:
    lw $t0, 0x4($a0)
    lw $v1, 0x0($a0)
    lw $a3, 0x8($a0)
    addu $a2, $v1, $zero
    sll $v0, $a2, 2
    addiu $a2, $a2, 0x1
    sw $v1, 0x10($a0)
    lw $v1, 0xC($a0)
    addu $v0, $v0, $a0
    sw $a1, 0x14($v0)
    slt $v0, $a2, $v1
    bne $v0, $zero, .L801B3628
     addiu $a3, $a3, 0x1
    addu $a2, $zero, $zero
.L801B3628:
    slt $v0, $a3, $v1
    bne $v0, $zero, .L801B3638
     nop
    addu $a3, $v1, $zero
.L801B3638:
    bne $a2, $t0, .L801B3654
     sw $a2, 0x0($a0)
    addiu $t0, $t0, 0x1
    slt $v0, $t0, $v1
    bne $v0, $zero, .L801B3654
     addiu $a3, $a3, -0x1
    addu $t0, $zero, $zero
.L801B3654:
    sw $t0, 0x4($a0)
    sw $a3, 0x8($a0)
    jr $ra
     sw $v1, 0xC($a0)
