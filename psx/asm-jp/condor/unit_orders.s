# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800AD02C ChooseFortOrder
# WHAT IT DOES: Does what the chosen line of the menu of orders says.
# HOW: 0 stops the unit unless a bit of its forbids it, 2 dismisses it, 3 lets the player choose a target, 5 lets him
#      turn it. 1, 4 and all others only close the menu.
# Entry: nothing; fort_order_line is the line. Exit: the menu is closed, or the state for the target or the turning is set.
.section .text.ChooseFortOrder, "ax", @progbits
.globl ChooseFortOrder
ChooseFortOrder:
    lui $v0, %hi(fort_order_count)
    lbu $v0, %lo(fort_order_count)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L800AD04C
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x7
    lui $at, %hi(fort_order_first)
    sb $v0, %lo(fort_order_first)($at)
.L800AD04C:
    ori $a2, $zero, 0x1
    lui $v1, %hi(fort_order_line)
    lh $v1, %lo(fort_order_line)($v1)
    lui $a1, %hi(fort_order_first)
    lbu $a1, %lo(fort_order_first)($a1)
    bne $v1, $a2, .L800AD070
     ori $v0, $zero, 0x2
    lui $a1, %hi(fort_order_second)
    lbu $a1, %lo(fort_order_second)($a1)
.L800AD070:
    bne $v1, $v0, .L800AD080
     nop
    lui $a1, %hi(fort_order_third)
    lbu $a1, %lo(fort_order_third)($a1)
.L800AD080:
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    addu $a0, $v0, $v1
    andi $v1, $a1, 0xFF
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L800AD240
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0168)
    addiu $at, $at, %lo(D_800A0168)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800AD0D0:
    lhu $v0, 0x24($a0)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800AD118
     ori $v0, $zero, 0x2B
    ori $v0, $zero, 0xA
    sb $v0, 0x2($a0)
    ori $v0, $zero, 0x1
    ori $v1, $zero, 0x1
    lui $at, %hi(fort_cursor_mode)
    sw $v0, %lo(fort_cursor_mode)($at)
    addiu $v0, $zero, -0x1
    sh $zero, 0x34($a0)
    sh $zero, 0x28($a0)
    sh $zero, 0x26($a0)
    sh $zero, 0x5A($a0)
    j .L800AD250
     sh $zero, 0x58($a0)
.L800AD118:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    j .L800AD278
     nop
.L800AD148:
    ori $v0, $zero, 0x1
    ori $v1, $zero, 0x1
    lui $at, %hi(fort_cursor_mode)
    sw $v0, %lo(fort_cursor_mode)($at)
    j .L800AD250
     addiu $v0, $zero, -0x1
.L800AD160:
    jal DismissFortUnit
     nop
    ori $v0, $zero, 0x1
    ori $v1, $zero, 0x1
    lui $at, %hi(fort_cursor_mode)
    sw $v0, %lo(fort_cursor_mode)($at)
    j .L800AD250
     addiu $v0, $zero, -0x1
.L800AD180:
    lui $v1, %hi(fort_cursor)
    lhu $v1, %lo(fort_cursor)($v1)
    lui $a0, %hi(D_8012C3A6)
    lhu $a0, %lo(D_8012C3A6)($a0)
    ori $v0, $zero, 0x3
    lui $at, %hi(fort_cursor_mode)
    sw $v0, %lo(fort_cursor_mode)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(fort_order)
    sb $v0, %lo(fort_order)($at)
    lui $at, %hi(fort_target)
    sh $v1, %lo(fort_target)($at)
    lui $at, %hi(D_8012C3AE)
    sh $a0, %lo(D_8012C3AE)($at)
    j .L800AD278
     nop
.L800AD1C0:
    ori $v0, $zero, 0x1
    ori $v1, $zero, 0x1
    lui $at, %hi(fort_cursor_mode)
    sw $v0, %lo(fort_cursor_mode)($at)
    j .L800AD250
     addiu $v0, $zero, -0x1
