# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800A5A5C PickRandomCommand
# WHAT IT DOES: Draws one command out of seven.
# HOW: Reads a table at a random place.
# Entry: nothing. Exit: the command.
.section .text.PickRandomCommand, "ax", @progbits
.globl PickRandomCommand
PickRandomCommand:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BattleRandomBelow
     ori $a0, $zero, 0x7
    lui $at, %hi(randomReactionCommands)
    addu $at, $at, $v0
    lbu $v0, %lo(randomReactionCommands)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A5A88 PickRandomMagic
# WHAT IT DOES: Draws a spell.
# HOW: The spells are the first 54.
# Entry: nothing. Exit: the spell.
.section .text.PickRandomMagic, "ax", @progbits
.globl PickRandomMagic
PickRandomMagic:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BattleRandomBelow
     ori $a0, $zero, 0x36
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A5AA8 PickRandomSummon
# WHAT IT DOES: Draws a summon.
# HOW: The summons are the 16 from number 56 on.
# Entry: nothing. Exit: the summon.
.section .text.PickRandomSummon, "ax", @progbits
.globl PickRandomSummon
PickRandomSummon:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BattleRandomBelow
     ori $a0, $zero, 0x10
    lw $ra, 0x10($sp)
    addiu $v0, $v0, 0x38
    jr $ra
     addiu $sp, $sp, 0x18

