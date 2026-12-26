# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800AF08C HurtFortUnit
# WHAT IT DOES: Takes the damage of a hit from a unit.
# HOW: The unit flinches and a number of damage rises from it. Without health it starts to fade and is no longer
#      counted, else the sound of a hit comes from its side.
# Entry: the unit, its damage in hitValue. Exit: nothing.
.section .text.HurtFortUnit, "ax", @progbits
.globl HurtFortUnit
HurtFortUnit:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lbu $s2, 0x2E($s1)
    ori $v0, $zero, 0x3
    jal StartFortAnimation
     sb $v0, 0x2A($s1)
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
.L800AF0BC:
    lui $at, %hi(damage_numbers)
    addiu $at, $at, %lo(damage_numbers)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800AF0EC
     addu $v0, $v1, $zero
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L800AF0BC
     addiu $a0, $a0, 0x8
    ori $v0, $zero, 0xFF
.L800AF0EC:
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800AF15C
     sll $v1, $a0, 3
    ori $v0, $zero, 0x1
    lui $at, %hi(damage_numbers)
    addiu $at, $at, %lo(damage_numbers)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8012C5FE)
    addiu $at, $at, %lo(D_8012C5FE)
    addu $at, $at, $v1
    sh $s2, 0x0($at)
    lhu $v0, 0x48($s1)
    nop
    lui $at, %hi(D_8012C600)
    addiu $at, $at, %lo(D_8012C600)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x4A($s1)
    nop
    lui $at, %hi(D_8012C602)
    addiu $at, $at, %lo(D_8012C602)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal SetDamageNumber
     addu $a1, $s2, $zero
.L800AF15C:
    lbu $s0, 0x10($s1)
    nop
    subu $v0, $s0, $s2
    bgez $v0, .L800AF174
     addu $s0, $v0, $zero
    addu $s0, $zero, $zero
.L800AF174:
    sb $s0, 0x10($s1)
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800AF198
     sll $v0, $s0, 16
    jal UpdateFortUnitHealth
     nop
    sll $v0, $s0, 16
.L800AF198:
    bne $v0, $zero, .L800AF20C
     ori $v0, $zero, 0x40
    lbu $v0, 0x5($s1)
    nop
    bne $v0, $zero, .L800AF25C
     ori $v1, $zero, 0xFF
    lhu $v0, 0x6($s1)
    nop
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L800AF1E4
     sb $v1, 0x5($s1)
    lui $v0, %hi(fort_ally_count)
    lw $v0, %lo(fort_ally_count)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(fort_ally_count)
    sw $v0, %lo(fort_ally_count)($at)
    j .L800AF1FC
     nop
.L800AF1E4:
    lui $v0, %hi(fort_enemy_count)
    lw $v0, %lo(fort_enemy_count)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(fort_enemy_count)
    sw $v0, %lo(fort_enemy_count)($at)
.L800AF1FC:
    jal UpdateFortUnitCounts
     nop
    j .L800AF25C
     nop
.L800AF20C:
    lhu $s0, 0x48($s1)
    ori $s1, $zero, 0x2A
    lui $at, %hi(sound_command)
    sh $s1, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     andi $s0, $s0, 0x1FF
    ori $v0, $zero, 0xE1
    lui $at, %hi(sound_command)
    sh $s1, %lo(sound_command)($at)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    srl $s0, $s0, 2
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
.L800AF25C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800AF278 HitFortEnemies
# WHAT IT DOES: Hits the enemies a shot or an explosion touches.
# HOW: In poses 4 and 5 it hits the first one and stops. In any other it goes through all and leaves out those that were
#      hit within the last 40 frames.
# Entry: the shot. Exit: 1 when it has hit in pose 4 or 5, else 0.
.section .text.HitFortEnemies, "ax", @progbits
.globl HitFortEnemies
HitFortEnemies:
    addiu $sp, $sp, -0x30
    sw $s0, 0x20($sp)
    addu $s0, $a0, $zero
    ori $a1, $zero, 0x14
    ori $a2, $zero, 0x28
    sw $ra, 0x2C($sp)
    sw $s2, 0x28($sp)
    jal FindFortUnitsNear
     sw $s1, 0x24($sp)
    lui $v0, %hi(found_fort_unit_count)
    lh $v0, %lo(found_fort_unit_count)($v0)
    nop
    beq $v0, $zero, .L800AF450
     nop
    blez $v0, .L800AF450
     addu $s1, $zero, $zero
    ori $s2, $zero, 0x28
    sll $v0, $s1, 16
.L800AF2C0:
    sra $v0, $v0, 13
    lbu $a0, 0x2B($s0)
    lui $at, %hi(found_fort_units)
    addiu $at, $at, %lo(found_fort_units)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    slti $v1, $a0, 0x6
    beq $v1, $zero, .L800AF384
     slti $v0, $a0, 0x4
    bne $v0, $zero, .L800AF384
     nop
    lhu $v0, 0x0($a1)
    lhu $v1, 0x1C($a1)
    ori $v0, $v0, 0x10
    bne $v1, $zero, .L800AF304
     sh $v0, 0x0($a1)
    sh $s2, 0x1C($a1)
