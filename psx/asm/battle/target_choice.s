# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800E68B4 RefreshSelectableTargets
# WHAT IT DOES: Renews the list of units the pointer can stand on.
# HOW: Either all that nobody covers, or the living enemies.
# Entry: ignoresCover says which. Exit: selectableTargets.
.section .text.RefreshSelectableTargets, "ax", @progbits
.globl RefreshSelectableTargets
RefreshSelectableTargets:
    lui $v1, %hi(ignoresCover)
    lbu $v1, %lo(ignoresCover)($v1)
    nop
    beq $v1, $zero, .L800E68D8
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800E68E8
     nop
    j .L800E68FC
     nop
.L800E68D8:
    lui $v0, %hi(D_8016375C)
    lhu $v0, %lo(D_8016375C)($v0)
    j .L800E68F0
     nop
.L800E68E8:
    lui $v0, %hi(D_8016375E)
    lhu $v0, %lo(D_8016375E)($v0)
.L800E68F0:
    nop
    lui $at, %hi(selectableTargets)
    sh $v0, %lo(selectableTargets)($at)
.L800E68FC:
    jr $ra
     nop

# @routine battle 800E6904 MoveToNextTarget
# WHAT IT DOES: Moves the pointer on to the next unit it can stand on.
# HOW: Goes round the four places of the party or the eight of the enemies, twenty steps at most. When it
#      may point at anyone it starts on its own side and changes sides when nobody is there.
# Entry: how the pointer stands. Exit: chosenTarget to pointedActor.
.section .text.MoveToNextTarget, "ax", @progbits
.globl MoveToNextTarget
MoveToNextTarget:
    lui $v1, %hi(selectableTargets)
    lhu $v1, %lo(selectableTargets)($v1)
    nop
    andi $a1, $v1, 0xFFFF
    beq $a1, $zero, .L800E6B38
     ori $v0, $zero, 0x1
    andi $a0, $a0, 0x3
    beq $a0, $v0, .L800E6A54
     slti $v0, $a0, 0x2
    beq $v0, $zero, .L800E6940
     nop
    beq $a0, $zero, .L800E6954
     nop
    j .L800E6B1C
     nop
.L800E6940:
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L800E6AAC
     andi $v0, $a1, 0xFFF0
    j .L800E6B1C
     nop
.L800E6954:
    lui $v0, %hi(chosenTarget)
    lbu $v0, %lo(chosenTarget)($v0)
    nop
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L800E69C4
     andi $v0, $v1, 0xF
    beq $v0, $zero, .L800E69C8
     addu $v1, $zero, $zero
.L800E6974:
    addu $v1, $zero, $zero
    lui $a0, %hi(selectableTargets)
    lhu $a0, %lo(selectableTargets)($a0)
.L800E6980:
    lui $v0, %hi(chosenTarget)
    lbu $v0, %lo(chosenTarget)($v0)
    nop
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x3
    lui $at, %hi(chosenTarget)
    sb $v0, %lo(chosenTarget)($at)
    srav $v0, $a0, $v0
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800E6B1C
     nop
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L800E6B1C
     nop
    j .L800E6980
     nop
.L800E69C4:
    addu $v1, $zero, $zero
.L800E69C8:
    ori $a2, $zero, 0x4
    lui $a1, %hi(selectableTargets)
    lhu $a1, %lo(selectableTargets)($a1)
.L800E69D4:
    lui $v0, %hi(chosenTarget)
    lbu $v0, %lo(chosenTarget)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(chosenTarget)
    sb $v0, %lo(chosenTarget)($at)
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0xC
    bne $v0, $zero, .L800E6A04
     nop
    lui $at, %hi(chosenTarget)
    sb $a2, %lo(chosenTarget)($at)
.L800E6A04:
    lui $a0, %hi(chosenTarget)
    lbu $a0, %lo(chosenTarget)($a0)
    nop
    srav $v0, $a1, $a0
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800E6B1C
     nop
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x14
    bne $v0, $zero, .L800E69D4
     nop
    lui $v0, %hi(selectableTargets)
    lhu $v0, %lo(selectableTargets)($v0)
    nop
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800E6974
     nop
    j .L800E6B1C
     nop
.L800E6A54:
    andi $v0, $v1, 0xF
    beq $v0, $zero, .L800E6B1C
     nop
    addu $v1, $zero, $zero
    addu $a0, $a1, $zero
.L800E6A68:
    lui $v0, %hi(chosenTarget)
    lbu $v0, %lo(chosenTarget)($v0)
    nop
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x3
    lui $at, %hi(chosenTarget)
    sb $v0, %lo(chosenTarget)($at)
    srav $v0, $a0, $v0
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800E6B1C
     nop
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L800E6B1C
     nop
    j .L800E6A68
     nop
.L800E6AAC:
    beq $v0, $zero, .L800E6B1C
     nop
    addu $v1, $zero, $zero
    ori $a2, $zero, 0x4
    addu $a0, $a1, $zero
.L800E6AC0:
    lui $v0, %hi(chosenTarget)
    lbu $v0, %lo(chosenTarget)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(chosenTarget)
    sb $v0, %lo(chosenTarget)($at)
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0xC
    bne $v0, $zero, .L800E6AF0
     nop
    lui $at, %hi(chosenTarget)
    sb $a2, %lo(chosenTarget)($at)