# @routine battle 800A5AC8 GetReactionCommand
# WHAT IT DOES: Turns what a materia reacts with into a command and its parameter.
# HOW: The materia names nothing, a command or a spell. Numbers from 253 on are drawn at random, each by
#      its own routine. A spell above 55 is a summon.
# Entry: the unit, the kind, the number, a place for the result. Exit: the target flags.
.section .text.GetReactionCommand, "ax", @progbits
.globl GetReactionCommand
GetReactionCommand:
    addiu $sp, $sp, -0x20
    lui $at, %hi(reactionCommands)
    addu $at, $at, $a1
    lbu $v0, %lo(reactionCommands)($at)
    sw $s0, 0x10($sp)
    addu $s0, $a3, $zero
    sw $s1, 0x14($sp)
    addiu $s1, $zero, -0x1
    sw $ra, 0x18($sp)
    sw $s1, 0x4($s0)
    sw $v0, 0x0($s0)
    lw $v1, 0x0($s0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800A5BA8
     ori $t0, $zero, 0x3
    slti $v0, $a2, 0xFD
    bne $v0, $zero, .L800A5B30
     sw $a2, 0x4($s0)
    sll $v0, $a2, 2
    lui $at, %hi(script_monitor_forced)
    addu $at, $at, $v0
    lw $v0, %lo(script_monitor_forced)($at)
    nop
    jalr $v0
     nop
    sw $v0, 0x4($s0)
.L800A5B30:
    lw $v1, 0x0($s0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800A5B84
     nop
    lw $v1, 0x4($s0)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    slti $v1, $v1, 0x38
    lui $at, %hi(D_800708D0)
    addu $at, $at, $v0
    lbu $t0, %lo(D_800708D0)($at)
    bne $v1, $zero, .L800A5BB0
     addu $v0, $t0, $zero
    lw $v0, 0x4($s0)
    ori $v1, $zero, 0x3
    sw $v1, 0x0($s0)
    addiu $v0, $v0, -0x38
    j .L800A5BA8
     sw $v0, 0x4($s0)
.L800A5B84:
    lw $v0, 0x4($s0)
    nop
    sw $v0, 0x0($s0)
    lw $v0, 0x0($s0)
    sw $s1, 0x4($s0)
    sll $v0, $v0, 3
    lui $at, %hi(D_800707C5)
    addu $at, $at, $v0
    lbu $t0, %lo(D_800707C5)($at)
.L800A5BA8:
    nop
    addu $v0, $t0, $zero
.L800A5BB0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800A5BC8 QueueSupportReactions
# WHAT IT DOES: Queues what a party member's materia do at an event: its fall, the start of the battle or
#      a blow it has taken.
# HOW: Each event has three kinds of reaction. One that fits happens by its chance; the last act at the
#      fall is certain and is used up. It goes at the one who struck or at the member itself, as the
#      command's targets say. A unit that is not itself does nothing but its last act.
# Entry: the unit, the event: 0 the fall, 1 the start, 2 a blow. Exit: nothing.
.section .text.QueueSupportReactions, "ax", @progbits
.globl QueueSupportReactions
QueueSupportReactions:
    addiu $sp, $sp, -0x50
    sw $s2, 0x30($sp)
    addu $s2, $a0, $zero
    sw $s4, 0x38($sp)
    addu $s4, $a1, $zero
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s7, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s3, 0x34($sp)
    sw $s1, 0x2C($sp)
    beq $s4, $zero, .L800A5C34
     sw $s0, 0x28($sp)
    lui $v0, 0x8280
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v1, $v1, 2
    addu $v1, $v1, $s2
    sll $v1, $v1, 3
    lui $at, %hi(actorValues)
    addu $at, $at, $v1
    lw $v1, %lo(actorValues)($at)
    ori $v0, $v0, 0x4C44
    and $v1, $v1, $v0
    bne $v1, $zero, .L800A5DD8
     nop
.L800A5C34:
    slti $v0, $s2, 0x3
    beq $v0, $zero, .L800A5DD8
     sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $v1, $v0, 2
    addu $v0, $v1, $s2
    sll $v0, $v0, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v0
    lw $v0, %lo(D_800F83E4)($at)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L800A5DD8
     addu $s6, $zero, $zero
    sll $v0, $s4, 1
    addu $v0, $v0, $s4
    addiu $fp, $v0, 0x1
    sw $v1, 0x20($sp)
    sll $v0, $s2, 4
    addu $v0, $v0, $s2
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009D870)
    addiu $v1, $v1, %lo(D_8009D870)
    addu $s3, $v0, $v1
.L800A5C94:
    lw $t0, 0x20($sp)
    addu $s1, $zero, $zero
    addu $v0, $t0, $s2
    sll $s7, $v0, 3
.L800A5CA4:
    lbu $v1, 0x0($s3)
    addu $v0, $fp, $s1
    bne $v1, $v0, .L800A5DB8
     nop
    lbu $v0, 0x2($s3)
    nop
    andi $s0, $v0, 0xFF
    beq $s0, $zero, .L800A5DB8
     nop
    bne $s4, $zero, .L800A5CD8
     addiu $v0, $v0, -0x1
    ori $s0, $zero, 0x64
    sb $v0, 0x2($s3)
.L800A5CD8:
    jal BattleRandomBelow
     ori $a0, $zero, 0x64
    slt $v0, $v0, $s0
    beq $v0, $zero, .L800A5DB8
     addu $a0, $s2, $zero
    addu $a1, $s1, $zero
    lbu $a2, 0x1($s3)
    jal GetReactionCommand
     addiu $a3, $sp, 0x18
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800A5D1C
     ori $v0, $zero, 0x1
    lui $at, %hi(D_800F83FA)
    addu $at, $at, $s7
    lhu $a1, %lo(D_800F83FA)($at)
    j .L800A5D24
     nop
.L800A5D1C:
    sllv $a1, $v0, $s2
    ori $v0, $zero, 0x1
.L800A5D24:
    beq $s4, $v0, .L800A5D64
     slti $v0, $s4, 0x2
    beq $v0, $zero, .L800A5D44
     nop
    beq $s4, $zero, .L800A5D58
     addu $a0, $s2, $zero
    j .L800A5DA4
     nop
.L800A5D44:
    ori $v0, $zero, 0x2
    beq $s4, $v0, .L800A5D9C
     addu $a0, $s2, $zero
    j .L800A5DA4
     nop
.L800A5D58:
    addu $s5, $zero, $zero
    j .L800A5DA0
     andi $a1, $a1, 0xF
.L800A5D64:
    ori $s5, $zero, 0x1
    sll $v0, $s2, 4
    addu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800F5BE1)($at)
    nop
    ori $v1, $v1, 0x4
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $v0
    sb $v1, %lo(D_800F5BE1)($at)
    j .L800A5DA0
     addu $a1, $zero, $zero
.L800A5D9C:
    ori $s5, $zero, 0x1
.L800A5DA0:
    addu $a0, $s2, $zero
.L800A5DA4:
    sw $a1, 0x10($sp)
    lw $a2, 0x18($sp)
    lw $a3, 0x1C($sp)
    jal QueueBattleCommand
     addu $a1, $s5, $zero
.L800A5DB8:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800A5CA4
     nop
    addiu $s6, $s6, 0x1
    slti $v0, $s6, 0x8
    bne $v0, $zero, .L800A5C94
     addiu $s3, $s3, 0x3
.L800A5DD8:
    lw $ra, 0x4C($sp)
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop
