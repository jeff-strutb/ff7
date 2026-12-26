# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800B5618 ModelWaterStep
# WHAT IT DOES: Effect 9: lets a model stand in water.
# HOW: Set up, it keeps the height of the surface and the colour, and makes the rings ready. Then every call tints
#      what is below the surface with effect 4. While the model does not play its first animation, both ends of
#      each bone that has a part are turned into the view; when the surface lies between them, or up to an eighth
#      of the bone's length past its end, a ring is put where they meet, 40 pixels wide and smaller with the
#      distance, never below 8. The rings lie in front of everything: the depth worked out for them always ends as
#      0. Each of the four pictures of a ring stays for three calls. The mean depth of the two ends is worked out
#      for nothing: it is taken only where it equals the bone's length, which is taken otherwise. The words show that
#      both ways end with the same value; that the length is what the original compared with is a guess.
# Entry: the model, the effect's bytes: 0 and the model's number, then the height, three shorts of colour and the
#        bits for effect 4; or 1 and the number. The ordering table is in model_ot. Exit: 0, it never ends.
.section .text.ModelWaterStep, "ax", @progbits
.globl ModelWaterStep
ModelWaterStep:
    addiu $sp, $sp, -0x80
    sw $s2, 0x68($sp)
    addu $s2, $a0, $zero
    lui $a2, %hi(D_800D5ADC)
    addiu $a2, $a2, %lo(D_800D5ADC)
    sw $ra, 0x7C($sp)
    sw $s6, 0x78($sp)
    sw $s5, 0x74($sp)
    sw $s4, 0x70($sp)
    sw $s3, 0x6C($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    lbu $s1, 0x1($a1)
    lbu $v1, 0x0($a1)
    sll $v0, $s1, 4
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    beq $v1, $zero, .L800B5678
     addu $s0, $v0, $a2
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B56EC
     addu $a0, $s2, $zero
    j .L800B5C9C
     nop
.L800B5678:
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
    addu $a0, $s2, $zero
    sh $zero, 0x8($s0)
    sh $zero, 0xA($s0)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    sh $v1, 0x6($s0)
    lbu $v0, 0xA($a1)
    addu $a1, $s1, $zero
    jal ModelWaterRingsInit
     sb $v0, 0xC($s0)
    j .L800B5C9C
     nop
.L800B56EC:
    lbu $v0, 0x2($s0)
    nop
    sb $v0, -0x20($a2)
    lhu $v0, 0x2($s0)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800D5ABD)
    sb $v0, %lo(D_800D5ABD)($at)
    lbu $v0, 0x4($s0)
    nop
    lui $at, %hi(D_800D5ABE)
    sb $v0, %lo(D_800D5ABE)($at)
    lhu $v0, 0x4($s0)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800D5ABF)
    sb $v0, %lo(D_800D5ABF)($at)
    lbu $v0, 0x6($s0)
    nop
    lui $at, %hi(D_800D5AC0)
    sb $v0, %lo(D_800D5AC0)($at)
    lhu $v0, 0x6($s0)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(D_800D5AC1)
    sb $v0, %lo(D_800D5AC1)($at)
    lbu $v0, 0x0($s0)
    nop
    lui $at, %hi(D_800D5AC2)
    sb $v0, %lo(D_800D5AC2)($at)
    lhu $v0, 0x0($s0)
    lui $s3, %hi(model_ot)
    lw $s3, %lo(model_ot)($s3)
    srl $v0, $v0, 8
    lui $at, %hi(D_800D5AC3)
    sb $v0, %lo(D_800D5AC3)($at)
    lbu $v0, 0xC($s0)
    nop
    lui $at, %hi(D_800D5AC4)
    sb $v0, %lo(D_800D5AC4)($at)
    jal ModelLimitTint
     addiu $a1, $a2, -0x20
    sll $v0, $s1, 5
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074D6A)
    addiu $at, $at, %lo(D_80074D6A)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800B5C9C
     ori $v0, $zero, 0x1000
    ori $t1, $zero, 0x1
    lbu $t8, 0x2($s2)
    lw $s5, 0x1C($s2)
    sh $v0, 0x20($sp)
    sh $v0, 0x18($sp)
    sh $v0, 0x10($sp)
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    lui $v0, %hi(water_rings)
    lw $v0, %lo(water_rings)($v0)
    lui $a0, %hi(model_buffer)
    lbu $a0, %lo(model_buffer)($a0)
    sll $v1, $v1, 3
    sw $zero, 0x2C($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x24($sp)
    sh $zero, 0x1E($sp)
    sh $zero, 0x1C($sp)
    sh $zero, 0x1A($sp)
    sh $zero, 0x16($sp)
    sh $zero, 0x14($sp)
    addu $v1, $v1, $v0
    slt $v0, $t1, $t8
    beq $v0, $zero, .L800B5C9C
     sh $zero, 0x12($sp)
    addiu $t3, $sp, 0x30
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $t7, $v0, 3
    ori $s4, $zero, 0x90
    ori $t9, $zero, 0xB0
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $s1, 0xFF00
    addiu $a2, $v1, 0x5C
.L800B5858:
    sll $v0, $t1, 2
    addu $v0, $v0, $s5
    lb $v0, 0x3($v0)
    nop
    beq $v0, $zero, .L800B5C8C
     sll $v0, $t1, 5
    lw $v1, 0x20($s2)
    nop
    addu $v0, $v0, $v1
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
    lui $t0, 0x1F80
    ori $t0, $t0, 0x200
    lui $a1, 0x1F80
    ori $a1, $a1, 0x208
    lui $a3, 0x1F80
    ori $a3, $a3, 0x210
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $zero, 0x34($sp)
    lwc2 $0, 0x0($t3)
    lwc2 $1, 0x4($t3)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($t0)
    sh $t5, 0x2($t0)
    sh $t6, 0x4($t0)
    swc2 $19, 0x0($a3)
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    lhu $v0, 0x58($a2)
    nop
    nor $v0, $zero, $v0
    sh $v0, 0x34($sp)
    lwc2 $0, 0x0($t3)
    lwc2 $1, 0x4($t3)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($a1)
    sh $t5, 0x2($a1)
    sh $t6, 0x4($a1)
    lui $s6, 0x1F80
    ori $s6, $s6, 0x214
    swc2 $19, 0x0($s6)
    lui $v0, %hi(D_1F80020C)
    lh $v0, %lo(D_1F80020C)($v0)
    lui $a0, %hi(D_1F800204)
    lh $a0, %lo(D_1F800204)($a0)
    nop
    beq $v0, $a0, .L800B5BF0
     subu $v0, $v0, $a0
    lh $v1, 0x0($s0)
    nop
    subu $v1, $v1, $a0
    sll $v1, $v1, 12
    div $zero, $v1, $v0
    bne $v0, $zero, .L800B599C
     nop
    break 7
.L800B599C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800B59B4
     lui $at, 0x8000
    bne $v1, $at, .L800B59B4
     nop
    break 6
.L800B59B4:
    mflo $a0
    nop
    sltiu $v0, $a0, 0x1200
    beq $v0, $zero, .L800B5BF0
     ori $v0, $zero, 0x1
    sh $v0, 0x5A($a2)
    lhu $v0, 0x0($s0)
    nop
    sh $v0, 0x54($a2)
    lh $v0, 0x0($a1)
    lh $v1, 0x0($t0)
    nop
    subu $v0, $v0, $v1
    mult $a0, $v0
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sh $v0, 0x50($a2)
    lui $v0, %hi(D_1F80020A)
    lh $v0, %lo(D_1F80020A)($v0)
    lui $v1, %hi(D_1F800202)
    lh $v1, %lo(D_1F800202)($v1)
    nop
    subu $v0, $v0, $v1
    mult $a0, $v0
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sh $v0, 0x52($a2)
    lw $s6, 0x20($s2)
    nop
    lw $t4, 0x0($s6)
    lw $t5, 0x4($s6)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s6)
    lw $t5, 0xC($s6)
    lw $t6, 0x10($s6)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s6)
    lw $t5, 0x18($s6)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s6)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lhu $v0, 0x50($a2)
    nop
    sh $v0, 0x30($sp)
    lhu $v0, 0x52($a2)
    nop
    sh $v0, 0x32($sp)
    lhu $v0, 0x54($a2)
    nop
    sh $v0, 0x34($sp)
    lwc2 $0, 0x0($t3)
    lwc2 $1, 0x4($t3)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $sp, 0x38
    swc2 $14, 0x0($v0)
    lui $v0, 0x1F80
    ori $v0, $v0, 0x218
    swc2 $19, 0x0($v0)
    lw $v1, 0x0($v0)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    bgez $v0, .L800B5ADC
     nop
    addiu $v0, $v0, 0x7FF