.L800E6AF0:
    lui $v0, %hi(chosenTarget)
    lbu $v0, %lo(chosenTarget)($v0)
    nop
    srav $v0, $a0, $v0
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800E6B1C
     nop
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x14
    bne $v0, $zero, .L800E6AC0
     nop
.L800E6B1C:
    lui $v0, %hi(chosenTarget)
    lbu $v0, %lo(chosenTarget)($v0)
    nop
    lui $at, %hi(chosenGroupTarget)
    sb $v0, %lo(chosenGroupTarget)($at)
    lui $at, %hi(pointedActor)
    sb $v0, %lo(pointedActor)($at)
.L800E6B38:
    jr $ra
     nop

# @routine battle 800E6B40 FindTargetGroup
# WHAT IT DOES: Finds the group in which the unit under the pointer stands.
# HOW: Looks through the three groups. When it is in none the last comparison leaves 0.
# Entry: nothing. Exit: the group.
.section .text.FindTargetGroup, "ax", @progbits
.globl FindTargetGroup
FindTargetGroup:
    addu $a1, $zero, $zero
    lui $a2, %hi(D_8016376E)
    addiu $a2, $a2, %lo(D_8016376E)
    ori $v0, $zero, 0x1
    lui $v1, %hi(chosenTarget)
    lbu $v1, %lo(chosenTarget)($v1)
    lui $a0, %hi(selectableTargets)
    lhu $a0, %lo(selectableTargets)($a0)
    sllv $v0, $v0, $v1
    and $v1, $v0, $a0
.L800E6B68:
    lhu $v0, 0x0($a2)
    nop
    and $v0, $v1, $v0
    bne $v0, $zero, .L800E6B8C
     addu $v0, $a1, $zero
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800E6B68
     addiu $a2, $a2, 0x2
.L800E6B8C:
    jr $ra
     nop

# @routine battle 800E6B94 StartTargetChoice
# WHAT IT DOES: Starts the choice of a target for the command that was picked.
# HOW: The command's flags say which side is meant, whether one or a group, and whether the pointer keeps to
#      its side. For a unit that fights for the other side, window 1 in state 2, the sides are changed over.
#      When the unit it would start on cannot be aimed at it moves on to the next.
# Entry: chosenTargetFlags holds the flags. Exit: the pointer's globals.
.section .text.StartTargetChoice, "ax", @progbits
.globl StartTargetChoice
StartTargetChoice:
    addiu $sp, $sp, -0x18
    ori $a0, $zero, 0x1
    sw $ra, 0x14($sp)
    jal GetBattleWindowState
     sw $s0, 0x10($sp)
    sll $v0, $v0, 16
    jal RefreshSelectableTargets
     sra $s0, $v0, 16
    lui $v1, %hi(chosenTargetFlags)
    lhu $v1, %lo(chosenTargetFlags)($v1)
    nop
    andi $v0, $v1, 0x4
    beq $v0, $zero, .L800E6C80
     andi $v0, $v1, 0x40
    bne $v0, $zero, .L800E6C70
     ori $v0, $zero, 0x4
    ori $v0, $zero, 0x2
    bne $s0, $v0, .L800E6C0C
     andi $v0, $v1, 0x2
    bne $v0, $zero, .L800E6C30
     ori $v0, $zero, 0x2
    lui $v1, %hi(commandMember)
    lbu $v1, %lo(commandMember)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(targetMode)
    sb $v0, %lo(targetMode)($at)
    lui $at, %hi(chosenTarget)
    sb $v1, %lo(chosenTarget)($at)
    j .L800E6C44
     nop
.L800E6C0C:
    beq $v0, $zero, .L800E6C2C
     ori $v0, $zero, 0x1
    lui $at, %hi(targetMode)
    sb $v0, %lo(targetMode)($at)
    lui $at, %hi(chosenTarget)
    sb $zero, %lo(chosenTarget)($at)
    j .L800E6C44
     nop
.L800E6C2C:
    ori $v0, $zero, 0x2
.L800E6C30:
    lui $at, %hi(targetMode)
    sb $v0, %lo(targetMode)($at)
    ori $v0, $zero, 0x4
    lui $at, %hi(chosenTarget)
    sb $v0, %lo(chosenTarget)($at)
.L800E6C44:
    jal FindTargetGroup
     nop
    lui $v1, %hi(targetMode)
    lbu $v1, %lo(targetMode)($v1)
    lui $at, %hi(chosenTargetGroup)
    sb $v0, %lo(chosenTargetGroup)($at)
    ori $v1, $v1, 0x4
    lui $at, %hi(targetMode)
    sb $v1, %lo(targetMode)($at)
    j .L800E6D58
     nop
.L800E6C70:
    lui $at, %hi(targetMode)
    sb $v0, %lo(targetMode)($at)
    j .L800E6D58
     nop
.L800E6C80:
    andi $v0, $v1, 0x2
    beq $v0, $zero, .L800E6CEC
     ori $v0, $zero, 0x2
    bne $s0, $v0, .L800E6CBC
     andi $v0, $v1, 0x10
    beq $v0, $zero, .L800E6CAC
     ori $v0, $zero, 0x2
    lui $at, %hi(targetMode)
    sb $v0, %lo(targetMode)($at)
    j .L800E6D4C
     ori $v0, $zero, 0x4
