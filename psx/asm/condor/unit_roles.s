# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800B4EFC FindFortEnemyTarget
# WHAT IT DOES: Chooses the own unit an enemy goes for.
# HOW: By the way the enemy attacks. Way 1 takes the first one in sight, 2 the one that has lost most health, 3 the same
#      among the units it is strong against. Way 4 keeps to its route and only meets what is in its way; as the last
#      enemy it changes to another route.
# Entry: the enemy. Exit: the slot, -1 for none.
.section .text.FindFortEnemyTarget, "ax", @progbits
.globl FindFortEnemyTarget
FindFortEnemyTarget:
    addiu $sp, $sp, -0xC0
    sw $s0, 0xB0($sp)
    addu $s0, $a0, $zero
    sw $ra, 0xB8($sp)
    sw $s1, 0xB4($sp)
    lbu $v1, 0x20($s0)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800B4F98
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L800B4F38
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B4F54
     addiu $t4, $zero, -0x1
    j .L800B5658
     nop
.L800B4F38:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800B5158
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L800B5528
     ori $v0, $zero, 0x1
    j .L800B5658
     addiu $t4, $zero, -0x1
.L800B4F54:
    lhu $v0, 0x3E($s0)
    nop
    bne $v0, $zero, .L800B5644
     nop
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    subu $v1, $s0, $v1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    sra $v0, $v0, 3
    j .L800B55CC
     addiu $v0, $v0, 0x14
.L800B4F98:
    lhu $v0, 0x3E($s0)
    nop
    bne $v0, $zero, .L800B5050
     nop
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    subu $v1, $s0, $v1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    sra $v0, $v0, 3
    addiu $v0, $v0, 0x14
    lbu $v1, 0x41($s0)
    andi $v0, $v0, 0x7
    sh $v0, 0x3E($s0)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800B5064
     addiu $t4, $zero, -0x1
    lhu $v0, 0x48($s0)
    addiu $a0, $sp, 0x10
    sh $v0, 0x58($sp)
    lbu $v0, 0x16($s0)
    lhu $v1, 0x4A($s0)
    sll $v0, $v0, 2
    subu $v1, $v1, $v0
    sh $v1, 0x5A($sp)
    lhu $v0, 0x4C($s0)
    addu $a1, $zero, $zero
    sh $v0, 0x5C($sp)
    lbu $v0, 0x16($s0)
    ori $a2, $zero, 0x14
    sll $v0, $v0, 4
    sb $v0, 0x33($sp)
    jal FindFortUnitsInArea
     sb $v0, 0x32($sp)
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800B5060
     addu $t4, $v1, $zero
    j .L800B5068
     sll $v0, $t4, 16
.L800B5050:
    lhu $v0, 0x3E($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x3E($s0)
.L800B5060:
    addiu $t4, $zero, -0x1
.L800B5064:
    sll $v0, $t4, 16
.L800B5068:
    sra $v0, $v0, 16
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L800B565C
     sll $v0, $t4, 16
    lui $v0, %hi(found_fort_unit_count)
    lh $v0, %lo(found_fort_unit_count)($v0)
    nop
    beq $v0, $zero, .L800B543C
     addiu $t5, $zero, -0x1
    lui $at, %hi(fort_hurt_unit_count)
    sh $zero, %lo(fort_hurt_unit_count)($at)
    addu $t3, $zero, $zero
    lui $t0, %hi(found_fort_units)
    addiu $t0, $t0, %lo(found_fort_units)
    blez $v0, .L800B5508
     addu $t2, $zero, $zero
    addu $t6, $v0, $zero
    addiu $a3, $t0, 0x4
.L800B50B0:
    lw $a1, 0x0($t0)
    nop
    lbu $v1, 0x11($a1)
    lbu $v0, 0x10($a1)
    nop
    subu $v1, $v1, $v0
    addu $a2, $v1, $zero
    beq $a2, $zero, .L800B5130
     addu $t1, $v1, $zero
    lui $v0, %hi(fort_hurt_unit_count)
    lh $v0, %lo(fort_hurt_unit_count)($v0)
    nop
    sll $a0, $v0, 3
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_hurt_unit_count)
    sh $v0, %lo(fort_hurt_unit_count)($at)
    sll $v0, $t3, 16
    sra $v0, $v0, 16
    lui $at, %hi(fort_hurt_units)
    addiu $at, $at, %lo(fort_hurt_units)
    addu $at, $at, $a0
    sw $a1, 0x0($at)
    lhu $v1, 0x0($a3)
    slt $v0, $a2, $v0
    lui $at, %hi(D_8012B864)
    addiu $at, $at, %lo(D_8012B864)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    bne $v0, $zero, .L800B5130
     nop
    addu $t3, $t1, $zero
    lhu $t5, 0x0($a3)
.L800B5130:
    addiu $a3, $a3, 0x8
    addiu $v0, $t2, 0x1
    addu $t2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $t6
    bne $v0, $zero, .L800B50B0
     addiu $t0, $t0, 0x8
    j .L800B550C
     addu $a0, $t5, $zero
.L800B5158:
    lhu $v0, 0x3E($s0)
    nop
    bne $v0, $zero, .L800B5210
     nop
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    subu $v1, $s0, $v1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    sra $v0, $v0, 3
    addiu $v0, $v0, 0x14
    lbu $v1, 0x41($s0)
    andi $v0, $v0, 0x7
    sh $v0, 0x3E($s0)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800B5224
     addiu $t4, $zero, -0x1
    lhu $v0, 0x48($s0)
    addiu $a0, $sp, 0x10
    sh $v0, 0x58($sp)
    lbu $v0, 0x16($s0)
    lhu $v1, 0x4A($s0)
    sll $v0, $v0, 2
    subu $v1, $v1, $v0
    sh $v1, 0x5A($sp)
    lhu $v0, 0x4C($s0)
    addu $a1, $zero, $zero
    sh $v0, 0x5C($sp)
    lbu $v0, 0x16($s0)
    ori $a2, $zero, 0x14
    sll $v0, $v0, 4
    sb $v0, 0x33($sp)
    jal FindFortUnitsInArea
     sb $v0, 0x32($sp)
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800B5220
     addu $t4, $v1, $zero
    j .L800B5228
     sll $v0, $t4, 16
