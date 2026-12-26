# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800B9B0C ModelCirclingLight
# WHAT IT DOES: Effect 13: lets a light circle a model and shine on it.
# HOW: Set up, it puts the parts off and picks the size and speed of the way. Small models of one and of four parts
#      are known by the numbers of their points and shaded polygons and get values of their own. Then every call
#      draws the parts as they are, works out where the light is, turns that into the view, and has effect 5 draw
#      the lit model. A model of four parts hides two of them for that. The light goes round twice with a wait of
#      ten calls between, then waits longer; while it waits it is dark.
# Entry: the model, the effect's bytes: 0 and the model's number; or 1, the number and the view's matrix. Exit: 1
#        when it is set up, 0 while it runs.
.section .text.ModelCirclingLight, "ax", @progbits
.globl ModelCirclingLight
ModelCirclingLight:
    addiu $sp, $sp, -0x98
    sw $s4, 0x80($sp)
    addu $s4, $a0, $zero
    sw $s3, 0x7C($sp)
    addu $s3, $a1, $zero
    sw $ra, 0x90($sp)
    sw $s7, 0x8C($sp)
    sw $s6, 0x88($sp)
    sw $s5, 0x84($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    sw $s0, 0x70($sp)
    lbu $v1, 0x1($s3)
    lui $a1, %hi(D_800DFE3C)
    addiu $a1, $a1, %lo(D_800DFE3C)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lbu $v1, 0x0($s3)
    nop
    beq $v1, $zero, .L800B9B78
     addu $s2, $v0, $a1
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B9E9C
     addu $v0, $zero, $zero
    j .L800BA504
     nop
.L800B9B78:
    addu $a1, $zero, $zero
    lhu $v0, 0x18($s4)
    lw $v1, 0x1C($s4)
    lbu $a0, 0x3($s4)
    nop
    blez $a0, .L800B9BB0
     addu $a2, $v0, $v1
    addu $v1, $a2, $zero
.L800B9B98:
    sb $zero, 0x0($v1)
    lbu $v0, 0x3($s4)
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $v0
    bne $v0, $zero, .L800B9B98
     addiu $v1, $v1, 0x20
.L800B9BB0:
    ori $a1, $zero, 0x10
    ori $v0, $zero, 0x64
    sh $v0, 0xE($s2)
    ori $v0, $zero, 0x800
    sh $v0, 0x10($s2)
    ori $v0, $zero, 0x4
    ori $a0, $zero, 0x5
    sh $zero, 0x0($s2)
    sh $zero, 0x2($s2)
    sh $zero, 0x4($s2)
    sh $zero, 0x8($s2)
    sh $zero, 0xA($s2)
    sh $zero, 0xC($s2)
    sh $a1, 0x6($s2)
    sh $v0, 0x12($s2)
    sh $v0, 0x14($s2)
    sh $a0, 0x16($s2)
    sh $zero, 0x18($s2)
    sh $zero, 0x1A($s2)
    lbu $v1, 0x3($s4)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800B9D74
     ori $v0, $zero, 0x4
    lbu $v1, 0x2($a2)
    ori $v0, $zero, 0x36
    bne $v1, $v0, .L800B9C50
     ori $v0, $zero, 0x1E
    lbu $v1, 0xB($a2)
    ori $v0, $zero, 0x30
    bne $v1, $v0, .L800B9C4C
     ori $v0, $zero, 0x1E
    ori $v0, $zero, 0x20
    sh $v0, 0x6($s2)
    ori $v0, $zero, 0x400
    sh $v0, 0x10($s2)
    ori $v0, $zero, 0x9
    sh $a1, 0xE($s2)
    j .L800B9E94
     sh $v0, 0x16($s2)
.L800B9C4C:
    lbu $v1, 0x2($a2)
.L800B9C50:
    nop
    bne $v1, $v0, .L800B9C94
     nop
    lbu $v0, 0xB($a2)
    nop
    sltiu $v0, $v0, 0x1B
    bne $v0, $zero, .L800B9C94
     ori $v0, $zero, 0x200
    sh $v0, 0x10($s2)
    ori $v0, $zero, 0x7
    sh $v0, 0x12($s2)
    sh $v0, 0x14($s2)
    ori $v0, $zero, 0x6
    sh $v0, 0x16($s2)
    ori $v0, $zero, 0x10
    j .L800B9E94
     sh $v0, 0x1A($s2)
.L800B9C94:
    lbu $a0, 0x2($a2)
    ori $v0, $zero, 0x22
    bne $a0, $v0, .L800B9CCC
     ori $v0, $zero, 0x21
    lbu $v0, 0xA($a2)
    nop
    addiu $v0, $v0, -0x3E
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800B9CE8
     ori $v0, $zero, 0xE0
    lbu $v1, 0xA($a2)
    ori $v0, $zero, 0x3B
    beq $v1, $v0, .L800B9CE4
     ori $v0, $zero, 0x21
.L800B9CCC:
    bne $a0, $v0, .L800B9D04
     ori $v0, $zero, 0x36
    lbu $v1, 0xA($a2)
    nop
    bne $v1, $v0, .L800B9D04
     nop
.L800B9CE4:
    ori $v0, $zero, 0xE0
.L800B9CE8:
    sh $v0, 0x10($s2)
    ori $v0, $zero, 0x6
    sh $v0, 0x12($s2)
    sh $v0, 0x14($s2)
    ori $v0, $zero, 0x7
    j .L800B9E94
     sh $v0, 0x16($s2)
.L800B9D04:
    lbu $v1, 0x2($a2)
    ori $v0, $zero, 0x48
    bne $v1, $v0, .L800B9D34
     ori $v0, $zero, 0x28
    lbu $v1, 0xA($a2)
    ori $v0, $zero, 0x8C
    bne $v1, $v0, .L800B9D30
     ori $v0, $zero, 0x28
    ori $v0, $zero, 0x20
    j .L800B9E94
     sh $v0, 0x6($s2)
.L800B9D30:
    lbu $v1, 0x2($a2)
.L800B9D34:
    nop
    bne $v1, $v0, .L800BA504
     ori $v0, $zero, 0x1
    lbu $v1, 0xA($a2)
    ori $v0, $zero, 0x24
    bne $v1, $v0, .L800BA504
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0xC
    sh $v0, 0x6($s2)
    ori $v0, $zero, 0x400
    sh $v0, 0x10($s2)
    ori $v0, $zero, 0x7
    sh $v0, 0x12($s2)
    sh $v0, 0x14($s2)
    j .L800B9E94
     sh $v0, 0x16($s2)
.L800B9D74:
    bne $v1, $v0, .L800B9E60
     ori $v0, $zero, 0x18
    lbu $v1, 0x2($a2)
    nop
    bne $v1, $v0, .L800B9DCC
     ori $v0, $zero, 0x10
    lbu $v1, 0x22($a2)
    ori $v0, $zero, 0x20
    bne $v1, $v0, .L800B9DC8
     ori $v0, $zero, 0x10
    ori $v0, $zero, 0x18
    sh $v0, 0x6($s2)
    ori $v0, $zero, 0x400
    sh $v0, 0x10($s2)
    ori $v0, $zero, 0x6
    sh $v0, 0x16($s2)
    ori $v0, $zero, 0x28
    sh $a0, 0x12($s2)
    sh $a0, 0x14($s2)
    j .L800B9E94
     sh $v0, 0x1A($s2)
.L800B9DC8:
    lbu $v1, 0x2($a2)
.L800B9DCC:
    nop
    bne $v1, $v0, .L800B9E10
     ori $v0, $zero, 0x22
    lbu $v1, 0x22($a2)
    nop
    bne $v1, $v0, .L800B9E10
     ori $v1, $zero, 0x10
    ori $v0, $zero, 0x400
    sh $v0, 0x10($s2)
    ori $v0, $zero, 0x6
    sh $v0, 0x12($s2)
    sh $v0, 0x14($s2)
    ori $v0, $zero, 0x5
    sh $v1, 0x6($s2)
    sh $v0, 0x16($s2)
    j .L800B9E94
     sh $v1, 0x1A($s2)
.L800B9E10:
    lbu $v1, 0x2($a2)
    ori $v0, $zero, 0x24
    bne $v1, $v0, .L800BA504
     ori $v0, $zero, 0x1
    lbu $v0, 0x22($a2)
    nop
    bne $v0, $v1, .L800BA504
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0x8
    sh $v0, 0x6($s2)
    ori $v0, $zero, 0x800
    sh $v0, 0x10($s2)
    ori $v0, $zero, 0x6
    sh $v0, 0x12($s2)
    sh $v0, 0x14($s2)
    ori $v0, $zero, 0x5
    sh $v0, 0x16($s2)
    ori $v0, $zero, 0x40
    j .L800B9E94
     sh $v0, 0x1A($s2)
.L800B9E60:
    lbu $v0, 0x3($s4)
    nop
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800B9E94
     ori $v0, $zero, 0x18
    sh $v0, 0x6($s2)
    ori $v0, $zero, 0x400
    sh $v0, 0x10($s2)
    sh $a0, 0x12($s2)
    sh $a0, 0x14($s2)
    sh $a0, 0x16($s2)
    sh $a1, 0x1A($s2)
.L800B9E94:
    j .L800BA504
     ori $v0, $zero, 0x1
.L800B9E9C:
    lbu $v0, 0x0($s4)
    nop
    beq $v0, $zero, .L800BA500
     addiu $s7, $a1, -0x20
    lhu $v0, 0x18($s4)
    lw $v1, 0x1C($s4)
    nop
    addu $s5, $v0, $v1
    lbu $v0, 0x3($s4)
    lw $s6, 0x20($s4)
    blez $v0, .L800B9F3C
     addu $s0, $zero, $zero
    addu $s1, $s5, $zero
.L800B9ED0:
    lbu $v0, 0x1($s1)
    nop
    sll $v0, $v0, 5
    addu $v0, $s6, $v0
    lw $t4, 0x0($v0)
    lw $t5, 0x4($v0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($v0)
    lw $t5, 0xC($v0)
    lw $t6, 0x10($v0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($v0)
    lw $t5, 0x18($v0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($v0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    jal ModelPartDraw
     addu $a0, $s1, $zero
    lbu $v0, 0x3($s4)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800B9ED0
     addiu $s1, $s1, 0x20
.L800B9F3C:
    lui $a3, 0x1F80
    ori $a3, $a3, 0x200
    lui $t0, 0x1F80
    ori $t0, $t0, 0x208
    lui $a2, 0x1F80
    lh $v1, 0x16($s4)
    nop
    slti $v0, $v1, 0x201
    bne $v0, $zero, .L800B9F7C
     ori $a2, $a2, 0x210
    addu $v0, $v1, $zero
    bgez $v0, .L800B9F80
     sra $t1, $v0, 9
    addiu $v0, $v0, 0x1FF
    j .L800B9F80
     sra $t1, $v0, 9
.L800B9F7C:
    ori $t1, $zero, 0x1
.L800B9F80:
    lbu $v0, 0x0($s2)
    lh $v1, 0x12($s2)
    sll $v0, $v0, 2
    lui $at, %hi(D_800DF122)
    addiu $at, $at, %lo(D_800DF122)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    srav $v0, $v0, $v1
    mult $v0, $t1
    mflo $v0
    sh $v0, 0x0($a3)
    lbu $v0, 0x0($s2)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(sine_table)
    addiu $at, $at, %lo(sine_table)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    lh $v1, 0x14($s2)
    subu $v0, $zero, $v0
    srav $v0, $v0, $v1
    mult $v0, $t1
    mflo $v0
    sh $v0, 0x2($a3)
    lh $v0, 0x0($s2)
    lh $v1, 0x18($s2)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 2
    lui $at, %hi(sine_table)
    addiu $at, $at, %lo(sine_table)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    lh $v1, 0x16($s2)
    lh $a0, 0x1A($s2)
    srav $v0, $v0, $v1
    addu $v0, $v0, $a0
    mult $v0, $t1
    mflo $v0
    sh $v0, 0x4($a3)
    lhu $v0, 0x0($a3)
    lhu $v1, 0x8($s4)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a3)
    lhu $v0, 0x2($a3)
    lhu $v1, 0xC($s4)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x2($a3)
    lhu $v0, 0x4($a3)
    lhu $v1, 0x10($s4)
    lui $a1, 0xFF
    addu $v0, $v0, $v1
    sh $v0, 0x4($a3)
    lbu $v0, 0x3($s3)
    lbu $v1, 0x2($s3)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x0($a2)
    lbu $v0, 0x5($s3)
    lbu $v1, 0x4($s3)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x2($a2)
    lbu $v0, 0x7($s3)
    lbu $v1, 0x6($s3)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x4($a2)
    lbu $v0, 0x9($s3)
    lbu $v1, 0x8($s3)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x6($a2)
    lbu $v0, 0xB($s3)
    lbu $v1, 0xA($s3)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x8($a2)
    lbu $v0, 0xD($s3)
    lbu $v1, 0xC($s3)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0xA($a2)
    lbu $v0, 0xF($s3)
    lbu $v1, 0xE($s3)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0xC($a2)
    lbu $v0, 0x11($s3)
    lbu $v1, 0x10($s3)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0xE($a2)
    lbu $v0, 0x13($s3)
    lbu $v1, 0x12($s3)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x10($a2)
    lbu $v0, 0x17($s3)
    lbu $v1, 0x16($s3)
    lbu $a0, 0x15($s3)
    sll $v0, $v0, 24
    sll $v1, $v1, 16
    or $v0, $v0, $v1
    sll $a0, $a0, 8
    lbu $v1, 0x14($s3)
    or $v0, $v0, $a0
    or $v0, $v0, $v1
    sw $v0, 0x14($a2)
    lbu $v0, 0x1B($s3)
    lbu $v1, 0x1A($s3)
    lbu $a0, 0x19($s3)
    sll $v0, $v0, 24
    sll $v1, $v1, 16
    and $v1, $v1, $a1
    or $v0, $v0, $v1
    sll $a0, $a0, 8
    lbu $v1, 0x18($s3)
    or $v0, $v0, $a0
    or $v0, $v0, $v1
    sw $v0, 0x18($a2)
    lbu $v0, 0x1F($s3)
    lbu $v1, 0x1E($s3)
    lbu $a0, 0x1D($s3)
    sll $v0, $v0, 24
    sll $v1, $v1, 16
    and $v1, $v1, $a1
    or $v0, $v0, $v1
    sll $a0, $a0, 8
    lbu $v1, 0x1C($s3)
    or $v0, $v0, $a0
    or $v0, $v0, $v1
    sw $v0, 0x1C($a2)
    lw $t4, 0x0($a2)
    lw $t5, 0x4($a2)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($a2)
    lw $t5, 0xC($a2)
    lw $t6, 0x10($a2)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($a2)
    lw $t5, 0x18($a2)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($a2)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lwc2 $0, 0x0($a3)
    lwc2 $1, 0x4($a3)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($t0)
    sh $t5, 0x2($t0)
    sh $t6, 0x4($t0)
    lhu $v1, 0x0($t0)
    lhu $a0, 0x2($t0)
    lh $v0, 0x10($s2)
    lbu $a1, 0x0($t0)
    lbu $a2, 0x2($t0)
    mult $v0, $t1
    lbu $a3, 0x4($t0)
    srl $v1, $v1, 8
    lhu $v0, 0x4($t0)
    srl $a0, $a0, 8
    sb $a1, 0x0($s7)
    sb $v1, 0x1($s7)
    sb $a2, 0x2($s7)
    sb $a0, 0x3($s7)
    sb $a3, 0x4($s7)
    srl $v0, $v0, 8
    sb $v0, 0x5($s7)
    mflo $v0
    sb $v0, 0x6($s7)
    sra $v0, $v0, 8
    sb $v0, 0x7($s7)
    lbu $v0, 0x8($s2)
    nop
    sb $v0, 0x8($s7)
    lhu $v0, 0x8($s2)
    nop
    srl $v0, $v0, 8
    sb $v0, 0x9($s7)
    lbu $v0, 0xA($s2)
    nop
    sb $v0, 0xA($s7)
    lhu $v0, 0xA($s2)
    nop
    srl $v0, $v0, 8
    sb $v0, 0xB($s7)
    lbu $v0, 0xC($s2)
    nop
    sb $v0, 0xC($s7)
    lhu $v1, 0xC($s2)
    ori $v0, $zero, 0xC0
    sb $v0, 0xE($s7)
    sb $zero, 0xF($s7)
    sb $v0, 0x10($s7)
    sb $zero, 0x11($s7)
    sb $v0, 0x12($s7)
    sb $zero, 0x13($s7)
    srl $v1, $v1, 8
    sb $v1, 0xD($s7)
    lbu $v0, 0x3($s4)
    nop
    blez $v0, .L800BA300
     addu $s0, $zero, $zero
    ori $a0, $zero, 0x1
    addu $v1, $s5, $zero
.L800BA2E8:
    sb $a0, 0x0($v1)
    lbu $v0, 0x3($s4)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800BA2E8
     addiu $v1, $v1, 0x20
.L800BA300:
    lbu $v1, 0x3($s4)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L800BA388
     ori $v0, $zero, 0x18
    lbu $v1, 0x2($s5)
    nop
    bne $v1, $v0, .L800BA33C
     ori $v0, $zero, 0x10
    lbu $v1, 0x22($s5)
    ori $v0, $zero, 0x20
    bne $v1, $v0, .L800BA338
     ori $v0, $zero, 0x10
    j .L800BA384
     sb $zero, 0x60($s5)
.L800BA338:
    lbu $v1, 0x2($s5)
.L800BA33C:
    nop
    bne $v1, $v0, .L800BA360
     ori $v0, $zero, 0x22
    lbu $v1, 0x22($s5)
    nop
    bne $v1, $v0, .L800BA360
     nop
    j .L800BA384
     sb $zero, 0x40($s5)
.L800BA360:
    lbu $v1, 0x2($s5)
    ori $v0, $zero, 0x24
    bne $v1, $v0, .L800BA38C
     addu $a0, $s4, $zero
    lbu $v0, 0x22($s5)
    nop
    bne $v0, $v1, .L800BA38C
     nop
    sb $zero, 0x20($s5)
.L800BA384:
    sb $zero, 0x0($s5)
.L800BA388:
    addu $a0, $s4, $zero
.L800BA38C:
    jal ModelLampLight
     addu $a1, $s7, $zero
    lbu $v0, 0x3($s4)
    nop
    blez $v0, .L800BA3C0
     addu $s0, $zero, $zero
    addu $v1, $s5, $zero
.L800BA3A8:
    sb $zero, 0x0($v1)
    lbu $v0, 0x3($s4)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800BA3A8
     addiu $v1, $v1, 0x20
.L800BA3C0:
    lh $v1, 0x4($s2)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800BA43C
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800BA3E8
     nop
    beq $v1, $zero, .L800BA404
     addu $v0, $zero, $zero
    j .L800BA504
     nop
.L800BA3E8:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800BA480
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800BA4C4
     addu $v0, $zero, $zero
    j .L800BA504
     nop
.L800BA404:
    lhu $v0, 0x2($s2)
    lh $v1, 0xE($s2)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800BA500
     ori $v0, $zero, 0x400
    sh $v0, 0x8($s2)
    sh $v0, 0xA($s2)
    sh $v0, 0xC($s2)
    j .L800BA4B8
     ori $v0, $zero, 0x1
.L800BA43C:
    lhu $v0, 0x0($s2)
    lhu $v1, 0x6($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x120
    bne $v0, $zero, .L800BA504
     addu $v0, $zero, $zero
    ori $v0, $zero, 0x2
    sh $zero, 0x2($s2)
    sh $zero, 0x8($s2)
    sh $zero, 0xA($s2)
    sh $zero, 0xC($s2)
    j .L800BA500
     sh $v0, 0x4($s2)
.L800BA480:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L800BA504
     addu $v0, $zero, $zero
    ori $v0, $zero, 0x400
    sh $v0, 0x8($s2)
    sh $v0, 0xA($s2)
    sh $v0, 0xC($s2)
    ori $v0, $zero, 0x3
.L800BA4B8:
    sh $zero, 0x0($s2)
    j .L800BA500
     sh $v0, 0x4($s2)
.L800BA4C4:
    lhu $v0, 0x0($s2)
    lhu $v1, 0x6($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x120
    bne $v0, $zero, .L800BA504
     addu $v0, $zero, $zero
    sh $zero, 0x2($s2)
    sh $zero, 0x8($s2)
    sh $zero, 0xA($s2)
    sh $zero, 0xC($s2)
    sh $zero, 0x4($s2)
.L800BA500:
    addu $v0, $zero, $zero
.L800BA504:
    lw $ra, 0x90($sp)
    lw $s7, 0x8C($sp)
    lw $s6, 0x88($sp)
    lw $s5, 0x84($sp)
    lw $s4, 0x80($sp)
    lw $s3, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop
