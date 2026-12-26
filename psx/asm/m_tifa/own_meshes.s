# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tifa 801B05A8 DrawDolphinFaces
# WHAT IT DOES: Draws the faces of the dolphin: triangles with a colour at each corner.
# HOW: A face that shows its back is left out. The colours go towards the far colour by the fade, and a face that fades is half
#      clear. The depth of its middle gives its place in the order.
# Entry: the work record, the points, the list with its count in front, the fade. Exit: the place behind the list; the work
#        record's packet pointer moves on.
.section .text.DrawDolphinFaces, "ax", @progbits
.globl DrawDolphinFaces
DrawDolphinFaces:
    addiu $sp, $sp, -0x8
    addu $t1, $a0, $zero
    addiu $t3, $a2, 0x4
    addu $t4, $zero, $zero
    ori $v1, $zero, 0xE
    lw $t0, 0x10($t1)
    lw $v0, 0xC($t1)
    lw $t7, 0x0($a2)
    nop
    blez $t7, .L801B073C
     subu $t6, $v1, $v0
    lui $t5, 0xFF
    ori $t5, $t5, 0xFFFF
    lui $t8, 0xFF00
    addiu $a2, $a2, 0x14
    addiu $t2, $t0, 0x7
.L801B05E8:
    lhu $a0, 0x0($t3)
    lhu $v1, -0xE($a2)
    lhu $v0, -0xC($a2)
    addu $a0, $a1, $a0
    addu $v1, $a1, $v1
    addu $v0, $a1, $v0
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $t1, 0x1C
    swc2 $24, 0x0($v0)
    lw $v0, 0x1C($t1)
    nop
    blez $v0, .L801B0728
     addiu $a0, $t0, 0x8
    addiu $v1, $t0, 0x10
    addiu $v0, $t0, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $t1, 0x24
    swc2 $7, 0x0($v0)
    addiu $v1, $t3, 0x8
    addiu $v0, $t3, 0xC
    lwc2 $20, 0x0($v1)
    lwc2 $21, 0x0($v0)
    lwc2 $22, 0x0($a2)
    lwc2 $6, 0x0($a2)
    mtc2 $a3, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $a0, $t0, 0x4
    addiu $v1, $t0, 0xC
    addiu $v0, $t0, 0x14
    swc2 $20, 0x0($a0)
    swc2 $21, 0x0($v1)
    swc2 $22, 0x0($v0)
    ori $v0, $zero, 0x6
    beq $a3, $zero, .L801B06C4
     sb $v0, -0x4($t2)
    j .L801B06C8
     ori $v0, $zero, 0x32
.L801B06C4:
    ori $v0, $zero, 0x30
.L801B06C8:
    sb $v0, 0x0($t2)
    addiu $t2, $t2, 0x1C
    and $a0, $t0, $t5
    lw $v0, 0x24($t1)
    lw $v1, 0x8($t1)
    srav $v0, $v0, $t6
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t0)
    lw $v0, 0x0($v0)
    and $v1, $v1, $t8
    and $v0, $v0, $t5
    or $v1, $v1, $v0
    sw $v1, 0x0($t0)
    lw $v1, 0x24($t1)
    lw $v0, 0x8($t1)
    srav $v1, $v1, $t6
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t0, $t0, 0x1C
    and $v0, $v0, $t8
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B0728:
    addiu $t4, $t4, 0x1
    addiu $a2, $a2, 0x14
    slt $v0, $t4, $t7
    bne $v0, $zero, .L801B05E8
     addiu $t3, $t3, 0x14
.L801B073C:
    sw $t0, 0x10($t1)
    addu $v0, $t3, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_tifa 801B0750 DrawDolphinModel
