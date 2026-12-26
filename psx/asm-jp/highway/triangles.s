# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @behaves highway 800B3BFC DrawChasePlainMeshes
# WHAT IT DOES: draws the triangles of a model without textures.
# HOW: a triangle that shows its back, or lies too near or too far, is left out. Each corner's colour is mixed with
#      that of the mist by the cue the processor worked out for the corner. The original is assembly.
#      The first corner is in the packet before the last test, so it stays there when nothing is drawn.
# Entry: the request with the triangles, the next packet and the ordering table. Exit: the next free packet.
.section .text.DrawChasePlainMeshes, "ax", @progbits
.globl DrawChasePlainMeshes
DrawChasePlainMeshes:
    lw $a3, 0xC($a0)
    lw $a2, 0x8($a0)
    lw $a1, 0x4($a0)
    lw $a0, 0x0($a0)
    lh $v1, 0x4($a3)
    nop
.L800B3C14:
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
    bltz $t0, .L800B3D10
     .word 0x4B58002D         # cop2 0x158002D
    mfc2 $t7, $7
    nop
    blez $t7, .L800B3D10
     addu $t0, $t7, $zero
    addi $t0, $t0, -0x1000
    bgtz $t0, .L800B3D10
     swc2 $12, 0x8($a1)
    swc2 $13, 0x10($a1)
    swc2 $14, 0x18($a1)
    lwc2 $6, 0x20($a0)
    sll $t7, $t7, 2
    add $t7, $t7, $a2
    .word 0x4A780010         # cop2 0x0780010
    swc2 $22, 0x14($a1)
    mtc2 $t3, $8
    lwc2 $6, 0x1C($a0)
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    swc2 $22, 0xC($a1)
    mtc2 $t2, $8
    lwc2 $6, 0x18($a0)
    nop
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
.L800B3D10:
    addi $a0, $a0, 0x24
    addi $v1, $v1, -0x1
    bne $zero, $v1, .L800B3C14
     addu $v0, $a1, $zero
    jr $ra
     nop

# @behaves highway 800B3D28 DrawChaseFarPlainMeshes
# WHAT IT DOES: draws the triangles of a model without textures that stands far away.
# HOW: a triangle that shows its back is left out. All go to one place of the ordering table and keep their colours.
#      The cues of two corners are read and not used. The original is assembly.
# Entry: the request with the triangles, the next packet and the place in the ordering table. Exit: the next free
#      packet.
.section .text.DrawChaseFarPlainMeshes, "ax", @progbits
.globl DrawChaseFarPlainMeshes
DrawChaseFarPlainMeshes:
    lw $a3, 0xC($a0)
    lw $a2, 0x8($a0)
    lw $a1, 0x4($a0)
    lw $a0, 0x0($a0)
    lh $v1, 0x4($a3)
    nop
.L800B3D40:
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
    bltz $t0, .L800B3DEC
     addu $t7, $a2, $zero
    swc2 $12, 0x8($a1)
    swc2 $13, 0x10($a1)
    swc2 $14, 0x18($a1)
    lw $t6, 0x20($a0)
    lw $t5, 0x1C($a0)
    lw $t4, 0x18($a0)
    sw $t6, 0x14($a1)
    sw $t5, 0xC($a1)
    sw $t4, 0x4($a1)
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
.L800B3DEC:
    addi $a0, $a0, 0x24
    addi $v1, $v1, -0x1
    bne $zero, $v1, .L800B3D40
     addu $v0, $a1, $zero
    jr $ra
     nop

