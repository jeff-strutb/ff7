# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800ABC18 SetFortShadedModel
# WHAT IT DOES: Puts the pose of a unit into one of the three shaded models.
# HOW: A pose holds the number of faces, the place of its points, and for each face nine colours and three numbers of
#      points. The colours are not used: model 0, for the unit that fades, gets the red that is left of it, the two
#      markers a dark red in both draw buffers.
# Entry: the unit and the number of the model. Exit: fort_shaded_lists holds the model's faces and their number.
.section .text.SetFortShadedModel, "ax", @progbits
.globl SetFortShadedModel
SetFortShadedModel:
    addiu $sp, $sp, -0x10
    addu $t4, $a0, $zero
    sll $a1, $a1, 16
    sra $a3, $a1, 16
    sll $a0, $a3, 2
    addu $a0, $a0, $a3
    sll $a0, $a0, 3
    addu $a0, $a0, $a3
    sll $v0, $a0, 5
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v1, %hi(D_80107C2C)
    addiu $v1, $v1, %lo(D_80107C2C)
    addu $t0, $a0, $v1
    lui $a1, 0x801B
    lhu $v0, 0x6($t4)
    addu $t1, $zero, $zero
    sll $v0, $v0, 1
    lui $at, %hi(D_801B0000)
    addu $at, $v0, $at
    lhu $v1, %lo(D_801B0000)($at)
    lbu $v0, 0x2B($t4)
    andi $v1, $v1, 0xFFFC
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    sll $v1, $a3, 3
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    addu $v0, $v0, $a1
    addu $a2, $v0, $zero
    lbu $t3, 0x0($v0)
    addiu $v0, $v0, 0x2
    lhu $a1, 0x0($v0)
    addiu $v0, $v0, 0x2
    lui $at, %hi(fort_shaded_lists)
    addiu $at, $at, %lo(fort_shaded_lists)
    addu $at, $at, $v1
    sw $t0, 0x0($at)
    lui $at, %hi(fort_fading_model)
    addiu $at, $at, %lo(fort_fading_model)
    addu $at, $at, $a0
    sw $t3, 0x0($at)
    lui $at, %hi(D_8012C36C)
    addiu $at, $at, %lo(D_8012C36C)
    addu $at, $at, $v1
    sh $t3, 0x0($at)
    beq $t3, $zero, .L800ABE48
     addu $a1, $a1, $a2
    addu $a0, $a3, $zero
    ori $t2, $zero, 0x40
    addiu $a3, $v0, 0xB
    addiu $a2, $t0, 0x64
.L800ABCF0:
    bne $a0, $zero, .L800ABD40
     nop
    lui $v0, %hi(fort_draw_buffer)
    lw $v0, %lo(fort_draw_buffer)($v0)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lbu $v0, 0x5($t4)
    addu $v1, $t0, $v1
    sb $zero, 0x1E($v1)
    sb $zero, 0x1D($v1)
    sb $zero, 0x12($v1)
    sb $zero, 0x11($v1)
    sb $zero, 0x6($v1)
    sb $zero, 0x5($v1)
    sb $v0, 0x1C($v1)
    sb $v0, 0x10($v1)
    j .L800ABD88
     sb $v0, 0x4($v1)
.L800ABD40:
    sb $t2, -0x48($a2)
    sb $t2, -0x54($a2)
    sb $t2, -0x60($a2)
    sb $zero, -0x46($a2)
    sb $zero, -0x47($a2)
    sb $zero, -0x52($a2)
    sb $zero, -0x53($a2)
    sb $zero, -0x5E($a2)
    sb $zero, -0x5F($a2)
    sb $t2, -0x20($a2)
    sb $t2, -0x2C($a2)
    sb $t2, -0x38($a2)
    sb $zero, -0x1E($a2)
    sb $zero, -0x1F($a2)
    sb $zero, -0x2A($a2)
    sb $zero, -0x2B($a2)
    sb $zero, -0x36($a2)
    sb $zero, -0x37($a2)