# WHAT IT DOES: Draws one shape of the dolphin.
# HOW: Finds the list of faces behind the model's own points, which are not used: the points come from the shape that the caller
#      chose. The stack goes to the fast RAM while the faces are drawn.
# Entry: the work record, the fade. Exit: the place behind the last packet.
.section .text.DrawDolphinModel, "ax", @progbits
.globl DrawDolphinModel
DrawDolphinModel:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addu $a3, $a1, $zero
    sw $ra, 0x14($sp)
    lw $v0, 0x4($s0)
    lui $v1, 0xFFFF
    lw $a2, 0x0($v0)
    lui $t1, 0x1F80
    ori $t1, $t1, 0x3FC
    addiu $a2, $a2, 0x4
    addu $a2, $a2, $v0
    lw $v0, 0x0($a2)
    lw $a1, 0x0($s0)
    and $v0, $v0, $v1
    sw $v0, 0x18($s0)
    addu $t0, $t1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal DrawDolphinFaces
     addiu $a2, $a2, 0x8
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    lw $v0, 0x10($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tifa 801B07C8 TifaMeshTrianglesDraw
# WHAT IT DOES: Draws the textured triangles of a mesh.
# HOW: A face is left out when a corner lies too far out, or when it shows its back and not both sides are wanted. Its grey either is mixed
#      with the far colour or, by an option, becomes the far colour itself. The depth of its middle gives its place in the
#      order.
# Entry: the work record, the points, the list with its count in front, the fade. Exit: the place behind the list; the work
#        record's packet pointer moves on.
.section .text.TifaMeshTrianglesDraw, "ax", @progbits
.globl TifaMeshTrianglesDraw
TifaMeshTrianglesDraw:
    addiu $sp, $sp, -0x18
    addu $t0, $a0, $zero
    sw $s2, 0x10($sp)
    addu $s2, $a3, $zero
    addiu $t7, $a2, 0x4
    addu $t3, $zero, $zero
    ori $v0, $zero, 0xE
    sw $s1, 0xC($sp)
    sw $s0, 0x8($sp)
    lw $t1, 0x10($t0)
    lw $v1, 0xC($t0)
    lhu $s0, 0x0($a2)
    lw $t9, 0x14($t0)
    beq $s0, $zero, .L801B09DC
     subu $a3, $v0, $v1
    lui $t8, 0xFF
    ori $t8, $t8, 0xFFFF
    lui $s1, 0xFF00
    addiu $a2, $a2, 0xA
    addiu $t2, $t1, 0x7
.L801B0818:
    lhu $a0, 0x0($t7)
    lhu $v1, -0x4($a2)
    lhu $v0, -0x2($a2)
    addu $a0, $a1, $a0
    addu $v1, $a1, $v1
    addu $v0, $a1, $v0
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    ori $v0, $zero, 0x7
    sb $v0, -0x4($t2)
    lhu $v0, 0x6($a2)
    lw $v1, 0x18($t0)
    nop
    or $v0, $v0, $v1
    sw $v0, 0xD($t2)
    lw $v0, 0x2($a2)
    nop
    sw $v0, 0x5($t2)
    addiu $v0, $t0, 0x2C
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x2C($t0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B09C8
     nop
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, 0x8($a2)
    nop
    sh $v0, 0x15($t2)
    addiu $v0, $t0, 0x1C
    swc2 $24, 0x0($v0)
    lw $v0, 0x1C($t0)
    nop
    bgtz $v0, .L801B08DC
     addiu $a0, $t1, 0x8
    andi $v0, $t9, 0x1
    beq $v0, $zero, .L801B09C8
     nop
.L801B08DC:
    addiu $v1, $t1, 0x10
    addiu $v0, $t1, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $t0, 0x24
    swc2 $7, 0x0($v0)
    lbu $a0, 0x0($a2)
    andi $v0, $t9, 0x2
    beq $v0, $zero, .L801B0934
     sll $v0, $a0, 16
    sll $t4, $a0, 4
    sll $t5, $a0, 4
    sll $t6, $a0, 4
    .word 0x48CCA800         # ctc2 $t4, $21
    .word 0x48CDB000         # ctc2 $t5, $22
    .word 0x48CEB800         # ctc2 $t6, $23
    j .L801B0948
     addiu $v0, $t0, 0x30
.L801B0934:
    sll $v1, $a0, 8
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    sw $v0, 0x30($t0)
    addiu $v0, $t0, 0x30
.L801B0948:
    lwc2 $6, 0x0($v0)
    mtc2 $s2, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $t1, 0x4
    swc2 $22, 0x0($v0)
    ori $v0, $zero, 0x24
    sb $v0, 0x0($t2)
    addiu $t2, $t2, 0x20
    and $a0, $t1, $t8
    lw $v0, 0x24($t0)
    lw $v1, 0x8($t0)
    srav $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s1
    and $v0, $v0, $t8
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v1, 0x24($t0)
    lw $v0, 0x8($t0)
    srav $v1, $v1, $a3
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t1, $t1, 0x20
    and $v0, $v0, $s1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B09C8:
    addiu $t3, $t3, 0x1
    addiu $a2, $a2, 0x10
    slt $v0, $t3, $s0
    bne $v0, $zero, .L801B0818
     addiu $t7, $t7, 0x10
.L801B09DC:
    sw $t1, 0x10($t0)
    addu $v0, $t7, $zero
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tifa 801B09FC TifaMeshQuadsDraw
# WHAT IT DOES: Draws the textured quads of a mesh.
# HOW: The same as for the triangles. The fourth corner is copied to the work record and goes through the view on its own.
# Entry: the work record, the points, the list with its count in front, the fade. Exit: the place behind the list; the work
#        record's packet pointer moves on.
.section .text.TifaMeshQuadsDraw, "ax", @progbits
.globl TifaMeshQuadsDraw
TifaMeshQuadsDraw:
    addiu $sp, $sp, -0x20
    addu $t0, $a0, $zero
    addu $t7, $a1, $zero
    sw $s5, 0x1C($sp)
    addu $s5, $a3, $zero
    addiu $t9, $a2, 0x4
    addu $t8, $zero, $zero
    ori $v0, $zero, 0xE
    sw $s4, 0x18($sp)
    sw $s3, 0x14($sp)
    sw $s2, 0x10($sp)
    sw $s1, 0xC($sp)
    sw $s0, 0x8($sp)
    lw $t2, 0x10($t0)
    lw $v1, 0xC($t0)
    lw $s2, 0x0($a2)
    lw $s0, 0x14($t0)
    blez $s2, .L801B0C78
     subu $s1, $v0, $v1
    addiu $s4, $t0, 0x4C
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $s3, 0xFF00
    addiu $t1, $a2, 0x16
    addiu $t3, $t2, 0x7
.L801B0A60:
    lhu $a0, 0x0($t9)
    lhu $v1, -0x10($t1)
    lhu $v0, -0xE($t1)
    addu $a0, $t7, $a0
    addu $v1, $t7, $v1
    addu $v0, $t7, $v0
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lhu $v0, -0xC($t1)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x4F($t0)
    swr $v1, 0x4C($t0)
    swl $a0, 0x53($t0)
    swr $a0, 0x50($t0)
    ori $v0, $zero, 0x9
    sb $v0, -0x4($t3)
    lhu $v0, -0x6($t1)
    lw $v1, 0x18($t0)
    nop
    or $v0, $v0, $v1
    sw $v0, 0xD($t3)
    lw $v0, -0xA($t1)
    nop
    sw $v0, 0x5($t3)
    addiu $v0, $t0, 0x2C
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x2C($t0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0C64
     nop
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, -0x4($t1)
    nop
    sh $v0, 0x15($t3)
    lhu $v0, -0x2($t1)
    nop
    sh $v0, 0x1D($t3)
    addiu $v0, $t0, 0x1C
    swc2 $24, 0x0($v0)
    lw $v0, 0x1C($t0)
    nop
    bgtz $v0, .L801B0B5C
     addiu $a0, $t2, 0x8
    andi $v0, $s0, 0x1
    beq $v0, $zero, .L801B0C64
     nop
.L801B0B5C:
    addiu $v1, $t2, 0x10
    addiu $v0, $t2, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    lwc2 $0, 0x0($s4)
    lwc2 $1, 0x4($s4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $t2, 0x20
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $t0, 0x24
    swc2 $7, 0x0($v0)
    lbu $a0, 0x0($t1)
    andi $v0, $s0, 0x2
    beq $v0, $zero, .L801B0BD0
     sll $v0, $a0, 16
    sll $t4, $a0, 4
    sll $t5, $a0, 4
    sll $t6, $a0, 4
    .word 0x48CCA800         # ctc2 $t4, $21
    .word 0x48CDB000         # ctc2 $t5, $22
    .word 0x48CEB800         # ctc2 $t6, $23
    j .L801B0BE4
     addiu $v0, $t0, 0x30
.L801B0BD0:
    sll $v1, $a0, 8
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    sw $v0, 0x30($t0)
    addiu $v0, $t0, 0x30
.L801B0BE4:
    lwc2 $6, 0x0($v0)
    mtc2 $s5, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $t2, 0x4
    swc2 $22, 0x0($v0)
    ori $v0, $zero, 0x2C
    sb $v0, 0x0($t3)
    addiu $t3, $t3, 0x28
    and $a0, $t2, $a3
    lw $v0, 0x24($t0)
    lw $v1, 0x8($t0)
    srav $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t2)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s3
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($t2)
    lw $v1, 0x24($t0)
    lw $v0, 0x8($t0)
    srav $v1, $v1, $s1
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t2, $t2, 0x28
    and $v0, $v0, $s3
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B0C64:
    addiu $t8, $t8, 0x1
    addiu $t1, $t1, 0x14
    slt $v0, $t8, $s2
    bne $v0, $zero, .L801B0A60
     addiu $t9, $t9, 0x14
.L801B0C78:
    sw $t2, 0x10($t0)
    addu $v0, $t9, $zero
    lw $s5, 0x1C($sp)
    lw $s4, 0x18($sp)
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tifa 801B0CA4 TifaMeshDraw
# WHAT IT DOES: Draws a mesh of textured triangles and quads.
# HOW: The points come first in the model, then the triangles with the texture page, then the quads. The stack goes to the
#      fast RAM while the faces are drawn.
# Entry: the work record, the fade. Exit: the place behind the last packet.
.section .text.TifaMeshDraw, "ax", @progbits
.globl TifaMeshDraw
TifaMeshDraw:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $ra, 0x1C($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x4($s1)
    lui $v1, 0xFFFF
    lw $a2, 0x0($s0)
    addiu $s0, $s0, 0x4
    addu $a2, $s0, $a2
    lw $v0, 0x0($a2)
    lui $t1, 0x1F80
    ori $t1, $t1, 0x3FC
    and $v0, $v0, $v1
    sw $v0, 0x18($s1)
    addu $t0, $t1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    addu $a1, $s0, $zero
    jal TifaMeshTrianglesDraw
     addu $a3, $s2, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal TifaMeshQuadsDraw
     addu $a3, $s2, $zero
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    lw $v0, 0x10($s1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
