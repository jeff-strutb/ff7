# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800B2CD8 CanFortUnitFight
# WHAT IT DOES: Tells whether a unit is one that fights man against man.
# HOW: By its role. A unit that stands and shoots does not.
# Entry: the unit. Exit: 1 or 0.
.section .text.CanFortUnitFight, "ax", @progbits
.globl CanFortUnitFight
CanFortUnitFight:
    lbu $v1, 0x13($a0)
    nop
    beq $v1, $zero, .L800B2D10
     addu $a0, $zero, $zero
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800B2D0C
     nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L800B2D10
     nop
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L800B2D10
     nop
.L800B2D0C:
    ori $a0, $zero, 0x1
.L800B2D10:
    jr $ra
     addu $v0, $a0, $zero

# @routine condor 800B2D18 ColourFadingFortUnit
# WHAT IT DOES: Darkens the model of the unit that fades.
# HOW: All corners of the shaded model get a red as bright as the time that is left, for the buffer that is filled now.
# Entry: the unit. Exit: nothing.
.section .text.ColourFadingFortUnit, "ax", @progbits
.globl ColourFadingFortUnit
ColourFadingFortUnit:
    addiu $sp, $sp, -0x8
    lui $a3, %hi(D_8012C36C)
    lh $a3, %lo(D_8012C36C)($a3)
    lui $a1, %hi(fort_shaded_lists)
    lw $a1, %lo(fort_shaded_lists)($a1)
    blez $a3, .L800B2E6C
     addu $a2, $zero, $zero