.L800E6CAC:
    lui $at, %hi(targetMode)
    sb $zero, %lo(targetMode)($at)
    j .L800E6D4C
     ori $v0, $zero, 0x4
.L800E6CBC:
    beq $v0, $zero, .L800E6CD4
     ori $v0, $zero, 0x1
    lui $at, %hi(targetMode)
    sb $v0, %lo(targetMode)($at)
    j .L800E6CDC
     nop
.L800E6CD4:
    lui $at, %hi(targetMode)
    sb $zero, %lo(targetMode)($at)
.L800E6CDC:
    lui $at, %hi(chosenTarget)
    sb $zero, %lo(chosenTarget)($at)
    j .L800E6D58
     nop
.L800E6CEC:
    bne $s0, $v0, .L800E6D24
     andi $v0, $v1, 0x10
    beq $v0, $zero, .L800E6D0C
     ori $v0, $zero, 0x1
    lui $at, %hi(targetMode)
    sb $v0, %lo(targetMode)($at)
    j .L800E6D14
     nop
.L800E6D0C:
    lui $at, %hi(targetMode)
    sb $zero, %lo(targetMode)($at)
.L800E6D14:
    lui $v0, %hi(commandMember)
    lbu $v0, %lo(commandMember)($v0)
    j .L800E6D4C
     nop
.L800E6D24:
    beq $v0, $zero, .L800E6D3C
     ori $v0, $zero, 0x2
    lui $at, %hi(targetMode)
    sb $v0, %lo(targetMode)($at)
    j .L800E6D44
     nop
.L800E6D3C:
    lui $at, %hi(targetMode)
    sb $zero, %lo(targetMode)($at)
.L800E6D44:
    lui $v0, %hi(manipulatedEnemy)
    lbu $v0, %lo(manipulatedEnemy)($v0)
.L800E6D4C:
    nop
    lui $at, %hi(chosenTarget)
    sb $v0, %lo(chosenTarget)($at)
.L800E6D58:
    lui $v0, %hi(selectableTargets)
    lhu $v0, %lo(selectableTargets)($v0)
    lui $v1, %hi(chosenTarget)
    lbu $v1, %lo(chosenTarget)($v1)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800E6D9C
     nop
    lui $a0, %hi(targetMode)
    lbu $a0, %lo(targetMode)($a0)
    jal MoveToNextTarget
     nop
    jal FindTargetGroup
     nop
    lui $at, %hi(chosenTargetGroup)
    sb $v0, %lo(chosenTargetGroup)($at)
.L800E6D9C:
    lui $v0, %hi(chosenTarget)
    lbu $v0, %lo(chosenTarget)($v0)
    nop
    lui $at, %hi(chosenGroupTarget)
    sb $v0, %lo(chosenGroupTarget)($at)
    lui $at, %hi(pointedActor)
    sb $v0, %lo(pointedActor)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800E6DCC FindTargetInDirection
# WHAT IT DOES: Finds the unit to which the pointer goes when a direction is pressed.
# HOW: Gathers the units on the allowed side that lie in that direction on the screen: for the four straight
#      ones within 45 degrees of it, for the slanting ones in that quarter. The nearest by the sum of both
#      distances wins.
# Entry: the unit it leaves, the side it keeps to, the direction from 0 for up, clockwise to 7. Exit: the unit.
.section .text.FindTargetInDirection, "ax", @progbits
.globl FindTargetInDirection
FindTargetInDirection:
    addiu $sp, $sp, -0x60
    sw $s1, 0x5C($sp)
    addu $s1, $a0, $zero
    addu $t6, $zero, $zero
    addu $t5, $zero, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    lui $v1, %hi(D_800A10E0)
    addiu $v1, $v1, %lo(D_800A10E0)
    sll $v0, $a2, 2
    addu $t7, $v0, $v1
    sll $v0, $a0, 3
    sw $s0, 0x58($sp)
    lui $at, %hi(actorScreenPlaces)
    addiu $at, $at, %lo(actorScreenPlaces)
    addu $at, $at, $v0
    lh $t4, 0x0($at)
    lui $at, %hi(D_801516FE)
    addiu $at, $at, %lo(D_801516FE)
    addu $at, $at, $v0
    lh $t3, 0x0($at)
    addu $t8, $t4, $zero
    addu $t9, $t3, $zero
    sll $v0, $t5, 16
.L800E6E3C:
    sra $v1, $v0, 16
    beq $v1, $a0, .L800E7090
     addiu $v0, $t5, 0x1
    ori $v0, $zero, 0x1
    bne $a1, $v0, .L800E6E64
     ori $v0, $zero, 0x2
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800E7090
     addiu $v0, $t5, 0x1
    ori $v0, $zero, 0x2
.L800E6E64:
    bne $a1, $v0, .L800E6E74
     slti $v0, $v1, 0x3
    bne $v0, $zero, .L800E7090
     addiu $v0, $t5, 0x1
