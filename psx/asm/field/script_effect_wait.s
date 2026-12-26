# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800D4780 WaitForModelEffectOpcode
# WHAT IT DOES: Opcode 29, kawiw: waits until the drawing effect of the entity's model is over.
# HOW: The effect runs while its state is 1. An entity without a model goes on at once.
# Entry: nothing. Exit: 1 while it waits, else 0.
.section .text.WaitForModelEffectOpcode, "ax", @progbits
.globl WaitForModelEffectOpcode
WaitForModelEffectOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800D47A8
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0FF0)
    addiu $a0, $a0, %lo(D_800A0FF0)
    jal ScriptTraceOpcode
     addu $a1, $zero, $zero
.L800D47A8:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800D4808
     sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $a1, $v0, $v1
    lh $v1, 0x0($a1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800D4828
     sll $a0, $a0, 1
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    addu $a0, $a0, $v0
    j .L800D4818
     sh $zero, 0x0($a1)
.L800D4808:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
.L800D4818:
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x1
    sh $v1, 0x0($a0)
.L800D4828:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