.L800B5ADC:
    sra $v0, $v0, 11
    subu $v0, $zero, $v0
    addiu $v0, $v0, 0x28
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800B5B04
     addu $a0, $t7, $a2
    ori $a1, $zero, 0x8
.L800B5B04:
    sll $v0, $a1, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    lhu $v0, 0x38($sp)
    sra $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x8($a0)
    lhu $v0, 0x3A($sp)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xA($a0)
    lhu $v0, 0x38($sp)
    nop
    subu $v0, $v0, $v1
    addu $v0, $a1, $v0
    sh $v0, 0x10($a0)
    lhu $v0, 0x3A($sp)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x12($a0)
    lhu $v0, 0x38($sp)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x18($a0)
    lhu $v0, 0x3A($sp)
    nop
    subu $v0, $v0, $v1
    addu $v0, $a1, $v0
    sh $v0, 0x1A($a0)
    lhu $v0, 0x38($sp)
    nop
    subu $v0, $v0, $v1
    addu $v0, $a1, $v0
    sh $v0, 0x20($a0)
    lhu $v0, 0x3A($sp)
    nop
    subu $v0, $v0, $v1
    addu $v0, $a1, $v0
    sh $v0, 0x22($a0)
    lh $v0, 0x8($s0)
    sb $s4, 0xD($a0)
    sll $v0, $v0, 5
    sb $v0, 0xC($a0)
    lh $v0, 0x8($s0)
    sb $s4, 0x15($a0)
    sll $v0, $v0, 5
    addiu $v0, $v0, 0x20
    sb $v0, 0x14($a0)
    lh $v0, 0x8($s0)
    sb $t9, 0x1D($a0)
    sll $v0, $v0, 5
    sb $v0, 0x1C($a0)
    lh $v0, 0x8($s0)
    sb $t9, 0x25($a0)
    sll $v0, $v0, 5
    addiu $v0, $v0, 0x20
    j .L800B5BF4
     sb $v0, 0x24($a0)