.L800B2D34:
    lui $v1, %hi(fort_draw_buffer)
    lw $v1, %lo(fort_draw_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lbu $v1, 0x5($a0)
    addu $v0, $v0, $a1
    sb $v1, 0x4($v0)
    lui $v1, %hi(fort_draw_buffer)
    lw $v1, %lo(fort_draw_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sb $zero, 0x5($v0)
    lui $v1, %hi(fort_draw_buffer)
    lw $v1, %lo(fort_draw_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sb $zero, 0x6($v0)
    lui $v1, %hi(fort_draw_buffer)
    lw $v1, %lo(fort_draw_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lbu $v1, 0x5($a0)
    addu $v0, $v0, $a1
    sb $v1, 0x10($v0)
    lui $v1, %hi(fort_draw_buffer)
    lw $v1, %lo(fort_draw_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sb $zero, 0x11($v0)
    lui $v1, %hi(fort_draw_buffer)
    lw $v1, %lo(fort_draw_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sb $zero, 0x12($v0)
    lui $v1, %hi(fort_draw_buffer)
    lw $v1, %lo(fort_draw_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lbu $v1, 0x5($a0)
    addu $v0, $v0, $a1
    sb $v1, 0x1C($v0)
    lui $v1, %hi(fort_draw_buffer)
    lw $v1, %lo(fort_draw_buffer)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sb $zero, 0x1D($v0)
    lui $v1, %hi(fort_draw_buffer)
    lw $v1, %lo(fort_draw_buffer)($v1)
    addiu $a2, $a2, 0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sb $zero, 0x1E($v0)
    slt $v0, $a2, $a3
    bne $v0, $zero, .L800B2D34
     addiu $a1, $a1, 0x68
.L800B2E6C:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine condor 800B2E78 AnimateFortUnits
# WHAT IT DOES: Moves the animation of all units on.
# HOW: Goes through the slots of both sides.
# Entry: nothing. Exit: nothing.
.section .text.AnimateFortUnits, "ax", @progbits
.globl AnimateFortUnits
AnimateFortUnits:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(fort_units)
    addiu $s0, $s0, %lo(fort_units)
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x18($sp)
.L800B2E94:
    lhu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L800B2EAC
     addiu $s1, $s1, 0x1
    jal AnimateFortUnit
     addu $a0, $s0, $zero
.L800B2EAC:
    slti $v0, $s1, 0x28
    bne $v0, $zero, .L800B2E94
     addiu $s0, $s0, 0x78
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B2ED0 UpdateFortUnits
# WHAT IT DOES: Moves all units on by one frame.
# HOW: One fallen unit fades at a time. The others count down to their next move, or fight when they have met an
#      opponent. The enemy that has come furthest gives the bar of the enemy's advance, and the sound of the warning ends
#      when it falls back. The own unit furthest down, with what it sees, says how far new units can be placed. When the
#      enemy's leader has faded the battle has its outcome.
# Entry: nothing. Exit: fort_enemy_advance and fort_place_limit.
.section .text.UpdateFortUnits, "ax", @progbits
.globl UpdateFortUnits
UpdateFortUnits:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    ori $s3, $zero, 0x400
    sw $s4, 0x20($sp)
    ori $s4, $zero, 0x1E0
    sw $s1, 0x14($sp)
    lui $s1, %hi(fort_units)
    addiu $s1, $s1, %lo(fort_units)
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s0, 0x10($sp)
    addiu $s0, $s1, 0x13
    sw $ra, 0x24($sp)
.L800B2F04:
    lhu $v0, 0x0($s1)
    nop
    beq $v0, $zero, .L800B31DC
     nop
    lbu $v0, -0xE($s0)
    nop
    bne $v0, $zero, .L800B2F50
     nop
    lhu $v0, 0x0($s1)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800B2F40
     nop
    jal CountFortUnitStun
     addu $a0, $s1, $zero
.L800B2F40:
    lbu $v0, -0xE($s0)
    nop
    beq $v0, $zero, .L800B307C
     nop
.L800B2F50:
    lui $v0, %hi(fort_unit_fading)
    lh $v0, %lo(fort_unit_fading)($v0)
    nop
    bne $v0, $zero, .L800B2FD4
     ori $v0, $zero, 0xFF
    lbu $v1, -0xE($s0)
    nop
    bne $v1, $v0, .L800B31DC
     ori $v0, $zero, 0x50
    lhu $v1, 0x35($s0)
    sb $v0, -0xE($s0)
    ori $v0, $zero, 0x2A
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x16
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    andi $v1, $v1, 0x1FF
    srl $v1, $v1, 2
    lui $at, %hi(sound_first_value)
    sw $v1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     addiu $s0, $s0, 0x78
    addu $a0, $s1, $zero
    jal SetFortShadedModel
     addu $a1, $zero, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_unit_fading)
    sh $v0, %lo(fort_unit_fading)($at)
    lui $at, %hi(fading_fort_unit)
    sh $s2, %lo(fading_fort_unit)($at)
    j .L800B31E4
     addiu $s2, $s2, 0x1
.L800B2FD4:
    lui $v0, %hi(fading_fort_unit)
    lh $v0, %lo(fading_fort_unit)($v0)
    nop
    bne $v0, $s2, .L800B31DC
     ori $v0, $zero, 0xFF
    lbu $v1, -0xE($s0)
    nop
    beq $v1, $v0, .L800B3074
     ori $v0, $zero, 0x3C
    lbu $v0, -0xE($s0)
    nop
    addiu $v0, $v0, 0xFE
    sb $v0, -0xE($s0)
    lbu $v0, -0xE($s0)
    nop
    bne $v0, $zero, .L800B3064
     addiu $v0, $zero, -0x1
    sb $zero, -0xE($s0)
    sh $zero, 0x0($s1)
    lhu $v1, -0xD($s0)
    lui $at, %hi(fading_fort_unit)
    sh $v0, %lo(fading_fort_unit)($at)
    ori $v0, $zero, 0x10
    lui $at, %hi(fort_unit_fading)
    sh $zero, %lo(fort_unit_fading)($at)
    bne $v1, $v0, .L800B31DC
     nop
    lui $v0, %hi(fort_outcome)
    lh $v0, %lo(fort_outcome)($v0)
    nop
    bne $v0, $zero, .L800B31DC
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_outcome)
    sh $v0, %lo(fort_outcome)($at)
    j .L800B31E0
     addiu $s0, $s0, 0x78
.L800B3064:
    jal ColourFadingFortUnit
     addu $a0, $s1, $zero
    j .L800B31E0
     addiu $s0, $s0, 0x78
.L800B3074:
    j .L800B31DC
     sb $v0, -0xE($s0)
.L800B307C:
    lhu $v0, -0xD($s0)
    nop
    sltiu $v0, $v0, 0x10
    bne $v0, $zero, .L800B30AC
     nop
    lh $v1, 0x37($s0)
    nop
    slt $v0, $s3, $v1
    bne $v0, $zero, .L800B30D4
     nop
    j .L800B30D4
     addu $s3, $v1, $zero
.L800B30AC:
    lbu $v0, 0x3($s0)
    lhu $v1, 0x37($s0)
    sll $v0, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slt $v0, $v1, $s4
    bne $v0, $zero, .L800B30D4
     nop
    addu $s4, $v1, $zero
.L800B30D4:
    lhu $v0, 0x0($s1)
    nop
    andi $v0, $v0, 0x4
    bne $v0, $zero, .L800B3164
     nop
    lui $v0, %hi(fort_cursor_mode)
    lw $v0, %lo(fort_cursor_mode)($v0)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800B31D4
     nop
    lui $v0, %hi(fort_paused)
    lh $v0, %lo(fort_paused)($v0)
    nop
    bne $v0, $zero, .L800B31D4
     nop
    lhu $v0, 0x5($s0)
    lui $v1, %hi(fort_speed)
    lhu $v1, %lo(fort_speed)($v1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x5($s0)
    lhu $v1, 0x5($s0)
    nop
    beq $v1, $zero, .L800B314C
     addu $a0, $s1, $zero
    ori $v0, $zero, 0xFEFF
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800B31D4
     nop
.L800B314C:
    lhu $v0, 0x7($s0)
    addu $a1, $s2, $zero
    jal MoveFortUnitOn
     sh $v0, 0x5($s0)
    j .L800B31D4
     nop
.L800B3164:
    lui $v0, %hi(fort_cursor_mode)
    lw $v0, %lo(fort_cursor_mode)($v0)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800B31D4
     nop
    lui $v0, %hi(fort_notice)
    lh $v0, %lo(fort_notice)($v0)
    nop
    bne $v0, $zero, .L800B31D4
     nop
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $zero, .L800B31C0
     addu $a0, $zero, $zero
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800B31BC
     slti $v0, $v1, 0x8
    beq $v0, $zero, .L800B31C0
     slti $v0, $v1, 0x5
    bne $v0, $zero, .L800B31C4
     addu $v0, $a0, $zero
.L800B31BC:
    ori $a0, $zero, 0x1
.L800B31C0:
    addu $v0, $a0, $zero
.L800B31C4:
    beq $v0, $zero, .L800B31D4
     addu $a0, $s1, $zero
    jal FightFortOpponent
     addu $a1, $s2, $zero
.L800B31D4:
    jal AnimateFortUnit
     addu $a0, $s1, $zero
.L800B31DC:
    addiu $s0, $s0, 0x78
.L800B31E0:
    addiu $s2, $s2, 0x1
.L800B31E4:
    slti $v0, $s2, 0x28
    bne $v0, $zero, .L800B2F04
     addiu $s1, $s1, 0x78
    lui $a0, %hi(fort_enemy_advance)
    lhu $a0, %lo(fort_enemy_advance)($a0)
    slti $v0, $s3, 0x1C1
    bne $v0, $zero, .L800B3228
     ori $v0, $zero, 0x60
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    addiu $v0, $s3, -0x1C0
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    ori $v0, $zero, 0x60
    subu $v0, $v0, $v1
.L800B3228:
    lui $at, %hi(fort_enemy_advance)
    sw $v0, %lo(fort_enemy_advance)($at)
    lui $v0, %hi(fort_enemy_advance)
    lw $v0, %lo(fort_enemy_advance)($v0)
    nop
    slti $v0, $v0, 0x58
    beq $v0, $zero, .L800B327C
     sll $v0, $a0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x58
    bne $v0, $zero, .L800B327C
     ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L800B327C:
    lui $at, %hi(fort_place_limit)
    sw $s4, %lo(fort_place_limit)($at)
    slti $v0, $s4, 0x3A0
    bne $v0, $zero, .L800B329C
     nop
    ori $v0, $zero, 0x3A0
    lui $at, %hi(fort_place_limit)
    sw $v0, %lo(fort_place_limit)($at)
.L800B329C:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine condor 800B32C0 CountFortUnitStun
# WHAT IT DOES: Counts down the time a unit cannot move after it was hit.
# HOW: When it is over the mark goes, and the unit walks again unless it is in a fight.
# Entry: the unit. Exit: nothing.
.section .text.CountFortUnitStun, "ax", @progbits
.globl CountFortUnitStun
CountFortUnitStun:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lhu $v0, 0x1C($a0)
    nop
    beq $v0, $zero, .L800B331C
     nop
    lhu $v0, 0x1C($a0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x1C($a0)
    lhu $v0, 0x1C($a0)
    nop
    bne $v0, $zero, .L800B331C
     nop
    lhu $v0, 0x0($a0)
    lbu $v1, 0x2A($a0)
    andi $v0, $v0, 0xEF
    sh $v0, 0x0($a0)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800B331C
     ori $v0, $zero, 0x1
    jal StartFortAnimation
     sb $v0, 0x2A($a0)
.L800B331C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine condor 800B332C HealFortUnit
# WHAT IT DOES: Gives a unit health back.
# HOW: The amount is one number of the data file for all units. It rises from the unit in the colour for healing, and the
#      sound for it plays. The health does not get above the full one.
# Entry: the unit. Exit: nothing.
.section .text.HealFortUnit, "ax", @progbits
.globl HealFortUnit
HealFortUnit:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lhu $v0, 0x0($s0)
    lui $s1, %hi(D_8018001C)
    lhu $s1, %lo(D_8018001C)($s1)
    andi $v0, $v0, 0xBF
    sh $v0, 0x0($s0)
.L800B335C:
    lui $at, %hi(damage_numbers)
    addiu $at, $at, %lo(damage_numbers)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800B338C
     addu $v0, $v1, $zero
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L800B335C
     addiu $a0, $a0, 0x8
    ori $v0, $zero, 0xFF
.L800B338C:
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800B33FC
     sll $v1, $a0, 3
    addiu $v0, $zero, -0x7FFF
    lui $at, %hi(damage_numbers)
    addiu $at, $at, %lo(damage_numbers)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8012C5FE)
    addiu $at, $at, %lo(D_8012C5FE)
    addu $at, $at, $v1
    sh $s1, 0x0($at)
    lhu $v0, 0x48($s0)
    sll $a1, $s1, 16
    lui $at, %hi(D_8012C600)
    addiu $at, $at, %lo(D_8012C600)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x4A($s0)
    nop
    lui $at, %hi(D_8012C602)
    addiu $at, $at, %lo(D_8012C602)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal SetDamageNumber
     sra $a1, $a1, 16
.L800B33FC:
    ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lbu $a0, 0x10($s0)
    lbu $v1, 0x11($s0)
    addu $v0, $a0, $s1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800B345C
     nop
    lhu $v0, 0x0($s0)
    lbu $a0, 0x11($s0)
    andi $v0, $v0, 0xBF
    sh $v0, 0x0($s0)
.L800B345C:
    sb $a0, 0x10($s0)
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800B347C
     nop
    jal UpdateFortUnitHealth
     nop
.L800B347C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B3494 MoveFortUnitOn
# WHAT IT DOES: Lets a unit make its next move.
# HOW: A unit that is being healed gets its health first and does nothing else, and neither does one that was just hit.
# Entry: the unit and its slot. Exit: nothing.
.section .text.MoveFortUnitOn, "ax", @progbits
.globl MoveFortUnitOn
MoveFortUnitOn:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lhu $s1, 0x0($s0)
    nop
    andi $v0, $s1, 0x40
    beq $v0, $zero, .L800B34C8
     addu $s2, $a1, $zero
    jal HealFortUnit
     nop
.L800B34C8:
    andi $v0, $s1, 0x50
    bne $v0, $zero, .L800B34DC
     addu $a0, $s0, $zero
    jal RunFortUnitRole
     addu $a1, $s2, $zero
.L800B34DC:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B34F8 FightFortOpponent
# WHAT IT DOES: Lets a unit fight with its opponent.
# HOW: While the two touch, the unit starts a blow when the other has none running, and goes through its steps while the
#      battle runs. When they no longer touch, the fight is over. An enemy then takes up its route one point earlier.
# Entry: the unit and its slot. Exit: nothing.
.section .text.FightFortOpponent, "ax", @progbits
.globl FightFortOpponent
FightFortOpponent:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x18($sp)
    lbu $a1, 0x41($s0)
    jal TouchesFortUnit
     nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L800B35E0
     ori $v0, $zero, 0x1
    lbu $v0, 0x2D($s0)
    nop
    bne $v0, $zero, .L800B358C
     sll $v0, $s1, 4
    subu $v0, $v0, $s1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE901)
    addiu $at, $at, %lo(D_800BE901)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE8ED)
    addiu $at, $at, %lo(D_800BE8ED)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800B362C
     ori $v0, $zero, 0x1
    j .L800B362C
     sb $v0, 0x2D($s0)
.L800B358C:
    lui $v0, %hi(fort_state)
    lw $v0, %lo(fort_state)($v0)
    nop
    bne $v0, $zero, .L800B362C
     sll $v0, $s1, 4
    subu $v0, $v0, $s1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE901)
    addiu $at, $at, %lo(D_800BE901)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal RunFortHit
     addu $a0, $s1, $zero
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800B362C
     ori $v0, $zero, 0x78
    sb $zero, 0x2D($s0)
    j .L800B362C
     sb $v0, 0x2E($s0)
.L800B35E0:
    lhu $v1, 0x6($s0)
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0xFF
    sb $v0, 0x41($s0)
    sb $zero, 0x2D($s0)
    sb $zero, 0x2E($s0)
    sltiu $v1, $v1, 0x10
    beq $v1, $zero, .L800B360C
     sb $zero, 0x2F($s0)
    j .L800B362C
     sh $zero, 0x34($s0)
.L800B360C:
    lhu $v1, 0x24($s0)
    nop
    andi $v0, $v1, 0xFF
    beq $v0, $zero, .L800B3624
     addiu $v0, $v1, -0x1
    sh $v0, 0x24($s0)
.L800B3624:
    jal TakeNextFortRoutePoint
     addu $a0, $s0, $zero
.L800B362C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B3644 AnimateFortUnit
# WHAT IT DOES: Moves the animation of a unit on by one frame.
# HOW: When the time of a pose is over the next word of the animation is taken. A word with bit 7 has no pose: it lets a
#      value swing up and down between 0 and 511 in steps of 16, with bit 9 for the way down.
# Entry: the unit. Exit: nothing. The turn it is drawn with is the one it has.
.section .text.AnimateFortUnit, "ax", @progbits
.globl AnimateFortUnit
AnimateFortUnit:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lhu $v0, 0x38($s0)
    lbu $v1, 0x2C($s0)
    andi $s1, $v0, 0x1FF
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800B3790
     nop
    bne $v1, $zero, .L800B3780
     lui $a1, 0x8018
    lhu $v0, 0x30($s0)
    lhu $v1, 0x32($s0)
    nop
    addu $v0, $v0, $v1
    andi $v0, $v0, 0xFFFF
    addu $v0, $v0, $a1
    lhu $v1, 0x0($v0)
    ori $v0, $zero, 0xFFFF
    andi $a0, $v1, 0xFFFF
    bne $a0, $v0, .L800B36C0
     ori $v0, $zero, 0xFFFE
    ori $v0, $zero, 0xFF
    sb $v0, 0x2C($s0)
    jal SetFortUnitModel
     addu $a0, $s0, $zero
    j .L800B3718
     addu $v1, $zero, $zero
.L800B36C0:
    bne $a0, $v0, .L800B36D8
     nop
    lhu $v0, 0x30($s0)
    sh $zero, 0x32($s0)
    addu $v0, $v0, $a1
    lhu $v1, 0x0($v0)
.L800B36D8:
    nop
    andi $a1, $v1, 0x80
    beq $a1, $zero, .L800B36EC
     andi $a0, $v1, 0xFF
    addu $a0, $zero, $zero
.L800B36EC:
    andi $s2, $v1, 0xFFFF
    srl $v0, $s2, 8
    sb $a0, 0x2B($s0)
    bne $a1, $zero, .L800B3708
     sb $v0, 0x2C($s0)
    jal SetFortUnitModel
     addu $a0, $s0, $zero
.L800B3708:
    lhu $v0, 0x32($s0)
    addu $v1, $s2, $zero
    addiu $v0, $v0, 0x2
    sh $v0, 0x32($s0)
.L800B3718:
    andi $v0, $v1, 0x80
    beq $v0, $zero, .L800B3790
     nop
    lhu $v0, 0x38($s0)
    nop
    andi $v0, $v0, 0x200
    bne $v0, $zero, .L800B3758
     ori $v0, $zero, 0xFFF0
    addiu $s1, $s1, 0x10
    andi $v0, $s1, 0xFFFF
    sltiu $v0, $v0, 0x1FF
    bne $v0, $zero, .L800B3790
     sh $s1, 0x38($s0)
    ori $v0, $zero, 0x3FF
    j .L800B3790
     sh $v0, 0x38($s0)
.L800B3758:
    addu $v0, $s1, $v0
    ori $v1, $v0, 0x200
    sh $v1, 0x38($s0)
    andi $v0, $v0, 0xFFFF
    ori $v1, $zero, 0xFEFF
    sltu $v1, $v1, $v0
    beq $v1, $zero, .L800B3790
     nop
    j .L800B3790
     sh $zero, 0x38($s0)
.L800B3780:
    lbu $v0, 0x2C($s0)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0x2C($s0)
.L800B3790:
    lhu $v0, 0x34($s0)
    nop
    sh $v0, 0x36($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B37B8 TurnFortUnitToGoal
# WHAT IT DOES: Turns a unit to where it goes.
# HOW: An enemy goes one point back on its route and takes it again. An own unit gets the step to its target and the
#      angle of that step.
# Entry: the unit. Exit: nothing.
.section .text.TurnFortUnitToGoal, "ax", @progbits
.globl TurnFortUnitToGoal
TurnFortUnitToGoal:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lhu $v0, 0x6($s0)
    nop
    sltiu $v0, $v0, 0x10
    bne $v0, $zero, .L800B3804
     nop
    lhu $v1, 0x24($s0)
    nop
    andi $v0, $v1, 0xFF
    beq $v0, $zero, .L800B37F4
     addiu $v0, $v1, -0x1
    sh $v0, 0x24($s0)
.L800B37F4:
    jal TakeNextFortRoutePoint
     addu $a0, $s0, $zero
    j .L800B3A24
     nop
.L800B3804:
    lhu $v0, 0x26($s0)
    lhu $v1, 0x28($s0)
    sh $zero, 0x58($s0)
    sh $zero, 0x5A($s0)
    or $v0, $v0, $v1
    beq $v0, $zero, .L800B3A18
     sh $zero, 0x5C($s0)
    lh $v1, 0x48($s0)
    lhu $v0, 0x26($s0)
    lh $a1, 0x4A($s0)
    lhu $a0, 0x28($s0)
    lui $at, %hi(fort_walk_rest_y)
    sw $zero, %lo(fort_walk_rest_y)($at)
    lui $at, %hi(fort_walk_rest_x)
    sw $zero, %lo(fort_walk_rest_x)($at)
    lui $at, %hi(fort_walk_goes_up)
    sw $zero, %lo(fort_walk_goes_up)($at)
    lui $at, %hi(fort_walk_goes_left)
    sw $zero, %lo(fort_walk_goes_left)($at)
    subu $v1, $v0, $v1
    lui $at, %hi(fort_walk_left_x)
    sw $v1, %lo(fort_walk_left_x)($at)
    bgez $v1, .L800B3878
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_left)
    sw $v0, %lo(fort_walk_goes_left)($at)
    subu $v0, $zero, $v1
    lui $at, %hi(fort_walk_left_x)
    sw $v0, %lo(fort_walk_left_x)($at)
.L800B3878:
    subu $v1, $a0, $a1
    lui $at, %hi(fort_walk_left_y)
    sw $v1, %lo(fort_walk_left_y)($at)
    bgez $v1, .L800B38A0
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_up)
    sw $v0, %lo(fort_walk_goes_up)($at)
    subu $v0, $zero, $v1
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
.L800B38A0:
    lui $a0, %hi(fort_walk_left_x)
    lw $a0, %lo(fort_walk_left_x)($a0)
    lui $v1, %hi(fort_walk_left_y)
    lw $v1, %lo(fort_walk_left_y)($v1)
    nop
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800B3938
     ori $v0, $zero, 0x100
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    sll $v0, $v1, 8
    bne $v0, $zero, .L800B38DC
     nop
    j .L800B3908
     ori $v0, $zero, 0x1
.L800B38DC:
    div $zero, $v0, $a0
    bne $a0, $zero, .L800B38EC
     nop
    break 7
.L800B38EC:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800B3904
     lui $at, 0x8000
    bne $v0, $at, .L800B3904
     nop
    break 6
.L800B3904:
    mflo $v0
.L800B3908:
    nop
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    bne $v0, $zero, .L800B39A8
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800B39A8
     nop
.L800B3938:
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    sll $v0, $a0, 8
    bne $v0, $zero, .L800B3954
     nop
    j .L800B3980
     ori $v0, $zero, 0x1
.L800B3954:
    div $zero, $v0, $v1
    bne $v1, $zero, .L800B3964
     nop
    break 7
.L800B3964:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800B397C
     lui $at, 0x8000
    bne $v0, $at, .L800B397C
     nop
    break 6
.L800B397C:
    mflo $v0
.L800B3980:
    nop
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    bne $v0, $zero, .L800B39A8
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800B39A8:
    lui $v0, %hi(fort_walk_goes_left)
    lw $v0, %lo(fort_walk_goes_left)($v0)
    nop
    beq $v0, $zero, .L800B39D4
     nop
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800B39D4:
    lui $v0, %hi(fort_walk_goes_up)
    lw $v0, %lo(fort_walk_goes_up)($v0)
    nop
    beq $v0, $zero, .L800B3A00
     nop
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800B3A00:
    lui $v0, %hi(fort_step_x)
    lhu $v0, %lo(fort_step_x)($v0)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    sh $v0, 0x58($s0)
    sh $v1, 0x5A($s0)
.L800B3A18:
    jal GetFortStepAngle
     addiu $a0, $s0, 0x58
    sh $v0, 0x34($s0)
.L800B3A24:
    lhu $v0, 0x0($s0)
    nop
    andi $v0, $v0, 0xF7
    sh $v0, 0x0($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine condor 800B3A48 RunFortUnitRole
# WHAT IT DOES: Lets a unit do what its role asks for.
# HOW: Keeps the unit's place first, so that a step that ends beside the ground can be taken back. A unit that fights
#      only loses its mark for the fighting.
# Entry: the unit and its slot. Exit: its place before the step stands in the fort_kept globals.
.section .text.RunFortUnitRole, "ax", @progbits
.globl RunFortUnitRole
RunFortUnitRole:
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    lbu $v0, 0x3A($a0)
    nop
    lui $at, %hi(fort_kept_step_rest_x)
    sb $v0, %lo(fort_kept_step_rest_x)($at)
    lhu $v0, 0x48($a0)
    lbu $v1, 0x3B($a0)
    lui $at, %hi(fort_kept_unit_place)
    sh $v0, %lo(fort_kept_unit_place)($at)
    lhu $v0, 0x4A($a0)
    nop
    lui $at, %hi(D_8012C596)
    sh $v0, %lo(D_8012C596)($at)
    lhu $v0, 0x4C($a0)
    nop
    lui $at, %hi(D_8012C598)
    sh $v0, %lo(D_8012C598)($at)
    lhu $v0, 0x50($a0)
    nop
    lui $at, %hi(fort_kept_model_place)
    sh $v0, %lo(fort_kept_model_place)($at)
    lhu $v0, 0x52($a0)
    nop
    lui $at, %hi(D_8012C59E)
    sh $v0, %lo(D_8012C59E)($at)
    lhu $v0, 0x54($a0)
    lui $at, %hi(fort_kept_step_rest_y)
    sb $v1, %lo(fort_kept_step_rest_y)($at)
    lui $at, %hi(D_8012C5A0)
    sh $v0, %lo(D_8012C5A0)($at)
    lbu $v1, 0x41($a0)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800B3B64
     nop
    lbu $v1, 0x13($a0)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L800B3B74
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0308)
    addiu $at, $at, %lo(D_800A0308)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B3B04:
    jal RunFortFighter
     nop
    j .L800B3B74
     nop
.L800B3B14:
    jal RunFortArcher
     nop
    j .L800B3B74
     nop
.L800B3B24:
    jal RunFortShooter
     nop
    j .L800B3B74
     nop
.L800B3B34:
    jal RunFortHealer
     nop
    j .L800B3B74
     nop
.L800B3B44:
    jal RunFortWorker
     nop
    j .L800B3B74
     nop
.L800B3B54:
    jal RunFortEnemy
     nop
    j .L800B3B74
     nop
.L800B3B64:
    lbu $v0, 0x4($a0)
    nop
    andi $v0, $v0, 0xFD
    sb $v0, 0x4($a0)
.L800B3B74:
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @table condor 800A0308 D_800A0308
.section .rodata.D_800A0308, "a", @progbits
.globl D_800A0308
D_800A0308:
    .word .L800B3B74
    .word .L800B3B04
    .word .L800B3B14
    .word .L800B3B24
    .word .L800B3B24
    .word .L800B3B34
    .word .L800B3B44
    .word .L800B3B54

# @routine condor 800B3B84 FindOtherFortWay
# WHAT IT DOES: Finds another way for a unit that has no ground in front of it.
# HOW: Tries angles to both sides, each time further away: 128, 1056 and 1824 of 4096.
# Entry: the unit. Exit: the piece of ground it can go to, 0 when there is none.
.section .text.FindOtherFortWay, "ax", @progbits
.globl FindOtherFortWay
FindOtherFortWay:
    lui $v0, %hi(fort_kept_step_rest_x)
    lbu $v0, %lo(fort_kept_step_rest_x)($v0)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lhu $a0, 0x34($s0)
    sb $v0, 0x3A($s0)
    lui $v0, %hi(fort_kept_step_rest_y)
    lbu $v0, %lo(fort_kept_step_rest_y)($v0)
    nop
    sb $v0, 0x3B($s0)
    lui $v0, %hi(fort_kept_unit_place)
    lhu $v0, %lo(fort_kept_unit_place)($v0)
    nop
    sh $v0, 0x48($s0)
    lui $v0, %hi(D_8012C596)
    lhu $v0, %lo(D_8012C596)($v0)
    nop
    sh $v0, 0x4A($s0)
    lui $v0, %hi(D_8012C598)
    lhu $v0, %lo(D_8012C598)($v0)
    nop
    sh $v0, 0x4C($s0)
    lui $v0, %hi(fort_kept_model_place)
    lhu $v0, %lo(fort_kept_model_place)($v0)
    nop
    sh $v0, 0x50($s0)
    lui $v0, %hi(D_8012C59E)
    lhu $v0, %lo(D_8012C59E)($v0)
    addiu $a0, $a0, -0x80
    sh $v0, 0x52($s0)
    lui $v0, %hi(D_8012C5A0)
    lhu $v0, %lo(D_8012C5A0)($v0)
    andi $a0, $a0, 0xFFF
    jal SetFortStepFromAngle
     sh $v0, 0x54($s0)
    lui $v0, %hi(fort_step_x)
    lhu $v0, %lo(fort_step_x)($v0)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    addu $a0, $s0, $zero
    sh $v0, 0x58($s0)
    jal StepFortUnit
     sh $v1, 0x5A($s0)
    jal StepFortUnit
     addu $a0, $s0, $zero
    jal FindFortGroundBeside
     addu $a0, $s0, $zero
    sll $v0, $v0, 16
    sra $s2, $v0, 16
    addiu $v0, $zero, -0x1
    bne $s2, $v0, .L800B4044
     addu $v0, $s2, $zero
    lui $v0, %hi(fort_kept_step_rest_x)
    lbu $v0, %lo(fort_kept_step_rest_x)($v0)
    lhu $a0, 0x34($s0)
    sb $v0, 0x3A($s0)
    lui $v0, %hi(fort_kept_step_rest_y)
    lbu $v0, %lo(fort_kept_step_rest_y)($v0)
    nop
    sb $v0, 0x3B($s0)
    lui $v0, %hi(fort_kept_unit_place)
    lhu $v0, %lo(fort_kept_unit_place)($v0)
    nop
    sh $v0, 0x48($s0)
    lui $v0, %hi(D_8012C596)
    lhu $v0, %lo(D_8012C596)($v0)
    nop
    sh $v0, 0x4A($s0)
    lui $v0, %hi(D_8012C598)
    lhu $v0, %lo(D_8012C598)($v0)
    nop
    sh $v0, 0x4C($s0)
    lui $v0, %hi(fort_kept_model_place)
    lhu $v0, %lo(fort_kept_model_place)($v0)
    nop
    sh $v0, 0x50($s0)
    lui $v0, %hi(D_8012C59E)
    lhu $v0, %lo(D_8012C59E)($v0)
    addiu $a0, $a0, 0x80
    sh $v0, 0x52($s0)
    lui $v0, %hi(D_8012C5A0)
    lhu $v0, %lo(D_8012C5A0)($v0)
    andi $a0, $a0, 0xFFF
    jal SetFortStepFromAngle
     sh $v0, 0x54($s0)
    lui $v0, %hi(fort_step_x)
    lhu $v0, %lo(fort_step_x)($v0)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    addu $a0, $s0, $zero
    sh $v0, 0x58($s0)
    jal StepFortUnit
     sh $v1, 0x5A($s0)
    jal StepFortUnit
     addu $a0, $s0, $zero
    jal FindFortGroundBeside
     addu $a0, $s0, $zero
    sll $v0, $v0, 16
    sra $s1, $v0, 16
    bne $s1, $s2, .L800B4044
     addu $v0, $s1, $zero
    lui $v0, %hi(fort_kept_step_rest_x)
    lbu $v0, %lo(fort_kept_step_rest_x)($v0)
    lhu $a0, 0x34($s0)
    sb $v0, 0x3A($s0)
    lui $v0, %hi(fort_kept_step_rest_y)
    lbu $v0, %lo(fort_kept_step_rest_y)($v0)
    nop
    sb $v0, 0x3B($s0)
    lui $v0, %hi(fort_kept_unit_place)
    lhu $v0, %lo(fort_kept_unit_place)($v0)
    nop
    sh $v0, 0x48($s0)
    lui $v0, %hi(D_8012C596)
    lhu $v0, %lo(D_8012C596)($v0)
    nop
    sh $v0, 0x4A($s0)
    lui $v0, %hi(D_8012C598)
    lhu $v0, %lo(D_8012C598)($v0)
    nop
    sh $v0, 0x4C($s0)
    lui $v0, %hi(fort_kept_model_place)
    lhu $v0, %lo(fort_kept_model_place)($v0)
    nop
    sh $v0, 0x50($s0)
    lui $v0, %hi(D_8012C59E)
    lhu $v0, %lo(D_8012C59E)($v0)
    addiu $a0, $a0, -0x420
    sh $v0, 0x52($s0)
    lui $v0, %hi(D_8012C5A0)
    lhu $v0, %lo(D_8012C5A0)($v0)
    andi $a0, $a0, 0xFFF
    jal SetFortStepFromAngle
     sh $v0, 0x54($s0)
    lui $v0, %hi(fort_step_x)
    lhu $v0, %lo(fort_step_x)($v0)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    addu $a0, $s0, $zero
    sh $v0, 0x58($s0)
    jal StepFortUnit
     sh $v1, 0x5A($s0)
    jal StepFortUnit
     addu $a0, $s0, $zero
    jal FindFortGroundBeside
     addu $a0, $s0, $zero
    sll $v0, $v0, 16
    sra $s2, $v0, 16
    bne $s2, $s1, .L800B4044
     addu $v0, $s2, $zero
    lui $v0, %hi(fort_kept_step_rest_x)
    lbu $v0, %lo(fort_kept_step_rest_x)($v0)
    lhu $a0, 0x34($s0)
    sb $v0, 0x3A($s0)
    lui $v0, %hi(fort_kept_step_rest_y)
    lbu $v0, %lo(fort_kept_step_rest_y)($v0)
    nop
    sb $v0, 0x3B($s0)
    lui $v0, %hi(fort_kept_unit_place)
    lhu $v0, %lo(fort_kept_unit_place)($v0)
    nop
    sh $v0, 0x48($s0)
    lui $v0, %hi(D_8012C596)
    lhu $v0, %lo(D_8012C596)($v0)
    nop
    sh $v0, 0x4A($s0)
    lui $v0, %hi(D_8012C598)
    lhu $v0, %lo(D_8012C598)($v0)
    nop
    sh $v0, 0x4C($s0)
    lui $v0, %hi(fort_kept_model_place)
    lhu $v0, %lo(fort_kept_model_place)($v0)
    nop
    sh $v0, 0x50($s0)
    lui $v0, %hi(D_8012C59E)
    lhu $v0, %lo(D_8012C59E)($v0)
    addiu $a0, $a0, 0x420
    sh $v0, 0x52($s0)
    lui $v0, %hi(D_8012C5A0)
    lhu $v0, %lo(D_8012C5A0)($v0)
    andi $a0, $a0, 0xFFF
    jal SetFortStepFromAngle
     sh $v0, 0x54($s0)
    lui $v0, %hi(fort_step_x)
    lhu $v0, %lo(fort_step_x)($v0)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    addu $a0, $s0, $zero
    sh $v0, 0x58($s0)
    jal StepFortUnit
     sh $v1, 0x5A($s0)
    jal StepFortUnit
     addu $a0, $s0, $zero
    jal FindFortGroundBeside
     addu $a0, $s0, $zero
    sll $v0, $v0, 16
    sra $s1, $v0, 16
    bne $s1, $s2, .L800B4044
     addu $v0, $s1, $zero
    lui $v0, %hi(fort_kept_step_rest_x)
    lbu $v0, %lo(fort_kept_step_rest_x)($v0)
    lhu $a0, 0x34($s0)
    sb $v0, 0x3A($s0)
    lui $v0, %hi(fort_kept_step_rest_y)
    lbu $v0, %lo(fort_kept_step_rest_y)($v0)
    nop
    sb $v0, 0x3B($s0)
    lui $v0, %hi(fort_kept_unit_place)
    lhu $v0, %lo(fort_kept_unit_place)($v0)
    nop
    sh $v0, 0x48($s0)
    lui $v0, %hi(D_8012C596)
    lhu $v0, %lo(D_8012C596)($v0)
    nop
    sh $v0, 0x4A($s0)
    lui $v0, %hi(D_8012C598)
    lhu $v0, %lo(D_8012C598)($v0)
    nop
    sh $v0, 0x4C($s0)
    lui $v0, %hi(fort_kept_model_place)
    lhu $v0, %lo(fort_kept_model_place)($v0)
    nop
    sh $v0, 0x50($s0)
    lui $v0, %hi(D_8012C59E)
    lhu $v0, %lo(D_8012C59E)($v0)
    addiu $a0, $a0, -0x720
    sh $v0, 0x52($s0)
    lui $v0, %hi(D_8012C5A0)
    lhu $v0, %lo(D_8012C5A0)($v0)
    andi $a0, $a0, 0xFFF
    jal SetFortStepFromAngle
     sh $v0, 0x54($s0)
    lui $v0, %hi(fort_step_x)
    lhu $v0, %lo(fort_step_x)($v0)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    addu $a0, $s0, $zero
    sh $v0, 0x58($s0)
    jal StepFortUnit
     sh $v1, 0x5A($s0)
    jal StepFortUnit
     addu $a0, $s0, $zero
    jal FindFortGroundBeside
     addu $a0, $s0, $zero
    sll $v0, $v0, 16
    sra $s2, $v0, 16
    beq $s2, $s1, .L800B3F7C
     nop
    j .L800B4044
     addu $v0, $s2, $zero
.L800B3F7C:
    lui $v0, %hi(fort_kept_step_rest_x)
    lbu $v0, %lo(fort_kept_step_rest_x)($v0)
    lhu $a0, 0x34($s0)
    sb $v0, 0x3A($s0)
    lui $v0, %hi(fort_kept_step_rest_y)
    lbu $v0, %lo(fort_kept_step_rest_y)($v0)
    nop
    sb $v0, 0x3B($s0)
    lui $v0, %hi(fort_kept_unit_place)
    lhu $v0, %lo(fort_kept_unit_place)($v0)
    nop
    sh $v0, 0x48($s0)
    lui $v0, %hi(D_8012C596)
    lhu $v0, %lo(D_8012C596)($v0)
    nop
    sh $v0, 0x4A($s0)
    lui $v0, %hi(D_8012C598)
    lhu $v0, %lo(D_8012C598)($v0)
    nop
    sh $v0, 0x4C($s0)
    lui $v0, %hi(fort_kept_model_place)
    lhu $v0, %lo(fort_kept_model_place)($v0)
    nop
    sh $v0, 0x50($s0)
    lui $v0, %hi(D_8012C59E)
    lhu $v0, %lo(D_8012C59E)($v0)
    addiu $a0, $a0, 0x720
    sh $v0, 0x52($s0)
    lui $v0, %hi(D_8012C5A0)
    lhu $v0, %lo(D_8012C5A0)($v0)
    andi $a0, $a0, 0xFFF
    jal SetFortStepFromAngle
     sh $v0, 0x54($s0)
    lui $v0, %hi(fort_step_x)
    lhu $v0, %lo(fort_step_x)($v0)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    addu $a0, $s0, $zero
    sh $v0, 0x58($s0)
    jal StepFortUnit
     sh $v1, 0x5A($s0)
    jal StepFortUnit
     addu $a0, $s0, $zero
    jal FindFortGroundBeside
     addu $a0, $s0, $zero
    sll $v1, $v0, 16
    sra $v1, $v1, 16
    bne $v1, $s2, .L800B4044
     addu $v0, $v1, $zero
    addu $v0, $zero, $zero
.L800B4044:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B4060 PassFortGroundEdge
# WHAT IT DOES: Takes a unit over a gap in the ground or along its edge.
# HOW: If there is ground two steps ahead the unit belongs to it at once and takes one step. If not, it goes along the
#      edge or finds another angle, and stays where it was when neither helps.
# Entry: the unit. Exit: nothing.
.section .text.PassFortGroundEdge, "ax", @progbits
.globl PassFortGroundEdge
PassFortGroundEdge:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal StepFortUnit
     addu $s0, $a0, $zero
    jal StepFortUnit
     addu $a0, $s0, $zero
    jal FindFortGroundBeside
     addu $a0, $s0, $zero
    addu $a0, $v0, $zero
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L800B4164
     nop
    sh $a0, 0xA($s0)
    lhu $v1, 0xA($s0)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(fort_ground)
    addiu $v1, $v1, %lo(fort_ground)
    addu $v0, $v0, $v1
    lhu $v1, 0x48($v0)
    nop
    sh $v1, 0x60($s0)
    lui $v1, %hi(fort_kept_step_rest_x)
    lbu $v1, %lo(fort_kept_step_rest_x)($v1)
    lhu $a0, 0x4A($v0)
    lui $v0, %hi(fort_camera_distance)
    lhu $v0, %lo(fort_camera_distance)($v0)
    sb $v1, 0x3A($s0)
    lui $v1, %hi(fort_kept_step_rest_y)
    lbu $v1, %lo(fort_kept_step_rest_y)($v1)
    sh $v0, 0x54($s0)
    sh $a0, 0x64($s0)
    sb $v1, 0x3B($s0)
    lui $v0, %hi(fort_kept_unit_place)
    lhu $v0, %lo(fort_kept_unit_place)($v0)
    nop
    sh $v0, 0x48($s0)
    lui $v0, %hi(D_8012C596)
    lhu $v0, %lo(D_8012C596)($v0)
    nop
    sh $v0, 0x4A($s0)
    lui $v0, %hi(D_8012C598)
    lhu $v0, %lo(D_8012C598)($v0)
    nop
    sh $v0, 0x4C($s0)
    lui $v0, %hi(fort_kept_model_place)
    lhu $v0, %lo(fort_kept_model_place)($v0)
    nop
    sh $v0, 0x50($s0)
    lui $v0, %hi(D_8012C59E)
    lhu $v0, %lo(D_8012C59E)($v0)
    nop
    sh $v0, 0x52($s0)
    lui $v0, %hi(D_8012C5A0)
    lhu $v0, %lo(D_8012C5A0)($v0)
    addu $a0, $s0, $zero
    j .L800B4290
     sh $v0, 0x54($a0)
.L800B4164:
    lui $v0, %hi(fort_kept_step_rest_x)
    lbu $v0, %lo(fort_kept_step_rest_x)($v0)
    nop
    sb $v0, 0x3A($s0)
    lhu $v0, 0x0($s0)
    lui $v1, %hi(fort_kept_step_rest_y)
    lbu $v1, %lo(fort_kept_step_rest_y)($v1)
    ori $v0, $v0, 0x20
    sh $v0, 0x0($s0)
    sb $v1, 0x3B($s0)
    lui $v0, %hi(fort_kept_unit_place)
    lhu $v0, %lo(fort_kept_unit_place)($v0)
    nop
    sh $v0, 0x48($s0)
    lui $v0, %hi(D_8012C596)
    lhu $v0, %lo(D_8012C596)($v0)
    nop
    sh $v0, 0x4A($s0)
    lui $v0, %hi(D_8012C598)
    lhu $v0, %lo(D_8012C598)($v0)
    nop
    sh $v0, 0x4C($s0)
    lui $v0, %hi(fort_kept_model_place)
    lhu $v0, %lo(fort_kept_model_place)($v0)
    nop
    sh $v0, 0x50($s0)
    lui $v0, %hi(D_8012C59E)
    lhu $v0, %lo(D_8012C59E)($v0)
    nop
    sh $v0, 0x52($s0)
    lui $v0, %hi(D_8012C5A0)
    lhu $v0, %lo(D_8012C5A0)($v0)
    addu $a0, $s0, $zero
    jal WalkAlongGroundEdge
     sh $v0, 0x54($s0)
    sll $v0, $v0, 16
    bne $v0, $zero, .L800B4290
     addu $a0, $s0, $zero
    jal FindOtherFortWay
     addu $a0, $s0, $zero
    sll $v0, $v0, 16
    bne $v0, $zero, .L800B4290
     addu $a0, $s0, $zero
    lui $v0, %hi(fort_kept_step_rest_x)
    lbu $v0, %lo(fort_kept_step_rest_x)($v0)
    nop
    sb $v0, 0x3A($s0)
    lui $v0, %hi(fort_kept_step_rest_y)
    lbu $v0, %lo(fort_kept_step_rest_y)($v0)
    nop
    sb $v0, 0x3B($s0)
    lui $v0, %hi(fort_kept_unit_place)
    lhu $v0, %lo(fort_kept_unit_place)($v0)
    nop
    sh $v0, 0x48($s0)
    lui $v0, %hi(D_8012C596)
    lhu $v0, %lo(D_8012C596)($v0)
    nop
    sh $v0, 0x4A($s0)
    lui $v0, %hi(D_8012C598)
    lhu $v0, %lo(D_8012C598)($v0)
    nop
    sh $v0, 0x4C($s0)
    lui $v0, %hi(fort_kept_model_place)
    lhu $v0, %lo(fort_kept_model_place)($v0)
    nop
    sh $v0, 0x50($s0)
    lui $v0, %hi(D_8012C59E)
    lhu $v0, %lo(D_8012C59E)($v0)
    nop
    sh $v0, 0x52($s0)
    lui $v0, %hi(D_8012C5A0)
    lhu $v0, %lo(D_8012C5A0)($v0)
    j .L800B4298
     sh $v0, 0x54($s0)
.L800B4290:
    jal StepFortUnit
     nop
.L800B4298:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine condor 800B42AC CheckFortUnitGround
# WHAT IT DOES: Sees to the ground under a unit that has just moved, and to its arrival.
# HOW: When it has left its piece the next one is looked for. A unit that went along an edge turns to its goal again
#      as soon as it stands on its piece. When there is no way left in either direction the unit has arrived: an enemy
#      takes the next point of its route, an own unit stops and a notice tells it.
# Entry: the unit. Exit: nothing.
.section .text.CheckFortUnitGround, "ax", @progbits
.globl CheckFortUnitGround
CheckFortUnitGround:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $v1, %hi(fort_ground)
    addiu $v1, $v1, %lo(fort_ground)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lhu $a1, 0x50($s0)
    lhu $a2, 0x52($s0)
    lh $s1, 0xA($s0)
    addiu $a0, $a1, 0x4000
    sll $v0, $s1, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $a3, $v0, $v1
    sll $a0, $a0, 16
    lh $v0, 0x40($a3)
    sra $a0, $a0, 16
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800B4368
     addiu $t0, $a2, 0x4000
    lh $v0, 0x42($a3)
    nop
    slt $v0, $v0, $a0
    bne $v0, $zero, .L800B4368
     sll $v1, $t0, 16
    lh $v0, 0x44($a3)
    sra $v1, $v1, 16
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800B4368
     nop
    lh $v0, 0x46($a3)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800B436C
     addiu $a0, $zero, -0x1
    addu $a0, $a3, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $a2, $a2, 16
    jal IsOutsideFortGround
     sra $a2, $a2, 16
    sll $v0, $v0, 16
    beq $v0, $zero, .L800B436C
     addu $a0, $s1, $zero
.L800B4368:
    addiu $a0, $zero, -0x1
.L800B436C:
    lhu $v0, 0x0($s0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800B4444
     sll $v0, $a0, 16
    lhu $v1, 0xA($s0)
    sra $v0, $v0, 16
    beq $v0, $v1, .L800B43B8
     nop
    jal FindFortGroundBeside
     addu $a0, $s0, $zero
    addu $a0, $v0, $zero
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L800B44C4
     nop
    j .L800B4478
     sh $a0, 0xA($s0)
.L800B43B8:
    jal TurnFortUnitToGoal
     addu $a0, $s0, $zero
    jal StepFortUnit
     addu $a0, $s0, $zero
    jal FindFortGroundBeside
     addu $a0, $s0, $zero
    addu $a0, $v0, $zero
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L800B44C4
     nop
    sh $a0, 0xA($s0)
    lhu $v1, 0xA($s0)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(fort_ground)
    addiu $v1, $v1, %lo(fort_ground)
    addu $v0, $v0, $v1
    lhu $v1, 0x48($v0)
    nop
    sh $v1, 0x60($s0)
    lhu $a0, 0x4A($v0)
    lhu $v0, 0x0($s0)
    lui $v1, %hi(fort_camera_distance)
    lhu $v1, %lo(fort_camera_distance)($v1)
    andi $v0, $v0, 0xDF
    sh $v1, 0x54($s0)
    sh $v0, 0x0($s0)
    j .L800B44CC
     sh $a0, 0x64($s0)
.L800B4444:
    lhu $v1, 0xA($s0)
    sra $v0, $v0, 16
    beq $v0, $v1, .L800B44CC
     nop
    jal FindFortGroundBeside
     addu $a0, $s0, $zero
    addu $a0, $v0, $zero
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L800B44C4
     nop
    sh $a0, 0xA($s0)
.L800B4478:
    lhu $v1, 0xA($s0)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(fort_ground)
    addiu $v1, $v1, %lo(fort_ground)
    addu $v0, $v0, $v1
    lhu $v1, 0x48($v0)
    nop
    sh $v1, 0x60($s0)
    lui $v1, %hi(fort_camera_distance)
    lhu $v1, %lo(fort_camera_distance)($v1)
    lhu $v0, 0x4A($v0)
    sh $v1, 0x54($s0)
    j .L800B44CC
     sh $v0, 0x64($s0)
.L800B44C4:
    jal PassFortGroundEdge
     addu $a0, $s0, $zero
.L800B44CC:
    lhu $v1, 0x26($s0)
    lh $v0, 0x48($s0)
    nop
    bne $v1, $v0, .L800B44E4
     nop
    sh $zero, 0x58($s0)
.L800B44E4:
    lhu $v1, 0x28($s0)
    lh $v0, 0x4A($s0)
    nop
    bne $v1, $v0, .L800B44FC
     nop
    sh $zero, 0x5A($s0)
.L800B44FC:
    lhu $v0, 0x58($s0)
    lhu $v1, 0x5A($s0)
    nop
    or $v0, $v0, $v1
    bne $v0, $zero, .L800B46BC
     nop
    lhu $v0, 0x6($s0)
    sh $zero, 0x28($s0)
    sltiu $v0, $v0, 0x10
    bne $v0, $zero, .L800B4538
     sh $zero, 0x26($s0)
    jal TakeNextFortRoutePoint
     addu $a0, $s0, $zero
    j .L800B46BC
     nop
.L800B4538:
    lbu $v0, 0x4($s0)
    sb $zero, 0x2($s0)
    sh $zero, 0x58($s0)
    sh $zero, 0x5A($s0)
    sh $zero, 0x5C($s0)
    andi $v0, $v0, 0xFE
    sb $v0, 0x4($s0)
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800B45B0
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
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    jal UpdateFortUnitHealth
     nop
    addiu $v0, $zero, -0x1
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
.L800B45B0:
    lui $v0, %hi(fort_units)
    addiu $v0, $v0, %lo(fort_units)
    subu $v0, $s0, $v0
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v0, $v1, 8
    addu $v1, $v1, $v0
    sll $v0, $v1, 16
    addu $v1, $v1, $v0
    subu $v1, $zero, $v1
    sra $v1, $v1, 3
    sll $a1, $v1, 16
    sra $a1, $a1, 16
    sll $v0, $a1, 4
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE8C6)
    addiu $at, $at, %lo(D_800BE8C6)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    ori $v0, $zero, 0x4
    lui $at, %hi(fort_notice)
    sh $v0, %lo(fort_notice)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(fort_state_time)
    sh $zero, %lo(fort_state_time)($at)
    lui $at, %hi(fort_notice_unit)
    sh $v1, %lo(fort_notice_unit)($at)
    lui $at, %hi(next_fort_message)
    sh $v0, %lo(next_fort_message)($at)
    jal SetFortUnitTitle
     ori $s0, $zero, 0x1
    ori $a0, $zero, 0x2
    addiu $v0, $zero, -0x8
    lui $at, %hi(fort_order_line)
    sh $zero, %lo(fort_order_line)($at)
    lui $at, %hi(fort_order_hand_x_copy)
    sh $v0, %lo(fort_order_hand_x_copy)($at)
    lui $at, %hi(fort_order_hand_x)
    sh $v0, %lo(fort_order_hand_x)($at)
    lui $at, %hi(fort_order_top_y)
    sh $s0, %lo(fort_order_top_y)($at)
    lui $at, %hi(fort_answer_y)
    sh $s0, %lo(fort_answer_y)($at)
    jal PlayFortSound
     ori $a1, $zero, 0x1
    addu $a0, $zero, $zero
    jal PlayFortSound
     ori $a1, $zero, 0x2
    addu $a0, $zero, $zero
    jal PlayFortSound
     ori $a1, $zero, 0x3
    addu $a0, $zero, $zero
    jal PlayFortSound
     ori $a1, $zero, 0x4
    addiu $v0, $zero, -0x20
    lui $at, %hi(fort_paused)
    sh $s0, %lo(fort_paused)($at)
    lui $at, %hi(fort_state_time)
    sh $zero, %lo(fort_state_time)($at)
    lui $at, %hi(fort_message_y)
    sh $v0, %lo(fort_message_y)($at)
    jal StartFortDimming
     nop
    ori $v0, $zero, 0x11
    lui $at, %hi(fort_state)
    sw $v0, %lo(fort_state)($at)
.L800B46BC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B46D4 StepWalkingFortUnit
# WHAT IT DOES: Lets a unit that walks take one step.
# HOW: The step, then the ground.
# Entry: the unit. Exit: nothing.
.section .text.StepWalkingFortUnit, "ax", @progbits
.globl StepWalkingFortUnit
StepWalkingFortUnit:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lhu $v0, 0x58($s0)
    lhu $v1, 0x5A($s0)
    nop
    or $v0, $v0, $v1
    beq $v0, $zero, .L800B470C
     nop
    jal StepFortUnit
     nop
    jal CheckFortUnitGround
     addu $a0, $s0, $zero
.L800B470C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine condor 800B4720 StepFortUnit
# WHAT IT DOES: Moves a unit or a shot by its step.
# HOW: The step is in 256ths. What is left over is kept in a byte for each direction. The place on the map and the place
#      of the model move together.
# Entry: the unit. Exit: nothing.
.section .text.StepFortUnit, "ax", @progbits
.globl StepFortUnit
StepFortUnit:
    lhu $v0, 0x58($a0)
    lbu $v1, 0x3A($a0)
    nop
    addu $a1, $v0, $v1
    andi $v0, $a1, 0xFFFF
    srl $v1, $v0, 8
    sb $a1, 0x3A($a0)
    addu $a1, $v1, $zero
    andi $v0, $a1, 0xFFFF
    beq $v0, $zero, .L800B4770
     sltiu $v0, $v0, 0x80
    bne $v0, $zero, .L800B4758
     nop
    ori $a1, $v1, 0xFF00
.L800B4758:
    lhu $v0, 0x48($a0)
    lhu $v1, 0x50($a0)
    addu $v0, $a1, $v0
    addu $v1, $a1, $v1
    sh $v0, 0x48($a0)
    sh $v1, 0x50($a0)
.L800B4770:
    lhu $v0, 0x5A($a0)
    lbu $v1, 0x3B($a0)
    nop
    addu $a1, $v0, $v1
    andi $v0, $a1, 0xFFFF
    srl $v1, $v0, 8
    sb $a1, 0x3B($a0)
    addu $a1, $v1, $zero
    andi $v0, $a1, 0xFFFF
    beq $v0, $zero, .L800B47C0
     sltiu $v0, $v0, 0x80
    bne $v0, $zero, .L800B47A8
     nop
    ori $a1, $v1, 0xFF00
.L800B47A8:
    lhu $v0, 0x4A($a0)
    lhu $v1, 0x52($a0)
    addu $v0, $a1, $v0
    addu $v1, $a1, $v1
    sh $v0, 0x4A($a0)
    sh $v1, 0x52($a0)
.L800B47C0:
    jr $ra
     nop

# @routine condor 800B47C8 MeetFortOpponent
# WHAT IT DOES: Lets a unit meet one of the other side.
# HOW: When the two touch, each that can fight turns to the other, stops for the fight and takes the other for its
#      opponent if it has none. The target cursor goes to the own unit, and a notice tells the fight unless one of the two
#      was in one already.
# Entry: the unit and its slot. Exit: nothing.
.section .text.MeetFortOpponent, "ax", @progbits
.globl MeetFortOpponent
MeetFortOpponent:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lhu $v0, 0x6($s0)
    nop
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L800B4848
     addiu $s2, $zero, -0x1
    lbu $v1, 0x13($s0)
    nop
    beq $v1, $zero, .L800B4830
     addu $a0, $zero, $zero
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800B482C
     slti $v0, $v1, 0x8
    beq $v0, $zero, .L800B4830
     slti $v0, $v1, 0x5
    bne $v0, $zero, .L800B4834
     addu $v0, $a0, $zero
.L800B482C:
    ori $a0, $zero, 0x1
.L800B4830:
    addu $v0, $a0, $zero
.L800B4834:
    beq $v0, $zero, .L800B4860
     addu $a0, $s0, $zero
    ori $a1, $zero, 0x14
    j .L800B4854
     ori $a2, $zero, 0x28
.L800B4848:
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x14
.L800B4854:
    jal FindFortUnitsNear
     nop
    addu $s2, $v0, $zero
.L800B4860:
    sll $v0, $s2, 16
    sra $v1, $v0, 16
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800B4ED8
     sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    addu $s1, $v0, $v1
    lhu $v0, 0x0($s0)
    lhu $v1, 0x0($s1)
    addu $a0, $zero, $zero
    or $v0, $v0, $v1
    lbu $v1, 0x13($s0)
    nop
    beq $v1, $zero, .L800B48C8
     andi $s4, $v0, 0x4
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800B48C4
     slti $v0, $v1, 0x8
    beq $v0, $zero, .L800B48C8
     slti $v0, $v1, 0x5
    bne $v0, $zero, .L800B48CC
     addu $v0, $a0, $zero
.L800B48C4:
    ori $a0, $zero, 0x1
.L800B48C8:
    addu $v0, $a0, $zero
.L800B48CC:
    beq $v0, $zero, .L800B4AF4
     nop
    lhu $v0, 0x0($s0)
    lh $v1, 0x48($s0)
    lh $a1, 0x4A($s0)
    lui $at, %hi(fort_walk_rest_y)
    sw $zero, %lo(fort_walk_rest_y)($at)
    lui $at, %hi(fort_walk_rest_x)
    sw $zero, %lo(fort_walk_rest_x)($at)
    lui $at, %hi(fort_walk_goes_up)
    sw $zero, %lo(fort_walk_goes_up)($at)
    lui $at, %hi(fort_walk_goes_left)
    sw $zero, %lo(fort_walk_goes_left)($at)
    ori $v0, $v0, 0x4
    sh $v0, 0x0($s0)
    lh $v0, 0x48($s1)
    lh $a0, 0x4A($s1)
    subu $v1, $v0, $v1
    lui $at, %hi(fort_walk_left_x)
    sw $v1, %lo(fort_walk_left_x)($at)
    bgez $v1, .L800B4938
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_left)
    sw $v0, %lo(fort_walk_goes_left)($at)
    subu $v0, $zero, $v1
    lui $at, %hi(fort_walk_left_x)
    sw $v0, %lo(fort_walk_left_x)($at)
.L800B4938:
    subu $v1, $a0, $a1
    lui $at, %hi(fort_walk_left_y)
    sw $v1, %lo(fort_walk_left_y)($at)
    bgez $v1, .L800B4960
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_up)
    sw $v0, %lo(fort_walk_goes_up)($at)
    subu $v0, $zero, $v1
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
.L800B4960:
    lui $a0, %hi(fort_walk_left_x)
    lw $a0, %lo(fort_walk_left_x)($a0)
    lui $v1, %hi(fort_walk_left_y)
    lw $v1, %lo(fort_walk_left_y)($v1)
    nop
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800B49F8
     ori $v0, $zero, 0x100
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    sll $v0, $v1, 8
    bne $v0, $zero, .L800B499C
     nop
    j .L800B49C8
     ori $v0, $zero, 0x1