.L800ABD88:
    lbu $v1, -0x2($a3)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v1, $a1, $v0
    lhu $v0, 0x0($v1)
    nop
    sh $v0, -0x14($a2)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, -0x12($a2)
    lhu $v0, 0x4($v1)
    nop
    sh $v0, -0x10($a2)
    lbu $v1, -0x1($a3)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v1, $a1, $v0
    lhu $v0, 0x0($v1)
    nop
    sh $v0, -0xC($a2)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, -0xA($a2)
    lhu $v0, 0x4($v1)
    nop
    sh $v0, -0x8($a2)
    lbu $v1, 0x0($a3)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v1, $a1, $v0
    lhu $v0, 0x0($v1)
    addiu $t0, $t0, 0x68
    sh $v0, -0x4($a2)
    lhu $v0, 0x2($v1)
    addiu $t1, $t1, 0x1
    sh $v0, -0x2($a2)
    lhu $v0, 0x4($v1)
    addiu $a3, $a3, 0xC
    sh $v0, 0x0($a2)
    slt $v0, $t1, $t3
    bne $v0, $zero, .L800ABCF0
     addiu $a2, $a2, 0x68
.L800ABE48:
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine condor 800ABE54 SetFortUnitModel
# WHAT IT DOES: Puts the pose of a unit into the model of its slot.
# HOW: The colours of the faces are set for this draw buffer; an entry in the list of colour changes does the other one
#      in the next frame. With fort_unit_too_dear set the model is tinted blue: the strongest colour of each corner in blue
#      and half of it in the others.
# Entry: the unit. Exit: fort_colour_change_count has gone up by one.
.section .text.SetFortUnitModel, "ax", @progbits
.globl SetFortUnitModel
SetFortUnitModel:
    addiu $sp, $sp, -0x10
    lui $a2, 0x801B
    lhu $v0, 0x6($a0)
    lhu $v1, 0x8($a0)
    sll $v0, $v0, 1
    lui $at, %hi(D_801B0000)
    addu $at, $v0, $at
    lhu $a1, %lo(D_801B0000)($at)
    lbu $v0, 0x2B($a0)
    sll $a0, $v1, 6
    addu $a0, $a0, $v1
    sll $a0, $a0, 4
    addu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v1, %hi(D_800C0994)
    addiu $v1, $v1, %lo(D_800C0994)
    addu $t2, $a0, $v1
    andi $a1, $a1, 0xFFFC
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    addu $a1, $a1, $v0
    lw $v0, 0x0($a1)
    lui $a1, %hi(fort_colour_change_count)
    lw $a1, %lo(fort_colour_change_count)($a1)
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    addu $v0, $v0, $a2
    addu $a2, $v0, $zero
    lbu $t3, 0x0($v0)
    addiu $v0, $v0, 0x2
    addiu $t0, $v0, 0x2
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    lhu $a1, 0x0($v0)
    lui $v0, %hi(fort_unit_too_dear)
    lh $v0, %lo(fort_unit_too_dear)($v0)
    sll $v1, $v1, 2
    lui $at, %hi(fort_colour_changes)
    addiu $at, $at, %lo(fort_colour_changes)
    addu $at, $at, $v1
    sw $t2, 0x0($at)
    lui $at, %hi(fort_models)
    addiu $at, $at, %lo(fort_models)
    addu $at, $at, $a0
    sw $t3, 0x0($at)
    lui $at, %hi(D_8012C020)
    addiu $at, $at, %lo(D_8012C020)
    addu $at, $at, $v1
    sw $t0, 0x0($at)
    lui $at, %hi(D_8012C024)
    addiu $at, $at, %lo(D_8012C024)
    addu $at, $at, $v1
    sh $t3, 0x0($at)
    beq $v0, $zero, .L800ABF44
     addu $a1, $a1, $a2
    ori $v0, $t3, 0x8000
    lui $at, %hi(D_8012C024)
    addiu $at, $at, %lo(D_8012C024)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800ABF44:
    lui $v0, %hi(fort_colour_change_count)
    lw $v0, %lo(fort_colour_change_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_colour_change_count)
    sw $v0, %lo(fort_colour_change_count)($at)
    beq $t3, $zero, .L800AC19C
     addu $t1, $zero, $zero
    addiu $a2, $t0, 0xB
    addiu $a3, $t2, 0x4C
