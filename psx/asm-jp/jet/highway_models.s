# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A7AF8 SetUpCoasterModels
# WHAT IT DOES: makes ready to take the models from the model file.
# HOW: nothing is given out yet; keeps where the file's three parts begin.
# Entry: the file is in memory. Exit: the counts and pointers of the routines that make a model.
.section .text.SetUpCoasterModels, "ax", @progbits
.globl SetUpCoasterModels
SetUpCoasterModels:
    lui $v0, %hi(coaster_land_triangles)
    lw $v0, %lo(coaster_land_triangles)($v0)
    lui $v1, %hi(model_file_textured)
    lw $v1, %lo(model_file_textured)($v1)
    lui $a0, %hi(model_file_entries)
    lw $a0, %lo(model_file_entries)($a0)
    lui $at, %hi(coaster_triangle_count)
    sw $zero, %lo(coaster_triangle_count)($at)
    lui $at, %hi(coaster_quad_count)
    sw $zero, %lo(coaster_quad_count)($at)
    lui $at, %hi(coaster_model_count)
    sw $zero, %lo(coaster_model_count)($at)
    lui $at, %hi(coaster_model_triangles)
    sw $v0, %lo(coaster_model_triangles)($at)
    lui $at, %hi(coaster_model_quads)
    sw $v1, %lo(coaster_model_quads)($at)
    lui $at, %hi(coaster_model_table)
    sw $a0, %lo(coaster_model_table)($at)
    jr $ra
     nop