.L800E6E74:
    lui $v0, %hi(selectableTargets)
    lhu $v0, %lo(selectableTargets)($v0)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800E7090
     addiu $v0, $t5, 0x1
    sll $v0, $v1, 3
    sltiu $v1, $a2, 0x8
    lui $at, %hi(actorScreenPlaces)
    addiu $at, $at, %lo(actorScreenPlaces)
    addu $at, $at, $v0
    lhu $t1, 0x0($at)
    lui $at, %hi(D_801516FE)
    addiu $at, $at, %lo(D_801516FE)
    addu $at, $at, $v0
    lhu $t2, 0x0($at)
    beq $v1, $zero, .L800E7068
     sll $v0, $t0, 16
    lw $v0, 0x0($t7)
    nop
    jr $v0
     nop
    sll $v0, $t1, 16
    sra $v0, $v0, 16
    subu $v0, $t4, $v0
    bgez $v0, .L800E6EE8
     nop
    subu $v0, $zero, $v0
.L800E6EE8:
    sll $v1, $t2, 16
    sra $a3, $v1, 16
    subu $v1, $t3, $a3
    bgez $v1, .L800E6F00
     nop
    subu $v1, $zero, $v1
.L800E6F00:
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800E7064
     addu $t0, $zero, $zero
    j .L800E7060
     slt $v0, $t3, $a3
    sll $v0, $t1, 16
    sra $v0, $v0, 16
    subu $v0, $t4, $v0
    bgez $v0, .L800E6F2C
     nop
    subu $v0, $zero, $v0
.L800E6F2C:
    sll $v1, $t2, 16
    sra $a3, $v1, 16
    subu $v1, $t3, $a3
    bgez $v1, .L800E6F44
     nop
    subu $v1, $zero, $v1
.L800E6F44:
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800E7064
     addu $t0, $zero, $zero
    j .L800E7060
     slt $v0, $a3, $t3
    sll $v0, $t1, 16
    sra $a3, $v0, 16
    subu $v1, $t4, $a3
    bgez $v1, .L800E6F70
     nop
    subu $v1, $zero, $v1
.L800E6F70:
    sll $v0, $t2, 16
    sra $v0, $v0, 16
    subu $v0, $t3, $v0
    bgez $v0, .L800E6F88
     nop
    subu $v0, $zero, $v0
.L800E6F88:
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800E7064
     addu $t0, $zero, $zero
    j .L800E7060
     slt $v0, $a3, $t4
    sll $v0, $t1, 16
    sra $a3, $v0, 16
    subu $v1, $t4, $a3
    bgez $v1, .L800E6FB4
     nop
    subu $v1, $zero, $v1
.L800E6FB4:
    sll $v0, $t2, 16
    sra $v0, $v0, 16
    subu $v0, $t3, $v0
    bgez $v0, .L800E6FCC
     nop
    subu $v0, $zero, $v0
.L800E6FCC:
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800E7064
     addu $t0, $zero, $zero
    j .L800E7060
     slt $v0, $t4, $a3
    sll $v0, $t2, 16
    sra $v0, $v0, 16
    slt $v0, $t3, $v0
    bne $v0, $zero, .L800E7064
     addu $t0, $zero, $zero
    sll $v0, $t1, 16
    sra $v0, $v0, 16
    j .L800E7060
     slt $v0, $v0, $t4
    addu $t0, $zero, $zero
    sll $v0, $t2, 16
    sra $v0, $v0, 16
    j .L800E704C
     slt $v0, $t3, $v0
    sll $v0, $t2, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $t3
    bne $v0, $zero, .L800E7064
     addu $t0, $zero, $zero
    sll $v0, $t1, 16
    sra $v0, $v0, 16
    j .L800E7060
     slt $v0, $v0, $t4
    addu $t0, $zero, $zero
    sll $v0, $t2, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $t3
.L800E704C:
    bne $v0, $zero, .L800E7068
     sll $v0, $t0, 16
    sll $v0, $t1, 16
    sra $v0, $v0, 16
    slt $v0, $t4, $v0
.L800E7060:
    xori $t0, $v0, 0x1
.L800E7064:
    sll $v0, $t0, 16
.L800E7068:
    beq $v0, $zero, .L800E7090
     addiu $v0, $t5, 0x1
    sll $v0, $t6, 16
    addiu $t6, $t6, 0x1
    sra $v0, $v0, 15
    addu $v0, $v0, $sp
    sh $t5, 0x0($v0)
    sh $t1, 0x18($v0)
    sh $t2, 0x30($v0)
    addiu $v0, $t5, 0x1
.L800E7090:
    addu $t5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L800E6E3C
     sll $v0, $t5, 16
    sll $v0, $t6, 16
    sra $v1, $v0, 16
    beq $v1, $zero, .L800E7158
     sll $v0, $s1, 16
    ori $a2, $zero, 0x7D00
    blez $v1, .L800E7154
     addu $t5, $zero, $zero
    sll $v0, $t8, 16
    sra $t1, $v0, 16
    sll $v0, $t9, 16
    sra $t0, $v0, 16
    addu $a3, $v1, $zero
    sll $v0, $t5, 16
.L800E70DC:
    sra $v0, $v0, 15
    addu $a0, $v0, $sp
    lh $v0, 0x18($a0)
    lh $v1, 0x30($a0)
    subu $v0, $t1, $v0
    bgez $v0, .L800E70FC
     nop
    subu $v0, $zero, $v0
