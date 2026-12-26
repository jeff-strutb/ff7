# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800ACF90 PrepareSnowboardModels
# WHAT IT DOES: Makes a file of models ready for use: its addresses become real ones.
# HOW: They are counted from the first model. A file that has been here before is left alone.
# Entry: the file. Exit: its flag is set.
.section .text.PrepareSnowboardModels, "ax", @progbits
.globl PrepareSnowboardModels
PrepareSnowboardModels:
    lw $v0, 0x4($a0)
    nop
    bltz $v0, .L800AD004
     addiu $v0, $zero, -0x1
    lw $a3, 0x8($a0)
    addiu $a2, $a0, 0xC
    addiu $a3, $a3, -0x1
    beq $a3, $v0, .L800ACFF4
     srl $v1, $a2, 2
    sll $t0, $v1, 2
    addiu $t1, $zero, -0x1
    addiu $a1, $a0, 0x1C
.L800ACFC0:
    lw $v0, 0x0($a2)
    addiu $a3, $a3, -0x1
    addu $v0, $t0, $v0
    sw $v0, 0x0($a2)
    addiu $a2, $a2, 0x1C
    lw $v0, -0x8($a1)
    lw $v1, 0x0($a1)
    addu $v0, $t0, $v0
    addu $v1, $t0, $v1
    sw $v0, -0x8($a1)
    sw $v1, 0x0($a1)
    bne $a3, $t1, .L800ACFC0
     addiu $a1, $a1, 0x1C
.L800ACFF4:
    lw $v0, 0x4($a0)
    lui $v1, 0x8000
    or $v0, $v0, $v1
    sw $v0, 0x4($a0)
.L800AD004:
    jr $ra
     nop

# @routine snobo2 800AD00C DrawSlopeThings
# WHAT IT DOES: Draws all things on the list of this frame, and empties the list.
# HOW: A thing of kind 0 brings its own matrix, one of kind 1 only its place, the others stand where the last one
#      stood. Tinting goes towards white.
# Entry: the file of models, the ordering table, where the packets go. Exit: the end of the packets.
.section .text.DrawSlopeThings, "ax", @progbits
.globl DrawSlopeThings
DrawSlopeThings:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    lui $s3, %hi(D_1F8002CC)
    ori $a3, $zero, 0xFF
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    addu $t4, $a3, $zero
    addu $t5, $a3, $zero
    addu $t6, $a3, $zero
    sll $t4, $t4, 4
    sll $t5, $t5, 4
    sll $t6, $t6, 4
    .word 0x48CCA800         # ctc2 $t4, $21
    .word 0x48CDB000         # ctc2 $t5, $22
    .word 0x48CEB800         # ctc2 $t6, $23
    lui $s1, %hi(saucer_slope_things)
    addiu $s1, $s1, %lo(saucer_slope_things)
    lui $s2, %hi(saucer_slope_thing_count)
    lh $s2, %lo(saucer_slope_thing_count)($s2)
    addiu $v0, $zero, -0x1
    sw $a0, %lo(D_1F800000)($s3)
    lui $at, %hi(D_1F800008)
    sw $a1, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F8002CC)
    sw $a2, %lo(D_1F8002CC)($at)
    addiu $s2, $s2, -0x1
    beq $s2, $v0, .L800AD130
     nop
    addiu $s0, $s1, 0x20
.L800AD088:
    lh $v0, 0x2($s0)
    nop
    sw $v0, %lo(D_1F800004)($s3)
    lw $v0, 0x4($s0)
    nop
    sw $v0, %lo(D_1F80000C)($s3)
    lw $v0, 0x8($s0)
    nop
    sw $v0, %lo(D_1F800010)($s3)
    lh $v1, 0x0($s0)
    nop
    beq $v1, $zero, .L800AD0CC
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800AD0F8
     nop
    j .L800AD114
     nop
.L800AD0CC:
    addu $t4, $s1, $zero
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
.L800AD0F8:
    addu $t4, $s1, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
.L800AD114:
    jal DrawSnowboardModel
     addu $a0, $s3, $zero
    addiu $s0, $s0, 0x2C
    addiu $s2, $s2, -0x1
    addiu $v0, $zero, -0x1
    bne $s2, $v0, .L800AD088
     addiu $s1, $s1, 0x2C