.L800B5210:
    lhu $v0, 0x3E($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x3E($s0)
.L800B5220:
    addiu $t4, $zero, -0x1
.L800B5224:
    sll $v0, $t4, 16
.L800B5228:
    sra $v0, $v0, 16
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L800B565C
     sll $v0, $t4, 16
    lui $v0, %hi(found_fort_unit_count)
    lh $v0, %lo(found_fort_unit_count)($v0)
    nop
    bne $v0, $zero, .L800B5254
     addu $a0, $v0, $zero
    j .L800B5334
     addiu $a0, $zero, -0x1
.L800B5254:
    lui $a3, %hi(found_fort_units)
    addiu $a3, $a3, %lo(found_fort_units)
    lhu $v1, 0x6($s0)
    ori $v0, $zero, 0x12
    lui $at, %hi(fort_prey_count)
    sh $zero, %lo(fort_prey_count)($at)
    beq $v1, $v0, .L800B52A4
     addiu $t0, $zero, -0x1
    slti $v0, $v1, 0x13
    beq $v0, $zero, .L800B5290
     ori $v0, $zero, 0x11
    beq $v1, $v0, .L800B52A8
     ori $a1, $zero, 0x3
    j .L800B52A8
     addu $a1, $zero, $zero
.L800B5290:
    ori $v0, $zero, 0x13
    beq $v1, $v0, .L800B52A8
     ori $a1, $zero, 0x2
    j .L800B52A8
     addu $a1, $zero, $zero
.L800B52A4:
    ori $a1, $zero, 0x4
.L800B52A8:
    addu $v0, $a0, $zero
    blez $v0, .L800B5330
     addu $a2, $zero, $zero
    addu $t2, $a1, $zero
    addu $t1, $v0, $zero
.L800B52BC:
    lw $a0, 0x0($a3)
    nop
    lhu $v0, 0x6($a0)
    nop
    bne $v0, $t2, .L800B5314
     addiu $a3, $a3, 0x8
    lui $v1, %hi(fort_prey_count)
    lh $v1, %lo(fort_prey_count)($v1)
    nop
    addiu $v0, $v1, 0x1
    addu $t0, $v0, $zero
    sll $v1, $v1, 3
    lui $at, %hi(fort_prey)
    addiu $at, $at, %lo(fort_prey)
    addu $at, $at, $v1
    sw $a0, 0x0($at)
    lui $at, %hi(D_8012B968)
    addiu $at, $at, %lo(D_8012B968)
    addu $at, $at, $v1
    sh $a1, 0x0($at)
    lui $at, %hi(fort_prey_count)
    sh $t0, %lo(fort_prey_count)($at)
.L800B5314:
    addiu $v0, $a2, 0x1
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $t1
    bne $v0, $zero, .L800B52BC
     nop
.L800B5330:
    addu $a0, $t0, $zero
.L800B5334:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L800B5428
     nop
    lui $v0, %hi(fort_prey_count)
    lh $v0, %lo(fort_prey_count)($v0)
    nop
    beq $v0, $zero, .L800B543C
     addiu $t5, $zero, -0x1
    lui $at, %hi(fort_hurt_unit_count)
    sh $zero, %lo(fort_hurt_unit_count)($at)
    addu $t3, $zero, $zero
    lui $t0, %hi(fort_prey)
    addiu $t0, $t0, %lo(fort_prey)
    blez $v0, .L800B5508
     addu $t2, $zero, $zero
    addu $t6, $v0, $zero
    addiu $a3, $t0, 0x4
.L800B5380:
    lw $a1, 0x0($t0)
    nop
    lbu $v1, 0x11($a1)
    lbu $v0, 0x10($a1)
    nop
    subu $v1, $v1, $v0
    addu $a2, $v1, $zero
    beq $a2, $zero, .L800B5400
     addu $t1, $v1, $zero
    lui $v0, %hi(fort_hurt_unit_count)
    lh $v0, %lo(fort_hurt_unit_count)($v0)
    nop
    sll $a0, $v0, 3
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_hurt_unit_count)
    sh $v0, %lo(fort_hurt_unit_count)($at)
    sll $v0, $t3, 16
    sra $v0, $v0, 16
    lui $at, %hi(fort_hurt_units)
    addiu $at, $at, %lo(fort_hurt_units)
    addu $at, $at, $a0
    sw $a1, 0x0($at)
    lhu $v1, 0x0($a3)
    slt $v0, $a2, $v0
    lui $at, %hi(D_8012B864)
    addiu $at, $at, %lo(D_8012B864)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    bne $v0, $zero, .L800B5400
     nop
    addu $t3, $t1, $zero
    lhu $t5, 0x0($a3)
.L800B5400:
    addiu $a3, $a3, 0x8
    addiu $v0, $t2, 0x1
    addu $t2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $t6
    bne $v0, $zero, .L800B5380
     addiu $t0, $t0, 0x8
    j .L800B550C
     addu $a0, $t5, $zero
.L800B5428:
    lui $v0, %hi(found_fort_unit_count)
    lh $v0, %lo(found_fort_unit_count)($v0)
    nop
    bne $v0, $zero, .L800B5444
     addiu $t5, $zero, -0x1
.L800B543C:
    j .L800B550C
     addiu $a0, $zero, -0x1
.L800B5444:
    lui $at, %hi(fort_hurt_unit_count)
    sh $zero, %lo(fort_hurt_unit_count)($at)
    addu $t3, $zero, $zero
    lui $t0, %hi(found_fort_units)
    addiu $t0, $t0, %lo(found_fort_units)
    blez $v0, .L800B5508
     addu $t2, $zero, $zero
    addu $t6, $v0, $zero
    addiu $a3, $t0, 0x4
.L800B5468:
    lw $a1, 0x0($t0)
    nop
    lbu $v1, 0x11($a1)
    lbu $v0, 0x10($a1)
    nop
    subu $v1, $v1, $v0
    addu $a2, $v1, $zero
    beq $a2, $zero, .L800B54E8
     addu $t1, $v1, $zero
    lui $v0, %hi(fort_hurt_unit_count)
    lh $v0, %lo(fort_hurt_unit_count)($v0)
    nop
    sll $a0, $v0, 3
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_hurt_unit_count)
    sh $v0, %lo(fort_hurt_unit_count)($at)
    sll $v0, $t3, 16
    sra $v0, $v0, 16
    lui $at, %hi(fort_hurt_units)
    addiu $at, $at, %lo(fort_hurt_units)
    addu $at, $at, $a0
    sw $a1, 0x0($at)
    lhu $v1, 0x0($a3)
    slt $v0, $a2, $v0
    lui $at, %hi(D_8012B864)
    addiu $at, $at, %lo(D_8012B864)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    bne $v0, $zero, .L800B54E8
     nop
    addu $t3, $t1, $zero
    lhu $t5, 0x0($a3)
.L800B54E8:
    addiu $a3, $a3, 0x8
    addiu $v0, $t2, 0x1
    addu $t2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $t6
    bne $v0, $zero, .L800B5468
     addiu $t0, $t0, 0x8
.L800B5508:
    addu $a0, $t5, $zero
.L800B550C:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L800B565C
     sll $v0, $t4, 16
    j .L800B5658
     addu $t4, $a0, $zero
.L800B5528:
    lui $v1, %hi(fort_enemy_count)
    lw $v1, %lo(fort_enemy_count)($v1)
    nop
    bne $v1, $v0, .L800B5588
     addu $a0, $s0, $zero
    ori $a0, $zero, 0xA02
    lhu $v1, 0x24($s0)
    ori $v0, $zero, 0x1
    sb $v0, 0x4($s0)
    sb $v0, 0x2($s0)
    ori $v0, $zero, 0xFF
    sb $v0, 0x40($s0)
    sb $v0, 0x41($s0)
    ori $v0, $zero, 0x6
    srl $v1, $v1, 8
    andi $v1, $v1, 0xF
    bne $v1, $v0, .L800B5574
     sb $zero, 0x20($s0)
    ori $a0, $zero, 0x202