.L800E70FC:
    subu $v1, $t0, $v1
    bgez $v1, .L800E710C
     nop
    subu $v1, $zero, $v1
.L800E710C:
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $a2, 16
    sra $v1, $v1, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800E713C
     addiu $v0, $t5, 0x1
    addu $a2, $a1, $zero
    lhu $s0, 0x0($a0)
.L800E713C:
    addu $t5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a3
    bne $v0, $zero, .L800E70DC
     sll $v0, $t5, 16
.L800E7154:
    sll $v0, $s0, 16
.L800E7158:
    sra $v0, $v0, 16
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine battle 800E7170 UpdateTargetChoice
# WHAT IT DOES: Moves the pointer for the buttons pressed while a target is chosen.
# HOW: On a whole group, left and right go from group to group. How the groups stand on the screen follows
#      from the formation: the enemies between two halves of the party, or the party between the enemies. A
#      single pointer goes to the next unit in the direction pressed. A pointer on a group steps through its
#      units, one in each picture. L1 and R1 change between one unit and its group where the command allows it.
# Entry: menu_pad_repeated holds the buttons. Exit: the pointer's globals.
.section .text.UpdateTargetChoice, "ax", @progbits
.globl UpdateTargetChoice
UpdateTargetChoice:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    lui $v1, %hi(targetMode)
    lbu $v1, %lo(targetMode)($v1)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    srl $s1, $v0, 12
    ori $v0, $zero, 0x5
    beq $v1, $v0, .L800E71B0
     sw $s0, 0x10($sp)
    ori $v0, $zero, 0x6
    beq $v1, $v0, .L800E73C0
     nop
    j .L800E762C
     nop
.L800E71B0:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0xA000
    beq $v0, $zero, .L800E762C
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    lui $v1, %hi(D_80163626)
    lbu $v1, %lo(D_80163626)($v1)
    ori $v0, $zero, 0x4
    beq $v1, $v0, .L800E7300
     slti $v0, $v1, 0x5
    beq $v0, $zero, .L800E71FC
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800E7208
     nop
    j .L800E7398
     nop
.L800E71FC:
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L800E7398
     nop
.L800E7208:
    lui $v1, %hi(chosenTargetFlags)
    lhu $v1, %lo(chosenTargetFlags)($v1)
    nop
    andi $v0, $v1, 0x10
    bne $v0, $zero, .L800E72DC
     andi $v0, $v1, 0x1
    beq $v0, $zero, .L800E762C
     nop
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L800E7290
     andi $v0, $v1, 0x8000
    lui $v0, %hi(chosenTargetGroup)
    lbu $v0, %lo(chosenTargetGroup)($v0)
    nop
    beq $v0, $zero, .L800E75A4
     nop
    lui $v1, %hi(selectableTargets)
    lhu $v1, %lo(selectableTargets)($v1)
    lui $v0, %hi(D_80163770)
    lhu $v0, %lo(D_80163770)($v0)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800E762C
     ori $v0, $zero, 0x6
    lui $at, %hi(targetMode)
    sb $v0, %lo(targetMode)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(chosenTargetGroup)
    sb $v0, %lo(chosenTargetGroup)($at)
    j .L800E762C
     nop
.L800E7290:
    beq $v0, $zero, .L800E762C
     nop
    lui $v0, %hi(chosenTargetGroup)
    lbu $v0, %lo(chosenTargetGroup)($v0)
    nop
    bne $v0, $zero, .L800E75D4
     nop
    lui $v1, %hi(selectableTargets)
    lhu $v1, %lo(selectableTargets)($v1)
    lui $v0, %hi(D_80163770)
    lhu $v0, %lo(D_80163770)($v0)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800E762C
     ori $v0, $zero, 0x1
    lui $at, %hi(chosenTargetGroup)
    sb $v0, %lo(chosenTargetGroup)($at)
    j .L800E7624
     ori $v0, $zero, 0x6
.L800E72DC:
    beq $v0, $zero, .L800E762C
     nop
    lui $v0, %hi(chosenTargetGroup)
    lbu $v0, %lo(chosenTargetGroup)($v0)
    nop
    beq $v0, $zero, .L800E75A4
     nop
    j .L800E75D4
     nop
.L800E7300:
    lui $v1, %hi(chosenTargetFlags)
    lhu $v1, %lo(chosenTargetFlags)($v1)
    nop
    andi $v0, $v1, 0x10
    bne $v0, $zero, .L800E762C
     andi $v0, $v1, 0x1
    beq $v0, $zero, .L800E762C
     nop
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800E7360
     andi $v0, $v1, 0x2000
    lui $v1, %hi(selectableTargets)
    lhu $v1, %lo(selectableTargets)($v1)
    lui $v0, %hi(D_8016376E)
    lhu $v0, %lo(D_8016376E)($v0)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800E762C
     ori $v0, $zero, 0x6
    j .L800E7470
     nop