.L800AD130:
    lw $v0, %lo(D_1F8002CC)($s3)
    lui $at, %hi(saucer_slope_thing_count)
    sh $zero, %lo(saucer_slope_thing_count)($at)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo2 800AD15C DrawSnowboardModel
# WHAT IT DOES: Draws a model with the matrix that is set.
# HOW: Its corners go through the geometry processor three at a time, then the routine for its way of drawing does the
#      faces. A model with more than 84 corners is left out.
# Entry: the values in the fast RAM. Exit: the packets are linked in.
.section .text.DrawSnowboardModel, "ax", @progbits
.globl DrawSnowboardModel
DrawSnowboardModel:
    addiu $sp, $sp, -0x18
    addiu $a1, $a0, 0x14
    sw $ra, 0x10($sp)
    lw $v1, 0x4($a0)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    lw $v1, 0x0($a0)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    addiu $t0, $v0, 0xC
    lw $a2, 0x10($v0)
    lw $v1, 0xC($v0)
    slti $v0, $a2, 0x55
    beq $v0, $zero, .L800AD2B8
     addiu $a3, $a0, 0x164
    addu $t4, $v1, $zero
    addiu $v0, $v1, 0x8
    addu $t5, $v0, $zero
    addiu $v0, $v1, 0x10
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
    addu $t4, $a1, $zero
    addiu $v0, $a0, 0x18
    addu $t5, $v0, $zero
    addiu $v0, $a0, 0x1C
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    addiu $a1, $a0, 0x20
    addu $t4, $a3, $zero
    swc2 $17, 0x0($t4)
    swc2 $18, 0x4($t4)
    swc2 $19, 0x8($t4)
    addiu $a2, $a2, -0x3
    blez $a2, .L800AD290
     addiu $v1, $v1, 0x18
.L800AD214:
    addiu $a3, $a3, 0xC
    addu $t4, $v1, $zero
    addiu $v0, $v1, 0x8
    addu $t5, $v0, $zero
    addiu $v0, $v1, 0x10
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
    addu $t4, $a1, $zero
    addiu $v0, $a1, 0x4
    addu $t5, $v0, $zero
    addiu $v0, $a1, 0x8
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    addiu $a1, $a1, 0xC
    addu $t4, $a3, $zero
    swc2 $17, 0x0($t4)
    swc2 $18, 0x4($t4)
    swc2 $19, 0x8($t4)
    addiu $a2, $a2, -0x3
    bgtz $a2, .L800AD214
     addiu $v1, $v1, 0x18
.L800AD290:
    lhu $v0, 0xC($a0)
    lw $a1, 0x10($t0)
    lw $a2, 0x14($t0)
    sll $v0, $v0, 2
    lui $at, %hi(face_drawers)
    addu $at, $at, $v0
    lw $v0, %lo(face_drawers)($at)
    nop
    jalr $v0
     nop
.L800AD2B8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800AD2C8 DrawShadedFaces
# WHAT IT DOES: Draws the shaded triangles of a model in their own colours.
# HOW: A triangle that shows its back is left out, and one whose average depth is not from 1 to 0xFFF.
# Entry: the values in the fast RAM, the triangles, their number. Exit: the packets are linked in.
.section .text.DrawShadedFaces, "ax", @progbits
.globl DrawShadedFaces
DrawShadedFaces:
    addiu $sp, $sp, -0x20
    addu $a3, $a0, $zero
    addiu $t2, $a2, -0x1
    sw $s2, 0x10($sp)
    addiu $s2, $a3, 0x14
    sw $s1, 0xC($sp)
    sw $s5, 0x1C($sp)
    sw $s4, 0x18($sp)
    sw $s3, 0x14($sp)
    sw $s0, 0x8($sp)
    lw $t1, 0x2CC($a3)
    beq $a2, $zero, .L800AD49C
     addiu $s1, $a3, 0x164
    addiu $s3, $a3, 0x2BC
    lui $s0, 0xFF
    ori $s0, $s0, 0xFFFF
    lui $s4, 0xFF00
    addiu $a1, $a1, 0xC
    addiu $a2, $t1, 0x14
