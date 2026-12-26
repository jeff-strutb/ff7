# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine bginmenu 801D01C4 CountWornMateria
# WHAT IT DOES: Counts the materia a character wears.
# HOW: It goes through the slots of the weapon and of the armor.
# Entry: the number of the character's record. Exit: how many slots hold a materia.
.section .text.CountWornMateria, "ax", @progbits
.globl CountWornMateria
CountWornMateria:
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addiu $a3, $zero, -0x1
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(D_8009C778)
    addiu $v1, $v1, %lo(D_8009C778)
    addu $v1, $v0, $v1
.L801D01E8:
    lw $v0, 0x0($v1)
    nop
    beq $v0, $a3, .L801D01FC
     nop
    addiu $a2, $a2, 0x1
.L801D01FC:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L801D01E8
     addiu $v1, $v1, 0x4
    addu $a1, $zero, $zero
    addiu $a3, $zero, -0x1
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(D_8009C798)
    addiu $v1, $v1, %lo(D_8009C798)
    addu $v1, $v0, $v1
.L801D022C:
    lw $v0, 0x0($v1)
    nop
    beq $v0, $a3, .L801D0240
     nop
    addiu $a2, $a2, 0x1
.L801D0240:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L801D022C
     addiu $v1, $v1, 0x4
    jr $ra
     addu $v0, $a2, $zero

# @routine bginmenu 801D0258 ReadSplitWord
# WHAT IT DOES: Reads a 16-bit number from two bytes.
# HOW: The low byte comes first.
# Entry: where the bytes lie. Exit: the number.
.section .text.ReadSplitWord, "ax", @progbits
.globl ReadSplitWord
ReadSplitWord:
    lbu $v0, 0x1($a0)
    lbu $v1, 0x0($a0)
    sll $v0, $v0, 8
    jr $ra
     or $v0, $v1, $v0

# @routine bginmenu 801D026C WriteSplitWord
# WHAT IT DOES: Writes a 16-bit number as two bytes.
# HOW: The low byte comes first.
# Entry: where the bytes go, the number. Exit: nothing.
.section .text.WriteSplitWord, "ax", @progbits
.globl WriteSplitWord
WriteSplitWord:
    srl $v0, $a1, 8
    sb $a1, 0x0($a0)
    jr $ra
     sb $v0, 0x1($a0)

# @routine bginmenu 801D027C ScaleHitPoints
# WHAT IT DOES: Leaves the first five characters a share of their HP.
# HOW: The shares lie in the saved game as two bytes each; 0xFFFF is all. Nobody falls below 1.
# Entry: nothing. Exit: nothing.
.section .text.ScaleHitPoints, "ax", @progbits
.globl ScaleHitPoints
ScaleHitPoints:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s3, 0x1C($sp)
    lui $s3, 0x8000
    ori $s3, $s3, 0x8001
    lui $v0, %hi(D_8009D3FC)
    addiu $v0, $v0, %lo(D_8009D3FC)
    sw $s0, 0x10($sp)
    addiu $s0, $v0, -0xC98
    sw $s1, 0x14($sp)
    addu $s1, $v0, $zero
    sw $ra, 0x20($sp)
.L801D02B0:
    jal ReadSplitWord
     addu $a0, $s1, $zero
    lhu $v1, 0x0($s0)
    nop
    mult $v1, $v0
    mflo $v1
    mult $v1, $s3
    mfhi $a1
    addu $v0, $a1, $v1
    sra $v0, $v0, 15
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    bgtz $v0, .L801D02EC
     nop
    ori $v0, $zero, 0x1
.L801D02EC:
    sh $v0, 0x0($s0)
    addiu $s0, $s0, 0x84
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x5
    bne $v0, $zero, .L801D02B0
     addiu $s1, $s1, 0x2
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine bginmenu 801D0324 TakeMasteredMateria
# WHAT IT DOES: Takes one mastered materia away from the player.
# HOW: It looks in the slots of the characters that are there, then in the stock, for the materia with
#      full AP, and empties the first place it finds.
# Entry: the materia's number. Exit: nothing.
.section .text.TakeMasteredMateria, "ax", @progbits
.globl TakeMasteredMateria
TakeMasteredMateria:
    addiu $v0, $zero, -0x100
    or $a0, $a0, $v0
    addu $a2, $zero, $zero
    addiu $t1, $zero, -0x1
    lui $t2, %hi(available_characters)
    addiu $t2, $t2, %lo(available_characters)
    addiu $t0, $t2, -0xFF2
    addiu $a3, $t2, -0x1012
.L801D0344:
    lhu $v0, 0x0($t2)
    nop
    srav $v0, $v0, $a2
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D03B4
     nop
    addu $a1, $zero, $zero
    addu $v1, $a3, $zero
.L801D0364:
    lw $v0, 0x0($v1)
    nop
    beq $v0, $a0, .L801D039C
     nop
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L801D0364
     addiu $v1, $v1, 0x4
    addu $a1, $zero, $zero
    addu $v1, $t0, $zero
