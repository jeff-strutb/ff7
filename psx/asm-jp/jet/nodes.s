# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A8010 SetUpCoasterInstances
# WHAT IT DOES: Empties the tree of nodes.
# HOW: The root is set up. The free nodes are a chain of numbers. For each level of the tree there is a list between
#      two nodes of its own, one at each end.
# Entry: nothing. Exit: nothing.
.section .text.SetUpCoasterInstances, "ax", @progbits
.globl SetUpCoasterInstances
SetUpCoasterInstances:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(coaster_root_node)
    addiu $a0, $a0, %lo(coaster_root_node)
    sw $ra, 0x10($sp)
    jal ResetCoasterInstance
     addu $a1, $zero, $zero
    addu $v1, $zero, $zero
    lui $a0, %hi(coaster_free_nodes)
    addiu $a0, $a0, %lo(coaster_free_nodes)
    lui $at, %hi(D_800D1710)
    sh $zero, %lo(D_800D1710)($at)
    lui $at, %hi(coaster_first_free_node)
    sh $zero, %lo(coaster_first_free_node)($at)
    sll $v0, $v1, 1
.L800A8048:
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0x1
    sh $v1, 0x0($v0)
    slti $v0, $v1, 0xC8
    bne $v0, $zero, .L800A8048
     sll $v0, $v1, 1
    addu $v1, $zero, $zero
    lui $a1, %hi(coaster_list_heads)
    addiu $a1, $a1, %lo(coaster_list_heads)
    lui $a0, %hi(coaster_list_tails)
    addiu $a0, $a0, %lo(coaster_list_tails)
.L800A8074:
    sw $zero, 0x30($a0)
    sw $a1, 0x34($a0)
    sw $a0, 0x30($a1)
    sw $zero, 0x34($a1)
    addiu $a1, $a1, 0x38
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L800A8074
     addiu $a0, $a0, 0x38
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine jet 800A80F8 CreateCoasterInstance
# WHAT IT DOES: Makes a node for a model.
# HOW: Takes a free one, hangs it below its parent and works its matrix out from the turn and the place.
# Entry: the number of the model, three values not used, the parent, the place and the turn. Exit: the node.
.section .text.CreateCoasterInstance, "ax", @progbits
.globl CreateCoasterInstance
CreateCoasterInstance:
    addiu $sp, $sp, -0x48
    sw $s3, 0x2C($sp)
    lw $s3, 0x58($sp)
    sw $s7, 0x3C($sp)
    lw $s7, 0x5C($sp)
    sw $fp, 0x40($sp)
    lw $fp, 0x60($sp)
    lw $a2, 0x64($sp)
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
    jal TakeCoasterInstanceNumber
     sw $a2, 0x18($sp)
    addu $s2, $v0, $zero
    lui $v1, %hi(coaster_nodes)
    addiu $v1, $v1, %lo(coaster_nodes)
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    sll $s0, $v0, 3
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    addu $s0, $s0, $v1
    addu $a0, $s0, $zero
    jal LinkCoasterInstance
     addu $a1, $s3, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $s0, 0x4
    sll $v0, $s1, 16
    sra $v0, $v0, 14
    lui $at, %hi(coaster_model_by_number)
    addiu $at, $at, %lo(coaster_model_by_number)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    sh $s1, 0x28($s0)
    sh $s2, 0x2A($s0)
    sw $v0, 0x0($s0)
    sh $s4, 0x10($sp)
    sh $s5, 0x12($sp)
    jal RotMatrix
     sh $s6, 0x14($sp)
    addu $v0, $s0, $zero
    sw $s7, 0x18($v0)
    sw $fp, 0x1C($v0)
    lw $a2, 0x18($sp)
    nop
    sw $a2, 0x20($v0)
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

# @routine jet 800A8238 TakeCoasterInstanceNumber
# WHAT IT DOES: Takes the next free node.
# HOW: It is the first of the chain, and the one behind it becomes the first.
# Entry: nothing. Exit: its number.
.section .text.TakeCoasterInstanceNumber, "ax", @progbits
.globl TakeCoasterInstanceNumber
TakeCoasterInstanceNumber:
    lui $a0, %hi(coaster_first_free_node)
    addiu $a0, $a0, %lo(coaster_first_free_node)
    lh $v0, 0x0($a0)
    nop
    sll $v1, $v0, 1
    lui $at, %hi(coaster_free_nodes)
    addiu $at, $at, %lo(coaster_free_nodes)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    jr $ra
     sh $v1, 0x0($a0)

# @routine jet 800A8264 ReturnCoasterInstanceNumber
# WHAT IT DOES: Gives a node back.
# HOW: It becomes the first of the chain of free ones.
# Entry: its number. Exit: nothing.
.section .text.ReturnCoasterInstanceNumber, "ax", @progbits
.globl ReturnCoasterInstanceNumber
ReturnCoasterInstanceNumber:
    sll $v0, $a0, 16
    lui $a1, %hi(coaster_first_free_node)
    addiu $a1, $a1, %lo(coaster_first_free_node)
    lhu $v1, 0x0($a1)
    sra $v0, $v0, 15
    lui $at, %hi(coaster_free_nodes)
    addiu $at, $at, %lo(coaster_free_nodes)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jr $ra
     sh $a0, 0x0($a1)

# @routine jet 800A8290 LinkCoasterInstance
# WHAT IT DOES: Hangs a node below another one.
# HOW: Its level is one deeper than the parent's. It goes to the beginning of that level's list.
# Entry: the node and its parent. Exit: nothing.
.section .text.LinkCoasterInstance, "ax", @progbits
.globl LinkCoasterInstance
LinkCoasterInstance:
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
    lui $v0, %hi(coaster_list_heads)
    addiu $v0, $v0, %lo(coaster_list_heads)
    addu $v1, $v1, $v0
    lw $v0, 0x30($v1)
    nop
    sw $v0, 0x30($a0)
    lw $v0, 0x34($v0)
    nop
    sw $v0, 0x34($a0)
    lw $v0, 0x30($v1)
    nop
    sw $a0, 0x34($v0)
    jr $ra
     sw $a0, 0x30($v1)