.L800B5BF0:
    sh $zero, 0x5A($a2)
.L800B5BF4:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    nop
    addu $v0, $v0, $v1
    lh $v1, 0x58($a2)
    sra $v0, $v0, 1
    addu $v0, $v1, $zero
    lw $v1, 0x8($a3)
    bgez $v0, .L800B5C20
     nop
    addiu $v0, $v0, 0x7
.L800B5C20:
    srl $v0, $v0, 31
    subu $v0, $v1, $v0
    beq $v0, $zero, .L800B5C34
     sw $v0, 0x8($a3)
    sw $zero, 0x8($a3)
.L800B5C34:
    lh $v1, 0x5A($a2)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800B5C8C
     addu $a0, $t7, $a2
    lw $v0, 0x8($a3)
    lw $v1, 0x0($a0)
    sll $v0, $v0, 2
    addu $v0, $v0, $s3
    lw $v0, 0x0($v0)
    and $v1, $v1, $s1
    and $v0, $v0, $t2
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $v1, 0x8($a3)
    nop
    sll $v1, $v1, 2
    addu $v1, $v1, $s3
    lw $v0, 0x0($v1)
    and $a0, $a0, $t2
    and $v0, $v0, $s1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L800B5C8C:
    addiu $t1, $t1, 0x1
    slt $v0, $t1, $t8
    bne $v0, $zero, .L800B5858
     addiu $a2, $a2, 0x5C
.L800B5C9C:
    lhu $v0, 0xA($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0xA($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800B5CE8
     addu $v0, $zero, $zero
    lhu $v0, 0x8($s0)
    sh $zero, 0xA($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x8($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L800B5CE8
     addu $v0, $zero, $zero
    sh $zero, 0x8($s0)
.L800B5CE8:
    lw $ra, 0x7C($sp)
    lw $s6, 0x78($sp)
    lw $s5, 0x74($sp)
    lw $s4, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine field 800B5D14 ModelWaterRingsInit
# WHAT IT DOES: Makes the rings of a model ready for the water it stands in.
# HOW: Fills what stays the same in the packets of both buffers: half mixed with what is behind, no light, the
#      texture page and the palette. Keeps the length of every bone, with the sign changed.
# Entry: the model, its number. Exit: nothing.
.section .text.ModelWaterRingsInit, "ax", @progbits
.globl ModelWaterRingsInit
ModelWaterRingsInit:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    lui $v0, %hi(water_rings)
    lw $v0, %lo(water_rings)($v0)
    sll $v1, $v1, 3
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    jal GetGraphType
     addu $s0, $v1, $v0
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800B5D78
     ori $s1, $zero, 0x6C2C
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800B5D7C
     ori $t0, $zero, 0x9B
.L800B5D78:
    ori $t0, $zero, 0x22B
.L800B5D7C:
    ori $t3, $zero, 0x1F
    ori $a3, $zero, 0x1
    ori $t2, $zero, 0x9
    ori $t1, $zero, 0x2C
    ori $a1, $zero, 0x80
    lw $v0, 0x1C($s2)
    addiu $a0, $s0, 0x5C
    addiu $a2, $v0, 0x4
.L800B5D9C:
    sb $t1, 0x7($a0)
    lbu $v0, 0x7($a0)
    sb $t1, 0x2F($a0)
    lbu $v1, 0x2F($a0)
    addiu $a3, $a3, 0x1
    sb $t2, 0x3($a0)
    sb $t2, 0x2B($a0)
    sb $a1, 0x2E($a0)
    sb $a1, 0x6($a0)
    sb $a1, 0x2D($a0)
    sb $a1, 0x5($a0)
    sb $a1, 0x2C($a0)
    sb $a1, 0x4($a0)
    sh $s1, 0x36($a0)
    sh $s1, 0xE($a0)
    sh $t0, 0x3E($a0)
    sh $t0, 0x16($a0)
    sh $zero, 0x50($a0)
    sh $zero, 0x52($a0)
    sh $zero, 0x54($a0)
    ori $v0, $v0, 0x2
    ori $v1, $v1, 0x2
    sb $v0, 0x7($a0)
    sb $v1, 0x2F($a0)
    lhu $v0, 0x0($a2)
    addiu $a2, $a2, 0x4
    sh $zero, 0x5A($a0)
    subu $v0, $zero, $v0
    sh $v0, 0x58($a0)
    slt $v0, $a3, $t3
    bne $v0, $zero, .L800B5D9C
     addiu $a0, $a0, 0x5C
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