.L800E7360:
    beq $v0, $zero, .L800E762C
     nop
    lui $v1, %hi(selectableTargets)
    lhu $v1, %lo(selectableTargets)($v1)
    lui $v0, %hi(D_80163772)
    lhu $v0, %lo(D_80163772)($v0)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800E762C
     ori $v0, $zero, 0x6
    lui $at, %hi(targetMode)
    sb $v0, %lo(targetMode)($at)
    j .L800E75C4
     ori $v0, $zero, 0x2
.L800E7398:
    lui $v1, %hi(chosenTargetFlags)
    lhu $v1, %lo(chosenTargetFlags)($v1)
    nop
    andi $v0, $v1, 0x10
    bne $v0, $zero, .L800E762C
     andi $v0, $v1, 0x1
    beq $v0, $zero, .L800E762C
     ori $v0, $zero, 0x6
    j .L800E7624
     nop
.L800E73C0:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0xA000
    beq $v0, $zero, .L800E762C
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    lui $v1, %hi(D_80163626)
    lbu $v1, %lo(D_80163626)($v1)
    ori $v0, $zero, 0x4
    beq $v1, $v0, .L800E74C0
     slti $v0, $v1, 0x5
    beq $v0, $zero, .L800E740C
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800E7418
     nop
    j .L800E7604
     nop
.L800E740C:
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L800E7604
     nop
.L800E7418:
    lui $v1, %hi(chosenTargetFlags)
    lhu $v1, %lo(chosenTargetFlags)($v1)
    nop
    andi $v0, $v1, 0x10
    bne $v0, $zero, .L800E762C
     andi $v0, $v1, 0x1
    beq $v0, $zero, .L800E762C
     nop
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L800E7488
     andi $v0, $v1, 0x8000
    lui $v1, %hi(selectableTargets)
    lhu $v1, %lo(selectableTargets)($v1)
    lui $v0, %hi(D_8016376E)
    lhu $v0, %lo(D_8016376E)($v0)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800E762C
     ori $v0, $zero, 0x5
.L800E7470:
    lui $at, %hi(targetMode)
    sb $v0, %lo(targetMode)($at)
    lui $at, %hi(chosenTargetGroup)
    sb $zero, %lo(chosenTargetGroup)($at)
    j .L800E762C
     nop
.L800E7488:
    beq $v0, $zero, .L800E762C
     nop
    lui $v1, %hi(selectableTargets)
    lhu $v1, %lo(selectableTargets)($v1)
    lui $v0, %hi(D_80163772)
    lhu $v0, %lo(D_80163772)($v0)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800E762C
     ori $v0, $zero, 0x5
    lui $at, %hi(targetMode)
    sb $v0, %lo(targetMode)($at)
    j .L800E75C4
     ori $v0, $zero, 0x2
.L800E74C0:
    lui $v1, %hi(chosenTargetFlags)
    lhu $v1, %lo(chosenTargetFlags)($v1)
    nop
    andi $v0, $v1, 0x10
    bne $v0, $zero, .L800E7588
     andi $v0, $v1, 0x1
    beq $v0, $zero, .L800E762C
     nop
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x8000
    beq $v0, $zero, .L800E753C
     andi $v0, $v1, 0x2000
    lui $v0, %hi(chosenTargetGroup)
    lbu $v0, %lo(chosenTargetGroup)($v0)
    nop
    beq $v0, $zero, .L800E75A4
     nop
    lui $v1, %hi(selectableTargets)
    lhu $v1, %lo(selectableTargets)($v1)
    lui $v0, %hi(D_80163770)
    lhu $v0, %lo(D_80163770)($v0)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800E762C
     ori $v0, $zero, 0x1
    lui $at, %hi(chosenTargetGroup)
    sb $v0, %lo(chosenTargetGroup)($at)
    j .L800E7624
     ori $v0, $zero, 0x5
.L800E753C:
    beq $v0, $zero, .L800E762C
     nop
    lui $v0, %hi(chosenTargetGroup)
    lbu $v0, %lo(chosenTargetGroup)($v0)
    nop
    bne $v0, $zero, .L800E75D4
     nop
    lui $v1, %hi(selectableTargets)
    lhu $v1, %lo(selectableTargets)($v1)
    lui $v0, %hi(D_80163770)
    lhu $v0, %lo(D_80163770)($v0)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800E762C
     ori $v0, $zero, 0x1
    lui $at, %hi(chosenTargetGroup)
    sb $v0, %lo(chosenTargetGroup)($at)
    j .L800E7624
     ori $v0, $zero, 0x5
.L800E7588:
    beq $v0, $zero, .L800E762C
     nop
    lui $v0, %hi(chosenTargetGroup)
    lbu $v0, %lo(chosenTargetGroup)($v0)
    nop
    bne $v0, $zero, .L800E75D4
     nop
.L800E75A4:
    lui $v1, %hi(selectableTargets)
    lhu $v1, %lo(selectableTargets)($v1)
    lui $v0, %hi(D_80163772)
    lhu $v0, %lo(D_80163772)($v0)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800E762C
     ori $v0, $zero, 0x2
.L800E75C4:
    lui $at, %hi(chosenTargetGroup)
    sb $v0, %lo(chosenTargetGroup)($at)
    j .L800E762C
     nop
