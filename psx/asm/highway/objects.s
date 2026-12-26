# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800A3AF8 ClearChaseObjects
# WHAT IT DOES: empties the pool of objects.
# HOW: makes the root, chains every free object to the one after it and joins the head and the end of each list.
# Entry: nothing. Exit: chase_root_object, first_free_object, next_free_objects and the ten lists.
.section .text.ClearChaseObjects, "ax", @progbits
.globl ClearChaseObjects
ClearChaseObjects:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(chase_root_object)
    addiu $a0, $a0, %lo(chase_root_object)
    sw $ra, 0x10($sp)
    jal ResetChaseObject
     addu $a1, $zero, $zero
    addu $v1, $zero, $zero
    lui $a0, %hi(next_free_objects)
    addiu $a0, $a0, %lo(next_free_objects)
    lui $at, %hi(chase_root_level)
    sh $zero, %lo(chase_root_level)($at)
    lui $at, %hi(first_free_object)
    sh $zero, %lo(first_free_object)($at)
    sll $v0, $v1, 1
.L800A3B30:
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0x1
    sh $v1, 0x0($v0)
    slti $v0, $v1, 0x190
    bne $v0, $zero, .L800A3B30
     sll $v0, $v1, 1
    addu $v1, $zero, $zero
    lui $a2, %hi(object_list_heads)
    addiu $a2, $a2, %lo(object_list_heads)
    lui $a1, %hi(object_list_ends)
    addiu $a1, $a1, %lo(object_list_ends)
    addu $a0, $zero, $zero
.L800A3B60:
    lui $at, %hi(D_80116474)
    addiu $at, $at, %lo(D_80116474)
    addu $at, $at, $a0
    sw $a2, 0x0($at)
    addiu $a2, $a2, 0x38
    lui $at, %hi(D_800BE33C)
    addiu $at, $at, %lo(D_800BE33C)
    addu $at, $at, $a0
    sw $a1, 0x0($at)
    addiu $a1, $a1, 0x38
    lui $at, %hi(D_800BE338)
    addiu $at, $at, %lo(D_800BE338)
    addu $at, $at, $a0
    sw $zero, 0x0($at)
    lui $at, %hi(D_80116478)
    addiu $at, $at, %lo(D_80116478)
    addu $at, $at, $a0
    sw $zero, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L800A3B60
     addiu $a0, $a0, 0x38
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800A3BC8 ResetChaseObject
# WHAT IT DOES: makes an object that stands at the root's own place, not turned.
# HOW: a matrix of ones, no place, the root as the parent and no list.
# Entry: object = the object, slot = its number. Exit: the object.
.section .text.ResetChaseObject, "ax", @progbits
.globl ResetChaseObject
ResetChaseObject:
    ori $v0, $zero, 0x1000
    sh $v0, 0x4($a0)
    sh $v0, 0xC($a0)
    sh $v0, 0x14($a0)
    lui $v0, %hi(chase_root_object)
    addiu $v0, $v0, %lo(chase_root_object)
    sw $zero, 0x18($a0)
    sw $zero, 0x1C($a0)
    sw $zero, 0x20($a0)
    sh $zero, 0x6($a0)
    sh $zero, 0x8($a0)
    sh $zero, 0xA($a0)
    sh $zero, 0xE($a0)
    sh $zero, 0x10($a0)
    sh $zero, 0x12($a0)
    sw $v0, 0x24($a0)
    sh $a1, 0x2A($a0)
    sw $zero, 0x30($a0)
    jr $ra
     sw $zero, 0x34($a0)

