# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800B0698 ModelMemoryGive
# WHAT IT DOES: Gives a model its memory for matrices and packets, and makes the packets.
# HOW: A matrix for each bone comes first, then the packets part by part. The model is then set to its scale.
# Entry: the model, the memory, the model's number. Exit: the end of what it took.
.section .text.ModelMemoryGive, "ax", @progbits
.globl ModelMemoryGive
ModelMemoryGive:
    addiu $sp, $sp, -0x30
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s3, 0x24($sp)
    addu $s3, $a1, $zero
    sw $s4, 0x28($sp)
    addu $s4, $a2, $zero
    sw $ra, 0x2C($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    lbu $v0, 0x2($s0)
    lhu $a0, 0x18($s0)
    addu $s2, $zero, $zero
    sw $s3, 0x20($s0)
    sll $v0, $v0, 5
    addu $s3, $s3, $v0
    lw $v0, 0x1C($s0)
    lbu $v1, 0x3($s0)
    nop
    beq $v1, $zero, .L800B071C
     addu $a0, $a0, $v0
    addu $s1, $a0, $zero
.L800B06F0:
    addu $a0, $s1, $zero
    addu $a1, $s3, $zero
    addu $a2, $zero, $zero
    jal PartPacketsMake
     addu $a3, $s4, $zero
    addu $s3, $v0, $zero
    lbu $v0, 0x3($s0)
    addiu $s2, $s2, 0x1
    sltu $v0, $s2, $v0
    bne $v0, $zero, .L800B06F0
     addiu $s1, $s1, 0x20
.L800B071C:
    addu $a0, $s0, $zero
    lh $a1, 0x16($a0)
    jal ModelScale
     addu $a2, $zero, $zero
    addu $v0, $s3, $zero
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine highway 800B0754 PartPacketsMake
# WHAT IT DOES: Makes the packets of one part of a model, for both buffers.
# HOW: Eight kinds of polygon follow one another in the data: quads and triangles that are shaded and textured, even
#      and textured, even, shaded. Colours, places on the texture, palette and page are set here once; the drawing
#      only fills in the corners. Textures of two kinds have a square for each model, and the places are moved to it.
# Entry: the part, where the packets go, whether the part's data follows it at once, the model's number.
# Exit: the end of the packets.
.section .text.PartPacketsMake, "ax", @progbits
.globl PartPacketsMake
PartPacketsMake:
    addiu $sp, $sp, -0xC8
    sw $ra, 0xC4($sp)
    sw $fp, 0xC0($sp)
    sw $s7, 0xBC($sp)
    sw $s6, 0xB8($sp)
    sw $s5, 0xB4($sp)
    sw $s4, 0xB0($sp)
    sw $s3, 0xAC($sp)
    sw $s2, 0xA8($sp)
    sw $s1, 0xA4($sp)
    sw $s0, 0xA0($sp)
    sw $a0, 0x10($sp)
    sw $a1, 0x18($sp)
    sw $a3, 0x20($sp)
    lhu $v0, 0x12($a0)
    lw $v1, 0x18($a0)
    lhu $a0, 0x10($a0)
    addu $v0, $v0, $v1
    addu $a3, $a0, $v1
    beq $a2, $zero, .L800B07B8
     sw $v0, 0x50($sp)
    lw $t1, 0x10($sp)
    nop
    addiu $v0, $t1, 0x20
    sw $v0, 0x18($t1)
.L800B07B8:
    lw $t1, 0x18($sp)
    lw $t0, 0x10($sp)
    nop
    sw $t1, 0x1C($t0)
    lw $v1, 0x20($sp)
    nop
    bgez $v1, .L800B07DC
     nop
    addiu $v1, $v1, 0x3
.L800B07DC:
    sra $v1, $v1, 2
    sll $v0, $v1, 2
    lw $a0, 0x20($sp)
    sll $v1, $v1, 5
    sw $v1, 0x38($sp)
    subu $v0, $a0, $v0
    sll $v0, $v0, 6
    bgez $a0, .L800B0804
     sw $v0, 0x30($sp)
    addiu $a0, $a0, 0x7
.L800B0804:
    sra $v1, $a0, 3
    sll $v0, $v1, 3
    lw $t0, 0x20($sp)
    sll $v1, $v1, 5
    sw $v1, 0x48($sp)
    sw $zero, 0x28($sp)
    subu $v0, $t0, $v0
    sll $v0, $v0, 5
    sw $v0, 0x40($sp)
.L800B0828:
    lw $t1, 0x10($sp)
    lw $s5, 0x18($sp)
    lhu $v0, 0x14($t1)
    lw $v1, 0x18($t1)
    lw $t0, 0x28($sp)
    nop
    beq $t0, $zero, .L800B0858
     addu $fp, $v0, $v1
    lhu $v0, 0x16($t1)
    nop
    addu $s5, $s5, $v0
    lw $t1, 0x10($sp)
.L800B0858:
    addu $s2, $zero, $zero
    lhu $v0, 0xE($t1)
    lbu $s7, 0x4($t1)
    nop
    beq $s7, $zero, .L800B0AAC
     addu $s3, $v0, $v1
    addiu $s4, $s3, 0x14
    addiu $s0, $s5, 0x7
.L800B0878:
    lw $v0, -0x10($s4)
    nop
    sw $v0, -0x3($s0)
    lw $v0, -0xC($s4)
    nop
    sw $v0, 0x9($s0)
    lw $v0, -0x8($s4)
    nop
    sw $v0, 0x15($s0)
    lw $v0, -0x4($s4)
    nop
    sw $v0, 0x21($s0)
    lw $v1, 0x0($s4)
    nop
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 1
    addu $v0, $v0, $a3
    lhu $v0, 0x0($v0)
    nop
    sh $v0, 0x5($s0)
    andi $v0, $v1, 0xFF00
    srl $v0, $v0, 7
    addu $v0, $v0, $a3
    lhu $v0, 0x0($v0)
    nop
    sh $v0, 0x11($s0)
    srl $v0, $v1, 15
    andi $v0, $v0, 0x1FE
    addu $v0, $v0, $a3
    srl $v1, $v1, 24
    sll $v1, $v1, 1
    lhu $v0, 0x0($v0)
    addu $v1, $v1, $a3
    sh $v0, 0x1D($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x29($s0)
    lbu $s6, 0x0($fp)
    addiu $fp, $fp, 0x1
    lw $t0, 0x50($sp)
    andi $v0, $s6, 0xF
    sll $v0, $v0, 2
    addu $v0, $v0, $t0
    lw $s1, 0x0($v0)
    lw $t1, 0x20($sp)
    andi $v0, $s1, 0x3F
    xori $v0, $v0, 0x2
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    and $v0, $t1, $v0
    sll $v1, $s1, 1
    srl $v1, $v1, 23
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    srl $v0, $s1, 16
    andi $v0, $v0, 0x3F
    or $v1, $v1, $v0
    sh $v1, 0x7($s0)
    jal GetGraphType
     sw $a3, 0x98($sp)
    ori $v1, $zero, 0x1
    lw $a3, 0x98($sp)
    beq $v0, $v1, .L800B0990
     andi $v1, $s1, 0xC0
    jal GetGraphType
     sw $a3, 0x98($sp)
    ori $t0, $zero, 0x2
    lw $a3, 0x98($sp)
    bne $v0, $t0, .L800B09AC
     andi $v1, $s1, 0xC0
.L800B0990:
    sll $v1, $v1, 3
    sll $v0, $s6, 2
    andi $v0, $v0, 0x180
    or $v1, $v1, $v0
    srl $v0, $s1, 7
    j .L800B09C4
     andi $v0, $v0, 0x20
.L800B09AC:
    sll $v1, $v1, 1
    andi $v0, $s6, 0x60
    or $v1, $v1, $v0
    srl $v0, $s1, 4
    andi $v0, $v0, 0x100
    srl $v0, $v0, 4
.L800B09C4:
    or $v1, $v1, $v0
    andi $v0, $s1, 0xF00
    srl $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x13($s0)
    andi $v1, $s1, 0x3F
    bne $v1, $zero, .L800B09F4
     ori $v0, $zero, 0x1
    lw $a0, 0x30($sp)
    lw $a1, 0x38($sp)
    j .L800B0A14
     ori $v0, $zero, 0xC
.L800B09F4:
    bne $v1, $v0, .L800B0A0C
     addu $a1, $zero, $zero
    lw $a0, 0x40($sp)
    lw $a1, 0x48($sp)
    j .L800B0A14
     ori $v0, $zero, 0xC
.L800B0A0C:
    addu $a0, $zero, $zero
    ori $v0, $zero, 0xC
.L800B0A14:
    sb $v0, -0x4($s0)
    ori $v0, $zero, 0x3C
    sb $v0, 0x0($s0)
    lbu $v0, 0x5($s0)
    lbu $v1, 0x6($s0)
    addu $v0, $v0, $a0
    sb $v0, 0x5($s0)
    lbu $v0, 0x11($s0)
    addu $v1, $v1, $a1
    sb $v1, 0x6($s0)
    lbu $v1, 0x12($s0)
    addu $v0, $v0, $a0
    sb $v0, 0x11($s0)
    lbu $v0, 0x1D($s0)
    addu $v1, $v1, $a1
    sb $v1, 0x12($s0)
    lbu $v1, 0x1E($s0)
    addu $v0, $v0, $a0
    sb $v0, 0x1D($s0)
    lbu $v0, 0x29($s0)
    addu $v1, $v1, $a1
    sb $v1, 0x1E($s0)
    lbu $v1, 0x2A($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sb $v0, 0x29($s0)
    andi $v0, $s6, 0x10
    beq $v0, $zero, .L800B0A90
     sb $v1, 0x2A($s0)
    ori $v0, $zero, 0x3E
    sb $v0, 0x0($s0)
.L800B0A90:
    addiu $s2, $s2, 0x1
    addiu $s0, $s0, 0x34
    addiu $s5, $s5, 0x34
    addiu $s4, $s4, 0x18
    sltu $v0, $s2, $s7
    bne $v0, $zero, .L800B0878
     addiu $s3, $s3, 0x18
.L800B0AAC:
    lw $t1, 0x10($sp)
    nop
    lbu $s7, 0x5($t1)
    nop
    beq $s7, $zero, .L800B0CC8
     addu $s2, $zero, $zero
    addiu $s4, $s3, 0x10
    addiu $s0, $s5, 0x7
.L800B0ACC:
    lw $v0, -0xC($s4)
    nop
    sw $v0, -0x3($s0)
    lw $v0, -0x8($s4)
    nop
    sw $v0, 0x9($s0)
    lw $v0, -0x4($s4)
    nop
    sw $v0, 0x15($s0)
    lw $v1, 0x0($s4)
    nop
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 1
    addu $v0, $v0, $a3
    lhu $v0, 0x0($v0)
    nop
    sh $v0, 0x5($s0)
    andi $v0, $v1, 0xFF00
    srl $v0, $v0, 7
    addu $v0, $v0, $a3
    srl $v1, $v1, 15
    andi $v1, $v1, 0x1FE
    lhu $v0, 0x0($v0)
    addu $v1, $v1, $a3
    sh $v0, 0x11($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x1D($s0)
    lbu $s6, 0x0($fp)
    addiu $fp, $fp, 0x1
    lw $t0, 0x50($sp)
    andi $v0, $s6, 0xF
    sll $v0, $v0, 2
    addu $v0, $v0, $t0
    lw $s1, 0x0($v0)
    lw $t1, 0x20($sp)
    andi $v0, $s1, 0x3F
    xori $v0, $v0, 0x2
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    and $v0, $t1, $v0
    sll $v1, $s1, 1
    srl $v1, $v1, 23
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    srl $v0, $s1, 16
    andi $v0, $v0, 0x3F
    or $v1, $v1, $v0
    sh $v1, 0x7($s0)
    jal GetGraphType
     sw $a3, 0x98($sp)
    ori $v1, $zero, 0x1
    lw $a3, 0x98($sp)
    beq $v0, $v1, .L800B0BC0
     andi $v1, $s1, 0xC0
    jal GetGraphType
     sw $a3, 0x98($sp)
    ori $t0, $zero, 0x2
    lw $a3, 0x98($sp)
    bne $v0, $t0, .L800B0BDC
     andi $v1, $s1, 0xC0
.L800B0BC0:
    sll $v1, $v1, 3
    sll $v0, $s6, 2
    andi $v0, $v0, 0x180
    or $v1, $v1, $v0
    srl $v0, $s1, 7
    j .L800B0BF4
     andi $v0, $v0, 0x20
.L800B0BDC:
    sll $v1, $v1, 1
    andi $v0, $s6, 0x60
    or $v1, $v1, $v0
    srl $v0, $s1, 4
    andi $v0, $v0, 0x100
    srl $v0, $v0, 4
.L800B0BF4:
    or $v1, $v1, $v0
    andi $v0, $s1, 0xF00
    srl $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x13($s0)
    andi $v1, $s1, 0x3F
    bne $v1, $zero, .L800B0C24
     ori $v0, $zero, 0x1
    lw $a0, 0x30($sp)
    lw $a1, 0x38($sp)
    j .L800B0C44
     ori $v0, $zero, 0x9
.L800B0C24:
    bne $v1, $v0, .L800B0C3C
     addu $a1, $zero, $zero
    lw $a0, 0x40($sp)
    lw $a1, 0x48($sp)
    j .L800B0C44
     ori $v0, $zero, 0x9
.L800B0C3C:
    addu $a0, $zero, $zero
    ori $v0, $zero, 0x9
.L800B0C44:
    sb $v0, -0x4($s0)
    ori $v0, $zero, 0x34
    sb $v0, 0x0($s0)
    lbu $v0, 0x5($s0)
    lbu $v1, 0x6($s0)
    addu $v0, $v0, $a0
    sb $v0, 0x5($s0)
    lbu $v0, 0x11($s0)
    addu $v1, $v1, $a1
    sb $v1, 0x6($s0)
    lbu $v1, 0x12($s0)
    addu $v0, $v0, $a0
    sb $v0, 0x11($s0)
    lbu $v0, 0x1D($s0)
    addu $v1, $v1, $a1
    sb $v1, 0x12($s0)
    lbu $v1, 0x1E($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sb $v0, 0x1D($s0)
    andi $v0, $s6, 0x10
    beq $v0, $zero, .L800B0CA8
     sb $v1, 0x1E($s0)
    ori $v0, $zero, 0x36
    sb $v0, 0x0($s0)
.L800B0CA8:
    addiu $s2, $s2, 0x1
    addiu $s0, $s0, 0x28
    addiu $s5, $s5, 0x28
    addiu $s4, $s4, 0x14
    sltu $v0, $s2, $s7
    bne $v0, $zero, .L800B0ACC
     addiu $s3, $s3, 0x14
    lw $t1, 0x10($sp)
.L800B0CC8:
    nop
    lbu $s7, 0x6($t1)
    nop
    beq $s7, $zero, .L800B0EEC
     addu $s2, $zero, $zero
    addiu $s0, $s5, 0x7
.L800B0CE0:
    lw $v0, 0x4($s3)
    nop
    sw $v0, -0x3($s0)
    lw $v1, 0x8($s3)
    nop
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 1
    addu $v0, $v0, $a3
    lhu $v0, 0x0($v0)
    nop
    sh $v0, 0x5($s0)
    andi $v0, $v1, 0xFF00
    srl $v0, $v0, 7
    addu $v0, $v0, $a3
    lhu $v0, 0x0($v0)
    nop
    sh $v0, 0xD($s0)
    srl $v0, $v1, 15
    andi $v0, $v0, 0x1FE
    addu $v0, $v0, $a3
    srl $v1, $v1, 24
    sll $v1, $v1, 1
    lhu $v0, 0x0($v0)
    addu $v1, $v1, $a3
    sh $v0, 0x15($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x1D($s0)
    lbu $s4, 0x0($fp)
    addiu $fp, $fp, 0x1
    lw $t0, 0x50($sp)
    andi $v0, $s4, 0xF
    sll $v0, $v0, 2
    addu $v0, $v0, $t0
    lw $s1, 0x0($v0)
    lw $t1, 0x20($sp)
    andi $v0, $s1, 0x3F
    xori $v0, $v0, 0x2
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    and $v0, $t1, $v0
    sll $v1, $s1, 1
    srl $v1, $v1, 23
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    srl $v0, $s1, 16
    andi $v0, $v0, 0x3F
    or $v1, $v1, $v0
    sh $v1, 0x7($s0)
    jal GetGraphType
     sw $a3, 0x98($sp)
    ori $v1, $zero, 0x1
    lw $a3, 0x98($sp)
    beq $v0, $v1, .L800B0DD4
     andi $v1, $s1, 0xC0
    jal GetGraphType
     sw $a3, 0x98($sp)
    ori $t0, $zero, 0x2
    lw $a3, 0x98($sp)
    bne $v0, $t0, .L800B0DF0
     andi $v1, $s1, 0xC0
.L800B0DD4:
    sll $v1, $v1, 3
    sll $v0, $s4, 2
    andi $v0, $v0, 0x180
    or $v1, $v1, $v0
    srl $v0, $s1, 7
    j .L800B0E08
     andi $v0, $v0, 0x20
.L800B0DF0:
    sll $v1, $v1, 1
    andi $v0, $s4, 0x60
    or $v1, $v1, $v0
    srl $v0, $s1, 4
    andi $v0, $v0, 0x100
    srl $v0, $v0, 4
.L800B0E08:
    or $v1, $v1, $v0
    andi $v0, $s1, 0xF00
    srl $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0xF($s0)
    andi $v1, $s1, 0x3F
    bne $v1, $zero, .L800B0E38
     ori $v0, $zero, 0x1
    lw $a0, 0x30($sp)
    lw $a1, 0x38($sp)
    j .L800B0E58
     ori $v0, $zero, 0x9
.L800B0E38:
    bne $v1, $v0, .L800B0E50
     addu $a1, $zero, $zero
    lw $a0, 0x40($sp)
    lw $a1, 0x48($sp)
    j .L800B0E58
     ori $v0, $zero, 0x9
.L800B0E50:
    addu $a0, $zero, $zero
    ori $v0, $zero, 0x9
.L800B0E58:
    sb $v0, -0x4($s0)
    ori $v0, $zero, 0x2C
    sb $v0, 0x0($s0)
    lbu $v0, 0x5($s0)
    lbu $v1, 0x6($s0)
    addu $v0, $v0, $a0
    sb $v0, 0x5($s0)
    lbu $v0, 0xD($s0)
    addu $v1, $v1, $a1
    sb $v1, 0x6($s0)
    lbu $v1, 0xE($s0)
    addu $v0, $v0, $a0
    sb $v0, 0xD($s0)
    lbu $v0, 0x15($s0)
    addu $v1, $v1, $a1
    sb $v1, 0xE($s0)
    lbu $v1, 0x16($s0)
    addu $v0, $v0, $a0
    sb $v0, 0x15($s0)
    lbu $v0, 0x1D($s0)
    addu $v1, $v1, $a1
    sb $v1, 0x16($s0)
    lbu $v1, 0x1E($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sb $v0, 0x1D($s0)
    andi $v0, $s4, 0x10
    beq $v0, $zero, .L800B0ED4
     sb $v1, 0x1E($s0)
    ori $v0, $zero, 0x2E
    sb $v0, 0x0($s0)
.L800B0ED4:
    addiu $s2, $s2, 0x1
    addiu $s0, $s0, 0x28
    addiu $s5, $s5, 0x28
    sltu $v0, $s2, $s7
    bne $v0, $zero, .L800B0CE0
     addiu $s3, $s3, 0xC
.L800B0EEC:
    lw $t1, 0x10($sp)
    nop
    lbu $s7, 0x7($t1)
    nop
    beq $s7, $zero, .L800B10E8
     addu $s2, $zero, $zero
    addiu $s0, $s5, 0x7
.L800B0F08:
    lw $v0, 0x4($s3)
    nop
    sw $v0, -0x3($s0)
    lw $v1, 0x8($s3)
    nop
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 1
    addu $v0, $v0, $a3
    lhu $v0, 0x0($v0)
    nop
    sh $v0, 0x5($s0)
    andi $v0, $v1, 0xFF00
    srl $v0, $v0, 7
    addu $v0, $v0, $a3
    srl $v1, $v1, 15
    andi $v1, $v1, 0x1FE
    lhu $v0, 0x0($v0)
    addu $v1, $v1, $a3
    sh $v0, 0xD($s0)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x15($s0)
    lbu $s4, 0x0($fp)
    addiu $fp, $fp, 0x1
    lw $t0, 0x50($sp)
    andi $v0, $s4, 0xF
    sll $v0, $v0, 2
    addu $v0, $v0, $t0
    lw $s1, 0x0($v0)
    lw $t1, 0x20($sp)
    andi $v0, $s1, 0x3F
    xori $v0, $v0, 0x2
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    and $v0, $t1, $v0
    sll $v1, $s1, 1
    srl $v1, $v1, 23
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    srl $v0, $s1, 16
    andi $v0, $v0, 0x3F
    or $v1, $v1, $v0
    sh $v1, 0x7($s0)
    jal GetGraphType
     sw $a3, 0x98($sp)
    ori $v1, $zero, 0x1
    lw $a3, 0x98($sp)
    beq $v0, $v1, .L800B0FE4
     andi $v1, $s1, 0xC0
    jal GetGraphType
     sw $a3, 0x98($sp)
    ori $t0, $zero, 0x2
    lw $a3, 0x98($sp)
    bne $v0, $t0, .L800B1000
     andi $v1, $s1, 0xC0
.L800B0FE4:
    sll $v1, $v1, 3
    sll $v0, $s4, 2
    andi $v0, $v0, 0x180
    or $v1, $v1, $v0
    srl $v0, $s1, 7
    j .L800B1018
     andi $v0, $v0, 0x20
.L800B1000:
    sll $v1, $v1, 1
    andi $v0, $s4, 0x60
    or $v1, $v1, $v0
    srl $v0, $s1, 4
    andi $v0, $v0, 0x100
    srl $v0, $v0, 4
.L800B1018:
    or $v1, $v1, $v0
    andi $v0, $s1, 0xF00
    srl $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0xF($s0)
    andi $v1, $s1, 0x3F
    bne $v1, $zero, .L800B1048
     ori $v0, $zero, 0x1
    lw $a0, 0x30($sp)
    lw $a1, 0x38($sp)
    j .L800B1068
     ori $v0, $zero, 0x7
.L800B1048:
    bne $v1, $v0, .L800B1060
     addu $a1, $zero, $zero
    lw $a0, 0x40($sp)
    lw $a1, 0x48($sp)
    j .L800B1068
     ori $v0, $zero, 0x7
.L800B1060:
    addu $a0, $zero, $zero
    ori $v0, $zero, 0x7
.L800B1068:
    sb $v0, -0x4($s0)
    ori $v0, $zero, 0x24
    sb $v0, 0x0($s0)
    lbu $v0, 0x5($s0)
    lbu $v1, 0x6($s0)
    addu $v0, $v0, $a0
    sb $v0, 0x5($s0)
    lbu $v0, 0xD($s0)
    addu $v1, $v1, $a1
    sb $v1, 0x6($s0)
    lbu $v1, 0xE($s0)
    addu $v0, $v0, $a0
    sb $v0, 0xD($s0)
    lbu $v0, 0x15($s0)
    addu $v1, $v1, $a1
    sb $v1, 0xE($s0)
    lbu $v1, 0x16($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sb $v0, 0x15($s0)
    andi $v0, $s4, 0x10
    beq $v0, $zero, .L800B10CC
     sb $v1, 0x16($s0)
    ori $v0, $zero, 0x26
    sb $v0, 0x0($s0)
.L800B10CC:
    addiu $s2, $s2, 0x1
    addiu $s0, $s0, 0x20
    addiu $s5, $s5, 0x20
    sltu $v0, $s2, $s7
    bne $v0, $zero, .L800B0F08
     addiu $s3, $s3, 0xC
    lw $t1, 0x10($sp)
.L800B10E8:
    nop
    lbu $s7, 0x8($t1)
    nop
    beq $s7, $zero, .L800B1130
     addu $s2, $zero, $zero
    ori $a1, $zero, 0x4
    ori $a0, $zero, 0x20
    addiu $v1, $s5, 0x7
.L800B1108:
    addiu $s2, $s2, 0x1
    addiu $s5, $s5, 0x14
    lw $v0, 0x4($s3)
    addiu $s3, $s3, 0x8
    sb $a1, -0x4($v1)
    sw $v0, -0x3($v1)
    sb $a0, 0x0($v1)
    sltu $v0, $s2, $s7
    bne $v0, $zero, .L800B1108
     addiu $v1, $v1, 0x14
.L800B1130:
    lw $t0, 0x10($sp)
    nop
    lbu $s7, 0x9($t0)
    nop
    beq $s7, $zero, .L800B117C
     addu $s2, $zero, $zero
    ori $a1, $zero, 0x5
    ori $a0, $zero, 0x28
    addiu $v1, $s5, 0x7
.L800B1154:
    addiu $s2, $s2, 0x1
    addiu $s5, $s5, 0x18
    lw $v0, 0x4($s3)
    addiu $s3, $s3, 0x8
    sb $a1, -0x4($v1)
    sw $v0, -0x3($v1)
    sb $a0, 0x0($v1)
    sltu $v0, $s2, $s7
    bne $v0, $zero, .L800B1154
     addiu $v1, $v1, 0x18
.L800B117C:
    lw $t1, 0x10($sp)
    nop
    lbu $s7, 0xA($t1)
    nop
    beq $s7, $zero, .L800B11E0
     addu $s2, $zero, $zero
    ori $a2, $zero, 0x6
    ori $a1, $zero, 0x30
    addiu $a0, $s3, 0xC
    addiu $v1, $s5, 0x7
.L800B11A4:
    addiu $s2, $s2, 0x1
    lw $v0, -0x8($a0)
    addiu $s5, $s5, 0x1C
    sw $v0, -0x3($v1)
    lw $v0, -0x4($a0)
    addiu $s3, $s3, 0x10
    sw $v0, 0x5($v1)
    lw $v0, 0x0($a0)
    addiu $a0, $a0, 0x10
    sb $a2, -0x4($v1)
    sb $a1, 0x0($v1)
    sw $v0, 0xD($v1)
    sltu $v0, $s2, $s7
    bne $v0, $zero, .L800B11A4
     addiu $v1, $v1, 0x1C
.L800B11E0:
    lw $t0, 0x10($sp)
    nop
    lbu $s7, 0xB($t0)
    nop
    beq $s7, $zero, .L800B124C
     addu $s2, $zero, $zero
    ori $a2, $zero, 0x8
    ori $a1, $zero, 0x38
    addiu $a0, $s3, 0x10
    addiu $v1, $s5, 0x7
.L800B1208:
    lw $v0, -0xC($a0)
    nop
    sw $v0, -0x3($v1)
    lw $v0, -0x8($a0)
    nop
    sw $v0, 0x5($v1)
    lw $v0, -0x4($a0)
    addiu $s2, $s2, 0x1
    sw $v0, 0xD($v1)
    lw $v0, 0x0($a0)
    addiu $a0, $a0, 0x14
    sb $a2, -0x4($v1)
    sb $a1, 0x0($v1)
    sw $v0, 0x15($v1)
    sltu $v0, $s2, $s7
    bne $v0, $zero, .L800B1208
     addiu $v1, $v1, 0x24
.L800B124C:
    lw $t1, 0x28($sp)
    nop
    addiu $t1, $t1, 0x1
    sltiu $v0, $t1, 0x2
    bne $v0, $zero, .L800B0828
     sw $t1, 0x28($sp)
    lw $t0, 0x10($sp)
    nop
    lhu $v0, 0x16($t0)
    lw $t1, 0x18($sp)
    sll $v0, $v0, 1
    addu $v0, $t1, $v0
    lw $ra, 0xC4($sp)
    lw $fp, 0xC0($sp)
    lw $s7, 0xBC($sp)
    lw $s6, 0xB8($sp)
    lw $s5, 0xB4($sp)
    lw $s4, 0xB0($sp)
    lw $s3, 0xAC($sp)
    lw $s2, 0xA8($sp)
    lw $s1, 0xA4($sp)
    lw $s0, 0xA0($sp)
    addiu $sp, $sp, 0xC8
    jr $ra
     nop

# @routine highway 800B2760 ModelScale
# WHAT IT DOES: Makes a model larger or smaller for good.
# HOW: Scales the points of its parts, then the lengths of its bones, three at a time through the geometry
#      processor and the rest one by one, then its animations.
# Entry: the model, the scale, 4096 is one, a word that is handed on to the parts and animations. Exit: nothing.
.section .text.ModelScale, "ax", @progbits
.globl ModelScale
ModelScale:
    addiu $sp, $sp, -0x58
    sw $s6, 0x48($sp)
    addu $s6, $a0, $zero
    sw $s5, 0x44($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x20
    sw $s4, 0x40($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x28
    sw $s0, 0x30($sp)
    addu $s0, $zero, $zero
    sw $fp, 0x50($sp)
    addu $fp, $a1, $zero
    sw $s2, 0x38($sp)
    lui $s2, %hi(D_1F80001C)
    sw $ra, 0x54($sp)
    sw $s7, 0x4C($sp)
    sw $s3, 0x3C($sp)
    sw $s1, 0x34($sp)
    sw $a2, 0x10($sp)
    lhu $v1, 0x18($s6)
    lw $v0, 0x1C($s6)
    lbu $s3, 0x3($s6)
    nop
    beq $s3, $zero, .L800B27F0
     addu $a0, $v1, $v0
    sll $s7, $a1, 16
    addu $s1, $a0, $zero
.L800B27D0:
    addu $a0, $s1, $zero
    lw $a2, 0x10($sp)
    jal ModelPartScale
     sra $a1, $s7, 16
    addiu $s0, $s0, 0x1
    sltu $v0, $s0, $s3
    bne $v0, $zero, .L800B27D0
     addiu $s1, $s1, 0x20
.L800B27F0:
    sh $fp, %lo(D_1F800000)($s2)
    sh $fp, %lo(D_1F800008)($s2)
    sh $fp, %lo(D_1F800010)($s2)
    sw $zero, %lo(D_1F80001C)($s2)
    sw $zero, %lo(D_1F800018)($s2)
    sw $zero, %lo(D_1F800014)($s2)
    sh $zero, %lo(D_1F80000E)($s2)
    sh $zero, %lo(D_1F80000C)($s2)
    sh $zero, %lo(D_1F80000A)($s2)
    sh $zero, %lo(D_1F800006)($s2)
    sh $zero, %lo(D_1F800004)($s2)
    sh $zero, %lo(D_1F800002)($s2)
    lw $t4, %lo(D_1F800000)($s2)
    lw $t5, %lo(D_1F800004)($s2)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, %lo(D_1F800008)($s2)
    lw $t5, %lo(D_1F80000C)($s2)
    lw $t6, %lo(D_1F800010)($s2)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, %lo(D_1F800014)($s2)
    lw $t5, %lo(D_1F800018)($s2)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, %lo(D_1F80001C)($s2)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lui $v1, 0xAAAA
    lbu $v0, 0x2($s6)
    ori $v1, $v1, 0xAAAB
    multu $v0, $v1
    lw $a0, 0x1C($s6)
    mfhi $v0
    srl $v0, $v0, 1
    andi $s3, $v0, 0xFF
    beq $s3, $zero, .L800B2900
     addu $s0, $zero, $zero
    addu $v1, $a0, $zero
.L800B288C:
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x0($s5)
    lhu $v0, 0x4($v1)
    nop
    sh $v0, 0x2($s5)
    lhu $v0, 0x8($v1)
    nop
    sh $v0, 0x4($s5)
    lwc2 $0, 0x0($s5)
    lwc2 $1, 0x4($s5)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    swc2 $25, 0x0($s4)
    swc2 $26, 0x4($s4)
    swc2 $27, 0x8($s4)
    lhu $v0, 0x0($s4)
    nop
    sh $v0, 0x0($v1)
    lhu $v0, 0x4($s4)
    nop
    sh $v0, 0x4($v1)
    lhu $v0, 0x8($s4)
    addiu $s0, $s0, 0x1
    sh $v0, 0x8($v1)
    sltu $v0, $s0, $s3
    bne $v0, $zero, .L800B288C
     addiu $v1, $v1, 0xC
.L800B2900:
    sll $v1, $s3, 1
    lbu $v0, 0x2($s6)
    addu $s0, $v1, $s3
    sltu $v0, $s0, $v0
    beq $v0, $zero, .L800B2968
     sll $v0, $s0, 2
    addu $v1, $v0, $a0
.L800B291C:
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x0($s5)
    lwc2 $0, 0x0($s5)
    lwc2 $1, 0x4($s5)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    swc2 $25, 0x0($s4)
    swc2 $26, 0x4($s4)
    swc2 $27, 0x8($s4)
    lhu $v0, 0x0($s4)
    addiu $s0, $s0, 0x1
    sh $v0, 0x0($v1)
    lbu $v0, 0x2($s6)
    nop
    sltu $v0, $s0, $v0
    bne $v0, $zero, .L800B291C
     addiu $v1, $v1, 0x4
.L800B2968:
    addu $s0, $zero, $zero
    lhu $v1, 0x1A($s6)
    lw $v0, 0x1C($s6)
    lbu $s3, 0x4($s6)
    nop
    beq $s3, $zero, .L800B29AC
     addu $a0, $v1, $v0
    sll $s2, $fp, 16
    addu $s1, $a0, $zero
.L800B298C:
    addu $a0, $s1, $zero
    lw $a2, 0x10($sp)
    jal ModelAnimationScale
     sra $a1, $s2, 16
    addiu $s0, $s0, 0x1
    sltu $v0, $s0, $s3
    bne $v0, $zero, .L800B298C
     addiu $s1, $s1, 0x10
.L800B29AC:
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
