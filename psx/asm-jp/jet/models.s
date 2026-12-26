# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A7B48 CreateCoasterModel
# WHAT IT DOES: Makes a model from its line in the loaded table.
# HOW: The triangles of all models lie behind one another, and so do the polygons with four corners. A model takes as
#      many of both as its line says.
# Entry: the number of the model; they are asked for in order. Exit: the model.
.section .text.CreateCoasterModel, "ax", @progbits
.globl CreateCoasterModel
CreateCoasterModel:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    jal TakeCoasterModelHeader
     sw $s1, 0x14($sp)
    sll $v1, $s0, 2
    addu $v1, $v1, $s0
    lui $a0, %hi(coaster_model_table)
    lw $a0, %lo(coaster_model_table)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    lh $a0, 0x0($v1)
    lh $s1, 0x2($v1)
    lhu $a1, 0x4($v1)
    addu $s0, $v0, $zero
    sh $a1, 0x16($s0)
    lhu $v0, 0xC($v1)
    nop
    sh $v0, 0x14($s0)
    lhu $v0, 0x8($v1)
    nop
    sh $v0, 0x1A($s0)
    lhu $v1, 0x10($v1)
    addu $v0, $a0, $s1
    sh $zero, 0x2($s0)
    sh $a0, 0x4($s0)
    sh $s1, 0x6($s0)
    sh $zero, 0x8($s0)
    sh $v0, 0x0($s0)
    jal TakeCoasterTriangles
     sh $v1, 0x18($s0)
    addu $a0, $s1, $zero
    jal TakeCoasterQuads
     sw $v0, 0xC($s0)
    sw $v0, 0x10($s0)
    addu $v0, $s0, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine jet 800A7BF4 TakeCoasterModelHeader
# WHAT IT DOES: Gives the next unused model of the table.
# HOW: Counts coaster_model_count up.
# Entry: nothing. Exit: the model.
.section .text.TakeCoasterModelHeader, "ax", @progbits
.globl TakeCoasterModelHeader
TakeCoasterModelHeader:
    lui $a0, %hi(coaster_model_count)
    addiu $a0, $a0, %lo(coaster_model_count)
    lw $v0, 0x0($a0)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, 0x0($a0)
    lui $v1, %hi(coaster_models)
    addiu $v1, $v1, %lo(coaster_models)
    sll $v0, $v0, 5
    jr $ra
     addu $v0, $v0, $v1

# @routine jet 800A7C20 TakeCoasterTriangles
# WHAT IT DOES: Gives a model its triangles of the loaded file.
# HOW: Counts coaster_triangle_count up by as many.
# Entry: how many. Exit: the first of them.
.section .text.TakeCoasterTriangles, "ax", @progbits
.globl TakeCoasterTriangles
TakeCoasterTriangles:
    lui $v0, %hi(coaster_triangle_count)
    addiu $v0, $v0, %lo(coaster_triangle_count)
    lw $v1, 0x0($v0)
    nop
    addu $a0, $v1, $a0
    sw $a0, 0x0($v0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lui $v1, %hi(coaster_model_triangles)
    lw $v1, %lo(coaster_model_triangles)($v1)
    sll $v0, $v0, 2
    jr $ra
     addu $v0, $v1, $v0

# @routine jet 800A7C54 TakeCoasterQuads
# WHAT IT DOES: Gives a model its polygons with four corners of the loaded file.
# HOW: Counts coaster_quad_count up by as many.
# Entry: how many. Exit: the first of them.
.section .text.TakeCoasterQuads, "ax", @progbits
.globl TakeCoasterQuads
TakeCoasterQuads:
    lui $v0, %hi(coaster_quad_count)
    addiu $v0, $v0, %lo(coaster_quad_count)
    lw $v1, 0x0($v0)
    nop
    addu $a0, $v1, $a0
    sw $a0, 0x0($v0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lui $v1, %hi(coaster_model_quads)
    lw $v1, %lo(coaster_model_quads)($v1)
    sll $v0, $v0, 3
    jr $ra
     addu $v0, $v1, $v0
