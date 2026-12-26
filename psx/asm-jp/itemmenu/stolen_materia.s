# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine itemmenu 801D2ADC StolenMateriaNothing
# WHAT IT DOES: Does nothing. Nothing is known to reach it.
# HOW: An empty body.
# Entry: nothing. Exit: nothing.
.section .text.StolenMateriaNothing, "ax", @progbits
.globl StolenMateriaNothing
StolenMateriaNothing:
    jr $ra
     nop

# @routine itemmenu 801D2AE4 StolenMateriaReplace
# WHAT IT DOES: Puts a better piece of materia in the place of one with a given worth.
# HOW: The first one of that worth goes out.
# Entry: the materia, the worth. Exit: nothing.
.section .text.StolenMateriaReplace, "ax", @progbits
.globl StolenMateriaReplace
StolenMateriaReplace:
    addu $a2, $zero, $zero
    lui $v1, %hi(stolen_materia)
    addiu $v1, $v1, %lo(stolen_materia)
.L801D2AF0:
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(materia_worths)
    addiu $at, $at, %lo(materia_worths)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $a1, .L801D2B1C
     nop
    j .L801D2B2C
     sw $a0, 0x0($v1)
.L801D2B1C:
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x30
    bne $v0, $zero, .L801D2AF0
     addiu $v1, $v1, 0x4
.L801D2B2C:
    jr $ra
     nop

# @routine itemmenu 801D2B34 StolenMateriaLowestWorth
# WHAT IT DOES: Gives the lowest worth among the 48 pieces.
# HOW: Looks through all of them.
# Entry: nothing. Exit: the worth, 255 at most.
.section .text.StolenMateriaLowestWorth, "ax", @progbits
.globl StolenMateriaLowestWorth
StolenMateriaLowestWorth:
    ori $a2, $zero, 0xFF
    addu $a1, $zero, $zero
    lui $a0, %hi(stolen_materia)
    addiu $a0, $a0, %lo(stolen_materia)
.L801D2B44:
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(materia_worths)
    addiu $at, $at, %lo(materia_worths)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    slt $v0, $v1, $a2
    beq $v0, $zero, .L801D2B70
     nop
    addu $a2, $v1, $zero
.L801D2B70:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x30
    bne $v0, $zero, .L801D2B44
     addiu $a0, $a0, 0x4
    jr $ra
     addu $v0, $a2, $zero

# @routine itemmenu 801D2B88 StolenMateriaNote
# WHAT IT DOES: Notes a piece of materia if it is one of the best.
# HOW: The first 48 are noted as they come. After that a piece takes the place of the one with the
#      lowest worth, unless its own is lower.
# Entry: the address of the materia. Exit: nothing.
.section .text.StolenMateriaNote, "ax", @progbits
.globl StolenMateriaNote
StolenMateriaNote:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lw $v1, 0x0($s0)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L801D2C18
     addu $a0, $zero, $zero
    addiu $a1, $zero, -0x1
    lui $v1, %hi(stolen_materia)
    addiu $v1, $v1, %lo(stolen_materia)
.L801D2BB4:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $a1, .L801D2BD0
     addiu $a0, $a0, 0x1
    lw $v0, 0x0($s0)
    j .L801D2C18
     sw $v0, 0x0($v1)
.L801D2BD0:
    slti $v0, $a0, 0x30
    bne $v0, $zero, .L801D2BB4
     addiu $v1, $v1, 0x4
    jal StolenMateriaLowestWorth
     nop
    lw $a0, 0x0($s0)
    nop
    andi $v1, $a0, 0xFF
    lui $at, %hi(materia_worths)
    addiu $at, $at, %lo(materia_worths)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    nop
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801D2C18
     nop
    jal StolenMateriaReplace
     addu $a1, $v0, $zero
.L801D2C18:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine itemmenu 801D2C2C PutStolenMateriaInSlot
# WHAT IT DOES: Puts a piece of materia into the first free slot that somebody has.
# HOW: Goes from the last character to the first and takes only those that are there. First come the
#      weapon's slots, then the armor's.
# Entry: the materia. Exit: 0 when it has a place, 1 when there is no free slot.
.section .text.PutStolenMateriaInSlot, "ax", @progbits
.globl PutStolenMateriaInSlot
PutStolenMateriaInSlot:
    ori $t1, $zero, 0x8
    addiu $t5, $zero, -0x1
    lui $t6, %hi(D_80073724)
    addiu $t6, $t6, %lo(D_80073724)
    lui $v0, %hi(D_8009BDC8)
    addiu $v0, $v0, %lo(D_8009BDC8)
    addiu $t4, $v0, 0x440
    ori $t0, $zero, 0x420
    addiu $t3, $v0, 0x420