# @routine highway 800A3C18 MakeChaseObject
# WHAT IT DOES: makes a new object from a model, a parent, a place and three angles.
# HOW: takes a free object, puts it into the list of its level and sets its model and matrix.
# Entry: kind = the model's number, three parameters that are not used, parent, x, y, z = the place seen from the
#        parent, turnX, turnY, turnZ = its angles. Exit: the object.
.section .text.MakeChaseObject, "ax", @progbits
.globl MakeChaseObject
MakeChaseObject:
    addiu $sp, $sp, -0x48
    sw $s3, 0x2C($sp)
    lw $s3, 0x58($sp)
    sw $s7, 0x3C($sp)
    lw $s7, 0x5C($sp)
    sw $fp, 0x40($sp)
    lw $fp, 0x60($sp)
    lw $v1, 0x64($sp)
    sw $s4, 0x30($sp)
    lhu $s4, 0x68($sp)
    sw $s5, 0x34($sp)
    lhu $s5, 0x6C($sp)
    sw $s6, 0x38($sp)
    lhu $s6, 0x70($sp)
    sw $s1, 0x24($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x44($sp)
    sw $s2, 0x28($sp)
    sw $s0, 0x20($sp)
    jal TakeChaseObjectSlot
     sw $v1, 0x18($sp)
    addu $s2, $v0, $zero
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    sll $s0, $v0, 3
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    lui $v0, %hi(chase_objects)
    addiu $v0, $v0, %lo(chase_objects)
    addu $s0, $s0, $v0
    addu $a0, $s0, $zero
    jal LinkChaseObject
     addu $a1, $s3, $zero
    addiu $a0, $sp, 0x10
    sll $v0, $s1, 16
    sra $v0, $v0, 14
    addiu $a1, $s0, 0x4
    lui $at, %hi(chase_models)
    addiu $at, $at, %lo(chase_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    sh $s2, 0x2A($s0)
    sh $s1, 0x28($s0)
    sw $v0, 0x0($s0)
    sh $s4, 0x10($sp)
    sh $s5, 0x12($sp)
    jal RotMatrix
     sh $s6, 0x14($sp)
    addu $v0, $s0, $zero
    sw $s7, 0x18($v0)
    sw $fp, 0x1C($v0)
    lw $v1, 0x18($sp)
    nop
    sw $v1, 0x20($v0)
    lw $ra, 0x44($sp)
    lw $fp, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine highway 800A3D24 MoveChaseObject
# WHAT IT DOES: gives an object a new place and new angles.
# HOW: makes its matrix again; the turn about the height comes first.
# Entry: object, turn = its angles, pos = its place. Exit: the object's matrix.
.section .text.MoveChaseObject, "ax", @progbits
.globl MoveChaseObject
MoveChaseObject:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    addu $a0, $a1, $zero
    sw $ra, 0x18($sp)
    jal RotMatrixYXZ
     addiu $a1, $s0, 0x4
    lw $v0, 0x0($s1)
    nop
    sw $v0, 0x18($s0)
    lw $v0, 0x4($s1)
    nop
    sw $v0, 0x1C($s0)
    lw $v0, 0x8($s1)
    nop
    sw $v0, 0x20($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine highway 800A3D84 MakeChaseObjectFromVectors
# WHAT IT DOES: makes a new object from a model, a parent and vectors with its place and angles.
# HOW: as MakeChaseObject, but the turn about the height comes first.
# Entry: kind = the model's number, parent, pos = the place, turn = the angles. Exit: the object.
.section .text.MakeChaseObjectFromVectors, "ax", @progbits
.globl MakeChaseObjectFromVectors
MakeChaseObjectFromVectors:
    addiu $sp, $sp, -0x38
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s4, 0x28($sp)
    addu $s4, $a1, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a2, $zero
    sw $s5, 0x2C($sp)
    addu $s5, $a3, $zero
    sw $ra, 0x30($sp)
    sw $s3, 0x24($sp)
    jal TakeChaseObjectSlot
     sw $s0, 0x18($sp)
    addu $s3, $v0, $zero
    sll $v0, $s3, 16
    sra $v0, $v0, 16
    sll $s0, $v0, 3
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    lui $v0, %hi(chase_objects)
    addiu $v0, $v0, %lo(chase_objects)
    addu $s0, $s0, $v0
    addu $a0, $s0, $zero
    jal LinkChaseObject
     addu $a1, $s4, $zero
    addu $a0, $s5, $zero
    addiu $a1, $s0, 0x4
    sll $v0, $s1, 16
    sra $v0, $v0, 14
    lui $at, %hi(chase_models)
    addiu $at, $at, %lo(chase_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    sh $s1, 0x28($s0)
    sh $s3, 0x2A($s0)
    jal RotMatrixYXZ
     sw $v0, 0x0($s0)
    lw $v0, 0x0($s2)
    nop
    sw $v0, 0x18($s0)
    lw $v0, 0x4($s2)
    nop
    sw $v0, 0x1C($s0)
    lw $v1, 0x8($s2)
    addu $v0, $s0, $zero
    sw $v1, 0x20($v0)
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine highway 800A3E64 RemoveChaseObject
# WHAT IT DOES: takes an object away.
# HOW: out of its list and back into the pool.
# Entry: object = the object. Exit: it is free.
.section .text.RemoveChaseObject, "ax", @progbits
.globl RemoveChaseObject
RemoveChaseObject:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal UnlinkChaseObject
     addu $s0, $a0, $zero
    lh $a0, 0x2A($s0)
    jal FreeChaseObjectSlot
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800A3E98 TakeChaseObjectSlot
# WHAT IT DOES: takes a free object from the pool.
# HOW: the first of the chain of free ones; there is no test for the pool's end.
# Entry: nothing. Exit: the object's number.
.section .text.TakeChaseObjectSlot, "ax", @progbits
.globl TakeChaseObjectSlot
TakeChaseObjectSlot:
    lui $v0, %hi(first_free_object)
    lh $v0, %lo(first_free_object)($v0)
    nop
    sll $v1, $v0, 1
    lui $at, %hi(next_free_objects)
    addiu $at, $at, %lo(next_free_objects)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(first_free_object)
    sh $v1, %lo(first_free_object)($at)
    jr $ra
     nop

# @routine highway 800A3ECC FreeChaseObjectSlot
# WHAT IT DOES: gives an object back to the pool.
# HOW: puts it in front of the chain of free ones.
# Entry: slot = the object's number. Exit: first_free_object, next_free_objects.
.section .text.FreeChaseObjectSlot, "ax", @progbits
.globl FreeChaseObjectSlot
FreeChaseObjectSlot:
    lui $v0, %hi(first_free_object)
    lhu $v0, %lo(first_free_object)($v0)
    lui $at, %hi(first_free_object)
    sh $a0, %lo(first_free_object)($at)
    sll $a0, $a0, 16
    sra $a0, $a0, 15
    lui $at, %hi(next_free_objects)
    addiu $at, $at, %lo(next_free_objects)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    jr $ra
     nop

# @routine highway 800A3EFC LinkChaseObject
# WHAT IT DOES: gives an object its parent.
# HOW: its level is one more than the parent's; it goes to the end of the list of that level.
# Entry: object, parent. Exit: the object is in the list.
.section .text.LinkChaseObject, "ax", @progbits
.globl LinkChaseObject
LinkChaseObject:
    sw $a1, 0x24($a0)
    lhu $v0, 0x2C($a1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2C($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $at, %hi(D_80116474)
    addiu $at, $at, %lo(D_80116474)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    sw $v0, 0x30($a0)
    lw $v0, 0x34($v0)
    nop
    sw $v0, 0x34($a0)
    lui $at, %hi(D_80116474)
    addiu $at, $at, %lo(D_80116474)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    sw $a0, 0x34($v0)
    lui $at, %hi(D_80116474)
    addiu $at, $at, %lo(D_80116474)
    addu $at, $at, $v1
    sw $a0, 0x0($at)
    jr $ra
     nop

# @routine highway 800A3F78 UnlinkChaseObject
# WHAT IT DOES: takes an object out of its list.
# HOW: joins its two neighbours.
# Entry: object = the object. Exit: the list.
.section .text.UnlinkChaseObject, "ax", @progbits
.globl UnlinkChaseObject
UnlinkChaseObject:
    lw $v1, 0x30($a0)
    lw $v0, 0x34($a0)
    nop
    sw $v0, 0x34($v1)
    lw $v1, 0x34($a0)
    lw $v0, 0x30($a0)
    jr $ra
     sw $v0, 0x30($v1)