.L800B499C:
    div $zero, $v0, $a0
    bne $a0, $zero, .L800B49AC
     nop
    break 7
.L800B49AC:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800B49C4
     lui $at, 0x8000
    bne $v0, $at, .L800B49C4
     nop
    break 6
.L800B49C4:
    mflo $v0
.L800B49C8:
    nop
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    bne $v0, $zero, .L800B4A68
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800B4A68
     nop
.L800B49F8:
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    sll $v0, $a0, 8
    bne $v0, $zero, .L800B4A14
     nop
    j .L800B4A40
     ori $v0, $zero, 0x1
.L800B4A14:
    div $zero, $v0, $v1
    bne $v1, $zero, .L800B4A24
     nop
    break 7
.L800B4A24:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800B4A3C
     lui $at, 0x8000
    bne $v0, $at, .L800B4A3C
     nop
    break 6
.L800B4A3C:
    mflo $v0
.L800B4A40:
    nop
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    bne $v0, $zero, .L800B4A68
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800B4A68:
    lui $v0, %hi(fort_walk_goes_left)
    lw $v0, %lo(fort_walk_goes_left)($v0)
    nop
    beq $v0, $zero, .L800B4A94
     nop
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800B4A94:
    lui $v0, %hi(fort_walk_goes_up)
    lw $v0, %lo(fort_walk_goes_up)($v0)
    nop
    beq $v0, $zero, .L800B4AC0
     addiu $a0, $s0, 0x58
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800B4AC0:
    lui $v0, %hi(fort_step_x)
    lhu $v0, %lo(fort_step_x)($v0)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    sh $v0, 0x58($s0)
    jal GetFortStepAngle
     sh $v1, 0x5A($s0)
    lbu $v1, 0x41($s0)
    sh $v0, 0x34($s0)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800B4AF4
     nop
    sb $s2, 0x41($s0)
