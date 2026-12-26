# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800AAB24 FieldModelsDraw
# WHAT IT DOES: Draws every model of the field and lets their eyes blink.
# HOW: Four rounds over the models, each leaving out those that are off the screen. The first places the model and
#      works out its matrices for the picture of its animation; models with certain drawing effects get them without
#      the view, which is then put in alone. The second draws the polygons. The third runs the drawing effect a
#      script started. The fourth shuts the eyes for a moment and picks by chance when they shut again.
# Entry: the ordering table. Exit: nothing.
.section .text.FieldModelsDraw, "ax", @progbits
.globl FieldModelsDraw
FieldModelsDraw:
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    lui $v1, %hi(D_8009AC1C)
    lh $v1, %lo(D_8009AC1C)($v1)
    addiu $sp, $sp, -0x98
    sw $s2, 0x78($sp)
    addu $s2, $zero, $zero
    sw $s5, 0x84($sp)
    lui $at, %hi(model_buffer)
    sb $v0, %lo(model_buffer)($at)
    lui $v0, %hi(model_list)
    lw $v0, %lo(model_list)($v0)
    lui $s5, %hi(D_1F800003)
    sw $ra, 0x90($sp)
    sw $s7, 0x8C($sp)
    sw $s6, 0x88($sp)
    sw $s4, 0x80($sp)
    sw $s3, 0x7C($sp)
    sw $s1, 0x74($sp)
    sw $s0, 0x70($sp)
    lui $at, %hi(model_ot)
    sw $a0, %lo(model_ot)($at)
    blez $v1, .L800AAEBC
     addiu $s7, $v0, 0x4
    addu $s0, $zero, $zero
    addu $s1, $s7, $zero
