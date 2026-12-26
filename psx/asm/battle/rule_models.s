# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800A4ACC GiveMateriaAp
# WHAT IT DOES: Gives ability points to the materia of a party member.
# HOW: Cuts both values to 16 bits and leaves the work to the kernel.
# Entry: the member, the points. Exit: nothing.
.section .text.GiveMateriaAp, "ax", @progbits
.globl GiveMateriaAp
GiveMateriaAp:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    jal AddMateriaAp
     andi $a1, $a1, 0xFFFF
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A4AF4 WaitForBattleMessage
# WHAT IT DOES: Draws until the picture is no longer busy. Nothing is known to call it.
# HOW: Waits for bit 1 of battleMessageFlags to go.
# Entry: nothing. Exit: nothing.
.section .text.WaitForBattleMessage, "ax", @progbits
.globl WaitForBattleMessage
WaitForBattleMessage:
    lui $v0, %hi(battleMessageFlags)
    lhu $v0, %lo(battleMessageFlags)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800A4B2C
     sw $ra, 0x10($sp)
.L800A4B0C:
    jal RunAnimRecords
     nop
    lui $v0, %hi(battleMessageFlags)
    lhu $v0, %lo(battleMessageFlags)($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800A4B0C
     nop
.L800A4B2C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A4B3C SetActorAimBone
# WHAT IT DOES: Sets or reads one byte of a unit's model record.
# HOW: The byte is changed unless the new value is -1.
# Entry: the unit, the value. Exit: the byte.
.section .text.SetActorAimBone, "ax", @progbits
.globl SetActorAimBone
SetActorAimBone:
    addiu $v0, $zero, -0x1
    beq $a1, $v0, .L800A4B6C
     sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addu $at, $at, $v0
    sb $a1, %lo(actor_part_numbers)($at)
.L800A4B6C:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addu $at, $at, $v0
    lbu $v0, %lo(actor_part_numbers)($at)
    jr $ra
     nop

# @routine battle 800A4B9C BattleModelsNothing
# WHAT IT DOES: Nothing. Nothing is known to call it.
# HOW: An empty routine.
# Entry: nothing. Exit: nothing.
.section .text.BattleModelsNothing, "ax", @progbits
.globl BattleModelsNothing
BattleModelsNothing:
    jr $ra
     nop