.L800B4AF4:
    lbu $v1, 0x13($s1)
    nop
    beq $v1, $zero, .L800B4B24
     addu $a0, $zero, $zero
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800B4B20
     slti $v0, $v1, 0x8
    beq $v0, $zero, .L800B4B24
     slti $v0, $v1, 0x5
    bne $v0, $zero, .L800B4B28
     addu $v0, $a0, $zero
.L800B4B20:
    ori $a0, $zero, 0x1
.L800B4B24:
    addu $v0, $a0, $zero
.L800B4B28:
    beq $v0, $zero, .L800B4D50
     nop
    lhu $v0, 0x0($s1)
    lh $v1, 0x48($s1)
    lh $a1, 0x4A($s1)
    lui $at, %hi(fort_walk_rest_y)
    sw $zero, %lo(fort_walk_rest_y)($at)
    lui $at, %hi(fort_walk_rest_x)
    sw $zero, %lo(fort_walk_rest_x)($at)
    lui $at, %hi(fort_walk_goes_up)
    sw $zero, %lo(fort_walk_goes_up)($at)
    lui $at, %hi(fort_walk_goes_left)
    sw $zero, %lo(fort_walk_goes_left)($at)
    ori $v0, $v0, 0x4
    sh $v0, 0x0($s1)
    lh $v0, 0x48($s0)
    lh $a0, 0x4A($s0)
    subu $v1, $v0, $v1
    lui $at, %hi(fort_walk_left_x)
    sw $v1, %lo(fort_walk_left_x)($at)
    bgez $v1, .L800B4B94
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_left)
    sw $v0, %lo(fort_walk_goes_left)($at)
    subu $v0, $zero, $v1
    lui $at, %hi(fort_walk_left_x)
    sw $v0, %lo(fort_walk_left_x)($at)