.L800AD1D8:
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE8F6)
    addiu $at, $at, %lo(D_800BE8F6)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $at, %hi(hire_wheel_choice)
    sh $zero, %lo(hire_wheel_choice)($at)
    lui $at, %hi(fort_aim_before)
    sh $v0, %lo(fort_aim_before)($at)
    addiu $v0, $v0, 0x200
    andi $v0, $v0, 0xFFF
    lui $at, %hi(hire_wheel_angle)
    sh $v0, %lo(hire_wheel_angle)($at)
    lbu $v1, 0x14($a0)
    ori $v0, $zero, 0x10
    lui $at, %hi(fort_state)
    sw $v0, %lo(fort_state)($at)
    lui $at, %hi(fort_aim_range)
    sh $v1, %lo(fort_aim_range)($at)
    j .L800AD278
     nop
.L800AD240:
    ori $v1, $zero, 0x1
    addiu $v0, $zero, -0x1
    lui $at, %hi(fort_cursor_mode)
    sw $a2, %lo(fort_cursor_mode)($at)
.L800AD250:
    lui $at, %hi(fort_fade)
    sh $v1, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v1, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v1, %lo(fort_fade_first_buffer)($at)
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    lui $at, %hi(fort_cursor_moved)
    sh $v1, %lo(fort_cursor_moved)($at)
.L800AD278:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table condor 800A0168 D_800A0168
.section .rodata.D_800A0168, "a", @progbits
.globl D_800A0168
D_800A0168:
    .word .L800AD0D0
    .word .L800AD148
    .word .L800AD160
    .word .L800AD180
    .word .L800AD1C0
    .word .L800AD1D8

# @routine condor 800AD288 GiveFortOrder
# WHAT IT DOES: Gives the chosen unit the order whose target was chosen.
# HOW: Only the third order has a target.
# Entry: nothing. Exit: nothing.
.section .text.GiveFortOrder, "ax", @progbits
.globl GiveFortOrder
GiveFortOrder:
    lui $v0, %hi(fort_order_count)
    lbu $v0, %lo(fort_order_count)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L800AD2A8
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x7
    lui $at, %hi(fort_order_first)
    sb $v0, %lo(fort_order_first)($at)
.L800AD2A8:
    ori $v0, $zero, 0x1
    lui $a0, %hi(fort_order_line)
    lh $a0, %lo(fort_order_line)($a0)
    lui $v1, %hi(fort_order_first)
    lbu $v1, %lo(fort_order_first)($v1)
    bne $a0, $v0, .L800AD2CC
     ori $v0, $zero, 0x2
    lui $v1, %hi(fort_order_second)
    lbu $v1, %lo(fort_order_second)($v1)
.L800AD2CC:
    bne $a0, $v0, .L800AD2E4
     andi $v1, $v1, 0xFF
    lui $v1, %hi(fort_order_third)
    lbu $v1, %lo(fort_order_third)($v1)
    nop
    andi $v1, $v1, 0xFF
.L800AD2E4:
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L800AD31C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0180)
    addiu $at, $at, %lo(D_800A0180)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800AD30C:
    lui $a0, %hi(chosen_fort_unit)
    lh $a0, %lo(chosen_fort_unit)($a0)
    jal CarryOutFortOrder
     nop
.L800AD31C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table condor 800A0180 D_800A0180
.section .rodata.D_800A0180, "a", @progbits
.globl D_800A0180
D_800A0180:
    .word .L800AD31C
    .word .L800AD31C
    .word .L800AD31C
    .word .L800AD30C
    .word .L800AD31C
    .word .L800AD31C
    .word .L800AD31C

# @routine condor 800AD32C SendFortUnitToTarget
# WHAT IT DOES: Sends a unit on its way to the target cursor.
# HOW: Copies the cursor's place as the target, has the step from the unit to it worked out, and turns the unit the
#      way the step goes. The step's third part is 0.
# Entry: the unit. Exit: the unit's target, step and turn.
.section .text.SendFortUnitToTarget, "ax", @progbits
.globl SendFortUnitToTarget
SendFortUnitToTarget:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    sh $zero, 0x58($s0)
    sh $zero, 0x5A($s0)
    sh $zero, 0x5C($s0)
    lui $v0, %hi(fort_target)
    lhu $v0, %lo(fort_target)($v0)
    lh $a0, 0x48($s0)
    lh $a1, 0x4A($s0)
    sh $v0, 0x26($s0)
    lui $v1, %hi(D_8012C3AE)
    lhu $v1, %lo(D_8012C3AE)($v1)
    lhu $v0, 0x26($s0)
    sh $v1, 0x28($s0)
    subu $v1, $v0, $a0
    lhu $a0, 0x28($s0)
    lui $at, %hi(fort_walk_rest_y)
    sw $zero, %lo(fort_walk_rest_y)($at)
    lui $at, %hi(fort_walk_rest_x)
    sw $zero, %lo(fort_walk_rest_x)($at)
    lui $at, %hi(fort_walk_goes_up)
    sw $zero, %lo(fort_walk_goes_up)($at)
    lui $at, %hi(fort_walk_goes_left)
    sw $zero, %lo(fort_walk_goes_left)($at)
    lui $at, %hi(fort_walk_left_x)
    sw $v1, %lo(fort_walk_left_x)($at)
    bgez $v1, .L800AD3B8
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_left)
    sw $v0, %lo(fort_walk_goes_left)($at)
    subu $v0, $zero, $v1
    lui $at, %hi(fort_walk_left_x)
    sw $v0, %lo(fort_walk_left_x)($at)
