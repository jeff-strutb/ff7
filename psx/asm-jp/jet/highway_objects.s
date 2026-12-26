# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A80A8 ResetCoasterInstance
# WHAT IT DOES: makes an object that stands at the root's own place, not turned.
# HOW: a matrix of ones, no place, the root as the parent and no list.
# Entry: object = the object, slot = its number. Exit: the object.
.section .text.ResetCoasterInstance, "ax", @progbits
.globl ResetCoasterInstance
ResetCoasterInstance:
    ori $v0, $zero, 0x1000
    sh $v0, 0x4($a0)
    sh $v0, 0xC($a0)
    sh $v0, 0x14($a0)
    lui $v0, %hi(coaster_root_node)
    addiu $v0, $v0, %lo(coaster_root_node)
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

# @routine jet 800A8204 FreeCoasterInstance
# WHAT IT DOES: Calls UnlinkCoasterInstance, which takes an object out of its list, then ReturnCoasterInstanceNumber, which gives a node
#      back.
# HOW: The same few steps as RemoveChaseObject of highway.
# Entry and exit: those of what it calls.
.section .text.FreeCoasterInstance, "ax", @progbits
.globl FreeCoasterInstance
FreeCoasterInstance:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal UnlinkCoasterInstance
     addu $s0, $a0, $zero
    lh $a0, 0x2A($s0)
    jal ReturnCoasterInstanceNumber
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine jet 800A82F0 UnlinkCoasterInstance
# WHAT IT DOES: takes an object out of its list.
# HOW: joins its two neighbours.
# Entry: object = the object. Exit: the list.
.section .text.UnlinkCoasterInstance, "ax", @progbits
.globl UnlinkCoasterInstance
UnlinkCoasterInstance:
    lw $v1, 0x30($a0)
    lw $v0, 0x34($a0)
    nop
    sw $v0, 0x34($v1)
    lw $v1, 0x34($a0)
    lw $v0, 0x30($a0)
    jr $ra
     sw $v0, 0x30($v1)