.L800E75D4:
    lui $v1, %hi(selectableTargets)
    lhu $v1, %lo(selectableTargets)($v1)
    lui $v0, %hi(D_8016376E)
    lhu $v0, %lo(D_8016376E)($v0)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800E762C
     nop
    lui $at, %hi(chosenTargetGroup)
    sb $zero, %lo(chosenTargetGroup)($at)
    j .L800E762C
     nop
.L800E7604:
    lui $v1, %hi(chosenTargetFlags)
    lhu $v1, %lo(chosenTargetFlags)($v1)
    nop
    andi $v0, $v1, 0x10
    bne $v0, $zero, .L800E762C
     andi $v0, $v1, 0x1
    beq $v0, $zero, .L800E762C
     ori $v0, $zero, 0x5
.L800E7624:
    lui $at, %hi(targetMode)
    sb $v0, %lo(targetMode)($at)
.L800E762C:
    lui $v1, %hi(targetMode)
    lbu $v1, %lo(targetMode)($v1)
    nop
    sltiu $v0, $v1, 0x9
    beq $v0, $zero, .L800E7948
     sll $v0, $v1, 2
    lui $at, %hi(D_800A1100)
    addiu $at, $at, %lo(D_800A1100)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800E7660:
    lui $v0, %hi(selectableTargets)
    lhu $v0, %lo(selectableTargets)($v0)
    lui $v1, %hi(chosenTarget)
    lbu $v1, %lo(chosenTarget)($v1)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800E769C
     nop
    lui $a0, %hi(targetMode)
    lbu $a0, %lo(targetMode)($a0)
    jal MoveToNextTarget
     nop
    j .L800E774C
     nop
.L800E769C:
    beq $s1, $zero, .L800E774C
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    addiu $v1, $s1, -0x1
    sltiu $v0, $v1, 0xC
    beq $v0, $zero, .L800E7714
     sll $v0, $v1, 2
    lui $at, %hi(D_800A1128)
    addiu $at, $at, %lo(D_800A1128)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800E76D8:
    j .L800E7714
     addu $s0, $zero, $zero
.L800E76E0:
    j .L800E7714
     ori $s0, $zero, 0x4
.L800E76E8:
    j .L800E7714
     ori $s0, $zero, 0x2
.L800E76F0:
    j .L800E7714
     ori $s0, $zero, 0x6
.L800E76F8:
    j .L800E7714
     ori $s0, $zero, 0x1
.L800E7700:
    j .L800E7714
     ori $s0, $zero, 0x7
.L800E7708:
    j .L800E7714
     ori $s0, $zero, 0x3
.L800E7710:
    ori $s0, $zero, 0x5
.L800E7714:
    lui $v0, %hi(chosenTargetFlags)
    lhu $v0, %lo(chosenTargetFlags)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800E774C
     sll $a2, $s0, 16
    lui $a0, %hi(chosenTarget)
    lbu $a0, %lo(chosenTarget)($a0)
    lui $a1, %hi(targetMode)
    lbu $a1, %lo(targetMode)($a1)
    jal FindTargetInDirection
     sra $a2, $a2, 16
    lui $at, %hi(chosenTarget)
    sb $v0, %lo(chosenTarget)($at)
.L800E774C:
    lui $v0, %hi(chosenTarget)
    lbu $v0, %lo(chosenTarget)($v0)
    nop
    lui $at, %hi(pointedActor)
    sb $v0, %lo(pointedActor)($at)
    j .L800E7948
     nop
.L800E7768:
    lui $v0, %hi(selectableTargets)
    lhu $v0, %lo(selectableTargets)($v0)
    nop
    beq $v0, $zero, .L800E7948
     addu $a1, $zero, $zero
    lui $a3, 0xAAAA
    ori $a3, $a3, 0xAAAB
    addu $a2, $v0, $zero
.L800E7788:
    lui $v1, %hi(chosenGroupTarget)
    lbu $v1, %lo(chosenGroupTarget)($v1)
    nop
    addiu $v1, $v1, 0x1
    andi $v1, $v1, 0xFF
    multu $v1, $a3
    mfhi $t0
    srl $a0, $t0, 3
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v1, $v1, $v0
    lui $at, %hi(chosenGroupTarget)
    sb $v1, %lo(chosenGroupTarget)($at)
    srav $v0, $a2, $v1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800E7938
     addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x14
    beq $v0, $zero, .L800E7938
     nop
    j .L800E7788
     nop
.L800E77E4:
    lui $a1, %hi(D_80163626)
    addiu $a1, $a1, %lo(D_80163626)
    lbu $a0, 0x0($a1)
    lui $v1, %hi(selectableTargets)
    lhu $v1, %lo(selectableTargets)($v1)
    slti $v0, $a0, 0x8
    beq $v0, $zero, .L800E782C
     slti $v0, $a0, 0x3
    bne $v0, $zero, .L800E7830
     andi $v0, $v1, 0xF
    lui $v0, %hi(chosenTargetGroup)
    lbu $v0, %lo(chosenTargetGroup)($v0)
    nop
    sll $v0, $v0, 1
    addu $v0, $a1, $v0
    lhu $v0, 0x148($v0)
    nop
    and $v1, $v1, $v0
.L800E782C:
    andi $v0, $v1, 0xF
.L800E7830:
    beq $v0, $zero, .L800E7948
     addu $a1, $zero, $zero
    andi $a0, $v1, 0xFFFF
