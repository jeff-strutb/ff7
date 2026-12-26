# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine eqipmenu 801D7F20 ModelMoveByPad
# WHAT IT DOES: Turns the model a little and moves it up or down while R1 or R2 is held. Nothing calls it.
# HOW: It changes the angles and the place.
# Entry: nothing. Exit: nothing.
.section .text.ModelMoveByPad, "ax", @progbits
.globl ModelMoveByPad
ModelMoveByPad:
    lui $v0, %hi(menu_pad2_held)
    lhu $v0, %lo(menu_pad2_held)($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801D7F50
     nop
    lui $v1, %hi(D_801D86F4)
    addiu $v1, $v1, %lo(D_801D86F4)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x80
    sw $v0, 0x0($v1)
.L801D7F50:
    lui $v0, %hi(menu_pad2_held)
    lhu $v0, %lo(menu_pad2_held)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L801D7F80
     nop
    lui $v1, %hi(D_801D86F4)
    addiu $v1, $v1, %lo(D_801D86F4)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x80
    sw $v0, 0x0($v1)
.L801D7F80:
    lui $v1, %hi(materia_model_angles)
    addiu $v1, $v1, %lo(materia_model_angles)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x20
    jr $ra
     sh $v0, 0x0($v1)

# @routine eqipmenu 801D7F9C ModelFromTmd
# WHAT IT DOES: Makes textured triangles from a model file. Nothing calls it.
# HOW: It takes no more triangles than there is room for, which is one. Each is made for both pictures.
# Entry: the file and where the model goes. Exit: nothing.
.section .text.ModelFromTmd, "ax", @progbits
.globl ModelFromTmd
ModelFromTmd:
    addiu $sp, $sp, -0xC0
    sw $s6, 0xB0($sp)
    addu $s6, $a1, $zero
    sw $s5, 0xAC($sp)
    addiu $s5, $s6, 0x4
    sw $s1, 0x9C($sp)
    addiu $s1, $s6, 0x34
    sw $s4, 0xA8($sp)
    addiu $s4, $s6, 0x54
    addu $a1, $zero, $zero
    sw $ra, 0xB8($sp)
    sw $s7, 0xB4($sp)
    sw $s3, 0xA4($sp)
    sw $s2, 0xA0($sp)
    jal OpenTMD
     sw $s0, 0x98($sp)
    addu $s7, $v0, $zero
    slti $v0, $s7, 0x2
    bne $v0, $zero, .L801D7FF0
     nop
    ori $s7, $zero, 0x1
.L801D7FF0:
    blez $s7, .L801D8174
     addu $s3, $zero, $zero
    addiu $s2, $s6, 0x4A
    addiu $s0, $s6, 0x30
.L801D8000:
    jal ReadTMD
     addiu $a0, $sp, 0x10
    beq $v0, $zero, .L801D8174
     nop
    jal SetPolyFT3
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lhu $v0, 0x50($sp)
    nop
    sh $v0, 0x0($s5)
    lhu $v0, 0x52($sp)
    nop
    sh $v0, -0x2A($s0)
    lhu $v0, 0x54($sp)
    nop
    sh $v0, -0x28($s0)
    lhu $v0, 0x58($sp)
    nop
    sh $v0, -0x24($s0)
    lhu $v0, 0x5A($sp)
    nop
    sh $v0, -0x22($s0)
    lhu $v0, 0x5C($sp)
    nop
    sh $v0, -0x20($s0)
    lhu $v0, 0x60($sp)
    nop
    sh $v0, -0x1C($s0)
    lhu $v0, 0x62($sp)
    nop
    sh $v0, -0x1A($s0)
    lhu $v0, 0x64($sp)
    nop
    sh $v0, -0x18($s0)
    lhu $v0, 0x30($sp)
    nop
    sh $v0, -0x14($s0)
    lhu $v0, 0x32($sp)
    nop
    sh $v0, -0x12($s0)
    lhu $v0, 0x34($sp)
    nop
    sh $v0, -0x10($s0)
    lhu $v0, 0x38($sp)
    nop
    sh $v0, -0xC($s0)
    lhu $v0, 0x3A($sp)
    nop
    sh $v0, -0xA($s0)
    lhu $v0, 0x3C($sp)
    addu $a0, $zero, $zero
    sh $v0, -0x8($s0)
    lhu $v0, 0x40($sp)
    ori $a1, $zero, 0x1FE
    sh $v0, -0x4($s0)
    lhu $v0, 0x42($sp)
    addiu $s3, $s3, 0x1
    sh $v0, -0x2($s0)
    lhu $v0, 0x44($sp)
    addiu $s5, $s5, 0x30
    jal GetClut
     sh $v0, 0x0($s0)
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x340
    addu $a3, $zero, $zero
    jal GetTPage
     sh $v0, -0x8($s2)
    sh $v0, 0x0($s2)
    lw $v0, 0x0($s1)
    lw $v1, 0x4($s1)
    lw $a0, 0x8($s1)
    lw $a1, 0xC($s1)
    sw $v0, 0x0($s4)
    sw $v1, 0x4($s4)
    sw $a0, 0x8($s4)
    sw $a1, 0xC($s4)
    lw $v0, 0x10($s1)
    lw $v1, 0x14($s1)
    lw $a0, 0x18($s1)
    lw $a1, 0x1C($s1)
    sw $v0, 0x10($s4)
    sw $v1, 0x14($s4)
    sw $a0, 0x18($s4)
    sw $a1, 0x1C($s4)
    addiu $s0, $s0, 0x30
    addiu $s2, $s2, 0x20
    addiu $s1, $s1, 0x20
    slt $v0, $s3, $s7
    bne $v0, $zero, .L801D8000
     addiu $s4, $s4, 0x20
.L801D8174:
    sw $s3, 0x0($s6)
    lw $ra, 0xB8($sp)
    lw $s7, 0xB4($sp)
    lw $s6, 0xB0($sp)
    lw $s5, 0xAC($sp)
    lw $s4, 0xA8($sp)
    lw $s3, 0xA4($sp)
    lw $s2, 0xA0($sp)
    lw $s1, 0x9C($sp)
    lw $s0, 0x98($sp)
    addiu $sp, $sp, 0xC0
    jr $ra
     nop

# @routine eqipmenu 801D81A8 ModelOpen
# WHAT IT DOES: Nothing. Opening the materia menu hands it a place on the screen.
# HOW: It returns.
# Entry: the place. Exit: nothing.
.section .text.ModelOpen, "ax", @progbits
.globl ModelOpen
ModelOpen:
    jr $ra
     nop

# @routine eqipmenu 801D81B0 ModelNothingFirst
# WHAT IT DOES: Nothing, and nothing calls it.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.ModelNothingFirst, "ax", @progbits
.globl ModelNothingFirst
ModelNothingFirst:
    jr $ra
     nop

# @routine eqipmenu 801D81B8 ModelNothingSecond
# WHAT IT DOES: Nothing, and nothing calls it.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.ModelNothingSecond, "ax", @progbits
.globl ModelNothingSecond
ModelNothingSecond:
    jr $ra
     nop

# @routine eqipmenu 801D81C0 ModelNothingThird
# WHAT IT DOES: Nothing, and nothing calls it.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.ModelNothingThird, "ax", @progbits
.globl ModelNothingThird
ModelNothingThird:
    jr $ra
     nop

# @routine eqipmenu 801D81C8 ModelNothingFourth
# WHAT IT DOES: Nothing, and nothing calls it.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.ModelNothingFourth, "ax", @progbits
.globl ModelNothingFourth
ModelNothingFourth:
    jr $ra
     nop
