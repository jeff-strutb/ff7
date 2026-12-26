# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800A5E0C FillInTextValues
# WHAT IT DOES: Copies a text and puts its arguments in.
# HOW: Codes 0xEA to 0xF1 are followed by two bytes. When both are 0xFF the next argument takes their
#      place, the high byte first. Code 0xF9 has one byte behind it that is no code. 0xFF ends the text.
# Entry: where to, the text, the arguments. Exit: the length with its end.
.section .text.FillInTextValues, "ax", @progbits
.globl FillInTextValues
FillInTextValues:
    addu $t0, $zero, $zero
    ori $t1, $zero, 0xFF
    ori $t2, $zero, 0xF9
.L800A5E18:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $t0, $t0, 0x1
    sb $v0, 0x0($a0)
    andi $v1, $v0, 0xFF
    beq $v1, $t1, .L800A5EA8
     addiu $a0, $a0, 0x1
    bne $v1, $t2, .L800A5E54
     addiu $v0, $v0, 0x16
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $t0, $t0, 0x1
    sb $v0, 0x0($a0)
    j .L800A5E18
     addiu $a0, $a0, 0x1
.L800A5E54:
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x8
    beq $v0, $zero, .L800A5E18
     nop
    lbu $a3, 0x0($a1)
    addiu $a1, $a1, 0x1
    lbu $v0, 0x0($a1)
    andi $v1, $a3, 0xFF
    bne $v1, $t1, .L800A5E90
     addiu $a1, $a1, 0x1
    bne $v0, $v1, .L800A5E90
     nop
    lhu $v0, 0x0($a2)
    addiu $a2, $a2, 0x2
    srl $a3, $v0, 8
.L800A5E90:
    sb $a3, 0x0($a0)
    addiu $a0, $a0, 0x1
    sb $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    j .L800A5E18
     addiu $t0, $t0, 0x2
.L800A5EA8:
    jr $ra
     addu $v0, $t0, $zero

# @routine battle 800A5EB0 MakeBattleMessage
# WHAT IT DOES: Puts a text together and keeps it in the ring of battle texts.
# HOW: The ring has 2048 bytes and 64 texts; one that does not fit at the end goes to the start.
# Entry: the text, its arguments. Exit: the number of the kept text.
.section .text.MakeBattleMessage, "ax", @progbits
.globl MakeBattleMessage
MakeBattleMessage:
    addiu $sp, $sp, -0x120
    addu $v0, $a0, $zero
    addu $a2, $a1, $zero
    addiu $a0, $sp, 0x10
    sw $ra, 0x118($sp)
    jal FillInTextValues
     addu $a1, $v0, $zero
    lui $v1, %hi(battleMessageEnd)
    lw $v1, %lo(battleMessageEnd)($v1)
    addu $a2, $v0, $zero
    addu $v1, $v1, $a2
    slti $v1, $v1, 0x801
    bne $v1, $zero, .L800A5EF0
     nop
    lui $at, %hi(battleMessageEnd)
    sw $zero, %lo(battleMessageEnd)($at)
.L800A5EF0:
    lui $v0, %hi(nextBattleMessage)
    lw $v0, %lo(nextBattleMessage)($v0)
    lui $a0, %hi(battleMessageEnd)
    lw $a0, %lo(battleMessageEnd)($a0)
    addiu $v1, $v0, 0x1
    addu $a3, $v0, $zero
    sll $v0, $a3, 1
    lui $at, %hi(nextBattleMessage)
    sw $v1, %lo(nextBattleMessage)($at)
    andi $v1, $v1, 0x3F
    lui $at, %hi(battleMessagePlaces)
    addu $at, $at, $v0
    sh $a0, %lo(battleMessagePlaces)($at)
    lui $at, %hi(nextBattleMessage)
    sw $v1, %lo(nextBattleMessage)($at)
    blez $a2, .L800A5F68
     addu $a1, $zero, $zero
    lui $t0, %hi(battleMessageTexts)
    addiu $t0, $t0, %lo(battleMessageTexts)
    addiu $a0, $sp, 0x10
.L800A5F40:
    lui $v0, %hi(battleMessageEnd)
    lw $v0, %lo(battleMessageEnd)($v0)
    lbu $v1, 0x0($a0)
    addu $v0, $v0, $a1
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $t0
    sb $v1, 0x0($v0)
    slt $v0, $a1, $a2
    bne $v0, $zero, .L800A5F40
     addiu $a0, $a0, 0x1
.L800A5F68:
    lui $v1, %hi(battleMessageEnd)
    lw $v1, %lo(battleMessageEnd)($v1)
    nop
    addu $v1, $v1, $a2
    lui $at, %hi(battleMessageEnd)
    sw $v1, %lo(battleMessageEnd)($at)
    lw $ra, 0x118($sp)
    addu $v0, $a3, $zero
    jr $ra
     addiu $sp, $sp, 0x120

# @routine battle 800A5F90 GetBattleMessage
# WHAT IT DOES: Gives a kept text. Nothing is known to call it.
# HOW: Looks up where in the ring it begins.
# Entry: the number of the text. Exit: the text.
.section .text.GetBattleMessage, "ax", @progbits
.globl GetBattleMessage
GetBattleMessage:
    sll $a0, $a0, 1
    lui $at, %hi(battleMessagePlaces)
    addu $at, $at, $a0
    lhu $v1, %lo(battleMessagePlaces)($at)
    lui $v0, %hi(battleMessageTexts)
    addiu $v0, $v0, %lo(battleMessageTexts)
    jr $ra
     addu $v0, $v1, $v0