.L800B4B94:
    subu $v1, $a0, $a1
    lui $at, %hi(fort_walk_left_y)
    sw $v1, %lo(fort_walk_left_y)($at)
    bgez $v1, .L800B4BBC
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_up)
    sw $v0, %lo(fort_walk_goes_up)($at)
    subu $v0, $zero, $v1
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
.L800B4BBC:
    lui $a0, %hi(fort_walk_left_x)
    lw $a0, %lo(fort_walk_left_x)($a0)
    lui $v1, %hi(fort_walk_left_y)
    lw $v1, %lo(fort_walk_left_y)($v1)
    nop
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800B4C54
     ori $v0, $zero, 0x100
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    sll $v0, $v1, 8
    bne $v0, $zero, .L800B4BF8
     nop
    j .L800B4C24
     ori $v0, $zero, 0x1
.L800B4BF8:
    div $zero, $v0, $a0
    bne $a0, $zero, .L800B4C08
     nop
    break 7
.L800B4C08:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800B4C20
     lui $at, 0x8000
    bne $v0, $at, .L800B4C20
     nop
    break 6
.L800B4C20:
    mflo $v0
.L800B4C24:
    nop
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    bne $v0, $zero, .L800B4CC4
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800B4CC4
     nop
.L800B4C54:
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    sll $v0, $a0, 8
    bne $v0, $zero, .L800B4C70
     nop
    j .L800B4C9C
     ori $v0, $zero, 0x1
