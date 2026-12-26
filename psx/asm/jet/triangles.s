# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @behaves jet 800A83F0 CoasterProjectCorners
# WHAT IT DOES: Puts the eight corners of a target on the screen.
# HOW: Three at a time, twice, and then the last two together with the values behind them, which are not kept. The
#      original is written by hand.
# Entry: the corners, and where their places on the screen go. Exit: eight pairs of x and y.
.section .text.CoasterProjectCorners, "ax", @progbits
.globl CoasterProjectCorners
CoasterProjectCorners:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x8($a0)
    lwc2 $3, 0xC($a0)
    lwc2 $4, 0x10($a0)
    lwc2 $5, 0x14($a0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    swc2 $12, 0x0($a1)
    swc2 $13, 0x4($a1)
    swc2 $14, 0x8($a1)
    ori $t0, $zero, 0x18
    ori $t1, $zero, 0xC
    add $a0, $a0, $t0
    add $a1, $a1, $t1
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x8($a0)
    lwc2 $3, 0xC($a0)
    lwc2 $4, 0x10($a0)
    lwc2 $5, 0x14($a0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    swc2 $12, 0x0($a1)
    swc2 $13, 0x4($a1)
    swc2 $14, 0x8($a1)
    ori $t0, $zero, 0x18
    ori $t1, $zero, 0xC
    add $a0, $a0, $t0
    add $a1, $a1, $t1
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x8($a0)
    lwc2 $3, 0xC($a0)
    lwc2 $4, 0x10($a0)
    lwc2 $5, 0x14($a0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    swc2 $12, 0x0($a1)
    swc2 $13, 0x4($a1)
    jr $ra
     nop

# @behaves jet 800A84DC CoasterDrawModelTriangles
# WHAT IT DOES: Draws the triangles of a model.
# HOW: A triangle that shows its back, or lies too near or too far, is left out. Each corner's colour is mixed with
#      that of the distance by the cue the processor worked out for the corner. The original is written
#      by hand.
#      The first corner is in the packet before the last test, so it stays there when nothing is drawn.
# Entry: the request with the model, the next packet and the table. Exit: the next free packet.
.section .text.CoasterDrawModelTriangles, "ax", @progbits
.globl CoasterDrawModelTriangles
CoasterDrawModelTriangles:
    lw $a3, 0xC($a0)
    lw $a2, 0x8($a0)
    lw $a1, 0x4($a0)
    lw $a0, 0x0($a0)
    lh $v1, 0x4($a3)
    nop
.L800A84F4:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    .word 0x4A180001         # cop2 0x0180001
    mfc2 $t2, $8
    lwc2 $0, 0x8($a0)
    lwc2 $1, 0xC($a0)
    .word 0x4A180001         # cop2 0x0180001
    mfc2 $t3, $8
    lwc2 $0, 0x10($a0)
    lwc2 $1, 0x14($a0)
    .word 0x4A180001         # cop2 0x0180001
    .word 0x4B400006         # cop2 0x1400006
    mfc2 $t0, $24
    nop
    bltz $t0, .L800A85EC
     .word 0x4B58002D         # cop2 0x158002D
    mfc2 $t7, $7
    nop
    blez $t7, .L800A85EC
     addu $t0, $t7, $zero
    addi $t0, $t0, -0x1000
    bgtz $t0, .L800A85EC
     swc2 $12, 0x8($a1)
    swc2 $13, 0x10($a1)
    swc2 $14, 0x18($a1)
    lwc2 $6, 0x20($a0)
    sll $t7, $t7, 2
    add $t7, $t7, $a2
    nop
    .word 0x4A780010         # cop2 0x0780010
    mtc2 $t3, $8
    lwc2 $6, 0x1C($a0)
    swc2 $22, 0x14($a1)
    nop
    .word 0x4A780010         # cop2 0x0780010
    mtc2 $t2, $8
    lwc2 $6, 0x18($a0)
    swc2 $22, 0xC($a1)
    nop
    .word 0x4A780010         # cop2 0x0780010
    mfc2 $t6, $22
    nop
    sb $t6, 0x4($a1)
    sw $t6, 0x4($a1)
    lw $t1, 0x0($t7)
    lw $t0, 0x0($a1)
    addu $t3, $t1, $zero
    lui $at, 0xFF00
    and $t0, $t0, $at
    lui $at, 0xFF
    ori $at, $at, 0xFFFF
    and $t1, $t1, $at
    or $t2, $t0, $t1
    sw $t2, 0x0($a1)
    lui $at, 0xFF
    ori $at, $at, 0xFFFF
    and $a1, $a1, $at
    lui $at, 0xFF00
    and $t3, $t3, $at
    or $t2, $a1, $t3
    sw $t2, 0x0($t7)
    addi $a1, $a1, 0x1C
.L800A85EC:
    addi $a0, $a0, 0x24
    addi $v1, $v1, -0x1
    bne $zero, $v1, .L800A84F4
     addu $v0, $a1, $zero
    jr $ra
     nop

# @behaves jet 800A8604 CoasterDrawShotTriangles
# WHAT IT DOES: Draws the triangles of the model that is shown over the picture.
# HOW: A triangle that shows its back, or lies too near or too far, is left out. Each corner's colour is mixed with
#      that of the distance by the cue the processor worked out for the corner. Its place in the
#      table is a sixteenth of its depth. The original is written by hand.
# Entry: the request with the model, the next packet and the table. Exit: the next free packet.
.section .text.CoasterDrawShotTriangles, "ax", @progbits
.globl CoasterDrawShotTriangles
CoasterDrawShotTriangles:
    lw $a3, 0xC($a0)
    lw $a2, 0x8($a0)
    lw $a1, 0x4($a0)
    lw $a0, 0x0($a0)
    lh $v1, 0x4($a3)
    nop
.L800A861C:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    .word 0x4A180001         # cop2 0x0180001
    mfc2 $t2, $8
    lwc2 $0, 0x8($a0)
    lwc2 $1, 0xC($a0)
    .word 0x4A180001         # cop2 0x0180001
    mfc2 $t3, $8
    lwc2 $0, 0x10($a0)
    lwc2 $1, 0x14($a0)
    .word 0x4A180001         # cop2 0x0180001
    .word 0x4B400006         # cop2 0x1400006
    mfc2 $t0, $24
    nop
    bltz $t0, .L800A871C
     .word 0x4B58002D         # cop2 0x158002D
    mfc2 $t7, $7
    nop
    srl $t7, $t7, 4
    nop
    blez $t7, .L800A871C
     addu $t0, $t7, $zero
    addi $t0, $t0, -0x1000
    bgtz $t0, .L800A871C
     swc2 $12, 0x8($a1)
    swc2 $13, 0x10($a1)
    swc2 $14, 0x18($a1)
    lwc2 $6, 0x20($a0)
    sll $t7, $t7, 2
    add $t7, $t7, $a2
    nop
    .word 0x4A780010         # cop2 0x0780010
    mtc2 $t3, $8
    lwc2 $6, 0x1C($a0)
    swc2 $22, 0x14($a1)
    nop
    .word 0x4A780010         # cop2 0x0780010
    mtc2 $t2, $8
    lwc2 $6, 0x18($a0)
    swc2 $22, 0xC($a1)
    nop
    .word 0x4A780010         # cop2 0x0780010
    mfc2 $t6, $22
    nop
    sb $t6, 0x4($a1)
    sw $t6, 0x4($a1)
    lw $t1, 0x0($t7)
    lw $t0, 0x0($a1)
    addu $t3, $t1, $zero
    lui $at, 0xFF00
    and $t0, $t0, $at
    lui $at, 0xFF
    ori $at, $at, 0xFFFF
    and $t1, $t1, $at
    or $t2, $t0, $t1
    sw $t2, 0x0($a1)
    lui $at, 0xFF
    ori $at, $at, 0xFFFF
    and $a1, $a1, $at
    lui $at, 0xFF00
    and $t3, $t3, $at
    or $t2, $a1, $t3
    sw $t2, 0x0($t7)
    addi $a1, $a1, 0x1C
.L800A871C:
    addi $a0, $a0, 0x24
    addi $v1, $v1, -0x1
    bne $zero, $v1, .L800A861C
     addu $v0, $a1, $zero
    jr $ra
     nop

# @behaves jet 800A8734 CoasterDrawTriangle
# WHAT IT DOES: Draws one triangle of the track or the land.
# HOW: As CoasterDrawModelTriangles does with each triangle of a model, but only up to a depth of 4000. The original is written by
#      hand.
#      The first corner is in the packet before the last test, so it stays there when nothing is drawn.
# Entry: the triangle, the packet, the ordering table, and the triangle once more, which is not used. Exit: the next
#      free packet, which is the same one when nothing was drawn.
.section .text.CoasterDrawTriangle, "ax", @progbits
.globl CoasterDrawTriangle
CoasterDrawTriangle:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    .word 0x4A180001         # cop2 0x0180001
    mfc2 $t2, $8
    lwc2 $0, 0x8($a0)
    lwc2 $1, 0xC($a0)
    .word 0x4A180001         # cop2 0x0180001
    mfc2 $t3, $8
    lwc2 $0, 0x10($a0)
    lwc2 $1, 0x14($a0)
    .word 0x4A180001         # cop2 0x0180001
    .word 0x4B400006         # cop2 0x1400006
    mfc2 $t0, $24
    nop
    bltz $t0, .L800A8820
     .word 0x4B58002D         # cop2 0x158002D
    mfc2 $t7, $7
    nop
    blez $t7, .L800A8820
     addu $t6, $t7, $zero
    addi $t6, $t6, -0xFA0
    bgtz $t6, .L800A8820
     swc2 $12, 0x8($a1)
    swc2 $13, 0x10($a1)
    swc2 $14, 0x18($a1)
    lwc2 $6, 0x20($a0)
    sll $t7, $t7, 2
    add $t7, $t7, $a2
    .word 0x4A780010         # cop2 0x0780010
    lwc2 $6, 0x1C($a0)
    swc2 $22, 0x14($a1)
    mtc2 $t3, $8
    .word 0x4A780010         # cop2 0x0780010
    lwc2 $6, 0x18($a0)
    swc2 $22, 0xC($a1)
    mtc2 $t2, $8
    .word 0x4A780010         # cop2 0x0780010
    mfc2 $t6, $22
    nop
    sb $t6, 0x4($a1)
    sw $t6, 0x4($a1)
    lw $t1, 0x0($t7)
    lw $t0, 0x0($a1)
    addu $t3, $t1, $zero
    lui $at, 0xFF00
    and $t0, $t0, $at
    lui $at, 0xFF
    ori $at, $at, 0xFFFF
    and $t1, $t1, $at
    or $t2, $t0, $t1
    sw $t2, 0x0($a1)
    lui $at, 0xFF
    ori $at, $at, 0xFFFF
    and $a1, $a1, $at
    lui $at, 0xFF00
    and $t3, $t3, $at
    or $t2, $a1, $t3
    sw $t2, 0x0($t7)
    addi $a1, $a1, 0x1C
.L800A8820:
    addu $v0, $a1, $zero
    jr $ra
     nop

# @behaves jet 800A882C CoasterDrawTrackPiece
# WHAT IT DOES: Draws one piece of the track between two places of the left and the right rail.
# HOW: It reaches 8 places ahead, and its right side is taken one place further on than its left. Three corners go through the geometry processor
#      together, the fourth after them. A piece at a depth of 0 or beyond 4000 is left out. Its grey is mixed with the colour of the distance. The
#      picture is always the same, 32 by 32 texels. The original is written by hand.
#      The first corner is in the packet before the last test, so it stays there when nothing is drawn.
# Entry: the left rail's place, the packet, the ordering table, the right rail's place. Exit: the next free packet, which is the same one when
#      nothing was drawn.
.section .text.CoasterDrawTrackPiece, "ax", @progbits
.globl CoasterDrawTrackPiece
CoasterDrawTrackPiece:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x8($a3)
    lwc2 $3, 0xC($a3)
    lwc2 $4, 0x40($a0)
    lwc2 $5, 0x44($a0)
    .word 0x4A280030         # cop2 0x0280030
    .word 0x4B58002D         # cop2 0x158002D
    mfc2 $t7, $7
    nop
    blez $t7, .L800A8910
     addu $t6, $t7, $zero
    addi $t6, $t6, -0xFA0
    bgtz $t6, .L800A8910
     swc2 $12, 0x8($a1)
    swc2 $13, 0x10($a1)
    swc2 $14, 0x18($a1)
    lwc2 $0, 0x48($a3)
    lwc2 $1, 0x4C($a3)
    .word 0x4A180001         # cop2 0x0180001
    swc2 $14, 0x20($a1)
    ori $t6, $zero, 0x2C
    lui $t5, 0x80
    ori $t5, $t5, 0x8080
    mtc2 $t5, $6
    sll $t7, $t7, 2
    add $t7, $t7, $a2
    .word 0x4A780010         # cop2 0x0780010
    swc2 $22, 0x4($a1)
    sb $t6, 0x7($a1)
    lui $t5, 0x7801
    lui $t6, 0x2C
    ori $t6, $t6, 0x1F
    sw $t5, 0xC($a1)
    sw $t6, 0x14($a1)
    ori $t5, $zero, 0x1F00
    ori $t6, $zero, 0x1F1F
    sw $t5, 0x1C($a1)
    sw $t6, 0x24($a1)
    lw $t1, 0x0($t7)
    lw $t0, 0x0($a1)
    addu $t3, $t1, $zero
    lui $at, 0xFF00
    and $t0, $t0, $at
    lui $at, 0xFF
    ori $at, $at, 0xFFFF
    and $t1, $t1, $at
    or $t2, $t0, $t1
    sw $t2, 0x0($a1)
    lui $at, 0xFF
    ori $at, $at, 0xFFFF
    and $a1, $a1, $at
    lui $at, 0xFF00
    and $t3, $t3, $at
    or $t2, $a1, $t3
    sw $t2, 0x0($t7)
    addi $a1, $a1, 0x28
.L800A8910:
    addu $v0, $a1, $zero
    jr $ra