.L801D038C:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $a0, .L801D03A4
     nop
.L801D039C:
    j .L801D0400
     sw $t1, 0x0($v1)
.L801D03A4:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L801D038C
     addiu $v1, $v1, 0x4
.L801D03B4:
    addiu $t0, $t0, 0x84
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x9
    bne $v0, $zero, .L801D0344
     addiu $a3, $a3, 0x84
    addu $a1, $zero, $zero
    addiu $a2, $zero, -0x1
    lui $v1, %hi(D_8009CE60)
    addiu $v1, $v1, %lo(D_8009CE60)
.L801D03D8:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $a0, .L801D03F0
     nop
    j .L801D0400
     sw $a2, 0x0($v1)
.L801D03F0:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0xC8
    bne $v0, $zero, .L801D03D8
     addiu $v1, $v1, 0x4
.L801D0400:
    jr $ra
     nop

# @routine bginmenu 801D0408 MateriaHasMastered
# WHAT IT DOES: Tells whether the player has a mastered materia of one number.
# HOW: It looks in the slots of the characters that are there, then in the stock.
# Entry: the materia's number. Exit: 1 if there is one, else 0.
.section .text.MateriaHasMastered, "ax", @progbits
.globl MateriaHasMastered
MateriaHasMastered:
    addu $a3, $zero, $zero
    lui $v0, %hi(available_characters)
    addiu $v0, $v0, %lo(available_characters)
    lhu $t3, 0x0($v0)
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    addiu $t1, $v0, -0xFF2
    addiu $t0, $v0, -0x1012
.L801D0428:
    srav $v0, $t3, $a3
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D04A0
     nop
    addu $a1, $zero, $zero
    addu $a2, $t0, $zero
.L801D0440:
    lw $v0, 0x0($a2)
    nop
    srl $v1, $v0, 8
    bne $v1, $t2, .L801D045C
     andi $v0, $v0, 0xFF
    beq $v0, $a0, .L801D04F8
     ori $v0, $zero, 0x1
.L801D045C:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L801D0440
     addiu $a2, $a2, 0x4
    addu $a1, $zero, $zero
    addu $a2, $t1, $zero
.L801D0474:
    lw $v0, 0x0($a2)
    nop
    srl $v1, $v0, 8
    bne $v1, $t2, .L801D0490
     andi $v0, $v0, 0xFF
    beq $v0, $a0, .L801D04F8
     ori $v0, $zero, 0x1
.L801D0490:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L801D0474
     addiu $a2, $a2, 0x4
.L801D04A0:
    addiu $t1, $t1, 0x84
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x9
    bne $v0, $zero, .L801D0428
     addiu $t0, $t0, 0x84
    addu $a1, $zero, $zero
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $a2, %hi(D_8009CE60)
    addiu $a2, $a2, %lo(D_8009CE60)
.L801D04C8:
    lw $v0, 0x0($a2)
    nop
    srl $v1, $v0, 8
    bne $v1, $a3, .L801D04E4
     andi $v0, $v0, 0xFF
    beq $v0, $a0, .L801D04F8
     ori $v0, $zero, 0x1
.L801D04E4:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0xC8
    bne $v0, $zero, .L801D04C8
     addiu $a2, $a2, 0x4
    addu $v0, $zero, $zero
.L801D04F8:
    jr $ra
     nop

# @routine bginmenu 801D0500 MateriaHasAny
# WHAT IT DOES: Tells whether the player has a materia of one number, whatever its AP.
# HOW: It looks in the slots of the characters that are there, then in the stock.
# Entry: the materia's number. Exit: 1 if there is one, else 0.
.section .text.MateriaHasAny, "ax", @progbits
.globl MateriaHasAny
MateriaHasAny:
    addu $a2, $zero, $zero
    lui $v0, %hi(available_characters)
    addiu $v0, $v0, %lo(available_characters)
    lhu $t1, 0x0($v0)
    addiu $t0, $v0, -0xFF2
    addiu $a3, $v0, -0x1012
.L801D0518:
    srav $v0, $t1, $a2
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801D0578
     nop
    addu $v1, $zero, $zero
    addu $a1, $a3, $zero
.L801D0530:
    lbu $v0, 0x0($a1)
    nop
    beq $v0, $a0, .L801D05BC
     ori $v0, $zero, 0x1
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801D0530
     addiu $a1, $a1, 0x4
    addu $v1, $zero, $zero
    addu $a1, $t0, $zero
.L801D0558:
    lbu $v0, 0x0($a1)
    nop
    beq $v0, $a0, .L801D05BC
     ori $v0, $zero, 0x1
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801D0558
     addiu $a1, $a1, 0x4
.L801D0578:
    addiu $t0, $t0, 0x84
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x9
    bne $v0, $zero, .L801D0518
     addiu $a3, $a3, 0x84
    addu $v1, $zero, $zero
    lui $a1, %hi(D_8009CE60)
    addiu $a1, $a1, %lo(D_8009CE60)