.L800B4C70:
    div $zero, $v0, $v1
    bne $v1, $zero, .L800B4C80
     nop
    break 7
.L800B4C80:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800B4C98
     lui $at, 0x8000
    bne $v0, $at, .L800B4C98
     nop
    break 6
.L800B4C98:
    mflo $v0
.L800B4C9C:
    nop
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    bne $v0, $zero, .L800B4CC4
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800B4CC4:
    lui $v0, %hi(fort_walk_goes_left)
    lw $v0, %lo(fort_walk_goes_left)($v0)
    nop
    beq $v0, $zero, .L800B4CF0
     nop
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800B4CF0:
    lui $v0, %hi(fort_walk_goes_up)
    lw $v0, %lo(fort_walk_goes_up)($v0)
    nop
    beq $v0, $zero, .L800B4D1C
     addiu $a0, $s1, 0x58
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800B4D1C:
    lui $v0, %hi(fort_step_x)
    lhu $v0, %lo(fort_step_x)($v0)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    sh $v0, 0x58($s1)
    jal GetFortStepAngle
     sh $v1, 0x5A($s1)
    lbu $v1, 0x41($s1)
    sh $v0, 0x34($s1)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800B4D50
     nop
    sb $s3, 0x41($s1)
.L800B4D50:
    lhu $v0, 0x6($s0)
    nop
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L800B4DA8
     nop
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    lhu $v0, 0x48($s0)
    subu $v1, $s0, $v1
    lui $at, %hi(fort_fight_unit)
    sh $s3, %lo(fort_fight_unit)($at)
    lui $at, %hi(fort_target)
    sh $v0, %lo(fort_target)($at)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    lhu $v1, 0x4A($s0)
    j .L800B4DE8
     subu $v0, $zero, $v0
