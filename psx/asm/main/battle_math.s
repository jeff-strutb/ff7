# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80014A00 CopyWords
# WHAT IT DOES: Copies memory word by word.
# HOW: Cuts the size down to whole words and copies upwards.
# Entry: where to, where from, the size in bytes. Exit: nothing.
.section .text.CopyWords, "ax", @progbits
.globl CopyWords
CopyWords:
    addiu $sp, $sp, -0x8
    sra $a2, $a2, 2
    blez $a2, .L80014A2C
     addu $v1, $zero, $zero
.L80014A10:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, 0x1
    sw $v0, 0x0($a0)
    slt $v0, $v1, $a2
    bne $v0, $zero, .L80014A10
     addiu $a0, $a0, 0x4
.L80014A2C:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine main 80014A38 GetHighestBit
# WHAT IT DOES: Finds the highest bit that is set.
# HOW: Shifts the number down until nothing is left and counts the steps.
# Entry: the number. Exit: the number of the bit; 0 also when no bit is set.
.section .text.GetHighestBit, "ax", @progbits
.globl GetHighestBit
GetHighestBit:
    addu $v0, $zero, $zero
.L80014A3C:
    srl $a0, $a0, 1
    beq $a0, $zero, .L80014A50
     nop
    j .L80014A3C
     addiu $v0, $v0, 0x1
.L80014A50:
    jr $ra
     nop

# @routine main 80014A58 CountBits
# WHAT IT DOES: Counts the bits that are set.
# HOW: Looks at the lowest bit and shifts down until nothing is left.
# Entry: the number. Exit: how many bits are set.
.section .text.CountBits, "ax", @progbits
.globl CountBits
CountBits:
    beq $a0, $zero, .L80014A7C
     addu $v1, $zero, $zero
.L80014A60:
    andi $v0, $a0, 0x1
    beq $v0, $zero, .L80014A70
     nop
    addiu $v1, $v1, 0x1
.L80014A70:
    srl $a0, $a0, 1
    bne $a0, $zero, .L80014A60
     nop
.L80014A7C:
    jr $ra
     addu $v0, $v1, $zero

# @routine main 80014A84 PickRandomBit
# WHAT IT DOES: Picks one of the bits that are set, by chance. So a battle chooses one of many targets.
# HOW: Draws which of the set bits it shall be and goes up to it.
# Entry: the bits. Exit: the one bit, or 0 when none is set.
.section .text.PickRandomBit, "ax", @progbits
.globl PickRandomBit
PickRandomBit:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x1C($sp)
    jal CountBits
     sw $s0, 0x10($sp)
    addu $s0, $v0, $zero
    beq $s0, $zero, .L80014AEC
     addu $v0, $s1, $zero
    jal BattleRandomByte
     ori $s1, $zero, 0x1
    mult $v0, $s0
    mflo $v1
    sra $s0, $v1, 8
    and $v0, $s2, $s1
.L80014AC8:
    beq $v0, $zero, .L80014ADC
     nop
    addiu $s0, $s0, -0x1
    bltz $s0, .L80014AEC
     addu $v0, $s1, $zero
.L80014ADC:
    sll $s1, $s1, 1
    bne $s1, $zero, .L80014AC8
     and $v0, $s2, $s1
    addu $v0, $s1, $zero
.L80014AEC:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80014B08 AddOrSubtractClamped
# WHAT IT DOES: Adds to a number or takes away from it, and keeps it between 0 and a limit.
# HOW: A sum that got smaller, or a difference that got greater, has run over.
# Entry: the number, the amount, the limit, whether to add. Exit: the new number.
.section .text.AddOrSubtractClamped, "ax", @progbits
.globl AddOrSubtractClamped
AddOrSubtractClamped:
    beq $a3, $zero, .L80014B38
     addu $v0, $a0, $zero
    addu $a0, $a0, $a1
    sltu $v0, $a0, $v0
    beq $v0, $zero, .L80014B28
     sltu $v0, $a2, $a0
    addu $a0, $a2, $zero
    sltu $v0, $a2, $a0