.L801D2C50:
    lui $v0, %hi(available_characters)
    lhu $v0, %lo(available_characters)($v0)
    nop
    srav $v0, $v0, $t1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D2D50
     nop
    addu $a2, $zero, $zero
    addu $a3, $t0, $zero
    addu $a1, $t3, $zero
.L801D2C78:
    lw $v0, 0x0($a1)
    nop
    bne $v0, $t5, .L801D2CC8
     nop
    lui $at, %hi(D_8009BDA4)
    addiu $at, $at, %lo(D_8009BDA4)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $t6
    addu $v1, $v1, $a2
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801D2D34
     nop
.L801D2CC8:
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x8
    bne $v0, $zero, .L801D2C78
     addiu $a1, $a1, 0x4
    addu $a2, $zero, $zero
    addu $a3, $t0, $zero
    lui $t2, %hi(D_80071CB5)
    addiu $t2, $t2, %lo(D_80071CB5)
    addu $a1, $t4, $zero
.L801D2CEC:
    lw $v0, 0x0($a1)
    nop
    bne $v0, $t5, .L801D2D40
     nop
    lui $at, %hi(D_8009BDA5)
    addiu $at, $at, %lo(D_8009BDA5)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    nop
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $t2
    addu $v1, $v1, $a2
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L801D2D40
     nop
.L801D2D34:
    sw $a0, 0x0($a1)
    j .L801D2D68
     addu $v0, $zero, $zero
.L801D2D40:
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x8
    bne $v0, $zero, .L801D2CEC
     addiu $a1, $a1, 0x4
.L801D2D50:
    addiu $t4, $t4, -0x84
    addiu $t0, $t0, -0x84
    addiu $t1, $t1, -0x1
    bne $t1, $t5, .L801D2C50
     addiu $t3, $t3, -0x84
    ori $v0, $zero, 0x1
.L801D2D68:
    jr $ra
     nop

# @routine itemmenu 801D2D70 RemoveStolenMateria
# WHAT IT DOES: Takes one piece of materia away from the party.
# HOW: Looks for the same word in the equipment of all characters that are there, then in the stock, and
#      empties the first place that holds it.
# Entry: the materia. Exit: nothing.
.section .text.RemoveStolenMateria, "ax", @progbits
.globl RemoveStolenMateria
RemoveStolenMateria:
    addu $a2, $zero, $zero
    addiu $t1, $zero, -0x1
    lui $t2, %hi(available_characters)
    addiu $t2, $t2, %lo(available_characters)
    addiu $t0, $t2, -0xFF2
    addiu $a3, $t2, -0x1012
.L801D2D88:
    lhu $v0, 0x0($t2)
    nop
    srav $v0, $v0, $a2
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D2DF8
     nop
    addu $a1, $zero, $zero
    addu $v1, $a3, $zero
.L801D2DA8:
    lw $v0, 0x0($v1)
    nop
    beq $v0, $a0, .L801D2DE0
     nop
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L801D2DA8
     addiu $v1, $v1, 0x4
    addu $a1, $zero, $zero
    addu $v1, $t0, $zero
.L801D2DD0:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $a0, .L801D2DE8
     nop
.L801D2DE0:
    j .L801D2E44
     sw $t1, 0x0($v1)
.L801D2DE8:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L801D2DD0
     addiu $v1, $v1, 0x4
.L801D2DF8:
    addiu $t0, $t0, 0x84
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x9
    bne $v0, $zero, .L801D2D88
     addiu $a3, $a3, 0x84
    addu $a1, $zero, $zero
    addiu $a2, $zero, -0x1
    lui $v1, %hi(D_8009C4B0)
    addiu $v1, $v1, %lo(D_8009C4B0)
.L801D2E1C:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $a0, .L801D2E34
     nop
    j .L801D2E44
     sw $a2, 0x0($v1)
.L801D2E34:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0xC8
    bne $v0, $zero, .L801D2E1C
     addiu $v1, $v1, 0x4
.L801D2E44:
    jr $ra
     nop