.L801D0598:
    lbu $v0, 0x0($a1)
    nop
    beq $v0, $a0, .L801D05BC
     ori $v0, $zero, 0x1
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xC8
    bne $v0, $zero, .L801D0598
     addiu $a1, $a1, 0x4
    addu $v0, $zero, $zero
.L801D05BC:
    jr $ra
     nop

# @routine bginmenu 801D05C4 CheckMateriaSet
# WHAT IT DOES: Notes in the saved game whether the player has a whole set of materia.
# HOW: The magic, the summons and the commands must be mastered. For Bahamut ZERO it is enough to
#      have the two other Bahamuts.
# Entry: the set. Exit: the flag in the saved game, 1 if nothing is missing.
.section .text.CheckMateriaSet, "ax", @progbits
.globl CheckMateriaSet
CheckMateriaSet:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x1
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(D_8009D6F7)
    sb $zero, %lo(D_8009D6F7)($at)
    beq $a0, $v0, .L801D064C
     slti $v0, $a0, 0x2
    beq $v0, $zero, .L801D05FC
     nop
    beq $a0, $zero, .L801D0618
     addu $s0, $zero, $zero
    j .L801D06E8
     ori $v0, $zero, 0x1
.L801D05FC:
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L801D0684
     ori $v0, $zero, 0x3
    beq $a0, $v0, .L801D06BC
     addu $s0, $zero, $zero
    j .L801D06E8
     ori $v0, $zero, 0x1
.L801D0618:
    lui $at, %hi(magic_materia_set)
    addiu $at, $at, %lo(magic_materia_set)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal MateriaHasMastered
     nop
    beq $v0, $zero, .L801D06F0
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x15
    bne $v0, $zero, .L801D0618
     ori $v0, $zero, 0x1
    j .L801D06E8
     nop
.L801D064C:
    addu $s0, $zero, $zero
.L801D0650:
    lui $at, %hi(summon_materia_set)
    addiu $at, $at, %lo(summon_materia_set)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal MateriaHasMastered
     nop
    beq $v0, $zero, .L801D06F0
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x10
    bne $v0, $zero, .L801D0650
     ori $v0, $zero, 0x1
    j .L801D06E8
     nop
.L801D0684:
    addu $s0, $zero, $zero
.L801D0688:
    lui $at, %hi(command_materia_set)
    addiu $at, $at, %lo(command_materia_set)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal MateriaHasMastered
     nop
    beq $v0, $zero, .L801D06F0
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x7
    bne $v0, $zero, .L801D0688
     ori $v0, $zero, 0x1
    j .L801D06E8
     nop
.L801D06BC:
    lui $at, %hi(bahamut_materia_set)
    addiu $at, $at, %lo(bahamut_materia_set)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal MateriaHasAny
     nop
    beq $v0, $zero, .L801D06F0
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L801D06BC
     ori $v0, $zero, 0x1
.L801D06E8:
    lui $at, %hi(D_8009D6F7)
    sb $v0, %lo(D_8009D6F7)($at)
.L801D06F0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine bginmenu 801D0704 TradeMateriaSet
# WHAT IT DOES: Gives the materia that stands for a whole set, and takes the set away.
# HOW: One of each materia of the set goes. For Bahamut ZERO nothing is taken.
# Entry: the set. Exit: nothing.
.section .text.TradeMateriaSet, "ax", @progbits
.globl TradeMateriaSet
TradeMateriaSet:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x1
    sw $ra, 0x14($sp)
    beq $a0, $v0, .L801D077C
     sw $s0, 0x10($sp)
    slti $v0, $a0, 0x2
    beq $v0, $zero, .L801D0734
     nop
    beq $a0, $zero, .L801D0750
     addu $s0, $zero, $zero
    j .L801D07DC
     nop
.L801D0734:
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L801D07AC
     ori $v0, $zero, 0x3
    beq $a0, $v0, .L801D07D4
     ori $a0, $zero, 0x58
    j .L801D07DC
     nop
.L801D0750:
    lui $at, %hi(magic_materia_set)
    addiu $at, $at, %lo(magic_materia_set)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal TakeMasteredMateria
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x15
    bne $v0, $zero, .L801D0750
     ori $a0, $zero, 0x49
    j .L801D07D4
     nop
.L801D077C:
    addu $s0, $zero, $zero
.L801D0780:
    lui $at, %hi(summon_materia_set)
    addiu $at, $at, %lo(summon_materia_set)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal TakeMasteredMateria
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x10
    bne $v0, $zero, .L801D0780
     ori $a0, $zero, 0x5A
    j .L801D07D4
     nop
.L801D07AC:
    addu $s0, $zero, $zero
.L801D07B0:
    lui $at, %hi(command_materia_set)
    addiu $at, $at, %lo(command_materia_set)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal TakeMasteredMateria
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x7
    bne $v0, $zero, .L801D07B0
     ori $a0, $zero, 0x30
.L801D07D4:
    jal AddMateria
     nop
.L801D07DC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