.L80014B28:
    beq $v0, $zero, .L80014B4C
     nop
    j .L80014B4C
     addu $a0, $a2, $zero
.L80014B38:
    subu $a0, $a0, $a1
    sltu $v0, $v0, $a0
    beq $v0, $zero, .L80014B4C
     nop
    addu $a0, $zero, $zero
.L80014B4C:
    jr $ra
     addu $v0, $a0, $zero

# @routine main 80014B54 NextRandomStream
# WHAT IT DOES: Goes on to the next of the eight places random numbers are drawn from.
# HOW: Adds 1 and starts over after the eighth.
# Entry: nothing. Exit: random_place.
.section .text.NextRandomStream, "ax", @progbits
.globl NextRandomStream
NextRandomStream:
    lw $v0, %gp_rel(random_place)($gp)
    nop
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x7
    sw $v0, %gp_rel(random_place)($gp)
    jr $ra
     nop

# @routine main 80014B70 BattleRandomByte
# WHAT IT DOES: Gives a random number from 0 to 255.
# HOW: Each of the eight places has a position in a table of 256 mixed numbers. The number there is
#      the result, and the position goes on by one.
# Entry: nothing. Exit: the number.
.section .text.BattleRandomByte, "ax", @progbits
.globl BattleRandomByte
BattleRandomByte:
    lw $v1, %gp_rel(random_place)($gp)
    lui $v0, %hi(random_places)
    addiu $v0, $v0, %lo(random_places)
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    nop
    addiu $a0, $v0, 0x1
    andi $v0, $v0, 0xFF
    sb $a0, 0x0($v1)
    lui $at, %hi(random_table)
    addu $at, $at, $v0
    lbu $v0, %lo(random_table)($at)
    jr $ra
     nop

# @routine main 80014BA8 BattleRandomBelow
# WHAT IT DOES: Gives a random number below a limit.
# HOW: Takes a random byte as so many 256ths of the limit.
# Entry: the limit, 1 to 256. Exit: 0 up to the limit less 1.
.section .text.BattleRandomBelow, "ax", @progbits
.globl BattleRandomBelow
BattleRandomBelow:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal BattleRandomByte
     addu $s0, $a0, $zero
    andi $v0, $v0, 0xFF
    mult $v0, $s0
    mflo $v1
    sra $v0, $v1, 8
    andi $v0, $v0, 0xFF
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80014BE4 BattleRandomWord
# WHAT IT DOES: Gives a random number from 0 to 65535.
# HOW: Two random bytes. Seven times of eight the second comes from the next place.
# Entry: nothing. Exit: the number.
.section .text.BattleRandomWord, "ax", @progbits
.globl BattleRandomWord
BattleRandomWord:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    jal BattleRandomByte
     sw $s0, 0x10($sp)
    lw $v1, %gp_rel(random_word_count)($gp)
    nop
    addiu $a0, $v1, 0x1
    andi $v1, $v1, 0x7
    sw $a0, %gp_rel(random_word_count)($gp)
    beq $v1, $zero, .L80014C18
     addu $s0, $v0, $zero
    jal NextRandomStream
     nop
.L80014C18:
    jal BattleRandomByte
     nop
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 8
    andi $v1, $s0, 0xFF
    or $v0, $v1, $v0
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80014C44 SeedBattleRandom
# WHAT IT DOES: Sets the eight places random numbers are drawn from.
# HOW: Each gets the seed shifted down by one bit more.
# Entry: the seed. Exit: random_places filled, random_place is 0.
.section .text.SeedBattleRandom, "ax", @progbits
.globl SeedBattleRandom
SeedBattleRandom:
    addu $v1, $zero, $zero
.L80014C48:
    lui $at, %hi(random_places)
    addu $at, $at, $v1
    sb $a0, %lo(random_places)($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L80014C48
     sra $a0, $a0, 1
    sw $zero, %gp_rel(random_place)($gp)
    jr $ra
     nop