.L800B5574:
    sh $a0, 0x24($s0)
    jal TakeNextFortRoutePoint
     addu $a0, $s0, $zero
    j .L800B5658
     addiu $t4, $zero, -0x1
.L800B5588:
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    subu $v1, $s0, $v1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    sra $s1, $v0, 3
    jal MeetFortOpponent
     addu $a1, $s1, $zero
    lhu $v0, 0x3E($s0)
    nop
    bne $v0, $zero, .L800B5644
     addiu $v0, $s1, 0x14
.L800B55CC:
    lbu $v1, 0x41($s0)
    andi $v0, $v0, 0x7
    sh $v0, 0x3E($s0)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800B5658
     addiu $t4, $zero, -0x1
    lhu $v0, 0x48($s0)
    addiu $a0, $sp, 0x10
    sh $v0, 0x58($sp)
    lbu $v0, 0x16($s0)
    lhu $v1, 0x4A($s0)
    sll $v0, $v0, 2
    subu $v1, $v1, $v0
    sh $v1, 0x5A($sp)
    lhu $v0, 0x4C($s0)
    addu $a1, $zero, $zero
    sh $v0, 0x5C($sp)
    lbu $v0, 0x16($s0)
    ori $a2, $zero, 0x14
    sll $v0, $v0, 4
    sb $v0, 0x33($sp)
    jal FindFortUnitsInArea
     sb $v0, 0x32($sp)
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800B5654
     addu $t4, $v1, $zero
    j .L800B565C
     sll $v0, $t4, 16
.L800B5644:
    lhu $v0, 0x3E($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x3E($s0)
.L800B5654:
    addiu $t4, $zero, -0x1
.L800B5658:
    sll $v0, $t4, 16
.L800B565C:
    sra $v0, $v0, 16
    lw $ra, 0xB8($sp)
    lw $s1, 0xB4($sp)
    lw $s0, 0xB0($sp)
    addiu $sp, $sp, 0xC0
    jr $ra
     nop

# @routine condor 800B5678 RunFortEnemy
# WHAT IT DOES: Lets an enemy act.
# HOW: It walks on its route and looks for an own unit to go for. When it goes along an edge or its target is gone it
#      goes back to the route. One that shoots tries that first. The battle is lost when it stands on one of the four
#      pieces of ground at the fort.
# Entry: the enemy. Exit: 0.
.section .text.RunFortEnemy, "ax", @progbits
.globl RunFortEnemy
RunFortEnemy:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lhu $v1, 0x6($s0)
    ori $v0, $zero, 0x13
    bne $v1, $v0, .L800B56BC
     addu $s2, $zero, $zero
    jal TryFortArrow
     nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800B5A34
     addu $v0, $zero, $zero
.L800B56BC:
    lbu $v1, 0x2($s0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B5720
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800B56E4
     nop
    beq $v1, $zero, .L800B5700
     ori $v0, $zero, 0x1
    j .L800B595C
     sll $v0, $s2, 16
.L800B56E4:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800B57F8
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800B5804
     sll $v0, $s2, 16
    j .L800B595C
     nop
.L800B5700:
    lbu $v1, 0x2A($s0)
    sb $v0, 0x2($s0)
    beq $v1, $zero, .L800B5958
     sb $v0, 0x4($s0)
    ori $s2, $zero, 0x1
    sb $zero, 0x2A($s0)
    j .L800B5958
     sb $zero, 0x4($s0)
.L800B5720:
    lhu $v0, 0x1E($s0)
    nop
    bne $v0, $zero, .L800B5740
     addiu $v1, $zero, -0x1
    jal FindFortEnemyTarget
     addu $a0, $s0, $zero
    j .L800B5750
     addu $v1, $v0, $zero
.L800B5740:
    lhu $v0, 0x1E($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x1E($s0)
.L800B5750:
    sll $v0, $v1, 16
    sra $a0, $v0, 16
    addiu $v0, $zero, -0x1
    bne $a0, $v0, .L800B578C
     ori $v0, $zero, 0x1
    lbu $v1, 0x2A($s0)
    nop
    beq $v1, $v0, .L800B5958
     ori $v1, $zero, 0x1
    addiu $s2, $s2, 0x1
    lbu $v0, 0x4($s0)
    sb $v1, 0x2A($s0)
    ori $v0, $v0, 0x1
    j .L800B5958
     sb $v0, 0x4($s0)
.L800B578C:
    lbu $v0, 0x4($s0)
    sb $v1, 0x40($s0)
    ori $v1, $zero, 0x3
    sb $v1, 0x2($s0)
    ori $v0, $v0, 0x2
    sb $v0, 0x4($s0)
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE908)
    addiu $at, $at, %lo(D_800BE908)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(fort_target)
    sh $v1, %lo(fort_target)($at)
    lui $at, %hi(D_800BE90A)
    addiu $at, $at, %lo(D_800BE90A)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8012C3AE)
    sh $v0, %lo(D_8012C3AE)($at)
    jal SendFortUnitToTarget
     addu $a0, $s0, $zero
    j .L800B595C
     sll $v0, $s2, 16
.L800B57F8:
    ori $v0, $zero, 0x2
    j .L800B5958
     sb $v0, 0x4($s0)
.L800B5804:
    lhu $v0, 0x0($s0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800B5850
     ori $v0, $zero, 0xFF
    lbu $v1, 0x40($s0)
    nop
    beq $v1, $v0, .L800B5958
     ori $v0, $zero, 0xFF
    lhu $v1, 0x1A($s0)
    lhu $a0, 0x24($s0)
    sb $v0, 0x40($s0)
    ori $v0, $zero, 0x1
    sb $v0, 0x2($s0)
    andi $v0, $a0, 0xFF
    beq $v0, $zero, .L800B5930
     sh $v1, 0x1E($s0)
    j .L800B592C
     addiu $v0, $a0, -0x1
.L800B5850:
    lbu $s1, 0x40($s0)
    addiu $v0, $zero, -0x1
    beq $s1, $v0, .L800B5900
     sll $v0, $s1, 4
    subu $v0, $v0, $s1
    sll $v1, $v0, 3
    lui $at, %hi(fort_units)
    addiu $at, $at, %lo(fort_units)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800B58CC
     ori $v0, $zero, 0x1
    lui $at, %hi(D_800BE908)
    addiu $at, $at, %lo(D_800BE908)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(fort_target)
    sh $v0, %lo(fort_target)($at)
    lui $at, %hi(D_800BE90A)
    addiu $at, $at, %lo(D_800BE90A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8012C3AE)
    sh $v0, %lo(D_8012C3AE)($at)
    jal SendFortUnitToTarget
     addu $a0, $s0, $zero
    j .L800B5904
     addu $v1, $s1, $zero
.L800B58CC:
    addiu $v1, $zero, -0x2
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0xFF
    sb $zero, 0x2($s0)
    sb $zero, 0x4($s0)
    sh $zero, 0x26($s0)
    sh $zero, 0x28($s0)
    sb $zero, 0x2D($s0)
    sb $zero, 0x2E($s0)
    sh $zero, 0x3E($s0)
    sb $v0, 0x41($s0)
    j .L800B5904
     sb $v0, 0x40($s0)
.L800B5900:
    addiu $v1, $zero, -0x1
.L800B5904:
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    addiu $v1, $zero, -0x2
    bne $v0, $v1, .L800B595C
     sll $v0, $s2, 16
    lhu $v1, 0x24($s0)
    nop
    andi $v0, $v1, 0xFF
    beq $v0, $zero, .L800B5930
     addiu $v0, $v1, -0x1
.L800B592C:
    sh $v0, 0x24($s0)
.L800B5930:
    jal TakeNextFortRoutePoint
     addu $a0, $s0, $zero
    lhu $v0, 0x28($s0)
    lh $v1, 0x4A($s0)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800B595C
     sll $v0, $s2, 16
    jal TakeNextFortRoutePoint
     addu $a0, $s0, $zero
.L800B5958:
    sll $v0, $s2, 16
.L800B595C:
    beq $v0, $zero, .L800B596C
     nop
    jal StartFortAnimation
     addu $a0, $s0, $zero
.L800B596C:
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    subu $v1, $s0, $v1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    lhu $v1, 0x26($s0)
    lhu $a0, 0x28($s0)
    nop
    or $v1, $v1, $a0
    beq $v1, $zero, .L800B59B4
     sra $s1, $v0, 3
    jal StepWalkingFortUnit
     addu $a0, $s0, $zero
.L800B59B4:
    lbu $v1, 0x13($s0)
    nop
    beq $v1, $zero, .L800B59E4
     addu $a0, $zero, $zero
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800B59E0
     slti $v0, $v1, 0x8
    beq $v0, $zero, .L800B59E4
     slti $v0, $v1, 0x5
    bne $v0, $zero, .L800B59E8
     addu $v0, $a0, $zero
.L800B59E0:
    ori $a0, $zero, 0x1
.L800B59E4:
    addu $v0, $a0, $zero
.L800B59E8:
    beq $v0, $zero, .L800B59F8
     addu $a0, $s0, $zero
    jal MeetFortOpponent
     addu $a1, $s1, $zero
.L800B59F8:
    lhu $v0, 0xA($s0)
    nop
    addiu $v0, $v0, -0xCC
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L800B5A34
     addu $v0, $zero, $zero
    lui $v0, %hi(fort_outcome)
    lh $v0, %lo(fort_outcome)($v0)
    nop
    bne $v0, $zero, .L800B5A34
     addu $v0, $zero, $zero
    ori $v0, $zero, 0x2
    lui $at, %hi(fort_outcome)
    sh $v0, %lo(fort_outcome)($at)
    addu $v0, $zero, $zero
.L800B5A34:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B5A50 RunFortShooter
# WHAT IT DOES: Lets a unit act that shoots from its place.
# HOW: It aims, fires and waits until its shot has landed, then loads again. The times between come from the kind.
# Entry: the unit. Exit: nothing.
.section .text.RunFortShooter, "ax", @progbits
.globl RunFortShooter
RunFortShooter:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    sw $ra, 0x18($sp)
    lbu $v1, 0x2($s0)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800B5ADC
     addu $s1, $zero, $zero
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800B5A90
     nop
    beq $v1, $zero, .L800B5AA4
     andi $v0, $s1, 0xFFFF
    j .L800B5BB4
     nop
.L800B5A90:
    ori $v0, $zero, 0x4
    beq $v1, $v0, .L800B5B7C
     andi $v0, $s1, 0xFFFF
    j .L800B5BB4
     nop
.L800B5AA4:
    lhu $v0, 0x3E($s0)
    nop
    beq $v0, $zero, .L800B5AC0
     ori $v1, $zero, 0x2
    lhu $v0, 0x3E($s0)
    j .L800B5BAC
     addiu $v0, $v0, -0x1
.L800B5AC0:
    ori $s1, $zero, 0x1
    lbu $v0, 0x4($s0)
    sb $v1, 0x2($s0)
    sb $v1, 0x2A($s0)
    ori $v0, $v0, 0x2
    j .L800B5BB0
     sb $v0, 0x4($s0)
.L800B5ADC:
    lbu $v1, 0x2C($s0)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800B5BB0
     nop
    lbu $v1, 0x2E($s0)
    nop
    bne $v1, $zero, .L800B5B28
     sll $v0, $v1, 4
    addu $a0, $s0, $zero
    jal CreateFortShot
     ori $a1, $zero, 0x18
    addu $a0, $v0, $zero
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L800B5BB4
     andi $v0, $s1, 0xFFFF
    j .L800B5BB4
     sb $a0, 0x2E($s0)
.L800B5B28:
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(fort_units)
    addiu $at, $at, %lo(fort_units)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800B5BB4
     andi $v0, $s1, 0xFFFF
    ori $s1, $zero, 0x1
    lbu $a0, 0x3C($s0)
    lbu $v1, 0x4($s0)
    ori $v0, $zero, 0x4
    sb $v0, 0x2($s0)
    ori $v0, $zero, 0x5
    sb $v0, 0x2A($s0)
    sb $zero, 0x2E($s0)
    andi $v1, $v1, 0xFD
    sh $a0, 0x3E($s0)
    j .L800B5BB0
     sb $v1, 0x4($s0)
.L800B5B7C:
    lhu $v0, 0x3E($s0)
    nop
    beq $v0, $zero, .L800B5B98
     nop
    lhu $v0, 0x3E($s0)
    j .L800B5BAC
     addiu $v0, $v0, -0x1
.L800B5B98:
    lbu $v0, 0x3D($s0)
    ori $s1, $zero, 0x1
    sb $zero, 0x2($s0)
    sb $zero, 0x2A($s0)
    sb $zero, 0x2E($s0)
.L800B5BAC:
    sh $v0, 0x3E($s0)
.L800B5BB0:
    andi $v0, $s1, 0xFFFF
.L800B5BB4:
    beq $v0, $zero, .L800B5BC4
     nop
    jal StartFortAnimation
     addu $a0, $s0, $zero
.L800B5BC4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B5BDC ChooseFortUnitAnimation
# WHAT IT DOES: Starts the animation that belongs to what a unit is doing, and keeps it after its target.
# HOW: Standing, walking, going after a unit, healing and going to heal each have one. It starts when the unit does not
#      show it yet.
# Entry: the unit. Exit: nothing.
.section .text.ChooseFortUnitAnimation, "ax", @progbits
.globl ChooseFortUnitAnimation
ChooseFortUnitAnimation:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lbu $v1, 0x2($s0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L800B5E0C
     addu $s1, $zero, $zero
    sll $v0, $v1, 2
    lui $at, %hi(D_800A0328)
    addiu $at, $at, %lo(D_800A0328)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B5C24:
    lbu $v0, 0x2A($s0)
    nop
    beq $v0, $zero, .L800B5E0C
     ori $v0, $zero, 0xFF
    addiu $s1, $s1, 0x1
    sb $zero, 0x2A($s0)
    sb $zero, 0x4($s0)
    sb $v0, 0x41($s0)
    sh $zero, 0x5A($s0)
    sh $zero, 0x58($s0)
    sh $zero, 0x28($s0)
    j .L800B5E0C
     sh $zero, 0x26($s0)
.L800B5C58:
    lbu $v1, 0x2A($s0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B5E0C
     ori $v1, $zero, 0x1
    addiu $s1, $s1, 0x1
    lbu $v0, 0x4($s0)
    sb $v1, 0x2A($s0)
    ori $v0, $v0, 0x1
    j .L800B5E0C
     sb $v0, 0x4($s0)
.L800B5C80:
    lbu $v1, 0x2A($s0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B5CA4
     ori $v1, $zero, 0x1
    addiu $s1, $s1, 0x1
    lbu $v0, 0x4($s0)
    sb $v1, 0x2A($s0)
    ori $v0, $v0, 0x1
    sb $v0, 0x4($s0)
.L800B5CA4:
    lbu $v1, 0x40($s0)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800B5E0C
     ori $v0, $zero, 0x3
    lbu $a0, 0x2($s0)
    nop
    beq $a0, $v0, .L800B5CCC
     ori $v0, $zero, 0x5
    bne $a0, $v0, .L800B5E10
     sll $v0, $s1, 16
.L800B5CCC:
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    lui $at, %hi(fort_units)
    addiu $at, $at, %lo(fort_units)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800B5D98
     ori $v0, $zero, 0x1
    j .L800B5DE0
     nop
.L800B5CFC:
    lbu $v1, 0x2A($s0)
    ori $v0, $zero, 0x6
    beq $v1, $v0, .L800B5E0C
     ori $v1, $zero, 0x6
    addiu $s1, $s1, 0x1
    lbu $v0, 0x4($s0)
    sb $v1, 0x2A($s0)
    ori $v0, $v0, 0x4
    j .L800B5E0C
     sb $v0, 0x4($s0)
.L800B5D24:
    lbu $v1, 0x2A($s0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B5D48
     ori $v1, $zero, 0x1
    addiu $s1, $s1, 0x1
    lbu $v0, 0x4($s0)
    sb $v1, 0x2A($s0)
    ori $v0, $v0, 0x1
    sb $v0, 0x4($s0)
.L800B5D48:
    lbu $v1, 0x40($s0)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800B5E0C
     ori $v0, $zero, 0x3
    lbu $a0, 0x2($s0)
    nop
    beq $a0, $v0, .L800B5D70
     ori $v0, $zero, 0x5
    bne $a0, $v0, .L800B5E10
     sll $v0, $s1, 16
.L800B5D70:
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    lui $at, %hi(fort_units)
    addiu $at, $at, %lo(fort_units)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800B5DE0
     ori $v0, $zero, 0x1
.L800B5D98:
    lui $at, %hi(D_800BE908)
    addiu $at, $at, %lo(D_800BE908)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(fort_target)
    sh $v0, %lo(fort_target)($at)
    lui $at, %hi(D_800BE90A)
    addiu $at, $at, %lo(D_800BE90A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8012C3AE)
    sh $v0, %lo(D_8012C3AE)($at)
    jal SendFortUnitToTarget
     addu $a0, $s0, $zero
    j .L800B5E10
     sll $v0, $s1, 16
.L800B5DE0:
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0xFF
    sb $zero, 0x2($s0)
    sb $zero, 0x4($s0)
    sh $zero, 0x26($s0)
    sh $zero, 0x28($s0)
    sb $zero, 0x2D($s0)
    sb $zero, 0x2E($s0)
    sh $zero, 0x3E($s0)
    sb $v0, 0x41($s0)
    sb $v0, 0x40($s0)
.L800B5E0C:
    sll $v0, $s1, 16
.L800B5E10:
    beq $v0, $zero, .L800B5E20
     nop
    jal StartFortAnimation
     addu $a0, $s0, $zero
.L800B5E20:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table condor 800A0328 D_800A0328
.section .rodata.D_800A0328, "a", @progbits
.globl D_800A0328
D_800A0328:
    .word .L800B5C24
    .word .L800B5C58
    .word .L800B5E0C
    .word .L800B5C80
    .word .L800B5CFC
    .word .L800B5D24

# @routine condor 800B5E38 RunFortFighter
# WHAT IT DOES: Lets a unit act that walks and fights.
# HOW: Its animation, then its step.
# Entry: the unit. Exit: nothing.
.section .text.RunFortFighter, "ax", @progbits
.globl RunFortFighter
RunFortFighter:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    jal ChooseFortUnitAnimation
     sw $s1, 0x14($sp)
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    subu $v1, $s0, $v1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    lhu $v1, 0x26($s0)
    lhu $a0, 0x28($s0)
    nop
    or $v1, $v1, $a0
    beq $v1, $zero, .L800B5E98
     sra $s1, $v0, 3
    jal StepWalkingFortUnit
     addu $a0, $s0, $zero
.L800B5E98:
    lbu $v1, 0x13($s0)
    nop
    beq $v1, $zero, .L800B5EC8
     addu $a0, $zero, $zero
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800B5EC4
     slti $v0, $v1, 0x8
    beq $v0, $zero, .L800B5EC8
     slti $v0, $v1, 0x5
    bne $v0, $zero, .L800B5ECC
     addu $v0, $a0, $zero
.L800B5EC4:
    ori $a0, $zero, 0x1
.L800B5EC8:
    addu $v0, $a0, $zero
.L800B5ECC:
    beq $v0, $zero, .L800B5EDC
     addu $a0, $s0, $zero
    jal MeetFortOpponent
     addu $a1, $s1, $zero
.L800B5EDC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B5EF4 ShootFortArrow
# WHAT IT DOES: Shoots at another unit.
# HOW: Makes the shot, turns the unit to its target and gives the shot the same way. The unit stands still.
# Entry: the unit and the slot of its target. Exit: 1, or 0 when there is no room for a shot.
.section .text.ShootFortArrow, "ax", @progbits
.globl ShootFortArrow
ShootFortArrow:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    ori $a1, $zero, 0x18
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    jal CreateFortShot
     sw $s1, 0x14($sp)
    addu $s3, $v0, $zero
    sll $v0, $s3, 16
    sra $v0, $v0, 16
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L800B61D0
     sll $v1, $s0, 4
    subu $v1, $v1, $s0
    sll $v1, $v1, 3
    lui $v0, %hi(fort_units)
    addiu $v0, $v0, %lo(fort_units)
    lh $a0, 0x48($s2)
    addu $v1, $v1, $v0
    sb $s3, 0x2E($s2)
    lh $v0, 0x48($v1)
    lh $a1, 0x4A($s2)
    lh $v1, 0x4A($v1)
    lui $at, %hi(fort_walk_rest_y)
    sw $zero, %lo(fort_walk_rest_y)($at)
    lui $at, %hi(fort_walk_rest_x)
    sw $zero, %lo(fort_walk_rest_x)($at)
    lui $at, %hi(fort_walk_goes_up)
    sw $zero, %lo(fort_walk_goes_up)($at)
    lui $at, %hi(fort_walk_goes_left)
    sw $zero, %lo(fort_walk_goes_left)($at)
    subu $a0, $v0, $a0
    lui $at, %hi(fort_walk_left_x)
    sw $a0, %lo(fort_walk_left_x)($at)
    bgez $a0, .L800B5FA8
     subu $v1, $v1, $a1
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_left)
    sw $v0, %lo(fort_walk_goes_left)($at)
    subu $v0, $zero, $a0
    lui $at, %hi(fort_walk_left_x)
    sw $v0, %lo(fort_walk_left_x)($at)
.L800B5FA8:
    lui $at, %hi(fort_walk_left_y)
    sw $v1, %lo(fort_walk_left_y)($at)
    bgez $v1, .L800B5FCC
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_up)
    sw $v0, %lo(fort_walk_goes_up)($at)
    subu $v0, $zero, $v1
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
.L800B5FCC:
    lui $a0, %hi(fort_walk_left_x)
    lw $a0, %lo(fort_walk_left_x)($a0)
    lui $v1, %hi(fort_walk_left_y)
    lw $v1, %lo(fort_walk_left_y)($v1)
    nop
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800B6064
     ori $v0, $zero, 0x100
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    sll $v0, $v1, 8
    bne $v0, $zero, .L800B6008
     nop
    j .L800B6034
     ori $v0, $zero, 0x1
.L800B6008:
    div $zero, $v0, $a0
    bne $a0, $zero, .L800B6018
     nop
    break 7
.L800B6018:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800B6030
     lui $at, 0x8000
    bne $v0, $at, .L800B6030
     nop
    break 6
.L800B6030:
    mflo $v0
.L800B6034:
    nop
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    bne $v0, $zero, .L800B60D4
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800B60D4
     nop
.L800B6064:
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    sll $v0, $a0, 8
    bne $v0, $zero, .L800B6080
     nop
    j .L800B60AC
     ori $v0, $zero, 0x1
.L800B6080:
    div $zero, $v0, $v1
    bne $v1, $zero, .L800B6090
     nop
    break 7
.L800B6090:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800B60A8
     lui $at, 0x8000
    bne $v0, $at, .L800B60A8
     nop
    break 6
.L800B60A8:
    mflo $v0
.L800B60AC:
    nop
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    bne $v0, $zero, .L800B60D4
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800B60D4:
    lui $v0, %hi(fort_walk_goes_left)
    lw $v0, %lo(fort_walk_goes_left)($v0)
    nop
    beq $v0, $zero, .L800B6100
     nop
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800B6100:
    lui $v0, %hi(fort_walk_goes_up)
    lw $v0, %lo(fort_walk_goes_up)($v0)
    nop
    beq $v0, $zero, .L800B612C
     addiu $a0, $s2, 0x58
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800B612C:
    lui $s0, %hi(fort_step_x)
    addiu $s0, $s0, %lo(fort_step_x)
    lhu $v0, 0x0($s0)
    lui $s1, %hi(fort_step_y)
    addiu $s1, $s1, %lo(fort_step_y)
    sh $v0, 0x58($s2)
    lhu $v0, 0x0($s1)
    jal GetFortStepAngle
     sh $v0, 0x5A($s2)
    sh $v0, 0x34($s2)
    sll $v0, $s3, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    lhu $v0, 0x0($s0)
    sll $v1, $v1, 3
    lui $at, %hi(D_800BE918)
    addiu $at, $at, %lo(D_800BE918)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $a0, 0x0($s1)
    ori $v0, $zero, 0x400
    lui $at, %hi(D_800BE920)
    addiu $at, $at, %lo(D_800BE920)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_800BE91A)
    addiu $at, $at, %lo(D_800BE91A)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    lhu $a0, 0x34($s2)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800BE922)
    addiu $at, $at, %lo(D_800BE922)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    sh $zero, 0x5A($s2)
    sh $zero, 0x58($s2)
    sh $zero, 0x28($s2)
    j .L800B61D4
     sh $zero, 0x26($s2)
.L800B61D0:
    addu $v0, $zero, $zero
.L800B61D4:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine condor 800B61F4 ShootAtFortTarget
# WHAT IT DOES: Shoots at the unit that was ordered as the target, if it is in reach.
# HOW: Lists the other side's units in a square round the shooter and looks for the target among them.
# Entry: the unit. Exit: 1 when it shot, else 0 and it tries again after its pause.
.section .text.ShootAtFortTarget, "ax", @progbits
.globl ShootAtFortTarget
ShootAtFortTarget:
    addiu $sp, $sp, -0x98
    sw $s0, 0x88($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x90($sp)
    sw $s1, 0x8C($sp)
    lhu $v0, 0x48($s0)
    nop
    sh $v0, 0x58($sp)
    lhu $v0, 0x4A($s0)
    nop
    sh $v0, 0x5A($sp)
    lhu $v0, 0x4C($s0)
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    sh $v0, 0x5C($sp)
    lbu $v0, 0x14($s0)
    subu $v1, $s0, $v1
    sb $v0, 0x33($sp)
    sb $v0, 0x32($sp)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    sra $v0, $v0, 3
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L800B62A0
     addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x14
    j .L800B62A8
     ori $a2, $zero, 0x28
.L800B6278:
    addu $a0, $s0, $zero
    sb $v0, 0x2A($a0)
    lbu $v0, 0x4($a0)
    lbu $v1, 0x3C($a0)
    ori $v0, $v0, 0x80
    sb $v0, 0x4($a0)
    jal StartFortAnimation
     sh $v1, 0x3E($a0)
    j .L800B6354
     ori $v0, $zero, 0x1
.L800B62A0:
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x14
.L800B62A8:
    jal FindFortUnitsInArea
     nop
    lui $v0, %hi(found_fort_unit_count)
    lh $v0, %lo(found_fort_unit_count)($v0)
    nop
    beq $v0, $zero, .L800B6348
     nop
    blez $v0, .L800B6348
     addu $s1, $zero, $zero
.L800B62CC:
    sll $a0, $s1, 16
    sra $a0, $a0, 13
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    lbu $a1, 0x40($s0)
    lui $at, %hi(found_fort_units)
    addiu $at, $at, %lo(found_fort_units)
    addu $at, $at, $a0
    lw $a0, 0x0($at)
    sll $v0, $a1, 4
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    bne $a0, $v0, .L800B6328
     addiu $v0, $s1, 0x1
    jal ShootFortArrow
     addu $a0, $s0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800B6278
     ori $v0, $zero, 0x2
    addiu $v0, $s1, 0x1
.L800B6328:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    lui $v1, %hi(found_fort_unit_count)
    lh $v1, %lo(found_fort_unit_count)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800B62CC
     nop
.L800B6348:
    lbu $v1, 0x3D($s0)
    addu $v0, $zero, $zero
    sh $v1, 0x3E($s0)
.L800B6354:
    lw $ra, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine condor 800B636C ShootAtFortUnitInReach
# WHAT IT DOES: Shoots at the first unit of the other side that is in reach.
# HOW: Lists them as the routine before does.
# Entry: the unit. Exit: 1 when it shot, else 0 and it tries again after its pause.
.section .text.ShootAtFortUnitInReach, "ax", @progbits
.globl ShootAtFortUnitInReach
ShootAtFortUnitInReach:
    addiu $sp, $sp, -0x98
    sw $s0, 0x88($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x90($sp)
    sw $s1, 0x8C($sp)
    lhu $v0, 0x48($s0)
    nop
    sh $v0, 0x58($sp)
    lhu $v0, 0x4A($s0)
    nop
    sh $v0, 0x5A($sp)
    lhu $v0, 0x4C($s0)
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    sh $v0, 0x5C($sp)
    lbu $v0, 0x14($s0)
    subu $v1, $s0, $v1
    sb $v0, 0x33($sp)
    sb $v0, 0x32($sp)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    sra $v0, $v0, 3
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L800B6418
     addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x14
    j .L800B6420
     ori $a2, $zero, 0x28
.L800B63F0:
    ori $v0, $zero, 0x2
    sb $v0, 0x2A($a0)
    lbu $v0, 0x4($a0)
    lbu $v1, 0x3C($a0)
    ori $v0, $v0, 0x80
    sb $v0, 0x4($a0)
    jal StartFortAnimation
     sh $v1, 0x3E($a0)
    j .L800B64D4
     ori $v0, $zero, 0x1
.L800B6418:
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x14
.L800B6420:
    jal FindFortUnitsInArea
     nop
    lui $v0, %hi(found_fort_unit_count)
    lh $v0, %lo(found_fort_unit_count)($v0)
    nop
    beq $v0, $zero, .L800B64C8
     nop
    blez $v0, .L800B64C8
     addu $s1, $zero, $zero
    addu $a0, $s0, $zero
    sll $v0, $s1, 16
.L800B644C:
    sra $v0, $v0, 13
    lui $at, %hi(found_fort_units)
    addiu $at, $at, %lo(found_fort_units)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lui $v0, %hi(fort_units)
    addiu $v0, $v0, %lo(fort_units)
    subu $v1, $v1, $v0
    sll $a1, $v1, 4
    addu $a1, $a1, $v1
    sll $v0, $a1, 8
    addu $a1, $a1, $v0
    sll $v0, $a1, 16
    addu $a1, $a1, $v0
    subu $a1, $zero, $a1
    jal ShootFortArrow
     sra $a1, $a1, 3
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800B63F0
     addu $a0, $s0, $zero
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    lui $v1, %hi(found_fort_unit_count)
    lh $v1, %lo(found_fort_unit_count)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800B644C
     sll $v0, $s1, 16
.L800B64C8:
    lbu $v1, 0x3D($s0)
    addu $v0, $zero, $zero
    sh $v1, 0x3E($s0)
.L800B64D4:
    lw $ra, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine condor 800B64EC TryFortArrow
# WHAT IT DOES: Lets a unit shoot that can also walk.
# HOW: After a shot it stands for its pause and turns to its way again. With a target it shoots only at that and walks to
#      it while it is too far away. Without one it shoots at anyone in reach, an own unit only while it stands.
# Entry: the unit. Exit: 1 while it is busy with a shot, else 0.
.section .text.TryFortArrow, "ax", @progbits
.globl TryFortArrow
TryFortArrow:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lbu $v1, 0x4($s0)
    nop
    andi $v0, $v1, 0x80
    beq $v0, $zero, .L800B654C
     addu $s1, $zero, $zero
    lhu $v0, 0x3E($s0)
    nop
    beq $v0, $zero, .L800B6538
     andi $v0, $v1, 0x7F
    lhu $v0, 0x3E($s0)
    nop
    addiu $v0, $v0, -0x1
    j .L800B6544
     sh $v0, 0x3E($s0)
.L800B6538:
    sb $v0, 0x4($s0)
    jal TurnFortUnitToGoal
     addu $a0, $s0, $zero
.L800B6544:
    j .L800B6668
     addiu $s1, $s1, 0x1
.L800B654C:
    lbu $v1, 0x40($s0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800B65DC
     nop
    lhu $v0, 0x3E($s0)
    nop
    bne $v0, $zero, .L800B65EC
     nop
    jal ShootAtFortTarget
     addu $a0, $s0, $zero
    sll $v0, $v0, 16
    bne $v0, $zero, .L800B6664
     nop
    lbu $v1, 0x40($s0)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE908)
    addiu $at, $at, %lo(D_800BE908)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lbu $v1, 0x40($s0)
    sh $v0, 0x26($s0)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE90A)
    addiu $at, $at, %lo(D_800BE90A)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a0, $s0, $zero
    jal TurnFortUnitToGoal
     sh $v0, 0x28($a0)
    j .L800B666C
     sll $v0, $s1, 16
.L800B65DC:
    lhu $v0, 0x3E($s0)
    nop
    beq $v0, $zero, .L800B6600
     nop
.L800B65EC:
    lhu $v0, 0x3E($s0)
    nop
    addiu $v0, $v0, -0x1
    j .L800B6668
     sh $v0, 0x3E($s0)
.L800B6600:
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    subu $v1, $s0, $v1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    sra $v0, $v0, 3
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L800B6648
     nop
    lbu $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L800B666C
     sll $v0, $s1, 16
.L800B6648:
    jal ShootAtFortUnitInReach
     addu $a0, $s0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x1
    bne $v0, $v1, .L800B666C
     sll $v0, $s1, 16
.L800B6664:
    ori $s1, $zero, 0x1
.L800B6668:
    sll $v0, $s1, 16
.L800B666C:
    sra $v0, $v0, 16
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B6688 RunFortArcher
# WHAT IT DOES: Lets a unit act that shoots and walks.
# HOW: It walks when it is not busy with a shot.
# Entry: the unit. Exit: nothing.
.section .text.RunFortArcher, "ax", @progbits
.globl RunFortArcher
RunFortArcher:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    jal TryFortArrow
     sw $s1, 0x14($sp)
    sll $v0, $v0, 16
    bne $v0, $zero, .L800B6740
     nop
    jal ChooseFortUnitAnimation
     addu $a0, $s0, $zero
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    subu $v1, $s0, $v1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    lhu $v1, 0x26($s0)
    lhu $a0, 0x28($s0)
    nop
    or $v1, $v1, $a0
    beq $v1, $zero, .L800B66FC
     sra $s1, $v0, 3
    jal StepWalkingFortUnit
     addu $a0, $s0, $zero
.L800B66FC:
    lbu $v1, 0x13($s0)
    nop
    beq $v1, $zero, .L800B672C
     addu $a0, $zero, $zero
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800B6728
     slti $v0, $v1, 0x8
    beq $v0, $zero, .L800B672C
     slti $v0, $v1, 0x5
    bne $v0, $zero, .L800B6730
     addu $v0, $a0, $zero
.L800B6728:
    ori $a0, $zero, 0x1
.L800B672C:
    addu $v0, $a0, $zero
.L800B6730:
    beq $v0, $zero, .L800B6740
     addu $a0, $s0, $zero
    jal MeetFortOpponent
     addu $a1, $s1, $zero
.L800B6740:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B6758 HealFortTarget
# WHAT IT DOES: Heals the unit that was ordered as the target.
# HOW: When the two touch, the healer stops, marks the other for the healing and waits for a time that depends on its
#      kind. It stops healing when the other has its full health or is gone.
# Entry: the healer. Exit: nothing.
.section .text.HealFortTarget, "ax", @progbits
.globl HealFortTarget
HealFortTarget:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x4($s0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800B68EC
     nop
    lbu $v0, 0x40($s0)
    nop
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $at, %hi(fort_units)
    addiu $at, $at, %lo(fort_units)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800B67C8
     addu $a0, $s0, $zero
    sb $zero, 0x4($s0)
    sh $zero, 0x5A($s0)
    sh $zero, 0x58($s0)
    sh $zero, 0x28($s0)
    sh $zero, 0x26($s0)
    lui $at, %hi(found_fort_unit_count)
    sh $zero, %lo(found_fort_unit_count)($at)
.L800B67C8:
    addu $a1, $zero, $zero
    jal FindFortUnitsNear
     ori $a2, $zero, 0x13
    lui $v0, %hi(found_fort_unit_count)
    lh $v0, %lo(found_fort_unit_count)($v0)
    nop
    beq $v0, $zero, .L800B68C0
     addu $a2, $zero, $zero
    blez $v0, .L800B68C0
     addu $a1, $zero, $zero
    lui $t0, %hi(fort_units)
    addiu $t0, $t0, %lo(fort_units)
    ori $a3, $zero, 0x4
    sll $v0, $a1, 16
.L800B6800:
    lbu $a0, 0x40($s0)
    sra $v0, $v0, 13
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    lui $at, %hi(found_fort_units)
    addiu $at, $at, %lo(found_fort_units)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    addu $v1, $v1, $t0
    bne $a0, $v1, .L800B68A0
     addiu $v0, $a1, 0x1
    lbu $v0, 0x4($s0)
    sb $a3, 0x2($s0)
    sh $zero, 0x5A($s0)
    sh $zero, 0x58($s0)
    sh $zero, 0x28($s0)
    sh $zero, 0x26($s0)
    andi $v0, $v0, 0xFE
    sb $v0, 0x4($s0)
    lbu $v0, 0x10($a0)
    lbu $v1, 0x11($a0)
    nop
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800B6898
     nop
    lhu $v0, 0x0($a0)
    nop
    ori $v0, $v0, 0x40
    sh $v0, 0x0($a0)
    lbu $v1, 0x3C($s0)
    lhu $v0, 0x1A($s0)
    nop
    mult $v1, $v0
    addiu $a2, $a2, 0x1
    mflo $v0
    j .L800B689C
     sh $v0, 0x18($s0)
.L800B6898:
    sb $zero, 0x4($s0)
.L800B689C:
    addiu $v0, $a1, 0x1
.L800B68A0:
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    lui $v1, %hi(found_fort_unit_count)
    lh $v1, %lo(found_fort_unit_count)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800B6800
     sll $v0, $a1, 16
.L800B68C0:
    sll $v0, $a2, 16
    bne $v0, $zero, .L800B68EC
     nop
    lbu $v0, 0x4($s0)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800B68EC
     addu $a0, $s0, $zero
    sb $zero, 0x4($a0)
    jal StartFortAnimation
     sb $zero, 0x2($a0)
.L800B68EC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine condor 800B6900 RunFortHealer
# WHAT IT DOES: Lets a healer act.
# HOW: The healing first, then its animation and its step.
# Entry: the unit. Exit: nothing.
.section .text.RunFortHealer, "ax", @progbits
.globl RunFortHealer
RunFortHealer:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    jal HealFortTarget
     sw $s1, 0x14($sp)
    jal ChooseFortUnitAnimation
     addu $a0, $s0, $zero
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    subu $v1, $s0, $v1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    lhu $v1, 0x26($s0)
    lhu $a0, 0x28($s0)
    nop
    or $v1, $v1, $a0
    beq $v1, $zero, .L800B6968
     sra $s1, $v0, 3
    jal StepWalkingFortUnit
     addu $a0, $s0, $zero
.L800B6968:
    lbu $v1, 0x13($s0)
    nop
    beq $v1, $zero, .L800B6998
     addu $a0, $zero, $zero
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800B6994
     slti $v0, $v1, 0x8
    beq $v0, $zero, .L800B6998
     slti $v0, $v1, 0x5
    bne $v0, $zero, .L800B699C
     addu $v0, $a0, $zero
.L800B6994:
    ori $a0, $zero, 0x1
.L800B6998:
    addu $v0, $a0, $zero
.L800B699C:
    beq $v0, $zero, .L800B69AC
     addu $a0, $s0, $zero
    jal MeetFortOpponent
     addu $a1, $s1, $zero
.L800B69AC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B69C4 RunFortWorker
# WHAT IT DOES: Lets a worker act.
# HOW: When it is told to drop its rock it goes through the animation for it and then makes a unit of kind 11, which
#      remembers who dropped it. Else it walks and fights as others do.
# Entry: the unit. Exit: nothing.
.section .text.RunFortWorker, "ax", @progbits
.globl RunFortWorker
RunFortWorker:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lbu $v1, 0x2($s0)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L800B6AAC
     ori $v0, $zero, 0x6
    lbu $v1, 0x2A($s0)
    nop
    beq $v1, $v0, .L800B6A08
     ori $v0, $zero, 0x6
    jal StartFortAnimation
     sb $v0, 0x2A($s0)
    j .L800B6B40
     nop
.L800B6A08:
    lbu $v1, 0x2C($s0)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800B6B40
     addu $a0, $s0, $zero
    jal StartFortAnimation
     sb $zero, 0x2A($s0)
    addu $a0, $s0, $zero
    ori $a1, $zero, 0xB
    jal CreateFortShot
     sb $zero, 0x2($s0)
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800B6B40
     ori $v0, $zero, 0x80
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    sh $v0, 0x24($s0)
    ori $v0, $zero, 0x180
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    subu $v1, $s0, $v1
    lui $at, %hi(D_800BE920)
    addiu $at, $at, %lo(D_800BE920)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    sra $v0, $v0, 3
    lui $at, %hi(D_800BE901)
    addiu $at, $at, %lo(D_800BE901)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L800B6B40
     nop
.L800B6AAC:
    jal ChooseFortUnitAnimation
     addu $a0, $s0, $zero
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    subu $v1, $s0, $v1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    lhu $v1, 0x26($s0)
    lhu $a0, 0x28($s0)
    nop
    or $v1, $v1, $a0
    beq $v1, $zero, .L800B6AFC
     sra $s1, $v0, 3
    jal StepWalkingFortUnit
     addu $a0, $s0, $zero
.L800B6AFC:
    lbu $v1, 0x13($s0)
    nop
    beq $v1, $zero, .L800B6B2C
     addu $a0, $zero, $zero
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800B6B28
     slti $v0, $v1, 0x8
    beq $v0, $zero, .L800B6B2C
     slti $v0, $v1, 0x5
    bne $v0, $zero, .L800B6B30
     addu $v0, $a0, $zero
.L800B6B28:
    ori $a0, $zero, 0x1
.L800B6B2C:
    addu $v0, $a0, $zero
.L800B6B30:
    beq $v0, $zero, .L800B6B40
     addu $a0, $s0, $zero
    jal MeetFortOpponent
     addu $a1, $s1, $zero
.L800B6B40:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
