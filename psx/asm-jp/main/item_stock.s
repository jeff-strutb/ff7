# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80025234 TakeItem
# WHAT IT DOES: Takes a number of one item from the stock.
# HOW: Number and count are packed in one half word. When no more are there than are taken the place is
# emptied.
# Entry: the item with its count. Exit: what was taken, or 0xFFFF when there is none.
.section .text.TakeItem, "ax", @progbits
.globl TakeItem
TakeItem:
    andi $t2, $a0, 0x1FF
    ori $a3, $zero, 0xFFFF
    addu $t0, $zero, $zero
    ori $t3, $zero, 0xFFFF
    andi $v0, $a0, 0xFFFF
    srl $t1, $v0, 9
    sll $v0, $t1, 9
    or $a0, $a0, $v0
    lui $a2, %hi(item_stock)
    addiu $a2, $a2, %lo(item_stock)
.L8002525C:
    lhu $v1, 0x0($a2)
    nop
    andi $a1, $v1, 0xFFFF
    beq $a1, $t3, .L800252A4
     andi $v0, $v1, 0x1FF
    bne $t2, $v0, .L800252A4
     srl $a1, $a1, 9
    slt $v0, $t1, $a1
    beq $v0, $zero, .L80025298
     addu $a3, $a0, $zero
    subu $v0, $a1, $t1
    sll $v0, $v0, 9
    or $v0, $v0, $t2
    j .L800252B4
     sh $v0, 0x0($a2)
.L80025298:
    addu $a3, $v1, $zero
    j .L800252B4
     sh $t3, 0x0($a2)
.L800252A4:
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x140
    bne $v0, $zero, .L8002525C
     addiu $a2, $a2, 0x2
.L800252B4:
    jr $ra
     andi $v0, $a3, 0xFFFF

# @routine main 800252BC FindItem
# WHAT IT DOES: Looks for an item in the stock.
# HOW: Goes through all places. The count of the item asked for does not matter.
# Entry: the item. Exit: its place's half word, number and count, or 0xFFFF when there is none.
.section .text.FindItem, "ax", @progbits
.globl FindItem
FindItem:
    andi $a0, $a0, 0x1FF
    ori $t0, $zero, 0xFFFF
    addu $a2, $zero, $zero
    ori $a3, $zero, 0xFFFF
    lui $a1, %hi(item_stock)
    addiu $a1, $a1, %lo(item_stock)
.L800252D4:
    lhu $v0, 0x0($a1)
    nop
    andi $v1, $v0, 0xFFFF
    beq $v1, $a3, .L800252F0
     andi $v0, $v0, 0x1FF
    beq $a0, $v0, .L80025304
     addu $v0, $v1, $zero
.L800252F0:
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x140
    bne $v0, $zero, .L800252D4
     addiu $a1, $a1, 0x2
    addu $v0, $t0, $zero
.L80025304:
    jr $ra
     nop

# @routine main 8002530C PlayMenuTryoutSound
# WHAT IT DOES: Plays the sound with number 415. Nothing is known to reach it.
# HOW: Hands the number on.
# Entry: nothing. Exit: nothing.
.section .text.PlayMenuTryoutSound, "ax", @progbits
.globl PlayMenuTryoutSound
PlayMenuTryoutSound:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal SoundPlayInMenu
     ori $a0, $zero, 0x19F
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002532C AddItem
# WHAT IT DOES: Puts a number of one item in the stock.
# HOW: Adds to the place that holds it already, 99 at most, or takes the first empty place. With no place
# left the item is lost.
# Entry: the item with its count. Exit: nothing.
.section .text.AddItem, "ax", @progbits
.globl AddItem
AddItem:
    andi $t0, $a0, 0x1FF
    andi $v0, $a0, 0xFFFF
    srl $a2, $v0, 9
    addu $a1, $zero, $zero
    ori $t1, $zero, 0xFFFF
    lui $a3, %hi(item_stock)
    addiu $a3, $a3, %lo(item_stock)
.L80025348:
    lhu $v0, 0x0($a3)
    nop
    andi $v1, $v0, 0xFFFF
    beq $v1, $t1, .L80025388
     andi $v0, $v0, 0x1FF
    bne $t0, $v0, .L80025388
     srl $v0, $v1, 9
    addu $a2, $a2, $v0
    slti $v0, $a2, 0x64
    bne $v0, $zero, .L8002537C
     sll $v0, $a2, 9
    ori $a2, $zero, 0x63
    sll $v0, $a2, 9
.L8002537C:
    or $v0, $v0, $t0
    j .L800253D0
     sh $v0, 0x0($a3)
.L80025388:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x140
    bne $v0, $zero, .L80025348
     addiu $a3, $a3, 0x2
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xFFFF
    lui $v1, %hi(item_stock)
    addiu $v1, $v1, %lo(item_stock)
.L800253A8:
    lhu $v0, 0x0($v1)
    nop
    bne $v0, $a2, .L800253C0
     nop
    j .L800253D0
     sh $a0, 0x0($v1)
.L800253C0:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x140
    bne $v0, $zero, .L800253A8
     addiu $v1, $v1, 0x2
.L800253D0:
    jr $ra
     nop

# @routine main 800253D8 AddMateria
# WHAT IT DOES: Puts a piece of materia in the first free place of the stock.
# HOW: Notes when it is a summon or the materia with number 44.
# Entry: the materia with its AP. Exit: -1, or the materia when there is no free place.
.section .text.AddMateria, "ax", @progbits
.globl AddMateria
AddMateria:
    addiu $sp, $sp, -0x20
    addu $a1, $zero, $zero
    addiu $a2, $zero, -0x1
    sw $s1, 0x14($sp)
    andi $s1, $a0, 0xFF
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_8009C4B0)
    addiu $s0, $s0, %lo(D_8009C4B0)
    addu $v1, $s0, $zero
    sw $ra, 0x18($sp)