.L800B4DA8:
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    lhu $v0, 0x48($s1)
    subu $v1, $s1, $v1
    lui $at, %hi(fort_fight_unit)
    sh $s2, %lo(fort_fight_unit)($at)
    lui $at, %hi(fort_target)
    sh $v0, %lo(fort_target)($at)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    lhu $v1, 0x4A($s1)
.L800B4DE8:
    nop
    lui $at, %hi(D_8012C3AE)
    sh $v1, %lo(D_8012C3AE)($at)
    bne $s4, $zero, .L800B4ED8
     srl $s2, $v0, 3
    sll $a1, $s2, 16
    sra $a1, $a1, 16
    sll $v0, $a1, 4
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE8C6)
    addiu $at, $at, %lo(D_800BE8C6)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_notice)
    sh $v0, %lo(fort_notice)($at)
    lui $at, %hi(fort_state_time)
    sh $zero, %lo(fort_state_time)($at)
    lui $at, %hi(fort_notice_unit)
    sh $s2, %lo(fort_notice_unit)($at)
    lui $at, %hi(next_fort_message)
    sh $zero, %lo(next_fort_message)($at)
    jal SetFortUnitTitle
     ori $s0, $zero, 0x1
    ori $a0, $zero, 0x2
    addiu $v0, $zero, -0x8
    lui $at, %hi(fort_order_line)
    sh $zero, %lo(fort_order_line)($at)
    lui $at, %hi(fort_order_hand_x_copy)
    sh $v0, %lo(fort_order_hand_x_copy)($at)
    lui $at, %hi(fort_order_hand_x)
    sh $v0, %lo(fort_order_hand_x)($at)
    lui $at, %hi(fort_order_top_y)
    sh $s0, %lo(fort_order_top_y)($at)
    lui $at, %hi(fort_answer_y)
    sh $s0, %lo(fort_answer_y)($at)
    jal PlayFortSound
     ori $a1, $zero, 0x1
    addu $a0, $zero, $zero
    jal PlayFortSound
     ori $a1, $zero, 0x2
    addu $a0, $zero, $zero
    jal PlayFortSound
     ori $a1, $zero, 0x3
    addu $a0, $zero, $zero
    jal PlayFortSound
     ori $a1, $zero, 0x4
    addiu $v0, $zero, -0x20
    lui $at, %hi(fort_paused)
    sh $s0, %lo(fort_paused)($at)
    lui $at, %hi(fort_state_time)
    sh $zero, %lo(fort_state_time)($at)
    lui $at, %hi(fort_message_y)
    sh $v0, %lo(fort_message_y)($at)
    jal StartFortDimming
     nop
    ori $v0, $zero, 0x11
    lui $at, %hi(fort_state)
    sw $v0, %lo(fort_state)($at)
.L800B4ED8:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