.L800E783C:
    lui $v0, %hi(chosenGroupTarget)
    lbu $v0, %lo(chosenGroupTarget)($v0)
    nop
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x3
    addu $v1, $v0, $zero
    lui $at, %hi(chosenGroupTarget)
    sb $v0, %lo(chosenGroupTarget)($at)
    srav $v0, $a0, $v1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800E7938
     addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x14
    beq $v0, $zero, .L800E7938
     nop
    j .L800E783C
     nop
.L800E7880:
    lui $a1, %hi(D_80163626)
    addiu $a1, $a1, %lo(D_80163626)
    lbu $a0, 0x0($a1)
    lui $v1, %hi(selectableTargets)
    lhu $v1, %lo(selectableTargets)($v1)
    slti $v0, $a0, 0x8
    beq $v0, $zero, .L800E78C8
     slti $v0, $a0, 0x3
    bne $v0, $zero, .L800E78C8
     nop
    lui $v0, %hi(chosenTargetGroup)
    lbu $v0, %lo(chosenTargetGroup)($v0)
    nop
    sll $v0, $v0, 1
    addu $v0, $a1, $v0
    lhu $v0, 0x148($v0)
    nop
    and $v1, $v1, $v0
.L800E78C8:
    andi $v1, $v1, 0xFFFF
    andi $v0, $v1, 0xFFF0
    beq $v0, $zero, .L800E7948
     addu $a1, $zero, $zero
    ori $a2, $zero, 0x4
    addu $a0, $v1, $zero
.L800E78E0:
    lui $v0, %hi(chosenGroupTarget)
    lbu $v0, %lo(chosenGroupTarget)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(chosenGroupTarget)
    sb $v0, %lo(chosenGroupTarget)($at)
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0xC
    bne $v0, $zero, .L800E7910
     nop
    lui $at, %hi(chosenGroupTarget)
    sb $a2, %lo(chosenGroupTarget)($at)
.L800E7910:
    lui $v1, %hi(chosenGroupTarget)
    lbu $v1, %lo(chosenGroupTarget)($v1)
    nop
    srav $v0, $a0, $v1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800E7938
     addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x14
    bne $v0, $zero, .L800E78E0
     nop
.L800E7938:
    lui $at, %hi(pointedActor)
    sb $v1, %lo(pointedActor)($at)
    jal FindTargetGroup
     nop
.L800E7948:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    nop
    andi $v0, $v0, 0xC
    beq $v0, $zero, .L800E7A20
     nop
    lui $v1, %hi(chosenTargetFlags)
    lhu $v1, %lo(chosenTargetFlags)($v1)
    nop
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L800E7A20
     andi $v0, $v1, 0x1
    beq $v0, $zero, .L800E7A20
     andi $v0, $v1, 0x40
    bne $v0, $zero, .L800E7A20
     nop
    jal SoundPlayBothSides
     ori $a0, $zero, 0x1
    lui $v1, %hi(targetMode)
    lbu $v1, %lo(targetMode)($v1)
    nop
    andi $v0, $v1, 0x4
    beq $v0, $zero, .L800E79D8
     ori $v0, $zero, 0x4
    lui $v0, %hi(chosenTargetFlags)
    lhu $v0, %lo(chosenTargetFlags)($v0)
    andi $v1, $v1, 0xFB
    lui $at, %hi(targetMode)
    sb $v1, %lo(targetMode)($at)
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L800E7A20
     nop
    lui $at, %hi(targetMode)
    sb $zero, %lo(targetMode)($at)
    j .L800E7A20
     nop
.L800E79D8:
    ori $v1, $v1, 0x4
    lui $at, %hi(targetMode)
    sb $v1, %lo(targetMode)($at)
    bne $v1, $v0, .L800E7A10
     nop
    lui $v0, %hi(pointedActor)
    lbu $v0, %lo(pointedActor)($v0)
    nop
    sltiu $v0, $v0, 0x4
    bne $v0, $zero, .L800E7A08
     ori $v0, $zero, 0x5
    ori $v0, $zero, 0x6
.L800E7A08:
    lui $at, %hi(targetMode)
    sb $v0, %lo(targetMode)($at)
.L800E7A10:
    jal FindTargetGroup
     nop
    lui $at, %hi(chosenTargetGroup)
    sb $v0, %lo(chosenTargetGroup)($at)
.L800E7A20:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table battle 800A1100 D_800A1100
.section .rodata.D_800A1100, "a", @progbits
.globl D_800A1100
D_800A1100:
    .word .L800E7660
    .word .L800E7660
    .word .L800E7660
    .word .L800E7948
    .word .L800E7768
    .word .L800E77E4
    .word .L800E7880
    .word .L800E7948
    .word .L800E7948

# @table battle 800A1128 D_800A1128
.section .rodata.D_800A1128, "a", @progbits
.globl D_800A1128
D_800A1128:
    .word .L800E76D8
    .word .L800E76E8
    .word .L800E76F8
    .word .L800E76E0
    .word .L800E7714
    .word .L800E7708
    .word .L800E7714
    .word .L800E76F0
    .word .L800E7700
    .word .L800E7714
    .word .L800E7714
    .word .L800E7710
