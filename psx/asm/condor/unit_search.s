# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800A1EEC FindFortUnitsAt
# WHAT IT DOES: Lists the units at a place and gives the nearest.
# HOW: Looks through the forty units of both sides and leaves out fallen ones. The distance is the smaller of the
#      two differences.
# Entry: the place. Exit: the nearest unit's slot or -1; found_fort_units and found_fort_unit_count hold the list, each with slot 1.
.section .text.FindFortUnitsAt, "ax", @progbits
.globl FindFortUnitsAt
FindFortUnitsAt:
    addiu $sp, $sp, -0x30
    lui $t1, %hi(fort_units)
    addiu $t1, $t1, %lo(fort_units)
    addiu $t8, $zero, -0x1
    ori $t3, $zero, 0x4000
    addu $t2, $zero, $zero
    sw $s0, 0x28($sp)
    lh $t7, 0x0($a0)
    lh $t5, 0x2($a0)
    addiu $t0, $t1, 0x4A
    lui $at, %hi(found_fort_unit_count)
    sh $zero, %lo(found_fort_unit_count)($at)
    addu $t6, $t7, $zero
    addiu $s0, $t7, 0xD
    addu $t4, $t5, $zero
    addiu $t9, $t5, 0xE
.L800A1F2C:
    lhu $v0, 0x0($t1)
    nop
    beq $v0, $zero, .L800A2030
     nop
    lbu $v0, -0x45($t0)
    nop
    bne $v0, $zero, .L800A2030
     addiu $v0, $t7, -0xD
    lh $v1, -0x2($t0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A2030
     addu $a0, $v1, $zero
    slt $v0, $v1, $s0
    beq $v0, $zero, .L800A2030
     addiu $v0, $t5, -0xA
    lh $v1, 0x0($t0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A2030
     addu $a3, $v1, $zero
    slt $v0, $v1, $t9
    beq $v0, $zero, .L800A2030
     subu $a1, $a0, $t6
    lui $v1, %hi(found_fort_unit_count)
    lh $v1, %lo(found_fort_unit_count)($v1)
    ori $v0, $zero, 0x1
    addiu $a0, $v1, 0x1
    sll $v1, $v1, 3
    lui $at, %hi(D_8012B760)
    addiu $at, $at, %lo(D_8012B760)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    sll $v0, $a1, 16
    lui $at, %hi(found_fort_units)
    addiu $at, $at, %lo(found_fort_units)
    addu $at, $at, $v1
    sw $t1, 0x0($at)
    lui $at, %hi(found_fort_unit_count)
    sh $a0, %lo(found_fort_unit_count)($at)
    bgez $v0, .L800A1FD8
     addu $a2, $a1, $zero
    subu $a2, $zero, $a1
.L800A1FD8:
    subu $v1, $a3, $t4
    sll $v0, $v1, 16
    bgez $v0, .L800A1FEC
     addu $a0, $v1, $zero
    subu $a0, $zero, $v1
.L800A1FEC:
    sll $v1, $a2, 16
    sra $v1, $v1, 16
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A2010
     sll $v1, $a2, 16
    addu $a2, $a0, $zero
    sll $v1, $a2, 16
.L800A2010:
    sra $v1, $v1, 16
    sll $v0, $t3, 16
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800A2030
     nop
    addu $t3, $a2, $zero
    addu $t8, $t2, $zero
.L800A2030:
    addiu $t0, $t0, 0x78
    addiu $v0, $t2, 0x1
    addu $t2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L800A1F2C
     addiu $t1, $t1, 0x78
    sll $v0, $t8, 16
    sra $v0, $v0, 16
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine condor 800A2068 FindFortUnitsNear
# WHAT IT DOES: Lists the units that overlap a unit and gives the nearest.
# HOW: Two units overlap when they are no further apart than half of both widths and the height of the lower one.
#      The unit itself and fallen ones are left out. The distance is the smaller of the two differences.
# Entry: the unit, the first slot, the slot after the last. Exit: the nearest unit's slot or -1; found_fort_units and
#      found_fort_unit_count hold the list.
.section .text.FindFortUnitsNear, "ax", @progbits
.globl FindFortUnitsNear
FindFortUnitsNear:
    addiu $sp, $sp, -0x8
    addu $t1, $a0, $zero
    lui $at, %hi(found_fort_unit_count)
    sh $zero, %lo(found_fort_unit_count)($at)
    ori $t3, $zero, 0x4000
    addiu $t4, $zero, -0x1
    sll $v1, $a1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $a0, %hi(fort_units)
    addiu $a0, $a0, %lo(fort_units)
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    slt $v1, $v1, $a2
    beq $v1, $zero, .L800A2238
     addu $t2, $v0, $a0
    addiu $t0, $t2, 0x4A
.L800A20B4:
    lhu $v0, 0x0($t2)
    nop
    beq $v0, $zero, .L800A221C
     addiu $v0, $a1, 0x1
    lh $a0, 0x0($t0)
    lh $v1, 0x4A($t1)
    nop
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A20F0
     nop
    lbu $v0, 0x23($t1)
    nop
    subu $v0, $v1, $v0
    j .L800A2100
     slt $v0, $a0, $v0
.L800A20F0:
    lbu $v0, -0x27($t0)
    nop
    subu $v0, $a0, $v0
    slt $v0, $v1, $v0
.L800A2100:
    bne $v0, $zero, .L800A221C
     addiu $v0, $a1, 0x1
    lbu $v0, -0x28($t0)
    lbu $v1, 0x22($t1)
    lh $a0, -0x2($t0)
    addu $v0, $v0, $v1
    lh $v1, 0x48($t1)
    sra $a3, $v0, 1
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A2134
     subu $v0, $v1, $a3
    j .L800A213C
     slt $v0, $a0, $v0
.L800A2134:
    subu $v0, $a0, $a3
    slt $v0, $v1, $v0
.L800A213C:
    bne $v0, $zero, .L800A2218
     nop
    beq $t2, $t1, .L800A221C
     addiu $v0, $a1, 0x1
    lbu $v0, -0x45($t0)
    nop
    bne $v0, $zero, .L800A221C
     addiu $v0, $a1, 0x1
    lui $v1, %hi(found_fort_unit_count)
    lh $v1, %lo(found_fort_unit_count)($v1)
    nop
    sll $v0, $v1, 3
    lui $at, %hi(found_fort_units)
    addiu $at, $at, %lo(found_fort_units)
    addu $at, $at, $v0
    sw $t2, 0x0($at)
    lui $at, %hi(D_8012B760)
    addiu $at, $at, %lo(D_8012B760)
    addu $at, $at, $v0
    sh $a1, 0x0($at)
    lhu $a0, -0x2($t0)
    lhu $v0, 0x48($t1)
    addiu $v1, $v1, 0x1
    lui $at, %hi(found_fort_unit_count)
    sh $v1, %lo(found_fort_unit_count)($at)
    subu $a0, $a0, $v0
    sll $v0, $a0, 16
    bgez $v0, .L800A21B4
     addu $a3, $a0, $zero
    subu $a3, $zero, $a0
.L800A21B4:
    lhu $v0, 0x0($t0)
    lhu $v1, 0x4A($t1)
    nop
    subu $v1, $v0, $v1
    sll $v0, $v1, 16
    bgez $v0, .L800A21D4
     addu $a0, $v1, $zero
    subu $a0, $zero, $v1
.L800A21D4:
    sll $v1, $a3, 16
    sra $v1, $v1, 16
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A21F8
     sll $v1, $a3, 16
    addu $a3, $a0, $zero
    sll $v1, $a3, 16
.L800A21F8:
    sra $v1, $v1, 16
    sll $v0, $t3, 16
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800A221C
     addiu $v0, $a1, 0x1
    addu $t3, $a3, $zero
    addu $t4, $a1, $zero
.L800A2218:
    addiu $v0, $a1, 0x1
.L800A221C:
    addu $a1, $v0, $zero
    addiu $t0, $t0, 0x78
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a2
    bne $v0, $zero, .L800A20B4
     addiu $t2, $t2, 0x78
.L800A2238:
    sll $v0, $t4, 16
    sra $v0, $v0, 16
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine condor 800A224C FindFortUnitsInArea
# WHAT IT DOES: Lists the units within the reach of a unit and gives the nearest.
# HOW: The unit's height is the reach up and down, both widths together the reach to the sides. Fallen units are left
#      out. The distance is the smaller of the two differences.
# Entry: the unit, the first slot, the slot after the last. Exit: the nearest unit's slot or -1; found_fort_units and
#      found_fort_unit_count hold the list.
.section .text.FindFortUnitsInArea, "ax", @progbits
.globl FindFortUnitsInArea
FindFortUnitsInArea:
    addiu $sp, $sp, -0x8
    addu $t1, $a0, $zero
    ori $t4, $zero, 0x4000
    sll $a0, $a1, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    addu $t2, $v0, $v1
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    slt $a0, $a0, $a2
    lui $at, %hi(found_fort_unit_count)
    sh $zero, %lo(found_fort_unit_count)($at)
    lbu $v0, 0x23($t1)
    beq $a0, $zero, .L800A2400
     addiu $t5, $zero, -0x1
    addu $t3, $v0, $zero
    addiu $t0, $t2, 0x4A
.L800A22A0:
    lhu $v0, 0x0($t2)
    nop
    beq $v0, $zero, .L800A23E4
     addiu $v0, $a1, 0x1
    lh $a0, 0x0($t0)
    lh $v1, 0x4A($t1)
    nop
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A22D0
     subu $v0, $v1, $t3
    j .L800A22D8
     slt $v0, $a0, $v0
.L800A22D0:
    subu $v0, $a0, $t3
    slt $v0, $v1, $v0
.L800A22D8:
    bne $v0, $zero, .L800A23E4
     addiu $v0, $a1, 0x1
    lbu $v1, -0x28($t0)
    lbu $v0, 0x22($t1)
    lh $a3, -0x2($t0)
    lh $a0, 0x48($t1)
    addu $v1, $v1, $v0
    slt $v0, $a3, $a0
    beq $v0, $zero, .L800A2308
     subu $v0, $a0, $v1
    j .L800A2310
     slt $v0, $a3, $v0
.L800A2308:
    subu $v0, $a3, $v1
    slt $v0, $a0, $v0
.L800A2310:
    bne $v0, $zero, .L800A23E4
     addiu $v0, $a1, 0x1
    lbu $v0, -0x45($t0)
    nop
    bne $v0, $zero, .L800A23E4
     addiu $v0, $a1, 0x1
    lui $v1, %hi(found_fort_unit_count)
    lh $v1, %lo(found_fort_unit_count)($v1)
    nop
    sll $v0, $v1, 3
    lui $at, %hi(found_fort_units)
    addiu $at, $at, %lo(found_fort_units)
    addu $at, $at, $v0
    sw $t2, 0x0($at)
    lui $at, %hi(D_8012B760)
    addiu $at, $at, %lo(D_8012B760)
    addu $at, $at, $v0
    sh $a1, 0x0($at)
    lhu $a0, -0x2($t0)
    lhu $v0, 0x48($t1)
    addiu $v1, $v1, 0x1
    lui $at, %hi(found_fort_unit_count)
    sh $v1, %lo(found_fort_unit_count)($at)
    subu $a0, $a0, $v0
    sll $v0, $a0, 16
    bgez $v0, .L800A2380
     addu $a3, $a0, $zero
    subu $a3, $zero, $a0
.L800A2380:
    lhu $v0, 0x0($t0)
    lhu $v1, 0x4A($t1)
    nop
    subu $v1, $v0, $v1
    sll $v0, $v1, 16
    bgez $v0, .L800A23A0
     addu $a0, $v1, $zero
    subu $a0, $zero, $v1
.L800A23A0:
    sll $v1, $a3, 16
    sra $v1, $v1, 16
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A23C4
     sll $v1, $a3, 16
    addu $a3, $a0, $zero
    sll $v1, $a3, 16
.L800A23C4:
    sra $v1, $v1, 16
    sll $v0, $t4, 16
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800A23E4
     addiu $v0, $a1, 0x1
    addu $t4, $a3, $zero
    addu $t5, $a1, $zero
.L800A23E4:
    addu $a1, $v0, $zero
    addiu $t0, $t0, 0x78
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a2
    bne $v0, $zero, .L800A22A0
     addiu $t2, $t2, 0x78
.L800A2400:
    sll $v0, $t5, 16
    sra $v0, $v0, 16
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine condor 800A2414 CountFortUnitsTouching
# WHAT IT DOES: Counts the units that stand in the way of a place for a new unit.
# HOW: The place is 28 wide and 22 high whatever the unit is. Fallen units count too.
# Entry: the unit that is placed, the first slot, the slot after the last. Exit: found_fort_unit_count is the number.
.section .text.CountFortUnitsTouching, "ax", @progbits
.globl CountFortUnitsTouching
CountFortUnitsTouching:
    addu $t3, $a0, $zero
    lui $at, %hi(found_fort_unit_count)
    sh $zero, %lo(found_fort_unit_count)($at)
    sll $v1, $a1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $a0, %hi(fort_units)
    addiu $a0, $a0, %lo(fort_units)
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    slt $v1, $v1, $a2
    beq $v1, $zero, .L800A2544
     addu $t2, $v0, $a0
    addiu $t1, $t2, 0x23
.L800A2454:
    lhu $v0, 0x0($t2)
    nop
    beq $v0, $zero, .L800A2524
     nop
    lbu $v0, -0x1($t1)
    lh $a0, 0x25($t1)
    lh $v1, 0x48($t3)
    addiu $v0, $v0, 0x1C
    sra $t0, $v0, 1
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A2494
     addu $a3, $zero, $zero
    subu $v0, $v1, $t0
    slt $v0, $a0, $v0
    j .L800A24A8
     xori $a3, $v0, 0x1
.L800A2494:
    subu $v0, $a0, $t0
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800A24AC
     addu $v0, $a3, $zero
    ori $a3, $zero, 0x1
.L800A24A8:
    addu $v0, $a3, $zero
.L800A24AC:
    beq $v0, $zero, .L800A2524
     nop
    lh $a0, 0x27($t1)
    lh $v1, 0x4A($t3)
    nop
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A24DC
     addu $a3, $zero, $zero
    addiu $v0, $v1, -0x16
    slt $v0, $a0, $v0
    j .L800A24F8
     xori $a3, $v0, 0x1
.L800A24DC:
    lbu $v0, 0x0($t1)
    nop
    subu $v0, $a0, $v0
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800A24FC
     addu $v0, $a3, $zero
    ori $a3, $zero, 0x1
.L800A24F8:
    addu $v0, $a3, $zero
.L800A24FC:
    beq $v0, $zero, .L800A2524
     nop
    beq $t2, $t3, .L800A2524
     nop
    lui $v0, %hi(found_fort_unit_count)
    lhu $v0, %lo(found_fort_unit_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(found_fort_unit_count)
    sh $v0, %lo(found_fort_unit_count)($at)
.L800A2524:
    addiu $t1, $t1, 0x78
    addiu $v0, $a1, 0x1
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a2
    bne $v0, $zero, .L800A2454
     addiu $t2, $t2, 0x78
.L800A2544:
    jr $ra
     nop

# @routine condor 800A254C TouchesFortUnit
# WHAT IT DOES: Tells whether a unit touches a certain other unit.
# HOW: The test of the search, for one slot.
# Entry: the unit, the other one's slot. Exit: that slot, or -1 when they do not touch.
.section .text.TouchesFortUnit, "ax", @progbits
.globl TouchesFortUnit
TouchesFortUnit:
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $v0, %hi(fort_units)
    addiu $v0, $v0, %lo(fort_units)
    addu $t1, $v1, $v0
    lhu $v0, 0x0($t1)
    nop
    beq $v0, $zero, .L800A2634
     addiu $t2, $zero, -0x1
    lbu $v0, 0x22($t1)
    lbu $v1, 0x22($a0)
    lh $a2, 0x48($t1)
    addu $v0, $v0, $v1
    lh $v1, 0x48($a0)
    sra $t0, $v0, 1
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A25B0
     addu $a3, $zero, $zero
    subu $v0, $v1, $t0
    slt $v0, $a2, $v0
    j .L800A25C4
     xori $a3, $v0, 0x1
.L800A25B0:
    subu $v0, $a2, $t0
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800A25C8
     addu $v0, $a3, $zero
    ori $a3, $zero, 0x1
.L800A25C4:
    addu $v0, $a3, $zero
.L800A25C8:
    beq $v0, $zero, .L800A2638
     sll $v0, $t2, 16
    lh $a2, 0x4A($t1)
    lh $v1, 0x4A($a0)
    nop
    slt $v0, $a2, $v1
    beq $v0, $zero, .L800A2600
     addu $a3, $zero, $zero
    lbu $v0, 0x23($a0)
    nop
    subu $v0, $v1, $v0
    slt $v0, $a2, $v0
    j .L800A261C
     xori $a3, $v0, 0x1
.L800A2600:
    lbu $v0, 0x23($t1)
    nop
    subu $v0, $a2, $v0
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800A2620
     addu $v0, $a3, $zero
    ori $a3, $zero, 0x1
.L800A261C:
    addu $v0, $a3, $zero
.L800A2620:
    beq $v0, $zero, .L800A2634
     nop
    beq $t1, $a0, .L800A2634
     nop
    addu $t2, $a1, $zero
.L800A2634:
    sll $v0, $t2, 16
.L800A2638:
    jr $ra
     sra $v0, $v0, 16