.L800AD3B8:
    subu $v1, $a0, $a1
    lui $at, %hi(fort_walk_left_y)
    sw $v1, %lo(fort_walk_left_y)($at)
    bgez $v1, .L800AD3E0
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_up)
    sw $v0, %lo(fort_walk_goes_up)($at)
    subu $v0, $zero, $v1
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
.L800AD3E0:
    lui $a0, %hi(fort_walk_left_x)
    lw $a0, %lo(fort_walk_left_x)($a0)
    lui $v1, %hi(fort_walk_left_y)
    lw $v1, %lo(fort_walk_left_y)($v1)
    nop
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800AD478
     ori $v0, $zero, 0x100
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    sll $v0, $v1, 8
    bne $v0, $zero, .L800AD41C
     nop
    j .L800AD448
     ori $v0, $zero, 0x1
.L800AD41C:
    div $zero, $v0, $a0
    bne $a0, $zero, .L800AD42C
     nop
    break 7
.L800AD42C:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800AD444
     lui $at, 0x8000
    bne $v0, $at, .L800AD444
     nop
    break 6
.L800AD444:
    mflo $v0
.L800AD448:
    nop
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    bne $v0, $zero, .L800AD4E8
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800AD4E8
     nop
.L800AD478:
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    sll $v0, $a0, 8
    bne $v0, $zero, .L800AD494
     nop
    j .L800AD4C0
     ori $v0, $zero, 0x1
.L800AD494:
    div $zero, $v0, $v1
    bne $v1, $zero, .L800AD4A4
     nop
    break 7
.L800AD4A4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800AD4BC
     lui $at, 0x8000
    bne $v0, $at, .L800AD4BC
     nop
    break 6
.L800AD4BC:
    mflo $v0
