# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800A3F98 OpenChaseModels
# WHAT IT DOES: makes ready to take the models from the model file.
# HOW: nothing is given out yet; keeps where the file's three parts begin.
# Entry: the file is in memory. Exit: the counts and pointers of this file's routines.
.section .text.OpenChaseModels, "ax", @progbits
.globl OpenChaseModels
OpenChaseModels:
    lui $v0, %hi(model_file_plain)
    lw $v0, %lo(model_file_plain)($v0)
    lui $v1, %hi(model_file_textured)
    lw $v1, %lo(model_file_textured)($v1)
    lui $a0, %hi(model_file_entries)
    lw $a0, %lo(model_file_entries)($a0)
    lui $at, %hi(plain_meshes_used)
    sw $zero, %lo(plain_meshes_used)($at)
    lui $at, %hi(textured_meshes_used)
    sw $zero, %lo(textured_meshes_used)($at)
    lui $at, %hi(chase_models_used)
    sw $zero, %lo(chase_models_used)($at)
    lui $at, %hi(open_plain_meshes)
    sw $v0, %lo(open_plain_meshes)($at)
    lui $at, %hi(open_textured_meshes)
    sw $v1, %lo(open_textured_meshes)($at)
    lui $at, %hi(open_model_entries)
    sw $a0, %lo(open_model_entries)($at)
    jr $ra
     nop

# @routine highway 800A3FE8 MakeChaseModel
# WHAT IT DOES: sets up a model from its entry in the model file.
# HOW: takes the next free model and as many polygons of both kinds as the entry says; the polygons lie in the file
#      in the order of the models.
# Entry: number = the model's number. Exit: the model.
.section .text.MakeChaseModel, "ax", @progbits
.globl MakeChaseModel
MakeChaseModel:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    jal TakeChaseModel
     sw $s1, 0x14($sp)
    sll $s1, $s0, 1
    addu $s1, $s1, $s0
    lui $v1, %hi(open_model_entries)
    lw $v1, %lo(open_model_entries)($v1)
    sll $s1, $s1, 3
    addu $v1, $s1, $v1
    lh $a0, 0x0($v1)
    lh $s2, 0x2($v1)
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
    addu $v0, $a0, $s2
    sh $zero, 0x2($s0)
    sh $a0, 0x4($s0)
    sh $s2, 0x6($s0)
    sh $zero, 0x8($s0)
    sh $v0, 0x0($s0)
    jal TakeChasePlainMeshes
     sh $v1, 0x18($s0)
    addu $a0, $s2, $zero
    jal TakeChaseTexturedMeshes
     sw $v0, 0xC($s0)
    lui $v1, %hi(open_model_entries)
    lw $v1, %lo(open_model_entries)($v1)
    sw $v0, 0x10($s0)
    addu $s1, $s1, $v1
    lhu $v1, 0x14($s1)
    addu $v0, $s0, $zero
    sh $v1, 0x1C($v0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine highway 800A40B0 TakeChaseModel
# WHAT IT DOES: takes the next free model.
# HOW: counts them.
# Entry: nothing. Exit: the model.
.section .text.TakeChaseModel, "ax", @progbits
.globl TakeChaseModel
TakeChaseModel:
    lui $v0, %hi(chase_models_used)
    lw $v0, %lo(chase_models_used)($v0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 5
    lui $at, %hi(chase_models_used)
    sw $v1, %lo(chase_models_used)($at)
    lui $v1, %hi(chase_model_room)
    addiu $v1, $v1, %lo(chase_model_room)
    jr $ra
     addu $v0, $v0, $v1

# @routine highway 800A40DC TakeChasePlainMeshes
# WHAT IT DOES: takes the next polygons without texture from the model file.
# HOW: 36 bytes for each one.
# Entry: count = how many. Exit: the first one.
.section .text.TakeChasePlainMeshes, "ax", @progbits
.globl TakeChasePlainMeshes
TakeChasePlainMeshes:
    lui $v1, %hi(plain_meshes_used)
    lw $v1, %lo(plain_meshes_used)($v1)
    nop
    addu $a0, $a0, $v1
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lui $v1, %hi(open_plain_meshes)
    lw $v1, %lo(open_plain_meshes)($v1)
    sll $v0, $v0, 2
    lui $at, %hi(plain_meshes_used)
    sw $a0, %lo(plain_meshes_used)($at)
    jr $ra
     addu $v0, $v0, $v1

# @routine highway 800A4110 TakeChaseTexturedMeshes
# WHAT IT DOES: takes the next polygons with texture from the model file.
# HOW: 40 bytes for each one.
# Entry: count = how many. Exit: the first one.
.section .text.TakeChaseTexturedMeshes, "ax", @progbits
.globl TakeChaseTexturedMeshes
TakeChaseTexturedMeshes:
    lui $v1, %hi(textured_meshes_used)
    lw $v1, %lo(textured_meshes_used)($v1)
    nop
    addu $a0, $a0, $v1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lui $v1, %hi(open_textured_meshes)
    lw $v1, %lo(open_textured_meshes)($v1)
    sll $v0, $v0, 3
    lui $at, %hi(textured_meshes_used)
    sw $a0, %lo(textured_meshes_used)($at)
    jr $ra
     addu $v0, $v0, $v1
