# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800AFDE4 ModelEffectsClear
# WHAT IT DOES: Forgets the drawing effects of all models.
# HOW: Writes how many calls the table holds, then clears that many behind the first entry. This is one entry too
#      many: the last lies in the bytes for the next effect.
# Entry: nothing. Exit: nothing.
.section .text.ModelEffectsClear, "ax", @progbits
.globl ModelEffectsClear
ModelEffectsClear:
    lui $v0, %hi(model_effect_state)
    addiu $v0, $v0, %lo(model_effect_state)
    ori $a1, $zero, 0x10
    sb $a1, 0x0($v0)
    addu $a0, $zero, $zero
    addu $v1, $v0, $zero
.L800AFDFC:
    sb $zero, 0x2($v1)
    sb $zero, 0x3($v1)
    addiu $a0, $a0, 0x1
    slt $v0, $a0, $a1
    bne $v0, $zero, .L800AFDFC
     addiu $v1, $v1, 0x2
    jr $ra
     nop

# @routine field 800AFE1C ModelEffectRun
# WHAT IT DOES: Runs the drawing effect of a model for one picture.
# HOW: Effects 0 to 4 and 10 are done once, with the script's own bytes. Effect 5, a light at a place, first has
#      that place turned into the view. Effects 6 to 9, 11 and 12 go on: the first time the script's bytes set them
#      up, then two bytes run them until they say that they are over. Effect 13 gets the number of the model and
#      the view as bytes and draws the model itself; with 2 as the script's first byte it is taken off, and the
#      parts it hid are shown and drawn. While effect 13 is on, it takes the place of any other. Effect -1 shows
#      all parts again.
# Entry: the model, the script's bytes, the model's number, the matrix of the view. Exit: 1 when the effect is over.
.section .text.ModelEffectRun, "ax", @progbits
.globl ModelEffectRun
ModelEffectRun:
    addiu $sp, $sp, -0x80
    sw $s2, 0x70($sp)
    addu $s2, $a0, $zero
    addu $t2, $a1, $zero
    sw $ra, 0x7C($sp)
    sw $s4, 0x78($sp)
    sw $s3, 0x74($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    lui $at, %hi(own_drawing_state)
    addiu $at, $at, %lo(own_drawing_state)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800AFE8C
     addu $t0, $a3, $zero
    lb $v1, 0x1($s2)
    ori $v0, $zero, 0xD
    beq $v1, $v0, .L800AFE90
     ori $v0, $zero, 0xD
    sb $v0, 0x1($s2)
    addiu $v0, $zero, -0x1
    lui $at, %hi(own_drawing_state)
    addiu $at, $at, %lo(own_drawing_state)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
.L800AFE8C:
    lb $v1, 0x1($s2)
.L800AFE90:
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800AFEDC
     addu $a1, $zero, $zero
    lhu $v0, 0x18($s2)
    lw $v1, 0x1C($s2)
    lbu $a0, 0x3($s2)
    nop
    blez $a0, .L800B05F0
     addu $v0, $v0, $v1
    ori $a0, $zero, 0x1
    addu $v1, $v0, $zero
.L800AFEBC:
    sb $a0, 0x0($v1)
    lbu $v0, 0x3($s2)
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $v0
    bne $v0, $zero, .L800AFEBC
     addiu $v1, $v1, 0x20
    j .L800B05F4
     ori $v0, $zero, 0x1
.L800AFEDC:
    sltiu $v0, $v1, 0xE
    beq $v0, $zero, .L800B05F0
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0104)
    addiu $at, $at, %lo(D_800A0104)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800AFF04:
    addu $a0, $s2, $zero
    sb $a2, 0x3($t2)
    lb $v0, 0x1($s2)
    lui $v1, %hi(model_effect_routines)
    lw $v1, %lo(model_effect_routines)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v0, 0x0($v0)
    j .L800B0254
     addu $a1, $t2, $zero
.L800AFF2C:
    lbu $a3, 0x0($t2)
    lui $t0, %hi(model_effect_state)
    addiu $t0, $t0, %lo(model_effect_state)
    bne $a3, $zero, .L800AFF84
     sll $a1, $a2, 1
    addu $a0, $s2, $zero
    sll $v0, $a2, 1
    addu $v0, $v0, $t0
    sb $zero, 0x2($v0)
    sb $a2, 0x3($v0)
    sb $a2, 0x1($t2)
    lb $v0, 0x1($a0)
    lui $v1, %hi(model_effect_routines)
    lw $v1, %lo(model_effect_routines)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v0, 0x0($v0)
    nop
    jalr $v0
     addu $a1, $t2, $zero
    j .L800B05F4
     nop
.L800AFF84:
    addu $v1, $a1, $t0
    lbu $v0, 0x2($v1)
    ori $a0, $zero, 0x1
    bne $v0, $a0, .L800AFFA4
     nop
    addu $a0, $s2, $zero
    j .L800AFFC0
     addiu $a1, $a1, 0x2