# @behaves highway 800B3E04 DrawChaseShadedMeshAtOrder
# WHAT IT DOES: draws a triangle with a texture and a colour for each corner that goes to one place of the ordering
#      table. Nothing is known to call it.
# HOW: all three corners get the same grey. A triangle that shows its back is left out. The original is assembly.
# Entry: the triangle, the packet and the place in the ordering table. Exit: the next free packet.
.section .text.DrawChaseShadedMeshAtOrder, "ax", @progbits
.globl DrawChaseShadedMeshAtOrder
DrawChaseShadedMeshAtOrder:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x8($a0)
    lwc2 $3, 0xC($a0)
    lwc2 $4, 0x10($a0)
    lwc2 $5, 0x14($a0)
    .word 0x4A280030         # cop2 0x0280030
    .word 0x4B400006         # cop2 0x1400006
    mfc2 $t0, $24
    .word 0x4B58002D         # cop2 0x158002D
    bltz $t0, .L800B3EB4
     addu $t7, $a2, $zero
    swc2 $12, 0x8($a1)
    swc2 $13, 0x14($a1)
    swc2 $14, 0x20($a1)
    lui $t0, 0x3680
    ori $t0, $t0, 0x8080
    sw $t0, 0x4($a1)
    sw $t0, 0x10($a1)
    sw $t0, 0x1C($a1)
    lw $t5, 0x1C($a0)
    lw $t6, 0x20($a0)
    lw $t4, 0x24($a0)
    sw $t5, 0xC($a1)
    sw $t6, 0x18($a1)
    sw $t4, 0x24($a1)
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
.L800B3EB4:
    addu $v0, $a1, $zero
    jr $ra
     nop

# @behaves highway 800B3EC0 DrawChaseFarTexturedMesh
# WHAT IT DOES: draws a triangle with a texture that stands far away.
# HOW: it goes to one place of the ordering table. A triangle that shows its back is left out. The original is
#      assembly.
#      The first corner is in the packet before the last test, so it stays there when nothing is drawn.
# Entry: the triangle, the packet and the place in the ordering table. Exit: the next free packet.
.section .text.DrawChaseFarTexturedMesh, "ax", @progbits
.globl DrawChaseFarTexturedMesh
DrawChaseFarTexturedMesh:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x8($a0)
    lwc2 $3, 0xC($a0)
    lwc2 $4, 0x10($a0)
    lwc2 $5, 0x14($a0)
    .word 0x4A280030         # cop2 0x0280030
    .word 0x4B400006         # cop2 0x1400006
    mfc2 $t0, $24
    .word 0x4B58002D         # cop2 0x158002D
    bltz $t0, .L800B3F68
     swc2 $12, 0x8($a1)
    swc2 $13, 0x10($a1)
    swc2 $14, 0x18($a1)
    lui $t0, 0x2680
    ori $t0, $t0, 0x8080
    addu $t7, $a2, $zero
    sw $t0, 0x4($a1)
    lw $t5, 0x1C($a0)
    lw $t6, 0x20($a0)
    lw $t4, 0x24($a0)
    sw $t5, 0xC($a1)
    sw $t6, 0x14($a1)
    sw $t4, 0x1C($a1)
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
    addi $a1, $a1, 0x20
.L800B3F68:
    addu $v0, $a1, $zero
    jr $ra
     nop

# @behaves highway 800B3F74 DrawChaseShadedMesh
# WHAT IT DOES: draws a triangle with a texture and a colour for each corner by its depth. Nothing is known to call it.
# HOW: all three corners get the same grey. A triangle that shows its back or lies too near is left out. The original
#      is assembly.
#      The first corner is in the packet before the last test, so it stays there when nothing is drawn.
# Entry: the triangle, the packet and the ordering table. Exit: the next free packet.
.section .text.DrawChaseShadedMesh, "ax", @progbits
.globl DrawChaseShadedMesh
DrawChaseShadedMesh:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x8($a0)
    lwc2 $3, 0xC($a0)
    lwc2 $4, 0x10($a0)
    lwc2 $5, 0x14($a0)
    .word 0x4A280030         # cop2 0x0280030
    .word 0x4B400006         # cop2 0x1400006
    mfc2 $t0, $24
    nop
    bltz $t0, .L800B4040
     .word 0x4B58002D         # cop2 0x158002D
    mfc2 $t7, $7
    nop
    blez $t7, .L800B4040
     swc2 $12, 0x8($a1)
    swc2 $13, 0x14($a1)
    swc2 $14, 0x20($a1)
    sll $t7, $t7, 2
    add $t7, $t7, $a2
    lui $t6, 0x3680
    ori $t6, $t6, 0x8080
    nop
    sw $t6, 0x4($a1)
    sw $t6, 0x10($a1)
    sw $t6, 0x1C($a1)
    lw $t5, 0x1C($a0)
    lw $t6, 0x20($a0)
    sw $t5, 0xC($a1)
    sw $t6, 0x18($a1)
    lw $t5, 0x24($a0)
    nop
    sw $t5, 0x24($a1)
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
.L800B4040:
    addu $v0, $a1, $zero
    jr $ra
     nop

# @behaves highway 800B404C DrawChaseTexturedMesh
# WHAT IT DOES: draws a triangle with a texture by its depth.
# HOW: a triangle that shows its back or lies too near is left out. The original is assembly.
#      The first corner is in the packet before the last test, so it stays there when nothing is drawn.
# Entry: the triangle, the packet and the ordering table. Exit: the next free packet.
.section .text.DrawChaseTexturedMesh, "ax", @progbits
.globl DrawChaseTexturedMesh
DrawChaseTexturedMesh:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x8($a0)
    lwc2 $3, 0xC($a0)
    lwc2 $4, 0x10($a0)
    lwc2 $5, 0x14($a0)
    .word 0x4A280030         # cop2 0x0280030
    .word 0x4B400006         # cop2 0x1400006
    mfc2 $t0, $24
    nop
    bltz $t0, .L800B4108
     .word 0x4B58002D         # cop2 0x158002D
    mfc2 $t7, $7
    lui $t6, 0x2680
    ori $t6, $t6, 0x8080
    blez $t7, .L800B4108
     swc2 $12, 0x8($a1)
    swc2 $13, 0x10($a1)
    swc2 $14, 0x18($a1)
    sll $t7, $t7, 2
    add $t7, $t7, $a2
    sw $t6, 0x4($a1)
    lw $t5, 0x1C($a0)
    lw $t6, 0x20($a0)
    sw $t5, 0xC($a1)
    sw $t6, 0x14($a1)
    lw $t5, 0x24($a0)
    nop
    sw $t5, 0x1C($a1)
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
    addi $a1, $a1, 0x20
.L800B4108:
    addu $v0, $a1, $zero
    jr $ra
     nop

# @routine highway 800B4114 ProjectChaseCorners
# WHAT IT DOES: puts three points on the screen. Nothing is known to call it.
# HOW: all three together.
# Entry: the points, and where their places on the screen go. Exit: three pairs of x and y.
.section .text.ProjectChaseCorners, "ax", @progbits
.globl ProjectChaseCorners
ProjectChaseCorners:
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
    jr $ra
     nop

# @behaves highway 800B414C GiveRoadPacketPicture
# WHAT IT DOES: gives the packet of a piece of road its picture, unless the piece lies too far away. Nothing is known
#      to call it.
# HOW: takes the largest of four depths, two of each edge. The third value handed over is not used. The original is
#      assembly.
# Entry: edges = the two edges with the room between them, as they lie in the fast RAM, the picture and the packet.
# Exit: the packet's texture words.
.section .text.GiveRoadPacketPicture, "ax", @progbits
.globl GiveRoadPacketPicture
GiveRoadPacketPicture:
    lw $t0, 0x10($a0)
    lw $t1, 0x14($a0)
    addu $v0, $t0, $zero
    sub $t2, $t1, $t0
    bltz $t2, .L800B4168
     nop
    addu $v0, $t1, $zero
.L800B4168:
    lw $t1, 0x50($a0)
    nop
    sub $t2, $t1, $v0
    bltz $t2, .L800B4180
     nop
    addu $v0, $t1, $zero
.L800B4180:
    lw $t1, 0x54($a0)
    ori $t3, $zero, 0x1000
    sub $t2, $t1, $v0
    bltz $t2, .L800B4198
     nop
    addu $v0, $t1, $zero
.L800B4198:
    sub $t3, $t3, $v0
    bltz $t3, .L800B41C0
     lw $t0, 0x0($a1)
    lw $t1, 0x4($a1)
    lw $t2, 0x8($a1)
    lw $t3, 0xC($a1)
    sw $t0, 0xC($a3)
    sw $t1, 0x14($a3)
    sw $t2, 0x1C($a3)
    sw $t3, 0x24($a3)
.L800B41C0:
    jr $ra
     nop