.L800AD314:
    lhu $v0, 0x4($a1)
    lhu $v1, 0x8($a1)
    sll $t0, $v0, 2
    addu $t9, $t0, $s2
    lhu $v0, 0x6($a1)
    lw $s5, 0x0($t9)
    nop
    addu $t4, $s5, $zero
    sll $a0, $v0, 2
    addu $t8, $a0, $s2
    lw $s5, 0x0($t8)
    nop
    addu $t5, $s5, $zero
    sll $v1, $v1, 2
    addu $t3, $v1, $s2
    lw $s5, 0x0($t3)
    nop
    addu $t6, $s5, $zero
    mtc2 $t4, $12
    mtc2 $t6, $14
    mtc2 $t5, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addu $t4, $s3, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x2BC($a3)
    nop
    blez $v0, .L800AD490
     addiu $t2, $t2, -0x1
    addu $v0, $t0, $s1
    lw $v0, 0x0($v0)
    nop
    addu $t4, $v0, $zero
    addu $v0, $a0, $s1
    lw $v0, 0x0($v0)
    nop
    addu $t5, $v0, $zero
    addu $v0, $v1, $s1
    lw $v0, 0x0($v0)
    nop
    addu $t6, $v0, $zero
    mtc2 $t4, $17
    mtc2 $t5, $18
    mtc2 $t6, $19
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addu $t4, $s3, $zero
    swc2 $7, 0x0($t4)
    lw $v0, 0x2BC($a3)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0xFFF
    beq $v0, $zero, .L800AD490
     lui $v0, 0x600
    sw $v0, 0x0($t1)
    lw $v0, 0x0($t9)
    nop
    sw $v0, -0xC($a2)
    lw $v0, 0x0($t8)
    nop
    sw $v0, -0x4($a2)
    lw $v0, 0x0($t3)
    nop
    sw $v0, 0x4($a2)
    lw $v0, -0x8($a1)
    nop
    sw $v0, -0x10($a2)
    lw $v0, -0x4($a1)
    nop
    sw $v0, -0x8($a2)
    lw $v0, 0x0($a1)
    and $a0, $t1, $s0
    sw $v0, 0x0($a2)
    addiu $a2, $a2, 0x1C
    lw $v0, 0x2BC($a3)
    lw $v1, 0x8($a3)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s4
    and $v0, $v0, $s0
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v1, 0x2BC($a3)
    lw $v0, 0x8($a3)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t1, $t1, 0x1C
    and $v0, $v0, $s4
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L800AD490:
    addiu $v0, $zero, -0x1
    bne $t2, $v0, .L800AD314
     addiu $a1, $a1, 0x18
.L800AD49C:
    sw $t1, 0x2CC($a3)
    lw $s5, 0x1C($sp)
    lw $s4, 0x18($sp)
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800AD4C4 DrawTintedFaces
# WHAT IT DOES: Draws the shaded triangles of a model with their colours tinted towards white.
# HOW: As DrawShadedFaces. The drawing value says how far, 0x1000 would be white.
# Entry: the values in the fast RAM, the triangles, their number. Exit: the packets are linked in.
.section .text.DrawTintedFaces, "ax", @progbits
.globl DrawTintedFaces
DrawTintedFaces:
    addiu $sp, $sp, -0x28
    addu $t0, $a0, $zero
    sw $s0, 0x8($sp)
    addu $s0, $a1, $zero
    addiu $t9, $a2, -0x1
    sw $s3, 0x14($sp)
    addiu $s3, $t0, 0x14
    sw $s2, 0x10($sp)
    sw $s7, 0x24($sp)
    sw $s6, 0x20($sp)
    sw $s5, 0x1C($sp)
    sw $s4, 0x18($sp)
    sw $s1, 0xC($sp)
    lw $a3, 0x2CC($t0)
    lw $s6, 0x10($t0)
    beq $a2, $zero, .L800AD6E4
     addiu $s2, $t0, 0x164
    addiu $s4, $t0, 0x2BC
    lui $s1, 0xFF
    ori $s1, $s1, 0xFFFF
    lui $s5, 0xFF00
    addiu $a1, $a1, 0x4
    addiu $t1, $a3, 0x4