.L800ABF6C:
    lui $v0, %hi(fort_draw_buffer)
    lw $v0, %lo(fort_draw_buffer)($v0)
    nop
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(fort_unit_too_dear)
    lh $v0, %lo(fort_unit_too_dear)($v0)
    nop
    bne $v0, $zero, .L800AC004
     addu $a0, $t2, $v1
    lbu $v0, 0x0($t0)
    nop
    sb $v0, 0x4($a0)
    lbu $v0, -0xA($a2)
    nop
    sb $v0, 0x5($a0)
    lbu $v0, -0x9($a2)
    nop
    sb $v0, 0x6($a0)
    lbu $v0, -0x8($a2)
    nop
    sb $v0, 0xC($a0)
    lbu $v0, -0x7($a2)
    nop
    sb $v0, 0xD($a0)
    lbu $v0, -0x6($a2)
    nop
    sb $v0, 0xE($a0)
    lbu $v0, -0x5($a2)
    nop
    sb $v0, 0x14($a0)
    lbu $v0, -0x4($a2)
    nop
    sb $v0, 0x15($a0)
    lbu $v0, -0x3($a2)
    j .L800AC0DC
     sb $v0, 0x16($a0)
.L800AC004:
    lbu $v1, 0x0($t0)
    lbu $v0, -0xA($a2)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800AC020
     nop
    lbu $v1, -0xA($a2)
.L800AC020:
    lbu $v0, -0x9($a2)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800AC040
     srl $v0, $v1, 1
    lbu $v1, -0x9($a2)
    nop
    srl $v0, $v1, 1
.L800AC040:
    sb $v1, 0x6($a0)
    sb $v0, 0x5($a0)
    sb $v0, 0x4($a0)
    lbu $v1, -0x8($a2)
    lbu $v0, -0x7($a2)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800AC068
     nop
    lbu $v1, -0x7($a2)
.L800AC068:
    lbu $v0, -0x6($a2)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800AC088
     srl $v0, $v1, 1
    lbu $v1, -0x6($a2)
    nop
    srl $v0, $v1, 1
.L800AC088:
    sb $v1, 0xE($a0)
    sb $v0, 0xD($a0)
    sb $v0, 0xC($a0)
    lbu $v1, -0x5($a2)
    lbu $v0, -0x4($a2)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800AC0B0
     nop
    lbu $v1, -0x4($a2)
.L800AC0B0:
    lbu $v0, -0x3($a2)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800AC0D0
     srl $v0, $v1, 1
    lbu $v1, -0x3($a2)
    nop
    srl $v0, $v1, 1
.L800AC0D0:
    sb $v1, 0x16($a0)
    sb $v0, 0x15($a0)
    sb $v0, 0x14($a0)
.L800AC0DC:
    lbu $v1, -0x2($a2)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v1, $a1, $v0
    lhu $v0, 0x0($v1)
    nop
    sh $v0, -0x14($a3)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, -0x12($a3)
    lhu $v0, 0x4($v1)
    nop
    sh $v0, -0x10($a3)
    lbu $v1, -0x1($a2)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v1, $a1, $v0
    lhu $v0, 0x0($v1)
    nop
    sh $v0, -0xC($a3)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, -0xA($a3)
    lhu $v0, 0x4($v1)
    nop
    sh $v0, -0x8($a3)
    lbu $v1, 0x0($a2)
    addiu $t2, $t2, 0x50
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v1, $a1, $v0
    lhu $v0, 0x0($v1)
    addiu $t0, $t0, 0xC
    sh $v0, -0x4($a3)
    lhu $v0, 0x2($v1)
    addiu $t1, $t1, 0x1
    sh $v0, -0x2($a3)
    lhu $v0, 0x4($v1)
    addiu $a2, $a2, 0xC
    sh $v0, 0x0($a3)
    slt $v0, $t1, $t3
    bne $v0, $zero, .L800ABF6C
     addiu $a3, $a3, 0x50
.L800AC19C:
    addiu $sp, $sp, 0x10
    jr $ra
     nop