.L800AD4C0:
    nop
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    bne $v0, $zero, .L800AD4E8
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800AD4E8:
    lui $v0, %hi(fort_walk_goes_left)
    lw $v0, %lo(fort_walk_goes_left)($v0)
    nop
    beq $v0, $zero, .L800AD514
     nop
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800AD514:
    lui $v0, %hi(fort_walk_goes_up)
    lw $v0, %lo(fort_walk_goes_up)($v0)
    nop
    beq $v0, $zero, .L800AD540
     addiu $a0, $s0, 0x58
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800AD540:
    lui $v0, %hi(fort_step_x)
    lhu $v0, %lo(fort_step_x)($v0)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    sh $v0, 0x58($s0)
    jal GetFortStepAngle
     sh $v1, 0x5A($s0)
    sh $v0, 0x34($s0)
    sh $zero, 0x38($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine condor 800AD578 CarryOutFortOrder
# WHAT IT DOES: Carries out the order that was aimed.
# HOW: Fighting and healing need one unit: with several at the target the list is opened first, and nothing happens when
#      the player leaves it. Walking ends a fight. The order to stay takes the target away.
# Entry: the unit's slot; fort_order is the order. Exit: the unit's new behaviour; fort_list_answer is 2 when it was given up.
.section .text.CarryOutFortOrder, "ax", @progbits
.globl CarryOutFortOrder
CarryOutFortOrder:
    addiu $sp, $sp, -0x18
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $a0, %hi(fort_order)
    lbu $a0, %lo(fort_order)($a0)
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    sw $s0, 0x10($sp)
    addu $s0, $v0, $v1
    sw $ra, 0x14($sp)
    sb $a0, 0x3($s0)
    lui $v1, %hi(fort_order)
    lbu $v1, %lo(fort_order)($v1)
    lui $at, %hi(fort_list_answer)
    sh $zero, %lo(fort_list_answer)($at)
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L800AD728
     sll $v0, $v1, 2
    lui $at, %hi(D_800A01A0)
    addiu $at, $at, %lo(D_800A01A0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800AD5E0:
    lui $a0, %hi(fort_target)
    addiu $a0, $a0, %lo(fort_target)
    jal FindFortUnitsAt
     nop
    lui $v0, %hi(found_fort_unit_count)
    lh $v0, %lo(found_fort_unit_count)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800AD610
     nop
    jal RunFortUnitList
     nop
.L800AD610:
    lui $v1, %hi(fort_list_answer)
    lh $v1, %lo(fort_list_answer)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800AD728
     ori $v0, $zero, 0x3
    j .L800AD674
     sb $v0, 0x2($s0)
.L800AD62C:
    lui $a0, %hi(fort_target)
    addiu $a0, $a0, %lo(fort_target)
    jal FindFortUnitsAt
     nop
    lui $v0, %hi(found_fort_unit_count)
    lh $v0, %lo(found_fort_unit_count)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800AD65C
     nop
    jal RunFortUnitList
     nop
.L800AD65C:
    lui $v1, %hi(fort_list_answer)
    lh $v1, %lo(fort_list_answer)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800AD728
     ori $v0, $zero, 0x5
    sb $v0, 0x2($s0)
.L800AD674:
    sb $v0, 0x4($s0)
    lui $v0, %hi(fort_target_unit)
    lbu $v0, %lo(fort_target_unit)($v0)
    addu $a0, $s0, $zero
    jal SendFortUnitToTarget
     sb $v0, 0x40($a0)
    j .L800AD728
     nop
.L800AD694:
    ori $v0, $zero, 0x1
    sb $v0, 0x2($s0)
    sb $v0, 0x4($s0)
    lui $v0, %hi(fort_target_unit)
    lbu $v0, %lo(fort_target_unit)($v0)
    addu $a0, $s0, $zero
    jal SendFortUnitToTarget
     sb $v0, 0x40($s0)
    lhu $v0, 0x0($s0)
    ori $v1, $zero, 0xFF
    sb $v1, 0x41($s0)
    sb $zero, 0x2D($s0)
    sb $zero, 0x2E($s0)
    sb $zero, 0x2F($s0)
    sb $v1, 0x40($s0)
    andi $v0, $v0, 0xD3
    j .L800AD728
     sh $v0, 0x0($s0)
.L800AD6DC:
    ori $v0, $zero, 0xFF
    sb $zero, 0x2($s0)
    sb $zero, 0x4($s0)
    sh $zero, 0x26($s0)
    j .L800AD724
     sh $zero, 0x28($s0)
.L800AD6F4:
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x6
    sb $v0, 0x2($s0)
    j .L800AD718
     ori $v0, $zero, 0x9
.L800AD708:
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x7
    sb $v0, 0x2($s0)
    ori $v0, $zero, 0x11
.L800AD718:
    jal SendFortUnitToTarget
     sb $v0, 0x4($s0)
    ori $v0, $zero, 0xFF
.L800AD724:
    sb $v0, 0x40($s0)
.L800AD728:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table condor 800A01A0 D_800A01A0
.section .rodata.D_800A01A0, "a", @progbits
.globl D_800A01A0
D_800A01A0:
    .word .L800AD5E0
    .word .L800AD5E0
    .word .L800AD62C
    .word .L800AD694
    .word .L800AD6DC
    .word .L800AD6F4
    .word .L800AD708

# @routine condor 800AF02C DismissFortUnit
# WHAT IT DOES: Dismisses the chosen unit.
# HOW: It fades like a fallen one and is no longer counted.
# Entry: nothing. Exit: nothing.
.section .text.DismissFortUnit, "ax", @progbits
.globl DismissFortUnit
DismissFortUnit:
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    ori $v1, $zero, 0xFF
    lui $at, %hi(D_800BE8C5)
    addiu $at, $at, %lo(D_800BE8C5)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v0, %hi(fort_ally_count)
    lw $v0, %lo(fort_ally_count)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(fort_ally_count)
    sw $v0, %lo(fort_ally_count)($at)
    jal UpdateFortUnitCounts
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