.L800AFFA4:
    bne $a3, $a0, .L800B05F4
     ori $v0, $zero, 0x1
    addu $a0, $s2, $zero
    ori $v0, $zero, 0x1
    addiu $a1, $a1, 0x2
    sb $v0, 0x2($v1)
    sb $a2, 0x3($v1)
.L800AFFC0:
    lb $v0, 0x1($a0)
    lui $v1, %hi(model_effect_routines)
    lw $v1, %lo(model_effect_routines)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v0, 0x0($v0)
    nop
    jalr $v0
     addu $a1, $a1, $t0
    j .L800B05F4
     nop
.L800AFFEC:
    addu $a0, $s2, $zero
    lb $v0, 0x1($s2)
    lui $v1, %hi(model_effect_routines)
    lw $v1, %lo(model_effect_routines)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v0, 0x0($v0)
    j .L800B0254
     addu $a1, $t2, $zero
.L800B0010:
    lui $a0, 0x1F80
    ori $a0, $a0, 0x200
    lui $a3, 0x1F80
    ori $a3, $a3, 0x208
    lui $a1, %hi(D_800DFE1C)
    addiu $a1, $a1, %lo(D_800DFE1C)
    addiu $a2, $zero, -0x100
    lbu $v0, 0x1($t2)
    lbu $v1, 0x0($t2)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x0($a0)
    lbu $v0, 0x3($t2)
    lbu $v1, 0x2($t2)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    lui $at, %hi(D_1F800202)
    sh $v1, %lo(D_1F800202)($at)
    lbu $v0, 0x5($t2)
    lbu $v1, 0x4($t2)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    lui $at, %hi(D_1F800204)
    sh $v1, %lo(D_1F800204)($at)
    lw $t4, 0x0($t0)
    lw $t5, 0x4($t0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($t0)
    lw $t5, 0xC($t0)
    lw $t6, 0x10($t0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($t0)
    lw $t5, 0x18($t0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($t0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($a3)
    sh $t5, 0x2($a3)
    sh $t6, 0x4($a3)
    lhu $v1, 0x0($a3)
    lui $a0, %hi(D_1F80020A)
    lhu $a0, %lo(D_1F80020A)($a0)
    lbu $a3, 0x0($a3)
    lui $t0, %hi(D_1F80020A)
    lbu $t0, %lo(D_1F80020A)($t0)
    lui $v0, %hi(D_1F80020C)
    lhu $v0, %lo(D_1F80020C)($v0)
    lui $t1, %hi(D_1F80020C)
    lbu $t1, %lo(D_1F80020C)($t1)
    srl $v1, $v1, 8
    srl $a0, $a0, 8
    srl $v0, $v0, 8
    sb $a3, 0x0($a1)
    lui $at, %hi(D_800DFE1D)
    sb $v1, %lo(D_800DFE1D)($at)
    lui $at, %hi(D_800DFE1E)
    sb $t0, %lo(D_800DFE1E)($at)
    lui $at, %hi(D_800DFE1F)
    sb $a0, %lo(D_800DFE1F)($at)
    lui $at, %hi(D_800DFE20)
    sb $t1, %lo(D_800DFE20)($at)
    lui $at, %hi(D_800DFE21)
    sb $v0, %lo(D_800DFE21)($at)
    lbu $v0, 0x6($t2)
    nop
    lui $at, %hi(D_800DFE22)
    sb $v0, %lo(D_800DFE22)($at)
    lbu $v1, 0x7($t2)
    srl $v0, $a2, 8
    and $v0, $v0, $v1
    lui $at, %hi(D_800DFE23)
    sb $v0, %lo(D_800DFE23)($at)
    lbu $v0, 0x8($t2)
    nop
    lui $at, %hi(D_800DFE24)
    sb $v0, %lo(D_800DFE24)($at)
    lbu $v1, 0x9($t2)
    srl $v0, $a2, 8
    and $v0, $v0, $v1
    lui $at, %hi(D_800DFE25)
    sb $v0, %lo(D_800DFE25)($at)
    lbu $v0, 0xA($t2)
    nop
    lui $at, %hi(D_800DFE26)
    sb $v0, %lo(D_800DFE26)($at)
    lbu $v1, 0xB($t2)
    srl $v0, $a2, 8
    and $v0, $v0, $v1
    lui $at, %hi(D_800DFE27)
    sb $v0, %lo(D_800DFE27)($at)
    lbu $v0, 0xC($t2)
    nop
    lui $at, %hi(D_800DFE28)
    sb $v0, %lo(D_800DFE28)($at)
    lbu $v1, 0xD($t2)
    srl $v0, $a2, 8
    and $v0, $v0, $v1
    lui $at, %hi(D_800DFE29)
    sb $v0, %lo(D_800DFE29)($at)
    lbu $v0, 0xE($t2)
    nop
    lui $at, %hi(D_800DFE2A)
    sb $v0, %lo(D_800DFE2A)($at)
    lbu $v1, 0xF($t2)
    srl $v0, $a2, 8
    and $v0, $v0, $v1
    lui $at, %hi(D_800DFE2B)
    sb $v0, %lo(D_800DFE2B)($at)
    lbu $v0, 0x10($t2)
    nop
    lui $at, %hi(D_800DFE2C)
    sb $v0, %lo(D_800DFE2C)($at)
    lbu $v1, 0x11($t2)
    srl $v0, $a2, 8
    and $v0, $v0, $v1
    lui $at, %hi(D_800DFE2D)
    sb $v0, %lo(D_800DFE2D)($at)
    lbu $v0, 0x12($t2)
    nop
    lui $at, %hi(D_800DFE2E)
    sb $v0, %lo(D_800DFE2E)($at)
    lbu $v0, 0x13($t2)
    srl $a2, $a2, 8
    and $a2, $a2, $v0
    lui $at, %hi(D_800DFE2F)
    sb $a2, %lo(D_800DFE2F)($at)
    lb $v0, 0x1($s2)
    lui $v1, %hi(model_effect_routines)
    lw $v1, %lo(model_effect_routines)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v0, 0x0($v0)
    addu $a0, $s2, $zero
.L800B0254:
    jalr $v0
     nop
    ori $v0, $zero, 0x1
    addiu $v1, $zero, -0x1
    j .L800B05F4
     sb $v1, 0x1($s2)
.L800B026C:
    lui $a1, %hi(D_800DFE1C)
    addiu $a1, $a1, %lo(D_800DFE1C)
    lbu $v1, 0x0($t2)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800B0344
     addiu $a3, $a1, -0x20
    addu $s1, $zero, $zero
    lhu $a0, 0x18($s2)
    lw $v1, 0x1C($s2)
    lw $s3, 0x20($s2)
    addiu $v0, $zero, -0x1
    lui $at, %hi(own_drawing_state)
    addiu $at, $at, %lo(own_drawing_state)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
    sb $v0, 0x1($s2)
    sll $v0, $a2, 1
    addu $v0, $v0, $a3
    sb $zero, 0x2($v0)
    lbu $v0, 0x3($s2)
    nop
    blez $v0, .L800B05E8
     addu $a0, $a0, $v1
    ori $s4, $zero, 0x1
    addu $s0, $a0, $zero
.L800B02D0:
    lbu $v0, 0x1($s0)
    sb $s4, 0x0($s0)
    sll $v0, $v0, 5
    addu $v0, $s3, $v0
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
     addu $a0, $s0, $zero
    lbu $v0, 0x3($s2)
    addiu $s1, $s1, 0x1
    slt $v0, $s1, $v0
    bne $v0, $zero, .L800B02D0
     addiu $s0, $s0, 0x20
    j .L800B05F4
     addu $v0, $zero, $zero
.L800B0344:
    sll $v0, $a2, 1
    addu $a0, $v0, $a3
    lbu $v0, 0x2($a0)
    ori $a3, $zero, 0x1
    bne $v0, $a3, .L800B0374
     ori $v0, $zero, 0x2
    lui $at, %hi(own_drawing_state)
    addiu $at, $at, %lo(own_drawing_state)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
    j .L800B03D0
     ori $v0, $zero, 0x1
.L800B0374:
    lui $at, %hi(own_drawing_state)
    addiu $at, $at, %lo(own_drawing_state)
    addu $at, $at, $a2
    lb $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800B03A8
     ori $v0, $zero, 0x1
    lui $at, %hi(own_drawing_state)
    addiu $at, $at, %lo(own_drawing_state)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
    j .L800B03D4
     sb $zero, 0x0($a1)
.L800B03A8:
    bne $v1, $a3, .L800B03D4
     nop
    ori $v0, $zero, 0x2
    lui $at, %hi(own_drawing_state)
    addiu $at, $at, %lo(own_drawing_state)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
    ori $v0, $zero, 0x1
    sb $v0, 0x2($a0)
    sb $a2, 0x3($a0)
.L800B03D0:
    sb $v0, 0x0($a1)
.L800B03D4:
    sb $a2, 0x1($a1)
    lbu $v0, 0x0($t0)
    nop
    sb $v0, 0x2($a1)
    lhu $v0, 0x0($t0)
    nop
    srl $v0, $v0, 8
    sb $v0, 0x3($a1)
    lbu $v0, 0x2($t0)
    nop
    sb $v0, 0x4($a1)
    lhu $v0, 0x2($t0)
    nop
    srl $v0, $v0, 8
    sb $v0, 0x5($a1)
    lbu $v0, 0x4($t0)
    nop
    sb $v0, 0x6($a1)
    lhu $v0, 0x4($t0)
    nop
    srl $v0, $v0, 8
    sb $v0, 0x7($a1)
    lbu $v0, 0x6($t0)
    nop
    sb $v0, 0x8($a1)
    lhu $v0, 0x6($t0)
    nop
    srl $v0, $v0, 8
    sb $v0, 0x9($a1)
    lbu $v0, 0x8($t0)
    nop
    sb $v0, 0xA($a1)
    lhu $v0, 0x8($t0)
    nop
    srl $v0, $v0, 8
    sb $v0, 0xB($a1)
    lbu $v0, 0xA($t0)
    nop
    sb $v0, 0xC($a1)
    lhu $v0, 0xA($t0)
    nop
    srl $v0, $v0, 8
    sb $v0, 0xD($a1)
    lbu $v0, 0xC($t0)
    nop
    sb $v0, 0xE($a1)
    lhu $v0, 0xC($t0)
    nop
    srl $v0, $v0, 8
    sb $v0, 0xF($a1)
    lbu $v0, 0xE($t0)
    nop
    sb $v0, 0x10($a1)
    lhu $v0, 0xE($t0)
    nop
    srl $v0, $v0, 8
    sb $v0, 0x11($a1)
    lbu $v0, 0x10($t0)
    nop
    sb $v0, 0x12($a1)
    lhu $v0, 0x10($t0)
    nop
    srl $v0, $v0, 8
    sb $v0, 0x13($a1)
    lbu $v0, 0xC($t0)
    nop
    sb $v0, 0xE($a1)
    lhu $v0, 0xC($t0)
    nop
    srl $v0, $v0, 8
    sb $v0, 0xF($a1)
    lbu $v0, 0xE($t0)
    nop
    sb $v0, 0x10($a1)
    lhu $v0, 0xE($t0)
    nop
    srl $v0, $v0, 8
    sb $v0, 0x11($a1)
    lbu $v0, 0x10($t0)
    nop
    sb $v0, 0x12($a1)
    lhu $v0, 0x10($t0)
    nop
    srl $v0, $v0, 8
    sb $v0, 0x13($a1)
    lbu $v0, 0x14($t0)
    nop
    sb $v0, 0x14($a1)
    lw $v0, 0x14($t0)
    nop
    sra $v0, $v0, 8
    sb $v0, 0x15($a1)
    lh $v0, 0x16($t0)
    nop
    sb $v0, 0x16($a1)
    lb $v0, 0x17($t0)
    nop
    sb $v0, 0x17($a1)
    lbu $v0, 0x18($t0)
    nop
    sb $v0, 0x18($a1)
    lw $v0, 0x18($t0)
    nop
    sra $v0, $v0, 8
    sb $v0, 0x19($a1)
    lh $v0, 0x1A($t0)
    nop
    sb $v0, 0x1A($a1)
    lb $v0, 0x1B($t0)
    nop
    sb $v0, 0x1B($a1)
    lbu $v0, 0x1C($t0)
    nop
    sb $v0, 0x1C($a1)
    lw $v0, 0x1C($t0)
    nop
    sra $v0, $v0, 8
    sb $v0, 0x1D($a1)
    lh $v0, 0x1E($t0)
    nop
    sb $v0, 0x1E($a1)
    lb $v0, 0x1F($t0)
    addu $a0, $s2, $zero
    sb $v0, 0x1F($a1)
    lb $v0, 0x1($a0)
    lui $v1, %hi(model_effect_routines)
    lw $v1, %lo(model_effect_routines)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v0, 0x0($v0)
    nop
    jalr $v0
     nop
.L800B05E8:
    j .L800B05F4
     addu $v0, $zero, $zero
.L800B05F0:
    ori $v0, $zero, 0x1
.L800B05F4:
    lw $ra, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @table field 800A0104 D_800A0104
.section .rodata.D_800A0104, "a", @progbits
.globl D_800A0104
D_800A0104:
    .word .L800AFF04
    .word .L800AFFEC
    .word .L800AFFEC
    .word .L800AFFEC
    .word .L800AFFEC
    .word .L800B0010
    .word .L800AFF2C
    .word .L800AFF2C
    .word .L800AFF2C
    .word .L800AFF2C
    .word .L800AFFEC
    .word .L800AFF2C
    .word .L800AFF2C
    .word .L800B026C

# @routine field 800B480C ModelTintFade
# WHAT IT DOES: Effect 6: adds a colour to a model and lets it move to an end value.
# HOW: Set up, it keeps the colour, the end and the step of each part. Then every call paints the model with the
#      colour as it is and takes one step. It is over one picture after all three parts have reached their ends.
#      A first byte other than 0 or 1 leaves the result open.
# Entry: the model, the effect's bytes: 0 and the model's number, then nine shorts and the byte that says whether
#        polygons outside the picture are painted; or 1 and the number. Exit: 0 while it goes on, 1 when it is set
#        up or over.
.section .text.ModelTintFade, "ax", @progbits
.globl ModelTintFade
ModelTintFade:
    addiu $sp, $sp, -0x58
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    lbu $v1, 0x1($a1)
    lui $a2, %hi(D_800DFE3C)
    addiu $a2, $a2, %lo(D_800DFE3C)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lbu $v1, 0x0($a1)
    nop
    beq $v1, $zero, .L800B4858
     addu $s0, $v0, $a2
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B4920
     nop
    j .L800B4AEC
     nop
.L800B4858:
    lbu $v0, 0x3($a1)
    lbu $v1, 0x2($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x0($s0)
    lbu $v0, 0x5($a1)
    lbu $v1, 0x4($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x2($s0)
    lbu $v0, 0x7($a1)
    lbu $v1, 0x6($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x4($s0)
    lbu $v0, 0x9($a1)
    lbu $v1, 0x8($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x6($s0)
    lbu $v0, 0xB($a1)
    lbu $v1, 0xA($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x8($s0)
    lbu $v0, 0xD($a1)
    lbu $v1, 0xC($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0xA($s0)
    lbu $v0, 0xF($a1)
    lbu $v1, 0xE($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0xC($s0)
    lbu $v0, 0x11($a1)
    lbu $v1, 0x10($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0xE($s0)
    lbu $v0, 0x13($a1)
    lbu $v1, 0x12($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x10($s0)
    lbu $v1, 0x14($a1)
    ori $v0, $zero, 0x1
    sb $zero, 0x13($s0)
    j .L800B4AEC
     sb $v1, 0x12($s0)
.L800B4920:
    lbu $v0, 0x0($s0)
    nop
    sb $v0, -0x20($a2)
    lhu $v0, 0x0($s0)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800DFE1D)
    sb $v0, %lo(D_800DFE1D)($at)
    lbu $v0, 0x2($s0)
    nop
    lui $at, %hi(D_800DFE1E)
    sb $v0, %lo(D_800DFE1E)($at)
    lhu $v0, 0x2($s0)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800DFE1F)
    sb $v0, %lo(D_800DFE1F)($at)
    lbu $v0, 0x4($s0)
    nop
    lui $at, %hi(D_800DFE20)
    sb $v0, %lo(D_800DFE20)($at)
    lhu $v0, 0x4($s0)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800DFE21)
    sb $v0, %lo(D_800DFE21)($at)
    lbu $v0, 0x12($s0)
    nop
    lui $at, %hi(D_800DFE22)
    sb $v0, %lo(D_800DFE22)($at)
    jal ModelTint
     addiu $a1, $a2, -0x20
    lbu $v0, 0x13($s0)
    nop
    bne $v0, $zero, .L800B4AE8
     addu $s1, $zero, $zero
    lhu $v0, 0x0($s0)
    lhu $v1, 0xC($s0)
    lh $a0, 0xC($s0)
    addu $v0, $v0, $v1
    bltz $a0, .L800B49E8
     sh $v0, 0x0($s0)
    sll $v0, $v0, 16
    lh $v1, 0x6($s0)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B4A00
     nop
    j .L800B4A0C
     nop
.L800B49E8:
    sll $v0, $v0, 16
    lh $v1, 0x6($s0)
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800B4A0C
     nop
.L800B4A00:
    lhu $v0, 0x6($s0)
    ori $s1, $s1, 0x1
    sh $v0, 0x0($s0)
.L800B4A0C:
    lhu $v0, 0x2($s0)
    lhu $v1, 0xE($s0)
    lh $a0, 0xE($s0)
    addu $v0, $v0, $v1
    bltz $a0, .L800B4A44
     sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lh $v1, 0x8($s0)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B4A5C
     nop
    j .L800B4A68
     nop
.L800B4A44:
    sll $v0, $v0, 16
    lh $v1, 0x8($s0)
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800B4A68
     nop
.L800B4A5C:
    lhu $v0, 0x8($s0)
    ori $s1, $s1, 0x2
    sh $v0, 0x2($s0)
.L800B4A68:
    lhu $v0, 0x4($s0)
    lhu $v1, 0x10($s0)
    lh $a0, 0x10($s0)
    addu $v0, $v0, $v1
    bltz $a0, .L800B4AA0
     sh $v0, 0x4($s0)
    sll $v0, $v0, 16
    lh $v1, 0xA($s0)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B4AB8
     ori $v0, $zero, 0x7
    j .L800B4AC8
     nop
.L800B4AA0:
    sll $v0, $v0, 16
    lh $v1, 0xA($s0)
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800B4AC8
     ori $v0, $zero, 0x7
.L800B4AB8:
    lhu $v0, 0xA($s0)
    ori $s1, $s1, 0x4
    sh $v0, 0x4($s0)
    ori $v0, $zero, 0x7
.L800B4AC8:
    bne $s1, $v0, .L800B4AE0
     nop
    lbu $v0, 0x13($s0)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x13($s0)
.L800B4AE0:
    j .L800B4AEC
     addu $v0, $zero, $zero
.L800B4AE8:
    ori $v0, $zero, 0x1
.L800B4AEC:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine field 800B4B04 ModelLightKeep
# WHAT IT DOES: Effect 7: gives a model lights of its own, for as long as the script wants.
# HOW: Set up, it keeps the colours and directions. Then every call lights the model with them.
# Entry: the model, the effect's bytes: 0 and the model's number, then the colour everywhere, three colours and
#        nine shorts of directions; or 1 and the number. Exit: 1 when it is set up, else 0: it never ends.
.section .text.ModelLightKeep, "ax", @progbits
.globl ModelLightKeep
ModelLightKeep:
    addiu $sp, $sp, -0x50
    sw $ra, 0x48($sp)
    lbu $v1, 0x1($a1)
    lui $a3, %hi(D_800DFE3C)
    addiu $a3, $a3, %lo(D_800DFE3C)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lbu $v1, 0x0($a1)
    nop
    beq $v1, $zero, .L800B4B48
     addu $a2, $v0, $a3
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B4C90
     addu $v0, $zero, $zero
    j .L800B4E9C
     nop
.L800B4B48:
    lbu $v0, 0x2($a1)
    nop
    sb $v0, 0x0($a2)
    lbu $v0, 0x3($a1)
    nop
    sb $v0, 0x1($a2)
    lbu $v0, 0x4($a1)
    nop
    sb $v0, 0x2($a2)
    lbu $v0, 0x5($a1)
    nop
    sb $v0, 0x3($a2)
    lbu $v0, 0x6($a1)
    nop
    sb $v0, 0x4($a2)
    lbu $v0, 0x7($a1)
    nop
    sb $v0, 0x5($a2)
    lbu $v0, 0x8($a1)
    nop
    sb $v0, 0x6($a2)
    lbu $v0, 0x9($a1)
    nop
    sb $v0, 0x7($a2)
    lbu $v0, 0xA($a1)
    nop
    sb $v0, 0x8($a2)
    lbu $v0, 0xB($a1)
    nop
    sb $v0, 0x9($a2)
    lbu $v0, 0xC($a1)
    nop
    sb $v0, 0xA($a2)
    lbu $v1, 0xD($a1)
    ori $v0, $zero, 0x1
    sb $v1, 0xB($a2)
    lbu $v1, 0xF($a1)
    lbu $a0, 0xE($a1)
    sll $v1, $v1, 8
    or $a0, $a0, $v1
    sh $a0, 0xC($a2)
    lbu $v1, 0x11($a1)
    lbu $a0, 0x10($a1)
    sll $v1, $v1, 8
    or $a0, $a0, $v1
    sh $a0, 0xE($a2)
    lbu $v1, 0x13($a1)
    lbu $a0, 0x12($a1)
    sll $v1, $v1, 8
    or $a0, $a0, $v1
    sh $a0, 0x10($a2)
    lbu $v1, 0x15($a1)
    lbu $a0, 0x14($a1)
    sll $v1, $v1, 8
    or $a0, $a0, $v1
    sh $a0, 0x12($a2)
    lbu $v1, 0x17($a1)
    lbu $a0, 0x16($a1)
    sll $v1, $v1, 8
    or $a0, $a0, $v1
    sh $a0, 0x14($a2)
    lbu $v1, 0x19($a1)
    lbu $a0, 0x18($a1)
    sll $v1, $v1, 8
    or $a0, $a0, $v1
    sh $a0, 0x16($a2)
    lbu $v1, 0x1B($a1)
    lbu $a0, 0x1A($a1)
    sll $v1, $v1, 8
    or $a0, $a0, $v1
    sh $a0, 0x18($a2)
    lbu $v1, 0x1D($a1)
    lbu $a0, 0x1C($a1)
    sll $v1, $v1, 8
    or $a0, $a0, $v1
    sh $a0, 0x1A($a2)
    lbu $v1, 0x1F($a1)
    lbu $a0, 0x1E($a1)
    sll $v1, $v1, 8
    or $a0, $a0, $v1
    j .L800B4E9C
     sh $a0, 0x1C($a2)
.L800B4C90:
    lbu $v0, 0x0($a2)
    nop
    sb $v0, -0x20($a3)
    lbu $v0, 0x1($a2)
    nop
    lui $at, %hi(D_800DFE1D)
    sb $v0, %lo(D_800DFE1D)($at)
    lbu $v0, 0x2($a2)
    nop
    lui $at, %hi(D_800DFE1E)
    sb $v0, %lo(D_800DFE1E)($at)
    lbu $v0, 0x3($a2)
    nop
    lui $at, %hi(D_800DFE1F)
    sb $v0, %lo(D_800DFE1F)($at)
    lbu $v0, 0x4($a2)
    nop
    lui $at, %hi(D_800DFE20)
    sb $v0, %lo(D_800DFE20)($at)
    lbu $v0, 0x5($a2)
    nop
    lui $at, %hi(D_800DFE21)
    sb $v0, %lo(D_800DFE21)($at)
    lbu $v0, 0x6($a2)
    nop
    lui $at, %hi(D_800DFE22)
    sb $v0, %lo(D_800DFE22)($at)
    lbu $v0, 0x7($a2)
    nop
    lui $at, %hi(D_800DFE23)
    sb $v0, %lo(D_800DFE23)($at)
    lbu $v0, 0x8($a2)
    nop
    lui $at, %hi(D_800DFE24)
    sb $v0, %lo(D_800DFE24)($at)
    lbu $v0, 0x9($a2)
    nop
    lui $at, %hi(D_800DFE25)
    sb $v0, %lo(D_800DFE25)($at)
    lbu $v0, 0xA($a2)
    nop
    lui $at, %hi(D_800DFE26)
    sb $v0, %lo(D_800DFE26)($at)
    lbu $v0, 0xB($a2)
    nop
    lui $at, %hi(D_800DFE27)
    sb $v0, %lo(D_800DFE27)($at)
    lbu $v0, 0xC($a2)
    nop
    lui $at, %hi(D_800DFE28)
    sb $v0, %lo(D_800DFE28)($at)
    lhu $v0, 0xC($a2)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800DFE29)
    sb $v0, %lo(D_800DFE29)($at)
    lbu $v0, 0xE($a2)
    nop
    lui $at, %hi(D_800DFE2A)
    sb $v0, %lo(D_800DFE2A)($at)
    lhu $v0, 0xE($a2)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800DFE2B)
    sb $v0, %lo(D_800DFE2B)($at)
    lbu $v0, 0x10($a2)
    nop
    lui $at, %hi(D_800DFE2C)
    sb $v0, %lo(D_800DFE2C)($at)
    lhu $v0, 0x10($a2)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800DFE2D)
    sb $v0, %lo(D_800DFE2D)($at)
    lbu $v0, 0x12($a2)
    nop
    lui $at, %hi(D_800DFE2E)
    sb $v0, %lo(D_800DFE2E)($at)
    lhu $v0, 0x12($a2)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800DFE2F)
    sb $v0, %lo(D_800DFE2F)($at)
    lbu $v0, 0x14($a2)
    nop
    lui $at, %hi(D_800DFE30)
    sb $v0, %lo(D_800DFE30)($at)
    lhu $v0, 0x14($a2)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800DFE31)
    sb $v0, %lo(D_800DFE31)($at)
    lbu $v0, 0x16($a2)
    nop
    lui $at, %hi(D_800DFE32)
    sb $v0, %lo(D_800DFE32)($at)
    lhu $v0, 0x16($a2)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800DFE33)
    sb $v0, %lo(D_800DFE33)($at)
    lbu $v0, 0x18($a2)
    nop
    lui $at, %hi(D_800DFE34)
    sb $v0, %lo(D_800DFE34)($at)
    lhu $v0, 0x18($a2)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800DFE35)
    sb $v0, %lo(D_800DFE35)($at)
    lbu $v0, 0x1A($a2)
    nop
    lui $at, %hi(D_800DFE36)
    sb $v0, %lo(D_800DFE36)($at)
    lhu $v0, 0x1A($a2)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800DFE37)
    sb $v0, %lo(D_800DFE37)($at)
    lbu $v0, 0x1C($a2)
    nop
    lui $at, %hi(D_800DFE38)
    sb $v0, %lo(D_800DFE38)($at)
    lhu $v0, 0x1C($a2)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800DFE39)
    sb $v0, %lo(D_800DFE39)($at)
    jal ModelLight
     addiu $a1, $a3, -0x20
    addu $v0, $zero, $zero
.L800B4E9C:
    lw $ra, 0x48($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine field 800B4EAC ModelLimitTintFade
# WHAT IT DOES: Effect 8: adds a colour to what lies beyond a limit; colour and limit move to end values.
# HOW: Like effect 6, with the limit as a fourth part.
# Entry: the model, the effect's bytes: 0 and the model's number, then twelve shorts and the byte that says how it
#        is painted; or 1 and the number. Exit: 0 while it goes on, 1 when it is set up or over.
.section .text.ModelLimitTintFade, "ax", @progbits
.globl ModelLimitTintFade
ModelLimitTintFade:
    addiu $sp, $sp, -0x70
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    lbu $v1, 0x1($a1)
    lui $a2, %hi(D_800DFE3C)
    addiu $a2, $a2, %lo(D_800DFE3C)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lbu $v1, 0x0($a1)
    nop
    beq $v1, $zero, .L800B4EF8
     addu $s0, $v0, $a2
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B4FFC
     nop
    j .L800B5248
     nop
.L800B4EF8:
    lbu $v0, 0x3($a1)
    lbu $v1, 0x2($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x0($s0)
    lbu $v0, 0x5($a1)
    lbu $v1, 0x4($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x2($s0)
    lbu $v0, 0x7($a1)
    lbu $v1, 0x6($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x4($s0)
    lbu $v0, 0x9($a1)
    lbu $v1, 0x8($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x6($s0)
    lbu $v0, 0xB($a1)
    lbu $v1, 0xA($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x8($s0)
    lbu $v0, 0xD($a1)
    lbu $v1, 0xC($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0xA($s0)
    lbu $v0, 0xF($a1)
    lbu $v1, 0xE($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0xC($s0)
    lbu $v0, 0x11($a1)
    lbu $v1, 0x10($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0xE($s0)
    lbu $v0, 0x13($a1)
    lbu $v1, 0x12($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x10($s0)
    lbu $v0, 0x15($a1)
    lbu $v1, 0x14($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x12($s0)
    lbu $v0, 0x17($a1)
    lbu $v1, 0x16($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x14($s0)
    lbu $v0, 0x19($a1)
    lbu $v1, 0x18($a1)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x16($s0)
    lbu $v1, 0x1A($a1)
    ori $v0, $zero, 0x1
    sb $zero, 0x19($s0)
    j .L800B5248
     sb $v1, 0x18($s0)
.L800B4FFC:
    lbu $v0, 0x0($s0)
    nop
    sb $v0, -0x20($a2)
    lhu $v0, 0x0($s0)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800DFE1D)
    sb $v0, %lo(D_800DFE1D)($at)
    lbu $v0, 0x2($s0)
    nop
    lui $at, %hi(D_800DFE1E)
    sb $v0, %lo(D_800DFE1E)($at)
    lhu $v0, 0x2($s0)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800DFE1F)
    sb $v0, %lo(D_800DFE1F)($at)
    lbu $v0, 0x4($s0)
    nop
    lui $at, %hi(D_800DFE20)
    sb $v0, %lo(D_800DFE20)($at)
    lhu $v0, 0x4($s0)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800DFE21)
    sb $v0, %lo(D_800DFE21)($at)
    lbu $v0, 0x6($s0)
    nop
    lui $at, %hi(D_800DFE22)
    sb $v0, %lo(D_800DFE22)($at)
    lhu $v0, 0x6($s0)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800DFE23)
    sb $v0, %lo(D_800DFE23)($at)
    lbu $v0, 0x18($s0)
    nop
    lui $at, %hi(D_800DFE24)
    sb $v0, %lo(D_800DFE24)($at)
    jal ModelLimitTint
     addiu $a1, $a2, -0x20
    lbu $v0, 0x19($s0)
    nop
    bne $v0, $zero, .L800B5244
     addu $s1, $zero, $zero
    lhu $v0, 0x0($s0)
    lhu $v1, 0x10($s0)
    lh $a0, 0x10($s0)
    addu $v0, $v0, $v1
    bltz $a0, .L800B50E8
     sh $v0, 0x0($s0)
    sll $v0, $v0, 16
    lh $v1, 0x8($s0)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B5100
     nop
    j .L800B510C
     nop
.L800B50E8:
    sll $v0, $v0, 16
    lh $v1, 0x8($s0)
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800B510C
     nop
.L800B5100:
    lhu $v0, 0x8($s0)
    ori $s1, $s1, 0x1
    sh $v0, 0x0($s0)
.L800B510C:
    lhu $v0, 0x2($s0)
    lhu $v1, 0x12($s0)
    lh $a0, 0x12($s0)
    addu $v0, $v0, $v1
    bltz $a0, .L800B5144
     sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lh $v1, 0xA($s0)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B515C
     nop
    j .L800B5168
     nop
.L800B5144:
    sll $v0, $v0, 16
    lh $v1, 0xA($s0)
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800B5168
     nop
.L800B515C:
    lhu $v0, 0xA($s0)
    ori $s1, $s1, 0x2
    sh $v0, 0x2($s0)
.L800B5168:
    lhu $v0, 0x4($s0)
    lhu $v1, 0x14($s0)
    lh $a0, 0x14($s0)
    addu $v0, $v0, $v1
    bltz $a0, .L800B51A0
     sh $v0, 0x4($s0)
    sll $v0, $v0, 16
    lh $v1, 0xC($s0)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B51B8
     nop
    j .L800B51C4
     nop
.L800B51A0:
    sll $v0, $v0, 16
    lh $v1, 0xC($s0)
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800B51C4
     nop
.L800B51B8:
    lhu $v0, 0xC($s0)
    ori $s1, $s1, 0x4
    sh $v0, 0x4($s0)
.L800B51C4:
    lhu $v0, 0x6($s0)
    lhu $v1, 0x16($s0)
    lh $a0, 0x16($s0)
    addu $v0, $v0, $v1
    bltz $a0, .L800B51FC
     sh $v0, 0x6($s0)
    sll $v0, $v0, 16
    lh $v1, 0xE($s0)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B5214
     ori $v0, $zero, 0xF
    j .L800B5224
     nop
.L800B51FC:
    sll $v0, $v0, 16
    lh $v1, 0xE($s0)
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800B5224
     ori $v0, $zero, 0xF
.L800B5214:
    lhu $v0, 0xE($s0)
    ori $s1, $s1, 0x8
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0xF
.L800B5224:
    bne $s1, $v0, .L800B523C
     nop
    lbu $v0, 0x19($s0)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x19($s0)
.L800B523C:
    j .L800B5248
     addu $v0, $zero, $zero
.L800B5244:
    ori $v0, $zero, 0x1
.L800B5248:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop
