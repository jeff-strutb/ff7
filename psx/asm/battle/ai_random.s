# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B2F30 AiRandomByte
# WHAT IT DOES: Gives a random number from 0 to 255.
# HOW: Takes it from the battle's own random numbers.
# Entry: nothing. Exit: the number.
.section .text.AiRandomByte, "ax", @progbits
.globl AiRandomByte
AiRandomByte:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BattleRandomByte
     nop
    lw $ra, 0x10($sp)
    andi $v0, $v0, 0xFF
    jr $ra
     addiu $sp, $sp, 0x18

# @routine battle 800B2F50 AiRandomWord
# WHAT IT DOES: Gives the random number that battle scripts use.
# HOW: Takes a number from 0 to 65535 from the battle's own random numbers.
# Entry: nothing. Exit: the number.
.section .text.AiRandomWord, "ax", @progbits
.globl AiRandomWord
AiRandomWord:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BattleRandomWord
     nop
    lw $ra, 0x10($sp)
    andi $v0, $v0, 0xFFFF
    jr $ra
     addiu $sp, $sp, 0x18

# @routine battle 800B2F70 AiRandomPercent
# WHAT IT DOES: Gives a random number from 1 to 100.
# HOW: Scales a number of 16 bits to 99 and adds 1, so 100 comes only from the highest number.
# Entry: nothing. Exit: the number.
.section .text.AiRandomPercent, "ax", @progbits
.globl AiRandomPercent
AiRandomPercent:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal AiRandomWord
     nop
    lui $a0, 0x8000
    ori $a0, $a0, 0x8001
    andi $v0, $v0, 0xFFFF
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 5
    addu $v1, $v1, $v0
    mult $v1, $a0
    mfhi $a1
    addu $v0, $a1, $v1
    sra $v0, $v0, 15
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lw $ra, 0x10($sp)
    addiu $v0, $v0, 0x1
    jr $ra
     addiu $sp, $sp, 0x18

# @routine battle 800B2FC4 VaryValueAtRandom
# WHAT IT DOES: Lowers a value by a random part of at most a sixteenth.
# HOW: Multiplies it by a number from 3841 to 4096 and divides by 4096.
# Entry: the value. Exit: the changed value.
.section .text.VaryValueAtRandom, "ax", @progbits
.globl VaryValueAtRandom
VaryValueAtRandom:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal AiRandomByte
     addu $s0, $a0, $zero
    andi $v0, $v0, 0xFF
    addiu $v0, $v0, 0xF01
    mult $s0, $v0
    mflo $v1
    sra $v0, $v1, 12
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