# @routine itemmenu 801D2E4C TakeStolenMateria
# WHAT IT DOES: Takes the noted pieces away and keeps them in the saved game.
# HOW: Empty places are kept as they are.
# Entry: stolen_materia the pieces. Exit: nothing.
.section .text.TakeStolenMateria, "ax", @progbits
.globl TakeStolenMateria
TakeStolenMateria:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s2, 0x18($sp)
    addiu $s2, $zero, -0x1
    sw $s1, 0x14($sp)
    lui $s1, %hi(stolen_materia)
    addiu $s1, $s1, %lo(stolen_materia)
    sw $ra, 0x1C($sp)
.L801D2E70:
    lw $a0, 0x0($s1)
    nop
    beq $a0, $s2, .L801D2E88
     nop
    jal RemoveStolenMateria
     nop
.L801D2E88:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x30
    bne $v0, $zero, .L801D2E70
     addiu $s1, $s1, 0x4
    addu $s0, $zero, $zero
    lui $a0, %hi(D_8009C7D0)
    addiu $a0, $a0, %lo(D_8009C7D0)
    lui $v1, %hi(stolen_materia)
    addiu $v1, $v1, %lo(stolen_materia)
.L801D2EAC:
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    addiu $s0, $s0, 0x1
    sw $v0, 0x0($a0)
    slti $v0, $s0, 0x30
    bne $v0, $zero, .L801D2EAC
     addiu $a0, $a0, 0x4
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine itemmenu 801D2EE4 StealBestMateria
# WHAT IT DOES: Steals the 48 best pieces of materia from the party.
# HOW: Looks at the equipment of all characters that are there and at the stock, notes the best and takes
#      them away at the end.
# Entry: nothing. Exit: nothing.
.section .text.StealBestMateria, "ax", @progbits
.globl StealBestMateria
StealBestMateria:
    addiu $sp, $sp, -0x28
    addiu $a0, $zero, -0x1
    ori $v1, $zero, 0x2F
    lui $v0, %hi(D_801D4204)
    addiu $v0, $v0, %lo(D_801D4204)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L801D2F10:
    sw $a0, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801D2F10
     addiu $v0, $v0, -0x4
    addu $s2, $zero, $zero
    lui $v0, %hi(D_8009BDC8)
    addiu $v0, $v0, %lo(D_8009BDC8)
    addiu $s4, $v0, 0x20
    addu $s3, $v0, $zero
.L801D2F34:
    lui $v0, %hi(available_characters)
    lhu $v0, %lo(available_characters)($v0)
    nop
    srav $v0, $v0, $s2
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D2F90
     nop
    addu $s1, $zero, $zero
    addu $s0, $s3, $zero
.L801D2F58:
    jal StolenMateriaNote
     addu $a0, $s0, $zero
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L801D2F58
     addiu $s0, $s0, 0x4
    addu $s1, $zero, $zero
    addu $s0, $s4, $zero
.L801D2F78:
    jal StolenMateriaNote
     addu $a0, $s0, $zero
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L801D2F78
     addiu $s0, $s0, 0x4
.L801D2F90:
    addiu $s4, $s4, 0x84
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x9
    bne $v0, $zero, .L801D2F34
     addiu $s3, $s3, 0x84
    addu $s1, $zero, $zero
    lui $s0, %hi(D_8009C4B0)
    addiu $s0, $s0, %lo(D_8009C4B0)
.L801D2FB0:
    jal StolenMateriaNote
     addu $a0, $s0, $zero
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xC8
    bne $v0, $zero, .L801D2FB0
     addiu $s0, $s0, 0x4
    jal TakeStolenMateria
     nop
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine itemmenu 801D2FF4 ReturnStolenMateria
# WHAT IT DOES: Gives the stolen materia back.
# HOW: Each piece goes into a free slot of somebody's equipment. Without one it goes into the stock.
# Entry: nothing. Exit: nothing.
.section .text.ReturnStolenMateria, "ax", @progbits
.globl ReturnStolenMateria
ReturnStolenMateria:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $s2, 0x18($sp)
    addiu $s2, $zero, -0x1
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_8009C7D0)
    addiu $s0, $s0, %lo(D_8009C7D0)
    sw $ra, 0x1C($sp)
.L801D3018:
    lw $a0, 0x0($s0)
    nop
    beq $a0, $s2, .L801D3044
     nop
    jal PutStolenMateriaInSlot
     nop
    beq $v0, $zero, .L801D3044
     nop
    lw $a0, 0x0($s0)
    jal AddMateria
     nop
.L801D3044:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x30
    bne $v0, $zero, .L801D3018
     addiu $s0, $s0, 0x4
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