.L800AD520:
    lhu $v0, 0xC($a1)
    lhu $v1, 0x10($a1)
    sll $a2, $v0, 2
    addu $t8, $a2, $s3
    lhu $v0, 0xE($a1)
    lw $s7, 0x0($t8)
    nop
    addu $t4, $s7, $zero
    sll $a0, $v0, 2
    addu $t3, $a0, $s3
    lw $s7, 0x0($t3)
    nop
    addu $t5, $s7, $zero
    sll $v1, $v1, 2
    addu $t2, $v1, $s3
    lw $s7, 0x0($t2)
    nop
    addu $t6, $s7, $zero
    mtc2 $t4, $12
    mtc2 $t6, $14
    mtc2 $t5, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addu $t4, $s4, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x2BC($t0)
    nop
    blez $v0, .L800AD6D4
     addiu $t9, $t9, -0x1
    addu $v0, $a2, $s2
    lw $v0, 0x0($v0)
    nop
    addu $t4, $v0, $zero
    addu $v0, $a0, $s2
    lw $v0, 0x0($v0)
    nop
    addu $t5, $v0, $zero
    addu $v0, $v1, $s2
    lw $v0, 0x0($v0)
    nop
    addu $t6, $v0, $zero
    mtc2 $t4, $17
    mtc2 $t5, $18
    mtc2 $t6, $19
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addu $t4, $s4, $zero
    swc2 $7, 0x0($t4)
    lw $v0, 0x2BC($t0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0xFFF
    beq $v0, $zero, .L800AD6D4
     lui $v0, 0x600
    sw $v0, 0x0($a3)
    lw $v0, 0x0($t8)
    nop
    sw $v0, 0x4($t1)
    lw $v0, 0x0($t3)
    nop
    sw $v0, 0xC($t1)
    lw $v0, 0x0($t2)
    nop
    sw $v0, 0x14($t1)
    addiu $v0, $s0, 0xC
    addu $t4, $v0, $zero
    addiu $v0, $s0, 0x8
    addu $t5, $v0, $zero
    addu $t6, $a1, $zero
    lwc2 $20, 0x0($t4)
    lwc2 $21, 0x0($t5)
    lwc2 $22, 0x0($t6)
    lwc2 $6, 0x0($t6)
    addu $t4, $s6, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $v0, $a3, 0x14
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0xC
    addu $t5, $v0, $zero
    addu $t6, $t1, $zero
    swc2 $20, 0x0($t4)
    swc2 $21, 0x0($t5)
    swc2 $22, 0x0($t6)
    addiu $t1, $t1, 0x1C
    and $a0, $a3, $s1
    lw $v0, 0x2BC($t0)
    lw $v1, 0x8($t0)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($a3)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s5
    and $v0, $v0, $s1
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v1, 0x2BC($t0)
    lw $v0, 0x8($t0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $a3, $a3, 0x1C
    and $v0, $v0, $s5
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L800AD6D4:
    addiu $a1, $a1, 0x18
    addiu $v0, $zero, -0x1
    bne $t9, $v0, .L800AD520
     addiu $s0, $s0, 0x18
.L800AD6E4:
    sw $a3, 0x2CC($t0)
    lw $s7, 0x24($sp)
    lw $s6, 0x20($sp)
    lw $s5, 0x1C($sp)
    lw $s4, 0x18($sp)
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo2 800AD714 DrawPictureFaces
# WHAT IT DOES: Draws the triangles of a model that carry a picture.
# HOW: As DrawShadedFaces. The lower half of the drawing value is the palette; with 0 there the first triangle's palette
#      goes for all of them. The upper half adds to the command: bit 25 makes them see-through.
# Entry: the values in the fast RAM, the triangles, their number. Exit: the packets are linked in.
.section .text.DrawPictureFaces, "ax", @progbits
.globl DrawPictureFaces
DrawPictureFaces:
    addiu $sp, $sp, -0x20
    addu $t0, $a0, $zero
    sw $s2, 0x8($sp)
    addiu $s2, $t0, 0x14
    sw $s1, 0x4($sp)
    addiu $s1, $t0, 0x164
    sw $s7, 0x1C($sp)
    sw $s6, 0x18($sp)
    sw $s5, 0x14($sp)
    sw $s4, 0x10($sp)
    sw $s3, 0xC($sp)
    sw $s0, 0x0($sp)
    lw $v0, 0x10($t0)
    lui $v1, 0xFFFF
    sll $s4, $v0, 16
    and $v0, $v0, $v1
    lui $v1, 0x2500
    bne $s4, $zero, .L800AD76C
     or $s6, $v0, $v1
    lhu $v0, 0x6($a1)
    nop
    sll $s4, $v0, 16
.L800AD76C:
    lw $t2, 0x2CC($t0)
    addiu $a2, $a2, -0x1
    addiu $v0, $zero, -0x1
    beq $a2, $v0, .L800AD928
     nop
    addiu $s3, $t0, 0x2BC
    lui $s0, 0xFF
    ori $s0, $s0, 0xFFFF
    lui $s5, 0xFF00
    addiu $a1, $a1, 0xC
    addiu $a3, $t2, 0x1C
.L800AD798:
    lhu $v0, 0x8($a1)
    lhu $v1, 0xC($a1)
    sll $t1, $v0, 2
    addu $t9, $t1, $s2
    lhu $v0, 0xA($a1)
    lw $s7, 0x0($t9)
    nop
    addu $t4, $s7, $zero
    sll $a0, $v0, 2
    addu $t8, $a0, $s2
    lw $s7, 0x0($t8)
    nop
    addu $t5, $s7, $zero
    sll $v1, $v1, 2
    addu $t3, $v1, $s2
    lw $s7, 0x0($t3)
    nop
    addu $t6, $s7, $zero
    mtc2 $t4, $12
    mtc2 $t6, $14
    mtc2 $t5, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addu $t4, $s3, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x2BC($t0)
    nop
    blez $v0, .L800AD91C
     addiu $a2, $a2, -0x1
    addu $v0, $t1, $s1
    lw $v0, 0x0($v0)
    nop
    addu $t4, $v0, $zero
    addu $v0, $a0, $s1
    lw $v0, 0x0($v0)
    nop
    addu $t5, $v0, $zero
    addu $v0, $v1, $s1
    lw $v0, 0x0($v0)
    nop
    addu $t6, $v0, $zero
    mtc2 $t4, $17
    mtc2 $t5, $18
    mtc2 $t6, $19
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addu $t4, $s3, $zero
    swc2 $7, 0x0($t4)
    lw $v0, 0x2BC($t0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0xFFF
    beq $v0, $zero, .L800AD91C
     lui $v0, 0x700
    sw $v0, 0x0($t2)
    sw $s6, -0x18($a3)
    lw $v0, 0x0($t9)
    nop
    sw $v0, -0x14($a3)
    lw $v0, 0x0($t8)
    nop
    sw $v0, -0xC($a3)
    lw $v0, 0x0($t3)
    nop
    sw $v0, -0x4($a3)
    lhu $v0, -0x8($a1)
    nop
    or $v0, $v0, $s4
    sw $v0, -0x10($a3)
    lw $v0, -0x4($a1)
    nop
    sw $v0, -0x8($a3)
    lw $v0, 0x0($a1)
    and $a0, $t2, $s0
    sw $v0, 0x0($a3)
    addiu $a3, $a3, 0x20
    lw $v0, 0x2BC($t0)
    lw $v1, 0x8($t0)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t2)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s5
    and $v0, $v0, $s0
    or $v1, $v1, $v0
    sw $v1, 0x0($t2)
    lw $v1, 0x2BC($t0)
    lw $v0, 0x8($t0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t2, $t2, 0x20
    and $v0, $v0, $s5
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L800AD91C:
    addiu $v0, $zero, -0x1
    bne $a2, $v0, .L800AD798
     addiu $a1, $a1, 0x1C
.L800AD928:
    sw $t2, 0x2CC($t0)
    lw $s7, 0x1C($sp)
    lw $s6, 0x18($sp)
    lw $s5, 0x14($sp)
    lw $s4, 0x10($sp)
    lw $s3, 0xC($sp)
    lw $s2, 0x8($sp)
    lw $s1, 0x4($sp)
    lw $s0, 0x0($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo2 800AD958 DrawSeeThroughFaces
# WHAT IT DOES: Draws the shaded triangles of a model see-through.
# HOW: As DrawShadedFaces. A packet behind each triangle sets the way of mixing, which the drawing value gives; it is
#      linked in later and so comes first.
# Entry: the values in the fast RAM, the triangles, their number. Exit: the packets are linked in.
.section .text.DrawSeeThroughFaces, "ax", @progbits
.globl DrawSeeThroughFaces
DrawSeeThroughFaces:
    addiu $sp, $sp, -0x28
    addu $t0, $a0, $zero
    lui $v1, 0xE100
    ori $v1, $v1, 0x200
    sw $s0, 0x8($sp)
    addiu $s0, $a2, -0x1
    sw $s3, 0x14($sp)
    addiu $s3, $t0, 0x14
    sw $s2, 0x10($sp)
    addiu $s2, $t0, 0x164
    sw $s6, 0x20($sp)
    sw $s5, 0x1C($sp)
    sw $s4, 0x18($sp)
    sw $s1, 0xC($sp)
    lw $v0, 0x10($t0)
    lw $a3, 0x2CC($t0)
    andi $v0, $v0, 0x3
    sll $v0, $v0, 5
    beq $a2, $zero, .L800ADBAC
     or $s5, $v0, $v1
    addiu $s4, $t0, 0x2BC
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $s1, 0xFF00
    addiu $a1, $a1, 0xC
    addiu $a2, $a3, 0x4
.L800AD9C0:
    lhu $v0, 0x4($a1)
    lhu $v1, 0x8($a1)
    sll $t1, $v0, 2
    addu $t9, $t1, $s3
    lhu $v0, 0x6($a1)
    lw $s6, 0x0($t9)
    nop
    addu $t4, $s6, $zero
    sll $a0, $v0, 2
    addu $t8, $a0, $s3
    lw $s6, 0x0($t8)
    nop
    addu $t5, $s6, $zero
    sll $v1, $v1, 2
    addu $t3, $v1, $s3
    lw $s6, 0x0($t3)
    nop
    addu $t6, $s6, $zero
    mtc2 $t4, $12
    mtc2 $t6, $14
    mtc2 $t5, $13
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addu $t4, $s4, $zero
    swc2 $24, 0x0($t4)
    lw $v0, 0x2BC($t0)
    nop
    blez $v0, .L800ADBA0
     addiu $s0, $s0, -0x1
    addu $v0, $t1, $s2
    lw $v0, 0x0($v0)
    nop
    addu $t4, $v0, $zero
    addu $v0, $a0, $s2
    lw $v0, 0x0($v0)
    nop
    addu $t5, $v0, $zero
    addu $v0, $v1, $s2
    lw $v0, 0x0($v0)
    nop
    addu $t6, $v0, $zero
    mtc2 $t4, $17
    mtc2 $t5, $18
    mtc2 $t6, $19
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addu $t4, $s4, $zero
    swc2 $7, 0x0($t4)
    lw $v0, 0x2BC($t0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0xFFF
    beq $v0, $zero, .L800ADBA0
     lui $v0, 0x600
    sw $v0, 0x0($a3)
    lw $v0, 0x0($t9)
    nop
    sw $v0, 0x4($a2)
    lw $v0, 0x0($t8)
    nop
    sw $v0, 0xC($a2)
    lw $v0, 0x0($t3)
    nop
    sw $v0, 0x14($a2)
    lw $v0, -0x8($a1)
    lui $v1, 0x200
    or $v0, $v0, $v1
    sw $v0, 0x0($a2)
    lw $v0, -0x4($a1)
    nop
    sw $v0, 0x8($a2)
    lw $v0, 0x0($a1)
    and $a0, $a3, $t2
    sw $v0, 0x10($a2)
    addiu $a2, $a2, 0x1C
    lw $v0, 0x2BC($t0)
    lw $v1, 0x8($t0)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($a3)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s1
    and $v0, $v0, $t2
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v1, 0x2BC($t0)
    lw $v0, 0x8($t0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $a3, $a3, 0x1C
    and $v0, $v0, $s1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
    lui $v0, 0x100
    sw $v0, 0x0($a3)
    sw $s5, 0x0($a2)
    addiu $a2, $a2, 0x8
    and $a0, $a3, $t2
    lw $v0, 0x2BC($t0)
    lw $v1, 0x8($t0)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($a3)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s1
    and $v0, $v0, $t2
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v1, 0x2BC($t0)
    lw $v0, 0x8($t0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $a3, $a3, 0x8
    and $v0, $v0, $s1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L800ADBA0:
    addiu $v0, $zero, -0x1
    bne $s0, $v0, .L800AD9C0
     addiu $a1, $a1, 0x18
.L800ADBAC:
    sw $a3, 0x2CC($t0)
    lw $s6, 0x20($sp)
    lw $s5, 0x1C($sp)
    lw $s4, 0x18($sp)
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