.L80025400:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $a2, .L8002545C
     addiu $a1, $a1, 0x1
    sw $a0, 0x0($v1)
    jal GetMateriaColour
     addu $a0, $s1, $zero
    ori $v1, $zero, 0xA
    bne $v0, $v1, .L8002543C
     ori $v0, $zero, 0x2C
    lbu $v0, 0x473($s0)
    nop
    ori $v0, $v0, 0x1
    sb $v0, 0x473($s0)
    ori $v0, $zero, 0x2C
.L8002543C:
    bne $s1, $v0, .L80025454
     nop
    lbu $v0, 0x473($s0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x473($s0)
.L80025454:
    j .L8002546C
     addiu $v0, $zero, -0x1
.L8002545C:
    slti $v0, $a1, 0xC8
    bne $v0, $zero, .L80025400
     addiu $v1, $v1, 0x4
    addu $v0, $a0, $zero
.L8002546C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80025484 ClearNewMateria
# WHAT IT DOES: Empties the list of pieces of materia born after a battle.
# HOW: Sets their number to 0.
# Entry: nothing. Exit: nothing.
.section .text.ClearNewMateria, "ax", @progbits
.globl ClearNewMateria
ClearNewMateria:
    sb $zero, %gp_rel(new_materia_count)($gp)
    jr $ra
     nop

# @routine main 80025490 NoteBornMateria
# WHAT IT DOES: Notes a piece of materia that was born, so that the screens after the battle can tell it.
# HOW: Writes it behind the others.
# Entry: the materia's number. Exit: nothing.
.section .text.NoteBornMateria, "ax", @progbits
.globl NoteBornMateria
NoteBornMateria:
    lbu $v0, %gp_rel(new_materia_count)($gp)
    nop
    lui $at, %hi(new_materia)
    addiu $at, $at, %lo(new_materia)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lbu $v0, %gp_rel(new_materia_count)($gp)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, %gp_rel(new_materia_count)($gp)
    jr $ra
     nop

# @routine main 800254C0 AddNewMateria
# WHAT IT DOES: Puts a new piece of materia in the stock and in the list of new ones.
# HOW: As AddMateria. With no free place it takes the place of the piece that is worth least, and is not
# told of.
# Entry: the materia with its AP. Exit: nothing.
.section .text.AddNewMateria, "ax", @progbits
.globl AddNewMateria
AddNewMateria:
    addiu $sp, $sp, -0x20
    addu $a2, $zero, $zero
    sw $s1, 0x14($sp)
    andi $s1, $a0, 0xFF
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_8009C4B0)
    addiu $s0, $s0, %lo(D_8009C4B0)
    addu $a1, $s0, $zero
    sw $ra, 0x18($sp)
.L800254E4:
    lw $v1, 0x0($a1)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L80025548
     addiu $a2, $a2, 0x1
    sw $a0, 0x0($a1)
    jal GetMateriaColour
     addu $a0, $s1, $zero
    ori $v1, $zero, 0xA
    bne $v0, $v1, .L80025520
     ori $v0, $zero, 0x2C
    lbu $v0, 0x473($s0)
    nop
    ori $v0, $v0, 0x1
    sb $v0, 0x473($s0)
    ori $v0, $zero, 0x2C
.L80025520:
    bne $s1, $v0, .L80025538
     nop
    lbu $v0, 0x473($s0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x473($s0)
.L80025538:
    jal NoteBornMateria
     addu $a0, $s1, $zero
    j .L800255DC
     nop
.L80025548:
    slti $v0, $a2, 0xC8
    bne $v0, $zero, .L800254E4
     addiu $a1, $a1, 0x4
    addiu $t1, $zero, -0x1
    ori $t0, $zero, 0xFF
    addu $a2, $zero, $zero
    lui $a3, %hi(D_8009C4B0)
    addiu $a3, $a3, %lo(D_8009C4B0)
.L80025568:
    lw $a1, 0x0($a3)
    nop
    andi $v0, $a1, 0xFF
    lui $at, %hi(materia_worth)
    addiu $at, $at, %lo(materia_worth)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sltu $v0, $v1, $t0
    beq $v0, $zero, .L8002559C
     nop
    addu $t0, $v1, $zero
    addu $t1, $a1, $zero
.L8002559C:
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0xC8
    bne $v0, $zero, .L80025568
     addiu $a3, $a3, 0x4
    addu $a2, $zero, $zero
    lui $v1, %hi(D_8009C4B0)
    addiu $v1, $v1, %lo(D_8009C4B0)
.L800255B8:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $t1, .L800255D0
     addiu $a2, $a2, 0x1
    j .L800255DC
     sw $a0, 0x0($v1)
.L800255D0:
    slti $v0, $a2, 0xC8
    bne $v0, $zero, .L800255B8
     addiu $v1, $v1, 0x4
.L800255DC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 800255F4 TakeMateria
# WHAT IT DOES: Does nothing. The field's order that takes a piece of materia calls it.
# HOW: Returns at once.
# Entry: nothing it reads. Exit: nothing.
.section .text.TakeMateria, "ax", @progbits
.globl TakeMateria
TakeMateria:
    jr $ra
     nop

# @routine main 800255FC CountMateria
# WHAT IT DOES: Does nothing. The field's order that counts the pieces of one materia calls it.
# HOW: Returns at once.
# Entry: nothing it reads. Exit: nothing.
.section .text.CountMateria, "ax", @progbits
.globl CountMateria
CountMateria:
    jr $ra
     nop