.L800AF304:
    lui $v1, %hi(fort_damage_table_place)
    lhu $v1, %lo(fort_damage_table_place)($v1)
    lui $v0, 0x8018
    sh $zero, 0x18($a1)
    lbu $a0, 0x43($s0)
    addu $v1, $v1, $v0
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    lbu $a0, 0x43($a1)
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    lbu $v1, 0x0($v1)
    nop
    beq $v1, $zero, .L800AF36C
     nop
    lbu $v0, 0x12($s0)
    nop
    mult $v0, $v1
    mflo $v0
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    mfhi $v0
    j .L800AF370
     srl $v0, $v0, 5
.L800AF36C:
    addu $v0, $zero, $zero
.L800AF370:
    sb $v0, 0x2E($a1)
    jal HurtFortUnit
     addu $a0, $a1, $zero
    j .L800AF454
     ori $v0, $zero, 0x1
.L800AF384:
    lhu $v1, 0x0($a1)
    nop
    andi $v0, $v1, 0x10
    bne $v0, $zero, .L800AF430
     addiu $v0, $s1, 0x1
    lhu $v0, 0x1C($a1)
    nop
    bne $v0, $zero, .L800AF430
     addiu $v0, $s1, 0x1
    ori $v0, $v1, 0x10
    lui $v1, %hi(fort_damage_table_place)
    lhu $v1, %lo(fort_damage_table_place)($v1)
    sh $v0, 0x0($a1)
    lui $v0, 0x8018
    sh $s2, 0x1C($a1)
    sh $zero, 0x18($a1)
    lbu $a0, 0x43($s0)
    addu $v1, $v1, $v0
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    lbu $a0, 0x43($a1)
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    lbu $v1, 0x0($v1)
    nop
    beq $v1, $zero, .L800AF41C
     nop
    lbu $v0, 0x12($s0)
    nop
    mult $v0, $v1
    mflo $v0
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    mfhi $v0
    j .L800AF420
     srl $v0, $v0, 5
.L800AF41C:
    addu $v0, $zero, $zero
.L800AF420:
    sb $v0, 0x2E($a1)
    jal HurtFortUnit
     addu $a0, $a1, $zero
    addiu $v0, $s1, 0x1
.L800AF430:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    lui $v1, %hi(found_fort_unit_count)
    lh $v1, %lo(found_fort_unit_count)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800AF2C0
     sll $v0, $s1, 16
.L800AF450:
    addu $v0, $zero, $zero
.L800AF454:
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine condor 800AF470 HitFortAlly
# WHAT IT DOES: Hits the first of the player's units that a shot touches and that was not hit just now.
# HOW: Has the units in slots 0 to 19 that overlap the shot listed, and takes the first one without the flag of a
#      hit. That one gets the flag, a rest of 40 frames unless it has one already, no more waiting time, and the
#      damage of the shot.
# Entry: the shot. Exit: 1 when it has hit one, else 0.
.section .text.HitFortAlly, "ax", @progbits
.globl HitFortAlly
HitFortAlly:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    addu $a1, $zero, $zero
    sw $ra, 0x1C($sp)
    jal FindFortUnitsNear
     ori $a2, $zero, 0x14
    lui $v0, %hi(found_fort_unit_count)
    lh $v0, %lo(found_fort_unit_count)($v0)
    nop
    beq $v0, $zero, .L800AF590
     nop
    blez $v0, .L800AF590
     addu $a2, $zero, $zero
    sll $v0, $a2, 16
.L800AF4AC:
    sra $v0, $v0, 13
    lui $at, %hi(found_fort_units)
    addiu $at, $at, %lo(found_fort_units)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    nop
    lhu $a0, 0x0($a1)
    nop
    andi $v0, $a0, 0x10
    bne $v0, $zero, .L800AF570
     addiu $v0, $a2, 0x1
    lhu $v1, 0x1C($a1)
    ori $v0, $a0, 0x10
    bne $v1, $zero, .L800AF4F0
     sh $v0, 0x0($a1)
    ori $v0, $zero, 0x28
    sh $v0, 0x1C($a1)
.L800AF4F0:
    lui $v1, %hi(fort_damage_table_place)
    lhu $v1, %lo(fort_damage_table_place)($v1)
    lui $v0, 0x8018
    sh $zero, 0x18($a1)
    lbu $a0, 0x43($s0)
    addu $v1, $v1, $v0
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    lbu $a0, 0x43($a1)
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    lbu $v1, 0x0($v1)
    nop
    beq $v1, $zero, .L800AF558
     nop
    lbu $v0, 0x12($s0)
    nop
    mult $v0, $v1
    mflo $v0
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    mfhi $v0
    j .L800AF55C
     srl $v0, $v0, 5
.L800AF558:
    addu $v0, $zero, $zero
.L800AF55C:
    sb $v0, 0x2E($a1)
    jal HurtFortUnit
     addu $a0, $a1, $zero
    j .L800AF594
     ori $v0, $zero, 0x1
.L800AF570:
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    lui $v1, %hi(found_fort_unit_count)
    lh $v1, %lo(found_fort_unit_count)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800AF4AC
     sll $v0, $a2, 16
.L800AF590:
    addu $v0, $zero, $zero
.L800AF594:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