.L800AAB8C:
    lbu $v1, 0x4($s1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800AAEA0
     nop
    lui $at, %hi(D_80074EB0)
    addiu $at, $at, %lo(D_80074EB0)
    addu $at, $at, $s0
    lw $a0, 0x0($at)
    lui $at, %hi(D_80074EE4)
    addiu $at, $at, %lo(D_80074EE4)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $a2, %hi(model_set)
    lw $a2, %lo(model_set)($a2)
    sra $a0, $a0, 12
    addu $a0, $a0, $v0
    sh $a0, 0x10($sp)
    sll $a0, $a0, 16
    lui $at, %hi(D_80074EB4)
    addiu $at, $at, %lo(D_80074EB4)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    lui $at, %hi(D_80074EEA)
    addiu $at, $at, %lo(D_80074EEA)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lui $at, %hi(D_80074EB8)
    addiu $at, $at, %lo(D_80074EB8)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    lui $at, %hi(D_80074EF0)
    addiu $at, $at, %lo(D_80074EF0)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    addiu $v0, $v0, -0xA
    sh $v0, 0x14($sp)
    lbu $v1, 0x4($s1)
    sra $a0, $a0, 16
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lw $v1, 0x4($a2)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $a0, 0x8($v0)
    addiu $a0, $sp, 0x10
    lbu $v1, 0x4($s1)
    lh $a1, 0x12($sp)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lw $v1, 0x4($a2)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $a1, 0xC($v0)
    lbu $v1, 0x4($s1)
    addiu $a1, $sp, 0x18
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lw $v1, 0x4($a2)
    lh $a2, 0x14($sp)
    addu $v0, $v0, $v1
    jal ProjectFieldPoint
     sw $a2, 0x10($v0)
    slti $v0, $v0, 0xF00
    beq $v0, $zero, .L800AAEA0
     nop
    lbu $v1, 0x4($s1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lui $v1, %hi(model_set)
    lw $v1, %lo(model_set)($v1)
    lui $at, %hi(D_80074EDC)
    addiu $at, $at, %lo(D_80074EDC)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    lw $v1, 0x4($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $a0, 0x7($v0)
    lbu $v1, 0x4($s1)
    lui $a3, %hi(model_set)
    lw $a3, %lo(model_set)($a3)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lw $v1, 0x4($a3)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lb $v1, 0x1($v0)
    ori $v0, $zero, 0x4
    beq $v1, $v0, .L800AAD30
     addu $a0, $v1, $zero
    addiu $v0, $a0, -0x8
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800AAD34
     addiu $a1, $sp, 0x20
    addiu $v0, $a0, -0xB
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800AAE4C
     ori $v0, $zero, 0x3
.L800AAD30:
    addiu $a1, $sp, 0x20
.L800AAD34:
    ori $v0, $zero, 0x1000
    sh $v0, 0x30($sp)
    sh $v0, 0x28($sp)
    sh $v0, 0x20($sp)
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    sw $zero, 0x34($sp)
    sh $zero, 0x2E($sp)
    sh $zero, 0x2C($sp)
    sh $zero, 0x2A($sp)
    sh $zero, 0x26($sp)
    sh $zero, 0x24($sp)
    sh $zero, 0x22($sp)
    lui $at, %hi(D_80074F06)
    addiu $at, $at, %lo(D_80074F06)
    addu $at, $at, $s0
    lhu $a3, 0x0($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    lui $at, %hi(D_80074F02)
    addiu $at, $at, %lo(D_80074F02)
    addu $at, $at, $s0
    lbu $a2, 0x0($at)
    lbu $v1, 0x4($s1)
    lui $v0, %hi(model_set)
    lw $v0, %lo(model_set)($v0)
    sll $a3, $a3, 16
    sra $a3, $a3, 20
    sll $a0, $v1, 3
    addu $a0, $a0, $v1
    lw $v0, 0x4($v0)
    sll $a0, $a0, 2
    jal ModelPose
     addu $a0, $a0, $v0
    lbu $v1, 0x4($s1)
    lui $a0, %hi(model_set)
    lw $a0, %lo(model_set)($a0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lw $v1, 0x4($a0)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lui $v1, %hi(model_view)
    lw $v1, %lo(model_view)($v1)
    lw $a0, 0x20($v0)
    lw $v0, 0x0($v1)
    nop
    sw $v0, 0x0($a0)
    lw $v0, 0x4($v1)
    nop
    sw $v0, 0x4($a0)
    lw $v0, 0x8($v1)
    nop
    sw $v0, 0x8($a0)
    lw $v0, 0xC($v1)
    nop
    sw $v0, 0xC($a0)
    lw $v0, 0x10($v1)
    nop
    sw $v0, 0x10($a0)
    lw $v0, 0x14($v1)
    nop
    sw $v0, 0x14($a0)
    lw $v0, 0x18($v1)
    nop
    sw $v0, 0x18($a0)
    lw $v0, 0x1C($v1)
    j .L800AAEA0
     sw $v0, 0x1C($a0)
.L800AAE4C:
    lui $a1, %hi(model_view)
    lw $a1, %lo(model_view)($a1)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    lbu $v0, 0x4($s1)
    lui $at, %hi(D_80074F02)
    addiu $at, $at, %lo(D_80074F02)
    addu $at, $at, $s0
    lbu $a2, 0x0($at)
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lw $v0, 0x4($a3)
    lui $at, %hi(D_80074F06)
    addiu $at, $at, %lo(D_80074F06)
    addu $at, $at, $s0
    lhu $a3, 0x0($at)
    addu $a0, $a0, $v0
    sll $a3, $a3, 16
    jal ModelPose
     sra $a3, $a3, 20
.L800AAEA0:
    addiu $s0, $s0, 0x84
    lui $v0, %hi(D_8009AC1C)
    lh $v0, %lo(D_8009AC1C)($v0)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800AAB8C
     addiu $s1, $s1, 0x8
.L800AAEBC:
    lui $v0, %hi(D_8009AC1C)
    lh $v0, %lo(D_8009AC1C)($v0)
    nop
    blez $v0, .L800AB038
     addu $s2, $zero, $zero
    addu $s1, $s7, $zero
    addu $s3, $zero, $zero
.L800AAED8:
    lbu $v1, 0x4($s1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800AB014
     addiu $a0, $sp, 0x10
    lui $at, %hi(D_80074EB0)
    addiu $at, $at, %lo(D_80074EB0)
    addu $at, $at, $s3
    lw $v0, 0x0($at)
    nop
    sra $v0, $v0, 12
    sh $v0, 0x10($sp)
    lui $at, %hi(D_80074EB4)
    addiu $at, $at, %lo(D_80074EB4)
    addu $at, $at, $s3
    lw $v0, 0x0($at)
    nop
    sra $v0, $v0, 12
    sh $v0, 0x12($sp)
    lui $at, %hi(D_80074EB8)
    addiu $at, $at, %lo(D_80074EB8)
    addu $at, $at, $s3
    lw $v0, 0x0($at)
    addiu $a1, $sp, 0x18
    sra $v0, $v0, 12
    addiu $v0, $v0, -0xA
    jal ProjectFieldPoint
     sh $v0, 0x14($sp)
    slti $v0, $v0, 0xF00
    beq $v0, $zero, .L800AB014
     nop
    lbu $v1, 0x4($s1)
    lui $a0, %hi(model_set)
    lw $a0, %lo(model_set)($a0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lw $v1, 0x4($a0)
    sll $v0, $v0, 2
    addu $a0, $v0, $v1
    lb $v1, 0x1($a0)
    ori $v0, $zero, 0x4
    beq $v1, $v0, .L800AAF9C
     addu $s0, $v1, $zero
    addiu $v0, $s0, -0x8
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800AAF9C
     addiu $v0, $s0, -0xB
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800AAFC8
     addiu $v0, $zero, -0x1
.L800AAF9C:
    lbu $v0, 0x4($s1)
    lui $v1, %hi(model_set)
    lw $v1, %lo(model_set)($v1)
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    lw $v0, 0x4($v1)
    sll $a0, $a0, 2
    jal ModelDraw
     addu $a0, $a0, $v0
    j .L800AB018
     addiu $s1, $s1, 0x8
.L800AAFC8:
    sb $v0, 0x1($a0)
    lbu $v0, 0x4($s1)
    lui $v1, %hi(model_set)
    lw $v1, %lo(model_set)($v1)
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    lw $v0, 0x4($v1)
    sll $a0, $a0, 2
    jal ModelDraw
     addu $a0, $a0, $v0
    lbu $v1, 0x4($s1)
    lui $a0, %hi(model_set)
    lw $a0, %lo(model_set)($a0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lw $v1, 0x4($a0)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $s0, 0x1($v0)
.L800AB014:
    addiu $s1, $s1, 0x8
.L800AB018:
    lui $v0, %hi(D_8009AC1C)
    lh $v0, %lo(D_8009AC1C)($v0)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800AAED8
     addiu $s3, $s3, 0x84
    lui $v0, %hi(D_8009AC1C)
    lh $v0, %lo(D_8009AC1C)($v0)
.L800AB038:
    nop
    blez $v0, .L800AB150
     addu $s2, $zero, $zero
    addu $s0, $zero, $zero
    addu $s1, $s7, $zero
.L800AB04C:
    lbu $v1, 0x4($s1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800AB134
     addiu $s2, $s2, 0x1
    lui $at, %hi(field_models)
    addiu $at, $at, %lo(field_models)
    addu $at, $at, $s0
    lh $s3, 0x0($at)
    ori $v0, $zero, 0x1
    bne $s3, $v0, .L800AB134
     addiu $a1, $sp, 0x18
    lui $at, %hi(D_80074EB0)
    addiu $at, $at, %lo(D_80074EB0)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    nop
    sra $v0, $v0, 12
    sh $v0, 0x10($sp)
    lui $at, %hi(D_80074EB4)
    addiu $at, $at, %lo(D_80074EB4)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    addiu $a0, $sp, 0x10
    sra $v0, $v0, 12
    sh $v0, 0x12($sp)
    lui $at, %hi(D_80074EB8)
    addiu $at, $at, %lo(D_80074EB8)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    nop
    sra $v0, $v0, 12
    addiu $v0, $v0, -0xA
    jal ProjectFieldPoint
     sh $v0, 0x14($sp)
    slti $v0, $v0, 0xF00
    beq $v0, $zero, .L800AB134
     nop
    lui $at, %hi(D_80074EA8)
    addiu $at, $at, %lo(D_80074EA8)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    lbu $a2, 0x4($s1)
    lui $a3, %hi(model_view)
    lw $a3, %lo(model_view)($a3)
    lui $v1, %hi(model_set)
    lw $v1, %lo(model_set)($v1)
    sll $v0, $a2, 3
    addu $v0, $v0, $a2
    lw $a0, 0x4($v1)
    sll $v0, $v0, 2
    jal ModelEffectRun
     addu $a0, $v0, $a0
    bne $v0, $s3, .L800AB134
     ori $v0, $zero, 0x2
    lui $at, %hi(field_models)
    addiu $at, $at, %lo(field_models)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
.L800AB134:
    addiu $s0, $s0, 0x84
    lui $v0, %hi(D_8009AC1C)
    lh $v0, %lo(D_8009AC1C)($v0)
    nop
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800AB04C
     addiu $s1, $s1, 0x8
.L800AB150:
    lui $v0, %hi(D_8009AC1C)
    lh $v0, %lo(D_8009AC1C)($v0)
    nop
    blez $v0, .L800AB27C
     addu $s2, $zero, $zero
    ori $s4, $zero, 0x1
    ori $s6, $zero, 0x2
    addu $s3, $zero, $zero
    addu $s0, $zero, $zero
    addu $s1, $s7, $zero
.L800AB178:
    lbu $v1, 0x4($s1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800AB25C
     nop
    lui $at, %hi(D_80074EAC)
    addiu $at, $at, %lo(D_80074EAC)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $s4, .L800AB25C
     nop
    lui $at, %hi(D_80074EAD)
    addiu $at, $at, %lo(D_80074EAD)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800AB208
     nop
    lui $v1, %hi(blink_place)
    lbu $v1, %lo(blink_place)($v1)
    sb $s6, %lo(D_1F800000)($s5)
    sb $s6, %lo(D_1F800001)($s5)
    sb $zero, %lo(D_1F800002)($s5)
    sb $s2, %lo(D_1F800003)($s5)
    addiu $v0, $v1, 0x1
    andi $v1, $v1, 0xFF
    lui $at, %hi(blink_place)
    sb $v0, %lo(blink_place)($at)
    lui $at, %hi(random_numbers)
    addiu $at, $at, %lo(random_numbers)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1F
    j .L800AB230
     addiu $v0, $v0, 0x40
.L800AB208:
    sb $s4, %lo(D_1F800000)($s5)
    sb $s4, %lo(D_1F800001)($s5)
    sb $zero, %lo(D_1F800002)($s5)
    sb $s2, %lo(D_1F800003)($s5)
    lui $at, %hi(D_80074EAD)
    addiu $at, $at, %lo(D_80074EAD)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
.L800AB230:
    lui $at, %hi(D_80074EAD)
    addiu $at, $at, %lo(D_80074EAD)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $v0, %hi(model_set)
    lw $v0, %lo(model_set)($v0)
    nop
    lw $a0, 0x4($v0)
    addu $a1, $s5, $zero
    jal ModelFaceSet
     addu $a0, $s3, $a0
.L800AB25C:
    addiu $s3, $s3, 0x24
    addiu $s0, $s0, 0x84
    lui $v0, %hi(D_8009AC1C)
    lh $v0, %lo(D_8009AC1C)($v0)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800AB178
     addiu $s1, $s1, 0x8
.L800AB27C:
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

# @routine field 800AB2AC FieldModelsNothing
# WHAT IT DOES: Nothing.
# HOW: Empty.
# Entry: nothing. Exit: nothing.
.section .text.FieldModelsNothing, "ax", @progbits
.globl FieldModelsNothing
FieldModelsNothing:
    jr $ra
     nop

# @routine field 800AB2B4 ModelViewSelect
# WHAT IT DOES: Chooses the view the models are drawn with.
# HOW: The matrix fieldCameraSection leads to; while moviePlaying is set, that of movie_kept_head_pointer, unless the state's byte 0x39 is 1.
# Entry: nothing. Exit: model_view, the view's matrix.
.section .text.ModelViewSelect, "ax", @progbits
.globl ModelViewSelect
ModelViewSelect:
    lui $v0, %hi(moviePlaying)
    lhu $v0, %lo(moviePlaying)($v0)
    nop
    beq $v0, $zero, .L800AB2DC
     ori $v0, $zero, 0x1
    lui $v1, %hi(field_movie_camera_off)
    lbu $v1, %lo(field_movie_camera_off)($v1)
    nop
    bne $v1, $v0, .L800AB2F4
     nop
.L800AB2DC:
    lui $v0, %hi(fieldCameraSection)
    lw $v0, %lo(fieldCameraSection)($v0)
    nop
    lw $v0, 0x0($v0)
    j .L800AB2FC
     nop
.L800AB2F4:
    lui $v0, %hi(movie_kept_head_pointer)
    lw $v0, %lo(movie_kept_head_pointer)($v0)
.L800AB2FC:
    nop
    lui $at, %hi(model_view)
    sw $v0, %lo(model_view)($at)
    jr $ra
     nop
